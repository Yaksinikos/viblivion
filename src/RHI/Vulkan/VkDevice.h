// Vulkan RHI backend: device, resources and state. Implements the D3D9-shaped rhi::Device contract on Vulkan 1.3
// (dynamic rendering, synchronization2, extended dynamic state, push descriptors).
//
// Execution model: one graphics queue, kFrames command-buffer slots in flight. Each slot has a main command buffer
// (draws, in API order), an upload command buffer (copies into resources the main buffer has not touched yet in this
// slot; submitted first), a fence and a host-visible ring for constants, UP vertices and staging. A submission serial
// counts submits; resources remember the serial that last used them so locks and destruction wait only as needed.
// All entry points take the device mutex (D3D9 MULTITHREADED semantics: the game creates and locks resources from
// its loader threads).
#pragma once

#include "RHI/Vulkan/VkCommon.h"
struct AsyncFile;   // AsyncFile.h
#include "RHI/Vulkan/VkFormats.h"
#include "RHI/Vulkan/DxsoTranslator.h"
#include "RHI/Vulkan/ShaderCompiler.h"
#include "RHI/Vulkan/VkFixedFunction.h"
#include "RHI/Vulkan/VkShaderInterface.h"

#include <condition_variable>
#include <deque>
#include <map>
#include <set>
#include <atomic>
#ifndef _WIN32
#include <pthread.h>
#endif
#include <functional>
#include <thread>

namespace rhi
{
namespace vk
{
// Where the command stream worker is, for the stall report (VkFront.cpp).
extern std::atomic<const char*> g_pWorkerStage;
extern std::atomic<int64_t> g_aStatGpuUs;   // GPU time of profiled frames (rhi::TakeFrameStats)
extern std::atomic<uint32_t> g_aStatGpuFrames;
extern std::atomic<uint32_t> g_aStatPasses;
// Main thread and worker handshake for the stats overlay (rhi::TakeFrameStats): QPC ticks or ns, summed per frame.
extern std::atomic<int64_t> g_aStatWorkerWall, g_aStatWorkerIdle, g_aStatMainThrottle, g_aStatAcquire;
extern std::atomic<uint64_t> g_aStatWorkerCpuNs, g_aStatMainCpuNs, g_aStatQueueDepth;
// CPU time the calling thread has run, in ns (0 where the platform has no per-thread clock).
uint64_t ThreadCpuNs();

class VulkanInstance;
class VulkanDevice;
class VkTextureObj;
class VkCubeTextureObj;
class VkVolumeTextureObj;
class VkSurfaceObj;

enum : uint32_t
{
    kFrames = 3,
    kMaxRenderTargets = 4,
    kMaxStreams = 16,
    kNullStream = 16,       // Vulkan binding used for declaration-less (missing) attributes
    kMaxTextureStages = 20,  // 16 pixel samplers + 4 vertex samplers (D3DVERTEXTEXTURESAMPLER0 = 257 maps to 16)
};

// ---- GPU memory objects -------------------------------------------------------------------------------------------

struct GpuImage
{
    VkImage image = VK_NULL_HANDLE;
    VmaAllocation alloc = VK_NULL_HANDLE;
    VkFormat format = VK_FORMAT_UNDEFINED;
    VkImageAspectFlags aspect = 0;
    VkImageType type = VK_IMAGE_TYPE_2D;
    VkImageViewType viewType = VK_IMAGE_VIEW_TYPE_2D;
    VkImageUsageFlags usage = 0;
    uint32_t width = 0, height = 0, depth = 1, levels = 1, layers = 1, samples = 1;
    VkImageLayout layout = VK_IMAGE_LAYOUT_UNDEFINED;
    VkImageView sampledView = VK_NULL_HANDLE;
    uint64_t lastUse = 0;  // serial of the last command buffer (main or upload) that used it
    uint64_t lastMainUse = 0;  // serial of the last main command buffer that used it
};

struct GpuBuffer
{
    VkBuffer buffer = VK_NULL_HANDLE;
    VmaAllocation alloc = VK_NULL_HANDLE;
    uint8_t* mapped = nullptr;
    VkDeviceSize size = 0;
    uint64_t lastUse = 0;
};

// ---- textures and surfaces ----------------------------------------------------------------------------------------

// Storage shared by the three texture kinds and standalone surfaces: the Vulkan image (unless the pool is
// SYSTEMMEM/SCRATCH) and CPU copies of subresources in D3D9 layout (lock memory, system-memory resources).
struct TexStorage
{
    VulkanDevice* device = nullptr;
    D3DRESOURCETYPE type = D3DRTYPE_TEXTURE;
    D3DFORMAT d3dFormat = D3DFMT_UNKNOWN;
    const FormatInfo* fmt = nullptr;
    D3DPOOL pool = D3DPOOL_DEFAULT;
    DWORD usage = 0;
    uint32_t width = 1, height = 1, depth = 1, levels = 1, faces = 1, samples = 1;
    bool hasImage = false;
    GpuImage img;
    std::vector<uint8_t*> cpu;        // per subresource (face * levels + level), D3D9 layout; null until needed
    std::vector<DWORD> lockFlags;     // per subresource; ~0u = not locked
    std::vector<VkImageView> attachmentViews;  // per subresource, created on first use as a render target
    std::vector<VkSurfaceObj*> surfaces;       // child surfaces of texture levels, owned here
    DWORD priority = 0, lod = 0;
    bool holdsDeviceRef = false;  // D3D9 resources keep their device alive; internal ones do not
    Unknown* owner = nullptr;     // the texture/surface object that owns this storage (commands hold a ref)

    uint32_t SubCount() const { return levels * faces; }
    uint32_t LevelWidth(uint32_t l) const { return MipDim(width, l); }
    uint32_t LevelHeight(uint32_t l) const { return MipDim(height, l); }
    uint32_t LevelDepth(uint32_t l) const { return MipDim(depth, l); }
    uint32_t SubPitch(uint32_t l) const { return FormatPitch(*fmt, LevelWidth(l)); }
    size_t SubSize(uint32_t l) const { return (size_t)SubPitch(l) * FormatRows(*fmt, LevelHeight(l)) * LevelDepth(l); }
    void GetDesc(uint32_t uiLevel, D3DSURFACE_DESC* pDesc) const;
    HRESULT Lock(uint32_t uiSub, D3DLOCKED_RECT* pLocked, const RECT* pRect, DWORD dwFlags, D3DLOCKED_BOX* pBox = 0,
                 const D3DBOX* pInBox = 0);
    HRESULT Unlock(uint32_t uiSub);
    VkSurfaceObj* GetSurface(uint32_t uiSub, BaseTexture* pContainer);
    void Destroy();
    void DestroyLocked();
};

class VkTextureObj : public RefCounted<Texture>
{
public:
    TexStorage s;
    ~VkTextureObj() { s.Destroy(); }
    HRESULT GetDevice(Device** ppDevice) override;
    DWORD SetPriority(DWORD p) override { DWORD o = s.priority; s.priority = p; return o; }
    DWORD GetPriority() override { return s.priority; }
    void PreLoad() override {}
    D3DRESOURCETYPE GetType() override { return D3DRTYPE_TEXTURE; }
    DWORD SetLOD(DWORD l) override { DWORD o = s.lod; s.lod = l; return o; }
    DWORD GetLOD() override { return s.lod; }
    DWORD GetLevelCount() override { return s.levels; }
    HRESULT SetAutoGenFilterType(D3DTEXTUREFILTERTYPE) override { return D3D_OK; }
    D3DTEXTUREFILTERTYPE GetAutoGenFilterType() override { return D3DTEXF_LINEAR; }
    void GenerateMipSubLevels() override;
    HRESULT GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc) override;
    HRESULT GetSurfaceLevel(UINT Level, Surface** ppSurfaceLevel) override;
    HRESULT LockRect(UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags) override;
    HRESULT UnlockRect(UINT Level) override;
    HRESULT AddDirtyRect(const RECT*) override { return D3D_OK; }
};

class VkCubeTextureObj : public RefCounted<CubeTexture>
{
public:
    TexStorage s;
    ~VkCubeTextureObj() { s.Destroy(); }
    HRESULT GetDevice(Device** ppDevice) override;
    DWORD SetPriority(DWORD p) override { DWORD o = s.priority; s.priority = p; return o; }
    DWORD GetPriority() override { return s.priority; }
    void PreLoad() override {}
    D3DRESOURCETYPE GetType() override { return D3DRTYPE_CUBETEXTURE; }
    DWORD SetLOD(DWORD l) override { DWORD o = s.lod; s.lod = l; return o; }
    DWORD GetLOD() override { return s.lod; }
    DWORD GetLevelCount() override { return s.levels; }
    HRESULT SetAutoGenFilterType(D3DTEXTUREFILTERTYPE) override { return D3D_OK; }
    D3DTEXTUREFILTERTYPE GetAutoGenFilterType() override { return D3DTEXF_LINEAR; }
    void GenerateMipSubLevels() override;
    HRESULT GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc) override;
    HRESULT GetCubeMapSurface(D3DCUBEMAP_FACES FaceType, UINT Level, Surface** ppCubeMapSurface) override;
    HRESULT LockRect(D3DCUBEMAP_FACES FaceType, UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect,
                     DWORD Flags) override;
    HRESULT UnlockRect(D3DCUBEMAP_FACES FaceType, UINT Level) override;
};

