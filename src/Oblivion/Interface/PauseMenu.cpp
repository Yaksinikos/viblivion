// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/PauseMenu.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/LoadMenu.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/SaveMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/PauseMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESWorldSpace.h"
#include "Types.h"
#include <windows.h>
#include "Oblivion/Interface/Menus/VideoMenu.h"

// GLOBAL PC1.2.1 0x00B38D08 XB1.2.1 ? PC1.2 0x00B38D08 PC1.1 0x00AF7A4C PC1.0 0x00ADEA70 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCancel;
// GLOBAL PC1.2.1 0x00B38C58 XB1.2.1 ? PC1.2 0x00B38C58 PC1.1 0x00AF810C PC1.0 0x00ADF518 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sExitGameAffirm;
// GLOBAL PC1.2.1 0x00B38CA8 XB1.2.1 ? PC1.2 0x00B38CA8 PC1.1 0x00AF7858 PC1.0 0x00ADEC20 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMainMenu;
// GLOBAL PC1.2.1 0x00B38C98 XB1.2.1 ? PC1.2 0x00B38C98 PC1.1 0x00AF7808 PC1.0 0x00ADF230 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sReturnToMainMenu;

// Opens the load menu.
// Opens the options menu.
// Opens the save menu.

// FUNCTION PC1.2.1 0x005BDA60 XB1.2.1 0x82336058 PC1.2 0x005BD930 PC1.1 0x005AF0C0 PC1.0 0x005AF3E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005BD960 XB1.2.1 ? PC1.2 0x005BD830 PC1.1 0x005AEDB0 PC1.0 0x005AF0C0 XB1.0 ?.
PauseMenu::PauseMenu()
{
    pReturnButton = 0;
    pSaveButton = 0;
    pLoadButton = 0;
    pOptionsButton = 0;
    pQuitButton = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BD990 XB1.2.1 0x82336558 PC1.2 0x005BD860 PC1.1 0x005AEF30 PC1.0 0x005AF240 XB1.0 ?.
void PauseMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 3)
        pReturnButton = apTile;
    else if (aiID == 4)
        pSaveButton = apTile;
    else if (aiID == 5)
        pLoadButton = apTile;
    else if (aiID == 7)
        pOptionsButton = apTile;
    else if (aiID == 8)
        pQuitButton = apTile;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005BDE70 XB1.2.1 0x82336630 PC1.2 0x005BDD40 PC1.1 0x005AF300 PC1.0 0x005AF620 XB1.0 ?.
void PauseMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    Tile* menu_tile = (Tile*)Tile::GetMenuByClass(Interface::ePauseMenu);
    if (!menu_tile)
        return;
    Menu* pmenu = menu_tile->GetMenu();
    PauseMenu* pme;
    if (!pmenu || !(pme = dynamic_cast<PauseMenu*>(pmenu)))
        return;
    if (aiID == 3)
    {
        if (pPlayer && !pPlayer->IsDead(false))
            Close();
    }
    else if (aiID == 5)
    {
        DoLeave(5, apTarget);
        Hide();
        LoadgameMenu::Create(0);
    }
    else if (aiID == 4)
    {
        DoLeave(4, apTarget);
        Hide();
        SaveMenu::Create();
    }
    else if (aiID == 7)
    {
        DoLeave(7, apTarget);
        Hide();
        OptionsMenu::Create();
    }
    else if (aiID == 8)
    {
        Interface::CreateMessageMenu(sReturnToMainMenu.uValue.str, ClickButtonCancel, 1, sCancel.uValue.str, sMainMenu.uValue.str, sExitGameAffirm.uValue.str, (const char*)0);
        DoLeave(8, apTarget);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BDFA0 XB1.2.1 0x823367D8 PC1.2 0x005BDE70 PC1.1 0x005AF020 PC1.0 0x005AF340 XB1.0 ?.
bool PauseMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    if (Interface::IsTopMenuID(Interface::ePauseMenu) && aiButton == Interface::eButtonStart && pPlayer && !pPlayer->IsDead(false))
    {
        Close();
        return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BD9F0 XB1.2.1 0x82336870 PC1.2 0x005BD8C0 PC1.1 0x005AF060 PC1.0 0x005AF380 XB1.0 ?.
void PauseMenu::Hide()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::ePauseMenu);
    if (tile)
    {
        Menu* menu = tile->GetMenu();
        if (menu)
            menu->StartFadeOut();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BDA20 XB1.2.1 0x823368C0 PC1.2 0x005BD8F0 PC1.1 0x005AF090 PC1.0 0x005AF3B0 XB1.0 ?.
void PauseMenu::Show()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::ePauseMenu);
    if (tile)
    {
        Menu* menu = tile->GetMenu();
        if (menu)
            menu->StartFadeIn();
    }
}

