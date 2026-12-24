// deko3d backend (Switch): the D3D9-style device. See README.
#pragma once

#if defined(VIBLIVION_DEKO3D)

#include "RHI/Deko3d/DkCommon.h"
#include "RHI/Deko3d/DkFormats.h"
#include "RHI/Deko3d/DkMemory.h"
#include "RHI/Deko3d/DkShaders.h"
#include "RHI/Vulkan/DxsoTranslator.h"
#include "RHI/Vulkan/VkFixedFunction.h"

#include <stdio.h>

#include <condition_variable>
#include <deque>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

namespace rhi
{
namespace dk
{

using vk::DxsoSamplerType;
using vk::DxsoShaderInfo;

class DDevice;
class DSurface;

enum : uint32_t
{
    kMaxRenderTargets = 4,
    kMaxStreams = 16,
    kNullStream = 15,  // (0, 0, 0, 1) for inputs the declaration lacks
    kMaxStages = 20,   // 16 pixel, then 4 vertex
    kMaxImageDescriptors = 16384,
    kMaxSamplerDescriptors = 2048,
    kQueryPairs = 2048,
    kSwapImages = 3,
};

struct TexStorage
{
    DDevice* device = nullptr;
    D3DRESOURCETYPE type = D3DRTYPE_TEXTURE;
    D3DFORMAT d3dFormat = D3DFMT_UNKNOWN;
    const FormatInfo* fmt = nullptr;
    D3DPOOL pool = D3DPOOL_DEFAULT;
    DWORD usage = 0;
    uint32_t width = 1, height = 1, depth = 1, levels = 1, faces = 1;
    bool hasImage = false;
    bool renderable = false;
    DkMsMode ms = DkMsMode_1x;
    DkImage image;
    MemAlloc mem;
    uint32_t imageId = 0;
    std::atomic<uint64_t> lastUse{0};
    std::vector<uint8_t*> cpu;  // index: face * levels + level
    std::vector<DWORD> lockFlags;
    std::vector<DSurface*> surfaces;
    DWORD priority = 0, lod = 0;
    bool holdsDeviceRef = false;
    Unknown* owner = nullptr;

    uint32_t SubCount() const { return levels * faces; }
    uint32_t LevelWidth(uint32_t l) const { return MipDim(width, l); }
    uint32_t LevelHeight(uint32_t l) const { return MipDim(height, l); }
    uint32_t LevelDepth(uint32_t l) const { return MipDim(depth, l); }
    uint32_t SubPitch(uint32_t l) const { return FormatPitch(*fmt, LevelWidth(l)); }
    size_t SubSize(uint32_t l) const { return (size_t)SubPitch(l) * FormatRows(*fmt, LevelHeight(l)) * LevelDepth(l); }
    void Touch(uint64_t uiSerial);
    void SubView(uint32_t uiSub, DkImageView& kView) const;
    void GetDesc(uint32_t uiLevel, D3DSURFACE_DESC* pDesc) const;
    HRESULT Lock(uint32_t uiSub, D3DLOCKED_RECT* pLocked, const RECT* pRect, DWORD dwFlags, D3DLOCKED_BOX* pBox = 0,
                 const D3DBOX* pInBox = 0);
    HRESULT Unlock(uint32_t uiSub);
    DSurface* GetSurface(uint32_t uiSub, BaseTexture* pContainer);
    void Destroy();
};

#define VIBLIVION_DK_TEXTURE_COMMON(Type)                                           \
    TexStorage s;                                                                   \
    ~Type() { s.Destroy(); }                                                        \
    HRESULT GetDevice(Device** ppDevice) override;                                  \
    DWORD SetPriority(DWORD p) override                                             \
    {                                                                               \
        DWORD o = s.priority;                                                       \
        s.priority = p;                                                             \
        return o;                                                                   \
    }                                                                               \
    DWORD GetPriority() override { return s.priority; }                             \
    void PreLoad() override {}                                                      \
    DWORD SetLOD(DWORD l) override                                                  \
    {                                                                               \
        DWORD o = s.lod;                                                            \
        s.lod = l;                                                                  \
        return o;                                                                   \
    }                                                                               \
    DWORD GetLOD() override { return s.lod; }                                       \
    DWORD GetLevelCount() override { return s.levels; }                             \
    HRESULT SetAutoGenFilterType(D3DTEXTUREFILTERTYPE) override { return D3D_OK; }  \
    D3DTEXTUREFILTERTYPE GetAutoGenFilterType() override { return D3DTEXF_LINEAR; } \
    void GenerateMipSubLevels() override;

class DTexture : public RefCounted<Texture>
{
public:
    VIBLIVION_DK_TEXTURE_COMMON(DTexture)
    D3DRESOURCETYPE GetType() override { return D3DRTYPE_TEXTURE; }
    HRESULT GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc) override;
    HRESULT GetSurfaceLevel(UINT Level, Surface** ppSurfaceLevel) override;
    HRESULT LockRect(UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags) override;
    HRESULT UnlockRect(UINT Level) override;
    HRESULT AddDirtyRect(const RECT*) override { return D3D_OK; }
};

class DCubeTexture : public RefCounted<CubeTexture>
{
public:
    VIBLIVION_DK_TEXTURE_COMMON(DCubeTexture)
    D3DRESOURCETYPE GetType() override { return D3DRTYPE_CUBETEXTURE; }
    HRESULT GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc) override;
    HRESULT GetCubeMapSurface(D3DCUBEMAP_FACES FaceType, UINT Level, Surface** ppCubeMapSurface) override;
    HRESULT LockRect(D3DCUBEMAP_FACES FaceType, UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect,
                     DWORD Flags) override;
    HRESULT UnlockRect(D3DCUBEMAP_FACES FaceType, UINT Level) override;
};

