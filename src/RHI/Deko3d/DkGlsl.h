// deko3d backend: the GLSL rewrite and shader key shared by the device (DkShaders.cpp) and the offline pack builder
// (toolchain/tools/dksh_pack). No deko3d dependency, so host tools build it.
#pragma once

#include <stdint.h>
#include <string>

namespace rhi
{
namespace dk
{

// Vulkan-dialect GLSL -> the GLSL uam accepts (no descriptor sets, deko3d's per-stage bindings, no specialization
// constants; see DkShaders.h). Idempotent: rewritten text comes back unchanged.
std::string RewriteForUam(const std::string& kVkGlsl);
// Key of rewritten GLSL in the pack, the SD cache and the misses folder (FNV-1a 64 of the text, stage in bit 0).
uint64_t ShaderKey(const std::string& kUamGlsl, bool bPixel);
// Pixel shader of the present pass that applies the gamma ramp (DDevice::Present); its vertex shader is FSR's.
const char* GammaPixelGlsl();
// Pixel shader of StretchRect's shader blit (VIBLIVION_DK_SHADERBLIT); its vertex shader is FSR's.
const char* BlitPixelGlsl();

}  // namespace dk
}  // namespace rhi
