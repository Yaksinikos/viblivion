// Vulkan RHI backend: textures, surfaces, buffers, vertex declarations, shaders, queries, copies and readbacks.
#include "RHI/Vulkan/VkDevice.h"

#include <stdio.h>
#include <algorithm>

namespace rhi
{
namespace vk
{

// ---- images -------------------------------------------------------------------------------------------------------

bool VulkanDevice::CreateImage(TexStorage& s, VkImageUsageFlags eExtraUsage, std::string& error)
{
    const FormatInfo& f = *s.fmt;
    VkFormat eFormat = m_pInstance->ResolveFormat(s.d3dFormat, s.usage & (D3DUSAGE_RENDERTARGET | D3DUSAGE_DEPTHSTENCIL),
                                                  s.type == D3DRTYPE_SURFACE && !(s.usage & D3DUSAGE_RENDERTARGET) &&
                                                          !(s.usage & D3DUSAGE_DEPTHSTENCIL)
                                                      ? D3DRTYPE_TEXTURE
                                                      : s.type);
    if (eFormat == VK_FORMAT_UNDEFINED && f.depth)
        eFormat = m_eDepthFallback;
    if (eFormat == VK_FORMAT_UNDEFINED)
    {
        error = "unsupported format";
        return false;
    }
    GpuImage& img = s.img;
    img.format = eFormat;
    img.aspect = f.depth ? (VK_IMAGE_ASPECT_DEPTH_BIT | (f.stencil ? VK_IMAGE_ASPECT_STENCIL_BIT : 0))
                         : VK_IMAGE_ASPECT_COLOR_BIT;
    if (eFormat == VK_FORMAT_D16_UNORM || eFormat == VK_FORMAT_D32_SFLOAT)
        img.aspect = VK_IMAGE_ASPECT_DEPTH_BIT;
    img.width = s.width;
    img.height = s.height;
    img.depth = s.depth;
    img.levels = s.levels;
    img.layers = s.faces;
    img.type = s.type == D3DRTYPE_VOLUMETEXTURE ? VK_IMAGE_TYPE_3D : VK_IMAGE_TYPE_2D;
    img.viewType = s.type == D3DRTYPE_VOLUMETEXTURE ? VK_IMAGE_VIEW_TYPE_3D
                   : s.type == D3DRTYPE_CUBETEXTURE ? VK_IMAGE_VIEW_TYPE_CUBE
                                                    : VK_IMAGE_VIEW_TYPE_2D;
    img.usage = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | eExtraUsage;
    VkFormatProperties kProps;
    vkGetPhysicalDeviceFormatProperties(m_hPhysical, eFormat, &kProps);
    img.samples = s.samples;
    if ((kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT) && s.samples == 1)
        img.usage |= VK_IMAGE_USAGE_SAMPLED_BIT;  // multisampled surfaces are never textures in D3D9
    if (s.usage & D3DUSAGE_RENDERTARGET)
        img.usage |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    if (s.usage & D3DUSAGE_DEPTHSTENCIL)
    {
        // No TRANSFER_DST on NVK, which keeps ZCull only for depth written as an attachment (StretchDepth).
        img.usage |= VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
        if (!m_bDepthTransferDst || !(kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_TRANSFER_DST_BIT))
            img.usage &= ~VK_IMAGE_USAGE_TRANSFER_DST_BIT;
        if (!(kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_TRANSFER_SRC_BIT))
            img.usage &= ~VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    }
    VkImageCreateInfo kInfo = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    kInfo.flags = s.type == D3DRTYPE_CUBETEXTURE ? VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT : 0;
    kInfo.imageType = img.type;
    kInfo.format = eFormat;
    kInfo.extent = {s.width, s.height, s.depth};
    kInfo.mipLevels = s.levels;
    kInfo.arrayLayers = s.faces;
    kInfo.samples = (VkSampleCountFlagBits)s.samples;
    kInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    kInfo.usage = img.usage;
    kInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VmaAllocationCreateInfo kAlloc = {};
    kAlloc.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
    // Render targets: VMA gives them their own memory when the driver prefers it (dedicated allocation), and they are
    // the last to be demoted under memory pressure.
    kAlloc.priority = (s.usage & (D3DUSAGE_RENDERTARGET | D3DUSAGE_DEPTHSTENCIL)) ? 1.0f : 0.5f;
    VmaAllocationInfo kAllocInfo = {};
    VkResult r = vmaCreateImage(m_hAllocator, &kInfo, &kAlloc, &img.image, &img.alloc, &kAllocInfo);
    if (r == VK_SUCCESS && m_bPageable && kAlloc.priority != 0.5f)
        vkSetDeviceMemoryPriorityEXT(m_hDevice, kAllocInfo.deviceMemory, kAlloc.priority);
    if (r != VK_SUCCESS)
    {
        error = std::string("vmaCreateImage: ") + VkResultName(r);
        return false;
    }
    img.layout = VK_IMAGE_LAYOUT_UNDEFINED;
    if (s.usage & (D3DUSAGE_RENDERTARGET | D3DUSAGE_DEPTHSTENCIL))
    {
        char acName[64];
        sprintf(acName, "%s %ux%u fmt %u", (s.usage & D3DUSAGE_DEPTHSTENCIL) ? "DS" : "RT", s.width, s.height,
                (unsigned)s.d3dFormat);
        NameObject(VK_OBJECT_TYPE_IMAGE, (uint64_t)img.image, acName);
    }
    if (img.usage & VK_IMAGE_USAGE_SAMPLED_BIT)
        img.sampledView = CreateView(img, img.viewType, 0, s.levels, 0, s.faces, true, &f);
    s.hasImage = true;
    return true;
}

VkImageView VulkanDevice::CreateView(GpuImage& kImg, VkImageViewType eType, uint32_t uiBaseLevel, uint32_t uiLevels,
                                     uint32_t uiBaseLayer, uint32_t uiLayers, bool bSwizzle, const FormatInfo* pFmt)
{
    VkImageViewCreateInfo kInfo = {VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    kInfo.image = kImg.image;
    kInfo.viewType = eType;
    kInfo.format = kImg.format;
    if (bSwizzle && pFmt)
    {
        const VkComponentMapping& c = pFmt->swizzle;
        bool bIdentity = (c.r == VK_COMPONENT_SWIZZLE_IDENTITY || c.r == VK_COMPONENT_SWIZZLE_R) &&
                         (c.g == VK_COMPONENT_SWIZZLE_IDENTITY || c.g == VK_COMPONENT_SWIZZLE_G) &&
                         (c.b == VK_COMPONENT_SWIZZLE_IDENTITY || c.b == VK_COMPONENT_SWIZZLE_B) &&
                         (c.a == VK_COMPONENT_SWIZZLE_IDENTITY || c.a == VK_COMPONENT_SWIZZLE_A);
        if (m_kPortability.formatSwizzle || bIdentity)
            kInfo.components = c;
        else
        {
            // No view swizzle (portability subset): luminance and X8 formats sample with their raw channels.
            static int s_iWarned;
            if (!s_iWarned++)
                Log("Vulkan: image view swizzles unsupported; L8/A8L8/X8 textures use raw channels");
        }
    }
    VkImageAspectFlags eAspect = kImg.aspect;
    if (bSwizzle && (eAspect & VK_IMAGE_ASPECT_DEPTH_BIT))
        eAspect = VK_IMAGE_ASPECT_DEPTH_BIT;  // sampled depth reads the depth aspect only
    kInfo.subresourceRange = {eAspect, uiBaseLevel, uiLevels, uiBaseLayer, uiLayers};
    VkImageView hView = VK_NULL_HANDLE;
    VK_CHECK(vkCreateImageView(m_hDevice, &kInfo, 0, &hView));
    return hView;
}

uint32_t VulkanDevice::SampleCount(D3DMULTISAMPLE_TYPE eType, bool bDepth) const
{
    uint32_t uiWant = eType == D3DMULTISAMPLE_NONMASKABLE ? 4 : (uint32_t)eType;
    VkSampleCountFlags eHave = bDepth ? m_kProps.limits.framebufferDepthSampleCounts
                                      : m_kProps.limits.framebufferColorSampleCounts;
    for (uint32_t n = std::min<uint32_t>(uiWant, 16); n >= 2; n >>= 1)
        if ((eHave & n) && !(n & (n - 1)))
            return n;
    return 1;
}

GpuImage* VulkanDevice::ResolveForRead(VkCommandBuffer hCmd, GpuImage& kImg)
{
    GpuImage& r = m_kResolve;
    if (!r.image || r.format != kImg.format || r.width != kImg.width || r.height != kImg.height)
    {
        DestroyImage(r);
        VkImageCreateInfo kInfo = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
        kInfo.imageType = VK_IMAGE_TYPE_2D;
        kInfo.format = kImg.format;
        kInfo.extent = {kImg.width, kImg.height, 1};
        kInfo.mipLevels = kInfo.arrayLayers = 1;
        kInfo.samples = VK_SAMPLE_COUNT_1_BIT;
        kInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        VkFormatProperties kProps = {};
        vkGetPhysicalDeviceFormatProperties(m_hPhysical, kImg.format, &kProps);
        bool bSampled = (kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT) != 0;
        kInfo.usage = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                      (bSampled ? VK_IMAGE_USAGE_SAMPLED_BIT : 0);
        VmaAllocationCreateInfo kAlloc = {};
        kAlloc.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
        if (vmaCreateImage(m_hAllocator, &kInfo, &kAlloc, &r.image, &r.alloc, 0) != VK_SUCCESS)
        {
            r = GpuImage();
            return &kImg;
        }
        r.format = kImg.format;
        r.aspect = VK_IMAGE_ASPECT_COLOR_BIT;
        r.width = kImg.width;
        r.height = kImg.height;
        r.usage = kInfo.usage;
        r.viewType = VK_IMAGE_VIEW_TYPE_2D;
        r.layout = VK_IMAGE_LAYOUT_UNDEFINED;
        if (bSampled)
            r.sampledView = CreateView(r, VK_IMAGE_VIEW_TYPE_2D, 0, 1, 0, 1, true, 0);
    }
    Transition(hCmd, kImg, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    Transition(hCmd, r, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    VkImageResolve kRes = {};
    kRes.srcSubresource = kRes.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    kRes.extent = {kImg.width, kImg.height, 1};
    vkCmdResolveImage(hCmd, kImg.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, r.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                      1, &kRes);
    Transition(hCmd, r, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    r.lastUse = r.lastMainUse = m_uiSerial;
    return &r;
}

void VulkanDevice::DestroyImage(GpuImage& kImg)
{
    if (!kImg.image)
        return;
    VkImage hImage = kImg.image;
    VmaAllocation hAlloc = kImg.alloc;
    VkImageView hView = kImg.sampledView;
    VkDevice hDevice = m_hDevice;
    VmaAllocator hAllocator = m_hAllocator;
    auto fn = [=]() {
        if (hView)
            vkDestroyImageView(hDevice, hView, 0);
        vmaDestroyImage(hAllocator, hImage, hAlloc);
    };
    // No command can still be recorded against it (commands hold a reference to the owner): when the GPU has also
    // finished its last use, free it now, so a cell change reuses the memory instead of growing beside it.
    if (kImg.lastUse <= m_aCompletedSerial.load())
        fn();
    else
        DeferAnyThread(fn);
    kImg = GpuImage();
}

HRESULT VulkanDevice::CreateTexStorage(TexStorage& s, D3DRESOURCETYPE eType, UINT uiW, UINT uiH, UINT uiD,
                                       UINT uiLevels, UINT uiFaces, DWORD dwUsage, D3DFORMAT eFormat, D3DPOOL ePool)
{
    const FormatInfo& f = GetFormatInfo(eFormat);
    if (f.vk == VK_FORMAT_UNDEFINED)
    {
        if ((unsigned)eFormat < 256 && !m_bLoggedFormat[eFormat])
        {
            m_bLoggedFormat[eFormat] = true;
            Log("Vulkan: unsupported texture format %u", (unsigned)eFormat);
        }
        else if ((unsigned)eFormat >= 256)
            Log("Vulkan: unsupported texture format %c%c%c%c", (char)(eFormat & 0xFF), (char)((eFormat >> 8) & 0xFF),
                (char)((eFormat >> 16) & 0xFF), (char)((eFormat >> 24) & 0xFF));
        return D3DERR_INVALIDCALL;
    }
    s.device = this;
    {
        std::lock_guard<std::mutex> kLock(m_kLiveMutex);
        m_kLiveTex.push_back(&s);
    }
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
    if (dwUsage & D3DUSAGE_AUTOGENMIPMAP)
        uiLevels = uiLevels ? uiLevels : 0;
    s.levels = (uiLevels == 0 || uiLevels > uiMax) ? uiMax : uiLevels;
    s.faces = uiFaces;
    s.cpu.assign(s.SubCount(), nullptr);
    s.lockFlags.assign(s.SubCount(), ~0u);
    s.attachmentViews.assign(s.SubCount(), VK_NULL_HANDLE);
    s.surfaces.assign(s.SubCount(), nullptr);
    if (ePool == D3DPOOL_SYSTEMMEM || ePool == D3DPOOL_SCRATCH)
        return D3D_OK;
    std::string kError;
    if (!CreateImage(s, 0, kError))
    {
        Log("Vulkan: texture %ux%u fmt %u usage 0x%X: %s", s.width, s.height, (unsigned)eFormat, dwUsage, kError.c_str());
        return D3DERR_OUTOFVIDEOMEMORY;
    }
    return D3D_OK;
}

bool VulkanDevice::StagingBlockFree(const StagingBlock& b, uint64_t uiGfxDone, uint64_t uiXferDone) const
{
    return !b.pending && b.gfxTag <= uiGfxDone && b.xferTag <= uiXferDone;
}

bool VulkanDevice::StagingAlloc(VkDeviceSize uiSize, StagingSlice& kOut)
{
    uiSize = AlignUp64(uiSize, 256);
    bool bRender = !m_bCS || ThreadKey() == m_uRenderKey || OnWorker();
    int64_t tWait = 0;
    for (int iTry = 0; uiSize <= m_uiStagingBlock; iTry++)
    {
        bool bCanWait = false;
        uint64_t uiGfx = 0, uiXfer = 0;
        {
            std::lock_guard<std::mutex> kLock(m_kStagingMutex);
            uint32_t n = (uint32_t)m_kStaging.size();
            uint32_t uiPick = ~0u;
            if (n && m_kStaging[m_uiStagingCur].head + uiSize <= m_uiStagingBlock)
                uiPick = m_uiStagingCur;
            else
            {
                // Only here does the GPU's progress matter: on NVK for Horizon a timeline read is a service call.
                uint64_t uiGfxDone = GfxCompleted(), uiXferDone = XferCompleted();
                // The current block is full: the next free one in order, else a new one under the cap.
                for (uint32_t i = 1; i <= n && uiPick == ~0u; i++)
                {
                    uint32_t j = (m_uiStagingCur + i) % n;
                    const StagingBlock& b = m_kStaging[j];
                    if (StagingBlockFree(b, uiGfxDone, uiXferDone))
                        uiPick = j;
                    else if (!bCanWait && !b.pending)
                    {
                        // Pending copies may be in the render thread's open chunk while it waits for this loader.
                        // Only a fully recorded block can be reclaimed by submitting work and waiting for the GPU.
                        uiGfx = b.gfxTag;
                        uiXfer = b.xferTag;
                        bCanWait = true;
                    }
                }
                if (uiPick == ~0u && n < m_uiStagingMax)
                {
                    StagingBlock kNew;
                    if (CreateBuffer(m_uiStagingBlock, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, true, kNew.buf))
                    {
                        m_kStaging.push_back(kNew);
                        uiPick = n;
                    }
                }
                if (uiPick != ~0u)
                {
                    StagingBlock& b = m_kStaging[uiPick];
                    b.head = 0;
                    b.gfxTag = b.xferTag = 0;
                    m_uiStagingCur = uiPick;
                }
            }
            if (uiPick != ~0u)
            {
                StagingBlock& b = m_kStaging[uiPick];
                kOut.buffer = b.buf.buffer;
                kOut.offset = b.head;
                kOut.mapped = b.buf.mapped + b.head;
                kOut.alloc = b.buf.alloc;
                kOut.dedicated = GpuBuffer();
                kOut.record = uiPick;
                b.head += uiSize;
                b.pending++;
                b.lastFrame = m_aExecutedApiFrame.load();
                if (tWait)
                    m_aStagingWaitTicks += Ticks() - tWait;
                return true;
            }
        }
        // Use a dedicated buffer if making room would require the render thread to publish more commands.
        if (bRender || !bCanWait || iTry > 2000)
            break;
        if (!tWait)
        {
            tWait = Ticks();
            m_aStagingFlushes++;
        }
        if (uiXfer > m_aXferSubmitted.load() && !m_aXferFlushAsked.exchange(true))
            Emit([this]() {
                m_aXferFlushAsked = false;
                XferFlush();
            });
        if (uiGfx > m_aSubmittedSerial.load() && iTry > 4 && !m_aSubmitAsked.exchange(true))
            Emit([this]() {
                // Copies into resources the GPU uses go with the frame; a long frame (a loading loop) submits early.
                m_aSubmitAsked = false;
                Submit(false, VK_NULL_HANDLE);
            });
        if (uiGfx > m_aSubmittedSerial.load() || uiXfer > m_aXferSubmitted.load())
        {
            Sleep(1);
            continue;
        }
        VkSemaphore ahSem[2] = {m_hGfxTimeline, m_hXferTimeline};
        uint64_t auiVal[2] = {uiGfx, uiXfer};
        VkSemaphoreWaitInfo kWait = {VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO};
        kWait.semaphoreCount = 2;
        kWait.pSemaphores = ahSem;
        kWait.pValues = auiVal;
        vkWaitSemaphores(m_hDevice, &kWait, 2000000);
    }
    if (tWait)
        m_aStagingWaitTicks += Ticks() - tWait;
    // The upload is larger than a block, or no block is free: a buffer of its own.
    if (!CreateBuffer(uiSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, true, kOut.dedicated))
        return false;
    kOut.buffer = kOut.dedicated.buffer;
    kOut.offset = 0;
    kOut.mapped = kOut.dedicated.mapped;
    kOut.alloc = kOut.dedicated.alloc;
    kOut.record = ~0u;
    return true;
}

void VulkanDevice::W_StagingRecorded(uint32_t uiRecord, bool bXfer)
{
    std::lock_guard<std::mutex> kLock(m_kStagingMutex);
    if (uiRecord >= m_kStaging.size())
        return;
    StagingBlock& b = m_kStaging[uiRecord];
    b.pending--;
    if (bXfer)
        b.xferTag = std::max(b.xferTag, m_akXfer[m_uiXferCur].value);
    else
        b.gfxTag = std::max(b.gfxTag, m_uiSerial);
}

void VulkanDevice::StagingTrim()
{
    // Blocks beyond the base count that have been idle for a while give their memory back.
    std::lock_guard<std::mutex> kLock(m_kStagingMutex);
    if (m_kStaging.size() <= m_uiStagingBase)
        return;
    uint64_t uiGfxDone = GfxCompleted(), uiXferDone = XferCompleted();
    while (m_kStaging.size() > m_uiStagingBase)
    {
        uint32_t i = (uint32_t)m_kStaging.size() - 1;
        StagingBlock& b = m_kStaging[i];
        if (i == m_uiStagingCur || !StagingBlockFree(b, uiGfxDone, uiXferDone) || m_aExecutedApiFrame.load() - b.lastFrame < 600)
            break;
        DestroyBuffer(b.buf);
        m_kStaging.pop_back();
    }
}

void VulkanDevice::UploadSub(TexStorage& s, uint32_t uiSub, const uint8_t* pData, uint32_t uiPitch)
{
    UploadPart k = {uiSub, pData, uiPitch};
    UploadSubs(s, &k, 1);
}

void VulkanDevice::UploadSubs(TexStorage& s, const UploadPart* pParts, uint32_t uiCount)
{
    if (!s.hasImage || !uiCount)
        return;
    const FormatInfo& f = *s.fmt;
    std::vector<CopyRegion> kRegions(uiCount);
    VkDeviceSize uiTotal = 0;
    for (uint32_t i = 0; i < uiCount; i++)
    {
        uint32_t uiLevel = pParts[i].sub % s.levels;
        uint32_t w = s.LevelWidth(uiLevel), h = s.LevelHeight(uiLevel), d = s.LevelDepth(uiLevel);
        uint32_t uiVkPitch = ((w + f.blockDim - 1) / f.blockDim) * f.vkBlockBytes;
        uiTotal = AlignUp64(uiTotal, 16);
        kRegions[i] = {pParts[i].sub, uiTotal};
        uiTotal += (VkDeviceSize)uiVkPitch * FormatRows(f, h) * d;
    }
    StagingSlice kSlice;
    if (!StagingAlloc(uiTotal, kSlice))
        return;
    for (uint32_t i = 0; i < uiCount; i++)
    {
        uint32_t uiLevel = pParts[i].sub % s.levels;
        uint32_t w = s.LevelWidth(uiLevel), h = s.LevelHeight(uiLevel), d = s.LevelDepth(uiLevel);
        uint32_t uiRows = FormatRows(f, h);
        uint32_t uiVkPitch = ((w + f.blockDim - 1) / f.blockDim) * f.vkBlockBytes;
        uint8_t* pDst = kSlice.mapped + kRegions[i].offset;
        for (uint32_t z = 0; z < d; z++)
            ConvertRows(f, pParts[i].data + (size_t)z * pParts[i].pitch * uiRows, pParts[i].pitch,
                        pDst + (size_t)z * uiVkPitch * uiRows, uiVkPitch, w, uiRows);
    }
    vmaFlushAllocation(m_hAllocator, kSlice.alloc, kSlice.dedicated.alloc ? 0 : kSlice.offset,
                       kSlice.dedicated.alloc ? VK_WHOLE_SIZE : AlignUp64(uiTotal, 256));
    CsRef<Unknown> kOwner(s.owner);
    TexStorage* pS = &s;
    Emit([this, kOwner, pS, kSlice, kRegions, uiTotal]() { W_CopyStaging(*pS, kSlice, kRegions, uiTotal); });
}

void VulkanDevice::W_CopyStaging(TexStorage& s, const StagingSlice& kSlice, const std::vector<CopyRegion>& kRegions,
                                 VkDeviceSize uiBytes)
{
    m_kProf.uploadBytes += uiBytes;
    // A sampled image the GPU has never used goes through the transfer stream.
    const VkImageUsageFlags eXferUsage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                                         VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    bool bXfer = m_bXfer && s.hasImage && !s.img.lastUse && s.img.layout == VK_IMAGE_LAYOUT_UNDEFINED &&
                 !(s.img.usage & ~eXferUsage) && s.img.aspect == VK_IMAGE_ASPECT_COLOR_BIT;
    if (s.hasImage)
    {
        VkCommandBuffer hCmd;
        VkImageLayout eSampled = SampledLayout(s.img);
        VkImageSubresourceRange kAll = {VK_IMAGE_ASPECT_COLOR_BIT, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS};
        if (bXfer)
        {
            hCmd = XferCmd();
            VkImageMemoryBarrier2 b = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
            b.dstStageMask = VK_PIPELINE_STAGE_2_COPY_BIT;
            b.dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
            b.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
            b.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
            b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            b.image = s.img.image;
            b.subresourceRange = kAll;
            VkDependencyInfo kDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
            kDep.imageMemoryBarrierCount = 1;
            kDep.pImageMemoryBarriers = &b;
            vkCmdPipelineBarrier2(hCmd, &kDep);
            s.img.layout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        }
        else
        {
            hCmd = TransferCmdFor(s.img);
            Transition(hCmd, s.img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        }
        VkBufferImageCopy akCopy[64];
        uint32_t n = 0;
        auto FlushCopies = [&]() {
            if (n)
                vkCmdCopyBufferToImage(hCmd, kSlice.buffer, s.img.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, n, akCopy);
            n = 0;
        };
        for (const CopyRegion& r : kRegions)
        {
            uint32_t uiLevel = r.sub % s.levels, uiFace = r.sub / s.levels;
            VkBufferImageCopy& c = akCopy[n++];
            c = {};
            c.bufferOffset = kSlice.offset + r.offset;
            c.imageSubresource = {(VkImageAspectFlags)(s.img.aspect & VK_IMAGE_ASPECT_COLOR_BIT ? VK_IMAGE_ASPECT_COLOR_BIT
                                                                                              : VK_IMAGE_ASPECT_DEPTH_BIT),
                                  uiLevel, uiFace, 1};
            c.imageExtent = {s.LevelWidth(uiLevel), s.LevelHeight(uiLevel), s.LevelDepth(uiLevel)};
            if (n == 64)
                FlushCopies();
        }
        FlushCopies();
        if (bXfer)
        {
            // Release to the graphics family (or just make the copy visible), acquire in this slot's upload buffer;
            // the graphics submission waits for the batch.
            VkImageMemoryBarrier2 b = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
            b.srcStageMask = VK_PIPELINE_STAGE_2_COPY_BIT;
            b.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
            b.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
            b.newLayout = eSampled;
            b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            b.image = s.img.image;
            b.subresourceRange = kAll;
            if (m_bXferOwnership)
            {
                b.srcQueueFamilyIndex = m_uiXferFamily;
                b.dstQueueFamilyIndex = m_uiQueueFamily;
            }
            else
            {
                b.dstStageMask = VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
                b.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
            }
            VkDependencyInfo kDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
            kDep.imageMemoryBarrierCount = 1;
            kDep.pImageMemoryBarriers = &b;
            vkCmdPipelineBarrier2(hCmd, &kDep);
            if (m_bXferOwnership)
            {
                b.srcStageMask = VK_PIPELINE_STAGE_2_NONE;
                b.srcAccessMask = VK_ACCESS_2_NONE;
                b.dstStageMask = VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
                b.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
                vkCmdPipelineBarrier2(UploadCmd(), &kDep);
            }
            s.img.layout = eSampled;
            s.img.lastUse = m_uiSerial;
            m_uiXferBytes += uiBytes;
        }
        else
            Transition(hCmd, s.img, eSampled);
    }
    if (kSlice.record != ~0u)
        W_StagingRecorded(kSlice.record, bXfer);
    else
    {
        VmaAllocator hA = m_hAllocator;
        GpuBuffer k = kSlice.dedicated;
        Defer([=]() { vmaDestroyBuffer(hA, k.buffer, k.alloc); });
    }
    if (bXfer && m_uiXferBytes >= m_uiStagingBlock)
        XferFlush();  // a block's worth: start the copies, so its space comes back early
}

void VulkanDevice::UploadBufferRange(Unknown* pOwner, VkBuffer hDst, VkDeviceSize uiOffset, const void* pData,
                                     VkDeviceSize uiSize)
{
    StagingSlice kSlice;
    if (!StagingAlloc(uiSize, kSlice))
        return;
    memcpy(kSlice.mapped, pData, (size_t)uiSize);
    vmaFlushAllocation(m_hAllocator, kSlice.alloc, kSlice.dedicated.alloc ? 0 : kSlice.offset,
                       kSlice.dedicated.alloc ? VK_WHOLE_SIZE : AlignUp64(uiSize, 256));
    CsRef<Unknown> kOwner(pOwner);
    Emit([this, kOwner, kSlice, hDst, uiOffset, uiSize]() { W_CopyBuffer(kSlice, hDst, uiOffset, uiSize); });
}

void VulkanDevice::W_CopyBuffer(const StagingSlice& kSlice, VkBuffer hDst, VkDeviceSize uiOffset, VkDeviceSize uiSize)
{
    VkCommandBuffer hCmd = UploadCmd();
    if (!m_bUploadBufferCopies)
    {
        // Earlier submissions may still read the buffers: vertex/index reads before the copies write.
        VkMemoryBarrier2 mb = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
        mb.srcStageMask = VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT | VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT;
        mb.dstStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
        mb.dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
        VkDependencyInfo kDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
        kDep.memoryBarrierCount = 1;
        kDep.pMemoryBarriers = &mb;
        vkCmdPipelineBarrier2(hCmd, &kDep);
        m_bUploadBufferCopies = true;
    }
    if (std::find(m_kUploadCopyDsts.begin(), m_kUploadCopyDsts.end(), hDst) != m_kUploadCopyDsts.end())
    {
        // Written again in this command buffer: order the copies (the ranges may overlap).
        VkMemoryBarrier2 mb = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
        mb.srcStageMask = mb.dstStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
        mb.srcAccessMask = mb.dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
        VkDependencyInfo kDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
        kDep.memoryBarrierCount = 1;
        kDep.pMemoryBarriers = &mb;
        vkCmdPipelineBarrier2(hCmd, &kDep);
        m_kUploadCopyDsts.clear();
    }
    m_kUploadCopyDsts.push_back(hDst);
    VkBufferCopy kCopy = {kSlice.offset, uiOffset, uiSize};
    vkCmdCopyBuffer(hCmd, kSlice.buffer, hDst, 1, &kCopy);
    m_kProf.uploadBytes += uiSize;
    if (kSlice.record != ~0u)
        W_StagingRecorded(kSlice.record, false);
    else
    {
        VmaAllocator hA = m_hAllocator;
        GpuBuffer k = kSlice.dedicated;
        Defer([=]() { vmaDestroyBuffer(hA, k.buffer, k.alloc); });
    }
}

void VulkanDevice::ReadbackSub(TexStorage& s, uint32_t uiSub, uint8_t* pDst, uint32_t uiPitch)
{
    SyncExec([&]() { W_ReadbackSub(s, uiSub, pDst, uiPitch); });
}

void VulkanDevice::GenerateMips(TexStorage& s)
{
    CsRef<Unknown> kOwner(s.owner);
    TexStorage* pS = &s;
    Emit([this, kOwner, pS]() { W_GenerateMips(*pS); });
}

void VulkanDevice::DeferAnyThread(std::function<void()> fn)
{
    if (m_bCS && OnWorker())
    {
        Defer(std::move(fn));
        return;
    }
    uint64_t uiFrame = m_uiApiFrame + (ThreadKey() == m_uRenderKey ? 0 : 1);  // others read it racily
    std::lock_guard<std::mutex> kLock(m_kGraveyardMutex);
    m_kGraveyard.push_back({uiFrame, std::move(fn)});
}

void VulkanDevice::W_ReadbackSub(TexStorage& s, uint32_t uiSub, uint8_t* pDst, uint32_t uiPitch)
{
    if (!s.hasImage)
        return;
    int64_t tReadback = Ticks();
    struct ReadbackTimer
    {
        VulkanDevice* d;
        int64_t t0;
        ~ReadbackTimer()
        {
            d->m_kProf.readbackTicks += Ticks() - t0;
            d->m_kProf.readbacks++;
        }
    } kTimer = {this, tReadback};
    static int s_iLogged;
    if (s_iLogged++ < 40)
        Log("Vulkan: readback (GPU sync) of %ux%u fmt %u pool %u usage 0x%X sub %u on thread %lu", s.width, s.height,
            (unsigned)s.d3dFormat, (unsigned)s.pool, s.usage, uiSub, GetCurrentThreadId());
    uint32_t uiLevel = uiSub % s.levels, uiFace = uiSub / s.levels;
    const FormatInfo& f = *s.fmt;
    uint32_t w = s.LevelWidth(uiLevel), h = s.LevelHeight(uiLevel), d = s.LevelDepth(uiLevel);
    uint32_t uiRows = FormatRows(f, h);
    uint32_t uiBlockBytes = (s.hasImage && s.img.format == VK_FORMAT_D16_UNORM_S8_UINT) ? 2u : f.vkBlockBytes;
    uint32_t uiVkPitch = ((w + f.blockDim - 1) / f.blockDim) * uiBlockBytes;
    GpuBuffer kBuf;
    if (!CreateBuffer((VkDeviceSize)uiVkPitch * uiRows * d, VK_BUFFER_USAGE_TRANSFER_DST_BIT, true, kBuf))
        return;
    EndRendering();
    VkCommandBuffer hCmd = MainCmd();
    VkImageLayout eOld = s.img.layout == VK_IMAGE_LAYOUT_UNDEFINED ? SampledLayout(s.img) : s.img.layout;
    GpuImage* pSrc = &s.img;
    if (s.img.samples > 1)
        pSrc = ResolveForRead(hCmd, s.img);
    else
        Transition(hCmd, s.img, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    s.img.lastUse = s.img.lastMainUse = m_uiSerial;
    VkBufferImageCopy kCopy = {};
    kCopy.imageSubresource = {(VkImageAspectFlags)(s.img.aspect & VK_IMAGE_ASPECT_COLOR_BIT ? VK_IMAGE_ASPECT_COLOR_BIT
                                                                      : VK_IMAGE_ASPECT_DEPTH_BIT),
                              uiLevel, uiFace, 1};
    kCopy.imageExtent = {w, h, d};
    vkCmdCopyImageToBuffer(hCmd, pSrc->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, kBuf.buffer, 1, &kCopy);
    Transition(hCmd, s.img, eOld);
    FlushAndWait();
    vmaInvalidateAllocation(m_hAllocator, kBuf.alloc, 0, VK_WHOLE_SIZE);
    uint32_t uiBytes = std::min(uiPitch, std::min(uiVkPitch, FormatPitch(f, w)));
    for (uint32_t z = 0; z < d; z++)
        for (uint32_t y = 0; y < uiRows; y++)
        {
            const uint8_t* pSrc = kBuf.mapped + ((size_t)z * uiRows + y) * uiVkPitch;
            uint8_t* pOut = pDst + ((size_t)z * uiRows + y) * uiPitch;
            if (f.conversion != FormatConversion::None)
                ConvertRowBack(f, pSrc, pOut, w);
            else
                memcpy(pOut, pSrc, uiBytes);
        }
    DestroyBuffer(kBuf);
}

void VulkanDevice::W_GenerateMips(TexStorage& s)
{
    if (!s.hasImage || s.levels < 2 || s.fmt->blockDim > 1)
        return;
    VkFormatProperties kProps;
    vkGetPhysicalDeviceFormatProperties(m_hPhysical, s.img.format, &kProps);
    VkFormatFeatureFlags eNeed = VK_FORMAT_FEATURE_BLIT_SRC_BIT | VK_FORMAT_FEATURE_BLIT_DST_BIT;
    if ((kProps.optimalTilingFeatures & eNeed) != eNeed)
    {
        static int s_iWarned;
        if (!s_iWarned++)
            Log("Vulkan: format %d cannot be blitted; mip levels not generated", (int)s.img.format);
        return;
    }
    VkFilter eFilter =
        (kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT) ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
    EndRendering();
    VkCommandBuffer hCmd = MainCmd();
    Transition(hCmd, s.img, VK_IMAGE_LAYOUT_GENERAL);
    s.img.lastUse = s.img.lastMainUse = m_uiSerial;
    for (uint32_t l = 1; l < s.levels; l++)
    {
        VkImageBlit b = {};
        b.srcSubresource = {s.img.aspect, l - 1, 0, s.faces};
        b.srcOffsets[1] = {(int32_t)s.LevelWidth(l - 1), (int32_t)s.LevelHeight(l - 1), (int32_t)s.LevelDepth(l - 1)};
        b.dstSubresource = {s.img.aspect, l, 0, s.faces};
        b.dstOffsets[1] = {(int32_t)s.LevelWidth(l), (int32_t)s.LevelHeight(l), (int32_t)s.LevelDepth(l)};
        vkCmdBlitImage(hCmd, s.img.image, VK_IMAGE_LAYOUT_GENERAL, s.img.image, VK_IMAGE_LAYOUT_GENERAL, 1, &b,
                       eFilter);
        VkMemoryBarrier2 mb = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
        mb.srcStageMask = mb.dstStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT;
        mb.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
        mb.dstAccessMask = VK_ACCESS_2_TRANSFER_READ_BIT;
        VkDependencyInfo d = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
        d.memoryBarrierCount = 1;
        d.pMemoryBarriers = &mb;
        vkCmdPipelineBarrier2(hCmd, &d);
    }
    Transition(hCmd, s.img, SampledLayout(s.img));
}

// ---- TexStorage ---------------------------------------------------------------------------------------------------

void TexStorage::GetDesc(uint32_t uiLevel, D3DSURFACE_DESC* p) const
{
    p->Format = d3dFormat;
    p->Type = type == D3DRTYPE_SURFACE ? D3DRTYPE_SURFACE : D3DRTYPE_SURFACE;
    p->Usage = usage;
    p->Pool = pool;
    p->MultiSampleType = D3DMULTISAMPLE_NONE;
    p->MultiSampleQuality = 0;
    p->Width = LevelWidth(uiLevel);
    p->Height = LevelHeight(uiLevel);
}

HRESULT TexStorage::Lock(uint32_t uiSub, D3DLOCKED_RECT* pLocked, const RECT* pRect, DWORD dwFlags,
                         D3DLOCKED_BOX* pBox, const D3DBOX* pInBox)
{
    if (uiSub >= SubCount() || lockFlags[uiSub] != ~0u)
        return D3DERR_INVALIDCALL;
    uint32_t uiLevel = uiSub % levels;
    size_t uiSize = SubSize(uiLevel);
    if (!cpu[uiSub])
    {
        cpu[uiSub] = (uint8_t*)calloc(1, uiSize);
        device->m_aTexCpuBytes += (int64_t)uiSize;
        // Existing GPU contents matter unless the whole subresource is about to be overwritten.
        bool bWhole = (dwFlags & D3DLOCK_DISCARD) || (!pRect && !pInBox && !(dwFlags & D3DLOCK_READONLY) &&
                                                      pool != D3DPOOL_DEFAULT);
        if (hasImage && !bWhole && img.layout != VK_IMAGE_LAYOUT_UNDEFINED)
            device->ReadbackSub(*this, uiSub, cpu[uiSub], SubPitch(uiLevel));
    }
    else if (hasImage && (usage & (D3DUSAGE_RENDERTARGET | D3DUSAGE_DEPTHSTENCIL)) && !(dwFlags & D3DLOCK_DISCARD))
        device->ReadbackSub(*this, uiSub, cpu[uiSub], SubPitch(uiLevel));  // GPU-written: refresh
    uint32_t uiPitch = SubPitch(uiLevel);
    uint32_t uiRows = FormatRows(*fmt, LevelHeight(uiLevel));
    size_t uiOffset = 0;
    if (pRect)
        uiOffset = (size_t)(pRect->top / fmt->blockDim) * uiPitch + (size_t)(pRect->left / fmt->blockDim) * fmt->blockBytes;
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
        device->UploadSub(*this, uiSub, cpu[uiSub], SubPitch(uiLevel));
        if ((usage & D3DUSAGE_AUTOGENMIPMAP) && uiLevel == 0)
            device->GenerateMips(*this);
    }
    return D3D_OK;
}

VkSurfaceObj* TexStorage::GetSurface(uint32_t uiSub, BaseTexture* pContainer)
{
    std::lock_guard<std::mutex> kLock(device->m_kLiveMutex);
    if (!surfaces[uiSub])
        surfaces[uiSub] = new VkSurfaceObj(this, uiSub, pContainer);
    return surfaces[uiSub];
}

void TexStorage::Destroy()
{
    if (!device)
        return;
    VulkanDevice* pDevice = device;
    bool bRelease = holdsDeviceRef;
    holdsDeviceRef = false;
    DestroyLocked();
    if (bRelease)
        pDevice->Release();
}

void TexStorage::DestroyLocked()
{
    for (VkSurfaceObj*& p : surfaces)
    {
        if (p)
        {
            p->m_pContainer = 0;
            p->m_pStorage = 0;
            delete p;
        }
        p = 0;
    }
    for (size_t i = 0; i < cpu.size(); i++)
        if (cpu[i])
        {
            if (device)
                device->m_aTexCpuBytes -= (int64_t)SubSize((uint32_t)(i % levels));
            free(cpu[i]);
            cpu[i] = 0;
        }
    for (VkImageView& v : attachmentViews)
        if (v)
        {
            VkImageView h = v;
            VkDevice hDev = device->m_hDevice;
            device->DeferAnyThread([=]() { vkDestroyImageView(hDev, h, 0); });
            v = VK_NULL_HANDLE;
        }
    if (hasImage)
        device->DestroyImage(img);
    hasImage = false;
    device->Untrack(this);
    device = 0;
}

TexStorage* VulkanDevice::StorageOf(BaseTexture* p)
{
    if (!p)
        return 0;
    switch (p->GetType())
    {
    case D3DRTYPE_TEXTURE:
        return &static_cast<VkTextureObj*>(p)->s;
    case D3DRTYPE_CUBETEXTURE:
        return &static_cast<VkCubeTextureObj*>(p)->s;
    case D3DRTYPE_VOLUMETEXTURE:
        return &static_cast<VkVolumeTextureObj*>(p)->s;
    default:
        return 0;
    }
}

// ---- texture objects ----------------------------------------------------------------------------------------------

#define DEVICE_GETTER(Cls)                                \
    HRESULT Cls::GetDevice(Device** pp)                   \
    {                                                     \
        s.device->AddRef();                               \
        *pp = s.device;                                   \
        return D3D_OK;                                    \
    }
DEVICE_GETTER(VkTextureObj)
DEVICE_GETTER(VkCubeTextureObj)
DEVICE_GETTER(VkVolumeTextureObj)

void VkTextureObj::GenerateMipSubLevels()
{
    s.device->GenerateMips(s);
}

void VkCubeTextureObj::GenerateMipSubLevels()
{
    s.device->GenerateMips(s);
}

HRESULT VkTextureObj::GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc)
{
    if (Level >= s.levels || !pDesc)
        return D3DERR_INVALIDCALL;
    s.GetDesc(Level, pDesc);
    return D3D_OK;
}

HRESULT VkTextureObj::GetSurfaceLevel(UINT Level, Surface** pp)
{
    if (Level >= s.levels || !pp)
        return D3DERR_INVALIDCALL;
    *pp = s.GetSurface(Level, this);
    AddRef();
    return D3D_OK;
}

HRESULT VkTextureObj::LockRect(UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags)
{
    if (Level >= s.levels)
        return D3DERR_INVALIDCALL;
    return s.Lock(Level, pLockedRect, pRect, Flags);
}

HRESULT VkTextureObj::UnlockRect(UINT Level)
{
    if (Level >= s.levels)
        return D3DERR_INVALIDCALL;
    return s.Unlock(Level);
}

HRESULT VkCubeTextureObj::GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc)
{
    if (Level >= s.levels || !pDesc)
        return D3DERR_INVALIDCALL;
    s.GetDesc(Level, pDesc);
    return D3D_OK;
}

HRESULT VkCubeTextureObj::GetCubeMapSurface(D3DCUBEMAP_FACES Face, UINT Level, Surface** pp)
{
    if (Level >= s.levels || (UINT)Face >= 6 || !pp)
        return D3DERR_INVALIDCALL;
    *pp = s.GetSurface(Face * s.levels + Level, this);
    AddRef();
    return D3D_OK;
}

HRESULT VkCubeTextureObj::LockRect(D3DCUBEMAP_FACES Face, UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect,
                                   DWORD Flags)
{
    if (Level >= s.levels || (UINT)Face >= 6)
        return D3DERR_INVALIDCALL;
    return s.Lock(Face * s.levels + Level, pLockedRect, pRect, Flags);
}

HRESULT VkCubeTextureObj::UnlockRect(D3DCUBEMAP_FACES Face, UINT Level)
{
    if (Level >= s.levels || (UINT)Face >= 6)
        return D3DERR_INVALIDCALL;
    return s.Unlock(Face * s.levels + Level);
}

HRESULT VkVolumeTextureObj::GetLevelDesc(UINT Level, D3DVOLUME_DESC* p)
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

HRESULT VkVolumeTextureObj::LockBox(UINT Level, D3DLOCKED_BOX* pLockedVolume, const D3DBOX* pBox, DWORD Flags)
{
    if (Level >= s.levels)
        return D3DERR_INVALIDCALL;
    return s.Lock(Level, 0, 0, Flags, pLockedVolume, pBox);
}

HRESULT VkVolumeTextureObj::UnlockBox(UINT Level)
{
    if (Level >= s.levels)
        return D3DERR_INVALIDCALL;
    return s.Unlock(Level);
}

// ---- surfaces -----------------------------------------------------------------------------------------------------

VkSurfaceObj::~VkSurfaceObj()
{
    if (m_bOwnsStorage && m_pStorage)
    {
        m_pStorage->surfaces.assign(m_pStorage->surfaces.size(), nullptr);  // this object is being deleted
        m_pStorage->Destroy();
        delete m_pStorage;
    }
}

ULONG VkSurfaceObj::AddRef()
{
    if (m_pContainer)
        return m_pContainer->AddRef();
    return (ULONG)InterlockedIncrement(&m_lRef);
}

ULONG VkSurfaceObj::Release()
{
    if (m_pContainer)
        return m_pContainer->Release();
    LONG l = InterlockedDecrement(&m_lRef);
    if (!l)
        delete this;
    return (ULONG)l;
}

HRESULT VkSurfaceObj::GetDevice(Device** pp)
{
    m_pStorage->device->AddRef();
    *pp = m_pStorage->device;
    return D3D_OK;
}

HRESULT VkSurfaceObj::GetContainerTexture(BaseTexture** pp)
{
    if (!m_pContainer || !pp)
        return D3DERR_INVALIDCALL;
    m_pContainer->AddRef();
    *pp = m_pContainer;
    return D3D_OK;
}

HRESULT VkSurfaceObj::GetDesc(D3DSURFACE_DESC* pDesc)
{
    if (!pDesc)
        return D3DERR_INVALIDCALL;
    m_pStorage->GetDesc(Level(), pDesc);
    pDesc->MultiSampleType = m_eMultiSample;
    return D3D_OK;
}

HRESULT VkSurfaceObj::LockRect(D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags)
{
    return m_pStorage->Lock(m_uiSub, pLockedRect, pRect, Flags);
}

HRESULT VkSurfaceObj::UnlockRect()
{
    return m_pStorage->Unlock(m_uiSub);
}

VkImageView VkSurfaceObj::AttachmentView()
{
    VkImageView& v = m_pStorage->attachmentViews[m_uiSub];
    if (!v)
        v = m_pStorage->device->CreateView(m_pStorage->img, VK_IMAGE_VIEW_TYPE_2D, Level(), 1, Face(), 1, false, 0);
    return v;
}

HRESULT VulkanDevice::CreateStandaloneSurface(UINT w, UINT h, D3DFORMAT fmt, D3DPOOL pool, DWORD usage,
                                              D3DMULTISAMPLE_TYPE ms, Surface** pp)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    *pp = 0;
    TexStorage* s = new TexStorage();
    if (usage & (D3DUSAGE_RENDERTARGET | D3DUSAGE_DEPTHSTENCIL))
        s->samples = SampleCount(ms, (usage & D3DUSAGE_DEPTHSTENCIL) != 0);
    HRESULT hr = CreateTexStorage(*s, D3DRTYPE_SURFACE, w, h, 1, 1, 1, usage, fmt, pool);
    if (FAILED(hr))
    {
        delete s;
        return hr;
    }
    VkSurfaceObj* p = new VkSurfaceObj(s, 0, 0);
    p->m_bOwnsStorage = true;
    s->owner = p;
    p->m_eMultiSample = ms;
    s->surfaces[0] = p;
    *pp = p;
    return D3D_OK;
}

// ---- creation entry points ----------------------------------------------------------------------------------------

HRESULT VulkanDevice::CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
                                    Texture** pp, HANDLE*)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    *pp = 0;
    VkTextureObj* p = new VkTextureObj();
    p->s.owner = p;
    HRESULT hr = CreateTexStorage(p->s, D3DRTYPE_TEXTURE, Width, Height, 1, Levels, 1, Usage, Format, Pool);
    if (FAILED(hr))
    {
        p->Release();
        return hr;
    }
    *pp = p;
    return D3D_OK;
}

HRESULT VulkanDevice::CreateVolumeTexture(UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage,
                                          D3DFORMAT Format, D3DPOOL Pool, VolumeTexture** pp, HANDLE*)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    *pp = 0;
    VkVolumeTextureObj* p = new VkVolumeTextureObj();
    p->s.owner = p;
    HRESULT hr = CreateTexStorage(p->s, D3DRTYPE_VOLUMETEXTURE, Width, Height, Depth, Levels, 1, Usage, Format, Pool);
    if (FAILED(hr))
    {
        p->Release();
        return hr;
    }
    *pp = p;
    return D3D_OK;
}

HRESULT VulkanDevice::CreateCubeTexture(UINT EdgeLength, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
                                        CubeTexture** pp, HANDLE*)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    *pp = 0;
    VkCubeTextureObj* p = new VkCubeTextureObj();
    p->s.owner = p;
    HRESULT hr = CreateTexStorage(p->s, D3DRTYPE_CUBETEXTURE, EdgeLength, EdgeLength, 1, Levels, 6, Usage, Format, Pool);
    if (FAILED(hr))
    {
        p->Release();
        return hr;
    }
    *pp = p;
    return D3D_OK;
}

