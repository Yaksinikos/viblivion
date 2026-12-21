// Pad-driven menus on the PC: the dispatcher from pad buttons to InterfaceManager::DoGamepadEvent.
#include "Oblivion/Interface/GamepadUI.h"

#ifdef VIBLIVION_SDL
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/MenuManager.h"
#include "Oblivion/Interface/MenuShortcuts.h"
#include "Oblivion/Interface/Menus/MessageMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Interface/TileRect.h"
#include "Oblivion/Interface/TileText.h"
#include "Oblivion/Misc/Main.h"
#include "Port/Platform.h"
#include "TESShared/BSTimer.h"
#include "TESShared/MenuGameSettings.h"
#include "TESShared/Settings/Setting.h"
#include <stdio.h>
#include <string.h>

// XGamePad button indices (BSShared/XInputManager.cpp).
enum { PAD_UP = 1, PAD_DOWN = 2, PAD_RIGHT = 4, PAD_LEFT = 5, PAD_START = 6, PAD_BACK = 7, PAD_LS = 8, PAD_RS = 9,
       PAD_A = 10, PAD_B = 11, PAD_X = 12, PAD_Y = 13, PAD_RB = 14, PAD_LB = 15, PAD_LT = 16, PAD_RT = 17,
       PAD_LY = 18, PAD_LX = 21 };

// The menu cursor follows the stick at the map cursor's speed, between its deadzone and full travel.
extern SettingT<INISettingCollection> fXenonMenuStickMapCursorMaxSpeed;

SInt32 GamepadUI::PadButton(UInt8 button)
{
    static const UInt8 buttons[] = { PAD_A, PAD_B, PAD_X, PAD_Y, PAD_LB, PAD_RB, PAD_BACK, PAD_START, PAD_LS, PAD_RS, PAD_LT, PAD_RT };
    return button < 12 ? buttons[button] : PAD_A;
}

// Stick past half travel counts as a direction; it lets go below a third.
static const SInt32 kiStickOn = 16000;
static const SInt32 kiStickOff = 11000;
// Repeat: first after 0.35 s, then every 0.12 s, down to 0.05 s after a second and a half held.
static const float kfRepeatDelay = 0.35f;
static const float kfRepeatSlow = 0.12f;
static const float kfRepeatFast = 0.05f;
static const float kfRepeatRamp = 1.5f;

struct DirRepeat { bool bHeld; float fHeld; float fNext; };
static DirRepeat s_akDir[4];   // up, down, right, left

static const Interface::enumGamepadButtons kaeDir[4] = {
    Interface::eButtonDPadUp, Interface::eButtonDPadDown, Interface::eButtonDPadRight, Interface::eButtonDPadLeft };

// Buttons sent on their press; Back acts as B, as the 360's CheckMenuButton reads them together. Start is the
// pause key (Controls::GetUserAction, UACTN_OPTIONSMENU).
static const struct { SInt32 iPad; Interface::enumGamepadButtons eButton; } kaButtons[] = {
    { PAD_A, Interface::eButtonA }, { PAD_B, Interface::eButtonB }, { PAD_BACK, Interface::eButtonB },
    { PAD_X, Interface::eButtonX }, { PAD_Y, Interface::eButtonY }, { PAD_LB, Interface::eButtonLB },
    { PAD_RB, Interface::eButtonRB }, { PAD_LT, Interface::eButtonLT }, { PAD_RT, Interface::eButtonRT },
    { PAD_LS, Interface::eButtonLThumb }, { PAD_RS, Interface::eButtonRThumb } };

static bool Focusable(Tile* apTile);

static SInt32 CountFocusable(Tile* apTile)
{
    SInt32 iCount = 0;
    for (NiTListItem<Tile*>* pNode = apTile->xChildren.m_pkHead; pNode; pNode = pNode->m_pkNext)
    {
        Tile* pChild = pNode->m_element;
        if (!pChild || pChild->GetFloat(Tile::eVisible) == 1.0f)
            continue;
        iCount += Focusable(pChild) ? 1 : CountFocusable(pChild);
    }
    return iCount;
}

