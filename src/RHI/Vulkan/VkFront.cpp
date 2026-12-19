// Vulkan RHI backend: the engine-facing side of the command stream.
//
// The engine's render thread calls these methods. They keep an API-side copy of the D3D9 state (for the getters and
// to drop redundant calls) and append small commands to a chunk; a worker thread replays the chunks into the W_*
// methods, which own all Vulkan recording (as DXVK's CS thread does). Loader threads create and fill resources
// without the device lock: uploads go through staging buffers and reach the worker as commands.
// [Display] iRHIWorkerThreads=0 executes every command inline on the calling thread (no worker).
#include "RHI/Vulkan/VkDevice.h"
#include <chrono>
#include "RHI/Vulkan/VkPlatform.h"
#ifdef __SWITCH__
#include "Port/Switch/SwitchPort.h"
#endif

namespace rhi
{
namespace vk
{

// ---- stream mechanics ---------------------------------------------------------------------------------------------

static const size_t kChunkBytes = 256 << 10;

VulkanDevice::CsChunk* VulkanDevice::CsGetChunk(size_t uiMin)
{
    CsChunk* c = 0;
    {
        int64_t t0 = ThreadKey() != m_uRenderKey ? Ticks() : 0;
        std::lock_guard<std::mutex> kLock(m_kCsMutex);
        if (t0)
            m_aLoaderLockWaitTicks += Ticks() - t0;
        if (!m_kCsFree.empty())
        {
            c = m_kCsFree.back();
            m_kCsFree.pop_back();
        }
    }
    if (!c)
        c = new CsChunk();
    if (c->mem.size() < uiMin || c->mem.size() < kChunkBytes)
    {
        size_t uiOld = c->mem.size();
        c->mem.resize(uiMin > kChunkBytes ? uiMin : kChunkBytes);
        m_aCsChunkBytes += (int64_t)(c->mem.size() - uiOld);
    }
    c->used = 0;
    return c;
}

void VulkanDevice::CsSubmit(CsChunk* c)
{
    {
        int64_t t0 = ThreadKey() != m_uRenderKey ? Ticks() : 0;
        std::lock_guard<std::mutex> kLock(m_kCsMutex);
        if (t0)
            m_aLoaderLockWaitTicks += Ticks() - t0;
        m_kCsQueue.push_back(c);
    }
    m_kCsCv.notify_one();
}

// A thread that starts drawing (the intro movies) becomes the render thread; the previous owner's commands go first.
void VulkanDevice::AdoptRenderThread()
{
    std::lock_guard<std::mutex> kLock(m_kAdoptMutex);
    DWORD dwSelf = GetCurrentThreadId();
    if (ThreadKey() == m_uRenderKey)
        return;
    if (m_bCS && m_pRenderChunk)
    {
        CsSubmit(m_pRenderChunk);
        m_pRenderChunk = 0;
    }
    static int s_iLogged;
    if (s_iLogged++ < 8)
        Log("Vulkan: render thread %lu -> %lu", (unsigned long)m_dwRenderThread, (unsigned long)dwSelf);
    m_kMutex.m_dwRenderThread = dwSelf;
    m_dwRenderThread = dwSelf;
    m_uRenderKey = ThreadKey();
}

void VulkanDevice::FlushChunk()
{
    if (!m_bCS || ThreadKey() != m_uRenderKey || !m_pRenderChunk)
        return;
    if (!m_pRenderChunk->used)
        return;
    CsSubmit(m_pRenderChunk);
    m_pRenderChunk = 0;
}

void VulkanDevice::SyncExec(const std::function<void()>& fn)
{
    if (!m_bCS)
    {
        std::lock_guard<DeviceMutex> kLock(m_kMutex);
        fn();
        return;
    }
    if (OnWorker())
    {
        fn();
        return;
    }
    std::mutex kDoneMutex;
    std::condition_variable kDoneCv;
    bool bDone = false;
    Emit([&]() {
        fn();
        std::lock_guard<std::mutex> kLock(kDoneMutex);
        bDone = true;
        kDoneCv.notify_one();
    });
    FlushChunk();
    std::unique_lock<std::mutex> kLock(kDoneMutex);
    while (!kDoneCv.wait_for(kLock, std::chrono::seconds(2), [&] { return bDone; }))
        Log("Vulkan: worker stalled in a synchronous call, worker %s", g_pWorkerStage.load());
}

void VulkanDevice::WorkerMain()
{
    m_dwWorkerThread = GetCurrentThreadId();
    m_uWorkerKey = ThreadKey();
#ifdef __SWITCH__
    port::nx::ProfilerAddThread("rhi worker");
    port::nx::PinRhiWorker();
#endif
    for (;;)
    {
        CsChunk* c = 0;
        {
            std::unique_lock<std::mutex> kLock(m_kCsMutex);
            g_pWorkerStage = "idle";
            int64_t t0 = Ticks();   // waiting for the stream: VkProfile.csv worker_idle_ms
            m_kCsCv.wait(kLock, [this] { return m_bCsStop || !m_kCsQueue.empty(); });
            m_iWorkerIdleTicks += Ticks() - t0;
            g_pWorkerStage = "recording";
            if (m_kCsQueue.empty())
            {
#ifdef __SWITCH__
                port::nx::ProfilerDropThread();
#endif
                return;  // stop requested and everything executed
            }
            c = m_kCsQueue.front();
            m_kCsQueue.pop_front();
        }
        c->Run();
        {
            std::lock_guard<std::mutex> kLock(m_kCsMutex);
            m_kCsFree.push_back(c);
        }
    }
}

void VulkanDevice::StartWorker()
{
    Limits k = GetConfiguredLimits();
    const char* pEnv = getenv("VK_RHI_WORKERS");
    int iWorkers = pEnv ? atoi(pEnv) : (int)k.workerThreads;
    m_uiQueueDepth = k.queueDepth ? k.queueDepth : 2;
    if (iWorkers <= 0)
    {
        Log("Vulkan: command stream inline (no worker thread)");
        return;
    }
    m_bCS = true;
    m_kWorker = std::thread([this] { WorkerMain(); });
    Log("Vulkan: command stream worker on, queue depth %u frames", m_uiQueueDepth);
}

void VulkanDevice::StopWorker()
{
    if (!m_bCS)
        return;
    FlushChunk();
    {
        std::lock_guard<std::mutex> kLock(m_kCsMutex);
        m_bCsStop = true;
    }
    m_kCsCv.notify_all();
    if (m_kWorker.joinable())
        m_kWorker.join();
    m_bCS = false;
    if (m_pRenderChunk)
    {
        m_pRenderChunk->Run();
        delete m_pRenderChunk;
        m_pRenderChunk = 0;
    }
    for (CsChunk* c : m_kCsFree)
        delete c;
    m_kCsFree.clear();
}

// ---- API state ----------------------------------------------------------------------------------------------------

template <class T>
static void SetRef(T*& rp, T* p)
{
    if (p)
        p->AddRef();
    if (rp)
        rp->Release();
    rp = p;
}

void VulkanDevice::ApiReset()
{
    g_uiStageGen++;
    ApiState& a = m_kApi;
    for (BaseTexture*& p : a.tex)
        SetRef(p, (BaseTexture*)0);
    SetRef(a.decl, (VertexDeclaration*)0);
    SetRef(a.vs, (VertexShader*)0);
    SetRef(a.ps, (PixelShader*)0);
    for (Surface*& p : a.rt)
        SetRef(p, (Surface*)0);
    SetRef(a.ds, (Surface*)0);
    for (VkVertexBufferObj*& p : a.vb)
        SetRef(p, (VkVertexBufferObj*)0);
    SetRef(a.ib, (VkIndexBufferObj*)0);
    // The worker's defaults (ResetDeviceState) are the reference: copy them while the worker is idle.
    memcpy(a.rs, m_adwRS, sizeof(a.rs));
    memcpy(a.tss, m_adwTSS, sizeof(a.tss));
    memcpy(a.ss, m_adwSS, sizeof(a.ss));
    memcpy(a.tf, m_akTransforms, sizeof(a.tf));
    a.mat = m_kMaterial;
    a.lights.clear();
    a.lightOn.clear();
    a.fvf = 0;
    memset(a.vsF, 0, sizeof(a.vsF));
    memset(a.vsI, 0, sizeof(a.vsI));
    memset(a.psF, 0, sizeof(a.psF));
    memset(a.psI, 0, sizeof(a.psI));
}

void VulkanDevice::ApiAfterBackBuffer()
{
    SetRef(m_kApi.rt[0], (Surface*)m_pBackBuffer);
    for (uint32_t i = 1; i < kMaxRenderTargets; i++)
        SetRef(m_kApi.rt[i], (Surface*)0);
    SetRef(m_kApi.ds, (Surface*)m_pAutoDepth);
    m_kApi.vp = m_kViewport;
}

#define API_TIMER                                                                                           StateCallTimer kStateTimer(this);                                                                       if (ThreadKey() != m_uRenderKey)                                                           AdoptRenderThread();

HRESULT VulkanDevice::SetRenderState(D3DRENDERSTATETYPE State, DWORD Value)
{
    API_TIMER;
    if ((DWORD)State >= 256)
        return D3DERR_INVALIDCALL;
    if (m_kApi.rs[State] == Value)
    {
        m_uiApiDedupe++;
        return D3D_OK;
    }
    m_kApi.rs[State] = Value;
    Emit([this, State, Value]() { W_SetRenderState(State, Value); });
    return D3D_OK;
}

HRESULT VulkanDevice::GetRenderState(D3DRENDERSTATETYPE State, DWORD* pValue)
{
    if ((DWORD)State >= 256 || !pValue)
        return D3DERR_INVALIDCALL;
    *pValue = m_kApi.rs[State];
    return D3D_OK;
}

static int ApiStage(DWORD Stage)
{
    if (Stage < 16)
        return (int)Stage;
    if (Stage >= D3DVERTEXTEXTURESAMPLER0 && Stage <= D3DVERTEXTEXTURESAMPLER3)
        return 16 + (int)(Stage - D3DVERTEXTEXTURESAMPLER0);
    return -1;
}

HRESULT VulkanDevice::SetTexture(DWORD Stage, BaseTexture* pTexture)
{
    API_TIMER;
    int i = ApiStage(Stage);
    if (i < 0)
        return D3D_OK;
    if (m_kApi.tex[i] == pTexture)
    {
        m_uiApiDedupe++;
        return D3D_OK;
    }
    SetRef(m_kApi.tex[i], pTexture);
    g_uiStageGen++;
    CsRef<BaseTexture> kRef(pTexture);
    Emit([this, Stage, kRef = std::move(kRef)]() { W_SetTexture(Stage, kRef.p); });
    return D3D_OK;
}

HRESULT VulkanDevice::GetTexture(DWORD Stage, BaseTexture** pp)
{
    int i = ApiStage(Stage);
    if (i < 0 || !pp)
        return D3DERR_INVALIDCALL;
    *pp = m_kApi.tex[i];
    if (*pp)
        (*pp)->AddRef();
    return D3D_OK;
}

HRESULT VulkanDevice::SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value)
{
    API_TIMER;
    if (Stage >= 8 || (DWORD)Type >= 33)
        return D3DERR_INVALIDCALL;
    if (m_kApi.tss[Stage][Type] == Value)
    {
        m_uiApiDedupe++;
        return D3D_OK;
    }
    m_kApi.tss[Stage][Type] = Value;
    g_uiStageGen++;
    Emit([this, Stage, Type, Value]() { W_SetTextureStageState(Stage, Type, Value); });
    return D3D_OK;
}

HRESULT VulkanDevice::GetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD* pValue)
{
    if (Stage >= 8 || (DWORD)Type >= 33 || !pValue)
        return D3DERR_INVALIDCALL;
    *pValue = m_kApi.tss[Stage][Type];
    return D3D_OK;
}

