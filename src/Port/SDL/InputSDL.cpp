// SDL2 keyboard, mouse and game controllers in DirectInput shapes (see Port/Platform.h).
#ifdef VIBLIVION_SDL

#include "Port/Platform.h"
#include "Port/SDL/PortSDL.h"
#include <SDL.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
extern "C" __declspec(dllimport) unsigned int __stdcall GetDoubleClickTime(void);
#endif

namespace port
{
    // SDL scancode -> DIK code (PC set 1; 0x80 marks extended keys).
    static const struct { UInt16 usScancode; UInt8 ucDik; } s_akKeyMap[] = {
        { SDL_SCANCODE_ESCAPE, 0x01 }, { SDL_SCANCODE_1, 0x02 }, { SDL_SCANCODE_2, 0x03 }, { SDL_SCANCODE_3, 0x04 },
        { SDL_SCANCODE_4, 0x05 }, { SDL_SCANCODE_5, 0x06 }, { SDL_SCANCODE_6, 0x07 }, { SDL_SCANCODE_7, 0x08 },
        { SDL_SCANCODE_8, 0x09 }, { SDL_SCANCODE_9, 0x0A }, { SDL_SCANCODE_0, 0x0B }, { SDL_SCANCODE_MINUS, 0x0C },
        { SDL_SCANCODE_EQUALS, 0x0D }, { SDL_SCANCODE_BACKSPACE, 0x0E }, { SDL_SCANCODE_TAB, 0x0F },
        { SDL_SCANCODE_Q, 0x10 }, { SDL_SCANCODE_W, 0x11 }, { SDL_SCANCODE_E, 0x12 }, { SDL_SCANCODE_R, 0x13 },
        { SDL_SCANCODE_T, 0x14 }, { SDL_SCANCODE_Y, 0x15 }, { SDL_SCANCODE_U, 0x16 }, { SDL_SCANCODE_I, 0x17 },
        { SDL_SCANCODE_O, 0x18 }, { SDL_SCANCODE_P, 0x19 }, { SDL_SCANCODE_LEFTBRACKET, 0x1A },
        { SDL_SCANCODE_RIGHTBRACKET, 0x1B }, { SDL_SCANCODE_RETURN, 0x1C }, { SDL_SCANCODE_LCTRL, 0x1D },
        { SDL_SCANCODE_A, 0x1E }, { SDL_SCANCODE_S, 0x1F }, { SDL_SCANCODE_D, 0x20 }, { SDL_SCANCODE_F, 0x21 },
        { SDL_SCANCODE_G, 0x22 }, { SDL_SCANCODE_H, 0x23 }, { SDL_SCANCODE_J, 0x24 }, { SDL_SCANCODE_K, 0x25 },
        { SDL_SCANCODE_L, 0x26 }, { SDL_SCANCODE_SEMICOLON, 0x27 }, { SDL_SCANCODE_APOSTROPHE, 0x28 },
        { SDL_SCANCODE_GRAVE, 0x29 }, { SDL_SCANCODE_LSHIFT, 0x2A }, { SDL_SCANCODE_BACKSLASH, 0x2B },
        { SDL_SCANCODE_NONUSHASH, 0x2B }, { SDL_SCANCODE_Z, 0x2C }, { SDL_SCANCODE_X, 0x2D },
        { SDL_SCANCODE_C, 0x2E }, { SDL_SCANCODE_V, 0x2F }, { SDL_SCANCODE_B, 0x30 }, { SDL_SCANCODE_N, 0x31 },
        { SDL_SCANCODE_M, 0x32 }, { SDL_SCANCODE_COMMA, 0x33 }, { SDL_SCANCODE_PERIOD, 0x34 },
        { SDL_SCANCODE_SLASH, 0x35 }, { SDL_SCANCODE_RSHIFT, 0x36 }, { SDL_SCANCODE_KP_MULTIPLY, 0x37 },
        { SDL_SCANCODE_LALT, 0x38 }, { SDL_SCANCODE_SPACE, 0x39 }, { SDL_SCANCODE_CAPSLOCK, 0x3A },
        { SDL_SCANCODE_F1, 0x3B }, { SDL_SCANCODE_F2, 0x3C }, { SDL_SCANCODE_F3, 0x3D }, { SDL_SCANCODE_F4, 0x3E },
        { SDL_SCANCODE_F5, 0x3F }, { SDL_SCANCODE_F6, 0x40 }, { SDL_SCANCODE_F7, 0x41 }, { SDL_SCANCODE_F8, 0x42 },
        { SDL_SCANCODE_F9, 0x43 }, { SDL_SCANCODE_F10, 0x44 }, { SDL_SCANCODE_NUMLOCKCLEAR, 0x45 },
        { SDL_SCANCODE_SCROLLLOCK, 0x46 }, { SDL_SCANCODE_KP_7, 0x47 }, { SDL_SCANCODE_KP_8, 0x48 },
        { SDL_SCANCODE_KP_9, 0x49 }, { SDL_SCANCODE_KP_MINUS, 0x4A }, { SDL_SCANCODE_KP_4, 0x4B },
        { SDL_SCANCODE_KP_5, 0x4C }, { SDL_SCANCODE_KP_6, 0x4D }, { SDL_SCANCODE_KP_PLUS, 0x4E },
        { SDL_SCANCODE_KP_1, 0x4F }, { SDL_SCANCODE_KP_2, 0x50 }, { SDL_SCANCODE_KP_3, 0x51 },
        { SDL_SCANCODE_KP_0, 0x52 }, { SDL_SCANCODE_KP_PERIOD, 0x53 }, { SDL_SCANCODE_NONUSBACKSLASH, 0x56 },
        { SDL_SCANCODE_F11, 0x57 }, { SDL_SCANCODE_F12, 0x58 }, { SDL_SCANCODE_F13, 0x64 },
        { SDL_SCANCODE_F14, 0x65 }, { SDL_SCANCODE_F15, 0x66 }, { SDL_SCANCODE_INTERNATIONAL2, 0x70 },
        { SDL_SCANCODE_INTERNATIONAL1, 0x73 }, { SDL_SCANCODE_INTERNATIONAL4, 0x79 },
        { SDL_SCANCODE_INTERNATIONAL5, 0x7B }, { SDL_SCANCODE_INTERNATIONAL3, 0x7D },
        { SDL_SCANCODE_KP_EQUALS, 0x8D }, { SDL_SCANCODE_AUDIOPREV, 0x90 }, { SDL_SCANCODE_AUDIONEXT, 0x99 },
        { SDL_SCANCODE_KP_ENTER, 0x9C }, { SDL_SCANCODE_RCTRL, 0x9D }, { SDL_SCANCODE_MUTE, 0xA0 },
        { SDL_SCANCODE_AUDIOPLAY, 0xA2 }, { SDL_SCANCODE_AUDIOSTOP, 0xA4 }, { SDL_SCANCODE_VOLUMEDOWN, 0xAE },
        { SDL_SCANCODE_VOLUMEUP, 0xB0 }, { SDL_SCANCODE_KP_COMMA, 0xB3 }, { SDL_SCANCODE_KP_DIVIDE, 0xB5 },
        { SDL_SCANCODE_PRINTSCREEN, 0xB7 }, { SDL_SCANCODE_RALT, 0xB8 }, { SDL_SCANCODE_PAUSE, 0xC5 },
        { SDL_SCANCODE_HOME, 0xC7 }, { SDL_SCANCODE_UP, 0xC8 }, { SDL_SCANCODE_PAGEUP, 0xC9 },
        { SDL_SCANCODE_LEFT, 0xCB }, { SDL_SCANCODE_RIGHT, 0xCD }, { SDL_SCANCODE_END, 0xCF },
        { SDL_SCANCODE_DOWN, 0xD0 }, { SDL_SCANCODE_PAGEDOWN, 0xD1 }, { SDL_SCANCODE_INSERT, 0xD2 },
        { SDL_SCANCODE_DELETE, 0xD3 }, { SDL_SCANCODE_LGUI, 0xDB }, { SDL_SCANCODE_RGUI, 0xDC },
        { SDL_SCANCODE_APPLICATION, 0xDD }, { SDL_SCANCODE_POWER, 0xDE }, { SDL_SCANCODE_SLEEP, 0xDF },
    };
    static UInt8 s_aucDik[SDL_NUM_SCANCODES];

