// deko3d backend: device, submission, Present, targets, queries, state.
#if defined(VIBLIVION_DEKO3D)

#include "RHI/Deko3d/DkDevice.h"
#include "Port/Switch/SwitchPort.h"
#include "FpsUnlockRepack.h"

#if defined(__SWITCH__)
#include <switch/arm/tls.h>
#endif

#include <stdio.h>
#include <stdlib.h>

#include <algorithm>
#include <chrono>

namespace rhi
{
namespace dk
{

DDevice* g_pDevice;

static std::atomic<int64_t> g_aStatFenceNs{0}, g_aStatPresentNs{0}, g_aTotalFenceNs{0};
static std::atomic<uint32_t> g_aStatFrames{0}, g_aStatDraws{0}, g_aStatPasses{0};
static std::atomic<uint64_t> g_aTotalPresents{0}, g_aStatDeviceBytes{0};
extern uint64_t g_uiStatConstBytes, g_uiStatConstPushes;  // DkDraw.cpp

#if defined(__SWITCH__)
// devkitA64 emulates thread_local with a call per read.
static uintptr_t ThreadKey() { return (uintptr_t)armGetTls(); }
#else
static thread_local char s_cThreadKey;

static uintptr_t ThreadKey() { return (uintptr_t)&s_cThreadKey; }
#endif

static int64_t NowNs()
{
    return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch())
        .count();
}

static void DebugCallback(void*, const char* pContext, DkResult eResult, const char* pMessage)
{
    static std::atomic<int> s_aCount{0};
    if (s_aCount.fetch_add(1, std::memory_order_relaxed) < 100)
        Log("deko3d: %s: %s (%d)", pContext ? pContext : "?", pMessage ? pMessage : "", (int)eResult);
}

static void AddCmdMemory(void* pUser, DkCmdBuf hCmd, size_t uiMin)
{
    DDevice::CmdCtx* c = (DDevice::CmdCtx*)pUser;
    uint32_t uiSize = (uint32_t)AlignUp(std::max<size_t>(uiMin, 64u << 10), DK_CMDMEM_ALIGNMENT);
    Slice k;
    if (!c->pool->Alloc(uiSize, 256, c->poolSerial, k, true))
    {
        Log("deko3d: out of command memory (%u bytes)", uiSize);
        return;
    }
    dkCmdBufAddMemory(hCmd, k.mem, k.offset, uiSize);
    c->gpfifo++;
    c->bytes += uiSize;
}

// ---- lifetime -----------------------------------------------------------------------------------------------------

DDevice::DDevice(DInstance* pInstance) : m_pInstance(pInstance) { m_pInstance->AddRef(); }

DDevice::~DDevice()
{
    ShutdownGpu();
    if (g_pDevice == this)
        g_pDevice = 0;
    if (g_pActiveDevice == this)
        g_pActiveDevice = 0;
    m_pInstance->Release();
}

bool DDevice::Init(HWND hWnd, D3DPRESENT_PARAMETERS* pParams, std::string& kError)
{
    MarkRenderThread();
    m_hWnd = hWnd;
    m_kParams = *pParams;
    if (!m_kParams.BackBufferWidth || !m_kParams.BackBufferHeight)
        CurrentDisplaySize(m_kParams.BackBufferWidth, m_kParams.BackBufferHeight);
    if (m_kParams.BackBufferFormat == D3DFMT_UNKNOWN)
        m_kParams.BackBufferFormat = D3DFMT_X8R8G8B8;
    *pParams = m_kParams;
    LoadDiagFile();
    m_bCompress = !getenv("VIBLIVION_DK_COMPRESS") || atoi(getenv("VIBLIVION_DK_COMPRESS"));
    m_bZcull = !getenv("VIBLIVION_DK_ZCULL") || atoi(getenv("VIBLIVION_DK_ZCULL"));

    DkDeviceMaker kDev;
    dkDeviceMakerDefaults(&kDev);
    kDev.cbDebug = DebugCallback;
    kDev.flags = DkDeviceFlags_DepthZeroToOne | DkDeviceFlags_OriginUpperLeft;
    m_hDevice = dkDeviceCreate(&kDev);
    if (!m_hDevice)
    {
        kError = "dkDeviceCreate";
        return false;
    }
    DkQueueMaker kQueue;
    dkQueueMakerDefaults(&kQueue, m_hDevice);
    kQueue.flags = DkQueueFlags_Graphics | DkQueueFlags_MediumPrio | (m_bZcull ? 0 : DkQueueFlags_DisableZcull);
    kQueue.commandMemorySize = 0x40000;
    kQueue.flushThreshold = 0x8000;
    m_hQueue = dkQueueCreate(&kQueue);
    if (!m_hQueue)
    {
        kError = "dkQueueCreate";
        return false;
    }
    m_kTimeline.Init(m_hQueue);
    Log("deko3d: render target compression %s, zcull %s", m_bCompress ? "on" : "off", m_bZcull ? "on" : "off");
    m_bBarrierAll = getenv("VIBLIVION_DK_BARRIER_ALL") && atoi(getenv("VIBLIVION_DK_BARRIER_ALL"));
    m_bDiagDepthClamp = getenv("VIBLIVION_DK_DEPTHCLAMP") && atoi(getenv("VIBLIVION_DK_DEPTHCLAMP"));
    if (const char* p = getenv("VIBLIVION_DK_MAXLOD"))
        m_fDiagMaxLod = std::max(0.0f, (float)atof(p));
    if (const char* p = getenv("VIBLIVION_DK_NOCACHE"))
        m_uiDiagNoCache = (uint32_t)strtoul(p, nullptr, 0);
    if (const char* p = getenv("VIBLIVION_DK_SHADERBLIT"))
        m_iShaderBlit = atoi(p) ? 1 : 0;
    TraceInit();
    if (m_bBarrierAll || m_bDiagDepthClamp || m_fDiagMaxLod >= 0.0f || m_uiDiagNoCache || m_iShaderBlit != 2)
        Log("deko3d: diagnostics: barrier all %d, depth clamp %d, max LOD %.2f, no cache 0x%x, shader blit %d",
            (int)m_bBarrierAll, (int)m_bDiagDepthClamp, m_fDiagMaxLod, m_uiDiagNoCache, m_iShaderBlit);

    Limits k = GetConfiguredLimits();
    uint32_t uiBlockMB = k.heapBlockMB ? k.heapBlockMB : 16;
    uint64_t uiKeep = (uint64_t)(k.heapKeepMB ? k.heapKeepMB : 64) << 20;
    uint32_t uiStaging = k.stagingMB ? k.stagingMB : 16, uiStagingMax = std::max(uiStaging, k.stagingMaxMB);
    uint32_t uiRing = k.uploadRingMB ? k.uploadRingMB : 4, uiRingMax = std::max(uiRing, k.uploadRingMaxMB);
    const uint32_t kCpu = DkMemBlockFlags_CpuUncached | DkMemBlockFlags_GpuCached;
    m_kImageHeap.Init(m_hDevice, DkMemBlockFlags_GpuCached | DkMemBlockFlags_Image, uiBlockMB << 20, uiKeep, "image");
    // Read once by the GPU: GPU-cached measured no faster.
    const uint32_t kCpuNoL2 = DkMemBlockFlags_CpuUncached | DkMemBlockFlags_GpuUncached;
    m_kBufferHeap.Init(m_hDevice, kCpu, std::max(1u, uiBlockMB / 4) << 20, uiKeep / 4, "buffer");
    m_kDynHeap.Init(m_hDevice, kCpuNoL2, std::max(1u, uiBlockMB / 8) << 20, uiKeep / 8, "dynamic buffer");
    m_kCmdPool.Init(m_hDevice, &m_kTimeline, kCpu, 1u << 20, 4ull << 20, 64ull << 20, "command");
    m_kUploadCmdPool.Init(m_hDevice, &m_kTimeline, kCpu, 256u << 10, 1ull << 20, 16ull << 20, "upload command");
    m_kMainPool.Init(m_hDevice, &m_kTimeline, kCpuNoL2, std::max(1u, uiRing / 2) << 20, (uint64_t)uiRing << 20,
                     (uint64_t)uiRingMax << 20, "transient");
    m_kUploadPool.Init(m_hDevice, &m_kTimeline, kCpu, std::max(1u, uiStaging / 4) << 20, (uint64_t)uiStaging << 20,
                       (uint64_t)uiStagingMax << 20, "staging");

    std::string kShaderError;
    // Never under Data: in the emulator that is the real game folder.
    m_bShadersOk = m_kShaders.Init(m_hDevice, "romfs:/dksh.pack", "sdmc:/switch/oblivion/DkShaderCache",
                                   "sdmc:/switch/oblivion/DkShaderMisses",
                                   (uint64_t)(k.shaderCacheMB ? k.shaderCacheMB : 64) << 20, kShaderError);
    if (!m_bShadersOk)
        Log("deko3d: shader library: %s", kShaderError.c_str());

    DkCmdBufMaker kCmd;
    dkCmdBufMakerDefaults(&kCmd, m_hDevice);
    kCmd.cbAddMem = AddCmdMemory;
    kCmd.userData = &m_kMain;
    m_kMain.cmd = dkCmdBufCreate(&kCmd);
    kCmd.userData = &m_kUpload;
    m_kUpload.cmd = dkCmdBufCreate(&kCmd);
    if (!m_kMain.cmd || !m_kUpload.cmd)
    {
        kError = "dkCmdBufCreate";
        return false;
    }
    if (!InitDrawResources(kError))
        return false;
    BeginMain();
    GpuTimeInit();
    ResetState();
    if (!CreateBackBuffer(kError))
        return false;
    m_kShaderWorker = std::thread([this] { ShaderWorkerMain(); });
    Log("deko3d: device created, back buffer %ux%u fmt %u, auto depth %s fmt %u, interval 0x%X, heap blocks %u MB",
        m_kParams.BackBufferWidth, m_kParams.BackBufferHeight, (unsigned)m_kParams.BackBufferFormat,
        m_kParams.EnableAutoDepthStencil ? "yes" : "no", (unsigned)m_kParams.AutoDepthStencilFormat,
        m_kParams.PresentationInterval, uiBlockMB);
    return true;
}

void DDevice::ShutdownGpu()
{
    if (!m_hDevice)
        return;
    {
        std::lock_guard<std::mutex> kLock(m_kShaderMutex);
        m_bShaderStop = true;
    }
    m_kShaderCv.notify_all();
    if (m_kShaderWorker.joinable())
        m_kShaderWorker.join();
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    if (m_hQueue && m_kMain.cmd)
        SubmitMain(true);
    if (m_hQueue)
        WaitQueueIdle();
    GpuTimeShutdown();
    DestroySwapchain();
    ReleaseBackBuffer();
    for (int i = 0; i < (int)kMaxRenderTargets; i++)
        if (m_apRT[i])
        {
            m_apRT[i]->Release();
            m_apRT[i] = 0;
        }
    if (m_pDS)
        m_pDS->Release();
    m_pDS = 0;
    m_kDummy2D.Destroy();
    m_kDummyCube.Destroy();
    m_kDummy3D.Destroy();
    m_kFsrMid.Destroy();
    m_kZcullDummy.Destroy();
    m_kBlitScratch.Destroy();
    for (auto& kv : m_kFVFDecls)
        kv.second->Release();
    m_kFVFDecls.clear();
    RunDeferred(true);
    if (m_bShadersOk)
        m_kShaders.Shutdown();
    m_bShadersOk = false;
    if (m_kMain.cmd)
        dkCmdBufDestroy(m_kMain.cmd);
    if (m_kUpload.cmd)
        dkCmdBufDestroy(m_kUpload.cmd);
    m_kMain.cmd = m_kUpload.cmd = nullptr;
    m_kDynHeap.Free(m_kFixed);
    m_kCmdPool.Shutdown();
    m_kUploadCmdPool.Shutdown();
    m_kMainPool.Shutdown();
    m_kUploadPool.Shutdown();
    m_kBufferHeap.Shutdown();
    m_kDynHeap.Shutdown();
    m_kImageHeap.Shutdown();
    if (m_hQueue)
    {
        std::lock_guard<std::mutex> kQueue(m_kQueueMutex);
        dkQueueDestroy(m_hQueue);
        m_hQueue = nullptr;
    }
    dkDeviceDestroy(m_hDevice);
    m_hDevice = nullptr;
}

// ---- submission ---------------------------------------------------------------------------------------------------

// The render thread is the last that drew (intro movies hand over).
void DDevice::MarkRenderThread()
{
    if (ThreadKey() == m_aRenderKey.load(std::memory_order_relaxed))
        return;
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    const uintptr_t uiOld = m_aRenderKey.load(std::memory_order_relaxed), uiNew = ThreadKey();
    m_uiRenderThreadChanges++;
    const int64_t iNow = NowNs();
    if (m_iRenderThreadLogs < 32 || iNow - m_iRenderThreadLogNs >= 1000000000)
    {
        m_iRenderThreadLogs++;
        m_iRenderThreadLogNs = iNow;
        Log("deko3d: render thread changed %lx -> %lx at %.3f s, present %llu (%u changes)", (unsigned long)uiOld,
            (unsigned long)uiNew, (double)iNow / 1e9, (unsigned long long)m_uiPresents, m_uiRenderThreadChanges);
    }
    m_aRenderKey.store(uiNew, std::memory_order_relaxed);
}

void DDevice::RecordRace()
{
    m_aRaces.fetch_add(1, std::memory_order_relaxed);
    const int64_t iNow = NowNs();
    int64_t iLast = m_aRaceLogNs.load(std::memory_order_relaxed);
    if (iNow - iLast < 1000000000 || !m_aRaceLogNs.compare_exchange_strong(iLast, iNow))
        return;
    Log("deko3d: thread %lx records into the main list while another holds the device lock (render thread %lx, %u "
        "so far)",
        (unsigned long)ThreadKey(), (unsigned long)m_aRenderKey.load(std::memory_order_relaxed),
        m_aRaces.load(std::memory_order_relaxed));
}

bool DDevice::IsRenderThread() const { return ThreadKey() == m_aRenderKey.load(std::memory_order_relaxed); }

void DDevice::BeginMain()
{
    m_kMain.serial = m_kMain.poolSerial = m_kTimeline.Begin();
    m_kMain.gpfifo = m_kMain.bytes = 0;
    dkCmdBufClear(m_kMain.cmd);
    AddCmdMemory(&m_kMain, m_kMain.cmd, 0);  // the old slice may be in flight
    DkCmdBuf c = m_kMain.cmd;
    dkCmdBufBindImageDescriptorSet(c, m_uiFixedGpu + m_uiImageDescOff, kMaxImageDescriptors);
    dkCmdBufBindSamplerDescriptorSet(c, m_uiFixedGpu + m_uiSamplerDescOff, kMaxSamplerDescriptors);
    DkBufExtents akUbo[4] = {{m_uiFixedGpu + m_uiVSConstOff, m_uiVSConstSize},
                             {m_uiFixedGpu + m_uiPSConstOff, m_uiPSConstSize},
                             {m_uiFixedGpu + m_uiRSOff, m_uiRSSize},
                             {m_uiFixedGpu + m_uiFFOff, m_uiFFSize}};
    dkCmdBufBindUniformBuffers(c, DkStage_Vertex, 0, akUbo, 4);
    dkCmdBufBindUniformBuffers(c, DkStage_Fragment, 0, akUbo, 4);
    m_bEmitAll = true;
    m_bRTDirty = m_bStateDirty = m_bViewportDirty = true;
    m_bInTransfer = false;
    // The previous list's draws may still read what a copy here overwrites.
    m_bDrawnSinceBarrier = true;
    m_apBoundShader[0] = m_apBoundShader[1] = nullptr;
    m_auiBoundTexValid[0] = m_auiBoundTexValid[1] = 0;
    m_uiBoundAttribCount = ~0u;
    m_uiBoundVBValid = 0;
    m_uiBoundIB = DK_GPU_ADDR_INVALID;
    m_uiGpuEvents |= GPU_EV_LIST;
    if (m_pGpuTime)
        GpuMark(GPU_LIST_START);
}

uint64_t DDevice::SubmitMain(bool bWait, int iPresentSlot, DkSwapchain hSwapchain)
{
    // Held until the next list has its serial: uploads are tagged with it.
    std::unique_lock<std::mutex> kUpload(m_kUploadMutex);
    const int iCause = iPresentSlot >= 0 ? KICK_PRESENT : bWait ? KICK_WAIT : m_eNextKick;
    m_eNextKick = KICK_OTHER;
    if (m_uiUploadSerial)
        SubmitUploadLocked(false);
    // A list may end in copies the next one's draws read.
    if (m_bInTransfer)
        EnterDraw();
    else if (m_bBufferCopied)
        FullBarrier(m_kMain.cmd, DkInvalidateFlags_L2Cache);
    m_bBufferCopied = false;
    if (m_pGpuTime)
        GpuMark(GPU_LIST_END);
    uint64_t uiSerial = m_kMain.serial;
    m_uiListEntriesMax = std::max(m_uiListEntriesMax, m_kMain.gpfifo);
    m_aKicks[iCause].fetch_add(1, std::memory_order_relaxed);
    DkCmdList hList = dkCmdBufFinishList(m_kMain.cmd);
    {
        std::lock_guard<std::mutex> kQueue(m_kQueueMutex);
        m_kTimeline.Submit(uiSerial, hList, m_kMain.gpfifo, m_kMain.bytes);
        if (iPresentSlot >= 0)
            dkQueuePresentImage(m_hQueue, hSwapchain, iPresentSlot);
    }
    g_aStatPasses.fetch_add(1, std::memory_order_relaxed);
    BeginMain();
    kUpload.unlock();
    if (bWait)
    {
        int64_t t0 = NowNs();
        m_kTimeline.Wait(uiSerial);
        int64_t dt = NowNs() - t0;
        g_aStatFenceNs += dt;
        g_aTotalFenceNs += dt;
    }
    RunDeferred(false);
    return uiSerial;
}

DkCmdBuf DDevice::BeginUpload()
{
    if (m_uiUploadSerial && (m_kUpload.gpfifo >= kMaxListEntries || m_kUpload.bytes >= kMaxListBytes))
        SubmitUploadLocked();
    if (!m_uiUploadSerial)
    {
        m_uiUploadSerial = m_kTimeline.Begin();
        // Tagged with the main list's serial: this batch's own is newer.
        // Before the first main list its own: serial 0 reads as done.
        m_kUpload.serial = m_kMain.serial ? m_kMain.serial : m_uiUploadSerial;
        m_kUpload.poolSerial = m_uiUploadSerial;
        m_kUpload.gpfifo = m_kUpload.bytes = 0;
        dkCmdBufClear(m_kUpload.cmd);
        AddCmdMemory(&m_kUpload, m_kUpload.cmd, 0);
        // Draws of earlier lists may still read buffers these copies overwrite.
        FullBarrier(m_kUpload.cmd, 0);
    }
    return m_kUpload.cmd;
}

void DDevice::SubmitUploadLocked(bool bKick)
{
    if (!m_uiUploadSerial)
        return;
    // The next list samples these: finish copies, invalidate texture caches.
    dkCmdBufBarrier(m_kUpload.cmd, DkBarrier_Full,
                    DkInvalidateFlags_Image | DkInvalidateFlags_Descriptors |
                        (m_bUploadBufferCopied ? DkInvalidateFlags_L2Cache : 0));
    m_bUploadBufferCopied = false;
    DkCmdList hList = dkCmdBufFinishList(m_kUpload.cmd);
    {
        std::lock_guard<std::mutex> kQueue(m_kQueueMutex);
        m_kTimeline.Submit(m_uiUploadSerial, hList, m_kUpload.gpfifo, m_kUpload.bytes, bKick);
    }
    m_aKicks[bKick ? KICK_UPLOAD : KICK_UPLOAD_SHARED].fetch_add(1, std::memory_order_relaxed);
    m_uiUploadSerial = 0;
}

void DDevice::WaitQueueIdle()
{
    std::lock_guard<std::mutex> kQueue(m_kQueueMutex);
    dkQueueWaitIdle(m_hQueue);
}

void DDevice::EnterTransfer()
{
    if (m_bInTransfer)
        return;
    if (m_bDrawnSinceBarrier)
        FullBarrier(Main(), 0);
    m_bDrawnSinceBarrier = false;
    m_bInTransfer = true;
    m_uiGpuEvents |= GPU_EV_COPY;
}

void DDevice::EnterDraw()
{
    if (!m_bInTransfer)
        return;
    FullBarrier(Main(), DkInvalidateFlags_Image | DkInvalidateFlags_Descriptors |
                            (m_bBufferCopied ? DkInvalidateFlags_L2Cache : 0));
    m_bBufferCopied = false;
    m_bInTransfer = false;
}

bool DDevice::MainAlloc(uint32_t uiSize, uint32_t uiAlign, Slice& kOut)
{
    if (m_kMainPool.Alloc(uiSize, uiAlign, m_kMain.serial, kOut))
        return true;
    m_uiStatAllocWaits++;
    SubmitMain(true);
    return m_kMainPool.Alloc(uiSize, uiAlign, m_kMain.serial, kOut, true);
}

void DDevice::DeferFree(uint64_t uiSerial, MemHeap* pHeap, const MemAlloc& kMem, uint32_t uiImageId)
{
    if (!m_hDevice)
        return;  // after ShutdownForExit: the heaps are gone
    std::lock_guard<std::mutex> kLock(m_kDeferMutex);
    m_kDeferred.push_back({uiSerial, pHeap, kMem, uiImageId});
}

void DDevice::RunDeferred(bool bAll)
{
    std::vector<Deferred> kRun;
    {
        std::lock_guard<std::mutex> kLock(m_kDeferMutex);
        size_t n = 0;
        for (Deferred& d : m_kDeferred)
            if (bAll || m_kTimeline.IsDone(d.serial))
                kRun.push_back(d);
            else
                m_kDeferred[n++] = d;
        m_kDeferred.resize(n);
    }
    for (Deferred& d : kRun)
    {
        if (d.heap)
            d.heap->Free(d.mem);
        if (d.imageId)
        {
            std::lock_guard<std::mutex> kLock(m_kIdMutex);
            m_kFreeImageIds.push_back(d.imageId);
        }
    }
    size_t n = 0;
    for (QueryRelease& r : m_kQueryReleases)
        if (bAll || m_kTimeline.IsDone(r.serial))
            m_kFreeQuerySlots.push_back(r.slot);
        else
            m_kQueryReleases[n++] = r;
    m_kQueryReleases.resize(n);
}

// ---- back buffer and swapchain ------------------------------------------------------------------------------------

static void DropDeviceRef(TexStorage& s)
{
    if (s.holdsDeviceRef)
    {
        s.holdsDeviceRef = false;
        s.device->Release();
    }
}

bool DDevice::CreateBackBuffer(std::string& kError)
{
    D3DFORMAT eFormat = GetBackBufferFormat() ? (D3DFORMAT)GetBackBufferFormat() : m_kParams.BackBufferFormat;
    if (!GetFormatInfo(eFormat).render)
        eFormat = D3DFMT_X8R8G8B8;
    Surface* p = 0;
    if (FAILED(CreateStandaloneSurface(m_kParams.BackBufferWidth, m_kParams.BackBufferHeight, eFormat, D3DPOOL_DEFAULT,
                                       D3DUSAGE_RENDERTARGET, &p, m_kParams.MultiSampleType)))
    {
        kError = "back buffer";
        return false;
    }
    m_pBackBuffer = static_cast<DSurface*>(p);
    DropDeviceRef(*m_pBackBuffer->m_pStorage);
    if (m_kParams.EnableAutoDepthStencil)
    {
        p = 0;
        if (FAILED(CreateStandaloneSurface(m_kParams.BackBufferWidth, m_kParams.BackBufferHeight,
                                           m_kParams.AutoDepthStencilFormat, D3DPOOL_DEFAULT, D3DUSAGE_DEPTHSTENCIL, &p,
                                           m_kParams.MultiSampleType)))
        {
            kError = "auto depth-stencil";
            return false;
        }
        m_pAutoDepth = static_cast<DSurface*>(p);
        DropDeviceRef(*m_pAutoDepth->m_pStorage);
    }
    if (m_pBackBuffer->m_pStorage->ms)
    {
        p = 0;
        if (FAILED(CreateStandaloneSurface(m_kParams.BackBufferWidth, m_kParams.BackBufferHeight, eFormat,
                                           D3DPOOL_DEFAULT, D3DUSAGE_RENDERTARGET, &p)))
        {
            kError = "single-sample back buffer";
            return false;
        }
        m_pBackBuffer1x = static_cast<DSurface*>(p);
        DropDeviceRef(*m_pBackBuffer1x->m_pStorage);
        p = 0;
        if (m_pAutoDepth && FAILED(CreateStandaloneSurface(m_kParams.BackBufferWidth, m_kParams.BackBufferHeight,
                                                           m_kParams.AutoDepthStencilFormat, D3DPOOL_DEFAULT,
                                                           D3DUSAGE_DEPTHSTENCIL, &p)))
        {
            kError = "single-sample auto depth-stencil";
            return false;
        }
        m_pAutoDepth1x = static_cast<DSurface*>(p);
        if (m_pAutoDepth1x)
            DropDeviceRef(*m_pAutoDepth1x->m_pStorage);
    }
    SetRenderTarget(0, m_pBackBuffer);
    for (uint32_t i = 1; i < kMaxRenderTargets; i++)
        SetRenderTarget(i, 0);
    SetDepthStencilSurface(m_pAutoDepth);
    // D3D9 drivers start cleared in practice.
    Clear(0, 0, D3DCLEAR_TARGET | (m_pAutoDepth ? D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL : 0), 0xFF000000, 1.0f, 0);
    return true;
}

void DDevice::ReleaseBackBuffer()
{
    if (m_bBackBufferSingle)
        SwapBackBufferSamples();
    for (DSurface** pp : {&m_pBackBuffer, &m_pAutoDepth, &m_pBackBuffer1x, &m_pAutoDepth1x})
        if (*pp)
        {
            (*pp)->Release();
            *pp = 0;
        }
}

void DDevice::SwapBackBufferSamples()
{
    auto Swap = [](DSurface* a, DSurface* b) {
        TexStorage& s = *a->m_pStorage;
        TexStorage& t = *b->m_pStorage;
        std::swap(s.image, t.image);
        std::swap(s.mem, t.mem);
        std::swap(s.imageId, t.imageId);
        std::swap(s.ms, t.ms);
        t.lastUse = s.lastUse.exchange(t.lastUse);
    };
    Swap(m_pBackBuffer, m_pBackBuffer1x);
    if (m_pAutoDepth1x)
        Swap(m_pAutoDepth, m_pAutoDepth1x);
    m_bBackBufferSingle = !m_bBackBufferSingle;
    m_bRTDirty = true;
}

bool DDevice::CreateSwapchain()
{
    uint32_t w, h;
    CurrentDisplaySize(w, h);
    DkImageLayoutMaker kMaker;
    dkImageLayoutMakerDefaults(&kMaker, m_hDevice);
    kMaker.flags = DkImageFlags_UsageRender | DkImageFlags_UsagePresent | DkImageFlags_Usage2DEngine;
    kMaker.format = DkImageFormat_RGBA8_Unorm;
    kMaker.dimensions[0] = w;
    kMaker.dimensions[1] = h;
    DkImageLayout kLayout;
    dkImageLayoutInitialize(&kLayout, &kMaker);
    const DkImage* apImages[kSwapImages];
    for (uint32_t i = 0; i < kSwapImages; i++)
    {
        if (!m_kImageHeap.Alloc((uint32_t)dkImageLayoutGetSize(&kLayout), dkImageLayoutGetAlignment(&kLayout),
                                m_akSwapMem[i]))
        {
            Log("deko3d: no memory for the swapchain");
            for (uint32_t j = 0; j < i; j++)
                m_kImageHeap.Free(m_akSwapMem[j]);
            return false;
        }
        dkImageInitialize(&m_akSwapImages[i], &kLayout, m_akSwapMem[i].mem, m_akSwapMem[i].offset);
        apImages[i] = &m_akSwapImages[i];
    }
    port::nx::ClaimDefaultWindow();
    DkSwapchainMaker kSwap;
    dkSwapchainMakerDefaults(&kSwap, m_hDevice, port::nx::DefaultWindow(), apImages, kSwapImages);
    m_hSwapchain = dkSwapchainCreate(&kSwap);
    if (!m_hSwapchain)
    {
        Log("deko3d: dkSwapchainCreate failed");
        for (uint32_t i = 0; i < kSwapImages; i++)
            m_kImageHeap.Free(m_akSwapMem[i]);
        return false;
    }
    m_uiSwapW = w;
    m_uiSwapH = h;
    m_bSwapDocked = port::nx::IsDocked();
    m_uiVSyncSerial = ~0u;
    Log("deko3d: swapchain %ux%u (%s)", w, h, m_bSwapDocked ? "docked" : "handheld");
    return true;
}

void DDevice::DestroySwapchain()
{
    if (!m_hSwapchain)
        return;
    WaitQueueIdle();
    dkSwapchainDestroy(m_hSwapchain);
    m_hSwapchain = nullptr;
    for (uint32_t i = 0; i < kSwapImages; i++)
        m_kImageHeap.Free(m_akSwapMem[i]);
}

void DDevice::LogMemory(const char* pWhy)
{
    Log("deko3d: memory (%s): images %llu/%llu MB, buffers %llu/%llu MB, command %llu MB, transient %llu MB, "
        "staging %llu MB, texture CPU copies %lld MB",
        pWhy, (unsigned long long)(m_kImageHeap.Used() >> 20), (unsigned long long)(m_kImageHeap.Reserved() >> 20),
        (unsigned long long)(m_kBufferHeap.Used() >> 20), (unsigned long long)(m_kBufferHeap.Reserved() >> 20),
        (unsigned long long)((m_kCmdPool.Reserved() + m_kUploadCmdPool.Reserved()) >> 20),
        (unsigned long long)(m_kMainPool.Reserved() >> 20), (unsigned long long)(m_kUploadPool.Reserved() >> 20),
        (long long)(m_aTexCpuBytes.load() >> 20));
}

UINT DDevice::GetAvailableTextureMem()
{
    uint64_t uiUsed = m_kImageHeap.Reserved() + m_kBufferHeap.Reserved();
    uint64_t uiBudget = 2048ull << 20;
    return (UINT)(uiUsed < uiBudget ? uiBudget - uiUsed : 64ull << 20);
}

HRESULT DDevice::GetDeviceCaps(D3DCAPS9* pCaps) { return m_pInstance->GetDeviceCaps(0, D3DDEVTYPE_HAL, pCaps); }

HRESULT DDevice::GetDisplayMode(UINT, D3DDISPLAYMODE* pMode) { return m_pInstance->GetAdapterDisplayMode(0, pMode); }

HRESULT DDevice::GetBackBuffer(UINT iSwapChain, UINT iBackBuffer, D3DBACKBUFFER_TYPE, Surface** pp)
{
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    if (iSwapChain || iBackBuffer || !pp || !m_pBackBuffer)
        return D3DERR_INVALIDCALL;
    m_pBackBuffer->AddRef();
    *pp = m_pBackBuffer;
    return D3D_OK;
}

void DDevice::SetGammaRamp(UINT iSwapChain, DWORD, const D3DGAMMARAMP* pRamp)
{
    if (iSwapChain || !pRamp)
        return;
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    bool bId = true;
    for (uint32_t i = 0; i < 256 && bId; i++)
    {
        uint16_t kId = (uint16_t)(i * 257);
        bId = pRamp->red[i] == kId && pRamp->green[i] == kId && pRamp->blue[i] == kId;
    }
    if (bId != m_bGammaIdentity && m_uiGammaLogs < 8)
    {
        m_uiGammaLogs++;
        int iMax = 0;
        for (uint32_t i = 0; i < 256; i++)
            iMax = std::max({iMax, abs((int)pRamp->red[i] - (int)(i * 257)), abs((int)pRamp->green[i] - (int)(i * 257)),
                             abs((int)pRamp->blue[i] - (int)(i * 257))});
        Log("deko3d: gamma ramp %s (largest step from identity %d of 65535), Present %s", bId ? "identity" : "set",
            iMax, bId ? "copies" : "runs the gamma pass");
    }
    m_bGammaIdentity = bId;
    m_kGammaRamp = *pRamp;
}

HRESULT DDevice::Present(const RECT*, const RECT*, HWND, const RGNDATA*)
{
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    MarkRenderThread();
    if (m_bTraceArmed)
        TracePresent();
    if (m_bDumpArmed)
        DumpPresent();
    int64_t tStart = NowNs();
    if (const char* pShot = TakeScreenshotRequest())
    {
        HRESULT hr = SaveSurfaceToFile(pShot, m_pBackBuffer);
        Log("RHI: screenshot %s: %s (0x%08X)", pShot, SUCCEEDED(hr) ? "written" : "FAILED", (unsigned)hr);
    }
    // Frame first: it runs while the next swapchain image is on screen.
    m_eNextKick = KICK_FRAME;
    uint64_t uiFrameSerial = SubmitMain(false);
    if (!m_hSwapchain || port::nx::IsDocked() != m_bSwapDocked)
    {
        DestroySwapchain();
        CreateSwapchain();
    }
    uint32_t uiSerial = 0;
    int iVSync = GetVSync(&uiSerial);
    if (m_hSwapchain && uiSerial != m_uiVSyncSerial)
    {
        uint32_t uiInterval = iVSync > 0                                                        ? 1
                              : iVSync == 0                                                     ? 0
                              : m_kParams.PresentationInterval == D3DPRESENT_INTERVAL_IMMEDIATE ? 0
                                                                                                : 1;
        dkSwapchainSetSwapInterval(m_hSwapchain, uiInterval);
        m_uiVSyncSerial = uiSerial;
    }
    if (m_hSwapchain && m_pBackBuffer && m_pBackBuffer->m_pStorage->hasImage)
    {
        int iSlot;
        int64_t tAcquire = NowNs();
        {
            std::lock_guard<std::mutex> kQueue(m_kQueueMutex);
            iSlot = dkQueueAcquireImage(m_hQueue, m_hSwapchain);  // blocks for vsync
        }
        m_iStatAcquireNs += NowNs() - tAcquire;
        if (m_pGpuTime)
            GpuMark(GPU_PASS, m_bGammaIdentity ? "present blit" : "present gamma");
        DkCmdBuf c = Main();
        TexStorage& kBack = *m_pBackBuffer->m_pStorage;
        kBack.Touch(m_kMain.serial);
        uint32_t uiDstW = m_uiSwapW, uiDstH = m_uiSwapH;
        if ((uint64_t)kBack.width * m_uiSwapH > (uint64_t)kBack.height * m_uiSwapW)
            uiDstH = std::max(1u, (uint32_t)((uint64_t)m_uiSwapW * kBack.height / kBack.width));
        else
            uiDstW = std::max(1u, (uint32_t)((uint64_t)m_uiSwapH * kBack.width / kBack.height));
        DkImageView kDst;
        dkImageViewDefaults(&kDst, &m_akSwapImages[iSlot]);
        if (uiDstW != m_uiSwapW || uiDstH != m_uiSwapH)
        {
            const DkImageView* pDst = &kDst;
            dkCmdBufBindRenderTargets(c, &pDst, 1, nullptr);
            EmitScissor({0, 0, m_uiSwapW, m_uiSwapH});
            dkCmdBufClearColorFloat(c, 0, DkColorMask_RGBA, 0.0f, 0.0f, 0.0f, 1.0f);
            m_bDrawnSinceBarrier = true;
            m_bRTDirty = m_bStateDirty = true;
        }
        DkImageRect kDstRect = {(m_uiSwapW - uiDstW) / 2, (m_uiSwapH - uiDstH) / 2, 0, uiDstW, uiDstH, 1};
        DkImageRect kBackRect = {0, 0, 0, kBack.width, kBack.height, 1};
        const bool bScaled = uiDstW != kBack.width || uiDstH != kBack.height;
        TexStorage& kRead = ResolveForRead(kBack);
        if (m_bGammaIdentity || !PresentGamma(kRead, kDst, kDstRect))
        {
            EnterTransfer();
            DkImageView kSrc;
            kRead.SubView(0, kSrc);
            DiagBarrier(c);
            dkCmdBufBlitImage(c, &kSrc, &kBackRect, &kDst, &kDstRect,
                              bScaled && kBack.fmt->filter ? DkBlitFlag_FilterLinear : DkBlitFlag_FilterNearest, 0);
        }
        FullBarrier(c, 0);
        m_bInTransfer = false;
        int64_t tPresent = NowNs();
        uiFrameSerial = SubmitMain(false, iSlot, m_hSwapchain);
        g_aStatPresentNs += NowNs() - tPresent;
    }
    if (m_bBackBufferSingle)
        SwapBackBufferSamples();  // the next frame's scene is multisampled again
    Limits kLimits = GetConfiguredLimits();
    uint32_t uiDepth = std::min<uint32_t>(std::max<uint32_t>(kLimits.queueDepth ? kLimits.queueDepth : 2, 1), 7);
    m_auiFrameSerials[m_uiPresents % 8] = uiFrameSerial;
    if (m_uiPresents >= uiDepth)
    {
        int64_t t0 = NowNs();
        m_kTimeline.Wait(m_auiFrameSerials[(m_uiPresents - uiDepth) % 8]);
        int64_t dt = NowNs() - t0;
        g_aStatFenceNs += dt;
        g_aTotalFenceNs += dt;
    }
    m_uiPresents++;
    {
        const uint32_t uiKicks = KickTotal(), n = uiKicks - m_uiFrameKicks0;
        m_uiFrameKicks0 = uiKicks;
        m_uiFrameUploads0 = UploadTotal();
        m_uiKickMaxFrame = std::max(m_uiKickMaxFrame, n);
        m_auiKickHist[n ? std::min(n, 4u) - 1 : 0]++;
    }
    if (m_pGpuTime)
        GpuTimeFrameEnd(uiFrameSerial);
    RunDeferred(false);
    if ((m_uiPresents & 63) == 0)
    {
        m_kMainPool.Trim();
        m_kCmdPool.Trim();
        std::lock_guard<std::mutex> kUpload(m_kUploadMutex);
        m_kUploadPool.Trim();
        m_kUploadCmdPool.Trim();
    }
    g_aStatDraws += m_uiFrameDraws;
    g_aStatFrames++;
    g_aTotalPresents++;
    g_aStatDeviceBytes = m_kImageHeap.Reserved() + m_kBufferHeap.Reserved() + m_kCmdPool.Reserved() +
                         m_kUploadCmdPool.Reserved() + m_kMainPool.Reserved() + m_kUploadPool.Reserved();
    // Normal play writes nothing on a timer.
    const bool bReports = FpsUnlock::QShowStats() || m_pGpuTime;
    if (bReports && m_uiPresents % 5000 == 0)
        LogMemory("periodic");
    // One Log call: one block for the log writer.
    if (m_uiPresents <= 3 || (bReports && m_uiPresents % 1000 == 0))
    {
        uint64_t uiFrames = std::max<uint64_t>(m_uiPresents - m_uiStatSincePresent, 1);
        std::string kOut;
        char ac[512];
        snprintf(ac, sizeof(ac),
                 "deko3d: present #%llu (%u draws this frame, %llu total, %.2f ms in Present)\n"
                 "deko3d: skipped draws: no decl %u, no VS %u, no PS %u, empty %u, bad args %u\n"
                 "deko3d: per frame: %.1f constant pushes, %.1f KB constants, %.2f transient-full waits, %.2f "
                 "readbacks, %.2f ms acquiring the swapchain image; gamma ramp %s",
                 (unsigned long long)m_uiPresents, m_uiFrameDraws, (unsigned long long)m_uiDraws,
                 (NowNs() - tStart) / 1e6, m_auiSkips[SKIP_DECL], m_auiSkips[SKIP_VS], m_auiSkips[SKIP_PS],
                 m_auiSkips[SKIP_EMPTY], m_auiSkips[SKIP_ARGS],
                 (double)(g_uiStatConstPushes - m_uiStatConstPushes0) / uiFrames,
                 (double)(g_uiStatConstBytes - m_uiStatConstBytes0) / 1024.0 / uiFrames,
                 (double)m_uiStatAllocWaits / uiFrames, (double)m_uiStatReadbacks / uiFrames,
                 m_iStatAcquireNs / 1e6 / uiFrames, m_bGammaIdentity ? "identity" : "applied");
        kOut += ac;
        memset(m_auiSkips, 0, sizeof(m_auiSkips));
        if (m_uiDiagKill)
        {
            snprintf(ac, sizeof(ac), "\ndeko3d: diagnostics: %llu draws killed so far",
                     (unsigned long long)m_uiDiagKilled);
            kOut += ac;
        }
        if (m_aRaces.load(std::memory_order_relaxed))
        {
            snprintf(ac, sizeof(ac), "\ndeko3d: %u recordings raced the device lock so far",
                     m_aRaces.load(std::memory_order_relaxed));
            kOut += ac;
        }
        {
            uint32_t a[KICK_CAUSES];
            for (int i = 0; i < KICK_CAUSES; i++)
            {
                const uint32_t v = m_aKicks[i].load(std::memory_order_relaxed);
                a[i] = v - m_auiKicks0[i];
                m_auiKicks0[i] = v;
            }
            const double f = 1.0 / uiFrames;
            uint32_t uiSum = 0;
            for (int i = 0; i < KICK_UPLOAD_SHARED; i++)
                uiSum += a[i];
            snprintf(ac, sizeof(ac),
                     "\ndeko3d: kickoffs per frame %.2f (max %u; frames with 1/2/3/4+: %u/%u/%u/%u): frame %.2f, "
                     "present %.2f, split %.2f, wait %.2f, query %.2f, other %.2f, upload alone %.2f; upload batches "
                     "in a main kickoff %.2f; longest main list %u GPFIFO entries",
                     uiSum * f, m_uiKickMaxFrame, m_auiKickHist[0], m_auiKickHist[1], m_auiKickHist[2],
                     m_auiKickHist[3], a[KICK_FRAME] * f, a[KICK_PRESENT] * f, a[KICK_SPLIT] * f, a[KICK_WAIT] * f,
                     a[KICK_QUERY] * f, a[KICK_OTHER] * f, a[KICK_UPLOAD] * f, a[KICK_UPLOAD_SHARED] * f,
                     m_uiListEntriesMax);
            kOut += ac;
            m_uiKickMaxFrame = m_uiListEntriesMax = 0;
            memset(m_auiKickHist, 0, sizeof(m_auiKickHist));
        }
        if (m_pGpuTime && m_uiPresents > 3)
        {
            kOut += '\n';
            GpuTimeReport(kOut);
        }
        Log("%s", kOut.c_str());
        m_uiStatSincePresent = m_uiPresents;
        m_uiStatConstPushes0 = g_uiStatConstPushes;
        m_uiStatConstBytes0 = g_uiStatConstBytes;
        m_uiStatAllocWaits = m_uiStatReadbacks = 0;
        m_iStatAcquireNs = 0;
    }
    m_uiFrameDraws = 0;
    return D3D_OK;
}

HRESULT DDevice::Reset(D3DPRESENT_PARAMETERS* pParams)
{
    if (!pParams)
        return D3DERR_INVALIDCALL;
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    MarkRenderThread();
    SubmitMain(true);
    WaitQueueIdle();
    Log("deko3d: Reset to %ux%u", pParams->BackBufferWidth, pParams->BackBufferHeight);
    for (uint32_t i = 0; i < kMaxRenderTargets; i++)
        if (m_apRT[i])
        {
            m_apRT[i]->Release();
            m_apRT[i] = 0;
        }
    if (m_pDS)
        m_pDS->Release();
    m_pDS = 0;
    ReleaseBackBuffer();
    m_kParams = *pParams;
    if (!m_kParams.BackBufferWidth || !m_kParams.BackBufferHeight)
        CurrentDisplaySize(m_kParams.BackBufferWidth, m_kParams.BackBufferHeight);
    if (m_kParams.BackBufferFormat == D3DFMT_UNKNOWN)
        m_kParams.BackBufferFormat = D3DFMT_X8R8G8B8;
    *pParams = m_kParams;
    ResetState();
    std::string kError;
    if (!CreateBackBuffer(kError))
    {
        Log("deko3d: Reset failed: %s", kError.c_str());
        return D3DERR_DEVICELOST;
    }
    m_uiVSyncSerial = ~0u;
    return D3D_OK;
}

// ---- render targets and clears ------------------------------------------------------------------------------------

HRESULT DDevice::SetRenderTarget(DWORD i, Surface* pRenderTarget)
{
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    MarkRenderThread();
    if (i >= kMaxRenderTargets || (i == 0 && !pRenderTarget))
        return D3DERR_INVALIDCALL;
    DSurface* p = static_cast<DSurface*>(pRenderTarget);
    if (p)
    {
        p->AddRef();
        if (!p->m_pStorage->hasImage)
            VIBLIVION_DK_LOG_ONCE("deko3d: SetRenderTarget with a surface that has no image");
    }
    if (m_apRT[i])
        m_apRT[i]->Release();
    if (m_apRT[i] != p)
    {
        m_bRTDirty = true;
        g_uiStageGen++;  // the feedback-loop check of the bound textures
    }
    m_apRT[i] = p;
    if (i == 0)
    {
        m_kViewport.X = m_kViewport.Y = 0;
        m_kViewport.Width = p->Width();
        m_kViewport.Height = p->Height();
        m_kViewport.MinZ = 0.0f;
        m_kViewport.MaxZ = 1.0f;
        m_kScissor = {0, 0, (LONG)p->Width(), (LONG)p->Height()};
        m_bViewportDirty = m_bStateDirty = m_bFFDirty = true;
    }
    m_bStateDirty = true;
    return D3D_OK;
}

HRESULT DDevice::GetRenderTarget(DWORD i, Surface** pp)
{
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    if (i >= kMaxRenderTargets || !pp)
        return D3DERR_INVALIDCALL;
    *pp = m_apRT[i];
    if (!*pp)
        return D3DERR_NOTFOUND;
    (*pp)->AddRef();
    return D3D_OK;
}

HRESULT DDevice::SetDepthStencilSurface(Surface* pNewZStencil)
{
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    DSurface* p = static_cast<DSurface*>(pNewZStencil);
    if (p)
        p->AddRef();
    if (m_pDS)
        m_pDS->Release();
    if (m_pDS != p)
    {
        m_bRTDirty = m_bStateDirty = true;
        g_uiStageGen++;
    }
    m_pDS = p;
    return D3D_OK;
}

HRESULT DDevice::GetDepthStencilSurface(Surface** pp)
{
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    if (!pp)
        return D3DERR_INVALIDCALL;
    *pp = m_pDS;
    if (!m_pDS)
        return D3DERR_NOTFOUND;
    m_pDS->AddRef();
    return D3D_OK;
}

void DDevice::BindRenderTargets()
{
    DkImageView akViews[kMaxRenderTargets], kDepth;
    const DkImageView* apViews[kMaxRenderTargets];
    uint32_t n = 0;
    for (uint32_t i = 0; i < kMaxRenderTargets; i++)
    {
        DSurface* p = m_apRT[i];
        if (!p || !p->m_pStorage->hasImage)
        {
            for (uint32_t j = i + 1; j < kMaxRenderTargets; j++)
                if (m_apRT[j])
                    VIBLIVION_DK_LOG_ONCE("deko3d: render targets after an empty slot are not bound");
            break;
        }
        p->m_pStorage->SubView(p->m_uiSub, akViews[n]);
        p->m_pStorage->Touch(m_kMain.serial);
        apViews[n] = &akViews[n];
        n++;
    }
    bool bDepth = m_pDS && m_pDS->m_pStorage->hasImage;
    if (bDepth && n && m_pDS->m_pStorage->ms != m_apRT[0]->m_pStorage->ms)
    {
        VIBLIVION_DK_LOG_ONCE("deko3d: depth surface not bound: its sample count differs from the render target's");
        bDepth = false;
    }
    if (bDepth)
    {
        m_pDS->m_pStorage->SubView(m_pDS->m_uiSub, kDepth);
        m_pDS->m_pStorage->Touch(m_kMain.serial);
    }
    if (m_pGpuTime)
        GpuMark(GPU_PASS);
    if (m_bZcullStale && bDepth && m_kZcullDummy.hasImage)
    {
        // A new depth target address invalidates zcull.
        DkImageView kDummy;
        m_kZcullDummy.SubView(0, kDummy);
        dkCmdBufBindRenderTargets(Main(), nullptr, 0, &kDummy);
        m_bZcullStale = false;
    }
    dkCmdBufBarrier(Main(), DkBarrier_Fragments, DkInvalidateFlags_Image);  // old targets may be sampled
    m_uiGpuEvents |= GPU_EV_BARRIER;
    dkCmdBufBindRenderTargets(Main(), apViews, n, bDepth ? &kDepth : nullptr);
    BindSamples(Main(), n ? m_apRT[0]->m_pStorage->ms : bDepth ? m_pDS->m_pStorage->ms : DkMsMode_1x);
    if (m_bDepth1xClear && m_bBackBufferSingle && bDepth && m_pAutoDepth &&
        m_pDS->m_pStorage == m_pAutoDepth->m_pStorage)
    {
        EmitScissor({0, 0, m_pDS->Width(), m_pDS->Height()});
        dkCmdBufClearDepthStencil(Main(), true, 1.0f, 0xFF, 0);
        m_bDepth1xClear = false;
        m_bStateDirty = true;
    }
    m_bRTDirty = false;
    if (m_pTrace)
        TraceTargets("bind");
}

void DDevice::BindSamples(DkCmdBuf c, DkMsMode eMode)
{
    if (eMode == m_eBoundMs)
        return;
    DkMultisampleState k;
    dkMultisampleStateDefaults(&k);
    k.mode = eMode;
    dkMultisampleStateSetLocations(&k, nullptr, 0);
    dkCmdBufBindMultisampleState(c, &k);
    m_eBoundMs = eMode;
}

void DDevice::EmitScissor(const DkScissor& kSc)
{
    if (!m_bEmitAll && !memcmp(&kSc, &m_kLastScissor, sizeof(kSc)))
        return;
    dkCmdBufSetScissors(Main(), 0, &kSc, 1);
    m_kLastScissor = kSc;
}

HRESULT DDevice::Clear(DWORD Count, const D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z, DWORD Stencil)
{
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    CheckListLength();
    MarkRenderThread();
    bool bColor = (Flags & D3DCLEAR_TARGET) && m_apRT[0] && m_apRT[0]->m_pStorage->hasImage;
    bool bDS = m_pDS && m_pDS->m_pStorage->hasImage;
    bool bZ = (Flags & D3DCLEAR_ZBUFFER) && bDS;
    bool bS = (Flags & D3DCLEAR_STENCIL) && bDS && m_pDS->m_pStorage->fmt->stencil;
    if (m_pTrace)
        Trace("C flags %lx color %08lx z %g s %lu rects %lu%s", (unsigned long)Flags, (unsigned long)Color, Z,
              (unsigned long)Stencil, (unsigned long)Count, m_bRTDirty ? " (targets pending)" : "");
    if (!bColor && !bZ && !bS)
        return D3D_OK;
    EnterDraw();
    if (m_bRTDirty)
        BindRenderTargets();
    m_uiGpuEvents |= GPU_EV_CLEAR;
    uint32_t w = ~0u, h = ~0u;
    uint32_t uiTargets = 0;
    for (uint32_t i = 0; i < kMaxRenderTargets && m_apRT[i] && m_apRT[i]->m_pStorage->hasImage; i++)
    {
        w = std::min(w, m_apRT[i]->Width());
        h = std::min(h, m_apRT[i]->Height());
        uiTargets++;
    }
    if (bDS)
    {
        w = std::min(w, m_pDS->Width());
        h = std::min(h, m_pDS->Height());
    }
    LONG x0 = (LONG)m_kViewport.X, y0 = (LONG)m_kViewport.Y;
    LONG x1 = x0 + (LONG)m_kViewport.Width, y1 = y0 + (LONG)m_kViewport.Height;
    if (m_adwRS[D3DRS_SCISSORTESTENABLE])
    {
        x0 = std::max(x0, m_kScissor.left);
        y0 = std::max(y0, m_kScissor.top);
        x1 = std::min(x1, m_kScissor.right);
        y1 = std::min(y1, m_kScissor.bottom);
    }
    x0 = std::max<LONG>(x0, 0);
    y0 = std::max<LONG>(y0, 0);
    x1 = std::min(x1, (LONG)w);
    y1 = std::min(y1, (LONG)h);
    float afColor[4];
    ColorToFloat(Color, afColor);
    float fZ = Z < 0.0f ? 0.0f : (Z > 1.0f ? 1.0f : Z);
    auto ClearRect = [&](LONG a0, LONG b0, LONG a1, LONG b1) {
        a0 = std::max(a0, x0);
        b0 = std::max(b0, y0);
        a1 = std::min(a1, x1);
        b1 = std::min(b1, y1);
        if (a1 <= a0 || b1 <= b0)
            return;
        // Clears honour the scissor.
        EmitScissor({(uint32_t)a0, (uint32_t)b0, (uint32_t)(a1 - a0), (uint32_t)(b1 - b0)});
        DiagBarrier(Main());
        if (bColor)
            for (uint32_t i = 0; i < uiTargets; i++)
            {
                float af[4] = {afColor[0], afColor[1], afColor[2], afColor[3]};
                PhysicalColor(*m_apRT[i]->m_pStorage->fmt, af);
                dkCmdBufClearColorFloat(Main(), i, DkColorMask_RGBA, af[0], af[1], af[2], af[3]);
            }
        if (bZ || bS)
            dkCmdBufClearDepthStencil(Main(), bZ, fZ, bS ? 0xFF : 0, (uint8_t)Stencil);
    };
    if (Count && pRects)
        for (DWORD i = 0; i < Count; i++)
            ClearRect(pRects[i].x1, pRects[i].y1, pRects[i].x2, pRects[i].y2);
    else
        ClearRect(x0, y0, x1, y1);
    if (bZ && fZ < 0.5f && m_bZcull)
        ZcullDirectionReset();
    m_bDrawnSinceBarrier = true;
    m_bStateDirty = true;
    return D3D_OK;
}

// ---- queries ------------------------------------------------------------------------------------------------------

HRESULT DDevice::CreateQuery(D3DQUERYTYPE Type, Query** pp)
{
    if (Type != D3DQUERYTYPE_EVENT && Type != D3DQUERYTYPE_OCCLUSION)
        return D3DERR_NOTAVAILABLE;
    if (!pp)
        return D3D_OK;
    DQuery* p = new DQuery();
    p->m_pDevice = this;
    AddRef();
    p->m_eType = Type;
    *pp = p;
    return D3D_OK;
}

DQuery::~DQuery()
{
    DDevice* d = m_pDevice;
    {
        std::lock_guard<std::recursive_mutex> kLock(d->m_kMutex);
        if (m_uiSlot != ~0u)
            d->m_kQueryReleases.push_back({m_bEnded ? m_uiEndSerial : d->MainSerial(), m_uiSlot});
    }
    d->Release();
}

DWORD DQuery::GetDataSize()
{
    return m_eType == D3DQUERYTYPE_EVENT ? sizeof(BOOL) : m_eType == D3DQUERYTYPE_OCCLUSION ? sizeof(DWORD) : 0;
}

HRESULT DQuery::Issue(DWORD dwIssueFlags)
{
    if (m_eType != D3DQUERYTYPE_OCCLUSION)
        return D3D_OK;
    DDevice* d = m_pDevice;
    std::lock_guard<std::recursive_mutex> kLock(d->m_kMutex);
    if (d->m_pTrace)
        d->TraceQuery(this, (dwIssueFlags & D3DISSUE_BEGIN) ? "begin" : "end", d->m_uiTraceDraw);
    if (d->m_bNoQuery)
    {
        if (dwIssueFlags & D3DISSUE_BEGIN)
            m_bBegun = true, m_bEnded = false;
        else if ((dwIssueFlags & D3DISSUE_END) && m_bBegun)
            m_bEnded = true, m_bBegun = false, m_uiEndSerial = 0;
        return D3D_OK;
    }
    if (dwIssueFlags & D3DISSUE_BEGIN)
    {
        if (m_uiSlot != ~0u)
            d->m_kQueryReleases.push_back({m_bEnded ? m_uiEndSerial : d->MainSerial(), m_uiSlot});
        m_uiSlot = ~0u;
        if (d->m_kFreeQuerySlots.empty())
            d->RunDeferred(false);
        if (!d->m_kFreeQuerySlots.empty())
        {
            m_uiSlot = d->m_kFreeQuerySlots.back();
            d->m_kFreeQuerySlots.pop_back();
            d->EnterDraw();
            dkCmdBufReportCounter(d->Main(), DkCounter_SamplesPassed,
                                  d->m_uiFixedGpu + d->m_uiQueryOff + m_uiSlot * 32);
        }
        else
            VIBLIVION_DK_LOG_ONCE("deko3d: out of occlusion query slots; such queries report visible");
        m_bBegun = true;
        m_bEnded = m_bFlushed = false;
    }
    else if ((dwIssueFlags & D3DISSUE_END) && m_bBegun)
    {
        if (m_uiSlot != ~0u)
        {
            d->EnterDraw();
            dkCmdBufReportCounter(d->Main(), DkCounter_SamplesPassed,
                                  d->m_uiFixedGpu + d->m_uiQueryOff + m_uiSlot * 32 + 16);
        }
        m_uiEndSerial = d->MainSerial();
        m_bEnded = true;
        m_bBegun = false;
    }
    return D3D_OK;
}

HRESULT DQuery::GetData(void* pData, DWORD dwSize, DWORD dwFlags)
{
    if (m_eType == D3DQUERYTYPE_EVENT)
    {
        if (pData && dwSize >= sizeof(BOOL))
            *(BOOL*)pData = TRUE;
        return S_OK;
    }
    if (!m_bEnded)
        return m_bBegun ? S_FALSE : D3DERR_INVALIDCALL;
    DDevice* d = m_pDevice;
    uint64_t uiResult = 0xFFFFFFFF;
    if (m_uiSlot != ~0u)
    {
        if (!d->m_kTimeline.IsDone(m_uiEndSerial))
        {
            if ((dwFlags & D3DGETDATA_FLUSH) && !m_bFlushed)
            {
                // The engine spins on FLUSH: submit like D3D9, no wait.
                std::lock_guard<std::recursive_mutex> kLock(d->m_kMutex);
                if (m_uiEndSerial == d->MainSerial())
                {
                    d->m_eNextKick = DDevice::KICK_QUERY;
                    d->SubmitMain(false);
                }
                m_bFlushed = true;
            }
            return S_FALSE;
        }
        const volatile uint64_t* p = (const volatile uint64_t*)(d->m_pFixedCpu + d->m_uiQueryOff + m_uiSlot * 32);
        uiResult = p[2] - p[0];
    }
    if (pData && dwSize >= sizeof(DWORD))
        *(DWORD*)pData = (DWORD)std::min<uint64_t>(uiResult, 0xFFFFFFFF);
    if (d->m_pTrace)
        d->TraceQuery(this, "=", uiResult);
    return S_OK;
}

// ---- plain state --------------------------------------------------------------------------------------------------

static int StageIndex(DWORD Stage)
{
    if (Stage < 16)
        return (int)Stage;
    if (Stage >= D3DVERTEXTEXTURESAMPLER0 && Stage <= D3DVERTEXTEXTURESAMPLER3)
        return 16 + (int)(Stage - D3DVERTEXTEXTURESAMPLER0);
    return -1;
}

// The render thread skips the lock: its state calls race nothing guarded.
class StateLock
{
public:
    explicit StateLock(DDevice* pDevice) : m_pMutex(pDevice->IsRenderThread() ? nullptr : &pDevice->m_kMutex)
    {
        if (m_pMutex)
            m_pMutex->lock();
    }
    ~StateLock()
    {
        if (m_pMutex)
            m_pMutex->unlock();
    }
    StateLock(const StateLock&) = delete;
    StateLock& operator=(const StateLock&) = delete;

private:
    std::recursive_mutex* m_pMutex;
};

#define VIBLIVION_DK_LOCK_STATE StateLock kLock(this)

HRESULT DDevice::SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix)
{
    VIBLIVION_DK_LOCK_STATE;
    if ((DWORD)State >= 512 || !pMatrix)
        return D3DERR_INVALIDCALL;
    if (!memcmp(&m_akTransforms[State], pMatrix, sizeof(D3DMATRIX)))
        return D3D_OK;
    m_akTransforms[State] = *pMatrix;
    m_bFFDirty = true;
    if (State >= D3DTS_TEXTURE0 && State <= D3DTS_TEXTURE7)
        g_uiStageGen++;
    if ((State == D3DTS_VIEW || State == D3DTS_PROJECTION) && (m_adwRS[D3DRS_CLIPPLANEENABLE] & 0x3F))
        m_bRSDirty = true;  // FF clip planes use view * projection
    return D3D_OK;
}

