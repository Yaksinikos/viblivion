// SDL2 window and event pump (see Port/Platform.h).
#ifdef VIBLIVION_SDL

#include <mutex>
#include "Port/Platform.h"
#include "Port/PortLog.h"
#include "Port/SDL/PortSDL.h"
#include "Port/Switch/SwitchPort.h"
#include <SDL.h>
#ifdef __APPLE__
#include <pthread.h>
#endif
#include <SDL_syswm.h>
#include <SDL_vulkan.h>

#ifdef _WIN32
// Before the C++ static constructors: DLLs load from <exe dir>\viblivion and System32 only (delay-loaded, see
// build_x64.py), so 32-bit DLLs that mods leave in an Oblivion folder are never picked up.
static void SetDllDirectories()
{
    wchar_t acDir[MAX_PATH + 16];
    DWORD n = GetModuleFileNameW(0, acDir, MAX_PATH);
    while (n && acDir[n - 1] != L'\\' && acDir[n - 1] != L'/')
        n--;
    if (!n)
        return;
    wcscpy(acDir + n, L"viblivion");
    // Looked up: the build targets the Windows 7 headers, and Windows 7 has them only with KB2533623.
    typedef BOOL(WINAPI * SetDefaultFn)(DWORD);
    typedef void*(WINAPI * AddFn)(const wchar_t*);
    HMODULE hKernel = GetModuleHandleW(L"kernel32.dll");
    SetDefaultFn pSetDefault = (SetDefaultFn)GetProcAddress(hKernel, "SetDefaultDllDirectories");
    AddFn pAdd = (AddFn)GetProcAddress(hKernel, "AddDllDirectory");
    if (pSetDefault && pAdd && pAdd(acDir))
        pSetDefault(0x00000800 | 0x00000400);   // LOAD_LIBRARY_SEARCH_SYSTEM32 | LOAD_LIBRARY_SEARCH_USER_DIRS
    else
        SetDllDirectoryW(acDir);
}
#pragma section(".CRT$XCB", read)
extern "C" __declspec(allocate(".CRT$XCB")) void (*g_pfnSetDllDirectories)(void) = SetDllDirectories;
#pragma comment(linker, "/include:g_pfnSetDllDirectories")
#endif

namespace port
{
    static SDL_Window* s_pWindow;
    static UInt32 s_uiWindowEvents = WINDOW_SIZE_CHANGED;   // the first frame checks the drawable
    static bool s_bOwnResize;   // set by our size and fullscreen calls until the renderer sees the size settle
    static WindowCallbacks s_kCallbacks;
    static Uint64 s_uiPumpTicks, s_uiPumpMax;
    static UInt32 s_uiPumpCalls;
#ifdef _WIN32
    static DWORD s_uiWindowThread;

    void PumpLoadWindowEvents()
    {
        if (GetCurrentThreadId() != s_uiWindowThread)
            return;
        static DWORD lastPumpTime;
        DWORD now = GetTickCount();
        if (now - lastPumpTime >= 16)
        {
            lastPumpTime = now;
            SDL_PumpEvents();
        }
    }
#endif

    // Outer frame offset of the client area (0 before the window is decorated).
    static void FrameBorders(int& aiLeft, int& aiTop)
    {
        int iBottom = 0, iRight = 0;
        aiLeft = aiTop = 0;
        SDL_GetWindowBordersSize(s_pWindow, &aiTop, &aiLeft, &iBottom, &iRight);
    }

    // [Display] iLocation X/Y count from the primary display's corner, as on Windows; X11's desktop origin is the
    // leftmost monitor's.
    static void PrimaryOrigin(int& aiX, int& aiY)
    {
        SDL_Rect kBounds;
        aiX = aiY = 0;
        if (SDL_GetDisplayBounds(0, &kBounds) == 0)
        {
            aiX = kBounds.x;
            aiY = kBounds.y;
        }
    }

    // The display holding a desktop point, else the primary (a monitor since unplugged).
    static int DisplayAt(int aiX, int aiY)
    {
        SDL_Point kPoint = { aiX, aiY };
        SDL_Rect kBounds;
        for (int i = 0; i < SDL_GetNumVideoDisplays(); i++)
        {
            if (SDL_GetDisplayBounds(i, &kBounds) == 0 && SDL_PointInRect(&kPoint, &kBounds))
                return i;
        }
        return 0;
    }

