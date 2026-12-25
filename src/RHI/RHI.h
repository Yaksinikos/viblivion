// Render hardware interface between the engine and a backend (Vulkan; GLES later). It keeps D3D9's vocabulary
// (names, HRESULTs, plain-data types from D3D9Defs.h) without the D3D9 runtime or COM; only what the engine uses.
#pragma once

#include <windows.h>
#include "RHI/D3D9Defs.h"

#include <stdint.h>

// HRESULT codes.
#ifndef _FACD3D
#define _FACD3D  0x876
#endif
#ifndef MAKE_D3DHRESULT
#define MAKE_D3DHRESULT( code )  MAKE_HRESULT( 1, _FACD3D, code )
#define MAKE_D3DSTATUS( code )  MAKE_HRESULT( 0, _FACD3D, code )
#endif
#ifndef D3D_OK
#define D3D_OK                              S_OK
#define D3DERR_NOTFOUND                         MAKE_D3DHRESULT(2150)
#define D3DERR_DEVICELOST                       MAKE_D3DHRESULT(2152)
#define D3DERR_DEVICENOTRESET                   MAKE_D3DHRESULT(2153)
#define D3DERR_NOTAVAILABLE                     MAKE_D3DHRESULT(2154)
#define D3DERR_OUTOFVIDEOMEMORY                 MAKE_D3DHRESULT(380)
#define D3DERR_INVALIDCALL                      MAKE_D3DHRESULT(2156)
#define D3DERR_WASSTILLDRAWING                  MAKE_D3DHRESULT(540)
#endif

namespace rhi
{

enum Backend
{
    BACKEND_VULKAN = 1,
    BACKEND_DEKO3D = 2,
};

class Device;

class Unknown
{
public:
    virtual ULONG AddRef() = 0;
    virtual ULONG Release() = 0;

protected:
    virtual ~Unknown() {}
};

class Resource : public Unknown
{
public:
    virtual HRESULT GetDevice(Device** ppDevice) = 0;
    virtual DWORD SetPriority(DWORD PriorityNew) = 0;
    virtual DWORD GetPriority() = 0;
    virtual void PreLoad() = 0;
    virtual D3DRESOURCETYPE GetType() = 0;
};

class Surface;

class BaseTexture : public Resource
{
public:
    virtual DWORD SetLOD(DWORD LODNew) = 0;
    virtual DWORD GetLOD() = 0;
    virtual DWORD GetLevelCount() = 0;
    virtual HRESULT SetAutoGenFilterType(D3DTEXTUREFILTERTYPE FilterType) = 0;
    virtual D3DTEXTUREFILTERTYPE GetAutoGenFilterType() = 0;
    virtual void GenerateMipSubLevels() = 0;
    // Backend escape hatch for D3DX-based tools paths (D3D9 backend only; 0 elsewhere).
};

class Texture : public BaseTexture
{
public:
    virtual HRESULT GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc) = 0;
    virtual HRESULT GetSurfaceLevel(UINT Level, Surface** ppSurfaceLevel) = 0;
    virtual HRESULT LockRect(UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags) = 0;
    virtual HRESULT UnlockRect(UINT Level) = 0;
    virtual HRESULT AddDirtyRect(const RECT* pDirtyRect) = 0;
};

class CubeTexture : public BaseTexture
{
public:
    virtual HRESULT GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc) = 0;
    virtual HRESULT GetCubeMapSurface(D3DCUBEMAP_FACES FaceType, UINT Level, Surface** ppCubeMapSurface) = 0;
    virtual HRESULT LockRect(D3DCUBEMAP_FACES FaceType, UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect,
                             DWORD Flags) = 0;
    virtual HRESULT UnlockRect(D3DCUBEMAP_FACES FaceType, UINT Level) = 0;
};

class VolumeTexture : public BaseTexture
{
public:
    virtual HRESULT GetLevelDesc(UINT Level, D3DVOLUME_DESC* pDesc) = 0;
    virtual HRESULT LockBox(UINT Level, D3DLOCKED_BOX* pLockedVolume, const D3DBOX* pBox, DWORD Flags) = 0;
    virtual HRESULT UnlockBox(UINT Level) = 0;
};