// B on a message box of one button (the 360 XML gives message boxes no B): that button, as A.
static Interface::enumGamepadButtons BackButton(Interface::enumGamepadButtons aeButton)
{
    if (aeButton != Interface::eButtonB)
        return aeButton;
    Menu* pFront = MenuManager::Instance(true)->GetFrontmostMenu();
    if (!pFront || pFront->GetClass() != Interface::eMessageMenu)
        return aeButton;
    SInt32 iButtons = 0;
    for (SInt32 iID = 4; iID <= 13; iID++)   // button_1..button_10; the unused ones are hidden
    {
        Tile* pButton = ((MessageMenu*)pFront)->GetTileByID(iID);
        if (pButton && pButton->GetFloat(Tile::eVisible) != 1.0f && pButton->IsVisible())
            iButtons++;
    }
    return iButtons == 1 ? Interface::eButtonA : aeButton;
}

void GamepadUI::Dispatch(InterfaceManager* apManager)
{
    Controls* pcontrols = appMain->GetControls();
    // The stick moves the 2D cursor in the menus, as on console. A raw pad never sets
    // bPadActive, so its stick is polled directly; its Button 1 clicks like the left mouse.
    if (Interface::GetMenuMode())
    {
        SInt32 iRX = 0, iRY = 0;
        float fFull;
        if (pcontrols->IsPadInUse())
        {
            pcontrols->GetStickAxes(2, &iRX, &iRY);   // the controller's right stick, +/-32767
            iRY = -iRY;   // the stick is up-positive, the cursor goes up when pushed up
            fFull = 32767.0f;
        }
        else
        {
            SInt32 iRaw = pcontrols->GetRawPadIndex();
            if (iRaw >= 0)
            {
                // These pads offer the stick pair that drives the menus as X/Y; the port fills
                // joystick axes at the DirectInput property range, +/-100.
                iRX = pcontrols->GetJoystickAxis(iRaw, 1);
                iRY = pcontrols->GetJoystickAxis(iRaw, 2);
            }
            fFull = 100.0f;
        }
        float fLen = sqrtf((float)(iRX * iRX + iRY * iRY)) / fFull;
        if (fLen > 0.03f)
        {
            if (fLen > 1.0f)
                fLen = 1.0f;
            float fSpeed = fXenonMenuStickMapCursorMaxSpeed.uValue.f * fLen * StickScale();
            InterfaceManager* pim = InterfaceManager::Instance(false, true);
            float fX = ((float)pim->GetCursorX() + (float)iRX / fFull * fSpeed) / (float)InterfaceManager::GetScreenWidth();
            float fY = ((float)pim->GetCursorY() + (float)iRY / fFull * fSpeed) / (float)InterfaceManager::GetScreenHeight();
            Interface::SetCursorPos(min(1.0f, max(0.0f, fX)), min(1.0f, max(0.0f, fY)));
        }
    }
    if (!pcontrols->IsPadInUse())
    {
        memset(s_akDir, 0, sizeof(s_akDir));
        return;
    }
    // Sample before dispatching: DoGamepadEvent clears what it consumed.
    UInt32 auiState[XInputManager::NUM_BUTTONS];
    for (SInt32 i = 0; i < XInputManager::NUM_BUTTONS; i++)
        auiState[i] = pcontrols->GetPadButtonState(i);
    SInt32 iLX = pcontrols->GetButtonValue(PAD_LX);
    SInt32 iLY = pcontrols->GetButtonValue(PAD_LY);
    float fDelta = appTimer.GetSeconds();
    if (fDelta > 0.1f)
        fDelta = 0.1f;

    // A menu opened over the focused one: the focus moves to it (mouse picks and menus closing leave it behind).
    Tile* pTopTile = Tile::GetMenuByClass(apManager->GetEnterStackTop());
    Menu* pTop = pTopTile ? pTopTile->GetMenu() : 0;
    Tile* pFocus = apManager->GetCurrentFocusTarget();
    if (pTop && pFocus && pFocus->GetMenu() != pTop)
    {
        apManager->SetCurrentFocusTarget(0, 0xFDD, 0);
        apManager->GetDefaultFocus();
    }

    // the 360 menus read their sticks and held buttons in DoGamepad(eButtonNone)
    apManager->DoGamepadEvent(Interface::eButtonNone);

    // Y held in the inventory or magic menu: the d-pad picks a quick key for the item (QuickKeysMenu reads it,
    // binding on the release) instead of moving the focus.
    bool bQuickKeys = (Interface::IsTopMenuID(Interface::eInventoryMenu) || Interface::IsTopMenuID(Interface::eMagicMenu))
        && (auiState[PAD_Y] & 1);
    if (bQuickKeys || ((auiState[PAD_Y] & 8) && !(auiState[PAD_Y] & 1)))   // held, or just let go
    {
        Tile* pQuickKeys = Tile::GetMenuByClass(Interface::eQuickKeysMenu);
        if (pQuickKeys && pQuickKeys->GetMenu())
            pQuickKeys->GetMenu()->DoGamepad(Interface::eButtonNone, 1.0f);
    }

    // The stick gives one direction, along its stronger axis.
    bool abStick[4] = { false, false, false, false };
    SInt32 iAbsX = iLX < 0 ? -iLX : iLX;
    SInt32 iAbsY = iLY < 0 ? -iLY : iLY;
    bool bVertical = iAbsY >= iAbsX;
    SInt32 iMag = bVertical ? iAbsY : iAbsX;
    SInt32 iStick = bVertical ? (iLY > 0 ? 0 : 1) : (iLX > 0 ? 2 : 3);
    if (iMag >= kiStickOn || (iMag >= kiStickOff && s_akDir[iStick].bHeld))
        abStick[iStick] = true;
    static const SInt32 kaiPad[4] = { PAD_UP, PAD_DOWN, PAD_RIGHT, PAD_LEFT };
    for (SInt32 i = 0; i < 4; i++)
    {
        DirRepeat& rDir = s_akDir[i];
        bool bDown = !bQuickKeys && ((auiState[kaiPad[i]] & 1) || abStick[i]);
        if (!bDown)
        {
            rDir.bHeld = false;
            continue;
        }
        bool bFire = false;
        if (!rDir.bHeld)
        {
            rDir.bHeld = true;
            rDir.fHeld = 0.0f;
            rDir.fNext = kfRepeatDelay;
            bFire = true;
        }
        else
        {
            rDir.fHeld += fDelta;
            if (rDir.fHeld >= rDir.fNext)
            {
                rDir.fNext += rDir.fHeld > kfRepeatRamp ? kfRepeatFast : kfRepeatSlow;
                bFire = true;
            }
        }
        if (bFire)
            apManager->DoGamepadEvent(kaeDir[i]);
    }
    for (UInt32 i = 0; i < sizeof(kaButtons) / sizeof(kaButtons[0]); i++)
    {
        if (auiState[kaButtons[i].iPad] & 0x10)
            apManager->DoGamepadEvent(BackButton(kaButtons[i].eButton));
    }
}

