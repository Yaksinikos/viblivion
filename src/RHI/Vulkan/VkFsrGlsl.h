// FSR 1 GLSL for the Vulkan backend (VkFsr.cpp) and the deko3d one (DkResources.cpp), whose forms dksh_pack puts
// in the Switch's shader pack: a full-screen triangle, EASU (upscale) and RCAS (sharpen), as Vulkan GLSL and as
// the GLSL uam takes.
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
#pragma once

#include <string>

namespace rhi
{
namespace vk
{

// clang-format off: GLSL source, one statement per line
static const char kFsrVS[] =
    "#version 450\n"
    "void main() {\n"
    "    vec2 p = vec2((gl_VertexIndex << 1) & 2, gl_VertexIndex & 2);\n"
    "    gl_Position = vec4(p * 2.0 - 1.0, 0.0, 1.0);\n"
    "}\n";

static const char kFsrVSDk[] =
    "#version 450\n"
    "void main() {\n"
    "    vec2 p = vec2((gl_VertexID << 1) & 2, gl_VertexID & 2);\n"
    "    gl_Position = vec4(p * 2.0 - 1.0, 0.0, 1.0);\n"
    "}\n";

static const char kFsrVkHeader[] =
    "#version 450\n"
    "layout(set = 0, binding = 0) uniform sampler2D src;\n"
    "layout(push_constant) uniform Con { vec4 c0, c1, c2, c3; } con;\n"
    "layout(location = 0) out vec4 o;\n";

// deko3d: no push constants; the constants are fragment uniform buffer 4 (DkShaders.h: the engine's use 0-3).
static const char kFsrDkHeader[] =
    "#version 450\n"
    "layout(binding = 0) uniform sampler2D src;\n"
    "layout(binding = 4, std140) uniform Con { vec4 c0, c1, c2, c3; } con;\n"
    "layout(location = 0) out vec4 o;\n";

static const char kFsrHelpers[] =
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

enum FsrShader
{
    FSR_VS,
    FSR_EASU,
    FSR_RCAS
};

inline std::string FsrGlsl(FsrShader e, bool bDeko3d)
{
    if (e == FSR_VS)
        return bDeko3d ? kFsrVSDk : kFsrVS;
    return std::string(bDeko3d ? kFsrDkHeader : kFsrVkHeader) + kFsrHelpers + (e == FSR_EASU ? kFsrEasu : kFsrRcas);
}

}  // namespace vk
}  // namespace rhi