    struct KeyEvent { UInt8 ucKey; bool bDown; };
    static KeyEvent s_akKeys[32];
    static UInt32 s_uiKeyHead, s_uiKeyCount;
    static UInt8 s_aucKeyLatch[256];   // pressed since the last poll, so a tap between two frames still counts
    static UInt32 s_uiButtonLatch;
    static SInt32 s_iWheel;

    struct Pad { SDL_GameController* pController; SDL_Joystick* pJoystick; float fDeadzone; };
    static Pad s_akPads[8];
    static UInt32 s_uiPadCount;
    static bool s_bPadsChanged;
    static bool s_bPadsInBackground;   // harness test only
    static SDL_GameController* s_apXPad[4];   // InputPollXPad slots
    static bool s_bXPadsChanged = true;
    static SDL_Joystick* s_pVirtualPad;       // harness

    // DIK code -> SDL key name, for GetKeyNameTextA.
    static const char* DikName(UInt8 ucDik)
    {
        for (UInt32 i = 0; i < sizeof(s_akKeyMap) / sizeof(s_akKeyMap[0]); ++i)
            if (s_akKeyMap[i].ucDik == ucDik)
                return SDL_GetScancodeName((SDL_Scancode)s_akKeyMap[i].usScancode);
        return "";
    }