HRESULT DDevice::GetTransform(D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix)
{
    VIBLIVION_DK_LOCK_STATE;
    if ((DWORD)State >= 512 || !pMatrix)
        return D3DERR_INVALIDCALL;
    *pMatrix = m_akTransforms[State];
    return D3D_OK;
}

HRESULT DDevice::SetViewport(const D3DVIEWPORT9* pViewport)
{
    VIBLIVION_DK_LOCK_STATE;
    if (!pViewport)
        return D3DERR_INVALIDCALL;
    m_kViewport = *pViewport;
    m_bViewportDirty = m_bStateDirty = m_bFFDirty = true;
    return D3D_OK;
}

HRESULT DDevice::GetViewport(D3DVIEWPORT9* pViewport)
{
    VIBLIVION_DK_LOCK_STATE;
    if (!pViewport)
        return D3DERR_INVALIDCALL;
    *pViewport = m_kViewport;
    return D3D_OK;
}

HRESULT DDevice::SetMaterial(const D3DMATERIAL9* pMaterial)
{
    VIBLIVION_DK_LOCK_STATE;
    if (!pMaterial)
        return D3DERR_INVALIDCALL;
    m_kMaterial = *pMaterial;
    m_bFFDirty = true;
    return D3D_OK;
}

HRESULT DDevice::GetMaterial(D3DMATERIAL9* pMaterial)
{
    VIBLIVION_DK_LOCK_STATE;
    if (!pMaterial)
        return D3DERR_INVALIDCALL;
    *pMaterial = m_kMaterial;
    return D3D_OK;
}

