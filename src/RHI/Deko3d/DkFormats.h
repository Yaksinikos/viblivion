// deko3d RHI backend: D3DFORMAT info, lock pitches, CPU conversions and mips.
#pragma once

#if defined(VIBLIVION_DEKO3D)

#include "RHI/Deko3d/DkCommon.h"

#include <vector>

namespace rhi
{
namespace dk
{

enum class FormatConversion : uint8_t
{
    None,
    R8G8B8ToBGRA8,
};

struct FormatInfo
{
    D3DFORMAT d3d;
    DkImageFormat dk;         // DkImageFormat_None = unsupported
    DkImageSwizzle swizzle[4];  // sampled reads match D3D9
    uint8_t blockBytes;       // D3D9 bytes per pixel, or per 4x4 block
    uint8_t blockDim;
    uint8_t dkBlockBytes;
    bool depth, stencil;
    bool render;              // colour target with D3D9's channel order
    bool blit;                // the 2D engine takes it
    bool filter;              // the 2D engine filters it linearly
    FormatConversion conversion;
};

const FormatInfo& GetFormatInfo(D3DFORMAT eFormat);

uint32_t FormatPitch(const FormatInfo& kInfo, uint32_t uiWidth);
uint32_t FormatRows(const FormatInfo& kInfo, uint32_t uiHeight);
inline uint32_t MipDim(uint32_t v, uint32_t uiLevel) { return (v >> uiLevel) ? (v >> uiLevel) : 1; }

void ConvertRows(const FormatInfo& kInfo, const uint8_t* pSrc, uint32_t uiSrcPitch, uint8_t* pDst, uint32_t uiDstPitch,
                 uint32_t uiWidth, uint32_t uiRows);
void ConvertRowBack(const FormatInfo& kInfo, const uint8_t* pSrc, uint8_t* pDst, uint32_t uiWidth);
// Moves a D3D9 clear colour to the channels the view swizzle reads.
void PhysicalColor(const FormatInfo& kInfo, float af[4]);

// DkMipGen.cpp
bool CanGenMipsFormat(D3DFORMAT eFmt);
bool DecodeBCToBGRA8(D3DFORMAT eFmt, const uint8_t* pSrc, uint32_t uiW, uint32_t uiH, std::vector<uint8_t>& kDst);
void EncodeBGRA8ToBC(D3DFORMAT eFmt, const uint8_t* pBGRA, uint32_t uiW, uint32_t uiH, uint8_t* pDst);
bool BoxFilter2x2(D3DFORMAT eFmt, const uint8_t* pSrc, uint32_t uiSW, uint32_t uiSH, std::vector<uint8_t>& kDst);

}  // namespace dk
}  // namespace rhi

#endif