    void InputInit(bool abExclusiveMouse)
    {
        for (UInt32 i = 0; i < sizeof(s_akKeyMap) / sizeof(s_akKeyMap[0]); ++i)
            s_aucDik[s_akKeyMap[i].usScancode] = s_akKeyMap[i].ucDik;
        if (SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER) < 0)
            SDL_Log("SDL game controllers: %s", SDL_GetError());
#ifdef __SWITCH__
        // No mouse; touches arrive as SDL's synthesised mouse, whose deltas move the menu cursor.
        (void)abExclusiveMouse;
#else
        if (abExclusiveMouse)
            SDL_SetRelativeMouseMode(SDL_TRUE);
#endif
    }

    void InputEvent(const SDL_Event& e)
    {
        switch (e.type)
        {
        case SDL_KEYDOWN:
        case SDL_KEYUP:
        {
            if (e.key.repeat || (UInt32)e.key.keysym.scancode >= SDL_NUM_SCANCODES)
                break;
            UInt8 ucKey = s_aucDik[e.key.keysym.scancode];
            if (!ucKey)
                break;
            bool bDown = e.type == SDL_KEYDOWN;
            if (bDown)
                s_aucKeyLatch[ucKey] = 1;
            if (s_uiKeyCount < 32)   // a full DirectInput buffer drops new data too
            {
                KeyEvent& k = s_akKeys[(s_uiKeyHead + s_uiKeyCount++) & 31];
                k.ucKey = ucKey;
                k.bDown = bDown;
            }
            break;
        }
        case SDL_MOUSEWHEEL:
            s_iWheel += (e.wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -e.wheel.y : e.wheel.y) * 120;   // WHEEL_DELTA
            break;
        case SDL_MOUSEBUTTONDOWN:
            s_uiButtonLatch |= SDL_BUTTON(e.button.button);
            break;
        case SDL_JOYDEVICEADDED:
        case SDL_JOYDEVICEREMOVED:
            s_bPadsChanged = true;
            s_bXPadsChanged = true;
            break;
        }
    }

    static UInt8 s_aucHarnessKey[256];   // InputVirtualKey: pressed for one poll, focus or not

    void InputVirtualKey(UInt8 aucDik, bool abBuffered)
    {
        s_aucHarnessKey[aucDik] = 1;
        if (!abBuffered)
            return;
        for (int i = 0; i < 2 && s_uiKeyCount < 32; ++i)
        {
            KeyEvent& k = s_akKeys[(s_uiKeyHead + s_uiKeyCount++) & 31];
            k.ucKey = aucDik;
            k.bDown = i == 0;
        }
    }

    void InputVirtualKeyEvent(UInt8 aucDik, bool abDown)
    {
        if (s_uiKeyCount < 32)
        {
            KeyEvent& k = s_akKeys[(s_uiKeyHead + s_uiKeyCount++) & 31];
            k.ucKey = aucDik;
            k.bDown = abDown;
        }
    }

    static UInt8 s_aucHarnessHeld[256];

    void InputVirtualKeyHold(UInt8 aucDik, bool abHeld) { s_aucHarnessHeld[aucDik] = abHeld; }

    void InputPollKeyboard(UInt8 aucKeys[256])
    {
        memset(aucKeys, 0, 256);
        for (int i = 0; i < 256; ++i)
        {
            if (s_aucHarnessKey[i] || s_aucHarnessHeld[i])
                aucKeys[i] = 0x80;
        }
        memset(s_aucHarnessKey, 0, sizeof(s_aucHarnessKey));
        if (IsWindowActive())
        {
            int iCount = 0;
            const Uint8* pState = SDL_GetKeyboardState(&iCount);
            for (int i = 0; i < iCount; ++i)
            {
                if (pState[i] && s_aucDik[i])
                    aucKeys[s_aucDik[i]] = 0x80;
            }
            for (int i = 0; i < 256; ++i)
            {
                if (s_aucKeyLatch[i])
                    aucKeys[i] = 0x80;
            }
        }
        memset(s_aucKeyLatch, 0, sizeof(s_aucKeyLatch));
    }

    static bool s_bHarnessLeft;

    void InputVirtualMouseLeft(bool abDown) { s_bHarnessLeft = abDown; }

    void InputPollMouse(MouseState& akState)
    {
        memset(&akState, 0, sizeof(akState));
        int iX = 0, iY = 0;
        UInt32 uiButtons = SDL_GetRelativeMouseState(&iX, &iY) | s_uiButtonLatch;
        SInt32 iWheel = s_iWheel;
        s_uiButtonLatch = 0;
        s_iWheel = 0;
        if (s_bHarnessLeft)
            akState.aucButtons[0] = 0x80;
        if (!IsWindowActive())
            return;
        akState.lX = iX;
        akState.lY = iY;
        akState.lZ = iWheel;
        static const int aiButton[5] = { SDL_BUTTON_LEFT, SDL_BUTTON_RIGHT, SDL_BUTTON_MIDDLE, SDL_BUTTON_X1, SDL_BUTTON_X2 };
        for (int i = 0; i < 5; ++i)
        {
            if (uiButtons & SDL_BUTTON(aiButton[i]))
                akState.aucButtons[i] = 0x80;
        }
    }

    bool InputNextKey(UInt32& auiKey, bool& abDown)
    {
        if (!s_uiKeyCount)
            return false;
        const KeyEvent& k = s_akKeys[s_uiKeyHead];
        auiKey = k.ucKey;
        abDown = k.bDown;
        s_uiKeyHead = (s_uiKeyHead + 1) & 31;
        --s_uiKeyCount;
        return true;
    }

    void InputClearKeys()
    {
        s_uiKeyHead = s_uiKeyCount = 0;
    }

    UInt32 InputDoubleClickMs()
    {
#ifdef _WIN32
        return GetDoubleClickTime();
#else
        return 500;
#endif
    }

    UInt32 InputOpenPads(PadCaps* apCaps, UInt32 auiMax)
    {
        InputClosePads();
        if (auiMax > 8)
            auiMax = 8;
        int iCount = SDL_NumJoysticks();
        for (int i = 0; i < iCount && s_uiPadCount < auiMax; ++i)
        {
            Pad& kPad = s_akPads[s_uiPadCount];
            PadCaps& kCaps = apCaps[s_uiPadCount];
            memset(&kCaps, 0, sizeof(kCaps));
            if (SDL_IsGameController(i))
            {
                if (!(kPad.pController = SDL_GameControllerOpen(i)))
                    continue;
                // An Xbox pad laid out for the game's joystick defaults: left stick X, Y; right stick Z, Rz (the
                // default look axes) and again Rx, Ry; buttons A B X Y LB RB Back Start LS RS, then LT and RT as
                // buttons 10 and 11 so attack and block can be bound; the d-pad hat.
                kCaps.uiAxes = 6;
                kCaps.uiButtons = 12;
                kCaps.uiPOVs = 1;
                kCaps.uiAxisFlags = 0x3F;
                kCaps.uiButtonFlags = 0xFFF;
            }
            else
            {
                if (!(kPad.pJoystick = SDL_JoystickOpen(i)))
                    continue;
                int iAxes = SDL_JoystickNumAxes(kPad.pJoystick), iButtons = SDL_JoystickNumButtons(kPad.pJoystick);
                int iHats = SDL_JoystickNumHats(kPad.pJoystick);
                kCaps.uiAxes = iAxes < 6 ? (iAxes > 0 ? iAxes : 0) : 6;
                kCaps.uiButtons = iButtons < 32 ? (iButtons > 0 ? iButtons : 0) : 32;
                kCaps.uiPOVs = iHats < 4 ? (iHats > 0 ? iHats : 0) : 4;
                kCaps.uiAxisFlags = (1u << kCaps.uiAxes) - 1;
                kCaps.uiButtonFlags = kCaps.uiButtons == 32 ? 0xFFFFFFFFu : (1u << kCaps.uiButtons) - 1;
            }
            kPad.fDeadzone = 0.0f;
            ++s_uiPadCount;
        }
        return s_uiPadCount;
    }

    void InputClosePads()
    {
        for (UInt32 i = 0; i < s_uiPadCount; ++i)
        {
            if (s_akPads[i].pController)
                SDL_GameControllerClose(s_akPads[i].pController);
            if (s_akPads[i].pJoystick)
                SDL_JoystickClose(s_akPads[i].pJoystick);
        }
        memset(s_akPads, 0, sizeof(s_akPads));
        s_uiPadCount = 0;
    }

    UInt32 InputXPadJoystick(UInt32 auiPad)
    {
        if (auiPad < 4 && s_apXPad[auiPad])
        {
            for (UInt32 i = 0; i < s_uiPadCount; ++i)
            {
                if (s_akPads[i].pController == s_apXPad[auiPad])
                    return i;
            }
        }
        return s_uiPadCount;
    }

    bool InputPadIsController(UInt32 auiPad)
    {
        return auiPad < s_uiPadCount && s_akPads[auiPad].pController;
    }

    bool InputPadsChanged()
    {
        bool bChanged = s_bPadsChanged;
        s_bPadsChanged = false;
        return bChanged;
    }

    bool InputTestVirtualPad()
    {
        SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
        s_bPadsInBackground = true;
        SDL_VirtualJoystickDesc kDesc;
        SDL_zero(kDesc);
        kDesc.version = SDL_VIRTUAL_JOYSTICK_DESC_VERSION;
        kDesc.type = SDL_JOYSTICK_TYPE_GAMECONTROLLER;
        kDesc.naxes = SDL_CONTROLLER_AXIS_MAX;
        kDesc.nbuttons = SDL_CONTROLLER_BUTTON_MAX;
        kDesc.name = "Harness virtual pad";
        int iIndex = SDL_JoystickAttachVirtualEx(&kDesc);
        SDL_Joystick* pStick = iIndex >= 0 ? SDL_JoystickOpen(iIndex) : 0;   // kept open to hold the state
        if (!pStick)
            return false;
        SDL_JoystickSetVirtualButton(pStick, SDL_CONTROLLER_BUTTON_A, 1);
        SDL_JoystickSetVirtualButton(pStick, SDL_CONTROLLER_BUTTON_LEFTSHOULDER, 1);
        SDL_JoystickSetVirtualButton(pStick, SDL_CONTROLLER_BUTTON_DPAD_UP, 1);
        SDL_JoystickSetVirtualAxis(pStick, SDL_CONTROLLER_AXIS_LEFTX, 32767);
        SDL_JoystickSetVirtualAxis(pStick, SDL_CONTROLLER_AXIS_TRIGGERLEFT, 32767);
        SDL_JoystickSetVirtualAxis(pStick, SDL_CONTROLLER_AXIS_TRIGGERRIGHT, -32768);   // raw axes span both signs
        return true;
    }

    // Reopens the XInput slots: the first four game controllers by device index.
    static void RefreshXPads()
    {
        for (int i = 0; i < 4; ++i)
        {
            if (s_apXPad[i])
                SDL_GameControllerClose(s_apXPad[i]);
            s_apXPad[i] = 0;
        }
        if (!SDL_WasInit(SDL_INIT_GAMECONTROLLER))
            return;   // before InputInit: retried on the next poll
        s_bXPadsChanged = false;
        int iSlot = 0;
        for (int i = 0, n = SDL_NumJoysticks(); i < n && iSlot < 4; ++i)
        {
            if (SDL_IsGameController(i) && (s_apXPad[iSlot] = SDL_GameControllerOpen(i)) != 0)
                ++iSlot;
        }
    }

    static SInt16 ThumbY(Sint16 asValue)
    {
        return asValue <= -32767 ? 32767 : (SInt16)-asValue;   // SDL's Y grows down, XInput's up
    }

    // Switch face buttons by label, as in Bethesda's Switch ports: A activates, B backs out.
    static SDL_GameControllerButton Face(SDL_GameControllerButton aeButton)
    {
#ifdef __SWITCH__
        switch (aeButton)
        {
        case SDL_CONTROLLER_BUTTON_A: return SDL_CONTROLLER_BUTTON_B;
        case SDL_CONTROLLER_BUTTON_B: return SDL_CONTROLLER_BUTTON_A;
        case SDL_CONTROLLER_BUTTON_X: return SDL_CONTROLLER_BUTTON_Y;
        case SDL_CONTROLLER_BUTTON_Y: return SDL_CONTROLLER_BUTTON_X;
        default: break;
        }
#endif
        return aeButton;
    }

    bool InputPollXPad(UInt32 auiPad, XPadState& akState)
    {
        memset(&akState, 0, sizeof(akState));
        if (s_bXPadsChanged)
            RefreshXPads();
        SDL_GameController* pPad = auiPad < 4 ? s_apXPad[auiPad] : 0;
        if (!pPad || !SDL_GameControllerGetAttached(pPad))
            return false;
        if (!IsWindowActive() && !s_bPadsInBackground)
            return true;   // connected, reads idle
        static const struct { SDL_GameControllerButton eButton; UInt16 usBit; } akMap[] = {
            { SDL_CONTROLLER_BUTTON_DPAD_UP, 0x0001 }, { SDL_CONTROLLER_BUTTON_DPAD_DOWN, 0x0002 },
            { SDL_CONTROLLER_BUTTON_DPAD_LEFT, 0x0004 }, { SDL_CONTROLLER_BUTTON_DPAD_RIGHT, 0x0008 },
            { SDL_CONTROLLER_BUTTON_START, 0x0010 }, { SDL_CONTROLLER_BUTTON_BACK, 0x0020 },
            { SDL_CONTROLLER_BUTTON_LEFTSTICK, 0x0040 }, { SDL_CONTROLLER_BUTTON_RIGHTSTICK, 0x0080 },
            { SDL_CONTROLLER_BUTTON_LEFTSHOULDER, 0x0100 }, { SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, 0x0200 },
            { SDL_CONTROLLER_BUTTON_A, 0x1000 }, { SDL_CONTROLLER_BUTTON_B, 0x2000 },
            { SDL_CONTROLLER_BUTTON_X, 0x4000 }, { SDL_CONTROLLER_BUTTON_Y, 0x8000 } };
        for (UInt32 i = 0; i < sizeof(akMap) / sizeof(akMap[0]); ++i)
        {
            if (SDL_GameControllerGetButton(pPad, Face(akMap[i].eButton)))
                akState.usButtons |= akMap[i].usBit;
        }
        Sint16 sLT = SDL_GameControllerGetAxis(pPad, SDL_CONTROLLER_AXIS_TRIGGERLEFT);
        Sint16 sRT = SDL_GameControllerGetAxis(pPad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT);
        akState.ucLeftTrigger = sLT > 0 ? (UInt8)(sLT >> 7) : 0;
        akState.ucRightTrigger = sRT > 0 ? (UInt8)(sRT >> 7) : 0;
        akState.sThumbLX = SDL_GameControllerGetAxis(pPad, SDL_CONTROLLER_AXIS_LEFTX);
        akState.sThumbLY = ThumbY(SDL_GameControllerGetAxis(pPad, SDL_CONTROLLER_AXIS_LEFTY));
        akState.sThumbRX = SDL_GameControllerGetAxis(pPad, SDL_CONTROLLER_AXIS_RIGHTX);
        akState.sThumbRY = ThumbY(SDL_GameControllerGetAxis(pPad, SDL_CONTROLLER_AXIS_RIGHTY));
        return true;
    }

    void InputRumbleXPad(UInt32 auiPad, UInt16 ausLow, UInt16 ausHigh)
    {
        if (auiPad < 4 && s_apXPad[auiPad])
            SDL_GameControllerRumble(s_apXPad[auiPad], ausLow, ausHigh, (ausLow || ausHigh) ? 5000 : 0);   // XInputManager stops it
    }

    // Raw legacy joysticks: swap right-stick look axes for the 4-axis layout variant.
    static bool s_bSwapJoystickLookAxes = false;

    void InputSetSwapJoystickLookAxes(bool abSwap) { s_bSwapJoystickLookAxes = abSwap; }