// A tile the d-pad may focus: shown, a click target, not marked unfocusable (xdefault -99).
static bool Focusable(Tile* apTile)
{
    return apTile->GetFloat(Tile::eTarget) == 2.0f && apTile->GetFloat(Tile::eXDefault) != -99.0f && apTile->IsVisible()
        && apTile->GetFloat(Tile::eWidth) > 0.0f && apTile->GetFloat(Tile::eHeight) > 0.0f;
}

// The tile's centre lies within each list (&xlist;) it is in: rows scrolled out of their pane are skipped.
static bool InsideParents(Tile* apTile)
{
    float fCX = apTile->GetRealX() + apTile->GetFloat(Tile::eWidth) * 0.5f;
    float fCY = apTile->GetRealY() + apTile->GetFloat(Tile::eHeight) * 0.5f;
    Tile* pMenuTile = apTile->GetMenuTile();
    for (Tile* pParent = apTile->GetParent(); pParent && pParent != pMenuTile; pParent = pParent->GetParent())
    {
        float fW = pParent->GetFloat(Tile::eWidth), fH = pParent->GetFloat(Tile::eHeight);
        if (fW <= 0.0f || fH <= 0.0f || pParent->GetFloat(Tile::eXList) != 108.0f)   // lists (&xlist;) only
            continue;
        float fX = pParent->GetRealX(), fY = pParent->GetRealY();
        if (fCX < fX || fCX > fX + fW || fCY < fY || fCY > fY + fH)
            return false;
    }
    return true;
}