HRESULT VulkanDevice::CreateRenderTarget(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample,
                                         DWORD, BOOL, Surface** pp, HANDLE*)
{
    return CreateStandaloneSurface(Width, Height, Format, D3DPOOL_DEFAULT, D3DUSAGE_RENDERTARGET, MultiSample, pp);
}

HRESULT VulkanDevice::CreateDepthStencilSurface(UINT Width, UINT Height, D3DFORMAT Format,
                                                D3DMULTISAMPLE_TYPE MultiSample, DWORD, BOOL, Surface** pp, HANDLE*)
{
    return CreateStandaloneSurface(Width, Height, Format, D3DPOOL_DEFAULT, D3DUSAGE_DEPTHSTENCIL, MultiSample, pp);
}

HRESULT VulkanDevice::CreateOffscreenPlainSurface(UINT Width, UINT Height, D3DFORMAT Format, D3DPOOL Pool,
                                                  Surface** pp, HANDLE*)
{
    return CreateStandaloneSurface(Width, Height, Format, Pool, 0, D3DMULTISAMPLE_NONE, pp);
}

// ---- copies -------------------------------------------------------------------------------------------------------

HRESULT VulkanDevice::UpdateTexture(BaseTexture* pSrc, BaseTexture* pDst)
{
    TexStorage* s = StorageOf(pSrc);
    TexStorage* d = StorageOf(pDst);
    if (!s || !d || s->faces != d->faces)
        return D3DERR_INVALIDCALL;
    // Source levels are matched to destination levels by size (the source may have more levels).
    uint32_t uiSkip = 0;
    while (uiSkip < s->levels && s->LevelWidth(uiSkip) > d->width)
        uiSkip++;
    for (uint32_t f = 0; f < d->faces; f++)
        for (uint32_t l = 0; l < d->levels && l + uiSkip < s->levels; l++)
        {
            uint8_t* pData = s->cpu[f * s->levels + l + uiSkip];
            if (pData)
            {
                uint32_t uiSub = f * d->levels + l;
                if (d->hasImage)
                    UploadSub(*d, uiSub, pData, s->SubPitch(l + uiSkip));
                else
                {
                    if (!d->cpu[uiSub])
                    {
                        d->cpu[uiSub] = (uint8_t*)malloc(d->SubSize(l));
                        m_aTexCpuBytes += (int64_t)d->SubSize(l);
                    }
                    memcpy(d->cpu[uiSub], pData, std::min(d->SubSize(l), s->SubSize(l + uiSkip)));
                }
            }
        }
    return D3D_OK;
}

