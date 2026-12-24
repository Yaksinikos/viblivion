// deko3d RHI backend: textures, surfaces, buffers, uploads, copies, DDS, screenshots.
// Render-thread uploads go in the frame's list, others in the loader batch.
#if defined(VIBLIVION_DEKO3D)

#include "RHI/DDS.h"
#include "RHI/Deko3d/DkDevice.h"
#include "RHI/Deko3d/DkFsrGlsl.h"
#include "RHI/Vulkan/VkFsrGlsl.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>

namespace rhi
{
namespace dk
{

// ---- TexStorage ---------------------------------------------------------------------------------------------------

void TexStorage::Touch(uint64_t uiSerial)
{
    uint64_t uiOld = lastUse.load(std::memory_order_relaxed);
    while (uiOld < uiSerial && !lastUse.compare_exchange_weak(uiOld, uiSerial, std::memory_order_relaxed))
    {
    }
}

void TexStorage::SubView(uint32_t uiSub, DkImageView& kView) const
{
    dkImageViewDefaults(&kView, &image);
    uint32_t uiLevel = uiSub % levels, uiFace = uiSub / levels;
    if (type != D3DRTYPE_VOLUMETEXTURE)
    {
        kView.type = ms ? DkImageType_2DMS : DkImageType_2D;
        kView.layerOffset = (uint16_t)uiFace;
        kView.layerCount = type == D3DRTYPE_CUBETEXTURE ? 1 : 0;
    }
    kView.mipLevelOffset = (uint8_t)uiLevel;
    kView.mipLevelCount = 1;
}

void TexStorage::GetDesc(uint32_t uiLevel, D3DSURFACE_DESC* p) const
{
    p->Format = d3dFormat;
    p->Type = D3DRTYPE_SURFACE;
    p->Usage = usage;
    p->Pool = pool;
    p->MultiSampleType = D3DMULTISAMPLE_NONE;
    p->MultiSampleQuality = 0;
    p->Width = LevelWidth(uiLevel);
    p->Height = LevelHeight(uiLevel);
}

HRESULT TexStorage::Lock(uint32_t uiSub, D3DLOCKED_RECT* pLocked, const RECT* pRect, DWORD dwFlags, D3DLOCKED_BOX* pBox,
                         const D3DBOX* pInBox)
{
    if (uiSub >= SubCount() || lockFlags[uiSub] != ~0u)
        return D3DERR_INVALIDCALL;
    uint32_t uiLevel = uiSub % levels;
    size_t uiSize = SubSize(uiLevel);
    if (!cpu[uiSub])
    {
        cpu[uiSub] = (uint8_t*)calloc(1, uiSize);
        if (!cpu[uiSub])
            return D3DERR_OUTOFVIDEOMEMORY;
        device->m_aTexCpuBytes += (int64_t)uiSize;
        bool bWhole = (dwFlags & D3DLOCK_DISCARD) ||
                      (!pRect && !pInBox && !(dwFlags & D3DLOCK_READONLY) && pool != D3DPOOL_DEFAULT);
        if (hasImage && !bWhole && lastUse.load())
            device->ReadbackSub(*this, uiSub, cpu[uiSub], SubPitch(uiLevel));
    }
    else if (hasImage && (usage & (D3DUSAGE_RENDERTARGET | D3DUSAGE_DEPTHSTENCIL)) && !(dwFlags & D3DLOCK_DISCARD))
        device->ReadbackSub(*this, uiSub, cpu[uiSub], SubPitch(uiLevel));
    uint32_t uiPitch = SubPitch(uiLevel);
    uint32_t uiRows = FormatRows(*fmt, LevelHeight(uiLevel));
    size_t uiOffset = 0;
    if (pRect)
        uiOffset =
            (size_t)(pRect->top / fmt->blockDim) * uiPitch + (size_t)(pRect->left / fmt->blockDim) * fmt->blockBytes;
    if (pInBox)
        uiOffset = (size_t)pInBox->Front * uiPitch * uiRows + (size_t)(pInBox->Top / fmt->blockDim) * uiPitch +
                   (size_t)(pInBox->Left / fmt->blockDim) * fmt->blockBytes;
    if (pLocked)
    {
        pLocked->Pitch = (INT)uiPitch;
        pLocked->pBits = cpu[uiSub] + uiOffset;
    }
    if (pBox)
    {
        pBox->RowPitch = (INT)uiPitch;
        pBox->SlicePitch = (INT)(uiPitch * uiRows);
        pBox->pBits = cpu[uiSub] + uiOffset;
    }
    lockFlags[uiSub] = dwFlags;
    return D3D_OK;
}

HRESULT TexStorage::Unlock(uint32_t uiSub)
{
    if (uiSub >= SubCount() || lockFlags[uiSub] == ~0u)
        return D3DERR_INVALIDCALL;
    DWORD dwFlags = lockFlags[uiSub];
    lockFlags[uiSub] = ~0u;
    if (hasImage && !(dwFlags & D3DLOCK_READONLY))
    {
        uint32_t uiLevel = uiSub % levels;
        DDevice::UploadPart k = {uiSub, cpu[uiSub], SubPitch(uiLevel)};
        device->UploadSubs(*this, &k, 1, device->IsRenderThread());
        if ((usage & D3DUSAGE_AUTOGENMIPMAP) && uiLevel == 0)
            device->GenerateMips(*this);
    }
    return D3D_OK;
}

DSurface* TexStorage::GetSurface(uint32_t uiSub, BaseTexture* pContainer)
{
    std::lock_guard<std::mutex> kLock(device->m_kIdMutex);
    if (!surfaces[uiSub])
        surfaces[uiSub] = new DSurface(this, uiSub, pContainer);
    return surfaces[uiSub];
}

void TexStorage::Destroy()
{
    if (!device)
        return;
    DDevice* pDevice = device;
    for (DSurface*& p : surfaces)
    {
        if (p)
        {
            p->m_pContainer = 0;
            p->m_pStorage = 0;
            p->m_bOwnsStorage = false;
            delete p;
        }
        p = 0;
    }
    for (size_t i = 0; i < cpu.size(); i++)
        if (cpu[i])
        {
            pDevice->m_aTexCpuBytes -= (int64_t)SubSize((uint32_t)(i % levels));
            free(cpu[i]);
            cpu[i] = 0;
        }
    if (hasImage || imageId)
        pDevice->DeferFree(lastUse.load(), hasImage ? &pDevice->m_kImageHeap : nullptr, mem, imageId);
    hasImage = false;
    imageId = 0;
    mem = MemAlloc();
    device = 0;
    if (holdsDeviceRef)
    {
        holdsDeviceRef = false;
        pDevice->Release();
    }
}

TexStorage* DDevice::StorageOf(BaseTexture* p)
{
    if (!p)
        return 0;
    switch (p->GetType())
    {
        case D3DRTYPE_TEXTURE: return &static_cast<DTexture*>(p)->s;
        case D3DRTYPE_CUBETEXTURE: return &static_cast<DCubeTexture*>(p)->s;
        case D3DRTYPE_VOLUMETEXTURE: return &static_cast<DVolumeTexture*>(p)->s;
        default: return 0;
    }
}

// ---- texture objects ----------------------------------------------------------------------------------------------

#define VIBLIVION_DK_DEVICE_GETTER(Cls) \
    HRESULT Cls::GetDevice(Device** pp) \
    {                                   \
        if (!pp)                        \
            return D3DERR_INVALIDCALL;  \
        s.device->AddRef();             \
        *pp = s.device;                 \
        return D3D_OK;                  \
    }
VIBLIVION_DK_DEVICE_GETTER(DTexture)
VIBLIVION_DK_DEVICE_GETTER(DCubeTexture)
VIBLIVION_DK_DEVICE_GETTER(DVolumeTexture)
#undef VIBLIVION_DK_DEVICE_GETTER

void DTexture::GenerateMipSubLevels() { s.device->GenerateMips(s); }

void DCubeTexture::GenerateMipSubLevels() { s.device->GenerateMips(s); }

void DVolumeTexture::GenerateMipSubLevels()
{
    VIBLIVION_DK_LOG_ONCE("deko3d: GenerateMipSubLevels on a volume texture is ignored");
}

HRESULT DTexture::GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc)
{
    if (Level >= s.levels || !pDesc)
        return D3DERR_INVALIDCALL;
    s.GetDesc(Level, pDesc);
    return D3D_OK;
}

HRESULT DTexture::GetSurfaceLevel(UINT Level, Surface** pp)
{
    if (Level >= s.levels || !pp)
        return D3DERR_INVALIDCALL;
    *pp = s.GetSurface(Level, this);
    AddRef();
    return D3D_OK;
}

HRESULT DTexture::LockRect(UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags)
{
    if (Level >= s.levels)
        return D3DERR_INVALIDCALL;
    return s.Lock(Level, pLockedRect, pRect, Flags);
}

HRESULT DTexture::UnlockRect(UINT Level)
{
    if (Level >= s.levels)
        return D3DERR_INVALIDCALL;
    return s.Unlock(Level);
}

HRESULT DCubeTexture::GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc)
{
    if (Level >= s.levels || !pDesc)
        return D3DERR_INVALIDCALL;
    s.GetDesc(Level, pDesc);
    return D3D_OK;
}

HRESULT DCubeTexture::GetCubeMapSurface(D3DCUBEMAP_FACES Face, UINT Level, Surface** pp)
{
    if (Level >= s.levels || (UINT)Face >= 6 || !pp)
        return D3DERR_INVALIDCALL;
    *pp = s.GetSurface(Face * s.levels + Level, this);
    AddRef();
    return D3D_OK;
}

HRESULT DCubeTexture::LockRect(D3DCUBEMAP_FACES Face, UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect,
                               DWORD Flags)
{
    if (Level >= s.levels || (UINT)Face >= 6)
        return D3DERR_INVALIDCALL;
    return s.Lock(Face * s.levels + Level, pLockedRect, pRect, Flags);
}

HRESULT DCubeTexture::UnlockRect(D3DCUBEMAP_FACES Face, UINT Level)
{
    if (Level >= s.levels || (UINT)Face >= 6)
        return D3DERR_INVALIDCALL;
    return s.Unlock(Face * s.levels + Level);
}

HRESULT DVolumeTexture::GetLevelDesc(UINT Level, D3DVOLUME_DESC* p)
{
    if (Level >= s.levels || !p)
        return D3DERR_INVALIDCALL;
    p->Format = s.d3dFormat;
    p->Type = D3DRTYPE_VOLUME;
    p->Usage = s.usage;
    p->Pool = s.pool;
    p->Width = s.LevelWidth(Level);
    p->Height = s.LevelHeight(Level);
    p->Depth = s.LevelDepth(Level);
    return D3D_OK;
}

HRESULT DVolumeTexture::LockBox(UINT Level, D3DLOCKED_BOX* pLockedVolume, const D3DBOX* pBox, DWORD Flags)
{
    if (Level >= s.levels)
        return D3DERR_INVALIDCALL;
    return s.Lock(Level, 0, 0, Flags, pLockedVolume, pBox);
}

HRESULT DVolumeTexture::UnlockBox(UINT Level)
{
    if (Level >= s.levels)
        return D3DERR_INVALIDCALL;
    return s.Unlock(Level);
}

// ---- surfaces -----------------------------------------------------------------------------------------------------

DSurface::~DSurface()
{
    if (m_bOwnsStorage && m_pStorage)
    {
        m_pStorage->surfaces.assign(m_pStorage->surfaces.size(), nullptr);  // or Destroy deletes this again
        m_pStorage->Destroy();
        delete m_pStorage;
    }
}

ULONG DSurface::AddRef()
{
    if (m_pContainer)
        return m_pContainer->AddRef();
    return (ULONG)m_aRef.fetch_add(1, std::memory_order_relaxed) + 1;
}

ULONG DSurface::Release()
{
    if (m_pContainer)
        return m_pContainer->Release();
    LONG l = m_aRef.fetch_sub(1, std::memory_order_acq_rel) - 1;
    if (!l)
        delete this;
    return (ULONG)l;
}

HRESULT DSurface::GetDevice(Device** pp)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    m_pStorage->device->AddRef();
    *pp = m_pStorage->device;
    return D3D_OK;
}

HRESULT DSurface::GetContainerTexture(BaseTexture** pp)
{
    if (!m_pContainer || !pp)
        return D3DERR_INVALIDCALL;
    m_pContainer->AddRef();
    *pp = m_pContainer;
    return D3D_OK;
}

HRESULT DSurface::GetDesc(D3DSURFACE_DESC* pDesc)
{
    if (!pDesc)
        return D3DERR_INVALIDCALL;
    m_pStorage->GetDesc(Level(), pDesc);
    pDesc->MultiSampleType = m_eMultiSample;
    return D3D_OK;
}

