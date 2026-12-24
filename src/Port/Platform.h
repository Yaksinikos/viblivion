// Platform layer of the VIBLIVION_SDL build: SDL2 window, events and input, OpenAL audio. Without VIBLIVION_SDL the
// retail Win32/DirectX code stays at each call site.
#ifndef PORT_PLATFORM_H
#define PORT_PLATFORM_H

#include "Types.h"
#include <stdio.h>      // FILE: the read helpers below return it
#include <sys/stat.h>   // struct _stat: without the platform's own, the declarations below declare a port::_stat
#ifdef _WIN32
#include <io.h>         // _access for the same helpers
#endif

namespace port
{
    // Let the window thread queue events while the main loop is suspended during loading or intro movies.
    // This is rate limited and does not run game event callbacks inside the loader.
#if defined(_WIN32) && defined(VIBLIVION_SDL)
    void PumpLoadWindowEvents();
#else
    inline void PumpLoadWindowEvents() {}
#endif

#ifdef VIBLIVION
    // The mod folder overlay, gated as its call sites are. FilesPosix.cpp lists the folders on POSIX; Windows has no
    // overlay listing yet (#147), so its inline bodies answer "no layers" and reads keep the plain path, which is the
    // same answer the game code's retail #else branch gives.
#ifdef _WIN32
    inline void SetModList(const char*) {}
    inline bool IsModLayerFile(const char*) { return false; }
    inline bool HasModLayers() { return false; }
#else
    // Reads the [Mods] Mod= lines of an INI file, each naming one mod folder: the last one overrides the
    // earlier ones and all of them, and loose Data files, override the archive files. Call after the INI is read.
    void SetModList(const char* apIniPath);
    // Whether a file the game asks for exists in one of those folders.
    bool IsModLayerFile(const char* apPath);
    // Whether any folder is listed at all. The places that skip loose-file lookup when bInvalidateOlderFiles is off
    // ask this first: a listed folder overrides the archives whatever that INI value says.
    bool HasModLayers();
#endif
#endif

#ifdef VIBLIVION
    // Whether a name already says where it lives: a leading separator, a UNC pair, or a volume label ("C:",
    // "sdmc:"). A caller that looks below Data has to leave such a name as it is. FilesPosix.cpp answers with the
    // rule it resolves paths by; on Windows this is the shell's own.
#ifdef _WIN32
    inline bool IsAbsolutePath(const char* apPath)
    {
        return apPath && (apPath[0] == '\\' || apPath[0] == '/' || (apPath[0] && apPath[1] == ':'));
    }
#else
    bool IsAbsolutePath(const char* apPath);
#endif
#endif

#ifndef _WIN32
    // POSIX only for now: nothing outside FilesPosix.cpp calls these list helpers yet.
    // Where the mods tree holds a file the layers did not answer with: the mod folder that holds it, or an empty name
    // when it lies loose under the mods root. A start-up report about a list the game cannot use; it reads nothing.
    bool FindModFileOutsideLayers(const char* apName, char* acFolder, UInt32 auiSize);
    // The path of a list file beside the Oblivion.ini SetModList was given; false when there is no such file.
    bool UserFilePath(const char* apName, char* acPath, UInt32 auiSize);
    // One section of such a file, in line order, as a double null terminated list: the values of its apKey lines,
    // or, with no key, its lines that are not assignments. Returns the bytes written, zero when nothing is listed.
    UInt32 ReadUserList(const char* apSection, const char* apKey, char* acOut, UInt32 auiSize, const char* apPath);
#endif

#ifdef VIBLIVION
    // Read-only file operations that use the mod overlay on every build. Writes keep the plain path.
    // Where there is no overlay to redirect a read to (Windows until #147) these are the plain calls the game code's
    // retail #else branch makes, so reads are unchanged.
#ifdef _WIN32
    inline FILE* OpenReadFile(const char* apPath, const char* apMode) { return fopen(apPath, apMode); }
    inline int AccessReadFile(const char* apPath, int aiMode) { return _access(apPath, aiMode); }
    inline int StatReadFile(const char* apPath, struct _stat* apStat) { return _stat(apPath, apStat); }
#else
    FILE* OpenReadFile(const char* apPath, const char* apMode);
    int AccessReadFile(const char* apPath, int aiMode);
    int StatReadFile(const char* apPath, struct _stat* apStat);
#endif
#endif
}

#ifdef VIBLIVION_SDL

#include "Types.h"

struct IDirectSound8;