class Surface : public Resource
{
public:
    // Returns the owning texture (AddRef'd) for texture levels, D3DERR_INVALIDCALL for standalone surfaces.
    virtual HRESULT GetContainerTexture(BaseTexture** ppContainer) = 0;
    virtual HRESULT GetDesc(D3DSURFACE_DESC* pDesc) = 0;
    virtual HRESULT LockRect(D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags) = 0;
    virtual HRESULT UnlockRect() = 0;
};

class VertexBuffer : public Resource
{
public:
    virtual HRESULT Lock(UINT OffsetToLock, UINT SizeToLock, void** ppbData, DWORD Flags) = 0;
    virtual HRESULT Unlock() = 0;
    virtual HRESULT GetDesc(D3DVERTEXBUFFER_DESC* pDesc) = 0;
};

class IndexBuffer : public Resource
{
public:
    virtual HRESULT Lock(UINT OffsetToLock, UINT SizeToLock, void** ppbData, DWORD Flags) = 0;
    virtual HRESULT Unlock() = 0;
    virtual HRESULT GetDesc(D3DINDEXBUFFER_DESC* pDesc) = 0;
};

class VertexDeclaration : public Unknown
{
public:
    virtual HRESULT GetDeclaration(D3DVERTEXELEMENT9* pElement, UINT* pNumElements) = 0;
};

class VertexShader : public Unknown
{
public:
    virtual HRESULT GetFunction(void* pData, UINT* pSizeOfData) = 0;
};

class PixelShader : public Unknown
{
public:
    virtual HRESULT GetFunction(void* pData, UINT* pSizeOfData) = 0;
};

class Query : public Unknown
{
public:
    virtual D3DQUERYTYPE GetType() = 0;
    virtual DWORD GetDataSize() = 0;
    virtual HRESULT Issue(DWORD dwIssueFlags) = 0;
    virtual HRESULT GetData(void* pData, DWORD dwSize, DWORD dwGetDataFlags) = 0;
};

// What D3DXGetImageInfoFromFileInMemory reports (same layout as D3DXIMAGE_INFO).
struct ImageInfo
{
    UINT Width;
    UINT Height;
    UINT Depth;
    UINT MipLevels;
    D3DFORMAT Format;
    D3DRESOURCETYPE ResourceType;
    DWORD ImageFileFormat;  // D3DXIMAGE_FILEFORMAT: 0 BMP, 1 JPG, 2 TGA, 3 PNG, 4 DDS
};

class Device : public Unknown
{
public:
    virtual Backend GetBackend() = 0;
    virtual HRESULT TestCooperativeLevel() = 0;
    virtual UINT GetAvailableTextureMem() = 0;
    virtual HRESULT EvictManagedResources() = 0;
    virtual HRESULT GetDeviceCaps(D3DCAPS9* pCaps) = 0;
    virtual HRESULT GetDisplayMode(UINT iSwapChain, D3DDISPLAYMODE* pMode) = 0;
    virtual HRESULT Reset(D3DPRESENT_PARAMETERS* pPresentationParameters) = 0;
    virtual HRESULT Present(const RECT* pSourceRect, const RECT* pDestRect, HWND hDestWindowOverride,
                            const RGNDATA* pDirtyRegion) = 0;
    virtual HRESULT GetBackBuffer(UINT iSwapChain, UINT iBackBuffer, D3DBACKBUFFER_TYPE Type,
                                  Surface** ppBackBuffer) = 0;
    virtual void SetGammaRamp(UINT iSwapChain, DWORD Flags, const D3DGAMMARAMP* pRamp) = 0;

