// Vulkan RHI backend: AMD FidelityFX Super Resolution 1 (EASU upscale, then RCAS sharpen) as two full-screen passes.
// The shaders (VkFsrGlsl.h) port ffx_fsr1.h.
#include "RHI/Vulkan/VkDevice.h"
#include "RHI/Vulkan/VkFsrGlsl.h"

#include <stdio.h>
#include <string.h>

namespace rhi
{
namespace vk
{

extern std::atomic<uint32_t> g_aStatPasses;

struct FsrPipe
{
    bool rcas;
    VkFormat format;
    uint32_t samples;
    VkPipeline pipe;
};

struct FsrState
{
    bool failed = false;
    VkDescriptorSetLayout set = VK_NULL_HANDLE;
    VkPipelineLayout layout = VK_NULL_HANDLE;
    VkShaderModule vs = VK_NULL_HANDLE, easu = VK_NULL_HANDLE, rcas = VK_NULL_HANDLE;
    VkSampler sampler = VK_NULL_HANDLE;
    std::vector<FsrPipe> pipes;
    GpuImage mid;  // EASU output, RCAS input
};

static VkShaderModule FsrModule(VulkanDevice* d, const std::string& kGlsl, bool bPixel, const char* pName)
{
    ShaderModule m;
    if (!d->CompileModule(kGlsl, bPixel, pName, m, false))
        return VK_NULL_HANDLE;
    return m.module;
}

bool VulkanDevice::FsrInit()
{
    if (m_pFsr)
        return !m_pFsr->failed;
    m_pFsr = new FsrState();
    FsrState& s = *m_pFsr;
    s.failed = true;
    VkDescriptorSetLayoutBinding kBinding = {0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1,
                                             VK_SHADER_STAGE_FRAGMENT_BIT, 0};
    VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
    kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
    kSet.bindingCount = 1;
    kSet.pBindings = &kBinding;
    if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &s.set) != VK_SUCCESS)
        return false;
    VkPushConstantRange kRange = {VK_SHADER_STAGE_FRAGMENT_BIT, 0, 64};
    VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    kLayout.setLayoutCount = 1;
    kLayout.pSetLayouts = &s.set;
    kLayout.pushConstantRangeCount = 1;
    kLayout.pPushConstantRanges = &kRange;
    if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &s.layout) != VK_SUCCESS)
        return false;
    VkSamplerCreateInfo kSampler = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
    kSampler.magFilter = kSampler.minFilter = VK_FILTER_LINEAR;
    kSampler.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
    kSampler.addressModeU = kSampler.addressModeV = kSampler.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    if (vkCreateSampler(m_hDevice, &kSampler, 0, &s.sampler) != VK_SUCCESS)
        return false;
    s.vs = FsrModule(this, kFsrVS, false, "fsr_vs");
    s.easu = FsrModule(this, FsrGlsl(FSR_EASU, false), true, "fsr_easu");
    s.rcas = FsrModule(this, FsrGlsl(FSR_RCAS, false), true, "fsr_rcas");
    if (!s.vs || !s.easu || !s.rcas)
        return false;
    s.failed = false;
    Log("Vulkan: FSR 1 ready");
    return true;
}

void VulkanDevice::FsrDestroy()
{
    if (!m_pFsr)
        return;
    FsrState& s = *m_pFsr;
    for (FsrPipe& p : s.pipes)
        vkDestroyPipeline(m_hDevice, p.pipe, 0);
    DestroyImage(s.mid);
    if (s.vs)
        vkDestroyShaderModule(m_hDevice, s.vs, 0);
    if (s.easu)
        vkDestroyShaderModule(m_hDevice, s.easu, 0);
    if (s.rcas)
        vkDestroyShaderModule(m_hDevice, s.rcas, 0);
    if (s.sampler)
        vkDestroySampler(m_hDevice, s.sampler, 0);
    if (s.layout)
        vkDestroyPipelineLayout(m_hDevice, s.layout, 0);
    if (s.set)
        vkDestroyDescriptorSetLayout(m_hDevice, s.set, 0);
    delete m_pFsr;
    m_pFsr = nullptr;
}