namespace port
{
    // Window events, as the retail WinProc handled them.
    struct WindowCallbacks
    {
        void (*pfnActivate)(bool abActive);         // focus gained (not minimised) or lost
        void (*pfnMoved)(SInt32 aiX, SInt32 aiY);   // outer frame position, as WM_WINDOWPOSCHANGED
        void (*pfnQuit)();                          // close button, Alt+F4 or RequestQuit
        bool (*pfnMouseMove)(SInt32 aiX, SInt32 aiY);   // client coordinates
    };

    // Creates the main window (a 320x240 placeholder until the renderer sizes it). Returns the engine's window handle
    // (an HWND on Windows, the SDL_Window* elsewhere).
    void* CreateMainWindow(const char* apTitle, void* ahInstance, const WindowCallbacks& akCallbacks);
    // The SDL_Window* behind it, for the Vulkan surface.
    void* GetSDLWindow();
    // Windowed: client area in pixels at outer frame aiX, aiY, clamped to the display's usable area.
    void SetWindowClientRect(SInt32 aiX, SInt32 aiY, UInt32 auiWidth, UInt32 auiHeight, bool abCentre = false);
    // Windowed: the largest client area the display's usable area holds.
    void FillUsableArea();
    // The window covers its display (the game's borderless mode or the macOS green button).
    bool IsWindowFullscreen();
    // Window events since the last call: the drawable's size or display changed, the user resized the window.
    enum { WINDOW_SIZE_CHANGED = 1, WINDOW_USER_RESIZED = 2 };
    UInt32 TakeWindowEvents();
    // Our own size or fullscreen change is still settling (its resize events are not the user's).
    bool IsOwnResizeActive();
    void EndOwnResize();
    // A window point (SDL points) as a fraction of the image Present fits into the drawable; false outside it.
    bool WindowToImage(SInt32 aiX, SInt32 aiY, UInt32 auiImageWidth, UInt32 auiImageHeight, float& afX, float& afY);
    // Leaves or enters borderless fullscreen on the window's display (the back buffer is scaled to it).
    void SetWindowFullscreen(bool abFullscreen);
    // The primary display's desktop size in pixels.
    bool GetDesktopSize(UInt32& auiWidth, UInt32& auiHeight);
    // The window's drawable size in pixels (below the notch in macOS fullscreen); false while minimised.
    bool GetDrawableSize(UInt32& auiWidth, UInt32& auiHeight);
    // Replaces every PeekMessage/DispatchMessage loop. Never waits.
    void PumpEvents();
    // Time spent in PumpEvents so far, for the harness.
    void PumpStats(double& afAvgUs, double& afMaxUs, UInt32& auiCalls);
    // The window has input focus (GetActiveWindow() == the main window).
    bool IsWindowActive();
    // Platform figures for the stats overlay (empty where there are none). Main thread, about once a second.
    void SystemStatsLine(char* apBuf, UInt32 auiSize);
    // Saves ini files written since the last call (POSIX; WritePrivateProfileString keeps writes in memory).
    void FlushIniWrites();
    void ShutdownPlatform();   // after WinMain: SDL_Quit, so none of its threads outlive the game
    // After WinMain on Switch: joins finished CreateThread threads and reports live ones (the loader keeps the process).
    void ShutdownThreads();
    // Sets an ini key for this session only: reads return it, writes of the key are dropped (POSIX).
    void SetSessionIni(const char* apSection, const char* apKey, const char* apValue);
    // This thread's ini reads and writes go to the file, past the session overrides (POSIX).
    void SetIniFileOnly(bool abOn);
    // Serves apPath from memory for this session, seeded from apSource (empty if missing); never saved (POSIX).
    void SetMemoryIni(const char* apPath, const char* apSource);
    // Posts a quit, as WM_CLOSE to the window did.
    void RequestQuit();
    // UTF-8 clipboard text (null when empty); release with FreeClipboardText.
    char* GetClipboardText();
    void FreeClipboardText(char* apText);
    bool SetClipboardText(const char* apText);
    // Whether the primary display offers this mode.
    bool HasDisplayMode(UInt32 auiWidth, UInt32 auiHeight, UInt32 auiRefreshRate);

    // Input in the DirectInput shapes Controls keeps: DIK scancodes (the [Controls] ini bindings and the language
    // tables are keyed by them), DIMOUSESTATE2 and DIJOYSTATE with axes in -100..100. State reads zero while the
    // window is inactive, as a foreground DirectInput device did.
    struct MouseState { SInt32 lX, lY, lZ; UInt8 aucButtons[8]; };   // DIMOUSESTATE2
    struct PadState                                                    // DIJOYSTATE
    {
        SInt32 lX, lY, lZ, lRx, lRy, lRz;
        SInt32 alSlider[2];
        UInt32 auiPOV[4];
        UInt8 aucButtons[32];
    };
    struct PadCaps { UInt32 uiAxes, uiButtons, uiPOVs, uiAxisFlags, uiButtonFlags; };

