// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/ContainerMenu.cpp).
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks_Menu.h"
#endif
#include "OblivionVersion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include <intrin.h>
#include <mbstring.h>
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/MenuShortcuts.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/MagicPopupMenu.h"
#include "Oblivion/Interface/Menus/NegotiateMenu.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/QuantityMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESWeightForm.h"
#include "Types.h"
#include "TESShared/GlobalFunc.h"

// Form by editor ID.
// GLOBAL PC1.2.1 0x00B38B10 XB1.2.1 ? PC1.2 0x00B38B10 PC1.1 0x00AF7A7C PC1.0 0x00ADF960 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sGetAllConfiscatedItems;
class ContainerItemAndIndex;

// FUNCTION PC1.2.1 0x00598670 XB1.2.1 0x823029B8 PC1.2 0x005985D0 PC1.1 0x0058BC30 PC1.0 0x0058BE90 XB1.0 ?.
template <>
NiTPointerListBase<DFALL<ContainerItemAndIndex * >, ContainerItemAndIndex * >::~NiTPointerListBase()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x00597AF0 XB1.2.1 0x822FC938 PC1.2 0x00597A50 PC1.1 0x0058B2E0 PC1.0 0x0058B540 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B278 XB1.2.1 ? PC1.2 0x00B3B278 PC1.1 0x00AFBCA8 PC1.0 0x00AE2700 XB1.0 ?. Name src: OR PDB
bool bTakeAll;

