// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/ControlsMenu.cpp).
#include <mbstring.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/GamepadUI.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/MenuShortcuts.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/ControlsMenu.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/HUDSubtitleMenu.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#ifdef XENON
#include "Oblivion/Misc/XGamerProfile.h"
#include "Oblivion/Misc/XNotifyListener.h"
#endif
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/BSString.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectREFR.h"
#include "Types.h"
#include <windows.h>
#include "TESShared/MenuGameSettings.h"
#ifdef VIBLIVION_SDL
#include "Port/Platform.h"
#include "TESShared/FileIO/FileFinder.h"
#include <math.h>
#endif
extern SettingT<GameSettingCollection> sNo;
#ifndef XENON
#ifdef VIBLIVION
static const int kBindingRows = USERACTIONS_TOTAL_CONTROLS + MenuShortcuts::Count;
#else
static const int kBindingRows = USERACTIONS_TOTAL_CONTROLS;
#endif
#endif
#ifdef VIBLIVION_SDL
static bool IsBindingCell(SInt32 id)
{
    return (id >= ControlsMenu::CELL_KEYS && id < ControlsMenu::CELL_KEYS + kBindingRows) ||
           (id >= ControlsMenu::CELL_PAD && id < ControlsMenu::CELL_PAD + kBindingRows) ||
           (id >= ControlsMenu::CELL_JOY && id < ControlsMenu::CELL_JOY + kBindingRows);
}

// A UI mod's loose controls_menu.xml is up: the retail per-device pages run on it instead of the built-in table.
static bool s_bModLayout;
static const SInt32 kiPadStart = 7;
// The built-in first page's stick look slider and its marker (horiz_floating_scroll's user6).
enum { PAD_SLIDER_ID = 99, PAD_SLIDER_MARKER_ID = 100 };
// The built-in page-1 "Swap Look Axes" button (id outside the 1..13 binding slot range).
enum { SWAP_LOOK_ID = 200 };
extern SettingT<INISettingCollection> fJoystickLookSensitivity;
#endif
extern SettingT<GameSettingCollection> sNoDevice;

// FUNCTION PC1.2.1 0x00587520 XB1.2.1 0x822E7988 PC1.2 0x005874F0 PC1.1 0x0057A950 PC1.0 0x0057AB20 XB1.0 ?.
// FUNCTION PC1.2.1 0x005874A0 XB1.2.1 ? PC1.2 0x00587470 PC1.1 0x0057A8F0 PC1.0 0x0057AAC0 XB1.0 ?.
ControlsMenu::ControlsMenu()
{
    memset(pTiles, 0, sizeof(pTiles));
    memset(nControlValues, 0, sizeof(nControlValues));
    eCurrentDevice = DEVICE_NONE;
    bUpdate = 0;
    pActive = 0;
    bSuppress = 0;
#ifdef VIBLIVION_SDL
    pSwapLook = 0;
#endif
}

#ifndef XENON
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059B6E0 XB1.2.1 - PC1.2 0x0059B600 PC1.1 0x0058E1A0 PC1.0 0x0058E3A0 XB1.0 -.
void ControlsMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (GetIndex(aiID) == eSensitivityMarker)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        int v = pim->GetCursorX();
        float fmarker = ((float)v - pTiles[4]->GetRealX()) / apTarget->GetFloat(Tile::eUser8);
        apTarget->Set(Tile::eUser9, -1000000000.0f);
        apTarget->Set(Tile::eUser9, (float)(int)fmarker);
        apTarget->Set(Tile::eUser9, 0.0f);
    }
#ifdef VIBLIVION_SDL
    else if (aiID == PAD_SLIDER_MARKER_ID && !s_bModLayout)   // dragged as the mouse slider's marker
    {
        Tile* pSlider = Tile::SearchForTileByID(pMenu, PAD_SLIDER_ID);
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        if (pSlider)
        {
            float fmarker = ((float)pim->GetCursorX() - pSlider->GetRealX()) / apTarget->GetFloat(Tile::eUser8);
            apTarget->Set(Tile::eUser9, -1000000000.0f);
            apTarget->Set(Tile::eUser9, (float)(int)fmarker);
            apTarget->Set(Tile::eUser9, 0.0f);
        }
    }
#endif
    else if (GetIndex(aiID) == eVerticalScrollMarker)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        int v = pim->GetCursorY();
        float fmarker = ((float)v - pTiles[1]->GetRealY()) / apTarget->GetFloat(Tile::eUser8);
        apTarget->Set(Tile::eUser9, -1000000000.0f);
        apTarget->Set(Tile::eUser9, (float)(int)fmarker);
        apTarget->Set(Tile::eUser9, 0.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059B850 XB1.2.1 - PC1.2 0x0059B770 PC1.1 0x0058E300 PC1.0 0x0058E500 XB1.0 -.
void ControlsMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    if ((SInt32)aiID > 13)
    {
        SInt32 scroll = (SInt32)InterfaceManager::Instance(false, true)->GetMouseWheel() / 120;
        pTiles[2]->Set(Tile::eUser9, (float)-scroll);
        pTiles[2]->Set(Tile::eUser9, 0.0f);
    }
}

#endif

// Control settings.
// GLOBAL PC1.2.1 0x00B14EC8 XB1.2.1 ? PC1.2 0x00B14EC8 PC1.1 0x00AFDF30 PC1.0 0x00AE47D0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iJoystickMoveFrontBack;
// GLOBAL PC1.2.1 0x00B14ED0 XB1.2.1 ? PC1.2 0x00B14ED0 PC1.1 0x00AFDF54 PC1.0 0x00AE47FC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iJoystickMoveLeftRight;
// GLOBAL PC1.2.1 0x00B14ED8 XB1.2.1 ? PC1.2 0x00B14ED8 PC1.1 0x00AFDED4 PC1.0 0x00AE477C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iJoystickLookUpDown;
// GLOBAL PC1.2.1 0x00B14EE0 XB1.2.1 ? PC1.2 0x00B14EE0 PC1.1 0x00AFDF94 PC1.0 0x00AE483C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iJoystickLookLeftRight;
// GLOBAL PC1.2.1 0x00B14EE8 XB1.2.1 ? PC1.2 0x00B14EE8 PC1.1 0x00AFDFA4 PC1.0 0x00AE484C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fMouseSensitivity;
// GLOBAL PC1.2.1 0x00B14F38 XB1.2.1 ? PC1.2 0x00B14F38 PC1.1 0x00AFDF9C PC1.0 0x00AE4844 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bInvertYValues;
#ifdef VIBLIVION_SDL
extern SettingT<INISettingCollection> bSwapJoystickLookAxes;   // defined in PlayerCharacter.cpp under the same guard
#endif
// GLOBAL PC1.2.1 0x00B38EF0 XB1.2.1 ? PC1.2 0x00B38EF0 PC1.1 0x00AF8844 PC1.0 0x00ADF8B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sConfirmReset1;
// GLOBAL PC1.2.1 0x00B38EF8 XB1.2.1 ? PC1.2 0x00B38EF8 PC1.1 0x00AF85CC PC1.0 0x00ADF240 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sConfirmReset2;
extern SettingT<GameSettingCollection> sYes;


#ifndef XENON
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059C5E0 XB1.2.1 - PC1.2 0x0059C500 PC1.1 0x0058EFF0 PC1.0 0x0058F1F0 XB1.0 -.
void ControlsMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (pActive)
        return;
#ifdef VIBLIVION_SDL
    // Raw-joystick look-axis swap toggle (SWAP_LOOK_ID, outside 1..13 slot range to avoid AttachTileByID collision).
    if (aiID == SWAP_LOOK_ID && !s_bModLayout)
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_NEXT_PREVIOUS);
        bSwapJoystickLookAxes.uValue.b = !bSwapJoystickLookAxes.uValue.b;
        SetOnOffText(apTarget, bSwapJoystickLookAxes);
        return;
    }
    if (aiID > 0xD && !s_bModLayout)
    {
        if (IsBindingCell(aiID) && !bSuppress)
            BeginBinding(apTarget);
        return;
    }
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (aiID > 0 && aiID <= 0xD)
#endif
    switch (aiID)
    {
    case 1:
        if (this->pMenu->GetFloat(Tile::eUser0) == 2.0f)
            pMenu->Set(Tile::eUser0, 1.0f);
        else
        {
#ifdef VIBLIVION_SDL  // retail's ends on a curve: the default sits near the middle, not low on a line
            fMouseSensitivity.uValue.f = 0.0005f * powf(20.0f, pTiles[4]->GetFloat(Tile::eUser7) / 100.0f);
#else
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            fMouseSensitivity.uValue.f = pTiles[4]->GetFloat(Tile::eUser7) * 0.000095f + 0.0005f;
#else
            fMouseSensitivity.uValue.f = pTiles[4]->GetFloat(Tile::eUser7) / 100.0 * 0.0095f + 0.0005f;
#endif
#endif
#ifdef VIBLIVION_SDL  // the stick's slider: a quarter to four times the default, the default mid-way
            if (Tile* pPadSlider = s_bModLayout ? 0 : Tile::SearchForTileByID(pMenu, PAD_SLIDER_ID))
                fJoystickLookSensitivity.uValue.f = 0.002f * powf(4.0f, (pPadSlider->GetFloat(Tile::eUser7) - 50.0f) / 50.0f);
#endif
            appMain->GetControls()->SaveControls();
#ifdef VIBLIVION_SDL
            HUDInfoMenu::UpdateActivateButton(0);   // the activate prompt's pad glyph
#endif
            Close();
            OptionsMenu::Show();
        }
        break;
    case 10:
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        BSStringT<char> strconfirm;
#ifdef VIBLIVION_SDL  // one table for every device: they all reset
        char tmp[96];
        if (!s_bModLayout)
            _snprintf(tmp, sizeof(tmp) - 1, "%s / %s / %s", *psDevice[DEVICE_KEYBOARD], *psDevice[DEVICE_MOUSE], *psDevice[DEVICE_JOYSTICK]);
        else
            strncpy(tmp, psDevice[eCurrentDevice] ? *psDevice[eCurrentDevice] : "", sizeof(tmp) - 1);
        tmp[sizeof(tmp) - 1] = 0;
#else
        char tmp[16];
        const char** entry = psDevice[eCurrentDevice];
        strcpy(tmp, entry ? *entry : 0);
#endif
        _mbsupr((unsigned char*)tmp);
        strconfirm.SPrintF("%s %s %s?", sConfirmReset1.String(), tmp, sConfirmReset2.String());
        Interface::CreateMessageMenu(strconfirm.m_data, ConfirmResetToDefaults, 1, sNo.String(), sYes.String(), 0);
        break;
    }
    case 12:
    case 13:
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        if (GetIndex(aiID) == eDeviceLeft ? GetPrevActiveDevice() : GetNextActiveDevice())
            bUpdate = 1;
        else
        {
            Close();
            OptionsMenu::Show();
        }
        break;
    }
    case 9:
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        this->pMenu->Set(Tile::eUser0, 2.0f);
#ifdef VIBLIVION_SDL
        if (Controls::PadUI() && !s_bModLayout)
            FocusCell(GetCell((SInt32)pTiles[eVerticalScrollBar]->GetFloat(Tile::eUser7), 0));
#endif
        break;
    case 8:
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_NEXT_PREVIOUS);
        iJoystickMoveFrontBack.uValue.i ^= iJoystickLookUpDown.uValue.i;
        iJoystickLookUpDown.uValue.i ^= iJoystickMoveFrontBack.uValue.i;
        iJoystickMoveFrontBack.uValue.i ^= iJoystickLookUpDown.uValue.i;
        iJoystickMoveLeftRight.uValue.i ^= iJoystickLookLeftRight.uValue.i;
        iJoystickLookLeftRight.uValue.i ^= iJoystickMoveLeftRight.uValue.i;
        iJoystickMoveLeftRight.uValue.i ^= iJoystickLookLeftRight.uValue.i;
        this->bUpdate = 1;
#ifdef VIBLIVION_SDL
        if (!s_bModLayout)
        {
            // On = swapped: the swap only exchanges the two settings, so any move-left/right
            // binding other than the default means swapped. Our text would overwrite a mod
            // layout's own caption for this button.
            const bool bSwapped = iJoystickMoveLeftRight.uValue.i != 1;
            SetOnOffText(apTarget, bSwapped);
        }
#endif
        break;
    }
    case 7:
        InterfaceManager::PlayMenuSound(MENU_SOUND_NEXT_PREVIOUS);
        bInvertYValues.uValue.b = !bInvertYValues.uValue.b;
        SetOnOffText(apTarget, bInvertYValues);
        break;
    }
    // Option toggles are handled above/early-return; only control-mapping rows become active.
    if ((SInt32)aiID > 0xD && !bSuppress)
        MakeActiveTile(apTarget);
}