HRESULT DSurface::LockRect(D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags)
{
    return m_pStorage->Lock(m_uiSub, pLockedRect, pRect, Flags);
}

HRESULT DSurface::UnlockRect() { return m_pStorage->Unlock(m_uiSub); }

// ---- creation -----------------------------------------------------------------------------------------------------

uint32_t DDevice::AllocImageId()
{
    std::lock_guard<std::mutex> kLock(m_kIdMutex);
    if (!m_kFreeImageIds.empty())
    {
        uint32_t i = m_kFreeImageIds.back();
        m_kFreeImageIds.pop_back();
        return i;
    }
    if (m_uiNextImageId < kMaxImageDescriptors)
        return m_uiNextImageId++;
    return 0;
}

void DDevice::WriteImageDescriptor(TexStorage& s)
{
    DkImageView kView;
    dkImageViewDefaults(&kView, &s.image);
    kView.type = s.type == D3DRTYPE_CUBETEXTURE     ? DkImageType_Cubemap
                 : s.type == D3DRTYPE_VOLUMETEXTURE ? DkImageType_3D
                                                    : DkImageType_2D;
    for (int i = 0; i < 4; i++)
        kView.swizzle[i] = s.fmt->swizzle[i];
    DkImageDescriptor kDesc;
    dkImageDescriptorInitialize(&kDesc, &kView, false, false);
    memcpy(m_pFixedCpu + m_uiImageDescOff + s.imageId * sizeof(DkImageDescriptor), &kDesc, sizeof(kDesc));
    m_aDescWritten = true;
}

HRESULT DDevice::CreateTexStorage(TexStorage& s, D3DRESOURCETYPE eType, UINT uiW, UINT uiH, UINT uiD, UINT uiLevels,
                                  UINT uiFaces, DWORD dwUsage, D3DFORMAT eFormat, D3DPOOL ePool,
                                  D3DMULTISAMPLE_TYPE eMS)
{
    const FormatInfo& f = GetFormatInfo(eFormat);
    if (f.dk == DkImageFormat_None)
    {
        Log("deko3d: unsupported texture format %u (%c%c%c%c)", (unsigned)eFormat, (char)(eFormat & 0xFF),
            (char)((eFormat >> 8) & 0xFF), (char)((eFormat >> 16) & 0xFF), (char)((eFormat >> 24) & 0xFF));
        return D3DERR_INVALIDCALL;
    }
    if (!m_hDevice)
        return D3DERR_DEVICELOST;
    s.device = this;
    AddRef();
    s.holdsDeviceRef = true;
    s.type = eType;
    s.d3dFormat = eFormat;
    s.fmt = &f;
    s.pool = ePool;
    s.usage = dwUsage;
    s.width = uiW ? uiW : 1;
    s.height = uiH ? uiH : 1;
    s.depth = uiD ? uiD : 1;
    uint32_t uiMax = 1;
    for (uint32_t m = std::max(std::max(s.width, s.height), s.depth); m > 1; m >>= 1)
        uiMax++;
    s.levels = (uiLevels == 0 || uiLevels > uiMax) ? uiMax : uiLevels;
    s.faces = uiFaces;
    s.cpu.assign(s.SubCount(), nullptr);
    s.lockFlags.assign(s.SubCount(), ~0u);
    s.surfaces.assign(s.SubCount(), nullptr);
    if (ePool == D3DPOOL_SYSTEMMEM || ePool == D3DPOOL_SCRATCH)
        return D3D_OK;
    if (((dwUsage & D3DUSAGE_RENDERTARGET) && !f.render) || ((dwUsage & D3DUSAGE_DEPTHSTENCIL) && !f.depth))
    {
        Log("deko3d: format %u cannot be a %s", (unsigned)eFormat,
            (dwUsage & D3DUSAGE_DEPTHSTENCIL) ? "depth-stencil surface" : "render target");
        return D3DERR_INVALIDCALL;
    }

    DkImageLayoutMaker kMaker;
    dkImageLayoutMakerDefaults(&kMaker, m_hDevice);
    kMaker.type = eType == D3DRTYPE_CUBETEXTURE     ? DkImageType_Cubemap
                  : eType == D3DRTYPE_VOLUMETEXTURE ? DkImageType_3D
                                                    : DkImageType_2D;
    kMaker.format = f.dk;
    kMaker.dimensions[0] = s.width;
    kMaker.dimensions[1] = s.height;
    kMaker.dimensions[2] = eType == D3DRTYPE_VOLUMETEXTURE ? s.depth : 0;
    kMaker.mipLevels = s.levels;
    s.ms = DkMsMode_1x;
    if (eMS >= D3DMULTISAMPLE_2_SAMPLES)
    {
        kMaker.type = DkImageType_2DMS;
        kMaker.msMode = s.ms = eMS >= D3DMULTISAMPLE_4_SAMPLES ? DkMsMode_4x : DkMsMode_2x;
    }
    // Plain default-pool surfaces too: ColorFill clears them.
    if ((dwUsage & (D3DUSAGE_RENDERTARGET | D3DUSAGE_DEPTHSTENCIL)) ||
        (eType == D3DRTYPE_SURFACE && ePool == D3DPOOL_DEFAULT && f.render))
    {
        kMaker.flags |= DkImageFlags_UsageRender;
        s.renderable = true;
        // Compressed images are big-page sized: keep small ones uncompressed.
        if (m_bCompress && eType != D3DRTYPE_VOLUMETEXTURE && s.width * s.height >= 128 * 128)
            kMaker.flags |= DkImageFlags_HwCompression;
    }
    // Depth too: the 2D engine resolves a multisampled one (StretchDepth).
    if ((f.blit || f.depth) && eType != D3DRTYPE_VOLUMETEXTURE)
        kMaker.flags |= DkImageFlags_Usage2DEngine;
    if (kMaker.type != DkImageType_3D)
    {
        // deko3d shrinks block height in level offsets only: pick one that fits.
        const uint32_t uiRows = ((s.ms == DkMsMode_4x ? s.height * 2 : s.height) + f.blockDim - 1) / f.blockDim;
        const uint32_t uiGobs = (uiRows + uiRows / 2 + 7) / 8;
        uint32_t uiTile = uiGobs >= 16 ? 4 : uiGobs >= 8 ? 3 : uiGobs >= 4 ? 2 : uiGobs >= 2 ? 1 : 0;
        while (uiTile && (8u << (uiTile - 1)) >= uiRows)
            uiTile--;
        kMaker.flags |= DkImageFlags_CustomTileSize;
        kMaker.tileSize = (DkTileSize)uiTile;
    }
    DkImageLayout kLayout;
    dkImageLayoutInitialize(&kLayout, &kMaker);
    uint64_t uiSize = dkImageLayoutGetSize(&kLayout);
    if (uiSize > 0xFFFFFFFFull || !m_kImageHeap.Alloc((uint32_t)uiSize, dkImageLayoutGetAlignment(&kLayout), s.mem))
    {
        Log("deko3d: no memory for a %ux%ux%u texture (fmt %u, %u levels, %llu KB)", s.width, s.height, s.depth,
            (unsigned)eFormat, s.levels, (unsigned long long)(uiSize >> 10));
        return D3DERR_OUTOFVIDEOMEMORY;
    }
    dkImageInitialize(&s.image, &kLayout, s.mem.mem, s.mem.offset);
    s.hasImage = true;
    s.imageId = AllocImageId();
    if (!s.imageId)
        VIBLIVION_DK_LOG_ONCE("deko3d: out of image descriptors (%u); further textures sample as black",
                              kMaxImageDescriptors);
    else
        WriteImageDescriptor(s);
    return D3D_OK;
}

HRESULT DDevice::CreateStandaloneSurface(UINT w, UINT h, D3DFORMAT fmt, D3DPOOL pool, DWORD usage, Surface** pp,
                                         D3DMULTISAMPLE_TYPE ms)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    *pp = 0;
    TexStorage* s = new TexStorage();
    HRESULT hr = CreateTexStorage(*s, D3DRTYPE_SURFACE, w, h, 1, 1, 1, usage, fmt, pool, ms);
    if (FAILED(hr))
    {
        s->Destroy();
        delete s;
        return hr;
    }
    DSurface* p = new DSurface(s, 0, 0);
    p->m_bOwnsStorage = true;
    p->m_eMultiSample = ms;
    s->owner = p;
    s->surfaces[0] = p;
    *pp = p;
    return D3D_OK;
}

template <class T>
static HRESULT CreateTex(DDevice* d, T** pp, D3DRESOURCETYPE eType, UINT w, UINT h, UINT dd, UINT uiLevels,
                         UINT uiFaces, DWORD dwUsage, D3DFORMAT eFormat, D3DPOOL ePool)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    *pp = 0;
    T* p = new T();
    p->s.owner = p;
    HRESULT hr = d->CreateTexStorage(p->s, eType, w, h, dd, uiLevels, uiFaces, dwUsage, eFormat, ePool);
    if (FAILED(hr))
    {
        p->Release();
        return hr;
    }
    *pp = p;
    return D3D_OK;
}

HRESULT DDevice::CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
                               Texture** pp, HANDLE*)
{
    DTexture* p = 0;
    HRESULT hr = CreateTex(this, &p, D3DRTYPE_TEXTURE, Width, Height, 1, Levels, 1, Usage, Format, Pool);
    if (pp)
        *pp = p;
    return hr;
}

HRESULT DDevice::CreateVolumeTexture(UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage, D3DFORMAT Format,
                                     D3DPOOL Pool, VolumeTexture** pp, HANDLE*)
{
    DVolumeTexture* p = 0;
    HRESULT hr = CreateTex(this, &p, D3DRTYPE_VOLUMETEXTURE, Width, Height, Depth, Levels, 1, Usage, Format, Pool);
    if (pp)
        *pp = p;
    return hr;
}

HRESULT DDevice::CreateCubeTexture(UINT EdgeLength, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
                                   CubeTexture** pp, HANDLE*)
{
    DCubeTexture* p = 0;
    HRESULT hr = CreateTex(this, &p, D3DRTYPE_CUBETEXTURE, EdgeLength, EdgeLength, 1, Levels, 6, Usage, Format, Pool);
    if (pp)
        *pp = p;
    return hr;
}

HRESULT DDevice::CreateRenderTarget(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD,
                                    BOOL, Surface** pp, HANDLE*)
{
    if (MultiSample != D3DMULTISAMPLE_NONE)
        VIBLIVION_DK_LOG_ONCE("deko3d: multisampled render targets are created single-sample");
    return CreateStandaloneSurface(Width, Height, Format, D3DPOOL_DEFAULT, D3DUSAGE_RENDERTARGET, pp);
}

HRESULT DDevice::CreateDepthStencilSurface(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample,
                                           DWORD, BOOL, Surface** pp, HANDLE*)
{
    if (MultiSample != D3DMULTISAMPLE_NONE)
        VIBLIVION_DK_LOG_ONCE("deko3d: multisampled depth surfaces are created single-sample");
    return CreateStandaloneSurface(Width, Height, Format, D3DPOOL_DEFAULT, D3DUSAGE_DEPTHSTENCIL, pp);
}

HRESULT DDevice::CreateOffscreenPlainSurface(UINT Width, UINT Height, D3DFORMAT Format, D3DPOOL Pool, Surface** pp,
                                             HANDLE*)
{
    return CreateStandaloneSurface(Width, Height, Format, Pool, 0, pp);
}

// ---- uploads and readbacks ----------------------------------------------------------------------------------------