// Returns the pressed message box button.

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005BDDE0 XB1.2.1 0x823365A8 PC1.2 0x005BDCB0 PC1.1 0x005AEF80 PC1.0 0x005AF290 XB1.0 ?.
void PauseMenu::ClickButtonCancel()
{
    char cbutton = Interface::GetMessageMenuResult();
    if (cbutton == 2)
    {
        float fSectionPercentage[4] = { 1.0f, 0.0f, 0.0f, 0.0f };
        Interface::SetSectionPercentages(fSectionPercentage);
        Interface::CloseAllSupportMenus(0);
        tes->ShowLoadingMenu(true, 0, 0);
        appMain->bResetGame = true;
    }
    else if (cbutton == 3)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        pim->GetMenusRoot()->GetModel()->SetAppCulled(true);
        pim->GetCursor()->GetModel()->SetAppCulled(true);
        pim->Click(0);
        appMain->bQuitGame = 1;
    }
}

// GLOBAL PC1.2.1 0x00B02D70 XB1.2.1 ? PC1.2 0x00B02D70 PC1.1 0x00AEAB18 PC1.0 0x00AD5208 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDisplayLODLandINI;
extern SettingT<GameSettingCollection> sLoadingLOD;
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005BDCD0 XB1.2.1 0x823364A0 PC1.2 0x005BDBA0 PC1.1 0x005AEE00 PC1.0 0x005AF110 XB1.0 ?.
void PauseMenu::Close()
{
    if (VideoMenu::GetLODChangedStatus() && tes->GetWorldSpace())
    {
        if (!tes->GetInterior() && tes->GetWorldSpace()->GetDistantLODFlag(DLOD_HAS_LAND) && bDisplayLODLandINI.uValue.b)
        {
            Interface::CreateMessageMenu(sLoadingLOD.uValue.str, 0, 0, 0, (const char*)0);
            DWORD istartTime = GetTickCount();
            while (GetTickCount() < istartTime + 1000)
            {
                Interface::PreIdleStuff();
                Interface::PostIdleStuff();
                appMain->Swap();
            }
            TESTerrainLODManager::SetLandLODEnableWithForceLoad(true);
            Interface::CloseMessageMenu();
        }
        else
            TESTerrainLODManager::SetLandLODEnableWithForceLoad(false);
    }
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::ePauseMenu);
    if (!ptile)
        return;
    Menu* pme = ptile->GetMenu();
    if (!pme || pPlayer->IsDead(false))
        return;
    ptile->Set(0x1772, 2.0f);
    pme->StartFadeOut();
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005AEF00 PC1.0 0x005AF210 XB1.0 ?.
inline bool PauseMenu::IsWellFormedMenu()
{
    if (pReturnButton && pLoadButton && pSaveButton && pOptionsButton && pQuitButton)
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BDA90 XB1.2.1 0x823360C0 PC1.2 0x005BD960 PC1.1 0x005AF0E0 PC1.0 0x005AF400 XB1.0 ?.
bool PauseMenu::Create()
{
    NiTList<Tile*>& kChildren = InterfaceManager::Instance(false, true)->GetMenusRoot()->xChildren;
    NiTListIterator kPos = kChildren.GetHeadPos();
    while (kPos)
    {
        Tile* pChild = kChildren.GetNext(kPos);
        if (!pChild)
            continue;
        Menu* pMenu = pChild->GetMenu();
        if (pMenu && pMenu->GetMenuTile() && (pMenu->xFadeState == Menu::FADING_IN || pMenu->xFadeState == Menu::FADING_OUT) && pChild->GetFloat(Tile::eStackingType) != 6008.0f)
            return false;
    }
    Tile* pOld = (Tile*)Tile::GetMenuByClass(Interface::ePauseMenu);
    if (pOld)
        delete pOld;
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    float fDepth = Tile::GetMaximumDepth();
    Tile* pTile = pManager->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\Options\\pause_menu.xml");
    Menu* pBase = pTile->GetMenu();
    if (!pBase)
        return false;
    if (pBase->GetClass() == 0x3F5)
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_CANCEL);
        pBase->SetMenuTile(dynamic_cast<TileMenu*>(pTile));
        PauseMenu* pPause = dynamic_cast<PauseMenu*>(pBase);
        if (!pPause->IsWellFormedMenu())
        {
            Warning("Pause Menu Creation Failed... Are your menu and art resources up to date?");
            return false;
        }
        if (pTile->GetFloat(Tile::eStackingType) == 6006.0f || pTile->GetFloat(Tile::eStackingType) == 102.0f)
            pTile->Set(Tile::eDepth, fDepth);
        if (!pSaveLoadGame->GetSavingAllowed())
            pPause->pSaveButton->Set(Tile::eTarget, 1.0f);
        if (Interface::GetMenuModeType() == Interface::eLoadMenu)
            pPause->pLoadButton->Set(Tile::eTarget, 1.0f);
        if (!pPlayer || pPlayer->IsDead(false))
            pPause->pReturnButton->Set(Tile::eUser1, 1.0f);
        if (QuickKeysMenu::bMenuVisible)
            QuickKeysMenu::HideSelectionMenu();
        pBase->PrepForVisibility(0);
        return true;
    }
    if (pBase->GetMenuTile())
        delete pBase;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BD9E0 XB1.2.1 ? PC1.2 0x005BD8B0 PC1.1 F0x005A7310 PC1.0 0x005AF330 XB1.0 ?.
void PauseMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
}