#ifdef VIBLIVION_SDL
bool ControlsMenu::DoGamepad(Interface::enumGamepadButtons aeButton, float afValue)
{
    if (!Interface::IsTopMenuID((Interface::enumMenus)0x3FD))
        return false;
    if (pActive)
    {
        bool bKeysWait = s_bModLayout ? eCurrentDevice != DEVICE_JOYSTICK : pActive->GetFloat(Tile::eID) < CELL_PAD;
        if (bKeysWait && aeButton == Interface::eButtonB)
            bUpdate = 1;   // a key or mouse wait: B gives up
        return aeButton != Interface::eButtonNone;   // a pad wait: the press is the new binding
    }
    bool bTable = pMenu->GetFloat(Tile::eUser0) == 2.0f;
    if (aeButton == Interface::eButtonB)
    {
        DoClick(1, pTiles[eReturnButton]);
        if (bTable && !s_bModLayout)   // off the hidden table; the next d-pad press picks a tile on the first page
            InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(0, 0xFDD, 0);
        return true;
    }
    if (aeButton == Interface::eButtonY && bTable)
    {
        DoClick(10, pTiles[eDefaults]);
        return true;
    }
    if (s_bModLayout)   // the retail pages take B and Y only
        return false;
    if (!bTable)
    {
        if (aeButton == Interface::eButtonX)
        {
            DoClick(9, pTiles[eMore]);
            return true;
        }
        return false;
    }
    Tile* pFocus = InterfaceManager::Instance(false, true)->GetCurrentFocusTarget();
    SInt32 iID = pFocus && pFocus->GetMenu() == this ? (SInt32)pFocus->GetFloat(Tile::eID) : 0;
    bool bCell = IsBindingCell(iID);
    if (aeButton == Interface::eButtonX)
    {
        if (bCell)
            ClearBinding(pFocus);
        return true;
    }
    SInt32 iTop = (SInt32)pTiles[eVerticalScrollBar]->GetFloat(Tile::eUser7);
    SInt32 iPage = (SInt32)pTiles[eVerticalScrollBar]->GetFloat(Tile::eUser8);
    SInt32 iStep;
    switch (aeButton)
    {
    case Interface::eButtonDPadUp:
        iStep = -1;
        break;
    case Interface::eButtonDPadDown:
        iStep = 1;
        break;
    case Interface::eButtonLB:
        iStep = -iPage;
        break;
    case Interface::eButtonRB:
        iStep = iPage;
        break;
    case Interface::eButtonDPadLeft:
    case Interface::eButtonDPadRight:
        iStep = 0;
        break;
    default:
        return false;
    }
    if (!bCell)   // nothing in the table focused: its top row showing
    {
        FocusCell(GetCell(iTop, 0));
        return true;
    }
    SInt32 iCol = iID >= CELL_JOY ? 2 : (iID >= CELL_PAD ? 1 : 0);   // the column of the focused cell
    SInt32 iRow = (SInt32)pFocus->GetParent()->GetFloat(Tile::eUser0);
    Tile* pNext;
    if (!iStep)
        pNext = GetCell(iRow, aeButton == Interface::eButtonDPadRight ? iCol + 1 : iCol - 1);
    else
    {
        SInt32 iRows = (SInt32)pTiles[eListRect]->GetFloat(Tile::eChildCount);
        SInt32 iTo = iRow + iStep;
        if (iTo < 0)
            iTo = 0;
        if (iTo > iRows - 1)
            iTo = iRows - 1;
        pNext = GetCell(iTo, iCol);
    }
    if (pNext && pNext != pFocus && pNext->GetFloat(Tile::eTarget) == 2.0f)
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
        FocusCell(pNext);
    }
    return true;
}
#endif
#endif

#if defined(XENON) || defined(VIBLIVION_SDL)
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A750B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> fXenonHorizLookSpeed("fXenonHorizLookSpeed:Controls", 1500.0f);
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A750B8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> fXenonVertLookSpeed("fXenonVertLookSpeed:Controls", 1200.0f);
// Name src: inferred
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF115D PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
#ifdef XENON
bool g_bXenonVibration;
#else
bool g_bXenonVibration = true;   // no profile to load it from
#endif
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A73EC8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
extern SettingT<GameSettingCollection> sXBox360Controller;
#endif
#ifdef XENON

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82303828 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool ControlsMenu::DoGamepad(Interface::enumGamepadButtons aeButton, float afValue)
{
    if (!Interface::IsTopMenuID((Interface::enumMenus)0x3FD))
        return false;
    if (pActive)
        return true;
    if (aeButton == Interface::eButtonB)
    {
        if (pMenu->GetFloat(Tile::eUser2) == 1.0f)
        {
            float fVert = pTiles[4]->GetFloat(Tile::eUser7) * 18.0f + 200.0f;
            float fHoriz = pTiles[6]->GetFloat(Tile::eUser7) * 18.0f + 200.0f;
            if (fXenonVertLookSpeed.uValue.f != fVert || fXenonHorizLookSpeed.uValue.f != fHoriz)
                XGamerProfile::Instance()->bSettingsChanged = true;
            fXenonVertLookSpeed.uValue.f = fVert;
            fXenonHorizLookSpeed.uValue.f = fHoriz;
            HUDInfoMenu::UpdateActivateButton(0);
            Close();
            OptionsMenu::Show();
            return true;
        }
        pMenu->Set(Tile::eUser2, 1.0f);
        return false;
    }
    if (aeButton == Interface::eButtonY)
    {
        if (pMenu->GetFloat(Tile::eUser2) == 2.0f)
        {
            InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
            BSStringT<char> strconfirm;
            strconfirm.SPrintF("%s %s %s?", sConfirmReset1.String(), sXBox360Controller.String(), sConfirmReset2.String());
            Interface::CreateMessageMenu(strconfirm.m_data, ConfirmResetToDefaults, 1, sNo.String(), sYes.String(), 0);
            return true;
        }
        return false;
    }
    if (aeButton == Interface::eButtonX)
    {
        if (pMenu->GetFloat(Tile::eUser2) == 1.0f)
            pMenu->Set(Tile::eUser2, 2.0f);
        return false;
    }
    if (aeButton == Interface::eButtonA)
    {
        Tile* pFocus = InterfaceManager::Instance(false, false)->pMouseOverTarget;
        if (pFocus && pFocus->GetFloat(Tile::eID) > 10.0f)
        {
            MakeActiveTile(pFocus);
            appMain->GetControls()->ClearMenuButton(Interface::eButtonA);
            return true;
        }
        if (pFocus == pTiles[8])
        {
            InterfaceManager::PlayMenuSound(MENU_SOUND_NEXT_PREVIOUS);
            bInvertYValues.uValue.b = !bInvertYValues.uValue.b;
            if (pFocus)
                SetOnOffText(pFocus, bInvertYValues.uValue.b);
            XGamerProfile::Instance()->bSettingsChanged = true;
        }
        else if (pFocus == pTiles[9])
        {
            InterfaceManager::PlayMenuSound(MENU_SOUND_NEXT_PREVIOUS);
            g_bXenonVibration = !g_bXenonVibration;
            if (pFocus)
                SetOnOffText(pFocus, g_bXenonVibration);
            XGamerProfile::Instance()->bSettingsChanged = true;
        }
    }
    return false;
}
#endif

// Key, mouse button and joystick names.
// GLOBAL PC1.2.1 0x00B38EB0 XB1.2.1 ? PC1.2 0x00B38EB0 PC1.1 0x00AF7D8C PC1.0 0x00ADF460 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sButton;
// GLOBAL PC1.2.1 0x00B38EB8 XB1.2.1 ? PC1.2 0x00B38EB8 PC1.1 0x00AF880C PC1.0 0x00ADF870 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sLook;
// GLOBAL PC1.2.1 0x00B38EC0 XB1.2.1 ? PC1.2 0x00B38EC0 PC1.1 0x00AF8774 PC1.0 0x00ADE790 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMove;
// GLOBAL PC1.2.1 0x00B38ED0 XB1.2.1 ? PC1.2 0x00B38ED0 PC1.1 0x00AF8678 PC1.0 0x00ADF720 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sKeyLocked;
// Time the next joystick hat input is accepted.
// GLOBAL PC1.2.1 0x00B3B28C XB1.2.1 ? PC1.2 0x00B3B28C PC1.1 0x00AFBD18 PC1.0 0x00AE2770 XB1.0 ?. Name src: inferred
UInt32 g_uiNextJoystickBindTime;

#ifndef XENON
// Both layouts follow the active menu controller. Its buttons are available
// through XInput even when a legacy INI disables joystick polling for gameplay.
struct BindingPad
{
    Controls* controls;
    SInt32 index;
    bool controller;

    explicit BindingPad(Controls* input) : controls(input), index(0), controller(false)
    {
#ifdef VIBLIVION_SDL
        controller = input->bPadConnected;
        if (controller)
            index = port::InputXPadJoystick(input->uiActivePad);
#endif
    }

    SInt32 ButtonCount() const
    {
        if (controller)
            return 12;
        return index < controls->GetJoystickCount() ? controls->GetButtonCount(index) : 0;
    }

    bool Pressed(SInt32 button) const
    {
#ifdef VIBLIVION_SDL
        if (controller)
            return (controls->GetPadButtonState(GamepadUI::PadButton((UInt8)button)) & 0x10) != 0;
#endif
        return controls->GetJoystickButton(index, button, TF_PRESSED) != 0;
    }

    SInt32 HatCount() const { return index < controls->GetJoystickCount() ? controls->GetHatCount(index) : 0; }
};

static void BindingLocked(bool& update)
{
    update = true;
    Interface::CreateMessageMenu(sKeyLocked.String(), 0, 1, sOk.String(), 0);
}

// The last rows are menu-only modifiers. Never index the gameplay arrays with their row IDs.
static MenuShortcuts::Action ShortcutForRow(int row)
{
    return (MenuShortcuts::Action)(row - USERACTIONS_TOTAL_CONTROLS);
}

static const char* BindingLabel(int row)
{
    if (row >= USERACTIONS_TOTAL_CONTROLS)
        return MenuShortcuts::Label(ShortcutForRow(row));
    return psUserActions[row] ? *psUserActions[row] : 0;
}

static UInt8 GetBinding(int row, DEVICE device)
{
    if (row < 0 || row >= kBindingRows)
        return 0xFF;
    if (row >= USERACTIONS_TOTAL_CONTROLS)
        return MenuShortcuts::Get(ShortcutForRow(row), device);
    return appMain->GetControls()->GetControl((USERACTIONS)row, device);
}

