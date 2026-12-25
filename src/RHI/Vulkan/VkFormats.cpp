#include "RHI/Vulkan/VkFormats.h"

namespace rhi
{
namespace vk
{

#define SW(r, g, b, a) {VK_COMPONENT_SWIZZLE_##r, VK_COMPONENT_SWIZZLE_##g, VK_COMPONENT_SWIZZLE_##b, VK_COMPONENT_SWIZZLE_##a}
#define ID SW(IDENTITY, IDENTITY, IDENTITY, IDENTITY)

static const D3DFORMAT kFmtINTZ = (D3DFORMAT)MAKEFOURCC('I', 'N', 'T', 'Z');
static const D3DFORMAT kFmtNULL = (D3DFORMAT)MAKEFOURCC('N', 'U', 'L', 'L');

static const FormatInfo kFormats[] = {
    // d3d, vk, swizzle, blockBytes, blockDim, vkBlockBytes, depth, stencil, conversion
    {D3DFMT_A8R8G8B8, VK_FORMAT_B8G8R8A8_UNORM, ID, 4, 1, 4, false, false, FormatConversion::None},
    {D3DFMT_X8R8G8B8, VK_FORMAT_B8G8R8A8_UNORM, SW(IDENTITY, IDENTITY, IDENTITY, ONE), 4, 1, 4, false, false,
     FormatConversion::None},
    {D3DFMT_A8B8G8R8, VK_FORMAT_R8G8B8A8_UNORM, ID, 4, 1, 4, false, false, FormatConversion::None},
    {D3DFMT_X8B8G8R8, VK_FORMAT_R8G8B8A8_UNORM, SW(IDENTITY, IDENTITY, IDENTITY, ONE), 4, 1, 4, false, false,
     FormatConversion::None},
    {D3DFMT_R8G8B8, VK_FORMAT_B8G8R8A8_UNORM, ID, 3, 1, 4, false, false, FormatConversion::R8G8B8ToBGRA8},
    {D3DFMT_R5G6B5, VK_FORMAT_R5G6B5_UNORM_PACK16, ID, 2, 1, 2, false, false, FormatConversion::None},
    {D3DFMT_A1R5G5B5, VK_FORMAT_A1R5G5B5_UNORM_PACK16, ID, 2, 1, 2, false, false, FormatConversion::None},
    {D3DFMT_X1R5G5B5, VK_FORMAT_A1R5G5B5_UNORM_PACK16, SW(IDENTITY, IDENTITY, IDENTITY, ONE), 2, 1, 2, false, false,
     FormatConversion::None},
    {D3DFMT_A4R4G4B4, VK_FORMAT_A4R4G4B4_UNORM_PACK16, ID, 2, 1, 2, false, false, FormatConversion::None},
    {D3DFMT_X4R4G4B4, VK_FORMAT_A4R4G4B4_UNORM_PACK16, SW(IDENTITY, IDENTITY, IDENTITY, ONE), 2, 1, 2, false, false,
     FormatConversion::None},
    {D3DFMT_A2R10G10B10, VK_FORMAT_A2R10G10B10_UNORM_PACK32, ID, 4, 1, 4, false, false, FormatConversion::None},
    {D3DFMT_A2B10G10R10, VK_FORMAT_A2B10G10R10_UNORM_PACK32, ID, 4, 1, 4, false, false, FormatConversion::None},
    {D3DFMT_L8, VK_FORMAT_R8_UNORM, SW(R, R, R, ONE), 1, 1, 1, false, false, FormatConversion::None},
    {D3DFMT_A8, VK_FORMAT_R8_UNORM, SW(ZERO, ZERO, ZERO, R), 1, 1, 1, false, false, FormatConversion::None},
    {D3DFMT_A8L8, VK_FORMAT_R8G8_UNORM, SW(R, R, R, G), 2, 1, 2, false, false, FormatConversion::None},
    {D3DFMT_L16, VK_FORMAT_R16_UNORM, SW(R, R, R, ONE), 2, 1, 2, false, false, FormatConversion::None},
    {D3DFMT_V8U8, VK_FORMAT_R8G8_SNORM, SW(R, G, ONE, ONE), 2, 1, 2, false, false, FormatConversion::None},
    {D3DFMT_Q8W8V8U8, VK_FORMAT_R8G8B8A8_SNORM, ID, 4, 1, 4, false, false, FormatConversion::None},
    {D3DFMT_V16U16, VK_FORMAT_R16G16_SNORM, SW(R, G, ONE, ONE), 4, 1, 4, false, false, FormatConversion::None},
    {D3DFMT_G16R16, VK_FORMAT_R16G16_UNORM, SW(R, G, ONE, ONE), 4, 1, 4, false, false, FormatConversion::None},
    {D3DFMT_A16B16G16R16, VK_FORMAT_R16G16B16A16_UNORM, ID, 8, 1, 8, false, false, FormatConversion::None},
    {D3DFMT_R16F, VK_FORMAT_R16_SFLOAT, SW(R, ONE, ONE, ONE), 2, 1, 2, false, false, FormatConversion::None},
    {D3DFMT_G16R16F, VK_FORMAT_R16G16_SFLOAT, SW(R, G, ONE, ONE), 4, 1, 4, false, false, FormatConversion::None},
    {D3DFMT_A16B16G16R16F, VK_FORMAT_R16G16B16A16_SFLOAT, ID, 8, 1, 8, false, false, FormatConversion::None},
    {D3DFMT_R32F, VK_FORMAT_R32_SFLOAT, SW(R, ONE, ONE, ONE), 4, 1, 4, false, false, FormatConversion::None},
    {D3DFMT_G32R32F, VK_FORMAT_R32G32_SFLOAT, SW(R, G, ONE, ONE), 8, 1, 8, false, false, FormatConversion::None},
    {D3DFMT_A32B32G32R32F, VK_FORMAT_R32G32B32A32_SFLOAT, ID, 16, 1, 16, false, false, FormatConversion::None},
    {D3DFMT_DXT1, VK_FORMAT_BC1_RGBA_UNORM_BLOCK, ID, 8, 4, 8, false, false, FormatConversion::None},
    {D3DFMT_DXT2, VK_FORMAT_BC2_UNORM_BLOCK, ID, 16, 4, 16, false, false, FormatConversion::None},
    {D3DFMT_DXT3, VK_FORMAT_BC2_UNORM_BLOCK, ID, 16, 4, 16, false, false, FormatConversion::None},
    {D3DFMT_DXT4, VK_FORMAT_BC3_UNORM_BLOCK, ID, 16, 4, 16, false, false, FormatConversion::None},
    {D3DFMT_DXT5, VK_FORMAT_BC3_UNORM_BLOCK, ID, 16, 4, 16, false, false, FormatConversion::None},
    {D3DFMT_D16, VK_FORMAT_D16_UNORM, ID, 2, 1, 2, true, false, FormatConversion::None},
    {D3DFMT_D16_LOCKABLE, VK_FORMAT_D16_UNORM, ID, 2, 1, 2, true, false, FormatConversion::None},
    {D3DFMT_D24S8, VK_FORMAT_D24_UNORM_S8_UINT, ID, 4, 1, 4, true, true, FormatConversion::None},
    {D3DFMT_D24X8, VK_FORMAT_D24_UNORM_S8_UINT, ID, 4, 1, 4, true, true, FormatConversion::None},
    {D3DFMT_D24X4S4, VK_FORMAT_D24_UNORM_S8_UINT, ID, 4, 1, 4, true, true, FormatConversion::None},
    {D3DFMT_D32, VK_FORMAT_D32_SFLOAT, ID, 4, 1, 4, true, false, FormatConversion::None},
    {D3DFMT_D32F_LOCKABLE, VK_FORMAT_D32_SFLOAT, ID, 4, 1, 4, true, false, FormatConversion::None},
    {D3DFMT_D24FS8, VK_FORMAT_D24_UNORM_S8_UINT, ID, 4, 1, 4, true, true, FormatConversion::None},
    {kFmtINTZ, VK_FORMAT_D24_UNORM_S8_UINT, SW(R, R, R, R), 4, 1, 4, true, true, FormatConversion::None},
    {kFmtNULL, VK_FORMAT_R8_UNORM, ID, 1, 1, 1, false, false, FormatConversion::None},
};

static FormatInfo s_kUnknown = {D3DFMT_UNKNOWN, VK_FORMAT_UNDEFINED, ID, 0, 1, 0, false, false,
                                FormatConversion::None};

static const FormatInfo kExpanded4444[] = {
    {D3DFMT_A4R4G4B4, VK_FORMAT_B8G8R8A8_UNORM, ID, 2, 1, 4, false, false, FormatConversion::A4R4G4B4ToBGRA8},
    {D3DFMT_X4R4G4B4, VK_FORMAT_B8G8R8A8_UNORM, SW(IDENTITY, IDENTITY, IDENTITY, ONE), 2, 1, 4, false, false,
     FormatConversion::A4R4G4B4ToBGRA8},
};
static bool s_bPacked4444 = true;

void SetPacked4444(bool bEnabled) { s_bPacked4444 = bEnabled; }

const FormatInfo& GetFormatInfo(D3DFORMAT eFormat)
{
    if (!s_bPacked4444)
        for (const FormatInfo& k : kExpanded4444)
            if (k.d3d == eFormat)
                return k;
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

void ConvertRows(const FormatInfo& kInfo, const uint8_t* pSrc, uint32_t uiSrcPitch, uint8_t* pDst,
                 uint32_t uiDstPitch, uint32_t uiWidth, uint32_t uiRows)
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
        if (kInfo.conversion == FormatConversion::A4R4G4B4ToBGRA8)
        {
            for (uint32_t x = 0; x < uiWidth; x++)
            {
                const uint16_t v = (uint16_t)(s[x * 2] | (s[x * 2 + 1] << 8));
                d[x * 4 + 0] = (uint8_t)((v & 0xF) * 17);
                d[x * 4 + 1] = (uint8_t)(((v >> 4) & 0xF) * 17);
                d[x * 4 + 2] = (uint8_t)(((v >> 8) & 0xF) * 17);
                d[x * 4 + 3] = (uint8_t)((v >> 12) * 17);
            }
            continue;
        }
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
    if (kInfo.conversion == FormatConversion::A4R4G4B4ToBGRA8)
    {
        for (uint32_t x = 0; x < uiWidth; x++)
        {
            const uint8_t* s = pSrc + x * 4;
            const uint16_t v = (uint16_t)((s[3] >> 4) << 12 | (s[2] >> 4) << 8 | (s[1] >> 4) << 4 | (s[0] >> 4));
            pDst[x * 2] = (uint8_t)v;
            pDst[x * 2 + 1] = (uint8_t)(v >> 8);
        }
        return;
    }
    memcpy(pDst, pSrc, FormatPitch(kInfo, uiWidth));
}

// ---- DDS ----------------------------------------------------------------------------------------------------------

bool ParseDDS(const void* pData, size_t uiSize, DDSInfo& kOut)
{
    return rhi::ParseDDS(pData, uiSize, kOut) && GetFormatInfo(kOut.format).vk != VK_FORMAT_UNDEFINED;
}

}  // namespace vk
}  // namespace rhi