void DDevice::UploadSubs(TexStorage& s, const UploadPart* pParts, uint32_t uiCount, bool bInline)
{
    if (!s.hasImage || !uiCount || !m_hDevice)
        return;
    const FormatInfo& f = *s.fmt;
    uint32_t uiW = 0, uiH = 0, uiSlices = 0;
    auto Record = [&](DkCmdBuf c, const UploadPart& p, const Slice& k, uint32_t uiDkPitch, uint32_t uiRows) {
        DkImageView kView;
        s.SubView(p.sub, kView);
        DkCopyBuf kSrc = {k.gpu, uiDkPitch, uiDkPitch * uiRows};
        DkImageRect kRect = {p.x, p.y, 0, uiW, uiH, uiSlices};
        DiagBarrier(c);
        dkCmdBufCopyBufferToImage(c, &kSrc, &kView, &kRect, 0);
    };
    auto Fill = [&](const UploadPart& p, const Slice& k, uint32_t uiDkPitch, uint32_t uiRows) {
        for (uint32_t z = 0; z < uiSlices; z++)
            ConvertRows(f, p.data + (size_t)z * p.pitch * uiRows, p.pitch, k.cpu + (size_t)z * uiDkPitch * uiRows,
                        uiDkPitch, uiW, uiRows);
    };
    for (uint32_t i = 0; i < uiCount; i++)
    {
        const UploadPart& p = pParts[i];
        uint32_t uiLevel = p.sub % s.levels;
        uiW = p.w ? p.w : s.LevelWidth(uiLevel);
        uiH = p.w ? p.h : s.LevelHeight(uiLevel);
        uiSlices = p.w ? 1 : s.LevelDepth(uiLevel);
        uint32_t uiRows = FormatRows(f, uiH);
        uint32_t uiDkPitch = (uint32_t)((uiW + f.blockDim - 1) / f.blockDim) * f.dkBlockBytes;
        uint32_t uiBytes = uiDkPitch * uiRows * uiSlices;
        Slice k;
        if (bInline)
        {
            std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
            CheckListLength();
            if (!MainAlloc(uiBytes, 256, k))
            {
                VIBLIVION_DK_LOG_ONCE("deko3d: no transient memory for a %u byte texture upload", uiBytes);
                continue;
            }
            Fill(p, k, uiDkPitch, uiRows);
            EnterTransfer();
            Record(Main(), p, k, uiDkPitch, uiRows);
            s.Touch(m_kMain.serial);
            continue;
        }
        std::lock_guard<std::mutex> kLock(m_kUploadMutex);
        DkCmdBuf c = BeginUpload();
        if (!m_kUploadPool.Alloc(uiBytes, 256, m_uiUploadSerial, k))
        {
            SubmitUploadLocked();
            c = BeginUpload();
            if (!m_kUploadPool.Alloc(uiBytes, 256, m_uiUploadSerial, k, true))
            {
                VIBLIVION_DK_LOG_ONCE("deko3d: no staging memory for a %u byte texture upload", uiBytes);
                continue;
            }
        }
        Fill(p, k, uiDkPitch, uiRows);
        Record(c, p, k, uiDkPitch, uiRows);
        s.Touch(m_kUpload.serial);
    }
}

void DDevice::ReadbackSub(TexStorage& s, uint32_t uiSub, uint8_t* pDst, uint32_t uiPitch)
{
    if (!s.hasImage || !m_hDevice)
        return;
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    CheckListLength();
    m_uiStatReadbacks++;
    const FormatInfo& f = *s.fmt;
    uint32_t uiLevel = uiSub % s.levels;
    uint32_t w = s.LevelWidth(uiLevel), uiRows = FormatRows(f, s.LevelHeight(uiLevel));
    uint32_t uiSlices = s.LevelDepth(uiLevel);
    uint32_t uiDkPitch = ((w + f.blockDim - 1) / f.blockDim) * f.dkBlockBytes;
    Slice k;
    if (!MainAlloc(uiDkPitch * uiRows * uiSlices, 256, k))
    {
        VIBLIVION_DK_LOG_ONCE("deko3d: no transient memory for a readback");
        return;
    }
    {
        std::lock_guard<std::mutex> kUpload(m_kUploadMutex);
        if (m_uiUploadSerial)
            SubmitUploadLocked();
    }
    TexStorage& kRead = ResolveForRead(s);
    EnterTransfer();
    FullBarrier(Main(), 0);
    DkImageView kView;
    kRead.SubView(uiSub, kView);
    DkImageRect kRect = {0, 0, 0, w, s.LevelHeight(uiLevel), uiSlices};
    DkCopyBuf kDst = {k.gpu, uiDkPitch, uiDkPitch * uiRows};
    DiagBarrier(Main());
    dkCmdBufCopyImageToBuffer(Main(), &kView, &kRect, &kDst, 0);
    s.Touch(m_kMain.serial);
    SubmitMain(true);
    for (uint32_t z = 0; z < uiSlices; z++)
        for (uint32_t y = 0; y < uiRows; y++)
            ConvertRowBack(f, k.cpu + ((size_t)z * uiRows + y) * uiDkPitch, pDst + ((size_t)z * uiRows + y) * uiPitch,
                           w);
}

TexStorage& DDevice::ResolveForRead(TexStorage& s)
{
    if (!s.ms || s.fmt->depth)
        return s;
    TexStorage& r = *m_pBackBuffer1x->m_pStorage;
    EnterTransfer();
    DkImageView kSrc, kDst;
    s.SubView(0, kSrc);
    r.SubView(0, kDst);
    DiagBarrier(Main());
    dkCmdBufResolveImage(Main(), &kSrc, &kDst);
    FullBarrier(Main(), 0);  // the caller reads it
    s.Touch(m_kMain.serial);
    r.Touch(m_kMain.serial);
    return r;
}

void DDevice::GenerateMips(TexStorage& s)
{
    if (!s.hasImage || s.levels < 2 || !m_hDevice)
        return;
    if (!s.fmt->blit || s.type == D3DRTYPE_VOLUMETEXTURE)
    {
        VIBLIVION_DK_LOG_ONCE("deko3d: mip generation for format %u is not supported", (unsigned)s.d3dFormat);
        return;
    }
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    CheckListLength();
    {
        std::lock_guard<std::mutex> kUpload(m_kUploadMutex);
        if (m_uiUploadSerial)
            SubmitUploadLocked();
    }
    EnterTransfer();
    DkCmdBuf c = Main();
    for (uint32_t l = 1; l < s.levels; l++)
    {
        FullBarrier(c, 0);
        for (uint32_t f = 0; f < s.faces; f++)
        {
            DkImageView kSrc, kDst;
            s.SubView(f * s.levels + l - 1, kSrc);
            s.SubView(f * s.levels + l, kDst);
            DkImageRect kSrcRect = {0, 0, 0, s.LevelWidth(l - 1), s.LevelHeight(l - 1), 1};
            DkImageRect kDstRect = {0, 0, 0, s.LevelWidth(l), s.LevelHeight(l), 1};
            DiagBarrier(c);
            dkCmdBufBlitImage(c, &kSrc, &kSrcRect, &kDst, &kDstRect,
                              s.fmt->filter ? DkBlitFlag_FilterLinear : DkBlitFlag_FilterNearest, 0);
        }
    }
    FullBarrier(c, 0);
    s.Touch(m_kMain.serial);
}

// ---- copies -------------------------------------------------------------------------------------------------------

HRESULT DDevice::UpdateTexture(BaseTexture* pSrc, BaseTexture* pDst)
{
    TexStorage* s = StorageOf(pSrc);
    TexStorage* d = StorageOf(pDst);
    if (!s || !d || s->faces != d->faces)
        return D3DERR_INVALIDCALL;
    uint32_t uiSkip = 0;
    while (uiSkip < s->levels && s->LevelWidth(uiSkip) > d->width)
        uiSkip++;
    std::vector<UploadPart> kParts;
    for (uint32_t f = 0; f < d->faces; f++)
        for (uint32_t l = 0; l < d->levels && l + uiSkip < s->levels; l++)
        {
            uint8_t* pData = s->cpu[f * s->levels + l + uiSkip];
            if (!pData)
                continue;
            uint32_t uiSub = f * d->levels + l;
            if (d->hasImage)
                kParts.push_back({uiSub, pData, s->SubPitch(l + uiSkip)});
            else
            {
                if (!d->cpu[uiSub])
                {
                    d->cpu[uiSub] = (uint8_t*)malloc(d->SubSize(l));
                    if (!d->cpu[uiSub])
                        return D3DERR_OUTOFVIDEOMEMORY;
                    m_aTexCpuBytes += (int64_t)d->SubSize(l);
                }
                memcpy(d->cpu[uiSub], pData, std::min(d->SubSize(l), s->SubSize(l + uiSkip)));
            }
        }
    if (!kParts.empty())
        UploadSubs(*d, kParts.data(), (uint32_t)kParts.size(), IsRenderThread());
    return D3D_OK;
}

HRESULT DDevice::UpdateSurface(Surface* pSrc, const RECT* pSrcRect, Surface* pDst, const POINT* pDstPoint)
{
    DSurface* s = static_cast<DSurface*>(pSrc);
    DSurface* d = static_cast<DSurface*>(pDst);
    if (!s || !d || !s->m_pStorage || !d->m_pStorage || s->m_pStorage->d3dFormat != d->m_pStorage->d3dFormat)
        return D3DERR_INVALIDCALL;
    const FormatInfo& f = *s->m_pStorage->fmt;
    const LONG sw = (LONG)s->Width(), sh = (LONG)s->Height(), dw = (LONG)d->Width(), dh = (LONG)d->Height();
    const RECT r = pSrcRect ? *pSrcRect : RECT{0, 0, sw, sh};
    const POINT pt = pDstPoint ? *pDstPoint : POINT{0, 0};
    const LONG w = r.right - r.left, h = r.bottom - r.top, bd = (LONG)f.blockDim;
    if (r.left < 0 || r.top < 0 || w <= 0 || h <= 0 || r.right > sw || r.bottom > sh || pt.x < 0 || pt.y < 0 ||
        pt.x + w > dw || pt.y + h > dh || r.left % bd || r.top % bd || pt.x % bd || pt.y % bd ||
        (w % bd && (r.right != sw || pt.x + w != dw)) || (h % bd && (r.bottom != sh || pt.y + h != dh)))
        return D3DERR_INVALIDCALL;
    const uint8_t* pData = s->m_pStorage->cpu[s->m_uiSub];
    if (pData && d->m_pStorage->hasImage)
    {
        const uint32_t uiPitch = s->m_pStorage->SubPitch(s->Level());
        UploadPart k = {d->m_uiSub, pData + (size_t)(r.top / bd) * uiPitch + (size_t)(r.left / bd) * f.blockBytes,
                        uiPitch};
        if (w != dw || h != dh)
        {
            k.x = (uint32_t)pt.x;
            k.y = (uint32_t)pt.y;
            k.w = (uint32_t)w;
            k.h = (uint32_t)h;
        }
        UploadSubs(*d->m_pStorage, &k, 1, IsRenderThread());
    }
    return D3D_OK;
}

HRESULT DDevice::GetRenderTargetData(Surface* pRenderTarget, Surface* pDestSurface)
{
    DSurface* s = static_cast<DSurface*>(pRenderTarget);
    DSurface* d = static_cast<DSurface*>(pDestSurface);
    if (!s || !d || !s->m_pStorage->hasImage)
        return D3DERR_INVALIDCALL;
    TexStorage& ds = *d->m_pStorage;
    if (!ds.cpu[d->m_uiSub])
    {
        ds.cpu[d->m_uiSub] = (uint8_t*)calloc(1, ds.SubSize(d->Level()));
        if (!ds.cpu[d->m_uiSub])
            return D3DERR_OUTOFVIDEOMEMORY;
        m_aTexCpuBytes += (int64_t)ds.SubSize(d->Level());
    }
    ReadbackSub(*s->m_pStorage, s->m_uiSub, ds.cpu[d->m_uiSub], ds.SubPitch(d->Level()));
    return D3D_OK;
}

HRESULT DDevice::StretchDepth(DSurface* s, DSurface* d)
{
    if (s->m_pStorage == d->m_pStorage || s->m_pStorage->fmt->dk != d->m_pStorage->fmt->dk ||
        s->Width() != d->Width() || s->Height() != d->Height() || s->m_uiSub || d->m_uiSub)
    {
        VIBLIVION_DK_LOG_ONCE("deko3d: depth StretchRect between incompatible surfaces refused");
        return D3DERR_INVALIDCALL;
    }
    EnterTransfer();
    DkImageView kSrc, kDst;
    s->m_pStorage->SubView(0, kSrc);
    d->m_pStorage->SubView(0, kDst);
    DkImageRect kRect = {0, 0, 0, s->Width(), s->Height(), 1};
    DiagBarrier(Main());
    if (s->m_pStorage->ms)  // one sample of each pixel
        dkCmdBufBlitImage(Main(), &kSrc, &kRect, &kDst, &kRect, DkBlitFlag_FilterNearest, 0);
    else
        dkCmdBufCopyImage(Main(), &kSrc, &kRect, &kDst, &kRect, 0);
    ZcullInvalidateNext();
    return D3D_OK;
}

// deko3d invalidates zcull on a new depth address: bind the dummy depth first.
void DDevice::ZcullInvalidateNext()
{
    if (!m_bZcull)
        return;
    if (!m_kZcullDummy.hasImage &&
        SUCCEEDED(CreateTexStorage(m_kZcullDummy, D3DRTYPE_SURFACE, 8, 8, 1, 1, 1, D3DUSAGE_DEPTHSTENCIL, D3DFMT_D24S8,
                                   D3DPOOL_DEFAULT)) &&
        m_kZcullDummy.holdsDeviceRef)
    {
        m_kZcullDummy.holdsDeviceRef = false;  // device-owned
        Release();
    }
    m_bZcullStale = true;
    m_bRTDirty = true;
}

