// DDS parsing for the D3DX texture loader replacements.
#pragma once

#include "RHI/RHI.h"

#include <stddef.h>
#include <stdint.h>

namespace rhi
{

// Parsed DDS file: format, dimensions and a pointer to the level data (D3D9 layout, faces then levels).
struct DDSInfo
{
    D3DFORMAT format;
    D3DRESOURCETYPE type;
    uint32_t width, height, depth, levels;
    const uint8_t* data;
    size_t dataSize;
};
// False unless the format maps to a D3DFORMAT; backends check support.
bool ParseDDS(const void* pData, size_t uiSize, DDSInfo& kOut);

}  // namespace rhi