HRESULT VulkanDevice::UpdateSurface(Surface* pSrc, const RECT* pSrcRect, Surface* pDst, const POINT* pDstPoint)
{
    VkSurfaceObj* s = static_cast<VkSurfaceObj*>(pSrc);
    VkSurfaceObj* d = static_cast<VkSurfaceObj*>(pDst);
    if (!s || !d)
        return D3DERR_INVALIDCALL;
    // Whole surfaces of one size and format only: the upload takes the source's full pitch and rows.
    const bool bWholeSrc = !pSrcRect || (pSrcRect->left == 0 && pSrcRect->top == 0 &&
                                         pSrcRect->right == (LONG)s->Width() && pSrcRect->bottom == (LONG)s->Height());
    if (!bWholeSrc || (pDstPoint && (pDstPoint->x || pDstPoint->y)) || s->Width() != d->Width() ||
        s->Height() != d->Height() || s->m_pStorage->d3dFormat != d->m_pStorage->d3dFormat)
    {
        static std::atomic<bool> s_aLogged{false};
        if (!s_aLogged.exchange(true))
            Log("Vulkan: UpdateSurface of part of a surface or between sizes or formats refused");
        return D3DERR_INVALIDCALL;
    }
    uint8_t* pData = s->m_pStorage->cpu[s->m_uiSub];
    if (pData && d->m_pStorage->hasImage)
        UploadSub(*d->m_pStorage, d->m_uiSub, pData, s->m_pStorage->SubPitch(s->Level()));
    return D3D_OK;
}