HRESULT VulkanDevice::SetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value)
{
    API_TIMER;
    int i = ApiStage(Sampler);
    if (i < 0 || (DWORD)Type >= 14)
        return D3D_OK;
    if (m_kApi.ss[i][Type] == Value)
    {
        m_uiApiDedupe++;
        return D3D_OK;
    }
    m_kApi.ss[i][Type] = Value;
    g_uiStageGen++;
    Emit([this, Sampler, Type, Value]() { W_SetSamplerState(Sampler, Type, Value); });
    return D3D_OK;
}

HRESULT VulkanDevice::GetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD* pValue)
{
    int i = ApiStage(Sampler);
    if (i < 0 || (DWORD)Type >= 14 || !pValue)
        return D3DERR_INVALIDCALL;
    *pValue = m_kApi.ss[i][Type];
    return D3D_OK;
}

HRESULT VulkanDevice::SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix)
{
    API_TIMER;
    if ((DWORD)State >= 512 || !pMatrix)
        return D3DERR_INVALIDCALL;
    if (!memcmp(&m_kApi.tf[State], pMatrix, sizeof(D3DMATRIX)))
    {
        m_uiApiDedupe++;
        return D3D_OK;
    }
    m_kApi.tf[State] = *pMatrix;
    if (State >= D3DTS_TEXTURE0 && State <= D3DTS_TEXTURE7)
        g_uiStageGen++;
    D3DMATRIX k = *pMatrix;
    Emit([this, State, k]() { W_SetTransform(State, &k); });
    return D3D_OK;
}

