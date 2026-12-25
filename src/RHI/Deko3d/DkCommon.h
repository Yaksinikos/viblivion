// deko3d backend: shared helpers, in rhi::dk to link beside Vulkan.
#pragma once

#if defined(VIBLIVION_DEKO3D)

#include "RHI/RHI.h"

// Win32Compat.h empties near and far, which are DkViewport fields.
#pragma push_macro("near")
#pragma push_macro("far")
#undef near
#undef far
#include <deko3d.h>
#pragma pop_macro("far")
#pragma pop_macro("near")

#include <stdint.h>
#include <string.h>

#include <atomic>

namespace rhi
{
namespace dk
{

template <class B> class RefCounted : public B
{
public:
    ULONG AddRef() override { return (ULONG)m_aRef.fetch_add(1, std::memory_order_relaxed) + 1; }
    ULONG Release() override
    {
        LONG l = m_aRef.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (!l)
            OnFinalRelease();
        return (ULONG)l;
    }

protected:
    virtual void OnFinalRelease() { delete this; }
    std::atomic<LONG> m_aRef{1};
};

inline uint64_t HashBytes(const void* p, size_t n, uint64_t h = 0xcbf29ce484222325ull)
{
    const uint8_t* b = (const uint8_t*)p;
    for (size_t i = 0; i < n; i++)
        h = (h ^ b[i]) * 0x100000001b3ull;
    return h;
}

inline uint64_t AlignUp(uint64_t v, uint64_t a) { return (v + a - 1) & ~(a - 1); }

inline float AsFloat(DWORD d)
{
    float f;
    memcpy(&f, &d, 4);
    return f;
}

inline void ColorToFloat(DWORD c, float* p)
{
    p[0] = ((c >> 16) & 0xFF) / 255.0f;
    p[1] = ((c >> 8) & 0xFF) / 255.0f;
    p[2] = (c & 0xFF) / 255.0f;
    p[3] = ((c >> 24) & 0xFF) / 255.0f;
}

}  // namespace dk
}  // namespace rhi

// Logs once per call site.
#define VIBLIVION_DK_LOG_ONCE(...)                                \
    do                                                            \
    {                                                             \
        static std::atomic<bool> s_aLogged{false};                \
        if (!s_aLogged.exchange(true, std::memory_order_relaxed)) \
            ::rhi::Log(__VA_ARGS__);                              \
    } while (0)

#endif