    virtual HRESULT CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
                                  Texture** ppTexture, HANDLE* pSharedHandle) = 0;
    virtual HRESULT CreateVolumeTexture(UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage,
                                        D3DFORMAT Format, D3DPOOL Pool, VolumeTexture** ppVolumeTexture,
                                        HANDLE* pSharedHandle) = 0;
    virtual HRESULT CreateCubeTexture(UINT EdgeLength, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
                                      CubeTexture** ppCubeTexture, HANDLE* pSharedHandle) = 0;
    virtual HRESULT CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool,
                                       VertexBuffer** ppVertexBuffer, HANDLE* pSharedHandle) = 0;
    virtual HRESULT CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
                                      IndexBuffer** ppIndexBuffer, HANDLE* pSharedHandle) = 0;
    virtual HRESULT CreateRenderTarget(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample,
                                       DWORD MultisampleQuality, BOOL Lockable, Surface** ppSurface,
                                       HANDLE* pSharedHandle) = 0;
    virtual HRESULT CreateDepthStencilSurface(UINT Width, UINT Height, D3DFORMAT Format,
                                              D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality,
                                              BOOL Discard, Surface** ppSurface, HANDLE* pSharedHandle) = 0;
    virtual HRESULT CreateOffscreenPlainSurface(UINT Width, UINT Height, D3DFORMAT Format, D3DPOOL Pool,
                                                Surface** ppSurface, HANDLE* pSharedHandle) = 0;
    virtual HRESULT UpdateSurface(Surface* pSourceSurface, const RECT* pSourceRect, Surface* pDestinationSurface,
                                  const POINT* pDestPoint) = 0;
    virtual HRESULT UpdateTexture(BaseTexture* pSourceTexture, BaseTexture* pDestinationTexture) = 0;
    virtual HRESULT GetRenderTargetData(Surface* pRenderTarget, Surface* pDestSurface) = 0;
    virtual HRESULT StretchRect(Surface* pSourceSurface, const RECT* pSourceRect, Surface* pDestSurface,
                                const RECT* pDestRect, D3DTEXTUREFILTERTYPE Filter) = 0;
    virtual HRESULT ColorFill(Surface* pSurface, const RECT* pRect, D3DCOLOR color) = 0;

    virtual HRESULT SetRenderTarget(DWORD RenderTargetIndex, Surface* pRenderTarget) = 0;
    virtual HRESULT GetRenderTarget(DWORD RenderTargetIndex, Surface** ppRenderTarget) = 0;
    virtual HRESULT SetDepthStencilSurface(Surface* pNewZStencil) = 0;
    virtual HRESULT GetDepthStencilSurface(Surface** ppZStencilSurface) = 0;
    virtual HRESULT BeginScene() = 0;
    virtual HRESULT EndScene() = 0;
    virtual HRESULT Clear(DWORD Count, const D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z,
                          DWORD Stencil) = 0;
    virtual HRESULT SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) = 0;
    virtual HRESULT GetTransform(D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix) = 0;
    virtual HRESULT SetViewport(const D3DVIEWPORT9* pViewport) = 0;
    virtual HRESULT GetViewport(D3DVIEWPORT9* pViewport) = 0;
    virtual HRESULT SetMaterial(const D3DMATERIAL9* pMaterial) = 0;
    virtual HRESULT GetMaterial(D3DMATERIAL9* pMaterial) = 0;
    virtual HRESULT SetLight(DWORD Index, const D3DLIGHT9* pLight) = 0;
    virtual HRESULT GetLight(DWORD Index, D3DLIGHT9* pLight) = 0;
    virtual HRESULT LightEnable(DWORD Index, BOOL Enable) = 0;
    virtual HRESULT SetClipPlane(DWORD Index, const float* pPlane) = 0;
    virtual HRESULT SetRenderState(D3DRENDERSTATETYPE State, DWORD Value) = 0;
    virtual HRESULT GetRenderState(D3DRENDERSTATETYPE State, DWORD* pValue) = 0;
    virtual HRESULT SetTexture(DWORD Stage, BaseTexture* pTexture) = 0;
    virtual HRESULT GetTexture(DWORD Stage, BaseTexture** ppTexture) = 0;
    virtual HRESULT SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value) = 0;
    virtual HRESULT GetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD* pValue) = 0;
    virtual HRESULT SetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value) = 0;
    virtual HRESULT GetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD* pValue) = 0;
    virtual HRESULT SetScissorRect(const RECT* pRect) = 0;
    virtual HRESULT SetSoftwareVertexProcessing(BOOL bSoftware) = 0;
    virtual BOOL GetSoftwareVertexProcessing() = 0;
    virtual HRESULT SetNPatchMode(float nSegments) = 0;

    virtual HRESULT DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount) = 0;
    virtual HRESULT DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType, INT BaseVertexIndex, UINT MinVertexIndex,
                                         UINT NumVertices, UINT startIndex, UINT primCount) = 0;
    virtual HRESULT DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount,
                                    const void* pVertexStreamZeroData, UINT VertexStreamZeroStride) = 0;
    virtual HRESULT DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex, UINT NumVertices,
                                           UINT PrimitiveCount, const void* pIndexData, D3DFORMAT IndexDataFormat,
                                           const void* pVertexStreamZeroData, UINT VertexStreamZeroStride) = 0;

    virtual HRESULT CreateVertexDeclaration(const D3DVERTEXELEMENT9* pVertexElements,
                                            VertexDeclaration** ppDecl) = 0;
    virtual HRESULT SetVertexDeclaration(VertexDeclaration* pDecl) = 0;
    virtual HRESULT GetVertexDeclaration(VertexDeclaration** ppDecl) = 0;
    virtual HRESULT SetFVF(DWORD FVF) = 0;
    virtual HRESULT GetFVF(DWORD* pFVF) = 0;
    virtual HRESULT CreateVertexShader(const DWORD* pFunction, VertexShader** ppShader) = 0;
    virtual HRESULT SetVertexShader(VertexShader* pShader) = 0;
    virtual HRESULT GetVertexShader(VertexShader** ppShader) = 0;
    virtual HRESULT SetVertexShaderConstantF(UINT StartRegister, const float* pConstantData, UINT Vector4fCount) = 0;
    virtual HRESULT SetVertexShaderConstantI(UINT StartRegister, const int* pConstantData, UINT Vector4iCount) = 0;
    virtual HRESULT SetVertexShaderConstantB(UINT StartRegister, const BOOL* pConstantData, UINT BoolCount) = 0;
    virtual HRESULT SetStreamSource(UINT StreamNumber, VertexBuffer* pStreamData, UINT OffsetInBytes,
                                    UINT Stride) = 0;
    virtual HRESULT SetIndices(IndexBuffer* pIndexData) = 0;
    virtual HRESULT CreatePixelShader(const DWORD* pFunction, PixelShader** ppShader) = 0;
    virtual HRESULT SetPixelShader(PixelShader* pShader) = 0;
    virtual HRESULT GetPixelShader(PixelShader** ppShader) = 0;
    virtual HRESULT SetPixelShaderConstantF(UINT StartRegister, const float* pConstantData, UINT Vector4fCount) = 0;
    virtual HRESULT SetPixelShaderConstantI(UINT StartRegister, const int* pConstantData, UINT Vector4iCount) = 0;
    virtual HRESULT SetPixelShaderConstantB(UINT StartRegister, const BOOL* pConstantData, UINT BoolCount) = 0;
    virtual HRESULT CreateQuery(D3DQUERYTYPE Type, Query** ppQuery) = 0;

    // Replacements for the D3DX texture loaders (D3DXGetImageInfoFromFileInMemory and
    // D3DXCreate{,Cube,Volume}TextureFromFileInMemory with their default arguments).
    virtual HRESULT GetImageInfoFromFileInMemory(const void* pSrcData, UINT SrcDataSize, ImageInfo* pSrcInfo) = 0;
    virtual HRESULT CreateTextureFromFileInMemory(const void* pSrcData, UINT SrcDataSize, Texture** ppTexture) = 0;
    virtual HRESULT CreateCubeTextureFromFileInMemory(const void* pSrcData, UINT SrcDataSize,
                                                      CubeTexture** ppCubeTexture) = 0;
    virtual HRESULT CreateVolumeTextureFromFileInMemory(const void* pSrcData, UINT SrcDataSize,
                                                        VolumeTexture** ppVolumeTexture) = 0;
    // Writes a surface (any format the backend can read back) to an image file; used for screenshots.
    virtual HRESULT SaveSurfaceToFile(const char* pDestFile, Surface* pSrcSurface) = 0;

    // The D3D9 device for D3DX-only development paths (shader compilation from source); 0 on other backends.

    // FSR 1 upscale (EASU, then RCAS at fSharpness stops, 0 sharpest) of a whole surface onto another.
    // bFast: RCAS over bilinear instead (deko3d only).
    virtual HRESULT FsrUpscale(Surface* pSrc, Surface* pDst, float fSharpness, bool bFast)
    {
        (void)pSrc, (void)pDst, (void)fSharpness, (void)bFast;
        return D3DERR_INVALIDCALL;
    }

    // Named GPU work ranges (D3DPERF events / Vulkan debug labels and profiler passes). Nestable.
    virtual void BeginEvent(const char* pName) { (void)pName; }
    virtual void EndEvent() {}
};