    void* CreateMainWindow(const char* apTitle, void* ahInstance, const WindowCallbacks& akCallbacks)
    {
        s_kCallbacks = akCallbacks;
        SDL_SetMainReady();
        SDL_SetHint(SDL_HINT_WINDOWS_INTRESOURCE_ICON, "101");   // the exe's icon resource, as retail
        SDL_SetHint(SDL_HINT_WINDOWS_INTRESOURCE_ICON_SMALL, "101");
        SDL_SetHint(SDL_HINT_VIDEO_ALLOW_SCREENSAVER, "1");
        SDL_SetHint(SDL_HINT_VIDEO_MINIMIZE_ON_FOCUS_LOSS, "0");
#ifdef __APPLE__
        // Fullscreen covers the whole screen, camera housing strip included, not a Space (read at SDL_Init).
        SDL_SetHint("SDL_VIDEO_MAC_FULLSCREEN_SPACES", "0");
#endif
#ifdef _WIN32
        // Real pixels under display scaling: unaware, Windows reports 1536x864 for a 1080p screen at 125%, which is no
        // display mode (fullscreen fails) and renders windowed at that size, stretched.
        SDL_SetHint(SDL_HINT_WINDOWS_DPI_AWARENESS, "permonitorv2");
        // Class name as retail, so the single-instance FindWindowA still finds a running game.
        SDL_RegisterApp(apTitle, 3 /* CS_VREDRAW | CS_HREDRAW */, ahInstance);
#endif
        if (SDL_Init(SDL_INIT_VIDEO) < 0)
        {
            PortLog("SDL_Init: %s\n", SDL_GetError());
            return 0;
        }
#ifdef __SWITCH__
        // SDL's Switch video has no Vulkan: the linked driver renders to the default NWindow; SDL keeps focus and events.
        s_pWindow = SDL_CreateWindow(apTitle, 0, 0, 1280, 720, SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN);
#else
        // The Vulkan backend loads its entry points through SDL's loader (VkPlatformSDL.cpp).
        const char* pVulkan = 0;
#ifdef __APPLE__
        // The loader next to the binary (CMakeLists.txt copies it): dyld does not search there for bare names.
        std::string kVulkan;
        if (char* pBase = SDL_GetBasePath())
        {
            kVulkan = std::string(pBase) + "libvulkan.1.dylib";
            SDL_free(pBase);
            if (access(kVulkan.c_str(), R_OK) == 0)
                pVulkan = kVulkan.c_str();
        }
#endif
        if (SDL_Vulkan_LoadLibrary(pVulkan) < 0)
            PortLog("SDL_Vulkan_LoadLibrary: %s\n", SDL_GetError());
#ifdef __APPLE__
        // Retina: the swapchain gets the display's pixels, not its points (a 2x downscale and macOS's upscale back).
        s_pWindow = SDL_CreateWindow(apTitle, 0, 0, 320, 240, SDL_WINDOW_SHOWN | SDL_WINDOW_VULKAN | SDL_WINDOW_ALLOW_HIGHDPI);
#else
        s_pWindow = SDL_CreateWindow(apTitle, 0, 0, 320, 240, SDL_WINDOW_SHOWN | SDL_WINDOW_VULKAN);
#endif
#endif
        if (!s_pWindow)
        {
            PortLog("SDL_CreateWindow: %s\n", SDL_GetError());
            return 0;
        }
        int iLeft, iTop, iOriginX, iOriginY;
        FrameBorders(iLeft, iTop);
        PrimaryOrigin(iOriginX, iOriginY);
        SDL_SetWindowPosition(s_pWindow, iOriginX + iLeft, iOriginY + iTop);
#ifdef __APPLE__
        SDL_RaiseWindow(s_pWindow);   // a process started from a shell is not activated; Windows focuses a new window
#endif
        SDL_StopTextInput();   // keys come as scancodes; no IME
        SDL_ShowCursor(SDL_DISABLE);   // hidden over the client area only, as WinProc's WM_NCHITTEST did
#ifdef __SWITCH__
        return s_pWindow;   // no window-manager info on Horizon
#endif
        SDL_SysWMinfo kInfo;
        SDL_VERSION(&kInfo.version);
        if (!SDL_GetWindowWMInfo(s_pWindow, &kInfo))
            return 0;
#ifdef _WIN32
        s_uiWindowThread = GetCurrentThreadId();
        return kInfo.info.win.window;
#else
        return s_pWindow;
#endif
    }