class DVolumeTexture : public RefCounted<VolumeTexture>
{
public:
    VIBLIVION_DK_TEXTURE_COMMON(DVolumeTexture)
    D3DRESOURCETYPE GetType() override { return D3DRTYPE_VOLUMETEXTURE; }
    HRESULT GetLevelDesc(UINT Level, D3DVOLUME_DESC* pDesc) override;
    HRESULT LockBox(UINT Level, D3DLOCKED_BOX* pLockedVolume, const D3DBOX* pBox, DWORD Flags) override;
    HRESULT UnlockBox(UINT Level) override;
};

#undef VIBLIVION_DK_TEXTURE_COMMON

// A texture level shares its texture's refcount.
class DSurface : public Surface
{
public:
    DSurface(TexStorage* pStorage, uint32_t uiSub, BaseTexture* pContainer)
        : m_pStorage(pStorage), m_uiSub(uiSub), m_pContainer(pContainer)
    {}
    ~DSurface() override;
    ULONG AddRef() override;
    ULONG Release() override;
    HRESULT GetDevice(Device** ppDevice) override;
    DWORD SetPriority(DWORD) override { return 0; }
    DWORD GetPriority() override { return 0; }
    void PreLoad() override {}
    D3DRESOURCETYPE GetType() override { return D3DRTYPE_SURFACE; }
    HRESULT GetContainerTexture(BaseTexture** ppContainer) override;
    HRESULT GetDesc(D3DSURFACE_DESC* pDesc) override;
    HRESULT LockRect(D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags) override;
    HRESULT UnlockRect() override;

    uint32_t Level() const { return m_uiSub % m_pStorage->levels; }
    uint32_t Face() const { return m_uiSub / m_pStorage->levels; }
    uint32_t Width() const { return m_pStorage->LevelWidth(Level()); }
    uint32_t Height() const { return m_pStorage->LevelHeight(Level()); }

    TexStorage* m_pStorage;
    uint32_t m_uiSub;
    BaseTexture* m_pContainer;
    std::atomic<LONG> m_aRef{1};
    bool m_bOwnsStorage = false;
    D3DMULTISAMPLE_TYPE m_eMultiSample = D3DMULTISAMPLE_NONE;
};

// Written in place; DISCARD renames while the GPU reads.
class DBuffer
{
public:
    bool Init(DDevice* pDevice, UINT uiLength, DWORD dwUsage, D3DPOOL ePool);
    HRESULT LockImpl(UINT uiOffset, UINT uiSize, void** ppData, DWORD dwFlags);
    void UnlockImpl();
    void DestroyImpl();
    DkGpuAddr Gpu() const { return m_kMem.gpu; }
    bool Busy() const;

    DDevice* m_pDevice = nullptr;
    UINT m_uiLength = 0;
    DWORD m_dwUsage = 0;
    D3DPOOL m_ePool = D3DPOOL_DEFAULT;
    MemAlloc m_kMem;
    std::atomic<uint64_t> m_aLastUse{0};
    struct Retired
    {
        MemAlloc mem;
        uint64_t serial;
    };
    std::vector<Retired> m_kRetired;
    // Lock target while the GPU reads the memory; copied at Unlock.
    uint8_t* m_pShadow = nullptr;
    // CPU-cached copy: locks never read the uncached GPU memory.
    uint8_t* m_pMirror = nullptr;
    uint32_t m_uiLocks = 0;
    bool m_bLockMirror = false;
    UINT m_uiLockOffset = 0, m_uiLockSize = 0;
    DWORD m_dwLockFlags = 0;
};

class DVertexBuffer : public RefCounted<VertexBuffer>
{
public:
    DBuffer b;
    ~DVertexBuffer() { b.DestroyImpl(); }
    HRESULT GetDevice(Device** ppDevice) override;
    DWORD SetPriority(DWORD) override { return 0; }
    DWORD GetPriority() override { return 0; }
    void PreLoad() override {}
    D3DRESOURCETYPE GetType() override { return D3DRTYPE_VERTEXBUFFER; }
    HRESULT Lock(UINT OffsetToLock, UINT SizeToLock, void** ppbData, DWORD Flags) override;
    HRESULT Unlock() override;
    HRESULT GetDesc(D3DVERTEXBUFFER_DESC* pDesc) override;
    DWORD m_dwFVF = 0;
};

class DIndexBuffer : public RefCounted<IndexBuffer>
{
public:
    DBuffer b;
    ~DIndexBuffer() { b.DestroyImpl(); }
    HRESULT GetDevice(Device** ppDevice) override;
    DWORD SetPriority(DWORD) override { return 0; }
    DWORD GetPriority() override { return 0; }
    void PreLoad() override {}
    D3DRESOURCETYPE GetType() override { return D3DRTYPE_INDEXBUFFER; }
    HRESULT Lock(UINT OffsetToLock, UINT SizeToLock, void** ppbData, DWORD Flags) override;
    HRESULT Unlock() override;
    HRESULT GetDesc(D3DINDEXBUFFER_DESC* pDesc) override;
    D3DFORMAT m_eFormat = D3DFMT_INDEX16;
};

class DVertexDecl : public RefCounted<VertexDeclaration>
{
public:
    HRESULT GetDeclaration(D3DVERTEXELEMENT9* pElement, UINT* pNumElements) override;
    std::vector<D3DVERTEXELEMENT9> m_kElements;
    uint64_t m_uiHash = 0;
};

struct ShaderProgram
{
    std::vector<uint32_t> code;
    DxsoShaderInfo info;
    const DkShader* shader = nullptr;
    std::atomic<int> state{0};  // 0 queued, 1 ready, 2 failed
    uint64_t traceHash = 0;
    bool pixel = false;
};

class DVertexShader : public RefCounted<VertexShader>
{
public:
    ~DVertexShader() override;
    HRESULT GetFunction(void* pData, UINT* pSizeOfData) override;
    DDevice* m_pDevice = nullptr;
    ShaderProgram m_kProg;
};

class DPixelShader : public RefCounted<PixelShader>
{
public:
    ~DPixelShader() override;
    HRESULT GetFunction(void* pData, UINT* pSizeOfData) override;
    DDevice* m_pDevice = nullptr;
    ShaderProgram m_kProg;
};

