// D3D9 formats on Vulkan: the VkFormat used for each D3DFORMAT, the component swizzle that makes a sampled read
// return what D3D9 returns, block sizes for lock pitches, and CPU conversions for formats Vulkan lacks.
#pragma once

#include "RHI/DDS.h"
#include "RHI/Vulkan/VkCommon.h"

namespace rhi
{
namespace vk
{

enum class FormatConversion : uint8_t
{
    None,
    R8G8B8ToBGRA8,    // 24-bit RGB (memory B, G, R) -> B8G8R8A8 with alpha 255
    A4R4G4B4ToBGRA8,  // 16-bit ARGB nibbles -> B8G8R8A8, without VK_EXT_4444_formats
};

struct FormatInfo
{
    D3DFORMAT d3d;
    VkFormat vk;             // VK_FORMAT_UNDEFINED = unsupported
    VkComponentMapping swizzle;
    uint8_t blockBytes;      // bytes per pixel, or per 4x4 block for compressed formats
    uint8_t blockDim;        // 1, or 4 for block-compressed formats
    uint8_t vkBlockBytes;    // bytes per pixel/block in the Vulkan format (differs when converted)
    bool depth;
    bool stencil;
    FormatConversion conversion;
};

// Never null: unknown formats return an entry with vk = VK_FORMAT_UNDEFINED.
const FormatInfo& GetFormatInfo(D3DFORMAT eFormat);

// Whether the device enabled VK_EXT_4444_formats; without it A4R4G4B4 and X4R4G4B4 expand to B8G8R8A8.
void SetPacked4444(bool bEnabled);

// One converted row back to D3D9 layout (lock readback).
void ConvertRowBack(const FormatInfo& kInfo, const uint8_t* pSrc, uint8_t* pDst, uint32_t uiWidth);

// D3D9 lock pitch and size of one subresource level.
uint32_t FormatPitch(const FormatInfo& kInfo, uint32_t uiWidth);
uint32_t FormatRows(const FormatInfo& kInfo, uint32_t uiHeight);
inline uint32_t MipDim(uint32_t v, uint32_t uiLevel) { return (v >> uiLevel) ? (v >> uiLevel) : 1; }

// Copies rows of a D3D9-layout subresource into Vulkan layout (applying the format conversion).
void ConvertRows(const FormatInfo& kInfo, const uint8_t* pSrc, uint32_t uiSrcPitch, uint8_t* pDst,
                 uint32_t uiDstPitch, uint32_t uiWidth, uint32_t uiRows);

// rhi::ParseDDS (RHI/DDS.h), false also for formats this backend lacks.
using rhi::DDSInfo;
bool ParseDDS(const void* pData, size_t uiSize, DDSInfo& kOut);

}  // namespace vk
}  // namespace rhi