HRESULT VulkanDevice::GetTransform(D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix)
{
    if ((DWORD)State >= 512 || !pMatrix)
        return D3DERR_INVALIDCALL;
    *pMatrix = m_kApi.tf[State];
    return D3D_OK;
}

HRESULT VulkanDevice::SetViewport(const D3DVIEWPORT9* pViewport)
{
    API_TIMER;
    if (!pViewport)
        return D3DERR_INVALIDCALL;
    m_kApi.vp = *pViewport;
    D3DVIEWPORT9 k = *pViewport;
    Emit([this, k]() { W_SetViewport(&k); });
    return D3D_OK;
}

HRESULT VulkanDevice::GetViewport(D3DVIEWPORT9* pViewport)
{
    if (!pViewport)
        return D3DERR_INVALIDCALL;
    *pViewport = m_kApi.vp;
    return D3D_OK;
}

HRESULT VulkanDevice::SetMaterial(const D3DMATERIAL9* pMaterial)
{
    API_TIMER;
    if (!pMaterial)
        return D3DERR_INVALIDCALL;
    m_kApi.mat = *pMaterial;
    D3DMATERIAL9 k = *pMaterial;
    Emit([this, k]() { W_SetMaterial(&k); });
    return D3D_OK;
}

HRESULT VulkanDevice::GetMaterial(D3DMATERIAL9* pMaterial)
{
    if (!pMaterial)
        return D3DERR_INVALIDCALL;
    *pMaterial = m_kApi.mat;
    return D3D_OK;
}