// deko3d keeps zcull's direction from the last depth clear: clear to 1.0 for LESS.
void DDevice::ZcullDirectionReset()
{
    ZcullInvalidateNext();
    if (!m_kZcullDummy.hasImage)
        return;
    if (!m_bZcullLowClearLogged)
    {
        m_bZcullLowClearLogged = true;
        Log("deko3d: depth cleared below 0.5: zcull direction set back to LESS by a dummy clear");
    }
    DkImageView kDummy;
    m_kZcullDummy.SubView(0, kDummy);
    dkCmdBufBindRenderTargets(Main(), nullptr, 0, &kDummy);
    EmitScissor({0, 0, 8, 8});
    dkCmdBufClearDepthStencil(Main(), true, 1.0f, 0, 0);
    m_bZcullStale = false;
    m_bRTDirty = true;
}

HRESULT DDevice::StretchRect(Surface* pSrc, const RECT* pSrcRect, Surface* pDst, const RECT* pDstRect,
                             D3DTEXTUREFILTERTYPE Filter)
{
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    CheckListLength();
    MarkRenderThread();
    DSurface* s = static_cast<DSurface*>(pSrc);
    DSurface* d = static_cast<DSurface*>(pDst);
    if (!s || !d || !s->m_pStorage->hasImage || !d->m_pStorage->hasImage)
        return D3DERR_INVALIDCALL;
    TexStorage& ss = *s->m_pStorage;
    TexStorage& ds = *d->m_pStorage;
    RECT sr = pSrcRect ? *pSrcRect : RECT{0, 0, (LONG)s->Width(), (LONG)s->Height()};
    RECT dr = pDstRect ? *pDstRect : RECT{0, 0, (LONG)d->Width(), (LONG)d->Height()};
    sr.left = std::max<LONG>(sr.left, 0);
    sr.top = std::max<LONG>(sr.top, 0);
    sr.right = std::min<LONG>(sr.right, (LONG)s->Width());
    sr.bottom = std::min<LONG>(sr.bottom, (LONG)s->Height());
    dr.left = std::max<LONG>(dr.left, 0);
    dr.top = std::max<LONG>(dr.top, 0);
    dr.right = std::min<LONG>(dr.right, (LONG)d->Width());
    dr.bottom = std::min<LONG>(dr.bottom, (LONG)d->Height());
    if (m_pTrace)
        TraceSurfaces("S", s, sr, d, dr, (DWORD)Filter);
    if (sr.right <= sr.left || sr.bottom <= sr.top || dr.right <= dr.left || dr.bottom <= dr.top)
        return D3DERR_INVALIDCALL;
    if (ds.ms)
        return D3DERR_INVALIDCALL;  // D3D9 only resolves into single-sample surfaces
    if (ss.fmt->depth || ds.fmt->depth)
    {
        ss.Touch(m_kMain.serial);
        ds.Touch(m_kMain.serial);
        return StretchDepth(s, d);
    }
    EnterTransfer();
    DkImageView kSrc, kDst;
    ss.SubView(s->m_uiSub, kSrc);
    ds.SubView(d->m_uiSub, kDst);
    DkImageRect kSrcRect = {
        (uint32_t)sr.left, (uint32_t)sr.top, 0, (uint32_t)(sr.right - sr.left), (uint32_t)(sr.bottom - sr.top), 1};
    DkImageRect kDstRect = {
        (uint32_t)dr.left, (uint32_t)dr.top, 0, (uint32_t)(dr.right - dr.left), (uint32_t)(dr.bottom - dr.top), 1};
    bool bSameSize = kSrcRect.width == kDstRect.width && kSrcRect.height == kDstRect.height;
    if (ss.ms && ds.fmt->blit)
    {
        // The 2D engine filters each pixel's samples: a resolve.
        DiagBarrier(Main());
        dkCmdBufBlitImage(Main(), &kSrc, &kSrcRect, &kDst, &kDstRect, DkBlitFlag_FilterLinear, 0);
        ss.Touch(m_kMain.serial);
        ds.Touch(m_kMain.serial);
        // The scene left the back buffer, whole or scaled in its top-left corner: the rest of the frame draws
        // single-sample, starting from the resolve.
        if (bSameSize && !sr.left && !sr.top && !dr.left && !dr.top && kDstRect.width == d->Width() &&
            kDstRect.height == d->Height())
        {
            TexStorage& kOne = *m_pBackBuffer1x->m_pStorage;
            kOne.SubView(0, kDst);
            dkCmdBufBlitImage(Main(), &kSrc, &kSrcRect, &kDst, &kSrcRect, DkBlitFlag_FilterLinear, 0);
            kOne.Touch(m_kMain.serial);
            SwapBackBufferSamples();
            m_bDepth1xClear = true;
        }
        return D3D_OK;
    }
    const TexStorage* pFrom = &ss;
    if (&ss == &ds && s->m_uiSub == d->m_uiSub)
    {
        FullBarrier(Main(), 0);
        // The 2D engine smears overlapping rects on hardware: copy out first.
        if (sr.left < dr.right && dr.left < sr.right && sr.top < dr.bottom && dr.top < sr.bottom)
        {
            VIBLIVION_DK_LOG_ONCE("deko3d: StretchRect within one surface with overlapping rects");
            if (!BlitScratch(ss, kSrcRect.width, kSrcRect.height))
                return D3DERR_INVALIDCALL;
            DkImageView kTmp;
            m_kBlitScratch.SubView(0, kTmp);
            DkImageRect kTmpRect = {0, 0, 0, kSrcRect.width, kSrcRect.height, 1};
            dkCmdBufCopyImage(Main(), &kSrc, &kSrcRect, &kTmp, &kTmpRect, 0);
            FullBarrier(Main(), 0);
            m_kBlitScratch.Touch(m_kMain.serial);
            ss.Touch(m_kMain.serial);
            kSrc = kTmp;
            kSrcRect = kTmpRect;
            pFrom = &m_kBlitScratch;
        }
    }
    DiagBarrier(Main());
    if (bSameSize && ss.fmt->dk == ds.fmt->dk && pFrom != &ds)
        dkCmdBufCopyImage(Main(), &kSrc, &kSrcRect, &kDst, &kDstRect, 0);
    else if (ss.fmt->blit && ds.fmt->blit && ss.type != D3DRTYPE_VOLUMETEXTURE && ds.type != D3DRTYPE_VOLUMETEXTURE)
    {
        bool bLinear = Filter == D3DTEXF_LINEAR && ss.fmt->filter && !bSameSize;
        TexStorage& kFrom = pFrom == &ss ? ss : m_kBlitScratch;
        if (!(m_iShaderBlit == 1 || (m_iShaderBlit == 2 && !bSameSize)) || (pFrom == &ss && s->m_uiSub) ||
            !ds.renderable || &kFrom == &ds || !ShaderBlit(kFrom, kSrcRect, kDst, kDstRect, bLinear))
            dkCmdBufBlitImage(Main(), &kSrc, &kSrcRect, &kDst, &kDstRect,
                              bLinear ? DkBlitFlag_FilterLinear : DkBlitFlag_FilterNearest, 0);
    }
    else
    {
        static std::atomic<int> s_aWarned{0};
        if (s_aWarned.fetch_add(1) < 5)
            Log("deko3d: StretchRect between formats %u and %u needs a blit the 2D engine lacks; skipped",
                (unsigned)ss.d3dFormat, (unsigned)ds.d3dFormat);
    }
    // Touched last: ShaderBlit can submit the list and draw in the next one.
    if (pFrom == &ss)
        ss.Touch(m_kMain.serial);
    else
        m_kBlitScratch.Touch(m_kMain.serial);
    ds.Touch(m_kMain.serial);
    return D3D_OK;
}

bool DDevice::BlitScratch(TexStorage& ss, uint32_t uiW, uint32_t uiH)
{
    TexStorage& t = m_kBlitScratch;
    if (t.hasImage && t.d3dFormat == ss.d3dFormat && t.width >= uiW && t.height >= uiH)
        return true;
    uiW = std::max(uiW, t.d3dFormat == ss.d3dFormat ? t.width : 0u);
    uiH = std::max(uiH, t.d3dFormat == ss.d3dFormat ? t.height : 0u);
    t.Destroy();
    HRESULT hr =
        CreateTexStorage(t, D3DRTYPE_TEXTURE, uiW, uiH, 1, 1, 1, D3DUSAGE_RENDERTARGET, ss.d3dFormat, D3DPOOL_DEFAULT);
    if (t.holdsDeviceRef)
    {
        t.holdsDeviceRef = false;
        Release();
    }
    if (FAILED(hr) || !t.hasImage)
    {
        t.Destroy();
        return false;
    }
    return true;
}

bool DDevice::FsrInit()
{
    if (m_bFsrTried)
        return m_bFsrOk;
    m_bFsrTried = true;
    if (!m_bShadersOk || m_uiNextSamplerId >= kMaxSamplerDescriptors)
        return false;
    static const char* const s_apName[3] = {"fsr_vs", "fsr_easu", "fsr_rcas"};
    for (int i = 0; i < 3; i++)
        if (!(m_apFsrShader[i] = m_kShaders.Get(vk::FsrGlsl((vk::FsrShader)i, true), i != 0, s_apName[i])))
            return false;
    m_apFsrShader[3] = m_kShaders.Get(dk::FsrFastGlsl(), true, "fsr_fast");
    DkSampler k;
    dkSamplerDefaults(&k);
    k.magFilter = k.minFilter = DkFilter_Linear;
    k.wrapMode[0] = k.wrapMode[1] = k.wrapMode[2] = DkWrapMode_ClampToEdge;
    DkSamplerDescriptor kDesc;
    dkSamplerDescriptorInitialize(&kDesc, &k);
    m_uiFsrSampler = m_uiNextSamplerId++;
    memcpy(m_pFixedCpu + m_uiSamplerDescOff + m_uiFsrSampler * sizeof(DkSamplerDescriptor), &kDesc, sizeof(kDesc));
    m_aDescWritten = true;
    m_bFsrOk = true;
    return true;
}