// The device the renderer created (for engine code that marks passes without access to the renderer).
extern Device* g_pActiveDevice;
// Bumped whenever the API-side texture, stage, sampler or texture-transform state really changes. Read and written only
// by the thread making the device calls (the render thread while it draws).
extern uint32_t g_uiStageGen;

struct ScopedEvent
{
    explicit ScopedEvent(const char* pName)
    {
        if (g_pActiveDevice)
            g_pActiveDevice->BeginEvent(pName);
    }
    ~ScopedEvent()
    {
        if (g_pActiveDevice)
            g_pActiveDevice->EndEvent();
    }
};

// IDirect3D9 equivalent: adapter and mode enumeration, format support queries, device creation.
class Instance : public Unknown
{
public:
    virtual Backend GetBackend() = 0;
    virtual UINT GetAdapterCount() = 0;
    virtual HRESULT GetAdapterIdentifier(UINT Adapter, DWORD Flags, D3DADAPTER_IDENTIFIER9* pIdentifier) = 0;
    virtual UINT GetAdapterModeCount(UINT Adapter, D3DFORMAT Format) = 0;
    virtual HRESULT EnumAdapterModes(UINT Adapter, D3DFORMAT Format, UINT Mode, D3DDISPLAYMODE* pMode) = 0;
    virtual HRESULT GetAdapterDisplayMode(UINT Adapter, D3DDISPLAYMODE* pMode) = 0;
    virtual HRESULT CheckDeviceType(UINT Adapter, D3DDEVTYPE DevType, D3DFORMAT AdapterFormat,
                                    D3DFORMAT BackBufferFormat, BOOL bWindowed) = 0;
    virtual HRESULT CheckDeviceFormat(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat, DWORD Usage,
                                      D3DRESOURCETYPE RType, D3DFORMAT CheckFormat) = 0;
    virtual HRESULT CheckDeviceMultiSampleType(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT SurfaceFormat,
                                               BOOL Windowed, D3DMULTISAMPLE_TYPE MultiSampleType,
                                               DWORD* pQualityLevels) = 0;
    virtual HRESULT CheckDepthStencilMatch(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat,
                                           D3DFORMAT RenderTargetFormat, D3DFORMAT DepthStencilFormat) = 0;
    virtual HRESULT GetDeviceCaps(UINT Adapter, D3DDEVTYPE DeviceType, D3DCAPS9* pCaps) = 0;
    virtual HMONITOR GetAdapterMonitor(UINT Adapter) = 0;
    virtual HRESULT CreateDevice(UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow, DWORD BehaviorFlags,
                                 D3DPRESENT_PARAMETERS* pPresentationParameters,
                                 Device** ppReturnedDeviceInterface) = 0;
};