// FUNCTION PC1.2.1 0x00597A90 XB1.2.1 ? PC1.2 0x005979F0 PC1.1 0x0058A620 PC1.0 0x0058A800 XB1.0 ?.
ContainerMenu::ContainerMenu()
{
    pScrollBar = 0;
    pScrollMarker = 0;
    pItemList = 0;
    pFocus = 0;
    pHeader = 0;
    pLastFocus = 0;
    pContainer = 0;
    iSavedPlayerScroll = 0;
    iSavedContainerScroll = 0;
    bIsBarter = false;
    bIsDialogue = false;
    fScrollOffset = 0.0f;
    bWaitingForQuantity = false;
    bBarterWasMade = false;
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    // 1.0 leaves bShowPlayersInv uninitialised.
    bShowPlayersInv = false;
#endif
    iFilterFor = 15;
    bContainerShown = true;
    bTakeAll = false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00597A40 XB1.2.1 ? PC1.2 0x005979A0 PC1.1 0x0058A5E0 PC1.0 0x0058A7C0 XB1.0 ?.
CPP_INLINE void MenuSort::SetCol(UInt32 column)
{
    if (column < 0x80)
        ucData = (ucData & 0x80) | column;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00597940 XB1.2.1 0x822FD2C0 PC1.2 0x005978A0 PC1.1 0x0058A790 PC1.0 0x0058A970 XB1.0 ?.
void ContainerMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 11:
        pScrollBar = apTile;
        break;
    case 12:
        pScrollMarker = apTile;
        break;
    case 13:
        pItemList = apTile;
        break;
    case 14:
        pFocus = apTile;
        break;
    case 15:
        pHeader = apTile;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00597B80 XB1.2.1 0x822FD320 PC1.2 0x00597AE0 PC1.1 0x0058A7F0 PC1.0 0x0058A9D0 XB1.0 ?.
void ContainerMenu::DoDownClick(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    int v = pim->GetCursorY();
    fScrollOffset = pScrollMarker->GetRealY() - v;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00597BD0 XB1.2.1 0x822FD3A8 PC1.2 0x00597B30 PC1.1 0x0058A840 PC1.0 0x0058AA20 XB1.0 ?.
void ContainerMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0xC)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        int v = pim->GetCursorY();
        float imarker = ((fScrollOffset + v) - pScrollBar->GetRealY()) / pScrollMarker->GetFloat(Tile::eUser8);
        pScrollMarker->Set(Tile::eUser9, -1000000000.0f);
        pScrollMarker->Set(Tile::eUser9, (float)(int)imarker);
        pScrollMarker->Set(Tile::eUser9, 0.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00598190 XB1.2.1 0x822FF848 PC1.2 0x005980F0 PC1.1 0x0058AD90 PC1.0 0x0058AF70 XB1.0 ?.
void ContainerMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    Interface::HideMagicPopupMenu();
    pLastFocus = 0;
    if (pFocus)
    {
        pFocus->Set(Tile::eVisible, 1.0f);
        InterfaceManager::Instance(0, 1)->pMouseOverTarget = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005981D0 XB1.2.1 0x822FF8E8 PC1.2 0x00598130 PC1.1 0x0058ADD0 PC1.0 0x0058AFB0 XB1.0 ?.
void ContainerMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    SInt32 iold_y = (SInt32)pScrollBar->GetFloat(Tile::eUser7);
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    SInt32 scroll = (SInt32)pim->GetMouseWheel() / 120;
    pScrollMarker->Set(Tile::eUser9, (float)-scroll);
    pScrollMarker->Set(Tile::eUser9, 0.0f);
    if (iold_y != pScrollBar->GetFloat(Tile::eUser7))
    {
        DoLeave(aiID, (Tile*)apTarget);
        InterfaceManager::Instance(false, true)->ClearOverTileTarget(false);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00598710 XB1.2.1 0x822FFA80 PC1.2 0x00598630 PC1.1 0x0058B300 PC1.0 0x0058B560 XB1.0 ?.
void ContainerMenu::DoIdle()
{
#ifdef VIBLIVION_SDL
    using MenuShortcuts::Hint;
    MenuShortcuts::UpdateHints(pMenu, bIsBarter ? (bContainerShown ? Hint::Buy : Hint::Sell)
                                               : (bContainerShown ? Hint::Take : Hint::Store));
#endif
    if ((appMain->GetControls()->GetUserAction(UACTN_ACTIVATE, TF_PRESSED) && appMain->GetControls()->cControlMap[0][5] != 0x1C
#ifdef VIBLIVION_SDL
            && !PAD_UI()   // a pad's Activate is the same button that takes the selected item
#endif
            )
        || (appMain->GetControls()->GetUserAction(UACTN_MENUMODE, TF_PRESSED) && appMain->GetControls()->cControlMap[0][0xF] != 0x1C
#ifdef VIBLIVION_SDL
            && !PAD_UI()
#endif
            ))
    {
        if (Interface::IsTopMenuID(Interface::eContainerMenu) && !Interface::IsConsoleVisible())
            Close();
    }
    if (bIsBarter && bContainerShown)
        this->pMenu->Set(Tile::eUser25, 2.0f);
    else
        this->pMenu->Set(Tile::eUser25, 1.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005979A0 XB1.2.1 0x822FFB08 PC1.2 0x00597900 PC1.1 0x0058AE90 PC1.0 0x0058B070 XB1.0 ?.
bool ContainerMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    if (Interface::IsTopMenuID(Interface::eContainerMenu))
    {
        if (aiButton == Interface::eButtonLT)
        {
            if (afValue >= 1.0)
            {
#if OBLIVION_VERSION >= OBLIVION_1_1_425
                bShowPlayersInv = true;
#endif
                DoClick(0x2A, 0);
                return true;
            }
        }
        else if (aiButton == Interface::eButtonRT)
        {
            if (afValue >= 1.0)
            {
#if OBLIVION_VERSION >= OBLIVION_1_1_425
                bShowPlayersInv = false;
#endif
                DoClick(0x2B, 0);
                return true;
            }
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00598640 XB1.2.1 ? PC1.2 0x005985A0 PC1.1 0x0058B280 PC1.0 0x0058B450 XB1.0 ?.
void ContainerMenu::QuantityDone()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eContainerMenu);
    if (tile)
    {
        ContainerMenu* menu = (ContainerMenu*)tile->GetMenu();
        if (menu)
            menu->bWaitingForQuantity = false;
    }
}

// Item tooltips. Names unknown.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00597D00 XB1.2.1 0x822FF0A8 PC1.2 0x00597C60 PC1.1 0x0058A960 PC1.0 0x0058AB40 XB1.0 ?.
void ContainerMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (aiID != 0x33 && (aiID < 0x10 || aiID > 0x14))
        return;
#else
    if (aiID != 0x33 && (UInt32)(aiID - 0x10) > 4)
        return;
#endif
    if (!apTarget)
        return;
    if (aiID == 0x10 && !apTarget->IsVisible())
    {
        apTarget = Tile::GetTileByName(apTarget, "cont_p4p5_header_text");
        InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(apTarget, 0xFDD, 0);
    }
    pLastFocus = 0;
    Interface::HideMagicPopupMenu();
    if (apTarget && pFocus)
    {
#ifndef XENON
        InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
#endif
        SInt32 iinset = (SInt32)apTarget->GetFloat(Tile::eFocusInset);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float icenterOffset;
#else
        double icenterOffset;
#endif
        if (apTarget->GetFloat(Tile::eJustify) == 2.0f)
            icenterOffset = apTarget->GetFloat(Tile::eWidth) * 0.5f;
        else
            icenterOffset = 0.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float y = apTarget->GetRealDepth() - 0.5f;
#else
        double y = apTarget->GetRealDepth() - 0.5f;
#endif
        pFocus->Set(Tile::eDepth, (float)(y - pFocus->GetMenuTile()->GetRealDepth()));
        float border = (float)(iinset * 2);
        pFocus->Set(Tile::eWidth, apTarget->GetFloat(Tile::eWidth) - border);
        pFocus->Set(Tile::eHeight, apTarget->GetFloat(Tile::eHeight) - border);
        float fOffset = (float)iinset;
        pFocus->Set(Tile::eX, apTarget->GetRealX() + fOffset - (SInt32)icenterOffset);
        pFocus->Set(Tile::eY, apTarget->GetRealY() + fOffset);
        pFocus->Set(Tile::eVisible, 2.0f);
        pLastFocus = (Tile*)apTarget;
        if (aiID != 0x33)
            return;
        if (bContainerShown)
            iContainerListPos = (SInt32)apTarget->GetFloat(Tile::eListIndex);
        else
            iPlayerListPos = (SInt32)apTarget->GetFloat(Tile::eListIndex);
        SInt32 iindex = (SInt32)apTarget->GetFloat(Tile::eUser11);
        ItemChange* pitem = !this->bContainerShown ? pPlayer->GetInventoryItem(iindex, 0) : pContainer->GetInventoryItem(iindex, bIsBarter);
        if (pitem)
        {
            TESBoundObject* type1 = (TESBoundObject*)pitem->GetContainerObject();
            TESObjectBOOK* pbook = dynamic_cast<TESObjectBOOK*>(type1);
            TESBoundObject* type2 = (TESBoundObject*)pitem->GetContainerObject();
            TESEnchantableForm* penchitem = dynamic_cast<TESEnchantableForm*>(type2);
            TESBoundObject* type3 = (TESBoundObject*)pitem->GetContainerObject();
            MagicItem* pmagic = dynamic_cast<MagicItem*>(type3);
            float fMagPopX = this->pMenu->GetFloat(Tile::eUser10);
            Tile* menuTile = this->pMenu;
            float fdepth = (float)(menuTile->GetFloat(Tile::eUser23) + menuTile->GetRealDepth());
            InterfaceManager::Instance(false, true);
            menuTile = this->pMenu;
            float fbottom = (float)(InterfaceManager::GetScreenHeight() - menuTile->GetFloat(Tile::eUser22));
            if (pbook && pbook->GetScroll() && pbook->GetFormEnchanting())
                Interface::ShowMagicPopupMenu(pbook->GetFormEnchanting(), fMagPopX, apTarget->GetRealY(), fbottom, 0, fdepth);
            else if (penchitem && penchitem->GetFormEnchanting())
                Interface::ShowMagicPopupMenu(penchitem->GetFormEnchanting(), fMagPopX, apTarget->GetRealY(), fbottom, pitem, fdepth);
            else if (pmagic)
                Interface::ShowMagicPopupMenu(pmagic, fMagPopX, apTarget->GetRealY(), fbottom, pitem, fdepth);
            else
            {
                UInt8 type = pitem->GetContainerObject()->GetFormType();
                if (type == 0x26 || type == 0x2A || type == 0x21 || type == 0x14)
                    Interface::ShowMagicPopupMenu(pitem, fMagPopX, apTarget->GetRealY(), fbottom, fdepth);
                else
                    Interface::HideMagicPopupMenu();
            }
            delete pitem;
        }
        else if (pFocus)
        {
            pFocus->Set(Tile::eVisible, 1.0f);
            InterfaceManager::Instance(false, true)->pMouseOverTarget = 0;
        }
    }
    else if (pFocus)
    {
        pFocus->Set(Tile::eVisible, 1.0f);
        InterfaceManager::Instance(false, true)->pMouseOverTarget = 0;
    }
}

// Transfer confirmation callback.
// Item that cannot be dropped.
// Disposition change for a gold amount.
// Pickpocket chance.
namespace AiFormulas { SInt32 ComputePickpocketSuccess(SInt32 aiThief, SInt32 aiVictim, float afValue); }
extern void (SendInitFlowMessage)(const char* format, ...);

// Data handler helpers.
// Type location src: inferred.
class ContainerDataHandler : public TESDataHandler
{
};

// FUNCTION PC1.2.1 0x005978D0 XB1.2.1 ? PC1.2 0x00597830 PC1.1 0x0058A690 PC1.0 0x0058A870 XB1.0 ?.
ContainerMenu::~ContainerMenu()
{
    static_cast<ContainerDataHandler*>(pDataHandler)->ClearBarterContainer();
}

// GLOBAL PC1.2.1 0x00B3B279 XB1.2.1 ? PC1.2 0x00B3B279 PC1.1 0x00AFBCB0 PC1.0 0x00AE2708 XB1.0 ?. Name src: OR PDB
bool bSendPickAlarmOnClose;
// GLOBAL PC1.2.1 0x00B3B27A XB1.2.1 ? PC1.2 0x00B3B27A PC1.1 0x00AFBCB1 PC1.0 0x00AE2709 XB1.0 ?. Name src: OR PDB
bool bAgreedtobuy;
// GLOBAL PC1.2.1 0x00B13E90 XB1.2.1 ? PC1.2 0x00B13E90 PC1.1 0x00AD494C PC1.0 0x00ABF35C XB1.0 ?. Name src: OR PDB
bool bstealing = true;
// GLOBAL PC1.2.1 0x00B3B288 XB1.2.1 ? PC1.2 0x00B3B288 PC1.1 0x00AFBD14 PC1.0 0x00AE276C XB1.0 ?. Name src: inferred
bool g_bGiveAwayConfirm;
// GLOBAL PC1.2.1 0x00B3B27C XB1.2.1 ? PC1.2 0x00B3B27C PC1.1 0x00AFBCAC PC1.0 0x00AE2704 XB1.0 ?. Name src: OR PDB
SInt32 ivaluestolen;
// GLOBAL PC1.2.1 0x00B3B280 XB1.2.1 ? PC1.2 0x00B3B280 PC1.1 0x00AFBCB4 PC1.0 0x00AE270C XB1.0 ?. Name src: OR PDB
Tile* pBarterTile;
#ifndef VIBLIVION
// GLOBAL PC1.2.1 0x00B3B284 XB1.2.1 ? PC1.2 0x00B3B284 PC1.1 0x00AFBCB8 PC1.0 0x00AE2710 XB1.0 ?. Name src: OR PDB
UInt32 iID;
#endif

// GLOBAL PC1.2.1 0x00B13E94 XB1.2.1 ? PC1.2 0x00B13E94 PC1.1 0x00AD4950 PC1.0 0x00ABF360 XB1.0 ?. Name src: OR PDB
SInt32 ContainerMenu::iNumberItemschoose = -1;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void ContainerMenu::ResetQuantities()
{
    ContainerMenu::iNumberItemschoose = -1;
}

#ifdef VIBLIVION
static void ClearBarter()
{
    pBarterTile = 0;
    g_bGiveAwayConfirm = false;
    bAgreedtobuy = false;
    ContainerMenu::iNumberItemschoose = -1;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00597B10 XB1.2.1 0x822FC9B8 PC1.2 0x00597A70 PC1.1 0x0058A6F0 PC1.0 0x0058A8D0 XB1.0 ?.
void ContainerMenu::SetAgreedTo()
{
#ifdef VIBLIVION // a declined prompt clears the barter state (retail: a declined give-away cost the next sale's Mercantile XP)
    const bool accepted = Interface::GetMessageMenuResult() == 1;
    Tile* tile = Tile::GetMenuByClass(Interface::eContainerMenu);
    ContainerMenu* menu = tile ? dynamic_cast<ContainerMenu*>(tile->GetMenu()) : 0;
    if (accepted && menu && pBarterTile)
        menu->FinishBarter(pBarterTile);
    else
        ClearBarter();
#else
    if (Interface::GetMessageMenuResult() == 1)
    {
        bAgreedtobuy = true;
        Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eContainerMenu);
        Menu* baseMenu = tile->GetMenu();
        ContainerMenu* menu = dynamic_cast<ContainerMenu*>(baseMenu);
        menu->DoClick(iID, pBarterTile);
        menu->bBarterWasMade = true;
    }
    bAgreedtobuy = false;
    ContainerMenu::iNumberItemschoose = -1;
#endif
}

#ifdef VIBLIVION
void ContainerMenu::FinishBarter(Tile* target)
{
    bAgreedtobuy = true;
    DoClick(eItem, target);
    bBarterWasMade = true;
    ClearBarter();
}
#endif

template <class T> class SettingT;
class GameSettingCollection;
// GLOBAL PC1.2.1 0x00B38568 XB1.2.1 ? PC1.2 0x00B38568 PC1.1 0x00AF87B4 PC1.0 0x00ADEB20 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sDropQuestItemWarning;
// GLOBAL PC1.2.1 0x00B38688 XB1.2.1 ? PC1.2 0x00B38688 PC1.1 0x00AF79C4 PC1.0 0x00ADEF08 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iInventoryAskQuantityAt;
// GLOBAL PC1.2.1 0x00B38D20 XB1.2.1 ? PC1.2 0x00B38D20 PC1.1 0x00AF8050 PC1.0 0x00ADF0E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sGold;
// GLOBAL PC1.2.1 0x00B38CF8 XB1.2.1 ? PC1.2 0x00B38CF8 PC1.1 0x00AF8020 PC1.0 0x00ADF0C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sYes;
// GLOBAL PC1.2.1 0x00B38D00 XB1.2.1 ? PC1.2 0x00B38D00 PC1.1 0x00AF80BC PC1.0 0x00ADF130 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNo;
// GLOBAL PC1.2.1 0x00B38DB0 XB1.2.1 ? PC1.2 0x00B38DB0 PC1.1 0x00AF7E5C PC1.0 0x00ADEED8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNotEnoughGold;
// GLOBAL PC1.2.1 0x00B38D10 XB1.2.1 ? PC1.2 0x00B38D10 PC1.1 0x00AF7900 PC1.0 0x00ADEAC8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sFor;
// GLOBAL PC1.2.1 0x00B38CC0 XB1.2.1 ? PC1.2 0x00B38CC0 PC1.1 0x00AF85B0 PC1.0 0x00ADF650 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sGiveAway;
// GLOBAL PC1.2.1 0x00B38CB8 XB1.2.1 ? PC1.2 0x00B38CB8 PC1.1 0x00AF7C88 PC1.0 0x00ADED10 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSell;
// GLOBAL PC1.2.1 0x00B38CB0 XB1.2.1 ? PC1.2 0x00B38CB0 PC1.1 0x00AF8934 PC1.0 0x00ADF8A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sBuy;
// GLOBAL PC1.2.1 0x00B38DB8 XB1.2.1 ? PC1.2 0x00B38DB8 PC1.1 0x00AF81F0 PC1.0 0x00ADF248 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOfferRefused;
// GLOBAL PC1.2.1 0x00B38C40 XB1.2.1 ? PC1.2 0x00B38C40 PC1.1 0x00AF7790 PC1.0 0x00ADEB18 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sInvalidPickpocket;
// GLOBAL PC1.2.1 0x00B38A40 XB1.2.1 ? PC1.2 0x00B38A40 PC1.1 0x00AF8168 PC1.0 0x00ADF1E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCantUnequipGeneric;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00599EE0 XB1.2.1 0x822FCA98 PC1.2 0x00599E00 PC1.1 0x0058CAB0 PC1.0 0x0058CD10 XB1.0 ?.
Tile* ContainerMenu::Create(TESObjectREFR* apContainer, bool abBarter, bool abisDialogue, bool abPickpocket)
{
    if (apContainer)
    {
        TESSound* psound;
        UInt32 type = apContainer->GetObjectReference()->GetFormType();
        if (type != 0x17)
        {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            if (type - 0x23 > 1 || !apContainer->IsDead(false))
#else
            if ((SInt32)type <= 0x22 || (SInt32)type > 0x24 || !apContainer->IsDead(false))
#endif
                psound = 0;
            else
                psound = dynamic_cast<TESSound*>(TESForm::GetFormByEditorID("DRSBodyOpen"));
        }
        else
        {
            TESObjectCONT* pcont = (TESObjectCONT*)apContainer->GetObjectReference();
            psound = pcont->GetOpenSound();
        }
        if (psound)
        {
            AudioManager* paudioManager = appMain->GetAudioManager();
            if (paudioManager)
            {
                UInt32 soundID = psound->GetFormID();
                TESGameSoundHandle* psoundHand = paudioManager->GetSoundHandle(soundID, 0x121, 0);
                if (psoundHand)
                {
                    psoundHand->Play(false);
                    delete psoundHand;
                }
            }
        }
    }
    Menu* pold_menu_tile = (Menu*)Tile::GetMenuByClass(Interface::eContainerMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    bAgreedtobuy = false;
    if (apContainer == PlayerCharacter::pPrisonContainer)
    {
        bSendPickAlarmOnClose = false;
        InventoryChanges* pinventory = apContainer->GetExtra()->GetContainerChanges();
        if (pinventory)
            pinventory->RemoveAllItems(apContainer, pPlayer, bSendPickAlarmOnClose, 0, 0);
        InterfaceManager::PlayMenuSound(MENU_SOUND_TAKE_ALL);
        Interface::ShowText(sGetAllConfiscatedItems.uValue.str, 0, 1, -1.0f);
        PlayerCharacter::pPrisonContainer = 0;
        return 0;
    }
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\container_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return 0;
    if (pmenu->GetClass() == 0x3F0)
    {
    pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
    ContainerMenu* pme = dynamic_cast<ContainerMenu*>(pmenu);
    if (!pme->IsWellFormedMenu())
    {
        if (ptile)
            delete ptile;
        Warning("Container Menu Creation Failed... Are your menu and art resources up to date?");
        return 0;
    }
    if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
        ptile->Set(Tile::eDepth, ftop_depth);
    appMain->GetControls()->Poll();
    ptile->Set(Tile::eUser1, -2.0f);
    ptile->Set(Tile::eUser2, -2.0f);
    ptile->Set(Tile::eUser3, -2.0f);
    ptile->Set(Tile::eUser4, -2.0f);
    ptile->Set(Tile::eUser5, 0.0f);
    ptile->Set(Tile::eUser6, 0.0f);
    ptile->Set(Tile::eUser7, 2.0f);
    ptile->Set(Tile::eUser8, 2.0f);
    ptile->Set(Tile::eUser9, 2.0f);
    pme->pScrollBar->Set(Tile::eUser5, -999999.0f);
    pme->pScrollBar->Set(Tile::eUser5, 0.0f);
    pme->bIsBarter = abBarter;
    pme->bIsPickPocket = abPickpocket;
    bstealing = true;
    if ((!abBarter && apContainer->IsActor() && apContainer->IsNPC() && !apContainer->IsDead(false))
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        || (apContainer->GetOwner() && !apContainer->IsAnOwner(pPlayer, true) && !apContainer->IsActor()))
#else
        || (apContainer->GetOwner() && !apContainer->IsAnOwner(pPlayer, true)))
#endif
        bSendPickAlarmOnClose = true;
    else
        bSendPickAlarmOnClose = false;
    if (abPickpocket)
        ptile->Set(Tile::eUser8, 1.0f);
    if (abBarter)
    {
        ptile->Set(Tile::eUser8, 1.0f);
        pDataHandler->CreateBarterContainer(apContainer);
        pPlayer->binBarter = true;
        pme->bIsDialogue = abisDialogue;
        TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 1);
        Actor* pactor = dynamic_cast<Actor*>(apContainer);
        if (pactor)
        {
            appMain->GetAudioManager()->KillAllVoices();
            pactor->VoiceSoundFunction(pTopic, pPlayer, true, true, 0);
        }
    }
    else
        ptile->Set(Tile::eUser9, 1.0f);
    pme->pContainer = apContainer;
    ptile->Set(Tile::eUser7, (float)((pme->bContainerShown != 0) + 1));
    pme->pScrollBar->Set(Tile::eUser5, 0.0f);
    if (pme->bIsBarter)
        pPlayer->ibuypercent = (SInt32)pme->pContainer->GetExtra()->GetHaggleAmount();
    ContainerMenu::UpdateList();
    pme->SwitchTabs(1, 0);
    pmenu->PrepForVisibility(0);
    return ptile;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059A400 XB1.2.1 0x822FD508 PC1.2 0x0059A320 PC1.1 0x0058CF70 PC1.0 0x0058D1D0 XB1.0 ?.
void ContainerMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (Interface::IsMenuIDVisible(Interface::eMessageMenu, 0))
        return;
    if (aiID >= 1 && aiID <= 5)
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_TAB);
        SwitchTabs(aiID, apTarget);
        return;
    }
    if (aiID == 7 || aiID == 8)
    {
        SInt32 ipage = (SInt32)this->pMenu->GetFloat(Tile::eUser0);
        if (aiID == 7)
            ipage = ipage - 1;
        else
            ipage = ipage + 1;
        if (ipage < 1)
            ipage = 5;
        else if (ipage > 5)
            ipage = 1;
        InterfaceManager::PlayMenuSound(MENU_SOUND_BOOK_NEXT_PAGE);
        this->pMenu->Set(Tile::eUser0, (float)ipage);
        SwitchTabs(ipage, 0);
        return;
    }
    if (aiID >= 0x10 && aiID <= 0x14)
    {
        MenuSort* sort = &menuSorter;
        if (sort->GetCol() == aiID - 0x10)
        {
            sort->ToggleOrder();
            UpdateList();
            return;
        }
        sort->SetCol(aiID - 0x10);
        sort->SetAscending();
        UpdateList();
        return;
    }
    if (aiID == 0x33)
    {
        if (bWaitingForQuantity)
            return;
        TESObjectREFR* psource = bContainerShown ? pContainer : pPlayer;
        TESObjectREFR* pdest = this->bContainerShown ? (TESObjectREFR*)pPlayer : pContainer;
        bool transfer = true;
        if (bIsPickPocket)
            bstealing = false;
        SInt32 iindex = (SInt32)apTarget->GetFloat(Tile::eUser11);
        ItemChange* pitem;
        if (psource == pPlayer)
        {
            pitem = psource->GetInventoryItem(iindex, 0);
            if (pitem->GetItemChangeObject()->GetQuestObject())
            {
                Interface::ShowText(sDropQuestItemWarning.uValue.str, 0, 1, -1.0f);
                delete pitem;
                return;
            }
            if (pPlayer->GetHorse() && pPlayer->pCurrentProcess->GetCurrentWeapon(0) && pitem->GetWorn(0)
                && pPlayer->pCurrentProcess->GetCurrentWeapon(0)->GetContainerObject() == pitem->GetContainerObject())
            {
                Interface::ShowText(sCantUnequipGeneric.uValue.str, 0, 1, -1.0f);
                delete pitem;
                return;
            }
        }
        else
            pitem = psource->GetInventoryItem(iindex, bIsBarter);
        if (pitem)
        {
            if (pitem->pExtraObjectList)
            {
                ExtraDataList* pextra = pitem->pExtraObjectList->m_item;
                if (pextra && pextra->GetBoundArmor())
                    return;
            }
            InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(0, 0xFDD, 0);
            TESObjectREFR* merchantRef = pContainer;
            Actor* pact = (Actor*)merchantRef;
            if ((bAgreedtobuy && this->bIsBarter) || !this->bIsBarter)
            {
                if (psource == pPlayer)
                    pPlayer->PlayPickUpSound(pitem->GetItemChangeObject(), false, 0);
                else
                    pPlayer->PlayPickUpSound(pitem->GetItemChangeObject(), true, 0);
            }
            SInt32 icount = 1;
#ifdef VIBLIVION
            // QuantityMenu and the barter confirmation both re-enter DoClick with a chosen count.
            const SInt32 shortcut = !bAgreedtobuy && iNumberItemschoose == -1
                ? MenuShortcuts::TransferCount(appMain->GetControls(), pitem->GetCount()) : -1;
            if (shortcut > 0)
                iNumberItemschoose = shortcut;
#endif
            if (ContainerMenu::iNumberItemschoose != -1)
                icount = ContainerMenu::iNumberItemschoose;
            else if (pdest == pPlayer && (TESContainer::IsGold(pitem->pContainerObj) || (!this->bIsBarter && pitem->pContainerObj == pLockpick)))
                ContainerMenu::iNumberItemschoose = pitem->GetCount();
            else if (pitem->GetCount() >= iInventoryAskQuantityAt.uValue.i)
            {
                bWaitingForQuantity = true;
                QuantityMenu::Create(ContainerMenu::iNumberItemschoose, 0x33, apTarget, pitem->GetCount(), 0);
                delete pitem;
                return;
            }
            bool bstolen = false;
            bool bSkip = false;
            if (this->bIsBarter)
            {
                if (!bAgreedtobuy)
                {
                    BSStringT<char> message;
#ifdef VIBLIVION // the give-away flag is set per click (retail left a declined one set); a shortcut skips the prompt
                    {
                        const bool buy = psource != pPlayer;
                        const float unit = pitem->GetValueforMenuCol1(true, pact, buy);
                        g_bGiveAwayConfirm = !buy && (iNumberItemschoose == -1 ? unit : iNumberItemschoose * unit) < 1.0f;
                        if (shortcut > 0)
                        {
                            delete pitem;
                            FinishBarter(apTarget);
                            return;
                        }
                    }
#endif
                    float fvalue;
                    if (psource == pPlayer)
                    {
                        fvalue = pitem->GetValueforMenuCol1(1, pact, 0);
                        if (ContainerMenu::iNumberItemschoose != -1)
                            fvalue = ContainerMenu::iNumberItemschoose * fvalue;
                        if (fvalue < 1.0f)
                        {
                            g_bGiveAwayConfirm = true;
                            if (icount > 1)
                                message.SPrintF("%s %i %s?", sGiveAway.String(), icount, pitem->GetFullName());
                            else
                                message.SPrintF("%s %s?", sGiveAway.String(), pitem->GetFullName());
                        }
                        else if (icount == 1)
                            message.SPrintF("%s %s %s %i %s?", sSell.String(), pitem->GetFullName(), sFor.String(),
                                (SInt32)FloorValue(fvalue), sGold.String());
                        else
                            message.SPrintF("%s %i %s %s %i %s?", sSell.String(), icount, pitem->GetFullName(),
                                sFor.String(), (SInt32)FloorValue(fvalue), sGold.String());
                    }
                    else
                    {
                        fvalue = pitem->GetValueforMenuCol1(1, pact, 1);
                        if (ContainerMenu::iNumberItemschoose != -1)
                            fvalue = ContainerMenu::iNumberItemschoose * fvalue;
                        if (icount == 1)
                            message.SPrintF("%s %s %s %i %s?", sBuy.String(), pitem->GetFullName(), sFor.String(),
                                (SInt32)FloorValue(fvalue), sGold.String());
                        else
                            message.SPrintF("%s %i %s %s %i %s?", sBuy.String(), icount, pitem->GetFullName(),
                                sFor.String(), (SInt32)FloorValue(fvalue), sGold.String());
                    }
                    pBarterTile = apTarget;
#ifndef VIBLIVION
                    iID = 0x33;
#endif
                    Interface::CreateMessageMenu(message.m_data, ContainerMenu::SetAgreedTo, 1, sYes.uValue.str, sNo.uValue.str, 0);
                    delete pitem;
                    return;
                }
                TESForm* owner = pitem->GetItemOwnership();
                if (owner && owner != pPlayer)
                    bstolen = true;
                if (psource == pPlayer)
                {
                    float fvalue = pitem->GetValueforMenuCol1(1, pact, 0);
                    if (ContainerMenu::iNumberItemschoose != -1)
                        fvalue = ContainerMenu::iNumberItemschoose * fvalue;
                    owner = pitem->GetItemOwnership();
                    if (owner && owner != pPlayer)
                        bstolen = true;
                    if (!(fvalue < 1.0f) && !pact->WillBuyObject(pPlayer))
                    {
                        {
                            pact->ModifyDispositionTowardActor(pPlayer, GamePlayFormulas::GetBarterDispostionMod(-(SInt32)FloorValue(fvalue)));
                            TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 2);
                            appMain->GetAudioManager()->KillAllVoices();
                            pact->VoiceSoundFunction(pTopic, pPlayer, true, true, 0);
                            Interface::ShowText(sOfferRefused.uValue.str, 0, 1, -1.0f);
                        }
                        transfer = false;
                    }
                    else
                    {
                        SInt32 iTransactionBaseValue = (SInt32)FloorValue(fvalue);
                        if (pact->GetBarterGoldBase() < (UInt32)iTransactionBaseValue)
                        {
                            TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 2);
                            appMain->GetAudioManager()->KillAllVoices();
                            pact->VoiceSoundFunction(pTopic, pPlayer, false, true, 0);
                            Interface::ShowText("Merchant does not have enough gold.", 0, 1, -1.0f);
                            ContainerMenu::iNumberItemschoose = 1;
                            bWaitingForQuantity = false;
                            delete pitem;
                            return;
                        }
                        if (iTransactionBaseValue > 0)
                        {
                            pact->ModifyDispositionTowardActor(pPlayer, GamePlayFormulas::GetBarterDispostionMod(iTransactionBaseValue));
                            bAgreedtobuy = false;
                            pPlayer->AddBoundObjectItem((TESBoundObject*)pDataHandler->LookupForm(0xF), 0, iTransactionBaseValue);
                            ExtraDataList* pboundExtra = pitem->pExtraObjectList ? pitem->pExtraObjectList->m_item : 0;
                            if (bstolen)
                                pPlayer->ModAmountStolenSold(iTransactionBaseValue);
#ifdef VIBLIVION_OBSE
                            OBSEHooks::PlayerSold(this, pitem->GetItemChangeObject(), iTransactionBaseValue);  // OBSE's GetLastTransactionInfo
#endif
                            Script::SetActionFlag(pPlayer, pboundExtra, 0x4000);
                            {
                                TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 7);
                                if (pTopic)
                                {
                                    Actor* pactor = dynamic_cast<Actor*>(pContainer);
                                    if (pactor)
                                    {
                                        appMain->GetAudioManager()->KillAllVoices();
                                        pactor->VoiceSoundFunction(pTopic, pPlayer, true, true, 0);
                                    }
                                }
                            }
                        }
                        if (!g_bGiveAwayConfirm)
                            pPlayer->UseSkill(ActorValue::MERCANTILE, SA_BARGAIN, (float)(pPlayer->ibuypercent / 100));
                    }
                }
                else
                {
                    float fvalue = pitem->GetValueforMenuCol1(1, pact, 1);
                    if (ContainerMenu::iNumberItemschoose != -1)
                        fvalue = ContainerMenu::iNumberItemschoose * fvalue;
                    if (!(fvalue < 1.0f) && !pact->WillSellObject(pPlayer))
                    {
                        {
                            pact->ModifyDispositionTowardActor(pPlayer, GamePlayFormulas::GetBarterDispostionMod(-(SInt32)FloorValue(fvalue)));
                            TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 2);
                            appMain->GetAudioManager()->KillAllVoices();
                            pact->VoiceSoundFunction(pTopic, pPlayer, true, true, 0);
                            Interface::ShowText(sOfferRefused.uValue.str, 0, 1, -1.0f);
                        }
                        transfer = false;
                    }
                    else
                    {
                        SInt32 iTransactionBaseValue = (SInt32)FloorValue(fvalue);
                        if (pPlayer->GetGoldAmount() < iTransactionBaseValue)
                        {
                            Interface::ShowText(sNotEnoughGold.uValue.str, 0, 1, -1.0f);
                            transfer = false;
                        }
                        else
                        {
                            pact->ModifyDispositionTowardActor(pPlayer, GamePlayFormulas::GetBarterDispostionMod(iTransactionBaseValue));
                            if (iTransactionBaseValue > 0)
                                pPlayer->GetExtra()->GetContainerChanges()->RemoveGold(pPlayer, iTransactionBaseValue, 0);
#ifdef VIBLIVION_OBSE
                            OBSEHooks::PlayerBought(this, pitem->GetItemChangeObject(), pact, iTransactionBaseValue);
#endif
                            Script::SetActionFlag(pact, pitem->pExtraObjectList ? pitem->pExtraObjectList->m_item : 0, 0x4000);
                            pDataHandler->RemoveItemBarterContainer(pitem, icount, pact);
                            ResetQuantities();
                            {
                                TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 6);
                                if (pTopic)
                                {
                                    Actor* pactor = dynamic_cast<Actor*>(pContainer);
                                    if (pactor)
                                    {
                                        appMain->GetAudioManager()->KillAllVoices();
                                        pactor->VoiceSoundFunction(pTopic, pPlayer, true, true, 0);
                                    }
                                }
                            }
                            static_cast<ContainerDataHandler*>(pDataHandler)->ClearBarterContainer();
                            if (pDataHandler->GetBarterContainer())
                                pDataHandler->CreateBarterContainer(pContainer);
                            UpdateList();
                            delete pitem;
                            return;
                        }
                    }
                }
                g_bGiveAwayConfirm = false;
                if (!transfer)
                    bSkip = true;
            }
            if (!bSkip)
            {
                if (ContainerMenu::iNumberItemschoose == -1)
                    ContainerMenu::iNumberItemschoose = 1;
                if (this->bIsPickPocket && psource == pPlayer)
                {
                    bSendPickAlarmOnClose = false;
                    float fweight = TESWeightForm::GetFormWeight(pitem->GetItemChangeObject());
                    if (pContainer->IsNPC() && !pContainer->IsDead(0) && fweight > 0.0f)
                    {
                        Interface::CreateMessageMenu(sInvalidPickpocket.uValue.str, 0, 1, sOk.uValue.str, 0);
#ifdef VIBLIVION // retail kept the refused quantity for the next click
                        ResetQuantities();
#endif
                        delete pitem;
                        return;
                    }
                }
                {
                    Actor* pContainerActor = dynamic_cast<Actor*>(pContainer);
                    if (this->bIsPickPocket && psource != pPlayer)
                    {
                        bool bsendalarm = false;
                        float fvalue = (float)(pitem->GetItemValue() * ContainerMenu::iNumberItemschoose);
                        SInt32 isneakmod = (SInt32)GamePlayFormulas::GetLuckModifiedSkill(pPlayer->GetActorValue((ActorValue::Index)ActorValue::SNEAK), pPlayer->GetActorValue(ActorValue::LUCK));
                        SInt32 ichance = AiFormulas::ComputePickpocketSuccess(isneakmod,
                            (SInt32)GamePlayFormulas::GetLuckModifiedSkill(pContainerActor->GetActorValue((ActorValue::Index)ActorValue::SNEAK), pContainerActor->GetActorValue(ActorValue::LUCK)), fvalue);
                        SInt32 irand = Random() % 100;
                        if (ichance <= irand)
                            bsendalarm = true;
                        else if (!TESContainer::IsGold(pitem->GetItemChangeObject()))
                            pPlayer->IncNumCrimes(TESPackage::CRIME_TYPE_PICKPOCKET, ContainerMenu::iNumberItemschoose);
                        char string[804];
                        sprintf(string, "%s %s %d %s %d ", pContainerActor->GetFullName(), "pickpocketed  chance of ", ichance,
                            "random chance is ", irand);
                        SendInitFlowMessage(string);
                        if (bsendalarm && !pContainer->IsKnockedOut())
                        {
                            bSendPickAlarmOnClose = false;
                            Close();
                            pPlayer->PickpocketAlarm(pContainerActor, (TESBoundObject*)pitem->GetItemChangeObject(), ContainerMenu::iNumberItemschoose);
                            delete pitem;
                            return;
                        }
                    }
                    TESBoundObject* pobject = pitem->GetItemChangeObject();
                    if (bSendPickAlarmOnClose && psource != pPlayer)
                    {
                        if (pitem->GetItemOwnership() != pPlayer->GetObjectReference())
                        {
                            ivaluestolen += pitem->GetItemValue() * ContainerMenu::iNumberItemschoose;
                            pPlayer->IncNumCrimes(TESPackage::CRIME_TYPE_STEAL, ContainerMenu::iNumberItemschoose);
                        }
                        else
                            bSendPickAlarmOnClose = false;
                    }
                    if (this->bIsBarter && merchantRef)
                    {
                        TESObjectREFR* pcontref = merchantRef->GetExtra()->GetMerchantContainer();
                        if (pcontref)
                            pdest = pcontref;
                        bSendPickAlarmOnClose = false;
                    }
                    bool bRemoved = false;
                    BSSimpleList<ExtraDataList*>* plist = pitem->pExtraObjectList;
                    if (plist)
                    {
                        if (ContainerMenu::iNumberItemschoose == 1)
                        {
                            ExtraDataList* pboundExtra = plist->m_item;
                            if (bstolen && (this->bIsBarter || pitem->GetItemChangeObject()->GetFormType() != AMMO_ID))
                                pboundExtra->RemoveOwnership();
                            psource->RemoveItem(pitem->GetItemChangeObject(), pboundExtra, ContainerMenu::iNumberItemschoose, bSendPickAlarmOnClose, 0, pdest, 0, 0, 1, 0);
                            bRemoved = true;
                        }
                        else if (!plist->IsEmpty() && ContainerMenu::iNumberItemschoose)
                        {
                            do
                            {
                                if (!plist || !plist->m_item)
                                    break;
                                SInt32 inumber = plist->m_item->GetCount();
                                if (inumber > 0)
                                {
                                    if (ContainerMenu::iNumberItemschoose < plist->m_item->GetCount())
                                        inumber = ContainerMenu::iNumberItemschoose;
                                    ExtraDataList* pboundExtra = plist->m_item;
                                    if (bstolen && (this->bIsBarter || pitem->GetItemChangeObject()->GetFormType() != AMMO_ID))
                                        pboundExtra->RemoveOwnership();
                                    psource->RemoveItem(pitem->GetItemChangeObject(), pboundExtra, inumber, bSendPickAlarmOnClose, 0, pdest, 0, 0, 1, 0);
                                    ContainerMenu::iNumberItemschoose -= inumber;
                                }
                                plist = plist->m_pkNext;
                            } while (ContainerMenu::iNumberItemschoose);
                        }
                    }
                    if (!bRemoved && ContainerMenu::iNumberItemschoose > 0)
                        psource->RemoveItem(pitem->GetItemChangeObject(), 0, ContainerMenu::iNumberItemschoose, bSendPickAlarmOnClose, 0, pdest, 0, 0, 1, 0);
                    if (this->bIsBarter)
                    {
                        static_cast<ContainerDataHandler*>(pDataHandler)->ClearBarterContainer();
                        pDataHandler->CreateBarterContainer(pContainer);
                    }
                    if (pContainerActor && pContainerActor->Get3D())
                    {
                        pContainerActor->GetCurrentAIProcess()->RefreshMagicShaderEffects(pContainerActor, true, false, false);
                        if (pobject && pobject->GetFormType() == AMMO_ID && ArrowProjectile::GetArrowCount() > 0)
                            ArrowProjectile::DeleteAttachedArrows(pobject, 0x7FFFFFFF, pContainerActor, true, false);
                    }
                    ResetQuantities();
                    UpdateList();
                }
            }
            delete pitem;
        }
        bAgreedtobuy = false;
        if (psource == pPlayer)
            QuickKeysMenu::CheckForItemsGone();
        return;
    }
    if (aiID == 0x2A)
    {
        if (!this->bContainerShown)
            return;
        InterfaceManager::PlayMenuSound(MENU_SOUND_WHIR_CLICK);
        iSavedContainerScroll = (SInt32)pScrollBar->GetFloat(Tile::eUser7);
        pScrollMarker->Set(Tile::eUser9, -9999999.0f);
        pScrollMarker->Set(Tile::eUser9, (float)(SInt32)iSavedPlayerScroll);
        pScrollMarker->Set(Tile::eUser9, 0.0f);
        this->bContainerShown = !this->bContainerShown;
        this->pMenu->Set(Tile::eUser7, 1.0f);
        UpdateList();
        return;
    }
    if (aiID == 0x2B)
    {
        if (this->bContainerShown)
            return;
        InterfaceManager::PlayMenuSound(MENU_SOUND_WHIR_CLICK);
        iSavedPlayerScroll = (SInt32)pScrollBar->GetFloat(Tile::eUser7);
        pScrollMarker->Set(Tile::eUser9, -9999999.0f);
        pScrollMarker->Set(Tile::eUser9, (float)(SInt32)iSavedContainerScroll);
        pScrollMarker->Set(Tile::eUser9, 0.0f);
        this->bContainerShown = !this->bContainerShown;
        this->pMenu->Set(Tile::eUser7, 2.0f);
        UpdateList();
        return;
    }
    if (aiID == 0x20)
    {
        TESObjectREFR* psource = this->bContainerShown ? pContainer : pPlayer;
        TESObjectREFR* pdest = this->bContainerShown ? (TESObjectREFR*)pPlayer : pContainer;
        InventoryChanges* pinventory = psource->GetExtra()->GetContainerChanges();
        if (pContainer->IsActor())
            pinventory->CleanUpBoundItems((Actor*)pContainer);
        if (pinventory)
            ivaluestolen = (SInt32)pinventory->RemoveAllItems(psource, pdest, bSendPickAlarmOnClose, 0, 0);
        if (ArrowProjectile::GetArrowCount() > 0)
            ArrowProjectile::DeleteAttachedArrows(psource, 1);
        InterfaceManager::PlayMenuSound(MENU_SOUND_TAKE_ALL);
        bTakeAll = true;
        Close();
        return;
    }
    if (aiID == 0x22)
    {
        TESObjectREFR* psource = this->bContainerShown ? pContainer : pPlayer;
        TESObjectREFR* pdest = this->bContainerShown ? (TESObjectREFR*)pPlayer : pContainer;
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        SInt32 iHaggle;
        if (psource == pPlayer)
        {
            iHaggle = (SInt32)pdest->GetExtra()->GetHaggleAmount();
            NegotiateMenu::Create(iHaggle, (Actor*)pdest, false);
        }
        else
        {
            iHaggle = (SInt32)psource->GetExtra()->GetHaggleAmount();
            NegotiateMenu::Create(iHaggle, (Actor*)psource, true);
        }
        return;
    }
    if (aiID == 0x21)
    {
        apTarget->Set(Tile::eAlpha, 255.0f);
        if (this->bIsBarter)
            static_cast<ContainerDataHandler*>(pDataHandler)->ClearBarterContainer();
        InterfaceManager::PlayMenuSound(MENU_SOUND_CANCEL);
        Close();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00597CA0 XB1.2.1 0x822FEFE8 PC1.2 0x00597C00 PC1.1 0x0058A900 PC1.0 0x0058AAE0 XB1.0 ?.
void ContainerMenu::SetActorHaggle(SInt32 aiHaggleAmount)
{
    Tile* pstat = (Tile*)Tile::GetMenuByClass(Interface::eContainerMenu);
    if (pstat)
    {
        ContainerMenu* pmenu = (ContainerMenu*)pstat->GetMenu();
        if (pmenu)
        {
            Actor* pact = dynamic_cast<Actor*>(pmenu->pContainer);
            if (pmenu->bIsBarter && pact)
                pact->GetExtra()->SetHaggleAmount((float)aiHaggleAmount);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005987D0 XB1.2.1 0x82301040 PC1.2 0x005986F0 PC1.1 0x0058BC80 PC1.0 0x0058BEE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00599070 XB1.2.1 0x823010A0 PC1.2 0x00598F90 PC1.1 0x0058BD50 PC1.0 0x0058BFB0 XB1.0 ?.
Tile* ContainerMenu::InsertItem(const char* apIcon, const char* apName, SInt32 aiType, SInt32 aiY, SInt32 aiID)
{
    char pname[256];
    BSStringT<char> xicon_normal(apIcon);
    const char* icon = xicon_normal.m_data;
    BSStringT<char> xtemplate_name("item_template");
    Tile* pnew = RenderTemplate(pItemList, xtemplate_name.m_data, 0);
    if (pnew)
    {
        pnew->Set(Tile::eUser1, apName);
        for (SInt32 i = 0; i < 256; i++)
        {
            pname[i] = apName[i];
            if (pname[i] == ' ')
                pname[i] = '_';
            if (!pname[i])
                break;
        }
        pname[255] = 0;
        pnew->SetName(pname);
        pnew->Set(Tile::eUser6, icon);
        pnew->Set(Tile::eUser9, (float)aiType);
        pnew->Set(Tile::eListIndex, (float)aiY);
        pnew->Set(Tile::eID, (float)aiID);
    }
    return pnew;
}

// FUNCTION PC1.2.1 F0x005987D0 XB1.2.1 ? PC1.2 F0x005986F0 PC1.1 F0x0058BC80 PC1.0 F0x0058BEE0 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00599200 XB1.2.1 0x82301248 PC1.2 0x00599120 PC1.1 0x0058BCA0 PC1.0 0x0058BF00 XB1.0 ?.
void ContainerMenu::SwitchTabs(SInt32 aiID, Tile* apTarget)
{
    pMenu->Set(Tile::eUser0, (float)aiID);
    if (aiID > 1)
        iFilterFor = 1 << (aiID - 2);
    else
        iFilterFor = 0x1F;
    FilterFor(iFilterFor);
    if (InterfaceManager::Instance(false, true)->bMouseInMotion)
    {
        pScrollMarker->Set(Tile::eUser9, -9999999.0f);
        pScrollMarker->Set(Tile::eUser9, 0.0f);
    }
    if (Tile* ptile = InterfaceManager::Instance(false, true)->GetMouseOverTarget())
        DoLeave((SInt32)ptile->GetFloat(Tile::eID), ptile);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x005E10F0 XB1.2.1 ? PC1.2 F0x005E0EE0 PC1.1 F0x005D5040 PC1.0 F0x005D5190 XB1.0 ?.
bool Actor::WillSellObject(Actor* apActor)
{
    float fmercskil = GamePlayFormulas::GetLuckModifiedSkill(GetActorValue((ActorValue::Index)ActorValue::MERCANTILE), GetActorValue(ActorValue::LUCK));
    float ftargetmercskill = GamePlayFormulas::GetLuckModifiedSkill(apActor->GetActorValue((ActorValue::Index)ActorValue::MERCANTILE), apActor->GetActorValue(ActorValue::LUCK));
    SInt32 idisp = GetDisposition(apActor);
    float afhaggle = (float)pPlayer->ibuypercent;
    return GamePlayFormulas::GetBarterOfferChance((SInt32)fmercskil, (SInt32)ftargetmercskill, idisp, afhaggle);
}

// FUNCTION PC1.2.1 0x005987C0 XB1.2.1 ? PC1.2 0x005986E0 PC1.1 0x00859B80 PC1.0 F0x0058BE90 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005982A0 XB1.2.1 0x823024A0 PC1.2 0x00598200 PC1.1 0x0058AF10 PC1.0 0x0058B0E0 XB1.0 ?.
void ContainerMenu::Close()
{
    if (Interface::IsMenuIDVisible(Interface::eNegotiateMenu, 0) || Interface::IsMenuIDVisible(Interface::eQuantityMenu, 0)
        || Interface::IsMenuIDVisible(Interface::eMessageMenu, 0))
        return;
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eContainerMenu);
    if (!pTile)
        return;
    ContainerMenu* pMenu = (ContainerMenu*)pTile->GetMenu();
    if (pMenu)
    {
        appMain->GetAudioManager()->KillAllVoices();
        MagicPopupMenu::HideImmediately();
        Actor* pActor = dynamic_cast<Actor*>(pMenu->pContainer);
        bool bPickpocket = pMenu->bIsPickPocket;
        TESForm* pOwner = pMenu->pContainer->GetOwner();
        pTile->Set(0x1772, 2.0f);
        pTile->GetMenu()->StartFadeOut();
        ContainerMenu::iNumberItemschoose = -1;
        if (pActor && pActor->IsNPC())
        {
            if (pActor->GetCurrentAIProcess())
                pActor->GetCurrentAIProcess()->Update3dModel(pActor);
        }
        if (bPickpocket && !pActor->IsKnockedOut() && bstealing)
        {
            pPlayer->UseSkill(ActorValue::SNEAK, SA_PICK_POCKET, 0.0f);
            SInt32 iThief = (SInt32)GamePlayFormulas::GetLuckModifiedSkill(pPlayer->GetActorValue((ActorValue::Index)ActorValue::SNEAK), pPlayer->GetActorValue(ActorValue::LUCK));
            Actor* pVictim = dynamic_cast<Actor*>(pMenu->pContainer);
            SInt32 iVictim = (SInt32)GamePlayFormulas::GetLuckModifiedSkill(pVictim->GetActorValue((ActorValue::Index)ActorValue::SNEAK), pVictim->GetActorValue(ActorValue::LUCK));
            SInt32 iChance = AiFormulas::ComputePickpocketSuccess(iThief, iVictim, 0.0f);
            int iRandom = Random();
            SInt32 iRoll = iRandom % 100;
            if (iChance < iRoll)
                pPlayer->PickpocketAlarm(pVictim, 0, 0);
        }
        else if (bSendPickAlarmOnClose && ivaluestolen > 0)
        {
            pPlayer->StealAlarm(pMenu->pContainer, 0, 0, ivaluestolen, pOwner);
            bSendPickAlarmOnClose = false;
        }
        if (pMenu->bIsBarter)
        {
            if (pMenu->bIsDialogue)
            {
                Tile* pDialog = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
                if (pDialog && pActor)
                {
                    pDialog->UpdateChildren(0);
                    if (pMenu->bBarterWasMade)
                    {
                        DialogMenu* pDialogMenu = (DialogMenu*)pDialog->GetMenu();
                        pActor->StopCurrentDialogue();
                        pDialogMenu->bServiceMenu = true;
                        pDialogMenu->SayBarterGoodBye();
                    }
                    pDialog->Set(Tile::eVisible, 2.0f);
                }
            }
            else
                pPlayer->bHasGrabbedObject = false;
        }
        if (pMenu->pContainer)
        {
            TESSound* pSound;
            UInt32 uiType = pMenu->pContainer->GetObjectReference()->GetFormType();
            if (uiType != 0x17)
            {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                if (uiType - 0x23 > 1 || !pMenu->pContainer->IsDead(false))
#else
                if ((SInt32)uiType <= 0x22 || (SInt32)uiType > 0x24 || !pMenu->pContainer->IsDead(false))
#endif
                    pSound = 0;
                else
                    pSound = dynamic_cast<TESSound*>(TESForm::GetFormByEditorID("DRSBodyClose"));
            }
            else
            {
                TESObjectCONT* pCont = (TESObjectCONT*)pMenu->pContainer->GetObjectReference();
                pSound = pCont->GetCloseSound();
            }
            if (pSound)
            {
                AudioManager* pAudio = appMain->GetAudioManager();
                if (pAudio)
                {
                    UInt32 uiSoundID = pSound->GetFormID();
                    TESGameSoundHandle* pHandle = pAudio->GetSoundHandle(uiSoundID, 0x121, 0);
                    if (pHandle)
                    {
                        if (!bTakeAll)
                            pHandle->Play(false);
                        else
                            pHandle->PlayAfter(0x14D, 0);
                        delete pHandle;
                    }
                }
            }
        }
    }
    ivaluestolen = 0;
    pPlayer->binBarter = false;
}

// Container list entry.
// Type location src: inferred.
// CLASS ContainerItemAndIndex. Name src: EXE
class ContainerItemAndIndex
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ContainerItemAndIndex(ItemChange* apItem, SInt32 aiIndex, bool abContainer)
    {
        pItem = apItem;
        iIndex = aiIndex;
        bIsCont = abContainer;
    }
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~ContainerItemAndIndex()
    {
        if (pItem)
            delete pItem;
    }

private:
    ItemChange* pItem;              // 00. Name src: OR PDB
    SInt32 iIndex;                  // 04. Name src: OR PDB
    bool bIsCont;                // 08. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ItemChange* GetItem() { return pItem; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetIndex() { return iIndex; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsCont() { return bIsCont; }
};

// Name src: Gamebryo 2.0.
// FUNCTION PC1.2.1 0x005986D0 XB1.2.1 0x82302A40 PC1.2 0x005895D0 PC1.1 0x0058BBF0 PC1.0 0x0058BE50 XB1.0 ?.
template NiTListItem<ContainerItemAndIndex*>* NiTPointerListBase<DFALL<ContainerItemAndIndex*>, ContainerItemAndIndex*>::InsertAfter(
    NiTListItem<ContainerItemAndIndex*>*, ContainerItemAndIndex* const&);

// Rebuilds both item lists of the container menu: gathers the container's and then the player's items that can be
// shown, reuses or creates a tile for each with its columns, deletes the stale tiles and refreshes the encumbrance,
// gold and owner fields.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005992C0 XB1.2.1 0x822FFBE8 PC1.2 0x005991E0 PC1.1 0x0058BED0 PC1.0 0x0058C130 XB1.0 ?.
void ContainerMenu::UpdateList()
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eContainerMenu);
    if (!ptile)
        return;
    ContainerMenu* pme = (ContainerMenu*)ptile->GetMenu();
    if (!pPlayer || !pme->pContainer)
        return;
    Tile* plisting = pme->pItemList;
    TESObjectREFR* ptarget = pme->pContainer;
    SInt32 icount = ptarget->GetInventoryCount(pme->bIsBarter);
    Actor* pactor = dynamic_cast<Actor*>(pme->pContainer);
    MagicPopupMenu::Hide();
    NiTList<ContainerItemAndIndex*> xlist;
    for (SInt32 iPass = 0; iPass < 2; iPass++)
    {
        for (SInt32 i = 0; i < icount; i++)
        {
            ItemChange* pitem;
            if (ptarget == pPlayer)
                pitem = ptarget->GetInventoryItem(i, false);
            else
                pitem = ptarget->GetInventoryItem(i, pme->bIsBarter);
            if (pitem)
            {
                bool abflag;
                if ((ptarget != pPlayer && pme->bIsPickPocket) || pme->bIsBarter)
                {
                    SInt32 iseed = pme->bIsPickPocket ? (SInt32)appCalendar.GetHour() : 0;
                    abflag = pitem->ShouldDisplayItem(pactor, pme->bIsBarter, iseed, false, false);
                    if (abflag && ptarget != pPlayer && pme->bIsBarter
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        && pitem->GetValueforMenuCol1(1, pactor, 1) <= 9.999999747378752e-05f)
#else
                        && pitem->GetValueforMenuCol1(1, pactor, 1) <= 9.999999747378752e-05)
#endif
                        abflag = false;
                    if (abflag && ptarget == pPlayer && pme->bIsBarter && pitem->GetContainerObject()->GetQuestObject())
                    {
                        delete pitem;
                        continue;
                    }
                }
                else
                {
                    Actor* pact = ptarget == pPlayer ? pPlayer : pactor;
                    abflag = pitem->ShouldDisplayItem(pact, false, true, true, false);
                }
                if (!abflag)
                {
                    delete pitem;
                    continue;
                }
                if ((iPass == 1 || pme->bIsBarter) && TESContainer::IsGold(pitem->GetContainerObject()))
                {
                    delete pitem;
                    pitem = 0;
                }
            }
            // Sorted by list category, then by the sort column, then by value: inserted after the last entry that
            // sorts before it, else at the head.
            SInt32 itype = 0;
            if (pitem)
            {
                itype = pitem->GetTypeforMenu();
                InventoryMenu::SubType(itype, pitem->GetContainerObject());
            }
            NiTListItem<ContainerItemAndIndex*>* pPos = xlist.GetTailPos();
            while (pPos)
            {
                if (!pitem)
                    break;
                NiTListItem<ContainerItemAndIndex*>* pAt = pPos;
                ItemChange* psorted = xlist.GetPrev(pPos)->GetItem();
                SInt32 iOtherCategory = psorted->GetTypeforMenu();
                InventoryMenu::SubType(iOtherCategory, psorted->GetContainerObject());
                float fitemval = pitem->GetValueforMenuCol4(true, 0, 0, 0);
                float fsortedval = psorted->GetValueforMenuCol4(true, 0, 0, 0);
                SInt32 isort = pme->menuSorter.Compare(psorted, pitem);
                if (iOtherCategory < itype || (iOtherCategory == itype && (isort < 0 || (isort == 0 && fsortedval > fitemval))))
                {
                    xlist.InsertAfter(pAt, new ContainerItemAndIndex(pitem, i, iPass == 0));
                    pitem = 0;
                    break;
                }
            }
            if (pitem)
                xlist.AddHead(new ContainerItemAndIndex(pitem, i, iPass == 0));
        }
        ptarget = pPlayer;
        icount = pPlayer->GetInventoryCount(false);
    }
    Tile* pcurfoc = InterfaceManager::Instance(false, true)->GetMouseOverTarget();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (pcurfoc && pcurfoc->GetFloat(Tile::eID) == 51.0f)
#else
    if (pcurfoc && pcurfoc->GetFloat(Tile::eID) == 51.0)
#endif
    {
        pme->pLastFocus = 0;
        pme->pFocus->Set(Tile::eVisible, 1);
        InterfaceManager::Instance(false, true)->pMouseOverTarget = 0;
    }
    for (NiTListItem<Tile*>* pNode = plisting->xChildren.m_pkHead; pNode;)
    {
        Tile* pTile = plisting->xChildren.GetNext(pNode);
        if (pTile->GetValue(Tile::eUser10))
            pTile->Set(Tile::eListIndex, -99);
    }
    pme->pMenu->Set(Tile::eUser1, -2);
    pme->pMenu->Set(Tile::eUser2, -2);
    pme->pMenu->Set(Tile::eUser3, -2);
    pme->pMenu->Set(Tile::eUser4, -2);
    SInt32 iposy = -1;
    SInt32 itype_old = 0;
    char picon[0x104];
    for (NiTListItem<ContainerItemAndIndex*>* pPos = xlist.GetHeadPos(); pPos;)
    {
        ContainerItemAndIndex* xII = xlist.GetNext(pPos);
        ItemChange* pitem = xII->GetItem();
        SInt32 iindex = xII->GetIndex();
        bool bcont = xII->IsCont();
        SInt32 itype = pitem->GetTypeforMenu();
        if (itype != itype_old)
        {
            // Places the header of the category above its first item.
            if (itype == 1)
            {
                pme->pMenu->Set(Tile::eUser1, (float)iposy);
                iposy++;
            }
            else if (itype == 2)
            {
                pme->pMenu->Set(Tile::eUser2, (float)iposy);
                iposy++;
            }
            else if (itype == 4)
            {
                pme->pMenu->Set(Tile::eUser3, (float)iposy);
                iposy++;
            }
            else if (itype == 8)
            {
                pme->pMenu->Set(Tile::eUser4, (float)iposy);
                iposy++;
            }
            itype_old = itype;
        }
        sprintf(picon, "%s\\%s", "Icons", pitem->GetIconOne(pPlayer));
        Tile* pelem = 0;
        for (NiTListItem<Tile*>* xelem = plisting->xChildren.m_pkTail; xelem;)
        {
            Tile* pTile = plisting->xChildren.GetPrev(xelem);
            SInt32 iSide = (SInt32)pTile->GetFloat(Tile::eUser14);
            if (!pTile->GetString(Tile::eUser1) || !pitem->GetFullName() || pTile->GetFloat(Tile::eListIndex) != -99.0f)
                continue;
            const char* pName = pitem->GetFullName();
            if (!_mbscmp((const unsigned char*)pTile->GetString(Tile::eUser1), (const unsigned char*)pName)
                && iSide == (bcont != 0) + 1)
            {
                pelem = pTile;
                break;
            }
        }
        Tile* pTile = pelem;
        if (pTile)
        {
            pTile->Set(Tile::eUser1, pitem->GetFullName());
            pTile->Set(Tile::eUser2, pitem->GetValueforMenu(1, 1, pme->bIsBarter, (Actor*)pme->pContainer, bcont));
            pTile->Set(Tile::eUser3, pitem->GetValueforMenu(2, 1, 0, 0, 0));
            pTile->Set(Tile::eUser4, pitem->GetValueforMenu(3, 1, 0, 0, 0));
            pTile->Set(Tile::eUser5, pitem->GetValueforMenu(4, 1, 0, 0, 0));
            pTile->Set(Tile::eUser6, picon);
            pTile->Set(Tile::eUser7, pitem->GetValueforMenu(0, 1, 0, 0, 0));
            pTile->Set(Tile::eUser9, itype);
            pTile->Set(Tile::eUser10, (pitem->GetWorn(false) != 0) + 1);
            pTile->Set(Tile::eUser11, iindex);
            pTile->Set(Tile::eListIndex, iposy);
            SInt32 StatusFlagIndex = pitem->GetStatusFlags();
            pTile->Set(Tile::eUser12, StatusFlagIndex);
            pTile->Set(Tile::eUser13, pitem->GetStatusIcon(StatusFlagIndex));
            pTile->Set(Tile::eUser14, (bcont != 0) + 1);
            NiTList<Tile*>* pSiblings = &pTile->GetParent()->xChildren;
            pSiblings->Remove(pTile);
            pSiblings->AddHead(pTile);
        }
        else
        {
            pTile = pme->InsertItem(picon, pitem->GetFullName(), pitem->GetTypeforMenu(), iposy, 0x33);
            pTile->Set(Tile::eUser2, pitem->GetValueforMenu(1, 1, pme->bIsBarter, (Actor*)pme->pContainer, bcont));
            pTile->Set(Tile::eUser3, pitem->GetValueforMenu(2, 1, 0, 0, 0));
            pTile->Set(Tile::eUser4, pitem->GetValueforMenu(3, 1, 0, 0, 0));
            pTile->Set(Tile::eUser5, pitem->GetValueforMenu(4, 1, 0, 0, 0));
            pTile->Set(Tile::eUser7, pitem->GetValueforMenu(0, 1, 0, 0, 0));
            pTile->Set(Tile::eUser10, (pitem->GetWorn(false) != 0) + 1);
            pTile->Set(Tile::eUser11, iindex);
            pTile->Set(Tile::eUser14, (bcont != 0) + 1);
            SInt32 StatusFlagIndex = pitem->GetStatusFlags();
            pTile->Set(Tile::eUser12, StatusFlagIndex);
            pTile->Set(Tile::eUser13, pitem->GetStatusIcon(StatusFlagIndex));
        }
        iposy++;
    }
    plisting->Set(Tile::eUser0, iposy - 1);
    for (NiTListItem<Tile*>* pNode = plisting->xChildren.m_pkHead; pNode;)
    {
        Tile* pTile = plisting->xChildren.GetNext(pNode);
        if (pTile->GetFloat(Tile::eListIndex) == -99.0f && pTile)
            delete pTile;
    }
    while (xlist.GetSize())
    {
        if (xlist.GetHead())
            delete xlist.RemoveHead();
    }
    pme->FilterFor(pme->iFilterFor);
    float fcurrent_encumbrance = 0.0f;
    float fmax_encumbrance = 0.0f;
    pPlayer->GetInventoryEncumbrance(fcurrent_encumbrance, fmax_encumbrance);
    ptile->Set(Tile::eUser13, (SInt32)fcurrent_encumbrance);
    ptile->Set(Tile::eUser14, (SInt32)fmax_encumbrance);
    ptile->Set(Tile::eUser6, pPlayer->GetGoldAmount());
    if (pactor)
    {
        ptile->Set(Tile::eUser11, pactor->GetFullName());
        ptile->Set(Tile::eUser12, (UInt32)pactor->GetBarterGoldBase());
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005987F0 XB1.2.1 0x823013E0 PC1.2 0x00598710 PC1.1 0x0058B3A0 PC1.0 0x0058B600 XB1.0 ?.
void ContainerMenu::FilterFor(SInt32 aiID)
{
    Tile* plisting = pItemList;
    NiTListItem<Tile*>* xelem = plisting->xChildren.m_pkTail;
    SInt32 ilast_type = 0;
    SInt32 iRow = -1;
    pMenu->Set(Tile::eUser1, -2.0f);
    this->pMenu->Set(Tile::eUser2, -2.0f);
    pMenu->Set(Tile::eUser3, -2.0f);
    pMenu->Set(Tile::eUser4, -2.0f);
    pMenu->Set(Tile::eUser15, -2.0f);
    pMenu->Set(Tile::eUser16, -2.0f);
    pMenu->Set(Tile::eUser17, -2.0f);
    pMenu->Set(Tile::eUser18, -2.0f);
    pMenu->Set(Tile::eUser19, -2.0f);
    pHeader->Set(Tile::eUser1, -2.0f);
    pHeader->Set(Tile::eUser2, -2.0f);
    pHeader->Set(Tile::eUser3, -2.0f);
    pHeader->Set(Tile::eUser4, -2.0f);
    SInt32 iLimit = iPlayerListPos;
    if (bContainerShown)
        iLimit = iContainerListPos;
    bool bfoundline = false;
    for (; xelem;)
    {
        Tile* pitem = plisting->xChildren.GetPrev(xelem);
        SInt32 itype = (SInt32)pitem->GetFloat(Tile::eUser9);
        SInt32 ibasetype = itype;
        SInt32 iListed = itype;
        if (pitem)
        {
            ItemChange* pitemchange = this->bContainerShown ? pContainer->GetInventoryItem((SInt32)pitem->GetFloat(Tile::eUser11), bIsBarter)
                : pPlayer->GetInventoryItem((SInt32)pitem->GetFloat(Tile::eUser11), 0);
            if (pitemchange)
            {
                InventoryMenu::SubType(ibasetype, pitemchange->GetContainerObject());
                delete pitemchange;
                itype = ibasetype;
            }
        }
        if (itype != ilast_type && (aiID & itype)
            && (pitem->GetFloat(Tile::eUser14) == 2.0f) == this->bContainerShown)
        {
            if (itype == 1)
                { pMenu->Set(Tile::eUser1, iRow); iRow++; }
            else if (itype == 2)
                { this->pMenu->Set(Tile::eUser2, iRow); iRow++; }
            else if (aiID == 4 || aiID == 8)
            {
                if (itype == 4)
                    { pHeader->Set(Tile::eUser1, iRow); iRow++; }
                else if (itype == 5)
                    { pHeader->Set(Tile::eUser2, iRow); iRow++; }
                else if (itype == 6)
                    { pHeader->Set(Tile::eUser3, iRow); iRow++; }
                else if (itype == 8)
                    { pHeader->Set(Tile::eUser1, iRow); iRow++; }
                else if (itype == 9)
                    { pHeader->Set(Tile::eUser2, iRow); iRow++; }
                else if (itype == 10)
                    { pHeader->Set(Tile::eUser3, iRow); iRow++; }
                else if (itype == 11)
                    { pHeader->Set(Tile::eUser4, iRow); iRow++; }
            }
            else if ((SInt32)aiID >= 0xF)
            {
                if (itype == 4)
                    { pMenu->Set(Tile::eUser3, iRow); iRow++; }
                else if (itype == 5)
                    { pMenu->Set(Tile::eUser4, iRow); iRow++; }
                else if (itype == 6)
                    { pMenu->Set(Tile::eUser15, iRow); iRow++; }
                else if (itype == 8)
                    { pMenu->Set(Tile::eUser16, iRow); iRow++; }
                else if (itype == 9)
                    { pMenu->Set(Tile::eUser17, iRow); iRow++; }
                else if (itype == 10)
                    { pMenu->Set(Tile::eUser18, iRow); iRow++; }
                else if (itype == 11)
                    { pMenu->Set(Tile::eUser19, iRow); iRow++; }
            }
        }
        if ((pitem->GetFloat(Tile::eUser14) == 2.0f) == this->bContainerShown)
            ilast_type = itype;
        if ((iListed & aiID) && (pitem->GetFloat(Tile::eUser14) == 2.0f) == this->bContainerShown)
        {
            pitem->Set(Tile::eUser8, 2.0f);
            { pitem->Set(Tile::eListIndex, iRow); iRow++; }
            if (iRow > iLimit && !bfoundline)
            {
                InterfaceManager::Instance(false, true);
                pitem->Set(Tile::eXDefault, InterfaceManager::Instance(false, true)->GetLastXDefault(1));
                bfoundline = true;
            }
        }
        else
        {
            pitem->Set(Tile::eUser8, 1.0f);
            if (itype > (SInt32)aiID)
                pitem->Set(Tile::eListIndex, 99999.0f);
            else
                pitem->Set(Tile::eListIndex, -2.0f);
        }
    }
    SInt32 iLast = iRow - 1;
    plisting->Set(Tile::eUser0, iLast < 0 ? 0 : iLast);
    pMenu->Set(Tile::eUser5, iLast >= 0 ? iLast : 0);
    if (pMenu->GetFloat(Tile::eUser19) == -2.0f)
    {
        Tile* pHeader = pMenu;
        pHeader->Set(Tile::eUser19, pHeader->GetFloat(Tile::eUser5));
    }
    if (pMenu->GetFloat(Tile::eUser18) == -2.0f)
    {
        Tile* pHeader = pMenu;
        pHeader->Set(Tile::eUser18, pHeader->GetFloat(Tile::eUser19));
    }
    if (pMenu->GetFloat(Tile::eUser17) == -2.0f)
    {
        Tile* pHeader = pMenu;
        pHeader->Set(Tile::eUser17, pHeader->GetFloat(Tile::eUser18));
    }
    if (pMenu->GetFloat(Tile::eUser16) == -2.0f)
    {
        Tile* pHeader = pMenu;
        pHeader->Set(Tile::eUser16, pHeader->GetFloat(Tile::eUser17));
    }
    if (pMenu->GetFloat(Tile::eUser15) == -2.0f)
    {
        Tile* pHeader = pMenu;
        pHeader->Set(Tile::eUser15, pHeader->GetFloat(Tile::eUser16));
    }
    if (pMenu->GetFloat(Tile::eUser4) == -2.0f)
    {
        Tile* pHeader = pMenu;
        pHeader->Set(Tile::eUser4, pHeader->GetFloat(Tile::eUser15));
    }
    if (pMenu->GetFloat(Tile::eUser3) == -2.0f)
    {
        Tile* pHeader = pMenu;
        pHeader->Set(Tile::eUser3, pHeader->GetFloat(Tile::eUser4));
    }
    if (pMenu->GetFloat(Tile::eUser2) == -2.0f)
    {
        Tile* pHeader = pMenu;
        pHeader->Set(Tile::eUser2, pHeader->GetFloat(Tile::eUser3));
    }
    if (pMenu->GetFloat(Tile::eUser1) == -2.0f)
    {
        Tile* pHeader = pMenu;
        pHeader->Set(Tile::eUser1, pHeader->GetFloat(Tile::eUser2));
    }
    if (pHeader->GetFloat(Tile::eUser4) == -2.0f)
        pHeader->Set(Tile::eUser4, pMenu->GetFloat(Tile::eUser5));
    if (pHeader->GetFloat(Tile::eUser3) == -2.0f)
        pHeader->Set(Tile::eUser3, pHeader->GetFloat(Tile::eUser4));
    if (pHeader->GetFloat(Tile::eUser2) == -2.0f)
        pHeader->Set(Tile::eUser2, pHeader->GetFloat(Tile::eUser3));
    if (pHeader->GetFloat(Tile::eUser1) == -2.0f)
        pHeader->Set(Tile::eUser1, pHeader->GetFloat(Tile::eUser2));
}