bool DDevice::FsrPasses(DSurface* s, DSurface* d, float fSharpness, bool bFast)
{
    TexStorage& ss = *s->m_pStorage;
    TexStorage& ds = *d->m_pStorage;
    if (!ss.hasImage || !ss.imageId || ss.ms || ss.type == D3DRTYPE_CUBETEXTURE || ss.type == D3DRTYPE_VOLUMETEXTURE ||
        s->m_uiSub || !ds.hasImage || !ds.renderable || &ss == &ds || !FsrInit())
        return false;
    bool bTwo = !bFast || !m_apFsrShader[3];
    int iMode = bTwo ? 1 : 0;
    if (iMode != m_iFsrModeLogged)
    {
        Log("deko3d: FSR ready, %s%s", bTwo ? "quality" : "fast", bFast && bTwo ? " (no fast shader)" : "");
        m_iFsrModeLogged = iMode;
    }
    uint32_t uiW = d->Width(), uiH = d->Height();
    TexStorage& m = m_kFsrMid;
    if (bTwo && (!m.hasImage || m.d3dFormat != ss.d3dFormat || m.width != uiW || m.height != uiH))
    {
        m.Destroy();
        HRESULT hr = CreateTexStorage(m, D3DRTYPE_TEXTURE, uiW, uiH, 1, 1, 1, D3DUSAGE_RENDERTARGET, ss.d3dFormat,
                                      D3DPOOL_DEFAULT);
        if (m.holdsDeviceRef)
        {
            m.holdsDeviceRef = false;
            Release();
        }
        if (FAILED(hr) || !m.imageId)
        {
            m.Destroy();
            return false;
        }
    }
    Slice kCon;
    if (!MainAlloc(512, DK_UNIFORM_BUF_ALIGNMENT, kCon))
        return false;
    float fInW = (float)s->Width(), fInH = (float)s->Height();
    float fSharp = exp2f(-(fSharpness < 0.0f ? 0.0f : fSharpness));
    // clang-format off: one row per FsrEasuCon constant
    float afEasu[16] = {fInW / uiW, fInH / uiH, 0.5f * fInW / uiW - 0.5f, 0.5f * fInH / uiH - 0.5f,
                        1.0f / fInW, 1.0f / fInH, 1.0f / fInW, -1.0f / fInH,
                        -1.0f / fInW, 2.0f / fInH, 1.0f / fInW, 2.0f / fInH,
                        0.0f, 4.0f / fInH, 0.0f, 0.0f};
    // clang-format on
    float afRcas[16] = {fSharp, 0.0f, 0.0f, 0.0f, 1.0f / uiW, 1.0f / uiH};
    memcpy(kCon.cpu, bTwo ? afEasu : afRcas, sizeof(afEasu));
    memcpy(kCon.cpu + 256, afRcas, sizeof(afRcas));

    EnterDraw();
    DkCmdBuf c = Main();
    if (m_pGpuTime)
        GpuMark(GPU_PASS, "fsr");
    ss.Touch(m_kMain.serial);
    ds.Touch(m_kMain.serial);
    if (bTwo)
        m.Touch(m_kMain.serial);
    DkRasterizerState kRaster;
    dkRasterizerStateDefaults(&kRaster);
    kRaster.cullMode = DkFace_None;
    dkCmdBufBindRasterizerState(c, &kRaster);
    DkDepthStencilState kDS;
    dkDepthStencilStateDefaults(&kDS);
    kDS.depthTestEnable = kDS.depthWriteEnable = false;
    dkCmdBufBindDepthStencilState(c, &kDS);
    DkColorState kColor;
    dkColorStateDefaults(&kColor);
    dkCmdBufBindColorState(c, &kColor);
    DkColorWriteState kWrite;
    dkColorWriteStateDefaults(&kWrite);
    dkCmdBufBindColorWriteState(c, &kWrite);
    auto Pass = [&](TexStorage& kSrc, TexStorage& kDst, uint32_t uiSub, uint32_t uiCon, const DkShader* pPS) {
        dkCmdBufBarrier(c, DkBarrier_Fragments, DkInvalidateFlags_Image);
        DkImageView kView;
        kDst.SubView(uiSub, kView);
        const DkImageView* pView = &kView;
        dkCmdBufBindRenderTargets(c, &pView, 1, nullptr);
        BindSamples(c, kDst.ms);
        DkViewport kVp = {0.0f, 0.0f, (float)uiW, (float)uiH, 0.0f, 1.0f};
        dkCmdBufSetViewports(c, 0, &kVp, 1);
        DkScissor kSc = {0, 0, uiW, uiH};
        dkCmdBufSetScissors(c, 0, &kSc, 1);
        const DkShader* apShaders[2] = {m_apFsrShader[0], pPS};
        dkCmdBufBindShaders(c, DkStageFlag_GraphicsMask, apShaders, 2);
        dkCmdBufBindTexture(c, DkStage_Fragment, 0, dkMakeTextureHandle(kSrc.imageId, m_uiFsrSampler));
        dkCmdBufBindUniformBuffer(c, DkStage_Fragment, 4, kCon.gpu + uiCon, 256);
        FlushDescriptors(c);
        DiagBarrier(c);
        dkCmdBufDraw(c, DkPrimitive_Triangles, 3, 1, 0, 0);
    };
    if (bTwo)
    {
        Pass(ss, m, 0, 0, m_apFsrShader[1]);
        Pass(m, ds, d->m_uiSub, 256, m_apFsrShader[2]);
    }
    else
        Pass(ss, ds, d->m_uiSub, 0, m_apFsrShader[3]);
    m_bDrawnSinceBarrier = true;
    m_bEmitAll = m_bRTDirty = m_bStateDirty = m_bViewportDirty = true;
    m_apBoundShader[0] = m_apBoundShader[1] = nullptr;
    m_auiBoundTexValid[0] &= ~1u;
    return true;
}

HRESULT DDevice::FsrUpscale(Surface* pSrc, Surface* pDst, float fSharpness, bool bFast)
{
    if (!pSrc || !pDst)
        return D3DERR_INVALIDCALL;
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    CheckListLength();
    MarkRenderThread();
    if (FsrPasses(static_cast<DSurface*>(pSrc), static_cast<DSurface*>(pDst), fSharpness, bFast))
        return D3D_OK;
    VIBLIVION_DK_LOG_ONCE("deko3d: FSR upscale is a bilinear blit (no FSR shaders or an unsampleable source)");
    return StretchRect(pSrc, nullptr, pDst, nullptr, D3DTEXF_LINEAR);
}

bool DDevice::PresentGamma(TexStorage& kBack, const DkImageView& kDst, const DkImageRect& kDstRect)
{
    if (!m_bGammaTried)
    {
        m_bGammaTried = true;
        if (FsrInit())
            m_pGammaShader = m_kShaders.Get(GammaPixelGlsl(), true, "gamma");
        Log("deko3d: gamma ramp on screen %s", m_pGammaShader ? "ready" : "unavailable (no shader)");
    }
    if (!m_pGammaShader || !kBack.imageId)
        return false;
    Slice kCon;
    if (!MainAlloc(16 + 256 * 16, DK_UNIFORM_BUF_ALIGNMENT, kCon))
        return false;
    kBack.Touch(m_kMain.serial);  // MainAlloc may have started a new list
    float* pCon = (float*)kCon.cpu;
    float afXf[4] = {1.0f / kDstRect.width, 1.0f / kDstRect.height, -(float)kDstRect.x / kDstRect.width,
                     -(float)kDstRect.y / kDstRect.height};
    memcpy(pCon, afXf, sizeof(afXf));
    for (uint32_t i = 0; i < 256; i++)
    {
        float afLut[4] = {m_kGammaRamp.red[i] / 65535.0f, m_kGammaRamp.green[i] / 65535.0f,
                          m_kGammaRamp.blue[i] / 65535.0f, 1.0f};
        memcpy(pCon + 4 + i * 4, afLut, sizeof(afLut));
    }
    EnterDraw();
    DkCmdBuf c = Main();
    dkCmdBufBarrier(c, DkBarrier_Fragments, DkInvalidateFlags_Image);
    const DkImageView* pView = &kDst;
    dkCmdBufBindRenderTargets(c, &pView, 1, nullptr);
    BindSamples(c, DkMsMode_1x);
    DkRasterizerState kRaster;
    dkRasterizerStateDefaults(&kRaster);
    kRaster.cullMode = DkFace_None;
    dkCmdBufBindRasterizerState(c, &kRaster);
    DkDepthStencilState kDS;
    dkDepthStencilStateDefaults(&kDS);
    kDS.depthTestEnable = kDS.depthWriteEnable = false;
    dkCmdBufBindDepthStencilState(c, &kDS);
    DkColorState kColor;
    dkColorStateDefaults(&kColor);
    dkCmdBufBindColorState(c, &kColor);
    DkColorWriteState kWrite;
    dkColorWriteStateDefaults(&kWrite);
    dkCmdBufBindColorWriteState(c, &kWrite);
    DkViewport kVp = {(float)kDstRect.x, (float)kDstRect.y, (float)kDstRect.width, (float)kDstRect.height, 0.0f, 1.0f};
    dkCmdBufSetViewports(c, 0, &kVp, 1);
    DkScissor kSc = {kDstRect.x, kDstRect.y, kDstRect.width, kDstRect.height};
    dkCmdBufSetScissors(c, 0, &kSc, 1);
    const DkShader* apShaders[2] = {m_apFsrShader[0], m_pGammaShader};
    dkCmdBufBindShaders(c, DkStageFlag_GraphicsMask, apShaders, 2);
    dkCmdBufBindTexture(c, DkStage_Fragment, 0, dkMakeTextureHandle(kBack.imageId, m_uiFsrSampler));
    dkCmdBufBindUniformBuffer(c, DkStage_Fragment, 4, kCon.gpu, 16 + 256 * 16);
    FlushDescriptors(c);
    DiagBarrier(c);
    dkCmdBufDraw(c, DkPrimitive_Triangles, 3, 1, 0, 0);
    m_bDrawnSinceBarrier = true;
    m_bEmitAll = m_bRTDirty = m_bStateDirty = m_bViewportDirty = true;
    m_apBoundShader[0] = m_apBoundShader[1] = nullptr;
    m_auiBoundTexValid[0] &= ~1u;
    m_kLastScissor = kSc;
    return true;
}

bool DDevice::ShaderBlit(TexStorage& ss, const DkImageRect& kSrcRect, const DkImageView& kDst,
                         const DkImageRect& kDstRect, bool bLinear)
{
    if (!m_bBlitTried)
    {
        m_bBlitTried = true;
        if (FsrInit() && m_uiNextSamplerId < kMaxSamplerDescriptors)
        {
            m_pBlitShader = m_kShaders.Get(BlitPixelGlsl(), true, "blit");
            DkSampler k;
            dkSamplerDefaults(&k);
            k.magFilter = k.minFilter = DkFilter_Nearest;
            k.wrapMode[0] = k.wrapMode[1] = k.wrapMode[2] = DkWrapMode_ClampToEdge;
            DkSamplerDescriptor kDesc;
            dkSamplerDescriptorInitialize(&kDesc, &k);
            m_uiBlitPointSampler = m_uiNextSamplerId++;
            memcpy(m_pFixedCpu + m_uiSamplerDescOff + m_uiBlitPointSampler * sizeof(DkSamplerDescriptor), &kDesc,
                   sizeof(kDesc));
            m_aDescWritten = true;
        }
        Log("deko3d: shader blit %s", m_pBlitShader ? "ready" : "unavailable (no shader)");
    }
    if (!m_pBlitShader || !ss.imageId || ss.type == D3DRTYPE_CUBETEXTURE || ss.type == D3DRTYPE_VOLUMETEXTURE ||
        !kDstRect.width || !kDstRect.height)
        return false;
    Slice kCon;
    if (!MainAlloc(16, DK_UNIFORM_BUF_ALIGNMENT, kCon))
        return false;
    const float fSX = (float)kSrcRect.width / kDstRect.width, fSY = (float)kSrcRect.height / kDstRect.height;
    const float fTW = (float)ss.width, fTH = (float)ss.height;
    float afXf[4] = {fSX / fTW, fSY / fTH, ((float)kSrcRect.x - kDstRect.x * fSX) / fTW,
                     ((float)kSrcRect.y - kDstRect.y * fSY) / fTH};
    memcpy(kCon.cpu, afXf, sizeof(afXf));
    EnterDraw();
    DkCmdBuf c = Main();
    if (m_pGpuTime)
        GpuMark(GPU_PASS, "shader blit");
    dkCmdBufBarrier(c, DkBarrier_Fragments, DkInvalidateFlags_Image);
    const DkImageView* pView = &kDst;
    dkCmdBufBindRenderTargets(c, &pView, 1, nullptr);
    BindSamples(c, DkMsMode_1x);
    DkRasterizerState kRaster;
    dkRasterizerStateDefaults(&kRaster);
    kRaster.cullMode = DkFace_None;
    dkCmdBufBindRasterizerState(c, &kRaster);
    DkDepthStencilState kDS;
    dkDepthStencilStateDefaults(&kDS);
    kDS.depthTestEnable = kDS.depthWriteEnable = false;
    dkCmdBufBindDepthStencilState(c, &kDS);
    DkColorState kColor;
    dkColorStateDefaults(&kColor);
    dkCmdBufBindColorState(c, &kColor);
    DkColorWriteState kWrite;
    dkColorWriteStateDefaults(&kWrite);
    dkCmdBufBindColorWriteState(c, &kWrite);
    DkViewport kVp = {(float)kDstRect.x, (float)kDstRect.y, (float)kDstRect.width, (float)kDstRect.height, 0.0f, 1.0f};
    dkCmdBufSetViewports(c, 0, &kVp, 1);
    DkScissor kSc = {kDstRect.x, kDstRect.y, kDstRect.width, kDstRect.height};
    dkCmdBufSetScissors(c, 0, &kSc, 1);
    const DkShader* apShaders[2] = {m_apFsrShader[0], m_pBlitShader};
    dkCmdBufBindShaders(c, DkStageFlag_GraphicsMask, apShaders, 2);
    dkCmdBufBindTexture(c, DkStage_Fragment, 0,
                        dkMakeTextureHandle(ss.imageId, bLinear ? m_uiFsrSampler : m_uiBlitPointSampler));
    dkCmdBufBindUniformBuffer(c, DkStage_Fragment, 4, kCon.gpu, 16);
    FlushDescriptors(c);
    DiagBarrier(c);
    dkCmdBufDraw(c, DkPrimitive_Triangles, 3, 1, 0, 0);
    dkCmdBufBarrier(c, DkBarrier_Fragments, DkInvalidateFlags_Image);
    m_bDrawnSinceBarrier = true;
    m_bEmitAll = m_bRTDirty = m_bStateDirty = m_bViewportDirty = true;
    m_apBoundShader[0] = m_apBoundShader[1] = nullptr;
    m_auiBoundTexValid[0] &= ~1u;
    m_kLastScissor = kSc;
    VIBLIVION_DK_LOG_ONCE("deko3d: StretchRect drawn by the shader blit");
    return true;
}