class VkVolumeTextureObj : public RefCounted<VolumeTexture>
{
public:
    TexStorage s;
    ~VkVolumeTextureObj() { s.Destroy(); }
    HRESULT GetDevice(Device** ppDevice) override;
    DWORD SetPriority(DWORD p) override { DWORD o = s.priority; s.priority = p; return o; }
    DWORD GetPriority() override { return s.priority; }
    void PreLoad() override {}
    D3DRESOURCETYPE GetType() override { return D3DRTYPE_VOLUMETEXTURE; }
    DWORD SetLOD(DWORD l) override { DWORD o = s.lod; s.lod = l; return o; }
    DWORD GetLOD() override { return s.lod; }
    DWORD GetLevelCount() override { return s.levels; }
    HRESULT SetAutoGenFilterType(D3DTEXTUREFILTERTYPE) override { return D3D_OK; }
    D3DTEXTUREFILTERTYPE GetAutoGenFilterType() override { return D3DTEXF_LINEAR; }
    void GenerateMipSubLevels() override {}
    HRESULT GetLevelDesc(UINT Level, D3DVOLUME_DESC* pDesc) override;
    HRESULT LockBox(UINT Level, D3DLOCKED_BOX* pLockedVolume, const D3DBOX* pBox, DWORD Flags) override;
    HRESULT UnlockBox(UINT Level) override;
};

// A texture level / cube face (reference counted through its container) or a standalone surface that owns its
// storage (render target, depth-stencil, offscreen plain, back buffer).
class VkSurfaceObj : public Surface
{
public:
    VkSurfaceObj(TexStorage* pStorage, uint32_t uiSub, BaseTexture* pContainer)
        : m_pStorage(pStorage), m_uiSub(uiSub), m_pContainer(pContainer), m_lRef(1)
    {
    }
    ~VkSurfaceObj();
    ULONG AddRef() override;
    ULONG Release() override;
    HRESULT GetDevice(Device** ppDevice) override;
    DWORD SetPriority(DWORD p) override { return m_pStorage->priority = p; }
    DWORD GetPriority() override { return m_pStorage->priority; }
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
    VkImageView AttachmentView();

    TexStorage* m_pStorage;
    uint32_t m_uiSub;
    BaseTexture* m_pContainer;  // null for standalone surfaces
    bool m_bOwnsStorage = false;
    D3DMULTISAMPLE_TYPE m_eMultiSample = D3DMULTISAMPLE_NONE;
    volatile LONG m_lRef;
};

// ---- buffers ------------------------------------------------------------------------------------------------------

class VkBufferObj
{
public:
    VulkanDevice* m_pDevice = nullptr;
    UINT m_uiLength = 0;
    DWORD m_dwUsage = 0;
    D3DPOOL m_ePool = D3DPOOL_DEFAULT;
    GpuBuffer m_kCurrent;        // API threads: the memory Lock returns
    GpuBuffer m_kWorkerCurrent;  // CS worker: the memory draws bind (follows m_kCurrent through the stream)
    struct Retired
    {
        GpuBuffer buf;
        uint64_t apiFrame;  // reusable once the GPU has finished this API frame
    };
    std::vector<Retired> m_kRetired;
    std::atomic<uint32_t> m_aRetiredCount{0};
    uint64_t m_uiApiUseFrame = 0;  // last API frame that drew from it
    bool m_bLocked = false;
    // Non-dynamic buffers behave like D3D9's managed pool: locks return a cached CPU copy (the engine reads locked
    // memory, slow on write-combined memory) and Unlock writes the range, or streams it through the staging ring
    // when the GPU may still read the buffer. The copy is kept only for buffers locked more than once.
    Unknown* m_pOwner = nullptr;
    uint8_t* m_pShadow = nullptr;
    bool m_bWritten = false, m_bKeepShadow = false;
    UINT m_uiLockOffset = 0, m_uiLockSize = 0;
    DWORD m_dwLockFlags = 0;
    bool UsesShadow() const { return !(m_dwUsage & D3DUSAGE_DYNAMIC); }

    bool Init(VulkanDevice* pDevice, UINT uiLength, DWORD dwUsage, D3DPOOL ePool, VkBufferUsageFlags eVkUsage);
    HRESULT LockImpl(UINT uiOffset, UINT uiSize, void** ppData, DWORD dwFlags);
    void UnlockImpl();
    void DestroyImpl();
    void DestroyLocked();
    VkBufferUsageFlags m_eVkUsage = 0;
};

class VkVertexBufferObj : public RefCounted<VertexBuffer>, public VkBufferObj
{
public:
    DWORD m_dwFVF = 0;
    ~VkVertexBufferObj() { DestroyImpl(); }
    HRESULT GetDevice(Device** ppDevice) override;
    DWORD SetPriority(DWORD) override { return 0; }
    DWORD GetPriority() override { return 0; }
    void PreLoad() override {}
    D3DRESOURCETYPE GetType() override { return D3DRTYPE_VERTEXBUFFER; }
    HRESULT Lock(UINT OffsetToLock, UINT SizeToLock, void** ppbData, DWORD Flags) override
    {
        return LockImpl(OffsetToLock, SizeToLock, ppbData, Flags);
    }
    HRESULT Unlock() override;
    HRESULT GetDesc(D3DVERTEXBUFFER_DESC* pDesc) override;
};

class VkIndexBufferObj : public RefCounted<IndexBuffer>, public VkBufferObj
{
public:
    D3DFORMAT m_eFormat = D3DFMT_INDEX16;
    ~VkIndexBufferObj() { DestroyImpl(); }
    HRESULT GetDevice(Device** ppDevice) override;
    DWORD SetPriority(DWORD) override { return 0; }
    DWORD GetPriority() override { return 0; }
    void PreLoad() override {}
    D3DRESOURCETYPE GetType() override { return D3DRTYPE_INDEXBUFFER; }
    HRESULT Lock(UINT OffsetToLock, UINT SizeToLock, void** ppbData, DWORD Flags) override
    {
        return LockImpl(OffsetToLock, SizeToLock, ppbData, Flags);
    }
    HRESULT Unlock() override;
    HRESULT GetDesc(D3DINDEXBUFFER_DESC* pDesc) override;
};

// ---- shaders, declarations, queries -------------------------------------------------------------------------------

class VkVertexDeclObj : public RefCounted<VertexDeclaration>
{
public:
    std::vector<D3DVERTEXELEMENT9> m_kElements;  // including D3DDECL_END
    uint64_t m_uiHash = 0;
    HRESULT GetDeclaration(D3DVERTEXELEMENT9* pElement, UINT* pNumElements) override;
};

struct ShaderModule
{
    VkShaderModule module = VK_NULL_HANDLE;
    DxsoShaderInfo info;
    uint64_t hash = 0;
    // Engine shaders build on the shader workers: kQueued -> kBuilding -> kReady (module null if it failed).
    enum { kReady, kQueued, kBuilding };
    std::atomic<int> state{kReady};
    const std::vector<DWORD>* code = nullptr;
    Unknown* owner = nullptr;  // owning VkVertexShaderObj/VkPixelShaderObj (pinned by PrewarmMain)
    bool (*ownerTryAddRef)(Unknown*) = nullptr;
    bool pixel = false;
    uint8_t ff = 0;          // fixed function: ffKey is its FFVSKey/FFPSKey (pipeline manifest)
    VkShaderModule moduleNoClip = VK_NULL_HANDLE;  // vertex shaders: the same without gl_ClipDistance
    uint16_t psInMask = 0xFFFF;  // pixel shaders: bit n = varying location n read
    uint8_t ffKey[128];
};

class VkVertexShaderObj : public RefCounted<VertexShader>
{
public:
    std::vector<DWORD> m_kCode;
    ShaderModule m_kModule;
    VulkanDevice* m_pDevice = nullptr;
    ~VkVertexShaderObj();
    HRESULT GetFunction(void* pData, UINT* pSizeOfData) override;
};

class VkPixelShaderObj : public RefCounted<PixelShader>
{
public:
    std::vector<DWORD> m_kCode;
    ShaderModule m_kModule;
    VulkanDevice* m_pDevice = nullptr;
    ~VkPixelShaderObj();
    HRESULT GetFunction(void* pData, UINT* pSizeOfData) override;
};

// Occlusion queries count samples with Vulkan occlusion queries. A query may span several render passes (the
// backend ends passes for transfers and target changes), so each pass gets a segment (a pool slot) and the result is
// their sum. Event queries complete at once (the backend never needs the engine to wait on the GPU).
class VkQueryObj : public RefCounted<Query>
{
public:
    VulkanDevice* m_pDevice = nullptr;
    D3DQUERYTYPE m_eType = D3DQUERYTYPE_EVENT;
    ~VkQueryObj();
    D3DQUERYTYPE GetType() override { return m_eType; }
    DWORD GetDataSize() override;
    HRESULT Issue(DWORD dwIssueFlags) override;
    HRESULT GetData(void* pData, DWORD dwSize, DWORD dwGetDataFlags) override;
    // API thread
    uint32_t m_uiApiGen = 0;
    bool m_bFlushRequested = false;
    // worker
    std::vector<uint32_t> m_kSlots;
    bool m_bOpenSegment = false, m_bOverflow = false;
    uint64_t m_uiLastSerial = 0;
    // worker -> API: generation and command-buffer serial of the last END (0 = not ended)
    std::atomic<uint32_t> m_aEndGen{0};
    std::atomic<uint64_t> m_aEndSerial{0};
};