static bool SetBinding(int row, DEVICE device, UInt8 button)
{
    if (row < 0 || row >= kBindingRows)
        return false;
    if (row >= USERACTIONS_TOTAL_CONTROLS)
        return MenuShortcuts::Set(appMain->GetControls(), ShortcutForRow(row), device, button);
    if (button != 0xFF)
        return appMain->GetControls()->SetControl((USERACTIONS)row, device, button);
    appMain->GetControls()->SetActionMapping((USERACTIONS)row, device, button);
    return true;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059BD80 XB1.2.1 0x823030F8 PC1.2 0x0059BCA0 PC1.1 0x0058E810 PC1.0 0x0058EA10 XB1.0 ?.
void ControlsMenu::DoIdle()
{
#ifdef XENON
    if (Interface::GetTopMenuID() == 0x3FD)
    {
        if (bUpdate)
        {
            for (NiTListIterator node = pTiles[2]->xChildren.GetHeadPos(); node;)
            {
                Tile* pchild = pTiles[2]->xChildren.GetNext(node);
                USERACTIONS eaction = (USERACTIONS)((SInt32)pchild->GetFloat(Tile::eID) - 0xB);
                pchild->Set(0xFB1, Controls::cPadControlMap[eaction][0] - 6);
                pchild->Set(Tile::eTarget, 2.0f);
                pchild->Set(Tile::eRed, 117.0f);
                pchild->Set(Tile::eGreen, 59.0f);
                pchild->Set(Tile::eBlue, 33.0f);
            }
            if (pActive)
            {
                pTiles[0]->Set(Tile::eUser3, fSaveValue[0]);
                pTiles[0]->Set(Tile::eUser4, fSaveValue[1]);
                pMenu->Set(Tile::eUser1, 2.0f);
                pActive = 0;
            }
            bUpdate = 0;
        }
        if (pActive)
        {
            pActive->Set(Tile::eMouseOver, 1.0f);
            USERACTIONS eaction = (USERACTIONS)((SInt32)pActive->GetFloat(Tile::eID) - 0xB);
            Controls* pControls = appMain->GetControls();
            for (SInt32 nButton = 0; nButton < XInputManager::NUM_BUTTONS; nButton++)
            {
                if (pControls->GetPadButtonState(nButton) & 0x10)
                {
                    bUpdate = pControls->SetControl(eaction, nButton);
                    InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
                    if (bUpdate)
                        XGamerProfile::Instance()->bSettingsChanged = true;
                    else
                        Interface::CreateMessageMenu(sKeyLocked.String(), 0, 1, sOk.String(), 0);
                    break;
                }
            }
        }
    }
    XNotifyListener* pListener = XNotifyListener::Instance();
    bool bClose = pListener->bSaveDeviceChanged;
    pListener->bSaveDeviceChanged = false;
    if (bClose)
    {
        Close();
        OptionsMenu::Show();
    }
#else
#ifdef VIBLIVION_SDL
    if (!s_bModLayout)
    {
        IdleBindings();
        return;
    }
#endif
    const BindingPad pad(appMain->GetControls());
    if (bUpdate)
    {
        const char** control = psDevice[eCurrentDevice];
        pMenu->Set(Tile::eUser5, control ? *control : 0);
        for (NiTListIterator node = pTiles[3]->xChildren.GetHeadPos(); node;)
        {
            Tile* pchild = pTiles[3]->xChildren.GetNext(node);
            SInt32 eaction = (SInt32)pchild->GetFloat(Tile::eID) - 0xE;
            UInt8 ucControl = GetBinding(eaction, eCurrentDevice);
            BSStringT<char> strControl;
            if (ucControl == 0xFF)
                strControl.Set("--", 0);
            else if (eCurrentDevice == DEVICE_KEYBOARD && eaction >= USERACTIONS_TOTAL_CONTROLS && MenuShortcuts::ModifierName(ucControl))
                strControl.Set(MenuShortcuts::ModifierName(ucControl), 0);
            else if (eCurrentDevice == DEVICE_KEYBOARD && ucControl < 0xEE && psKeyboard[ucControl])
                strControl.SPrintF("%s", psKeyboard[ucControl]->uValue.str);
            else if (eCurrentDevice == DEVICE_MOUSE && ucControl < 9 && psMouse[ucControl])
                strControl.SPrintF("%s", psMouse[ucControl]->uValue.str);
            else if (eCurrentDevice == DEVICE_JOYSTICK)
            {
#ifdef VIBLIVION_SDL  // an Xbox-layout pad names its buttons (Port/SDL/InputSDL.cpp order)
                static const char* const kapPadButton[12] = { "A", "B", "X", "Y", "LB", "RB", "Back", "Start", "LS", "RS", "LT", "RT" };
                if (pad.controller && ucControl < 12)
                    strControl.Set(kapPadButton[ucControl], 0);
                else
#endif
                if (ucControl < pad.ButtonCount())
                    strControl.SPrintF("%s %d", sButton.String(), ucControl + 1);
                else if (ucControl >= 0x20 && ucControl < 0x28 && psJoystick[ucControl - 0x20])
                    strControl.SPrintF("%s", psJoystick[ucControl - 0x20]->uValue.str);
                else
                    strControl.Set("--", 0);
            }
            else
                strControl.SPrintF("%d", ucControl);
            pchild->Set(Tile::eUser3, strControl.m_data);
            pchild->Set(Tile::eTarget, 2.0f);
            pchild->Set(Tile::eRed, 117.0f);
            pchild->Set(Tile::eGreen, 59.0f);
            pchild->Set(Tile::eBlue, 33.0f);
        }
        if (iJoystickMoveLeftRight.uValue.i== 1)
        {
            this->pMenu->Set(Tile::eUser2, sMove.String());
            pMenu->Set(Tile::eUser3, sLook.String());
        }
        else
        {
            pMenu->Set(Tile::eUser2, sLook.String());
            pMenu->Set(Tile::eUser3, sMove.String());
        }
        if (pActive)
        {
            pTiles[11]->Set(Tile::eTarget, 2.0f);
            pTiles[12]->Set(Tile::eTarget, 2.0f);
            ((Tile*)this->pActive)->Set(Tile::eMouseOver, 0.0f);
            pTiles[1]->Set(Tile::eUser3, fSaveValue[0]);
            pTiles[1]->Set(Tile::eUser4, fSaveValue[1]);
            pMenu->Set(Tile::eUser4, 2.0f);
            this->pActive = 0;
        }
        this->bUpdate = 0;
    }
    if (appMain->GetControls()->GetMouseButton(0, 2))
        bSuppress = 0;
    if (!this->pActive)
        return;
    ((Tile*)this->pActive)->Set(Tile::eMouseOver, 1.0f);
    SInt32 eaction = (SInt32)pActive->GetFloat(Tile::eID) - 0xE;
    switch (eCurrentDevice)
    {
    case DEVICE_JOYSTICK:
    {
#ifdef VIBLIVION_SDL
        if (pad.controller && pad.Pressed(kiPadStart))
        {
            bUpdate = 1;
            InterfaceManager::PlayMenuSound(MENU_SOUND_CANCEL);
            return;
        }
#endif
        for (SInt32 nButton = 0; !this->bUpdate && nButton < pad.ButtonCount(); nButton++)
        {
#ifdef VIBLIVION_SDL  // not the pad press that picked the row
            if (pad.Pressed(nButton) && GetTickCount() >= g_uiNextJoystickBindTime)
#else
            if (pad.Pressed(nButton))
#endif
            {
                this->bUpdate = SetBinding(eaction, DEVICE_JOYSTICK, nButton);
                InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
            }
        }
        for (SInt32 nDIKey = 0; !this->bUpdate && nDIKey < pad.HatCount(); nDIKey++)
        {
            SInt32 nHat = appMain->GetControls()->GetJoystickHat(pad.index, nDIKey);
            this->bUpdate = (nHat != -1 && GetTickCount() >= g_uiNextJoystickBindTime && SetBinding(eaction, DEVICE_JOYSTICK, nHat)) ? 1 : 0;
            InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
            if (this->bUpdate)
                g_uiNextJoystickBindTime = GetTickCount() + 100;
        }
        if (!appMain->GetControls()->GetUserAction(UACTN_OPTIONSMENU, TF_PRESSED))
            return;
        this->bUpdate = 1;
        SetBinding(eaction, DEVICE_JOYSTICK, 0xFF);
        InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
        return;
    }
    case DEVICE_MOUSE:
    {
        SInt32 nButton = 0;
        for (; !this->bUpdate && nButton < appMain->GetControls()->GetMouseButtonCount(); nButton++)
        {
            if (appMain->GetControls()->GetMouseButton(nButton, 1))
            {
                InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
                this->bUpdate = SetBinding(eaction, DEVICE_MOUSE, nButton);
                if (!bUpdate)
                    BindingLocked(bUpdate);
            }
        }
        if (appMain->GetControls()->GetUserAction(UACTN_OPTIONSMENU, TF_PRESSED))
        {
            this->bUpdate = 1;
            SetBinding(eaction, DEVICE_MOUSE, 0xFF);
            InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
        }
        if (this->bUpdate && nButton == 1)
            this->bSuppress = 1;
        return;
    }
    case DEVICE_KEYBOARD:
    {
        for (SInt32 ucControl = 0; !(ucControl & 0x100); ucControl++)
        {
            if (appMain->GetControls()->GetKeyboardButton(ucControl, 1))
            {
                this->bUpdate = (ucControl == 1 || SetBinding(eaction, DEVICE_KEYBOARD, ucControl)) ? 1 : 0;
                InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
                if (!this->bUpdate)
                    BindingLocked(bUpdate);
                return;
            }
        }
        return;
    }
    }
#endif
}


// Name src: inferred.
// FUNCTION PC1.2.1 0x0059B670 XB1.2.1 ? PC1.2 0x0059B590 PC1.1 0x0058E110 PC1.0 0x0058E310 XB1.0 ?.
UInt32 ControlsMenu::IsRemappableControl(UInt32 auiControl)
{
    if (auiControl == 0 || auiControl == 1 || auiControl == 2 || auiControl == 3 || auiControl == 4
        || auiControl == 5 || auiControl == 6 || auiControl == 7 || auiControl == 8 || auiControl == 9
        || auiControl == 10 || auiControl == 11 || auiControl == 12 || auiControl == 13 || auiControl == 14
        || auiControl == 15 || auiControl == 16 || auiControl == 26 || auiControl == 27 || auiControl == 28)
        return 1;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059B8C0 XB1.2.1 ? PC1.2 0x0059B7E0 PC1.1 0x0058E360 PC1.0 0x0058E560 XB1.0 ?.
void ControlsMenu::ConfirmResetToDefaults()
{
    if (Interface::GetMessageMenuResult() == 2)
    {
        Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eControlsMenu);
        ControlsMenu* pMenu = dynamic_cast<ControlsMenu*>(pTile ? pTile->GetMenu() : 0);
        if (pMenu)
        {
#ifdef VIBLIVION_SDL
            appMain->GetControls()->ResetControlMap(s_bModLayout ? (SInt32)pMenu->eCurrentDevice : 3);   // the table: every device
#else
            appMain->GetControls()->ResetControlMap(pMenu->eCurrentDevice);
#endif
            pMenu->bUpdate = 1;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059B9E0 XB1.2.1 0x82303CC8 PC1.2 0x0059B900 PC1.1 0x0058E480 PC1.0 0x0058E680 XB1.0 ?.
void ControlsMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eControlsMenu);
    if (pTile)
    {
        ControlsMenu* pMenu = dynamic_cast<ControlsMenu*>(pTile->GetMenu());
        if (pMenu)
        {
            pTile->Set(0x1772, 2.0f);
            pMenu->StartFadeOut();
        }
    }
}

// Whether the input device of a control scheme exists.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline UInt32 IsSchemeAvailable(Controls* apInput, SInt32 aiScheme)
{
    switch (aiScheme)
    {
#ifdef VIBLIVION_SDL
    case 0:
    case 1:
        return 1;   // SDL always has a keyboard and mouse
#else
    case 0:
        return apInput->pKeyboardDevice != 0;
    case 1:
        return apInput->pMouseDevice != 0;
#endif
    case 2:
#ifdef VIBLIVION_SDL
        if (apInput->bPadConnected)
            return 1;
#endif
        return apInput->GetJoystickCount();
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059B920 XB1.2.1 ? PC1.2 0x0059B840 PC1.1 0x0058E3C0 PC1.0 0x0058E5C0 XB1.0 ?.
bool ControlsMenu::GetNextActiveDevice()
{
    UInt8 ucTries = 3;
    do
    {
        ++eCurrentDevice;
        if (IsSchemeAvailable(appMain->GetControls(), this->eCurrentDevice))
            break;
    } while (--ucTries);
    return ucTries > 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059B980 XB1.2.1 ? PC1.2 0x0059B8A0 PC1.1 0x0058E420 PC1.0 0x0058E620 XB1.0 ?.
bool ControlsMenu::GetPrevActiveDevice()
{
    UInt8 ucTries = 3;
    do
    {
        --eCurrentDevice;
        if (IsSchemeAvailable(appMain->GetControls(), this->eCurrentDevice))
            break;
    } while (--ucTries);
    return ucTries > 0;
}

// GLOBAL PC1.2.1 0x00B38EE0 XB1.2.1 ? PC1.2 0x00B38EE0 PC1.1 0x00AF84B0 PC1.0 0x00ADF568 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sInstructions1;
// GLOBAL PC1.2.1 0x00B38EE8 XB1.2.1 ? PC1.2 0x00B38EE8 PC1.1 0x00AF7E24 PC1.0 0x00ADEE98 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sInstructions2;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059C3F0 XB1.2.1 0x823034B0 PC1.2 0x0059C310 PC1.1 0x0058EE30 PC1.0 0x0058F030 XB1.0 ?.
void ControlsMenu::MakeActiveTile(Tile* apSelectedTile)
{
    if (!apSelectedTile)
        return;
#ifdef XENON // no device arrows; the instructions always name the Xbox 360 controller
    NiTListItem<Tile*>* node = pTiles[2]->xChildren.m_pkHead;
    while (node)
    {
        Tile*& rpChild = node->m_element;
        node = node->m_pkNext;
        Tile* pchild = rpChild;
        if (pchild && pchild != apSelectedTile)
        {
            pchild->Set(Tile::eTarget, 1.0f);
            pchild->Set(Tile::eRed, 128.0f);
            pchild->Set(Tile::eGreen, 128.0f);
            pchild->Set(Tile::eBlue, 128.0f);
        }
    }
    fSaveValue[0] = pTiles[0]->GetFloat(Tile::eUser3);
    fSaveValue[1] = pTiles[0]->GetFloat(Tile::eUser4);
    pTiles[0]->Set(Tile::eUser3, 0.0f);
    pTiles[0]->Set(Tile::eUser4, 0.0f);
    pMenu->Set(Tile::eUser1, 1.0f);
    BSStringT<char> strinstructions;
    strinstructions.SPrintF("%s %s %s", sInstructions1.String(), sXBox360Controller.String(), sInstructions2.String());
    pTiles[3]->Set(Tile::eString, strinstructions.m_data);
    pActive = (Tile*)apSelectedTile;
#else
#ifdef VIBLIVION_SDL
    g_uiNextJoystickBindTime = GetTickCount() + 250;   // the pad button that picked the row binds nothing
#endif
    NiTListItem<Tile*>* node = pTiles[3]->xChildren.m_pkHead;
    while (node)
    {
        Tile*& rpChild = node->m_element;
        node = node->m_pkNext;
        Tile* pchild = rpChild;
        if (pchild && pchild != apSelectedTile)
        {
            pchild->Set(Tile::eTarget, 1.0f);
            pchild->Set(Tile::eRed, 128.0f);
            pchild->Set(Tile::eGreen, 128.0f);
            pchild->Set(Tile::eBlue, 128.0f);
        }
    }
    Tile* pTile11 = pTiles[11];
    pTile11->Set(Tile::eTarget, 1.0f);
    Tile* pTile12 = pTiles[12];
    pTile12->Set(Tile::eTarget, 1.0f);
    fSaveValue[0] = pTiles[1]->GetFloat(Tile::eUser3);
    fSaveValue[1] = pTiles[1]->GetFloat(Tile::eUser4);
    Tile* pTileX = pTiles[1];
    pTileX->Set(Tile::eUser3, 0.0f);
    Tile* pTile = pTiles[1];
    pTile->Set(Tile::eUser4, 0.0f);
    this->GetMenuTile()->Set(Tile::eUser4, 1.0f);
    BSStringT<char> strinstructions;
    char tmp[16];
    const char** entry = psDevice[eCurrentDevice];
    strcpy(tmp, entry ? *entry : 0);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 lower-case the device name inside the SPrintF argument list (args evaluated right to left).
    strinstructions.SPrintF("%s %s %s", sInstructions1.String(), _mbslwr((unsigned char*)tmp), sInstructions2.String());
#else
    const char* s2 = sInstructions2.String();
    unsigned char* dev = _mbslwr((unsigned char*)tmp);
    strinstructions.SPrintF("%s %s %s", sInstructions1.String(), dev, s2);
#endif
    pTiles[10]->Set(Tile::eString, strinstructions.m_data);
    pActive = (Tile*)apSelectedTile;
#endif
}

extern SettingT<GameSettingCollection> sOk;
// GLOBAL PC1.2.1 0x00B14EE8 XB1.2.1 ? PC1.2 0x00B14EE8 PC1.1 0x00AFDFA4 PC1.0 0x00AE484C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fMouseSensitivity;
// GLOBAL PC1.2.1 0x00B14F38 XB1.2.1 ? PC1.2 0x00B14F38 PC1.1 0x00AFDF9C PC1.0 0x00AE4844 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bInvertYValues;

#ifdef VIBLIVION_SDL
// Built-in layout (game art and prefabs); split because MSVC caps one string literal at 16 KB.
static const char kacControlsXML[] = R"XML(
<menu name="ControlsMenu">
	<class> &ControlsMenu; </class>
	<stackingtype> &no_click_past; </stackingtype>
	<alpha> 0 </alpha>
	<locus> &true; </locus>
	<explorefade> 0.25 </explorefade>
	<user0> 1 </user0>
	<user1> 60 </user1>
	<user2> <copy src="strings()" trait="_move"/> </user2>
	<user3> <copy src="strings()" trait="_look"/> </user3>
	<user4> &true; </user4>
	<user5> </user5>
	<user6> </user6>
	<user7> </user7>
	<user8> </user8>
	<user9> </user9>
	<user10> </user10>
	<user11> </user11>
	<user12> 300 </user12>
	<user13> 240 </user13>
	<user14> 140 </user14>
	<user16> </user16>
	<user17> 120 </user17>
	<red> 117 </red>
	<green> 59 </green>
	<blue> 33 </blue>
	<_button_buffer> 50 </_button_buffer>
	<rect name="controls_background">
		<include src="generic_background.xml"/>
		<user0> <copy src="screen()" trait="width"/> <sub> 160 </sub> <min> 1160 </min> </user0>
		<user1> 760 </user1>
		<_top1> <copy src="me()" trait="height"/> <sub> 560 </sub> <div> 2 </div> </_top1>
		<_left1> <copy src="me()" trait="width"/> <div> 2 </div> <sub> 270 </sub> </_left1>
		<_right1> <copy src="me()" trait="width"/> <div> 2 </div> <add> 230 </add> </_right1>
		<x> <copy src="screen()" trait="width"/> <sub src="me()" trait="width"/> <div> 2 </div> </x>
		<y> <copy src="screen()" trait="height"/> <sub src="me()" trait="height"/> <div> 2 </div> </y>
		<_page1> <copy src="ControlsMenu" trait="user0"/> <eq> 1 </eq> </_page1>
		<_page2> <copy src="ControlsMenu" trait="user0"/> <eq> 2 </eq> </_page2>
		<_page2_idle> <copy src="me()" trait="_page2"/> <and src="ControlsMenu" trait="user4"/> </_page2_idle>

		<text name="controls_sensitivity_label">
			<visible> <copy src="parent()" trait="_page1"/> </visible>
			<string> <copy src="strings()" trait="_mousesensitivity"/> </string>
			<red> <copy src="ControlsMenu" trait="red"/> </red>
			<green> <copy src="ControlsMenu" trait="green"/> </green>
			<blue> <copy src="ControlsMenu" trait="blue"/> </blue>
			<alpha> 255 </alpha>
			<depth> 3 </depth>
			<x> <copy src="parent()" trait="width"/> <sub src="me()" trait="width"/> <div> 2 </div> </x>
			<y> <copy src="parent()" trait="_top1"/> <add> 40 </add> </y>
		</text>
		<image name="controls_sensitivity_marker">
			<id> &generic; </id>
			<visible> <copy src="parent()" trait="_page1"/> </visible>
			<target> &true; </target>
			<filename> Menus\Dialog\dialog_selection_full.dds </filename>
			<alpha>
				<copy> 255 </copy>
				<mul>
					<copy src="me()" trait="mouseover"/>
					<add src="controls_sensitivity_slider" trait="_mouseover_any"/>
					<min> 1 </min>
				</mul>
			</alpha>
			<width> 640 </width>
			<height> 64 </height>
			<depth> 3 </depth>
			<x> <copy src="parent()" trait="width"/> <sub src="me()" trait="width"/> <div> 2 </div> </x>
			<y> <copy src="controls_sensitivity_label" trait="y"/> <add src="controls_sensitivity_label" trait="height"/> </y>
			<locus> &true; </locus>
			<xdefault> &true; </xdefault>
			<xleft> <ref src="child(horizontal_scroll_left)" trait="clicked"/> </xleft>
			<xright> <ref src="child(horizontal_scroll_right)" trait="clicked"/> </xright>
			<xbuttonlb> <ref src="child(horizontal_scroll_leftside)" trait="clicked"/> </xbuttonlb>
			<xbuttonrb> <ref src="child(horizontal_scroll_rightside)" trait="clicked"/> </xbuttonrb>
			<image name="controls_sensitivity_marker_end">
				<depth> 2 </depth>
				<filename> Menus\Dialog\dialog_selection_cut.dds </filename>
				<alpha> <copy src="parent()" trait="alpha"/> </alpha>
				<width> 104 </width>
				<height> 64 </height>
				<x> <copy src="parent()" trait="width"/> <sub> 100 </sub> </x>
				<y> 0 </y>
			</image>
			<image name="controls_sensitivity_slider">
				<include src="horiz_floating_scroll.xml"/>
				<id> 5 </id>
				<depth> 3 </depth>
				<x> 120 </x>
				<y> 24 </y>
				<user6> 6 </user6>
				<user8> &false; </user8>
			</image>
		</image>

		<text name="controls_pad_sensitivity_label">
			<visible> <copy src="parent()" trait="_page1"/> </visible>
			<string> <copy src="ControlsMenu" trait="user11"/> </string>
			<red> <copy src="ControlsMenu" trait="red"/> </red>
			<green> <copy src="ControlsMenu" trait="green"/> </green>
			<blue> <copy src="ControlsMenu" trait="blue"/> </blue>
			<alpha> 255 </alpha>
			<depth> 3 </depth>
			<x> <copy src="parent()" trait="width"/> <sub src="me()" trait="width"/> <div> 2 </div> </x>
			<y> <copy src="parent()" trait="_top1"/> <add> 170 </add> </y>
		</text>
		<image name="controls_pad_sensitivity_marker">
			<id> &generic; </id>
			<visible> <copy src="parent()" trait="_page1"/> </visible>
			<target> &true; </target>
			<filename> Menus\Dialog\dialog_selection_full.dds </filename>
			<alpha>
				<copy> 255 </copy>
				<mul>
					<copy src="me()" trait="mouseover"/>
					<add src="controls_pad_sensitivity_slider" trait="_mouseover_any"/>
					<min> 1 </min>
				</mul>
			</alpha>
			<width> 640 </width>
			<height> 64 </height>
			<depth> 3 </depth>
			<x> <copy src="parent()" trait="width"/> <sub src="me()" trait="width"/> <div> 2 </div> </x>
			<y> <copy src="controls_pad_sensitivity_label" trait="y"/> <add src="controls_pad_sensitivity_label" trait="height"/> </y>
			<locus> &true; </locus>
			<xleft> <ref src="child(horizontal_scroll_left)" trait="clicked"/> </xleft>
			<xright> <ref src="child(horizontal_scroll_right)" trait="clicked"/> </xright>
			<xbuttonlb> <ref src="child(horizontal_scroll_leftside)" trait="clicked"/> </xbuttonlb>
			<xbuttonrb> <ref src="child(horizontal_scroll_rightside)" trait="clicked"/> </xbuttonrb>
			<image name="controls_pad_sensitivity_marker_end">
				<depth> 2 </depth>
				<filename> Menus\Dialog\dialog_selection_cut.dds </filename>
				<alpha> <copy src="parent()" trait="alpha"/> </alpha>
				<width> 104 </width>
				<height> 64 </height>
				<x> <copy src="parent()" trait="width"/> <sub> 100 </sub> </x>
				<y> 0 </y>
			</image>
			<image name="controls_pad_sensitivity_slider">
				<include src="horiz_floating_scroll.xml"/>
				<id> 99 </id>
				<depth> 3 </depth>
				<x> 120 </x>
				<y> 24 </y>
				<user6> 100 </user6>
				<user8> &false; </user8>
			</image>
		</image>

		<text name="controls_invert_y_label">
			<visible> <copy src="parent()" trait="_page1"/> </visible>
			<string> <copy src="strings()" trait="_inverty"/> </string>
			<red> <copy src="ControlsMenu" trait="red"/> </red>
			<green> <copy src="ControlsMenu" trait="green"/> </green>
			<blue> <copy src="ControlsMenu" trait="blue"/> </blue>
			<alpha> 255 </alpha>
			<depth> 3 </depth>
			<x> <copy src="parent()" trait="_left1"/> </x>
			<y> <copy src="parent()" trait="_top1"/> <add> 300 </add> </y>
		</text>
		<rect name="controls_invert_y_button">
			<include src="button_floating_2.xml"/>
			<id> 7 </id>
			<depth> 3 </depth>
			<visible> <copy src="parent()" trait="_page1"/> </visible>
			<_center_x> <copy src="parent()" trait="_right1"/> </_center_x>
			<_top> <copy src="controls_invert_y_label" trait="y"/> <sub> 12 </sub> </_top>
			<string> <copy src="strings()" trait="_onoff"/> </string>
		</rect>
		<text name="controls_controller_type_label">
			<visible> <copy src="parent()" trait="_page1"/> </visible>
			<string> Controller Type: </string>
			<red> <copy src="ControlsMenu" trait="red"/> </red>
			<green> <copy src="ControlsMenu" trait="green"/> </green>
			<blue> <copy src="ControlsMenu" trait="blue"/> </blue>
			<alpha> 255 </alpha>
			<depth> 3 </depth>
			<x> <copy src="parent()" trait="_left1"/> </x>
			<y> <copy src="parent()" trait="_top1"/> <add> 340 </add> </y>
		</text>
		<text name="controls_controller_type_value">
			<visible> <copy src="parent()" trait="_page1"/> </visible>
			<string> <copy src="ControlsMenu" trait="user15"/> </string>
			<red> <copy src="ControlsMenu" trait="red"/> </red>
			<green> <copy src="ControlsMenu" trait="green"/> </green>
			<blue> <copy src="ControlsMenu" trait="blue"/> </blue>
			<alpha> 255 </alpha>
			<depth> 3 </depth>
			<x> <copy src="parent()" trait="_right1"/> <sub> <copy src="me()" trait="width"/> <div> 2 </div> </sub> </x>
			<y> <copy src="controls_controller_type_label" trait="y"/> </y>
		</text>
		<text name="controls_swap_look_label">
			<visible> <copy src="parent()" trait="_page1"/> </visible>
			<string> Swap Look Axes: </string>
			<red> <copy src="ControlsMenu" trait="red"/> </red>
			<green> <copy src="ControlsMenu" trait="green"/> </green>
			<blue> <copy src="ControlsMenu" trait="blue"/> </blue>
			<alpha> 255 </alpha>
			<depth> 3 </depth>
			<x> <copy src="parent()" trait="_left1"/> </x>
			<y> <copy src="parent()" trait="_top1"/> <add> 380 </add> </y>
		</text>
		<rect name="controls_swap_look_button">
			<include src="button_floating_2.xml"/>
			<id> 200 </id>
			<depth> 3 </depth>
			<visible> <copy src="parent()" trait="_page1"/> </visible>
			<_center_x> <copy src="parent()" trait="_right1"/> </_center_x>
			<_top> <copy src="controls_swap_look_label" trait="y"/> <sub> 12 </sub> </_top>
			<string> <copy src="strings()" trait="_onoff"/> </string>
		</rect>
		<text name="controls_swap_sticks_label">
			<visible> <copy src="parent()" trait="_page1"/> </visible>
			<string> <copy src="strings()" trait="_swapstickcontrols"/> </string>
			<red> <copy src="ControlsMenu" trait="red"/> </red>
			<green> <copy src="ControlsMenu" trait="green"/> </green>
			<blue> <copy src="ControlsMenu" trait="blue"/> </blue>
			<alpha> 255 </alpha>
			<depth> 3 </depth>
			<x> <copy src="parent()" trait="_left1"/> </x>
			<y> <copy src="parent()" trait="_top1"/> <add> 420 </add> </y>
		</text>
		<rect name="controls_swap_button">
			<include src="button_floating_2.xml"/>
			<id> 8 </id>
			<depth> 3 </depth>
			<visible> <copy src="parent()" trait="_page1"/> </visible>
			<_center_x> <copy src="parent()" trait="_right1"/> </_center_x>
			<_top> <copy src="controls_swap_sticks_label" trait="y"/> <sub> 12 </sub> </_top>
			<string> <copy src="strings()" trait="_onoff"/> </string>
		</rect>
		<text name="controls_left_stick_label">
			<visible> <copy src="parent()" trait="_page1"/> </visible>
			<string> <copy src="strings()" trait="_leftstick"/> </string>
			<red> <copy src="ControlsMenu" trait="red"/> </red>
			<green> <copy src="ControlsMenu" trait="green"/> </green>
			<blue> <copy src="ControlsMenu" trait="blue"/> </blue>
			<alpha> 255 </alpha>
			<depth> 3 </depth>
			<x> <copy src="parent()" trait="_left1"/> </x>
			<y> <copy src="controls_swap_sticks_label" trait="y"/> <add src="controls_swap_sticks_label" trait="height"/> <add> 8 </add> </y>
		</text>
		<text name="controls_left_stick_setting">
			<visible> <copy src="parent()" trait="_page1"/> </visible>
			<string> <copy src="ControlsMenu" trait="user2"/> </string>
			<red> <copy src="ControlsMenu" trait="red"/> </red>
			<green> <copy src="ControlsMenu" trait="green"/> </green>
			<blue> <copy src="ControlsMenu" trait="blue"/> </blue>
			<alpha> 255 </alpha>
			<depth> 3 </depth>
			<x> <copy src="parent()" trait="_right1"/> <sub> <copy src="me()" trait="width"/> <div> 2 </div> </sub> </x>
			<y> <copy src="controls_left_stick_label" trait="y"/> </y>
		</text>
		<text name="controls_right_stick_label">
			<visible> <copy src="parent()" trait="_page1"/> </visible>
			<string> <copy src="strings()" trait="_rightstick"/> </string>
			<red> <copy src="ControlsMenu" trait="red"/> </red>
			<green> <copy src="ControlsMenu" trait="green"/> </green>
			<blue> <copy src="ControlsMenu" trait="blue"/> </blue>
			<alpha> 255 </alpha>
			<depth> 3 </depth>
			<x> <copy src="parent()" trait="_left1"/> </x>
			<y> <copy src="controls_left_stick_label" trait="y"/> <add src="controls_left_stick_label" trait="height"/> <add> 8 </add> </y>
		</text>
		<text name="controls_right_stick_setting">
			<visible> <copy src="parent()" trait="_page1"/> </visible>
			<string> <copy src="ControlsMenu" trait="user3"/> </string>
			<red> <copy src="ControlsMenu" trait="red"/> </red>
			<green> <copy src="ControlsMenu" trait="green"/> </green>
			<blue> <copy src="ControlsMenu" trait="blue"/> </blue>
			<alpha> 255 </alpha>
			<depth> 3 </depth>
			<x> <copy src="parent()" trait="_right1"/> <sub> <copy src="me()" trait="width"/> <div> 2 </div> </sub> </x>
			<y> <copy src="controls_right_stick_label" trait="y"/> </y>
		</text>
		<image name="controls_more_button">
			<include src="button_long.xml"/>
			<id> 9 </id>
			<depth> 3 </depth>
			<user3> <copy src="parent()" trait="_page1"/> </user3>
			<x> <copy src="ControlsMenu" trait="_button_buffer"/> </x>
			<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <sub> 25 </sub> </y>
			<user0> <copy src="strings()" trait="_controls"/> </user0>
			<user20> &xbuttonx; </user20>
			<xdefault> &xboxhint; </xdefault>
		</image>
		<image name="controls_return_button_2">
			<include src="button_long.xml"/>
			<id> 1 </id>
			<depth> 3 </depth>
			<user3> <copy src="parent()" trait="_page1"/> </user3>
			<x> <copy src="parent()" trait="width"/> <sub src="me()" trait="width"/> <sub src="ControlsMenu" trait="_button_buffer"/> </x>
			<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <sub> 25 </sub> </y>
			<clicksound> 2 </clicksound>
			<user0> <copy src="strings()" trait="_return"/> </user0>
			<user20> &xbuttonb; </user20>
			<xdefault> &xboxhint; </xdefault>
		</image>

)XML" R"XML(
		<image name="controls_device_left">
			<id> 12 </id>
			<visible> &false; </visible>
			<width> 0 </width>
			<height> 0 </height>
		</image>
		<image name="controls_device_right">
			<id> 13 </id>
			<visible> &false; </visible>
			<width> 0 </width>
			<height> 0 </height>
		</image>
		<text name="controls_keys_header">
			<visible> <copy src="parent()" trait="_page2"/> </visible>
			<string> <copy src="ControlsMenu" trait="user6"/> </string>
			<red> <copy src="ControlsMenu" trait="red"/> </red>
			<green> <copy src="ControlsMenu" trait="green"/> </green>
			<blue> <copy src="ControlsMenu" trait="blue"/> </blue>
			<alpha> 255 </alpha>
			<depth> 3 </depth>
			<wrapwidth> <copy src="ControlsMenu" trait="user13"/> <sub> 8 </sub> </wrapwidth>
			<x>
				<copy src="ControlsMenu" trait="user13"/> <sub src="me()" trait="width"/> <div> 2 </div> <max> 0 </max>
				<add> 46 </add> <add src="ControlsMenu" trait="user12"/>
			</x>
			<y> <copy> 74 </copy> <sub src="me()" trait="height"/> </y>
		</text>
		<text name="controls_pad_header">
			<visible> <copy src="parent()" trait="_page2"/> </visible>
			<string> <copy src="ControlsMenu" trait="user7"/> </string>
			<red> <copy src="ControlsMenu" trait="red"/> </red>
			<green> <copy src="ControlsMenu" trait="green"/> </green>
			<blue> <copy src="ControlsMenu" trait="blue"/> </blue>
			<alpha> 255 </alpha>
			<depth> 3 </depth>
			<wrapwidth> <copy src="ControlsMenu" trait="user14"/> <sub> 8 </sub> </wrapwidth>
			<x>
				<copy src="ControlsMenu" trait="user14"/> <sub src="me()" trait="width"/> <div> 2 </div> <max> 0 </max>
				<add> 52 </add> <add src="ControlsMenu" trait="user12"/> <add src="ControlsMenu" trait="user13"/>
			</x>
			<y> <copy> 74 </copy> <sub src="me()" trait="height"/> </y>
		</text>
		<text name="controls_joy_header">
			<visible> <copy src="parent()" trait="_page2"/> </visible>
			<string> <copy src="ControlsMenu" trait="user16"/> </string>
			<red> <copy src="ControlsMenu" trait="red"/> </red>
			<green> <copy src="ControlsMenu" trait="green"/> </green>
			<blue> <copy src="ControlsMenu" trait="blue"/> </blue>
			<alpha> 255 </alpha>
			<depth> 3 </depth>
			<wrapwidth> <copy src="ControlsMenu" trait="user17"/> <sub> 8 </sub> </wrapwidth>
			<x>
				<copy src="ControlsMenu" trait="user17"/> <sub src="me()" trait="width"/> <div> 2 </div> <max> 0 </max>
				<add> 52 </add> <add src="ControlsMenu" trait="user12"/> <add src="ControlsMenu" trait="user13"/> <add src="ControlsMenu" trait="user14"/>
			</x>
			<y> <copy> 74 </copy> <sub src="me()" trait="height"/> </y>
		</text>
		<rect name="controls_main_rect">
			<id> 97 </id>
			<target> &true; </target>
			<visible> <copy src="parent()" trait="_page2"/> </visible>
			<depth> 3 </depth>
			<x> 40 </x>
			<y> 80 </y>
			<width> <copy src="parent()" trait="width"/> <sub> 104 </sub> </width>
			<height> <copy src="ControlsMenu" trait="user1"/> <mul> 9 </mul> </height>
			<alpha> 0 </alpha>
			<locus> &true; </locus>
			<clipwindow> &true; </clipwindow>
			<image name="controls_border_top">
				<filename> Menus\Shared\shared_border_horizontal_1.dds </filename>
				<x> -24 </x>
				<y> <copy> 0 </copy> <sub src="me()" trait="height"/> </y>
				<width> <copy src="parent()" trait="width"/> <sub src="me()" trait="x"/> <sub> 32 </sub> </width>
				<height> 6 </height>
			</image>
			<image name="controls_border_keys">
				<filename> Menus\Shared\shared_border_vertical_2.dds </filename>
				<x> <copy src="ControlsMenu" trait="user12"/> </x>
				<y> 0 </y>
				<width> 4 </width>
				<height> <copy src="parent()" trait="height"/> </height>
			</image>
			<image name="controls_border_pad">
				<filename> Menus\Shared\shared_border_vertical_2.dds </filename>
				<x> <copy src="ControlsMenu" trait="user12"/> <add src="ControlsMenu" trait="user13"/> <add> 8 </add> </x>
				<y> 0 </y>
				<width> 4 </width>
				<height> <copy src="parent()" trait="height"/> </height>
			</image>
			<image name="controls_border_joy">
				<filename> Menus\Shared\shared_border_vertical_2.dds </filename>
				<x> <copy src="ControlsMenu" trait="user12"/> <add src="ControlsMenu" trait="user13"/> <add src="ControlsMenu" trait="user14"/> <add> 20 </add> </x>
				<y> 0 </y>
				<width> 4 </width>
				<height> <copy src="parent()" trait="height"/> </height>
			</image>
			<image name="controls_border_bottom">
				<filename> Menus\Shared\shared_border_horizontal_1.dds </filename>
				<x> -24 </x>
				<y> <copy src="parent()" trait="height"/> </y>
				<width> <copy src="parent()" trait="width"/> <sub src="me()" trait="x"/> <sub> 32 </sub> </width>
				<height> 6 </height>
			</image>
			<image name="controls_vertical_scroll">
				<include src="vert_floating_scroll.xml"/>
				<id> 2 </id>
				<x> <copy src="parent()" trait="width"/> </x>
				<y> <copy src="child(vertical_scroll_top)" trait="height"/> </y>
				<depth> 3 </depth>
				<height>
					<copy src="parent()" trait="height"/>
					<sub src="child(vertical_scroll_top)" trait="height"/>
					<sub src="child(vertical_scroll_bottom)" trait="height"/>
				</height>
				<user1> 0 </user1>
				<user2> <copy src="controls_list_pane" trait="childcount"/> <sub src="me()" trait="user8"/> </user2>
				<user3> 1 </user3>
				<user4> 9 </user4>
				<user5> 0 </user5>
				<user6> 3 </user6>
				<user8> 9 </user8>
			</image>
			<rect name="controls_list_pane">
				<id> 4 </id>
				<alpha> 0 </alpha>
				<locus> &true; </locus>
				<clips> &true; </clips>
				<target> &false; </target>
				<width> <copy src="parent()" trait="width"/> </width>
				<height> <copy src="me()" trait="childcount"/> <mul src="ControlsMenu" trait="user1"/> </height>
				<x> 0 </x>
				<y> <copy> 0 </copy> <sub src="controls_vertical_scroll" trait="user7"/> <mul src="ControlsMenu" trait="user1"/> </y>
			</rect>
		</rect>
		<image name="controls_defaults_button">
			<include src="button_long.xml"/>
			<id> 10 </id>
			<depth> 3 </depth>
			<user3> <copy src="parent()" trait="_page2_idle"/> </user3>
			<x> <copy src="ControlsMenu" trait="_button_buffer"/> </x>
			<y> <copy src="controls_return_button" trait="y"/> </y>
			<user0> <copy src="strings()" trait="_defaults"/> </user0>
			<user20> &xbuttony; </user20>
			<xdefault> &xboxhint; </xdefault>
		</image>
		<image name="controls_clear_button">
			<include src="button_long.xml"/>
			<id> 98 </id>
			<depth> 3 </depth>
			<user3> <copy src="parent()" trait="_page2_idle"/> <and> &xbox; </and> </user3>
			<x> <copy src="parent()" trait="width"/> <sub src="me()" trait="width"/> <div> 2 </div> </x>
			<y> <copy src="controls_return_button" trait="y"/> </y>
			<user0> <copy src="ControlsMenu" trait="user9"/> </user0>
			<user20> &xbuttonx; </user20>
			<xdefault> &xboxhint; </xdefault>
		</image>
		<text name="controls_clear_hint">
			<visible> <copy src="parent()" trait="_page2_idle"/> <and> <not> &xbox; </not> </and> </visible>
			<string> <copy src="ControlsMenu" trait="user10"/> </string>
			<red> <copy src="ControlsMenu" trait="red"/> </red>
			<green> <copy src="ControlsMenu" trait="green"/> </green>
			<blue> <copy src="ControlsMenu" trait="blue"/> </blue>
			<alpha> 255 </alpha>
			<depth> 3 </depth>
			<justify> &center; </justify>
			<x> <copy src="parent()" trait="width"/> <div> 2 </div> </x>
			<y> <copy src="controls_return_button" trait="y"/> <sub> 34 </sub> </y>
		</text>
		<image name="controls_return_button">
			<include src="button_long.xml"/>
			<id> 1 </id>
			<depth> 3 </depth>
			<user3> <copy src="parent()" trait="_page2_idle"/> </user3>
			<x> <copy src="parent()" trait="width"/> <sub src="me()" trait="width"/> <sub src="ControlsMenu" trait="_button_buffer"/> </x>
			<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <sub> 25 </sub> </y>
			<clicksound> 2 </clicksound>
			<user0> <copy src="strings()" trait="_return"/> </user0>
			<user20> &xbuttonb; </user20>
			<xdefault> &xboxhint; </xdefault>
		</image>
		<text name="controls_instructions">
			<id> 11 </id>
			<visible> <copy src="parent()" trait="_page2"/> <and> <not src="ControlsMenu" trait="user4"/> </and> </visible>
			<depth> 3 </depth>
			<justify> &center; </justify>
			<red> <copy src="ControlsMenu" trait="red"/> </red>
			<green> <copy src="ControlsMenu" trait="green"/> </green>
			<blue> <copy src="ControlsMenu" trait="blue"/> </blue>
			<alpha> 255 </alpha>
			<x> <copy src="parent()" trait="width"/> <div> 2 </div> </x>
			<y> <copy src="controls_return_button" trait="y"/> <sub> 30 </sub> </y>
			<wrapwidth> <copy src="parent()" trait="width"/> <sub> 80 </sub> </wrapwidth>
		</text>
	</rect>
)XML" R"XML(
	<template name="controls_template">
		<rect name="controls_template_item">
			<x> 0 </x>
			<y> <copy src="me()" trait="user0"/> <mul src="me()" trait="height"/> </y>
			<depth> 1 </depth>
			<width> <copy src="parent()" trait="width"/> </width>
			<locus> &true; </locus>
			<clips> &true; </clips>
			<red> </red>
			<green> </green>
			<blue> </blue>
			<user0> </user0>
			<user1> </user1>
			<user3> </user3>
			<user4> </user4>
			<user5> </user5>
			<user6> &false; </user6>
			<user8> </user8>
			<text name="controls_template_label">
				<depth> 3 </depth>
				<alpha> 255 </alpha>
				<clips> &true; </clips>
				<string> <copy src="parent()" trait="user1"/> </string>
				<red> <copy src="parent()" trait="red"/> </red>
				<green> <copy src="parent()" trait="green"/> </green>
				<blue> <copy src="parent()" trait="blue"/> </blue>
				<x> 12 </x>
				<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <div> 2 </div> </y>
			</text>
			<rect name="controls_template_keys">
				<target> &true; </target>
				<locus> &true; </locus>
				<clips> &true; </clips>
				<depth> 1 </depth>
				<x> <copy src="ControlsMenu" trait="user12"/> <add> 6 </add> </x>
				<y> 0 </y>
				<width> <copy src="ControlsMenu" trait="user13"/> </width>
				<height> <copy src="parent()" trait="height"/> </height>
				<red> <copy src="parent()" trait="red"/> </red>
				<green> <copy src="parent()" trait="green"/> </green>
				<blue> <copy src="parent()" trait="blue"/> </blue>
				<image name="controls_template_keys_floating">
					<visible> <copy src="parent()" trait="mouseover"/> <gt> 0 </gt> </visible>
					<filename> Menus\Dialog\dialog_selection_full.dds </filename>
					<clips> &true; </clips>
					<width> <copy src="parent()" trait="width"/> </width>
					<height> 64 </height>
					<depth> 1 </depth>
					<x> 0 </x>
					<y> <copy src="parent()" trait="height"/> <sub> 64 </sub> <div> 2 </div> </y>
					<image name="controls_template_keys_floating_end">
						<depth> 2 </depth>
						<filename> Menus\Dialog\dialog_selection_cut.dds </filename>
						<clips> &true; </clips>
						<width> 104 </width>
						<height> 64 </height>
						<x> <copy src="parent()" trait="width"/> <sub src="me()" trait="width"/> </x>
						<y> 0 </y>
					</image>
				</image>
				<text name="controls_template_keys_text">
					<depth> 3 </depth>
					<alpha> <copy> 128 </copy> <add> <copy> 127 </copy> <onlyif src="parent()" trait="target"/> </add> </alpha>
					<clips> &true; </clips>
					<string> <copy src="parent()" trait="_text"/> </string>
					<red> <copy src="parent()" trait="red"/> </red>
					<green> <copy src="parent()" trait="green"/> </green>
					<blue> <copy src="parent()" trait="blue"/> </blue>
					<x> <copy src="parent()" trait="width"/> <sub src="me()" trait="width"/> <div> 2 </div> </x>
					<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <div> 2 </div> </y>
				</text>
				<_text> <copy src="parent()" trait="user3"/> </_text>
			</rect>
			<rect name="controls_template_pad">
				<target> &true; </target>
				<locus> &true; </locus>
				<clips> &true; </clips>
				<depth> 1 </depth>
				<x> <copy src="ControlsMenu" trait="user12"/> <add src="ControlsMenu" trait="user13"/> <add> 12 </add> </x>
				<y> 0 </y>
				<width> <copy src="ControlsMenu" trait="user14"/> </width>
				<height> <copy src="parent()" trait="height"/> </height>
				<red> <copy src="parent()" trait="red"/> </red>
				<green> <copy src="parent()" trait="green"/> </green>
				<blue> <copy src="parent()" trait="blue"/> </blue>
				<_text> <copy src="parent()" trait="user4"/> </_text>
				<_icon_file> <copy src="parent()" trait="user5"/> </_icon_file>
				<_icon> <copy src="parent()" trait="user6"/> </_icon>
				<_opacity> <copy src="parent()" trait="user9"/> </_opacity>
				<image name="controls_template_pad_floating">
					<visible> <copy src="parent()" trait="mouseover"/> <gt> 0 </gt> </visible>
					<filename> Menus\Dialog\dialog_selection_full.dds </filename>
					<clips> &true; </clips>
					<width> <copy src="parent()" trait="width"/> </width>
					<height> 64 </height>
					<depth> 1 </depth>
					<x> 0 </x>
					<y> <copy src="parent()" trait="height"/> <sub> 64 </sub> <div> 2 </div> </y>
					<image name="controls_template_pad_floating_end">
						<depth> 2 </depth>
						<filename> Menus\Dialog\dialog_selection_cut.dds </filename>
						<clips> &true; </clips>
						<width> 104 </width>
						<height> 64 </height>
						<x> <copy src="parent()" trait="width"/> <sub src="me()" trait="width"/> </x>
						<y> 0 </y>
					</image>
				</image>
				<image name="controls_template_pad_icon">
					<visible> <copy src="parent()" trait="_icon"/> </visible>
					<filename> <copy src="parent()" trait="_icon_file"/> </filename>
					<alpha> <copy src="parent()" trait="_opacity"/> </alpha>
					<clips> &true; </clips>
					<depth> 3 </depth>
					<zoom> 150 </zoom>
					<width> 48 </width>
					<height> 48 </height>
					<x> <copy src="parent()" trait="width"/> <sub src="me()" trait="width"/> <div> 2 </div> </x>
					<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <div> 2 </div> </y>
				</image>
				<text name="controls_template_pad_text">
					<depth> 3 </depth>
					<alpha> 255 </alpha>
					<clips> &true; </clips>
					<string> <copy src="parent()" trait="_text"/> </string>
					<red> <copy src="parent()" trait="red"/> </red>
					<green> <copy src="parent()" trait="green"/> </green>
					<blue> <copy src="parent()" trait="blue"/> </blue>
					<x>
						<copy src="parent()" trait="width"/>
						<sub src="me()" trait="width"/>
						<div> 2 </div>
						<onlyifnot src="parent()" trait="_icon"/>
						<add> <copy src="parent()" trait="width"/> <div> 2 </div> <add> 28 </add> <onlyif src="parent()" trait="_icon"/> </add>
					</x>
					<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <div> 2 </div> </y>
				</text>
			</rect>
			<rect name="controls_template_joy">
				<target> &true; </target>
				<locus> &true; </locus>
				<clips> &true; </clips>
				<depth> 1 </depth>
				<x> <copy src="ControlsMenu" trait="user12"/> <add src="ControlsMenu" trait="user13"/> <add src="ControlsMenu" trait="user14"/> <add> 24 </add> </x>
				<y> 0 </y>
				<width> <copy src="ControlsMenu" trait="user17"/> </width>
				<height> <copy src="parent()" trait="height"/> </height>
				<red> <copy src="parent()" trait="red"/> </red>
				<green> <copy src="parent()" trait="green"/> </green>
				<blue> <copy src="parent()" trait="blue"/> </blue>
				<_text> <copy src="parent()" trait="user2"/> </_text>
				<image name="controls_template_joy_floating">
					<visible> <copy src="parent()" trait="mouseover"/> <gt> 0 </gt> </visible>
					<filename> Menus\Dialog\dialog_selection_full.dds </filename>
					<clips> &true; </clips>
					<width> <copy src="parent()" trait="width"/> </width>
					<height> 64 </height>
					<depth> 1 </depth>
					<x> 0 </x>
					<y> <copy src="parent()" trait="height"/> <sub> 64 </sub> <div> 2 </div> </y>
					<image name="controls_template_joy_floating_end">
						<depth> 2 </depth>
						<filename> Menus\Dialog\dialog_selection_cut.dds </filename>
						<clips> &true; </clips>
						<width> 104 </width>
						<height> 64 </height>
						<x> <copy src="parent()" trait="width"/> <sub src="me()" trait="width"/> </x>
						<y> 0 </y>
					</image>
				</image>
				<text name="controls_template_joy_text">
					<depth> 3 </depth>
					<alpha> 255 </alpha>
					<clips> &true; </clips>
					<string> <copy src="parent()" trait="_text"/> </string>
					<red> <copy src="parent()" trait="red"/> </red>
					<green> <copy src="parent()" trait="green"/> </green>
					<blue> <copy src="parent()" trait="blue"/> </blue>
					<x> <copy src="parent()" trait="width"/> <sub src="me()" trait="width"/> <div> 2 </div> </x>
					<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <div> 2 </div> </y>
				</text>
			</rect>
		</rect>
	</template>
</menu>
)XML";

// Glyphs of an Xbox-layout pad's joystick buttons (Port/SDL/InputSDL.cpp order).
static const char* const kapPadIcon[12] = {
    "Menus\\Icons\\icon_xbox_a.dds", "Menus\\Icons\\icon_xbox_b.dds", "Menus\\Icons\\icon_xbox_x.dds",
    "Menus\\Icons\\icon_xbox_y.dds", "Menus\\Icons\\icon_xbox_lb.dds", "Menus\\Icons\\icon_xbox_rb.dds",
    "Menus\\Icons\\icon_xbox_back.dds", "Menus\\Icons\\icon_xbox_forward.dds", "Menus\\Icons\\icon_xbox_ls.dds",
    "Menus\\Icons\\icon_xbox_rs.dds", "Menus\\Icons\\icon_xbox_lt.dds", "Menus\\Icons\\icon_xbox_rt.dds" };
static const float kfTextRed = 117.0f, kfTextGreen = 59.0f, kfTextBlue = 33.0f;   // the menu's text colour
// Text the game has no string for (the rest comes from its GMSTs), overridable per LocalizedText.
static const char* const kpPadHeader = "Controller";
static const char* const kpJoyHeader = "Joystick";
static const char* const kpPadDevice = "controller";
static const char* const kpPadSensitivity = "Controller Sensitivity";
static const char* const kpClear = "Clear";
static const char* const kpDeleteHint = "Delete clears the binding under the mouse.";
static const char* const kpPadCancel = "Start or Esc: cancel";
static const char* const kpKeysCancel = "Esc or B: cancel";

// The game has no GMST for these labels: a language pack that defines the key in its
// Data\Menus\strings.xml wins, the built-in English stays as fallback until one does.
static const char* LocalizedText(const char* apKey, const char* apFallback)
{
    Tile* pStrings = InterfaceManager::Instance(false, true)->GetStringRoot();
    const SInt32 iTrait = pStrings ? Tile::TextToTrait(apKey) : 0;
    if (iTrait)
    {
        Tile::Value* pValue = pStrings->GetValue(iTrait);
        const char* pText = pValue ? pValue->xString.String() : 0;
        if (pText && *pText)
            return pText;
    }
    return apFallback;
}
// Idle frames left to fit the columns: text widths settle a frame or two after the strings change.
static SInt32 s_iFitFrames;
static const SInt32 kaiStickDir[4] = { 0, 4, 6, 2 };   // forward, back, left, right as psJoystick's directions
static const SInt32 kaiColumnTrait[4] = { Tile::eUser12, Tile::eUser13, Tile::eUser14, Tile::eUser17 };   // label, keys, controller, raw

#ifdef VIBLIVION_SDL
// What pads are attached: bit 1 SDL GameController, bit 2 raw joystick (0 none, 3 both); -1 not probed yet.
// The menu refreshes its pad rows only when this changes, never every frame.
static SInt32 s_iPadState = -1;

static SInt32 ProbePadState()
{
    Controls* pControls = appMain->GetControls();
    if (!pControls)
        return 0;
    return (pControls->bPadConnected ? 1 : 0) | (pControls->GetRawPadIndex() >= 0 ? 2 : 0);
}

// Controller-type label shown on the Controls page (below "Switch sticks").
// A recognized SDL_GameController wins the row when both pads are attached.
static const char* GetDetectedControllerType()
{
    Controls* pControls = appMain->GetControls();
    if (pControls && pControls->bPadConnected)
        return LocalizedText("_gamecontroller", "Game Controller");
    if (pControls && pControls->GetRawPadIndex() >= 0)
        return LocalizedText("_joystickcontroller", "Joystick Controller");
    return LocalizedText("_nocontroller", "No Controller");
}
#endif

// The hotkeys keep their keys (Controls::SetControl refuses 1-8 and F1-F4): their keyboard cells only show them.
static bool IsHotkeyAction(SInt32 aiAction)
{
    return aiAction >= UACTN_QUICKMENU && aiAction <= UACTN_QUICK8;
}

void ControlsMenu::RefreshBindings()
{
    Controls* pControls = appMain->GetControls();
    const BindingPad pad(pControls);
    bool bLeftMoves = iJoystickMoveLeftRight.uValue.i == 1;
    // Only a real raw legacy joystick (present but not SDL GameController) uses Button N text.
    // Default/no-controller and recognized Game Controllers keep the existing Xbox glyph icons.
#ifdef VIBLIVION_SDL
    const SInt32 iRawPad = pControls ? pControls->GetRawPadIndex() : -1;   // the raw joystick column's pad
#else
    const bool bRawJoystick = false;    // DirectInput pads have no raw/gamecontroller split
#endif
    for (NiTListIterator node = pTiles[eListRect]->xChildren.GetHeadPos(); node;)
    {
        Tile* pRow = pTiles[eListRect]->xChildren.GetNext(node);
        SInt32 eAction = (SInt32)pRow->GetFloat(Tile::eUser8);
        if (!s_bModLayout)   // built-in rows only: mod layouts position their own labels
            pRow->Set(Tile::eUser1, BindingLabel(eAction));   // late-streamed texts relayout with the rest of the row
        UInt8 ucKey = GetBinding(eAction, DEVICE_KEYBOARD);
        UInt8 ucMouse = GetBinding(eAction, DEVICE_MOUSE);
        char acKey[16];
        const char* pKey = eAction >= USERACTIONS_TOTAL_CONTROLS ? MenuShortcuts::ModifierName(ucKey) : 0;
        if (!pKey && ucKey < 0xEE && psKeyboard[ucKey] && *psKeyboard[ucKey]->uValue.str)
            pKey = psKeyboard[ucKey]->uValue.str;
        else if (!pKey && ucKey != 0xFF)
        {
            sprintf(acKey, "%d", ucKey);
            pKey = acKey;
        }
        const char* pMouse = ucMouse < 9 && psMouse[ucMouse] ? psMouse[ucMouse]->uValue.str : 0;
        BSStringT<char> strKeys;
        if (pKey && pMouse)
            strKeys.SPrintF("%s / %s", pKey, pMouse);
        else
            strKeys.Set(pKey ? pKey : pMouse ? pMouse : "--", 0);
        pRow->Set(Tile::eUser3, strKeys.m_data);

        UInt8 ucPad = GetBinding(eAction, DEVICE_JOYSTICK);
        const char* pIcon = 0;
        BSStringT<char> strPad;
#ifdef VIBLIVION_SDL
        // Controller column: the Xbox layout read on its own; the raw pad binds its separate column below.
        if (ucPad == 0xFF && eAction <= UACTN_SLDRIGHT)
        {
            pIcon = kapPadIcon[bLeftMoves ? 8 : 9];
            strPad.Set(psJoystick[kaiStickDir[eAction]] ? psJoystick[kaiStickDir[eAction]]->uValue.str : "", 0);
        }
        else if (ucPad == 0xFF)
            strPad.Set("--", 0);
        else if (ucPad < 12)   // Xbox layout numbering; glyph art follows the pad
            pIcon = kapPadIcon[ucPad];
        else if (ucPad < pad.ButtonCount())
            strPad.SPrintF("%s %d", sButton.String(), ucPad + 1);   // pre-split INI: raw number in the legacy row
        else if (ucPad >= HAT_UP && ucPad < HAT_UP + 8 && psJoystick[ucPad - HAT_UP])
            strPad.Set(psJoystick[ucPad - HAT_UP]->uValue.str, 0);
        else
            strPad.Set("--", 0);
#else
        if (ucPad == 0xFF && eAction <= UACTN_SLDRIGHT)
        {
            // Show move-stick glyph for default/no-controller and Game Controller; raw joystick shows direction text.
            if (!bRawJoystick)
                pIcon = kapPadIcon[bLeftMoves ? 8 : 9];
            strPad.Set(psJoystick[kaiStickDir[eAction]] ? psJoystick[kaiStickDir[eAction]]->uValue.str : "", 0);
        }
        else if (ucPad == 0xFF)
            strPad.Set("--", 0);
        else if (!bRawJoystick && ucPad < 12)   // Xbox layout numbering; glyph art follows the pad
            pIcon = kapPadIcon[ucPad];
        else if (ucPad < pad.ButtonCount())
            strPad.SPrintF("%s %d", sButton.String(), ucPad + 1);   // raw joystick: show real button number
        else if (ucPad >= HAT_UP && ucPad < HAT_UP + 8 && psJoystick[ucPad - HAT_UP])
            strPad.Set(psJoystick[ucPad - HAT_UP]->uValue.str, 0);
        else
            strPad.Set("--", 0);
#endif
        pRow->Set(Tile::eUser4, strPad.m_data ? strPad.m_data : "");
        pRow->Set(Tile::eUser5, pIcon ? pIcon : "");
        pRow->Set(Tile::eUser6, pIcon ? 2.0f : 1.0f);
        pRow->Set(Tile::eUser9, 255.0f);
#ifdef VIBLIVION_SDL
        // Joystick column: raw bindings, text only (legacy pads have no glyph art); unbound stays "--".
        Tile* pJoy = pRow->GetChildByName("controls_template_joy");
        if (pJoy)
        {
            UInt8 ucJoy = GetBinding(eAction, DEVICE_JOYRAW);
            char acJoy[16];
            const char* pJoyText = "--";
            if (ucJoy >= HAT_UP && ucJoy < HAT_UP + 8 && psJoystick[ucJoy - HAT_UP])
                pJoyText = psJoystick[ucJoy - HAT_UP]->uValue.str;
            else if (ucJoy != 0xFF && ucJoy < 0x20)
            {
                sprintf(acJoy, "%s %d", sButton.String(), ucJoy + 1);
                pJoyText = acJoy;
            }
            pRow->Set(Tile::eUser2, pJoyText);
            // Movement rows (0-3) read stick axes hardwired; shortcut rows bind the raw pad too.
            pJoy->Set(Tile::eTarget, eAction <= UACTN_SLDRIGHT || iRawPad < 0 ? 1.0f : 2.0f);
        }
#endif

        Tile* pKeys = pRow->GetChildByName("controls_template_keys");
        Tile* pPad = pRow->GetChildByName("controls_template_pad");
        if (pKeys)
            pKeys->Set(Tile::eTarget, IsHotkeyAction(eAction) ? 1.0f : 2.0f);
        if (pPad)
            pPad->Set(Tile::eTarget, 2.0f);
        pRow->Set(Tile::eRed, kfTextRed);
        pRow->Set(Tile::eGreen, kfTextGreen);
        pRow->Set(Tile::eBlue, kfTextBlue);
    }
    s_iFitFrames = 3;
#ifdef VIBLIVION_SDL
    pMenu->Set(Tile::eUser15, GetDetectedControllerType());   // status row below "Switch sticks"
    pMenu->Set(Tile::eUser7, LocalizedText("_padheader", kpPadHeader));
    pMenu->Set(Tile::eUser16, LocalizedText("_joystickheader", kpJoyHeader));
    // Keep option-toggle labels in sync (also covers menu-open before first click). Cached at
    // Create, and 0 for mod layouts, which own their tile 200 caption and state.
    if (pSwapLook)
    {
        SetOnOffText(pSwapLook, bSwapJoystickLookAxes.uValue.b);
        // Any pad drives the toggle, raw sticks included: the upstream scheme check only knows
        // Game Controllers, so it would leave the button disabled (red) without one.
        pSwapLook->Set(Tile::eTarget, ProbePadState() ? 2.0f : 1.0f);
    }
    if (pTiles[7])
        pTiles[7]->Set(Tile::eTarget, ProbePadState() ? 2.0f : 1.0f);   // same rule as the swap-look button
#endif
    if (bLeftMoves)
    {
        pMenu->Set(Tile::eUser2, sMove.String());
        pMenu->Set(Tile::eUser3, sLook.String());
    }
    else
    {
        pMenu->Set(Tile::eUser2, sLook.String());
        pMenu->Set(Tile::eUser3, sMove.String());
    }
    if (pActive)
    {
        bool bFocused = InterfaceManager::Instance(false, true)->GetCurrentFocusTarget() == pActive;
        pActive->Set(Tile::eMouseOver, bFocused ? 1.0f : 0.0f);
        pTiles[eVerticalScrollBar]->Set(Tile::eUser3, fSaveValue[0]);
        pTiles[eVerticalScrollBar]->Set(Tile::eUser4, fSaveValue[1]);
        pMenu->Set(Tile::eUser4, 2.0f);
        pActive = 0;
    }
    bUpdate = 0;
}

// Column widths (menu user12-14, plus the raw column's user17): the action column sizes from
// its entries (median width, or the min-max average when that is larger, so translations adapt),
// the three device columns split what is left equally. Device texts (they change on hotplug)
// no longer move any column, so the table stays put while pads come and go.
// True = something moved: freshly created texts measure 0 for a frame, so the idle window stays
// open while the layout settles instead of pinning the action column to its floor.
static bool FitColumns(Tile* apMenuTile, Tile* apList)
{
    Tile* pTable = apList->GetParent();
    float fRoom = pTable ? pTable->GetFloat(Tile::eWidth) - 32.0f - 12.0f : 0.0f;
    if (fRoom <= 0.0f)
        return true;
    const float fGap = 42.0f;        // the template's column offsets: 6 + 12 + 24
    const float fMinDevice = 100.0f; // a device column never drops below this
    float afNeed[kBindingRows];
    SInt32 iCount = 0;               // measured entry widths, in row order
    SInt32 iRows = 0;               // row count: the window waits until every text has laid out
    for (NiTListIterator node = apList->xChildren.GetHeadPos(); node;)
    {
        Tile* pRow = apList->xChildren.GetNext(node);
        iRows++;
        Tile* pLabel = pRow->GetChildByName("controls_template_label");
        float fNeed = pLabel ? pLabel->GetFloat(Tile::eWidth) + 24.0f : 0.0f;
        if (fNeed > 24.0f && iCount < kBindingRows)
            afNeed[iCount++] = fNeed;
    }
    float fLabel = 160.0f;   // nothing laid out yet: the old floor, clamps below still apply
    if (iCount)
    {
        for (SInt32 i = 1; i < iCount; i++)   // insertion sort: at most kBindingRows entries
        {
            float f = afNeed[i];
            SInt32 j = i;
            while (j > 0 && afNeed[j - 1] > f)
            {
                afNeed[j] = afNeed[j - 1];
                --j;
            }
            afNeed[j] = f;
        }
        const float fMedian = (iCount & 1) ? afNeed[iCount / 2] : (afNeed[iCount / 2 - 1] + afNeed[iCount / 2]) / 2.0f;
        const float fAvg = (afNeed[0] + afNeed[iCount - 1]) / 2.0f;
        fLabel = fMedian > fAvg ? fMedian : fAvg;
    }
    if (fLabel > fRoom - fGap - 3.0f * fMinDevice)
        fLabel = fRoom - fGap - 3.0f * fMinDevice;
    if (fLabel < 120.0f)
        fLabel = 120.0f;
    float fDevice = (fRoom - fGap - fLabel) / 3.0f;
    if (fDevice < 40.0f)
        fDevice = 40.0f;
    const float afWidth[4] = { fLabel, fDevice, fDevice, fDevice };   // label, keys, controller, raw joystick
    bool bChanged = false;
    for (SInt32 i = 0; i < 4; i++)
    {
        float fWidth = (float)(SInt32)afWidth[i];
        if (fabsf(apMenuTile->GetFloat(kaiColumnTrait[i]) - fWidth) >= 1.0f)
        {
            apMenuTile->Set(kaiColumnTrait[i], fWidth);
            bChanged = true;
        }
    }
    return bChanged || (iRows > 0 && iCount < iRows);   // texts still arriving: keep refitting until every row measures
}

void ControlsMenu::IdleBindings()
{
    Controls* pControls = appMain->GetControls();
    if (s_iFitFrames > 0)
    {
        s_iFitFrames--;
        if (FitColumns(pMenu, pTiles[eListRect]))
            s_iFitFrames = 2;   // widths still moving: keep refitting until they settle
    }
#ifdef VIBLIVION_SDL
    // Keep the detected-controller rows current, but only when the pad changed: RefreshBindings
    // owns the status row, the headers and both swap buttons, so this is just the probe cache.
    const SInt32 iPadState = ProbePadState();
    if (iPadState != s_iPadState)
    {
        s_iPadState = iPadState;
        bUpdate = 1;   // the binding cells show Button N or glyphs per pad type
    }
#endif
    if (bUpdate)
        RefreshBindings();
    if (pControls->GetMouseButton(0, 2))
        bSuppress = 0;
    if (!pActive)
    {
        Tile* pOver = InterfaceManager::Instance(false, true)->GetCurrentFocusTarget();
        SInt32 iID = pOver && pOver->GetMenu() == this ? (SInt32)pOver->GetFloat(Tile::eID) : 0;
        if (IsBindingCell(iID) && pMenu->GetFloat(Tile::eUser0) == 2.0f && pControls->GetKeyboardButton(0xD3, 1))
            ClearBinding(pOver);   // Delete
        return;
    }
    pActive->Set(Tile::eMouseOver, 1.0f);
    SInt32 iID = (SInt32)pActive->GetFloat(Tile::eID);
    if (iID >= CELL_JOY)
    {
        // The raw column binds its own pad only; its Start is a bindable button, so Esc cancels.
        SInt32 eAction = iID - CELL_JOY;
        if (pControls->GetKeyboardButton(0x01, 1))
        {
            bUpdate = 1;
            InterfaceManager::PlayMenuSound(MENU_SOUND_CANCEL);
            return;
        }
        if (GetTickCount() < g_uiNextJoystickBindTime)
            return;
        SInt32 iRaw = pControls->GetRawPadIndex();
        if (iRaw >= 0)
        {
            for (SInt32 nButton = 0; nButton < pControls->GetButtonCount(iRaw); nButton++)
            {
                if (pControls->GetJoystickButton(iRaw, nButton, TF_PRESSED))
                {
                    bUpdate = SetBinding(eAction, DEVICE_JOYRAW, (UInt8)nButton);
                    InterfaceManager::PlayMenuSound(bUpdate ? MENU_SOUND_MESSAGE : MENU_SOUND_CANCEL);
                    return;
                }
            }
            if (eAction >= USERACTIONS_TOTAL_CONTROLS)
                return; // the D-pad navigates the item list
            for (SInt32 nHat = 0; nHat < pControls->GetHatCount(iRaw); nHat++)
            {
                HAT_POSITION eHat = pControls->GetJoystickHat(iRaw, nHat);
                if (eHat != HAT_NONE)
                {
                    bUpdate = SetBinding(eAction, DEVICE_JOYRAW, (UInt8)eHat);
                    InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
                    return;
                }
            }
        }
        return;
    }
    if (iID >= CELL_PAD)
    {
        SInt32 eAction = iID - CELL_PAD;
        const BindingPad pad(pControls);
        if (!pad.controller)
        {
            // A raw stick binds in its own column now; the controller column waits for a Game Controller.
            if (pControls->GetKeyboardButton(0x01, 1))
            {
                bUpdate = 1;
                InterfaceManager::PlayMenuSound(MENU_SOUND_CANCEL);
            }
            return;
        }
        if (pControls->GetKeyboardButton(0x01, 1) || (pad.controller && pad.Pressed(kiPadStart)))
        {
            bUpdate = 1;   // Escape or Start: no change
            InterfaceManager::PlayMenuSound(MENU_SOUND_CANCEL);
            return;
        }
        if (GetTickCount() < g_uiNextJoystickBindTime)
            return;
        for (SInt32 nButton = 0; nButton < pad.ButtonCount(); nButton++)
        {
            if (pad.Pressed(nButton) && !(pad.controller && nButton == kiPadStart))
            {
                bUpdate = SetBinding(eAction, DEVICE_JOYSTICK, (UInt8)nButton);
                InterfaceManager::PlayMenuSound(bUpdate ? MENU_SOUND_MESSAGE : MENU_SOUND_CANCEL);
                return;
            }
        }
        if (eAction >= USERACTIONS_TOTAL_CONTROLS)
            return; // the D-pad navigates the item list
        for (SInt32 nHat = 0; nHat < pad.HatCount(); nHat++)
        {
            HAT_POSITION eHat = pControls->GetJoystickHat(pad.index, nHat);
            if (eHat != HAT_NONE)
            {
                bUpdate = SetBinding(eAction, DEVICE_JOYSTICK, (UInt8)eHat);
                InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
                return;
            }
        }
        return;
    }
    SInt32 eAction = iID - CELL_KEYS;
    for (SInt32 nButton = 0; nButton < pControls->GetMouseButtonCount(); nButton++)
    {
        if (pControls->GetMouseButton(nButton, 1))
        {
            bUpdate = SetBinding(eAction, DEVICE_MOUSE, (UInt8)nButton);
            InterfaceManager::PlayMenuSound(bUpdate ? MENU_SOUND_MESSAGE : MENU_SOUND_CANCEL);
            if (!nButton)
                bSuppress = 1;   // its release would click the cell again
            if (!bUpdate)
                BindingLocked(bUpdate);
            return;
        }
    }
    for (SInt32 nKey = 1; nKey < 0x100; nKey++)
    {
        if (pControls->GetKeyboardButton(nKey, 1))
        {
            bUpdate = (nKey == 0x01 || SetBinding(eAction, DEVICE_KEYBOARD, (UInt8)nKey)) ? 1 : 0;
            InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
            if (!bUpdate)
                BindingLocked(bUpdate);
            return;
        }
    }
}

void ControlsMenu::BeginBinding(Tile* apCell)
{
    if (!apCell || apCell->GetFloat(Tile::eTarget) != 2.0f)
        return;
    g_uiNextJoystickBindTime = GetTickCount() + 250;   // the pad button that picked the cell binds nothing
    Tile* pRow = apCell->GetParent();
    for (NiTListIterator node = pTiles[eListRect]->xChildren.GetHeadPos(); node;)
    {
        Tile* pChild = pTiles[eListRect]->xChildren.GetNext(node);
        Tile* pKeys = pChild->GetChildByName("controls_template_keys");
        Tile* pPad = pChild->GetChildByName("controls_template_pad");
        Tile* pJoy = pChild->GetChildByName("controls_template_joy");
        if (pKeys && pKeys != apCell)
            pKeys->Set(Tile::eTarget, 1.0f);
        if (pPad && pPad != apCell)
            pPad->Set(Tile::eTarget, 1.0f);
        if (pJoy && pJoy != apCell)
            pJoy->Set(Tile::eTarget, 1.0f);
        if (pChild != pRow)
        {
            pChild->Set(Tile::eRed, 128.0f);
            pChild->Set(Tile::eGreen, 128.0f);
            pChild->Set(Tile::eBlue, 128.0f);
            pChild->Set(Tile::eUser9, 128.0f);
        }
    }
    fSaveValue[0] = pTiles[eVerticalScrollBar]->GetFloat(Tile::eUser3);
    fSaveValue[1] = pTiles[eVerticalScrollBar]->GetFloat(Tile::eUser4);
    pTiles[eVerticalScrollBar]->Set(Tile::eUser3, 0.0f);
    pTiles[eVerticalScrollBar]->Set(Tile::eUser4, 0.0f);
    pMenu->Set(Tile::eUser4, 1.0f);
    char acDevice[96];
    const char* pCancel;
    if (apCell->GetFloat(Tile::eID) >= CELL_JOY)
    {
        strncpy(acDevice, LocalizedText("_joydevicename", "joystick"), sizeof(acDevice) - 1);
        pCancel = LocalizedText("_joycancelhint", "Esc: cancel");   // a raw pad's Start is bindable
    }
    else if (apCell->GetFloat(Tile::eID) >= CELL_PAD)
    {
        strncpy(acDevice, LocalizedText("_paddevicename", kpPadDevice), sizeof(acDevice) - 1);
        pCancel = LocalizedText("_padcancelhint", kpPadCancel);
    }
    else
    {
        _snprintf(acDevice, sizeof(acDevice) - 1, "%s / %s", *psDevice[DEVICE_KEYBOARD], *psDevice[DEVICE_MOUSE]);
        _mbslwr((unsigned char*)acDevice);
        pCancel = LocalizedText("_keyscancelhint", kpKeysCancel);
    }
    acDevice[sizeof(acDevice) - 1] = 0;
    BSStringT<char> strInstructions;
    strInstructions.SPrintF("%s %s %s  (%s)", sInstructions1.String(), acDevice, sInstructions2.String(), pCancel);
    const SInt32 row = (SInt32)pRow->GetFloat(Tile::eUser8);
    if (row >= USERACTIONS_TOTAL_CONTROLS)
    {
        const bool drop = ShortcutForRow(row) >= MenuShortcuts::DropOne;
        if (apCell->GetFloat(Tile::eID) >= CELL_PAD)
            strInstructions.SPrintF("%s + %s  (%s)", drop ? LocalizedText("_rightdropaction", "Right bumper or stick click") : LocalizedText("_dropaction", "Bumper or stick click"),
                drop ? LocalizedText("_dropverb", "Drop") : LocalizedText("_confirmverb", "Confirm"), pCancel);
        else
            strInstructions.SPrintF("%s  (%s)", drop ? LocalizedText("_shiftdrophint", "Hold with Shift-click to drop.") : LocalizedText("_holdclickhint", "Hold on item or spell clicks."), pCancel);
    }
    pTiles[eInstructions]->Set(Tile::eString, strInstructions.m_data);
    pActive = apCell;
}

void ControlsMenu::ClearBinding(Tile* apCell)
{
    if (!apCell || apCell->GetFloat(Tile::eTarget) != 2.0f)
        return;
    SInt32 iID = (SInt32)apCell->GetFloat(Tile::eID);
    if (iID >= CELL_JOY)
        SetBinding(iID - CELL_JOY, DEVICE_JOYRAW, 0xFF);
    else if (iID >= CELL_PAD)
        SetBinding(iID - CELL_PAD, DEVICE_JOYSTICK, 0xFF);
    else
    {
        SetBinding(iID - CELL_KEYS, DEVICE_KEYBOARD, 0xFF);
        SetBinding(iID - CELL_KEYS, DEVICE_MOUSE, 0xFF);
    }
    InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
    bUpdate = 1;
}

Tile* ControlsMenu::GetCell(SInt32 aiRow, SInt32 aiCol)
{
    if (aiCol < 0)
        aiCol = 0;
    if (aiCol > 2)
        aiCol = 2;
    for (NiTListIterator node = pTiles[eListRect]->xChildren.GetHeadPos(); node;)
    {
        Tile* pRow = pTiles[eListRect]->xChildren.GetNext(node);
        if ((SInt32)pRow->GetFloat(Tile::eUser0) != aiRow)
            continue;
        Tile* apCells[3] = { pRow->GetChildByName("controls_template_keys"), pRow->GetChildByName("controls_template_pad"),
            pRow->GetChildByName("controls_template_joy") };
        // The requested column if clickable, else the closest clickable one (hotkey rows skip the keys cell).
        for (SInt32 i = aiCol; i >= 0; i--)
            if (apCells[i] && apCells[i]->GetFloat(Tile::eTarget) == 2.0f)
                return apCells[i];
        for (SInt32 i = aiCol + 1; i < 3; i++)
            if (apCells[i] && apCells[i]->GetFloat(Tile::eTarget) == 2.0f)
                return apCells[i];
        return apCells[aiCol] ? apCells[aiCol] : apCells[0];
    }
    return 0;
}

void ControlsMenu::ScrollToRow(SInt32 aiRow)
{
    SInt32 iTop = (SInt32)pTiles[eVerticalScrollBar]->GetFloat(Tile::eUser7);
    SInt32 iShown = (SInt32)pTiles[eVerticalScrollBar]->GetFloat(Tile::eUser8);
    SInt32 iDelta = 0;
    if (aiRow < iTop)
        iDelta = aiRow - iTop;
    else if (aiRow >= iTop + iShown)
        iDelta = aiRow - (iTop + iShown - 1);
    if (iDelta)   // as DoWheelMove
    {
        pTiles[eVerticalScrollMarker]->Set(Tile::eUser9, (float)iDelta);
        pTiles[eVerticalScrollMarker]->Set(Tile::eUser9, 0.0f);
    }
}

void ControlsMenu::FocusCell(Tile* apCell)
{
    if (!apCell)
        return;
    ScrollToRow((SInt32)apCell->GetParent()->GetFloat(Tile::eUser0));
    InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(apCell, 0xFDD, 0);
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059BA40 XB1.2.1 0x82302B48 PC1.2 0x0059B960 PC1.1 0x0058E4E0 PC1.0 0x0058E6E0 XB1.0 ?.
bool ControlsMenu::Create()
{
    Tile* pOld = (Tile*)Tile::GetMenuByClass(Interface::eControlsMenu);
    if (pOld)
        delete pOld;
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    float fDepth = Tile::GetMaximumDepth();
#ifdef VIBLIVION_SDL
    // loose beats the archives as the game resolves it (FileFinder, then Menu::CompressAndStoreXML's archive type)
    s_bModLayout = FileFinder::Locate("Data\\Menus\\Options\\controls_menu.xml", 0, 0, 4) == FileFinder::HARDDRIVE;
    Tile* pTile = s_bModLayout ? pManager->GetMenusRoot()->ReadFile("Data\\Menus\\Options\\controls_menu.xml")
                               : pManager->GetMenusRoot()->ReadXMLText("controls_menu.xml", kacControlsXML);
    Menu* pBase = pTile ? pTile->GetMenu() : 0;
#else
    Tile* pTile = pManager->GetMenusRoot()->ReadFile("Data\\Menus\\Options\\controls_menu.xml");
    Menu* pBase = pTile->GetMenu();
#endif
    if (!pBase)
        return false;
    if (pBase->GetClass() == 0x3FD)
    {
        pBase->SetMenuTile(dynamic_cast<TileMenu*>(pTile));
        ControlsMenu* pMenu = dynamic_cast<ControlsMenu*>(pBase);
#ifdef XENON
        if (!pMenu->IsWellFormedMenu())
            return false;
        if (pTile->GetFloat(Tile::eStackingType) == 6006.0f || pTile->GetFloat(Tile::eStackingType) == 102.0f)
            pTile->Set(Tile::eDepth, fDepth);
        pMenu->pTiles[4]->Set(Tile::eUser5, (fXenonVertLookSpeed.uValue.f - 200.0f) * 0.055555556f);
        pMenu->pTiles[4]->Set(Tile::eUser5, 0.0f);
        pMenu->pTiles[6]->Set(Tile::eUser5, (fXenonHorizLookSpeed.uValue.f - 200.0f) * 0.055555556f);
        pMenu->pTiles[6]->Set(Tile::eUser5, 0.0f);
        if (pMenu->pTiles[8])
            pMenu->SetOnOffText(pMenu->pTiles[8], bInvertYValues.uValue.b);
        if (pMenu->pTiles[9])
            pMenu->SetOnOffText(pMenu->pTiles[9], g_bXenonVibration);
        SInt32 iRow = 0;
        for (SInt32 i = 0; i < 35; i++)
        {
            if (!Controls::IsMappableAction(i))
                continue;
            Tile* pRow = pMenu->RenderTemplate(pMenu->pTiles[2], "xcontrols_template", 0);
            if (!pRow)
                continue;
            pRow->SetName(psUserActions[i] ? *psUserActions[i] : 0);
            pRow->Set(Tile::eID, (float)(i + 0xB));
            pRow->Set(Tile::eUser0, (float)iRow);
            iRow++;
            pRow->Set(Tile::eUser1, psUserActions[i] ? *psUserActions[i] : 0);
            pRow->Set(Tile::eHeight, pTile->GetFloat(Tile::eUser0));
            pRow->Set(Tile::eRed, pTile->GetFloat(Tile::eRed));
            pRow->Set(Tile::eGreen, pTile->GetFloat(Tile::eGreen));
            pRow->Set(Tile::eBlue, pTile->GetFloat(Tile::eBlue));
        }
        pMenu->pTiles[0]->Set(Tile::eUser5, -9999999.0f);
        pMenu->pTiles[0]->Set(Tile::eUser5, 0.0f);
        pMenu->fSaveValue[0] = pMenu->pTiles[0]->GetFloat(Tile::eUser3);
        pMenu->fSaveValue[1] = pMenu->pTiles[0]->GetFloat(Tile::eUser4);
        pMenu->bUpdate = 1;
        pBase->PrepForVisibility(0);
        return true;
#else
        if (!pMenu->GetNextActiveDevice())
            Interface::CreateMessageMenu(sNoDevice.uValue.str, 0, 1, sOk.uValue.str, 0);
        if (!pMenu->IsWellFormedMenu())
        {
            Warning("Controls Menu Creation Failed... Are your menu and art resources up to date?");
            return false;
        }
        if (pTile->GetFloat(Tile::eStackingType) == 6006.0f || pTile->GetFloat(Tile::eStackingType) == 102.0f)
            pTile->Set(Tile::eDepth, fDepth);
#ifdef VIBLIVION_SDL
        float fMousePos = fMouseSensitivity.uValue.f > 0.0f ? 100.0f * logf(fMouseSensitivity.uValue.f / 0.0005f) / logf(20.0f) : 0.0f;
        pMenu->pTiles[4]->Set(Tile::eUser5, fMousePos < 0.0f ? 0.0f : fMousePos > 100.0f ? 100.0f : fMousePos);
#else
        pMenu->pTiles[4]->Set(Tile::eUser5, (float)((fMouseSensitivity.uValue.f - 0.0005000000237487257f) / 0.009499999694526196f * 100.0f));
#endif
        pMenu->pTiles[4]->Set(Tile::eUser5, 0.0f);
        pMenu->SetOnOffText(pMenu->pTiles[6], bInvertYValues.uValue.b);
#ifdef VIBLIVION_SDL
        // Initialise option toggle labels (XML default is the "_onoff" placeholder string).
        if (!s_bModLayout)
        {
            pMenu->pSwapLook = Tile::SearchForTileByID(pMenu->GetMenuTile(), SWAP_LOOK_ID);   // cached: refreshes skip the tree walk
            if (pMenu->pSwapLook)
            {
                pMenu->SetOnOffText(pMenu->pSwapLook, bSwapJoystickLookAxes.uValue.b);
                pMenu->pSwapLook->Set(Tile::eTarget, ProbePadState() ? 2.0f : 1.0f);   // same rule as the stick-swap button
            }
            if (Tile* pSwapCaption = Tile::SearchForTileByName(pMenu->GetMenuTile(), "controls_swap_look_label"))
                pSwapCaption->Set(Tile::eString, LocalizedText("_swaplookaxes", "Swap Look Axes:"));
            if (Tile* pTypeCaption = Tile::SearchForTileByName(pMenu->GetMenuTile(), "controls_controller_type_label"))
                pTypeCaption->Set(Tile::eString, LocalizedText("_controllertype", "Controller Type:"));
            if (pMenu->pTiles[7])
            {
                // On = swapped: any move-left/right binding other than the default came from
                // the swap. Our text would overwrite a mod layout's own caption for this button.
                const bool bSwapped = iJoystickMoveLeftRight.uValue.i != 1;
                pMenu->SetOnOffText(pMenu->pTiles[7], bSwapped);
            }
        }
        s_iPadState = -1;   // the first IdleBindings re-probes and refreshes the pad rows
#endif
        if (!IsSchemeAvailable(appMain->GetControls(), DEVICE_JOYSTICK))
            pMenu->pTiles[7]->Set(Tile::eTarget, 1.0f);
        SInt32 iRow = 0;
#ifdef VIBLIVION_SDL  // every action, a cell per device
        for (SInt32 i = 0; i < kBindingRows && !s_bModLayout; i++)
        {
            Tile* pRow = pMenu->RenderTemplate(pMenu->pTiles[3], "controls_template", 0);
            if (!pRow)
                continue;
            pRow->Set(Tile::eUser8, (float)i);
            pRow->Set(Tile::eUser0, (float)iRow);
            iRow++;
            pRow->Set(Tile::eUser1, BindingLabel(i));
            pRow->Set(Tile::eHeight, pTile->GetFloat(Tile::eUser1));
            Tile* pKeys = pRow->GetChildByName("controls_template_keys");
            Tile* pPad = pRow->GetChildByName("controls_template_pad");
            Tile* pJoy = pRow->GetChildByName("controls_template_joy");
            if (pKeys)
                pKeys->Set(Tile::eID, (float)(i + CELL_KEYS));
            if (pPad)
                pPad->Set(Tile::eID, (float)(i + CELL_PAD));
            if (pJoy)
                pJoy->Set(Tile::eID, (float)(i + CELL_JOY));
        }
        char acKeys[96];
        _snprintf(acKeys, sizeof(acKeys) - 1, "%s & %s", *psDevice[DEVICE_KEYBOARD], *psDevice[DEVICE_MOUSE]);
        acKeys[sizeof(acKeys) - 1] = 0;
        pTile->Set(Tile::eUser6, acKeys);
        pTile->Set(Tile::eUser7, LocalizedText("_padheader", kpPadHeader));
        pTile->Set(Tile::eUser16, LocalizedText("_joystickheader", kpJoyHeader));
        pTile->Set(Tile::eUser9, LocalizedText("_clearcolumn", kpClear));
        pTile->Set(Tile::eUser10, LocalizedText("_deletehint", kpDeleteHint));
        pTile->Set(Tile::eUser11, LocalizedText("_padsensitivity", kpPadSensitivity));
        if (Tile* pPadSlider = s_bModLayout ? 0 : Tile::SearchForTileByID(pTile, PAD_SLIDER_ID))
        {
            float fRatio = fJoystickLookSensitivity.uValue.f / 0.002f;
            float fPos = fRatio > 0.0f ? 50.0f + 50.0f * logf(fRatio) / logf(4.0f) : 0.0f;
            pPadSlider->Set(Tile::eUser5, fPos < 0.0f ? 0.0f : fPos > 100.0f ? 100.0f : fPos);
            pPadSlider->Set(Tile::eUser5, 0.0f);
        }
        for (SInt32 i = 0; i < kBindingRows && s_bModLayout; i++)
#else
        for (SInt32 i = 0; i < kBindingRows; i++)
#endif
        {
            if (i < USERACTIONS_TOTAL_CONTROLS && !IsRemappableControl(i))
                continue;
            Tile* pList = pMenu->pTiles[3];
            Tile* pRow = pMenu->RenderTemplate(pList, "controls_template", 0);
            if (!pRow)
                continue;
            pRow->Set(Tile::eID, (float)(i + 0xE));
            pRow->Set(Tile::eUser0, (float)iRow);
            iRow++;
            pRow->Set(Tile::eUser1, BindingLabel(i));
            pRow->Set(Tile::eHeight, pTile->GetFloat(Tile::eUser1));
            pRow->Set(Tile::eRed, pTile->GetFloat(Tile::eRed));
            pRow->Set(Tile::eGreen, pTile->GetFloat(Tile::eGreen));
            pRow->Set(Tile::eBlue, pTile->GetFloat(Tile::eBlue));
        }
        pMenu->pTiles[1]->Set(Tile::eUser5, -9999999.0f);
        pMenu->pTiles[1]->Set(Tile::eUser5, 0.0f);
        pMenu->fSaveValue[0] = pMenu->pTiles[1]->GetFloat(Tile::eUser3);
        pMenu->fSaveValue[1] = pMenu->pTiles[1]->GetFloat(Tile::eUser4);
        pMenu->bUpdate = 1;
        pBase->PrepForVisibility(0);
        return true;
#endif
    }
    if (pBase->GetMenuTile())
        delete pBase;
    return false;
}
