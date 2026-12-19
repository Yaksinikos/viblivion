// Vulkan RHI backend: graphics pipelines.
//
// With VK_EXT_graphics_pipeline_library the four pipeline parts are libraries: the vertex shader (pre-rasterisation)
// and pixel shader (fragment shader) parts are compiled when the engine creates the shader, so a draw that needs a
// new state combination only links prebuilt parts (fast, no shader compile on the render thread). A worker thread
// then builds the link-time-optimised pipeline and the draw path swaps it in. Without the extension pipelines are
// created whole, on the render thread.
#include "RHI/Vulkan/VkDevice.h"

#include <algorithm>

namespace rhi
{
namespace vk
{

extern const VkFormat kDeclFormats[];

static const VkDynamicState kDynVertexInput[] = {VK_DYNAMIC_STATE_VERTEX_INPUT_BINDING_STRIDE};
static const VkDynamicState kDynPreRaster[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR,
                                               VK_DYNAMIC_STATE_DEPTH_BIAS, VK_DYNAMIC_STATE_DEPTH_BIAS_ENABLE,
                                               VK_DYNAMIC_STATE_CULL_MODE,
                                               VK_DYNAMIC_STATE_FRONT_FACE};
static const VkDynamicState kDynFragment[] = {
    VK_DYNAMIC_STATE_STENCIL_COMPARE_MASK, VK_DYNAMIC_STATE_STENCIL_WRITE_MASK, VK_DYNAMIC_STATE_STENCIL_REFERENCE,
    VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE,    VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE, VK_DYNAMIC_STATE_DEPTH_COMPARE_OP,
    VK_DYNAMIC_STATE_STENCIL_TEST_ENABLE,  VK_DYNAMIC_STATE_STENCIL_OP};
static const VkDynamicState kDynOutput[] = {VK_DYNAMIC_STATE_BLEND_CONSTANTS};

// Everything a pipeline is built from, filled from a key (pointers into this object).
struct PipelineDesc
{
    VkPipelineShaderStageCreateInfo stages[2];
    VkVertexInputBindingDescription bindings[17];
    VkVertexInputAttributeDescription attribs[16];
    VkPipelineVertexInputStateCreateInfo vi;
    VkPipelineInputAssemblyStateCreateInfo ia;
    VkPipelineViewportStateCreateInfo vp;
    VkPipelineRasterizationStateCreateInfo rs;
    VkPipelineMultisampleStateCreateInfo ms;
    VkPipelineDepthStencilStateCreateInfo ds;
    VkPipelineColorBlendAttachmentState blend[kMaxRenderTargets];
    VkPipelineColorBlendStateCreateInfo cb;
    VkPipelineRenderingCreateInfo rendering;
    VkFormat formats[kMaxRenderTargets];
    int32_t alphaOn;
    VkSpecializationMapEntry specEntry;
    VkSpecializationInfo spec;