// ---- pipeline state ----------------------------------------------------------------------------------------------

struct VertexAttribKey
{
    uint8_t location, binding, format8, pad;  // format8 = index into the decl-type table
    uint16_t offset, pad2;
};

struct PipelineKey
{
    VkShaderModule vs, ps;
    VkFormat rtFormats[kMaxRenderTargets];
    VkFormat dsFormat;
    uint32_t attribCount;
    VertexAttribKey attribs[16];
    uint32_t bindingMask;  // Vulkan bindings used (streams + null stream)
    uint8_t topology;
    uint8_t fillMode;
    uint8_t blendEnable;
    uint8_t separateAlpha;
    uint8_t srcBlend, dstBlend, blendOp, srcBlendAlpha, dstBlendAlpha, blendOpAlpha;
    uint8_t writeMask[kMaxRenderTargets];
    uint8_t samples;  // 0 = 1
    uint8_t alphaTest;  // the fragment shader keeps its alpha test (specialization constant 0, kGlslPixelHelpers)
    uint8_t noClip;  // vs is the variant without user clip distances (no clip plane enabled); 2: also trimmed to ps
};

struct PipelineKeyHash
{
    size_t operator()(const PipelineKey& k) const
    {
        static_assert(sizeof(PipelineKey) % 8 == 0, "PipelineKey is hashed in 8-byte words");
        const uint64_t* p = (const uint64_t*)&k;
        uint64_t h = 0x9E3779B97F4A7C15ull;
        for (size_t i = 0; i < sizeof(k) / 8; i++)
        {
            h ^= p[i] + 0x9E3779B97F4A7C15ull + (h << 6) + (h >> 2);
            h *= 0xFF51AFD7ED558CCDull;
        }
        return (size_t)(h ^ (h >> 33));
    }
};
struct PipelineKeyEq
{
    bool operator()(const PipelineKey& a, const PipelineKey& b) const { return !memcmp(&a, &b, sizeof(a)); }
};

typedef std::unordered_map<PipelineKey, VkPipeline, PipelineKeyHash, PipelineKeyEq> PipelineMap;

// One pipeline a draw created, its shaders named by content (VkPrewarm.cpp): package shaders by GLSL hash, fixed
// function by generator key. Persisted in pipelines.manifest and built again at start-up.
struct PipelineRecord
{
    uint64_t vsHash, psHash;
    uint8_t vsFF, psFF, pad[6];
    uint8_t vsKey[64], psKey[128];
    PipelineKey key;  // vs and ps zeroed
};

inline bool HasStencilFormat(VkFormat e)
{
    return e == VK_FORMAT_D24_UNORM_S8_UINT || e == VK_FORMAT_D32_SFLOAT_S8_UINT ||
           e == VK_FORMAT_D16_UNORM_S8_UINT;
}

inline float DepthBiasScale(VkFormat e)
{
    return (e == VK_FORMAT_D16_UNORM || e == VK_FORMAT_D16_UNORM_S8_UINT) ? 65535.0f : 16777215.0f;
}

// The calling thread, cheaply (every API call compares it): a register read on the Switch, pthread_self elsewhere.
inline uintptr_t ThreadKey()
{
#ifdef _WIN32
    return GetCurrentThreadId();
#elif defined(__SWITCH__)
    uintptr_t u;
    __asm__ volatile("mrs %0, tpidrro_el0" : "=r"(u));   // the thread's TLS block, as armGetTls: one instruction
    return u;
#else
    return (uintptr_t)pthread_self();
#endif
}

// The device lock (D3D9 MULTITHREADED semantics). Measures how long the render thread waits for it while a loader
// thread holds it (profiler column lock_wait_ms).
class DeviceMutex
{
public:
    void lock()
    {
        if (m_k.try_lock())
            return;
        LARGE_INTEGER t0, t1;
        QueryPerformanceCounter(&t0);
        m_k.lock();
        QueryPerformanceCounter(&t1);
        if (GetCurrentThreadId() == m_dwRenderThread)
            m_iWaitTicks += t1.QuadPart - t0.QuadPart;
    }
    bool try_lock() { return m_k.try_lock(); }
    void unlock() { m_k.unlock(); }
    std::recursive_mutex m_k;
    DWORD m_dwRenderThread = 0;
    int64_t m_iWaitTicks = 0;  // written only by the render thread
};

// ---- device -------------------------------------------------------------------------------------------------------

struct FrameSlot
{
    VkCommandPool pool = VK_NULL_HANDLE;
    VkCommandBuffer main = VK_NULL_HANDLE, upload = VK_NULL_HANDLE;
    bool mainOpen = false, uploadOpen = false;
    VkFence fence = VK_NULL_HANDLE;
    VkSemaphore acquire = VK_NULL_HANDLE;
    uint64_t serial = 0;  // serial submitted from this slot (0 = never)
    uint64_t apiFrame = 0;  // API frame whose last submission this was (0 = mid-frame submission)
    GpuBuffer ring;
    VkDeviceSize ringOffset = 0;
    std::vector<GpuBuffer> overflow;  // extra ring buffers allocated when the ring ran out
    std::vector<std::function<void()>> deferred;  // run when this slot's serial completes
};

class VulkanDevice : public Device
{
public:
    VulkanDevice(VulkanInstance* pInstance);
    ~VulkanDevice();
    VulkanInstance* QInstance() const { return m_pInstance; }
    bool Init(HWND hFocusWindow, D3DPRESENT_PARAMETERS* pParams, std::string& error);

    // ---- rhi::Unknown / Device
    ULONG AddRef() override { return (ULONG)InterlockedIncrement(&m_lRef); }
    ULONG Release() override;
    Backend GetBackend() override { return BACKEND_VULKAN; }
    HRESULT TestCooperativeLevel() override { return D3D_OK; }
    UINT GetAvailableTextureMem() override { return 0x7FFFFFFF; }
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
    HRESULT W_GetRenderTargetData(Surface* pRenderTarget, Surface* pDestSurface);
    HRESULT StretchRect(Surface* pSourceSurface, const RECT* pSourceRect, Surface* pDestSurface,
                        const RECT* pDestRect, D3DTEXTUREFILTERTYPE Filter) override;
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
    HRESULT SetSoftwareVertexProcessing(BOOL bSoftware) override { m_bSoftwareVP = bSoftware; return D3D_OK; }
    BOOL GetSoftwareVertexProcessing() override { return m_bSoftwareVP; }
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
    HRESULT W_SaveSurfaceToFile(const char* pDestFile, Surface* pSrcSurface);