static VkPipeline FsrPipeline(VulkanDevice* d, FsrState& s, bool bRcas, VkFormat eFormat, uint32_t uiSamples)
{
    for (FsrPipe& p : s.pipes)
        if (p.rcas == bRcas && p.format == eFormat && p.samples == uiSamples)
            return p.pipe;
    VkPipelineShaderStageCreateInfo akStages[2] = {{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO},
                                                   {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO}};
    akStages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    akStages[0].module = s.vs;
    akStages[0].pName = "main";
    akStages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    akStages[1].module = bRcas ? s.rcas : s.easu;
    akStages[1].pName = "main";
    VkPipelineVertexInputStateCreateInfo kVi = {VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    VkPipelineInputAssemblyStateCreateInfo kIa = {VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
    kIa.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    VkPipelineViewportStateCreateInfo kVp = {VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
    kVp.viewportCount = kVp.scissorCount = 1;
    VkPipelineRasterizationStateCreateInfo kRs = {VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
    kRs.polygonMode = VK_POLYGON_MODE_FILL;
    kRs.cullMode = VK_CULL_MODE_NONE;
    kRs.lineWidth = 1.0f;
    VkPipelineMultisampleStateCreateInfo kMs = {VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
    kMs.rasterizationSamples = (VkSampleCountFlagBits)uiSamples;
    VkPipelineDepthStencilStateCreateInfo kDs = {VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    VkPipelineColorBlendAttachmentState kAtt = {};
    kAtt.colorWriteMask = 0xF;
    VkPipelineColorBlendStateCreateInfo kCb = {VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
    kCb.attachmentCount = 1;
    kCb.pAttachments = &kAtt;
    VkDynamicState aeDyn[2] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
    VkPipelineDynamicStateCreateInfo kDyn = {VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
    kDyn.dynamicStateCount = 2;
    kDyn.pDynamicStates = aeDyn;
    VkPipelineRenderingCreateInfo kRendering = {VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
    kRendering.colorAttachmentCount = 1;
    kRendering.pColorAttachmentFormats = &eFormat;
    VkGraphicsPipelineCreateInfo kInfo = {VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
    kInfo.pNext = &kRendering;
    kInfo.stageCount = 2;
    kInfo.pStages = akStages;
    kInfo.pVertexInputState = &kVi;
    kInfo.pInputAssemblyState = &kIa;
    kInfo.pViewportState = &kVp;
    kInfo.pRasterizationState = &kRs;
    kInfo.pMultisampleState = &kMs;
    kInfo.pDepthStencilState = &kDs;
    kInfo.pColorBlendState = &kCb;
    kInfo.pDynamicState = &kDyn;
    kInfo.layout = s.layout;
    VkPipeline h = VK_NULL_HANDLE;
    if (vkCreateGraphicsPipelines(d->m_hDevice, d->m_hPipelineCache, 1, &kInfo, 0, &h) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    s.pipes.push_back({bRcas, eFormat, uiSamples, h});
    return h;
}

// One full-screen triangle from kSrc (sampled view) into a colour attachment.
void VulkanDevice::FsrPass(VkCommandBuffer hCmd, VkPipeline hPipe, GpuImage& kSrc, GpuImage& kDst, VkImageView hDstView,
                           const float* pConsts)
{
    FsrState& s = *m_pFsr;
    Transition(hCmd, kSrc, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    Transition(hCmd, kDst, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    kSrc.lastUse = kSrc.lastMainUse = kDst.lastUse = kDst.lastMainUse = m_uiSerial;
    VkRenderingAttachmentInfo kAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    kAtt.imageView = hDstView;
    kAtt.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    kAtt.loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    kAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    VkRenderingInfo kInfo = {VK_STRUCTURE_TYPE_RENDERING_INFO};
    kInfo.renderArea = {{0, 0}, {kDst.width, kDst.height}};
    kInfo.layerCount = 1;
    kInfo.colorAttachmentCount = 1;
    kInfo.pColorAttachments = &kAtt;
    vkCmdBeginRendering(hCmd, &kInfo);
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, hPipe);
    VkViewport kVp = {0.0f, 0.0f, (float)kDst.width, (float)kDst.height, 0.0f, 1.0f};
    VkRect2D kSc = {{0, 0}, {kDst.width, kDst.height}};
    vkCmdSetViewport(hCmd, 0, 1, &kVp);
    vkCmdSetScissor(hCmd, 0, 1, &kSc);
    VkDescriptorImageInfo kImage = {s.sampler, kSrc.sampledView, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
    VkWriteDescriptorSet kWrite = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
    kWrite.dstBinding = 0;
    kWrite.descriptorCount = 1;
    kWrite.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    kWrite.pImageInfo = &kImage;
    vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, s.layout, 0, 1, &kWrite);
    vkCmdPushConstants(hCmd, s.layout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, 64, pConsts);
    vkCmdDraw(hCmd, 3, 1, 0, 0);
    vkCmdEndRendering(hCmd);
    g_aStatPasses.fetch_add(1, std::memory_order_relaxed);
}

bool VulkanDevice::FsrPasses(Surface* pSrc, Surface* pDst, float fSharpness)
{
    VkSurfaceObj* s = static_cast<VkSurfaceObj*>(pSrc);
    VkSurfaceObj* d = static_cast<VkSurfaceObj*>(pDst);
    if (!s || !d || !s->m_pStorage->hasImage || !d->m_pStorage->hasImage || !FsrInit())
        return false;
    GpuImage& si = s->m_pStorage->img;
    GpuImage& di = d->m_pStorage->img;
    if (si.samples > 1 || !si.sampledView)
        return false;
    FsrState& f = *m_pFsr;
    uint32_t uiW = d->Width(), uiH = d->Height();
    if (!f.mid.image || f.mid.format != si.format || f.mid.width != uiW || f.mid.height != uiH)
    {
        DestroyImage(f.mid);
        VkImageCreateInfo kInfo = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
        kInfo.imageType = VK_IMAGE_TYPE_2D;
        kInfo.format = si.format;
        kInfo.extent = {uiW, uiH, 1};
        kInfo.mipLevels = kInfo.arrayLayers = 1;
        kInfo.samples = VK_SAMPLE_COUNT_1_BIT;
        kInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        kInfo.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
        VmaAllocationCreateInfo kAlloc = {};
        kAlloc.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
        if (vmaCreateImage(m_hAllocator, &kInfo, &kAlloc, &f.mid.image, &f.mid.alloc, 0) != VK_SUCCESS)
        {
            f.mid = GpuImage();
            return false;
        }
        f.mid.format = si.format;
        f.mid.aspect = VK_IMAGE_ASPECT_COLOR_BIT;
        f.mid.usage = kInfo.usage;
        f.mid.width = uiW;
        f.mid.height = uiH;
        f.mid.layout = VK_IMAGE_LAYOUT_UNDEFINED;
        f.mid.sampledView = CreateView(f.mid, VK_IMAGE_VIEW_TYPE_2D, 0, 1, 0, 1, true, 0);
    }
    VkPipeline hEasu = FsrPipeline(this, f, false, f.mid.format, 1);
    VkPipeline hRcas = FsrPipeline(this, f, true, di.format, di.samples);
    if (!hEasu || !hRcas)
        return false;
    EndRendering();
    VkCommandBuffer hCmd = MainCmd();
    // FsrEasuCon: the whole source maps onto the whole destination.
    float fInW = (float)s->Width(), fInH = (float)s->Height();
    // clang-format off: one row per FsrEasuCon constant
    float afEasu[16] = {fInW / uiW, fInH / uiH, 0.5f * fInW / uiW - 0.5f, 0.5f * fInH / uiH - 0.5f,
                        1.0f / fInW, 1.0f / fInH, 1.0f / fInW, -1.0f / fInH,
                        -1.0f / fInW, 2.0f / fInH, 1.0f / fInW, 2.0f / fInH,
                        0.0f, 4.0f / fInH, 0.0f, 0.0f};
    // clang-format on
    FsrPass(hCmd, hEasu, si, f.mid, f.mid.sampledView, afEasu);
    // FsrRcasCon: sharpness in stops, 0 is the strongest.
    float afRcas[16] = {exp2f(-(fSharpness < 0.0f ? 0.0f : fSharpness))};
    FsrPass(hCmd, hRcas, f.mid, di, d->AttachmentView(), afRcas);
    // The engine's draws rebind everything against their own layout.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = false;
    m_bPushValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_bKeyStateDirty = m_bDynDirty = true;
    return true;
}

void VulkanDevice::W_FsrUpscale(Surface* pSrc, Surface* pDst, float fSharpness)
{
    if (!FsrPasses(pSrc, pDst, fSharpness))  // no FSR pipelines or source: a plain linear stretch
        W_StretchRect(pSrc, 0, pDst, 0, D3DTEXF_LINEAR);
}

HRESULT VulkanDevice::FsrUpscale(Surface* pSrc, Surface* pDst, float fSharpness, bool bFast)
{
    (void)bFast;  // FSR 1 only
    if (!pSrc || !pDst)
        return D3DERR_INVALIDCALL;
    CsRef<Surface> kS(pSrc), kD(pDst);
    Emit([=]() { W_FsrUpscale(kS.p, kD.p, fSharpness); });
    return D3D_OK;
}

}  // namespace vk
}  // namespace rhi