    void* GetSDLWindow() { return s_pWindow; }

    void AudioCloseForExit();
    void ShutdownPlatform()
    {
        AudioCloseForExit();
        if (s_pWindow)
            SDL_DestroyWindow(s_pWindow);
        s_pWindow = 0;
        SDL_Quit();
    }

    // Drawable pixels per window point: 2 on a Retina display (SDL_WINDOW_ALLOW_HIGHDPI), 1 elsewhere. Pixel sizes come
    // from SDL_GetWindowSizeInPixels: SDL2's SDL_Vulkan_GetDrawableSize on macOS returns the Metal layer's size, which
    // MoltenVK sets to the last swapchain's, so one bad size during a fullscreen switch would stick.
    static float PixelDensity()
    {
#ifdef __SWITCH__
        return 1.0f;
#else
        int iW = 0, iH = 0, iPixW = 0, iPixH = 0;
        SDL_GetWindowSize(s_pWindow, &iW, &iH);
        SDL_GetWindowSizeInPixels(s_pWindow, &iPixW, &iPixH);
        return iW > 0 && iPixW > 0 ? (float)iPixW / (float)iW : 1.0f;
#endif
    }

    void SetWindowClientRect(SInt32 aiX, SInt32 aiY, UInt32 auiWidth, UInt32 auiHeight, bool abCentre)
    {
#ifndef __SWITCH__
        SDL_SetWindowResizable(s_pWindow, SDL_TRUE);   // Present letterboxes the back buffer into any size
        if (SDL_GetWindowFlags(s_pWindow) & SDL_WINDOW_FULLSCREEN)
            SDL_SetWindowFullscreen(s_pWindow, 0);
        s_bOwnResize = true;
        s_uiWindowEvents |= WINDOW_SIZE_CHANGED;   // settles (and ends) even if no size event comes
#endif
        // iSize is in pixels, SDL window sizes in points.
        float fDensity = PixelDensity();
        int iW = (int)((float)auiWidth / fDensity + 0.5f), iH = (int)((float)auiHeight / fDensity + 0.5f);
        int iX, iY;
        PrimaryOrigin(iX, iY);
        iX += aiX;
        iY += aiY;
        int iTop = 0, iLeft = 0, iBottom = 0, iRight = 0;
        SDL_GetWindowBordersSize(s_pWindow, &iTop, &iLeft, &iBottom, &iRight);
#ifndef __SWITCH__
        SDL_Rect kUsable;
        int iDisplay = DisplayAt(iX, iY);
        if (iW > 0 && iH > 0 && SDL_GetDisplayUsableBounds(iDisplay, &kUsable) == 0)
        {
            int iMaxW = kUsable.w - iLeft - iRight, iMaxH = kUsable.h - iTop - iBottom;
            if (iMaxW > 0 && iMaxH > 0 && (iW > iMaxW || iH > iMaxH))
            {
                // Keep the aspect so the letterbox stays empty.
                if ((long long)iW * iMaxH > (long long)iH * iMaxW)
                {
                    iH = (int)((long long)iH * iMaxW / iW);
                    iW = iMaxW;
                }
                else
                {
                    iW = (int)((long long)iW * iMaxH / iH);
                    iH = iMaxH;
                }
            }
            int iOuterW = iW + iLeft + iRight, iOuterH = iH + iTop + iBottom;
            if (iX + iOuterW > kUsable.x + kUsable.w)
                iX = kUsable.x + kUsable.w - iOuterW;
            if (iY + iOuterH > kUsable.y + kUsable.h)
                iY = kUsable.y + kUsable.h - iOuterH;
            if (iX < kUsable.x)
                iX = kUsable.x;
            if (iY < kUsable.y)
                iY = kUsable.y;
        }
#endif
        SDL_SetWindowSize(s_pWindow, iW, iH);
#ifndef __SWITCH__
        if (abCentre)
            SDL_SetWindowPosition(s_pWindow, SDL_WINDOWPOS_CENTERED_DISPLAY(iDisplay), SDL_WINDOWPOS_CENTERED_DISPLAY(iDisplay));
        else
#endif
            SDL_SetWindowPosition(s_pWindow, iX + iLeft, iY + iTop);
        SDL_ShowWindow(s_pWindow);
    }