    // ---- worker side of the command stream: the state and draw implementations (run on the CS thread)
    HRESULT W_SetRenderTarget(DWORD RenderTargetIndex, Surface* pRenderTarget);
    HRESULT W_SetDepthStencilSurface(Surface* pNewZStencil);
    HRESULT W_Clear(DWORD Count, const D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z, DWORD Stencil);
    HRESULT W_Present(const RECT* pSourceRect, const RECT* pDestRect, HWND hDestWindowOverride,
                    const RGNDATA* pDirtyRegion);
    HRESULT W_SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix);
    HRESULT W_SetViewport(const D3DVIEWPORT9* pViewport);
    HRESULT W_SetMaterial(const D3DMATERIAL9* pMaterial);
    HRESULT W_SetLight(DWORD Index, const D3DLIGHT9* pLight);
    HRESULT W_LightEnable(DWORD Index, BOOL Enable);
    HRESULT W_SetClipPlane(DWORD Index, const float* pPlane);
    HRESULT W_SetRenderState(D3DRENDERSTATETYPE State, DWORD Value);
    HRESULT W_SetTexture(DWORD Stage, BaseTexture* pTexture);
    HRESULT W_SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value);
    HRESULT W_SetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value);
    HRESULT W_SetScissorRect(const RECT* pRect);
    HRESULT W_SetVertexDeclaration(VertexDeclaration* pDecl);
    HRESULT W_SetVertexShader(VertexShader* pShader);
    HRESULT W_SetPixelShader(PixelShader* pShader);
    HRESULT W_SetVertexShaderConstantF(UINT StartRegister, const float* pConstantData, UINT Vector4fCount);
    HRESULT W_SetVertexShaderConstantI(UINT StartRegister, const int* pConstantData, UINT Vector4iCount);
    HRESULT W_SetVertexShaderConstantB(UINT StartRegister, const BOOL* pConstantData, UINT BoolCount);
    HRESULT W_SetPixelShaderConstantF(UINT StartRegister, const float* pConstantData, UINT Vector4fCount);
    HRESULT W_SetPixelShaderConstantI(UINT StartRegister, const int* pConstantData, UINT Vector4iCount);
    HRESULT W_SetPixelShaderConstantB(UINT StartRegister, const BOOL* pConstantData, UINT BoolCount);
    HRESULT W_SetStreamSource(UINT StreamNumber, VertexBuffer* pStreamData, UINT OffsetInBytes, UINT Stride);
    HRESULT W_SetIndices(IndexBuffer* pIndexData);
    HRESULT W_DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount);
    HRESULT W_DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType, INT BaseVertexIndex, UINT MinVertexIndex,
                                 UINT NumVertices, UINT startIndex, UINT primCount);
    HRESULT W_DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount, const void* pVertexStreamZeroData,
                            UINT VertexStreamZeroStride);
    HRESULT W_DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex, UINT NumVertices,
                                   UINT PrimitiveCount, const void* pIndexData, D3DFORMAT IndexDataFormat,
                                   const void* pVertexStreamZeroData, UINT VertexStreamZeroStride);
    HRESULT StretchDepth(VkSurfaceObj* s, VkSurfaceObj* d, const RECT& sr, const RECT& dr);
    HRESULT W_StretchRect(Surface* pSourceSurface, const RECT* pSourceRect, Surface* pDestSurface,
                        const RECT* pDestRect, D3DTEXTUREFILTERTYPE Filter);
    HRESULT W_ColorFill(Surface* pSurface, const RECT* pRect, D3DCOLOR color);
    HRESULT W_Reset(D3DPRESENT_PARAMETERS* pPresentationParameters);
    HRESULT FsrUpscale(Surface* pSrc, Surface* pDst, float fSharpness, bool bFast) override;
    void W_FsrUpscale(Surface* pSrc, Surface* pDst, float fSharpness);
    void W_BeginEvent(const char* pName);
    void W_EndEvent();

    // ---- backend internals (VkDevice.cpp, VkResources.cpp, VkDraw.cpp)
    DeviceMutex m_kMutex;
    VulkanInstance* m_pInstance;
    VkInstance m_hInstance = VK_NULL_HANDLE;
    VkPhysicalDevice m_hPhysical = VK_NULL_HANDLE;
    VkDevice m_hDevice = VK_NULL_HANDLE;
    VkQueue m_hQueue = VK_NULL_HANDLE;  // graphics + present
    uint32_t m_uiQueueFamily = 0;
    VmaAllocator m_hAllocator = VK_NULL_HANDLE;
    VkPhysicalDeviceProperties m_kProps;
    VkFormat m_eDepthFallback = VK_FORMAT_D24_UNORM_S8_UINT;

    // frames and submission
    FrameSlot m_akFrames[kFrames];
    uint32_t m_uiFrame = 0;
    uint64_t m_uiSerial = 1;           // serial of the command buffers being recorded
    uint64_t m_uiCompleted = 0;        // highest serial known complete
    FrameSlot& Frame() { return m_akFrames[m_uiFrame]; }
    VkCommandBuffer MainCmd();
    VkCommandBuffer UploadCmd();
    // Command buffer for a copy into an image/buffer: the upload buffer if the main buffer has not used the
    // resource yet in this slot (keeps render passes intact), else the main buffer outside of rendering.
    VkCommandBuffer TransferCmdFor(GpuImage& kImg);
    void Submit(bool bPresentWait, VkSemaphore hSignal);
    void FlushAndWait();  // submit what is recorded and wait for the GPU to finish it
    void WaitSerial(uint64_t uiSerial);
    void PollCompleted();
    bool IsBusy(uint64_t uiSerial) const { return uiSerial > m_uiCompleted; }
    void Defer(std::function<void()> fn);  // runs once every command buffer recorded so far has completed
    // Host-visible transient memory for this slot (constants, UP vertices, staging).
    bool RingAlloc(VkDeviceSize uiSize, VkDeviceSize uiAlign, VkBuffer& hBuffer, VkDeviceSize& uiOffset,
                   uint8_t*& pMapped);

    // images
    bool CreateImage(TexStorage& s, VkImageUsageFlags eExtraUsage, std::string& error);
    void DestroyImage(GpuImage& kImg);
    void Transition(VkCommandBuffer hCmd, GpuImage& kImg, VkImageLayout eNew);
    VkImageLayout SampledLayout(const GpuImage& kImg) const;
    // Any thread: converts into a staging buffer and streams the copy to the worker.
    void UploadSub(TexStorage& s, uint32_t uiSub, const uint8_t* pData, uint32_t uiPitch);
    // Several subresources of one texture in one staging allocation and one command.
    struct UploadPart
    {
        uint32_t sub;
        const uint8_t* data;
        uint32_t pitch;
    };
    void UploadSubs(TexStorage& s, const UploadPart* pParts, uint32_t uiCount);
    struct StagingSlice
    {
        VkBuffer buffer;
        VkDeviceSize offset;
        uint8_t* mapped;
        GpuBuffer dedicated;  // set when the ring was full / too small: destroyed after the copy
        VmaAllocation alloc;
        uint32_t record;      // staging block (~0u for dedicated)
    };
    struct CopyRegion
    {
        uint32_t sub;
        VkDeviceSize offset;
    };
    void W_CopyStaging(TexStorage& s, const StagingSlice& kSlice, const std::vector<CopyRegion>& kRegions,
                       VkDeviceSize uiBytes);
    // Any thread: writes a buffer range through the staging ring (recorded in the upload command buffer).
    void UploadBufferRange(Unknown* pOwner, VkBuffer hDst, VkDeviceSize uiOffset, const void* pData, VkDeviceSize uiSize);
    void W_CopyBuffer(const StagingSlice& kSlice, VkBuffer hDst, VkDeviceSize uiOffset, VkDeviceSize uiSize);
    bool m_bUploadBufferCopies = false;  // the open upload command buffer wrote buffers: barrier before it ends
    std::vector<VkBuffer> m_kUploadCopyDsts;  // written since the last transfer barrier (copies are unordered)
    // Staging (any thread): host-visible blocks filled front to back. A block is reused once every copy from it is
    // recorded and complete; more blocks are added up to the cap, extra ones are freed after a while unused.
    // A loader that finds no space waits for the GPU (never the worker); the render thread never waits.
    struct StagingBlock
    {
        GpuBuffer buf;
        VkDeviceSize head = 0;
        uint32_t pending = 0;              // allocations whose copy is not recorded yet
        uint64_t gfxTag = 0, xferTag = 0;  // serial / transfer value of the last copy recorded from it
        uint64_t lastFrame = 0;            // API frame of the last allocation
    };
    std::vector<StagingBlock> m_kStaging;
    uint32_t m_uiStagingCur = 0;
    VkDeviceSize m_uiStagingBlock = 4ull << 20;
    uint32_t m_uiStagingBase = 4, m_uiStagingMax = 8;  // blocks kept / allowed
    std::mutex m_kStagingMutex;
    std::atomic<uint64_t> m_aCompletedSerial{0};
    std::atomic<uint64_t> m_aSubmittedSerial{0};
    std::atomic<bool> m_aXferFlushAsked{false}, m_aSubmitAsked{false};
    bool StagingAlloc(VkDeviceSize uiSize, StagingSlice& kOut);
    bool StagingBlockFree(const StagingBlock& b, uint64_t uiGfxDone, uint64_t uiXferDone) const;
    void W_StagingRecorded(uint32_t uiRecord, bool bXfer);
    void StagingTrim();  // worker, at Present
    // Transfer stream (worker): first uploads into fresh sampled images are recorded in batches submitted to a
    // transfer queue (a transfer-only family, else a second graphics-family queue, else the graphics queue) and
    // signal a timeline; the graphics submission waits for it. A different family uses ownership transfers.
    struct XferBatch
    {
        VkCommandPool pool = VK_NULL_HANDLE;
        VkCommandBuffer cmd = VK_NULL_HANDLE;
        uint64_t value = 0;  // timeline value it signals
        bool open = false;
    };
    enum : uint32_t { kXferBatches = 8 };
    XferBatch m_akXfer[kXferBatches];
    uint32_t m_uiXferCur = 0;
    VkQueue m_hXferQueue = VK_NULL_HANDLE;
    uint32_t m_uiXferFamily = 0;
    bool m_bXfer = false;           // fresh-image uploads use the stream
    bool m_bXferOwnership = false;  // the stream's family differs: release/acquire barriers
    VkSemaphore m_hXferTimeline = VK_NULL_HANDLE, m_hGfxTimeline = VK_NULL_HANDLE;
    uint64_t m_uiXferNext = 1, m_uiXferWaited = 0;
    std::atomic<uint64_t> m_aXferSubmitted{0};
    VkDeviceSize m_uiXferBytes = 0;  // recorded into the open batch
    VkCommandBuffer XferCmd();
    void XferFlush();
    uint64_t XferCompleted() const;
    uint64_t GfxCompleted() const;
    // Any thread, waits for the GPU.
    void ReadbackSub(TexStorage& s, uint32_t uiSub, uint8_t* pDst, uint32_t uiPitch);
    void W_ReadbackSub(TexStorage& s, uint32_t uiSub, uint8_t* pDst, uint32_t uiPitch);
    void GenerateMips(TexStorage& s);
    void W_GenerateMips(TexStorage& s);
    // Destroys GPU objects after the GPU is done with them, from any thread.
    void DeferAnyThread(std::function<void()> fn);
    std::mutex m_kGraveyardMutex;
    // Released on threads other than the worker, tagged with the API frame of the release: commands emitted up to
    // that frame may still use the object, so it is destroyed with the submission that ends that frame.
    std::vector<std::pair<uint64_t, std::function<void()>>> m_kGraveyard;
    std::mutex m_kLiveMutex;
    VkImageView CreateView(GpuImage& kImg, VkImageViewType eType, uint32_t uiBaseLevel, uint32_t uiLevels,
                           uint32_t uiBaseLayer, uint32_t uiLayers, bool bSwizzle, const FormatInfo* pFmt);
    // Multisampled images (render targets only): sample count the device supports for the D3D9 type, 1 if none.
    uint32_t SampleCount(D3DMULTISAMPLE_TYPE eType, bool bDepth) const;
    // A single-sample copy of a multisampled image for transfers (cached; left in TRANSFER_SRC layout).
    GpuImage* ResolveForRead(VkCommandBuffer hCmd, GpuImage& kImg);
    GpuImage m_kResolve;
    // Occlusion queries (worker): pool slots, slots waiting for their last submission, queries open now.
    VkQueryPool m_hOcclusionPool = VK_NULL_HANDLE;
    bool m_bPreciseOcclusion = false;
    std::vector<uint32_t> m_kFreeQuerySlots;
    std::vector<std::pair<uint64_t, uint32_t>> m_kReclaimQuerySlots;
    std::vector<VkQueryObj*> m_kActiveQueries;
    void W_QueryBegin(VkQueryObj* q, uint32_t uiGen);
    void W_QueryEnd(VkQueryObj* q, uint32_t uiGen);
    void BeginQuerySegment(VkQueryObj* q);
    void ReleaseQuerySlots(std::vector<uint32_t>& kSlots, uint64_t uiSerial);
    HRESULT CreateTexStorage(TexStorage& s, D3DRESOURCETYPE eType, UINT uiW, UINT uiH, UINT uiD, UINT uiLevels,
                             UINT uiFaces, DWORD dwUsage, D3DFORMAT eFormat, D3DPOOL ePool);
    HRESULT CreateTextureFromDDS(const void* pData, UINT uiSize, D3DRESOURCETYPE eWant, BaseTexture** ppOut);
    HRESULT CreateStandaloneSurface(UINT w, UINT h, D3DFORMAT fmt, D3DPOOL pool, DWORD usage,
                                    D3DMULTISAMPLE_TYPE ms, Surface** pp);
    TexStorage* StorageOf(BaseTexture* p);
    // Live resources, so the device can release their GPU objects if it dies first (the engine may release
    // textures after the device at shutdown).
    std::vector<TexStorage*> m_kLiveTex;
    std::vector<VkBufferObj*> m_kLiveBuffers;
    std::vector<VkVertexShaderObj*> m_kLiveVShaders;
    std::vector<VkPixelShaderObj*> m_kLivePShaders;
    std::vector<VkQueryObj*> m_kLiveQueries;
    void Untrack(TexStorage* p);
    void Untrack(VkBufferObj* p);
    void Track(VkVertexShaderObj* p);
    void Track(VkPixelShaderObj* p);
    void Track(VkQueryObj* p);
    void Untrack(VkVertexShaderObj* p);
    void Untrack(VkPixelShaderObj* p);
    void Untrack(VkQueryObj* p);
    void DropDeviceRef(TexStorage& s)
    {
        if (s.holdsDeviceRef)
        {
            s.holdsDeviceRef = false;
            InterlockedDecrement(&m_lRef);
        }
    }
    bool m_bLoggedFormat[256] = {};

    // buffers
    bool CreateBuffer(VkDeviceSize uiSize, VkBufferUsageFlags eUsage, bool bHostVisible, GpuBuffer& kOut);
    void DestroyBuffer(GpuBuffer& kBuf);

    // rendering
    bool m_bInRendering = false;
    // VK_KHR_portability_subset limits (all true on conformant implementations).
    struct Portability
    {
        bool present = false;
        bool triangleFans = true, formatSwizzle = true, pointPolygons = true, mipLodBias = true, constantAlpha = true,
             beyondStride = true;
    } m_kPortability;
    bool m_bSamplerAnisotropy = false, m_bFillModeNonSolid = false, m_bIndependentBlend = false;  // features enabled
    bool m_bMemoryPriority = false, m_bPageable = false;
    bool m_bDepthTransferDst = true;  // depth surfaces take copies (StretchRect): all drivers but NVK
    // Memory accounting (bytes), logged with LogMemory.
    std::atomic<int64_t> m_aTexCpuBytes{0}, m_aShadowBytes{0}, m_aCsChunkBytes{0};
    std::atomic<int64_t> m_aMemObjects{0}, m_aMemAllocated{0}, m_aMemFreed{0};  // VkDeviceMemory via VMA
    void LogMemory(const char* pWhy);  // VK_EXT_memory_priority, VK_EXT_pageable_device_local_memory
    uint32_t m_uiStrideAlign = 16;  // static vertex binding strides: a multiple of this (16 or the portability minimum)
    // Triangle fans drawn as lists where the implementation lacks fans (portability subset).
    bool DrawFanAsList(uint32_t uiPrims, uint32_t uiFirst, const uint8_t* pIndices, uint32_t uiIndexSize,
                       VkBuffer hUPBuffer, VkDeviceSize uiUPOffset, UINT uiUPStride, int32_t iBaseVertex);
    // A whole-target clear recorded before the render pass began: applied as LOAD_OP_CLEAR (tilers skip the load).
    struct PendingClear
    {
        uint32_t colorMask;  // bit per render target
        bool depth, stencil;
        VkClearColorValue color;
        VkClearDepthStencilValue ds;
    } m_kPendingClear = {};
    void EndRendering();
    void BeginRenderingIfNeeded();
    VkSurfaceObj* m_apRT[kMaxRenderTargets] = {};
    VkSurfaceObj* m_pDS = nullptr;
    VkSurfaceObj* m_pBackBuffer = nullptr;
    VkSurfaceObj* m_pAutoDepth = nullptr;
    // Multisampled back buffer: once the scene is resolved out of it, the rest of the frame (image space, HUD) draws
    // into these single-sample images, swapped into the back buffer's storage until Present.
    VkSurfaceObj* m_pBackBuffer1x = nullptr;
    VkSurfaceObj* m_pAutoDepth1x = nullptr;
    bool m_bBackBufferSingle = false;
    bool m_bDepth1xClear = false;  // the single-sample depth starts the frame cleared
    void SwapBackBufferSamples();

    // swapchain
    HWND m_hWnd = 0;
    D3DPRESENT_PARAMETERS m_kParams;
    VkSurfaceKHR m_hSurface = VK_NULL_HANDLE;
    VkSwapchainKHR m_hSwapchain = VK_NULL_HANDLE;
    std::vector<VkImage> m_kSwapImages;
    std::vector<VkImageView> m_kSwapViews;
    std::vector<VkSemaphore> m_kPresentSems;
    VkExtent2D m_kSwapExtent = {0, 0};
    VkFormat m_eSwapFormat = VK_FORMAT_B8G8R8A8_UNORM;
    bool m_bSwapchainDirty = true;
    uint32_t m_uiVSyncSerial = 0;   // rhi::GetVSync serial the swapchain was made for
    D3DGAMMARAMP m_kGammaRamp = {};
    bool m_bGammaIdentity = true;
    float m_afGammaLut[256][4] = {};
    VkDescriptorSetLayout m_hGammaSetLayout = VK_NULL_HANDLE;
    VkPipelineLayout m_hGammaPipeLayout = VK_NULL_HANDLE;
    VkPipeline m_hGammaPipeline = VK_NULL_HANDLE;
    VkFormat m_eGammaPipeFormat = VK_FORMAT_UNDEFINED;
    VkShaderModule m_hGammaVS = VK_NULL_HANDLE, m_hGammaPS = VK_NULL_HANDLE;
    VkSampler m_hGammaSamplerLinear = VK_NULL_HANDLE, m_hGammaSamplerNearest = VK_NULL_HANDLE;
    void W_SetGammaRamp(const D3DGAMMARAMP* pRamp, bool bIdentity);
    bool EnsureGammaPass();
    void DestroyGammaPass();
    bool CreateSwapchain();
    void DestroySwapchain();
    bool CreateBackBuffer(std::string& error);

    // state (D3D9 semantics)
    DWORD m_adwRS[256];
    DWORD m_adwTSS[8][33];
    DWORD m_adwSS[kMaxTextureStages][14];
    BaseTexture* m_apTextures[kMaxTextureStages] = {};
    D3DMATRIX m_akTransforms[512];  // indexed by D3DTRANSFORMSTATETYPE (0..511; WORLD = 256)
    D3DVIEWPORT9 m_kViewport;
    RECT m_kScissor;
    D3DMATERIAL9 m_kMaterial;
    std::vector<D3DLIGHT9> m_kLights;
    std::vector<bool> m_kLightEnabled;
    float m_aafClipPlanes[6][4];
    VkVertexDeclObj* m_pDecl = nullptr;
    DWORD m_dwFVF = 0;
    VkVertexShaderObj* m_pVS = nullptr;
    VkPixelShaderObj* m_pPS = nullptr;
    struct Stream
    {
        VkVertexBufferObj* vb = nullptr;
        UINT offset = 0, stride = 0;
    } m_akStreams[kMaxStreams];
    VkIndexBufferObj* m_pIB = nullptr;
    BOOL m_bSoftwareVP = FALSE;
    float m_afVSConstF[256][4];
    int m_aiVSConstI[16][4];
    uint32_t m_uiVSConstB = 0;
    float m_afPSConstF[224][4];
    int m_aiPSConstI[16][4];
    uint32_t m_uiPSConstB = 0;
    bool m_bVSConstDirty = true, m_bPSConstDirty = true, m_bRSBlockDirty = true, m_bFFDirty = true;
    std::unordered_map<DWORD, VkVertexDeclObj*> m_kFVFDecls;

    // per-draw resources
    VkDescriptorSetLayout m_hSetLayout = VK_NULL_HANDLE;     // set 0: samplers (push descriptors)
    VkDescriptorSetLayout m_hUboSetLayout = VK_NULL_HANDLE;  // set 1: dynamic uniform buffers
    VkDescriptorPool m_hUboPool = VK_NULL_HANDLE;
    std::unordered_map<VkBuffer, VkDescriptorSet> m_kUboSets;  // per upload ring buffer
    VkDescriptorSet UboSetFor(VkBuffer hBuffer);
    void ReleaseUboSet(VkBuffer hBuffer);
    VkBuffer m_hBoundUboBuffer = VK_NULL_HANDLE;
    uint32_t m_auiBoundUboOffsets[4] = {};
    struct PushedImage
    {
        VkImageView view;
        VkSampler sampler;
        VkImageLayout layout;
    } m_akPushed[kMaxTextureStages];
    uint32_t m_uiPushedMask = 0;
    bool m_bPushValid = false;
    // Vertex/index bindings recorded in the current command buffer.
    bool m_bVBValid = false;
    VkBuffer m_ahBoundVB[17] = {};
    VkDeviceSize m_auiBoundVBOff[17] = {}, m_auiBoundVBStride[17] = {};
    VkBuffer m_hBoundIB = VK_NULL_HANDLE;
    VkDeviceSize m_uiBoundIBOff = 0;
    VkIndexType m_eBoundIBType = VK_INDEX_TYPE_UINT16;
    VkPipelineLayout m_hPipelineLayout = VK_NULL_HANDLE;
    VkPipelineCache m_hPipelineCache = VK_NULL_HANDLE;
    std::string m_kPipelineCachePath;
    PipelineMap m_kPipelines;
    std::unordered_map<VkPipeline, uint64_t> m_kPipelineUse;  // present count when last bound
    void EvictPipelines();
    // Pipelines (VkPipelines.cpp): graphics pipeline libraries + background link-time optimisation.
    bool m_bGPL = false;
    PipelineMap m_kVertexInputLibs, m_kPreRasterLibs, m_kFragmentLibs, m_kOutputLibs;
    std::recursive_mutex m_kLibraryMutex;  // library maps: shader creation (any thread) and the worker
    struct OptimizeJob
    {
        PipelineKey key;
        VkPipeline libs[4];
    };
    std::mutex m_kOptimizeMutex;
    std::condition_variable m_kOptimizeCv;
    std::deque<OptimizeJob> m_kOptimizeQueue;
    std::vector<std::pair<PipelineKey, VkPipeline>> m_kOptimized;
    bool m_bOptimizerStop = false;
    std::thread m_kOptimizer;
    uint64_t m_uiOptimizedSwaps = 0;
    VkPipeline CreatePipeline(const PipelineKey& k);
    VkPipeline CreateMonolithicPipeline(const PipelineKey& k);
    VkPipeline CreateLibrary(const PipelineKey& k, VkGraphicsPipelineLibraryFlagsEXT eParts);
    VkPipeline GetLibrary(PipelineMap& kMap, const PipelineKey& kPart, VkGraphicsPipelineLibraryFlagsEXT eParts);
    void PrecompileShaderLibrary(VkShaderModule hModule, bool bPixel);
    void DropShaderLibrary(VkShaderModule hModule);  // a vertex module destroyed before any pipeline used it
    void PurgeModule(VkShaderModule hModule);
    void OptimizerThread();
    // Pipeline manifest and start-up prewarm (VkPrewarm.cpp).
    std::mutex m_kManifestMutex;
    std::vector<PipelineRecord> m_kManifest;
    std::unordered_map<uint64_t, uint32_t> m_kManifestSeen;
    std::string m_kManifestPath;
    std::mutex m_kModuleMapMutex;
    // Vertex modules to their no-clip variants (CompileModule), for the prewarm; m_kModuleMapMutex.
    std::unordered_map<VkShaderModule, VkShaderModule> m_kNoClipOf;
    VkShaderModule NoClipOf(VkShaderModule h);
    // No-clip vertex modules trimmed to the varyings a pixel shader reads: NVK compiles stages apart and stores
    // every output. m_kNoClipSrc keeps the no-clip GLSL; m_kTrimOf maps (no-clip module, ps mask) to the trimmed
    // module (the no-clip module itself if nothing could be trimmed); m_kPsInMask maps pixel modules to their
    // masks for the prewarm. All m_kModuleMapMutex. m_aTrimGen bumps when variants die (draw-thread cache).
    std::unordered_map<VkShaderModule, std::string> m_kNoClipSrc;
    std::map<std::pair<VkShaderModule, uint32_t>, VkShaderModule> m_kTrimOf;
    std::unordered_map<VkShaderModule, uint32_t> m_kPsInMask;
    std::atomic<uint32_t> m_aTrimGen{0};
    VkShaderModule TrimmedOf(VkShaderModule hNoClip, uint32_t uiPsMask);
    // The trimmed module, or hNoClip while a shader worker trims it (GPL only: else a second full pipeline build).
    VkShaderModule TrimmedOrQueue(VkShaderModule hNoClip, uint32_t uiPsMask);
    std::set<std::pair<VkShaderModule, uint32_t>> m_kTrimPending;  // m_kModuleMapMutex
    // Serial of each no-clip source (m_kModuleMapMutex): a handle reused while a trim compiles must not get it.
    std::unordered_map<VkShaderModule, uint32_t> m_kNoClipSerial;
    uint32_t m_uiNoClipSerial = 0;
    std::deque<std::pair<VkShaderModule, uint32_t>> m_kTrimJobs;  // m_kShaderJobMutex
    uint32_t PsInMaskOf(VkShaderModule hPS);
    void DropTrimmed(VkShaderModule hNoClip);  // on the worker, in stream order, before hNoClip is destroyed
    std::unordered_map<uint64_t, ShaderModule*> m_kModuleByHash;
    std::recursive_mutex m_kFFMutex;
    std::thread m_kPrewarm;
    std::atomic<bool> m_bPrewarmStop{false};
    std::mutex m_kPrewarmMutex;
    std::vector<std::pair<PipelineKey, VkPipeline>> m_kPrewarmed;
    void RegisterModule(ShaderModule& m, bool bAdd);
    void RecordPipeline(const PipelineKey& k, const ShaderModule* vs, const ShaderModule* ps);
    void LoadManifest(const std::string& kPath, std::vector<PipelineRecord>& kOut);
    void SaveManifest();
    void SavePipelineCache();
    void StartPrewarm();
    void StopPrewarm();
    void ExitPrewarm();   // at process exit: the game never destroys the device
    void PrewarmMain();
    void MergePrewarmed();
    VkShaderModule ResolveFF(bool bPixel, const uint8_t* pKey);
    VkPipeline CreatePrewarmPipeline(const PipelineKey& k);
    void SwapInOptimizedPipelines();
    void StartPipelineWorker();
    void StopPipelineWorker();
    std::unordered_map<uint64_t, VkSampler> m_kSamplers;
    std::unordered_map<uint64_t, ShaderModule> m_kFFShaders;
    GpuBuffer m_kNullVertexBuffer;
    TexStorage m_kDummy2D, m_kDummyCube, m_kDummy3D;
    VkPipeline m_hBoundPipeline = VK_NULL_HANDLE;
    struct DynState
    {
        VkViewport vp;
        VkRect2D sc;
        VkCullModeFlags cull;
        VkBool32 depthTest, depthWrite, stencilTest, biasEnable;
        VkCompareOp depthOp;
        uint32_t front[4], back[4], stencilMasks[3];
        float bias[2];
        float blend[4];
    } m_kDyn;
    bool m_bDynValid = false;
    // Worker-side dirty bits: render-state / target changes since the last draw.
    bool m_bKeyStateDirty = true, m_bDynDirty = true;
    PipelineKey m_kKeyState;  // the state part of the pipeline key (targets, fill, blend, write masks)
    struct StageTex
    {
        TexStorage* storage;
        DxsoSamplerType type;
    } m_akStageTex[kMaxTextureStages] = {};
    PipelineKey m_kLastKey;
    VkPipeline m_hLastKeyPipeline = VK_NULL_HANDLE;
    VkSampler m_ahStageSampler[kMaxTextureStages] = {};
    struct ConstUpload
    {
        VkBuffer buffer = VK_NULL_HANDLE;
        VkDeviceSize offset = 0, range = 0;
    } m_kVSConstUpload, m_kPSConstUpload, m_kRSUpload, m_kFFUpload;
    uint32_t m_uiVSConstUploadCount = 0, m_uiPSConstUploadCount = 0;
    bool m_bVSConstHeader = false, m_bPSConstHeader = false;  // the current upload carries the int/bool registers
    ShaderCompiler m_kCompiler;
    // FSR 1 (VkFsr.cpp).
    struct FsrState* m_pFsr = nullptr;
    bool FsrInit();
    bool FsrPasses(Surface* pSrc, Surface* pDst, float fSharpness);
    void FsrDestroy();
    void FsrPass(VkCommandBuffer hCmd, VkPipeline hPipe, GpuImage& kSrc, GpuImage& kDst, VkImageView hDstView,
                 const float* pConsts);
    bool InitDrawResources(std::string& error);
    void DestroyDrawResources();
    bool CompileModule(const std::string& glsl, bool bPixel, const char* pName, ShaderModule& kOut, bool bCount = true);
    // Shader workers: translate + compile + pipeline library of engine shaders off the render thread.
    std::mutex m_kShaderJobMutex;
    std::condition_variable m_kShaderJobCv, m_kShaderDoneCv;
    std::deque<ShaderModule*> m_kShaderJobs;
    std::vector<std::thread> m_kShaderThreads;
    bool m_bShaderJobsStop = false;
    void StartShaderWorkers();
    void StopShaderWorkers();
    void QueueShader(ShaderModule& m);
    void BuildShader(ShaderModule& m, bool bCount);
    // Waits for a queued shader (building it here if no worker has started it); bCancel drops it instead.
    void WaitShader(ShaderModule& m, bool bCancel = false);
    bool PrepareDraw(D3DPRIMITIVETYPE eType);
    VkSampler GetSampler(uint32_t uiStage);
    const ShaderModule* GetFFVertexShader(const FFInputs& kIn);
    const ShaderModule* GetFFPixelShader(const FFInputs& kIn);
    void FillFFInputs(FFInputs& kIn, std::vector<D3DLIGHT9>& kLights);
    void DoDraw(D3DPRIMITIVETYPE eType, uint32_t uiVertexCount, uint32_t uiFirst, int32_t iBaseVertex, bool bIndexed,
                VkBuffer hUPBuffer, VkDeviceSize uiUPOffset, UINT uiUPStride);
    uint64_t m_uiDrawCount = 0;
    // Simple CPU profile, logged every 1000 presents: QPC ticks spent in draws, waiting for fences, presenting.
    int64_t m_iTicksDraw = 0, m_iTicksFence = 0, m_iTicksPresent = 0, m_iTicksFrame = 0, m_iFrameStart = 0;
    static int64_t Ticks()
    {
        LARGE_INTEGER k;
        QueryPerformanceCounter(&k);
        return k.QuadPart;
    }
    // Frame trace (VK_RHI_TRACE_FRAME=<present number>): logs every call of that frame to VkTrace.log and dumps
    // each render target to VkTrace_<n>.png when the engine moves on to another one.
    uint64_t m_uiPresents = 0;
    uint64_t m_uiTraceFrame = 0;
    bool m_bTracing = false;
    FILE* m_pTrace = nullptr;
    uint32_t m_uiTraceDump = 0;
    uint32_t m_uiTraceDrawsInRT = 0;
    void Trace(const char* pFormat, ...);
    void TraceDumpRT(const char* pWhy);
    std::string Describe(BaseTexture* p);
    std::string Describe(VkSurfaceObj* p);
    uint32_t m_uiFrameDraws = 0;
    bool m_bLoggedDrawFail = false;

    // ---- events, debug labels and the frame profiler (VkProfile.cpp)
    void BeginEvent(const char* pName) override;
    void EndEvent() override;
    enum
    {
        kProfCategories = 5,
        kProfQueries = 1024
    };  // water, offscreen, scene, post, other
    struct ProfCounters
    {
        uint32_t draws, pipelineBinds, pipelinesCreated, shadersCompiled, samplerPushes, uboBinds, readbacks;
        uint32_t stateCalls, dedupedCalls, submits, stagingFlushes, ringOverflows;
        int64_t drawTicks, stateTicks;
        uint64_t uploadBytes;
        int64_t pipelineTicks, shaderTicks, submitTicks, presentTicks, fenceTicks, cpuFrameTicks, readbackTicks, lockWaitTicks, loaderWaitTicks;
        int64_t stagingWaitTicks, throttleTicks, constTicks, flushWaitTicks;
        uint64_t ringBytes;
        // the two threads per frame: worker waiting for the stream and in vkAcquireNextImageKHR, CPU time of each;
        // the main thread's side comes with the frame's commands (W_FrameCounters), so one row holds both
        int64_t workerIdleTicks, acquireTicks;
        uint64_t workerCpuNs;
        uint64_t apiFrame, mainCpuNs;
        int64_t mainFrameTicks, mainThrottleTicks;
        int64_t presentAt, acquiredAt;  // when vkQueuePresentKHR returned and the image was acquired (QPC)
        uint64_t verts;  // vertices or indices drawn
        uint32_t queueDepth;
    };
    ProfCounters m_kProf = {};
    bool m_bProfile = false;
    bool m_bFrameLogOnly = false;  // VK_RHI_PROFILE=2
    bool m_bProfGpu = false;  // timestamp queries (off when the queue has none; the CSV keeps its CPU columns)
    int64_t m_iWorkerIdleTicks = 0;  // worker: waiting for the stream since the last present
    uint64_t m_uiWorkerCpuNs = 0;  // worker: thread CPU time at the last present
    uint64_t m_uiMainCpuNs = 0;  // main: thread CPU time at the last Present call
    uintptr_t m_uMainPresentKey = 0;  // main: the thread that made it (CPU times are per thread)
    int64_t m_iMainPresentTicks = 0, m_iMainThrottleLast = 0;  // main: last Present call and its throttle wait
    std::string m_kShotPath;  // worker: the screenshot this present writes
    Limits m_kLimits = {};
    VkDeviceSize m_uiRingSize = 32ull << 20;
    bool m_bBC = true;  // BCn sampling supported (Mali has none: those textures need an offline transcode)
    bool m_bSubmittingFrame = false;  // the submit Present makes (ends the profiled frame)
    bool m_bLabels = false;
    std::vector<std::string> m_kEventStack;
    int m_iCategory = 4;
    // Events nested under a top-level one ("scene" > "opaque p12") keep their top-level category in the CSV and are
    // timed on their own as "scene/opaque p12", logged as GPU ms a frame every 120 frames.
    uint8_t m_ucDetail = 0;
    std::vector<std::string> m_kDetailNames = std::vector<std::string>(1);
    std::unordered_map<std::string, uint8_t> m_kDetailIds;
    std::vector<double> m_kDetailMs = std::vector<double>(1);
    uint32_t m_uiDetailFrames = 0;
    void ProfEventState();  // category and detail from the event stack
    struct SlotProfile
    {
        VkQueryPool pool = VK_NULL_HANDLE;
        uint32_t used = 0;
        uint8_t category[kProfQueries];
        uint8_t detail[kProfQueries];
        uint64_t frame = 0;
        bool endsFrame = false;
        bool pending = false;
        int64_t cpuTicks = 0;  // CPU clock at submit, against the slot's first timestamp for the timer check
    } m_akSlotProf[kFrames];
    // GPU timer check: the first (CPU submit, GPU start) pair, and when the rate was last logged.
    uint64_t m_uiTimerGpu0 = 0;
    int64_t m_iTimerCpu0 = 0, m_iTimerLog = 0;
    struct FrameRow
    {
        double gpu[kProfCategories];
        double gpuTotal;
        ProfCounters cpu;
        bool haveCpu;
    };
    std::unordered_map<uint64_t, FrameRow> m_kProfRows;
    FILE* m_pProfCsv = nullptr;
    AsyncFile* m_pProfAsync = nullptr;  // VkProfile.csv, written off the worker (AsyncFile.h)
    double m_dTimestampPeriod = 1.0;
    void ProfInit();
    void ProfShutdown();
    void ProfCmdBegin(VkCommandBuffer hCmd);   // a new main command buffer was opened
    void ProfMark(int iCategory);              // category change: timestamp
    void ProfBeforeSubmit(bool bEndsFrame);    // the main command buffer is about to be ended
    void ProfSlotDone(uint32_t uiSlot);        // the slot's fence has signalled: read its queries
    void ProfFrameEnd(int64_t iCpuFrameTicks); // Present
    void ProfWriteRow(uint64_t uiFrame, FrameRow& r);
    void NameObject(VkObjectType eType, uint64_t uiHandle, const char* pName);

    // ---- command stream (VkFront.cpp): the engine thread records small commands, a worker replays them into
    // Vulkan. [Display] iRHIWorkerThreads=0 runs everything inline; iRHIQueueDepth = frames the engine may run ahead.
    struct CsCmd
    {
        uint32_t next = 0;  // chunk offset of the following command
        virtual void Exec() = 0;
        virtual ~CsCmd() {}
    };
    struct CsChunk
    {
        std::vector<uint8_t> mem;
        size_t used = 0;
        void Run()  // executes and destroys the commands in order
        {
            for (size_t o = 0; o < used;)
            {
                CsCmd* p = (CsCmd*)(mem.data() + o);
                o = p->next;
                p->Exec();
                p->~CsCmd();
            }
            used = 0;
        }
    };
    bool m_bCS = false;
    uint32_t m_uiQueueDepth = 2;
    DWORD m_dwRenderThread = 0, m_dwWorkerThread = 0;   // for the log
    uintptr_t m_uRenderKey = 0, m_uWorkerKey = 0;   // ThreadKey of each, for the checks
    std::mutex m_kAdoptMutex;
    void AdoptRenderThread();   // the calling thread takes over drawing (VkFront.cpp)
    std::thread m_kWorker;
    std::mutex m_kCsMutex;
    std::condition_variable m_kCsCv, m_kCsProgressCv;
    std::deque<CsChunk*> m_kCsQueue;
    std::vector<CsChunk*> m_kCsFree;
    CsChunk* m_pRenderChunk = nullptr;
    bool m_bCsStop = false;
    uint64_t m_uiApiFrame = 1;
    std::atomic<uint64_t> m_aExecutedApiFrame{0}, m_aCompletedApiFrame{0};
    std::atomic<int64_t> m_aLoaderLockWaitTicks{0};
    std::atomic<int64_t> m_aStagingWaitTicks{0}, m_aThrottleTicks{0};  // any thread: profiler only
    std::atomic<int64_t> m_aProfShaderTicks{0};
    std::atomic<uint32_t> m_aProfShadersCompiled{0};
    std::atomic<uint32_t> m_aStagingFlushes{0};
    std::atomic<bool> m_bDestroying{false};
    CsChunk* CsGetChunk(size_t uiMin);
    void CsSubmit(CsChunk* c);
    void FlushChunk();
    void SyncExec(const std::function<void()>& fn);
    void WorkerMain();
    void StartWorker();
    void StopWorker();
    bool OnWorker() const { return !m_bCS || ThreadKey() == m_uWorkerKey; }
    template <class F>
    void Emit(F&& f);
    template <class F>
    void EmitData(const void* pData, size_t uiBytes, F&& f);  // f(const void* pCopy)
    // API-side copy of the state, for the getters, deduplication and buffer renaming.
    struct ApiState
    {
        DWORD rs[256];
        DWORD tss[8][33];
        DWORD ss[kMaxTextureStages][14];
        BaseTexture* tex[kMaxTextureStages];
        D3DMATRIX tf[512];
        D3DVIEWPORT9 vp;
        D3DMATERIAL9 mat;
        std::vector<D3DLIGHT9> lights;
        std::vector<bool> lightOn;
        VertexDeclaration* decl;
        DWORD fvf;
        VertexShader* vs;
        PixelShader* ps;
        Surface* rt[kMaxRenderTargets];
        Surface* ds;
        VkVertexBufferObj* vb[kMaxStreams];
        UINT vbOffset[kMaxStreams], vbStride[kMaxStreams];
        VkIndexBufferObj* ib;
        float vsF[256][4];
        int vsI[16][4];
        float psF[224][4];
        int psI[16][4];
    } m_kApi;
    void ApiReset();
    void ApiAfterBackBuffer();
    // API-thread counters merged into the worker's profile at Present
    uint32_t m_uiApiStateCalls = 0, m_uiApiDedupe = 0;
    int64_t m_iApiTicks = 0;
    struct MainFrame  // the main thread's frame up to this Present (VkProfile.csv)
    {
        int64_t frameTicks, throttleTicks;
        uint64_t cpuNs;
        uint32_t queueDepth;
    };
    void W_FrameCounters(uint32_t uiStateCalls, uint32_t uiDedupe, int64_t iApiTicks, uint64_t uiApiFrame,
                         const MainFrame& kMain);
    void ApiMarkDrawBuffers();
    uint64_t m_uiWorkerApiFrame = 0;  // API frame the worker is recording

    volatile LONG m_lRef = 1;
};