    PipelineDesc(const PipelineKey& k, uint32_t uiStrideAlign)
    {
        memset(this, 0, sizeof(*this));
        stages[0] = {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO};
        stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
        stages[0].module = k.vs;
        stages[0].pName = "main";
        stages[1] = {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO};
        stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        stages[1].module = k.ps;
        stages[1].pName = "main";
        alphaOn = k.alphaTest;
        specEntry = {0, 0, sizeof(int32_t)};
        spec = {1, &specEntry, sizeof(int32_t), &alphaOn};
        stages[1].pSpecializationInfo = &spec;
        // Static strides are ignored (the stride is dynamic) but must still be valid: the smallest stride that covers
        // the binding's attributes, a multiple of 16 (portability subset alignment and beyond-stride rules).
        static const uint8_t kDeclSize[18] = {4, 8, 12, 16, 4, 4, 4, 8, 4, 4, 8, 4, 8, 4, 4, 4, 8, 16};
        uint32_t auiStride[17] = {};
        for (uint32_t i = 0; i < k.attribCount; i++)
        {
            uint32_t b = k.attribs[i].binding, e = k.attribs[i].offset + kDeclSize[k.attribs[i].format8 < 18 ? k.attribs[i].format8 : 3];
            if (b < 17)
                auiStride[b] = std::max(auiStride[b], e);
        }
        uint32_t nb = 0;
        for (uint32_t b = 0; b < 17; b++)
            if (k.bindingMask & (1u << b))
                // The null binding (missing attributes) is per instance so its 16-byte stride never runs past the
                // buffer and no attribute reads beyond its stride (portability subset).
                bindings[nb++] = {b, (std::max<uint32_t>(auiStride[b], 16) + uiStrideAlign - 1) & ~(uiStrideAlign - 1),
                                  b == kNullStream ? VK_VERTEX_INPUT_RATE_INSTANCE : VK_VERTEX_INPUT_RATE_VERTEX};
        for (uint32_t i = 0; i < k.attribCount; i++)
            attribs[i] = {k.attribs[i].location, k.attribs[i].binding, kDeclFormats[k.attribs[i].format8],
                          k.attribs[i].offset};
        vi = {VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
        vi.vertexBindingDescriptionCount = nb;
        vi.pVertexBindingDescriptions = bindings;
        vi.vertexAttributeDescriptionCount = k.attribCount;
        vi.pVertexAttributeDescriptions = attribs;
        ia = {VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
        ia.topology = (VkPrimitiveTopology)k.topology;
        vp = {VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
        vp.viewportCount = 1;
        vp.scissorCount = 1;
        rs = {VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
        rs.polygonMode = (VkPolygonMode)k.fillMode;
        rs.depthBiasEnable = VK_FALSE;  // dynamic
        rs.lineWidth = 1.0f;
        ms = {VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
        ms.rasterizationSamples = (VkSampleCountFlagBits)(k.samples ? k.samples : 1);
        ds = {VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
        uint32_t uiColorCount = 0;
        for (uint32_t i = 0; i < kMaxRenderTargets; i++)
        {
            formats[i] = k.rtFormats[i];
            if (k.rtFormats[i] != VK_FORMAT_UNDEFINED)
                uiColorCount = i + 1;
            VkPipelineColorBlendAttachmentState& b = blend[i];
            b.blendEnable = k.blendEnable;
            b.srcColorBlendFactor = (VkBlendFactor)k.srcBlend;
            b.dstColorBlendFactor = (VkBlendFactor)k.dstBlend;
            b.colorBlendOp = (VkBlendOp)k.blendOp;
            b.srcAlphaBlendFactor = (VkBlendFactor)k.srcBlendAlpha;
            b.dstAlphaBlendFactor = (VkBlendFactor)k.dstBlendAlpha;
            b.alphaBlendOp = (VkBlendOp)k.blendOpAlpha;
            b.colorWriteMask = k.writeMask[i];
        }
        cb = {VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
        cb.attachmentCount = uiColorCount;
        cb.pAttachments = blend;
        rendering = {VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
        rendering.colorAttachmentCount = uiColorCount;
        rendering.pColorAttachmentFormats = formats;
        rendering.depthAttachmentFormat = k.dsFormat;
        if (HasStencilFormat(k.dsFormat))
            rendering.stencilAttachmentFormat = k.dsFormat;
    }
};

VkPipeline VulkanDevice::CreateMonolithicPipeline(const PipelineKey& k)
{
    PipelineDesc d(k, m_uiStrideAlign);
    std::vector<VkDynamicState> kDyn;
    kDyn.insert(kDyn.end(), std::begin(kDynVertexInput), std::end(kDynVertexInput));
    kDyn.insert(kDyn.end(), std::begin(kDynPreRaster), std::end(kDynPreRaster));
    kDyn.insert(kDyn.end(), std::begin(kDynFragment), std::end(kDynFragment));
    kDyn.insert(kDyn.end(), std::begin(kDynOutput), std::end(kDynOutput));
    VkPipelineDynamicStateCreateInfo kDynInfo = {VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
    kDynInfo.dynamicStateCount = (uint32_t)kDyn.size();
    kDynInfo.pDynamicStates = kDyn.data();
    VkGraphicsPipelineCreateInfo kInfo = {VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
    kInfo.pNext = &d.rendering;
    kInfo.stageCount = 2;
    kInfo.pStages = d.stages;
    kInfo.pVertexInputState = &d.vi;
    kInfo.pInputAssemblyState = &d.ia;
    kInfo.pViewportState = &d.vp;
    kInfo.pRasterizationState = &d.rs;
    kInfo.pMultisampleState = &d.ms;
    kInfo.pDepthStencilState = &d.ds;
    kInfo.pColorBlendState = &d.cb;
    kInfo.pDynamicState = &kDynInfo;
    kInfo.layout = m_hPipelineLayout;
    VkPipeline h = VK_NULL_HANDLE;
    VkResult r = vkCreateGraphicsPipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, &h);
    if (r != VK_SUCCESS)
    {
        ReportVkError("vkCreateGraphicsPipelines", r, __FILE__, __LINE__);
        return VK_NULL_HANDLE;
    }
    return h;
}

// One library part. eParts: VK_GRAPHICS_PIPELINE_LIBRARY_*_BIT_EXT.
VkPipeline VulkanDevice::CreateLibrary(const PipelineKey& k, VkGraphicsPipelineLibraryFlagsEXT eParts)
{
    PipelineDesc d(k, m_uiStrideAlign);
    VkGraphicsPipelineLibraryCreateInfoEXT kLib = {VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_LIBRARY_CREATE_INFO_EXT};
    kLib.flags = eParts;
    d.rendering.pNext = &kLib;
    VkPipelineDynamicStateCreateInfo kDynInfo = {VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
    VkGraphicsPipelineCreateInfo kInfo = {VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
    kInfo.pNext = &d.rendering;
    kInfo.flags = VK_PIPELINE_CREATE_LIBRARY_BIT_KHR | VK_PIPELINE_CREATE_RETAIN_LINK_TIME_OPTIMIZATION_INFO_BIT_EXT;
    kInfo.layout = m_hPipelineLayout;
    kInfo.pDynamicState = &kDynInfo;
    switch (eParts)
    {
    case VK_GRAPHICS_PIPELINE_LIBRARY_VERTEX_INPUT_INTERFACE_BIT_EXT:
        kInfo.pVertexInputState = &d.vi;
        kInfo.pInputAssemblyState = &d.ia;
        kDynInfo.dynamicStateCount = (uint32_t)std::size(kDynVertexInput);
        kDynInfo.pDynamicStates = kDynVertexInput;
        break;
    case VK_GRAPHICS_PIPELINE_LIBRARY_PRE_RASTERIZATION_SHADERS_BIT_EXT:
        kInfo.stageCount = 1;
        kInfo.pStages = &d.stages[0];
        kInfo.pViewportState = &d.vp;
        kInfo.pRasterizationState = &d.rs;
        kDynInfo.dynamicStateCount = (uint32_t)std::size(kDynPreRaster);
        kDynInfo.pDynamicStates = kDynPreRaster;
        break;
    case VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_SHADER_BIT_EXT:
        kInfo.stageCount = 1;
        kInfo.pStages = &d.stages[1];
        kInfo.pMultisampleState = &d.ms;
        kInfo.pDepthStencilState = &d.ds;
        kDynInfo.dynamicStateCount = (uint32_t)std::size(kDynFragment);
        kDynInfo.pDynamicStates = kDynFragment;
        break;
    default:  // fragment output interface
        kInfo.pMultisampleState = &d.ms;
        kInfo.pColorBlendState = &d.cb;
        kDynInfo.dynamicStateCount = (uint32_t)std::size(kDynOutput);
        kDynInfo.pDynamicStates = kDynOutput;
        break;
    }
    VkPipeline h = VK_NULL_HANDLE;
    VkResult r = vkCreateGraphicsPipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, &h);
    if (r != VK_SUCCESS)
    {
        ReportVkError("vkCreateGraphicsPipelines(library)", r, __FILE__, __LINE__);
        return VK_NULL_HANDLE;
    }
    return h;
}

// Library caches. The keys only hold the fields each part depends on (other fields zeroed).
static PipelineKey VertexInputKey(const PipelineKey& k)
{
    PipelineKey o;
    memset(&o, 0, sizeof(o));
    o.attribCount = k.attribCount;
    memcpy(o.attribs, k.attribs, sizeof(o.attribs));
    o.bindingMask = k.bindingMask;
    o.topology = k.topology;
    return o;
}

static PipelineKey PreRasterKey(VkShaderModule vs, uint8_t fill)
{
    PipelineKey o;
    memset(&o, 0, sizeof(o));
    o.vs = vs;
    o.fillMode = fill;
    return o;
}

static PipelineKey FragmentKey(VkShaderModule ps, uint8_t samples, uint8_t alphaTest)
{
    PipelineKey o;
    memset(&o, 0, sizeof(o));
    o.ps = ps;
    o.samples = samples;  // the fragment shader part carries the multisample state too
    o.alphaTest = alphaTest;
    return o;
}

static PipelineKey OutputKey(const PipelineKey& k)
{
    PipelineKey o;
    memset(&o, 0, sizeof(o));
    memcpy(o.rtFormats, k.rtFormats, sizeof(o.rtFormats));
    o.dsFormat = k.dsFormat;
    o.blendEnable = k.blendEnable;
    o.separateAlpha = k.separateAlpha;
    o.srcBlend = k.srcBlend;
    o.dstBlend = k.dstBlend;
    o.blendOp = k.blendOp;
    o.srcBlendAlpha = k.srcBlendAlpha;
    o.dstBlendAlpha = k.dstBlendAlpha;
    o.blendOpAlpha = k.blendOpAlpha;
    memcpy(o.writeMask, k.writeMask, sizeof(o.writeMask));
    o.samples = k.samples;
    return o;
}

VkPipeline VulkanDevice::GetLibrary(PipelineMap& kMap, const PipelineKey& kPart, VkGraphicsPipelineLibraryFlagsEXT eParts)
{
    {
        std::lock_guard<std::recursive_mutex> kLock(m_kLibraryMutex);
        auto it = kMap.find(kPart);
        if (it != kMap.end())
            return it->second;
    }
    // Compiled unlocked: shader workers build libraries in parallel with the render thread.
    VkPipeline h = CreateLibrary(kPart, eParts);
    std::lock_guard<std::recursive_mutex> kLock(m_kLibraryMutex);
    auto kIns = kMap.emplace(kPart, h);
    if (!kIns.second && h)
        vkDestroyPipeline(m_hDevice, h, 0);   // another thread got there first
    return kIns.first->second;
}

void VulkanDevice::PrecompileShaderLibrary(VkShaderModule hModule, bool bPixel)
{
    if (!m_bGPL || !hModule)
        return;
    if (bPixel)
        GetLibrary(m_kFragmentLibs, FragmentKey(hModule, 1, 1), VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_SHADER_BIT_EXT);
    else
        GetLibrary(m_kPreRasterLibs, PreRasterKey(hModule, VK_POLYGON_MODE_FILL),
                   VK_GRAPHICS_PIPELINE_LIBRARY_PRE_RASTERIZATION_SHADERS_BIT_EXT);
}

void VulkanDevice::DropShaderLibrary(VkShaderModule hModule)
{
    std::lock_guard<std::recursive_mutex> kLock(m_kLibraryMutex);
    auto it = m_kPreRasterLibs.find(PreRasterKey(hModule, VK_POLYGON_MODE_FILL));
    if (it == m_kPreRasterLibs.end())
        return;
    if (it->second)
        vkDestroyPipeline(m_hDevice, it->second, 0);
    m_kPreRasterLibs.erase(it);
}

VkPipeline VulkanDevice::CreatePipeline(const PipelineKey& k)
{
    if (!m_bGPL)
        return CreateMonolithicPipeline(k);
    VkPipeline ahLibs[4] = {
        GetLibrary(m_kVertexInputLibs, VertexInputKey(k), VK_GRAPHICS_PIPELINE_LIBRARY_VERTEX_INPUT_INTERFACE_BIT_EXT),
        GetLibrary(m_kPreRasterLibs, PreRasterKey(k.vs, k.fillMode), VK_GRAPHICS_PIPELINE_LIBRARY_PRE_RASTERIZATION_SHADERS_BIT_EXT),
        GetLibrary(m_kFragmentLibs, FragmentKey(k.ps, k.samples ? k.samples : 1, k.alphaTest), VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_SHADER_BIT_EXT),
        GetLibrary(m_kOutputLibs, OutputKey(k), VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_OUTPUT_INTERFACE_BIT_EXT)};
    for (VkPipeline h : ahLibs)
        if (!h)
            return CreateMonolithicPipeline(k);
    VkPipelineLibraryCreateInfoKHR kLibs = {VK_STRUCTURE_TYPE_PIPELINE_LIBRARY_CREATE_INFO_KHR};
    kLibs.libraryCount = 4;
    kLibs.pLibraries = ahLibs;
    VkGraphicsPipelineCreateInfo kInfo = {VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
    kInfo.pNext = &kLibs;
    kInfo.layout = m_hPipelineLayout;
    VkPipeline h = VK_NULL_HANDLE;
    VkResult r = vkCreateGraphicsPipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, &h);
    if (r != VK_SUCCESS)
    {
        ReportVkError("vkCreateGraphicsPipelines(link)", r, __FILE__, __LINE__);
        return CreateMonolithicPipeline(k);
    }
    // Build the optimised version in the background.
    {
        std::lock_guard<std::mutex> kLock(m_kOptimizeMutex);
        OptimizeJob j;
        j.key = k;
        memcpy(j.libs, ahLibs, sizeof(ahLibs));
        m_kOptimizeQueue.push_back(j);
    }
    m_kOptimizeCv.notify_one();
    return h;
}

void VulkanDevice::OptimizerThread()
{
    for (;;)
    {
        OptimizeJob j;
        {
            std::unique_lock<std::mutex> kLock(m_kOptimizeMutex);
            m_kOptimizeCv.wait(kLock, [this] { return m_bOptimizerStop || !m_kOptimizeQueue.empty(); });
            if (m_bOptimizerStop)
                return;
            j = m_kOptimizeQueue.front();
            m_kOptimizeQueue.pop_front();
        }
        VkPipelineLibraryCreateInfoKHR kLibs = {VK_STRUCTURE_TYPE_PIPELINE_LIBRARY_CREATE_INFO_KHR};
        kLibs.libraryCount = 4;
        kLibs.pLibraries = j.libs;
        VkGraphicsPipelineCreateInfo kInfo = {VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
        kInfo.pNext = &kLibs;
        kInfo.flags = VK_PIPELINE_CREATE_LINK_TIME_OPTIMIZATION_BIT_EXT;
        kInfo.layout = m_hPipelineLayout;
        VkPipeline h = VK_NULL_HANDLE;
        if (vkCreateGraphicsPipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, &h) == VK_SUCCESS && h)
        {
            std::lock_guard<std::mutex> kLock(m_kOptimizeMutex);
            m_kOptimized.push_back(std::make_pair(j.key, h));
        }
    }
}

void VulkanDevice::SwapInOptimizedPipelines()
{
    std::vector<std::pair<PipelineKey, VkPipeline>> kDone;
    {
        std::lock_guard<std::mutex> kLock(m_kOptimizeMutex);
        if (m_kOptimized.empty())
            return;
        kDone.swap(m_kOptimized);
    }
    for (auto& d : kDone)
    {
        auto it = m_kPipelines.find(d.first);
        if (it == m_kPipelines.end())
        {
            vkDestroyPipeline(m_hDevice, d.second, 0);
            continue;
        }
        VkPipeline hOld = it->second;
        it->second = d.second;
        if (m_hLastKeyPipeline == hOld)
            m_hLastKeyPipeline = d.second;
        auto use = m_kPipelineUse.find(hOld);
        if (use != m_kPipelineUse.end())
        {
            uint64_t uiUse = use->second;
            m_kPipelineUse.erase(use);
            m_kPipelineUse[d.second] = uiUse;
        }
        VkDevice hDevice = m_hDevice;
        if (hOld)
            Defer([=]() { vkDestroyPipeline(hDevice, hOld, 0); });
        m_uiOptimizedSwaps++;
    }
}

void VulkanDevice::PurgeModule(VkShaderModule hModule)
{
    VkDevice hDevice = m_hDevice;
    auto Purge = [&](PipelineMap& kMap) {
        for (auto it = kMap.begin(); it != kMap.end();)
        {
            if (it->first.vs == hModule || it->first.ps == hModule)
            {
                VkPipeline h = it->second;
                if (h)
                    Defer([=]() { vkDestroyPipeline(hDevice, h, 0); });
                if (m_hLastKeyPipeline == h)
                    m_hLastKeyPipeline = VK_NULL_HANDLE;
                it = kMap.erase(it);
            }
            else
                ++it;
        }
    };
    Purge(m_kPipelines);
    {
        std::lock_guard<std::recursive_mutex> kLibLock(m_kLibraryMutex);
        Purge(m_kPreRasterLibs);
        Purge(m_kFragmentLibs);
    }
    {
        std::lock_guard<std::mutex> kPrewarmLock(m_kPrewarmMutex);
        for (auto it = m_kPrewarmed.begin(); it != m_kPrewarmed.end();)
            if (it->first.vs == hModule || it->first.ps == hModule)
            {
                VkPipeline h = it->second;
                Defer([=]() { vkDestroyPipeline(hDevice, h, 0); });
                it = m_kPrewarmed.erase(it);
            }
            else
                ++it;
    }
    // Queued or finished optimisations of purged keys are dropped when they come back (no map entry).
    std::lock_guard<std::mutex> kLock(m_kOptimizeMutex);
    for (auto it = m_kOptimizeQueue.begin(); it != m_kOptimizeQueue.end();)
        it = (it->key.vs == hModule || it->key.ps == hModule) ? m_kOptimizeQueue.erase(it) : it + 1;
}

void VulkanDevice::StartPipelineWorker()
{
    if (m_bGPL)
        m_kOptimizer = std::thread([this] { OptimizerThread(); });
}

void VulkanDevice::StopPipelineWorker()
{
    {
        std::lock_guard<std::mutex> kLock(m_kOptimizeMutex);
        m_bOptimizerStop = true;
    }
    m_kOptimizeCv.notify_all();
    if (m_kOptimizer.joinable())
        m_kOptimizer.join();
    for (auto& d : m_kOptimized)
        vkDestroyPipeline(m_hDevice, d.second, 0);
    m_kOptimized.clear();
    for (PipelineMap* p : {&m_kVertexInputLibs, &m_kPreRasterLibs, &m_kFragmentLibs, &m_kOutputLibs})
    {
        for (auto& kv : *p)
            if (kv.second)
                vkDestroyPipeline(m_hDevice, kv.second, 0);
        p->clear();
    }
}

}  // namespace vk
}  // namespace rhi