static void GrowLights(std::vector<D3DLIGHT9>& kLights, std::vector<bool>& kEnabled, DWORD Index)
{
    if (Index < kLights.size())
        return;
    D3DLIGHT9 kDefault = {};
    kDefault.Type = D3DLIGHT_DIRECTIONAL;
    kDefault.Diffuse.r = kDefault.Diffuse.g = kDefault.Diffuse.b = 1.0f;
    kDefault.Direction.z = 1.0f;
    kLights.resize(Index + 1, kDefault);
    kEnabled.resize(Index + 1, false);
}

HRESULT DDevice::SetLight(DWORD Index, const D3DLIGHT9* pLight)
{
    VIBLIVION_DK_LOCK_STATE;
    if (!pLight || Index > 4096)
        return D3DERR_INVALIDCALL;
    GrowLights(m_kLights, m_kLightEnabled, Index);
    m_kLights[Index] = *pLight;
    m_bFFDirty = m_bFFKeyDirty = true;
    return D3D_OK;
}

HRESULT DDevice::GetLight(DWORD Index, D3DLIGHT9* pLight)
{
    VIBLIVION_DK_LOCK_STATE;
    if (!pLight || Index >= m_kLights.size())
        return D3DERR_INVALIDCALL;
    *pLight = m_kLights[Index];
    return D3D_OK;
}