struct SpatialSearch
{
    Tile* pFrom;
    float fX, fY, fW, fH;   // the focus rectangle
    SInt32 iDir;
    Tile* pBest;
    float fBest;
};

// Scores every focusable tile under apTile: distance along the direction plus twice the sideways offset, for
// tiles whose near edge lies past the focus's centre that way.
static void SpatialScan(Tile* apTile, SpatialSearch& arSearch)
{
    for (NiTListItem<Tile*>* pNode = apTile->xChildren.m_pkHead; pNode; pNode = pNode->m_pkNext)
    {
        Tile* pChild = pNode->m_element;
        if (!pChild || pChild->GetFloat(Tile::eVisible) == 1.0f)
            continue;
        if (pChild != arSearch.pFrom && Focusable(pChild) && !CountFocusable(pChild) && InsideParents(pChild))   // the innermost: rows, not their pane
        {
            float fX = pChild->GetRealX(), fY = pChild->GetRealY();
            float fW = pChild->GetFloat(Tile::eWidth), fH = pChild->GetFloat(Tile::eHeight);
            float fCX = fX + fW * 0.5f, fCY = fY + fH * 0.5f;
            float fFromCX = arSearch.fX + arSearch.fW * 0.5f, fFromCY = arSearch.fY + arSearch.fH * 0.5f;
            float fAlong = 0.0f, fSide = 0.0f;
            bool bAhead = false;
            switch (arSearch.iDir)
            {
            // the centre must lie past the focus's half size that way: a row's jitter is no step down
            case Interface::eButtonDPadUp:
                fAlong = fFromCY - (fY + fH);
                fSide = fCX - fFromCX;
                bAhead = fCY < fFromCY - arSearch.fH * 0.5f;
                break;
            case Interface::eButtonDPadDown:
                fAlong = fY - fFromCY;
                fSide = fCX - fFromCX;
                bAhead = fCY > fFromCY + arSearch.fH * 0.5f;
                break;
            case Interface::eButtonDPadLeft:
                fAlong = fFromCX - (fX + fW);
                fSide = fCY - fFromCY;
                bAhead = fCX < fFromCX - arSearch.fW * 0.5f;
                break;
            case Interface::eButtonDPadRight:
                fAlong = fX - fFromCX;
                fSide = fCY - fFromCY;
                bAhead = fCX > fFromCX + arSearch.fW * 0.5f;
                break;
            }
            // sideways moves stay on the row: the centre within the focus's height, and nothing far taller
            if ((arSearch.iDir == Interface::eButtonDPadLeft || arSearch.iDir == Interface::eButtonDPadRight)
                && ((fSide < 0.0f ? -fSide : fSide) > arSearch.fH || fH > arSearch.fH * 3.0f))
                bAhead = false;
            // a backdrop the focus sits on is no neighbour
            if (fX <= arSearch.fX && fY <= arSearch.fY && fX + fW >= arSearch.fX + arSearch.fW
                && fY + fH >= arSearch.fY + arSearch.fH)
                bAhead = false;
            if (bAhead)
            {
                if (fAlong < 0.0f)
                    fAlong = 0.0f;
                float fScore = fAlong + 2.0f * (fSide < 0.0f ? -fSide : fSide);
                if (!arSearch.pBest || fScore < arSearch.fBest)
                {
                    arSearch.pBest = pChild;
                    arSearch.fBest = fScore;
                }
            }
        }
        SpatialScan(pChild, arSearch);
    }
}

Tile* GamepadUI::SpatialNext(Tile* apFrom, Tile* apMenuTile, SInt32 aeDir)
{
    if (!apMenuTile)
        return 0;
    SpatialSearch kSearch;
    kSearch.pFrom = apFrom;
    kSearch.iDir = aeDir;
    kSearch.pBest = 0;
    kSearch.fBest = 0.0f;
    if (apFrom)
    {
        kSearch.fX = apFrom->GetRealX();
        kSearch.fY = apFrom->GetRealY();
        kSearch.fW = apFrom->GetFloat(Tile::eWidth);
        kSearch.fH = apFrom->GetFloat(Tile::eHeight);
    }
    else   // nothing focused: start from the menu's top left corner
    {
        kSearch.fX = apMenuTile->GetRealX() - 1.0f;
        kSearch.fY = apMenuTile->GetRealY() - 1.0f;
        kSearch.fW = kSearch.fH = 0.0f;
        kSearch.iDir = Interface::eButtonDPadDown;
    }
    SpatialScan(apMenuTile, kSearch);
    return kSearch.pBest;
}

