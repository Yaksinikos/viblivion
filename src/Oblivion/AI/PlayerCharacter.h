// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/PlayerCharacter.h).
#ifndef TESSHARED_PLAYERCHARACTER_H
#define TESSHARED_PLAYERCHARACTER_H

#ifndef VIBLIVION
#define DIRECTINPUT_VERSION 0x0800
#include <control.h>
#include <dinput.h>
#include <dsound.h>
#else
#include "Port/InputTypes.h"   // DirectInput, DirectSound and DirectShow stay out of shared headers
struct DIDEVICEINSTANCEA;
struct IDirectInput8A;
struct IDirectInputDevice8A;
#endif
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include <intrin.h>
#include "BSShared/XInputManager.h"
#if defined(XENON) || defined(VIBLIVION_SDL)
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#endif
#include "Oblivion/AI/Character.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Misc/controls.h"
#ifndef VIBLIVION
#include <strmif.h>
#endif
#include "TESShared/ActorValue.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Package.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESQuest.h"

// Enum src: OR PDB
// Type location src: inferred.
enum USERACTIONS
{
    UACTN_FORWARD = 0,
    UACTN_BACK = 1,
    UACTN_SLDLEFT = 2,
    UACTN_SLDRIGHT = 3,
    UACTN_USE = 4,
    UACTN_ACTIVATE = 5,
    UACTN_BLOCK = 6,
    UACTN_CAST = 7,
    UACTN_RDYITEM = 8,
    UACTN_CROUCH = 9,
    UACTN_RUN = 10,
    UACTN_TOGGLERUN = 11,
    UACTN_AUTOMOVE = 12,
    UACTN_JUMP = 13,
    UACTN_TOGGLEPOV = 14,
    UACTN_MENUMODE = 15,
    UACTN_RESTMENU = 16,
    UACTN_QUICKMENU = 17,
    UACTN_QUICK1 = 18,
    UACTN_QUICK2 = 19,
    UACTN_QUICK3 = 20,
    UACTN_QUICK4 = 21,
    UACTN_QUICK5 = 22,
    UACTN_QUICK6 = 23,
    UACTN_QUICK7 = 24,
    UACTN_QUICK8 = 25,
    UACTN_QUICKSAVE = 26,
    UACTN_QUICKLOAD = 27,
    UACTN_GRAB = 28,
    USERACTIONS_TOTAL_CONTROLS = 29,
    UACTN_OPTIONSMENU = 29,
    UACTN_SYSTEMWINDOW = 30,
    UACTN_SCREENSHOT = 31,
    USERACTIONS_TOTAL = 32,
};

// Enum src: OR PDB
// Type location src: inferred.
enum TOGGLE_FLAGS
{
    TF_NORMAL = 0,
    TF_PRESSED = 1,
    TF_RELEASED = 2,
    TF_CHANGED = 3,
    TF_DOUBLE_CLICKED = 4,
};

// Enum src: OR PDB
// Type location src: inferred.
enum HAT_POSITION
{
    HAT_NONE = -1,
    HAT_UP = 32,
    HAT_UP_RIGHT = 33,
    HAT_RIGHT = 34,
    HAT_DOWN_RIGHT = 35,
    HAT_DOWN = 36,
    HAT_DOWN_LEFT = 37,
    HAT_LEFT = 38,
    HAT_UP_LEFT = 39,
    HAT_POSITION_COUNT = 40,
};

class TESQuestStageItem;
class TESRegionSound;
class AlchemyItem;
#ifdef __clang__
struct AttributeSkillCounts;   // the definition's tag: clang-cl mangles with the first declaration
#else
class AttributeSkillCounts;
#endif
class BirthSign;
class Creature;
class HINSTANCE__;
class HWND__;
class MagicShaderHitEffect;
class TESBoundObject;
class TESClass;
class TESObjectREFR;
class TESSound;
class TESSkill;
class Tile;
class TESTopic;
class TESRegion;
class TESQuestTarget;
template <class T> class NiTArray;
template <class T> class NiPointer;
class NiNode;
// A map marker of the current worldspace.
// Type location src: inferred.
// CLASS MAP_MARKER_STRUCT. Name src: OR PDB
struct MAP_MARKER_STRUCT
{
    MapMarkerData* pData;                     // 00 from TESObjectREFR::GetMapMarkerData. Name src: OR PDB
    TESObjectREFR* pRef;             // 04. Name src: OR PDB
};

class MagicItem;
class DialoguePackage;

class bhkSimpleShapePhantom;

class bhkWorld;

#include "TESShared/Havok/CameraCaster.h"

typedef BSSimpleList<Actor*> ActorList;

class PathLow;
class HitCaster;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00481410 XB1.2.1 0x821ACA40 PC1.2 0x00481230 PC1.1 0x0047A010 PC1.0 0x0047A160 XB1.0 ?.
void SetReferenceIDOnScenegraph(NiNode* node, UInt32 refID);

// GLOBAL PC1.2.1 0x00B33D80 XB1.2.1 0x82AF1247 PC1.2 0x00B33D80 PC1.1 0x00AEE780 PC1.0 0x00AD7D80 XB1.0 ?. Name src: OR PDB
extern bool bBipedAnimUpdateSkins;

// GLOBAL PC1.2.1 0x00B36A68 XB1.2.1 ? PC1.2 0x00B36A68 PC1.1 0x00AF5ED4 PC1.0 0x00ADCFB8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fInfamyBountyMod;

// GLOBAL PC1.2.1 0x00B3BB7C XB1.2.1 0x82AF3A08 PC1.2 0x00B3BB7C PC1.1 0x00AFE060 PC1.0 0x00AE4908 XB1.0 ?. Name src: inferred
extern float g_fSavedSitHeadingDelta;

extern NiPoint3 vanityModePos;

// GLOBAL PC1.2.1 0x00B36B78 XB1.2.1 ? PC1.2 0x00B36B78 PC1.1 0x00AF5E30 PC1.0 0x00ADCD90 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeForceDefault;
// GLOBAL PC1.2.1 0x00B36B80 XB1.2.1 ? PC1.2 0x00B36B80 PC1.1 0x00AF5C10 PC1.0 0x00ADCE08 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeWheelDeadMin;
// GLOBAL PC1.2.1 0x00B14E4D XB1.2.1 ? PC1.2 0x00B14E4D PC1.1 0x00AD5668 PC1.0 0x00AC0078 XB1.0 ?. Name src: OR PDB
extern bool bSnapChaseCamera;

// Message shown when the player is over-encumbered.
// GLOBAL PC1.2.1 0x00B38A48 XB1.2.1 0x82A73A14 PC1.2 0x00B38A48 PC1.1 0x00AF7928 PC1.0 0x00ADE968 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOverEncumbered;

// GLOBAL PC1.2.1 0x00B389D8 XB1.2.1 0x82A739A4 PC1.2 0x00B389D8 PC1.1 0x00AF7708 PC1.0 0x00ADE7A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoCharge;

// GLOBAL PC1.2.1 0x00B3BB06 XB1.2.1 0x82AF1640 PC1.2 0x00B3BB06 PC1.1 0x00AFDEB7 PC1.0 0x00AE475F XB1.0 ?. Name src: OR PDB
extern bool bGodMode;

#if defined(XENON) || defined(VIBLIVION_SDL)
// Vibration option of the controls menu. Name src: inferred
extern bool g_bXenonVibration;
#endif

// The player. Field names follow xOBSE (obse/GameObjects.h).
// Members of the main loop object.
// CLASS Controls. Name src: OR PDB
class Controls
#if defined(XENON) || defined(VIBLIVION_SDL)  // the Xbox reads the pads through XInput; the PC menus too
    : public XInputManager
