// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/SpellPurchaseMenu.cpp).
#include "BSShared/BSUtilities.h"
#include <mbstring.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/MenuShortcuts.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/Menus/MagicPopupMenu.h"
#include "Oblivion/Interface/Menus/NegotiateMenu.h"
#include "Oblivion/Interface/Menus/SpellPurchaseMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include "TESShared/InventoryChanges.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESTopic.h"
#include "Types.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SkillsMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
extern SettingT<GameSettingCollection> sYes;
extern SettingT<GameSettingCollection> sNo;

// FUNCTION PC1.2.1 0x005D8950 XB1.2.1 0x8235CFF0 PC1.2 0x005D8720 PC1.1 0x005C9580 PC1.0 0x005C96F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005D8900 XB1.2.1 ? PC1.2 0x005D86D0 PC1.1 0x005C9530 PC1.0 0x005C96A0 XB1.0 ?.
SpellPurchaseMenu::SpellPurchaseMenu()
{
    pBackground = 0;
    pListofSpells = 0;
    pNegotiateButton = 0;
    pExitButton = 0;
    pPlayerGold = 0;
    pFocus = 0;
    pLastFocus = 0;
    pSpellScrollMarker = 0;
    pSpellScrollBar = 0;
    pSpell = 0;
    igoldamount = 0;
    bBarterWasMade = 0;
    iNextIndex = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D8860 XB1.2.1 0x8235D438 PC1.2 0x005D8630 PC1.1 0x005C91C0 PC1.0 0x005C9350 XB1.0 ?.
void SpellPurchaseMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 0x1:
        pBackground = apTile;
        break;
    case 0x2:
        pExitButton = apTile;
        break;
    case 0x6:
        pNegotiateButton = apTile;
        break;
    case 0x4:
        pSpellScrollBar = apTile;
        break;
    case 0x5:
        pSpellScrollMarker = apTile;
        break;
    case 0x3:
        pListofSpells = apTile;
        break;
    case 0x8:
        pFocus = apTile;
        break;
    case 0x7:
        pPlayerGold = apTile;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D8D10 XB1.2.1 0x8235DE00 PC1.2 0x005D8B00 PC1.1 0x005C9270 PC1.0 0x005C93E0 XB1.0 ?.
void SpellPurchaseMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    Interface::HideMagicPopupMenu();
    if (aiID == 6 || aiID == 2)
        apTarget->Set(Tile::eAlpha, 255.0f);
    pFocus->Set(Tile::eVisible, 1.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D8D60 XB1.2.1 0x8235DEA0 PC1.2 0x005D8B50 PC1.1 0x005C92B0 PC1.0 0x005C9420 XB1.0 ?.
void SpellPurchaseMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 5)
    {
        InterfaceManager* pInterfaceManager = InterfaceManager::Instance(false, true);
        float fMax = pSpellScrollBar->GetFloat(Tile::eUser2);
        float fMin = this->pSpellScrollBar->GetFloat(Tile::eUser1);
        int v = pInterfaceManager->GetCursorY();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        double offset = (float)v - this->pSpellScrollBar->GetRealY();
        float frac = offset / this->pSpellScrollBar->GetFloat(Tile::eHeight);
        if (!(frac < 1.0f))
            frac = 1.0f;
        else if (!(frac > 0.0f))
            frac = 0.0f;
        float fNew = (fMax - fMin) * frac;
        float rounded = FloatFloor(fNew);
        double result;
        if ((fMax - fMin) * frac - rounded <= 0.5)
            result = FloorValue((fMax - fMin) * frac);
        else
            result = FloorValue((fMax - fMin) * frac) + 1.0 + fMin;
#else
        // pre-1.2 the scroll value is computed in float throughout
        float offset = (float)v - this->pSpellScrollBar->GetRealY();
        float frac = offset / this->pSpellScrollBar->GetFloat(Tile::eHeight);
        if (!(frac < 1.0f))
            frac = 1.0f;
        else if (!(frac > 0.0f))
            frac = 0.0f;
        float fNew = (fMax - fMin) * frac;
        float rounded = FloatFloor(fNew);
        float result;
        if ((fMax - fMin) * frac - rounded <= 0.5f)
            result = FloatFloor((fMax - fMin) * frac);
        else
            result = (FloatFloor((fMax - fMin) * frac) + 1.0f) + fMin;
#endif
        this->pSpellScrollBar->Set(Tile::eUser5, -1000000000.0f);
        this->pSpellScrollBar->Set(Tile::eUser5, (float)result);
        this->pSpellScrollBar->Set(Tile::eUser5, 0.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D8F00 XB1.2.1 0x8235E0D8 PC1.2 0x005D8CF0 PC1.1 0x005C9460 PC1.0 0x005C95D0 XB1.0 ?.
void SpellPurchaseMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    Tile* ptargetscroll = pSpellScrollBar;
    Tile* scrollBar = pSpellScrollMarker;
    if (ptargetscroll)
    {
        SInt32 iold_y = (SInt32)ptargetscroll->GetFloat(Tile::eUser7);
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        SInt32 scroll = (SInt32)pim->GetMouseWheel() / 120;
        scrollBar->Set(Tile::eUser9, (float)-scroll);
        scrollBar->Set(Tile::eUser9, 0.0f);
        if (iold_y != ptargetscroll->GetFloat(Tile::eUser7))
        {
            Tile* ptargetmarker = (Tile*)apTarget;
            DoLeave(aiID, ptargetmarker);
            InterfaceManager::Instance(false, true)->ClearOverTileTarget(false);
        }
    }
}

// Sort state of the spell lists: column in the low 7 bits, descending in the top bit.
// GLOBAL PC1.2.1 0x00B3B734 XB1.2.1 ? PC1.2 0x00B3B734 PC1.1 0x00AFD048 PC1.0 0x00AE3A48 XB1.0 ?. Name src: inferred
MenuSort g_kSpellPurchaseSort;
// GLOBAL PC1.2.1 0x00B38A00 XB1.2.1 ? PC1.2 0x00B38A00 PC1.1 0x00AF8764 PC1.0 0x00ADF478 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sConfirmBuySpell;
// GLOBAL PC1.2.1 0x00B38D10 XB1.2.1 ? PC1.2 0x00B38D10 PC1.1 0x00AF7900 PC1.0 0x00ADEAC8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sFor;
// GLOBAL PC1.2.1 0x00B38D20 XB1.2.1 ? PC1.2 0x00B38D20 PC1.1 0x00AF8050 PC1.0 0x00ADF0E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sGold;
// GLOBAL PC1.2.1 0x00B38DB0 XB1.2.1 ? PC1.2 0x00B38DB0 PC1.1 0x00AF7E5C PC1.0 0x00ADEED8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNotEnoughGold;
// Equips or uses an inventory entry.
namespace SkillLevel { const char* GetSkillLevelName(Value aeLevel); }
// GLOBAL PC1.2.1 0x00B375C8 XB1.2.1 ? PC1.2 0x00B375C8 PC1.1 0x00AF6F04 PC1.0 0x00ADDF68 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBarterHaggleMax;
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D9890 XB1.2.1 0x8235D6C0 PC1.2 0x005D9680 PC1.1 0x005CA050 PC1.0 0x005CA1C0 XB1.0 ?.
void SpellPurchaseMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    char buffer[300];
    if (aiID == 2)
    {
        spellList.RemoveAll();
        Close();
    }
    else if (aiID == 6)
    {
        NegotiateMenu::Create(pPlayer->ibuypercent, (Actor*)pActor, true);
        DoLeave(6, apTarget);
    }
    else if (aiID >= 9 && aiID <= 11)
    {
        if (g_kSpellPurchaseSort.GetCol() == aiID - 9)
        {
            g_kSpellPurchaseSort.ToggleOrder();
            UpdateSpellList();
        }
        else
        {
            g_kSpellPurchaseSort.SetCol(aiID - 9);
            g_kSpellPurchaseSort.SetAscending();
            UpdateSpellList();
        }
    }
    else if ((SInt32)aiID >= 1000)
    {
        UInt32 index = 1000;
        BSSimpleList<SpellItem*>* pspells = &this->spellList;
        BSSimpleList<SpellItem*>* pPlayerspells = pPlayer->GetActorBase(false)->GetSpellList();
        for (; pspells; pspells = pspells->m_pkNext)
        {
            SpellItem* pspell = pspells->m_item;
            if (!pspell)
                break;
            MagicItem* item = pspell;
            if (item->GetSpellType())
                continue;
            BSSimpleList<SpellItem*>* iter = pPlayerspells;
            for (; iter; iter = iter->m_pkNext)
            {
                if (iter->m_item == pspell)
                    break;
            }
            if (iter)
                continue;
            if (index == aiID)
            {
                igoldamount = (SInt32)apTarget->GetFloat(Tile::eUser9);
                if (pPlayer->GetGoldAmount() >= this->igoldamount)
                {
                    iNextIndex = (SInt32)apTarget->GetFloat(Tile::eListIndex);
                    pSpell = pspell;
#ifdef VIBLIVION
                    if (MenuShortcuts::TransferCount(appMain->GetControls(), 1) > 0)
                    {
                        DoLeave(aiID, apTarget);
                        InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(0, 0xFDD, 0);
                        FinishPurchase(true);
                        return; // UpdateSpellList replaces both the clicked tile and the list being walked
                    }
#endif
                    const char* pGold = sGold.uValue.str;
                    const char* pFor = sFor.uValue.str;
                    sprintf(buffer, "%s %s %s %d %s?", sConfirmBuySpell.uValue.str, item->GetFullName(), pFor, igoldamount, pGold);
                    Interface::CreateMessageMenu(buffer, DoAction, 1, sYes.uValue.str, sNo.uValue.str, 0);
                }
                else
                {
                    Interface::CreateMessageMenu(sNotEnoughGold.uValue.str, 0, 1, sOk.uValue.str, 0);
                    this->pSpell = 0;
                    igoldamount = 0;
                }
                DoLeave(aiID, apTarget);
            }
            index++;
        }
    }
}

// Spell tooltip.

// Spell tooltip.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D8A40 XB1.2.1 0x8235D9A0 PC1.2 0x005D8810 PC1.1 0x005C95A0 PC1.0 0x005C9710 XB1.0 ?.
void SpellPurchaseMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if (!apTarget)
        return;
    if (aiID == 6 || aiID == 2)
    {
        apTarget->Set(Tile::eAlpha, 0.0f);
        return;
    }
    if ((SInt32)aiID < 1000 && ((SInt32)aiID < 9 || (SInt32)aiID > 0xB))
    {
        pFocus->Set(Tile::eVisible, 1.0f);
        return;
    }
    pLastFocus = 0;
    if (!this->pFocus)
        return;
#ifndef XENON
    InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
#endif
    SInt32 iinset = (SInt32)apTarget->GetFloat(Tile::eFocusInset);
    this->pFocus->Set(Tile::eDepth, (float)(apTarget->GetRealDepth() - this->pFocus->GetFloat(Tile::eUser15)));
    float border = (float)(iinset * 2);
    this->pFocus->Set(Tile::eWidth, apTarget->GetFloat(Tile::eWidth) - border);
    this->pFocus->Set(Tile::eHeight, apTarget->GetFloat(Tile::eHeight) - border);
    float fOffset = (float)iinset;
    this->pFocus->Set(Tile::eX, apTarget->GetRealX() + fOffset);
    this->pFocus->Set(Tile::eY, apTarget->GetRealY() + fOffset);
    this->pFocus->Set(Tile::eVisible, 2.0f);
    this->pLastFocus = (Tile*)apTarget;
    if ((SInt32)aiID < 1000)
        return;
    SInt32 i = 1000;
    BSSimpleList<SpellItem*>* pspells = &spellList;
    BSSimpleList<SpellItem*>* pPlayerspells = pPlayer->GetActorBase(false)->GetSpellList();
    SpellItem* ptemp = 0;
    for (; pspells; pspells = pspells->m_pkNext)
    {
        if (!pspells->GetItem())
            break;
        SpellItem* pspell = pspells->m_item;
        if (((MagicItem*)pspell)->GetSpellType())
            continue;
        if (pPlayerspells->IsInList(pspell))
            continue;
        if (i == aiID)
            ptemp = pspell;
        i++;
    }
    if (!ptemp)
    {
        Warning("Spell item index did was not in saved list.");
        return;
    }
    float fposx = this->pMenu->GetFloat(Tile::eUser10);
    float fdepth = this->pMenu->GetRealDepth();
    InterfaceManager::Instance(false, true);
    Tile* menuTile = this->GetMenuTile();
    float fbottom = InterfaceManager::GetScreenHeight() - menuTile->GetFloat(Tile::eUser12);
#ifdef VIBLIVION_SDL
    fbottom += 44.0f; // leave one row for the Buy Spell shortcut on either input device
#endif
    Interface::ShowMagicPopupMenu(ptemp, fposx, apTarget->GetRealY(), fbottom, 0, fdepth);
}