HRESULT VulkanDevice::SetLight(DWORD Index, const D3DLIGHT9* pLight)
{
    API_TIMER;
    if (!pLight || Index > 4096)
        return D3DERR_INVALIDCALL;
    if (Index >= m_kApi.lights.size())
    {
        D3DLIGHT9 kDefault = {};
        kDefault.Type = D3DLIGHT_DIRECTIONAL;
        kDefault.Diffuse.r = kDefault.Diffuse.g = kDefault.Diffuse.b = 1.0f;
        kDefault.Direction.z = 1.0f;
        m_kApi.lights.resize(Index + 1, kDefault);
        m_kApi.lightOn.resize(Index + 1, false);
    }
    m_kApi.lights[Index] = *pLight;
    D3DLIGHT9 k = *pLight;
    Emit([this, Index, k]() { W_SetLight(Index, &k); });
    return D3D_OK;
}

HRESULT VulkanDevice::GetLight(DWORD Index, D3DLIGHT9* pLight)
{
    if (!pLight || Index >= m_kApi.lights.size())
        return D3DERR_INVALIDCALL;
    *pLight = m_kApi.lights[Index];
    return D3D_OK;
}

HRESULT VulkanDevice::LightEnable(DWORD Index, BOOL Enable)
{
    API_TIMER;
    if (Index > 4096)
        return D3DERR_INVALIDCALL;
    if (Index >= m_kApi.lightOn.size())
    {
        D3DLIGHT9 kDefault = {};
        kDefault.Type = D3DLIGHT_DIRECTIONAL;
        kDefault.Diffuse.r = kDefault.Diffuse.g = kDefault.Diffuse.b = 1.0f;
        kDefault.Direction.z = 1.0f;
        m_kApi.lights.resize(Index + 1, kDefault);
        m_kApi.lightOn.resize(Index + 1, false);
    }
    m_kApi.lightOn[Index] = Enable != FALSE;
    Emit([this, Index, Enable]() { W_LightEnable(Index, Enable); });
    return D3D_OK;
}

HRESULT VulkanDevice::SetClipPlane(DWORD Index, const float* pPlane)
{
    API_TIMER;
    if (Index >= 6 || !pPlane)
        return D3DERR_INVALIDCALL;
    float af[4] = {pPlane[0], pPlane[1], pPlane[2], pPlane[3]};
    EmitData(af, sizeof(af), [this, Index](const void* p) { W_SetClipPlane(Index, (const float*)p); });
    return D3D_OK;
}

HRESULT VulkanDevice::SetScissorRect(const RECT* pRect)
{
    API_TIMER;
    if (!pRect)
        return D3DERR_INVALIDCALL;
    RECT k = *pRect;
    Emit([this, k]() { W_SetScissorRect(&k); });
    return D3D_OK;
}

HRESULT VulkanDevice::SetVertexDeclaration(VertexDeclaration* pDecl)
{
    API_TIMER;
    if (m_kApi.decl == pDecl && !m_kApi.fvf)
    {
        m_uiApiDedupe++;
        return D3D_OK;
    }
    SetRef(m_kApi.decl, pDecl);
    m_kApi.fvf = 0;
    CsRef<VertexDeclaration> kRef(pDecl);
    Emit([this, kRef = std::move(kRef)]() { W_SetVertexDeclaration(kRef.p); });
    return D3D_OK;
}

HRESULT VulkanDevice::GetVertexDeclaration(VertexDeclaration** pp)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    *pp = m_kApi.decl;
    if (*pp)
        (*pp)->AddRef();
    return D3D_OK;
}

HRESULT VulkanDevice::GetFVF(DWORD* pFVF)
{
    if (!pFVF)
        return D3DERR_INVALIDCALL;
    *pFVF = m_kApi.fvf;
    return D3D_OK;
}

HRESULT VulkanDevice::SetVertexShader(VertexShader* pShader)
{
    API_TIMER;
    if (m_kApi.vs == pShader)
    {
        m_uiApiDedupe++;
        return D3D_OK;
    }
    SetRef(m_kApi.vs, pShader);
    CsRef<VertexShader> kRef(pShader);
    Emit([this, kRef = std::move(kRef)]() { W_SetVertexShader(kRef.p); });
    return D3D_OK;
}

HRESULT VulkanDevice::GetVertexShader(VertexShader** pp)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    *pp = m_kApi.vs;
    if (*pp)
        (*pp)->AddRef();
    return D3D_OK;
}

