// deko3d backend: shader binaries. GLSL is rewritten for uam and looked up by
// hash: the pack, the SD cache, then libuam. A miss draws nothing.
#pragma once

#include "RHI/Deko3d/DkGlsl.h"

#include <deko3d.h>

#include <stdint.h>
#include <string>

namespace rhi
{
namespace dk
{

struct ShaderLibraryStats
{
    uint32_t uiPack, uiCache, uiCompiled, uiMisses;
    uint64_t uiCodeBytes;
};

class ShaderLibrary
{
public:
    // The pack may be missing. An empty pCacheDir or pMissDir disables it.
    bool Init(DkDevice hDevice, const char* pPackPath, const char* pCacheDir, const char* pMissDir,
              uint64_t uiCacheLimitBytes, std::string& kError);
    void Shutdown();

    // Any thread. Valid until Shutdown; null if there is no binary.
    const DkShader* Get(const std::string& kVkGlsl, bool bPixel, const char* pName);

    ShaderLibraryStats GetStats();

private:
    struct Impl;
    Impl* m_pImpl = nullptr;
};

}  // namespace dk
}  // namespace rhi