// Creates the instance for a backend; 0 if the backend is unavailable (D3D9 runtime or Vulkan loader missing,
// no suitable GPU). Logs the reason.
Instance* CreateInstance(Backend eBackend);
Instance* CreateVulkanInstance();
Instance* CreateDeko3dInstance();

// The backend selected by [Display] iRenderBackend (read once at renderer creation).
Backend GetConfiguredBackend();
// [Display] bVkProfile: per-frame GPU pass timings and CPU counters to VkProfile.csv (Vulkan backend).
bool IsProfilingConfigured();

// Memory caps for backend caches and transient memory ([Display] keys, see RHIConfig.cpp). 0 = backend default.
struct Limits
{
    uint32_t uploadRingMB;     // iRHIUploadRingMB: per-frame host-visible ring (constants, UP vertices)
    uint32_t uploadRingMaxMB;  // iRHIUploadRingMaxMB: a ring that overflowed grows up to this
    uint32_t stagingMB;        // iRHIStagingMB: staging kept for texture and buffer uploads
    uint32_t stagingMaxMB;     // iRHIStagingMaxMB: staging grows up to this while streaming
    uint32_t heapBlockMB;      // iRHIHeapBlockMB: GPU memory block size (allocations are sub-allocated from blocks)
    uint32_t heapKeepMB;       // iRHIHeapKeepMB: empty blocks kept for reuse per memory type
    uint32_t shaderCacheMB;    // iRHIShaderCacheMB: on-disk compiled-shader cache; new entries stop at the cap
    uint32_t pipelineCacheMB;  // iRHIPipelineCacheMB: persisted pipeline cache; not saved above the cap
    uint32_t maxPipelines;     // iRHIMaxPipelines: in-memory pipelines; the cache is flushed when it grows past it
    uint32_t workerThreads;    // iRHIWorkerThreads: command-stream worker threads (0 = record on the engine thread)
    uint32_t queueDepth;       // iRHIQueueDepth: frames the engine thread may run ahead of the worker
    uint32_t uploadQueue;      // iRHIUploadQueue: 0 auto, 1 graphics queue only (one queue family), 2 no upload stream
};
Limits GetConfiguredLimits();