HRESULT VulkanDevice::SetPixelShader(PixelShader* pShader)
{
    API_TIMER;
    if (m_kApi.ps == pShader)
    {
        m_uiApiDedupe++;
        return D3D_OK;
    }
    SetRef(m_kApi.ps, pShader);
    CsRef<PixelShader> kRef(pShader);
    Emit([this, kRef = std::move(kRef)]() { W_SetPixelShader(kRef.p); });
    return D3D_OK;
}

HRESULT VulkanDevice::GetPixelShader(PixelShader** pp)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    *pp = m_kApi.ps;
    if (*pp)
        (*pp)->AddRef();
    return D3D_OK;
}

// Constants: only the registers that changed are sent.
template <class T>
static bool ApiConsts(T* pShadow, UINT uiMax, UINT& uiStart, const T* pSrc, UINT& uiCount)
{
    if (!pSrc || uiStart >= uiMax)
        return false;
    if (uiStart + uiCount > uiMax)
        uiCount = uiMax - uiStart;
    // trim unchanged registers at both ends
    while (uiCount && !memcmp(pShadow + uiStart * 4, pSrc, 4 * sizeof(T)))
    {
        uiStart++;
        pSrc += 4;
        uiCount--;
    }
    while (uiCount && !memcmp(pShadow + (uiStart + uiCount - 1) * 4, pSrc + (uiCount - 1) * 4, 4 * sizeof(T)))
        uiCount--;
    if (!uiCount)
        return false;
    memcpy(pShadow + uiStart * 4, pSrc, uiCount * 4 * sizeof(T));
    return true;
}

HRESULT VulkanDevice::SetVertexShaderConstantF(UINT s, const float* p, UINT n)
{
    API_TIMER;
    if (!p)
        return D3DERR_INVALIDCALL;
    const float* pSrc = p;
    UINT uiStart = s, uiCount = n;
    if (!ApiConsts(&m_kApi.vsF[0][0], 256, uiStart, pSrc, uiCount))
    {
        m_uiApiDedupe++;
        return D3D_OK;
    }
    EmitData(&m_kApi.vsF[uiStart][0], uiCount * 16,
             [this, uiStart, uiCount](const void* d) { W_SetVertexShaderConstantF(uiStart, (const float*)d, uiCount); });
    return D3D_OK;
}

HRESULT VulkanDevice::SetPixelShaderConstantF(UINT s, const float* p, UINT n)
{
    API_TIMER;
    if (!p)
        return D3DERR_INVALIDCALL;
    UINT uiStart = s, uiCount = n;
    if (!ApiConsts(&m_kApi.psF[0][0], 224, uiStart, p, uiCount))
    {
        m_uiApiDedupe++;
        return D3D_OK;
    }
    EmitData(&m_kApi.psF[uiStart][0], uiCount * 16,
             [this, uiStart, uiCount](const void* d) { W_SetPixelShaderConstantF(uiStart, (const float*)d, uiCount); });
    return D3D_OK;
}

HRESULT VulkanDevice::SetVertexShaderConstantI(UINT s, const int* p, UINT n)
{
    API_TIMER;
    if (!p)
        return D3DERR_INVALIDCALL;
    UINT uiStart = s, uiCount = n;
    if (!ApiConsts(&m_kApi.vsI[0][0], 16, uiStart, p, uiCount))
        return D3D_OK;
    EmitData(&m_kApi.vsI[uiStart][0], uiCount * 16,
             [this, uiStart, uiCount](const void* d) { W_SetVertexShaderConstantI(uiStart, (const int*)d, uiCount); });
    return D3D_OK;
}

HRESULT VulkanDevice::SetPixelShaderConstantI(UINT s, const int* p, UINT n)
{
    API_TIMER;
    if (!p)
        return D3DERR_INVALIDCALL;
    UINT uiStart = s, uiCount = n;
    if (!ApiConsts(&m_kApi.psI[0][0], 16, uiStart, p, uiCount))
        return D3D_OK;
    EmitData(&m_kApi.psI[uiStart][0], uiCount * 16,
             [this, uiStart, uiCount](const void* d) { W_SetPixelShaderConstantI(uiStart, (const int*)d, uiCount); });
    return D3D_OK;
}

HRESULT VulkanDevice::SetVertexShaderConstantB(UINT s, const BOOL* p, UINT n)
{
    API_TIMER;
    if (!p || n > 16)
        return D3DERR_INVALIDCALL;
    EmitData(p, n * sizeof(BOOL), [this, s, n](const void* d) { W_SetVertexShaderConstantB(s, (const BOOL*)d, n); });
    return D3D_OK;
}

HRESULT VulkanDevice::SetPixelShaderConstantB(UINT s, const BOOL* p, UINT n)
{
    API_TIMER;
    if (!p || n > 16)
        return D3DERR_INVALIDCALL;
    EmitData(p, n * sizeof(BOOL), [this, s, n](const void* d) { W_SetPixelShaderConstantB(s, (const BOOL*)d, n); });
    return D3D_OK;
}