HRESULT DDevice::ColorFill(Surface* pSurface, const RECT* pRect, D3DCOLOR color)
{
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    CheckListLength();
    MarkRenderThread();
    DSurface* s = static_cast<DSurface*>(pSurface);
    if (!s || !s->m_pStorage->hasImage)
        return D3DERR_INVALIDCALL;
    TexStorage& t = *s->m_pStorage;
    RECT r = pRect ? *pRect : RECT{0, 0, (LONG)s->Width(), (LONG)s->Height()};
    r.left = std::max<LONG>(r.left, 0);
    r.top = std::max<LONG>(r.top, 0);
    r.right = std::min<LONG>(r.right, (LONG)s->Width());
    r.bottom = std::min<LONG>(r.bottom, (LONG)s->Height());
    if (r.right <= r.left || r.bottom <= r.top)
        return D3D_OK;
    if (t.fmt->render && !t.fmt->depth && t.renderable)
    {
        EnterDraw();
        DkImageView kView;
        t.SubView(s->m_uiSub, kView);
        const DkImageView* pView = &kView;
        if (m_pGpuTime)
            GpuMark(GPU_PASS, "color fill");
        dkCmdBufBarrier(Main(), DkBarrier_Fragments, 0);
        dkCmdBufBindRenderTargets(Main(), &pView, 1, nullptr);
        EmitScissor({(uint32_t)r.left, (uint32_t)r.top, (uint32_t)(r.right - r.left), (uint32_t)(r.bottom - r.top)});
        float af[4];
        ColorToFloat(color, af);
        PhysicalColor(*t.fmt, af);
        DiagBarrier(Main());
        dkCmdBufClearColorFloat(Main(), 0, DkColorMask_RGBA, af[0], af[1], af[2], af[3]);
        m_uiGpuEvents |= GPU_EV_CLEAR | GPU_EV_BARRIER;
        m_bDrawnSinceBarrier = true;
        m_bRTDirty = m_bStateDirty = true;
        t.Touch(m_kMain.serial);
        return D3D_OK;
    }
    if (t.fmt->blockDim != 1 || t.fmt->blockBytes != 4)
    {
        VIBLIVION_DK_LOG_ONCE("deko3d: ColorFill on format %u is not supported", (unsigned)t.d3dFormat);
        return D3DERR_INVALIDCALL;
    }
    uint32_t uiLevel = s->Level();
    if (!t.cpu[s->m_uiSub])
    {
        t.cpu[s->m_uiSub] = (uint8_t*)calloc(1, t.SubSize(uiLevel));
        if (!t.cpu[s->m_uiSub])
            return D3DERR_OUTOFVIDEOMEMORY;
        m_aTexCpuBytes += (int64_t)t.SubSize(uiLevel);
    }
    uint32_t uiPitch = t.SubPitch(uiLevel);
    for (LONG y = r.top; y < r.bottom; y++)
        for (LONG x = r.left; x < r.right; x++)
            memcpy(t.cpu[s->m_uiSub] + (size_t)y * uiPitch + (size_t)x * 4, &color, 4);
    UploadPart k = {s->m_uiSub, t.cpu[s->m_uiSub], uiPitch};
    UploadSubs(t, &k, 1, true);
    return D3D_OK;
}

// ---- DDS loading --------------------------------------------------------------------------------------------------

HRESULT DDevice::GetImageInfoFromFileInMemory(const void* pSrcData, UINT SrcDataSize, ImageInfo* pInfo)
{
    DDSInfo k;
    if (!pInfo || !ParseDDS(pSrcData, SrcDataSize, k))
        return D3DERR_INVALIDCALL;
    pInfo->Width = k.width;
    pInfo->Height = k.height;
    pInfo->Depth = k.depth;
    pInfo->MipLevels = k.levels;
    pInfo->Format = k.format;
    pInfo->ResourceType = k.type;
    pInfo->ImageFileFormat = 4;  // D3DXIFF_DDS
    return D3D_OK;
}

HRESULT DDevice::CreateTextureFromDDS(const void* pData, UINT uiSize, D3DRESOURCETYPE eWant, BaseTexture** ppOut)
{
    *ppOut = 0;
    DDSInfo k;
    if (!ParseDDS(pData, uiSize, k) || k.type != eWant)
        return D3DERR_INVALIDCALL;
    if (GetFormatInfo(k.format).dk == DkImageFormat_None)
    {
        Log("deko3d: DDS format %u is not supported", (unsigned)k.format);
        return D3DERR_INVALIDCALL;
    }
    TexStorage* s = 0;
    BaseTexture* pTex = 0;
    if (eWant == D3DRTYPE_TEXTURE)
    {
        DTexture* p = new DTexture();
        s = &p->s;
        pTex = p;
    }
    else if (eWant == D3DRTYPE_CUBETEXTURE)
    {
        DCubeTexture* p = new DCubeTexture();
        s = &p->s;
        pTex = p;
    }
    else
    {
        DVolumeTexture* p = new DVolumeTexture();
        s = &p->s;
        pTex = p;
    }
    s->owner = pTex;

    const uint32_t uiFaces = eWant == D3DRTYPE_CUBETEXTURE ? 6u : 1u;
    const FormatInfo& kSrcFmt = GetFormatInfo(k.format);
    const size_t uiSrcMip0 = (size_t)FormatPitch(kSrcFmt, k.width) * FormatRows(kSrcFmt, k.height);
    // As D3DX: the game drops textures with one mip level.
    const bool bGenMips = (eWant == D3DRTYPE_TEXTURE || eWant == D3DRTYPE_CUBETEXTURE) && k.levels == 1 &&
                          std::max(k.width, k.height) > 1 && CanGenMipsFormat(k.format) &&
                          k.dataSize >= (size_t)uiFaces * uiSrcMip0;
    if (bGenMips)
    {
        HRESULT hr = CreateTexStorage(*s, eWant, k.width, k.height, k.depth, 0, uiFaces, 0, k.format, D3DPOOL_MANAGED);
        if (FAILED(hr))
        {
            pTex->Release();
            return hr;
        }
        size_t uiFaceTail = 0;
        for (uint32_t l = 1; l < s->levels; l++)
            uiFaceTail += s->SubSize(l);
        std::vector<uint8_t> kTail(uiFaceTail * uiFaces);
        size_t uiTailOff = 0;
        std::vector<UploadPart> kParts;
        kParts.reserve((size_t)uiFaces * s->levels);
        if (kSrcFmt.blockDim > 1)
        {
            std::vector<uint8_t> kCurBGRA, kNextBGRA;
            for (uint32_t f = 0; f < uiFaces; f++)
            {
                const uint8_t* pMip0 = k.data + (size_t)f * uiSrcMip0;
                kParts.push_back({f * s->levels, pMip0, s->SubPitch(0)});
                DecodeBCToBGRA8(k.format, pMip0, k.width, k.height, kCurBGRA);
                for (uint32_t l = 1; l < s->levels; l++)
                {
                    BoxFilter2x2(D3DFMT_A8R8G8B8, kCurBGRA.data(), s->LevelWidth(l - 1), s->LevelHeight(l - 1),
                                 kNextBGRA);
                    kCurBGRA.swap(kNextBGRA);
                    uint8_t* pOut = kTail.data() + uiTailOff;
                    uiTailOff += s->SubSize(l);
                    EncodeBGRA8ToBC(k.format, kCurBGRA.data(), s->LevelWidth(l), s->LevelHeight(l), pOut);
                    kParts.push_back({f * s->levels + l, pOut, s->SubPitch(l)});
                }
            }
        }
        else
        {
            std::vector<uint8_t> kFiltered;
            for (uint32_t f = 0; f < uiFaces; f++)
            {
                const uint8_t* pPrev = k.data + (size_t)f * uiSrcMip0;
                kParts.push_back({f * s->levels, pPrev, s->SubPitch(0)});
                for (uint32_t l = 1; l < s->levels; l++)
                {
                    BoxFilter2x2(k.format, pPrev, s->LevelWidth(l - 1), s->LevelHeight(l - 1), kFiltered);
                    uint8_t* pOut = kTail.data() + uiTailOff;
                    const size_t uiBytes = s->SubSize(l);
                    uiTailOff += uiBytes;
                    memcpy(pOut, kFiltered.data(), uiBytes);
                    pPrev = pOut;
                    kParts.push_back({f * s->levels + l, pOut, s->SubPitch(l)});
                }
            }
        }
        UploadSubs(*s, kParts.data(), (uint32_t)kParts.size(), false);
        *ppOut = pTex;
        return D3D_OK;
    }

    HRESULT hr =
        CreateTexStorage(*s, eWant, k.width, k.height, k.depth, k.levels, uiFaces, 0, k.format, D3DPOOL_MANAGED);
    if (FAILED(hr))
    {
        pTex->Release();
        return hr;
    }
    const uint8_t* p = k.data;
    const uint8_t* pEnd = k.data + k.dataSize;
    std::vector<UploadPart> kParts;
    kParts.reserve(s->faces * s->levels);
    for (uint32_t f = 0; f < s->faces; f++)
        for (uint32_t l = 0; l < s->levels; l++)
        {
            size_t uiSub = s->SubSize(l);
            if (p + uiSub > pEnd)
            {
                f = s->faces;
                break;
            }
            kParts.push_back({f * s->levels + l, p, s->SubPitch(l)});
            p += uiSub;
        }
    UploadSubs(*s, kParts.data(), (uint32_t)kParts.size(), false);
    *ppOut = pTex;
    return D3D_OK;
}

HRESULT DDevice::CreateTextureFromFileInMemory(const void* pSrcData, UINT SrcDataSize, Texture** pp)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    BaseTexture* p = 0;
    HRESULT hr = CreateTextureFromDDS(pSrcData, SrcDataSize, D3DRTYPE_TEXTURE, &p);
    *pp = static_cast<Texture*>(p);
    return hr;
}

HRESULT DDevice::CreateCubeTextureFromFileInMemory(const void* pSrcData, UINT SrcDataSize, CubeTexture** pp)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    BaseTexture* p = 0;
    HRESULT hr = CreateTextureFromDDS(pSrcData, SrcDataSize, D3DRTYPE_CUBETEXTURE, &p);
    *pp = static_cast<CubeTexture*>(p);
    return hr;
}

HRESULT DDevice::CreateVolumeTextureFromFileInMemory(const void* pSrcData, UINT SrcDataSize, VolumeTexture** pp)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    BaseTexture* p = 0;
    HRESULT hr = CreateTextureFromDDS(pSrcData, SrcDataSize, D3DRTYPE_VOLUMETEXTURE, &p);
    *pp = static_cast<VolumeTexture*>(p);
    return hr;
}

// ---- screenshots: minimal PNG writer (stored deflate blocks) ------------------------------------------------------

static uint32_t s_auiCrcTable[256];

static uint32_t Crc32(const uint8_t* p, size_t n, uint32_t c = 0xFFFFFFFFu)
{
    if (!s_auiCrcTable[1])
        for (uint32_t i = 0; i < 256; i++)
        {
            uint32_t v = i;
            for (int k = 0; k < 8; k++)
                v = (v & 1) ? 0xEDB88320u ^ (v >> 1) : v >> 1;
            s_auiCrcTable[i] = v;
        }
    for (size_t i = 0; i < n; i++)
        c = s_auiCrcTable[(c ^ p[i]) & 0xFF] ^ (c >> 8);
    return c;
}