// Event queries complete at once.
class DQuery : public RefCounted<Query>
{
public:
    ~DQuery() override;
    D3DQUERYTYPE GetType() override { return m_eType; }
    DWORD GetDataSize() override;
    HRESULT Issue(DWORD dwIssueFlags) override;
    HRESULT GetData(void* pData, DWORD dwSize, DWORD dwGetDataFlags) override;
    DDevice* m_pDevice = nullptr;
    D3DQUERYTYPE m_eType = D3DQUERYTYPE_EVENT;
    uint32_t m_uiSlot = ~0u;
    uint64_t m_uiEndSerial = 0;
    bool m_bBegun = false, m_bEnded = false, m_bFlushed = false;
};

class DInstance;

void LoadDiagFile();

class DDevice : public RefCounted<Device>
{
public:
    explicit DDevice(DInstance* pInstance);
    ~DDevice() override;
    bool Init(HWND hWnd, D3DPRESENT_PARAMETERS* pParams, std::string& kError);
    void ShutdownGpu();

    // ---- Device ----
    Backend GetBackend() override { return BACKEND_DEKO3D; }
    HRESULT TestCooperativeLevel() override { return D3D_OK; }
    UINT GetAvailableTextureMem() override;
    HRESULT EvictManagedResources() override { return D3D_OK; }
    HRESULT GetDeviceCaps(D3DCAPS9* pCaps) override;
    HRESULT GetDisplayMode(UINT iSwapChain, D3DDISPLAYMODE* pMode) override;
    HRESULT Reset(D3DPRESENT_PARAMETERS* pPresentationParameters) override;
    HRESULT Present(const RECT* pSourceRect, const RECT* pDestRect, HWND hDestWindowOverride,
                    const RGNDATA* pDirtyRegion) override;
    HRESULT GetBackBuffer(UINT iSwapChain, UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, Surface** ppBackBuffer) override;
    void SetGammaRamp(UINT iSwapChain, DWORD Flags, const D3DGAMMARAMP* pRamp) override;
    HRESULT CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
                          Texture** ppTexture, HANDLE* pSharedHandle) override;
    HRESULT CreateVolumeTexture(UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage, D3DFORMAT Format,
                                D3DPOOL Pool, VolumeTexture** ppVolumeTexture, HANDLE* pSharedHandle) override;
    HRESULT CreateCubeTexture(UINT EdgeLength, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
                              CubeTexture** ppCubeTexture, HANDLE* pSharedHandle) override;
    HRESULT CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool, VertexBuffer** ppVertexBuffer,
                               HANDLE* pSharedHandle) override;
    HRESULT CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IndexBuffer** ppIndexBuffer,
                              HANDLE* pSharedHandle) override;
    HRESULT CreateRenderTarget(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample,
                               DWORD MultisampleQuality, BOOL Lockable, Surface** ppSurface,
                               HANDLE* pSharedHandle) override;
    HRESULT CreateDepthStencilSurface(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample,
                                      DWORD MultisampleQuality, BOOL Discard, Surface** ppSurface,
                                      HANDLE* pSharedHandle) override;
    HRESULT CreateOffscreenPlainSurface(UINT Width, UINT Height, D3DFORMAT Format, D3DPOOL Pool, Surface** ppSurface,
                                        HANDLE* pSharedHandle) override;
    HRESULT UpdateSurface(Surface* pSourceSurface, const RECT* pSourceRect, Surface* pDestinationSurface,
                          const POINT* pDestPoint) override;
    HRESULT UpdateTexture(BaseTexture* pSourceTexture, BaseTexture* pDestinationTexture) override;
    HRESULT GetRenderTargetData(Surface* pRenderTarget, Surface* pDestSurface) override;
    HRESULT StretchRect(Surface* pSourceSurface, const RECT* pSourceRect, Surface* pDestSurface, const RECT* pDestRect,
                        D3DTEXTUREFILTERTYPE Filter) override;
    HRESULT FsrUpscale(Surface* pSrc, Surface* pDst, float fSharpness, bool bFast) override;
    HRESULT ColorFill(Surface* pSurface, const RECT* pRect, D3DCOLOR color) override;
    HRESULT SetRenderTarget(DWORD RenderTargetIndex, Surface* pRenderTarget) override;
    HRESULT GetRenderTarget(DWORD RenderTargetIndex, Surface** ppRenderTarget) override;
    HRESULT SetDepthStencilSurface(Surface* pNewZStencil) override;
    HRESULT GetDepthStencilSurface(Surface** ppZStencilSurface) override;
    HRESULT BeginScene() override { return D3D_OK; }
    HRESULT EndScene() override { return D3D_OK; }
    HRESULT Clear(DWORD Count, const D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z, DWORD Stencil) override;
    HRESULT SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) override;
    HRESULT GetTransform(D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix) override;
    HRESULT SetViewport(const D3DVIEWPORT9* pViewport) override;
    HRESULT GetViewport(D3DVIEWPORT9* pViewport) override;
    HRESULT SetMaterial(const D3DMATERIAL9* pMaterial) override;
    HRESULT GetMaterial(D3DMATERIAL9* pMaterial) override;
    HRESULT SetLight(DWORD Index, const D3DLIGHT9* pLight) override;
    HRESULT GetLight(DWORD Index, D3DLIGHT9* pLight) override;
    HRESULT LightEnable(DWORD Index, BOOL Enable) override;
    HRESULT SetClipPlane(DWORD Index, const float* pPlane) override;
    HRESULT SetRenderState(D3DRENDERSTATETYPE State, DWORD Value) override;
    HRESULT GetRenderState(D3DRENDERSTATETYPE State, DWORD* pValue) override;
    HRESULT SetTexture(DWORD Stage, BaseTexture* pTexture) override;
    HRESULT GetTexture(DWORD Stage, BaseTexture** ppTexture) override;
    HRESULT SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value) override;
    HRESULT GetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD* pValue) override;
    HRESULT SetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value) override;
    HRESULT GetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD* pValue) override;
    HRESULT SetScissorRect(const RECT* pRect) override;
    HRESULT SetSoftwareVertexProcessing(BOOL) override { return D3D_OK; }
    BOOL GetSoftwareVertexProcessing() override { return FALSE; }
    HRESULT SetNPatchMode(float) override { return D3D_OK; }
    HRESULT DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount) override;
    HRESULT DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType, INT BaseVertexIndex, UINT MinVertexIndex,
                                 UINT NumVertices, UINT startIndex, UINT primCount) override;
    HRESULT DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount, const void* pVertexStreamZeroData,
                            UINT VertexStreamZeroStride) override;
    HRESULT DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex, UINT NumVertices,
                                   UINT PrimitiveCount, const void* pIndexData, D3DFORMAT IndexDataFormat,
                                   const void* pVertexStreamZeroData, UINT VertexStreamZeroStride) override;
    HRESULT CreateVertexDeclaration(const D3DVERTEXELEMENT9* pVertexElements, VertexDeclaration** ppDecl) override;
    HRESULT SetVertexDeclaration(VertexDeclaration* pDecl) override;
    HRESULT GetVertexDeclaration(VertexDeclaration** ppDecl) override;
    HRESULT SetFVF(DWORD FVF) override;
    HRESULT GetFVF(DWORD* pFVF) override;
    HRESULT CreateVertexShader(const DWORD* pFunction, VertexShader** ppShader) override;
    HRESULT SetVertexShader(VertexShader* pShader) override;
    HRESULT GetVertexShader(VertexShader** ppShader) override;
    HRESULT SetVertexShaderConstantF(UINT StartRegister, const float* pConstantData, UINT Vector4fCount) override;
    HRESULT SetVertexShaderConstantI(UINT StartRegister, const int* pConstantData, UINT Vector4iCount) override;
    HRESULT SetVertexShaderConstantB(UINT StartRegister, const BOOL* pConstantData, UINT BoolCount) override;
    HRESULT SetStreamSource(UINT StreamNumber, VertexBuffer* pStreamData, UINT OffsetInBytes, UINT Stride) override;
    HRESULT SetIndices(IndexBuffer* pIndexData) override;
    HRESULT CreatePixelShader(const DWORD* pFunction, PixelShader** ppShader) override;
    HRESULT SetPixelShader(PixelShader* pShader) override;
    HRESULT GetPixelShader(PixelShader** ppShader) override;
    HRESULT SetPixelShaderConstantF(UINT StartRegister, const float* pConstantData, UINT Vector4fCount) override;
    HRESULT SetPixelShaderConstantI(UINT StartRegister, const int* pConstantData, UINT Vector4iCount) override;
    HRESULT SetPixelShaderConstantB(UINT StartRegister, const BOOL* pConstantData, UINT BoolCount) override;
    HRESULT CreateQuery(D3DQUERYTYPE Type, Query** ppQuery) override;
    HRESULT GetImageInfoFromFileInMemory(const void* pSrcData, UINT SrcDataSize, ImageInfo* pSrcInfo) override;
    HRESULT CreateTextureFromFileInMemory(const void* pSrcData, UINT SrcDataSize, Texture** ppTexture) override;
    HRESULT CreateCubeTextureFromFileInMemory(const void* pSrcData, UINT SrcDataSize,
                                              CubeTexture** ppCubeTexture) override;
    HRESULT CreateVolumeTextureFromFileInMemory(const void* pSrcData, UINT SrcDataSize,
                                                VolumeTexture** ppVolumeTexture) override;
    HRESULT SaveSurfaceToFile(const char* pDestFile, Surface* pSrcSurface) override;

    // ---- submission (DkDevice.cpp) ----
    struct CmdCtx
    {
        DDevice* device;
        DkCmdBuf cmd;
        uint64_t serial;  // the main list's serial: tags this list's uses
        LinearPool* pool;
        uint64_t poolSerial;
        uint32_t gpfifo;
        uint32_t bytes;
    };
    // dkQueueFlush fails past 2048 GPFIFO entries or a full channel ring.
    static constexpr uint32_t kMaxListEntries = 512;
    static constexpr uint32_t kMaxListBytes = 4u << 20;
    void FullBarrier(DkCmdBuf c, uint32_t uiInvalidate)
    {
        dkCmdBufBarrier(c, DkBarrier_Full, uiInvalidate);
        if (c == m_kUpload.cmd)
            m_kUpload.gpfifo += 2;
        else
        {
            m_kMain.gpfifo += 2;
            m_uiGpuEvents |= GPU_EV_BARRIER;
        }
    }
    // Call before recording or transient allocations: may submit.
    void CheckListLength()
    {
        if (m_kMain.gpfifo >= kMaxListEntries || m_kMain.bytes >= kMaxListBytes)
        {
            m_eNextKick = KICK_SPLIT;
            SubmitMain(false);
        }
    }
    void BeginMain();
    uint64_t SubmitMain(bool bWait, int iPresentSlot = -1, DkSwapchain hSwapchain = nullptr);
    // Recording holds m_kMutex, or two threads interleave the list.
    DkCmdBuf Main()
    {
        if (!m_kMutex.try_lock())
            RecordRace();
        else
            m_kMutex.unlock();
        return m_kMain.cmd;
    }
    void RecordRace();
    std::atomic<int64_t> m_aRaceLogNs{0};
    std::atomic<uint32_t> m_aRaces{0};
    uint64_t MainSerial() const { return m_kMain.serial; }
    // Orders copies and 2D-engine work against draws in the main list.
    void EnterTransfer();
    void EnterDraw();
    bool IsRenderThread() const;
    void MarkRenderThread();
    DkCmdBuf BeginUpload();
    // Caller holds m_kUploadMutex, not m_kQueueMutex.
    void SubmitUploadLocked(bool bKick = true);
    // dkQueueWaitIdle flushes like a submit: takes m_kQueueMutex.
    void WaitQueueIdle();
    // Each kickoff drains the GPU at its fence and invalidates its caches.
    enum KickCause
    {
        KICK_FRAME,
        KICK_PRESENT,
        KICK_SPLIT,
        KICK_WAIT,
        KICK_QUERY,
        KICK_OTHER,
        KICK_UPLOAD,
        KICK_UPLOAD_SHARED,  // sent in its main list's kickoff
        KICK_CAUSES
    };
    std::atomic<uint32_t> m_aKicks[KICK_CAUSES] = {};
    uint8_t m_eNextKick = KICK_OTHER;
    uint32_t KickTotal() const
    {
        uint32_t n = 0;
        for (int i = 0; i < KICK_UPLOAD_SHARED; i++)
            n += m_aKicks[i].load(std::memory_order_relaxed);
        return n;
    }
    uint32_t UploadTotal() const
    {
        return m_aKicks[KICK_UPLOAD].load(std::memory_order_relaxed) +
               m_aKicks[KICK_UPLOAD_SHARED].load(std::memory_order_relaxed);
    }
    uint32_t m_auiKicks0[KICK_CAUSES] = {};
    uint32_t m_uiFrameKicks0 = 0, m_uiFrameUploads0 = 0, m_uiKickMaxFrame = 0, m_uiListEntriesMax = 0;
    uint32_t m_auiKickHist[4] = {};
    void DeferFree(uint64_t uiSerial, MemHeap* pHeap, const MemAlloc& kMem, uint32_t uiImageId);
    void RunDeferred(bool bAll);
    bool MainAlloc(uint32_t uiSize, uint32_t uiAlign, Slice& kOut);

    // ---- resources (DkResources.cpp) ----
    HRESULT CreateTexStorage(TexStorage& s, D3DRESOURCETYPE eType, UINT uiW, UINT uiH, UINT uiD, UINT uiLevels,
                             UINT uiFaces, DWORD dwUsage, D3DFORMAT eFormat, D3DPOOL ePool,
                             D3DMULTISAMPLE_TYPE eMS = D3DMULTISAMPLE_NONE);
    HRESULT CreateStandaloneSurface(UINT w, UINT h, D3DFORMAT fmt, D3DPOOL pool, DWORD usage, Surface** pp,
                                    D3DMULTISAMPLE_TYPE ms = D3DMULTISAMPLE_NONE);
    struct UploadPart
    {
        uint32_t sub;
        const uint8_t* data;
        uint32_t pitch;
        uint32_t x = 0, y = 0, w = 0, h = 0;
    };
    void UploadSubs(TexStorage& s, const UploadPart* pParts, uint32_t uiCount, bool bInline);
    void ReadbackSub(TexStorage& s, uint32_t uiSub, uint8_t* pDst, uint32_t uiPitch);
    // The back buffer's single-sample twin, resolved, when it is multisampled.
    TexStorage& ResolveForRead(TexStorage& s);
    void GenerateMips(TexStorage& s);
    void UploadBufferRange(DBuffer& b, uint32_t uiOffset, const void* pData, uint32_t uiSize);
    uint32_t AllocImageId();
    void WriteImageDescriptor(TexStorage& s);
    TexStorage* StorageOf(BaseTexture* p);
    HRESULT CreateTextureFromDDS(const void* pData, UINT uiSize, D3DRESOURCETYPE eWant, BaseTexture** ppOut);
    HRESULT StretchDepth(DSurface* s, DSurface* d);
    void ZcullInvalidateNext();
    void ZcullDirectionReset();
    bool FsrInit();
    bool FsrPasses(DSurface* s, DSurface* d, float fSharpness, bool bFast);

    // ---- draws (DkDraw.cpp) ----
    bool InitDrawResources(std::string& kError);
    void ResetState();
    uint32_t GetSamplerId(uint32_t uiStage);
    bool PrepareDraw(D3DPRIMITIVETYPE eType);
    void BindRenderTargets();
    void BindSamples(DkCmdBuf c, DkMsMode eMode);
    void EmitScissor(const DkScissor& kSc);
    void DoDraw(D3DPRIMITIVETYPE eType, uint32_t uiCount, uint32_t uiFirst, int32_t iBaseVertex, bool bIndexed,
                DkGpuAddr uiUPAddr, uint32_t uiUPSize, UINT uiUPStride);
    void WaitShader(ShaderProgram& p);
    void QueueShader(ShaderProgram& p);
    void CancelShader(ShaderProgram& p);
    void ShaderWorkerMain();
    void TranslateProgram(ShaderProgram& p);
    struct FFShader
    {
        const DkShader* shader;
        DxsoShaderInfo info;
    };
    const FFShader* GetFFShader(const vk::FFInputs& kIn, bool bPixel);
    void FillFFInputs(vk::FFInputs& k, std::vector<D3DLIGHT9>& kLights);
    void BuildAttribs(const DxsoShaderInfo& kInfo);

    // ---- present (DkDevice.cpp) ----
    bool CreateBackBuffer(std::string& kError);
    void ReleaseBackBuffer();
    bool CreateSwapchain();
    void DestroySwapchain();
    void LogMemory(const char* pWhy);

    // ---- objects ----
    DInstance* m_pInstance;
    D3DPRESENT_PARAMETERS m_kParams = {};
    HWND m_hWnd = 0;
    std::recursive_mutex m_kMutex;  // recording and draw state
    std::atomic<uintptr_t> m_aRenderKey{0};
    int m_iRenderThreadLogs = 0;
    uint32_t m_uiRenderThreadChanges = 0;
    int64_t m_iRenderThreadLogNs = 0;
    // Lock order: m_kMutex, m_kUploadMutex, m_kQueueMutex (every dkQueue* call).
    std::mutex m_kQueueMutex;
    std::mutex m_kUploadMutex;
    std::mutex m_kDeferMutex;
    std::mutex m_kIdMutex;

    DkDevice m_hDevice = nullptr;
    DkQueue m_hQueue = nullptr;
    Timeline m_kTimeline;
    // m_kDynHeap skips the GPU L2: the CPU writes next to what the GPU reads.
    MemHeap m_kImageHeap, m_kBufferHeap, m_kDynHeap;
    LinearPool m_kCmdPool, m_kUploadCmdPool, m_kMainPool, m_kUploadPool;
    CmdCtx m_kMain = {this, nullptr, 0, &m_kCmdPool, 0, 0};
    CmdCtx m_kUpload = {this, nullptr, 0, &m_kUploadCmdPool, 0, 0};
    uint64_t m_uiUploadSerial = 0;
    struct Deferred
    {
        uint64_t serial;
        MemHeap* heap;
        MemAlloc mem;
        uint32_t imageId;
    };
    std::vector<Deferred> m_kDeferred;
    std::vector<uint32_t> m_kFreeImageIds;
    uint32_t m_uiNextImageId = 1;

    MemAlloc m_kFixed;
    uint8_t* m_pFixedCpu = nullptr;
    DkGpuAddr m_uiFixedGpu = 0;
    uint32_t m_uiImageDescOff = 0, m_uiSamplerDescOff = 0, m_uiVSConstOff = 0, m_uiPSConstOff = 0, m_uiRSOff = 0,
             m_uiFFOff = 0, m_uiNullVtxOff = 0, m_uiQueryOff = 0;
    uint32_t m_uiVSConstSize = 0, m_uiPSConstSize = 0, m_uiRSSize = 0, m_uiFFSize = 0;
    std::unordered_map<uint64_t, uint32_t> m_kSamplerIds;
    uint32_t m_uiNextSamplerId = 0;
    std::vector<uint32_t> m_kFreeQuerySlots;
    struct QueryRelease
    {
        uint64_t serial;
        uint32_t slot;
    };
    std::vector<QueryRelease> m_kQueryReleases;

    ShaderLibrary m_kShaders;
    bool m_bShadersOk = false;
    std::thread m_kShaderWorker;
    std::mutex m_kShaderMutex;
    std::condition_variable m_kShaderCv;
    std::deque<ShaderProgram*> m_kShaderQueue;
    ShaderProgram* m_pShaderBusy = nullptr;
    bool m_bShaderStop = false;
    std::unordered_map<uint64_t, FFShader> m_kFFShaders;

    TexStorage m_kDummy2D, m_kDummyCube, m_kDummy3D;

    // Vertex, EASU, RCAS, fast mode (null if missing).
    const DkShader* m_apFsrShader[4] = {};
    int m_iFsrModeLogged = -1;
    bool m_bFsrTried = false, m_bFsrOk = false;
    uint32_t m_uiFsrSampler = 0;
    TexStorage m_kFsrMid;
    // Binding m_kZcullDummy makes the next real depth bind invalidate zcull.
    bool m_bCompress = true, m_bZcull = true, m_bZcullStale = false;
    uint32_t m_uiZcullShaderDepth = 0;
    bool m_bZcullLowClearLogged = false, m_bZcullGreaterLogged = false;
    TexStorage m_kZcullDummy;
    TexStorage m_kBlitScratch;
    bool BlitScratch(TexStorage& ss, uint32_t uiW, uint32_t uiH);

    DkSwapchain m_hSwapchain = nullptr;
    DkImage m_akSwapImages[kSwapImages];
    MemAlloc m_akSwapMem[kSwapImages];
    uint32_t m_uiSwapW = 0, m_uiSwapH = 0;
    bool m_bSwapDocked = false;
    uint32_t m_uiVSyncSerial = ~0u;
    bool m_bGammaIdentity = true;
    uint32_t m_uiGammaLogs = 0;
    int64_t m_iStatAcquireNs = 0;
    const DkShader* m_pGammaShader = nullptr;
    bool m_bGammaTried = false;
    bool PresentGamma(TexStorage& kBack, const DkImageView& kDst, const DkImageRect& kDstRect);
    // VIBLIVION_DK_SHADERBLIT: 0 never, 1 always, 2 scaling blits only.
    int m_iShaderBlit = 2;
    bool m_bBlitTried = false;
    const DkShader* m_pBlitShader = nullptr;
    uint32_t m_uiBlitPointSampler = 0;
    bool ShaderBlit(TexStorage& ss, const DkImageRect& kSrcRect, const DkImageView& kDst, const DkImageRect& kDstRect,
                    bool bLinear);
    D3DGAMMARAMP m_kGammaRamp = {};

    DSurface* m_pBackBuffer = nullptr;
    DSurface* m_pAutoDepth = nullptr;
    // Multisampled back buffer: once the scene is resolved out of it, the rest of the frame (image space, HUD) draws
    // into these single-sample images, swapped into the back buffer's storage until Present.
    DSurface* m_pBackBuffer1x = nullptr;
    DSurface* m_pAutoDepth1x = nullptr;
    bool m_bBackBufferSingle = false;
    bool m_bDepth1xClear = false;  // the single-sample depth starts the frame cleared
    void SwapBackBufferSamples();

    // ---- D3D9 state ----
    DWORD m_adwRS[256];
    DWORD m_adwTSS[8][33];
    DWORD m_adwSS[kMaxStages][14];
    BaseTexture* m_apTextures[kMaxStages] = {};
    D3DMATRIX m_akTransforms[512];
    D3DVIEWPORT9 m_kViewport = {};
    RECT m_kScissor = {};
    D3DMATERIAL9 m_kMaterial = {};
    std::vector<D3DLIGHT9> m_kLights;
    std::vector<bool> m_kLightEnabled;
    float m_aafClipPlanes[6][4] = {};
    DVertexDecl* m_pDecl = nullptr;
    DWORD m_dwFVF = 0;
    std::unordered_map<DWORD, DVertexDecl*> m_kFVFDecls;
    DVertexShader* m_pVS = nullptr;
    DPixelShader* m_pPS = nullptr;
    struct Stream
    {
        DVertexBuffer* vb = nullptr;
        UINT offset = 0, stride = 0;
    };
    Stream m_akStreams[kMaxStreams];
    DIndexBuffer* m_pIB = nullptr;
    float m_afVSConstF[256][4];
    int m_aiVSConstI[16][4];
    uint32_t m_uiVSConstB = 0;
    float m_afPSConstF[224][4];
    int m_aiPSConstI[16][4];
    uint32_t m_uiPSConstB = 0;
    DSurface* m_apRT[kMaxRenderTargets] = {};
    DSurface* m_pDS = nullptr;

    // ---- what the main list holds (re-sent after each submission) ----
    bool m_bEmitAll = true;
    bool m_bRTDirty = true, m_bStateDirty = true, m_bViewportDirty = true;
    bool m_bInTransfer = false, m_bDrawnSinceBarrier = false;
    bool m_bBarrierAll = false;
    bool m_bDiagDepthClamp = false;
    float m_fDiagMaxLod = -1.0f;
    // VIBLIVION_DK_NOCACHE mask (README).
    uint32_t m_uiDiagNoCache = 0;
    bool m_bNoQuery = false, m_bTraceArmed = false;
    uint32_t m_uiDiagKill = 0;
    uint64_t m_uiDiagKilled = 0;
    bool DiagKilled() const;
    FILE* m_pTrace = nullptr;
    int64_t m_iTraceDelayNs = 0, m_iTraceStartNs = -1;
    uint32_t m_uiTraceFrames = 0, m_uiTraceDraw = 0;
    int m_iTraceQueryLogs = 0;
    void TraceInit();
    void TracePresent();
    void Trace(const char* pFormat, ...);
    void TraceTargets(const char* pWhy);
    void TraceSurfaces(const char* pWhat, DSurface* s, const RECT& kS, DSurface* d, const RECT& kD, DWORD dwX);
    void TraceDraw(D3DPRIMITIVETYPE eType, uint32_t uiCount, uint32_t uiFirst, int32_t iBase, bool bIndexed,
                   const DxsoShaderInfo* pVSInfo, const DxsoShaderInfo* pPSInfo);
    void TraceQuery(const void* pQuery, const char* pWhat, uint64_t uiValue);
    bool m_bDumpArmed = false, m_bDumping = false, m_bDumpEnded = false;
    int64_t m_iDumpDelayNs = 0, m_iDumpStartNs = -1;
    uint32_t m_uiDumpFiles = 0, m_uiDumpIdCount = 0;
    uint32_t m_auiDumpIds[16] = {};
    FILE* m_pDumpIndex = nullptr;
    void DumpPresent();
    void DumpBeforeDraw();
    // A dump submits the list: call before a draw tags or allocates.
    void DumpCheck()
    {
        if (m_bDumpArmed && m_iDumpStartNs >= 0)
            DumpBeforeDraw();
    }
    void DumpAfterDraw();
    void DumpStorage(TexStorage* s, uint32_t uiSub, const char* pWhen);
    bool SaveStorage(TexStorage& t, uint32_t uiSub, bool bGamma, const char* pDestFile);
    enum GpuMarkKind
    {
        GPU_LIST_START,
        GPU_LIST_END,
        GPU_PASS,  // pName for passes bound outside BindRenderTargets
        GPU_DRAW,
    };
    struct GpuTime;
    GpuTime* m_pGpuTime = nullptr;
    void GpuTimeInit();
    void GpuTimeShutdown();
    void GpuMark(GpuMarkKind eKind, const char* pName = nullptr);
    void GpuTimeFrameEnd(uint64_t uiFrameSerial);
    void GpuTimeReport(std::string& kOut);
    void GpuTimeCollect(bool bWait);
    bool m_bGpuDrawMarks = false;
    enum : uint8_t
    {
        GPU_EV_BARRIER = 1,
        GPU_EV_BIND = 2,
        GPU_EV_CLEAR = 4,
        GPU_EV_COPY = 8,
        GPU_EV_LIST = 16,
    };
    uint8_t m_uiGpuEvents = 0;
    void GpuMarkDraw(D3DPRIMITIVETYPE eType, uint32_t uiCount);
    void GpuDrawReport();
    void GpuSlowReport(FILE* pFile);
    // A descriptor was written: the next draw invalidates the caches.
    std::atomic<bool> m_aDescWritten{false};
    void FlushDescriptors(DkCmdBuf c)
    {
        if (m_aDescWritten.load(std::memory_order_relaxed) && m_aDescWritten.exchange(false))
            dkCmdBufBarrier(c, DkBarrier_None, DkInvalidateFlags_Descriptors);
    }
    void DiagBarrier(DkCmdBuf c)
    {
        if (m_bBarrierAll)
            FullBarrier(c, DkInvalidateFlags_Image | DkInvalidateFlags_Shader | DkInvalidateFlags_L2Cache |
                               DkInvalidateFlags_Descriptors);
    }
    // Copied into L2-cached memory: dirty lines would overwrite CPU writes.
    bool m_bBufferCopied = false, m_bUploadBufferCopied = false;
    // Bit n = c<n>.
    uint64_t m_auiVSDirty[4] = {~0ull, ~0ull, ~0ull, ~0ull}, m_auiPSDirty[4] = {~0ull, ~0ull, ~0ull, ~0ull};
    bool m_bVSHeaderDirty = true, m_bPSHeaderDirty = true, m_bRSDirty = true, m_bFFDirty = true;
    bool m_bFFKeyDirty = true;
    bool m_bFFBlockValid = false;
    vk::FFStateBlock m_kLastFFBlock;
    vk::FFVSKey m_kLastFFVSKey;
    vk::FFPSKey m_kLastFFPSKey;
    const FFShader* m_pLastFFVSHit = nullptr;
    const FFShader* m_pLastFFPSHit = nullptr;
    bool m_bLastFFClip = false;
    uint32_t m_auiSamplerIds[kMaxStages] = {};  // id + 1; 0 = rebuild from m_adwSS
    int m_iSamplerAniso = 0;
    const DkShader* m_apBoundShader[2] = {};
    DkResHandle m_akBoundTex[2][16] = {};
    uint32_t m_auiBoundTexValid[2] = {};
    // Per stage (0 pixel, 1 vertex): unchanged, PrepareDraw skips the bind.
    struct StageBindKey
    {
        uint32_t gen = ~0u;
        uint64_t serial = 0;
        uint32_t mask = 0;
        vk::DxsoSamplerType types[16] = {};
    };
    StageBindKey m_akStageBindKey[2];
    uint64_t m_uiStatSincePresent = 0, m_uiStatConstPushes0 = 0, m_uiStatConstBytes0 = 0;
    uint32_t m_uiStatAllocWaits = 0, m_uiStatReadbacks = 0;
    DkVtxAttribState m_akBoundAttribs[16] = {};
    uint32_t m_uiBoundAttribCount = 0;
    DkVtxBufferState m_akBoundBufState[16] = {};
    DkBufExtents m_akBoundVB[16] = {};
    uint32_t m_uiBoundVBValid = 0;
    DkGpuAddr m_uiBoundIB = DK_GPU_ADDR_INVALID;
    DkIdxFormat m_eBoundIBFormat = DkIdxFormat_Uint16;
    DkRasterizerState m_kLastRaster = {};
    DkDepthStencilState m_kLastDS = {};
    DkColorState m_kLastColor = {};
    DkColorWriteState m_kLastWrite = {};
    uint32_t m_uiRSWriteMask = 0xFFFF;
    DkBlendState m_kLastBlend = {};
    uint32_t m_auiLastStencil[6] = {};
    float m_afLastBias[2] = {}, m_afLastBlendConst[4] = {}, m_fLastAlphaRef = -1.0f;
    DkViewport m_kLastViewport = {};
    DkScissor m_kLastScissor = {};
    DkMsMode m_eBoundMs = DkMsMode_1x;  // kept by the queue across lists
    bool m_bLastNoDstAlpha = false;

    const FFShader* m_pFFVS = nullptr;
    const FFShader* m_pFFPS = nullptr;
    std::vector<D3DLIGHT9> m_kFFLights;
    const DkShader* m_pAttrShader = nullptr;
    uint64_t m_uiAttrDeclHash = 0;
    DkVtxAttribState m_akAttrs[16] = {};
    uint32_t m_uiAttrCount = 0, m_uiAttrStreams = 0;
    DkGpuAddr m_uiDrawIB = DK_GPU_ADDR_INVALID;
    DkIdxFormat m_eDrawIBFormat = DkIdxFormat_Uint16;
    uint64_t m_auiFrameSerials[8] = {};  // for the iRHIQueueDepth throttle

    // ---- stats ----
    uint64_t m_uiPresents = 0;
    uint32_t m_uiFrameDraws = 0;
    enum
    {
        SKIP_DECL,
        SKIP_VS,
        SKIP_PS,
        SKIP_EMPTY,
        SKIP_ARGS,
        SKIP_COUNT
    };
    uint32_t m_auiSkips[SKIP_COUNT] = {};
    uint64_t m_uiDraws = 0;
    int64_t m_iFrameStartNs = 0;
    bool m_bLoggedNoDecl = false;
    std::atomic<int64_t> m_aTexCpuBytes{0};
    std::atomic<int64_t> m_aMirrorBytes{0};
};

