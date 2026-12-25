// See DDS.h.
#include "RHI/DDS.h"

namespace rhi
{

#pragma pack(push, 1)
struct DDSPixelFormat
{
    uint32_t size, flags, fourCC, rgbBitCount, rMask, gMask, bMask, aMask;
};
struct DDSHeader
{
    uint32_t magic, size, flags, height, width, pitchOrLinearSize, depth, mipMapCount, reserved1[11];
    DDSPixelFormat pf;
    uint32_t caps, caps2, caps3, caps4, reserved2;
};
#pragma pack(pop)

static D3DFORMAT DDSFormat(const DDSPixelFormat& pf)
{
    enum
    {
        kFourCC = 0x4,
        kRGB = 0x40,
        kLuminance = 0x20000,
        kAlpha = 0x2,
        kAlphaPixels = 0x1,
        kBumpDuDv = 0x80000
    };
    if (pf.flags & kFourCC)
        return (D3DFORMAT)pf.fourCC;  // DXTn, and D3DFORMAT numbers written as FOURCC (e.g. 113 = A16B16G16R16F)
    uint32_t bits = pf.rgbBitCount;
    if (pf.flags & kRGB)
    {
        bool alpha = (pf.flags & kAlphaPixels) && pf.aMask;
        if (bits == 32)
        {
            if (pf.rMask == 0xFF0000 && pf.gMask == 0xFF00 && pf.bMask == 0xFF)
                return alpha ? D3DFMT_A8R8G8B8 : D3DFMT_X8R8G8B8;
            if (pf.rMask == 0xFF && pf.gMask == 0xFF00 && pf.bMask == 0xFF0000)
                return alpha ? D3DFMT_A8B8G8R8 : D3DFMT_X8B8G8R8;
            if (pf.rMask == 0xFFFF && pf.gMask == 0xFFFF0000)
                return D3DFMT_G16R16;
            if (pf.rMask == 0x3FF00000)
                return D3DFMT_A2R10G10B10;
            if (pf.rMask == 0x3FF)
                return D3DFMT_A2B10G10R10;
        }
        else if (bits == 24)
            return D3DFMT_R8G8B8;
        else if (bits == 16)
        {
            if (pf.rMask == 0xF800)
                return D3DFMT_R5G6B5;
            if (pf.rMask == 0x7C00)
                return alpha ? D3DFMT_A1R5G5B5 : D3DFMT_X1R5G5B5;
            if (pf.rMask == 0xF00)
                return alpha ? D3DFMT_A4R4G4B4 : D3DFMT_X4R4G4B4;
        }
    }
    else if (pf.flags & kLuminance)
    {
        if (bits == 8)
            return D3DFMT_L8;
        if (bits == 16 && pf.aMask)
            return D3DFMT_A8L8;
        if (bits == 16)
            return D3DFMT_L16;
    }
    else if ((pf.flags & kAlpha) && bits == 8)
        return D3DFMT_A8;
    else if ((pf.flags & kBumpDuDv) && bits == 16)
        return D3DFMT_V8U8;
    return D3DFMT_UNKNOWN;
}

bool ParseDDS(const void* pData, size_t uiSize, DDSInfo& kOut)
{
    if (uiSize < sizeof(DDSHeader))
        return false;
    const DDSHeader& h = *(const DDSHeader*)pData;
    if (h.magic != MAKEFOURCC('D', 'D', 'S', ' ') || h.size != 124)
        return false;
    kOut.format = DDSFormat(h.pf);
    if (kOut.format == D3DFMT_UNKNOWN)
        return false;
    kOut.width = h.width ? h.width : 1;
    kOut.height = h.height ? h.height : 1;
    kOut.depth = 1;
    kOut.levels = (h.flags & 0x20000) && h.mipMapCount ? h.mipMapCount : 1;
    kOut.type = D3DRTYPE_TEXTURE;
    if (h.caps2 & 0x200)
        kOut.type = D3DRTYPE_CUBETEXTURE;
    else if ((h.caps2 & 0x200000) && h.depth > 1)
    {
        kOut.type = D3DRTYPE_VOLUMETEXTURE;
        kOut.depth = h.depth;
    }
    kOut.data = (const uint8_t*)pData + sizeof(DDSHeader);
    kOut.dataSize = uiSize - sizeof(DDSHeader);
    return true;
}

}  // namespace rhi