template <class T>
struct CsRef
{
    T* p;
    explicit CsRef(T* x) : p(x)
    {
        if (p)
            p->AddRef();
    }
    CsRef(const CsRef& o) : p(o.p)
    {
        if (p)
            p->AddRef();
    }
    CsRef(CsRef&& o) noexcept : p(o.p) { o.p = nullptr; }
    ~CsRef()
    {
        if (p)
            p->Release();
    }
    CsRef& operator=(const CsRef&) = delete;
};

template <class F>
void VulkanDevice::Emit(F&& f)
{
    typedef typename std::decay<F>::type Fn;
    if (!m_bCS)
    {
        std::lock_guard<DeviceMutex> kLock(m_kMutex);  // inline mode: worker state is shared by all threads
        f();
        return;
    }
    struct Cmd : CsCmd
    {
        Fn fn;
        explicit Cmd(Fn&& x) : fn(std::move(x)) {}
        void Exec() override { fn(); }
    };
    bool bRender = ThreadKey() == m_uRenderKey;
    CsChunk* c = bRender ? m_pRenderChunk : nullptr;
    size_t uiNeed = sizeof(Cmd) + 16;
    if (!c || AlignUp((uint32_t)c->used, 16) + uiNeed > c->mem.size())
    {
        if (bRender && c)
            CsSubmit(c);
        c = CsGetChunk(uiNeed);
        if (bRender)
            m_pRenderChunk = c;
    }
    size_t uiOff = AlignUp((uint32_t)c->used, 16);
    Cmd* p = new (c->mem.data() + uiOff) Cmd(Fn(std::forward<F>(f)));
    c->used = uiOff + sizeof(Cmd);
    p->next = AlignUp((uint32_t)c->used, 16);  // where the next command will be placed
    if (!bRender)
        CsSubmit(c);  // other threads (loaders) hand their commands over at once
}