HRESULT VulkanDevice::W_GetRenderTargetData(Surface* pRenderTarget, Surface* pDestSurface)
{
    VkSurfaceObj* s = static_cast<VkSurfaceObj*>(pRenderTarget);
    VkSurfaceObj* d = static_cast<VkSurfaceObj*>(pDestSurface);
    if (!s || !d || !s->m_pStorage->hasImage)
        return D3DERR_INVALIDCALL;
    TexStorage& ds = *d->m_pStorage;
    if (!ds.cpu[d->m_uiSub])
    {
        ds.cpu[d->m_uiSub] = (uint8_t*)calloc(1, ds.SubSize(d->Level()));
        m_aTexCpuBytes += (int64_t)ds.SubSize(d->Level());
    }
    W_ReadbackSub(*s->m_pStorage, s->m_uiSub, ds.cpu[d->m_uiSub], ds.SubPitch(d->Level()));
    return D3D_OK;
}

// A depth StretchRect: D3D9 allows only a whole depth surface into another of its size and format. The game copies the
// scene's depth into the shared depth buffer this way before the passes that depth-test against it, such as the
// refraction normals that draw Chameleon and Invisibility (BSShaderAccumulator::RenderNormals); skipped, they test
// against whatever depth that buffer last held. A multisampled source is resolved (sample 0) by an empty rendering
// pass; a single-sample one is copied. The caller has ended the rendering pass.
HRESULT VulkanDevice::StretchDepth(VkSurfaceObj* s, VkSurfaceObj* d, const RECT& sr, const RECT& dr)
{
    GpuImage& si = s->m_pStorage->img;
    GpuImage& di = d->m_pStorage->img;
    bool bWhole = sr.left == 0 && sr.top == 0 && sr.right == (LONG)s->Width() && sr.bottom == (LONG)s->Height() &&
                  dr.left == 0 && dr.top == 0 && dr.right == (LONG)d->Width() && dr.bottom == (LONG)d->Height();
    if (si.image == di.image || !(si.aspect & VK_IMAGE_ASPECT_DEPTH_BIT) || si.aspect != di.aspect ||
        si.format != di.format || s->Width() != d->Width() || s->Height() != d->Height() || !bWhole || s->Level() ||
        d->Level() || s->Face() || d->Face())
    {
        static bool s_bLogged;
        if (!s_bLogged)
            Log("Vulkan: depth StretchRect between incompatible surfaces or sub-rectangles refused");
        s_bLogged = true;
        return D3DERR_INVALIDCALL;
    }
    VkCommandBuffer hCmd = MainCmd();
    auto Barrier = [hCmd](VkPipelineStageFlags2 eSrcStage, VkAccessFlags2 eSrcAccess, VkPipelineStageFlags2 eDstStage,
                          VkAccessFlags2 eDstAccess) {
        VkMemoryBarrier2 b = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
        b.srcStageMask = eSrcStage;
        b.srcAccessMask = eSrcAccess;
        b.dstStageMask = eDstStage;
        b.dstAccessMask = eDstAccess;
        VkDependencyInfo kDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
        kDep.memoryBarrierCount = 1;
        kDep.pMemoryBarriers = &b;
        vkCmdPipelineBarrier2(hCmd, &kDep);
    };
    if (si.samples > 1)
    {
        // Depth and stencil resolves run in the colour output stage (reading via COLOR_ATTACHMENT_READ and writing the
        // resolve target via COLOR_ATTACHMENT_WRITE); both attachments stay in DEPTH_STENCIL_ATTACHMENT_OPTIMAL, so
        // explicit barriers order the resolve after prior depth writes/reads and before the next depth tests.
        const VkPipelineStageFlags2 eTests =
            VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
        const VkAccessFlags2 eDepthRW =
            VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
        const VkPipelineStageFlags2 eResolve = eTests | VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
        const VkAccessFlags2 eResolveRW =
            eDepthRW | VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
        bool bFreshSrc = si.layout == VK_IMAGE_LAYOUT_UNDEFINED;
        Transition(hCmd, si, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);
        Transition(hCmd, di, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);
        Barrier(eTests, VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT, eResolve, eResolveRW);
        VkRenderingAttachmentInfo kDepth = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
        kDepth.imageView = s->AttachmentView();
        kDepth.imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        kDepth.resolveMode = VK_RESOLVE_MODE_SAMPLE_ZERO_BIT;  // the one mode every device supports for both
        kDepth.resolveImageView = d->AttachmentView();
        kDepth.resolveImageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        kDepth.loadOp = bFreshSrc ? VK_ATTACHMENT_LOAD_OP_DONT_CARE : VK_ATTACHMENT_LOAD_OP_LOAD;
        kDepth.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        VkRenderingAttachmentInfo kStencil = kDepth;
        VkRenderingInfo kInfo = {VK_STRUCTURE_TYPE_RENDERING_INFO};
        kInfo.renderArea = {{0, 0}, {s->Width(), s->Height()}};
        kInfo.layerCount = 1;
        kInfo.pDepthAttachment = &kDepth;
        if (si.aspect & VK_IMAGE_ASPECT_STENCIL_BIT)
            kInfo.pStencilAttachment = &kStencil;
        g_aStatPasses.fetch_add(1, std::memory_order_relaxed);
        vkCmdBeginRendering(hCmd, &kInfo);
        vkCmdEndRendering(hCmd);
        Barrier(eResolve, eResolveRW, eTests, eDepthRW);
        return D3D_OK;
    }
    if (!(si.usage & VK_IMAGE_USAGE_TRANSFER_SRC_BIT) || !(di.usage & VK_IMAGE_USAGE_TRANSFER_DST_BIT))
    {
        static bool s_bLogged;
        if (!s_bLogged)
            Log("Vulkan: depth StretchRect skipped: this driver's depth surfaces take no copies");
        s_bLogged = true;
        return D3D_OK;
    }
    // Transition orders prior attachment writes before the copy; only back-to-back copies into di share a layout.
    if (di.layout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL)
        Barrier(VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT,
                VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT);
    Transition(hCmd, si, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    Transition(hCmd, di, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    VkImageCopy c = {};
    c.srcSubresource = {si.aspect, 0, 0, 1};
    c.dstSubresource = c.srcSubresource;
    c.extent = {s->Width(), s->Height(), 1};
    vkCmdCopyImage(hCmd, si.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, di.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                   1, &c);
    return D3D_OK;
}

HRESULT VulkanDevice::W_StretchRect(Surface* pSrc, const RECT* pSrcRect, Surface* pDst, const RECT* pDstRect,
                                  D3DTEXTUREFILTERTYPE Filter)
{
    VkSurfaceObj* s = static_cast<VkSurfaceObj*>(pSrc);
    VkSurfaceObj* d = static_cast<VkSurfaceObj*>(pDst);
    Trace("StretchRect(%s -> %s, filter %u)", Describe(s).c_str(), Describe(d).c_str(), (unsigned)Filter);
    if (!s || !d || !s->m_pStorage->hasImage || !d->m_pStorage->hasImage)
        return D3DERR_INVALIDCALL;
    GpuImage& si = s->m_pStorage->img;
    GpuImage& di = d->m_pStorage->img;
    RECT sr = pSrcRect ? *pSrcRect : RECT{0, 0, (LONG)s->Width(), (LONG)s->Height()};
    RECT dr = pDstRect ? *pDstRect : RECT{0, 0, (LONG)d->Width(), (LONG)d->Height()};
    EndRendering();
    VkCommandBuffer hCmd = MainCmd();
    si.lastUse = si.lastMainUse = di.lastUse = di.lastMainUse = m_uiSerial;
    if (di.samples > 1)
        return D3DERR_INVALIDCALL;  // D3D9 only resolves into single-sample surfaces
    if ((si.aspect | di.aspect) & VK_IMAGE_ASPECT_DEPTH_BIT)
        return StretchDepth(s, d, sr, dr);
    bool bSameSize = (sr.right - sr.left) == (dr.right - dr.left) && (sr.bottom - sr.top) == (dr.bottom - dr.top);
    if (si.samples > 1 && bSameSize && si.format == di.format)
    {
        // Same size and format: resolve straight into the destination.
        Transition(hCmd, si, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        Transition(hCmd, di, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        VkImageResolve r = {};
        r.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        r.srcOffset = {sr.left, sr.top, 0};
        r.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, d->Level(), d->Face(), 1};
        r.dstOffset = {dr.left, dr.top, 0};
        r.extent = {(uint32_t)(sr.right - sr.left), (uint32_t)(sr.bottom - sr.top), 1};
        vkCmdResolveImage(hCmd, si.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, di.image,
                          VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &r);
        bool bWhole = r.extent.width == s->Width() && r.extent.height == s->Height() && d->Width() == s->Width() &&
                      d->Height() == s->Height();
        // A scaled scene: the back buffer's top-left corner resolved into the whole of a smaller target.
        bool bCorner = sr.left == 0 && sr.top == 0 && dr.left == 0 && dr.top == 0 &&
                       r.extent.width == d->Width() && r.extent.height == d->Height();
        bWhole = bWhole || bCorner;
        if (bWhole && m_pBackBuffer1x && !m_bBackBufferSingle && s->m_pStorage == m_pBackBuffer->m_pStorage)
        {
            // The scene left the back buffer: the rest of the frame draws single-sample, starting from the resolve.
            SwapBackBufferSamples();
            GpuImage& kBB = m_pBackBuffer->m_pStorage->img;
            Transition(hCmd, di, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
            Transition(hCmd, kBB, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
            VkImageCopy c = {};
            c.srcSubresource = r.dstSubresource;
            c.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
            c.extent = r.extent;
            vkCmdCopyImage(hCmd, di.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, kBB.image,
                           VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &c);
            kBB.lastUse = kBB.lastMainUse = m_uiSerial;
            m_bDepth1xClear = true;
        }
        Transition(hCmd, di, SampledLayout(di));
        return D3D_OK;
    }
    GpuImage& kSrcImg = si.samples > 1 ? *ResolveForRead(hCmd, si) : si;
    bool bSameImage = si.image == di.image;
    if (bSameImage)
        Transition(hCmd, si, VK_IMAGE_LAYOUT_GENERAL);
    else
    {
        if (si.samples == 1)
            Transition(hCmd, si, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        Transition(hCmd, di, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    }
    VkImageLayout eSrcL = bSameImage ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    VkImageLayout eDstL = bSameImage ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    if (bSameSize && si.format == di.format)
    {
        VkImageCopy c = {};
        c.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, s->Level(), s->Face(), 1};
        c.srcOffset = {sr.left, sr.top, 0};
        c.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, d->Level(), d->Face(), 1};
        c.dstOffset = {dr.left, dr.top, 0};
        c.extent = {(uint32_t)(sr.right - sr.left), (uint32_t)(sr.bottom - sr.top), 1};
        vkCmdCopyImage(hCmd, kSrcImg.image, eSrcL, di.image, eDstL, 1, &c);
    }
    else
    {
        VkImageBlit b = {};
        b.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, s->Level(), s->Face(), 1};
        b.srcOffsets[0] = {sr.left, sr.top, 0};
        b.srcOffsets[1] = {sr.right, sr.bottom, 1};
        b.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, d->Level(), d->Face(), 1};
        b.dstOffsets[0] = {dr.left, dr.top, 0};
        b.dstOffsets[1] = {dr.right, dr.bottom, 1};
        VkFormatProperties kSrcProps, kDstProps;
        vkGetPhysicalDeviceFormatProperties(m_hPhysical, si.format, &kSrcProps);
        vkGetPhysicalDeviceFormatProperties(m_hPhysical, di.format, &kDstProps);
        if (!(kSrcProps.optimalTilingFeatures & VK_FORMAT_FEATURE_BLIT_SRC_BIT) ||
            !(kDstProps.optimalTilingFeatures & VK_FORMAT_FEATURE_BLIT_DST_BIT))
        {
            static int s_iWarned;
            if (s_iWarned++ < 5)
                Log("Vulkan: StretchRect between formats %d and %d needs a blit the device lacks; skipped", (int)si.format,
                    (int)di.format);
        }
        else
        {
            bool bLinear = Filter == D3DTEXF_LINEAR &&
                           (kSrcProps.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT);
            vkCmdBlitImage(hCmd, kSrcImg.image, eSrcL, di.image, eDstL, 1, &b, bLinear ? VK_FILTER_LINEAR : VK_FILTER_NEAREST);
        }
    }
    if (bSameImage)
        Transition(hCmd, si, SampledLayout(si));
    else
    {
        Transition(hCmd, si, SampledLayout(si));
        Transition(hCmd, di, SampledLayout(di));
    }
    return D3D_OK;
}

HRESULT VulkanDevice::W_ColorFill(Surface* pSurface, const RECT* pRect, D3DCOLOR color)
{
    VkSurfaceObj* s = static_cast<VkSurfaceObj*>(pSurface);
    if (!s || !s->m_pStorage->hasImage)
        return D3DERR_INVALIDCALL;
    (void)pRect;  // whole subresource
    EndRendering();
    VkCommandBuffer hCmd = MainCmd();
    GpuImage& img = s->m_pStorage->img;
    img.lastUse = img.lastMainUse = m_uiSerial;
    Transition(hCmd, img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    VkClearColorValue c;
    c.float32[0] = ((color >> 16) & 0xFF) / 255.0f;
    c.float32[1] = ((color >> 8) & 0xFF) / 255.0f;
    c.float32[2] = (color & 0xFF) / 255.0f;
    c.float32[3] = ((color >> 24) & 0xFF) / 255.0f;
    VkImageSubresourceRange r = {VK_IMAGE_ASPECT_COLOR_BIT, s->Level(), 1, s->Face(), 1};
    vkCmdClearColorImage(hCmd, img.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &c, 1, &r);
    Transition(hCmd, img, SampledLayout(img));
    return D3D_OK;
}

// ---- DDS loading --------------------------------------------------------------------------------------------------

HRESULT VulkanDevice::GetImageInfoFromFileInMemory(const void* pSrcData, UINT SrcDataSize, ImageInfo* pInfo)
{
    DDSInfo k;
    if (!pInfo || !vk::ParseDDS(pSrcData, SrcDataSize, k))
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

// ---- 1-mip DDS mipmap generation (D3DXCreateTextureFromFileInMemory MipLevels=D3DX_DEFAULT parity) ----------------

static inline uint8_t Expand5(uint32_t v) { return (uint8_t)((v << 3) | (v >> 2)); }

static inline uint8_t Expand6(uint32_t v) { return (uint8_t)((v << 2) | (v >> 4)); }

static inline uint16_t PackBGR565(const int bgr[3])
{
    const uint32_t b = (uint32_t)(bgr[0] * 31 + 127) / 255u;
    const uint32_t g = (uint32_t)(bgr[1] * 63 + 127) / 255u;
    const uint32_t r = (uint32_t)(bgr[2] * 31 + 127) / 255u;
    return (uint16_t)(b | (g << 5) | (r << 11));
}

static void DecodeBCColorBlock(const uint8_t* pBlk, bool bForce4Color, uint8_t aOut[16][4])
{
    const uint16_t c0 = (uint16_t)(pBlk[0] | (pBlk[1] << 8));
    const uint16_t c1 = (uint16_t)(pBlk[2] | (pBlk[3] << 8));
    const uint32_t uiBits =
        (uint32_t)pBlk[4] | ((uint32_t)pBlk[5] << 8) | ((uint32_t)pBlk[6] << 16) | ((uint32_t)pBlk[7] << 24);
    uint8_t col[4][4];
    col[0][0] = Expand5(c0 & 0x1Fu);
    col[0][1] = Expand6((c0 >> 5) & 0x3Fu);
    col[0][2] = Expand5((c0 >> 11) & 0x1Fu);
    col[0][3] = 255;
    col[1][0] = Expand5(c1 & 0x1Fu);
    col[1][1] = Expand6((c1 >> 5) & 0x3Fu);
    col[1][2] = Expand5((c1 >> 11) & 0x1Fu);
    col[1][3] = 255;
    if (bForce4Color || c0 > c1)
    {
        for (int ch = 0; ch < 3; ch++)
        {
            col[2][ch] = (uint8_t)((2u * col[0][ch] + col[1][ch] + 1u) / 3u);
            col[3][ch] = (uint8_t)((col[0][ch] + 2u * col[1][ch] + 1u) / 3u);
        }
        col[2][3] = col[3][3] = 255;
    }
    else
    {
        for (int ch = 0; ch < 3; ch++)
            col[2][ch] = (uint8_t)((col[0][ch] + col[1][ch]) >> 1);
        col[2][3] = 255;
        col[3][0] = col[3][1] = col[3][2] = col[3][3] = 0;
    }
    for (int i = 0; i < 16; i++)
        memcpy(aOut[i], col[(uiBits >> (i * 2)) & 3u], 4);
}

static bool DecodeBCToBGRA8(D3DFORMAT eFmt, const uint8_t* pSrc, uint32_t uiW, uint32_t uiH, std::vector<uint8_t>& kDst)
{
    const bool bBC1 = (eFmt == D3DFMT_DXT1);
    const bool bBC2 = (eFmt == D3DFMT_DXT2 || eFmt == D3DFMT_DXT3);
    const bool bBC3 = (eFmt == D3DFMT_DXT4 || eFmt == D3DFMT_DXT5);
    if (!bBC1 && !bBC2 && !bBC3)
        return false;
    const uint32_t uiBW = (uiW + 3u) / 4u;
    const uint32_t uiBH = (uiH + 3u) / 4u;
    const uint32_t uiBlkBytes = bBC1 ? 8u : 16u;
    kDst.resize((size_t)uiW * uiH * 4u);
    for (uint32_t by = 0; by < uiBH; by++)
    {
        for (uint32_t bx = 0; bx < uiBW; bx++)
        {
            const uint8_t* pBlk = pSrc + ((size_t)by * uiBW + bx) * uiBlkBytes;
            uint8_t aPix[16][4];
            if (bBC1)
            {
                DecodeBCColorBlock(pBlk, false, aPix);
            }
            else if (bBC2)
            {
                DecodeBCColorBlock(pBlk + 8, true, aPix);
                for (int i = 0; i < 16; i++)
                {
                    uint8_t n = (pBlk[i >> 1] >> ((i & 1) * 4)) & 0xFu;
                    aPix[i][3] = (uint8_t)((n << 4) | n);
                }
            }
            else
            {
                DecodeBCColorBlock(pBlk + 8, true, aPix);
                uint8_t aPal[8];
                aPal[0] = pBlk[0];
                aPal[1] = pBlk[1];
                if (aPal[0] > aPal[1])
                {
                    for (int k = 1; k <= 6; k++)
                        aPal[k + 1] = (uint8_t)(((7 - k) * aPal[0] + k * aPal[1] + 3) / 7);
                }
                else
                {
                    for (int k = 1; k <= 4; k++)
                        aPal[k + 1] = (uint8_t)(((5 - k) * aPal[0] + k * aPal[1] + 2) / 5);
                    aPal[6] = 0;
                    aPal[7] = 255;
                }
                uint64_t uiIdx = 0;
                for (int b = 0; b < 6; b++)
                    uiIdx |= (uint64_t)pBlk[2 + b] << (b * 8);
                for (int i = 0; i < 16; i++)
                    aPix[i][3] = aPal[(uiIdx >> (i * 3)) & 7u];
            }
            for (uint32_t py = 0; py < 4u && by * 4u + py < uiH; py++)
            {
                uint8_t* pRow = kDst.data() + (((size_t)by * 4u + py) * uiW + (size_t)bx * 4u) * 4u;
                const uint32_t uiCopy = std::min(4u, uiW - bx * 4u);
                memcpy(pRow, aPix[(size_t)py * 4u], (size_t)uiCopy * 4u);
            }
        }
    }
    return true;
}

static void EncodeBGRA8ToBC(D3DFORMAT eFmt, const uint8_t* pBGRA, uint32_t uiW, uint32_t uiH, uint8_t* pDst)
{
    static const uint32_t kAlphaIndex[8] = {0, 2, 3, 4, 5, 6, 7, 1};
    const bool bBC1 = (eFmt == D3DFMT_DXT1);
    const bool bBC2 = (eFmt == D3DFMT_DXT2 || eFmt == D3DFMT_DXT3);
    const uint32_t uiBlkBytes = bBC1 ? 8u : 16u;
    const uint32_t uiBW = (uiW + 3u) / 4u;
    const uint32_t uiBH = (uiH + 3u) / 4u;
    for (uint32_t by = 0; by < uiBH; by++)
    {
        for (uint32_t bx = 0; bx < uiBW; bx++, pDst += uiBlkBytes)
        {
            uint8_t px[16][4];
            for (uint32_t i = 0; i < 16u; i++)
            {
                const uint32_t x = std::min(bx * 4u + (i & 3u), uiW - 1u);
                const uint32_t y = std::min(by * 4u + (i >> 2), uiH - 1u);
                memcpy(px[i], pBGRA + ((size_t)y * uiW + x) * 4u, 4);
            }

            uint8_t* pCol = bBC1 ? pDst : pDst + 8;
            if (bBC2)
            {
                for (size_t i = 0; i < 8u; i++)
                {
                    const uint32_t a0 = ((uint32_t)px[2u * i][3] * 15u + 127u) / 255u;
                    const uint32_t a1 = ((uint32_t)px[2u * i + 1u][3] * 15u + 127u) / 255u;
                    pDst[i] = (uint8_t)(a0 | (a1 << 4));
                }
            }
            else if (!bBC1)
            {
                int loA = 255, hiA = 0;
                for (int i = 0; i < 16; i++)
                {
                    loA = std::min(loA, (int)px[i][3]);
                    hiA = std::max(hiA, (int)px[i][3]);
                }
                pDst[0] = (uint8_t)hiA;
                pDst[1] = (uint8_t)loA;
                uint64_t uiAlphaBits = 0;
                if (hiA > loA)
                {
                    const int span = hiA - loA;
                    for (int i = 0; i < 16; i++)
                    {
                        const uint32_t step = (uint32_t)(((hiA - (int)px[i][3]) * 7 + (span >> 1)) / span);
                        uiAlphaBits |= (uint64_t)kAlphaIndex[step] << (3 * i);
                    }
                }
                for (int i = 0; i < 6; i++)
                    pDst[2 + i] = (uint8_t)(uiAlphaBits >> (8 * i));
            }

            int nOpaque = 0;
            bool bBC1Trans = false;
            int lo[3] = {255, 255, 255}, hi[3] = {0, 0, 0}, sum[3] = {0, 0, 0};
            for (int i = 0; i < 16; i++)
            {
                if (bBC1 && px[i][3] < 128)
                {
                    bBC1Trans = true;
                    continue;
                }
                nOpaque++;
                for (int ch = 0; ch < 3; ch++)
                {
                    const int v = px[i][ch];
                    lo[ch] = std::min(lo[ch], v);
                    hi[ch] = std::max(hi[ch], v);
                    sum[ch] += v;
                }
            }

            if (bBC1Trans && nOpaque == 0)
            {
                memset(pCol, 0, 4);
                memset(pCol + 4, 0xFF, 4);
                continue;
            }

            int axis = 0;
            if (hi[1] - lo[1] >= hi[0] - lo[0] && hi[1] - lo[1] >= hi[2] - lo[2])
                axis = 1;
            else if (hi[2] - lo[2] > hi[0] - lo[0])
                axis = 2;
            int end0[3], end1[3];
            for (int ch = 0; ch < 3; ch++)
            {
                int cov = 0;
                for (int i = 0; i < 16; i++)
                {
                    if (bBC1 && px[i][3] < 128)
                        continue;
                    cov += ((int)px[i][ch] * nOpaque - sum[ch]) * ((int)px[i][axis] * nOpaque - sum[axis]);
                }
                end0[ch] = (cov >= 0) ? hi[ch] : lo[ch];
                end1[ch] = (cov >= 0) ? lo[ch] : hi[ch];
            }

            uint16_t c0 = PackBGR565(end0);
            uint16_t c1 = PackBGR565(end1);
            uint32_t uiIndices = 0;
            if (bBC1Trans)
            {
                if (c0 > c1)
                    std::swap(c0, c1);
                uint8_t pal[3][3];
                pal[0][0] = Expand5(c0 & 0x1Fu);
                pal[0][1] = Expand6((c0 >> 5) & 0x3Fu);
                pal[0][2] = Expand5((c0 >> 11) & 0x1Fu);
                pal[1][0] = Expand5(c1 & 0x1Fu);
                pal[1][1] = Expand6((c1 >> 5) & 0x3Fu);
                pal[1][2] = Expand5((c1 >> 11) & 0x1Fu);
                for (int ch = 0; ch < 3; ch++)
                    pal[2][ch] = (uint8_t)((pal[0][ch] + pal[1][ch]) >> 1);
                for (int i = 0; i < 16; i++)
                {
                    uint32_t best = 3u;
                    if (px[i][3] >= 128)
                    {
                        best = 0u;
                        int bestDist = 0x7FFFFFFF;
                        for (uint32_t j = 0; j < 3u; j++)
                        {
                            const int db = (int)px[i][0] - pal[j][0];
                            const int dg = (int)px[i][1] - pal[j][1];
                            const int dr = (int)px[i][2] - pal[j][2];
                            const int d = db * db + dg * dg + dr * dr;
                            if (d < bestDist)
                            {
                                bestDist = d;
                                best = j;
                            }
                        }
                    }
                    uiIndices |= best << (2 * i);
                }
            }
            else
            {
                if (c0 < c1)
                    std::swap(c0, c1);
                if (c0 != c1)
                {
                    uint8_t pal[4][3];
                    pal[0][0] = Expand5(c0 & 0x1Fu);
                    pal[0][1] = Expand6((c0 >> 5) & 0x3Fu);
                    pal[0][2] = Expand5((c0 >> 11) & 0x1Fu);
                    pal[1][0] = Expand5(c1 & 0x1Fu);
                    pal[1][1] = Expand6((c1 >> 5) & 0x3Fu);
                    pal[1][2] = Expand5((c1 >> 11) & 0x1Fu);
                    for (int ch = 0; ch < 3; ch++)
                    {
                        pal[2][ch] = (uint8_t)((2u * pal[0][ch] + pal[1][ch] + 1u) / 3u);
                        pal[3][ch] = (uint8_t)((pal[0][ch] + 2u * pal[1][ch] + 1u) / 3u);
                    }
                    for (int i = 0; i < 16; i++)
                    {
                        uint32_t best = 0u;
                        int bestDist = 0x7FFFFFFF;
                        for (uint32_t j = 0; j < 4u; j++)
                        {
                            const int db = (int)px[i][0] - pal[j][0];
                            const int dg = (int)px[i][1] - pal[j][1];
                            const int dr = (int)px[i][2] - pal[j][2];
                            const int d = db * db + dg * dg + dr * dr;
                            if (d < bestDist)
                            {
                                bestDist = d;
                                best = j;
                            }
                        }
                        uiIndices |= best << (2 * i);
                    }
                }
            }
            pCol[0] = (uint8_t)(c0 & 0xFFu);
            pCol[1] = (uint8_t)(c0 >> 8);
            pCol[2] = (uint8_t)(c1 & 0xFFu);
            pCol[3] = (uint8_t)(c1 >> 8);
            pCol[4] = (uint8_t)(uiIndices & 0xFFu);
            pCol[5] = (uint8_t)((uiIndices >> 8) & 0xFFu);
            pCol[6] = (uint8_t)((uiIndices >> 16) & 0xFFu);
            pCol[7] = (uint8_t)((uiIndices >> 24) & 0xFFu);
        }
    }
}

static bool BoxFilter2x2(D3DFORMAT eFmt, const uint8_t* pSrc, uint32_t uiSW, uint32_t uiSH, std::vector<uint8_t>& kDst)
{
    const uint32_t uiDW = std::max(1u, uiSW >> 1);
    const uint32_t uiDH = std::max(1u, uiSH >> 1);
    uint32_t uiCh = 0;
    switch (eFmt)
    {
        case D3DFMT_A8R8G8B8:
        case D3DFMT_X8R8G8B8:
        case D3DFMT_A8B8G8R8:
        case D3DFMT_X8B8G8R8: uiCh = 4; break;
        case D3DFMT_R8G8B8: uiCh = 3; break;
        case D3DFMT_A8L8: uiCh = 2; break;
        case D3DFMT_L8:
        case D3DFMT_A8: uiCh = 1; break;
        default: break;
    }
    if (uiCh)
    {
        kDst.resize((size_t)uiDW * uiDH * uiCh);
        for (uint32_t y = 0; y < uiDH; y++)
        {
            const uint32_t sy0 = std::min(y * 2u, uiSH - 1u);
            const uint32_t sy1 = std::min(y * 2u + 1u, uiSH - 1u);
            const uint8_t* pR0 = pSrc + (size_t)sy0 * uiSW * uiCh;
            const uint8_t* pR1 = pSrc + (size_t)sy1 * uiSW * uiCh;
            uint8_t* pOut = kDst.data() + (size_t)y * uiDW * uiCh;
            for (uint32_t x = 0; x < uiDW; x++)
            {
                const size_t sx0 = (size_t)std::min(x * 2u, uiSW - 1u) * uiCh;
                const size_t sx1 = (size_t)std::min(x * 2u + 1u, uiSW - 1u) * uiCh;
                for (uint32_t c = 0; c < uiCh; c++)
                {
                    uint32_t v = (uint32_t)pR0[sx0 + c] + pR0[sx1 + c] + pR1[sx0 + c] + pR1[sx1 + c];
                    pOut[(size_t)x * uiCh + c] = (uint8_t)((v + 2u) >> 2);
                }
            }
        }
        return true;
    }
    if (eFmt == D3DFMT_R5G6B5 || eFmt == D3DFMT_A1R5G5B5 || eFmt == D3DFMT_X1R5G5B5 || eFmt == D3DFMT_A4R4G4B4 ||
        eFmt == D3DFMT_X4R4G4B4)
    {
        kDst.resize((size_t)uiDW * uiDH * 2u);
        auto Read16 = [](const uint8_t* p) -> uint16_t { return (uint16_t)(p[0] | (p[1] << 8)); };
        auto Avg4 = [](const uint16_t v[4], uint32_t uiShift, uint32_t uiMask) -> uint32_t {
            uint32_t uiSum = ((v[0] >> uiShift) & uiMask) + ((v[1] >> uiShift) & uiMask) +
                             ((v[2] >> uiShift) & uiMask) + ((v[3] >> uiShift) & uiMask);
            return (uiSum + 2u) >> 2;
        };
        for (uint32_t y = 0; y < uiDH; y++)
        {
            const uint32_t sy0 = std::min(y * 2u, uiSH - 1u);
            const uint32_t sy1 = std::min(y * 2u + 1u, uiSH - 1u);
            const uint8_t* pR0 = pSrc + (size_t)sy0 * uiSW * 2u;
            const uint8_t* pR1 = pSrc + (size_t)sy1 * uiSW * 2u;
            uint8_t* pOut = kDst.data() + (size_t)y * uiDW * 2u;
            for (uint32_t x = 0; x < uiDW; x++)
            {
                const size_t sx0 = (size_t)std::min(x * 2u, uiSW - 1u) * 2u;
                const size_t sx1 = (size_t)std::min(x * 2u + 1u, uiSW - 1u) * 2u;
                const uint16_t v[4] = {Read16(pR0 + sx0), Read16(pR0 + sx1), Read16(pR1 + sx0), Read16(pR1 + sx1)};
                uint16_t r = 0;
                if (eFmt == D3DFMT_R5G6B5)
                {
                    uint32_t c0 = Avg4(v, 0, 0x1Fu);
                    uint32_t c1 = Avg4(v, 5, 0x3Fu);
                    uint32_t c2 = Avg4(v, 11, 0x1Fu);
                    r = (uint16_t)(c0 | (c1 << 5) | (c2 << 11));
                }
                else if (eFmt == D3DFMT_A1R5G5B5 || eFmt == D3DFMT_X1R5G5B5)
                {
                    uint32_t c0 = Avg4(v, 0, 0x1Fu);
                    uint32_t c1 = Avg4(v, 5, 0x1Fu);
                    uint32_t c2 = Avg4(v, 10, 0x1Fu);
                    uint32_t c3 = (((v[0] >> 15) + (v[1] >> 15) + (v[2] >> 15) + (v[3] >> 15)) >= 2u) ? 1u : 0u;
                    r = (uint16_t)(c0 | (c1 << 5) | (c2 << 10) | (c3 << 15));
                }
                else
                {
                    uint32_t c0 = Avg4(v, 0, 0xFu);
                    uint32_t c1 = Avg4(v, 4, 0xFu);
                    uint32_t c2 = Avg4(v, 8, 0xFu);
                    uint32_t c3 = Avg4(v, 12, 0xFu);
                    r = (uint16_t)(c0 | (c1 << 4) | (c2 << 8) | (c3 << 12));
                }
                pOut[(size_t)x * 2u] = (uint8_t)(r & 0xFFu);
                pOut[(size_t)x * 2u + 1u] = (uint8_t)(r >> 8);
            }
        }
        return true;
    }
    return false;
}

static bool CanGenMipsFormat(D3DFORMAT eFmt)
{
    switch (eFmt)
    {
        case D3DFMT_DXT1:
        case D3DFMT_DXT2:
        case D3DFMT_DXT3:
        case D3DFMT_DXT4:
        case D3DFMT_DXT5:
        case D3DFMT_A8R8G8B8:
        case D3DFMT_X8R8G8B8:
        case D3DFMT_A8B8G8R8:
        case D3DFMT_X8B8G8R8:
        case D3DFMT_R8G8B8:
        case D3DFMT_R5G6B5:
        case D3DFMT_A1R5G5B5:
        case D3DFMT_X1R5G5B5:
        case D3DFMT_A4R4G4B4:
        case D3DFMT_X4R4G4B4:
        case D3DFMT_L8:
        case D3DFMT_A8:
        case D3DFMT_A8L8: return true;
        default: return false;
    }
}

HRESULT VulkanDevice::CreateTextureFromDDS(const void* pData, UINT uiSize, D3DRESOURCETYPE eWant, BaseTexture** ppOut)
{
    *ppOut = 0;
    DDSInfo k;
    if (!vk::ParseDDS(pData, uiSize, k) || k.type != eWant)
        return D3DERR_INVALIDCALL;
    TexStorage* s = 0;
    BaseTexture* pTex = 0;
    if (eWant == D3DRTYPE_TEXTURE)
    {
        VkTextureObj* p = new VkTextureObj();
        s = &p->s;
        pTex = p;
    }
    else if (eWant == D3DRTYPE_CUBETEXTURE)
    {
        VkCubeTextureObj* p = new VkCubeTextureObj();
        s = &p->s;
        pTex = p;
    }
    else
    {
        VkVolumeTextureObj* p = new VkVolumeTextureObj();
        s = &p->s;
        pTex = p;
    }
    s->owner = pTex;

    const uint32_t uiFaces = eWant == D3DRTYPE_CUBETEXTURE ? 6u : 1u;
    const FormatInfo& kSrcFmt = GetFormatInfo(k.format);
    const size_t uiSrcMip0 = (size_t)FormatPitch(kSrcFmt, k.width) * FormatRows(kSrcFmt, k.height);
    // D3DXCreateTextureFromFileInMemory uses MipLevels=D3DX_DEFAULT (0), generating a full mip chain when the
    // DDS carries only 1 level. Oblivion's BSShaderPPLightingProperty / BSShaderManager reject textures with
    // GetLevels() <= 1 and null out the diffuse/normal/glow slot (rendering modded eyes/objects pitch black).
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
            // Keep the BC1/BC2/BC3 format (as D3DX did): upload mip 0 straight from the DDS and encode mips 1..N-1.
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
        UploadSubs(*s, kParts.data(), (uint32_t)kParts.size());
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
    // DDS layout: for each face, every level. One staging allocation and one copy command for the texture.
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
                // Truncated file: keep what we have.
                f = s->faces;
                break;
            }
            kParts.push_back({f * s->levels + l, p, s->SubPitch(l)});
            p += uiSub;
        }
    UploadSubs(*s, kParts.data(), (uint32_t)kParts.size());
    *ppOut = pTex;
    return D3D_OK;
}

HRESULT VulkanDevice::CreateTextureFromFileInMemory(const void* pSrcData, UINT SrcDataSize, Texture** pp)
{
    BaseTexture* p = 0;
    HRESULT hr = CreateTextureFromDDS(pSrcData, SrcDataSize, D3DRTYPE_TEXTURE, &p);
    *pp = static_cast<Texture*>(p);
    return hr;
}

HRESULT VulkanDevice::CreateCubeTextureFromFileInMemory(const void* pSrcData, UINT SrcDataSize, CubeTexture** pp)
{
    BaseTexture* p = 0;
    HRESULT hr = CreateTextureFromDDS(pSrcData, SrcDataSize, D3DRTYPE_CUBETEXTURE, &p);
    *pp = static_cast<CubeTexture*>(p);
    return hr;
}

HRESULT VulkanDevice::CreateVolumeTextureFromFileInMemory(const void* pSrcData, UINT SrcDataSize, VolumeTexture** pp)
{
    BaseTexture* p = 0;
    HRESULT hr = CreateTextureFromDDS(pSrcData, SrcDataSize, D3DRTYPE_VOLUMETEXTURE, &p);
    *pp = static_cast<VolumeTexture*>(p);
    return hr;
}

// ---- screenshots: minimal PNG writer (stored deflate blocks) ------------------------------------------------------

static uint32_t Crc32(const uint8_t* p, size_t n, uint32_t c = 0xFFFFFFFFu)
{
    static uint32_t s_aTable[256];
    if (!s_aTable[1])
        for (uint32_t i = 0; i < 256; i++)
        {
            uint32_t v = i;
            for (int k = 0; k < 8; k++)
                v = (v & 1) ? 0xEDB88320u ^ (v >> 1) : v >> 1;
            s_aTable[i] = v;
        }
    for (size_t i = 0; i < n; i++)
        c = s_aTable[(c ^ p[i]) & 0xFF] ^ (c >> 8);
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
    uint8_t ihdr[13] = {(uint8_t)(w >> 24), (uint8_t)(w >> 16), (uint8_t)(w >> 8), (uint8_t)w,
                        (uint8_t)(h >> 24), (uint8_t)(h >> 16), (uint8_t)(h >> 8), (uint8_t)h, 8, 2, 0, 0, 0};
    Chunk("IHDR", ihdr, 13);
    Chunk("IDAT", z.data(), z.size());
    Chunk("IEND", 0, 0);
    fclose(f);
    return true;
}

HRESULT VulkanDevice::W_SaveSurfaceToFile(const char* pDestFile, Surface* pSrcSurface)
{
    VkSurfaceObj* s = static_cast<VkSurfaceObj*>(pSrcSurface);
    if (!s)
        return D3DERR_INVALIDCALL;
    TexStorage& t = *s->m_pStorage;
    VkFormat eVk = t.hasImage ? t.img.format : t.fmt->vk;
    uint32_t uiBpp = (eVk == VK_FORMAT_D16_UNORM || eVk == VK_FORMAT_D16_UNORM_S8_UINT) ? 2u : t.fmt->vkBlockBytes;
    if (t.fmt->blockDim != 1 || t.fmt->conversion != FormatConversion::None)
        return E_NOTIMPL;
    uint32_t w = s->Width(), h = s->Height();
    std::vector<uint8_t> kPixels((size_t)w * h * uiBpp);
    if (t.hasImage)
        W_ReadbackSub(t, s->m_uiSub, kPixels.data(), w * uiBpp);
    else if (t.cpu[s->m_uiSub])
        memcpy(kPixels.data(), t.cpu[s->m_uiSub], kPixels.size());
    auto Half = [](uint16_t hv) {
        uint32_t s = (hv >> 15) & 1, e = (hv >> 10) & 31, m = hv & 1023;
        float f = e == 0 ? m / 16777216.0f : e == 31 ? 65504.0f : (1.0f + m / 1024.0f) * (float)(1 << e) / 32768.0f;
        return s ? -f : f;
    };
    auto To8 = [](float f) { return (uint8_t)(f <= 0.0f ? 0 : f >= 1.0f ? 255 : (int)(f * 255.0f + 0.5f)); };
    std::vector<uint8_t> kRGB((size_t)w * h * 3);
    for (size_t i = 0; i < (size_t)w * h; i++)
    {
        const uint8_t* p = &kPixels[i * uiBpp];
        uint8_t* o = &kRGB[i * 3];
        switch (eVk)
        {
        case VK_FORMAT_B8G8R8A8_UNORM:
            o[0] = p[2], o[1] = p[1], o[2] = p[0];
            break;
        case VK_FORMAT_R8G8B8A8_UNORM:
            o[0] = p[0], o[1] = p[1], o[2] = p[2];
            break;
        case VK_FORMAT_R16G16B16A16_SFLOAT:
        case VK_FORMAT_R16G16_SFLOAT:
        case VK_FORMAT_R16_SFLOAT:
        {
            const uint16_t* q = (const uint16_t*)p;
            uint32_t n = uiBpp / 2;
            o[0] = To8(Half(q[0]));
            o[1] = To8(Half(q[n > 1 ? 1 : 0]));
            o[2] = To8(Half(q[n > 2 ? 2 : 0]));
            break;
        }
        case VK_FORMAT_R32_SFLOAT:
        case VK_FORMAT_D32_SFLOAT:
        case VK_FORMAT_D32_SFLOAT_S8_UINT:
        {
            float f;
            memcpy(&f, p, 4);
            o[0] = o[1] = o[2] = To8(f);
            break;
        }
        case VK_FORMAT_D16_UNORM:
        case VK_FORMAT_D16_UNORM_S8_UINT:
        {
            uint16_t v;
            memcpy(&v, p, 2);
            o[0] = o[1] = o[2] = (uint8_t)(v >> 8);
            break;
        }
        case VK_FORMAT_D24_UNORM_S8_UINT:
        {
            uint32_t v;
            memcpy(&v, p, 4);
            o[0] = o[1] = o[2] = (uint8_t)((v & 0xFFFFFF) >> 16);
            break;
        }
        default:
            o[0] = o[1] = o[2] = p[0];
        }
        if (s == m_pBackBuffer && !m_bGammaIdentity)
        {
            o[0] = (uint8_t)((m_kGammaRamp.red[o[0]] * 255u + 32767u) / 65535u);
            o[1] = (uint8_t)((m_kGammaRamp.green[o[1]] * 255u + 32767u) / 65535u);
            o[2] = (uint8_t)((m_kGammaRamp.blue[o[2]] * 255u + 32767u) / 65535u);
        }
    }
    return WritePNG(pDestFile, w, h, kRGB.data()) ? D3D_OK : E_FAIL;
}

// ---- buffers ------------------------------------------------------------------------------------------------------

bool VkBufferObj::Init(VulkanDevice* pDevice, UINT uiLength, DWORD dwUsage, D3DPOOL ePool, VkBufferUsageFlags eVkUsage)
{
    m_pDevice = pDevice;
    {
        std::lock_guard<std::mutex> kLock(pDevice->m_kLiveMutex);
        pDevice->m_kLiveBuffers.push_back(this);
    }
    pDevice->AddRef();
    m_uiLength = uiLength;
    m_dwUsage = dwUsage;
    m_ePool = ePool;
    m_eVkUsage = eVkUsage | VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    if (!pDevice->CreateBuffer(uiLength, m_eVkUsage, true, m_kCurrent))
        return false;
    m_kWorkerCurrent = m_kCurrent;
    return true;
}

static const UINT kShadowGuard = 64;

HRESULT VkBufferObj::LockImpl(UINT uiOffset, UINT uiSize, void** ppData, DWORD dwFlags)
{
    if (!ppData)
        return D3DERR_INVALIDCALL;
    VulkanDevice* d = m_pDevice;
    if (UsesShadow())
    {
        if (uiOffset > m_uiLength)
            return D3DERR_INVALIDCALL;
        if (!uiSize || uiSize > m_uiLength - uiOffset)
            uiSize = m_uiLength - uiOffset;
        if (!m_pShadow)
        {
            m_pShadow = (uint8_t*)malloc(m_uiLength + kShadowGuard);
            if (!m_pShadow)
                return D3DERR_OUTOFVIDEOMEMORY;
            memset(m_pShadow + m_uiLength, 0xCD, kShadowGuard);  // checked at Unlock: writes past the end
            d->m_aShadowBytes += m_uiLength;
            // Locked again after the first fill: read the contents back once and keep the copy from now on.
            // No upload is pending (those need the copy), so the mapped memory is current.
            if (m_bWritten)
                memcpy(m_pShadow, m_kCurrent.mapped, m_uiLength);
            m_bKeepShadow = m_bWritten || uiSize != m_uiLength;  // a sub-allocated buffer will be locked again
        }
        m_uiLockOffset = uiOffset;
        m_uiLockSize = uiSize;
        m_dwLockFlags = dwFlags;
        *ppData = m_pShadow + uiOffset;
        m_bLocked = true;
        return D3D_OK;
    }
    uint64_t uiDone = d->m_aCompletedApiFrame.load();
    bool bBusy = m_uiApiUseFrame > uiDone;
    if (bBusy && !(dwFlags & (D3DLOCK_NOOVERWRITE | D3DLOCK_READONLY)))
    {
        if (dwFlags & D3DLOCK_DISCARD)
        {
            // Rename: retire the current memory (reusable once the GPU finishes this API frame), take a free one.
            m_kRetired.push_back({m_kCurrent, m_uiApiUseFrame});
            m_kCurrent = GpuBuffer();
            for (size_t i = 0; i < m_kRetired.size(); i++)
                if (m_kRetired[i].apiFrame <= uiDone)
                {
                    m_kCurrent = m_kRetired[i].buf;
                    m_kRetired.erase(m_kRetired.begin() + i);
                    break;
                }
            if (!m_kCurrent.buffer && !d->CreateBuffer(m_uiLength, m_eVkUsage, true, m_kCurrent))
            {
                m_aRetiredCount.store((uint32_t)m_kRetired.size(), std::memory_order_relaxed);
                return D3DERR_OUTOFVIDEOMEMORY;
            }
            if (m_kRetired.size() > 8)
            {
                GpuBuffer kOld = m_kRetired.front().buf;
                m_kRetired.erase(m_kRetired.begin());
                VmaAllocator hA = d->m_hAllocator;
                d->DeferAnyThread([=]() { vmaDestroyBuffer(hA, kOld.buffer, kOld.alloc); });
            }
            m_aRetiredCount.store((uint32_t)m_kRetired.size(), std::memory_order_relaxed);
            m_uiApiUseFrame = 0;
            // Draws recorded after this point use the new memory.
            GpuBuffer kNew = m_kCurrent;
            VkBufferObj* pSelf = this;
            d->Emit([pSelf, kNew]() { pSelf->m_kWorkerCurrent = kNew; });
        }
        else
        {
            // Overwriting memory the GPU may still read: wait for everything queued so far (counted as a readback).
            static int s_iLogged;
            if (s_iLogged++ < 20)
                Log("Vulkan: buffer lock waits for the GPU: %u bytes usage 0x%X pool %u flags 0x%X", m_uiLength,
                    m_dwUsage, (unsigned)m_ePool, dwFlags);
            d->SyncExec([d]() {
                int64_t t0 = VulkanDevice::Ticks();
                d->FlushAndWait();
                d->m_kProf.readbackTicks += VulkanDevice::Ticks() - t0;
                d->m_kProf.readbacks++;
            });
            d->m_aCompletedApiFrame = d->m_uiApiFrame;
        }
    }
    (void)uiSize;
    *ppData = m_kCurrent.mapped + uiOffset;
    m_bLocked = true;
    return D3D_OK;
}

void VkBufferObj::UnlockImpl()
{
    m_bLocked = false;
    if (!UsesShadow() || !m_pShadow)
        return;
    VulkanDevice* d = m_pDevice;
    for (UINT i = 0; i < kShadowGuard; i++)
        if (m_pShadow[m_uiLength + i] != 0xCD)
        {
            static int s_iWarned;
            if (s_iWarned++ < 5)
                Log("Vulkan: buffer of %u bytes written past its end (lock %u+%u)", m_uiLength, m_uiLockOffset, m_uiLockSize);
            memset(m_pShadow + m_uiLength, 0xCD, kShadowGuard);
            break;
        }
    if (!(m_dwLockFlags & D3DLOCK_READONLY) && m_uiLockSize)
    {
        const uint8_t* pSrc = m_pShadow + m_uiLockOffset;
        if (m_uiApiUseFrame > d->m_aCompletedApiFrame.load())
        {
            d->UploadBufferRange(m_pOwner, m_kCurrent.buffer, m_uiLockOffset, pSrc, m_uiLockSize);
            m_uiApiUseFrame = d->m_uiApiFrame;  // the copy is in flight: later locks must not write directly
        }
        else
        {
            memcpy(m_kCurrent.mapped + m_uiLockOffset, pSrc, m_uiLockSize);
            vmaFlushAllocation(d->m_hAllocator, m_kCurrent.alloc, m_uiLockOffset, m_uiLockSize);
        }
        m_bWritten = true;
    }
    if (!m_bKeepShadow)
    {
        d->m_aShadowBytes -= m_uiLength;
        free(m_pShadow);
        m_pShadow = nullptr;
    }
}

void VkBufferObj::DestroyImpl()
{
    if (!m_pDevice)
        return;
    VulkanDevice* pDevice = m_pDevice;
    DestroyLocked();
    pDevice->Release();
}

void VkBufferObj::DestroyLocked()
{
    VmaAllocator hA = m_pDevice->m_hAllocator;
    std::vector<GpuBuffer> kAll;
    for (const Retired& r : m_kRetired)
        kAll.push_back(r.buf);
    kAll.push_back(m_kCurrent);
    for (const GpuBuffer& b : kAll)
        if (b.buffer)
        {
            GpuBuffer k = b;
            m_pDevice->DeferAnyThread([=]() { vmaDestroyBuffer(hA, k.buffer, k.alloc); });
        }
    m_kRetired.clear();
    m_aRetiredCount.store(0, std::memory_order_relaxed);
    if (m_pShadow)
        m_pDevice->m_aShadowBytes -= m_uiLength;
    free(m_pShadow);
    m_pShadow = nullptr;
    m_kCurrent = m_kWorkerCurrent = GpuBuffer();
    m_pDevice->Untrack(this);
    m_pDevice = 0;
}

HRESULT VkVertexBufferObj::GetDevice(Device** pp)
{
    m_pDevice->AddRef();
    *pp = m_pDevice;
    return D3D_OK;
}

HRESULT VkVertexBufferObj::Unlock()
{
    UnlockImpl();
    return D3D_OK;
}

HRESULT VkVertexBufferObj::GetDesc(D3DVERTEXBUFFER_DESC* p)
{
    if (!p)
        return D3DERR_INVALIDCALL;
    p->Format = D3DFMT_VERTEXDATA;
    p->Type = D3DRTYPE_VERTEXBUFFER;
    p->Usage = m_dwUsage;
    p->Pool = m_ePool;
    p->Size = m_uiLength;
    p->FVF = m_dwFVF;
    return D3D_OK;
}

HRESULT VkIndexBufferObj::GetDevice(Device** pp)
{
    m_pDevice->AddRef();
    *pp = m_pDevice;
    return D3D_OK;
}

HRESULT VkIndexBufferObj::Unlock()
{
    UnlockImpl();
    return D3D_OK;
}

HRESULT VkIndexBufferObj::GetDesc(D3DINDEXBUFFER_DESC* p)
{
    if (!p)
        return D3DERR_INVALIDCALL;
    p->Format = m_eFormat;
    p->Type = D3DRTYPE_INDEXBUFFER;
    p->Usage = m_dwUsage;
    p->Pool = m_ePool;
    p->Size = m_uiLength;
    return D3D_OK;
}

HRESULT VulkanDevice::CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool, VertexBuffer** pp, HANDLE*)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    VkVertexBufferObj* p = new VkVertexBufferObj();
    p->m_pOwner = p;
    p->m_dwFVF = FVF;
    if (!p->Init(this, Length, Usage, Pool, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT))
    {
        p->Release();
        *pp = 0;
        return D3DERR_OUTOFVIDEOMEMORY;
    }
    *pp = p;
    return D3D_OK;
}

HRESULT VulkanDevice::CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IndexBuffer** pp, HANDLE*)
{
    if (!pp)
        return D3DERR_INVALIDCALL;
    VkIndexBufferObj* p = new VkIndexBufferObj();
    p->m_pOwner = p;
    p->m_eFormat = Format;
    if (!p->Init(this, Length, Usage, Pool, VK_BUFFER_USAGE_INDEX_BUFFER_BIT))
    {
        p->Release();
        *pp = 0;
        return D3DERR_OUTOFVIDEOMEMORY;
    }
    *pp = p;
    return D3D_OK;
}