HRESULT DDevice::LightEnable(DWORD Index, BOOL Enable)
{
    VIBLIVION_DK_LOCK_STATE;
    if (Index > 4096)
        return D3DERR_INVALIDCALL;
    GrowLights(m_kLights, m_kLightEnabled, Index);
    m_kLightEnabled[Index] = Enable != FALSE;
    m_bFFDirty = m_bFFKeyDirty = true;
    return D3D_OK;
}

HRESULT DDevice::SetClipPlane(DWORD Index, const float* pPlane)
{
    VIBLIVION_DK_LOCK_STATE;
    if (Index >= 6 || !pPlane)
        return D3DERR_INVALIDCALL;
    memcpy(m_aafClipPlanes[Index], pPlane, 16);
    m_bRSDirty = true;
    return D3D_OK;
}

HRESULT DDevice::SetRenderState(D3DRENDERSTATETYPE State, DWORD Value)
{
    VIBLIVION_DK_LOCK_STATE;
    if ((DWORD)State >= 256)
        return D3DERR_INVALIDCALL;
    if (m_adwRS[State] == Value)
        return D3D_OK;
    m_adwRS[State] = Value;
    m_bStateDirty = m_bFFDirty = m_bFFKeyDirty = true;
    switch (State)
    {
        case D3DRS_FOGCOLOR:
        case D3DRS_FOGSTART:
        case D3DRS_FOGEND:
        case D3DRS_FOGDENSITY:
        case D3DRS_FOGENABLE:
        case D3DRS_FOGTABLEMODE:
        case D3DRS_FOGVERTEXMODE:
        case D3DRS_RANGEFOGENABLE:
        case D3DRS_ALPHAREF:
        case D3DRS_ALPHATESTENABLE:
        case D3DRS_ALPHAFUNC:
        case D3DRS_CLIPPLANEENABLE: m_bRSDirty = true; break;
        default: break;
    }
    return D3D_OK;
}