HRESULT VulkanDevice::SetStreamSource(UINT StreamNumber, VertexBuffer* pStreamData, UINT OffsetInBytes, UINT Stride)
{
    API_TIMER;
    if (StreamNumber >= kMaxStreams)
        return D3DERR_INVALIDCALL;
    VkVertexBufferObj* p = static_cast<VkVertexBufferObj*>(pStreamData);
    if (m_kApi.vb[StreamNumber] == p && m_kApi.vbOffset[StreamNumber] == OffsetInBytes &&
        m_kApi.vbStride[StreamNumber] == Stride)
    {
        m_uiApiDedupe++;
        return D3D_OK;
    }
    SetRef(m_kApi.vb[StreamNumber], p);
    m_kApi.vbOffset[StreamNumber] = OffsetInBytes;
    m_kApi.vbStride[StreamNumber] = Stride;
    CsRef<VertexBuffer> kRef(pStreamData);
    Emit([this, StreamNumber, kRef = std::move(kRef), OffsetInBytes, Stride]() { W_SetStreamSource(StreamNumber, kRef.p, OffsetInBytes, Stride); });
    return D3D_OK;
}

HRESULT VulkanDevice::SetIndices(IndexBuffer* pIndexData)
{
    API_TIMER;
    VkIndexBufferObj* p = static_cast<VkIndexBufferObj*>(pIndexData);
    if (m_kApi.ib == p)
    {
        m_uiApiDedupe++;
        return D3D_OK;
    }
    SetRef(m_kApi.ib, p);
    CsRef<IndexBuffer> kRef(pIndexData);
    Emit([this, kRef = std::move(kRef)]() { W_SetIndices(kRef.p); });
    return D3D_OK;
}

HRESULT VulkanDevice::SetRenderTarget(DWORD i, Surface* pRenderTarget)
{
    API_TIMER;
    if (i >= kMaxRenderTargets || (i == 0 && !pRenderTarget))
        return D3DERR_INVALIDCALL;
    SetRef(m_kApi.rt[i], pRenderTarget);
    if (i == 0)
    {
        VkSurfaceObj* p = static_cast<VkSurfaceObj*>(pRenderTarget);
        m_kApi.vp.X = m_kApi.vp.Y = 0;
        m_kApi.vp.Width = p->Width();
        m_kApi.vp.Height = p->Height();
        m_kApi.vp.MinZ = 0.0f;
        m_kApi.vp.MaxZ = 1.0f;
    }
    CsRef<Surface> kRef(pRenderTarget);
    Emit([this, i, kRef = std::move(kRef)]() { W_SetRenderTarget(i, kRef.p); });
    return D3D_OK;
}

HRESULT VulkanDevice::GetRenderTarget(DWORD i, Surface** pp)
{
    if (i >= kMaxRenderTargets || !pp)
        return D3DERR_INVALIDCALL;
    *pp = m_kApi.rt[i];
    if (!*pp)
        return D3DERR_NOTFOUND;
    (*pp)->AddRef();
    return D3D_OK;
}

HRESULT VulkanDevice::SetDepthStencilSurface(Surface* pNewZStencil)
{
    API_TIMER;
    SetRef(m_kApi.ds, pNewZStencil);
    CsRef<Surface> kRef(pNewZStencil);
    Emit([this, kRef = std::move(kRef)]() { W_SetDepthStencilSurface(kRef.p); });
    return D3D_OK;
}

HRESULT VulkanDevice::GetDepthStencilSurface(Surface** pp)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    *pp = m_kApi.ds;
    if (!*pp)
        return D3DERR_NOTFOUND;
    (*pp)->AddRef();
    return D3D_OK;
}

HRESULT VulkanDevice::Clear(DWORD Count, const D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z, DWORD Stencil)
{
    API_TIMER;
    if (Count && pRects)
        EmitData(pRects, Count * sizeof(D3DRECT), [this, Count, Flags, Color, Z, Stencil](const void* d) {
            W_Clear(Count, (const D3DRECT*)d, Flags, Color, Z, Stencil);
        });
    else
        Emit([this, Flags, Color, Z, Stencil]() { W_Clear(0, 0, Flags, Color, Z, Stencil); });
    return D3D_OK;
}

// ---- draws --------------------------------------------------------------------------------------------------------

void VulkanDevice::ApiMarkDrawBuffers()
{
    for (VkVertexBufferObj* p : m_kApi.vb)
        if (p)
            p->m_uiApiUseFrame = m_uiApiFrame;
    if (m_kApi.ib)
        m_kApi.ib->m_uiApiUseFrame = m_uiApiFrame;
}

HRESULT VulkanDevice::DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount)
{
    API_TIMER;
    ApiMarkDrawBuffers();
    Emit([this, PrimitiveType, StartVertex, PrimitiveCount]() { W_DrawPrimitive(PrimitiveType, StartVertex, PrimitiveCount); });
    return D3D_OK;
}