// ---- vertex declarations ------------------------------------------------------------------------------------------

HRESULT VkVertexDeclObj::GetDeclaration(D3DVERTEXELEMENT9* pElement, UINT* pNumElements)
{
    if (!pNumElements)
        return D3DERR_INVALIDCALL;
    if (pElement)
        memcpy(pElement, m_kElements.data(), m_kElements.size() * sizeof(D3DVERTEXELEMENT9));
    *pNumElements = (UINT)m_kElements.size();
    return D3D_OK;
}

HRESULT VulkanDevice::CreateVertexDeclaration(const D3DVERTEXELEMENT9* pElements, VertexDeclaration** pp)
{
    if (!pElements || !pp)
        return D3DERR_INVALIDCALL;
    VkVertexDeclObj* p = new VkVertexDeclObj();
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

// FVF -> declaration, following D3D9's element order.
HRESULT VulkanDevice::SetFVF(DWORD FVF)
{
    if (!FVF)
    {
        m_kApi.fvf = 0;
        return D3D_OK;
    }
    auto it = m_kFVFDecls.find(FVF);
    VkVertexDeclObj* pDecl = 0;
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
            int iBeta = pos == D3DFVF_XYZB1 ? 1 : pos == D3DFVF_XYZB2 ? 2 : pos == D3DFVF_XYZB3 ? 3
                        : pos == D3DFVF_XYZB4 ? 4 : pos == D3DFVF_XYZB5 ? 5 : 0;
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
            int n = fmt == D3DFVF_TEXTUREFORMAT1 ? 1 : fmt == D3DFVF_TEXTUREFORMAT3 ? 3 : fmt == D3DFVF_TEXTUREFORMAT4 ? 4 : 2;
            Add((BYTE)(D3DDECLTYPE_FLOAT1 + n - 1), D3DDECLUSAGE_TEXCOORD, (BYTE)t, (WORD)(4 * n));
        }
        D3DVERTEXELEMENT9 kEnd = D3DDECL_END();
        e.push_back(kEnd);
        VertexDeclaration* p = 0;
        CreateVertexDeclaration(e.data(), &p);
        pDecl = static_cast<VkVertexDeclObj*>(p);
        m_kFVFDecls[FVF] = pDecl;
    }
    SetVertexDeclaration(pDecl);
    m_kApi.fvf = FVF;
    return D3D_OK;
}

