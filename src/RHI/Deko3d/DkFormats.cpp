// deko3d RHI backend: D3DFORMAT table.
// A4R4G4B4 and A2R10G10B10 swap red and blue in the swizzle: not render targets.
#if defined(VIBLIVION_DEKO3D)

#include "RHI/Deko3d/DkFormats.h"

namespace rhi
{
namespace dk
{

// clang-format off: 18.1.3 (CI) and 18.1.8 (VS2022) lay out these braced macro bodies differently
#define VIBLIVION_DK_SW(r, g, b, a) {DkImageSwizzle_##r, DkImageSwizzle_##g, DkImageSwizzle_##b, DkImageSwizzle_##a}
#define VIBLIVION_DK_ID VIBLIVION_DK_SW(Red, Green, Blue, Alpha)
#define VIBLIVION_DK_F(d3d, dk, sw, bb, bd, dkb, dep, st, rt, bl, fi) \
    {d3d, DkImageFormat_##dk, sw, bb, bd, dkb, dep, st, rt, bl, fi, FormatConversion::None}
// clang-format on

static const D3DFORMAT kFmtINTZ = (D3DFORMAT)MAKEFOURCC('I', 'N', 'T', 'Z');
static const D3DFORMAT kFmtNULL = (D3DFORMAT)MAKEFOURCC('N', 'U', 'L', 'L');

// clang-format off
static const FormatInfo kFormats[] = {
    // d3d, dk, swizzle, blockBytes, blockDim, dkBlockBytes, depth, stencil, render, blit, filter
    VIBLIVION_DK_F(D3DFMT_A8R8G8B8, BGRA8_Unorm, VIBLIVION_DK_ID, 4, 1, 4, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_X8R8G8B8, BGRX8_Unorm, VIBLIVION_DK_ID, 4, 1, 4, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_A8B8G8R8, RGBA8_Unorm, VIBLIVION_DK_ID, 4, 1, 4, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_X8B8G8R8, RGBX8_Unorm, VIBLIVION_DK_ID, 4, 1, 4, false, false, true, true, true),
    {D3DFMT_R8G8B8, DkImageFormat_BGRA8_Unorm, VIBLIVION_DK_ID, 3, 1, 4, false, false, false, true, true,
     FormatConversion::R8G8B8ToBGRA8},
    VIBLIVION_DK_F(D3DFMT_R5G6B5, BGR565_Unorm, VIBLIVION_DK_ID, 2, 1, 2, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_A1R5G5B5, BGR5A1_Unorm, VIBLIVION_DK_ID, 2, 1, 2, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_X1R5G5B5, BGR5_Unorm, VIBLIVION_DK_ID, 2, 1, 2, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_A4R4G4B4, RGBA4_Unorm, VIBLIVION_DK_SW(Blue, Green, Red, Alpha), 2, 1, 2, false, false, false, true, false),
    VIBLIVION_DK_F(D3DFMT_X4R4G4B4, RGBA4_Unorm, VIBLIVION_DK_SW(Blue, Green, Red, One), 2, 1, 2, false, false, false, true, false),
    VIBLIVION_DK_F(D3DFMT_A2R10G10B10, RGB10A2_Unorm, VIBLIVION_DK_SW(Blue, Green, Red, Alpha), 4, 1, 4, false, false, false, false, false),
    VIBLIVION_DK_F(D3DFMT_A2B10G10R10, RGB10A2_Unorm, VIBLIVION_DK_ID, 4, 1, 4, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_L8, R8_Unorm, VIBLIVION_DK_SW(Red, Red, Red, One), 1, 1, 1, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_A8, R8_Unorm, VIBLIVION_DK_SW(Zero, Zero, Zero, Red), 1, 1, 1, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_A8L8, RG8_Unorm, VIBLIVION_DK_SW(Red, Red, Red, Green), 2, 1, 2, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_L16, R16_Unorm, VIBLIVION_DK_SW(Red, Red, Red, One), 2, 1, 2, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_V8U8, RG8_Snorm, VIBLIVION_DK_SW(Red, Green, One, One), 2, 1, 2, false, false, false, true, true),
    VIBLIVION_DK_F(D3DFMT_Q8W8V8U8, RGBA8_Snorm, VIBLIVION_DK_ID, 4, 1, 4, false, false, false, true, true),
    VIBLIVION_DK_F(D3DFMT_V16U16, RG16_Snorm, VIBLIVION_DK_SW(Red, Green, One, One), 4, 1, 4, false, false, false, true, true),
    VIBLIVION_DK_F(D3DFMT_G16R16, RG16_Unorm, VIBLIVION_DK_SW(Red, Green, One, One), 4, 1, 4, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_A16B16G16R16, RGBA16_Unorm, VIBLIVION_DK_ID, 8, 1, 8, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_R16F, R16_Float, VIBLIVION_DK_SW(Red, One, One, One), 2, 1, 2, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_G16R16F, RG16_Float, VIBLIVION_DK_SW(Red, Green, One, One), 4, 1, 4, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_A16B16G16R16F, RGBA16_Float, VIBLIVION_DK_ID, 8, 1, 8, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_R32F, R32_Float, VIBLIVION_DK_SW(Red, One, One, One), 4, 1, 4, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_G32R32F, RG32_Float, VIBLIVION_DK_SW(Red, Green, One, One), 8, 1, 8, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_A32B32G32R32F, RGBA32_Float, VIBLIVION_DK_ID, 16, 1, 16, false, false, true, true, true),
    VIBLIVION_DK_F(D3DFMT_DXT1, RGBA_BC1, VIBLIVION_DK_ID, 8, 4, 8, false, false, false, false, false),
    VIBLIVION_DK_F(D3DFMT_DXT2, RGBA_BC2, VIBLIVION_DK_ID, 16, 4, 16, false, false, false, false, false),
    VIBLIVION_DK_F(D3DFMT_DXT3, RGBA_BC2, VIBLIVION_DK_ID, 16, 4, 16, false, false, false, false, false),
    VIBLIVION_DK_F(D3DFMT_DXT4, RGBA_BC3, VIBLIVION_DK_ID, 16, 4, 16, false, false, false, false, false),
    VIBLIVION_DK_F(D3DFMT_DXT5, RGBA_BC3, VIBLIVION_DK_ID, 16, 4, 16, false, false, false, false, false),
    VIBLIVION_DK_F(D3DFMT_D16, Z16, VIBLIVION_DK_ID, 2, 1, 2, true, false, false, false, false),
    VIBLIVION_DK_F(D3DFMT_D16_LOCKABLE, Z16, VIBLIVION_DK_ID, 2, 1, 2, true, false, false, false, false),
    VIBLIVION_DK_F(D3DFMT_D24S8, Z24S8, VIBLIVION_DK_ID, 4, 1, 4, true, true, false, false, false),
    VIBLIVION_DK_F(D3DFMT_D24X8, Z24S8, VIBLIVION_DK_ID, 4, 1, 4, true, true, false, false, false),
    VIBLIVION_DK_F(D3DFMT_D24X4S4, Z24S8, VIBLIVION_DK_ID, 4, 1, 4, true, true, false, false, false),
    VIBLIVION_DK_F(D3DFMT_D32, ZF32, VIBLIVION_DK_ID, 4, 1, 4, true, false, false, false, false),
    VIBLIVION_DK_F(D3DFMT_D32F_LOCKABLE, ZF32, VIBLIVION_DK_ID, 4, 1, 4, true, false, false, false, false),
    VIBLIVION_DK_F(D3DFMT_D24FS8, Z24S8, VIBLIVION_DK_ID, 4, 1, 4, true, true, false, false, false),
    VIBLIVION_DK_F(kFmtINTZ, Z24S8, VIBLIVION_DK_SW(Red, Red, Red, Red), 4, 1, 4, true, true, false, false, false),
    VIBLIVION_DK_F(kFmtNULL, R8_Unorm, VIBLIVION_DK_ID, 1, 1, 1, false, false, true, true, true),
};
#undef VIBLIVION_DK_F
// clang-format on

static const FormatInfo s_kUnknown = {
    D3DFMT_UNKNOWN, DkImageFormat_None,    VIBLIVION_DK_ID, 0, 1, 0, false, false, false, false,
    false,          FormatConversion::None};
#undef VIBLIVION_DK_ID
#undef VIBLIVION_DK_SW

const FormatInfo& GetFormatInfo(D3DFORMAT eFormat)
{
    for (const FormatInfo& k : kFormats)
        if (k.d3d == eFormat)
            return k;
    return s_kUnknown;
}

uint32_t FormatPitch(const FormatInfo& kInfo, uint32_t uiWidth)
{
    return ((uiWidth + kInfo.blockDim - 1) / kInfo.blockDim) * kInfo.blockBytes;
}

uint32_t FormatRows(const FormatInfo& kInfo, uint32_t uiHeight)
{
    return (uiHeight + kInfo.blockDim - 1) / kInfo.blockDim;
}

void ConvertRows(const FormatInfo& kInfo, const uint8_t* pSrc, uint32_t uiSrcPitch, uint8_t* pDst, uint32_t uiDstPitch,
                 uint32_t uiWidth, uint32_t uiRows)
{
    if (kInfo.conversion == FormatConversion::None)
    {
        uint32_t uiBytes = FormatPitch(kInfo, uiWidth);
        for (uint32_t y = 0; y < uiRows; y++)
            memcpy(pDst + (size_t)y * uiDstPitch, pSrc + (size_t)y * uiSrcPitch, uiBytes);
        return;
    }
    for (uint32_t y = 0; y < uiRows; y++)
    {
        const uint8_t* s = pSrc + (size_t)y * uiSrcPitch;
        uint8_t* d = pDst + (size_t)y * uiDstPitch;
        for (uint32_t x = 0; x < uiWidth; x++)
        {
            d[x * 4 + 0] = s[x * 3 + 0];
            d[x * 4 + 1] = s[x * 3 + 1];
            d[x * 4 + 2] = s[x * 3 + 2];
            d[x * 4 + 3] = 255;
        }
    }
}

void ConvertRowBack(const FormatInfo& kInfo, const uint8_t* pSrc, uint8_t* pDst, uint32_t uiWidth)
{
    if (kInfo.conversion == FormatConversion::R8G8B8ToBGRA8)
    {
        for (uint32_t x = 0; x < uiWidth; x++)
            memcpy(pDst + x * 3, pSrc + x * 4, 3);
        return;
    }
    memcpy(pDst, pSrc, FormatPitch(kInfo, uiWidth));
}

void PhysicalColor(const FormatInfo& kInfo, float af[4])
{
    const float afIn[4] = {af[0], af[1], af[2], af[3]};
    bool abSet[4] = {};
    for (int i = 0; i < 4; i++)
    {
        const int p = (int)kInfo.swizzle[i] - (int)DkImageSwizzle_Red;
        if (p >= 0 && p < 4 && !abSet[p])
        {
            af[p] = afIn[i];
            abSet[p] = true;
        }
    }
}

}  // namespace dk
}  // namespace rhi

#endif