    void FillUsableArea()
    {
#ifndef __SWITCH__
        SDL_SetWindowResizable(s_pWindow, SDL_TRUE);
        if (SDL_GetWindowFlags(s_pWindow) & SDL_WINDOW_FULLSCREEN)
            SDL_SetWindowFullscreen(s_pWindow, 0);
        s_bOwnResize = true;
        s_uiWindowEvents |= WINDOW_SIZE_CHANGED;   // settles (and ends) even if no size event comes
        int iTop = 0, iLeft = 0, iBottom = 0, iRight = 0;
        SDL_GetWindowBordersSize(s_pWindow, &iTop, &iLeft, &iBottom, &iRight);
        SDL_Rect kUsable;
        int iDisplay = SDL_GetWindowDisplayIndex(s_pWindow);
        if (SDL_GetDisplayUsableBounds(iDisplay < 0 ? 0 : iDisplay, &kUsable) != 0)
            return;
        SDL_SetWindowSize(s_pWindow, kUsable.w - iLeft - iRight, kUsable.h - iTop - iBottom);
        SDL_SetWindowPosition(s_pWindow, kUsable.x + iLeft, kUsable.y + iTop);
        SDL_ShowWindow(s_pWindow);
#endif
    }

    bool IsWindowFullscreen()
    {
        return s_pWindow && (SDL_GetWindowFlags(s_pWindow) & SDL_WINDOW_FULLSCREEN) != 0;
    }

    bool WindowToImage(SInt32 aiX, SInt32 aiY, UInt32 auiImageWidth, UInt32 auiImageHeight, float& afX, float& afY)
    {
        int iDrawW = 0, iDrawH = 0;
#ifdef __SWITCH__
        SDL_GetWindowSize(s_pWindow, &iDrawW, &iDrawH);
#else
        SDL_GetWindowSizeInPixels(s_pWindow, &iDrawW, &iDrawH);
#endif
        if (iDrawW <= 0 || iDrawH <= 0 || !auiImageWidth || !auiImageHeight)
            return false;
        float fDensity = PixelDensity();
        float fPX = aiX * fDensity, fPY = aiY * fDensity;
        // The rectangle VulkanDevice::W_Present blits the back buffer into: fitted, aspect kept, centred.
        float fDstW = (float)iDrawW, fDstH = (float)iDrawH;
        if ((double)auiImageWidth * iDrawH > (double)auiImageHeight * iDrawW)
            fDstH = (float)iDrawW * auiImageHeight / auiImageWidth;
        else
            fDstW = (float)iDrawH * auiImageWidth / auiImageHeight;
        afX = (fPX - (iDrawW - fDstW) * 0.5f) / fDstW;
        afY = (fPY - (iDrawH - fDstH) * 0.5f) / fDstH;
        return afX >= 0.0f && afX <= 1.0f && afY >= 0.0f && afY <= 1.0f;
    }

    UInt32 TakeWindowEvents()
    {
        UInt32 uiEvents = s_uiWindowEvents;
        s_uiWindowEvents = 0;
        return uiEvents;
    }

    bool IsOwnResizeActive()
    {
        return s_bOwnResize;
    }

    void EndOwnResize()
    {
        s_bOwnResize = false;
    }