// ---- shaders ------------------------------------------------------------------------------------------------------

// The vertex shader without user clip planes: with D3DRS_CLIPPLANEENABLE 0 every distance is 1.0 and clips nothing,
// so leaving gl_ClipDistance out draws the same while saving six dot products, six outputs and the clip test.
static bool StripClip(std::string& s)
{
    size_t uiFn = s.find("void d3d_clip(vec4 pos) {");
    size_t uiEnd = uiFn == std::string::npos ? uiFn : s.find("\n}\n", uiFn);
    size_t uiDecl = s.find("out float gl_ClipDistance[6];\n");
    size_t uiCall = s.rfind("    d3d_clip(gl_Position);\n");
    if (uiEnd == std::string::npos || uiDecl == std::string::npos || uiCall == std::string::npos)
        return false;
    s.erase(uiCall, strlen("    d3d_clip(gl_Position);\n"));
    if (s.find("d3d_clip(gl_Position)") != std::string::npos)
        return false;  // more than one call: leave it alone
    s.erase(uiFn, uiEnd + 3 - uiFn);
    uiDecl = s.find("out float gl_ClipDistance[6];\n");
    s.erase(uiDecl, strlen("out float gl_ClipDistance[6];\n"));
    return s.find("gl_ClipDistance") == std::string::npos;
}

