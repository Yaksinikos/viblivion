// Vulkan RHI backend: device creation, command submission, swapchain/present, render targets, clears and the
// plain state setters. Resources are in VkResources.cpp, draws in VkDraw.cpp.
#define VMA_IMPLEMENTATION
#include "RHI/Vulkan/VkDevice.h"
#include "RHI/Vulkan/VkBaseline.h"
#include "RHI/Vulkan/VkPlatform.h"

#include <vulkan/vulkan_beta.h>  // VK_KHR_portability_subset
#include <psapi.h>

#include <stdio.h>
#include <stdlib.h>
#include <algorithm>

namespace rhi
{
namespace vk
{
// Totals for rhi::TakeFrameStats, summed at Present.
std::atomic<int64_t> g_aStatFence{0}, g_aStatPresent{0};
std::atomic<uint32_t> g_aStatFrames{0}, g_aStatDraws{0}, g_aStatPipelines{0};
std::atomic<uint64_t> g_aStatDeviceBytes{0};
std::atomic<const char*> g_pWorkerStage{"idle"};
std::atomic<int64_t> g_aStatGpuUs{0};
std::atomic<uint32_t> g_aStatPasses{0}, g_aStatTransitions{0};
std::atomic<uint64_t> g_aTotalPresents{0};
std::atomic<int64_t> g_aTotalFenceTicks{0};
std::atomic<uint32_t> g_aStatGpuFrames{0};
std::atomic<int64_t> g_aStatWorkerWall{0}, g_aStatWorkerIdle{0}, g_aStatMainThrottle{0}, g_aStatAcquire{0};
std::atomic<uint64_t> g_aStatWorkerCpuNs{0}, g_aStatMainCpuNs{0}, g_aStatQueueDepth{0};

static const VkDeviceSize kRingSlack = 8192;  // >= the largest dynamic uniform range

VulkanDevice* g_pVkDevice;
std::atomic<int> g_aDeviceDeletes;

VulkanDevice::VulkanDevice(VulkanInstance* pInstance) : m_pInstance(pInstance)
{
    m_pInstance->AddRef();
    m_hInstance = pInstance->m_hInstance;
    m_hPhysical = pInstance->m_hPhysical;
    m_kProps = pInstance->m_kProps;
    memset(&m_kParams, 0, sizeof(m_kParams));
    for (uint32_t i = 0; i < 256; i++)
    {
        uint16_t v = (uint16_t)(i * 257);
        m_kGammaRamp.red[i] = m_kGammaRamp.green[i] = m_kGammaRamp.blue[i] = v;
        m_afGammaLut[i][0] = m_afGammaLut[i][1] = m_afGammaLut[i][2] = (float)i / 255.0f;
        m_afGammaLut[i][3] = 1.0f;
    }
}

ULONG VulkanDevice::Release()
{
    LONG l = InterlockedDecrement(&m_lRef);
    if (l <= 1)
    {
        void* apFrames[8] = {};
        USHORT n = RtlCaptureStackBackTrace(1, 8, apFrames, 0);
        char ac[512];
        int o = sprintf(ac, "Vulkan: device Release -> %ld from", (long)l);
        for (USHORT i = 0; i < n; i++)
            o += sprintf(ac + o, " %p", apFrames[i]);
        Log("%s (image base %p)", ac, GetModuleHandleA(0));
    }
    if (!l && !m_bDestroying.load(std::memory_order_acquire))
    {
        if ((m_bCS && ThreadKey() == m_uWorkerKey) ||
            (m_kPrewarm.joinable() && std::this_thread::get_id() == m_kPrewarm.get_id()))
        {
            VulkanDevice* p = this;
            g_aDeviceDeletes++;   // ShutdownForExit waits for it
            std::thread([p]() {
                delete p;
                g_aDeviceDeletes--;
            }).detach();
        }
        else
            delete this;
    }
    return (ULONG)l;
}

VulkanDevice::~VulkanDevice()
{
    m_bDestroying.store(true, std::memory_order_release);
    if (g_pActiveDevice == this)
        g_pActiveDevice = 0;
    if (g_pVkDevice == this)
        g_pVkDevice = 0;
    StopPrewarm();
    StopWorker();
    StopShaderWorkers();
    StopPipelineWorker();
    if (m_hDevice)
        ApiReset();
    if (m_hDevice)
    {
        vkDeviceWaitIdle(m_hDevice);
        for (int i = 0; i < kMaxRenderTargets; i++)
            if (m_apRT[i])
                m_apRT[i]->Release();
        if (m_pDS)
            m_pDS->Release();
        for (BaseTexture*& p : m_apTextures)
            if (p)
            {
                p->Release();
                p = 0;
            }
        for (Stream& s : m_akStreams)
            if (s.vb)
                s.vb->Release();
        if (m_pIB)
            m_pIB->Release();
        if (m_pDecl)
            m_pDecl->Release();
        if (m_pVS)
            m_pVS->Release();
        if (m_pPS)
            m_pPS->Release();
        for (auto& kv : m_kFVFDecls)
            kv.second->Release();
        if (m_bBackBufferSingle)
            SwapBackBufferSamples();
        if (m_pBackBuffer)
            m_pBackBuffer->Release();
        if (m_pAutoDepth)
            m_pAutoDepth->Release();
        if (m_pBackBuffer1x)
            m_pBackBuffer1x->Release();
        if (m_pAutoDepth1x)
            m_pAutoDepth1x->Release();
        for (FrameSlot& f : m_akFrames)
        {
            for (auto& fn : f.deferred)
                fn();
            f.deferred.clear();
        }
        {
            std::lock_guard<std::mutex> kLock(m_kGraveyardMutex);
            for (auto& kv : m_kGraveyard)
                kv.second();
            m_kGraveyard.clear();
        }
        DestroyDrawResources();
        // Resources the engine still holds: free their GPU objects now and detach them from the device.
        while (!m_kLiveTex.empty())
        {
            TexStorage* s = m_kLiveTex.back();
            m_kLiveTex.pop_back();
            for (VkImageView& v : s->attachmentViews)
                if (v)
                    vkDestroyImageView(m_hDevice, v, 0);
            s->attachmentViews.assign(s->attachmentViews.size(), VK_NULL_HANDLE);
            if (s->hasImage)
            {
                if (s->img.sampledView)
                    vkDestroyImageView(m_hDevice, s->img.sampledView, 0);
                vmaDestroyImage(m_hAllocator, s->img.image, s->img.alloc);
                s->img = GpuImage();
                s->hasImage = false;
            }
            s->device = 0;
        }
        while (!m_kLiveBuffers.empty())
        {
            VkBufferObj* b = m_kLiveBuffers.back();
            m_kLiveBuffers.pop_back();
            b->m_kRetired.push_back({b->m_kCurrent, 0});
            for (VkBufferObj::Retired& g : b->m_kRetired)
                if (g.buf.buffer)
                    vmaDestroyBuffer(m_hAllocator, g.buf.buffer, g.buf.alloc);
            b->m_kRetired.clear();
            b->m_aRetiredCount.store(0, std::memory_order_relaxed);
            b->m_kCurrent = b->m_kWorkerCurrent = GpuBuffer();
            b->m_pDevice = 0;
        }
        {
            std::lock_guard<std::mutex> kLock(m_kLiveMutex);
            auto DetachShaders = [&](auto& kVec) {
                while (!kVec.empty())
                {
                    auto* s = kVec.back();
                    kVec.pop_back();
                    if (s->m_kModule.module)
                        vkDestroyShaderModule(m_hDevice, s->m_kModule.module, 0);
                    s->m_kModule.module = VK_NULL_HANDLE;
                    s->m_kModule.owner = nullptr;
                    s->m_kModule.ownerTryAddRef = nullptr;
                    s->m_pDevice = nullptr;
                }
            };
            DetachShaders(m_kLiveVShaders);
            DetachShaders(m_kLivePShaders);
            while (!m_kLiveQueries.empty())
            {
                VkQueryObj* q = m_kLiveQueries.back();
                m_kLiveQueries.pop_back();
                q->m_kSlots.clear();
                q->m_pDevice = nullptr;
            }
        }
        {
            std::lock_guard<std::mutex> kMapLock(m_kModuleMapMutex);
            m_kModuleByHash.clear();
        }
        for (FrameSlot& f : m_akFrames)
        {
            for (auto& fn : f.deferred)
                fn();
            f.deferred.clear();
        }
        {
            std::lock_guard<std::mutex> kLock(m_kGraveyardMutex);
            for (auto& kv : m_kGraveyard)
                kv.second();
            m_kGraveyard.clear();
        }
        DestroySwapchain();
        for (FrameSlot& f : m_akFrames)
        {
            for (GpuBuffer& b : f.overflow)
                DestroyBuffer(b);
            DestroyBuffer(f.ring);
            vkDestroyCommandPool(m_hDevice, f.pool, 0);
            vkDestroyFence(m_hDevice, f.fence, 0);
            vkDestroySemaphore(m_hDevice, f.acquire, 0);
        }
        ProfShutdown();
        for (StagingBlock& b : m_kStaging)
            DestroyBuffer(b.buf);
        for (XferBatch& b : m_akXfer)
            vkDestroyCommandPool(m_hDevice, b.pool, 0);
        vkDestroySemaphore(m_hDevice, m_hXferTimeline, 0);
        vkDestroySemaphore(m_hDevice, m_hGfxTimeline, 0);
        if (m_hAllocator)
            vmaDestroyAllocator(m_hAllocator);
        vkDestroyDevice(m_hDevice, 0);
    }
    if (m_hSurface)
        vkDestroySurfaceKHR(m_hInstance, m_hSurface, 0);
    m_pInstance->Release();
}

bool VulkanDevice::Init(HWND hFocusWindow, D3DPRESENT_PARAMETERS* pParams, std::string& error)
{
    m_kParams = *pParams;
    m_kMutex.m_dwRenderThread = GetCurrentThreadId();
    m_dwRenderThread = GetCurrentThreadId();
    m_uRenderKey = ThreadKey();
    m_hWnd = pParams->hDeviceWindow ? pParams->hDeviceWindow : hFocusWindow;
    Log("Vulkan: device window %p", (void*)m_hWnd);
    if (!m_kParams.Windowed)
        platform::MakeFullscreenWindow(m_hWnd);
    if (!m_kParams.BackBufferWidth || !m_kParams.BackBufferHeight)
    {
        uint32_t w = 640, h = 480;
        platform::GetWindowClientSize(m_hWnd, w, h);
        m_kParams.BackBufferWidth = w;
        m_kParams.BackBufferHeight = h;
    }
    if (m_kParams.BackBufferFormat == D3DFMT_UNKNOWN)
        m_kParams.BackBufferFormat = D3DFMT_X8R8G8B8;
    *pParams = m_kParams;

    VkResult r = platform::CreateSurface(m_hInstance, m_hWnd, &m_hSurface);
    if (r != VK_SUCCESS)
    {
        error = std::string("surface: ") + VkResultName(r);
        return false;
    }

    // Queue family: graphics + present.
    uint32_t uiCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(m_hPhysical, &uiCount, 0);
    std::vector<VkQueueFamilyProperties> kFamilies(uiCount);
    vkGetPhysicalDeviceQueueFamilyProperties(m_hPhysical, &uiCount, kFamilies.data());
    m_uiQueueFamily = ~0u;
    for (uint32_t i = 0; i < uiCount; i++)
    {
        VkBool32 bPresent = VK_FALSE;
        vkGetPhysicalDeviceSurfaceSupportKHR(m_hPhysical, i, m_hSurface, &bPresent);
        if ((kFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) && bPresent)
        {
            m_uiQueueFamily = i;
            break;
        }
    }
    if (m_uiQueueFamily == ~0u)
    {
        error = "no graphics+present queue";
        return false;
    }

    // Features: Vulkan 1.2 core plus extensions (VkBaseline.h).
    const baseline::Support kCore = baseline::Query(m_hPhysical);
    VkPhysicalDeviceVulkan12Features k12 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES};
    VkPhysicalDeviceFeatures2 kF2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
    kF2.pNext = &k12;
    vkGetPhysicalDeviceFeatures2(m_hPhysical, &kF2);
    if (!kCore.bOk || !k12.timelineSemaphore)
    {
        error = "missing: " + kCore.kMissing + (k12.timelineSemaphore ? "" : "timelineSemaphore");
        return false;
    }
    baseline::Enable kCoreEnable;
    VkPhysicalDeviceVulkan12Features e12 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES};
    e12.timelineSemaphore = VK_TRUE;
    e12.pNext = baseline::Chain(kCoreEnable, kCore, 0);
    VkPhysicalDeviceFeatures2 eF2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
    eF2.pNext = &e12;
    const VkPhysicalDeviceFeatures& a = kF2.features;
    VkPhysicalDeviceFeatures& f = eF2.features;
    f.samplerAnisotropy = a.samplerAnisotropy;
    m_bSamplerAnisotropy = a.samplerAnisotropy != VK_FALSE;
    m_bFillModeNonSolid = a.fillModeNonSolid != VK_FALSE;
    m_bIndependentBlend = a.independentBlend != VK_FALSE;
    f.shaderClipDistance = a.shaderClipDistance;
    f.fillModeNonSolid = a.fillModeNonSolid;
    f.depthBiasClamp = a.depthBiasClamp;
    f.textureCompressionBC = a.textureCompressionBC;
    f.independentBlend = a.independentBlend;
    f.depthClamp = a.depthClamp;
    f.largePoints = a.largePoints;
    f.occlusionQueryPrecise = a.occlusionQueryPrecise;  // D3D9 occlusion queries return sample counts
    m_bPreciseOcclusion = a.occlusionQueryPrecise != VK_FALSE;
    f.wideLines = a.wideLines;
    f.shaderStorageImageWriteWithoutFormat = a.shaderStorageImageWriteWithoutFormat;
    if (!a.shaderClipDistance)
    {
        error = "shaderClipDistance missing";
        return false;
    }
    m_bBC = a.textureCompressionBC != VK_FALSE;
    if (!m_bBC)
        Log("Vulkan: no BCn texture support; DXT textures need a transcode (not implemented)");
    m_kLimits = GetConfiguredLimits();
    if (m_kLimits.uploadRingMB)
        m_uiRingSize = (VkDeviceSize)m_kLimits.uploadRingMB << 20;