HRESULT VulkanDevice::DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType, INT BaseVertexIndex, UINT MinVertexIndex,
                                           UINT NumVertices, UINT startIndex, UINT primCount)
{
    API_TIMER;
    ApiMarkDrawBuffers();
    Emit([=]() { W_DrawIndexedPrimitive(PrimitiveType, BaseVertexIndex, MinVertexIndex, NumVertices, startIndex, primCount); });
    return D3D_OK;
}

static UINT ApiVertexCount(D3DPRIMITIVETYPE e, UINT n)
{
    switch (e)
    {
    case D3DPT_POINTLIST: return n;
    case D3DPT_LINELIST: return n * 2;
    case D3DPT_LINESTRIP: return n + 1;
    case D3DPT_TRIANGLESTRIP:
    case D3DPT_TRIANGLEFAN: return n + 2;
    default: return n * 3;
    }
}

HRESULT VulkanDevice::DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount, const void* pData, UINT Stride)
{
    API_TIMER;
    if (!pData)
        return D3DERR_INVALIDCALL;
    // D3D9 unbinds stream 0 after a UP draw.
    SetRef(m_kApi.vb[0], (VkVertexBufferObj*)0);
    EmitData(pData, (size_t)ApiVertexCount(PrimitiveType, PrimitiveCount) * Stride,
             [this, PrimitiveType, PrimitiveCount, Stride](const void* d) { W_DrawPrimitiveUP(PrimitiveType, PrimitiveCount, d, Stride); });
    return D3D_OK;
}

HRESULT VulkanDevice::DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex, UINT NumVertices,
                                             UINT PrimitiveCount, const void* pIndexData, D3DFORMAT IndexDataFormat,
                                             const void* pVertexData, UINT Stride)
{
    API_TIMER;
    if (!pIndexData || !pVertexData)
        return D3DERR_INVALIDCALL;
    SetRef(m_kApi.vb[0], (VkVertexBufferObj*)0);
    SetRef(m_kApi.ib, (VkIndexBufferObj*)0);
    size_t uiIndexBytes = (size_t)ApiVertexCount(PrimitiveType, PrimitiveCount) * (IndexDataFormat == D3DFMT_INDEX32 ? 4 : 2);
    size_t uiVertexBytes = (size_t)(MinVertexIndex + NumVertices) * Stride;
    std::vector<uint8_t> k(uiIndexBytes + uiVertexBytes);
    memcpy(k.data(), pIndexData, uiIndexBytes);
    memcpy(k.data() + uiIndexBytes, pVertexData, uiVertexBytes);
    EmitData(k.data(), k.size(), [=](const void* d) {
        W_DrawIndexedPrimitiveUP(PrimitiveType, MinVertexIndex, NumVertices, PrimitiveCount, d, IndexDataFormat,
                                 (const uint8_t*)d + uiIndexBytes, Stride);
    });
    return D3D_OK;
}

// ---- copies, events, frames ---------------------------------------------------------------------------------------

HRESULT VulkanDevice::StretchRect(Surface* pSrc, const RECT* pSrcRect, Surface* pDst, const RECT* pDstRect,
                                  D3DTEXTUREFILTERTYPE Filter)
{
    API_TIMER;
    CsRef<Surface> kS(pSrc), kD(pDst);
    RECT s = pSrcRect ? *pSrcRect : RECT{0, 0, 0, 0}, d = pDstRect ? *pDstRect : RECT{0, 0, 0, 0};
    bool bS = pSrcRect != 0, bD = pDstRect != 0;
    Emit([=]() { W_StretchRect(kS.p, bS ? &s : 0, kD.p, bD ? &d : 0, Filter); });
    return D3D_OK;
}

HRESULT VulkanDevice::ColorFill(Surface* pSurface, const RECT* pRect, D3DCOLOR color)
{
    CsRef<Surface> kS(pSurface);
    Emit([=]() { W_ColorFill(kS.p, 0, color); });
    (void)pRect;
    return D3D_OK;
}

HRESULT VulkanDevice::GetRenderTargetData(Surface* pRenderTarget, Surface* pDestSurface)
{
    HRESULT hr = D3D_OK;
    SyncExec([&]() { hr = W_GetRenderTargetData(pRenderTarget, pDestSurface); });
    return hr;
}

HRESULT VulkanDevice::SaveSurfaceToFile(const char* pDestFile, Surface* pSrcSurface)
{
    HRESULT hr = D3D_OK;
    SyncExec([&]() { hr = W_SaveSurfaceToFile(pDestFile, pSrcSurface); });
    return hr;
}

void VulkanDevice::BeginEvent(const char* pName)
{
    char ac[64];
    strncpy(ac, pName, sizeof(ac) - 1);
    ac[sizeof(ac) - 1] = 0;
    EmitData(ac, sizeof(ac), [this](const void* d) { W_BeginEvent((const char*)d); });
}

void VulkanDevice::EndEvent()
{
    Emit([this]() { W_EndEvent(); });
}