#endif
{
#ifdef VIBLIVION
    // Member functions keep the DirectInput names; the layouts are the same.
    typedef port::DIJoyState DIJOYSTATE;
    typedef port::DIMouseState2 DIMOUSESTATE2;
    typedef port::DIDevCaps DIDEVCAPS;
    typedef port::DIDeviceInstanceA DIDEVICEINSTANCEA;
#endif
    friend class InterfaceManager;
#ifndef XENON // DirectInput joystick setup is PC only
#ifdef VIBLIVION
    friend BOOL __stdcall InitializeJoystickProperties(const ::DIDEVICEINSTANCEA* apInstance, void* apControls);
#else
    friend BOOL __stdcall InitializeJoystickProperties(LPCDIDEVICEINSTANCEA apInstance, LPVOID apControls);
#endif
#endif
    friend class ContainerMenu;
    friend class ControlsMenu;
    // GLOBAL PC1.2.1 0x00B02C4C XB1.2.1 ? PC1.2 0x00B02C4C PC1.1 0x00AEA998 PC1.0 0x00AD5088 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fControlVersion;
    // GLOBAL PC1.2.1 0x00B02C3C XB1.2.1 ? PC1.2 0x00B02C3C PC1.1 0x00AEA9D0 PC1.0 0x00AD50C0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bBackgroundMouse;
    // GLOBAL PC1.2.1 0x00B02C34 XB1.2.1 ? PC1.2 0x00B02C34 PC1.1 0x00AEA9D8 PC1.0 0x00AD50C8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bBackgroundKeyboard;
    // GLOBAL PC1.2.1 0x00B02C2C XB1.2.1 ? PC1.2 0x00B02C2C PC1.1 0x00AEA9F0 PC1.0 0x00AD50E0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseJoystick;
    // GLOBAL PC1.2.1 0x00B02C44 XB1.2.1 ? PC1.2 0x00B02C44 PC1.1 0x00AEA9C0 PC1.0 0x00AD50B0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iLanguage;
public:
    // Creates the DirectInput devices.
    Controls(struct HINSTANCE__* ahInstance);
    SInt32 GetUserAction(USERACTIONS eAction, TOGGLE_FLAGS toggleFlags);
    SInt32 TranslateKeystroke(SInt32 keystrokeValue, SInt32 shiftToggle);
    // Polls every input device, keeping the previous frame's state.
    void Poll();
    // Flags mouse buttons pressed again within the double-click time.
    void UpdateDoubleClicks();
    // Reads the control bindings from the INI file.
    void LoadControls();
    // Enumerates the joysticks, or releases them.
    void EnableJoysticks(bool abEnable);
    // Releases every input device.
    ~Controls();
    // Resets the input state.
    void ClearKeystrokes();
    // Applies the control settings.
    void SaveControls();
    // Mouse button state.
    SInt32 GetMouseButton(SInt32 buttonNumber, SInt32 toggleFlags);
private:
    SInt32 GetMappedActionPerformed(DEVICE aeDevice, UInt8 ucKey, TOGGLE_FLAGS aeToggleFlags);
public:
    // Folded with a function that returns 1.
    SInt32 CheckMenuButton(Interface::enumGamepadButtons aeButton);
    SInt32 GetButtonCount(SInt32 joystickNumber);
    SInt32 GetHatCount(SInt32 joystickNumber);
#ifdef VIBLIVION_SDL
    // The first pad SDL reports as a plain joystick (the raw column binds it); -1 when there is none.
    SInt32 GetRawPadIndex();
    // The first pad SDL reports as a recognized controller (the controller column binds it); -1 when none.
    SInt32 GetControllerPadIndex();
#endif
    // Joystick button state.
    SInt32 GetJoystickButton(SInt32 joystickNumber, SInt32 buttonNumber, SInt32 toggleFlags);
    // Joystick hat direction, or -1.
    HAT_POSITION GetJoystickHat(SInt32 joystickNumber, SInt32 hatNumber);
    // Joystick axis or slider position.
    SInt32 GetJoystickAxis(SInt32 joystickNumber, SInt32 axisFlag);
    // Sets the dead zone of a joystick, in percent.
    void SetJoystickDeadzone(UInt32 joystick, float afPercent);
    // Restores the default bindings of one scheme (0 keyboard, 1 mouse, 2 joystick, 3 all).
    void ResetControlMap(SInt32 scheme);
    // Unbinds an input from every control of a scheme.
    void ClearControlButton(UInt32 scheme, UInt32 button);
    SInt32 GetMouseAxis(SInt32 axisFlag);
    SInt32 GetBufferedKeyStateChange(UInt32* pKey);
    // Binds a control to an input.
    bool SetControl(USERACTIONS aeAction, DEVICE aeDevice, UInt8 ucControlValue);
    // Sets the binding of a control.
    void SetActionMapping(USERACTIONS aeAction, DEVICE aeDevice, UInt8 acKeyOrButton);
    // Mouse button count.
    SInt32 GetMouseButtonCount();
    // Keyboard key state.
    SInt32 GetKeyboardButton(SInt32 aiButton, SInt32 aiFlags);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool isShiftKeyDown() { return GetKeyboardButton(0x2A, 0) || GetKeyboardButton(0x36, 0); }
    // F1 hotkey.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsOpenStatsMenuKeyPressed() { return GetKeyboardButton(0x3B, 1) != 0; }
    // F2 hotkey.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsOpenInventoryMenuKeyPressed() { return GetKeyboardButton(0x3C, 1) != 0; }
    // F3 hotkey.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsOpenMagicMenuKeyPressed() { return GetKeyboardButton(0x3D, 1) != 0; }
    // F4 hotkey.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsOpenMapKeyPressed() { return GetKeyboardButton(0x3E, 1) != 0; }
    // Acknowledges a gamepad button; does nothing on the PC.
    void ClearMenuButton(Interface::enumGamepadButtons aeButton);
    // Presses a control for this frame.
    void ForceUserAction(USERACTIONS aeAction);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetControl(USERACTIONS aeAction, DEVICE aeDevice) { return cControlMap[aeDevice][aeAction]; }
    // Unpacks a value from GetControlValue into the keyboard, mouse and joystick bindings.
    // Name src: OR PDB
    void LoadControl(USERACTIONS action, UInt32 controlValue);
    // Keyboard, mouse and joystick bindings of a control packed into one value.
    // Name src: OR PDB
    SInt32 GetControlValue(USERACTIONS action);

#if defined(XENON) || defined(VIBLIVION_SDL)
    // Polls the pads, then applies the active pad's input. Name + args src: FNV PDB
    void Poll(float afTime, bool abDoSwapsOnDisconnect, bool abClearOnSwap);
    // Name src: FNV PDB
    void UpdateMouse(float afTime);
    // Dominant stick/d-pad deflection on each axis.
    void GetStickAxes(UInt32 auiSticks, SInt32* apiX, SInt32* apiY);
    // Menu-mode state of an action's pad buttons (GetUserAction's menu path).
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8211F840 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    SInt32 GetMenuControl(SInt32 aiToggle, SInt32 aiUnk, USERACTIONS aeAction);
    // State of an action's pad buttons through the control map (GetUserAction remaps the toggle first).
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8211FE50 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    SInt32 GetPadAction(USERACTIONS aeAction, TOGGLE_FLAGS aeToggleFlags);
    // Analog value of an action's pad buttons.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821200F8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    SInt32 GetUserActionValue(USERACTIONS aeAction);
    // Rumbles the active pad when vibration is enabled in the controls menu.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void RumbleIfEnabled(float afLeft, float afRight, UInt32 auiDuration)
    {
        if (bPadActive && g_bXenonVibration)
            Rumble(afLeft, afRight, auiDuration);
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void StopRumbleIfEnabled()
    {
        if (bPadActive && g_bXenonVibration)
            StopAllRumble();
    }
    // Two pad buttons per action.
    // GLOBAL PC1.2.1 ? XB1.2.1 0x82A6F8C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
    static UInt8 cPadControlMap[40][2];
    // Clears a one-shot flag, reporting whether it was set. Name src: inferred
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    // Rebinds an action to a pad button; false when the button is reserved.
    // Xbox counterpart of SetControl.
    bool SetControl(USERACTIONS aeAction, SInt32 aiButton);
    // Whether an action may be rebound (lists it in the controls menu).
    static bool IsMappableAction(SInt32 aiAction);
    // Whether a pad button may be bound to an action.
    static bool IsMappableButton(SInt32 aiButton);
    // Name src: inferred. Active pad's button state, 0 while no pad is active
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    UInt32 GetPadButtonState(SInt32 aiButton)
    {
        if (bPadActive && uiActivePad <= 3 && aiButton < NUM_BUTTONS)
            return kPads[uiActivePad].aucButtonState[aiButton];
        return 0;
    }
    // Makes a pad drive the game when it is connected.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool SetCurrentController(SInt32 aiPad);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool ClearFlag(UInt16 ausFlag)
    {
        if (usFlags & ausFlag)
        {
            usFlags ^= ausFlag;
            return true;
        }
        return false;
    }
    UInt32 pad328;                    // 328. Name src: inferred
    bool bPadActive;                        // 32C copy of the active pad's bActive. Name src: inferred
    bool bSneakLatched;                     // 32D sneak stays on until the next press. Name src: inferred
    UInt8 pad32E[2];                 // 32E. Name src: inferred
    float fSensitivity;                     // 330 0..100, starts at 0.65. Name src: inferred
    UInt8 pad334[4];                 // 334. Name src: inferred
    float fAnalogSpeed;                     // 338 movement speed scale from the stick deflection. Name src: inferred
    UInt8 bConsoleKey;                      // 33C set when the chatpad tilde is pressed. Name src: inferred
    bool bLeftStickMovement;                // 33D profile moves with the left thumbstick. Name src: inferred
    UInt8 pad33E[0x348 - 0x33E];     // 33E. Name src: inferred
    UInt16 usFlags;                         // 348. Name src: inferred
    UInt8 pad34A[2];                 // 34A. Name src: inferred
    NiPoint2 akStick[4];                    // 34C. Name src: inferred
    float afStickScale[4];                  // 36C. Name src: inferred
#ifdef XENON
    bool settingAControl;                   // 37C. Name src: FNV PDB
    UInt8 pad37D[3];                 // 37D. Name src: inferred
#else
    // The XENON GetUserAction body; the PC reads its pads through the joystick bindings.
    SInt32 GetPadUserAction(USERACTIONS aeAction, TOGGLE_FLAGS aeToggleFlags);
    // Polls the pads after the DirectInput devices and picks the device the menus follow.
    void PollPads();
    // The pad was the last device used (bPadActive); the menus then follow it.
    bool IsPadInUse() { return bPadActive; }
    // A pad was connected (bPadActive needs it to be the last device used too).
    bool bPadConnected;
    UInt32 uiLastPollTime;
#endif
#endif
private:
    SInt32 controlFlags;                    // 0000 2 mouse, 4 keyboard, 8 background mouse. Name src: OR PDB
public:
    IDirectInput8A* pDirectInput;  // 0004. Name src: inferred
    IDirectInputDevice8A* pJoystickDevices[8];  // 0008. Name src: inferred
    IDirectInputDevice8A* pKeyboardDevice;  // 0028. Name src: inferred
    IDirectInputDevice8A* pMouseDevice;  // 002C. Name src: inferred
private:
    DIJOYSTATE joystickState[8][2];         // 0030 current and previous frame. Name src: OR PDB
    DIDEVICEINSTANCEA joystickInfo[8];      // 0530. Name src: OR PDB
    DIDEVCAPS joystickCaps[8];              // 1750. Name src: OR PDB
    SInt32 joystickFlags[8][2];             // 18B0 axes found, buttons found. Name src: OR PDB
    SInt32 joystickCount;                   // 18F0. Name src: OR PDB
    char keyboardState [2][0x100];          // 18F4 current and previous frame. Name src: OR PDB
    DIDEVCAPS mouseCaps;                    // 1AF4. Name src: OR PDB
    DIMOUSESTATE2 mouseState[2];            // 1B20 current and previous frame. Name src: OR PDB
    BOOL mouseButtonsSwapped;               // 1B48. Name src: OR PDB
    UInt32 doubleClickTime;                 // 1B4C. Name src: OR PDB
    bool doubleClicked[8];                  // 1B50. Name src: OR PDB
    UInt32 lastClickedTime[8];              // 1B58. Name src: OR PDB
    USERACTIONS eActionToSet;               // 1B78. Name src: OR PDB
#ifndef XENON // the Xbox member sits at 37C
    bool settingAControl;                   // 1B7C. Name src: OR PDB
#endif
    bool updated;                           // 1B7D. Name src: OR PDB
#ifdef VIBLIVION_SDL
    UInt8 cControlMap[DEVICE_JOYRAW + 1][0x1D];   // 1B7E bindings: keyboard, mouse, controller, raw joystick
#else
    UInt8 cControlMap[3][0x1D];             // 1B7E control bindings: keyboard, mouse, joystick. Name src: OR PDB
#endif
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetJoystickCount() { return joystickCount; }
#ifdef VIBLIVION_SDL
    // The pad drives the menus (it was the last device used).
    static bool PadUI();
    // The Xbox 360 layout as the joystick bindings.
    void SetXboxJoystickDefaults();
    // Applies it when an Xbox-layout pad is in and no joystick binding is set.
    void BindUnboundXboxJoystick();
    // The same layout, by Xbox button order, on an unbound raw joystick; skips buttons the pad lacks.
    void SetRawJoystickDefaults();
    // The XGamePad button an action's joystick binding presses (cPadControlMap's numbering), A when unbound.
    SInt32 GetActionPadButton(USERACTIONS aeAction);
#endif
};
#if defined(XENON) || defined(VIBLIVION_SDL)
// Whether the pad paths of the menus run: always on the Xbox; on the PC while the pad is the last device used.
#ifdef XENON
#define PAD_UI() true
#else
#define PAD_UI() Controls::PadUI()
#endif
#endif
#include "Oblivion/Audio/TESGameSound.h"
#include "Oblivion/Audio/AudioManager.h"
#include "TESShared/IOManager.h"

// Exit flags of the main loop.
class BSRenderedTexture;
class BSFogProperty;
class NiWireframeProperty;
class SceneGraph;
class NiScreenElements;
class Sky;
#include "Oblivion/Misc/Main.h"

extern Main* appMain;

// Type location src: OR PDB.
// CLASS PlayerCharacter. Name src: EXE
class PlayerCharacter : public Character
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class Actor;
    friend class Animation;
    friend class BSFadeNode;
    friend class Character;
    friend class HighProcess;
    friend class InterfaceManager;
    friend class LowProcess;
    friend class MagicShaderHitEffect;
    friend class Main;
    friend class MiddleHighProcess;
    friend class MiddleLowProcess;
    friend class ProcessLists;
    friend class Script;
    friend class SpectatorEvent;
    friend class StatsMenu;
    friend class TESAnimGroup;
    friend class TESFurniture;
    friend class TESObjectDOOR;
    friend class TESSaveLoadGame;
    friend class TrainingMenu;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetOccupiedRegion(TESRegion* pRegion) { pOccupiedRegion = pRegion; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetForceActivateRef(TESObjectREFR* a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetGrabDistance(float a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDifficultyLevel(float a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCanFastTravel(bool a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetActorInSneakRange(bool a);
    // GLOBAL PC1.2.1 0x00B3BAD4 XB1.2.1 ? PC1.2 0x00B3BAD4 PC1.1 0x00AFDE7C PC1.0 0x00AE4724 XB1.0 ?. Name src: OR PDB
    static TESObjectREFR* pPrisonContainer;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual UInt32 IsYielding();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008CF6B0 XB1.2.1 ? PC1.2 F0x008D4DD0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
    virtual ACTOR_TYPE GetActorType() { return ACTOR_TYPE_PC; }
    // Asks whether to apply a poison to the equipped weapon.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066A490 XB1.2.1 0x82420F08 PC1.2 0x00669F40 PC1.1 0x00653630 PC1.0 0x006538C0 XB1.0 ?.
    void CheckPoisonWeapon(AlchemyItem* apPoison);
    // Flags a murder and counts it.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006608F0 XB1.2.1 ? PC1.2 0x006603A0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIsAMurderer();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00662AA0 XB1.2.1 0x824211D8 PC1.2 0x00662550 PC1.1 0x0064A2A0 PC1.0 0x0064A510 XB1.0 ?.
    bool PlayerCharacter::GetWornEnchantmentTime(MagicItem* apItem, float& apRemaining, float& apTotal);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00662EE0 XB1.2.1 ? PC1.2 0x00662990 PC1.1 0x0064A490 PC1.0 0x0064A700 XB1.0 ?.
    void Preload1stPersonAnimsFileList();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum ModifierGroup
    {
        MAGIC = 0,
        SCRIPTS = 1,
        GAME = 2,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum MISC_STAT_LIST
    {
        MSL_HOURS_IN_PRISON = 0,
        MSL_DAYS_PASSED = 1,
        MSL_SKILL_INCREASES = 2,
        MSL_TRAINING_SESSIONS = 3,
        MSL_LARGEST_BOUNTY = 4,
        MSL_CREATURES_KILLED = 5,
        MSL_PEOPLE_KILLED = 6,
        MSL_PLACES_DISCOVERED = 7,
        MSL_LOCKS_PICKED = 8,
        MSL_PICKS_BROKEN = 9,
        MSL_SOULS_TRAPPED = 10,
        MSL_INGREDIENTS_EATEN = 11,
        MSL_POTIONS_MADE = 12,
        MSL_OBLIVION_GATES_SHUT = 13,
        MSL_HORSES_OWNED = 14,
        MSL_HOUSES_OWNED = 15,
        MSL_STORES_INVESTED_IN = 16,
        MSL_BOOKS_READ = 17,
        MSL_SKILL_BOOKS_READ = 18,
        MSL_ARTIFACTS_FOUND = 19,
        MSL_HOURS_SLEPT = 20,
        MSL_HOURS_WAITED = 21,
        MSL_DAYS_AS_A_VAMPIRE = 22,
        MSL_LAST_DAY_AS_VAMPIRE = 23,
        MSL_PEOPLE_FED_ON = 24,
        MSL_JOKES_TOLD = 25,
        MSL_DISEASES_CONTRACTED = 26,
        MSL_NIRNROOTS_FOUND = 27,
        MSL_COUNT = 28,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum GrabbingType
    {
        GRAB_NONE = 0,
        GRAB_NORMAL = 1,
        GRAB_INVENTORY_DROP = 2,
        GRAB_TELEKINESIS = 3,
    };
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00662750 XB1.2.1 0x82420A58 PC1.2 0x00662200 PC1.1 0x00649F40 PC1.0 0x0064A1B0 XB1.0 ?.
    TESClass* CalculateClassCharGen();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00662F60 XB1.2.1 0x82421930 PC1.2 0x00662A10 PC1.1 0x0064A510 PC1.0 0x0064A780 XB1.0 ?.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.2 change: queues through the IO task system with a priority and parent task.
    void QueuePlayerAnims(IO_TASK_PRIORITY aePriority, class QueuedFile* apParent);
#else
    void QueuePlayerAnims();
#endif
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00662D10 XB1.2.1 0x82421560 PC1.2 0x006627C0 PC1.1 0x0064F320 PC1.0 0x0064F5B0 XB1.0 ?.
    void CastQueuedEnchantments();
    // Swaps the birthsign spells and recalculates the skill uses.
    // Records a flag for a form in the RandomDoorSpaceMap map.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00663EE0 XB1.2.1 ? PC1.2 0x00663990 PC1.1 0x00650290 PC1.0 0x00650520 XB1.0 ?.
    void SetLastSpaceForDoor(TESObjectDOOR* apDoor, UInt8 acSpaceIndex);
    // Applies the level-up attribute choices.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066C3E0 XB1.2.1 0x82415908 PC1.2 0x0066BEA0 PC1.1 0x006598D0 PC1.0 0x00659B30 XB1.0 ?.
    void LevelUp(ActorValue::Index aiAttr1, ActorValue::Index aiAttr2, ActorValue::Index aiAttr3);
protected:
    // Clears the per-level skill use counters.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D560 XB1.2.1 ? PC1.2 0x0065D010 PC1.1 - PC1.0 - XB1.0 ?.
    void ResetSkillLevels();
public:
    // Not written yet.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x006684B0 XB1.2.1 0x82415B88 PC1.2 0x00667F60 PC1.1 0x00654F20 PC1.0 0x00655180 XB1.0 ?.
    void ExportProgressData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006623D0 XB1.2.1 0x82420360 PC1.2 0x00661E80 PC1.1 0x0064EBF0 PC1.0 0x0064EE80 XB1.0 ?.
    SInt32 GetCurrentPotionCount();
    // Checks the potion limit before drinking.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006665E0 XB1.2.1 0x82420290 PC1.2 0x00666090 PC1.1 0x00653470 PC1.0 0x00653700 XB1.0 ?.
    bool AddEatDrinkItem(MagicItem* apItem);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00663AA0 XB1.2.1 0x82424BA0 PC1.2 0x00663550 PC1.1 0x00650090 PC1.0 0x00650320 XB1.0 ?.
    void AdjustEffectSettingList(BSSimpleList<class EffectSetting*>* apEffects);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00668030 XB1.2.1 ? PC1.2 0x00667AE0 PC1.1 0x00651240 PC1.0 0x006514D0 XB1.0 ?.
    void ResetSkillUsage();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065F910 XB1.2.1 ? PC1.2 0x0065F3C0 PC1.1 0x00649430 PC1.0 0x006496C0 XB1.0 ?.
    void Setup3rdPerson3D(NiAVObject* ap3rdPerson3D, bool abCull3rdPerson3D);
    // Level up bonus of an attribute.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00664A20 XB1.2.1 ? PC1.2 0x006644D0 PC1.1 0x0064C4D0 PC1.0 0x0064C760 XB1.0 ?.
    SInt32 GetLevelUpBonus(ActorValue::Index aiWhichAttribute);
    // Strips the controllers other than transform controllers, the collision objects and the update flags from a node tree.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00664D70 XB1.2.1 0x82418B20 PC1.2 0x00664820 PC1.1 0x0064CB50 PC1.0 0x0064CDE0 XB1.0 ?.
    void RecursiveReadyInventoryNode(NiNode* apNode);
    // Clears the player's references to a reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00663FA0 XB1.2.1 ? PC1.2 0x00663A50 PC1.1 0x00650730 PC1.0 0x006509C0 XB1.0 ?.
    void RemoveConflictingObject(TESObjectREFR* ref);
    // Updates the telekinesis grab.
    // Remembers a map marker reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065FD20 XB1.2.1 0x82416D60 PC1.2 0x0065F7D0 PC1.1 0x0064C540 PC1.0 0x0064C7D0 XB1.0 ?.
    void AddJailMarker(TESObjectREFR* ref);
    // Drops actors that no longer qualify from the head of a list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006605A0 XB1.2.1 0x8241A698 PC1.2 0x00660050 PC1.1 0x0064D210 PC1.0 0x0064D4A0 XB1.0 ?.
    bool IsPlayerCharacterInCombat(bool abAreAllCombatTargetsSearching);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DA50 XB1.2.1 ? PC1.2 0x0065D500 PC1.1 0x00649B40 PC1.0 0x00649DB0 XB1.0 ?.
    bool GetisInJail();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0066C600 XB1.2.1 ? PC1.2 0x0066C0C0 PC1.1 0x006555E0 PC1.0 0x00655840 XB1.0 ?.
    bool ForceTemp3rdPerson();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00660760 XB1.2.1 0x8241B7D0 PC1.2 0x00660210 PC1.1 0x0064D360 PC1.0 0x0064D5F0 XB1.0 ?.
    void InitiateSitSleepPackage(TESObjectREFR* apCurrentFurniture);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D8D0 XB1.2.1 0x82419F60 PC1.2 0x0065D380 PC1.1 0x006498F0 PC1.0 0x00649B60 XB1.0 ?.
    TESObjectREFR* GetTrackingReference(TESQuestTarget* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D670 XB1.2.1 0x82417718 PC1.2 0x0065D120 PC1.1 0x00649650 PC1.0 0x006498C0 XB1.0 ?.
    void SetEscaped(bool arg);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00663F00 XB1.2.1 ? PC1.2 0x006639B0 PC1.1 0x006502B0 PC1.0 0x00650540 XB1.0 ?.
    void HaveFollowersRecheckPackages();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D6F0 XB1.2.1 0x824179E8 PC1.2 0x0065D1A0 PC1.1 0x006496D0 PC1.0 0x00649940 XB1.0 ?.
    virtual void HandleHealthDamage(Actor* apAttacker, float afDamage);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D480 XB1.2.1 0x82413760 PC1.2 0x0065CF30 PC1.1 0x006491F0 PC1.0 0x00649480 XB1.0 ?.
    virtual void CastAbility(SpellItem* spell, bool arg);                  // 5C:00
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D4E0 XB1.2.1 0x82413978 PC1.2 0x0065CF90 PC1.1 0x00649250 PC1.0 0x006494E0 XB1.0 ?.
    virtual MagicTarget* GetTouchTarget();                                   // 5C:03
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065F720 XB1.2.1 0x824136D8 PC1.2 0x0065F1D0 PC1.1 0x0064C0D0 PC1.0 0x0064C360 XB1.0 ?.
    virtual bool CheckCast(MagicItem* apSpell, float* afEffectStrength, MagicItem::CannotCastReason* apReason, bool abUseBaseMagicka); // 5C:07
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D490 XB1.2.1 0x82413768 PC1.2 0x0065CF40 PC1.1 0x00649200 PC1.0 0x00649490 XB1.0 ?.
    virtual void TransferDisease(SpellItem* spell, MagicTarget* target, bool abLoadCast); // 5C:01
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0066B130 XB1.2.1 0x824257C8 PC1.2 0x0066ABF0 PC1.1 0x00654330 PC1.0 0x006545B0 XB1.0 ?.
    virtual MagicItem* GetCurrentSpell();                                        // 5C:0C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DE80 XB1.2.1 0x82425938 PC1.2 0x0065D930 PC1.1 0x00648780 PC1.0 0x00648A10 XB1.0 ?.
    virtual void SetCurrentSpell(MagicItem* item);                   // 5C:0D
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DE90 XB1.2.1 0x82425930 PC1.2 0x0065D940 PC1.1 0x00648790 PC1.0 0x00648A20 XB1.0 ?.
    virtual void SetDesiredTarget(MagicTarget* target);                       // 5C:0F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0066B140 XB1.2.1 0x824257C0 PC1.2 0x0066AC00 PC1.1 0x00654340 PC1.0 0x006545C0 XB1.0 ?.
    virtual MagicTarget* GetDesiredTarget();                                            // 5C:0E
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DAF0 XB1.2.1 0x8241C598 PC1.2 0x0065D5A0 PC1.1 0x00649C10 PC1.0 0x00649E80 XB1.0 ?.
    virtual float GetMagicEffectivenessModifier(bool ignoreFatigue, float fatigue); // 5C:0B
#ifdef VIBLIVION_OBSE
    float GetMagicEffectivenessModifierBase(bool ignoreFatigue, float fatigue);
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D4D0 XB1.2.1 0x82413970 PC1.2 0x0065CF80 PC1.1 0x00649240 PC1.0 0x006494D0 XB1.0 ?.
    virtual bool AddTarget(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect, bool abAreaTarget); // 68:00
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0066B0B0 XB1.2.1 0x824257B8 PC1.2 0x0066AB70 PC1.1 0x006542B0 PC1.0 0x00654530 XB1.0 ?.
    virtual BSSimpleList<ActiveEffect*>* GetActiveEffectList();               // 68:02
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D6D0 XB1.2.1 0x82417990 PC1.2 0x0065D180 PC1.1 0x006496B0 PC1.0 0x00649920 XB1.0 ?.
    virtual bool WouldAcceptYield(Actor* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006675B0 XB1.2.1 0x82413658 PC1.2 0x00667060 PC1.1 0x00654CE0 PC1.0 0x00654F60 XB1.0 ?.
    virtual bool RemoveSpell(SpellItem* spell);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DA60 XB1.2.1 0x8241BB40 PC1.2 0x0065D510 PC1.1 0x00649B90 PC1.0 0x00649E00 XB1.0 ?.
    virtual float GetHeading();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066CEB0 XB1.2.1 0x8241B9B0 PC1.2 0x0066C970 PC1.1 0x00656D50 PC1.0 0x00656FB0 XB1.0 ?.
    virtual void InitiateMountHorsePackage(Creature* apHorse);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006638A0 XB1.2.1 0x82424800 PC1.2 0x00663350 PC1.1 0x0064FEF0 PC1.0 0x00650180 XB1.0 ?.
    virtual void UpdateRefLight();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00666820 XB1.2.1 0x82420E70 PC1.2 0x006662D0 PC1.1 0x006535C0 PC1.0 0x00653850 XB1.0 ?.
    virtual void CastScroll(TESObjectBOOK* apScroll, MagicTarget* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0066CF20 XB1.2.1 0x8241BA40 PC1.2 0x0066C9E0 PC1.1 0x00656DC0 PC1.0 0x00657020 XB1.0 ?.
    virtual void InitiateDisMountHorsePackage();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00661080 XB1.2.1 0x8241CA60 PC1.2 0x00660B30 PC1.1 0x00649EE0 PC1.0 0x0064A150 XB1.0 ?.
    virtual bool IsOverEncumbered();

    // Updates the selected spell display.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00664700 XB1.2.1 0x82413770 PC1.2 0x006641B0 PC1.1 0x00650C30 PC1.0 0x00650EC0 XB1.0 ?.
    void SetSelectedSpell(MagicItem* apSelectedSpell);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00663D30 XB1.2.1 0x82425038 PC1.2 0x006637E0 PC1.1 0x0064AD00 PC1.0 0x0064AF70 XB1.0 ?.
    void CalcPlayerWorldMapMarkerDoor();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00663980 XB1.2.1 0x82424988 PC1.2 0x00663430 PC1.1 0x0064FF70 PC1.0 0x00650200 XB1.0 ?.
    void ClearAttributeSkillCounts();
    // Whether the actor follows the player.
    // Number of actors following the player.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00663A00 XB1.2.1 0x82424A50 PC1.2 0x006634B0 PC1.1 0x0064FFF0 PC1.0 0x00650280 XB1.0 ?.
    SInt32 GetNumberOfFollowers();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00664E60 XB1.2.1 0x82418C08 PC1.2 0x00664910 PC1.1 0x0064CC40 PC1.0 0x0064CED0 XB1.0 ?.
    void RecloneInventory3D();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00663070 XB1.2.1 0x82421B38 PC1.2 0x00662B20 PC1.1 0x0064A5E0 PC1.0 0x0064A850 XB1.0 ?.
    void SetControlsDisabled(bool aucDisabled);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00663C50 XB1.2.1 0x82424E98 PC1.2 0x00663700 PC1.1 0x0064AC10 PC1.0 0x0064AE80 XB1.0 ?.
    void CalculateSkillAdvancementUses(ActorValue::Index avCode);
public:
    // Moves the player to a position in a world space. Names unknown.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0066F370 XB1.2.1 0x8240D158 PC1.2 0x0066EE30 PC1.1 0x006585E0 PC1.0 0x00658840 XB1.0 ?.
    void PositionPlayerExterior(NiPoint3 pos, NiPoint3 rot, TESWorldSpace* apWorld, bool arg);
    // Moves the player to a position in an interior cell.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066EAF0 XB1.2.1 0x8240C600 PC1.2 0x0066E5B0 PC1.1 0x00657E20 PC1.0 0x00658080 XB1.0 ?.
    void PositionPlayer(NiPoint3 aPos, NiPoint3 aAngle, TESObjectCELL* apCell, bool abResetWeather);
    // Called after a reference has been moved.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00665260 XB1.2.1 0x82419DC8 PC1.2 0x00664D10 PC1.1 0x0064D0C0 PC1.0 0x0064D350 XB1.0 ?.
    void CheckForQuestTargetUpdate(TESObjectREFR* apMovingRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065E5E0 XB1.2.1 0x8240C3C0 PC1.2 0x0065E090 PC1.1 0x006488C0 PC1.0 0x00648B50 XB1.0 ?.
    TESObjectCELL* GetWaterCell(float afCheckRadius);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00660110 XB1.2.1 ? PC1.2 0x0065FBC0 PC1.1 0x0064CA10 PC1.0 0x0064CCA0 XB1.0 ?.
    NiAVObject* Get3D(bool abFirstPerson);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00668D00 XB1.2.1 0x82417EE8 PC1.2 0x006687B0 PC1.1 0x00655670 PC1.0 0x006558D0 XB1.0 ?.
    NiNode* CloneInventory3D(bool abFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0066A5E0 XB1.2.1 0x82421660 PC1.2 0x0066A090 PC1.1 0x00653780 PC1.0 0x00653A10 XB1.0 ?.
    void Setup3rdPersonCameraCaster();
    // Empties the list of potions in effect.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006623A0 XB1.2.1 ? PC1.2 0x00661E50 PC1.1 0x0064EBE0 PC1.0 0x0064EE70 XB1.0 ?.
    void CastEatDrinkItems();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065F080 XB1.2.1 0x82411F88 PC1.2 0x0065EB30 PC1.1 0x00648AD0 PC1.0 0x00648D60 XB1.0 ?.
    void UpdateChaseCamera(NiPoint3* apCameraPos, NiPoint3* apTargetPos, bool abSnapXY);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00664C40 XB1.2.1 0x82417D18 PC1.2 0x006646F0 PC1.1 0x0064CA30 PC1.0 0x0064CCC0 XB1.0 ?.
    void PlayInventoryAnimations();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006637C0 XB1.2.1 0x82424718 PC1.2 0x00663270 PC1.1 0x0064FDB0 PC1.0 0x00650040 XB1.0 ?.
    void EnableTorchLight();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D750 XB1.2.1 ? PC1.2 0x0065D200 PC1.1 0x00649730 PC1.0 0x006499A0 XB1.0 ?.
    Animation* GetAnimation(bool firstPerson);
    // Shows the failed-cast message for a magic school.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006635E0 XB1.2.1 0x82424248 PC1.2 0x00663090 PC1.1 0x0064AA90 PC1.0 0x0064AD00 XB1.0 ?.
    void PlayMagicFailureSound(MagicSystem::School school);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00663E80 XB1.2.1 0x82425168 PC1.2 0x00663930 PC1.1 0x0064AE40 PC1.0 0x0064B0B0 XB1.0 ?.
    void ShowInsufficientChargeMessage();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00663520 XB1.2.1 0x824241C8 PC1.2 0x00662FD0 PC1.1 0x0064A9D0 PC1.0 0x0064AC40 XB1.0 ?.
    void PlayMagicCastSound(UInt32 aiSoundID);
    // Deletes the selected spell's cast sound.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ResetMagicCastSound()
    {
        TESGameSoundHandle* pSound = pSelectedSpellCastSound;
        if (pSound)
        {
            delete pSound;
            pSelectedSpellCastSound = 0;
            iSelectedSpellCastSoundID = 0;
        }
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00664850 XB1.2.1 0x824138C8 PC1.2 0x00664300 PC1.1 0x00650D80 PC1.0 0x00651010 XB1.0 ?.
    void SetSelectedScroll(TESObjectBOOK* scroll);
    // Finds room to drop an item.
    // Refreshes the equipped item state.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00668CC0 XB1.2.1 0x82416AC8 PC1.2 0x00668770 PC1.1 0x00651830 PC1.0 0x00651AC0 XB1.0 ?.
    void UpdatePlayer3d();
    // Switches between first and third person. Returns whether the view was
    // already the requested one.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0066C580 XB1.2.1 0x82416B48 PC1.2 0x0066C040 PC1.1 0x00655560 PC1.0 0x006557C0 XB1.0 ?.
    bool SetFirstPerson(bool firstPerson);
    // Stores the position and the cell or worldspace of the player or the ridden horse.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00664320 XB1.2.1 0x82411100 PC1.2 0x00663DD0 PC1.1 0x0064B5C0 PC1.0 0x0064B850 XB1.0 ?.
    void SetLastKnownGoodPosition();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DA10 XB1.2.1 ? PC1.2 0x0065D4C0 PC1.1 0x00649A90 PC1.0 0x00649D00 XB1.0 ?.
    void ResetPlayerGreetFlag();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00670700 XB1.2.1 0x8241A918 PC1.2 0x006701C0 PC1.1 0x0065A010 PC1.0 0x0065A260 XB1.0 ?.
    void GoToExteriorJailMarker();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066B710 XB1.2.1 0x82412868 PC1.2 0x0066B1D0 PC1.1 0x00654350 PC1.0 0x006545D0 XB1.0 ?.
    void UpdateCamera(bool abForce);
    // Moves the dialogue camera toward the speaker.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066C6F0 XB1.2.1 0x8241A0F0 PC1.2 0x0066C1B0 PC1.1 0x00656620 PC1.0 0x00656880 XB1.0 ?.
    void FocusOnActor(Actor* apActor, float afZoomPercent, bool abOnlyZoom);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00664F70 XB1.2.1 0x82418D58 PC1.2 0x00664A20 PC1.1 0x00651860 PC1.0 0x00651AF0 XB1.0 ?.
    void Show1stPerson(bool abFirstPerson);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0066C6A0 XB1.2.1 0x82285AD8 PC1.2 0x0066C160 PC1.1 0x00659FC0 PC1.0 0x0065A210 XB1.0 ?.
    void AddTopics(BSSimpleList<TESTopic*>* topics);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00669690 XB1.2.1 0x82419538 PC1.2 0x00669140 PC1.1 0x00655F80 PC1.0 0x006561E0 XB1.0 ?.
    bool AddTopic(TESTopic* apNewTopic, bool abResort, bool abDisplayMessage);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D620 XB1.2.1 0x82416918 PC1.2 0x0065D0D0 PC1.1 0x00649600 PC1.0 0x00649870 XB1.0 ?.
    void SetInChargen(bool abSet);
    // Sets the camera field of view and returns it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00664A40 XB1.2.1 0x82416D08 PC1.2 0x006644F0 PC1.1 0x0064C500 PC1.0 0x0064C790 XB1.0 ?.
    float SetFOV(float afFOV);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006701B0 XB1.2.1 0x82417028 PC1.2 0x0066FC70 PC1.1 0x00659A80 PC1.0 0x00659CE0 XB1.0 ?.
    void GoToJail(bool bMove);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00670CA0 XB1.2.1 0x8241B120 PC1.2 0x00670760 PC1.1 0x0065A4F0 PC1.0 0x0065A740 XB1.0 ?.
    void PayFine(bool bmove);
    // Moves the player into a cell.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0066FD90 XB1.2.1 0x8240E0D0 PC1.2 0x0066F850 PC1.1 0x00658F20 PC1.0 0x00659180 XB1.0 ?.
    bool CenterOnCell(char* apCellID, TESObjectCELL* apCellIn);
    // Adds skill experience.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00668B30 XB1.2.1 0x824166B8 PC1.2 0x006685E0 PC1.1 0x006516B0 PC1.0 0x00651930 XB1.0 ?.
    void UseSkill(ActorValue::Index aiWhichSkill, float afUsage, TESSkill* apSkill, bool abSilent);
    // Stores the experience of a skill.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065FA40 XB1.2.1 0x82414C68 PC1.2 0x0065F4F0 PC1.1 0x00649470 PC1.0 0x00649700 XB1.0 ?.
    void SetSkillUsage(ActorValue::Index aiWhichSkill, float afValue);
    // Experience needed for the next skill level.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065FAD0 XB1.2.1 0x82414D98 PC1.2 0x0065F580 PC1.1 0x00649500 PC1.0 0x00649770 XB1.0 ?.
    float GetSkillAdvancementUses(TESSkill* skill);
protected:
    // Adjusts an actor value modifier of a kind (2 = damage).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D310 XB1.2.1 ? PC1.2 0x0065CDC0 PC1.1 0x006490C0 PC1.0 0x00649350 XB1.0 ?.
    void AlterModifier(PlayerCharacter::ModifierGroup eGroup, ActorValue::Index aiWhich, float afValue, ModifierList::ClampStyle aeClampStyle);
public:
    // FUNCTION PC1.2.1 0x0066A740 XB1.2.1 0x8240A618 PC1.2 0x0066A1F0 PC1.1 0x006538F0 PC1.0 0x00653B80 XB1.0 ?.
    PlayerCharacter();
    // FUNCTION PC1.2.1 0x0066B150 XB1.2.1 0x8240AFD0 PC1.2 0x0066AC10 PC1.1 0x006578E0 PC1.0 0x00657B40 XB1.0 ?.
    virtual ~PlayerCharacter();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00663870 XB1.2.1 ? PC1.2 0x00663320 PC1.1 0x0064FE60 PC1.0 0x006500F0 XB1.0 ?.
    void SetLightPointer(NiPointLight* apLight, bool abFirstPerson);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065FA90 XB1.2.1 0x82414CD8 PC1.2 0x0065F540 PC1.1 0x006494C0 PC1.0 0x00649730 XB1.0 ?.
    float GetSkillUsage(ActorValue::Index aeSkill);
    // Uses needed for the next level of a skill. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82414D38 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetSkillAdvancementUses(ActorValue::Index aiWhichSkill);
    // Fraction of the uses needed for the next level of a skill.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065FCA0 XB1.2.1 ? PC1.2 0x0065F750 PC1.1 0x00649590 PC1.0 0x00649800 XB1.0 ?.
    float GetSkillProgression(ActorValue::Index aiWhichSkill);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006610F0 XB1.2.1 0x8241CB18 PC1.2 0x00660BA0 PC1.1 0x0064D9D0 PC1.0 0x0064DC60 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);                // 13
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00661540 XB1.2.1 0x8241D178 PC1.2 0x00660FF0 PC1.1 0x0064DD60 PC1.0 0x0064DFF0 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);                     // 14
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00665340 XB1.2.1 0x8241E350 PC1.2 0x00664DF0 PC1.1 0x00651B40 PC1.0 0x00651DD0 XB1.0 ?.
    virtual void LoadGame(UInt32 mask, UInt32 unk);         // 15
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00669D30 XB1.2.1 0x8241F7D8 PC1.2 0x006697E0 PC1.1 0x00652DF0 PC1.0 0x00653080 XB1.0 ?.
    virtual void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);    // 16
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006710B0 XB1.2.1 0x8241FF60 PC1.2 0x00670B70 PC1.1 0x0065A860 PC1.0 0x0065AAB0 XB1.0 ?.
    virtual void FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags); // 17
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00667BE0 XB1.2.1 0x824146E0 PC1.2 0x00667690 PC1.1 0x00650E00 PC1.0 0x00651090 XB1.0 ?.
    virtual NiAVObject* Load3D();                              // 53
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006600F0 XB1.2.1 0x82417C78 PC1.2 0x0065FBA0 PC1.1 0x0064C9F0 PC1.0 0x0064CC80 XB1.0 ?.
    virtual NiAVObject* Get3D();                            // 55
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065FF40 XB1.2.1 0x82417A30 PC1.2 0x0065F9F0 PC1.1 0x0064C8B0 PC1.0 0x0064CB40 XB1.0 ?.
    virtual void UpdateAnimation();                            // 58
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D720 XB1.2.1 0x82417C18 PC1.2 0x0065D1D0 PC1.1 0x00649700 PC1.0 0x00649970 XB1.0 ?.
    virtual Animation* GetAnimation();                          // 59
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006600B0 XB1.2.1 0x82417C50 PC1.2 0x0065FB60 PC1.1 0x00649750 PC1.0 0x006499C0 XB1.0 ?.
    virtual BipedAnim* GetBiped();                                 // 5A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00670F50 XB1.2.1 0x8241C408 PC1.2 0x00670A10 PC1.1 0x0065A710 PC1.0 0x0065A960 XB1.0 ?.
    virtual void ReturnToOblivionEntryPoint();               // 46
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006604C0 XB1.2.1 0x8241A060 PC1.2 0x0065FF70 PC1.1 0x006499F0 PC1.0 0x00649C60 XB1.0 ?.
    virtual NiPoint3 GetLookingAtLocation();               // 47
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00664A80 XB1.2.1 0x82417790 PC1.2 0x00664530 PC1.1 0x0064C6F0 PC1.0 0x0064C980 XB1.0 ?.
    virtual void Resurrect(bool abResetInventory, bool abAttach3D, bool abGetupResurect); // 83
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D220 XB1.2.1 0x8240BC98 PC1.2 0x0065CCD0 PC1.1 0x00648880 PC1.0 0x00648B10 XB1.0 ?.
    virtual void SetActorValue(ActorValue::Index aiWhich, float afValue);       // A3
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D1E0 XB1.2.1 0x8240BB80 PC1.2 0x0065CC10 PC1.1 0x006487C0 PC1.0 0x00648A50 XB1.0 ?.
    virtual void SetActorValue(ActorValue::Index aiWhich, SInt32 afValue); // A4
    // Sets a base actor value and refreshes the stats menu and skill level. Name src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetActorBaseValue(ActorValue::Index aiWhich, SInt32 afValue);
    // Name src: OR PDB
    void SetActorBaseValue(ActorValue::Index, float);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D1A0 XB1.2.1 0x8240B920 PC1.2 0x0065CC90 PC1.1 0x00648840 PC1.0 0x00648AD0 XB1.0 ?.
    virtual void ModActorBaseValue(ActorValue::Index aiWhich, float afValue);  // AB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D160 XB1.2.1 0x8240B8C8 PC1.2 0x0065CC50 PC1.1 0x00648800 PC1.0 0x00648A90 XB1.0 ?.
    virtual void ModActorBaseValue(ActorValue::Index aiWhich, SInt32 afValue);   // AC
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065FF10 XB1.2.1 0x824179C8 PC1.2 0x0065F9C0 PC1.1 0x0064C890 PC1.0 0x0064CB20 XB1.0 ?.
    virtual bool DamageEquipment(ItemChange* entry, float damage, bool abIgnoreArmorSkill); // B1
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006646D0 XB1.2.1 0x82413510 PC1.2 0x00664180 PC1.1 0x00650C00 PC1.0 0x00650E90 XB1.0 ?.
    virtual bool AddSpell(SpellItem* spell);                      // B7
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00662590 XB1.2.1 0x82420628 PC1.2 0x00662040 PC1.1 0x0064EDB0 PC1.0 0x0064F040 XB1.0 ?.
    virtual void UseAmmo();                                 // BA
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00666A70 XB1.2.1 0x824245C8 PC1.2 0x00666520 PC1.1 0x0064F760 PC1.0 0x0064F9F0 XB1.0 ?.
    virtual void CleanOrphanedMagicModifiers();             // BB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00660880 XB1.2.1 0x8241B960 PC1.2 0x00660330 PC1.1 0x0064D470 PC1.0 0x0064D700 XB1.0 ?.
    virtual void InitiateGetUpPackage();                    // C8
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066E950 XB1.2.1 0x82424018 PC1.2 0x0066E410 PC1.1 0x00657770 PC1.0 0x006579D0 XB1.0 ?.
    virtual void SetAlpha(float maxAlpha);                    // C9
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006606A0 XB1.2.1 0x8241A820 PC1.2 0x00660150 PC1.1 0x0064D310 PC1.0 0x0064D5A0 XB1.0 ?.
    virtual bool IsInCombatWithGuard();                                  // BC
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DC10 XB1.2.1 0x82423CB0 PC1.2 0x0065D6C0 PC1.1 0x0064A760 PC1.0 0x0064A9D0 XB1.0 ?.
    virtual void SetDialoguewithPlayer(bool abSet);        // 8D

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065F6A0 XB1.2.1 0x82413550 PC1.2 0x0065F150 PC1.1 0x0064C060 PC1.0 0x0064C2F0 XB1.0 ?.
    void SpellLearned(SpellItem* spell);
    // Re-adds the starting spells the player qualifies for.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006645C0 XB1.2.1 0x82413310 PC1.2 0x00664070 PC1.1 0x00650B00 PC1.0 0x00650D90 XB1.0 ?.
    void SetPlayerStartSpells();
    // Raises a skill, as from a skill book.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00668070 XB1.2.1 0x82414F20 PC1.2 0x00667B20 PC1.1 0x00651280 PC1.0 0x00651510 XB1.0 ?.
    void AdvanceSkill(TESSkill* apSkill, bool abUsedBook, bool abShowMessage);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065FB30 XB1.2.1 0x82415430 PC1.2 0x0065F5E0 PC1.1 0x0064C200 PC1.0 0x0064C490 XB1.0 ?.
    void CheckIncrementedSkillAdvanceCount();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0066B090 XB1.2.1 0x82425810 PC1.2 0x0066AB40 PC1.1 0x00654280 PC1.0 0x00654510 XB1.0 ?.
    virtual SInt32 GetFame();                               // 81
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0066B0A0 XB1.2.1 0x82425808 PC1.2 0x0066AB50 PC1.1 0x00654290 PC1.0 0x00654520 XB1.0 ?.
    virtual SInt32 GetInfamy();                             // 82
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066B0D0 XB1.2.1 0x82425800 PC1.2 0x0066AB90 PC1.1 0x006542D0 PC1.0 0x00654550 XB1.0 ?.
    virtual void SetAdvanceNumber(SInt32 aiAdvanceNumber);  // 84
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0066B0E0 XB1.2.1 0x824257F8 PC1.2 0x0066ABA0 PC1.1 0x006542E0 PC1.0 0x00654560 XB1.0 ?.
    virtual SInt32 GetAdvanceNumber();                      // 85
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066B0F0 XB1.2.1 0x824257F0 PC1.2 0x0066ABB0 PC1.1 0x006542F0 PC1.0 0x00654570 XB1.0 ?.
    virtual void SetSkillAdvanceDelayed(ActorValue::Index aiActorValue); // 86
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0066B100 XB1.2.1 0x824257E8 PC1.2 0x0066ABC0 PC1.1 0x00654300 PC1.0 0x00654580 XB1.0 ?.
    virtual ActorValue::Index GetSkillAdvanceDelayed();                // 87
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0066B110 XB1.2.1 0x824257E0 PC1.2 0x0066ABD0 PC1.1 0x00654310 PC1.0 0x00654590 XB1.0 ?.
    virtual bool GetVampireFed();                           // 98
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066B120 XB1.2.1 0x824257D8 PC1.2 0x0066ABE0 PC1.1 0x00654320 PC1.0 0x006545A0 XB1.0 ?.
    virtual void SetVampireFed(bool fed);                // 99
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0066B0C0 XB1.2.1 0x824257D0 PC1.2 0x0066AB80 PC1.1 0x006542C0 PC1.0 0x00654540 XB1.0 ?.
    virtual BirthSign* GetBirthSign();                        // 9A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DAD0 XB1.2.1 0x8241BB80 PC1.2 0x0065D580 PC1.1 0x00649BF0 PC1.0 0x00649E60 XB1.0 ?.
    virtual bool HasBeenAttacked();                                  // E4
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DAE0 XB1.2.1 0x8241BB88 PC1.2 0x0065D590 PC1.1 0x00649C00 PC1.0 0x00649E70 XB1.0 ?.
    virtual void SetBeenAttacked(bool abFlag);                       // E5
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065E260 XB1.2.1 0x8240BE00 PC1.2 0x0065DD10 PC1.1 0x0064B2A0 PC1.0 0x0064B530 XB1.0 ?.
    virtual void MagicModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker); // A5
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065E1C0 XB1.2.1 0x8240BD10 PC1.2 0x0065DC70 PC1.1 0x0064B210 PC1.0 0x0064B4A0 XB1.0 ?.
    virtual void MagicModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker); // A6
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0066CC40 XB1.2.1 0x8241B468 PC1.2 0x0066C700 PC1.1 0x00656AF0 PC1.0 0x00656D50 XB1.0 ?.
    virtual void InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apfurniture, FurnitureMark* aMarker, UInt8 auiIndex); // C0
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006608A0 XB1.2.1 0x8241BAD8 PC1.2 0x00660350 PC1.1 0x00649B50 PC1.0 0x00649DC0 XB1.0 ?.
    virtual void CombatVocalization(Actor* target, SInt32 aiDialogueTopic, bool abInterrupt); // C2
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006631B0 XB1.2.1 0x82423B40 PC1.2 0x00662C60 PC1.1 0x0064F4E0 PC1.0 0x0064F770 XB1.0 ?.
    virtual void SetRefraction(bool on, float amount);   // 9C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065E030 XB1.2.1 0x8240BA50 PC1.2 0x0065DAE0 PC1.1 0x0064B090 PC1.0 0x0064B320 XB1.0 ?.
    virtual SInt32 GetActorValue(ActorValue::Index avCode);                  // A1
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065E3C0 XB1.2.1 0x8240BFE0 PC1.2 0x0065DE70 PC1.1 0x0064B3D0 PC1.0 0x0064B660 XB1.0 ?.
    virtual void ScriptModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker); // A7
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065E300 XB1.2.1 0x8240BE98 PC1.2 0x0065DDB0 PC1.1 0x0064B320 PC1.0 0x0064B5B0 XB1.0 ?.
    virtual void ScriptModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker); // A8
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065E110 XB1.2.1 0x8240BBD8 PC1.2 0x0065DBC0 PC1.1 0x0064B170 PC1.0 0x0064B400 XB1.0 ?.
    virtual float GetActorFloatValue(ActorValue::Index avCode);                  // A2
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065E530 XB1.2.1 0x8240C270 PC1.2 0x0065DFE0 PC1.1 0x0064B520 PC1.0 0x0064B7B0 XB1.0 ?.
    virtual void GameModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker); // A9
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065E490 XB1.2.1 0x8240C0B8 PC1.2 0x0065DF40 PC1.1 0x0064B480 PC1.0 0x0064B710 XB1.0 ?.
    virtual void GameModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker); // AA
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00668C30 XB1.2.1 0x82416818 PC1.2 0x006686E0 PC1.1 0x006517A0 PC1.0 0x00651A30 XB1.0 ?.
    virtual void UseSkill(ActorValue::Index aiWhichSkill, SKILL_ACTION aeSkillAction, float afModifer); // E7
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065F950 XB1.2.1 0x82414B60 PC1.2 0x0065F400 PC1.1 0x0064C120 PC1.0 0x0064C3B0 XB1.0 ?.
    virtual void Set3D(NiAVObject* node);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006634D0 XB1.2.1 0x82423F70 PC1.2 0x00662F80 PC1.1 0x0064F590 PC1.0 0x0064F820 XB1.0 ?.
    virtual float GetAlpha();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00660710 XB1.2.1 ? PC1.2 0x006601C0 PC1.1 0x00649AF0 PC1.0 0x00649D60 XB1.0 ?.
    void SetInfamy(SInt32 aiVal);                                 // CA
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DEF0 XB1.2.1 0x8240B738 PC1.2 0x0065D9A0 PC1.1 0x0064AF60 PC1.0 0x0064B1F0 XB1.0 ?.
    void RemoveActorFromPlayercombatList(TESObjectREFR* apRef);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D660 XB1.2.1 ? PC1.2 0x0065D110 PC1.1 0x00649640 PC1.0 0x006498B0 XB1.0 ?.
    void StopVanityMode();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0066A670 XB1.2.1 0x82423178 PC1.2 0x0066A120 PC1.1 0x00653810 PC1.0 0x00653AA0 XB1.0 ?.
    void DestroyMouseSpring();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006670C0 XB1.2.1 0x82424E48 PC1.2 0x00666B70 PC1.1 0x00650230 PC1.0 0x006504C0 XB1.0 ?.
    void ComputeSkillAdvancesInChargen();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066CF80 XB1.2.1 0x824200A0 PC1.2 0x0066CA40 PC1.1 0x00656E20 PC1.0 0x00657080 XB1.0 ?.
    virtual void Revert(UInt32 arg);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DF40 XB1.2.1 0x8240B7B0 PC1.2 0x0065D9F0 PC1.1 0x0064AFB0 PC1.0 0x0064B240 XB1.0 ?.
    void AddActorToPlayerCombatList(TESObjectREFR* apRef);
    // Number of actors fighting the player.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00660530 XB1.2.1 ? PC1.2 0x0065FFE0 PC1.1 0x0064D1A0 PC1.0 0x0064D430 XB1.0 ?.
    SInt32 GetNumberActorsInCombat();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D550 XB1.2.1 0x824144F0 PC1.2 0x0065D000 PC1.1 0x006492B0 PC1.0 0x00649540 XB1.0 ?.
    bool IsSleepingorResting();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D820 XB1.2.1 ? PC1.2 0x0065D2D0 PC1.1 0x00649840 PC1.0 0x00649AB0 XB1.0 ?.
    static bool IsGodMode();
protected:
    // God mode ignores damage to health, magicka and fatigue.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool CheckGodMode(ActorValue::Index aiWhich, float afValue);
public:
    // Toggles the saved camera position, storing the current one when enabled.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006669F0 XB1.2.1 ? PC1.2 0x006664A0 PC1.1 0x0064F5E0 PC1.0 0x0064F870 XB1.0 ?.
    bool ToggleFlyCam();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006697A0 XB1.2.1 0x82419640 PC1.2 0x00669250 PC1.1 0x00656090 PC1.0 0x006562F0 XB1.0 ?.
    bool AddQuestStageItem(TESQuestStageItem* apNewItem);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00660450 XB1.2.1 0x82419CB8 PC1.2 0x0065FF00 PC1.1 0x0064D050 PC1.0 0x0064D2E0 XB1.0 ?.
    void SetActiveQuest(TESQuest* apActiveQuest);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006640D0 XB1.2.1 0x8240DE20 PC1.2 0x00663B80 PC1.1 0x006508E0 PC1.0 0x00650B70 XB1.0 ?.
    bool CanFastTravel();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A5790 XB1.2.1 ? PC1.2 0x005A5660 PC1.1 0x00597BC0 PC1.0 0x00597D80 XB1.0 ?.
    NiPoint3 GetPlayerWorldMapMarkerLoc() { return vPlayerMapMarkerLoc; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPlayerWorldMapMarkerLoc(const NiPoint3& arLoc);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetPlayerWorldMapMarkerDoor();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESForm* GetPlayerWorldMapMarkerSpace() { return pPlayerMapMarkerSpace; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPlayerWorldMapMarkerSpace(TESForm* apSpace);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearSitHeadingDelta() { fSitHeadingDelta = 0.0f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetAmountStolenSold();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ModAmountStolenSold(SInt32 aiAmount) { iAmountStolenSold += aiAmount; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ResetLastPlayingTimeUpdate() { iLastPlayingTimeUpdate = GetTickCount(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UpdateTotalPlayingTime() { iTotalPlayingTime += GetTickCount() - iLastPlayingTimeUpdate; ResetLastPlayingTimeUpdate(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8218CBD0 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetTotalPlayingTime() { UpdateTotalPlayingTime(); return iTotalPlayingTime; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ModNumberActorsInCombat(SInt32 aiCount) { iNumberActorsInCombat += aiCount; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void IncMiscStat(MISC_STAT_LIST aeStat, SInt32 aiCount) { pMiscStats[aeStat] += aiCount; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMiscStat(MISC_STAT_LIST aeStat, SInt32 aiValue) { pMiscStats[aeStat] = aiValue; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetMiscStat(MISC_STAT_LIST aeStat) { return pMiscStats[aeStat]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void IncNumCrimes(TESPackage::CRIME_TYPE aeType, SInt32 aiCount) { pCrimeCounts[aeType] += aiCount; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetNumCrimes(TESPackage::CRIME_TYPE aeType) { return pCrimeCounts[aeType]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ModInfamy(SInt32 aiAmount)
    {
        iPCInfamy += aiAmount;
        iCrimeGoldAcum = 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetDifficultyLevel() { return fDifficultyLevel; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    void ModSECrimeGold(float afAmount) { fCrimeGoldSE += afAmount; }
#endif

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00660130 XB1.2.1 0x82419248 PC1.2 0x0065FBE0 PC1.1 0x0064CD50 PC1.0 0x0064CFE0 XB1.0 ?.
    void UpdateArmRotation();
    // Sets the telekinesis range from the active spell or the equipped weapon.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00662DA0 XB1.2.1 0x824216C0 PC1.2 0x00662850 PC1.1 0x0064F3B0 PC1.0 0x0064F640 XB1.0 ?.
    void ReviseTelekinesisSelected();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D830 XB1.2.1 0x82419D48 PC1.2 0x0065D2E0 PC1.1 0x00649850 PC1.0 0x00649AC0 XB1.0 ?.
    BSSimpleList<TESQuestTarget*>* GetCurrentTargetList();
    // Root of the first or third person skeleton.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006600D0 XB1.2.1 ? PC1.2 0x0065FB80 PC1.1 0x00649770 PC1.0 0x006499E0 XB1.0 ?.
    BipedAnim* GetBiped(bool firstPerson);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006626E0 XB1.2.1 ? PC1.2 0x00662190 PC1.1 0x0064F0C0 PC1.0 0x0064F350 XB1.0 ?.
    void SetRaceSpells();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00662710 XB1.2.1 ? PC1.2 0x006621C0 PC1.1 0x0064F0F0 PC1.0 0x0064F380 XB1.0 ?.
    void RemoveRaceSpells();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00663EB0 XB1.2.1 ? PC1.2 0x00663960 PC1.1 0x00650260 PC1.0 0x006504F0 XB1.0 ?.
    UInt8 GetLastSpaceForDoor(TESObjectDOOR* apDoor);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065E860 XB1.2.1 0x82411218 PC1.2 0x0065E310 PC1.1 0x0064B670 PC1.0 0x0064B900 XB1.0 ?.
    void ResetMapMarkerStructList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D260 XB1.2.1 ? PC1.2 0x0065CD10 PC1.1 0x00648AC0 PC1.0 0x00648D50 XB1.0 ?.
    BSSimpleList<MAP_MARKER_STRUCT*>* GetMapMarkerStructList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DD20 XB1.2.1 ? PC1.2 0x0065D7D0 PC1.1 0x0064AE70 PC1.0 0x0064B0E0 XB1.0 ?.
    void ResetInsufficientChargeMessage();
    // Fast travels to a map marker.
#ifdef XENON
    // Frees the old cells and textures before a long-range move to apRef, unless its cell is already loaded.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8240DD30 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void PurgeCellsForTravel(TESObjectREFR* apRef);
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066F420 XB1.2.1 0x8240D248 PC1.2 0x0066EEE0 PC1.1 0x00658690 PC1.0 0x006588F0 XB1.0 ?.
    void FastTravel(TESObjectREFR* apRef);
    // Called after a save is loaded.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00663F50 XB1.2.1 0x82425670 PC1.2 0x00663A00 PC1.1 - PC1.0 - XB1.0 ?.
    void DisableConflictingObjects();
    // Whether a model overlaps the player.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006670F0 XB1.2.1 0x824251C0 PC1.2 0x00666BA0 PC1.1 0x00650300 PC1.0 0x00650590 XB1.0 ?.
    bool IsConflictingObject(NiAVObject* apObj);
    // Disables the collision of a reference that overlaps the player.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00667420 XB1.2.1 0x82425528 PC1.2 0x00666ED0 PC1.1 0x00650650 PC1.0 0x006508E0 XB1.0 ?.
    void AddConflictingObject(TESObjectREFR* apRef);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065E800 XB1.2.1 0x82411188 PC1.2 0x0065E2B0 PC1.1 0x0064B630 PC1.0 0x0064B8C0 XB1.0 ?.
    void ClearMapMarkerStructList();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00667600 XB1.2.1 0x82413A20 PC1.2 0x006670B0 PC1.1 0x006590B0 PC1.0 0x00659310 XB1.0 ?.
    virtual void SetParentCell(TESObjectCELL* apCell);
    // Modifier of an actor value from the given set.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D270 XB1.2.1 0x82416638 PC1.2 0x0065CD20 PC1.1 0x00649040 PC1.0 0x006492D0 XB1.0 ?.
    float GetModifier(PlayerCharacter::ModifierGroup aeGroup, ActorValue::Index avCode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00663A60 XB1.2.1 0x82424B10 PC1.2 0x00663510 PC1.1 0x00650050 PC1.0 0x006502E0 XB1.0 ?.
    bool IsPlayerFollower(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00660F10 XB1.2.1 0x8241C840 PC1.2 0x006609C0 PC1.1 0x00649D80 PC1.0 0x00649FF0 XB1.0 ?.
    bool IsActorFollowingEscortingPlayer(Actor* apActor, bool bAll);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D4A0 XB1.2.1 ? PC1.2 0x0065CF50 PC1.1 0x00649210 PC1.0 0x006494A0 XB1.0 ?.
    MagicItem* GetSelectedSpell();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D880 XB1.2.1 0x82419EE8 PC1.2 0x0065D330 PC1.1 0x006498A0 PC1.0 0x00649B10 XB1.0 ?.
    bool BuildPathToReference(PathLow* apPathSystem, TESObjectREFR* apTargetRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066A3D0 XB1.2.1 ? PC1.2 0x00669E80 PC1.1 0x00653500 PC1.0 0x00653790 XB1.0 ?.
    void TrainPlayer(TESSkill* pskill);
    // Selects a scroll to cast.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D610 XB1.2.1 ? PC1.2 0x0065D0C0 PC1.1 0x00649580 PC1.0 0x006497F0 XB1.0 ?.
    void ResetSpecializationUses();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D5F0 XB1.2.1 ? PC1.2 0x0065D0A0 PC1.1 0x00649560 PC1.0 0x006497D0 XB1.0 ?.
    void AdvanceSpecializationUses(SInt32 aeSpecialization);
    // Advances the uses of an attribute.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006648D0 XB1.2.1 0x82415760 PC1.2 0x00664380 PC1.1 0x0064C370 PC1.0 0x0064C600 XB1.0 ?.
    void AdvanceAttributeSkillCount(ActorValue::Index aiWhichAttribute);
    // Draws the skill debug text page.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00666BB0 XB1.2.1 ? PC1.2 0x00666660 PC1.1 0x0064F890 PC1.0 0x0064FB20 XB1.0 ?.
    static void DisplayDebugText(SInt32 aiLineHeight, SInt32* apLeftY, SInt32* apRightY);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D140 XB1.2.1 ? PC1.2 0x0065CBF0 PC1.1 0x006487A0 PC1.0 0x00648A30 XB1.0 ?.
    UInt32 GetUnderAIControl();
    // Inlined; no PC body.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearDroppedReference(TESObjectREFR* apRef);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAIControlledToPosition() { return bAiControlledToPos; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAIControlledFromPosition() { return bAiControlledFromPos; }
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAIControlledToPosition(bool abTF);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAIControlledFromPosition(bool abTF);
public:
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00663340 XB1.2.1 0x82423DB8 PC1.2 0x00662DF0 PC1.1 0x0064A840 PC1.0 0x0064AAB0 XB1.0 ?.
    void RestoreInitialState(UInt32 aiFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DFA0 XB1.2.1 0x8240B998 PC1.2 0x0065DA50 PC1.1 0x0064B010 PC1.0 0x0064B2A0 XB1.0 ?.
    void GetInventoryEncumbrance(float& afCurrentEncumbrance, float& afMaxEncumbrance);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00668440 XB1.2.1 0x82415880 PC1.2 0x00667EF0 PC1.1 0x00651640 PC1.0 0x006518C0 XB1.0 ?.
    void LevelUpAttribute(ActorValue::Index aeAttribute);
    // Name src: EXE. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006632A0 XB1.2.1 0x82423CE8 PC1.2 0x00662D50 PC1.1 0x0064A7A0 PC1.0 0x0064AA10 XB1.0 ?.
    void SaveInitialState();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00662C70 XB1.2.1 0x824213C8 PC1.2 0x00662720 PC1.1 0x0064F280 PC1.0 0x0064F510 XB1.0 ?.
    void RemoveQueuedEnchantment(TESBoundObject* apObject, ExtraDataList* apExtra);
    // Skill increases this level that count toward an attribute.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00664970 XB1.2.1 0x82416988 PC1.2 0x00664420 PC1.1 0x0064C410 PC1.0 0x0064C6A0 XB1.0 ?.
    SInt32 GetAttributeSkillCount(ActorValue::Index auiAttribute);
    // Shakes the camera by the impact shader magnitude for the distance to a reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DC50 XB1.2.1 0x824243B8 PC1.2 0x0065D700 PC1.1 0x0064AB30 PC1.0 0x0064ADA0 XB1.0 ?.
    void PlayImpactBasedHitShader(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D770 XB1.2.1 ? PC1.2 0x0065D220 PC1.1 0x00649790 PC1.0 0x00649A00 XB1.0 ?.
    bool Is1stPersonBiped(BipedAnim* apBiped);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D810 XB1.2.1 ? PC1.2 0x0065D2C0 PC1.1 0x00649830 PC1.0 0x00649AA0 XB1.0 ?.
    static void SetGodMode(bool abGodMode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DAC0 XB1.2.1 ? PC1.2 0x0065D570 PC1.1 0x00649BD0 PC1.0 0x00649E40 XB1.0 ?.
    bool IsAMurderer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065FD00 XB1.2.1 ? PC1.2 0x0065F7B0 PC1.1 0x006495F0 PC1.0 0x00649860 XB1.0 ?.
    float GetLevelProgression();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066D120 XB1.2.1 0x824221C8 PC1.2 0x0066CBE0 PC1.1 0x00656FB0 PC1.0 0x00657210 XB1.0 ?.
    void CreateMouseSpring(TESObjectREFR* apObject, PlayerCharacter::GrabbingType aeGrabType, float afDistance);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066E090 XB1.2.1 ? PC1.2 0x0066DB50 PC1.1 0x00657730 PC1.0 0x00657990 XB1.0 ?.
    void CreateDropSpring(TESObjectREFR* apDroppedRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00660910 XB1.2.1 0x8241BB90 PC1.2 0x006603C0 PC1.1 0x0064D490 PC1.0 0x0064D720 XB1.0 ?.
    virtual void PickUpObject(TESObjectREFR* apobjREFR, SInt32 aicount, bool abflag);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00660CC0 XB1.2.1 0x8241C170 PC1.2 0x00660770 PC1.1 0x0064D810 PC1.0 0x0064DAA0 XB1.0 ?.
    virtual TESObjectREFR* DropObject(TESObject* apObject, ExtraDataList* apExtra, SInt32 aiNumber, NiPoint3* apPoint, NiPoint3* apRotate);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D790 XB1.2.1 0x82419170 PC1.2 0x0065D240 PC1.1 0x006497B0 PC1.0 0x00649A20 XB1.0 ?.
    virtual void StartAnimOn1stPerson(UInt16 groupID, ACTION_FLAGS arg);        // E9
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00671620 XB1.2.1 0x8240E290 PC1.2 0x006710E0 PC1.1 0x0065BC50 PC1.0 0x0065BEA0 XB1.0 ?.
    virtual void Update(float afDelta);
    // Helpers of Update. Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00667520 XB1.2.1 0x82425670 PC1.2 0x00666FD0 PC1.1 0x00650750 PC1.0 0x006509E0 XB1.0 ?.
    void UpdateConflictingObjects();
    // Flags whether a guard is among the actors pursuing the player.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006636B0 XB1.2.1 0x824242B8 PC1.2 0x00663160 PC1.1 0x0064F650 PC1.0 0x0064F8E0 XB1.0 ?.
    void CheckGetAwayFromGuards();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0066FF10 XB1.2.1 0x824141F8 PC1.2 0x0066F9D0 PC1.1 0x00659640 PC1.0 0x006598A0 XB1.0 ?.
    void ReturnToLastKnownGoodPosition(bool abPositionPlayer);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006643A0 XB1.2.1 0x82412508 PC1.2 0x00663E50 PC1.1 0x0064BE50 PC1.0 0x0064C0E0 XB1.0 ?.
    void UpdateUFOCamera();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065E900 XB1.2.1 0x82411368 PC1.2 0x0065E3B0 PC1.1 0x0064B710 PC1.0 0x0064B9A0 XB1.0 ?.
    void ForceBowHold();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006606F0 XB1.2.1 ? PC1.2 0x006601A0 PC1.1 0x00649AD0 PC1.0 0x00649D40 XB1.0 ?.
    void ModPlayerGreetTimer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DA20 XB1.2.1 ? PC1.2 0x0065D4D0 PC1.1 0x00649AA0 PC1.0 0x00649D10 XB1.0 ?.
    void CheckPlayerGreetFlag();
    // Updates a held drop spring.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0066DFD0 XB1.2.1 0x82423258 PC1.2 0x0066DA90 PC1.1 0x0065AF60 PC1.0 0x0065B1B0 XB1.0 ?.
    bool UpdateDropSpring(float delta);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00663740 XB1.2.1 0x824244C8 PC1.2 0x006631F0 PC1.1 0x0064F6E0 PC1.0 0x0064F970 XB1.0 ?.
    void HavokActivateDroppedReference();
    // Drops the newest entry of unk5B4, keeping one empty entry.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065FBB0 XB1.2.1 0x82415518 PC1.2 0x0065F660 PC1.1 0x0064C280 PC1.0 0x0064C510 XB1.0 ?.
    void ResetAttributeSkillCount();
    // Recomputes skill advancement and re-applies pending skill uses. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0066C200 XB1.2.1 0x82414E08 PC1.2 0x0066BCC0 PC1.1 0x00654D30 PC1.0 0x00654FB0 XB1.0 ?.
    void CalculateSkillAdvancementUses();
    // Finds the closest reachable known map marker and the cell behind its door.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065FDA0 XB1.2.1 0x82416E48 PC1.2 0x0065F850 PC1.1 0x0064C5C0 PC1.0 0x0064C850 XB1.0 ?.
    bool FindClosestJailData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0066C650 XB1.2.1 0x82416C70 PC1.2 0x0066C110 PC1.1 0x00655620 PC1.0 0x00655880 XB1.0 ?.
    void UpdateTemp3rdPerson();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065E960 XB1.2.1 0x824113F8 PC1.2 0x0065E410 PC1.1 0x0064B770 PC1.0 0x0064BA00 XB1.0 ?.
    bool CheckUserInputAttacks();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D9E0 XB1.2.1 ? PC1.2 0x0065D490 PC1.1 0x00649A60 PC1.0 0x00649CD0 XB1.0 ?.
    bool IsAlarmForPlayerCharactaer();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065F770 XB1.2.1 0x82414508 PC1.2 0x0065F220 PC1.1 0x006492C0 PC1.0 0x00649550 XB1.0 ?.
    void PlayerSleep();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006714E0 XB1.2.1 0x82410F60 PC1.2 0x00670FA0 PC1.1 0x0065B800 PC1.0 0x0065BA50 XB1.0 ?.
    void CheckBorderRegion();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00666670 XB1.2.1 0x82420888 PC1.2 0x00666120 PC1.1 0x0064EE90 PC1.0 0x0064F120 XB1.0 ?.
    void DoBowZoom(float delta);
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    void DoNothing();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00663270 XB1.2.1 0x82423C40 PC1.2 0x00662D20 PC1.1 0x0064A730 PC1.0 0x0064A9A0 XB1.0 ?.
    static void DeathMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00666B50 XB1.2.1 ? PC1.2 0x00666600 PC1.1 0x0064F830 PC1.0 0x0064FAC0 XB1.0 ?.
    void ResetShapeCasterInfo();

    bool bHasGrabbedObject;                    // 10C. Name src: OR PDB
    bool bAiContinuePickup;         // 10D. Name src: OR PDB
    UInt8 pad10E[0x110 - 0x10E];    // 10E. Name src: inferred
    SInt32 iCombatPersue;                  // 110. Name src: OR PDB
    bool bTravelUseDoor;                   // 114. Name src: OR PDB
    bool bOnElevator;                    // 115 controller bit 17 seen. Name src: OR PDB
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // Shivering Isles (1.2); 1.1 has the next flag at 116
    bool bInSEWorld;                    // 116. Name src: OR PDB
#endif
    bool bForceQuestTargetUpdate;                   // 117. Name src: OR PDB
    DialoguePackage* pClosesConversation;        // 118 nearest conversation. Name src: OR PDB
    SInt32 ibuypercent;                  // 11C. Name src: OR PDB
    SInt32 isellpercent;    // 120. Name src: OR PDB
    bool binBarter;                    // 124. Name src: OR PDB
    UInt8 pad125[0x128 - 0x125];    // 125. Name src: inferred
    Actor* pBarterContainer;                  // 128. Name src: OR PDB
    bool btransporting;                    // 12C. Name src: OR PDB
    UInt8 pad12D[0x130 - 0x12D];    // 12D. Name src: inferred
    float fSkillUsage[0x15];           // 130 experience per skill. Name src: OR PDB
    SInt32 iSkillAdvanceCount;      // 184. Name src: OR PDB
    SInt32 fSkillLevels[21];              // 188. Name src: OR PDB
    bool bReadyToLevelUp;                    // 1DC. Name src: OR PDB
    UInt8 pad1DD[3];                // 1DD. Name src: inferred
    Creature* pLastRiddenHorse;                  // 1E0 horse being mounted. Name src: OR PDB
protected:
    BSSimpleList<ActiveEffect*>* pActiveEffectList;                  // 1E4 effect list. Name src: OR PDB
    MagicItem* pCurrentSpell;              // 1E8 active magic item. Name src: OR PDB
    MagicTarget* pDesiredTarget;    // 1EC casting target. Name src: OR PDB
    CameraCaster* pCameraCaster;      // 1F0. Name src: OR PDB
    HitCaster* pHitCaster;          // 1F4. Name src: OR PDB
    BSSimpleList<MagicItem*>* EatDrinkItems; // 1F8 potions currently in effect. Name src: OR PDB
    BSSimpleList<TESBoundObject*>* QueuedWornEnchantments; // 1FC enchanted items waiting to be applied. Name src: OR PDB
    bool bShowQuestItemsInInventory;                    // 200. Name src: OR PDB
public:
    UInt8 pad201[3];                // 201. Name src: inferred
protected:
    float MagicActorValueModifiers[0x48];     // 204 indexed by actor value code. Name src: OR PDB
    float ScriptActorValueModifiers[0x48];        // 324 indexed by actor value code. Name src: OR PDB
    float fHealthModifier;          // 444. Name src: OR PDB
    float fMagickaModifier;         // 448. Name src: OR PDB
    float fFatigueModifier;         // 44C. Name src: OR PDB
    float GameActorValueModifiers[0x48];  // 450. Name src: OR PDB
public:
    TESObjectREFR* pLastDoorActivated; // 570. Name src: OR PDB
protected:
    NiPointer<class bhkMouseSpringAction> spGrabSpring; // 574 Name src: OR PDB. Name src: OR PDB
    TESObjectREFR* pGrabbedObject;                // 578. Name src: OR PDB
    PlayerCharacter::GrabbingType eGrabType;                  // 57C. Name src: OR PDB
    float fGrabObjectWeight;                   // 580. Name src: OR PDB
    float fGrabDistance;                   // 584. Name src: OR PDB
    bool b3rdPerson;             // 588. Name src: OR PDB
    bool bTemp3rdPerson;                    // 589. Name src: OR PDB
    bool bTemp3rdPersonSwitchBack;                    // 58A. Name src: OR PDB
    bool bAlwaysRun;                    // 58B. Name src: OR PDB
    bool bAutoMove;                    // 58C. Name src: OR PDB
public:
    UInt8 pad58D[3];                // 58D. Name src: inferred
protected:
    SInt32 iSleepTime;              // 590. Name src: OR PDB
    bool bIsSleeping;               // 594. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSleeping(SInt32 aiTime, bool abSleeping) { iSleepTime = aiTime; bIsSleeping = abSleeping; }
    UInt8 pad595[3];                // 595. Name src: inferred
protected:
    float fFOV;                   // 598. Name src: OR PDB
    float fsecondRunning;                   // 59C. Name src: OR PDB
    float fsecondSwimming;                   // 5A0. Name src: OR PDB
    float fsecondSneaking;                   // 5A4. Name src: OR PDB
    bool bActorinSneakRange;                    // 5A8. Name src: OR PDB
    bool bCanFastTravel;                    // 5A9. Name src: OR PDB
public:
    UInt8 pad5AA[2];                // 5AA. Name src: inferred
protected:
    BSSimpleList<TESObjectREFR*>* pPlayerCombatList;              // 5AC. Name src: OR PDB
    float* pchargenskilluses;                  // 5B0. Name src: OR PDB
    BSSimpleList<AttributeSkillCounts*>* pAttributeSkillCounts;    // 5B4. Name src: OR PDB
    char iSpecializationCount[3];          // 5B8. Name src: OR PDB
public:
    UInt8 pad5BB;                   // 5BB. Name src: inferred
protected:
    SInt32 iNumberTraining;                  // 5BC. Name src: OR PDB
    bool bControlsDisabled;                    // 5C0. Name src: OR PDB
public:
    UInt8 pad5C1[3];                // 5C1. Name src: inferred
protected:
    TESObjectREFR* pForceActivateRef;          // 5C4 door the player is close to. Name src: OR PDB
    BipedAnim* p1stPersonBipedAnim; // 5C8. Name src: OR PDB
    Animation* p1stPersonAnimation; // 5CC. Name src: OR PDB
    NiPointer<NiAVObject> sp1stPerson3D;    // 5D0. Name src: OR PDB
    float fEyeHeight;                   // 5D4 first person camera height. Name src: OR PDB
    NiPointer<NiNode> spInventoryPC;                 // 5D8 inventory 3D clone. Name src: OR PDB
    Animation* pInventoryAnimation;          // 5DC anim data used over the others. Name src: OR PDB
    MagicShaderHitEffect* pInventoryWeaponEffect;                   // 5E0 first person shader hit effect. Name src: OR PDB
    BSSimpleList<TESTopic*> listTopics; // 5E4. Name src: OR PDB
    BSSimpleList<TESQuestStageItem*> listQuestLog;     // 5EC. Name src: OR PDB
    TESQuest* pActiveQuest;               // 5F4 active quest. Name src: OR PDB
    BSSimpleList<TESQuestTarget*> listQuestTargets;         // 5F8 targets of the active quest. Name src: OR PDB
    bool bGreetingPlayer;                    // 600. Name src: OR PDB
public:
    UInt8 pad601[3];                // 601. Name src: inferred
protected:
    float fGreetTimer;                   // 604. Name src: OR PDB
    SInt32 idaysinprison;                  // 608. Name src: OR PDB
    SInt32 ihourstosleep;               // 60C Name src: OR PDB. Name src: OR PDB
    bool bEscapedfromJail;          // 610 Name src: OR PDB. Name src: OR PDB
    char cMurder;                   // 611. Name src: OR PDB
public:
    UInt8 pad612[2];                // 612. Name src: inferred
protected:
    SInt32 iAmountStolenSold;       // 614 Name src: OR PDB. Name src: OR PDB
    float fSortActorDistanceTimer;  // 618 Name src: OR PDB. Name src: OR PDB
    float fSitHeadingDelta;         // 61C Name src: OR PDB. Name src: OR PDB
    bool bBeenAttacked;             // 620 Name src: OR PDB. Name src: OR PDB
public:
    UInt8 pad621[3];                // 621. Name src: inferred
protected:
    MagicItem* pSelectedSpell;      // 624. Name src: OR PDB
    TESObjectBOOK* pSelectedScroll; // 628 Name src: OR PDB. Name src: OR PDB
    NiPoint3 vPlayerMapMarkerLoc;   // 62C Name src: OR PDB. Name src: OR PDB
    TESForm* pPlayerMapMarkerSpace; // 638 Name src: OR PDB. Name src: OR PDB
    TESObjectREFR* pPlayerMapMarkerDoor; // 63C Name src: OR PDB. Name src: OR PDB
    float fBowTimer;                   // 640. Name src: OR PDB
    BirthSign* pBirthSign;             // 644. Name src: OR PDB
    SInt32 iNumAdvance;                  // 648. Name src: OR PDB
    ActorValue::Index eskilladvance;                  // 64C. Name src: OR PDB
    TESClass* pDefaultClass;                // 650. Name src: OR PDB
    TESClass* pClassBasedOn;                // 654. Name src: OR PDB
    UInt32 pMiscStats[MSL_COUNT];  // 658 Name src: OR PDB. Name src: OR PDB
    UInt32 pCrimeCounts[TESPackage::CRIME_TYPE_COUNT]; // 6C8 Name src: OR PDB. Name src: OR PDB
    AlchemyItem* pPendingPoison;            // 6E0. Name src: OR PDB
    bool bVampireFed;             // 6E4. Name src: OR PDB
    bool bChargen;                    // 6E5. Name src: OR PDB
    bool bTelekinesisSelected;                    // 6E6. Name src: OR PDB
public:
    UInt8 pad6E7;                   // 6E7. Name src: inferred
protected:
    TESRegion* pOccupiedRegion;              // 6E8 current region. Name src: OR PDB
    BSSimpleList<TESRegionSound*> CurrentRegionSoundList;     // 6EC region sounds. Name src: OR PDB
    SInt32 iPCFame;                    // 6F4. Name src: OR PDB
    SInt32 iPCInfamy;                  // 6F8. Name src: OR PDB
    SInt32 iCrimeGoldAcum;                  // 6FC. Name src: OR PDB
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // 1.1 members from 0x704 sit 4 bytes lower
    float fCrimeGoldSE;                   // 700. Name src: OR PDB
#endif
    BSSimpleList<TESObjectREFR*> JailMarkerList;             // 704 known map markers. Name src: OR PDB
    void* pInitialStateBuffer;                   // 70C. Name src: OR PDB
    UInt32 iLastPlayingTimeUpdate; // 710 Name src: OR PDB. Name src: OR PDB
    UInt32 iTotalPlayingTime; // 714 Name src: OR PDB. Name src: OR PDB
    UInt32 iCharacterSeed;                  // 718. Name src: OR PDB
    bool bAiControlledToPos;        // 71C Name src: OR PDB. Name src: OR PDB
    bool bAiControlledFromPos;      // 71D Name src: OR PDB. Name src: OR PDB
    bool bInBorderContainedCell;                    // 71E. Name src: OR PDB
    bool bReturnToLastKnownGoodPosition;                    // 71F. Name src: OR PDB
    NiPoint3 LastKnownGoodPosition;                // 720. Name src: OR PDB
    TESForm* pLastKnownGoodLocation;                // 72C. Name src: OR PDB
    NiTArray<TESRegion*>* pBorderRegions;   // 730. Name src: OR PDB
    float fDifficultyLevel;               // 734 -1 to 1. Name src: OR PDB
    bool bBeingChased;                    // 738. Name src: OR PDB
public:
    UInt8 pad739[0x73C - 0x739];    // 739. Name src: inferred
protected:
    BSSimpleList<MAP_MARKER_STRUCT*> MapMarkerList; // 73C map markers of the current worldspace. Name src: OR PDB
    TESWorldSpace* pMapWorld;          // 744 worldspace of unk73C. Name src: OR PDB
    bool bUFOMode;                    // 748. Name src: OR PDB
public:
    UInt8 pad749[0x74C - 0x749];    // 749. Name src: inferred
protected:
    float fUFOCameraHeading;                   // 74C saved rotation Z. Name src: OR PDB
    float fUFOCameraPitch;                   // 750 saved rotation X. Name src: OR PDB
    NiPoint3 UFOCameraPos;                // 754 saved position. Name src: OR PDB
    UInt32 iSelectedSpellCastSoundID;                  // 760 form ID. Name src: OR PDB
    TESGameSoundHandle* pSelectedSpellCastSound;               // 764 casting sound. Name src: OR PDB
    TESGameSoundHandle* pMagicFailureSounds[6];            // 768 failed-cast sounds by school. Name src: OR PDB
    BSSimpleList<TESObjectREFR*> DroppedRefList; // 780 Name src: OR PDB. Name src: OR PDB
    NiTMap<UInt32, UInt8> RandomDoorSpaceMap; // 788 last space per door. Name src: OR PDB
    NiPointer<NiPointLight> sp1stPersonLight;   // 798. Name src: OR PDB
    NiPointer<NiPointLight> sp3rdPersonLight;   // 79C. Name src: OR PDB
    SInt32 iNumberActorsInCombat;   // 7A0 Name src: OR PDB. Name src: OR PDB
    float fSkillAdvancementUses[21];               // 7A4 per skill, set by 663C50. Name src: OR PDB
    bool bLoadingFromMainMenu;                   // 7F8. Name src: OR PDB
    bool bInsufficientChargeMessageShown;                   // 7F9 set once the message of 663E80 was shown. Name src: OR PDB
public:
    UInt8 pad7FA[0x7FC - 0x7FA];    // 7FA. Name src: inferred
protected:
    float fDropAngleMod;                   // 7FC. Name src: OR PDB
    float fLastDropAngleMod;                   // 800. Name src: OR PDB
public:
    // GLOBAL PC1.2.1 0x00B3BB18 XB1.2.1 ? PC1.2 0x00B3BB18 PC1.1 0x00AFDECC PC1.0 0x00AE4774 XB1.0 ?. Name src: OR PDB
    static bool bTurnIn;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual CombatController* GetCombatController() { return 0; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool IsInCombat(bool abSittingCheck) { return false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual Actor* GetCombatTarget() { return 0; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void UpdateCombat(float afElapsedTime)
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void StopCombat(Actor* apAttacker)
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D060 XB1.2.1 ? PC1.2 F0x00986320 PC1.1 F0x006E7C40 PC1.0 F0x006E7DA0 XB1.0 ?.
    virtual bool InitiateDialogue(Actor* apTarget, bool bflag, TESTopic* pTopic) { return false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void EndDialogue()
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void OpponentYields(Actor* apOpponent)
    {
    }
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00663920 XB1.2.1 0x824248D8 PC1.2 0x006633D0 PC1.1 0x0064ABC0 PC1.0 0x0064AE30 XB1.0 ?.
    void EnteringMenuMode();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00666890 XB1.2.1 0x82421098 PC1.2 0x00666340 PC1.1 0x0064F130 PC1.0 0x0064F3C0 XB1.0 ?.
    static void PoisonWeapon();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00660E90 XB1.2.1 0x8241C768 PC1.2 0x00660940 PC1.1 0x00649D00 PC1.0 0x00649F70 XB1.0 ?.
    bool IsActorFollowingPlayer(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0066A400 XB1.2.1 0x82359C58 PC1.2 0x00669EB0 PC1.1 0x00653530 PC1.0 0x006537C0 XB1.0 ?.
    void SetBirthSign(BirthSign* apsign);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066D930 XB1.2.1 0x82422B60 PC1.2 0x0066D3F0 PC1.1 0x0065A920 PC1.0 0x0065AB70 XB1.0 ?.
    void UpdateMouseSpring(float afTimeDelta);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0066E0D0 XB1.2.1 0x82423370 PC1.2 0x0066DB90 PC1.1 0x0065B020 PC1.0 0x0065B270 XB1.0 ?.
    bool GetDropPoint(TESBoundObject* apObject, NiPoint3& aPoint, bool abAllowBackupPoint, bool abAdvanceExtraRotate);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00671170 XB1.2.1 0x82421D50 PC1.2 0x00670C30 PC1.1 0x0065B950 PC1.0 0x0065BBA0 XB1.0 ?.
    void HandlePhysicsGrab(float afTimeDelta);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetActorInSneakRange();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetGrabDistance();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetForceActivateRef() { return pForceActivateRef; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetTelekinesisSelected();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MagicShaderHitEffect* GetInventoryWeaponEffect() { return pInventoryWeaponEffect; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    PlayerCharacter::GrabbingType GetGrabType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESQuest* GetActiveQuest() { return pActiveQuest; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065D4C0 XB1.2.1 ? PC1.2 0x0065CF70 PC1.1 0x00649230 PC1.0 0x006494C0 XB1.0 ?.
    TESObjectBOOK* GetSelectedScroll();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetControlsDisabled() { return bControlsDisabled; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetEyeHeight() { return fEyeHeight; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESRegion* GetOccupiedRegion();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Animation* GetInventoryAnimation() { return pInventoryAnimation; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Creature* GetLastRiddenHorse() { return pLastRiddenHorse; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00671600 XB1.2.1 ? PC1.2 0x006710C0 PC1.1 0x0065B930 PC1.0 0x0065BB80 XB1.0 ?.
    static void HandleJailMessage();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065DC00 XB1.2.1 ? PC1.2 0x0065D6B0 PC1.1 0x0064A470 PC1.0 0x0064A6E0 XB1.0 ?.
    static void ForceReload();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00665220 XB1.2.1 ? PC1.2 0x00664CD0 PC1.1 0x00651B00 PC1.0 0x00651D90 XB1.0 ?.
    static void QuestAddedResultFunction();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00665240 XB1.2.1 ? PC1.2 0x00664CF0 PC1.1 0x00651B20 PC1.0 0x00651DB0 XB1.0 ?.
    static void QuestCompletedResultFunction();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00662C10 XB1.2.1 ? PC1.2 0x006626C0 PC1.1 0x0064A410 PC1.0 0x0064A680 XB1.0 ?.
    void AddQueuedEnchantment(TESBoundObject* apObject, ExtraDataList* apExtra);
    bool GetLoadingFromMainMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLoadingFromMainMenu(bool aLoadingFromMainMenu);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESClass* GetClassBasedOn();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetClassBasedOn(TESClass* aClassBasedOn);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInventoryWeaponEffect(MagicShaderHitEffect* aInventoryWeaponEffect);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkMouseSpringAction* GetGrabSpring();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HitCaster* GetHitCaster();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetBowTimer() { return fBowTimer; }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool Is3rdPerson() { return b3rdPerson; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPlayerGreetFlag() { return bGreetingPlayer; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsPlayerResistingArrest() { return bBeingChased; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESRegionSound*>* GetRegionSounds() { return &CurrentRegionSoundList; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetInChargen() { return bChargen; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESQuestStageItem*>* GetQuestLog() { return &listQuestLog; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetSleepingHours() { return iSleepTime; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsSleeping() { return bIsSleeping; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetGrabObject() { return pGrabbedObject; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetShowQuestItems() { return bShowQuestItemsInInventory; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESTopic*>* GetTopicList() { return &listTopics; }
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESGameSound* AudioManager::GetTESGameSoundByID(UInt32 auiID)
{
    TESGameSound* pSound = 0;
    pSoundList->GetAt(auiID, pSound);
    return pSound;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0066B090 XB1.2.1 0x82425810 PC1.2 0x0066AB40 PC1.1 0x00654280 PC1.0 0x00654510 XB1.0 ?.
inline SInt32 PlayerCharacter::GetFame()
{
    return iPCFame;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0066B0A0 XB1.2.1 0x82425808 PC1.2 0x0066AB50 PC1.1 0x00654290 PC1.0 0x00654520 XB1.0 ?.
inline SInt32 PlayerCharacter::GetInfamy()
{
    return iPCInfamy;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0066B0C0 XB1.2.1 0x824257D0 PC1.2 0x0066AB80 PC1.1 0x006542C0 PC1.0 0x00654540 XB1.0 ?.
inline BirthSign* PlayerCharacter::GetBirthSign()
{
    return pBirthSign;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066B0D0 XB1.2.1 0x82425800 PC1.2 0x0066AB90 PC1.1 0x006542D0 PC1.0 0x00654550 XB1.0 ?.
inline void PlayerCharacter::SetAdvanceNumber(SInt32 inumber)
{
    iNumAdvance = inumber;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0066B0E0 XB1.2.1 0x824257F8 PC1.2 0x0066ABA0 PC1.1 0x006542E0 PC1.0 0x00654560 XB1.0 ?.
inline SInt32 PlayerCharacter::GetAdvanceNumber()
{
    return iNumAdvance;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066B0F0 XB1.2.1 0x824257F0 PC1.2 0x0066ABB0 PC1.1 0x006542F0 PC1.0 0x00654570 XB1.0 ?.
inline void PlayerCharacter::SetSkillAdvanceDelayed(ActorValue::Index aeskill)
{
    eskilladvance = aeskill;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0066B100 XB1.2.1 0x824257E8 PC1.2 0x0066ABC0 PC1.1 0x00654300 PC1.0 0x00654580 XB1.0 ?.
inline ActorValue::Index PlayerCharacter::GetSkillAdvanceDelayed()
{
    return (ActorValue::Index)eskilladvance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0066B110 XB1.2.1 0x824257E0 PC1.2 0x0066ABD0 PC1.1 0x00654310 PC1.0 0x00654590 XB1.0 ?.
inline bool PlayerCharacter::GetVampireFed()
{
    return bVampireFed;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066B120 XB1.2.1 0x824257D8 PC1.2 0x0066ABE0 PC1.1 0x00654320 PC1.0 0x006545A0 XB1.0 ?.
#ifdef VIBLIVION_OBSE
namespace OBSEHooks { void VampireFeed(); }
#endif
inline void PlayerCharacter::SetVampireFed(bool ab)
{
#ifdef VIBLIVION_OBSE
    if (ab)
        OBSEHooks::VampireFeed();
#endif
    bVampireFed = ab;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065DE80 XB1.2.1 0x82425938 PC1.2 0x0065D930 PC1.1 0x00648780 PC1.0 0x00648A10 XB1.0 ?.
inline void PlayerCharacter::SetCurrentSpell(MagicItem* apCurrentSpell)
{
    pCurrentSpell = apCurrentSpell;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0066B140 XB1.2.1 0x824257C0 PC1.2 0x0066AC00 PC1.1 0x00654340 PC1.0 0x006545C0 XB1.0 ?.
inline MagicTarget* PlayerCharacter::GetDesiredTarget()
{
    return pDesiredTarget;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065DE90 XB1.2.1 0x82425930 PC1.2 0x0065D940 PC1.1 0x00648790 PC1.0 0x00648A20 XB1.0 ?.
inline void PlayerCharacter::SetDesiredTarget(MagicTarget* apDesiredTarget)
{
    pDesiredTarget = apDesiredTarget;
}

extern NiPoint3 chaseCameraPos;

extern NiPoint3 autoVanityModePos;

extern bool bReleaseTheArrow;
extern float fBowZoomTimer;
extern float fChaseDistance;
extern float fHorseAlpha;
extern float fLooking;
extern float fPlayerCameraAlpha;
extern float fpowerTimer;
extern UInt32 inextAttack;
extern NiAVObject* p1stPersonBip;
extern NiNode* p1stPersonCamera;
extern NiAVObject* p3rdPersonCamera;
extern Actor* pHorseAlpha;

extern float fPCMoveScale;
extern float fPCTurnScale;

// Name src: inferred.
// FUNCTION PC1.2.1 0x0065D650 XB1.2.1 ? PC1.2 0x0065D100 PC1.1 0x00649630 PC1.0 0x006498A0 XB1.0 ?.
UInt8 GetVanityMode();
// Name src: inferred.
// FUNCTION PC1.2.1 0x00662ED0 XB1.2.1 ? PC1.2 0x00662980 PC1.1 0x0064A480 PC1.0 0x0064A6F0 XB1.0 ?.
void ResetGameCallback();

#endif