// The Xbox values of the entities (XENON Tile::LoadTextTable); the PC ones are all 1 (false).
static const struct { const char* pEntity; const char* pTrait; SInt32 iXbox; } kaPadEntities[] = {
    { "&xbox;", "_padxbox", 2 }, { "&xboxhint;", "_padxboxhint", -99 },
    { "&xbuttona;", "_padxbuttona", 0xFF7 }, { "&xbuttonb;", "_padxbuttonb", 0xFF8 },
    { "&xbuttonx;", "_padxbuttonx", 0xFF9 }, { "&xbuttony;", "_padxbuttony", 0xFFA },
    { "&xbuttonlt;", "_padxbuttonlt", 0xFFB }, { "&xbuttonrt;", "_padxbuttonrt", 0xFFC },
    { "&xbuttonlb;", "_padxbuttonlb", 0xFFD }, { "&xbuttonrb;", "_padxbuttonrb", 0xFFE },
    { "&xbuttonls;", "_padxbuttonls", 0xFFF }, { "&xbuttonrs;", "_padxbuttonrs", 0x1000 } };

// Menus whose &xbox; branches lead to Xbox-only pages and rows (downloads, the short video list): kept PC,
// hints included.
static const char* const kapPCLayoutFiles[] = { "options_menu.xml", "video_menu.xml", "downloads_menu.xml" };

static SInt32 s_iHintsShown = -1;

const char* GamepadUI::PadEntityTrait(const char* apEntity, const char* apFile)
{
    for (UInt32 i = 0; i < sizeof(kaPadEntities) / sizeof(kaPadEntities[0]); i++)
    {
        if (_stricmp(apEntity, kaPadEntities[i].pEntity))
            continue;
        if (apFile)   // the button prefabs need &xbox; and &xbutton*; to agree: all stay PC there
        {
            const char* pBase = apFile;
            for (const char* p = apFile; *p; p++)
            {
                if (*p == '\\' || *p == '/')
                    pBase = p + 1;
            }
            for (UInt32 j = 0; j < sizeof(kapPCLayoutFiles) / sizeof(kapPCLayoutFiles[0]); j++)
            {
                if (!_stricmp(pBase, kapPCLayoutFiles[j]))
                    return 0;
            }
        }
        return kaPadEntities[i].pTrait;
    }
    return 0;
}

// The pad family whose glyphs show (port::PadFamily); the last pad used keeps it while the keys are in use.
static SInt32 s_iGlyphFamily = port::PAD_FAMILY_XBOX;
static const char* const kapGlyphFolder[] = { 0, "playstation", "nintendo", "steamdeck", "steamdeck" };   // Xbox keeps the game's art

// The game file name of a glyph texture (a path's last part), or 0.
static const char* GlyphName(const char* apFile)
{
    if (!apFile)
        return 0;
    const char* pBase = apFile;
    for (const char* p = apFile; *p; p++)
    {
        if (*p == '\\' || *p == '/')
            pBase = p + 1;
    }
    if (!_stricmp(pBase, "all_xbox_buttons.dds") || !_strnicmp(pBase, "icon_xbox_", 10))
        return pBase;
    return 0;
}

bool GamepadUI::GlyphTexture(const char* apFile, char* apOut, UInt32 auiSize)
{
    const char* pFolder = kapGlyphFolder[s_iGlyphFamily];
    const char* pName = pFolder ? GlyphName(apFile) : 0;
    const char* pDir = pName ? port::GlyphDir() : "";
    if (!*pDir)
        return false;
    char acName[64];
    strncpy(acName, pName, sizeof(acName) - 1);
    acName[sizeof(acName) - 1] = 0;
    _strlwr(acName);
    SInt32 iLen = _snprintf(apOut, auiSize, "%s%s/%s", pDir, pFolder, acName);
    return iLen >= 0 && (UInt32)iLen < auiSize;   // a cut path loads nothing
}

