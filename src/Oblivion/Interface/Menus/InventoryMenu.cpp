// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/InventoryMenu.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include <mbstring.h>
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/MenuShortcuts.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/QuantityMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESObjectBOOK.h"
#include "Types.h"
#include "TESShared/TESObjectREFR.h"

// GLOBAL PC1.2.1 0x00B3B3D9 XB1.2.1 0x82AF1597 PC1.2 0x00B3B3D9 PC1.1 0x00AFC299 PC1.0 0x00AE2C99 XB1.0 ?. Name src: OR PDB
static bool bMouseClicked;
class ContainerItemAndIndex;

// FUNCTION PC1.2.1 0x005A9BB0 XB1.2.1 0x82317250 PC1.2 0x005A9A70 PC1.1 0x0059C370 PC1.0 0x0059C3C0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005A9B00 XB1.2.1 ? PC1.2 0x005A99C0 PC1.1 0x0059BC50 PC1.0 0x0059BDF0 XB1.0 ?.
InventoryMenu::InventoryMenu()
{
    pFocus = 0;
    pItemList = 0;
    pScrollBar = 0;
    pScrollMarker = 0;
    pLastFocus = 0;
    fScrollOffset = 0.0f;
    pDropItem = 0;
    fDownTimer = 0.0f;
    iFilterFor = 31;
    cDelayFocusHide = -1;
    bMouseClicked = false;
}

// GLOBAL PC1.2.1 0x00B3B3DB XB1.2.1 0x82AF31D0 PC1.2 0x00B3B3DB PC1.1 0x00AFC29B PC1.0 0x00AE2C9B XB1.0 ?. Name src: OR PDB
MenuSort InventoryMenu::menuSorter;

// GLOBAL PC1.2.1 0x00B3B3DA XB1.2.1 ? PC1.2 0x00B3B3DA PC1.1 0x00AFC29A PC1.0 0x00AE2C9A XB1.0 ?. Name src: OR PDB
bool InventoryMenu::bDragging;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A9B40 XB1.2.1 0x823176A8 PC1.2 0x005A9A00 PC1.1 0x0059BCB0 PC1.0 0x0059BE50 XB1.0 ?.
void InventoryMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 9:
        pFocus = apTile;
        break;
    case 10:
        pItemList = apTile;
        break;
    case 11:
        pScrollBar = apTile;
        break;
    case 12:
        pScrollMarker = apTile;
        break;
    case 13:
        pHeader = apTile;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A9BE0 XB1.2.1 0x82317708 PC1.2 0x005A9AA0 PC1.1 0x0059BD10 PC1.0 0x0059BEB0 XB1.0 ?.
