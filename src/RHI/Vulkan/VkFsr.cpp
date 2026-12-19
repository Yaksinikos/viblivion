// Vulkan RHI backend: AMD FidelityFX Super Resolution 1 (EASU upscale, then RCAS sharpen) as two full-screen passes.
// clang-format off: licence text kept as written
//
// The shaders port the float paths of ffx_fsr1.h (FsrEasuF, FsrRcasF) and the approximations from ffx_a.h:
// Copyright (c) 2021 Advanced Micro Devices, Inc. All rights reserved. MIT licence:
// Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
// documentation files (the "Software"), to deal in the Software without restriction, including without limitation the
// rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit
// persons to whom the Software is furnished to do so, subject to the following conditions: The above copyright notice
// and this permission notice shall be included in all copies or substantial portions of the Software. THE SOFTWARE IS
// PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
// MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT
// HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE,
// ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
// clang-format on
#include "RHI/Vulkan/VkDevice.h"

#include <stdio.h>
#include <string.h>

namespace rhi
{
namespace vk
{

extern std::atomic<uint32_t> g_aStatPasses;

// clang-format off: GLSL source, one statement per line
static const char kFsrVS[] =
    "#version 450\n"
    "void main() {\n"
    "    vec2 p = vec2((gl_VertexIndex << 1) & 2, gl_VertexIndex & 2);\n"
    "    gl_Position = vec4(p * 2.0 - 1.0, 0.0, 1.0);\n"
    "}\n";

static const char kFsrCommon[] =
    "#version 450\n"
    "layout(set = 0, binding = 0) uniform sampler2D src;\n"
    "layout(push_constant) uniform Con { vec4 c0, c1, c2, c3; } con;\n"
    "layout(location = 0) out vec4 o;\n"
    "float RcpLo(float a) { return uintBitsToFloat(0x7ef07ebbu - floatBitsToUint(a)); }\n"
    "float RsqLo(float a) { return uintBitsToFloat(0x5f347d74u - (floatBitsToUint(a) >> 1u)); }\n"
    "float RcpMed(float a) { float b = uintBitsToFloat(0x7ef19fffu - floatBitsToUint(a)); return b * (-b * a + 2.0); }\n"
    "float Luma(vec3 c) { return c.b * 0.5 + (c.r * 0.5 + c.g); }\n";

static const char kFsrEasu[] =
    "void Set(inout vec2 dir, inout float len, float w, float lA, float lB, float lC, float lD, float lE) {\n"
    "    float dc = lD - lC, cb = lC - lB;\n"
    "    float lenX = RcpLo(max(abs(dc), abs(cb)));\n"
    "    float dirX = lD - lB;\n"
    "    dir.x += dirX * w;\n"
    "    lenX = clamp(abs(dirX) * lenX, 0.0, 1.0);\n"
    "    len += lenX * lenX * w;\n"
    "    float ec = lE - lC, ca = lC - lA;\n"
    "    float lenY = RcpLo(max(abs(ec), abs(ca)));\n"
    "    float dirY = lE - lA;\n"
    "    dir.y += dirY * w;\n"
    "    lenY = clamp(abs(dirY) * lenY, 0.0, 1.0);\n"
    "    len += lenY * lenY * w;\n"
    "}\n"
    "void Tap(inout vec3 aC, inout float aW, vec2 off, vec2 dir, vec2 len, float lob, float clp, vec3 c) {\n"
    "    vec2 v = vec2(off.x * dir.x + off.y * dir.y, off.x * -dir.y + off.y * dir.x) * len;\n"
    "    float d2 = min(v.x * v.x + v.y * v.y, clp);\n"
    "    float wB = 0.4 * d2 - 1.0, wA = lob * d2 - 1.0;\n"
    "    wB *= wB;\n"
    "    wA *= wA;\n"
    "    wB = 1.5625 * wB - 0.5625;\n"
    "    float w = wB * wA;\n"
    "    aC += c * w;\n"
    "    aW += w;\n"
    "}\n"
    "void main() {\n"
    "    vec2 pp = floor(gl_FragCoord.xy) * con.c0.xy + con.c0.zw;\n"
    "    vec2 fp = floor(pp);\n"
    "    pp -= fp;\n"
    "    vec2 p0 = fp * con.c1.xy + con.c1.zw;\n"
    "    vec2 p1 = p0 + con.c2.xy, p2 = p0 + con.c2.zw, p3 = p0 + con.c3.xy;\n"
    "    vec4 bczzR = textureGather(src, p0, 0), bczzG = textureGather(src, p0, 1), bczzB = textureGather(src, p0, 2);\n"
    "    vec4 ijfeR = textureGather(src, p1, 0), ijfeG = textureGather(src, p1, 1), ijfeB = textureGather(src, p1, 2);\n"
    "    vec4 klhgR = textureGather(src, p2, 0), klhgG = textureGather(src, p2, 1), klhgB = textureGather(src, p2, 2);\n"
    "    vec4 zzonR = textureGather(src, p3, 0), zzonG = textureGather(src, p3, 1), zzonB = textureGather(src, p3, 2);\n"
    "    vec4 bczzL = bczzB * 0.5 + (bczzR * 0.5 + bczzG);\n"
    "    vec4 ijfeL = ijfeB * 0.5 + (ijfeR * 0.5 + ijfeG);\n"
    "    vec4 klhgL = klhgB * 0.5 + (klhgR * 0.5 + klhgG);\n"
    "    vec4 zzonL = zzonB * 0.5 + (zzonR * 0.5 + zzonG);\n"
    "    float bL = bczzL.x, cL = bczzL.y, iL = ijfeL.x, jL = ijfeL.y, fL = ijfeL.z, eL = ijfeL.w;\n"
    "    float kL = klhgL.x, lL = klhgL.y, hL = klhgL.z, gL = klhgL.w, oL = zzonL.z, nL = zzonL.w;\n"
    "    vec2 dir = vec2(0.0);\n"
    "    float len = 0.0;\n"
    "    Set(dir, len, (1.0 - pp.x) * (1.0 - pp.y), bL, eL, fL, gL, jL);\n"
    "    Set(dir, len, pp.x * (1.0 - pp.y), cL, fL, gL, hL, kL);\n"
    "    Set(dir, len, (1.0 - pp.x) * pp.y, fL, iL, jL, kL, nL);\n"
    "    Set(dir, len, pp.x * pp.y, gL, jL, kL, lL, oL);\n"
    "    vec2 dir2 = dir * dir;\n"
    "    float dirR = dir2.x + dir2.y;\n"
    "    bool zro = dirR < (1.0 / 32768.0);\n"
    "    dirR = zro ? 1.0 : RsqLo(dirR);\n"
    "    dir.x = zro ? 1.0 : dir.x;\n"
    "    dir *= dirR;\n"
    "    len = len * 0.5;\n"
    "    len *= len;\n"
    "    float stretch = (dir.x * dir.x + dir.y * dir.y) * RcpLo(max(abs(dir.x), abs(dir.y)));\n"
    "    vec2 len2 = vec2(1.0 + (stretch - 1.0) * len, 1.0 - 0.5 * len);\n"
    "    float lob = 0.5 + ((1.0 / 4.0 - 0.04) - 0.5) * len;\n"
    "    float clp = RcpLo(lob);\n"
    "    vec3 b = vec3(bczzR.x, bczzG.x, bczzB.x), c = vec3(bczzR.y, bczzG.y, bczzB.y);\n"
    "    vec3 i = vec3(ijfeR.x, ijfeG.x, ijfeB.x), j = vec3(ijfeR.y, ijfeG.y, ijfeB.y);\n"
    "    vec3 f = vec3(ijfeR.z, ijfeG.z, ijfeB.z), e = vec3(ijfeR.w, ijfeG.w, ijfeB.w);\n"
    "    vec3 k = vec3(klhgR.x, klhgG.x, klhgB.x), l = vec3(klhgR.y, klhgG.y, klhgB.y);\n"
    "    vec3 h = vec3(klhgR.z, klhgG.z, klhgB.z), g = vec3(klhgR.w, klhgG.w, klhgB.w);\n"
    "    vec3 oo = vec3(zzonR.z, zzonG.z, zzonB.z), n = vec3(zzonR.w, zzonG.w, zzonB.w);\n"
    "    vec3 mn4 = min(min(f, g), min(j, k)), mx4 = max(max(f, g), max(j, k));\n"
    "    vec3 aC = vec3(0.0);\n"
    "    float aW = 0.0;\n"
    "    Tap(aC, aW, vec2(0.0, -1.0) - pp, dir, len2, lob, clp, b);\n"
    "    Tap(aC, aW, vec2(1.0, -1.0) - pp, dir, len2, lob, clp, c);\n"
    "    Tap(aC, aW, vec2(-1.0, 1.0) - pp, dir, len2, lob, clp, i);\n"
    "    Tap(aC, aW, vec2(0.0, 1.0) - pp, dir, len2, lob, clp, j);\n"
    "    Tap(aC, aW, vec2(0.0, 0.0) - pp, dir, len2, lob, clp, f);\n"
    "    Tap(aC, aW, vec2(-1.0, 0.0) - pp, dir, len2, lob, clp, e);\n"
    "    Tap(aC, aW, vec2(1.0, 1.0) - pp, dir, len2, lob, clp, k);\n"
    "    Tap(aC, aW, vec2(2.0, 1.0) - pp, dir, len2, lob, clp, l);\n"
    "    Tap(aC, aW, vec2(2.0, 0.0) - pp, dir, len2, lob, clp, h);\n"
    "    Tap(aC, aW, vec2(1.0, 0.0) - pp, dir, len2, lob, clp, g);\n"
    "    Tap(aC, aW, vec2(1.0, 2.0) - pp, dir, len2, lob, clp, oo);\n"
    "    Tap(aC, aW, vec2(0.0, 2.0) - pp, dir, len2, lob, clp, n);\n"
    "    o = vec4(min(mx4, max(mn4, aC / aW)), 1.0);\n"
    "}\n";

static const char kFsrRcas[] =
    "void main() {\n"
    "    ivec2 sp = ivec2(gl_FragCoord.xy), mx = textureSize(src, 0) - 1;\n"
    "    vec3 b = texelFetch(src, clamp(sp + ivec2(0, -1), ivec2(0), mx), 0).rgb;\n"
    "    vec3 d = texelFetch(src, clamp(sp + ivec2(-1, 0), ivec2(0), mx), 0).rgb;\n"
    "    vec3 e = texelFetch(src, sp, 0).rgb;\n"
    "    vec3 f = texelFetch(src, clamp(sp + ivec2(1, 0), ivec2(0), mx), 0).rgb;\n"
    "    vec3 h = texelFetch(src, clamp(sp + ivec2(0, 1), ivec2(0), mx), 0).rgb;\n"
    "    vec3 mn4 = min(min(b, d), min(f, h)), mx4 = max(max(b, d), max(f, h));\n"
    "    vec3 hitMin = min(mn4, e) / (4.0 * mx4);\n"
    "    vec3 hitMax = (1.0 - max(mx4, e)) / (4.0 * mn4 - 4.0);\n"
    "    vec3 lobeC = max(-hitMin, hitMax);\n"
    "    float lobe = max(-(0.25 - 1.0 / 16.0), min(max(lobeC.r, max(lobeC.g, lobeC.b)), 0.0)) * con.c0.x;\n"
    "    float rcpL = RcpMed(4.0 * lobe + 1.0);\n"
    "    o = vec4((lobe * (b + d + f + h) + e) * rcpL, 1.0);\n"
    "}\n";
// clang-format on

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
    s.easu = FsrModule(this, std::string(kFsrCommon) + kFsrEasu, true, "fsr_easu");
    s.rcas = FsrModule(this, std::string(kFsrCommon) + kFsrRcas, true, "fsr_rcas");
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

HRESULT VulkanDevice::FsrUpscale(Surface* pSrc, Surface* pDst, float fSharpness)
{
    if (!pSrc || !pDst)
        return D3DERR_INVALIDCALL;
    CsRef<Surface> kS(pSrc), kD(pDst);
    Emit([=]() { W_FsrUpscale(kS.p, kD.p, fSharpness); });
    return D3D_OK;
}

}  // namespace vk
}  // namespace rhi