static const SInt32 kiTextureReload = 0x20;   // Tile::bfNeedsUpdate: reload the image's texture

// Marks the glyph images under apTile for a texture reload (Tile::UpdateTile reads the new family's file).
static void ReloadGlyphs(Tile* apTile)
{
    if (apTile->GetType() == Tile::eImage && GlyphName(apTile->GetString(Tile::eFilename)))
        apTile->SetNeedsUpdate(apTile->GetNeedsUpdate() | kiTextureReload);
    for (NiTListItem<Tile*>* pNode = apTile->xChildren.m_pkHead; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->m_element)
            ReloadGlyphs(pNode->m_element);
    }
}

void GamepadUI::UpdateHints(Tile* apRoot, bool abForce)
{
    Tile* pRoot = apRoot;
    if (!pRoot)
        return;
    Controls* pControls = appMain ? appMain->GetControls() : 0;
    if (pControls && pControls->IsPadInUse())
    {
        SInt32 iFamily = port::InputPadFamily(pControls->uiActivePad);
        if (iFamily != s_iGlyphFamily)
        {
            s_iGlyphFamily = iFamily;
            ReloadGlyphs(pRoot);
        }
    }
    SInt32 iShown = Controls::PadUI() ? 1 : 0;
    if (iShown == s_iHintsShown && !abForce)
        return;
    s_iHintsShown = iShown;
    for (UInt32 i = 0; i < sizeof(kaPadEntities) / sizeof(kaPadEntities[0]); i++)
        pRoot->Set(Tile::AddNewTrait(kaPadEntities[i].pTrait, -1), iShown ? (float)kaPadEntities[i].iXbox : 1.0f);
}

bool GamepadUI::HintsShown()
{
    return s_iHintsShown == 1;
}