// GLOBAL PC1.2.1 0x00B37FE0 XB1.2.1 ? PC1.2 0x00B37FE0 PC1.1 0x00AF7370 PC1.0 0x00ADE4C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSpellmakingGoldMult;
// Compares two spells by the sort column of the spell lists.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D8FD0 XB1.2.1 0x8235E860 PC1.2 0x005D8DC0 PC1.1 0x005C9820 PC1.0 0x005C9990 XB1.0 ?.
SInt32 SpellPurchaseMenu::CompareFunc(SpellItem* apA, SpellItem* apB)
{
    UInt8 ucState = g_kSpellPurchaseSort.ucData;
    bool bAsc = !((ucState >> 7) & 1);
    SInt32 iDir = bAsc ? 1 : -1;
    SInt32 iA;
    SInt32 iB;
    switch (ucState & 0x7F)
    {
    case 0:
        return _mbscmp((const unsigned char*)apA->GetFullName(), (const unsigned char*)apB->GetFullName()) * iDir;
    case 1:
        iA = apA->GetCost(pPlayer);
        iB = apB->GetCost(pPlayer);
        return (iA < iB ? -1 : iA > iB) * iDir;
    case 2:
        iA = apA->GetCost(pPlayer) * fSpellmakingGoldMult.uValue.f;
        iB = apB->GetCost(pPlayer) * fSpellmakingGoldMult.uValue.f;
        return (iA < iB ? -1 : iA > iB) * iDir;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D8980 XB1.2.1 0x8235D330 PC1.2 0x005D8750 PC1.1 0x005C90D0 PC1.0 0x005C9260 XB1.0 ?.
void SpellPurchaseMenu::Close()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eSpellPurchaseMenu);
    if (tile)
    {
        SpellPurchaseMenu* menu = (SpellPurchaseMenu*)tile->GetMenu();
        if (menu)
        {
            tile->Set(0x1772, 2.0f);
            appMain->GetAudioManager()->KillAllVoices();
            Tile* dialogTile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
            if (dialogTile)
            {
                DialogMenu* dialog = (DialogMenu*)dialogTile->GetMenu();
                dialogTile->UpdateChildren(false);
                dialogTile->Set(Tile::eVisible, 2.0f);
                dialog->bServiceMenu = true;
                if (menu->bBarterWasMade)
                {
                    ((Actor*)menu->pActor)->StopCurrentDialogue();
                    dialog->SaySpellBuyGoodbye();
                }
            }
            menu->StartFadeOut();
            MagicPopupMenu::HideImmediately();
        }
    }
}