#ifdef __linux__
    static SInt32 s_iSteamDeck = -1;

    static bool ReadDmi(const char* apName, char* apOut, size_t auiSize)
    {
        char acPath[64];
        snprintf(acPath, sizeof(acPath), "/sys/devices/virtual/dmi/id/%s", apName);
        FILE* pFile = fopen(acPath, "r");
        if (!pFile)
            return false;
        size_t n = fread(apOut, 1, auiSize - 1, pFile);
        fclose(pFile);
        while (n && (apOut[n - 1] == '\n' || apOut[n - 1] == ' '))
            n--;
        apOut[n] = 0;
        return true;
    }
#endif

#ifndef __SWITCH__
    // Steam Input hides a Deck's own controls behind its virtual pad: only the machine (Jupiter, Galileo) tells.
    static bool IsSteamDeck()
    {
#ifdef __linux__
        if (s_iSteamDeck < 0)
        {
            char acVendor[64], acProduct[64];
            s_iSteamDeck = ReadDmi("sys_vendor", acVendor, sizeof(acVendor)) && ReadDmi("product_name", acProduct, sizeof(acProduct))
                && !strcmp(acVendor, "Valve") && (!strcmp(acProduct, "Jupiter") || !strcmp(acProduct, "Galileo"));
        }
        return s_iSteamDeck == 1;
#else
        return false;
#endif
    }