VkShaderModule VulkanDevice::NoClipOf(VkShaderModule h)
{
    std::lock_guard<std::mutex> kLock(m_kModuleMapMutex);
    auto it = m_kNoClipOf.find(h);
    return it != m_kNoClipOf.end() ? it->second : VK_NULL_HANDLE;
}

static const char* OutName(uint32_t loc, char* ac)
{
    if (loc < 8)
        sprintf(ac, "out_T%u", loc);
    else if (loc < 10)
        sprintf(ac, "out_C%u", loc - 8);
    else
        strcpy(ac, "out_Fog");
    return ac;
}

// Locations 0-10 a pixel shader declares as inputs ("layout(location = N) [centroid ]in ...").
static uint32_t PsInputs(const std::string& s)
{
    uint32_t uiMask = 0;
    for (size_t p = 0; (p = s.find("layout(location = ", p)) != std::string::npos; p++)
    {
        size_t e = s.find('\n', p);
        std::string kLine = s.substr(p, e == std::string::npos ? std::string::npos : e - p);
        unsigned uiLoc;
        if ((kLine.find(" in ") != std::string::npos) && sscanf(kLine.c_str(), "layout(location = %u)", &uiLoc) == 1 &&
            uiLoc < 11)
            uiMask |= 1u << uiLoc;
    }
    return uiMask;
}

// Removes the outputs in uiDrop (declaration and assignments). False if any other use is left.
static bool StripOutputs(std::string& s, uint32_t uiDrop)
{
    for (uint32_t uiLoc = 0; uiLoc < 11; uiLoc++)
    {
        if (!(uiDrop & (1u << uiLoc)))
            continue;
        char acName[16], acDecl[48];
        OutName(uiLoc, acName);
        sprintf(acDecl, "layout(location = %u) out ", uiLoc);
        size_t d = s.find(acDecl);
        if (d == std::string::npos || (d && s[d - 1] != '\n'))
            return false;
        s.erase(d, s.find('\n', d) + 1 - d);
        const std::string kAssign = std::string("\n    ") + acName;
        for (size_t p; (p = s.find(kAssign)) != std::string::npos;)
        {
            char c = s[p + kAssign.size()];
            if (c != ' ' && c != '.')
                return false;
            s.erase(p + 1, s.find('\n', p + 1) - p);
        }
        if (s.find(acName) != std::string::npos)
            return false;
    }
    return true;
}

uint32_t VulkanDevice::PsInMaskOf(VkShaderModule hPS)
{
    std::lock_guard<std::mutex> kLock(m_kModuleMapMutex);
    auto it = m_kPsInMask.find(hPS);
    return it != m_kPsInMask.end() ? it->second : 0xFFFF;
}