extern SettingT<GameSettingCollection> sOfferRefused;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D9730 XB1.2.1 0x8235D4C0 PC1.2 0x005D9520 PC1.1 0x005C9F00 PC1.0 0x005CA070 XB1.0 ?.
void SpellPurchaseMenu::DoAction()
{
    Menu* pBase = ((Tile*)Tile::GetMenuByClass(Interface::eSpellPurchaseMenu))->GetMenu();
    SpellPurchaseMenu* pMenu = dynamic_cast<SpellPurchaseMenu*>(pBase);
    if (!pMenu || !pMenu->pSpell)
        return;
#ifdef VIBLIVION // a refused purchase clears the pending spell and price (retail left them set)
    pMenu->FinishPurchase(Interface::GetMessageMenuResult() == 1);
#else
    if (Interface::GetMessageMenuResult() == 1)
    {
        if (pMenu->igoldamount >= 1 && !((Actor*)pMenu->pActor)->WillBuyObject(pPlayer))
        {
            appMain->GetAudioManager()->KillAllVoices();
            TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 2);
            ((Actor*)pMenu->pActor)->VoiceSoundFunction(pTopic, pPlayer, false, false, 0);
            Interface::ShowText(sOfferRefused.uValue.str, 0, 1, -1.0f);
            return;
        }
        pPlayer->AddSpell(pMenu->pSpell);
        InventoryChanges* pChanges = pPlayer->GetExtra()->GetContainerChanges();
        pChanges->RemoveGold(pPlayer, pMenu->igoldamount, 0);
        pMenu->UpdateSpellList();
        pMenu->pSpell = 0;
        pMenu->igoldamount = 0;
        InterfaceManager::PlayMenuSound(MENU_SOUND_FADE);
        if (pPlayer->ibuypercent > 0)
            pPlayer->UseSkill(ActorValue::MERCANTILE, SA_BARGAIN, (float)(pPlayer->ibuypercent / 100));
        pMenu->bBarterWasMade = 1;
    }
    else
    {
        pMenu->pSpell = 0;
        pMenu->igoldamount = 0;
    }