HRESULT DDevice::GetRenderState(D3DRENDERSTATETYPE State, DWORD* pValue)
{
    VIBLIVION_DK_LOCK_STATE;
    if ((DWORD)State >= 256 || !pValue)
        return D3DERR_INVALIDCALL;
    *pValue = m_adwRS[State];
    return D3D_OK;
}

HRESULT DDevice::SetTexture(DWORD Stage, BaseTexture* pTexture)
{
    VIBLIVION_DK_LOCK_STATE;
    int i = StageIndex(Stage);
    if (i < 0)
        return D3D_OK;
    if (m_apTextures[i] == pTexture)
        return D3D_OK;
    if (pTexture)
        pTexture->AddRef();
    if (m_apTextures[i])
        m_apTextures[i]->Release();
    m_apTextures[i] = pTexture;
    g_uiStageGen++;
    m_bFFKeyDirty = true;
    return D3D_OK;
}

HRESULT DDevice::GetTexture(DWORD Stage, BaseTexture** pp)
{
    VIBLIVION_DK_LOCK_STATE;
    int i = StageIndex(Stage);
    if (i < 0 || !pp)
        return D3DERR_INVALIDCALL;
    *pp = m_apTextures[i];
    if (*pp)
        (*pp)->AddRef();
    return D3D_OK;
}

