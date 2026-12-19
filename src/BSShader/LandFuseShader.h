// Terrain layer fusion (FpsUnlock LandFuse): ps_2_x bytecode for one draw that stands in for a chunk's run of
// LANDAD_A layer passes (SLS2067, one draw per layer, blended SRCALPHA/INVSRCALPHA in order).
//
// Layer k (in draw order) gives colour C_k and weight a_k. Drawn one after another the target ends up as
//   dst' = P + dst * T,   P = sum a_k C_k prod_{j>k} (1 - a_j),   T = prod (1 - a_k)
// The fused shader outputs rgb = P / (1 - T) and alpha = 1 - T, so the pass's own SRCALPHA/INVSRCALPHA blend gives
// the same colour. The target's alpha went to dA * T + Q, Q = sum a_k^2 prod_{j>k} (1 - a_j): the colour draw blends
// alpha ZERO/INVSRCALPHA (dA * T) and a second, texture-free draw adds Q (alpha only, ONE/ONE).
// Layer k samples s(2k) (diffuse) and s(2k+1) (normal map); its weight is the vertex colour component the retail
// pass selects with its one-hot masks (layer index 1-4: v0.xyzw, 5-8: v1.xyzw), baked in here.
// With a fixed-point target each layer's colour and weight are clamped as the retail blend input would be.
// The layer maths copies the game's own LANDAD_A shader, which Retail() checks first: shader packages differ in
// whether the light term (ambient + sun) is clamped, and any other form leaves the layers unfused.
#pragma once

#include "Types.h"
#include <stdint.h>
#include <initializer_list>
#include <vector>