template <class F>
void VulkanDevice::EmitData(const void* pData, size_t uiBytes, F&& f)
{
    typedef typename std::decay<F>::type Fn;
    if (!m_bCS)
    {
        std::lock_guard<DeviceMutex> kLock(m_kMutex);
        f(pData);
        return;
    }
    struct Cmd : CsCmd
    {
        Fn fn;
        const void* data;
        Cmd(Fn&& x, const void* d) : fn(std::move(x)), data(d) {}
        void Exec() override { fn(data); }
    };
    bool bRender = ThreadKey() == m_uRenderKey;
    CsChunk* c = bRender ? m_pRenderChunk : nullptr;
    size_t uiNeed = sizeof(Cmd) + uiBytes + 32;
    if (!c || AlignUp((uint32_t)c->used, 16) + uiNeed > c->mem.size())
    {
        if (bRender && c)
            CsSubmit(c);
        c = CsGetChunk(uiNeed);
        if (bRender)
            m_pRenderChunk = c;
    }
    size_t uiOff = AlignUp((uint32_t)c->used, 16);
    size_t uiData = AlignUp((uint32_t)(uiOff + sizeof(Cmd)), 16);
    memcpy(c->mem.data() + uiData, pData, uiBytes);
    Cmd* p = new (c->mem.data() + uiOff) Cmd(Fn(std::forward<F>(f)), c->mem.data() + uiData);
    c->used = uiData + uiBytes;
    p->next = AlignUp((uint32_t)c->used, 16);  // where the next command will be placed
    if (!bRender)
        CsSubmit(c);
}