static bool WritePNG(const char* pPath, uint32_t w, uint32_t h, const uint8_t* pRGB)
{
    std::vector<uint8_t> kRaw;
    kRaw.reserve((size_t)(w * 3 + 1) * h);
    for (uint32_t y = 0; y < h; y++)
    {
        kRaw.push_back(0);
        kRaw.insert(kRaw.end(), pRGB + (size_t)y * w * 3, pRGB + (size_t)(y + 1) * w * 3);
    }
    std::vector<uint8_t> z = {0x78, 0x01};
    uint32_t a = 1, b = 0;
    for (uint8_t v : kRaw)
    {
        a = (a + v) % 65521;
        b = (b + a) % 65521;
    }
    for (size_t o = 0; o < kRaw.size(); o += 65535)
    {
        size_t n = std::min<size_t>(65535, kRaw.size() - o);
        z.push_back(o + n == kRaw.size() ? 1 : 0);
        z.push_back((uint8_t)(n & 0xFF));
        z.push_back((uint8_t)(n >> 8));
        z.push_back((uint8_t)(~n & 0xFF));
        z.push_back((uint8_t)((~n >> 8) & 0xFF));
        z.insert(z.end(), kRaw.begin() + o, kRaw.begin() + o + n);
    }
    uint32_t uiAdler = (b << 16) | a;
    for (int i = 3; i >= 0; i--)
        z.push_back((uint8_t)(uiAdler >> (i * 8)));
    FILE* f = fopen(pPath, "wb");
    if (!f)
        return false;
    auto Chunk = [&](const char* pType, const uint8_t* pData, size_t n) {
        uint8_t len[4] = {(uint8_t)(n >> 24), (uint8_t)(n >> 16), (uint8_t)(n >> 8), (uint8_t)n};
        fwrite(len, 1, 4, f);
        fwrite(pType, 1, 4, f);
        if (n)
            fwrite(pData, 1, n, f);
        uint32_t c = Crc32((const uint8_t*)pType, 4);
        c = Crc32(pData, n, c) ^ 0xFFFFFFFFu;
        uint8_t crc[4] = {(uint8_t)(c >> 24), (uint8_t)(c >> 16), (uint8_t)(c >> 8), (uint8_t)c};
        fwrite(crc, 1, 4, f);
    };
    static const uint8_t kSig[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
    fwrite(kSig, 1, 8, f);
    uint8_t ihdr[13] = {(uint8_t)(w >> 24),
                        (uint8_t)(w >> 16),
                        (uint8_t)(w >> 8),
                        (uint8_t)w,
                        (uint8_t)(h >> 24),
                        (uint8_t)(h >> 16),
                        (uint8_t)(h >> 8),
                        (uint8_t)h,
                        8,
                        2,
                        0,
                        0,
                        0};
    Chunk("IHDR", ihdr, 13);
    Chunk("IDAT", z.data(), z.size());
    Chunk("IEND", 0, 0);
    fclose(f);
    return true;
}

static bool WriteBMP(const char* pPath, uint32_t w, uint32_t h, const uint8_t* pRGB)
{
    FILE* f = fopen(pPath, "wb");
    if (!f)
        return false;
    const uint32_t uiRow = (w * 3 + 3) & ~3u, uiData = uiRow * h;
    uint8_t ac[54] = {'B', 'M'};
    auto Put = [&ac](uint32_t o, uint32_t v, uint32_t n) {
        for (uint32_t i = 0; i < n; i++)
            ac[o + i] = (uint8_t)(v >> (i * 8));
    };
    Put(2, 54 + uiData, 4);
    Put(10, 54, 4);
    Put(14, 40, 4);
    Put(18, w, 4);
    Put(22, h, 4);
    Put(26, 1, 2);
    Put(28, 24, 2);
    Put(34, uiData, 4);
    fwrite(ac, 1, 54, f);
    std::vector<uint8_t> kRow(uiRow, 0);
    for (uint32_t y = h; y-- > 0;)
    {
        for (uint32_t x = 0; x < w; x++)
        {
            const uint8_t* p = pRGB + ((size_t)y * w + x) * 3;
            kRow[x * 3] = p[2], kRow[x * 3 + 1] = p[1], kRow[x * 3 + 2] = p[0];
        }
        fwrite(kRow.data(), 1, uiRow, f);
    }
    fclose(f);
    return true;
}

HRESULT DDevice::SaveSurfaceToFile(const char* pDestFile, Surface* pSrcSurface)
{
    DSurface* s = static_cast<DSurface*>(pSrcSurface);
    if (!s || !pDestFile)
        return D3DERR_INVALIDCALL;
    return SaveStorage(*s->m_pStorage, s->m_uiSub, s == m_pBackBuffer && !m_bGammaIdentity, pDestFile)
               ? D3D_OK
               : D3DERR_INVALIDCALL;
}

bool DDevice::SaveStorage(TexStorage& t, uint32_t uiSub, bool bGamma, const char* pDestFile)
{
    if (t.fmt->blockDim != 1)
        return false;
    const uint32_t uiLevel = uiSub % t.levels;
    uint32_t w = t.LevelWidth(uiLevel), h = t.LevelHeight(uiLevel);
    uint32_t uiPitch = t.SubPitch(uiLevel);
    uint32_t uiBpp = t.fmt->blockBytes;
    std::vector<uint8_t> kPixels((size_t)uiPitch * h);
    if (t.hasImage)
        ReadbackSub(t, uiSub, kPixels.data(), uiPitch);
    else if (t.cpu[uiSub])
        memcpy(kPixels.data(), t.cpu[uiSub], kPixels.size());
    auto Half = [](uint16_t hv) {
        uint32_t sg = (hv >> 15) & 1, e = (hv >> 10) & 31, m = hv & 1023;
        float f = e == 0 ? m / 16777216.0f : e == 31 ? 65504.0f : (1.0f + m / 1024.0f) * (float)(1 << e) / 32768.0f;
        return sg ? -f : f;
    };
    auto To8 = [](float f) { return (uint8_t)(f <= 0.0f ? 0 : f >= 1.0f ? 255 : (int)(f * 255.0f + 0.5f)); };
    std::vector<uint8_t> kRGB((size_t)w * h * 3);
    for (uint32_t y = 0; y < h; y++)
        for (uint32_t x = 0; x < w; x++)
        {
            const uint8_t* p = &kPixels[(size_t)y * uiPitch + (size_t)x * uiBpp];
            uint8_t* o = &kRGB[((size_t)y * w + x) * 3];
            switch (t.d3dFormat)
            {
                case D3DFMT_A8R8G8B8:
                case D3DFMT_X8R8G8B8:
                case D3DFMT_R8G8B8: o[0] = p[2], o[1] = p[1], o[2] = p[0]; break;
                case D3DFMT_A8B8G8R8:
                case D3DFMT_X8B8G8R8: o[0] = p[0], o[1] = p[1], o[2] = p[2]; break;
                case D3DFMT_R5G6B5:
                {
                    uint16_t v = (uint16_t)(p[0] | (p[1] << 8));
                    o[0] = (uint8_t)(((v >> 11) & 31) * 255 / 31);
                    o[1] = (uint8_t)(((v >> 5) & 63) * 255 / 63);
                    o[2] = (uint8_t)((v & 31) * 255 / 31);
                    break;
                }
                case D3DFMT_A16B16G16R16F:
                case D3DFMT_G16R16F:
                case D3DFMT_R16F:
                {
                    uint16_t q[4];
                    memcpy(q, p, std::min<uint32_t>(uiBpp, 8));
                    uint32_t n = uiBpp / 2;
                    o[0] = To8(Half(q[0]));
                    o[1] = To8(Half(q[n > 1 ? 1 : 0]));
                    o[2] = To8(Half(q[n > 2 ? 2 : 0]));
                    break;
                }
                case D3DFMT_R32F:
                case D3DFMT_D32F_LOCKABLE:
                {
                    float f;
                    memcpy(&f, p, 4);
                    o[0] = o[1] = o[2] = To8(f);
                    break;
                }
                case D3DFMT_D16:
                case D3DFMT_D16_LOCKABLE: o[0] = o[1] = o[2] = p[1]; break;
                default:
                    if (t.fmt->depth && uiBpp == 4)
                    {
                        uint32_t v;
                        memcpy(&v, p, 4);
                        o[0] = o[1] = o[2] = (uint8_t)((v & 0xFFFFFF) >> 16);
                    }
                    else
                        o[0] = o[1] = o[2] = p[0];
            }
            if (bGamma)
            {
                o[0] = (uint8_t)((m_kGammaRamp.red[o[0]] * 255u + 32767u) / 65535u);
                o[1] = (uint8_t)((m_kGammaRamp.green[o[1]] * 255u + 32767u) / 65535u);
                o[2] = (uint8_t)((m_kGammaRamp.blue[o[2]] * 255u + 32767u) / 65535u);
            }
        }
    size_t n = strlen(pDestFile);
    if (n > 4 && !strcmp(pDestFile + n - 4, ".bmp"))
        return WriteBMP(pDestFile, w, h, kRGB.data());
    return WritePNG(pDestFile, w, h, kRGB.data());
}

// ---- vertex and index buffers -------------------------------------------------------------------------------------

bool DBuffer::Init(DDevice* pDevice, UINT uiLength, DWORD dwUsage, D3DPOOL ePool)
{
    m_pDevice = pDevice;
    pDevice->AddRef();
    m_uiLength = uiLength ? uiLength : 1;
    m_dwUsage = dwUsage;
    m_ePool = ePool;
    MemHeap& h = (dwUsage & D3DUSAGE_DYNAMIC) ? pDevice->m_kDynHeap : pDevice->m_kBufferHeap;
    return pDevice->m_hDevice && h.Alloc((uint32_t)AlignUp(m_uiLength, 256), 256, m_kMem);
}

bool DBuffer::Busy() const { return !m_pDevice->m_kTimeline.IsDone(m_aLastUse.load(std::memory_order_relaxed)); }

static const UINT kShadowGuard = 64;
static const int64_t kMirrorCapBytes = 48ll << 20;
static const UINT kMirrorRenameMax = 64u << 10;

HRESULT DBuffer::LockImpl(UINT uiOffset, UINT uiSize, void** ppData, DWORD dwFlags)
{
    if (!ppData || !m_kMem.cpu)
        return D3DERR_INVALIDCALL;
    if (uiOffset > m_uiLength)
        return D3DERR_INVALIDCALL;
    if (!uiSize || uiSize > m_uiLength - uiOffset)
        uiSize = m_uiLength - uiOffset;
    DDevice* d = m_pDevice;
    // Draws read m_kMem under the device mutex: renames must not interleave.
    std::lock_guard<std::recursive_mutex> kLock(d->m_kMutex);
    m_uiLockOffset = uiOffset;
    m_uiLockSize = uiSize;
    m_dwLockFlags = dwFlags;
    m_bLockMirror = false;
    const bool bStatic = !(m_dwUsage & D3DUSAGE_DYNAMIC);
    const bool bForceCopy = bStatic && (d->m_uiDiagNoCache & 8) && !(dwFlags & D3DLOCK_READONLY);
    if (bStatic && !(d->m_uiDiagNoCache & 4) && !m_pMirror && ++m_uiLocks >= 2 &&
        d->m_aMirrorBytes.load(std::memory_order_relaxed) + m_uiLength <= kMirrorCapBytes)
    {
        m_pMirror = (uint8_t*)malloc(m_uiLength);
        if (m_pMirror)
        {
            memcpy(m_pMirror, m_kMem.cpu, m_uiLength);  // the one read of the uncached memory
            d->m_aMirrorBytes += m_uiLength;
        }
    }
    if (m_pMirror)
    {
        m_bLockMirror = true;
        *ppData = m_pMirror + uiOffset;
        return D3D_OK;
    }
    // Static memory is L2-cached: the GPU may miss an in-place NOOVERWRITE write.
    bool bInPlace = (dwFlags & D3DLOCK_READONLY) || ((dwFlags & D3DLOCK_NOOVERWRITE) && (m_dwUsage & D3DUSAGE_DYNAMIC));
    if (!bInPlace && (Busy() || bForceCopy))
    {
        MemHeap& h = (m_dwUsage & D3DUSAGE_DYNAMIC) ? d->m_kDynHeap : d->m_kBufferHeap;
        if ((dwFlags & D3DLOCK_DISCARD) && !bForceCopy)
        {
            m_kRetired.push_back({m_kMem, m_aLastUse.load()});
            m_kMem = MemAlloc();
            for (size_t i = 0; i < m_kRetired.size(); i++)
                if (d->m_kTimeline.IsDone(m_kRetired[i].serial))
                {
                    m_kMem = m_kRetired[i].mem;
                    m_kRetired.erase(m_kRetired.begin() + i);
                    break;
                }
            if (!m_kMem.cpu && !h.Alloc((uint32_t)AlignUp(m_uiLength, 256), 256, m_kMem))
            {
                m_kMem = m_kRetired.back().mem;
                m_kRetired.pop_back();
                return D3DERR_OUTOFVIDEOMEMORY;
            }
            if (m_kRetired.size() > 8)
            {
                d->DeferFree(m_kRetired.front().serial, &h, m_kRetired.front().mem, 0);
                m_kRetired.erase(m_kRetired.begin());
            }
            m_aLastUse = 0;
        }
        else
        {
            // The GPU may still read it: Unlock copies this shadow in.
            m_pShadow = (uint8_t*)malloc(uiSize + kShadowGuard);
            if (!m_pShadow)
                return D3DERR_OUTOFVIDEOMEMORY;
            memcpy(m_pShadow, m_kMem.cpu + uiOffset, uiSize);
            memset(m_pShadow + uiSize, 0xCD, kShadowGuard);
            *ppData = m_pShadow;
            return D3D_OK;
        }
    }
    *ppData = m_kMem.cpu + uiOffset;
    return D3D_OK;
}

void DBuffer::UnlockImpl()
{
    if (!m_pDevice)
        return;
    DDevice* d = m_pDevice;
    std::lock_guard<std::recursive_mutex> kLock(d->m_kMutex);
    if (m_bLockMirror)
    {
        m_bLockMirror = false;
        if ((m_dwLockFlags & D3DLOCK_READONLY) || !m_uiLockSize)
            return;
        const uint8_t* p = m_pMirror + m_uiLockOffset;
        const bool bForceCopy = d->m_uiDiagNoCache & 8;
        if (!Busy() && !bForceCopy)
        {
            memcpy(m_kMem.cpu + m_uiLockOffset, p, m_uiLockSize);
            return;
        }
        MemAlloc kNew;
        if (!bForceCopy && m_uiLength <= kMirrorRenameMax &&
            d->m_kBufferHeap.Alloc((uint32_t)AlignUp(m_uiLength, 256), 256, kNew))
        {
            memcpy(kNew.cpu, m_pMirror, m_uiLength);
            d->DeferFree(m_aLastUse.load(), &d->m_kBufferHeap, m_kMem, 0);
            m_kMem = kNew;
            m_aLastUse = 0;
            return;
        }
        d->UploadBufferRange(*this, m_uiLockOffset, p, m_uiLockSize);
        return;
    }
    if (!m_pShadow)
        return;
    for (UINT i = 0; i < kShadowGuard; i++)
        if (m_pShadow[m_uiLockSize + i] != 0xCD)
        {
            static std::atomic<int> s_aWarned{0};
            if (s_aWarned.fetch_add(1) < 5)
                Log("deko3d: buffer of %u bytes written past its lock (%u+%u)", m_uiLength, m_uiLockOffset,
                    m_uiLockSize);
            break;
        }
    if (!(m_dwLockFlags & D3DLOCK_READONLY) && m_uiLockSize)
        m_pDevice->UploadBufferRange(*this, m_uiLockOffset, m_pShadow, m_uiLockSize);
    free(m_pShadow);
    m_pShadow = nullptr;
}

void DBuffer::DestroyImpl()
{
    if (!m_pDevice)
        return;
    DDevice* d = m_pDevice;
    MemHeap& h = (m_dwUsage & D3DUSAGE_DYNAMIC) ? d->m_kDynHeap : d->m_kBufferHeap;
    for (const Retired& r : m_kRetired)
        d->DeferFree(r.serial, &h, r.mem, 0);
    m_kRetired.clear();
    if (m_kMem.block)
        d->DeferFree(m_aLastUse.load(), &h, m_kMem, 0);
    m_kMem = MemAlloc();
    free(m_pShadow);
    m_pShadow = nullptr;
    if (m_pMirror)
    {
        d->m_aMirrorBytes -= m_uiLength;
        free(m_pMirror);
        m_pMirror = nullptr;
    }
    m_pDevice = 0;
    d->Release();
}

void DDevice::UploadBufferRange(DBuffer& b, uint32_t uiOffset, const void* pData, uint32_t uiSize)
{
    if (IsRenderThread())
    {
        std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
        CheckListLength();
        Slice k;
        if (!MainAlloc(uiSize, 256, k))
            return;
        memcpy(k.cpu, pData, uiSize);
        EnterTransfer();
        DiagBarrier(Main());
        dkCmdBufCopyBuffer(Main(), k.gpu, b.Gpu() + uiOffset, uiSize);
        if (!(b.m_dwUsage & D3DUSAGE_DYNAMIC))
            m_bBufferCopied = true;
        b.m_aLastUse = m_kMain.serial;
        return;
    }
    std::lock_guard<std::mutex> kLock(m_kUploadMutex);
    DkCmdBuf c = BeginUpload();
    Slice k;
    if (!m_kUploadPool.Alloc(uiSize, 256, m_uiUploadSerial, k))
    {
        SubmitUploadLocked();
        c = BeginUpload();
        if (!m_kUploadPool.Alloc(uiSize, 256, m_uiUploadSerial, k, true))
            return;
    }
    memcpy(k.cpu, pData, uiSize);
    DiagBarrier(c);
    dkCmdBufCopyBuffer(c, k.gpu, b.Gpu() + uiOffset, uiSize);
    if (!(b.m_dwUsage & D3DUSAGE_DYNAMIC))
        m_bUploadBufferCopied = true;
    uint64_t uiOld = b.m_aLastUse.load();
    if (uiOld < m_kUpload.serial)
        b.m_aLastUse = m_kUpload.serial;
}

#define VIBLIVION_DK_BUFFER_COMMON(Cls)                                                \
    HRESULT Cls::GetDevice(Device** pp)                                                \
    {                                                                                  \
        if (!pp)                                                                       \
            return D3DERR_INVALIDCALL;                                                 \
        b.m_pDevice->AddRef();                                                         \
        *pp = b.m_pDevice;                                                             \
        return D3D_OK;                                                                 \
    }                                                                                  \
    HRESULT Cls::Lock(UINT OffsetToLock, UINT SizeToLock, void** ppbData, DWORD Flags) \
    {                                                                                  \
        return b.LockImpl(OffsetToLock, SizeToLock, ppbData, Flags);                   \
    }                                                                                  \
    HRESULT Cls::Unlock()                                                              \
    {                                                                                  \
        b.UnlockImpl();                                                                \
        return D3D_OK;                                                                 \
    }
VIBLIVION_DK_BUFFER_COMMON(DVertexBuffer)
VIBLIVION_DK_BUFFER_COMMON(DIndexBuffer)
#undef VIBLIVION_DK_BUFFER_COMMON

HRESULT DVertexBuffer::GetDesc(D3DVERTEXBUFFER_DESC* p)
{
    if (!p)
        return D3DERR_INVALIDCALL;
    p->Format = D3DFMT_VERTEXDATA;
    p->Type = D3DRTYPE_VERTEXBUFFER;
    p->Usage = b.m_dwUsage;
    p->Pool = b.m_ePool;
    p->Size = b.m_uiLength;
    p->FVF = m_dwFVF;
    return D3D_OK;
}

HRESULT DIndexBuffer::GetDesc(D3DINDEXBUFFER_DESC* p)
{
    if (!p)
        return D3DERR_INVALIDCALL;
    p->Format = m_eFormat;
    p->Type = D3DRTYPE_INDEXBUFFER;
    p->Usage = b.m_dwUsage;
    p->Pool = b.m_ePool;
    p->Size = b.m_uiLength;
    return D3D_OK;
}

HRESULT DDevice::CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool, VertexBuffer** pp, HANDLE*)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    *pp = 0;
    DVertexBuffer* p = new DVertexBuffer();
    p->m_dwFVF = FVF;
    if (!p->b.Init(this, Length, Usage, Pool))
    {
        p->Release();
        return D3DERR_OUTOFVIDEOMEMORY;
    }
    *pp = p;
    return D3D_OK;
}