void InventoryMenu::DoDownClick(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    int mid = pim->GetCursorY();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    double y = pScrollMarker->GetRealY();
    bMouseClicked = true;
    fScrollOffset = (float)(y - mid);
#else
    float y = pScrollMarker->GetRealY() - mid;
    bMouseClicked = true;
    fScrollOffset = y;
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AC440 XB1.2.1 0x823177A0 PC1.2 0x005AC300 PC1.1 0x0059E470 PC1.0 0x0059E4C0 XB1.0 ?.
void InventoryMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0xC)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        int v = pim->GetCursorY();
        float imarker = ((fScrollOffset + v) - pScrollBar->GetRealY()) / pScrollMarker->GetFloat(Tile::eUser8);
        this->pScrollMarker->Set(Tile::eUser9, -1000000000.0f);
        this->pScrollMarker->Set(Tile::eUser9, (float)(int)imarker);
        this->pScrollMarker->Set(Tile::eUser9, 0.0f);
    }
    else if ((SInt32)aiID >= 0x3E9 && bMouseClicked)
    {
        if (InterfaceManager::Instance(false, true)->GetMouseHeldTime() > 1.0f)
            DraggingDrop(apTarget);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AA0A0 XB1.2.1 0x823193D8 PC1.2 0x005A9F60 PC1.1 0x0059C180 PC1.0 0x0059C320 XB1.0 ?.
void InventoryMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    Interface::HideMagicPopupMenu();
    pLastFocus = 0;
    if (pFocus)
    {
        this->pFocus->Set(Tile::eVisible, 1.0f);
        InterfaceManager::Instance(0, 1)->pMouseOverTarget = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AA0E0 XB1.2.1 0x82319478 PC1.2 0x005A9FA0 PC1.1 0x0059C1C0 PC1.0 F0x005A3550 XB1.0 ?.
void InventoryMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    SInt32 iold_y = (SInt32)pScrollBar->GetFloat(Tile::eUser7);
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    SInt32 scroll = (SInt32)pim->GetMouseWheel() / 120;
    pScrollMarker->Set(Tile::eUser9, (float)-scroll);
    this->pScrollMarker->Set(Tile::eUser9, 0.0f);
    if (iold_y != this->pScrollBar->GetFloat(Tile::eUser7))
    {
        DoLeave(aiID, (Tile*)apTarget);
        InterfaceManager::Instance(false, true)->ClearOverTileTarget(false);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AA1B0 XB1.2.1 0x82319610 PC1.2 0x005AA070 PC1.1 0x0059C280 PC1.0 0x0059C360 XB1.0 ?.
void InventoryMenu::DoIdle()
{
#ifdef VIBLIVION_SDL
    MenuShortcuts::UpdateHints(pMenu, MenuShortcuts::Hint::Drop);
#endif
    if (!cDelayFocusHide && pFocus)
    {
        this->pFocus->Set(Tile::eVisible, 1.0f);
        InterfaceManager::Instance(false, true)->pMouseOverTarget = 0;
    }
    if (--cDelayFocusHide < -1)
        cDelayFocusHide = -1;
    if (Interface::IsTopMenuID(Interface::eInventoryMenu))
        QuickKeysMenu::CheckQuickKeys();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005AC390 XB1.2.1 0x823196B8 PC1.2 0x005AC250 PC1.1 0x0059E3C0 PC1.0 0x0059E410 XB1.0 ?.
bool InventoryMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    if (Interface::IsTopMenuID(Interface::eInventoryMenu))
    {
        if (aiButton == Interface::eButtonLB)
        {
            SInt32 istate = appMain->GetControls()->CheckMenuButton(Interface::eButtonLB);
            if (istate == 2)
            {
                Tile* ptarget = InterfaceManager::Instance(false, true)->GetMouseOverTarget();
                if (ptarget)
                    DraggingDrop(ptarget);
                return true;
            }
        }
        else if (aiButton == Interface::eButtonLT)
        {
            if (afValue >= 1.0)
            {
                HUDMainMenu::ClickBars();
                return true;
            }
        }
        else if (aiButton == Interface::eButtonRT)
        {
            if (afValue >= 1.0)
            {
                HUDMainMenu::ClickSpell();
                return true;
            }
        }
        else if (aiButton == Interface::eButtonY)
        {
            QuickKeysMenu::CheckQuickKeys();
            return true;
        }
    }
    return false;
}

// Item tooltips. Names unknown.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A9C40 XB1.2.1 0x82318AF8 PC1.2 0x005A9B00 PC1.1 0x0059BD70 PC1.0 0x0059BF10 XB1.0 ?.
void InventoryMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if (aiID < 0x3E9 && (UInt32)(aiID - 0xE) > 4)
        return;
    if (!apTarget)
        return;
    if (aiID == 0xE && !apTarget->IsVisible())
    {
        apTarget = Tile::GetTileByName(apTarget, "inv_p4p5_header_text");
        InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(apTarget, 0xFDD, 0);
    }
    cDelayFocusHide = -1;
    pLastFocus = 0;
    Interface::HideMagicPopupMenu();
    if (apTarget && pFocus)
    {
#ifndef XENON
#ifdef VIBLIVION_SDL
        if (!PAD_UI())   // DoGamepadEvent played it
#endif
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
        this->pFocus->Set(Tile::eDepth, (float)(apTarget->GetRealDepth() - 0.5f));
        float border = (float)(iinset * 2);
        this->pFocus->Set(Tile::eWidth, apTarget->GetFloat(Tile::eWidth) - border);
        this->pFocus->Set(Tile::eHeight, apTarget->GetFloat(Tile::eHeight) - border);
        float fOffset = (float)iinset;
        this->pFocus->Set(Tile::eX, apTarget->GetRealX() + fOffset - (SInt32)icenterOffset);
        this->pFocus->Set(Tile::eY, apTarget->GetRealY() + fOffset);
        this->pFocus->Set(Tile::eVisible, 2.0f);
        this->pLastFocus = (Tile*)apTarget;
#ifdef VIBLIVION_SDL
        GetMenuTile()->Set(Tile::eUser18, 1.0f);   // the A hint (inv_hint_equip) shows for items only
#endif
        if (aiID < 0x3E9)
            return;
        this->iPlayerListPos = (SInt32)apTarget->GetFloat(Tile::eListIndex);
        SInt32 iindex = (SInt32)apTarget->GetFloat(Tile::eUser11);
        ItemChange* pitem = pPlayer->GetInventoryItem(iindex, 0);
#ifdef VIBLIVION_SDL
        if (pitem)   // its label: Equip or Unequip, as the Xbox build set it
        {
            InterfaceManager* pim = InterfaceManager::Instance(false, true);
            bool bWorn = pitem->IsWornDefault(false) || pitem->IsWornDefault(true);
            const char* pLabel = pim->pStringRoot ? pim->pStringRoot->GetString(Tile::AddNewTrait(bWorn ? "_unequip" : "_equip", -1)) : 0;
            GetMenuTile()->Set(Tile::eUser11, pLabel ? pLabel : "");
            GetMenuTile()->Set(Tile::eUser18, 2.0f);
        }
#endif
        if (pitem)
        {
            TESBoundObject* type1 = (TESBoundObject*)pitem->GetContainerObject();
            TESObjectBOOK* pbook = dynamic_cast<TESObjectBOOK*>(type1);
            TESBoundObject* type2 = (TESBoundObject*)pitem->GetContainerObject();
            TESEnchantableForm* penchitem = dynamic_cast<TESEnchantableForm*>(type2);
            TESBoundObject* type3 = (TESBoundObject*)pitem->GetContainerObject();
            MagicItem* pmagic = dynamic_cast<MagicItem*>(type3);
            float fMagPopX = this->pMenu->GetFloat(Tile::eUser10);
            float fdepth = this->pMenu->GetRealDepth();
            InterfaceManager::Instance(false, true);
            Tile* menuTile = this->GetMenuTile();
            float fbottom = (float)(InterfaceManager::GetScreenHeight() - menuTile->GetFloat(Tile::eUser12));
#ifdef VIBLIVION_SDL
            if (PAD_UI())
                fbottom += 88.0f; // two more rows above the original floating hints
#endif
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
        else if (this->pFocus)
        {
            this->pFocus->Set(Tile::eVisible, 1.0f);
            InterfaceManager::Instance(false, true)->pMouseOverTarget = 0;
        }
    }
    else if (this->pFocus)
    {
        this->pFocus->Set(Tile::eVisible, 1.0f);
        InterfaceManager::Instance(false, true)->pMouseOverTarget = 0;
    }
}

// GLOBAL PC1.2.1 0x00B38568 XB1.2.1 ? PC1.2 0x00B38568 PC1.1 0x00AF87B4 PC1.0 0x00ADEB20 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sDropQuestItemWarning;
// GLOBAL PC1.2.1 0x00B38A08 XB1.2.1 ? PC1.2 0x00B38A08 PC1.1 0x00AF8884 PC1.0 0x00ADED78 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sAnimatonCanNotDropItem;
// GLOBAL PC1.2.1 0x00B38A18 XB1.2.1 ? PC1.2 0x00B38A18 PC1.1 0x00AF8450 PC1.0 0x00ADF4B8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoJumpWarning;
// GLOBAL PC1.2.1 0x00B38A10 XB1.2.1 ? PC1.2 0x00B38A10 PC1.1 0x00AF8310 PC1.0 0x00ADF928 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNotEnoughRoomWarning;
// GLOBAL PC1.2.1 0x00B38A20 XB1.2.1 ? PC1.2 0x00B38A20 PC1.1 0x00AF7BA0 PC1.0 0x00ADEAD0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sAnimationCanNotEquipWeapon;
// GLOBAL PC1.2.1 0x00B38A30 XB1.2.1 ? PC1.2 0x00B38A30 PC1.1 0x00AF84D8 PC1.0 0x00ADF588 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCantEquipGeneric;
// GLOBAL PC1.2.1 0x00B38A38 XB1.2.1 ? PC1.2 0x00B38A38 PC1.1 0x00AF8084 PC1.0 0x00ADEC38 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sAnimationCanNotUnequip;
// GLOBAL PC1.2.1 0x00B38560 XB1.2.1 ? PC1.2 0x00B38560 PC1.1 0x00AF7F10 PC1.0 0x00ADEF98 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCantRemoveWornItem;
// GLOBAL PC1.2.1 0x00B38688 XB1.2.1 ? PC1.2 0x00B38688 PC1.1 0x00AF79C4 PC1.0 0x00ADEF08 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iInventoryAskQuantityAt;

// GLOBAL PC1.2.1 0x00B140E4 XB1.2.1 ? PC1.2 0x00B140E4 PC1.1 0x00AD4B94 PC1.0 0x00ABF5A4 XB1.0 ?. Name src: OR PDB
SInt32 InventoryMenu::iNumberItemschoose = -1;

// Opens the quantity prompt for taking a stack.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AB800 XB1.2.1 0x82317900 PC1.2 0x005AB6C0 PC1.1 0x0059D850 PC1.0 0x0059D8A0 XB1.0 ?.
void InventoryMenu::DropObject(NiPoint3 ppoint, bool abPlayerControlled)
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eInventoryMenu);
    if (!ptile)
        return;
    InventoryMenu* pme = (InventoryMenu*)ptile->GetMenu();
    if (!pme || !pme->pDropItem)
        return;
    pme->pDropItem->GetWorn(false);
    TESBoundObject* pobject = pme->pDropItem->GetContainerObject();
    TESObjectREFR* pdropRef = 0;
    if (pme->pDropItem->pExtraObjectList && InventoryMenu::iNumberItemschoose == 1)
    {
        TESBoundObject* pObj = pme->pDropItem->GetContainerObject();
        ExtraDataList* pExtra = pme->pDropItem->pExtraObjectList->m_item;
        pdropRef = pPlayer->DropObject(pObj, pExtra, 1, &ppoint, 0);
    }
    else
    {
        BSSimpleList<ExtraDataList*>* plist = pme->pDropItem->pExtraObjectList;
        if (plist && !plist->IsEmpty())
        {
            while (InventoryMenu::iNumberItemschoose)
            {
                if (!plist || !plist->m_item)
                    break;
                SInt32 icount = plist->m_item->GetCount();
                if ((SInt32)InventoryMenu::iNumberItemschoose < plist->m_item->GetCount())
                    icount = InventoryMenu::iNumberItemschoose;
                pPlayer->DropObject(pme->pDropItem->GetContainerObject(), plist->m_item, icount, &ppoint, 0);
                plist = plist->m_pkNext;
                InventoryMenu::iNumberItemschoose -= icount;
            }
        }
        if ((SInt32)InventoryMenu::iNumberItemschoose > 0)
            pPlayer->DropObject(pme->pDropItem->GetContainerObject(), 0, InventoryMenu::iNumberItemschoose, &ppoint, 0);
    }
    if (pobject && pobject->GetFormType() == AMMO_ID && ArrowProjectile::GetArrowCount() > 0)
        ArrowProjectile::DeleteAttachedArrows(pobject, InventoryMenu::iNumberItemschoose, pPlayer, 1, 1);
    if (pdropRef && abPlayerControlled)
        pPlayer->CreateDropSpring(pdropRef);
    UpdateList();
}

// GLOBAL PC1.2.1 0x00B3B3D8 XB1.2.1 ? PC1.2 0x00B3B3D8 PC1.1 0x00AFC298 PC1.0 0x00AE2C98 XB1.0 ?. Name src: OR PDB
bool InventoryMenu::bDrop;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005ABBC0 XB1.2.1 0x82317E98 PC1.2 0x005ABA80 PC1.1 0x0059DBD0 PC1.0 0x0059DC20 XB1.0 ?.
void InventoryMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    QuickKeysMenu* pquickKeysTile = (QuickKeysMenu*)Tile::GetMenuByClass(Interface::eQuickKeysMenu);
    bMouseClicked = false;
    if (aiID >= 1 && aiID <= 5)
    {
        SwitchTabs(aiID, apTarget);
        return;
    }
    if (aiID == 7 || aiID == 8)
    {
        SInt32 ipage = (SInt32)this->pMenu->GetFloat(Tile::eUser0);
        if (aiID == 7)
            ipage--;
        else
            ipage++;
        if (ipage < 1)
            ipage = 5;
        else if (ipage > 5)
            ipage = 1;
        this->pMenu->Set(Tile::eUser0, (float)ipage);
        SwitchTabs(ipage, 0);
        return;
    }
    ItemChange* pitem;
    if (pquickKeysTile && QuickKeysMenu::bMenuVisible && (SInt32)aiID >= 0x3E9)
    {
        SInt32 iindex = (SInt32)apTarget->GetFloat(Tile::eUser11);
        pitem = pPlayer->GetInventoryItem(iindex, 0);
        if (!pitem)
            return;
        pquickKeysTile->AddItemToList(pitem->GetItemChangeObject());
        if (pitem->GetQuickKey() != -1)
        {
            pitem->SetQuickKey(QuickKeysMenu::GetCurrentKey());
            QuickKeysMenu::CheckForItemsGone();
        }
        else
        {
            TESContainer* pCont = pPlayer->HasContainer();
            InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(pPlayer, pCont);
            if (pinventory)
            {
                ExtraDataList* list = 0;
                if (pitem->pExtraObjectList)
                    list = pitem->pExtraObjectList->m_item;
                pinventory->SetQuickKeyItem(pitem->GetContainerObject(), list, QuickKeysMenu::GetCurrentKey());
            }
        }
        delete pitem;
        return;
    }
    if (aiID >= 0xE && aiID <= 0x12)
    {
        SInt32 WeaponType = aiID - 0xE;
        if (InventoryMenu::menuSorter.GetCol() == WeaponType)
        {
            InventoryMenu::menuSorter.ToggleOrder();
            UpdateList();
            return;
        }
        InventoryMenu::menuSorter.SetCol(WeaponType);
        InventoryMenu::menuSorter.SetAscending();
        UpdateList();
        return;
    }
    if ((SInt32)aiID < 0x3E9)
        return;
    SInt32 iindex = (SInt32)apTarget->GetFloat(Tile::eUser11);
    pitem = pPlayer->GetInventoryItem(iindex, 0);
    if (!pitem)
        return;
    {
        NiPoint3 dropPoint = NiPoint3::ZERO;
#ifdef VIBLIVION // a pending quantity drop is consumed even if refused (retail: the flag could stick and drop on the next click)
        Controls* controls = appMain->GetControls();
        // Shift counts once pressed in the menu, as retail's: one held to run does not drop. A pad's Drop sets it too.
        const bool shift = (InterfaceManager::Instance(false, true)->iModifierKeys & (1 << 2)) != 0;
        const bool dropping = shift || bDrop;
        bDrop = false;
        if (dropping)
#else
        bool bShift = (InterfaceManager::Instance(false, true)->iModifierKeys & (1 << 2)) != 0;
        if (bShift || InventoryMenu::bDrop)
#endif
        {
            if (pitem->GetItemChangeObject()->GetQuestObject())
            {
                Interface::ShowText(sDropQuestItemWarning.uValue.str, 0, 1, -1.0f);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                // 1.2 change: a refused click also clears the chosen item count.
                InventoryMenu::iNumberItemschoose = -1;
#endif
                return;
            }
            if (pPlayer->GetAnimAction() != ANIM_ACTION_NONE && pitem->GetWorn(0))
            {
                Interface::ShowText(sAnimatonCanNotDropItem.uValue.str, 0, 1, -1.0f);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                InventoryMenu::iNumberItemschoose = -1;
#endif
                return;
            }
            if (pPlayer->IsInAir())
            {
                Interface::ShowText(sNoJumpWarning.uValue.str, 0, 1, -1.0f);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                InventoryMenu::iNumberItemschoose = -1;
#endif
                return;
            }
            if (!pPlayer->GetDropPoint(pitem->GetItemChangeObject(), dropPoint, 1, InventoryMenu::iNumberItemschoose == -1))
            {
                Interface::ShowText(sNotEnoughRoomWarning.uValue.str, 0, 1, -1.0f);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                InventoryMenu::iNumberItemschoose = -1;
#endif
                return;
            }
        }
        if (InventoryMenu::iNumberItemschoose == -1)
        {
#ifdef VIBLIVION // a failed QuantityMenu no longer leaves the drop flag set
            const SInt32 stack = pitem->GetCount();
            const bool ingredient = pitem->GetItemChangeObject()->GetFormType() == INGR_ID;
            const SInt32 shortcut = dropping ? MenuShortcuts::DropCount(controls, stack) : -1;
            if (shortcut > 0)
                iNumberItemschoose = shortcut;
            else if (shift && stack > 1 && (ingredient || stack >= iInventoryAskQuantityAt.uValue.i))
            {
                bDrop = QuantityMenu::Create(iNumberItemschoose, aiID, apTarget, stack, 0);
                delete pitem;
                return;
            }
            else
                iNumberItemschoose = dropping || ingredient || stack <= 1 ? 1 : stack;
#else
            if (pitem->GetCount() > 1)
            {
                if (pitem->GetItemChangeObject()->GetFormType() == INGR_ID)
                {
                    bool bShift2 = (InterfaceManager::Instance(false, true)->iModifierKeys & (1 << 2)) != 0;
                    if (bShift2)
                    {
                        InventoryMenu::bDrop = true;
                        QuantityMenu::Create(InventoryMenu::iNumberItemschoose, aiID, (Tile*)apTarget, pitem->GetCount(), 0);
                        return;
                    }
                    InventoryMenu::iNumberItemschoose = 1;
                }
                else
                {
                    if (pitem->GetCount() >= iInventoryAskQuantityAt.uValue.i)
                    {
                        bool bShift3 = (InterfaceManager::Instance(false, true)->iModifierKeys & (1 << 2)) != 0;
                        if (bShift3)
                        {
                            InventoryMenu::bDrop = true;
                            QuantityMenu::Create(InventoryMenu::iNumberItemschoose, aiID, (Tile*)apTarget, pitem->GetCount(), 0);
                            return;
                        }
                    }
                    bool bShift4 = (InterfaceManager::Instance(false, true)->iModifierKeys & (1 << 2)) != 0;
                    if (bShift4 || InventoryMenu::bDrop)
                        InventoryMenu::iNumberItemschoose = 1;
                    else
                        InventoryMenu::iNumberItemschoose = pitem->GetCount();
                }
            }
            if (InventoryMenu::iNumberItemschoose == -1)
                InventoryMenu::iNumberItemschoose = 1;
#endif
        }
#ifdef VIBLIVION
        if (dropping)
#else
        bool bShift5 = (InterfaceManager::Instance(false, true)->iModifierKeys & (1 << 2)) != 0;
        if (bShift5 || InventoryMenu::bDrop)
#endif
        {
            if (pitem->pExtraObjectList && pitem->pExtraObjectList->GetItem() && pitem->IsFirstExtraLeveledCreature()
                && pitem->pExtraObjectList->m_item->GetWorn(false))
            {
                Interface::ShowText(sCantRemoveWornItem.uValue.str, 0, 1, -1.0f);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                InventoryMenu::iNumberItemschoose = -1;
#endif
                return;
            }
            pPlayer->PlayPickUpSound(pitem->GetItemChangeObject(), 0, 0);
            pDropItem = pitem;
            TESForm* type = pitem->GetItemChangeObject();
            DropObject(dropPoint, 0);
            if (type->GetFormType() == BOOK_ID && type == pPlayer->GetSelectedScroll())
                pPlayer->SetSelectedScroll(0);
            pPlayer->CheckShieldTorch((TESBoundObject*)type, 0);
            pPlayer->UpdatePlayer3d();
            pPlayer->GetCurrentAIProcess()->RefreshMagicShaderEffects(pPlayer, true, false, false);
            return;
        }
    }
    if (!pitem->GetWorn(0))
    {
        if (pitem->GetItemChangeObject()->GetFormType() == BOOK_ID)
        {
            TESEnchantableForm* penchantable = dynamic_cast<TESEnchantableForm*>((TESBoundObject*)pitem->GetItemChangeObject());
            if (penchantable && penchantable->GetFormEnchanting())
            {
                pPlayer->SetSelectedScroll((TESObjectBOOK*)pitem->GetItemChangeObject());
                return;
            }
        }
        if (pPlayer->GetCurrentAIProcess()->GetWeaponDrawn() && pitem->pContainerObj->GetFormType() == WEAP_ID && pPlayer->GetAnimAction() != ANIM_ACTION_NONE)
        {
            Interface::ShowText(sAnimationCanNotEquipWeapon.uValue.str, 0, 1, -1.0f);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            InventoryMenu::iNumberItemschoose = -1;
#endif
            return;
        }
        apTarget->Set(Tile::eUser10, (float)(((apTarget->GetFloat(Tile::eUser10) != 2.0f ? true : false) ? 1 : 0) + 1));
        BSSimpleList<ExtraDataList*>* list = pitem->pExtraObjectList;
        if (list && !list->IsEmpty())
        {
            if (list->m_item->GetLeveledCreature())
            {
                Interface::ShowText(sCantEquipGeneric.uValue.str, 0, 1, -1.0f);
                apTarget->Set(Tile::eUser10, 1.0f);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                InventoryMenu::iNumberItemschoose = -1;
#endif
                return;
            }
            pPlayer->EquipObject(pitem->GetItemChangeObject(), InventoryMenu::iNumberItemschoose, pitem->pExtraObjectList->m_item, 0, 0);
        }
        else
        {
            ExtraDataList* pextra = 0;
            if (list)
            {
                pextra = list->m_item;
                if (pextra && pextra->GetCount() < (SInt32)InventoryMenu::iNumberItemschoose)
                    pextra = 0;
            }
            pPlayer->EquipObject(pitem->GetItemChangeObject(), InventoryMenu::iNumberItemschoose, pextra, 0, 0);
        }
    }
    else
    {
        pPlayer->PlayPickUpSound(pitem->GetItemChangeObject(), 0, 0);
        switch (pitem->GetItemChangeObject()->GetFormType())
        {
        case ARMO_ID:
        case CLOT_ID:
        case WEAP_ID:
        case AMMO_ID:
            if (pPlayer->GetAnimAction() != ANIM_ACTION_NONE)
            {
                Interface::ShowText(sAnimationCanNotUnequip.uValue.str, 0, 1, -1.0f);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                InventoryMenu::iNumberItemschoose = -1;
#endif
                return;
            }
            break;
        }
        apTarget->Set(Tile::eUser10, (float)(((apTarget->GetFloat(Tile::eUser10) != 2.0f ? true : false) ? 1 : 0) + 1));
        if (pitem->pExtraObjectList)
            pPlayer->UnEquipObject(pitem->GetItemChangeObject(), InventoryMenu::iNumberItemschoose, pitem->pExtraObjectList->m_item, true, false, false);
        else
            pPlayer->UnEquipObject(pitem->GetItemChangeObject(), InventoryMenu::iNumberItemschoose, 0, true, false, false);
        pPlayer->CheckShieldTorch(pitem->GetItemChangeObject(), 0);
    }
    pPlayer->UpdatePlayer3d();
    pPlayer->GetCurrentAIProcess()->RefreshMagicShaderEffects(pPlayer, true, false, false);
    pPlayer->ResetArmorRating();
    UpdateList();
    InventoryMenu::iNumberItemschoose = -1;
    InventoryMenu::bDrop = false;
    delete pitem;
    return;
}