HRESULT DDevice::SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value)
{
    VIBLIVION_DK_LOCK_STATE;
    if (Stage >= 8 || (DWORD)Type >= 33)
        return D3DERR_INVALIDCALL;
    if (m_adwTSS[Stage][Type] == Value)
        return D3D_OK;
    m_adwTSS[Stage][Type] = Value;
    g_uiStageGen++;
    m_bFFDirty = m_bFFKeyDirty = true;
    if ((Type >= D3DTSS_BUMPENVMAT00 && Type <= D3DTSS_BUMPENVMAT11) || Type == D3DTSS_BUMPENVLSCALE ||
        Type == D3DTSS_BUMPENVLOFFSET)
        m_bRSDirty = true;  // bump-env matrices live in the render-state block
    return D3D_OK;
}

HRESULT DDevice::GetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD* pValue)
{
    VIBLIVION_DK_LOCK_STATE;
    if (Stage >= 8 || (DWORD)Type >= 33 || !pValue)
        return D3DERR_INVALIDCALL;
    *pValue = m_adwTSS[Stage][Type];
    return D3D_OK;
}

HRESULT DDevice::SetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value)
{
    VIBLIVION_DK_LOCK_STATE;
    int i = StageIndex(Sampler);
    if (i < 0 || (DWORD)Type >= 14)
        return D3D_OK;
    if (m_adwSS[i][Type] == Value)
        return D3D_OK;
    m_adwSS[i][Type] = Value;
    m_auiSamplerIds[i] = 0;
    g_uiStageGen++;
    return D3D_OK;
}