namespace MenuShortcuts
{
// The same 44-unit lines, font and button sheet as xbox_floating_hint.xml. The
// menu owns the non-interactive tiles, so a page change hides them with it.
static Tile* HintText(Tile* row, const char* name, int x)
{
    Tile* text = new TileText(0);
    text->Init(row, name, 0);
    text->Set(Tile::eFont, 2);
    text->Set(Tile::eRed, 240);
    text->Set(Tile::eGreen, 240);
    text->Set(Tile::eBlue, 240);
    text->Set(Tile::eX, x);
    text->Set(Tile::eDepth, 1);
    return text;
}

static Tile* HintButton(Tile* row, const char* name, int center)
{
    Tile* image = new TileImage;
    image->Init(row, name, 0);
    image->Set(Tile::eFilename, "Menus\\Shared\\all_xbox_buttons.dds");
    image->Set(Tile::eWidth, 64);
    image->Set(Tile::eHeight, 64);
    image->Set(Tile::eX, center - 32);
    image->Set(Tile::eY, -14);
    return image;
}

static Tile* DirectChild(Tile* parent, const char* name)
{
    // The hint tiles are appended last. Never descend into a mod's item list.
    for (auto* node = parent->xChildren.m_pkTail; node; node = node->m_pkPrev)
    {
        Tile* child = node->m_element;
        if (child && child->GetName() && !strcmp(child->GetName(), name))
            return child;
    }
    return nullptr;
}

static Tile* HintRow(Tile* parent, const char* name)
{
    if (Tile* existing = DirectChild(parent, name))
        return existing;
    Tile* row = new TileRect;
    row->Init(parent, name, 0);
    row->Set(Tile::eLocus, 2);
    row->Set(Tile::eDepth, 5);
    HintText(row, "action", 40);
    HintText(row, "keys", 0);
    HintButton(row, "modifier", -76);
    HintText(row, "plus", -47)->Set(Tile::eString, "+");
    HintButton(row, "press", 0);
    HintButton(row, "alternate", -166);
    HintText(row, "either", -139)->Set(Tile::eString, "or");
    return row;
}

static void ModifierText(Action action, char* out, size_t size)
{
    const UInt8 key = Get(action, DEVICE_KEYBOARD), mouse = Get(action, DEVICE_MOUSE);
    const char* keyName = ModifierName(key);
    if (!keyName && key < 238 && psKeyboard[key])
        keyName = psKeyboard[key]->uValue.str;
    char number[16];
    if (key != 0xFF && (!keyName || !*keyName))
    {
        snprintf(number, sizeof(number), "%u", key);
        keyName = number;
    }
    if (mouse != 0xFF)
        snprintf(out, size, "%s%sM%u", keyName ? keyName : "", keyName ? "/" : "", mouse + 1);
    else
        snprintf(out, size, "%s", keyName ? keyName : "");
}

// TileText updates its width later in the frame. Measure font 2 when the
// binding or label changes so the first visible frame is already positioned.
static float HintWidth(const char* text)
{
    float width, height;
    FontManager::Instance()->GetFont(1)->GetStringDimensions(text, width, height, -1, 2147483648.0f, false, 0);
    return width;
}

static bool FillHint(Tile* row, Hint context, Action action, bool pad, const char* label)
{
    const bool spell = context == Hint::Spell;
    const bool drop = context == Hint::Drop;
    const Action other = spell ? TransferAll : action;
    // Cache the displayed bindings on the row. A switch of device, trade side
    // or binding refreshes it without formatting strings every frame.
    const auto binding = [pad](Action a) {
        return pad ? Get(a, DEVICE_JOYSTICK) : Get(a, DEVICE_KEYBOARD) * 256 + Get(a, DEVICE_MOUSE);
    };
    const int mode = 1 + int(context) * 2 + int(pad);
    if (row->GetFloat(Tile::eUser0) == mode && row->GetFloat(Tile::eUser1) == binding(action) &&
        row->GetFloat(Tile::eUser2) == binding(other))
        return row->GetFloat(Tile::eVisible) == 2;
    row->Set(Tile::eUser0, mode);
    row->Set(Tile::eUser1, binding(action));
    row->Set(Tile::eUser2, binding(other));
    const int unbound = pad ? 0xFF : 0xFFFF;
    const bool both = spell && binding(action) != unbound && binding(other) != unbound;
    const Action primary = binding(action) == unbound ? other : action;
    row->Set(Tile::eVisible, binding(primary) == unbound ? 1 : 2);
    if (binding(primary) == unbound)
        return false;
    row->Set(Tile::eUser3, HintWidth(label));
    DirectChild(row, "action")->Set(Tile::eString, label);
    DirectChild(row, "modifier")->Set(Tile::eVisible, pad ? 2 : 1);
    DirectChild(row, "plus")->Set(Tile::eVisible, pad ? 2 : 1);
    DirectChild(row, "press")->Set(Tile::eVisible, pad ? 2 : 1);
    DirectChild(row, "alternate")->Set(Tile::eVisible, pad && both ? 2 : 1);
    DirectChild(row, "either")->Set(Tile::eVisible, pad && both ? 2 : 1);
    Tile* keys = DirectChild(row, "keys");
    keys->Set(Tile::eVisible, pad ? 1 : 2);
    if (pad)
    {
        // LB, RB, LS and RS are columns 6 through 9 on each pad family's sheet.
        const auto crop = [](Action a) { int b = Get(a, DEVICE_JOYSTICK); return 64 * (b < 8 ? b + 2 : b); };
        DirectChild(row, "press")->Set(Tile::eCropx, drop ? 0 : 128); // X or A
        DirectChild(row, "modifier")->Set(Tile::eCropx, crop(both ? other : primary));
        if (both)
            DirectChild(row, "alternate")->Set(Tile::eCropx, crop(primary));
    }
    else
    {
        char first[64], second[64] = {}, chord[160];
        ModifierText(primary, first, sizeof(first));
        if (both)
            ModifierText(other, second, sizeof(second));
        snprintf(chord, sizeof(chord), "%s%s%s%s", drop ? "Shift+" : "", first, both ? "/" : "", second);
        keys->Set(Tile::eString, chord);
        keys->Set(Tile::eX, 20 - HintWidth(chord));
    }
    return true;
}

void UpdateHints(Tile* menu, Hint context)
{
    if (!menu)
        return;
    static const char* const labels[][2] = {
        {"Drop One", "Drop All"}, {"Store One", "Store All"}, {"Take One", "Take Stack"},
        {"Sell One", "Sell All"}, {"Buy One", "Buy All"}, {"Buy Spell", 0}
    };
    const bool pad = Controls::PadUI();
    const bool drop = context == Hint::Drop;
    const char* const* text = labels[int(context)];
    Tile* screen = InterfaceManager::Instance(false, true)->GetMenusRoot();
    if (!screen)
        return;
    // Keep the menu as owner, but put the rows below a zero-size parent at
    // (0,0) so their positions cannot change the extent used by QMenuFit.
    Tile* hints = DirectChild(menu, "shortcut_hints");
    if (!hints)
    {
        hints = new TileRect;
        hints->Init(menu, "shortcut_hints", 0);
        hints->Set(Tile::eLocus, 2);
    }
    // Menu fitting scales about the canvas centre. Convert the screen's
    // safe edges to local coordinates before applying the row spacing.
    const float fit = InterfaceManager::QMenuFit(menu);
    const float cx = screen->GetFloat(Tile::eWidth) * 0.5f;
    const float cy = screen->GetFloat(Tile::eHeight) * 0.5f;
    const float right = cx + (cx - 2 * screen->GetFloat(Tile::eCropx)) / fit;
    float bottom = cy + (cy - 2 * screen->GetFloat(Tile::eCropy)) / fit + 15;
    float x = right - 40;
    if (drop && pad)
    {
        if (Tile* original = DirectChild(menu, "inv_xbox_hints"))
        {
            x = original->GetFloat(Tile::eX);
            bottom = original->GetFloat(Tile::eY);
        }
    }
    Tile* rows[2] = { HintRow(hints, "shortcut_one"), text[1] ? HintRow(hints, "shortcut_all") : nullptr };
    for (int i = 1; i >= 0; --i)
    {
        Tile* row = rows[i];
        if (!row || !FillHint(row, context, Action((drop ? DropOne : TransferOne) + i), pad, text[i]))
            continue;
        const float limit = right - 40 - row->GetFloat(Tile::eUser3);
        if (x > limit)
            x = limit;
        bottom -= 44;
        row->Set(Tile::eY, bottom);
    }
    for (Tile* row : rows)
        if (row)
            row->Set(Tile::eX, x);
}
}

