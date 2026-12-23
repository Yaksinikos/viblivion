// SDL2 implementation of VkPlatform.h (VIBLIVION_SDL). The native window argument is ignored: SDL has one window.
#if defined(VIBLIVION_SDL)

#include "RHI/Vulkan/VkPlatform.h"
#include "Port/Platform.h"

#include <SDL.h>
#include <SDL_vulkan.h>
#include <algorithm>

namespace rhi
{
namespace vk
{
namespace platform
{

static SDL_Window* Window() { return (SDL_Window*)port::GetSDLWindow(); }

PFN_vkGetInstanceProcAddr GetLoader()
{
    return (PFN_vkGetInstanceProcAddr)SDL_Vulkan_GetVkGetInstanceProcAddr();
}

void GetSurfaceInstanceExtensions(std::vector<const char*>& kOut)
{
    unsigned int uiCount = 0;
    if (!SDL_Vulkan_GetInstanceExtensions(Window(), &uiCount, 0))
        return;
    size_t uiBase = kOut.size();
    kOut.resize(uiBase + uiCount);
    SDL_Vulkan_GetInstanceExtensions(Window(), &uiCount, kOut.data() + uiBase);
}

VkResult CreateSurface(VkInstance hInstance, void*, VkSurfaceKHR* pSurface)
{
    return SDL_Vulkan_CreateSurface(Window(), hInstance, pSurface) ? VK_SUCCESS : VK_ERROR_INITIALIZATION_FAILED;
}

bool GetWindowClientSize(void*, uint32_t& uiWidth, uint32_t& uiHeight)
{
    SDL_Window* pWindow = Window();
    if (!pWindow || (SDL_GetWindowFlags(pWindow) & SDL_WINDOW_MINIMIZED))
        return false;
    int w = 0, h = 0;
    SDL_GetWindowSizeInPixels(pWindow, &w, &h);   // not the Metal layer's size (PlatformSDL.cpp PixelDensity)
    uiWidth = (uint32_t)std::max(w, 0);
    uiHeight = (uint32_t)std::max(h, 0);
    return uiWidth && uiHeight;
}

void MakeFullscreenWindow(void*)
{
    if (SDL_Window* pWindow = Window())
        SDL_SetWindowFullscreen(pWindow, SDL_WINDOW_FULLSCREEN_DESKTOP);   // borderless, as the Win32 version
}

static DisplayMode FromSDL(const SDL_DisplayMode& m)
{
    DisplayMode k = {(uint32_t)m.w, (uint32_t)m.h, (uint32_t)m.refresh_rate, SDL_BITSPERPIXEL(m.format)};
    if (k.bitsPerPixel == 24)
        k.bitsPerPixel = 32;   // SDL reports XRGB8888 as 24
    return k;
}

void EnumDisplayModes(std::vector<DisplayMode>& kOut)
{
    kOut.clear();
    int iCount = SDL_GetNumDisplayModes(0);
    for (int i = 0; i < iCount; i++)
    {
        SDL_DisplayMode m;
        if (SDL_GetDisplayMode(0, i, &m))
            continue;
        DisplayMode k = FromSDL(m);
        if (k.bitsPerPixel != 32 && k.bitsPerPixel != 16)
            continue;
        bool bDup = false;
        for (const DisplayMode& o : kOut)
            bDup |= o.width == k.width && o.height == k.height && o.refreshRate == k.refreshRate &&
                    o.bitsPerPixel == k.bitsPerPixel;
        if (!bDup)
            kOut.push_back(k);
    }
    // WSLg and some Wayland compositors list nothing: offer the desktop mode.
    if (kOut.empty())
        kOut.push_back(GetCurrentDisplayMode());
    // Fullscreen is the scaled desktop, so common sizes that fit it work too; macOS lists only the panel's own modes.
    static const uint32_t kSizes[][2] = {{640, 480}, {800, 600}, {1024, 768}, {1280, 720}, {1280, 800}, {1280, 960},
                                         {1280, 1024}, {1366, 768}, {1440, 900}, {1600, 900}, {1600, 1200},
                                         {1680, 1050}, {1920, 1080}, {1920, 1200}, {2560, 1440}, {2560, 1600}};
    const DisplayMode kDesk = GetCurrentDisplayMode();
    for (const uint32_t* wh : kSizes)
    {
        if (wh[0] > kDesk.width || wh[1] > kDesk.height)
            continue;
        bool bHave = false;
        for (const DisplayMode& o : kOut)
            bHave |= o.width == wh[0] && o.height == wh[1] && o.bitsPerPixel == kDesk.bitsPerPixel;
        if (!bHave)
            kOut.push_back({wh[0], wh[1], kDesk.refreshRate, kDesk.bitsPerPixel});
    }
    std::sort(kOut.begin(), kOut.end(), [](const DisplayMode& a, const DisplayMode& b) {
        if (a.width != b.width)
            return a.width < b.width;
        if (a.height != b.height)
            return a.height < b.height;
        return a.refreshRate < b.refreshRate;
    });
}

DisplayMode GetCurrentDisplayMode()
{
    SDL_DisplayMode m = {};
    SDL_GetDesktopDisplayMode(0, &m);
    DisplayMode k = FromSDL(m);
    if (k.bitsPerPixel != 16)
        k.bitsPerPixel = 32;
    return k;
}

void* GetPrimaryMonitor()
{
    return (void*)(intptr_t)1;   // display index 0; non-null as an HMONITOR
}

}  // namespace platform
}  // namespace vk
}  // namespace rhi

#endif