void VulkanDevice::W_FrameCounters(uint32_t uiStateCalls, uint32_t uiDedupe, int64_t iApiTicks, uint64_t uiApiFrame,
                                   const MainFrame& kMain)
{
    m_kProf.stateCalls += uiStateCalls;
    m_kProf.stateTicks += iApiTicks;
    m_kProf.dedupedCalls += uiDedupe;
    m_kProf.apiFrame = uiApiFrame;
    m_kProf.mainFrameTicks = kMain.frameTicks;
    m_kProf.mainThrottleTicks = kMain.throttleTicks;
    m_kProf.mainCpuNs = kMain.cpuNs;
    m_kProf.queueDepth = kMain.queueDepth;
    g_aStatMainThrottle += kMain.throttleTicks;
    g_aStatMainCpuNs += kMain.cpuNs;
    g_aStatQueueDepth += kMain.queueDepth;
    m_uiWorkerApiFrame = uiApiFrame;
}

HRESULT VulkanDevice::Present(const RECT* pSourceRect, const RECT* pDestRect, HWND hDestWindowOverride,
                              const RGNDATA* pDirtyRegion)
{
    (void)pSourceRect, (void)pDestRect, (void)hDestWindowOverride, (void)pDirtyRegion;
    uint32_t uiCalls = m_uiApiStateCalls, uiDedupe = m_uiApiDedupe;
    int64_t iTicks = m_iApiTicks;
    // The main thread's frame since the last Present (its throttle wait included), and the frames still queued
    // for the worker as this one is handed over.
    MainFrame kMain;
    int64_t tNow = Ticks();
    uint64_t uiCpu = ThreadCpuNs();
    if (ThreadKey() != m_uMainPresentKey)  // the render thread took over or handed back: no baseline
    {
        m_uMainPresentKey = ThreadKey();
        m_uiMainCpuNs = 0;
    }
    kMain.frameTicks = m_iMainPresentTicks ? tNow - m_iMainPresentTicks : 0;
    kMain.throttleTicks = m_iMainThrottleLast;
    kMain.cpuNs = m_uiMainCpuNs && uiCpu > m_uiMainCpuNs ? uiCpu - m_uiMainCpuNs : 0;
    kMain.queueDepth = m_bCS ? (uint32_t)(m_uiApiFrame - 1 - m_aExecutedApiFrame.load()) : 0;
    m_iMainPresentTicks = tNow;
    m_uiMainCpuNs = uiCpu;
    m_iMainThrottleLast = 0;
    m_uiApiStateCalls = m_uiApiDedupe = 0;
    m_iApiTicks = 0;
    uint64_t uiFrame = m_uiApiFrame;
    // Taken here: on the worker, a frame queued before the request would write it.
    const char* pShot = TakeScreenshotRequest();
    std::string kShot = pShot ? pShot : "";
    Emit([=]() {
        W_FrameCounters(uiCalls, uiDedupe, iTicks, uiFrame, kMain);
        m_kShotPath = kShot;
        W_Present(0, 0, 0, 0);
        {
            std::lock_guard<std::mutex> kLock(m_kCsMutex);  // else the waiter can miss the wake-up
            m_aExecutedApiFrame = uiFrame;
        }
        m_kCsProgressCv.notify_all();
    });
    FlushChunk();
    m_uiApiFrame++;
    if (m_bCS)
    {
        // Throttle: the engine may run at most m_uiQueueDepth frames ahead of the worker.
        int64_t t0 = Ticks();
        std::unique_lock<std::mutex> kLock(m_kCsMutex);
        // A worker that stops making progress is reported with where it is, every two seconds.
        while (!m_kCsProgressCv.wait_for(kLock, std::chrono::seconds(2),
                   [&] { return m_uiApiFrame - 1 - m_aExecutedApiFrame.load() < m_uiQueueDepth; }))
            Log("Vulkan: worker stalled: api frame %llu, executed %llu, %zu chunks queued, worker %s",
                (unsigned long long)m_uiApiFrame, (unsigned long long)m_aExecutedApiFrame.load(), m_kCsQueue.size(),
                g_pWorkerStage.load());
        m_aThrottleTicks += Ticks() - t0;
        m_iMainThrottleLast = Ticks() - t0;
    }
    return D3D_OK;
}

HRESULT VulkanDevice::Reset(D3DPRESENT_PARAMETERS* pParams)
{
    HRESULT hr = D3D_OK;
    if (pParams && !pParams->Windowed)
        platform::MakeFullscreenWindow(pParams->hDeviceWindow ? pParams->hDeviceWindow : m_hWnd);
    ApiReset();
    SyncExec([&]() { hr = W_Reset(pParams); });
    // The worker is idle (SyncExec returned): copy its fresh defaults.
    SyncExec([&]() {
        ApiReset();
        ApiAfterBackBuffer();
    });
    return hr;
}

}  // namespace vk
uint32_t g_uiStageGen;
}  // namespace rhi