class DInstance : public RefCounted<Instance>
{
public:
    Backend GetBackend() override { return BACKEND_DEKO3D; }
    UINT GetAdapterCount() override { return 1; }
    HRESULT GetAdapterIdentifier(UINT Adapter, DWORD Flags, D3DADAPTER_IDENTIFIER9* pIdentifier) override;
    UINT GetAdapterModeCount(UINT Adapter, D3DFORMAT Format) override;
    HRESULT EnumAdapterModes(UINT Adapter, D3DFORMAT Format, UINT Mode, D3DDISPLAYMODE* pMode) override;
    HRESULT GetAdapterDisplayMode(UINT Adapter, D3DDISPLAYMODE* pMode) override;
    HRESULT CheckDeviceType(UINT Adapter, D3DDEVTYPE DevType, D3DFORMAT AdapterFormat, D3DFORMAT BackBufferFormat,
                            BOOL bWindowed) override;
    HRESULT CheckDeviceFormat(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat, DWORD Usage,
                              D3DRESOURCETYPE RType, D3DFORMAT CheckFormat) override;
    HRESULT CheckDeviceMultiSampleType(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT SurfaceFormat, BOOL Windowed,
                                       D3DMULTISAMPLE_TYPE MultiSampleType, DWORD* pQualityLevels) override;
    HRESULT CheckDepthStencilMatch(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat,
                                   D3DFORMAT RenderTargetFormat, D3DFORMAT DepthStencilFormat) override;
    HRESULT GetDeviceCaps(UINT Adapter, D3DDEVTYPE DeviceType, D3DCAPS9* pCaps) override;
    HMONITOR GetAdapterMonitor(UINT Adapter) override { return Adapter == 0 ? (HMONITOR)1 : 0; }
    HRESULT CreateDevice(UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow, DWORD BehaviorFlags,
                         D3DPRESENT_PARAMETERS* pPresentationParameters, Device** ppReturnedDeviceInterface) override;
};

void CurrentDisplaySize(uint32_t& w, uint32_t& h);

extern DDevice* g_pDevice;
extern DInstance* g_pInstance;

void GetFrameTotals(uint64_t& auiPresents, double& afGpuWaitMs);
void TakeGpuTimeStats(double& fSumMs, double& fP95Ms, uint32_t& uiFrames);
FrameStats TakeFrameStats();
void ShutdownForExit();

}  // namespace dk
}  // namespace rhi

#endif