HRESULT DDevice::CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IndexBuffer** pp, HANDLE*)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    *pp = 0;
    DIndexBuffer* p = new DIndexBuffer();
    p->m_eFormat = Format == D3DFMT_INDEX32 ? D3DFMT_INDEX32 : D3DFMT_INDEX16;
    if (!p->b.Init(this, Length, Usage, Pool))
    {
        p->Release();
        return D3DERR_OUTOFVIDEOMEMORY;
    }
    *pp = p;
    return D3D_OK;
}

// ---- vertex declarations ------------------------------------------------------------------------------------------

HRESULT DVertexDecl::GetDeclaration(D3DVERTEXELEMENT9* pElement, UINT* pNumElements)
{
    if (!pNumElements)
        return D3DERR_INVALIDCALL;
    if (pElement)
        memcpy(pElement, m_kElements.data(), m_kElements.size() * sizeof(D3DVERTEXELEMENT9));
    *pNumElements = (UINT)m_kElements.size();
    return D3D_OK;
}

HRESULT DDevice::CreateVertexDeclaration(const D3DVERTEXELEMENT9* pElements, VertexDeclaration** pp)
{
    if (!pElements || !pp)
        return D3DERR_INVALIDCALL;
    DVertexDecl* p = new DVertexDecl();
    for (const D3DVERTEXELEMENT9* e = pElements;; e++)
    {
        p->m_kElements.push_back(*e);
        if (e->Stream == 0xFF)
            break;
        if (p->m_kElements.size() > 64)
        {
            p->Release();
            return D3DERR_INVALIDCALL;
        }
    }
    p->m_uiHash = HashBytes(p->m_kElements.data(), p->m_kElements.size() * sizeof(D3DVERTEXELEMENT9));
    *pp = p;
    return D3D_OK;
}

HRESULT DDevice::SetFVF(DWORD FVF)
{
    std::lock_guard<std::recursive_mutex> kLock(m_kMutex);
    if (!FVF)
    {
        m_dwFVF = 0;
        return D3D_OK;
    }
    auto it = m_kFVFDecls.find(FVF);
    DVertexDecl* pDecl = 0;
    if (it != m_kFVFDecls.end())
        pDecl = it->second;
    else
    {
        std::vector<D3DVERTEXELEMENT9> e;
        WORD o = 0;
        auto Add = [&](BYTE type, BYTE usage, BYTE index, WORD size) {
            D3DVERTEXELEMENT9 k = {0, o, type, D3DDECLMETHOD_DEFAULT, usage, index};
            e.push_back(k);
            o += size;
        };
        DWORD pos = FVF & D3DFVF_POSITION_MASK;
        if (pos == D3DFVF_XYZRHW)
            Add(D3DDECLTYPE_FLOAT4, D3DDECLUSAGE_POSITIONT, 0, 16);
        else if (pos == D3DFVF_XYZW)
            Add(D3DDECLTYPE_FLOAT4, D3DDECLUSAGE_POSITION, 0, 16);
        else if (pos)
        {
            Add(D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_POSITION, 0, 12);
            int iBeta = pos == D3DFVF_XYZB1   ? 1
                        : pos == D3DFVF_XYZB2 ? 2
                        : pos == D3DFVF_XYZB3 ? 3
                        : pos == D3DFVF_XYZB4 ? 4
                        : pos == D3DFVF_XYZB5 ? 5
                                              : 0;
            bool bIndices = (FVF & (D3DFVF_LASTBETA_UBYTE4 | D3DFVF_LASTBETA_D3DCOLOR)) != 0;
            int iWeights = bIndices ? iBeta - 1 : iBeta;
            if (iWeights > 0)
                Add((BYTE)(D3DDECLTYPE_FLOAT1 + iWeights - 1), D3DDECLUSAGE_BLENDWEIGHT, 0, (WORD)(4 * iWeights));
            if (bIndices)
                Add((FVF & D3DFVF_LASTBETA_D3DCOLOR) ? D3DDECLTYPE_D3DCOLOR : D3DDECLTYPE_UBYTE4,
                    D3DDECLUSAGE_BLENDINDICES, 0, 4);
        }
        if (FVF & D3DFVF_NORMAL)
            Add(D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_NORMAL, 0, 12);
        if (FVF & D3DFVF_PSIZE)
            Add(D3DDECLTYPE_FLOAT1, D3DDECLUSAGE_PSIZE, 0, 4);
        if (FVF & D3DFVF_DIFFUSE)
            Add(D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 0, 4);
        if (FVF & D3DFVF_SPECULAR)
            Add(D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 1, 4);
        DWORD uiTex = (FVF & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
        for (DWORD t = 0; t < uiTex && t < 8; t++)
        {
            DWORD fmt = (FVF >> (16 + t * 2)) & 3;
            int n = fmt == D3DFVF_TEXTUREFORMAT1   ? 1
                    : fmt == D3DFVF_TEXTUREFORMAT3 ? 3
                    : fmt == D3DFVF_TEXTUREFORMAT4 ? 4
                                                   : 2;
            Add((BYTE)(D3DDECLTYPE_FLOAT1 + n - 1), D3DDECLUSAGE_TEXCOORD, (BYTE)t, (WORD)(4 * n));
        }
        D3DVERTEXELEMENT9 kEnd = D3DDECL_END();
        e.push_back(kEnd);
        VertexDeclaration* p = 0;
        CreateVertexDeclaration(e.data(), &p);
        pDecl = static_cast<DVertexDecl*>(p);
        if (m_kFVFDecls.size() >= 256)
        {
            // The bound declaration keeps its own reference.
            for (auto& kv : m_kFVFDecls)
                kv.second->Release();
            m_kFVFDecls.clear();
        }
        m_kFVFDecls[FVF] = pDecl;
    }
    SetVertexDeclaration(pDecl);
    m_dwFVF = FVF;
    return D3D_OK;
}

}  // namespace dk
}  // namespace rhi

#endif