    // Upload queue: a transfer-only family (copy engine), else a second queue of the graphics family, else the
    // graphics queue itself (one queue family: Mali, lavapipe, some MoltenVK devices; iRHIUploadQueue=1 forces it).
    m_uiXferFamily = m_uiQueueFamily;
    uint32_t uiXferIndex = 0;
    m_bXfer = m_kLimits.uploadQueue != 2;
    if (m_bXfer && m_kLimits.uploadQueue != 1)
    {
        for (uint32_t i = 0; i < uiCount; i++)
        {
            const VkQueueFamilyProperties& q = kFamilies[i];
            if (i != m_uiQueueFamily && (q.queueFlags & VK_QUEUE_TRANSFER_BIT) &&
                !(q.queueFlags & (VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT)) && q.queueCount &&
                q.minImageTransferGranularity.width == 1 && q.minImageTransferGranularity.height == 1 &&
                q.minImageTransferGranularity.depth == 1)
            {
                m_uiXferFamily = i;
                break;
            }
        }
        if (m_uiXferFamily == m_uiQueueFamily && kFamilies[m_uiQueueFamily].queueCount > 1)
            uiXferIndex = 1;
    }
    m_bXferOwnership = m_uiXferFamily != m_uiQueueFamily;
    float afPriority[2] = {1.0f, 0.5f};
    VkDeviceQueueCreateInfo akQueues[2] = {{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO}, {VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO}};
    VkDeviceQueueCreateInfo& kQueue = akQueues[0];
    kQueue.queueFamilyIndex = m_uiQueueFamily;
    kQueue.queueCount = 1 + uiXferIndex;
    kQueue.pQueuePriorities = afPriority;
    akQueues[1].queueFamilyIndex = m_uiXferFamily;
    akQueues[1].queueCount = 1;
    akQueues[1].pQueuePriorities = afPriority + 1;
    std::vector<const char*> kExt = {VK_KHR_SWAPCHAIN_EXTENSION_NAME, VK_KHR_PUSH_DESCRIPTOR_EXTENSION_NAME};
    kExt.insert(kExt.end(), kCore.kExtensions.begin(), kCore.kExtensions.end());
    // Graphics pipeline libraries: shaders compile when the engine creates them, draws only link.
    uint32_t uiExtCount = 0;
    vkEnumerateDeviceExtensionProperties(m_hPhysical, 0, &uiExtCount, 0);
    std::vector<VkExtensionProperties> kDevExt(uiExtCount);
    vkEnumerateDeviceExtensionProperties(m_hPhysical, 0, &uiExtCount, kDevExt.data());
    bool bHasGPL = false, bHasLib = false, bHasSwapchain = false, bHasPush = false, bPortability = false;
    bool bHasPriority = false, bHasPageable = false;
    for (const VkExtensionProperties& e : kDevExt)
    {
        bHasGPL |= !strcmp(e.extensionName, VK_EXT_GRAPHICS_PIPELINE_LIBRARY_EXTENSION_NAME);
        bHasLib |= !strcmp(e.extensionName, VK_KHR_PIPELINE_LIBRARY_EXTENSION_NAME);
        bHasSwapchain |= !strcmp(e.extensionName, VK_KHR_SWAPCHAIN_EXTENSION_NAME);
        bHasPush |= !strcmp(e.extensionName, VK_KHR_PUSH_DESCRIPTOR_EXTENSION_NAME);
        bPortability |= !strcmp(e.extensionName, VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME);
        bHasPriority |= !strcmp(e.extensionName, VK_EXT_MEMORY_PRIORITY_EXTENSION_NAME);
        bHasPageable |= !strcmp(e.extensionName, VK_EXT_PAGEABLE_DEVICE_LOCAL_MEMORY_EXTENSION_NAME);
    }
    if (!bHasSwapchain || !bHasPush)
    {
        error = !bHasSwapchain ? "VK_KHR_swapchain missing" : "VK_KHR_push_descriptor missing";
        return false;
    }
    {
        // Set 0 pushes 16 pixel + 4 vertex samplers; set 1 holds four dynamic uniform buffers.
        // NVK keeps ZCull only for depth images that are never transfer destinations, so there depth isn't copied.
        VkPhysicalDeviceDriverProperties kDriver = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DRIVER_PROPERTIES};
        VkPhysicalDevicePushDescriptorPropertiesKHR kPush = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PUSH_DESCRIPTOR_PROPERTIES_KHR};
        kPush.pNext = &kDriver;
        VkPhysicalDeviceProperties2 kP2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};
        kP2.pNext = &kPush;
        vkGetPhysicalDeviceProperties2(m_hPhysical, &kP2);
        m_bDepthTransferDst = kDriver.driverID != VK_DRIVER_ID_MESA_NVK;
        const VkPhysicalDeviceLimits& l = kP2.properties.limits;
        if (kPush.maxPushDescriptors < 20 || l.maxBoundDescriptorSets < 2 || l.maxDescriptorSetUniformBuffersDynamic < 4 ||
            l.maxPerStageDescriptorSamplers < 16 || l.maxVertexInputBindings < 17 || l.maxVertexInputAttributes < 16 ||
            l.maxColorAttachments < kMaxRenderTargets || l.maxClipDistances < 6)
        {
            error = "device limits below the minimum (see viblivion_profiles.json)";
            return false;
        }
    }
    // Portability implementations (MoltenVK): the extension must be enabled, and only what it reports is used.
    VkPhysicalDevicePortabilitySubsetFeaturesKHR kPortQuery = {(VkStructureType)1000163000};  // ..._PORTABILITY_SUBSET_FEATURES_KHR (beta enum)
    if (bPortability)
    {
        VkPhysicalDeviceFeatures2 kQ = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
        kQ.pNext = &kPortQuery;
        vkGetPhysicalDeviceFeatures2(m_hPhysical, &kQ);
        kExt.push_back(VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME);
        m_kPortability.present = true;
        m_kPortability.triangleFans = kPortQuery.triangleFans != VK_FALSE;
        m_kPortability.formatSwizzle = kPortQuery.imageViewFormatSwizzle != VK_FALSE;
        m_kPortability.pointPolygons = kPortQuery.pointPolygons != VK_FALSE;
        m_kPortability.mipLodBias = kPortQuery.samplerMipLodBias != VK_FALSE;
        m_kPortability.constantAlpha = kPortQuery.constantAlphaColorBlendFactors != VK_FALSE;
        m_kPortability.beyondStride = kPortQuery.vertexAttributeAccessBeyondStride != VK_FALSE;
        VkPhysicalDevicePortabilitySubsetPropertiesKHR kPortProps = {(VkStructureType)1000163001};  // beta enum
        VkPhysicalDeviceProperties2 kP2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};
        kP2.pNext = &kPortProps;
        vkGetPhysicalDeviceProperties2(m_hPhysical, &kP2);
        uint32_t a = kPortProps.minVertexInputBindingStrideAlignment;
        if (a > 16 && !(a & (a - 1)))
            m_uiStrideAlign = a;
        Log("Vulkan: portability minVertexInputBindingStrideAlignment %u", a);
        Log("Vulkan: portability subset: triangle fans %d, view swizzle %d, point polygons %d, mip LOD bias %d, "
            "constant alpha blend %d, attribute beyond stride %d",
            m_kPortability.triangleFans, m_kPortability.formatSwizzle, m_kPortability.pointPolygons,
            m_kPortability.mipLodBias, m_kPortability.constantAlpha, m_kPortability.beyondStride);
    }
    VkPhysicalDeviceGraphicsPipelineLibraryFeaturesEXT kGplQuery = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GRAPHICS_PIPELINE_LIBRARY_FEATURES_EXT};
    VkPhysicalDeviceFeatures2 kQuery2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
    kQuery2.pNext = &kGplQuery;
    vkGetPhysicalDeviceFeatures2(m_hPhysical, &kQuery2);
    const char* pNoGpl = getenv("VK_RHI_NO_GPL");
    m_bGPL = bHasGPL && bHasLib && kGplQuery.graphicsPipelineLibrary && !(pNoGpl && *pNoGpl == '1');
    VkPhysicalDeviceGraphicsPipelineLibraryFeaturesEXT kGplEnable = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GRAPHICS_PIPELINE_LIBRARY_FEATURES_EXT};
    if (m_bGPL)
    {
        kExt.push_back(VK_KHR_PIPELINE_LIBRARY_EXTENSION_NAME);
        kExt.push_back(VK_EXT_GRAPHICS_PIPELINE_LIBRARY_EXTENSION_NAME);
        kGplEnable.graphicsPipelineLibrary = VK_TRUE;
        kGplEnable.pNext = e12.pNext;
        e12.pNext = &kGplEnable;
    }
    if (bPortability)
    {
        kPortQuery.pNext = e12.pNext;  // enable exactly what is supported
        e12.pNext = &kPortQuery;
    }
    // Memory priorities (render targets stay resident longest) and letting the OS page device memory.
    VkPhysicalDeviceMemoryPriorityFeaturesEXT kPrio = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_PRIORITY_FEATURES_EXT};
    VkPhysicalDevicePageableDeviceLocalMemoryFeaturesEXT kPage = {
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PAGEABLE_DEVICE_LOCAL_MEMORY_FEATURES_EXT};
    {
        VkPhysicalDeviceFeatures2 kQ = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
        kPrio.pNext = &kPage;
        kQ.pNext = &kPrio;
        vkGetPhysicalDeviceFeatures2(m_hPhysical, &kQ);
        m_bMemoryPriority = bHasPriority && kPrio.memoryPriority;
        const char* pNoPage = getenv("VK_RHI_NO_PAGEABLE");
        bool bPageable = m_bMemoryPriority && bHasPageable && kPage.pageableDeviceLocalMemory && !(pNoPage && *pNoPage == '1');
        m_bPageable = bPageable;
        kPrio.pNext = 0;
        kPage.pNext = 0;
        if (m_bMemoryPriority)
        {
            kExt.push_back(VK_EXT_MEMORY_PRIORITY_EXTENSION_NAME);
            kPrio.pNext = e12.pNext;
            e12.pNext = &kPrio;
        }
        if (bPageable)
        {
            kExt.push_back(VK_EXT_PAGEABLE_DEVICE_LOCAL_MEMORY_EXTENSION_NAME);
            kPage.pNext = e12.pNext;
            e12.pNext = &kPage;
        }
    }
    VkDeviceCreateInfo kInfo = {VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
    kInfo.pNext = &eF2;
    kInfo.queueCreateInfoCount = m_bXferOwnership ? 2 : 1;
    kInfo.pQueueCreateInfos = akQueues;
    kInfo.enabledExtensionCount = (uint32_t)kExt.size();
    kInfo.ppEnabledExtensionNames = kExt.data();
    r = vkCreateDevice(m_hPhysical, &kInfo, 0, &m_hDevice);
    if (r != VK_SUCCESS)
    {
        error = std::string("vkCreateDevice: ") + VkResultName(r);
        return false;
    }
    volkLoadDevice(m_hDevice);
    baseline::LoadEntryPoints(kCore);
    vkGetDeviceQueue(m_hDevice, m_uiQueueFamily, 0, &m_hQueue);
    vkGetDeviceQueue(m_hDevice, m_uiXferFamily, uiXferIndex, &m_hXferQueue);
    Log("Vulkan: uploads on %s (family %u, queue %u)%s",
        m_bXferOwnership ? "a transfer queue" : uiXferIndex ? "a second graphics queue" : "the graphics queue",
        m_uiXferFamily, uiXferIndex, m_bXfer ? "" : ", upload stream off");

    VmaVulkanFunctions kFuncs = {};
    kFuncs.vkGetInstanceProcAddr = vkGetInstanceProcAddr;
    kFuncs.vkGetDeviceProcAddr = vkGetDeviceProcAddr;
    VmaAllocatorCreateInfo kAlloc = {};
    kAlloc.physicalDevice = m_hPhysical;
    kAlloc.device = m_hDevice;
    kAlloc.instance = m_hInstance;
    kAlloc.vulkanApiVersion = VK_API_VERSION_1_2;
    // Smaller blocks than VMA's 256 MB: less committed-but-unused memory after cells unload.
    kAlloc.preferredLargeHeapBlockSize = (VkDeviceSize)(m_kLimits.heapBlockMB ? m_kLimits.heapBlockMB : 16) << 20;
    // Empty blocks kept for reuse: freeing them and allocating new ones at a cell change leaves both committed while
    // the driver releases the old memory.
    vmaKeepEmptyBlockBytes = (VkDeviceSize)m_kLimits.heapKeepMB << 20;
    if (m_bMemoryPriority)
        kAlloc.flags |= VMA_ALLOCATOR_CREATE_EXT_MEMORY_PRIORITY_BIT;
    kAlloc.pVulkanFunctions = &kFuncs;
    // Pageable memory: each memory object gets a priority before binding (render targets raise theirs); counts objects.
    VmaDeviceMemoryCallbacks kMemCb = {};
    kMemCb.pfnAllocate = [](VmaAllocator, uint32_t, VkDeviceMemory hMemory, VkDeviceSize uiSize, void* pUser) {
        VulkanDevice* d = (VulkanDevice*)pUser;
        d->m_aMemObjects++;
        d->m_aMemAllocated += (int64_t)uiSize;
        if (d->m_bPageable)
            vkSetDeviceMemoryPriorityEXT(d->m_hDevice, hMemory, 0.5f);
    };
    kMemCb.pfnFree = [](VmaAllocator, uint32_t, VkDeviceMemory, VkDeviceSize uiSize, void* pUser) {
        VulkanDevice* d = (VulkanDevice*)pUser;
        d->m_aMemObjects--;
        d->m_aMemFreed += (int64_t)uiSize;
    };
    kMemCb.pUserData = this;
    kAlloc.pDeviceMemoryCallbacks = &kMemCb;
    if (vmaCreateAllocator(&kAlloc, &m_hAllocator) != VK_SUCCESS)
    {
        error = "vmaCreateAllocator";
        return false;
    }

    // Depth with stencil for depth formats the implementation lacks: the first one it has.
    m_eDepthFallback = VK_FORMAT_UNDEFINED;
    for (VkFormat e : {VK_FORMAT_D24_UNORM_S8_UINT, VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D16_UNORM_S8_UINT,
                       VK_FORMAT_D32_SFLOAT, VK_FORMAT_D16_UNORM})
    {
        VkFormatProperties kDepthProps;
        vkGetPhysicalDeviceFormatProperties(m_hPhysical, e, &kDepthProps);
        if (kDepthProps.optimalTilingFeatures & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT)
        {
            m_eDepthFallback = e;
            break;
        }
    }
    if (m_eDepthFallback == VK_FORMAT_UNDEFINED)
    {
        error = "no depth attachment format";
        return false;
    }

    for (FrameSlot& s : m_akFrames)
    {
        VkCommandPoolCreateInfo kPool = {VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
        kPool.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;
        kPool.queueFamilyIndex = m_uiQueueFamily;
        VK_CHECK(vkCreateCommandPool(m_hDevice, &kPool, 0, &s.pool));
        VkCommandBufferAllocateInfo kCb = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
        kCb.commandPool = s.pool;
        kCb.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        kCb.commandBufferCount = 1;
        VK_CHECK(vkAllocateCommandBuffers(m_hDevice, &kCb, &s.main));
        VK_CHECK(vkAllocateCommandBuffers(m_hDevice, &kCb, &s.upload));
        VkFenceCreateInfo kFence = {VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
        VK_CHECK(vkCreateFence(m_hDevice, &kFence, 0, &s.fence));
        VkSemaphoreCreateInfo kSem = {VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
        VK_CHECK(vkCreateSemaphore(m_hDevice, &kSem, 0, &s.acquire));
        if (!CreateBuffer(m_uiRingSize + kRingSlack,
                          VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT |
                              VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT |
                              VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
                          true, s.ring))
        {
            error = "ring buffer";
            return false;
        }
    }

    {
        VkSemaphoreTypeCreateInfo kType = {VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO};
        kType.semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE;
        VkSemaphoreCreateInfo kSem = {VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
        kSem.pNext = &kType;
        VK_CHECK(vkCreateSemaphore(m_hDevice, &kSem, 0, &m_hGfxTimeline));
        VK_CHECK(vkCreateSemaphore(m_hDevice, &kSem, 0, &m_hXferTimeline));
        for (XferBatch& b : m_akXfer)
        {
            VkCommandPoolCreateInfo kPool = {VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
            kPool.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;
            kPool.queueFamilyIndex = m_uiXferFamily;
            VK_CHECK(vkCreateCommandPool(m_hDevice, &kPool, 0, &b.pool));
            VkCommandBufferAllocateInfo kCb = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
            kCb.commandPool = b.pool;
            kCb.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
            kCb.commandBufferCount = 1;
            VK_CHECK(vkAllocateCommandBuffers(m_hDevice, &kCb, &b.cmd));
        }
        // Staging: blocks of a quarter of the base size (at least 1 MB), the base allocated now.
        uint32_t uiBaseMB = m_kLimits.stagingMB ? m_kLimits.stagingMB : 16;
        uint32_t uiMaxMB = std::max(uiBaseMB, m_kLimits.stagingMaxMB);
        uint32_t uiBlockMB = std::max(1u, uiBaseMB / 4);
        m_uiStagingBlock = (VkDeviceSize)uiBlockMB << 20;
        m_uiStagingBase = std::max(1u, uiBaseMB / uiBlockMB);
        m_uiStagingMax = std::max(m_uiStagingBase, uiMaxMB / uiBlockMB);
        m_kStaging.resize(m_uiStagingBase);
        for (StagingBlock& b : m_kStaging)
            if (!CreateBuffer(m_uiStagingBlock, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, true, b.buf))
            {
                error = "staging";
                return false;
            }
    }
    if (!InitDrawResources(error))
        return false;
    ProfInit();
    StartPipelineWorker();
    StartShaderWorkers();
    StartPrewarm();
    Log("Vulkan: graphics pipeline libraries %s", m_bGPL ? "on" : "off");
    if (const char* pTrace = getenv("VK_RHI_TRACE_FRAME"))
        m_uiTraceFrame = _strtoui64(pTrace, 0, 10);
    ResetDeviceState(this);
    if (!CreateBackBuffer(error))
        return false;
    memset(&m_kApi.tex, 0, sizeof(m_kApi.tex));
    m_kApi.decl = 0;
    m_kApi.vs = 0;
    m_kApi.ps = 0;
    memset(&m_kApi.rt, 0, sizeof(m_kApi.rt));
    m_kApi.ds = 0;
    memset(&m_kApi.vb, 0, sizeof(m_kApi.vb));
    m_kApi.ib = 0;
    ApiReset();
    ApiAfterBackBuffer();
    StartWorker();
    Log("Vulkan: device created, back buffer %ux%u fmt %u, auto depth %s fmt %u, interval 0x%X, windowed %d",
        m_kParams.BackBufferWidth, m_kParams.BackBufferHeight, (unsigned)m_kParams.BackBufferFormat,
        m_kParams.EnableAutoDepthStencil ? "yes" : "no", (unsigned)m_kParams.AutoDepthStencilFormat,
        m_kParams.PresentationInterval, m_kParams.Windowed);
    return true;
}

// ---- submission ---------------------------------------------------------------------------------------------------

static void BeginCmd(VkCommandBuffer h)
{
    VkCommandBufferBeginInfo k = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
    k.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    VK_CHECK(vkBeginCommandBuffer(h, &k));
}

VkCommandBuffer VulkanDevice::MainCmd()
{
    FrameSlot& f = Frame();
    if (!f.mainOpen)
    {
        BeginCmd(f.main);
        f.mainOpen = true;
        ProfCmdBegin(f.main);
        m_hBoundPipeline = VK_NULL_HANDLE;
        m_bDynValid = false;
        m_bPushValid = false;
        m_bVBValid = false;
        m_hBoundIB = VK_NULL_HANDLE;
        m_hBoundUboBuffer = VK_NULL_HANDLE;
    }
    return f.main;
}

VkCommandBuffer VulkanDevice::UploadCmd()
{
    FrameSlot& f = Frame();
    if (!f.uploadOpen)
    {
        BeginCmd(f.upload);
        f.uploadOpen = true;
    }
    return f.upload;
}

VkCommandBuffer VulkanDevice::TransferCmdFor(GpuImage& kImg)
{
    kImg.lastUse = m_uiSerial;
    if (kImg.lastMainUse == m_uiSerial)
    {
        EndRendering();
        return MainCmd();
    }
    return UploadCmd();
}

void VulkanDevice::Submit(bool bPresentWait, VkSemaphore hSignal)
{
    EndRendering();
    FrameSlot& f = Frame();
    {
        // Resources released on other threads: destroyed once this submission (and all before it) is done.
        std::lock_guard<std::mutex> kLock(m_kGraveyardMutex);
        size_t n = 0;
        for (auto& kv : m_kGraveyard)
            if (kv.first <= m_uiWorkerApiFrame)
                f.deferred.push_back(std::move(kv.second));
            else
            {
                if (&m_kGraveyard[n] != &kv)
                    m_kGraveyard[n] = std::move(kv);
                n++;
            }
        m_kGraveyard.resize(n);
    }
    f.apiFrame = m_bSubmittingFrame ? m_uiWorkerApiFrame : 0;
    VkCommandBuffer ahCmds[2];
    uint32_t n = 0;
    if (f.uploadOpen)
    {
        if (m_bUploadBufferCopies)
        {
            VkMemoryBarrier2 mb = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
            mb.srcStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
            mb.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
            mb.dstStageMask = VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT | VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT;
            mb.dstAccessMask = VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT | VK_ACCESS_2_INDEX_READ_BIT;
            VkDependencyInfo kDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
            kDep.memoryBarrierCount = 1;
            kDep.pMemoryBarriers = &mb;
            vkCmdPipelineBarrier2(f.upload, &kDep);
            m_bUploadBufferCopies = false;
            m_kUploadCopyDsts.clear();
        }
        VK_CHECK(vkEndCommandBuffer(f.upload));
        ahCmds[n++] = f.upload;
    }
    MainCmd();
    ProfBeforeSubmit(m_bSubmittingFrame);
    VK_CHECK(vkEndCommandBuffer(f.main));
    ahCmds[n++] = f.main;
    // Uploads recorded in the transfer stream go first; this submission waits for them on another queue.
    XferFlush();
    VkCommandBufferSubmitInfo akCmd[2] = {{VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO}, {VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO}};
    for (uint32_t i = 0; i < n; i++)
        akCmd[i].commandBuffer = ahCmds[i];
    VkSemaphoreSubmitInfo akWait[2] = {{VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO}, {VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO}};
    VkSemaphoreSubmitInfo akSignal[2] = {{VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO}, {VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO}};
    uint32_t uiWaits = 0, uiSignals = 0;
    if (bPresentWait)
    {
        akWait[uiWaits].semaphore = f.acquire;
        akWait[uiWaits++].stageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;  // the swapchain image is first used by the blit
    }
    uint64_t uiXfer = m_aXferSubmitted.load();
    if (m_hXferQueue != m_hQueue && uiXfer > m_uiXferWaited)
    {
        akWait[uiWaits].semaphore = m_hXferTimeline;
        akWait[uiWaits].value = uiXfer;
        akWait[uiWaits++].stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
        m_uiXferWaited = uiXfer;
    }
    akSignal[uiSignals].semaphore = m_hGfxTimeline;
    akSignal[uiSignals].value = m_uiSerial;
    akSignal[uiSignals++].stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    if (hSignal)
    {
        akSignal[uiSignals].semaphore = hSignal;
        akSignal[uiSignals++].stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    }
    VkSubmitInfo2 kSubmit = {VK_STRUCTURE_TYPE_SUBMIT_INFO_2};
    kSubmit.waitSemaphoreInfoCount = uiWaits;
    kSubmit.pWaitSemaphoreInfos = akWait;
    kSubmit.commandBufferInfoCount = n;
    kSubmit.pCommandBufferInfos = akCmd;
    kSubmit.signalSemaphoreInfoCount = uiSignals;
    kSubmit.pSignalSemaphoreInfos = akSignal;
    int64_t tSubmit = Ticks();
    g_pWorkerStage = "submit";
    VkResult r = vkQueueSubmit2(m_hQueue, 1, &kSubmit, f.fence);
    g_pWorkerStage = "recording";
    m_kProf.submitTicks += Ticks() - tSubmit;
    m_kProf.submits++;
    if (r != VK_SUCCESS)
        ReportVkError("vkQueueSubmit2", r, __FILE__, __LINE__);
    m_aSubmittedSerial = m_uiSerial;
    f.serial = m_uiSerial++;
    f.mainOpen = f.uploadOpen = false;
    // Everything cached against this command buffer or the slot's ring is stale now.
    m_bVSConstDirty = m_bPSConstDirty = m_bRSBlockDirty = m_bFFDirty = true;
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = false;
    m_bPushValid = false;
    m_bVBValid = false;
    m_hBoundIB = VK_NULL_HANDLE;
    m_hBoundUboBuffer = VK_NULL_HANDLE;

    // Advance to the next slot and wait until the GPU is done with it.
    m_uiFrame = (m_uiFrame + 1) % kFrames;
    FrameSlot& nf = Frame();
    if (nf.serial)
    {
        int64_t t0 = Ticks();
        g_pWorkerStage = "frame fence wait";
        VK_CHECK(vkWaitForFences(m_hDevice, 1, &nf.fence, VK_TRUE, UINT64_MAX));
        g_pWorkerStage = "recording";
        m_iTicksFence += Ticks() - t0;
        m_kProf.fenceTicks += Ticks() - t0;
        VK_CHECK(vkResetFences(m_hDevice, 1, &nf.fence));
        if (nf.serial > m_uiCompleted)
            m_uiCompleted = nf.serial;
        if (nf.apiFrame > m_aCompletedApiFrame.load())
            m_aCompletedApiFrame = nf.apiFrame;
        if (m_uiCompleted > m_aCompletedSerial.load())
            m_aCompletedSerial = m_uiCompleted;
    }
    ProfSlotDone(m_uiFrame);
    std::vector<std::function<void()>> kDeferred;
    kDeferred.swap(nf.deferred);
    for (auto& fn : kDeferred)
        fn();
    VK_CHECK(vkResetCommandPool(m_hDevice, nf.pool, 0));
    nf.ringOffset = 0;
    VkDeviceSize uiOverflow = 0;
    for (GpuBuffer& b : nf.overflow)
    {
        uiOverflow += b.lastUse;
        ReleaseUboSet(b.buffer);
        DestroyBuffer(b);
    }
    nf.overflow.clear();
    if (uiOverflow)
    {
        // The ring ran out: grow it (up to the cap) so busy frames stop allocating overflow buffers.
        VkDeviceSize uiCap = (VkDeviceSize)std::max(m_kLimits.uploadRingMaxMB, m_kLimits.uploadRingMB) << 20;
        VkDeviceSize uiWant = std::min(uiCap, AlignUp64((nf.ring.size + uiOverflow) * 5 / 4, 1u << 20));
        GpuBuffer kNew;
        if (uiWant > nf.ring.size - kRingSlack &&
            CreateBuffer(uiWant + kRingSlack,
                         VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT |
                             VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT |
                             VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
                         true, kNew))
        {
            ReleaseUboSet(nf.ring.buffer);
            DestroyBuffer(nf.ring);
            nf.ring = kNew;
        }
    }
}

VkCommandBuffer VulkanDevice::XferCmd()
{
    XferBatch& b = m_akXfer[m_uiXferCur];
    if (!b.open)
    {
        if (b.value)
        {
            // Normally long done: batches are reused in order.
            VkSemaphoreWaitInfo kWait = {VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO};
            kWait.semaphoreCount = 1;
            kWait.pSemaphores = &m_hXferTimeline;
            kWait.pValues = &b.value;
            VK_CHECK(vkWaitSemaphores(m_hDevice, &kWait, UINT64_MAX));
            VK_CHECK(vkResetCommandPool(m_hDevice, b.pool, 0));
        }
        b.value = m_uiXferNext;
        BeginCmd(b.cmd);
        b.open = true;
        m_uiXferBytes = 0;
    }
    return b.cmd;
}

void VulkanDevice::XferFlush()
{
    XferBatch& b = m_akXfer[m_uiXferCur];
    if (!b.open)
        return;
    VK_CHECK(vkEndCommandBuffer(b.cmd));
    VkCommandBufferSubmitInfo kCmd = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO};
    kCmd.commandBuffer = b.cmd;
    VkSemaphoreSubmitInfo kSignal = {VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO};
    kSignal.semaphore = m_hXferTimeline;
    kSignal.value = b.value;
    kSignal.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    VkSubmitInfo2 kSubmit = {VK_STRUCTURE_TYPE_SUBMIT_INFO_2};
    kSubmit.commandBufferInfoCount = 1;
    kSubmit.pCommandBufferInfos = &kCmd;
    kSubmit.signalSemaphoreInfoCount = 1;
    kSubmit.pSignalSemaphoreInfos = &kSignal;
    VkResult r = vkQueueSubmit2(m_hXferQueue, 1, &kSubmit, VK_NULL_HANDLE);
    if (r != VK_SUCCESS)
        ReportVkError("vkQueueSubmit2 (uploads)", r, __FILE__, __LINE__);
    m_kProf.submits++;
    b.open = false;
    m_aXferSubmitted = b.value;
    m_uiXferNext++;
    m_uiXferCur = (m_uiXferCur + 1) % kXferBatches;
    m_uiXferBytes = 0;
}

uint64_t VulkanDevice::XferCompleted() const
{
    uint64_t v = 0;
    vkGetSemaphoreCounterValue(m_hDevice, m_hXferTimeline, &v);
    return v;
}

uint64_t VulkanDevice::GfxCompleted() const
{
    uint64_t v = 0;
    vkGetSemaphoreCounterValue(m_hDevice, m_hGfxTimeline, &v);
    return v;
}

void VulkanDevice::PollCompleted()
{
    for (FrameSlot& f : m_akFrames)
        if (f.serial > m_uiCompleted && vkGetFenceStatus(m_hDevice, f.fence) == VK_SUCCESS)
            m_uiCompleted = f.serial;
    m_aCompletedSerial = m_uiCompleted;
}

void VulkanDevice::FlushAndWait()
{
    int64_t t0 = Ticks();
    Submit(false, VK_NULL_HANDLE);
    VK_CHECK(vkQueueWaitIdle(m_hQueue));
    m_kProf.flushWaitTicks += Ticks() - t0;
    m_uiCompleted = m_uiSerial - 1;
    m_aCompletedSerial = m_uiCompleted;
}

void VulkanDevice::WaitSerial(uint64_t uiSerial)
{
    if (uiSerial <= m_uiCompleted)
        return;
    if (uiSerial >= m_uiSerial)
    {
        FlushAndWait();
        return;
    }
    for (FrameSlot& f : m_akFrames)
        if (f.serial >= uiSerial && f.serial > m_uiCompleted)
        {
            g_pWorkerStage = "serial fence wait";
            VK_CHECK(vkWaitForFences(m_hDevice, 1, &f.fence, VK_TRUE, UINT64_MAX));
            g_pWorkerStage = "recording";
            // the fence stays signalled until the slot is reused; the slot will reset it
        }
    PollCompleted();
    if (uiSerial > m_uiCompleted)
    {
        VK_CHECK(vkQueueWaitIdle(m_hQueue));
        m_uiCompleted = m_uiSerial - 1;
        m_aCompletedSerial = m_uiCompleted;
    }
}

void VulkanDevice::LogMemory(const char* pWhy)
{
    // GPU memory by heap (VMA's view) and our own CPU-side copies.
    VmaBudget akBudget[VK_MAX_MEMORY_HEAPS];
    vmaGetHeapBudgets(m_hAllocator, akBudget);
    const VkPhysicalDeviceMemoryProperties* pMem = 0;
    vmaGetMemoryProperties(m_hAllocator, &pMem);
    char ac[512];
    int n = 0;
    for (uint32_t h = 0; h < pMem->memoryHeapCount && n < (int)sizeof(ac) - 64; h++)
        n += _snprintf(ac + n, sizeof(ac) - n, " heap%u%s %.1f/%.1f MB", h,
                       (pMem->memoryHeaps[h].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT) ? "(dev)" : "(sys)",
                       akBudget[h].statistics.allocationBytes / 1048576.0, akBudget[h].statistics.blockBytes / 1048576.0);
    VkDeviceSize uiRings = 0;
    {
        std::lock_guard<std::mutex> kLock(m_kStagingMutex);
        uiRings = m_uiStagingBlock * m_kStaging.size();
    }
    for (FrameSlot& f : m_akFrames)
    {
        uiRings += f.ring.size;
        for (GpuBuffer& b : f.overflow)
            uiRings += b.size;
    }
    uint64_t uiBufBytes = 0, uiBufHost = 0;
    {
        std::lock_guard<std::mutex> kLock(m_kLiveMutex);
        for (VkBufferObj* b : m_kLiveBuffers)
        {
            uiBufBytes += b->m_uiLength * (1 + (uint64_t)b->m_aRetiredCount.load(std::memory_order_relaxed));
            (void)uiBufHost;
        }
    }
    PROCESS_MEMORY_COUNTERS_EX kPmc = {sizeof(kPmc)};
    K32GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&kPmc, sizeof(kPmc));
    Log("Vulkan: memory (%s): private %.0f MB; VMA allocations/blocks:%s; rings %.1f MB; buffers %.1f MB; buffer CPU "
        "copies %.1f MB; texture CPU copies %.1f MB; command chunks %.1f MB; %zu pipelines; %lld memory objects, "
        "%.0f MB allocated / %.0f MB freed so far",
        pWhy, kPmc.PrivateUsage / 1048576.0, ac, uiRings / 1048576.0, uiBufBytes / 1048576.0,
        m_aShadowBytes.load() / 1048576.0, m_aTexCpuBytes.load() / 1048576.0, m_aCsChunkBytes.load() / 1048576.0,
        m_kPipelines.size(), (long long)m_aMemObjects.load(), m_aMemAllocated.load() / 1048576.0,
        m_aMemFreed.load() / 1048576.0);
    if (const char* pScan = getenv("VK_RHI_MEMSCAN"))
    {
        // Diagnostic: committed private memory by allocation base, the largest regions.
        (void)pScan;
        std::unordered_map<uintptr_t, size_t> kBases;
        MEMORY_BASIC_INFORMATION mbi;
        for (uint8_t* p = 0; VirtualQuery(p, &mbi, sizeof(mbi)) == sizeof(mbi); p = (uint8_t*)mbi.BaseAddress + mbi.RegionSize)
        {
            if (mbi.State == MEM_COMMIT && mbi.Type == MEM_PRIVATE)
                kBases[(uintptr_t)mbi.AllocationBase] += mbi.RegionSize;
            if ((uint8_t*)mbi.BaseAddress + mbi.RegionSize < p)
                break;
        }
        std::vector<std::pair<size_t, uintptr_t>> kTop;
        size_t uiSmall = 0;
        for (auto& kv : kBases)
            if (kv.second >= (8u << 20))
                kTop.push_back({kv.second, kv.first});
            else
                uiSmall += kv.second;
        std::sort(kTop.rbegin(), kTop.rend());
        char acTop[600];
        int n = 0;
        for (size_t i = 0; i < kTop.size() && i < 12 && n < 540; i++)
            n += _snprintf(acTop + n, sizeof(acTop) - n, " %llx:%.0f", (unsigned long long)kTop[i].second,
                           kTop[i].first / 1048576.0);
        acTop[n] = 0;
        Log("Vulkan: committed private regions >= 8 MB (base:MB):%s; smaller %.0f MB", acTop, uiSmall / 1048576.0);
    }
}

void VulkanDevice::Defer(std::function<void()> fn)
{
    Frame().deferred.push_back(std::move(fn));
}

bool VulkanDevice::RingAlloc(VkDeviceSize uiSize, VkDeviceSize uiAlign, VkBuffer& hBuffer, VkDeviceSize& uiOffset,
                             uint8_t*& pMapped)
{
    FrameSlot& f = Frame();
    GpuBuffer* pBuf = &f.ring;
    VkDeviceSize* pOff = &f.ringOffset;
    VkDeviceSize uiAligned = AlignUp64(*pOff, uiAlign);
    if (uiAligned + uiSize + kRingSlack > pBuf->size)
    {
        // Overflow buffers are used front to back; the current one is the last.
        static thread_local VkDeviceSize s_uiDummy;
        (void)s_uiDummy;
        bool bFits = false;
        if (!f.overflow.empty())
        {
            GpuBuffer& b = f.overflow.back();
            VkDeviceSize o = AlignUp64(b.lastUse, uiAlign);  // lastUse doubles as the bump offset here
            if (o + uiSize + kRingSlack <= b.size)
            {
                b.lastUse = o + uiSize;
                m_kProf.ringBytes += uiSize;
                hBuffer = b.buffer;
                uiOffset = o;
                pMapped = b.mapped + o;
                bFits = true;
            }
        }
        if (bFits)
            return true;
        GpuBuffer b;
        VkDeviceSize uiNew = (uiSize > m_uiRingSize ? uiSize : m_uiRingSize) + kRingSlack;
        if (!CreateBuffer(uiNew,
                          VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT |
                              VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT |
                              VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
                          true, b))
            return false;
        b.lastUse = uiSize;
        f.overflow.push_back(b);
        m_kProf.ringOverflows++;
        m_kProf.ringBytes += uiSize;
        hBuffer = b.buffer;
        uiOffset = 0;
        pMapped = b.mapped;
        return true;
    }
    *pOff = uiAligned + uiSize;
    m_kProf.ringBytes += uiSize;
    hBuffer = pBuf->buffer;
    uiOffset = uiAligned;
    pMapped = pBuf->mapped + uiAligned;
    return true;
}

bool VulkanDevice::CreateBuffer(VkDeviceSize uiSize, VkBufferUsageFlags eUsage, bool bHostVisible, GpuBuffer& kOut)
{
    VkBufferCreateInfo kInfo = {VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    kInfo.size = uiSize ? uiSize : 16;
    kInfo.usage = eUsage;
    VmaAllocationCreateInfo kAlloc = {};
    kAlloc.usage = VMA_MEMORY_USAGE_AUTO;
    if (bHostVisible)
        kAlloc.flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT;
    VmaAllocationInfo kInfoOut;
    VkResult r = vmaCreateBuffer(m_hAllocator, &kInfo, &kAlloc, &kOut.buffer, &kOut.alloc, &kInfoOut);
    if (r != VK_SUCCESS)
    {
        ReportVkError("vmaCreateBuffer", r, __FILE__, __LINE__);
        return false;
    }
    kOut.mapped = (uint8_t*)kInfoOut.pMappedData;
    kOut.size = kInfo.size;
    kOut.lastUse = 0;
    return true;
}

void VulkanDevice::DestroyBuffer(GpuBuffer& kBuf)
{
    if (kBuf.buffer)
        vmaDestroyBuffer(m_hAllocator, kBuf.buffer, kBuf.alloc);
    kBuf = GpuBuffer();
}

// ---- images and layouts -------------------------------------------------------------------------------------------

void VulkanDevice::Transition(VkCommandBuffer hCmd, GpuImage& kImg, VkImageLayout eNew)
{
    if (kImg.layout == eNew)
        return;
    g_aStatTransitions.fetch_add(1, std::memory_order_relaxed);
    // Stages and accesses from the layouts (a full ALL_COMMANDS barrier drains the GPU at every transition).
    struct Sync
    {
        VkPipelineStageFlags2 stage;
        VkAccessFlags2 access;
    };
    auto Of = [](VkImageLayout e) -> Sync {
        switch (e)
        {
        case VK_IMAGE_LAYOUT_UNDEFINED:
            return {VK_PIPELINE_STAGE_2_NONE, 0};
        case VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL:
            return {VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
                    VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT};
        case VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL:
            return {VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT,
                    VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT};
        case VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL:
            return {VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
                    VK_ACCESS_2_SHADER_READ_BIT};
        case VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL:
            return {VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
                        VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT,
                    VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT};
        case VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL:
            return {VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT};
        case VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL:
            return {VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_READ_BIT};
        case VK_IMAGE_LAYOUT_GENERAL:  // only blits within one image (mip generation, overlapping copies)
            return {VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_READ_BIT | VK_ACCESS_2_TRANSFER_WRITE_BIT};
        default:
            return {VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT};
        }
    };
    Sync s = Of(kImg.layout), d2 = Of(eNew);
    VkImageMemoryBarrier2 b = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
    b.srcStageMask = s.stage;
    // only writes need making available; reads only need the execution dependency
    b.srcAccessMask = s.access & (VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT |
                                  VK_ACCESS_2_TRANSFER_WRITE_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT);
    b.dstStageMask = d2.stage ? d2.stage : VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    b.dstAccessMask = d2.access;
    b.oldLayout = kImg.layout;
    b.newLayout = eNew;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.image = kImg.image;
    b.subresourceRange = {kImg.aspect, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS};
    VkDependencyInfo d = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    d.imageMemoryBarrierCount = 1;
    d.pImageMemoryBarriers = &b;
    vkCmdPipelineBarrier2(hCmd, &d);
    kImg.layout = eNew;
}

VkImageLayout VulkanDevice::SampledLayout(const GpuImage& kImg) const
{
    return (kImg.aspect & VK_IMAGE_ASPECT_DEPTH_BIT) ? VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL
                                                      : VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
}

// ---- render targets -----------------------------------------------------------------------------------------------

void VulkanDevice::EndRendering()
{
    if (!m_bInRendering && (m_kPendingClear.colorMask || m_kPendingClear.depth || m_kPendingClear.stencil))
        BeginRenderingIfNeeded();  // nothing drew after the clear: the pass is only the clear
    if (m_bInRendering)
    {
        for (VkQueryObj* q : m_kActiveQueries)
            if (q->m_bOpenSegment)
            {
                vkCmdEndQuery(Frame().main, m_hOcclusionPool, q->m_kSlots.back());
                q->m_bOpenSegment = false;
            }
        vkCmdEndRendering(Frame().main);
        m_bInRendering = false;
    }
}

void VulkanDevice::BeginRenderingIfNeeded()
{
    if (m_bInRendering)
        return;
    VkCommandBuffer hCmd = MainCmd();
    PendingClear kClear = m_kPendingClear;
    m_kPendingClear = PendingClear();
    VkRenderingAttachmentInfo akColor[kMaxRenderTargets];
    uint32_t uiColorCount = 0;
    uint32_t w = ~0u, h = ~0u;
    for (uint32_t i = 0; i < kMaxRenderTargets; i++)
    {
        VkSurfaceObj* p = m_apRT[i];
        VkRenderingAttachmentInfo& a = akColor[i];
        a = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
        a.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        a.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
        a.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        if (p && p->m_pStorage->hasImage)
        {
            GpuImage& img = p->m_pStorage->img;
            if (kClear.colorMask & (1u << i))
            {
                a.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
                a.clearValue.color = kClear.color;
            }
            else if (img.layout == VK_IMAGE_LAYOUT_UNDEFINED)
                a.loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;  // never written: nothing to load
            Transition(hCmd, img, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
            img.lastUse = img.lastMainUse = m_uiSerial;
            a.imageView = p->AttachmentView();
            w = std::min(w, p->Width());
            h = std::min(h, p->Height());
            uiColorCount = i + 1;
        }
    }
    VkRenderingAttachmentInfo kDepth = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    VkRenderingAttachmentInfo kStencil = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    bool bDepth = m_pDS && m_pDS->m_pStorage->hasImage;
    if (bDepth)
    {
        GpuImage& img = m_pDS->m_pStorage->img;
        bool bFresh = img.layout == VK_IMAGE_LAYOUT_UNDEFINED;
        Transition(hCmd, img, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);
        img.lastUse = img.lastMainUse = m_uiSerial;
        kDepth.imageView = m_pDS->AttachmentView();
        kDepth.imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        kDepth.loadOp = bFresh ? VK_ATTACHMENT_LOAD_OP_DONT_CARE : VK_ATTACHMENT_LOAD_OP_LOAD;
        kDepth.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        if (m_bDepth1xClear && m_bBackBufferSingle && m_pDS->m_pStorage == m_pAutoDepth->m_pStorage)
        {
            kDepth.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
            kDepth.clearValue.depthStencil = {1.0f, 0};
            m_bDepth1xClear = false;
        }
        kStencil = kDepth;
        if (kClear.depth)
        {
            kDepth.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
            kDepth.clearValue.depthStencil = kClear.ds;
        }
        if (kClear.stencil)
        {
            kStencil.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
            kStencil.clearValue.depthStencil = kClear.ds;
        }
        if (!uiColorCount)
        {
            w = m_pDS->Width();
            h = m_pDS->Height();
        }
        else
        {
            w = std::min(w, m_pDS->Width());
            h = std::min(h, m_pDS->Height());
        }
    }
    if (w == ~0u)
        w = h = 1;
    VkRenderingInfo kInfo = {VK_STRUCTURE_TYPE_RENDERING_INFO};
    kInfo.renderArea = {{0, 0}, {w, h}};
    kInfo.layerCount = 1;
    kInfo.colorAttachmentCount = uiColorCount;
    kInfo.pColorAttachments = akColor;
    if (bDepth)
    {
        kInfo.pDepthAttachment = &kDepth;
        if (m_pDS->m_pStorage->img.aspect & VK_IMAGE_ASPECT_STENCIL_BIT)
            kInfo.pStencilAttachment = &kStencil;
    }
    g_aStatPasses.fetch_add(1, std::memory_order_relaxed);
    vkCmdBeginRendering(hCmd, &kInfo);
    for (VkQueryObj* q : m_kActiveQueries)
        BeginQuerySegment(q);
    m_bInRendering = true;
}

HRESULT VulkanDevice::W_SetRenderTarget(DWORD i, Surface* pRenderTarget)
{
    m_bKeyStateDirty = m_bDynDirty = true;
    if (i >= kMaxRenderTargets || (i == 0 && !pRenderTarget))
        return D3DERR_INVALIDCALL;
    VkSurfaceObj* p = static_cast<VkSurfaceObj*>(pRenderTarget);
    if (m_bTracing && m_apRT[i] != p)
    {
        if (i == 0 && m_uiTraceDrawsInRT)
            TraceDumpRT("RT change");
        Trace("W_SetRenderTarget(%u, %s)", i, Describe(p).c_str());
    }
    if (p)
    {
        p->AddRef();
        if (!p->m_pStorage->hasImage)
            Log("Vulkan: W_SetRenderTarget(%u) with a surface that has no image", i);
    }
    if (m_apRT[i] != p)
        EndRendering();
    if (m_apRT[i])
        m_apRT[i]->Release();
    m_apRT[i] = p;
    if (i == 0)
    {
        m_kViewport.X = m_kViewport.Y = 0;
        m_kViewport.Width = p->Width();
        m_kViewport.Height = p->Height();
        m_kViewport.MinZ = 0.0f;
        m_kViewport.MaxZ = 1.0f;
        m_kScissor = {0, 0, (LONG)p->Width(), (LONG)p->Height()};
        m_bFFDirty = true;
    }
    return D3D_OK;
}


HRESULT VulkanDevice::W_SetDepthStencilSurface(Surface* pNewZStencil)
{
    m_bKeyStateDirty = m_bDynDirty = true;
    VkSurfaceObj* p = static_cast<VkSurfaceObj*>(pNewZStencil);
    if (m_bTracing && m_pDS != p)
        Trace("W_SetDepthStencilSurface(%s)", Describe(p).c_str());
    if (p)
        p->AddRef();
    if (m_pDS != p)
        EndRendering();
    if (m_pDS)
        m_pDS->Release();
    m_pDS = p;
    return D3D_OK;
}


HRESULT VulkanDevice::W_Clear(DWORD Count, const D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z, DWORD Stencil)
{
    Trace("W_Clear(%u rects, flags 0x%X, color 0x%08X, z %g, s %u) vp %u,%u %ux%u", Count, Flags, Color, Z, Stencil,
          m_kViewport.X, m_kViewport.Y, m_kViewport.Width, m_kViewport.Height);
    VkClearAttachment akAtt[kMaxRenderTargets + 1];
    uint32_t n = 0;
    if (Flags & D3DCLEAR_TARGET)
    {
        for (uint32_t i = 0; i < kMaxRenderTargets; i++)
            if (m_apRT[i] && m_apRT[i]->m_pStorage->hasImage)
            {
                VkClearAttachment& a = akAtt[n++];
                a.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
                a.colorAttachment = i;
                a.clearValue.color.float32[0] = ((Color >> 16) & 0xFF) / 255.0f;
                a.clearValue.color.float32[1] = ((Color >> 8) & 0xFF) / 255.0f;
                a.clearValue.color.float32[2] = (Color & 0xFF) / 255.0f;
                a.clearValue.color.float32[3] = ((Color >> 24) & 0xFF) / 255.0f;
            }
    }
    if ((Flags & (D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL)) && m_pDS && m_pDS->m_pStorage->hasImage)
    {
        VkClearAttachment& a = akAtt[n++];
        a.aspectMask = 0;
        if (Flags & D3DCLEAR_ZBUFFER)
            a.aspectMask |= VK_IMAGE_ASPECT_DEPTH_BIT;
        if ((Flags & D3DCLEAR_STENCIL) && (m_pDS->m_pStorage->img.aspect & VK_IMAGE_ASPECT_STENCIL_BIT))
            a.aspectMask |= VK_IMAGE_ASPECT_STENCIL_BIT;
        a.colorAttachment = 0;
        a.clearValue.depthStencil.depth = Z < 0.0f ? 0.0f : (Z > 1.0f ? 1.0f : Z);
        a.clearValue.depthStencil.stencil = Stencil;
        if (!a.aspectMask)
            n--;
    }
    if (!n)
        return D3D_OK;
    // Area: the viewport (and the scissor rect when enabled), intersected with the render area and the rects.
    uint32_t w = ~0u, h = ~0u;
    for (uint32_t i = 0; i < kMaxRenderTargets; i++)
        if (m_apRT[i] && m_apRT[i]->m_pStorage->hasImage)
        {
            w = std::min(w, m_apRT[i]->Width());
            h = std::min(h, m_apRT[i]->Height());
        }
    if (m_pDS && m_pDS->m_pStorage->hasImage)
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
    x1 = std::min(x1, (LONG)w);
    y1 = std::min(y1, (LONG)h);
    std::vector<VkClearRect> kRects;
    auto Add = [&](LONG a0, LONG b0, LONG a1, LONG b1) {
        a0 = std::max(a0, x0);
        b0 = std::max(b0, y0);
        a1 = std::min(a1, x1);
        b1 = std::min(b1, y1);
        if (a1 > a0 && b1 > b0)
        {
            VkClearRect r;
            r.rect = {{a0, b0}, {(uint32_t)(a1 - a0), (uint32_t)(b1 - b0)}};
            r.baseArrayLayer = 0;
            r.layerCount = 1;
            kRects.push_back(r);
        }
    };
    if (Count && pRects)
        for (DWORD i = 0; i < Count; i++)
            Add(pRects[i].x1, pRects[i].y1, pRects[i].x2, pRects[i].y2);
    else
        Add(x0, y0, x1, y1);
    if (kRects.empty())
        return D3D_OK;
    const VkRect2D& r0 = kRects[0].rect;
    if (!m_bInRendering && kRects.size() == 1 && r0.offset.x == 0 && r0.offset.y == 0 && r0.extent.width == w &&
        r0.extent.height == h)
    {
        // Whole render area before any draw: fold into the pass's load ops.
        PendingClear& c = m_kPendingClear;
        for (uint32_t i = 0; i < n; i++)
        {
            const VkClearAttachment& a = akAtt[i];
            if (a.aspectMask & VK_IMAGE_ASPECT_COLOR_BIT)
            {
                c.colorMask |= 1u << a.colorAttachment;
                c.color = a.clearValue.color;
                m_apRT[a.colorAttachment]->m_pStorage->img.lastMainUse = m_uiSerial;  // later uploads go after it
            }
            if (a.aspectMask & VK_IMAGE_ASPECT_DEPTH_BIT)
            {
                c.depth = true;
                c.ds.depth = a.clearValue.depthStencil.depth;
            }
            if (a.aspectMask & VK_IMAGE_ASPECT_STENCIL_BIT)
            {
                c.stencil = true;
                c.ds.stencil = a.clearValue.depthStencil.stencil;
            }
            if (a.aspectMask & (VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT))
                m_pDS->m_pStorage->img.lastMainUse = m_uiSerial;
        }
        return D3D_OK;
    }
    BeginRenderingIfNeeded();
    vkCmdClearAttachments(Frame().main, n, akAtt, (uint32_t)kRects.size(), kRects.data());
    return D3D_OK;
}

// ---- swapchain and present ----------------------------------------------------------------------------------------

bool VulkanDevice::CreateBackBuffer(std::string& error)
{
    Surface* p = 0;
    // Present converts whatever the back buffer holds (a float one under HDR with anti-aliasing) to the swapchain.
    D3DFORMAT eFormat = GetBackBufferFormat() ? (D3DFORMAT)GetBackBufferFormat() : m_kParams.BackBufferFormat;
    if (FAILED(CreateStandaloneSurface(m_kParams.BackBufferWidth, m_kParams.BackBufferHeight,
                                       eFormat, D3DPOOL_DEFAULT, D3DUSAGE_RENDERTARGET,
                                       m_kParams.MultiSampleType, &p)))
    {
        error = "back buffer";
        return false;
    }
    m_pBackBuffer = static_cast<VkSurfaceObj*>(p);
    DropDeviceRef(*m_pBackBuffer->m_pStorage);
    if (m_kParams.EnableAutoDepthStencil)
    {
        p = 0;
        if (FAILED(CreateStandaloneSurface(m_kParams.BackBufferWidth, m_kParams.BackBufferHeight,
                                           m_kParams.AutoDepthStencilFormat, D3DPOOL_DEFAULT, D3DUSAGE_DEPTHSTENCIL,
                                           m_kParams.MultiSampleType, &p)))
        {
            error = "auto depth-stencil";
            return false;
        }
        m_pAutoDepth = static_cast<VkSurfaceObj*>(p);
        DropDeviceRef(*m_pAutoDepth->m_pStorage);
    }
    m_bBackBufferSingle = false;
    if (m_pBackBuffer->m_pStorage->samples > 1)
    {
        // Optional: without them the frame stays multisampled to the end, as before.
        p = 0;
        if (SUCCEEDED(CreateStandaloneSurface(m_kParams.BackBufferWidth, m_kParams.BackBufferHeight, eFormat,
                                              D3DPOOL_DEFAULT, D3DUSAGE_RENDERTARGET, D3DMULTISAMPLE_NONE, &p)))
        {
            m_pBackBuffer1x = static_cast<VkSurfaceObj*>(p);
            DropDeviceRef(*m_pBackBuffer1x->m_pStorage);
        }
        p = 0;
        if (m_pBackBuffer1x && m_pAutoDepth &&
            SUCCEEDED(CreateStandaloneSurface(m_kParams.BackBufferWidth, m_kParams.BackBufferHeight,
                                              m_kParams.AutoDepthStencilFormat, D3DPOOL_DEFAULT, D3DUSAGE_DEPTHSTENCIL,
                                              D3DMULTISAMPLE_NONE, &p)))
        {
            m_pAutoDepth1x = static_cast<VkSurfaceObj*>(p);
            DropDeviceRef(*m_pAutoDepth1x->m_pStorage);
        }
        if (m_pBackBuffer1x && m_pAutoDepth && !m_pAutoDepth1x)
        {
            m_pBackBuffer1x->Release();
            m_pBackBuffer1x = 0;
        }
    }
    W_SetRenderTarget(0, m_pBackBuffer);
    for (uint32_t i = 1; i < kMaxRenderTargets; i++)
        W_SetRenderTarget(i, 0);
    W_SetDepthStencilSurface(m_pAutoDepth);
    // Start from a cleared back buffer and depth (D3D9 drivers do in practice).
    W_Clear(0, 0, D3DCLEAR_TARGET | (m_pAutoDepth ? D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL : 0), 0xFF000000, 1.0f, 0);
    m_bSwapchainDirty = true;
    return true;
}

void VulkanDevice::DestroySwapchain()
{
    for (VkImageView v : m_kSwapViews)
        if (v)
            vkDestroyImageView(m_hDevice, v, 0);
    m_kSwapViews.clear();
    for (VkSemaphore s : m_kPresentSems)
        vkDestroySemaphore(m_hDevice, s, 0);
    m_kPresentSems.clear();
    m_kSwapImages.clear();
    if (m_hSwapchain)
        vkDestroySwapchainKHR(m_hDevice, m_hSwapchain, 0);
    m_hSwapchain = VK_NULL_HANDLE;
}

bool VulkanDevice::CreateSwapchain()
{
    VkSurfaceCapabilitiesKHR kCaps;
    VkResult r = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(m_hPhysical, m_hSurface, &kCaps);
    if (r != VK_SUCCESS)
    {
        ReportVkError("vkGetPhysicalDeviceSurfaceCapabilitiesKHR", r, __FILE__, __LINE__);
        return false;
    }
    VkExtent2D kExtent = kCaps.currentExtent;
    // The drawable's size where allowed: MoltenVK's currentExtent lags a resize, leaving the image in a corner.
    uint32_t uiDrawW = 0, uiDrawH = 0;
    if (kExtent.width != 0xFFFFFFFF && platform::GetWindowClientSize(m_hWnd, uiDrawW, uiDrawH)
        && uiDrawW >= kCaps.minImageExtent.width && uiDrawW <= kCaps.maxImageExtent.width
        && uiDrawH >= kCaps.minImageExtent.height && uiDrawH <= kCaps.maxImageExtent.height)
        kExtent = {uiDrawW, uiDrawH};
    if (kExtent.width == 0xFFFFFFFF)
    {
        kExtent.width = std::min(std::max(m_kParams.BackBufferWidth, kCaps.minImageExtent.width), kCaps.maxImageExtent.width);
        kExtent.height =
            std::min(std::max(m_kParams.BackBufferHeight, kCaps.minImageExtent.height), kCaps.maxImageExtent.height);
    }
    if (!(kCaps.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_DST_BIT))
    {
        static int s_iWarned;
        if (!s_iWarned++)
            Log("Vulkan: swapchain images cannot be transfer destinations (present blit unsupported)");
        return false;
    }
    if (!kExtent.width || !kExtent.height)
        return false;  // minimised

    uint32_t uiCount = 0;
    vkGetPhysicalDeviceSurfaceFormatsKHR(m_hPhysical, m_hSurface, &uiCount, 0);
    std::vector<VkSurfaceFormatKHR> kFormats(uiCount);
    vkGetPhysicalDeviceSurfaceFormatsKHR(m_hPhysical, m_hSurface, &uiCount, kFormats.data());
    VkSurfaceFormatKHR kFormat = kFormats.empty() ? VkSurfaceFormatKHR{VK_FORMAT_B8G8R8A8_UNORM, VK_COLOR_SPACE_SRGB_NONLINEAR_KHR}
                                                  : kFormats[0];
    for (const VkSurfaceFormatKHR& f : kFormats)
        if ((f.format == VK_FORMAT_B8G8R8A8_UNORM || f.format == VK_FORMAT_R8G8B8A8_UNORM) &&
            f.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
        {
            kFormat = f;
            break;
        }
    {
        // Present is a blit from the back buffer: the swapchain format must be a blit destination.
        VkFormatProperties kProps;
        vkGetPhysicalDeviceFormatProperties(m_hPhysical, kFormat.format, &kProps);
        if (!(kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_BLIT_DST_BIT))
            for (const VkSurfaceFormatKHR& f : kFormats)
            {
                vkGetPhysicalDeviceFormatProperties(m_hPhysical, f.format, &kProps);
                if (kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_BLIT_DST_BIT)
                {
                    kFormat = f;
                    break;
                }
            }
        vkGetPhysicalDeviceFormatProperties(m_hPhysical, kFormat.format, &kProps);
        if (!(kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_BLIT_DST_BIT))
        {
            static int s_iWarned;
            if (!s_iWarned++)
                Log("Vulkan: no swapchain format is a blit destination; cannot present");
            return false;
        }
    }

    vkGetPhysicalDeviceSurfacePresentModesKHR(m_hPhysical, m_hSurface, &uiCount, 0);
    std::vector<VkPresentModeKHR> kModes(uiCount);
    vkGetPhysicalDeviceSurfacePresentModesKHR(m_hPhysical, m_hSurface, &uiCount, kModes.data());
    VkPresentModeKHR eMode = VK_PRESENT_MODE_FIFO_KHR;
    int iVSync = GetVSync(&m_uiVSyncSerial);
    if (iVSync == 0 || (iVSync < 0 && m_kParams.PresentationInterval == D3DPRESENT_INTERVAL_IMMEDIATE))
    {
        for (VkPresentModeKHR m : kModes)
            if (m == VK_PRESENT_MODE_IMMEDIATE_KHR)
                eMode = m;
        if (eMode == VK_PRESENT_MODE_FIFO_KHR)
            for (VkPresentModeKHR m : kModes)
                if (m == VK_PRESENT_MODE_MAILBOX_KHR)
                    eMode = m;
    }

    VkSwapchainKHR hOld = m_hSwapchain;
    VkSwapchainCreateInfoKHR kInfo = {VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR};
    kInfo.surface = m_hSurface;
    kInfo.minImageCount = std::max(kCaps.minImageCount, 3u);
    if (kCaps.maxImageCount)
        kInfo.minImageCount = std::min(kInfo.minImageCount, kCaps.maxImageCount);
    kInfo.imageFormat = kFormat.format;
    kInfo.imageColorSpace = kFormat.colorSpace;
    kInfo.imageExtent = kExtent;
    kInfo.imageArrayLayers = 1;
    kInfo.imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    kInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    kInfo.preTransform = kCaps.currentTransform;
    kInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    for (VkCompositeAlphaFlagBitsKHR e : {VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR, VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR,
                                          VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR, VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR})
        if (kCaps.supportedCompositeAlpha & e)
        {
            kInfo.compositeAlpha = e;
            break;
        }
    kInfo.presentMode = eMode;
    kInfo.clipped = VK_TRUE;
    kInfo.oldSwapchain = hOld;
    r = vkCreateSwapchainKHR(m_hDevice, &kInfo, 0, &m_hSwapchain);
    if (hOld)
    {
        for (VkImageView v : m_kSwapViews)
            if (v)
                vkDestroyImageView(m_hDevice, v, 0);
        m_kSwapViews.clear();
        for (VkSemaphore s : m_kPresentSems)
            vkDestroySemaphore(m_hDevice, s, 0);
        m_kPresentSems.clear();
        vkDestroySwapchainKHR(m_hDevice, hOld, 0);
    }
    if (r != VK_SUCCESS)
    {
        m_hSwapchain = VK_NULL_HANDLE;
        ReportVkError("vkCreateSwapchainKHR", r, __FILE__, __LINE__);
        return false;
    }
    vkGetSwapchainImagesKHR(m_hDevice, m_hSwapchain, &uiCount, 0);
    m_kSwapImages.resize(uiCount);
    vkGetSwapchainImagesKHR(m_hDevice, m_hSwapchain, &uiCount, m_kSwapImages.data());
    m_kSwapViews.resize(uiCount, VK_NULL_HANDLE);
    for (uint32_t i = 0; i < uiCount; i++)
    {
        VkImageViewCreateInfo kView = {VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
        kView.image = m_kSwapImages[i];
        kView.viewType = VK_IMAGE_VIEW_TYPE_2D;
        kView.format = kFormat.format;
        kView.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
        if (vkCreateImageView(m_hDevice, &kView, 0, &m_kSwapViews[i]) != VK_SUCCESS)
            m_kSwapViews[i] = VK_NULL_HANDLE;
    }
    m_kPresentSems.resize(uiCount);
    for (VkSemaphore& s : m_kPresentSems)
    {
        VkSemaphoreCreateInfo kSem = {VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
        vkCreateSemaphore(m_hDevice, &kSem, 0, &s);
    }
    m_kSwapExtent = kExtent;
    m_eSwapFormat = kFormat.format;
    m_bSwapchainDirty = false;
    static int s_iLogged;
    if (s_iLogged++ < 10)
        Log("Vulkan: swapchain %ux%u, %u images, format %d, present mode %d", kExtent.width, kExtent.height, uiCount,
            (int)kFormat.format, (int)eMode);
    return true;
}

void VulkanDevice::SwapBackBufferSamples()
{
    EndRendering();
    auto Swap = [](VkSurfaceObj* a, VkSurfaceObj* b) {
        std::swap(a->m_pStorage->img, b->m_pStorage->img);
        std::swap(a->m_pStorage->attachmentViews, b->m_pStorage->attachmentViews);
    };
    Swap(m_pBackBuffer, m_pBackBuffer1x);
    if (m_pAutoDepth && m_pAutoDepth1x)
        Swap(m_pAutoDepth, m_pAutoDepth1x);
    m_bBackBufferSingle = !m_bBackBufferSingle;
    m_bKeyStateDirty = m_bDynDirty = true;
}

static void RawBarrier(VkCommandBuffer hCmd, VkImage hImage, VkImageLayout eOld, VkImageLayout eNew)
{
    VkImageMemoryBarrier2 b = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
    // Swapchain image: acquired (the submission waits for the semaphore at the transfer stage) -> blit/render -> present.
    if (eOld == VK_IMAGE_LAYOUT_UNDEFINED)
    {
        b.srcStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
        b.srcAccessMask = 0;
    }
    else if (eOld == VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL)
    {
        b.srcStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
        b.srcAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
    }
    else
    {
        b.srcStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
        b.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    }
    if (eNew == VK_IMAGE_LAYOUT_PRESENT_SRC_KHR)
    {
        b.dstStageMask = VK_PIPELINE_STAGE_2_NONE;
        b.dstAccessMask = 0;
    }
    else if (eNew == VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL)
    {
        b.dstStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
        b.dstAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
    }
    else
    {
        b.dstStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
        b.dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    }
    b.oldLayout = eOld;
    b.newLayout = eNew;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.image = hImage;
    b.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    VkDependencyInfo d = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    d.imageMemoryBarrierCount = 1;
    d.pImageMemoryBarriers = &b;
    vkCmdPipelineBarrier2(hCmd, &d);
}

void VulkanDevice::SetGammaRamp(UINT iSwapChain, DWORD, const D3DGAMMARAMP* pRamp)
{
    if (iSwapChain || !pRamp)
        return;
    bool bId = true;
    for (uint32_t i = 0; i < 256; i++)
    {
        uint16_t kId = (uint16_t)(i * 257);
        if (pRamp->red[i] != kId || pRamp->green[i] != kId || pRamp->blue[i] != kId)
        {
            bId = false;
            break;
        }
    }
    EmitData(pRamp, sizeof(D3DGAMMARAMP), [this, bId](const void* p) {
        W_SetGammaRamp((const D3DGAMMARAMP*)p, bId);
    });
}

void VulkanDevice::W_SetGammaRamp(const D3DGAMMARAMP* pRamp, bool bIdentity)
{
    m_bGammaIdentity = bIdentity;
    m_kGammaRamp = *pRamp;
    if (!bIdentity)
    {
        for (uint32_t i = 0; i < 256; i++)
        {
            m_afGammaLut[i][0] = (float)pRamp->red[i] / 65535.0f;
            m_afGammaLut[i][1] = (float)pRamp->green[i] / 65535.0f;
            m_afGammaLut[i][2] = (float)pRamp->blue[i] / 65535.0f;
            m_afGammaLut[i][3] = 1.0f;
        }
    }
}

HRESULT VulkanDevice::W_Present(const RECT*, const RECT*, HWND, const RGNDATA*)
{
    if (m_bTracing)
    {
        TraceDumpRT("present");
        Trace("Present #%llu", (unsigned long long)m_uiPresents);
        fclose(m_pTrace);
        m_pTrace = 0;
        m_bTracing = false;
    }
    m_uiPresents++;
    if (m_uiTraceFrame && m_uiPresents == m_uiTraceFrame)
    {
        m_pTrace = fopen("VkTrace.log", "w");
        m_bTracing = m_pTrace != 0;
        m_uiTraceDump = 0;
        Trace("trace of frame %llu; RT0 %s DS %s", (unsigned long long)m_uiPresents, Describe(m_apRT[0]).c_str(),
              Describe(m_pDS).c_str());
    }
    EndRendering();
    MergePrewarmed();
    SwapInOptimizedPipelines();
    if (!m_kShotPath.empty())
    {
        HRESULT hr = SaveSurfaceToFile(m_kShotPath.c_str(), m_pBackBuffer);
        Log("RHI: screenshot %s: %s (0x%08X)", m_kShotPath.c_str(), SUCCEEDED(hr) ? "written" : "FAILED", (unsigned)hr);
        m_kShotPath.clear();
    }
    uint32_t w = 0, h = 0;
    bool bVisible = platform::GetWindowClientSize(m_hWnd, w, h);
    uint32_t uiVSyncSerial = 0;
    GetVSync(&uiVSyncSerial);
    if (uiVSyncSerial != m_uiVSyncSerial)
        m_bSwapchainDirty = true;
    if (bVisible && (m_bSwapchainDirty || !m_hSwapchain || w != m_kSwapExtent.width || h != m_kSwapExtent.height))
    {
        static int s_iLogged;
        if (s_iLogged++ < 10)
            Log("Vulkan: swapchain recreate: window %ux%u, swapchain %ux%u, dirty %d", w, h, m_kSwapExtent.width,
                m_kSwapExtent.height, (int)m_bSwapchainDirty);
        vkDeviceWaitIdle(m_hDevice);
        CreateSwapchain();
    }
    uint32_t uiImage = 0;
    VkResult r = VK_ERROR_OUT_OF_DATE_KHR;
    if (bVisible && m_hSwapchain)
    {
        g_pWorkerStage = "acquire";
        int64_t tAcquire = Ticks();
        r = vkAcquireNextImageKHR(m_hDevice, m_hSwapchain, UINT64_MAX, Frame().acquire, VK_NULL_HANDLE, &uiImage);
        m_kProf.acquireTicks += Ticks() - tAcquire;
        m_kProf.acquiredAt = Ticks();
        g_pWorkerStage = "recording";
    }
    if (r != VK_SUCCESS && r != VK_SUBOPTIMAL_KHR)
    {
        if (r != VK_ERROR_OUT_OF_DATE_KHR)
            ReportVkError("vkAcquireNextImageKHR", r, __FILE__, __LINE__);
        m_bSwapchainDirty = true;
        if (m_bBackBufferSingle)
            SwapBackBufferSamples();
        m_bSubmittingFrame = true;
        Submit(false, VK_NULL_HANDLE);
        m_bSubmittingFrame = false;
        m_uiFrameDraws = 0;
        ProfFrameEnd(0);
        return D3D_OK;
    }
    VkCommandBuffer hCmd = MainCmd();
    GpuImage& kBackMS = m_pBackBuffer->m_pStorage->img;
    kBackMS.lastUse = kBackMS.lastMainUse = m_uiSerial;
    GpuImage& kBack = kBackMS.samples > 1 ? *ResolveForRead(hCmd, kBackMS) : kBackMS;
    VkImage hSwap = m_kSwapImages[uiImage];
    // Keep the back buffer's aspect: scale to fit and clear the bars.
    uint32_t uiDstW = m_kSwapExtent.width, uiDstH = m_kSwapExtent.height;
    if ((uint64_t)kBack.width * m_kSwapExtent.height > (uint64_t)kBack.height * m_kSwapExtent.width)
        uiDstH = std::max(1u, (uint32_t)((uint64_t)m_kSwapExtent.width * kBack.height / kBack.width));
    else
        uiDstW = std::max(1u, (uint32_t)((uint64_t)m_kSwapExtent.height * kBack.width / kBack.height));
    int32_t iDstX = (int32_t)(m_kSwapExtent.width - uiDstW) / 2, iDstY = (int32_t)(m_kSwapExtent.height - uiDstH) / 2;
    bool bBars = uiDstW != m_kSwapExtent.width || uiDstH != m_kSwapExtent.height;
    bool bSame = kBack.width == uiDstW && kBack.height == uiDstH;
    VkFormatProperties kBackProps;
    vkGetPhysicalDeviceFormatProperties(m_hPhysical, kBack.format, &kBackProps);
    bool bLinear = !bSame && (kBackProps.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT);
    if (!m_bGammaIdentity && kBack.sampledView && uiImage < m_kSwapViews.size() && m_kSwapViews[uiImage] && EnsureGammaPass())
    {
        if (bBars)
        {
            RawBarrier(hCmd, hSwap, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
            VkClearColorValue kBlack = {};
            VkImageSubresourceRange kRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
            vkCmdClearColorImage(hCmd, hSwap, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &kBlack, 1, &kRange);
            RawBarrier(hCmd, hSwap, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        }
        else
            RawBarrier(hCmd, hSwap, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        Transition(hCmd, kBack, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        VkBuffer hUboBuf = VK_NULL_HANDLE;
        VkDeviceSize uiUboOff = 0;
        uint8_t* pMapped = nullptr;
        VkDeviceSize uiAlign = std::max<VkDeviceSize>(256, m_kProps.limits.minUniformBufferOffsetAlignment);
        if (RingAlloc(sizeof(m_afGammaLut), uiAlign, hUboBuf, uiUboOff, pMapped))
        {
            memcpy(pMapped, m_afGammaLut, sizeof(m_afGammaLut));
            VkRenderingAttachmentInfo kAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
            kAtt.imageView = m_kSwapViews[uiImage];
            kAtt.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
            kAtt.loadOp = bBars ? VK_ATTACHMENT_LOAD_OP_LOAD : VK_ATTACHMENT_LOAD_OP_DONT_CARE;
            kAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
            VkRenderingInfo kPass = {VK_STRUCTURE_TYPE_RENDERING_INFO};
            kPass.renderArea = {{0, 0}, m_kSwapExtent};
            kPass.layerCount = 1;
            kPass.colorAttachmentCount = 1;
            kPass.pColorAttachments = &kAtt;
            vkCmdBeginRendering(hCmd, &kPass);
            vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hGammaPipeline);
            VkViewport vp = {(float)iDstX, (float)iDstY, (float)uiDstW, (float)uiDstH, 0.0f, 1.0f};
            VkRect2D sc = {{iDstX, iDstY}, {uiDstW, uiDstH}};
            vkCmdSetViewport(hCmd, 0, 1, &vp);
            vkCmdSetScissor(hCmd, 0, 1, &sc);
            VkDescriptorImageInfo kImgInfo = {bLinear ? m_hGammaSamplerLinear : m_hGammaSamplerNearest, kBack.sampledView,
                                              VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
            VkDescriptorBufferInfo kBufInfo = {hUboBuf, uiUboOff, sizeof(m_afGammaLut)};
            VkWriteDescriptorSet akWrites[2] = {{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET}, {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET}};
            akWrites[0].dstBinding = 0;
            akWrites[0].descriptorCount = 1;
            akWrites[0].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            akWrites[0].pImageInfo = &kImgInfo;
            akWrites[1].dstBinding = 1;
            akWrites[1].descriptorCount = 1;
            akWrites[1].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
            akWrites[1].pBufferInfo = &kBufInfo;
            vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hGammaPipeLayout, 0, 2, akWrites);
            vkCmdDraw(hCmd, 3, 1, 0, 0);
            vkCmdEndRendering(hCmd);
            RawBarrier(hCmd, hSwap, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
            m_hBoundPipeline = VK_NULL_HANDLE;
            m_bDynValid = m_bPushValid = false;
        }
        else
        {
            Transition(hCmd, kBack, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
            RawBarrier(hCmd, hSwap, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
            VkImageBlit kBlit = {};
            kBlit.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
            kBlit.srcOffsets[1] = {(int32_t)kBack.width, (int32_t)kBack.height, 1};
            kBlit.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
            kBlit.dstOffsets[0] = {iDstX, iDstY, 0};
            kBlit.dstOffsets[1] = {iDstX + (int32_t)uiDstW, iDstY + (int32_t)uiDstH, 1};
            vkCmdBlitImage(hCmd, kBack.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, hSwap, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                           1, &kBlit, bLinear ? VK_FILTER_LINEAR : VK_FILTER_NEAREST);
            RawBarrier(hCmd, hSwap, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
        }
    }
    else
    {
        Transition(hCmd, kBack, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        RawBarrier(hCmd, hSwap, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        VkImageBlit kBlit = {};
        kBlit.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        kBlit.srcOffsets[1] = {(int32_t)kBack.width, (int32_t)kBack.height, 1};
        kBlit.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        if (bBars)
        {
            VkClearColorValue kBlack = {};
            VkImageSubresourceRange kRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
            vkCmdClearColorImage(hCmd, hSwap, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &kBlack, 1, &kRange);
            RawBarrier(hCmd, hSwap, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        }
        kBlit.dstOffsets[0] = {iDstX, iDstY, 0};
        kBlit.dstOffsets[1] = {iDstX + (int32_t)uiDstW, iDstY + (int32_t)uiDstH, 1};
        vkCmdBlitImage(hCmd, kBack.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, hSwap, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                       1, &kBlit, bLinear ? VK_FILTER_LINEAR : VK_FILTER_NEAREST);
        RawBarrier(hCmd, hSwap, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
    }
    if (m_bBackBufferSingle)
        SwapBackBufferSamples();  // the next frame's scene is multisampled again
    VkSemaphore hPresentSem = m_kPresentSems[uiImage];
    int64_t tPresent = Ticks();
    m_bSubmittingFrame = true;
    Submit(true, hPresentSem);
    m_bSubmittingFrame = false;
    int64_t tQueuePresent = Ticks();
    VkPresentInfoKHR kPresent = {VK_STRUCTURE_TYPE_PRESENT_INFO_KHR};
    kPresent.waitSemaphoreCount = 1;
    kPresent.pWaitSemaphores = &hPresentSem;
    kPresent.swapchainCount = 1;
    kPresent.pSwapchains = &m_hSwapchain;
    kPresent.pImageIndices = &uiImage;
    g_pWorkerStage = "present";
    r = vkQueuePresentKHR(m_hQueue, &kPresent);
    g_pWorkerStage = "recording";
    if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_SUBOPTIMAL_KHR)
        m_bSwapchainDirty = true;
    else if (r != VK_SUCCESS)
        ReportVkError("vkQueuePresentKHR", r, __FILE__, __LINE__);
    m_iTicksPresent += Ticks() - tPresent;
    m_kProf.presentTicks += Ticks() - tQueuePresent;
    m_kProf.presentAt = Ticks();
    StagingTrim();
    static uint64_t s_uiPresents;
    int64_t iNow = Ticks();
    if (m_iFrameStart)
        m_iTicksFrame += iNow - m_iFrameStart;
    ProfFrameEnd(m_iFrameStart ? iNow - m_iFrameStart : 0);
    m_iFrameStart = iNow;
    {
        // stats overlay: this frame's share of the running totals below
        static int64_t s_iPrevFence, s_iPrevPresent;
        g_aStatFence += m_iTicksFence - s_iPrevFence;
        g_aTotalFenceTicks += m_iTicksFence - s_iPrevFence;
        g_aTotalPresents++;
        g_aStatPresent += m_iTicksPresent - s_iPrevPresent;
        g_aStatDraws += m_uiFrameDraws;
        g_aStatFrames++;
        g_aStatPipelines = (uint32_t)m_kPipelines.size();
        g_aStatDeviceBytes = (uint64_t)(m_aMemAllocated.load() - m_aMemFreed.load());
        s_iPrevFence = m_iTicksFence;
        s_iPrevPresent = m_iTicksPresent;
        if ((s_uiPresents + 1) % 1000 == 0 && m_iTicksFrame)
            s_iPrevFence = s_iPrevPresent = 0;   // the totals restart below
    }
    if ((s_uiPresents + 1) % 1000 == 0 && m_iTicksFrame)
    {
        LARGE_INTEGER kFreq;
        QueryPerformanceFrequency(&kFreq);
        double f = 1000.0 / (double)kFreq.QuadPart / 1000.0;  // ms per frame over 1000 frames
        Log("Vulkan: per frame: total %.3f ms, draws %.3f ms, fence wait %.3f ms, present %.3f ms",
            m_iTicksFrame * f, m_iTicksDraw * f, m_iTicksFence * f, m_iTicksPresent * f);
        m_iTicksFrame = m_iTicksDraw = m_iTicksFence = m_iTicksPresent = 0;
    }
    if ((s_uiPresents + 1) % 5000 == 0)
        LogMemory("periodic");
    else if ((s_uiPresents & 31) == 0)
    {
        // New peaks of process private memory (32 MB steps) are logged with the breakdown.
        static uint64_t s_uiPeak;
        PROCESS_MEMORY_COUNTERS_EX kPmc = {sizeof(kPmc)};
        K32GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&kPmc, sizeof(kPmc));
        if (kPmc.PrivateUsage > s_uiPeak + (32u << 20))
        {
            s_uiPeak = kPmc.PrivateUsage;
            LogMemory("peak");
        }
    }
    if (++s_uiPresents <= 3 || (s_uiPresents % 1000) == 0)
        Log("Vulkan: present #%llu (%u draws this frame, %llu total, %zu pipelines)", (unsigned long long)s_uiPresents,
            m_uiFrameDraws, (unsigned long long)m_uiDrawCount, m_kPipelines.size());
    m_uiFrameDraws = 0;
    return D3D_OK;
}

HRESULT VulkanDevice::W_Reset(D3DPRESENT_PARAMETERS* pParams)
{
    if (!pParams)
        return D3DERR_INVALIDCALL;
    FlushAndWait();
    vkDeviceWaitIdle(m_hDevice);
    Log("Vulkan: Reset to %ux%u", pParams->BackBufferWidth, pParams->BackBufferHeight);
    for (uint32_t i = 0; i < kMaxRenderTargets; i++)
        if (m_apRT[i])
        {
            m_apRT[i]->Release();
            m_apRT[i] = 0;
        }
    if (m_pDS)
    {
        m_pDS->Release();
        m_pDS = 0;
    }
    if (m_bBackBufferSingle)
        SwapBackBufferSamples();
    if (m_pBackBuffer)
        m_pBackBuffer->Release();
    if (m_pAutoDepth)
        m_pAutoDepth->Release();
    if (m_pBackBuffer1x)
        m_pBackBuffer1x->Release();
    if (m_pAutoDepth1x)
        m_pAutoDepth1x->Release();
    m_pBackBuffer = m_pAutoDepth = m_pBackBuffer1x = m_pAutoDepth1x = 0;
    m_kParams = *pParams;
    if (!m_kParams.BackBufferWidth || !m_kParams.BackBufferHeight)
    {
        uint32_t w = 640, h = 480;
        platform::GetWindowClientSize(m_hWnd, w, h);
        m_kParams.BackBufferWidth = w;
        m_kParams.BackBufferHeight = h;
    }
    if (m_kParams.BackBufferFormat == D3DFMT_UNKNOWN)
        m_kParams.BackBufferFormat = D3DFMT_X8R8G8B8;
    *pParams = m_kParams;
    ResetDeviceState(this);
    std::string kError;
    if (!CreateBackBuffer(kError))
    {
        Log("Vulkan: Reset failed: %s", kError.c_str());
        return D3DERR_DEVICELOST;
    }
    vkDeviceWaitIdle(m_hDevice);
    DestroySwapchain();
    m_bSwapchainDirty = true;
    return D3D_OK;
}

HRESULT VulkanDevice::GetBackBuffer(UINT iSwapChain, UINT iBackBuffer, D3DBACKBUFFER_TYPE, Surface** pp)
{
    std::lock_guard<DeviceMutex> kLock(m_kMutex);
    if (iSwapChain || iBackBuffer || !pp || !m_pBackBuffer)
        return D3DERR_INVALIDCALL;
    m_pBackBuffer->AddRef();
    *pp = m_pBackBuffer;
    return D3D_OK;
}

HRESULT VulkanDevice::GetDisplayMode(UINT, D3DDISPLAYMODE* pMode)
{
    return m_pInstance->GetAdapterDisplayMode(0, pMode);
}

HRESULT VulkanDevice::GetDeviceCaps(D3DCAPS9* pCaps)
{
    return m_pInstance->GetDeviceCaps(0, D3DDEVTYPE_HAL, pCaps);
}

// ---- plain state --------------------------------------------------------------------------------------------------

static DWORD FloatBits(float f)
{
    DWORD d;
    memcpy(&d, &f, 4);
    return d;
}

void ResetDeviceState(VulkanDevice* d)
{
    memset(d->m_adwRS, 0, sizeof(d->m_adwRS));
    DWORD* rs = d->m_adwRS;
    rs[D3DRS_ZENABLE] = d->m_kParams.EnableAutoDepthStencil ? D3DZB_TRUE : D3DZB_FALSE;
    rs[D3DRS_FILLMODE] = D3DFILL_SOLID;
    rs[D3DRS_SHADEMODE] = D3DSHADE_GOURAUD;
    rs[D3DRS_ZWRITEENABLE] = TRUE;
    rs[D3DRS_ALPHATESTENABLE] = FALSE;
    rs[D3DRS_LASTPIXEL] = TRUE;
    rs[D3DRS_SRCBLEND] = D3DBLEND_ONE;
    rs[D3DRS_DESTBLEND] = D3DBLEND_ZERO;
    rs[D3DRS_CULLMODE] = D3DCULL_CCW;
    rs[D3DRS_ZFUNC] = D3DCMP_LESSEQUAL;
    rs[D3DRS_ALPHAREF] = 0;
    rs[D3DRS_ALPHAFUNC] = D3DCMP_ALWAYS;
    rs[D3DRS_DITHERENABLE] = FALSE;
    rs[D3DRS_ALPHABLENDENABLE] = FALSE;
    rs[D3DRS_FOGENABLE] = FALSE;
    rs[D3DRS_SPECULARENABLE] = FALSE;
    rs[D3DRS_FOGCOLOR] = 0;
    rs[D3DRS_FOGTABLEMODE] = D3DFOG_NONE;
    rs[D3DRS_FOGSTART] = FloatBits(0.0f);
    rs[D3DRS_FOGEND] = FloatBits(1.0f);
    rs[D3DRS_FOGDENSITY] = FloatBits(1.0f);
    rs[D3DRS_RANGEFOGENABLE] = FALSE;
    rs[D3DRS_STENCILENABLE] = FALSE;
    rs[D3DRS_STENCILFAIL] = D3DSTENCILOP_KEEP;
    rs[D3DRS_STENCILZFAIL] = D3DSTENCILOP_KEEP;
    rs[D3DRS_STENCILPASS] = D3DSTENCILOP_KEEP;
    rs[D3DRS_STENCILFUNC] = D3DCMP_ALWAYS;
    rs[D3DRS_STENCILREF] = 0;
    rs[D3DRS_STENCILMASK] = 0xFFFFFFFF;
    rs[D3DRS_STENCILWRITEMASK] = 0xFFFFFFFF;
    rs[D3DRS_TEXTUREFACTOR] = 0xFFFFFFFF;
    rs[D3DRS_CLIPPING] = TRUE;
    rs[D3DRS_LIGHTING] = TRUE;
    rs[D3DRS_AMBIENT] = 0;
    rs[D3DRS_FOGVERTEXMODE] = D3DFOG_NONE;
    rs[D3DRS_COLORVERTEX] = TRUE;
    rs[D3DRS_LOCALVIEWER] = TRUE;
    rs[D3DRS_NORMALIZENORMALS] = FALSE;
    rs[D3DRS_DIFFUSEMATERIALSOURCE] = D3DMCS_COLOR1;
    rs[D3DRS_SPECULARMATERIALSOURCE] = D3DMCS_COLOR2;
    rs[D3DRS_AMBIENTMATERIALSOURCE] = D3DMCS_MATERIAL;
    rs[D3DRS_EMISSIVEMATERIALSOURCE] = D3DMCS_MATERIAL;
    rs[D3DRS_VERTEXBLEND] = D3DVBF_DISABLE;
    rs[D3DRS_CLIPPLANEENABLE] = 0;
    rs[D3DRS_POINTSIZE] = FloatBits(1.0f);
    rs[D3DRS_POINTSIZE_MIN] = FloatBits(1.0f);
    rs[D3DRS_POINTSIZE_MAX] = FloatBits(64.0f);
    rs[D3DRS_POINTSCALE_A] = FloatBits(1.0f);
    rs[D3DRS_MULTISAMPLEANTIALIAS] = TRUE;
    rs[D3DRS_MULTISAMPLEMASK] = 0xFFFFFFFF;
    rs[D3DRS_COLORWRITEENABLE] = 0xF;
    rs[D3DRS_BLENDOP] = D3DBLENDOP_ADD;
    rs[D3DRS_SCISSORTESTENABLE] = FALSE;
    rs[D3DRS_SLOPESCALEDEPTHBIAS] = 0;
    rs[D3DRS_TWOSIDEDSTENCILMODE] = FALSE;
    rs[D3DRS_CCW_STENCILFAIL] = D3DSTENCILOP_KEEP;
    rs[D3DRS_CCW_STENCILZFAIL] = D3DSTENCILOP_KEEP;
    rs[D3DRS_CCW_STENCILPASS] = D3DSTENCILOP_KEEP;
    rs[D3DRS_CCW_STENCILFUNC] = D3DCMP_ALWAYS;
    rs[D3DRS_COLORWRITEENABLE1] = 0xF;
    rs[D3DRS_COLORWRITEENABLE2] = 0xF;
    rs[D3DRS_COLORWRITEENABLE3] = 0xF;
    rs[D3DRS_BLENDFACTOR] = 0xFFFFFFFF;
    rs[D3DRS_DEPTHBIAS] = 0;
    rs[D3DRS_SEPARATEALPHABLENDENABLE] = FALSE;
    rs[D3DRS_SRCBLENDALPHA] = D3DBLEND_ONE;
    rs[D3DRS_DESTBLENDALPHA] = D3DBLEND_ZERO;
    rs[D3DRS_BLENDOPALPHA] = D3DBLENDOP_ADD;

    memset(d->m_adwTSS, 0, sizeof(d->m_adwTSS));
    for (DWORD i = 0; i < 8; i++)
    {
        DWORD* t = d->m_adwTSS[i];
        t[D3DTSS_COLOROP] = i == 0 ? D3DTOP_MODULATE : D3DTOP_DISABLE;
        t[D3DTSS_COLORARG1] = D3DTA_TEXTURE;
        t[D3DTSS_COLORARG2] = D3DTA_CURRENT;
        t[D3DTSS_ALPHAOP] = i == 0 ? D3DTOP_SELECTARG1 : D3DTOP_DISABLE;
        t[D3DTSS_ALPHAARG1] = D3DTA_TEXTURE;
        t[D3DTSS_ALPHAARG2] = D3DTA_CURRENT;
        t[D3DTSS_TEXCOORDINDEX] = i;
        t[D3DTSS_COLORARG0] = D3DTA_CURRENT;
        t[D3DTSS_ALPHAARG0] = D3DTA_CURRENT;
        t[D3DTSS_RESULTARG] = D3DTA_CURRENT;
        t[D3DTSS_TEXTURETRANSFORMFLAGS] = D3DTTFF_DISABLE;
    }
    for (DWORD i = 0; i < kMaxTextureStages; i++)
    {
        DWORD* s = d->m_adwSS[i];
        memset(s, 0, sizeof(d->m_adwSS[i]));
        s[D3DSAMP_ADDRESSU] = s[D3DSAMP_ADDRESSV] = s[D3DSAMP_ADDRESSW] = D3DTADDRESS_WRAP;
        s[D3DSAMP_MAGFILTER] = s[D3DSAMP_MINFILTER] = D3DTEXF_POINT;
        s[D3DSAMP_MIPFILTER] = D3DTEXF_NONE;
        s[D3DSAMP_MAXANISOTROPY] = 1;
    }
    for (BaseTexture*& p : d->m_apTextures)
        if (p)
        {
            p->Release();
            p = 0;
        }
    for (VkSampler& s : d->m_ahStageSampler)
        s = VK_NULL_HANDLE;
    for (VulkanDevice::StageTex& s : d->m_akStageTex)
        s = VulkanDevice::StageTex();
    d->m_bKeyStateDirty = d->m_bDynDirty = true;
    D3DMATRIX kIdentity = {};
    kIdentity._11 = kIdentity._22 = kIdentity._33 = kIdentity._44 = 1.0f;
    for (D3DMATRIX& m : d->m_akTransforms)
        m = kIdentity;
    memset(&d->m_kMaterial, 0, sizeof(d->m_kMaterial));
    d->m_kLights.clear();
    d->m_kLightEnabled.clear();
    memset(d->m_aafClipPlanes, 0, sizeof(d->m_aafClipPlanes));
    memset(d->m_afVSConstF, 0, sizeof(d->m_afVSConstF));
    memset(d->m_aiVSConstI, 0, sizeof(d->m_aiVSConstI));
    memset(d->m_afPSConstF, 0, sizeof(d->m_afPSConstF));
    memset(d->m_aiPSConstI, 0, sizeof(d->m_aiPSConstI));
    d->m_uiVSConstB = d->m_uiPSConstB = 0;
    for (VulkanDevice::Stream& s : d->m_akStreams)
    {
        if (s.vb)
            s.vb->Release();
        s = VulkanDevice::Stream();
    }
    if (d->m_pIB)
        d->m_pIB->Release();
    d->m_pIB = 0;
    if (d->m_pDecl)
        d->m_pDecl->Release();
    d->m_pDecl = 0;
    d->m_dwFVF = 0;
    if (d->m_pVS)
        d->m_pVS->Release();
    d->m_pVS = 0;
    if (d->m_pPS)
        d->m_pPS->Release();
    d->m_pPS = 0;
    d->m_bVSConstDirty = d->m_bPSConstDirty = d->m_bRSBlockDirty = d->m_bFFDirty = true;
}

HRESULT VulkanDevice::W_SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix)
{
    if ((DWORD)State >= 512 || !pMatrix)
        return D3DERR_INVALIDCALL;
    m_akTransforms[State] = *pMatrix;
    m_bFFDirty = true;
    return D3D_OK;
}


HRESULT VulkanDevice::W_SetViewport(const D3DVIEWPORT9* pViewport)
{
    m_bKeyStateDirty = m_bDynDirty = true;
    if (!pViewport)
        return D3DERR_INVALIDCALL;
    m_kViewport = *pViewport;
    m_bFFDirty = true;
    return D3D_OK;
}


HRESULT VulkanDevice::W_SetMaterial(const D3DMATERIAL9* pMaterial)
{
    if (!pMaterial)
        return D3DERR_INVALIDCALL;
    m_kMaterial = *pMaterial;
    m_bFFDirty = true;
    return D3D_OK;
}


HRESULT VulkanDevice::W_SetLight(DWORD Index, const D3DLIGHT9* pLight)
{
    if (!pLight || Index > 4096)
        return D3DERR_INVALIDCALL;
    if (Index >= m_kLights.size())
    {
        D3DLIGHT9 kDefault = {};
        kDefault.Type = D3DLIGHT_DIRECTIONAL;
        kDefault.Diffuse.r = kDefault.Diffuse.g = kDefault.Diffuse.b = 1.0f;
        kDefault.Direction.z = 1.0f;
        m_kLights.resize(Index + 1, kDefault);
        m_kLightEnabled.resize(Index + 1, false);
    }
    m_kLights[Index] = *pLight;
    m_bFFDirty = true;
    return D3D_OK;
}


HRESULT VulkanDevice::W_LightEnable(DWORD Index, BOOL Enable)
{
    if (Index > 4096)
        return D3DERR_INVALIDCALL;
    if (Index >= m_kLights.size())
    {
        D3DLIGHT9 kDefault = {};
        kDefault.Type = D3DLIGHT_DIRECTIONAL;
        kDefault.Diffuse.r = kDefault.Diffuse.g = kDefault.Diffuse.b = 1.0f;
        kDefault.Direction.z = 1.0f;
        m_kLights.resize(Index + 1, kDefault);
        m_kLightEnabled.resize(Index + 1, false);
    }
    m_kLightEnabled[Index] = Enable != FALSE;
    m_bFFDirty = true;
    return D3D_OK;
}

HRESULT VulkanDevice::W_SetClipPlane(DWORD Index, const float* pPlane)
{
    if (Index >= 6 || !pPlane)
        return D3DERR_INVALIDCALL;
    memcpy(m_aafClipPlanes[Index], pPlane, 16);
    m_bRSBlockDirty = true;
    return D3D_OK;
}

HRESULT VulkanDevice::W_SetRenderState(D3DRENDERSTATETYPE State, DWORD Value)
{
    if ((DWORD)State >= 256)
        return D3DERR_INVALIDCALL;
    if (m_adwRS[State] != Value)
    {
        m_adwRS[State] = Value;
        m_bKeyStateDirty = m_bDynDirty = true;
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
        case D3DRS_CLIPPLANEENABLE:
            m_bRSBlockDirty = true;
            break;
        default:
            break;
        }
        m_bFFDirty = true;
    }
    return D3D_OK;
}


static int StageIndex(DWORD Stage)
{
    if (Stage < 16)
        return (int)Stage;
    if (Stage >= D3DVERTEXTEXTURESAMPLER0 && Stage <= D3DVERTEXTEXTURESAMPLER3)
        return 16 + (int)(Stage - D3DVERTEXTEXTURESAMPLER0);
    return -1;
}

HRESULT VulkanDevice::W_SetTexture(DWORD Stage, BaseTexture* pTexture)
{
    int i = StageIndex(Stage);
    if (i < 0)
        return D3D_OK;  // displacement map sampler: ignored
    if (pTexture)
        pTexture->AddRef();
    if (m_apTextures[i])
        m_apTextures[i]->Release();
    m_apTextures[i] = pTexture;
    m_akStageTex[i].storage = StorageOf(pTexture);
    m_akStageTex[i].type = !pTexture ? DxsoSamplerType::None
                           : pTexture->GetType() == D3DRTYPE_CUBETEXTURE ? DxsoSamplerType::Cube
                           : pTexture->GetType() == D3DRTYPE_VOLUMETEXTURE ? DxsoSamplerType::Volume
                                                                            : DxsoSamplerType::Tex2D;
    m_bFFDirty = true;
    return D3D_OK;
}


HRESULT VulkanDevice::W_SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value)
{
    if (Stage >= 8 || (DWORD)Type >= 33)
        return D3DERR_INVALIDCALL;
    if (m_adwTSS[Stage][Type] == Value)
        return D3D_OK;
    m_adwTSS[Stage][Type] = Value;
    m_bFFDirty = true;
    if ((Type >= D3DTSS_BUMPENVMAT00 && Type <= D3DTSS_BUMPENVMAT11) || Type == D3DTSS_BUMPENVLSCALE ||
        Type == D3DTSS_BUMPENVLOFFSET)
        m_bRSBlockDirty = true;  // bump-env matrices live in the render-state block
    return D3D_OK;
}


HRESULT VulkanDevice::W_SetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value)
{
    int i = StageIndex(Sampler);
    if (i < 0 || (DWORD)Type >= 14)
        return D3D_OK;
    if (m_adwSS[i][Type] != Value)
    {
        m_adwSS[i][Type] = Value;
        m_ahStageSampler[i] = VK_NULL_HANDLE;
    }
    return D3D_OK;
}


HRESULT VulkanDevice::W_SetScissorRect(const RECT* pRect)
{
    m_bKeyStateDirty = m_bDynDirty = true;
    if (!pRect)
        return D3DERR_INVALIDCALL;
    m_kScissor = *pRect;
    return D3D_OK;
}

HRESULT VulkanDevice::W_SetVertexDeclaration(VertexDeclaration* pDecl)
{
    VkVertexDeclObj* p = static_cast<VkVertexDeclObj*>(pDecl);
    if (p)
        p->AddRef();
    if (m_pDecl)
        m_pDecl->Release();
    m_pDecl = p;
    m_dwFVF = 0;
    m_bFFDirty = true;
    return D3D_OK;
}



HRESULT VulkanDevice::W_SetVertexShader(VertexShader* pShader)
{
    VkVertexShaderObj* p = static_cast<VkVertexShaderObj*>(pShader);
    if (p)
        p->AddRef();
    if (m_pVS)
        m_pVS->Release();
    m_pVS = p;
    return D3D_OK;
}


HRESULT VulkanDevice::W_SetPixelShader(PixelShader* pShader)
{
    VkPixelShaderObj* p = static_cast<VkPixelShaderObj*>(pShader);
    if (p)
        p->AddRef();
    if (m_pPS)
        m_pPS->Release();
    m_pPS = p;
    return D3D_OK;
}


template <class T>
static HRESULT SetConsts(T* pDst, UINT uiMax, UINT uiStart, const T* pSrc, UINT uiCount, bool& bDirty)
{
    if (!pSrc || uiStart >= uiMax)
        return D3DERR_INVALIDCALL;
    if (uiStart + uiCount > uiMax)
        uiCount = uiMax - uiStart;
    if (memcmp(pDst + uiStart * 4, pSrc, uiCount * 4 * sizeof(T)))
    {
        memcpy(pDst + uiStart * 4, pSrc, uiCount * 4 * sizeof(T));
        bDirty = true;
    }
    return D3D_OK;
}

HRESULT VulkanDevice::W_SetVertexShaderConstantF(UINT s, const float* p, UINT n)
{
    return SetConsts(&m_afVSConstF[0][0], 256, s, p, n, m_bVSConstDirty);
}
HRESULT VulkanDevice::W_SetVertexShaderConstantI(UINT s, const int* p, UINT n)
{
    return SetConsts(&m_aiVSConstI[0][0], 16, s, p, n, m_bVSConstDirty);
}
HRESULT VulkanDevice::W_SetVertexShaderConstantB(UINT s, const BOOL* p, UINT n)
{
    if (!p)
        return D3DERR_INVALIDCALL;
    for (UINT i = 0; i < n && s + i < 16; i++)
        m_uiVSConstB = p[i] ? (m_uiVSConstB | (1u << (s + i))) : (m_uiVSConstB & ~(1u << (s + i)));
    m_bVSConstDirty = true;
    return D3D_OK;
}
HRESULT VulkanDevice::W_SetPixelShaderConstantF(UINT s, const float* p, UINT n)
{
    return SetConsts(&m_afPSConstF[0][0], 224, s, p, n, m_bPSConstDirty);
}
HRESULT VulkanDevice::W_SetPixelShaderConstantI(UINT s, const int* p, UINT n)
{
    return SetConsts(&m_aiPSConstI[0][0], 16, s, p, n, m_bPSConstDirty);
}
HRESULT VulkanDevice::W_SetPixelShaderConstantB(UINT s, const BOOL* p, UINT n)
{
    if (!p)
        return D3DERR_INVALIDCALL;
    for (UINT i = 0; i < n && s + i < 16; i++)
        m_uiPSConstB = p[i] ? (m_uiPSConstB | (1u << (s + i))) : (m_uiPSConstB & ~(1u << (s + i)));
    m_bPSConstDirty = true;
    return D3D_OK;
}

HRESULT VulkanDevice::W_SetStreamSource(UINT StreamNumber, VertexBuffer* pStreamData, UINT OffsetInBytes, UINT Stride)
{
    if (StreamNumber >= kMaxStreams)
        return D3DERR_INVALIDCALL;
    VkVertexBufferObj* p = static_cast<VkVertexBufferObj*>(pStreamData);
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

HRESULT VulkanDevice::W_SetIndices(IndexBuffer* pIndexData)
{
    VkIndexBufferObj* p = static_cast<VkIndexBufferObj*>(pIndexData);
    if (p)
        p->AddRef();
    if (m_pIB)
        m_pIB->Release();
    m_pIB = p;
    return D3D_OK;
}

}  // namespace vk
}  // namespace rhi

namespace rhi
{
void GetFrameTotals(uint64_t& auiPresents, double& afGpuWaitMs)
{
    LARGE_INTEGER kFreq;
    QueryPerformanceFrequency(&kFreq);
    auiPresents = vk::g_aTotalPresents.load();
    afGpuWaitMs = (double)vk::g_aTotalFenceTicks.load() * 1000.0 / (double)kFreq.QuadPart;
}

FrameStats TakeFrameStats()
{
    LARGE_INTEGER kFreq;
    QueryPerformanceFrequency(&kFreq);
    double f = 1000.0 / (double)kFreq.QuadPart;
    FrameStats k;
    k.fFenceMs = (double)vk::g_aStatFence.exchange(0) * f;
    k.fPresentMs = (double)vk::g_aStatPresent.exchange(0) * f;
    k.uiFrames = vk::g_aStatFrames.exchange(0);
    k.uiDraws = vk::g_aStatDraws.exchange(0);
    k.uiPipelines = vk::g_aStatPipelines.load();
    k.uiDeviceBytes = vk::g_aStatDeviceBytes.load();
    k.fGpuMs = (double)vk::g_aStatGpuUs.exchange(0) / 1000.0;
    k.uiGpuFrames = vk::g_aStatGpuFrames.exchange(0);
    k.uiPasses = vk::g_aStatPasses.exchange(0);
    k.uiTransitions = vk::g_aStatTransitions.exchange(0);
    k.fWorkerWallMs = (double)vk::g_aStatWorkerWall.exchange(0) * f;
    k.fWorkerIdleMs = (double)vk::g_aStatWorkerIdle.exchange(0) * f;
    k.fWorkerCpuMs = (double)vk::g_aStatWorkerCpuNs.exchange(0) * 1e-6;
    k.fAcquireMs = (double)vk::g_aStatAcquire.exchange(0) * f;
    k.fMainThrottleMs = (double)vk::g_aStatMainThrottle.exchange(0) * f;
    k.fMainCpuMs = (double)vk::g_aStatMainCpuNs.exchange(0) * 1e-6;
    k.uiQueueDepthSum = (uint32_t)vk::g_aStatQueueDepth.exchange(0);
    return k;
}

namespace vk
{

void StateCallTimer::Done()
{
    // Engine-thread cost of RHI calls (draws included), handed to the worker's profile at Present.
    d->m_iApiTicks += VulkanDevice::Ticks() - t0;
    d->m_uiApiStateCalls++;
}

}  // namespace vk
}  // namespace rhi