#endif

    PadFamily InputPadFamily(UInt32 auiPad)
    {
#ifdef __SWITCH__
        return PAD_FAMILY_NINTENDO;   // Face() gives the game's A the A label
#else
        SDL_GameController* pPad = auiPad < 4 ? s_apXPad[auiPad] : 0;
        if (!pPad)
            return PAD_FAMILY_XBOX;
        Uint16 usProduct = SDL_GameControllerGetProduct(pPad);
        if (SDL_GameControllerGetVendor(pPad) == 0x28DE && (usProduct == 0x1205 || (usProduct == 0x11FF && IsSteamDeck())))
            return PAD_FAMILY_STEAMDECK;
        switch (SDL_GameControllerGetType(pPad))
        {
        case SDL_CONTROLLER_TYPE_XBOX360:
        case SDL_CONTROLLER_TYPE_XBOXONE:
            return PAD_FAMILY_XBOX;
        case SDL_CONTROLLER_TYPE_PS3:
        case SDL_CONTROLLER_TYPE_PS4:
        case SDL_CONTROLLER_TYPE_PS5:
            return PAD_FAMILY_PLAYSTATION;
        case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_PRO:
#if SDL_VERSION_ATLEAST(2, 24, 0)
        case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
        case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
        case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_PAIR:
#endif
            return PAD_FAMILY_NINTENDO;
        default:
            return PAD_FAMILY_GENERIC;
        }
#endif
    }

    static bool VirtualPad()
    {
        if (s_pVirtualPad)
            return true;
        SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
        s_bPadsInBackground = true;
        SDL_VirtualJoystickDesc kDesc;
        SDL_zero(kDesc);
        kDesc.version = SDL_VIRTUAL_JOYSTICK_DESC_VERSION;
        kDesc.type = SDL_JOYSTICK_TYPE_GAMECONTROLLER;
        kDesc.naxes = SDL_CONTROLLER_AXIS_MAX;
        kDesc.nbuttons = SDL_CONTROLLER_BUTTON_MAX;
        kDesc.name = "Harness virtual pad";
        int iIndex = SDL_JoystickAttachVirtualEx(&kDesc);
        s_pVirtualPad = iIndex >= 0 ? SDL_JoystickOpen(iIndex) : 0;
        s_bXPadsChanged = s_bPadsChanged = true;
        if (s_pVirtualPad)   // raw trigger axes rest at the bottom
        {
            SDL_JoystickSetVirtualAxis(s_pVirtualPad, SDL_CONTROLLER_AXIS_TRIGGERLEFT, -32768);
            SDL_JoystickSetVirtualAxis(s_pVirtualPad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT, -32768);
        }
        return s_pVirtualPad != 0;
    }

    bool InputVirtualPadButton(int aiButton, bool abDown)
    {
        return VirtualPad() && SDL_JoystickSetVirtualButton(s_pVirtualPad, aiButton, abDown ? 1 : 0) == 0;
    }

    bool InputVirtualPadAxis(int aiAxis, SInt16 asValue)
    {
        return VirtualPad() && SDL_JoystickSetVirtualAxis(s_pVirtualPad, aiAxis, asValue) == 0;
    }

    void InputSetPadDeadzone(UInt32 auiPad, float afFraction)
    {
        if (auiPad < s_uiPadCount)
            s_akPads[auiPad].fDeadzone = afFraction;
    }

    // -1..1 to DIPROP_RANGE -100..100 with DIPROP_DEADZONE: zero inside, the rest rescaled to the full range.
    static SInt32 Axis(float afValue, float afDeadzone)
    {
        float fAbs = fabsf(afValue);
        if (fAbs <= afDeadzone)
            return 0;
        fAbs = (fAbs - afDeadzone) / (1.0f - afDeadzone);
        if (fAbs > 1.0f)
            fAbs = 1.0f;
        SInt32 iValue = (SInt32)(fAbs * 100.0f + 0.5f);
        return afValue < 0.0f ? -iValue : iValue;
    }

    static float Unit(Sint16 asValue)
    {
        return asValue < -32767 ? -1.0f : asValue / 32767.0f;
    }

    // DirectInput POV: hundredths of a degree clockwise from up, 0xFFFFFFFF centred.
    static UInt32 Hat(bool abUp, bool abRight, bool abDown, bool abLeft)
    {
        static const UInt32 auiPOV[16] = { 0xFFFFFFFF, 0, 9000, 4500, 18000, 0xFFFFFFFF, 13500, 9000,
                                           27000, 31500, 0xFFFFFFFF, 0, 22500, 27000, 18000, 0xFFFFFFFF };
        return auiPOV[(abUp ? 1 : 0) | (abRight ? 2 : 0) | (abDown ? 4 : 0) | (abLeft ? 8 : 0)];
    }

    bool InputPollPad(UInt32 auiPad, PadState& akState)
    {
        memset(&akState, 0, sizeof(akState));
        for (int i = 0; i < 4; ++i)
            akState.auiPOV[i] = 0xFFFFFFFF;
        if (auiPad >= s_uiPadCount || (!IsWindowActive() && !s_bPadsInBackground))
            return false;
        const Pad& kPad = s_akPads[auiPad];
        const float fDz = kPad.fDeadzone;
        if (SDL_GameController* pPad = kPad.pController)
        {
            if (!SDL_GameControllerGetAttached(pPad))
                return false;
            akState.lX = Axis(Unit(SDL_GameControllerGetAxis(pPad, SDL_CONTROLLER_AXIS_LEFTX)), fDz);
            akState.lY = Axis(Unit(SDL_GameControllerGetAxis(pPad, SDL_CONTROLLER_AXIS_LEFTY)), fDz);
            akState.lRx = Axis(Unit(SDL_GameControllerGetAxis(pPad, SDL_CONTROLLER_AXIS_RIGHTX)), fDz);
            akState.lRy = Axis(Unit(SDL_GameControllerGetAxis(pPad, SDL_CONTROLLER_AXIS_RIGHTY)), fDz);
            akState.lZ = akState.lRx;
            akState.lRz = akState.lRy;
            // triggers past XInput's threshold (30 of 255)
            if (SDL_GameControllerGetAxis(pPad, SDL_CONTROLLER_AXIS_TRIGGERLEFT) > 3855)
                akState.aucButtons[10] = 0x80;
            if (SDL_GameControllerGetAxis(pPad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) > 3855)
                akState.aucButtons[11] = 0x80;
            static const SDL_GameControllerButton aeButton[10] = {
                SDL_CONTROLLER_BUTTON_A, SDL_CONTROLLER_BUTTON_B, SDL_CONTROLLER_BUTTON_X, SDL_CONTROLLER_BUTTON_Y,
                SDL_CONTROLLER_BUTTON_LEFTSHOULDER, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, SDL_CONTROLLER_BUTTON_BACK,
                SDL_CONTROLLER_BUTTON_START, SDL_CONTROLLER_BUTTON_LEFTSTICK, SDL_CONTROLLER_BUTTON_RIGHTSTICK };
            for (int i = 0; i < 10; ++i)
            {
                if (SDL_GameControllerGetButton(pPad, Face(aeButton[i])))
                    akState.aucButtons[i] = 0x80;
            }
            akState.auiPOV[0] = Hat(SDL_GameControllerGetButton(pPad, SDL_CONTROLLER_BUTTON_DPAD_UP) != 0,
                SDL_GameControllerGetButton(pPad, SDL_CONTROLLER_BUTTON_DPAD_RIGHT) != 0,
                SDL_GameControllerGetButton(pPad, SDL_CONTROLLER_BUTTON_DPAD_DOWN) != 0,
                SDL_GameControllerGetButton(pPad, SDL_CONTROLLER_BUTTON_DPAD_LEFT) != 0);
            return true;
        }
        SDL_Joystick* pStick = kPad.pJoystick;
        if (!pStick || !SDL_JoystickGetAttached(pStick))
            return false;
        int iAxes = SDL_JoystickNumAxes(pStick), iButtons = SDL_JoystickNumButtons(pStick);
        int iHats = SDL_JoystickNumHats(pStick);
        auto ReadAxis = [&](int iAxis) -> SInt32 { return Axis(Unit(SDL_JoystickGetAxis(pStick, iAxis)), fDz); };
        if (iAxes == 4)
        {
            // A 4-axis legacy pad is one stick pair: axes 0 and 1 the left stick, axes 2 and 3 the
            // right stick. Engine look reads lZ for left/right and lRz for up/down; a linear copy
            // stops at lRx and leaves the vertical half dead, so fill lRz from the right stick and
            // retarget lZ with the toggle, keeping main's slots (lZ = axis 2, lRx = axis 3) intact
            // so an iJoystickLook* axis setting behaves as on main. The usual order reports X
            // before Y; pads that report it reversed (e.g. MegaWorld 07b5:0312) turn "swap look
            // axes" on. Devices with more axes stay on the linear copy, where every axis the user
            // named in iJoystickLook* still reaches the engine.
            akState.lX = ReadAxis(0);
            akState.lY = ReadAxis(1);
            akState.lZ = ReadAxis(s_bSwapJoystickLookAxes ? 3 : 2);
            akState.lRx = ReadAxis(3);
            akState.lRz = ReadAxis(s_bSwapJoystickLookAxes ? 2 : 3);
        }
        else
        {
            SInt32* apiAxes[6] = {&akState.lX, &akState.lY, &akState.lZ, &akState.lRx, &akState.lRy, &akState.lRz};
            for (int i = 0; i < iAxes && i < 6; ++i)
                *apiAxes[i] = ReadAxis(i);
        }
        for (int i = 0; i < iButtons && i < 32; ++i)
        {
            if (SDL_JoystickGetButton(pStick, i))
                akState.aucButtons[i] = 0x80;
        }
        for (int i = 0; i < iHats && i < 4; ++i)
        {
            Uint8 ucHat = SDL_JoystickGetHat(pStick, i);
            akState.auiPOV[i] = Hat((ucHat & SDL_HAT_UP) != 0, (ucHat & SDL_HAT_RIGHT) != 0, (ucHat & SDL_HAT_DOWN) != 0,
                (ucHat & SDL_HAT_LEFT) != 0);
        }
        return true;
    }
}

#ifndef _WIN32
// Win32's key name from a scan code in lParam bits 16-23 (bit 24: extended), as DIK codes are.
int GetKeyNameTextA(LONG lParam, LPSTR lpString, int cchSize)
{
    const UInt8 ucDik = (UInt8)(((lParam >> 16) & 0x7F) | ((lParam & (1 << 24)) ? 0x80 : 0));
    const char* pName = port::DikName(ucDik);
    if (!pName[0] || cchSize <= 0)
        return 0;
    snprintf(lpString, cchSize, "%s", pName);
    return (int)strlen(lpString);
}
#endif

#endif