VkShaderModule VulkanDevice::TrimmedOf(VkShaderModule hNoClip, uint32_t uiPsMask)
{
    std::string kSrc;
    uint32_t uiSerial = 0;
    {
        std::lock_guard<std::mutex> kLock(m_kModuleMapMutex);
        auto it = m_kTrimOf.find(std::make_pair(hNoClip, uiPsMask));
        if (it != m_kTrimOf.end())
            return it->second;
        auto s = m_kNoClipSrc.find(hNoClip);
        if (s == m_kNoClipSrc.end())
            return hNoClip;
        kSrc = s->second;
        uiSerial = m_kNoClipSerial[hNoClip];
    }
    uint32_t uiDrop = 0;
    for (uint32_t uiLoc = 0; uiLoc < 11; uiLoc++)
    {
        char acDecl[48];
        sprintf(acDecl, "layout(location = %u) out ", uiLoc);
        if (!(uiPsMask & (1u << uiLoc)) && kSrc.find(acDecl) != std::string::npos)
            uiDrop |= 1u << uiLoc;
    }
    VkShaderModule hNew = hNoClip;
    bool bCreated = false;  // not hNew != hNoClip: a recycled handle can equal it
    std::vector<uint32_t> kSpirv;
    std::string kLog;
    if (uiDrop && StripOutputs(kSrc, uiDrop) && m_kCompiler.Compile(kSrc, false, "vs_trim", kSpirv, kLog))
    {
        VkShaderModuleCreateInfo kInfo = {VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
        kInfo.codeSize = kSpirv.size() * 4;
        kInfo.pCode = kSpirv.data();
        bCreated = vkCreateShaderModule(m_hDevice, &kInfo, 0, &hNew) == VK_SUCCESS;
        if (!bCreated)
            hNew = hNoClip;
    }
    if (bCreated)
        PrecompileShaderLibrary(hNew, false);  // unpublished, so nothing can destroy it; else the first draw builds it
    std::lock_guard<std::mutex> kLock(m_kModuleMapMutex);
    auto s = m_kNoClipSerial.find(hNoClip);
    if (s == m_kNoClipSerial.end() || s->second != uiSerial)
    {
        // the no-clip module died meanwhile (its handle may already be another's)
        if (bCreated)
        {
            DropShaderLibrary(hNew);
            vkDestroyShaderModule(m_hDevice, hNew, 0);
        }
        return hNoClip;
    }
    auto r = m_kTrimOf.emplace(std::make_pair(hNoClip, uiPsMask), hNew);
    if (!r.second && bCreated)
    {
        DropShaderLibrary(hNew);
        vkDestroyShaderModule(m_hDevice, hNew, 0);
    }
    return r.first->second;
}

VkShaderModule VulkanDevice::TrimmedOrQueue(VkShaderModule hNoClip, uint32_t uiPsMask)
{
    auto kKey = std::make_pair(hNoClip, uiPsMask);
    {
        std::lock_guard<std::mutex> kLock(m_kModuleMapMutex);
        auto it = m_kTrimOf.find(kKey);
        if (it != m_kTrimOf.end())
            return it->second;
        if (!m_kNoClipSrc.count(hNoClip) || !m_kTrimPending.insert(kKey).second)
            return hNoClip;
    }
    {
        std::lock_guard<std::mutex> kLock(m_kShaderJobMutex);
        if (m_bGPL && !m_bShaderJobsStop && !m_kShaderThreads.empty())
        {
            m_kTrimJobs.push_back(kKey);
            m_kShaderJobCv.notify_one();
            return hNoClip;
        }
    }
    VkShaderModule h = TrimmedOf(hNoClip, uiPsMask);  // no workers
    std::lock_guard<std::mutex> kLock(m_kModuleMapMutex);
    m_kTrimPending.erase(kKey);
    return h;
}

void VulkanDevice::DropTrimmed(VkShaderModule hNoClip)
{
    std::vector<VkShaderModule> kDead;
    {
        std::lock_guard<std::mutex> kLock(m_kModuleMapMutex);
        m_kNoClipSrc.erase(hNoClip);
        m_kNoClipSerial.erase(hNoClip);
        auto it = m_kTrimOf.lower_bound(std::make_pair(hNoClip, 0u));
        while (it != m_kTrimOf.end() && it->first.first == hNoClip)
        {
            if (it->second != hNoClip)
                kDead.push_back(it->second);
            it = m_kTrimOf.erase(it);
        }
    }
    m_aTrimGen++;
    for (VkShaderModule h : kDead)
    {
        PurgeModule(h);
        vkDestroyShaderModule(m_hDevice, h, 0);
    }
}

bool VulkanDevice::CompileModule(const std::string& glsl, bool bPixel, const char* pName, ShaderModule& kOut, bool bCount)
{
    std::vector<uint32_t> kSpirv;
    std::string kLog;
    int64_t tCompile = Ticks();
    struct CompileTimer
    {
        VulkanDevice* d;
        int64_t t0;
        bool count;
        ~CompileTimer()
        {
            if (!count)
                return;
            d->m_aProfShaderTicks.fetch_add(Ticks() - t0, std::memory_order_relaxed);
            d->m_aProfShadersCompiled.fetch_add(1, std::memory_order_relaxed);
        }
    } kTimer = {this, tCompile, bCount};
    if (!m_kCompiler.Compile(glsl, bPixel, pName, kSpirv, kLog))
    {
        static std::atomic<int> s_iFails{0};
        int nFail = s_iFails.fetch_add(1, std::memory_order_relaxed);
        if (nFail < 20)
        {
            Log("Vulkan: shader compile failed (%s): %s", pName, kLog.c_str());
            char acPath[64];
            sprintf(acPath, "VkShaderFail_%d.glsl", nFail + 1);
            FILE* f = fopen(acPath, "w");
            if (f)
            {
                fputs(glsl.c_str(), f);
                fclose(f);
            }
        }
        return false;
    }
    VkShaderModuleCreateInfo kInfo = {VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
    kInfo.codeSize = kSpirv.size() * 4;
    kInfo.pCode = kSpirv.data();
    VkResult r = vkCreateShaderModule(m_hDevice, &kInfo, 0, &kOut.module);
    if (r != VK_SUCCESS)
    {
        ReportVkError("vkCreateShaderModule", r, __FILE__, __LINE__);
        return false;
    }
    kOut.hash = HashBytes(glsl.data(), glsl.size());
    kOut.moduleNoClip = VK_NULL_HANDLE;
    std::string kNoClip = glsl;
    std::vector<uint32_t> kSpirvNoClip;
    std::string kLogNoClip;
    if (!bPixel && StripClip(kNoClip) && m_kCompiler.Compile(kNoClip, false, pName, kSpirvNoClip, kLogNoClip))
    {
        VkShaderModuleCreateInfo kInfo2 = {VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
        kInfo2.codeSize = kSpirvNoClip.size() * 4;
        kInfo2.pCode = kSpirvNoClip.data();
        if (vkCreateShaderModule(m_hDevice, &kInfo2, 0, &kOut.moduleNoClip) != VK_SUCCESS)
            kOut.moduleNoClip = VK_NULL_HANDLE;
        std::lock_guard<std::mutex> kLock(m_kModuleMapMutex);
        if (kOut.moduleNoClip)
        {
            m_kNoClipOf[kOut.module] = kOut.moduleNoClip;
            m_kNoClipSrc[kOut.moduleNoClip] = kNoClip;
            m_kNoClipSerial[kOut.moduleNoClip] = ++m_uiNoClipSerial;
        }
    }
    if (bPixel)
    {
        kOut.psInMask = (uint16_t)PsInputs(glsl);
        std::lock_guard<std::mutex> kLock(m_kModuleMapMutex);
        m_kPsInMask[kOut.module] = kOut.psInMask;
    }
    return true;
}

// Translation and compilation run on the shader workers; the first draw that needs the shader waits for it (or
// builds it itself if no worker has started it). A shader that fails to build draws nothing.
void VulkanDevice::BuildShader(ShaderModule& m, bool bCount)
{
    const std::vector<DWORD>& kCode = *m.code;
    std::string kGlsl, kError;
    DxsoOptions kOpt;
    DxsoShaderInfo kInfo;
    if (!TranslateDxso((const uint32_t*)kCode.data(), kCode.size(), kOpt, kGlsl, kInfo, kError))
    {
        Log("Vulkan: shader translation failed: %s", kError.c_str());
        return;
    }
    char acName[48];
    sprintf(acName, "%s_%016llx", m.pixel ? "ps" : "vs", (unsigned long long)HashBytes(kCode.data(), kCode.size() * 4));
    m.info = kInfo;
    if (CompileModule(kGlsl, m.pixel, acName, m, bCount))
    {
        PrecompileShaderLibrary(m.module, m.pixel);
        PrecompileShaderLibrary(m.moduleNoClip, false);  // what draws use with clip planes off
        RegisterModule(m, true);
    }
}

void VulkanDevice::QueueShader(ShaderModule& m)
{
    std::unique_lock<std::mutex> kLock(m_kShaderJobMutex);
    if (!m_bShaderJobsStop && !m_kShaderThreads.empty())
    {
        m.state.store(ShaderModule::kQueued, std::memory_order_release);
        m_kShaderJobs.push_back(&m);
        kLock.unlock();
        m_kShaderJobCv.notify_one();
        return;
    }
    m.state.store(ShaderModule::kBuilding, std::memory_order_release);
    kLock.unlock();
    BuildShader(m, true);
    kLock.lock();
    m.state.store(ShaderModule::kReady, std::memory_order_release);
    m_kShaderDoneCv.notify_all();
}

void VulkanDevice::WaitShader(ShaderModule& m, bool bCancel)
{
    if (m.state.load(std::memory_order_acquire) == ShaderModule::kReady)
        return;
    std::unique_lock<std::mutex> kLock(m_kShaderJobMutex);
    if (m.state.load(std::memory_order_acquire) == ShaderModule::kQueued)
    {
        auto it = std::find(m_kShaderJobs.begin(), m_kShaderJobs.end(), &m);
        if (it != m_kShaderJobs.end())
            m_kShaderJobs.erase(it);
        if (bCancel)
        {
            m.state.store(ShaderModule::kReady, std::memory_order_release);
            m_kShaderDoneCv.notify_all();
            return;
        }
        m.state.store(ShaderModule::kBuilding, std::memory_order_release);
        kLock.unlock();
        BuildShader(m, true);
        kLock.lock();
        m.state.store(ShaderModule::kReady, std::memory_order_release);
        m_kShaderDoneCv.notify_all();
        return;
    }
    m_kShaderDoneCv.wait(kLock, [&] { return m.state.load(std::memory_order_acquire) == ShaderModule::kReady; });
}

void VulkanDevice::StartShaderWorkers()
{
    unsigned n = std::thread::hardware_concurrency();
    n = n > 2 ? n - 1 : 1;
    if (n > 8)
        n = 8;
    for (unsigned i = 0; i < n; i++)
        m_kShaderThreads.emplace_back([this] {
            SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
            std::unique_lock<std::mutex> kLock(m_kShaderJobMutex);
            for (;;)
            {
                m_kShaderJobCv.wait(
                    kLock, [this] { return m_bShaderJobsStop || !m_kShaderJobs.empty() || !m_kTrimJobs.empty(); });
                if (m_bShaderJobsStop)
                    return;
                if (m_kShaderJobs.empty())  // shaders first: draws wait for them, not for trimmed variants
                {
                    auto kKey = m_kTrimJobs.front();
                    m_kTrimJobs.pop_front();
                    kLock.unlock();
                    TrimmedOf(kKey.first, kKey.second);  // a no-clip module gone meanwhile has no source: nothing built
                    {
                        std::lock_guard<std::mutex> kMapLock(m_kModuleMapMutex);
                        m_kTrimPending.erase(kKey);
                    }
                    m_aTrimGen++;  // the draw-thread caches pick it up
                    kLock.lock();
                    continue;
                }
                ShaderModule* m = m_kShaderJobs.front();
                m_kShaderJobs.pop_front();
                m->state.store(ShaderModule::kBuilding, std::memory_order_release);
                kLock.unlock();
                BuildShader(*m, false);
                kLock.lock();
                m->state.store(ShaderModule::kReady, std::memory_order_release);
                m_kShaderDoneCv.notify_all();
            }
        });
}

void VulkanDevice::StopShaderWorkers()
{
    {
        std::lock_guard<std::mutex> kLock(m_kShaderJobMutex);
        m_bShaderJobsStop = true;
        m_kTrimJobs.clear();
        while (!m_kShaderJobs.empty())
        {
            ShaderModule* m = m_kShaderJobs.front();
            m_kShaderJobs.pop_front();
            m->state.store(ShaderModule::kReady, std::memory_order_release);
        }
    }
    m_kShaderJobCv.notify_all();
    m_kShaderDoneCv.notify_all();
    for (std::thread& t : m_kShaderThreads)
        t.join();
    m_kShaderThreads.clear();
}

template <class T>
static HRESULT CreateDxsoShader(VulkanDevice* d, const DWORD* pFunction, bool bPixel, T** pp)
{
    if (!pFunction || !pp)
        return D3DERR_INVALIDCALL;
    size_t n = DxsoLength((const uint32_t*)pFunction, 1 << 20);
    if (!n)
        return D3DERR_INVALIDCALL;
    T* p = new T();
    p->m_pDevice = d;
    d->AddRef();  // like D3D9 resources, shaders keep their device alive
    p->m_kCode.assign(pFunction, pFunction + n);
    p->m_kModule.code = &p->m_kCode;
    p->m_kModule.owner = p;
    p->m_kModule.ownerTryAddRef = [](Unknown* u) { return static_cast<T*>(u)->TryAddRef(); };
    p->m_kModule.pixel = bPixel;
    d->Track(p);
    d->QueueShader(p->m_kModule);
    *pp = p;
    return D3D_OK;
}

HRESULT VulkanDevice::CreateVertexShader(const DWORD* pFunction, VertexShader** pp)
{
    VkVertexShaderObj* p = 0;
    HRESULT hr = CreateDxsoShader(this, pFunction, false, &p);
    *pp = p;
    return hr;
}

HRESULT VulkanDevice::CreatePixelShader(const DWORD* pFunction, PixelShader** pp)
{
    VkPixelShaderObj* p = 0;
    HRESULT hr = CreateDxsoShader(this, pFunction, true, &p);
    *pp = p;
    return hr;
}

static void DestroyModule(VulkanDevice* d, ShaderModule& m)
{
    if (!m.module)
        return;
    VkShaderModule h = m.module;
    VkDevice hDev = d->m_hDevice;
    if (VkShaderModule hNoClip = m.moduleNoClip)
    {
        {
            std::lock_guard<std::mutex> kLock(d->m_kModuleMapMutex);
            d->m_kNoClipOf.erase(h);
        }
        d->Emit([d, hNoClip, hDev]() {
            d->DropTrimmed(hNoClip);
            d->PurgeModule(hNoClip);
            vkDestroyShaderModule(hDev, hNoClip, 0);
        });
        m.moduleNoClip = VK_NULL_HANDLE;
    }
    if (m.pixel)
    {
        std::lock_guard<std::mutex> kLock(d->m_kModuleMapMutex);
        d->m_kPsInMask.erase(h);
    }
    // Purge pipelines cached by this handle, then destroy the module, on the worker in stream order (handles get reused).
    d->Emit([d, h, hDev]() {
        d->PurgeModule(h);
        vkDestroyShaderModule(hDev, h, 0);
    });
    m.module = VK_NULL_HANDLE;
}

template <class T>
static void ShutdownShaderObj(T* s)
{
    if (VulkanDevice* d = s->m_pDevice)
    {
        d->Untrack(s);
        d->WaitShader(s->m_kModule, true);
        d->RegisterModule(s->m_kModule, false);
        DestroyModule(d, s->m_kModule);
        s->m_pDevice = nullptr;
        d->Release();
    }
}

VkVertexShaderObj::~VkVertexShaderObj()
{
    ShutdownShaderObj(this);
}

VkPixelShaderObj::~VkPixelShaderObj()
{
    ShutdownShaderObj(this);
}

HRESULT VkVertexShaderObj::GetFunction(void* pData, UINT* pSize)
{
    if (!pSize)
        return D3DERR_INVALIDCALL;
    if (pData)
        memcpy(pData, m_kCode.data(), std::min<size_t>(*pSize, m_kCode.size() * 4));
    *pSize = (UINT)m_kCode.size() * 4;
    return D3D_OK;
}

HRESULT VkPixelShaderObj::GetFunction(void* pData, UINT* pSize)
{
    if (!pSize)
        return D3DERR_INVALIDCALL;
    if (pData)
        memcpy(pData, m_kCode.data(), std::min<size_t>(*pSize, m_kCode.size() * 4));
    *pSize = (UINT)m_kCode.size() * 4;
    return D3D_OK;
}

// ---- queries: answered immediately (occlusion: "visible") ---------------------------------------------------------

DWORD VkQueryObj::GetDataSize()
{
    switch (m_eType)
    {
    case D3DQUERYTYPE_EVENT:
        return sizeof(BOOL);
    case D3DQUERYTYPE_OCCLUSION:
        return sizeof(DWORD);
    default:
        return 0;
    }
}

VkQueryObj::~VkQueryObj()
{
    VulkanDevice* d = m_pDevice;
    if (!d)
        return;
    d->Untrack(this);
    if (!m_kSlots.empty())
    {
        std::vector<uint32_t> kSlots;
        kSlots.swap(m_kSlots);
        uint64_t uiSerial = m_uiLastSerial;
        d->Emit([d, kSlots, uiSerial]() mutable { d->ReleaseQuerySlots(kSlots, uiSerial); });
    }
    m_pDevice = nullptr;
    d->Release();
}

HRESULT VkQueryObj::Issue(DWORD dwIssueFlags)
{
    if (m_eType != D3DQUERYTYPE_OCCLUSION)
        return D3D_OK;
    VulkanDevice* d = m_pDevice;
    CsRef<Unknown> kRef(this);
    if (dwIssueFlags & D3DISSUE_BEGIN)
    {
        uint32_t uiGen = ++m_uiApiGen;
        m_bFlushRequested = false;
        d->Emit([d, kRef, uiGen]() { d->W_QueryBegin((VkQueryObj*)kRef.p, uiGen); });
    }
    else if (dwIssueFlags & D3DISSUE_END)
    {
        uint32_t uiGen = m_uiApiGen;
        d->Emit([d, kRef, uiGen]() { d->W_QueryEnd((VkQueryObj*)kRef.p, uiGen); });
    }
    return D3D_OK;
}

HRESULT VkQueryObj::GetData(void* pData, DWORD dwSize, DWORD dwFlags)
{
    if (m_eType == D3DQUERYTYPE_EVENT)
    {
        if (pData && dwSize >= sizeof(BOOL))
            *(BOOL*)pData = TRUE;
        return S_OK;
    }
    VulkanDevice* d = m_pDevice;
    bool bEnded = m_uiApiGen && m_aEndGen.load() == m_uiApiGen;
    uint64_t uiSerial = bEnded ? m_aEndSerial.load() : 0;
    if (!bEnded || (uiSerial > d->m_aCompletedSerial.load() && uiSerial > d->GfxCompleted()))
    {
        if (dwFlags & D3DGETDATA_FLUSH)
        {
            // The engine spins on FLUSH: as D3D9, submit what holds the query (no wait; the spin polls the timeline).
            if (bEnded && !m_bFlushRequested && uiSerial > d->m_aSubmittedSerial.load())
            {
                m_bFlushRequested = true;
                d->Emit([d, uiSerial]() {
                    if (uiSerial > d->m_aSubmittedSerial.load())
                        d->Submit(false, VK_NULL_HANDLE);
                });
            }
            d->FlushChunk();
        }
        return S_FALSE;
    }
    if (!m_uiApiGen)
        return D3DERR_INVALIDCALL;
    uint64_t uiSum = 0;
    if (m_bOverflow)
        uiSum = 0xFFFFFFFF;
    else
        for (uint32_t uiSlot : m_kSlots)
        {
            uint64_t v = 0;
            if (vkGetQueryPoolResults(d->m_hDevice, d->m_hOcclusionPool, uiSlot, 1, sizeof(v), &v, sizeof(v),
                                      VK_QUERY_RESULT_64_BIT | VK_QUERY_RESULT_WAIT_BIT) == VK_SUCCESS)
                uiSum += v;
        }
    if (pData && dwSize >= sizeof(DWORD))
        *(DWORD*)pData = (DWORD)std::min<uint64_t>(uiSum, 0xFFFFFFFF);
    return S_OK;
}

void VulkanDevice::ReleaseQuerySlots(std::vector<uint32_t>& kSlots, uint64_t uiSerial)
{
    for (uint32_t s : kSlots)
        m_kReclaimQuerySlots.push_back({uiSerial, s});
    kSlots.clear();
}

void VulkanDevice::BeginQuerySegment(VkQueryObj* q)
{
    if (m_kFreeQuerySlots.empty())
    {
        // Slots come back once the submission that last used them has completed.
        size_t n = 0;
        for (auto& r : m_kReclaimQuerySlots)
            if (r.first <= m_uiCompleted)
                m_kFreeQuerySlots.push_back(r.second);
            else
                m_kReclaimQuerySlots[n++] = r;
        m_kReclaimQuerySlots.resize(n);
    }
    if (m_kFreeQuerySlots.empty())
    {
        q->m_bOverflow = true;  // no slot: report it visible
        return;
    }
    uint32_t uiSlot = m_kFreeQuerySlots.back();
    m_kFreeQuerySlots.pop_back();
    // The reset goes in the upload command buffer, which runs before this frame's main one.
    vkCmdResetQueryPool(UploadCmd(), m_hOcclusionPool, uiSlot, 1);
    vkCmdBeginQuery(Frame().main, m_hOcclusionPool, uiSlot, m_bPreciseOcclusion ? VK_QUERY_CONTROL_PRECISE_BIT : 0);
    q->m_kSlots.push_back(uiSlot);
    q->m_bOpenSegment = true;
    q->m_uiLastSerial = m_uiSerial;
}

void VulkanDevice::W_QueryBegin(VkQueryObj* q, uint32_t uiGen)
{
    (void)uiGen;
    if (std::find(m_kActiveQueries.begin(), m_kActiveQueries.end(), q) != m_kActiveQueries.end())
        W_QueryEnd(q, 0);  // begun twice: D3D9 restarts it
    ReleaseQuerySlots(q->m_kSlots, q->m_uiLastSerial);
    q->m_bOverflow = false;
    q->AddRef();
    m_kActiveQueries.push_back(q);
    if (m_bInRendering)
        BeginQuerySegment(q);
}

void VulkanDevice::W_QueryEnd(VkQueryObj* q, uint32_t uiGen)
{
    auto it = std::find(m_kActiveQueries.begin(), m_kActiveQueries.end(), q);
    if (it == m_kActiveQueries.end())
        return;
    if (q->m_bOpenSegment)
    {
        vkCmdEndQuery(Frame().main, m_hOcclusionPool, q->m_kSlots.back());
        q->m_bOpenSegment = false;
    }
    m_kActiveQueries.erase(it);
    q->m_aEndSerial = q->m_kSlots.empty() ? 1 : m_uiSerial;  // no draws: complete at once (zero samples)
    if (uiGen)
        q->m_aEndGen = uiGen;
    q->Release();
}

HRESULT VulkanDevice::CreateQuery(D3DQUERYTYPE Type, Query** pp)
{
    if (Type != D3DQUERYTYPE_EVENT && Type != D3DQUERYTYPE_OCCLUSION)
        return D3DERR_NOTAVAILABLE;
    if (!pp)
        return D3D_OK;  // support check
    VkQueryObj* p = new VkQueryObj();
    p->m_pDevice = this;
    AddRef();  // like D3D9 resources, queries keep their device alive (the renderer frees its last ones after the device)
    p->m_eType = Type;
    Track(p);
    *pp = p;
    return D3D_OK;
}

template <class T>
static void SwapErase(std::vector<T*>& kVec, T* p)
{
    auto it = std::find(kVec.begin(), kVec.end(), p);
    if (it != kVec.end())
    {
        *it = kVec.back();
        kVec.pop_back();
    }
}

void VulkanDevice::Untrack(TexStorage* p)
{
    std::lock_guard<std::mutex> kLock(m_kLiveMutex);
    SwapErase(m_kLiveTex, p);
}

void VulkanDevice::Untrack(VkBufferObj* p)
{
    std::lock_guard<std::mutex> kLock(m_kLiveMutex);
    SwapErase(m_kLiveBuffers, p);
}

void VulkanDevice::Track(VkVertexShaderObj* p)
{
    std::lock_guard<std::mutex> kLock(m_kLiveMutex);
    m_kLiveVShaders.push_back(p);
}

void VulkanDevice::Track(VkPixelShaderObj* p)
{
    std::lock_guard<std::mutex> kLock(m_kLiveMutex);
    m_kLivePShaders.push_back(p);
}

void VulkanDevice::Track(VkQueryObj* p)
{
    std::lock_guard<std::mutex> kLock(m_kLiveMutex);
    m_kLiveQueries.push_back(p);
}

void VulkanDevice::Untrack(VkVertexShaderObj* p)
{
    std::lock_guard<std::mutex> kLock(m_kLiveMutex);
    SwapErase(m_kLiveVShaders, p);
}

void VulkanDevice::Untrack(VkPixelShaderObj* p)
{
    std::lock_guard<std::mutex> kLock(m_kLiveMutex);
    SwapErase(m_kLivePShaders, p);
}

void VulkanDevice::Untrack(VkQueryObj* p)
{
    std::lock_guard<std::mutex> kLock(m_kLiveMutex);
    SwapErase(m_kLiveQueries, p);
}

}  // namespace vk
}  // namespace rhi