namespace LandFuseShader
{
enum : UInt32 { kTemp = 0, kInput = 1, kConst = 2, kTex = 3, kColorOut = 8, kSampler = 10 };

inline UInt32 Reg(UInt32 auiType, UInt32 auiNum)
{
    return 0x80000000u | ((auiType & 7) << 28) | (((auiType >> 3) & 3) << 11) | auiNum;
}
inline UInt32 Dst(UInt32 auiType, UInt32 auiNum, UInt32 auiMask, bool abSat = false)
{
    return Reg(auiType, auiNum) | (auiMask << 16) | (abSat ? 0x00100000u : 0);
}
inline UInt32 Src(UInt32 auiType, UInt32 auiNum, UInt32 auiSwz = 0xE4, UInt32 auiMod = 0)
{
    return Reg(auiType, auiNum) | (auiSwz << 16) | (auiMod << 24);
}
inline UInt32 Rep(UInt32 auiComp) { return auiComp * 0x55; }

// The retail pass's alpha test (GREATER 0 on the 8-bit weight) drops a layer's pixel when its weight rounds to 0, so
// whatever its colour holds (a zero-length vector's rsq gives NaN) never lands. The fused shaders drop it the same
// way: r0 (colour, weight) becomes 0 where weight * 255 <= 0.5 (c7.x, defined by the caller). r5.w is scratch.
inline void DropLikeAlphaTest(std::vector<UInt32>& akCode)
{
    akCode.push_back(2 | (3u << 24));  // add r5.w, c7.x, -r0.w
    akCode.push_back(Dst(kTemp, 5, 8));
    akCode.push_back(Src(kConst, 7, Rep(0)));
    akCode.push_back(Src(kTemp, 0, Rep(3), 1));
    akCode.push_back(88 | (4u << 24));  // cmp r0, r5.w, c0.z, r0
    akCode.push_back(Dst(kTemp, 0, 15));
    akCode.push_back(Src(kTemp, 5, Rep(3)));
    akCode.push_back(Src(kConst, 0, Rep(2)));
    akCode.push_back(Src(kTemp, 0));
}
const UInt32 kHalfStep = 0x3B008081;  // 0.5 / 255

// The LANDAD_A pixel shader (SLS2067) after its constant table: the light term's mad (dst at kMadDst) is mad_pp in
// some packages and mad_sat_pp in others.
inline bool Retail(const UInt32* apCode, UInt32 auiWords, bool& abLightSat)
{
    static const UInt32 kBody[] = {
        0x05000051, 0xA00F0000, 0xBF000000, 0x00000000, 0x00000000, 0x00000000, 0x0200001F, 0x80000000,
        0xB0230000, 0x0200001F, 0x80000000, 0xB0230001, 0x0200001F, 0x80000000, 0xB0670002, 0x0200001F,
        0x80000000, 0xB0670003, 0x0200001F, 0x80000000, 0x900F0000, 0x0200001F, 0x80000000, 0x900F0001,
        0x0200001F, 0x90000000, 0xA00F0800, 0x0200001F, 0x90000000, 0xA00F0801, 0x03000042, 0x800F0001,
        0xB0E40001, 0xA0E40801, 0x03000042, 0x802F0000, 0xB0E40000, 0xA0E40800, 0x03000002, 0x80070001,
        0x80E40001, 0xA0000000, 0x03000002, 0x80270002, 0x80E40001, 0x80E40001, 0x02000024, 0x80270001,
        0x80E40002, 0x03000002, 0x80270002, 0xB0E40003, 0xA0000000, 0x03000002, 0x80270002, 0x80E40002,
        0x80E40002, 0x03000008, 0x80310002, 0x80E40001, 0x80E40002, 0x02000001, 0x80070001, 0xA0E40002,
        0x04000004, 0x80270001, 0x80000002, 0x80E40001, 0xA0E40001, 0x03000005, 0x80270000, 0x80E40000,
        0xB0E40002, 0x03000009, 0x80080000, 0xA0E40003, 0x90E40000, 0x03000009, 0x80080001, 0xA0E40004,
        0x90E40001, 0x03000005, 0x80270000, 0x80E40001, 0x80E40000, 0x03000002, 0x80280000, 0x80FF0000,
        0x80FF0001, 0x02000001, 0x802F0800, 0x80E40000, 0x0000FFFF};
    const UInt32 kMadDst = 65, kCount = sizeof(kBody) / sizeof(kBody[0]);
    if (auiWords < 2 || apCode[0] != 0xFFFF0201)
        return false;
    UInt32 i = 1;
    if ((apCode[i] & 0xFFFF) == 0xFFFE)
        i += 1 + (apCode[i] >> 16);
    if (auiWords - i < kCount)
        return false;
    for (UInt32 k = 0; k < kCount; ++k)
        if (apCode[i + k] != kBody[k] && !(k == kMadDst && apCode[i + k] == (kBody[k] | 0x00100000u)))
            return false;
    abLightSat = apCode[i + kMadDst] != kBody[kMadDst];
    return true;
}

// auiLayers: bit (i - 1) set for each layer index i (1-8) in the run, drawn in increasing order. abSat: fixed-point
// target. abAlpha: the alpha draw instead of the colour draw. abLightSat: the light term is clamped (Retail).
inline std::vector<UInt32> Build(UInt32 auiLayers, bool abSat, bool abAlpha, bool abLightSat)
{
    enum : UInt32 { OpMov = 1, OpAdd = 2, OpMad = 4, OpMul = 5, OpRcp = 6, OpDp3 = 8, OpLrp = 18, OpDcl = 31,
                      OpNrm = 36, OpTexld = 66, OpDef = 81 };
    const UInt32 kNeg = 1, kX = 1, kXyz = 7, kW = 8, kAll = 15;
    std::vector<UInt32> v;
    auto op = [&](UInt32 uiOp, std::initializer_list<UInt32> kArgs) {
        v.push_back(uiOp | ((UInt32)kArgs.size() << 24));
        v.insert(v.end(), kArgs);
    };
    v.push_back(0xFFFF0201);
    op(OpDef, {Dst(kConst, 0, kAll), 0xBF000000u /*-0.5*/, 0x3F800000u /*1*/, 0, 0});
    op(OpDef, {Dst(kConst, 7, kAll), kHalfStep, 0, 0, 0});
    if (!abAlpha)
    {
        // as SLS2067: t0, t1 texcoords, t2 (sun colour term) and t3 (tangent-space light) centroid
        op(OpDcl, {0x80000000u, 0xB0230000u});
        op(OpDcl, {0x80000000u, 0xB0230001u});
        op(OpDcl, {0x80000000u, 0xB0670002u});
        op(OpDcl, {0x80000000u, 0xB0670003u});
    }
    op(OpDcl, {0x80000000u, 0x900F0000u});
    op(OpDcl, {0x80000000u, 0x900F0001u});
    UInt32 uiCount = 0;
    for (UInt32 i = 0; i < 8; ++i)
        uiCount += (auiLayers >> i) & 1;
    if (!abAlpha)
    {
        for (UInt32 s = 0; s < 2 * uiCount; ++s)
            op(OpDcl, {0x90000000u, Dst(kSampler, s, kAll)});
        // r5 = light vector, the same for every layer
        op(OpAdd, {Dst(kTemp, 5, kXyz), Src(kTex, 3), Src(kConst, 0, Rep(0))});
        op(OpAdd, {Dst(kTemp, 5, kXyz), Src(kTemp, 5), Src(kTemp, 5)});
    }
    UInt32 k = 0;
    for (UInt32 i = 0; i < 8; ++i)
    {
        if (!((auiLayers >> i) & 1))
            continue;
        const UInt32 uiWeight = Src(kInput, i >> 2, Rep(i & 3));
        if (abAlpha)
        {
            // r4.y = Q
            op(OpMov, {Dst(kTemp, 0, kW, abSat), uiWeight});
            DropLikeAlphaTest(v);
            if (!k)
                op(OpMul, {Dst(kTemp, 4, 2), Src(kTemp, 0, Rep(3)), Src(kTemp, 0, Rep(3))});
            else
                op(OpLrp, {Dst(kTemp, 4, 2), Src(kTemp, 0, Rep(3)), Src(kTemp, 0, Rep(3)), Src(kTemp, 4, Rep(1))});
            ++k;
            continue;
        }
        // the layer's colour, as SLS2067
        op(OpTexld, {Dst(kTemp, 1, kAll), Src(kTex, 1), Src(kSampler, 2 * k + 1)});
        op(OpTexld, {Dst(kTemp, 0, kAll), Src(kTex, 0), Src(kSampler, 2 * k)});
        op(OpAdd, {Dst(kTemp, 1, kXyz), Src(kTemp, 1), Src(kConst, 0, Rep(0))});
        op(OpAdd, {Dst(kTemp, 2, kXyz), Src(kTemp, 1), Src(kTemp, 1)});
        op(OpNrm, {Dst(kTemp, 1, kXyz), Src(kTemp, 2)});
        op(OpDp3, {Dst(kTemp, 2, kX, true), Src(kTemp, 1), Src(kTemp, 5)});
        op(OpMad, {Dst(kTemp, 1, kXyz, abLightSat), Src(kTemp, 2, Rep(0)), Src(kConst, 2), Src(kConst, 1)});
        op(OpMul, {Dst(kTemp, 0, kXyz), Src(kTemp, 0), Src(kTex, 2)});
        op(OpMul, {Dst(kTemp, 0, kXyz, abSat), Src(kTemp, 1), Src(kTemp, 0)});
        op(OpMov, {Dst(kTemp, 0, kW, abSat), uiWeight});
        DropLikeAlphaTest(v);
        // r3.xyz = P, r4.x = T
        if (!k)
        {
            op(OpMul, {Dst(kTemp, 3, kXyz), Src(kTemp, 0), Src(kTemp, 0, Rep(3))});
            op(OpAdd, {Dst(kTemp, 4, kX), Src(kConst, 0, Rep(1)), Src(kTemp, 0, Rep(3), kNeg)});
        }
        else
        {
            op(OpLrp, {Dst(kTemp, 3, kXyz), Src(kTemp, 0, Rep(3)), Src(kTemp, 0), Src(kTemp, 3)});
            op(OpMad, {Dst(kTemp, 4, kX), Src(kTemp, 4, Rep(0), kNeg), Src(kTemp, 0, Rep(3)), Src(kTemp, 4, Rep(0))});
        }
        ++k;
    }
    if (abAlpha)
    {
        op(OpMov, {Dst(kTemp, 0, kXyz), Src(kConst, 0, Rep(2))});
        op(OpMov, {Dst(kTemp, 0, kW), Src(kTemp, 4, Rep(1))});
    }
    else
    {
        op(OpAdd, {Dst(kTemp, 0, kW), Src(kConst, 0, Rep(1)), Src(kTemp, 4, Rep(0), kNeg)});
        op(OpRcp, {Dst(kTemp, 1, kW), Src(kTemp, 0, Rep(3))});
        op(OpMul, {Dst(kTemp, 0, kXyz), Src(kTemp, 3), Src(kTemp, 1, Rep(3))});
    }
    op(OpMov, {Dst(kColorOut, 0, kAll), Src(kTemp, 0)});
    v.push_back(0x0000FFFF);
    return v;
}
// The LAND2xDIFF_A pixel shader (SLS2053, package 019) after its constant table: three point lights on the layer's
// normal map, the layer's weight from its one-hot masks (c1 for v0, c6 for v1). Blended SRCALPHA/ONE, so a chunk's
// layers under the same lights add up in any order: the fused draw outputs sum a_k C_k and sum a_k^2 with ONE/ONE.
// The game's copy may differ from this in saturate flags on destinations; RetailPoint() returns the game's body and
// BuildPoint() repeats its instructions per layer, so the layer maths is the game's own.
inline const UInt32* PointTemplate(UInt32& auiCount)
{
    static const UInt32 kBody[] = {
        0x05000051, 0xA00F0000, 0xBF000000, 0x3F800000, 0x00000000, 0x00000000, 0x0200001F, 0x80000000,
        0xB0230000, 0x0200001F, 0x80000000, 0xB0670001, 0x0200001F, 0x80000000, 0xB04F0002, 0x0200001F,
        0x80000000, 0x900F0000, 0x0200001F, 0x80000000, 0x900F0001, 0x0200001F, 0x80000000, 0xB04F0003,
        0x0200001F, 0x80000000, 0xB04F0004, 0x0200001F, 0x90000000, 0xA00F0800, 0x0200001F, 0x90000000,
        0xA00F0801, 0x03000042, 0x802F0001, 0xB0E40000, 0xA0E40801, 0x03000042, 0x802F0000, 0xB0E40000,
        0xA0E40800, 0x03000008, 0x80010002, 0xB0E40003, 0xB0E40003, 0x02000007, 0x80080000, 0x80000002,
        0x03000005, 0x80270003, 0x80FF0000, 0xB0E40003, 0x02000006, 0x80080000, 0x80FF0000, 0x03000002,
        0x80070001, 0x80E40001, 0xA0000000, 0x02000006, 0x80080001, 0xB0FF0003, 0x03000002, 0x80270001,
        0x80E40001, 0x80E40001, 0x03000005, 0x80180000, 0x80FF0000, 0x80FF0001, 0x02000024, 0x80270002,
        0x80E40001, 0x03000002, 0x80280000, 0x81FF0000, 0xA0550000, 0x03000008, 0x80310001, 0x80E40002,
        0x80E40003, 0x03000005, 0x80280002, 0x80FF0000, 0x80000001, 0x03000008, 0x80010001, 0xB0E40002,
        0xB0E40002, 0x02000007, 0x80080003, 0x80000001, 0x02000006, 0x80080000, 0x80FF0003, 0x02000006,
        0x80080001, 0xB0FF0002, 0x03000005, 0x80270001, 0x80FF0003, 0xB0E40002, 0x03000005, 0x80180000,
        0x80FF0000, 0x80FF0001, 0x03000008, 0x80310001, 0x80E40002, 0x80E40001, 0x03000002, 0x80280000,
        0x81FF0000, 0xA0550000, 0x03000005, 0x80280001, 0x80000001, 0x80FF0000, 0x03000008, 0x80010001,
        0xB0E40004, 0xB0E40004, 0x02000007, 0x80080003, 0x80000001, 0x02000006, 0x80080000, 0x80FF0003,
        0x03000005, 0x80070001, 0x80FF0002, 0xA0E40003, 0x02000006, 0x80080002, 0xB0FF0004, 0x03000005,
        0x80270003, 0x80FF0003, 0xB0E40004, 0x03000005, 0x80180000, 0x80FF0000, 0x80FF0002, 0x03000008,
        0x80310002, 0x80E40002, 0x80E40003, 0x03000002, 0x80280000, 0x81FF0000, 0xA0550000, 0x04000004,
        0x80270001, 0x80FF0001, 0xA0E40002, 0x80E40001, 0x03000005, 0x80280000, 0x80000002, 0x80FF0000,
        0x04000004, 0x80270001, 0x80FF0000, 0xA0E40004, 0x80E40001, 0x03000005, 0x80270000, 0x80E40000,
        0xB0E40001, 0x03000009, 0x80080000, 0xA0E40001, 0x90E40000, 0x03000009, 0x80080001, 0xA0E40006,
        0x90E40001, 0x03000005, 0x80270000, 0x80E40001, 0x80E40000, 0x03000002, 0x80280000, 0x80FF0000,
        0x80FF0001, 0x02000001, 0x802F0800, 0x80E40000, 0x0000FFFF};
    auiCount = sizeof(kBody) / sizeof(kBody[0]);
    return kBody;
}

// Instruction starts in a token stream (from its first instruction to the end token, exclusive).
inline bool Instructions(const UInt32* apCode, UInt32 auiCount, std::vector<UInt32>& akStart)
{
    for (UInt32 i = 0; i < auiCount;)
    {
        const UInt32 t = apCode[i];
        if (t == 0x0000FFFF)
            return true;
        akStart.push_back(i);
        i += (t & 0xFFFF) == 0xFFFE ? 1 + (t >> 16) : 1 + ((t >> 24) & 0xF);
    }
    return false;
}

inline bool RetailPoint(const UInt32* apCode, UInt32 auiWords, std::vector<UInt32>& akBody)
{
    UInt32 uiCount;
    const UInt32* pTemplate = PointTemplate(uiCount);
    if (auiWords < 2 || apCode[0] != 0xFFFF0201)
        return false;
    UInt32 i = 1;
    if ((apCode[i] & 0xFFFF) == 0xFFFE)
        i += 1 + (apCode[i] >> 16);
    if (auiWords - i < uiCount)
        return false;
    std::vector<UInt32> kStart;
    if (!Instructions(pTemplate, uiCount, kStart))
        return false;
    std::vector<bool> kDst(uiCount, false);
    for (UInt32 s : kStart)
        if ((pTemplate[s] & 0xFFFF) != 31 && (pTemplate[s] & 0xFFFF) != 81 && s + 1 < uiCount)
            kDst[s + 1] = true;
    for (UInt32 k = 0; k < uiCount; ++k)
        if (apCode[i + k] != pTemplate[k] && !(kDst[k] && (apCode[i + k] ^ pTemplate[k]) == 0x00100000u))
            return false;
    akBody.assign(apCode + i, apCode + i + uiCount);
    return true;
}

inline std::vector<UInt32> BuildPoint(const std::vector<UInt32>& akBody, UInt32 auiLayers, bool abSat)
{
    enum : UInt32 { OpMov = 1, OpMad = 4, OpMul = 5, OpDcl = 31 };
    const UInt32 kXyz = 7, kW = 8, kAll = 15;
    std::vector<UInt32> v;
    auto op = [&](UInt32 uiOp, std::initializer_list<UInt32> kArgs) {
        v.push_back(uiOp | ((UInt32)kArgs.size() << 24));
        v.insert(v.end(), kArgs);
    };
    std::vector<UInt32> kStart;
    Instructions(akBody.data(), (UInt32)akBody.size(), kStart);
    UInt32 uiCount = 0;
    for (UInt32 i = 0; i < 8; ++i)
        uiCount += (auiLayers >> i) & 1;
    v.push_back(0xFFFF0201);
    // def and dcl as the game's, two samplers per layer
    std::vector<UInt32> kAlu;
    for (UInt32 s : kStart)
    {
        const UInt32 t = akBody[s], uiOp = t & 0xFFFF, uiLen = (t >> 24) & 0xF;
        if (uiOp == OpDcl && (akBody[s + 2] & 0x70001800u) == 0x20000800u)
            continue;
        if (uiOp == OpDcl || uiOp == 81)
            v.insert(v.end(), akBody.begin() + s, akBody.begin() + s + 1 + uiLen);
        else
            kAlu.push_back(s);
    }
    for (UInt32 s = 0; s < 2 * uiCount; ++s)
        op(OpDcl, {0x90000000u, Dst(kSampler, s, kAll)});
    op(81, {Dst(kConst, 7, kAll), kHalfStep, 0, 0, 0});
    // the tail: mul r0.xyz, r0, t1 / dp4 r0.w, c1, v0 / dp4 r1.w, c6, v1 / mul r0.xyz, r1, r0 / add r0.w / mov oC0
    const size_t n = kAlu.size();
    UInt32 k = 0;
    for (UInt32 i = 0; i < 8; ++i)
    {
        if (!((auiLayers >> i) & 1))
            continue;
        for (size_t j = 0; j < n; ++j)
        {
            if (j == n - 5 || j == n - 4 || j == n - 2 || j == n - 1)
                continue;
            const UInt32 s = kAlu[j], uiLen = (akBody[s] >> 24) & 0xF;
            v.push_back(akBody[s]);
            for (UInt32 a = 1; a <= uiLen; ++a)
            {
                UInt32 t = akBody[s + a];
                if (a > 1 && (t & 0x70001800u) == 0x20000800u)
                    t = (t & ~0x7FFu) | ((t & 0x7FFu) + 2 * k);
                v.push_back(t);
            }
        }
        // r0.xyz = C_k, r0.w = a_k; r4 = sum a C, sum a^2
        op(OpMov, {Dst(kTemp, 0, kW, abSat), Src(kInput, i >> 2, Rep(i & 3))});
        if (abSat)
            op(OpMov, {Dst(kTemp, 0, kXyz, true), Src(kTemp, 0)});
        DropLikeAlphaTest(v);
        if (!k)
        {
            op(OpMul, {Dst(kTemp, 4, kXyz), Src(kTemp, 0), Src(kTemp, 0, Rep(3))});
            op(OpMul, {Dst(kTemp, 4, kW), Src(kTemp, 0, Rep(3)), Src(kTemp, 0, Rep(3))});
        }
        else
        {
            op(OpMad, {Dst(kTemp, 4, kXyz), Src(kTemp, 0), Src(kTemp, 0, Rep(3)), Src(kTemp, 4)});
            op(OpMad, {Dst(kTemp, 4, kW), Src(kTemp, 0, Rep(3)), Src(kTemp, 0, Rep(3)), Src(kTemp, 4, Rep(3))});
        }
        ++k;
    }
    op(OpMov, {Dst(kColorOut, 0, kAll), Src(kTemp, 4)});
    v.push_back(0x0000FFFF);
    return v;
}
}  // namespace LandFuseShader