// FUNCTION PC1.2.1 0x00597A10 XB1.2.1 ? PC1.2 0x00597970 PC1.1 0x0058B2B0 PC1.0 0x0058B510 XB1.0 ?.
template class NiTListBase<DFALL<ContainerItemAndIndex *>,ContainerItemAndIndex *>;

// FUNCTION PC1.2.1 0x00597A20 XB1.2.1 0x82302AE8 PC1.2 0x00597980 PC1.1 0x0058B2C0 PC1.0 0x0058B520 XB1.0 ?.
template class NiTListBase<DFALL<ContainerItemAndIndex * >, ContainerItemAndIndex * >;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AAB60 XB1.2.1 0x8231A810 PC1.2 0x005AAA20 PC1.1 0x0059CCE0 PC1.0 0x0059CD30 XB1.0 ?.
Tile* InventoryMenu::InsertItem(const char* apIcon, const char* apName, SInt32 aiType, SInt32 aiY, SInt32 aiID)
{
    char pname[256];
    BSStringT<char> xicon_normal(apIcon);
    BSStringT<char> xtemplate_name("item_template");
    const char* icon = xicon_normal.m_data;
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


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AA210 XB1.2.1 0x8231BAB8 PC1.2 0x005AA0D0 PC1.1 0x0059C2E0 PC1.0 0x0058B480 XB1.0 ?.
void InventoryMenu::SubType(SInt32& arCategory, TESBoundObject* apForm)
{
    ENUM_FORM_ID uiType = apForm->GetFormType();
    if (uiType == 0x19)
        arCategory = 6;
    else if (uiType == 0x28)
        arCategory = 5;
    else if (uiType == 0x13)
        arCategory = 4;
    else if (uiType == 0x15)
        arCategory = 8;
    else if (uiType == 0x27)
        arCategory = 9;
    else if (uiType == 0x26 || uiType == 0x2A || apForm == pWelkyndStone || apForm == pVarlaStone)
        arCategory = 10;
    else if (arCategory == 8)
        arCategory = 11;
}

// Inventory list entry.
// Type location src: inferred.
// CLASS InventoryItemAndIndex. Name src: OR PDB
class InventoryItemAndIndex
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    InventoryItemAndIndex(ItemChange* apItem, SInt32 aiIndex)
    {
        pItem = apItem;
        iIndex = aiIndex;
    }
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~InventoryItemAndIndex()
    {
        if (pItem)
            delete pItem;
    }

    ItemChange* pItem;              // 00. Name src: OR PDB
    SInt32 iIndex;                  // 04. Name src: OR PDB
};

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005AA2A0 XB1.2.1 0x823197A8 PC1.2 0x005AA160 PC1.1 0x0059C390 PC1.0 0x0059C3E0 XB1.0 ?.
SInt32 InventoryMenu::ItemCompareFunc(InventoryItemAndIndex* apCompare1, InventoryItemAndIndex* apCompare2)
{
    ItemChange* pitem1 = apCompare1->pItem;
    ItemChange* pitem2 = apCompare2->pItem;
    SInt32 itype1 = pitem1->GetTypeforMenu();
    SubType(itype1, pitem1->GetContainerObject());
    SInt32 itype2 = pitem2->GetTypeforMenu();
    SubType(itype2, pitem2->GetContainerObject());
    if ((SInt32)itype1 > (SInt32)itype2)
        return 1;
    if ((SInt32)itype1 < (SInt32)itype2)
        return -1;
    SInt32 isort = InventoryMenu::menuSorter.Compare(pitem1, pitem2);
    if (isort > 0)
        return 1;
    if (isort < 0)
        return -1;
    float fvalue1 = pitem1->GetValueforMenuCol4(true, 0, 0, 0);
    float fvalue2 = pitem2->GetValueforMenuCol4(true, 0, 0, 0);
    if (fvalue2 > fvalue1)
        return 1;
    if (fvalue1 > fvalue2)
        return -1;
    if (!pitem1->GetWorn(0) && pitem2->GetWorn(0))
        return 1;
    if (pitem1->GetWorn(0) && !pitem2->GetWorn(0))
        return -1;
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005AACF0 XB1.2.1 0x8231A9C8 PC1.2 0x005AABB0 PC1.1 0x0059CC20 PC1.0 0x0059CC70 XB1.0 ?.
void InventoryMenu::SwitchTabs(SInt32 aiID, Tile* apTarget)
{
    pMenu->Set(Tile::eUser0, (float)aiID);
    InterfaceManager::Instance(false, true)->cInventoryPageNumber = (char)aiID;
    if (aiID > 1)
        iFilterFor = 1 << (aiID - 2);
    else
        this->iFilterFor = 0x1F;
    FilterFor(this->iFilterFor);
    if (InterfaceManager::Instance(false, true)->bMouseInMotion)
    {
        pScrollMarker->Set(Tile::eUser9, -9999999.0f);
        this->pScrollMarker->Set(Tile::eUser9, 0.0f);
    }
    Tile* ptile = InterfaceManager::Instance(false, true)->GetMouseOverTarget();
    if (ptile)
        DoLeave((SInt32)ptile->GetFloat(Tile::eID), ptile);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AA3A0 XB1.2.1 0x8231AB58 PC1.2 0x005AA260 PC1.1 0x0059C490 PC1.0 0x0059C4E0 XB1.0 ?.
void InventoryMenu::FilterFor(SInt32 aiID)
{
    NiTListItem<Tile*>* xelem = pItemList->xChildren.m_pkTail;
    SInt32 ilast_type = 0;
    SInt32 iRow = -1;
    pMenu->Set(Tile::eUser1, -2.0f);
    this->pMenu->Set(Tile::eUser2, -2.0f);
    pMenu->Set(Tile::eUser3, -2.0f);
    pMenu->Set(Tile::eUser4, -2.0f);
    pMenu->Set(Tile::eUser13, -2.0f);
    pMenu->Set(Tile::eUser14, -2.0f);
    pMenu->Set(Tile::eUser15, -2.0f);
    pMenu->Set(Tile::eUser16, -2.0f);
    pMenu->Set(Tile::eUser17, -2.0f);
    pHeader->Set(Tile::eUser1, -2.0f);
    this->pHeader->Set(Tile::eUser2, -2.0f);
    this->pHeader->Set(Tile::eUser3, -2.0f);
    this->pHeader->Set(Tile::eUser4, -2.0f);
    SInt32 itargetlistpos = iPlayerListPos;
    bool bfoundline = false;
    for (; xelem;)
    {
        Tile* pitem = this->pItemList->xChildren.GetPrev(xelem);
        SInt32 itype = (SInt32)pitem->GetFloat(Tile::eUser9);
        SInt32 iListed = itype;
        if (pitem)
        {
            ItemChange* pitemchange = pPlayer->GetInventoryItem((SInt32)pitem->GetFloat(Tile::eUser11), 0);
            if (pitemchange)
            {
                SubType(itype, pitemchange->GetContainerObject());
                delete pitemchange;
            }
        }
        if (itype != ilast_type && (aiID & itype))
        {
            if (itype == 1)
                { pMenu->Set(Tile::eUser1, iRow); iRow++; }
            else if (itype == 2)
                { pMenu->Set(Tile::eUser2, iRow); iRow++; }
            else if (aiID == 4 || aiID == 8)
            {
                if (itype == 4)
                    { this->pHeader->Set(Tile::eUser1, iRow); iRow++; }
                else if (itype == 5)
                    { this->pHeader->Set(Tile::eUser2, iRow); iRow++; }
                else if (itype == 6)
                    { this->pHeader->Set(Tile::eUser3, iRow); iRow++; }
                else if (itype == 8)
                    { this->pHeader->Set(Tile::eUser1, iRow); iRow++; }
                else if (itype == 9)
                    { this->pHeader->Set(Tile::eUser2, iRow); iRow++; }
                else if (itype == 10)
                    { this->pHeader->Set(Tile::eUser3, iRow); iRow++; }
                else if (itype == 11)
                    { this->pHeader->Set(Tile::eUser4, iRow); iRow++; }
            }
            else if ((SInt32)aiID >= 0xF)
            {
                if (itype == 4)
                    { pMenu->Set(Tile::eUser3, iRow); iRow++; }
                else if (itype == 5)
                    { pMenu->Set(Tile::eUser4, iRow); iRow++; }
                else if (itype == 6)
                    { pMenu->Set(Tile::eUser13, iRow); iRow++; }
                else if (itype == 8)
                    { pMenu->Set(Tile::eUser14, iRow); iRow++; }
                else if (itype == 9)
                    { pMenu->Set(Tile::eUser15, iRow); iRow++; }
                else if (itype == 10)
                    { pMenu->Set(Tile::eUser16, iRow); iRow++; }
                else if (itype == 11)
                    { pMenu->Set(Tile::eUser17, iRow); iRow++; }
            }
        }
        ilast_type = itype;
        if (iListed & aiID)
        {
            pitem->Set(Tile::eUser8, 2.0f);
            { pitem->Set(Tile::eListIndex, iRow); iRow++; }
            if (iRow > itargetlistpos && !bfoundline)
            {
                InterfaceManager::Instance(false, true);
                UInt32& ruiLastX = InterfaceManager::Instance(false, true)->iLastXDefault;
                ++ruiLastX;
                pitem->Set(Tile::eXDefault, (float)ruiLastX);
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
    this->pItemList->Set(Tile::eUser0, iLast < 0 ? 0 : iLast);
    pMenu->Set(Tile::eUser5, iLast >= 0 ? iLast : 0);
    if (pMenu->GetFloat(Tile::eUser17) == -2.0f)
    {
        Tile* pHeader = pMenu;
        pHeader->Set(Tile::eUser17, pHeader->GetFloat(Tile::eUser5));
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
    if (pMenu->GetFloat(Tile::eUser14) == -2.0f)
    {
        Tile* pHeader = pMenu;
        pHeader->Set(Tile::eUser14, pHeader->GetFloat(Tile::eUser15));
    }
    if (pMenu->GetFloat(Tile::eUser13) == -2.0f)
    {
        Tile* pHeader = pMenu;
        pHeader->Set(Tile::eUser13, pHeader->GetFloat(Tile::eUser14));
    }
    if (pMenu->GetFloat(Tile::eUser4) == -2.0f)
    {
        Tile* pHeader = pMenu;
        pHeader->Set(Tile::eUser4, pHeader->GetFloat(Tile::eUser13));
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
    if (this->pHeader->GetFloat(Tile::eUser4) == -2.0f)
        this->pHeader->Set(Tile::eUser4, pMenu->GetFloat(Tile::eUser5));
    if (this->pHeader->GetFloat(Tile::eUser3) == -2.0f)
        this->pHeader->Set(Tile::eUser3, this->pHeader->GetFloat(Tile::eUser4));
    if (this->pHeader->GetFloat(Tile::eUser2) == -2.0f)
        this->pHeader->Set(Tile::eUser2, this->pHeader->GetFloat(Tile::eUser3));
    if (this->pHeader->GetFloat(Tile::eUser1) == -2.0f)
        this->pHeader->Set(Tile::eUser1, this->pHeader->GetFloat(Tile::eUser2));
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AB5A0 XB1.2.1 0x823172B8 PC1.2 0x005AB460 PC1.1 0x0059D620 PC1.0 0x0059D670 XB1.0 ?.
Tile* InventoryMenu::Create()
{
    Tile* pOld = (Tile*)Tile::GetMenuByClass(Interface::eInventoryMenu);
    if (pOld)
        delete pOld;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float fDepth = Tile::GetMaximumDepth();
    Tile* pTile = pin->GetMenusRoot()->ReadFile("Data\\Menus\\Main\\inventory_menu.xml");
    Menu* pBase = pTile->GetMenu();
    Menu::RemoveFromXMLArchive("Data\\Menus\\Main\\inventory_menu.xml", pBase);
    if (!pBase)
        return 0;
    if (pBase->GetClass() == 0x3EA)
    {
        pBase->SetMenuTile(dynamic_cast<TileMenu*>(pTile));
        InventoryMenu* pMenu = dynamic_cast<InventoryMenu*>(pBase);
        if (!pMenu->IsWellFormedMenu())
        {
            Warning("Inventory Menu Creation Failed... Are your menu and art resources up to date?");
            return 0;
        }
        if (pTile->GetFloat(Tile::eStackingType) == 6006.0f || pTile->GetFloat(Tile::eStackingType) == 102.0f)
            pTile->Set(Tile::eDepth, fDepth);
        pTile->Set(Tile::eUser1, -2.0f);
        pTile->Set(Tile::eUser2, -2.0f);
        pTile->Set(Tile::eUser3, -2.0f);
        pTile->Set(Tile::eUser4, -2.0f);
        pTile->Set(Tile::eUser5, 0.0f);
        pTile->Set(Tile::eUser6, 0.0f);
        pTile->Set(Tile::eUser7, 0.0f);
        pTile->Set(Tile::eUser8, 0.0f);
        pTile->Set(Tile::eUser9, 0.0f);
        UpdateList();
        bMouseClicked = false;
        char cPage = InterfaceManager::Instance(false, true)->GetInventoryPageNumber();
        if (cPage != -1)
            pMenu->SwitchTabs(cPage, 0);
        pMenu->pScrollBar->Set(Tile::eUser5, -999999.0f);
        pMenu->pScrollBar->Set(Tile::eUser5, 0.0f);
        pBase->PrepForVisibility(1);
        return pTile;
    }
    if (pBase->GetMenuTile())
        delete pBase;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AB980 XB1.2.1 0x82317B88 PC1.2 0x005AB840 PC1.1 0x0059D9D0 PC1.0 0x0059DA20 XB1.0 ?.
void InventoryMenu::DraggingDrop(Tile* apTarget)
{
    Tile* ptile = InterfaceManager::Instance(false, true)->GetMouseOverTarget();
    if (!ptile)
    {
        ptile = apTarget;
        if (!ptile)
            return;
    }
    SInt32 iindex = (SInt32)ptile->GetFloat(Tile::eUser11);
    ItemChange* pitem = pPlayer->GetInventoryItem(iindex, 0);
    if (pitem->GetContainerObject()->GetQuestObject())
    {
        Interface::ShowText(sDropQuestItemWarning.uValue.str, 0, 1, -1.0f);
        return;
    }
    if (pPlayer->GetAnimAction() != ANIM_ACTION_NONE && pitem->GetWorn(0))
    {
        Interface::ShowText(sAnimatonCanNotDropItem.uValue.str, 0, 1, -1.0f);
        return;
    }
    ExtraDataList* pFirst;
    if (pitem->pExtraObjectList && pitem->pExtraObjectList->GetItem() && (pFirst = pitem->pExtraObjectList->m_item) != 0 && pFirst->GetLeveledCreature()
        && pitem->pExtraObjectList->m_item->GetWorn(false))
    {
        Interface::ShowText(sCantRemoveWornItem.uValue.str, 0, 1, -1.0f);
        return;
    }
    Tile* ptarget = (Tile*)Tile::GetMenuByClass(Interface::eInventoryMenu);
    if (!ptarget)
        return;
    InventoryMenu* pme = (InventoryMenu*)ptarget->GetMenu();
    pme->pDropItem = pitem;
    NiPoint3 point;
    if (pPlayer->IsInAir())
    {
        Interface::ShowText(sNoJumpWarning.uValue.str, 0, 1, -1.0f);
    }
    else if (pPlayer->GetDropPoint(pitem->GetContainerObject(), point, 0, false))
    {
        InventoryMenu::bDragging = true;
        InventoryMenu::iNumberItemschoose = pitem->GetCount();
        InterfaceManager::Instance(false, true)->PopFromEnterStack(1, false);
        InterfaceManager::Instance(false, true)->PreIdleStuff();
        InterfaceManager::Instance(false, true)->Idle();
        InterfaceManager::Instance(false, true)->PostIdleStuff();
        Interface::HideMenus();
        DropObject(point, 1);
        InterfaceManager::Instance(false, true)->SetDragDroppingState(1);
        return;
    }
    else
    {
        Interface::ShowText(sNotEnoughRoomWarning.uValue.str, 0, 1, -1.0f);
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    InventoryMenu::iNumberItemschoose = -1;
#endif
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AADC0 XB1.2.1 0x82319908 PC1.2 0x005AAC80 PC1.1 0x0059CE60 PC1.0 0x0059CEB0 XB1.0 ?.
void InventoryMenu::UpdateList()
{
    Tile* pnew = (Tile*)Tile::GetMenuByClass(Interface::eInventoryMenu);
    if (!pnew)
        return;
    InventoryMenu* pme = (InventoryMenu*)pnew->GetMenu();
    if (pme->pDropItem)
        delete pme->pDropItem;
    pme->pDropItem = 0;
    InventoryMenu::bDrop = 0;
    InventoryMenu::iNumberItemschoose = 0xFFFFFFFF;
    if (!pPlayer)
        return;
    Tile* plisting = pme->pItemList;
    SInt32 inumItems = pPlayer->GetInventoryCount(false);
    SInt32 ilistSize = 0;
    BSSimpleList<InventoryItemAndIndex*> inventoryList;
    for (SInt32 iitemIdx = 0; iitemIdx < inumItems; iitemIdx++)
    {
        ItemChange* pitem = pPlayer->GetInventoryItem(iitemIdx, false);
        if (!pitem)
            continue;
        if (pitem->ShouldDisplayItem(pPlayer, false, true, true, false) && !TESContainer::IsGold(pitem->GetContainerObject()))
        {
            InventoryItemAndIndex* xII = new InventoryItemAndIndex(pitem, iitemIdx);
            inventoryList.AddHead(xII);
            ilistSize++;
        }
        else
            delete pitem;
    }
    inventoryList.Sort(ItemCompareFunc);
    Tile* pcurfoc = InterfaceManager::Instance(false, true)->GetMouseOverTarget();
    if (pcurfoc && pcurfoc->GetFloat(Tile::eID) >= 1001.0f)
    {
        pme->pLastFocus = 0;
        pme->pFocus->Set(Tile::eVisible, 1.0f);
        InterfaceManager::Instance(false, true)->pMouseOverTarget = 0;
    }
    for (NiTListItem<Tile*>* pNode = plisting->xChildren.m_pkHead; pNode;)
    {
        Tile* ptile = plisting->xChildren.GetNext(pNode);
        if (ptile->GetValue(Tile::eUser10))
            ptile->Set(Tile::eListIndex, -99.0f);
    }
    pme->pMenu->Set(Tile::eUser1, -2.0f);
    pme->pMenu->Set(Tile::eUser2, -2.0f);
    pme->pMenu->Set(Tile::eUser3, -2.0f);
    pme->pMenu->Set(Tile::eUser4, -2.0f);
    SInt32 iposy = -1;
    UInt32 itype_old = 0;
    char picon[0x104];
    for (BSSimpleList<InventoryItemAndIndex*>* pinventoryList = ilistSize ? &inventoryList : 0; pinventoryList; pinventoryList = pinventoryList->m_pkNext)
    {
        InventoryItemAndIndex* xII = pinventoryList->m_item;
        ItemChange* pitem = xII->pItem;
        SInt32 iindex = xII->iIndex;
        UInt32 itype = pitem->GetTypeforMenu();
        SInt32 isubtype = itype;
        TESBoundObject* pForm = pitem->GetContainerObject();
        SubType(isubtype, pForm);
        if (isubtype != itype_old)
        {
            iposy++;
            itype_old = isubtype;
        }
        sprintf(picon, "%s\\%s", "Icons", QuickKeysMenu::GetIconOne(pForm));
        Tile* pelem = 0;
        for (NiTListItem<Tile*>* xelem_vis = plisting->xChildren.m_pkTail; xelem_vis;)
        {
            Tile* ptile = plisting->xChildren.GetPrev(xelem_vis);
            if (ptile->GetString(Tile::eUser1) && xII->pItem->GetFullName() && ptile->GetFloat(Tile::eListIndex) == -99.0f)
            {
                const char* pName = xII->pItem->GetFullName();
                const char* pString = ptile->GetString(Tile::eUser1);
                if (!_mbscmp((const unsigned char*)pString, (const unsigned char*)pName))
                {
                    pelem = ptile;
                    break;
                }
            }
        }
        Tile* ptile;
        if (pelem)
        {
            ptile = pelem;
            ptile->Set(Tile::eUser1, pitem->GetFullName());
            ptile->Set(Tile::eUser2, pitem->GetValueforMenu(1, 1, 0, 0, 0));
            ptile->Set(Tile::eUser3, pitem->GetValueforMenu(2, 1, 0, 0, 0));
            ptile->Set(Tile::eUser4, pitem->GetValueforMenu(3, 1, 0, 0, 0));
            ptile->Set(Tile::eUser5, pitem->GetValueforMenu(4, 1, 0, 0, 0));
            ptile->Set(Tile::eUser6, picon);
            ptile->Set(Tile::eUser7, pitem->GetValueforMenu(0, 1, 0, 0, 0));
            ptile->Set(Tile::eUser9, (float)(SInt32)itype);
            ptile->Set(Tile::eUser10, (float)(pitem->GetWorn(false) ? 2 : 1));
            ptile->Set(Tile::eUser11, (float)iindex);
            SInt32 StatusFlagIndex = pitem->GetStatusFlags();
            ptile->Set(Tile::eUser12, (float)StatusFlagIndex);
            ptile->Set(Tile::eUser13, pitem->GetStatusIcon(StatusFlagIndex));
            ptile->Set(Tile::eListIndex, (float)iposy);
            NiTList<Tile*>* pSiblings = (NiTList<Tile*>*)&plisting->xChildren;
            plisting->xChildren.Remove(ptile);
            pSiblings->AddHead(ptile);
        }
        else
        {
            ptile = pme->InsertItem(picon, pitem->GetFullName(), pitem->GetTypeforMenu(), iposy, iposy + 0x3E9);
            ptile->Set(Tile::eUser2, pitem->GetValueforMenu(1, 1, 0, 0, 0));
            ptile->Set(Tile::eUser3, pitem->GetValueforMenu(2, 1, 0, 0, 0));
            ptile->Set(Tile::eUser4, pitem->GetValueforMenu(3, 1, 0, 0, 0));
            ptile->Set(Tile::eUser5, pitem->GetValueforMenu(4, 1, 0, 0, 0));
            ptile->Set(Tile::eUser7, pitem->GetValueforMenu(0, 1, 0, 0, 0));
            ptile->Set(Tile::eUser10, (float)(pitem->GetWorn(false) ? 2 : 1));
            ptile->Set(Tile::eUser11, (float)iindex);
            SInt32 StatusFlagIndex = pitem->GetStatusFlags();
            ptile->Set(Tile::eUser12, (float)StatusFlagIndex);
            ptile->Set(Tile::eUser13, pitem->GetStatusIcon(StatusFlagIndex));
        }
        iposy++;
    }
    pme->pItemList->Set(Tile::eUser0, (float)(iposy - 1));
    for (NiTListItem<Tile*>* pNode = plisting->xChildren.m_pkHead; pNode;)
    {
        Tile* ptile = plisting->xChildren.GetNext(pNode);
        if (ptile->GetFloat(Tile::eListIndex) == -99.0f && ptile)
            delete ptile;
    }
    BSSimpleList<InventoryItemAndIndex*>* pinventoryList = ilistSize ? &inventoryList : 0;
    while (pinventoryList)
    {
        InventoryItemAndIndex* xII = pinventoryList->m_item;
        pinventoryList = pinventoryList->m_pkNext;
        if (xII)
            delete xII;
    }
    inventoryList.RemoveAll();
    pme->FilterFor(pme->iFilterFor);
    float fcurrentEncumbrance = 0.0f;
    float fmaxEncumbrance = 0.0f;
    pPlayer->GetInventoryEncumbrance(fcurrentEncumbrance, fmaxEncumbrance);
    pnew->Set(Tile::eUser6, (float)(SInt32)fcurrentEncumbrance);
    pnew->Set(Tile::eUser7, (float)(SInt32)fmaxEncumbrance);
    pnew->Set(Tile::eUser8, (float)(SInt32)pPlayer->GetArmorRating());
    pnew->Set(Tile::eUser9, (float)pPlayer->GetGoldAmount());
}