#endif
}

#ifdef VIBLIVION
void SpellPurchaseMenu::FinishPurchase(bool accepted)
{
    if (accepted)
    {
        if (igoldamount >= 1 && !pActor->WillBuyObject(pPlayer))
        {
            appMain->GetAudioManager()->KillAllVoices();
            TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 2);
            pActor->VoiceSoundFunction(pTopic, pPlayer, false, false, 0);
            Interface::ShowText(sOfferRefused.uValue.str, 0, 1, -1.0f);
        }
        else
        {
            pPlayer->AddSpell(pSpell);
            InventoryChanges* pChanges = pPlayer->GetExtra()->GetContainerChanges();
            pChanges->RemoveGold(pPlayer, igoldamount, 0);
            UpdateSpellList();
            InterfaceManager::PlayMenuSound(MENU_SOUND_FADE);
            if (pPlayer->ibuypercent > 0)
                pPlayer->UseSkill(ActorValue::MERCANTILE, SA_BARGAIN, (float)(pPlayer->ibuypercent / 100));
            bBarterWasMade = 1;
        }
    }
    pSpell = 0;
    igoldamount = 0;
}
#endif

// GLOBAL PC1.2.1 0x00B37FE0 XB1.2.1 ? PC1.2 0x00B37FE0 PC1.1 0x00AF7370 PC1.0 0x00ADE4C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSpellmakingGoldMult;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D90E0 XB1.2.1 0x8235E280 PC1.2 0x005D8ED0 PC1.1 0x005C9910 PC1.0 0x005C9A80 XB1.0 ?.
void SpellPurchaseMenu::UpdateSpellList()
{
    for (NiTListItem<Tile*>* pNode = pListofSpells->xChildren.m_pkHead; pNode; )
    {
        Tile*& pelem = pNode->m_element;
        pNode = pNode->m_pkNext;
        if (pelem)
            delete pelem;
    }
    this->pListofSpells->xChildren.RemoveAll();
    BSSimpleList<SpellItem*>* pPlayerspells = pPlayer->GetActorBase(false)->GetSpellList();
    SInt32 i = 0;
    Tile* pparent = pListofSpells;
    spellList.RemoveAll();
    for (BSSimpleList<SpellItem*>* pspells = ((Actor*)pActor)->GetActorBase(false)->GetSpellList(); pspells && pspells->GetItem();
         pspells = pspells->GetNext())
    {
        if (pspells->GetItem()->GetSpellType())
            continue;
        if (!pPlayerspells->IsInList(pspells->GetItem()))
            this->spellList.Insert(pspells->GetItem(), (int (*)(SpellItem*, SpellItem*))SpellPurchaseMenu::CompareFunc);
    }
    BSSimpleList<SpellItem*>* pNode = &spellList;
    SInt32 icount = spellList.ItemsInList() - 1;
    if (iNextIndex > icount)
        this->iNextIndex = icount;
    while (pNode && pNode->m_item)
    {
        SpellItem* pspell = pNode->m_item;
        BSStringT<char> xtemplate_name("spell_item_template");
        Tile* pnew = RenderTemplate(pparent, xtemplate_name.m_data, 0);
        if (pnew)
        {
            if (i == this->iNextIndex)
            {
                InterfaceManager::Instance(false, true);
                UInt32& ruiLast = InterfaceManager::Instance(false, true)->iLastXDefault;
                ++ruiLast;
                pnew->Set(Tile::eXDefault, (float)ruiLast);
            }
            pnew->Set(Tile::eUser0, (float)i);
            pnew->Set(Tile::eID, (float)(i + 0x3E8));

            char picon[0x104];
            const char* pIcon = pspell->GetCostliestEffect((MagicSystem::Range)3, false)->GetEffectSetting()->GetTextureName();
            sprintf(picon, "%s\\%s", "Icons", pIcon);
            pnew->Set(Tile::eUser1, picon);
            sprintf(picon, "%s_%d", pspell->GetFullName(), i);
            pnew->SetName(picon);
            pnew->Set(Tile::eUser3, pspell->GetFullName());
            SInt32 icost = (SInt32)pspell->GetCost(pPlayer);
            pnew->Set(Tile::eUser5, (float)icost);
            SInt32 iMin = (SInt32)(icost * fSpellmakingGoldMult.uValue.f);
            float fBuy = pPlayer->GetBuyValuePercentage((Actor*)this->pActor);
            float fpercent = fBuy - pPlayer->ibuypercent * 0.01;
            SInt32 igoldcost = (SInt32)(iMin * fpercent);
            if (igoldcost < iMin)
                igoldcost = iMin;
            pnew->Set(Tile::eUser9, (float)igoldcost);
        }
        i++;
        pNode = pNode->m_pkNext;
    }
    BSStringT<char> strGold;
    SInt32 igold = pPlayer->GetGoldAmount();
    SInt32 ibillions = igold / 1000000000;
    SInt32 imillions = igold / 1000000 - ibillions * 1000;
    SInt32 ithousands = igold / 1000 - (ibillions * 1000 + imillions) * 1000;
    SInt32 iones = igold - ((ibillions * 1000 + imillions) * 1000 + ithousands) * 1000;
    if (ibillions)
        strGold.SPrintF("%d,%03d,%03d,%03d", ibillions, imillions, ithousands, iones);
    else if (imillions)
        strGold.SPrintF("%d,%03d,%03d", imillions, ithousands, iones);
    else if (ithousands >= 10)
        strGold.SPrintF("%d,%03d", ithousands, iones);
    else
        strGold.SPrintF("%d", igold);
    pPlayerGold->Set(Tile::eString, strGold.m_data);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x005CEB50 XB1.2.1 ? PC1.2 0x005D8AE0 PC1.1 0x005C9250 PC1.0 F0x005C15A0 XB1.0 ?.
void SpellPurchaseMenu::DoIdle()
{
#ifdef VIBLIVION_SDL
    MenuShortcuts::UpdateHints(pMenu, MenuShortcuts::Hint::Spell);
#endif
    appMain->GetAudioManager()->UpdateAudio(1, 1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005D9590 XB1.2.1 0x8235D058 PC1.2 0x005D9380 PC1.1 0x005C9D90 PC1.0 0x005C9F00 XB1.0 ?.
Tile* SpellPurchaseMenu::Create(Actor* apActor)
{
    Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eSpellPurchaseMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile("Data\\Menus\\dialog\\spell_purchase.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return 0;
    if (pmenu->GetClass() == 0x40D)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        SpellPurchaseMenu* pme = dynamic_cast<SpellPurchaseMenu*>(pmenu);
        if (!pme->IsWellFormedMenu())
        {
            Warning("Spell Purchase Creation Failed... Are your menu and art resources up to date?");
            return 0;
        }
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        pme->pActor = (Actor*)apActor;
        pme->UpdateSpellList();
        pmenu->PrepForVisibility(0);
        TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 1);
        appMain->GetAudioManager()->KillAllVoices();
        apActor->VoiceSoundFunction(pTopic, pPlayer, true, true, 0);
        return ptile;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return 0;
}