HRESULT DDevice::GetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD* pValue)
{
    VIBLIVION_DK_LOCK_STATE;
    int i = StageIndex(Sampler);
    if (i < 0 || (DWORD)Type >= 14 || !pValue)
        return D3DERR_INVALIDCALL;
    *pValue = m_adwSS[i][Type];
    return D3D_OK;
}

HRESULT DDevice::SetScissorRect(const RECT* pRect)
{
    VIBLIVION_DK_LOCK_STATE;
    if (!pRect)
        return D3DERR_INVALIDCALL;
    m_kScissor = *pRect;
    m_bStateDirty = true;
    return D3D_OK;
}

HRESULT DDevice::SetVertexDeclaration(VertexDeclaration* pDecl)
{
    VIBLIVION_DK_LOCK_STATE;
    DVertexDecl* p = static_cast<DVertexDecl*>(pDecl);
    if (p)
        p->AddRef();
    if (m_pDecl)
        m_pDecl->Release();
    m_pDecl = p;
    m_dwFVF = 0;
    m_bFFKeyDirty = true;
    return D3D_OK;
}

HRESULT DDevice::GetVertexDeclaration(VertexDeclaration** pp)
{
    VIBLIVION_DK_LOCK_STATE;
    if (!pp)
        return D3DERR_INVALIDCALL;
    *pp = m_pDecl;
    if (m_pDecl)
        m_pDecl->AddRef();
    return D3D_OK;
}

