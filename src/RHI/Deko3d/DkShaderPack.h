// romfs:/dksh.pack, little-endian: header, entries sorted by unique key, DKSH
// blobs 16-byte aligned. No deko3d include: host tools build this.
#pragma once

#include <stdint.h>

namespace rhi
{
namespace dk
{

const char kPackMagic[4] = {'D', 'K', 'P', 'K'};
const uint32_t kPackVersion = 1;
const uint32_t kPackMaxEntries = 1u << 16;   // the index is loaded whole
const uint32_t kPackMaxBlobBytes = 1u << 20; // the game's largest is a few KB

struct DkPackHeader
{
    char acMagic[4];
    uint32_t uiVersion;
    uint32_t uiCount;
    uint32_t uiReserved;
};

struct DkPackEntry
{
    uint64_t uiKey;
    uint32_t uiOffset;
    uint32_t uiSize;
};

static_assert(sizeof(DkPackHeader) == 16, "DkPackHeader layout");
static_assert(sizeof(DkPackEntry) == 16, "DkPackEntry layout");

}  // namespace dk
}  // namespace rhi