    void SetWindowFullscreen(bool abFullscreen)
    {
#ifndef __SWITCH__
        s_bOwnResize = true;
        s_uiWindowEvents |= WINDOW_SIZE_CHANGED;   // settles (and ends) even if no size event comes
        SDL_SetWindowFullscreen(s_pWindow, abFullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
#endif
    }

    bool GetDrawableSize(UInt32& auiWidth, UInt32& auiHeight)
    {
        if (!s_pWindow || (SDL_GetWindowFlags(s_pWindow) & (SDL_WINDOW_MINIMIZED | SDL_WINDOW_HIDDEN)))
            return false;
        int iW = 0, iH = 0;
#ifdef __SWITCH__
        SDL_GetWindowSize(s_pWindow, &iW, &iH);
#else
        SDL_GetWindowSizeInPixels(s_pWindow, &iW, &iH);
#endif
        if (iW <= 0 || iH <= 0)
            return false;
        auiWidth = (UInt32)iW;
        auiHeight = (UInt32)iH;
        return true;
    }

    bool GetDesktopSize(UInt32& auiWidth, UInt32& auiHeight)
    {
        SDL_DisplayMode kMode;
        if (SDL_GetDesktopDisplayMode(0, &kMode) != 0 || kMode.w <= 0 || kMode.h <= 0)
            return false;
        auiWidth = (UInt32)kMode.w;
        auiHeight = (UInt32)kMode.h;
        return true;
    }

    void PumpEvents()
    {
        // The intro movies pump from their own thread while the main thread loads: one pump at a time.
        static std::recursive_mutex s_kPumpLock;
        std::lock_guard<std::recursive_mutex> kPumpLock(s_kPumpLock);
        Uint64 uiStart = SDL_GetPerformanceCounter();
#ifndef _WIN32   // Windows writes each key through the Win32 profile calls
        FlushIniWrites();   // the frame's ini writes, in one save
#endif
        // One pump, then drain: SDL_PollEvent would pump again for every event.
#if defined(_WIN32)
        if (GetCurrentThreadId() == s_uiWindowThread)   // the intro thread only drains the queued events
#elif defined(__APPLE__)
        if (pthread_main_np())   // Cocoa pumps on the main thread only; its waits pump for other threads
#endif
            SDL_PumpEvents();
        SDL_Event e;
        while (SDL_PeepEvents(&e, 1, SDL_GETEVENT, SDL_FIRSTEVENT, SDL_LASTEVENT) > 0)
        {
            InputEvent(e);
            switch (e.type)
            {
            case SDL_QUIT:
                if (s_kCallbacks.pfnQuit)
                    s_kCallbacks.pfnQuit();
                break;
            case SDL_WINDOWEVENT:
                switch (e.window.event)
                {
                case SDL_WINDOWEVENT_FOCUS_GAINED:
#ifdef __APPLE__
                    // Cocoa captures a relative mouse only with the cursor over the window: bring it in.
                    if (SDL_GetRelativeMouseMode() && !(SDL_GetWindowFlags(s_pWindow) & SDL_WINDOW_MOUSE_FOCUS))
                    {
                        int iW, iH;
                        SDL_GetWindowSize(s_pWindow, &iW, &iH);
                        SDL_SetRelativeMouseMode(SDL_FALSE);
                        SDL_WarpMouseInWindow(s_pWindow, iW / 2, iH / 2);
                        SDL_SetRelativeMouseMode(SDL_TRUE);
                    }
#endif
                    if (s_kCallbacks.pfnActivate && !(SDL_GetWindowFlags(s_pWindow) & SDL_WINDOW_MINIMIZED))
                        s_kCallbacks.pfnActivate(true);
                    break;
                case SDL_WINDOWEVENT_FOCUS_LOST:
                    if (s_kCallbacks.pfnActivate)
                        s_kCallbacks.pfnActivate(false);
                    break;
                case SDL_WINDOWEVENT_RESIZED:
                    if (!s_bOwnResize && !(SDL_GetWindowFlags(s_pWindow) & SDL_WINDOW_FULLSCREEN))
                        s_uiWindowEvents |= WINDOW_USER_RESIZED;
                    break;
                case SDL_WINDOWEVENT_SIZE_CHANGED:
#if SDL_VERSION_ATLEAST(2, 0, 18)
                case SDL_WINDOWEVENT_DISPLAY_CHANGED:
#endif
                    s_uiWindowEvents |= WINDOW_SIZE_CHANGED;
                    break;
                case SDL_WINDOWEVENT_MOVED:
                    if (s_kCallbacks.pfnMoved)
                    {
                        int iLeft, iTop, iOriginX, iOriginY;
                        FrameBorders(iLeft, iTop);
                        PrimaryOrigin(iOriginX, iOriginY);
                        s_kCallbacks.pfnMoved(e.window.data1 - iLeft - iOriginX, e.window.data2 - iTop - iOriginY);
                    }
                    break;
                }
                break;
            case SDL_MOUSEMOTION:
                if (s_kCallbacks.pfnMouseMove && !SDL_GetRelativeMouseMode())
                    s_kCallbacks.pfnMouseMove(e.motion.x, e.motion.y);
                break;
            }
        }
#ifdef __SWITCH__
        nx::Tick();
#endif
        Uint64 uiTicks = SDL_GetPerformanceCounter() - uiStart;
        s_uiPumpTicks += uiTicks;
        if (uiTicks > s_uiPumpMax)
            s_uiPumpMax = uiTicks;
        ++s_uiPumpCalls;
    }

    void PumpStats(double& afAvgUs, double& afMaxUs, UInt32& auiCalls)
    {
        double fUs = 1e6 / (double)SDL_GetPerformanceFrequency();
        auiCalls = s_uiPumpCalls;
        afAvgUs = s_uiPumpCalls ? (double)s_uiPumpTicks * fUs / s_uiPumpCalls : 0.0;
        afMaxUs = (double)s_uiPumpMax * fUs;
    }

    void SystemStatsLine(char* apBuf, UInt32 auiSize)
    {
#ifdef __SWITCH__
        nx::StatsLine(apBuf, auiSize);
#else
        if (auiSize)
            apBuf[0] = 0;
#endif
    }

    bool IsWindowActive()
    {
#ifdef __SWITCH__
        return s_pWindow && nx::IsInFocus();   // SDL's Switch window never takes input focus
#else
        return s_pWindow && (SDL_GetWindowFlags(s_pWindow) & SDL_WINDOW_INPUT_FOCUS) != 0;
#endif
    }

    void RequestQuit()
    {
        SDL_Event e;
        SDL_zero(e);
        e.type = SDL_QUIT;
        SDL_PushEvent(&e);
    }

    char* GetClipboardText()
    {
        if (!SDL_HasClipboardText())
            return 0;
        char* pText = SDL_GetClipboardText();
        if (!pText || !*pText)
        {
            SDL_free(pText);
            return 0;
        }
        return pText;
    }

    void FreeClipboardText(char* apText)
    {
        if (apText)
            SDL_free(apText);
    }

    bool SetClipboardText(const char* apText)
    {
        return apText && SDL_SetClipboardText(apText) == 0;
    }

    bool HasDisplayMode(UInt32 auiWidth, UInt32 auiHeight, UInt32 auiRefreshRate)
    {
        int iCount = SDL_GetNumDisplayModes(0);
        for (int i = 0; i < iCount; ++i)
        {
            SDL_DisplayMode kMode;
            if (SDL_GetDisplayMode(0, i, &kMode) == 0 && (UInt32)kMode.w == auiWidth && (UInt32)kMode.h == auiHeight
                && (UInt32)kMode.refresh_rate == auiRefreshRate)
                return true;
        }
        return false;
    }

    static char s_acGlyphDir[260];   // MAX_PATH: FileFinder copies the full glyph path
    static bool s_bGlyphDirChecked;

    const char* GlyphDir()
    {
        if (s_bGlyphDirChecked)
            return s_acGlyphDir;
        s_bGlyphDirChecked = true;
#ifdef __SWITCH__
        SDL_strlcpy(s_acGlyphDir, "romfs:/Glyphs/", sizeof(s_acGlyphDir));
#else
        char* pBase = SDL_GetBasePath();
        if (!pBase)
            return s_acGlyphDir;
#ifdef _WIN32
        SDL_snprintf(s_acGlyphDir, sizeof(s_acGlyphDir), "%sGlyphs\\", pBase);
#else
        SDL_snprintf(s_acGlyphDir, sizeof(s_acGlyphDir), "%sGlyphs/", pBase);
#endif
        SDL_free(pBase);
#endif
        char acProbe[sizeof(s_acGlyphDir) + 32];
        SDL_snprintf(acProbe, sizeof(acProbe), "%ssteamdeck/icon_xbox_a.dds", s_acGlyphDir);
        SDL_RWops* pProbe = SDL_RWFromFile(acProbe, "rb");
        if (pProbe)
            SDL_RWclose(pProbe);
        else
            s_acGlyphDir[0] = 0;
        return s_acGlyphDir;
    }
}

#endif
