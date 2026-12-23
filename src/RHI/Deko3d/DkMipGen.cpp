// deko3d RHI backend: CPU mips for one-level DDS files, as in VkResources.cpp.
#if defined(VIBLIVION_DEKO3D)

#include "RHI/Deko3d/DkFormats.h"

#include <algorithm>

namespace rhi
{
namespace dk
{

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

bool DecodeBCToBGRA8(D3DFORMAT eFmt, const uint8_t* pSrc, uint32_t uiW, uint32_t uiH, std::vector<uint8_t>& kDst)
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

void EncodeBGRA8ToBC(D3DFORMAT eFmt, const uint8_t* pBGRA, uint32_t uiW, uint32_t uiH, uint8_t* pDst)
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

bool BoxFilter2x2(D3DFORMAT eFmt, const uint8_t* pSrc, uint32_t uiSW, uint32_t uiSH, std::vector<uint8_t>& kDst)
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

bool CanGenMipsFormat(D3DFORMAT eFmt)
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

}  // namespace dk
}  // namespace rhi

#endif