// Times an RHI state call on the render thread when profiling (ns per state change in VkProfile.csv).
struct StateCallTimer
{
    VulkanDevice* d;
    int64_t t0;
    explicit StateCallTimer(VulkanDevice* p) : d(p), t0(p->m_bProfile ? VulkanDevice::Ticks() : 0) {}
    ~StateCallTimer()
    {
        if (t0)
            Done();
    }
    void Done();
};

// Resets all D3D9 state to the device defaults (creation and Reset).
void ResetDeviceState(VulkanDevice* pDevice);

// The Vulkan instance plus the chosen physical device; plays IDirect3D9's role.
extern VulkanDevice* g_pVkDevice;   // the live device (CreateDevice), for ShutdownForExit
extern std::atomic<int> g_aDeviceDeletes;   // devices being deleted on a thread of their own (Release)
extern class VulkanInstance* g_pVkInstance;   // the live instance

class VulkanInstance : public RefCounted<Instance>
{
public:
    VulkanInstance() {}
    ~VulkanInstance();
    void DestroyHandles();   // the destructor's work, for an instance the game never releases (ShutdownForExit)
    bool Init(std::string& error);
    Backend GetBackend() override { return BACKEND_VULKAN; }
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
    HMONITOR GetAdapterMonitor(UINT Adapter) override;
    HRESULT CreateDevice(UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow, DWORD BehaviorFlags,
                         D3DPRESENT_PARAMETERS* pPresentationParameters, Device** ppReturnedDeviceInterface) override;

    // Vulkan format usable for a D3D9 format and usage (VK_FORMAT_UNDEFINED if not).
    VkFormat ResolveFormat(D3DFORMAT eFormat, DWORD dwUsage, D3DRESOURCETYPE eType);

    VkInstance m_hInstance = VK_NULL_HANDLE;
    VkPhysicalDevice m_hPhysical = VK_NULL_HANDLE;
    VkPhysicalDeviceProperties m_kProps = {};
    VkDebugUtilsMessengerEXT m_hMessenger = VK_NULL_HANDLE;
    bool m_bValidation = false;
    bool m_bDebugUtils = false;
};

}  // namespace vk
}  // namespace rhi