    // abExclusiveMouse: relative mouse mode (hidden, confined cursor) while the window has focus.
    void InputInit(bool abExclusiveMouse);
    void InputPollKeyboard(UInt8 aucKeys[256]);
    void InputPollMouse(MouseState& akState);
    // Next buffered key change (DirectInput keeps 32); false when none.
    bool InputNextKey(UInt32& auiKey, bool& abDown);
    void InputClearKeys();
    UInt32 InputDoubleClickMs();
    // Opens up to auiMax game controllers (Xbox DirectInput layout) or other joysticks; returns the count.
    UInt32 InputOpenPads(PadCaps* apCaps, UInt32 auiMax);
    void InputClosePads();
    bool InputPollPad(UInt32 auiPad, PadState& akState);
    // A controller was attached or removed since the last call (reopen the pads to pick it up).
    bool InputPadsChanged();
    // The opened pad is an SDL game controller (the Xbox layout above), not a raw joystick.
    bool InputPadIsController(UInt32 auiPad);
    // Returns the matching joystick slot, or the open joystick count on a miss.
    UInt32 InputXPadJoystick(UInt32 auiPad);
    // Raw-joystick only: swap right-stick look axes (covers 4-axis layouts X,Y,Z,RZ vs X,Y,RZ,Z).
    void InputSetSwapJoystickLookAxes(bool abSwap);
    // Harness test: attaches a virtual Xbox-style controller (A and LB held, left stick right, left trigger in,
    // d-pad up) and lets the pads report while the window is inactive.
    bool InputTestVirtualPad();
    // Game controllers in XInput's shape for the menu code (BSShared/XInputManager): slots 0-3 in attach order.
    // Buttons use the XINPUT_GAMEPAD_* bits; thumb Y is positive up. False when the slot is empty.
    struct XPadState { UInt16 usButtons; UInt8 ucLeftTrigger, ucRightTrigger; SInt16 sThumbLX, sThumbLY, sThumbRX, sThumbRY; };
    bool InputPollXPad(UInt32 auiPad, XPadState& akState);
    void InputRumbleXPad(UInt32 auiPad, UInt16 ausLow, UInt16 ausHigh);   // zero stops it
    // Whose button art a controller wears, for the prompt glyphs (GamepadUI::GlyphTexture).
    enum PadFamily { PAD_FAMILY_XBOX, PAD_FAMILY_PLAYSTATION, PAD_FAMILY_NINTENDO, PAD_FAMILY_STEAMDECK, PAD_FAMILY_GENERIC };
    PadFamily InputPadFamily(UInt32 auiPad);   // an InputPollXPad slot; Xbox when empty
    // The prompt glyphs the port ships, as a folder path ending in a separator; "" when they are missing.
    const char* GlyphDir();
    // Harness: a scripted virtual controller (attached on first use; reports while the window is inactive).
    // aiButton is an SDL_GameControllerButton, aiAxis an SDL_GameControllerAxis (-32768..32767).
    bool InputVirtualPadButton(int aiButton, bool abDown);
    bool InputVirtualPadAxis(int aiAxis, SInt16 asValue);
    // Harness: one press and release of a key (DIK code), seen while the window is inactive too.
    void InputVirtualKey(UInt8 aucDik, bool abBuffered);
    // Harness: one buffered key event, for modifiers held across a chord.
    void InputVirtualKeyEvent(UInt8 aucDik, bool abDown);
    // Harness: a key held down with no key event, like one held since before a menu opened.
    void InputVirtualKeyHold(UInt8 aucDik, bool abHeld);
    void InputVirtualMouseLeft(bool abDown);

    // Audio on OpenAL Soft (no HRTF, linear resampling). The device keeps DirectSound's interfaces: buffers, 3D
    // buffers and the listener map onto OpenAL sources, so the game's DirectSound calls stay as they are.
    long AudioCreateDevice(IDirectSound8** appDevice);
    UInt32 AudioErrorCount();   // OpenAL errors so far
    // Music, DirectShow's job: one MP3 stream decoded by minimp3 on a worker into small queued OpenAL buffers.
    bool MusicOpen(const char* apPath);   // closes the current track
    bool MusicPlay(bool abPaused);        // from the start
    void MusicPause();
    void MusicResume();
    void MusicStop();
    void MusicClose();
    void MusicSetVolume(SInt32 aiMillibels);
    bool MusicTakeFinished();             // the track ran out; reported once, as EC_COMPLETE was
    void* MusicHandle();                  // non-null stand-in for the DirectShow graph pointer
    void InputSetPadDeadzone(UInt32 auiPad, float afFraction);
}

#endif
#endif