float GamepadUI::StickScale()
{
    float fScale = appTimer.GetSeconds() * 30.0f;
    return fScale < 2.0f ? fScale : 2.0f;
}

void GamepadUI::Describe(char* apBuffer, UInt32 auiSize)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    SInt32 iTop = Interface::GetTopMenuID();
    Tile* pMenuTile = Tile::GetMenuByClass(iTop);
    static const Interface::enumMenus kaeMainFour[4] = { Interface::eStatsMenu, Interface::eInventoryMenu,
                                                         Interface::eMagicMenu, Interface::eMapMenu };
    for (SInt32 i = 0; iTop == 1 && i < 4; i++)   // the menu pages: the one showing
    {
        if (Interface::IsMenuIDVisible(kaeMainFour[i], 0))
            pMenuTile = Tile::GetMenuByClass(kaeMainFour[i]);
    }
    Tile* pFocus = pim ? pim->GetCurrentFocusTarget() : 0;
    if (!pFocus && pim)
        pFocus = pim->pOverTileTarget;   // under the cursor (the map's stick cursor)
    const char* pText = 0;
    if (pFocus)
    {
        pText = pFocus->GetString(Tile::eString);
        for (NiTListItem<Tile*>* pNode = pFocus->xChildren.m_pkHead; (!pText || !*pText) && pNode; pNode = pNode->m_pkNext)
            pText = pNode->m_element ? pNode->m_element->GetString(Tile::eString) : 0;
    }
    _snprintf(apBuffer, auiSize - 1, "[%s%s] menu %d %s focus %s id %d '%.40s'", Controls::PadUI() ? "pad" : "keys",
        HintsShown() ? " hints" : "", iTop, pMenuTile ? pMenuTile->GetName() : "-",
        pFocus ? pFocus->GetName() : "-", pFocus ? (SInt32)pFocus->GetFloat(Tile::eID) : 0, pText ? pText : "");
    apBuffer[auiSize - 1] = 0;
}
#endif