// Asks the device to write the next presented frame (the back buffer just before Present) to a PNG/BMP file.
void RequestScreenshot(const char* pPath);
// Backends, at the engine's Present call: returns the pending screenshot path and clears the request, or 0.
const char* TakeScreenshotRequest();

// Vsync in every window mode (D3D9 presented windowed immediately): 1 on, 0 off, -1 the device parameters.
void SetVSync(int aiVSync);
// The setting above and a counter that changes with it.
int GetVSync(uint32_t* apuiSerial);
// Anisotropy for mipmapped linear samplers: 0 or 1 off, else the sample count.
void SetAnisotropy(int aiSamples);
int GetAnisotropy();
// Back buffer format override (0: the device parameters'), read at device creation and Reset.
void SetBackBufferFormat(DWORD auiFormat);
DWORD GetBackBufferFormat();

// Starts the sampling profiler on the calling thread when RHI_PROFILE=1 (writes RHIProfile.txt at exit).
void StartProfilerForCurrentThread();

// Appends a line to RHI.log in the working folder (and the debugger output).
void Log(const char* pFormat, ...);

// Renderer totals since the previous call, for the stats overlay.
struct FrameStats
{
    double fFenceMs = 0, fPresentMs = 0;   // waiting on the GPU, in vkQueuePresentKHR
    uint32_t uiFrames = 0, uiDraws = 0, uiPipelines = 0;
    uint64_t uiDeviceBytes = 0;   // VkDeviceMemory held
    uint32_t uiPasses = 0, uiTransitions = 0;   // render passes begun, image layout transitions
    double fGpuMs = 0;   // GPU timestamps, frames measured (frame profiler on, VK_RHI_PROFILE=1)
    uint32_t uiGpuFrames = 0;
    double fGpuP95Ms = 0;  // deko3d, VIBLIVION_DK_GPUTIME=1
    // The render thread and the command stream worker, summed over uiFrames: the worker's frame, its wait for
    // the stream, its CPU time and its wait in vkAcquireNextImageKHR; the main thread's wait at iRHIQueueDepth, its
    // CPU time, and the frames still queued at each Present.
    double fWorkerWallMs = 0, fWorkerIdleMs = 0, fWorkerCpuMs = 0, fAcquireMs = 0;
    double fMainThrottleMs = 0, fMainCpuMs = 0;
    uint32_t uiQueueDepthSum = 0;
};
FrameStats TakeFrameStats();
// Running totals for controllers that must not reset the overlay's figures: presents, and GPU fence waits in ms.
void GetFrameTotals(uint64_t& auiPresents, double& afGpuWaitMs);
// After WinMain: saves the pipeline cache and destroys the device and instance the game never releases.
void ShutdownForExit();

}  // namespace rhi