HRESULT DDevice::GetFVF(DWORD* pFVF)
{
    VIBLIVION_DK_LOCK_STATE;
    if (!pFVF)
        return D3DERR_INVALIDCALL;
    *pFVF = m_dwFVF;
    return D3D_OK;
}

HRESULT DDevice::SetVertexShader(VertexShader* pShader)
{
    VIBLIVION_DK_LOCK_STATE;
    DVertexShader* p = static_cast<DVertexShader*>(pShader);
    if (p)
        p->AddRef();
    if (m_pVS)
        m_pVS->Release();
    m_pVS = p;
    m_bFFKeyDirty = true;  // re-pushes clip planes if FF clipping toggles
    return D3D_OK;
}

HRESULT DDevice::GetVertexShader(VertexShader** pp)
{
    VIBLIVION_DK_LOCK_STATE;
    if (!pp)
        return D3DERR_INVALIDCALL;
    *pp = m_pVS;
    if (m_pVS)
        m_pVS->AddRef();
    return D3D_OK;
}

HRESULT DDevice::SetPixelShader(PixelShader* pShader)
{
    VIBLIVION_DK_LOCK_STATE;
    DPixelShader* p = static_cast<DPixelShader*>(pShader);
    if (p)
        p->AddRef();
    if (m_pPS)
        m_pPS->Release();
    m_pPS = p;
    m_bFFKeyDirty = true;
    return D3D_OK;
}

HRESULT DDevice::GetPixelShader(PixelShader** pp)
{
    VIBLIVION_DK_LOCK_STATE;
    if (!pp)
        return D3DERR_INVALIDCALL;
    *pp = m_pPS;
    if (m_pPS)
        m_pPS->AddRef();
    return D3D_OK;
}

template <class T>
static HRESULT SetConsts(T* pDst, UINT uiMax, UINT uiStart, const T* pSrc, UINT uiCount, uint32_t& uiLo, uint32_t& uiHi)
{
    if (!pSrc || uiStart >= uiMax)
        return D3DERR_INVALIDCALL;
    if (uiStart + uiCount > uiMax)
        uiCount = uiMax - uiStart;
    if (memcmp(pDst + uiStart * 4, pSrc, uiCount * 4 * sizeof(T)))
    {
        memcpy(pDst + uiStart * 4, pSrc, uiCount * 4 * sizeof(T));
        uiLo = std::min<uint32_t>(uiLo, uiStart);
        uiHi = std::max<uint32_t>(uiHi, uiStart + uiCount);
    }
    return D3D_OK;
}

static HRESULT SetConstsF(float (*pDst)[4], UINT uiMax, UINT uiStart, const float* pSrc, UINT uiCount, uint64_t* pDirty)
{
    if (!pSrc || uiStart >= uiMax)
        return D3DERR_INVALIDCALL;
    if (uiStart + uiCount > uiMax)
        uiCount = uiMax - uiStart;
    if (!memcmp(pDst[uiStart], pSrc, uiCount * 16))
        return D3D_OK;
    for (UINT i = 0; i < uiCount; i++, pSrc += 4)
    {
        float* p = pDst[uiStart + i];
        if (memcmp(p, pSrc, 16))
        {
            memcpy(p, pSrc, 16);
            pDirty[(uiStart + i) >> 6] |= 1ull << ((uiStart + i) & 63);
        }
    }
    return D3D_OK;
}

static void SetBools(uint32_t& uiBits, UINT s, const BOOL* p, UINT n)
{
    for (UINT i = 0; i < n && s + i < 16; i++)
        uiBits = p[i] ? (uiBits | (1u << (s + i))) : (uiBits & ~(1u << (s + i)));
}

HRESULT DDevice::SetVertexShaderConstantF(UINT s, const float* p, UINT n)
{
    VIBLIVION_DK_LOCK_STATE;
    return SetConstsF(m_afVSConstF, 256, s, p, n, m_auiVSDirty);
}

HRESULT DDevice::SetVertexShaderConstantI(UINT s, const int* p, UINT n)
{
    VIBLIVION_DK_LOCK_STATE;
    uint32_t lo = 16, hi = 0;
    HRESULT hr = SetConsts(&m_aiVSConstI[0][0], 16, s, p, n, lo, hi);
    m_bVSHeaderDirty |= lo < hi;
    return hr;
}

HRESULT DDevice::SetVertexShaderConstantB(UINT s, const BOOL* p, UINT n)
{
    VIBLIVION_DK_LOCK_STATE;
    if (!p)
        return D3DERR_INVALIDCALL;
    uint32_t uiOld = m_uiVSConstB;
    SetBools(m_uiVSConstB, s, p, n);
    m_bVSHeaderDirty |= uiOld != m_uiVSConstB;
    return D3D_OK;
}

HRESULT DDevice::SetPixelShaderConstantF(UINT s, const float* p, UINT n)
{
    VIBLIVION_DK_LOCK_STATE;
    return SetConstsF(m_afPSConstF, 224, s, p, n, m_auiPSDirty);
}

HRESULT DDevice::SetPixelShaderConstantI(UINT s, const int* p, UINT n)
{
    VIBLIVION_DK_LOCK_STATE;
    uint32_t lo = 16, hi = 0;
    HRESULT hr = SetConsts(&m_aiPSConstI[0][0], 16, s, p, n, lo, hi);
    m_bPSHeaderDirty |= lo < hi;
    return hr;
}

HRESULT DDevice::SetPixelShaderConstantB(UINT s, const BOOL* p, UINT n)
{
    VIBLIVION_DK_LOCK_STATE;
    if (!p)
        return D3DERR_INVALIDCALL;
    uint32_t uiOld = m_uiPSConstB;
    SetBools(m_uiPSConstB, s, p, n);
    m_bPSHeaderDirty |= uiOld != m_uiPSConstB;
    return D3D_OK;
}

HRESULT DDevice::SetStreamSource(UINT StreamNumber, VertexBuffer* pStreamData, UINT OffsetInBytes, UINT Stride)
{
    VIBLIVION_DK_LOCK_STATE;
    if (StreamNumber >= kNullStream)
        return D3DERR_INVALIDCALL;
    DVertexBuffer* p = static_cast<DVertexBuffer*>(pStreamData);
    if (p)
        p->AddRef();
    Stream& s = m_akStreams[StreamNumber];
    if (s.vb)
        s.vb->Release();
    s.vb = p;
    s.offset = OffsetInBytes;
    s.stride = Stride;
    return D3D_OK;
}

HRESULT DDevice::SetIndices(IndexBuffer* pIndexData)
{
    VIBLIVION_DK_LOCK_STATE;
    DIndexBuffer* p = static_cast<DIndexBuffer*>(pIndexData);
    if (p)
        p->AddRef();
    if (m_pIB)
        m_pIB->Release();
    m_pIB = p;
    return D3D_OK;
}

#undef VIBLIVION_DK_LOCK_STATE

// ---- the rhi free functions' deko3d halves ------------------------------------------------------------------------

void GetFrameTotals(uint64_t& auiPresents, double& afGpuWaitMs)
{
    auiPresents = g_aTotalPresents.load();
    afGpuWaitMs = (double)g_aTotalFenceNs.load() / 1e6;
}

FrameStats TakeFrameStats()
{
    FrameStats k;
    k.fFenceMs = (double)g_aStatFenceNs.exchange(0) / 1e6;
    k.fPresentMs = (double)g_aStatPresentNs.exchange(0) / 1e6;
    k.uiFrames = g_aStatFrames.exchange(0);
    k.uiDraws = g_aStatDraws.exchange(0);
    k.uiDeviceBytes = g_aStatDeviceBytes.load();
    k.uiPasses = g_aStatPasses.exchange(0);
    TakeGpuTimeStats(k.fGpuMs, k.fGpuP95Ms, k.uiGpuFrames);
    return k;
}

void ShutdownForExit()
{
    // The engine never releases its device.
    if (DDevice* p = g_pDevice)
    {
        p->ShutdownGpu();
        Log("deko3d: device shut down for exit");
    }
}

}  // namespace dk
}  // namespace rhi

#endif
