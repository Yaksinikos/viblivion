// deko3d backend: fast FSR (iFSRQuality=0). FSR 1's RCAS (VkFsrGlsl.h, AMD's
// MIT licence there) over five bilinear taps, in one pass.
#pragma once

#include "RHI/Vulkan/VkFsrGlsl.h"

#include <string>

namespace rhi
{
namespace dk
{

// clang-format off: GLSL source, one statement per line
static const char kFsrFast[] =
    "void main() {\n"
    "    vec2 d = con.c1.xy, uv = gl_FragCoord.xy * d;\n"
    "    vec3 b = textureLod(src, uv - vec2(0.0, d.y), 0.0).rgb;\n"
    "    vec3 dd = textureLod(src, uv - vec2(d.x, 0.0), 0.0).rgb;\n"
    "    vec3 e = textureLod(src, uv, 0.0).rgb;\n"
    "    vec3 f = textureLod(src, uv + vec2(d.x, 0.0), 0.0).rgb;\n"
    "    vec3 h = textureLod(src, uv + vec2(0.0, d.y), 0.0).rgb;\n"
    "    vec3 mn4 = min(min(b, dd), min(f, h)), mx4 = max(max(b, dd), max(f, h));\n"
    "    vec3 hitMin = min(mn4, e) / (4.0 * mx4);\n"
    "    vec3 hitMax = (1.0 - max(mx4, e)) / (4.0 * mn4 - 4.0);\n"
    "    vec3 lobeC = max(-hitMin, hitMax);\n"
    "    float lobe = max(-(0.25 - 1.0 / 16.0), min(max(lobeC.r, max(lobeC.g, lobeC.b)), 0.0)) * con.c0.x;\n"
    "    float rcpL = RcpMed(4.0 * lobe + 1.0);\n"
    "    o = vec4((lobe * (b + dd + f + h) + e) * rcpL, 1.0);\n"
    "}\n";
// clang-format on

inline std::string FsrFastGlsl() { return std::string(vk::kFsrDkHeader) + vk::kFsrHelpers + kFsrFast; }

}  // namespace dk
}  // namespace rhi
