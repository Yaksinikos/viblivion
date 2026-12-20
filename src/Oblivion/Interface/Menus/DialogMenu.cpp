// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/DialogMenu.cpp).
#include "BSShader/GethitShader.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Dialogue/MenuTopic.h"
#include "Oblivion/Interface/Menus/HUDSubtitleMenu.h"
#include "Oblivion/Interface/Menus/PersuasionMenu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SkillsMenu.h"
#include "Oblivion/Interface/Menus/SpellPurchaseMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/Animation.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "TESShared/Package.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "Types.h"
#include "Oblivion/AI/Actor.h"

// FUNCTION PC1.2.1 0x0059E660 XB1.2.1 0x82305328 PC1.2 0x0059E510 PC1.1 0x005913B0 PC1.0 0x005915B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0059E4E0 XB1.2.1 ? PC1.2 0x0059E390 PC1.1 0x00590EB0 PC1.0 0x005910B0 XB1.0 ?.
DialogMenu::DialogMenu()
{
    iZooming = 1;
    pTopicsList = 0;
    pText = 0;
    pGoodbye = 0;
    pContinue = 0;
    pFocus = 0;
    pTopics = 0;
    pPersuade = 0;
    pScrollBar = 0;
    pScrollMarker = 0;
    pBarter = 0;
    pTraining = 0;
    pRepair = 0;
    pRecharge = 0;
    pSpellBuy = 0;
    pSpeaker = 0;
    iTop = 0;
    pBottomItem = 0;
    bIsIn3rdPerson = false;
    fSpeakingTimer = 0.0f;
    bForceGoodbye = 0;
    bPayfine = false;
    bJailTime = false;
    bServiceMenu = false;
#ifdef VIBLIVION
    bDisabledClosing = false;
#endif
    iSpeakingMode = 1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059D8F0 XB1.2.1 0x82305988 PC1.2 0x0059D810 PC1.1 0x00590340 PC1.0 0x00590540 XB1.0 ?.
void DialogMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 1)
        pTopicsList = apTile;
    else if (aiID == 2)
        pText = apTile;
    else if (aiID == 3)
        pGoodbye = apTile;
    else if (aiID == 4)
        pContinue = apTile;
    else if (aiID == 5)
        pFocus = apTile;
    else if (aiID == 6)
        pTopics = apTile;
    else if (aiID == 7)
        pPersuade = apTile;
    else if (aiID == 14)
        pScrollBar = apTile;
    else if (aiID == 15)
        pScrollMarker = apTile;
    else if (aiID == 8)
        pBarter = apTile;
    else if (aiID == 9)
        pTraining = apTile;
    else if (aiID == 12)
        pRepair = apTile;
    else if (aiID == 13)
        pRecharge = apTile;
    else if (aiID == 16)
        pSpellBuy = apTile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059DA30 XB1.2.1 0x82305A68 PC1.2 F0x005BE140 PC1.1 0x00590420 PC1.0 0x00590620 XB1.0 ?.
void DialogMenu::DoDownClick(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    int x = (int)(InterfaceManager::GetScreenWidth() * 0.5f + pim->sRealCursorPos.x);
    pim->SetCursorOffsetX((int)(apTarget->GetRealX() - x));
    int y = (int)pim->sRealCursorPos.z;
    pim->SetCursorOffsetY((int)(apTarget->GetRealY() - y));
    pim->SetTarget(apTarget);
    pim->SetTargetID(aiID);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059DAA0 XB1.2.1 0x82305B48 PC1.2 0x0059D950 PC1.1 0x00590490 PC1.0 0x00590690 XB1.0 ?.
void DialogMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0xF)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        int v = pim->GetCursorY();
        float imarker = ((float)v - pScrollBar->GetRealY()) / pScrollMarker->GetFloat(Tile::eUser8);
        this->pScrollMarker->Set(Tile::eUser9, -1000000000.0f);
        this->pScrollMarker->Set(Tile::eUser9, (float)(int)imarker);
        this->pScrollMarker->Set(Tile::eUser9, 0.0f);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0059DB70 XB1.2.1 0x82306580 PC1.2 0x0059DA20 PC1.1 0x00590550 PC1.0 0x00590750 XB1.0 ?.
void DialogMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if ((SInt32)aiID < 0x64)
        return;
#ifndef XENON
#ifdef VIBLIVION_SDL
    if (!PAD_UI())   // DoGamepadEvent played it
#endif
    InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
#endif
    float y = apTarget->GetFloat(Tile::eDepth);
    pFocus->Set(Tile::eDepth, (float)(y - 0.5f));
    this->pFocus->Set(Tile::eWidth, apTarget->GetFloat(Tile::eWidth));
    float x = apTarget->GetFloat(Tile::eX);
    float fdepth = apTarget->GetFloat(Tile::eY);
    for (Tile* pparent = apTarget->GetParent(); pparent; pparent = pparent->GetParent())
    {
        if (pparent->GetFloat(Tile::eLocus) == 2.0f)
        {
            x += pparent->GetFloat(Tile::eX);
            fdepth += pparent->GetFloat(Tile::eY);
        }
    }
    this->pFocus->Set(Tile::eX, x);
    this->pFocus->Set(Tile::eY, fdepth);
    this->pFocus->Set(Tile::eVisible, 2.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059DCA0 XB1.2.1 0x82306840 PC1.2 0x0059DB50 PC1.1 0x00590660 PC1.0 0x00590860 XB1.0 ?.
void DialogMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    if ((SInt32)aiID >= 100)
        pFocus->Set(Tile::eVisible, 1.0f);
    else if (apTarget)
        apTarget->Set(Tile::eMouseOver, 0.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059DCE0 XB1.2.1 0x823068C0 PC1.2 0x0059DB90 PC1.1 0x005906A0 PC1.0 0x005908A0 XB1.0 ?.
void DialogMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    SInt32 scroll = (SInt32)pim->GetMouseWheel() / 120;
    pScrollMarker->Set(Tile::eUser9, (float)-scroll);
    this->pScrollMarker->Set(Tile::eUser9, 0.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059D9D0 XB1.2.1 0x82306E50 PC1.2 0x0059D8F0 PC1.1 0x00590700 PC1.0 0x00590900 XB1.0 ?.
bool DialogMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    if (Interface::GetTopMenuID() == GetClass() && pContinue && pContinue->GetFloat(Tile::eVisible) == 2.0f
        && aiButton >= Interface::eButtonA && aiButton <= Interface::eButtonY)
    {
        DoClick(4, this->pContinue);
        return true;
    }
    return false;
}

// Whether the voice was paused by a menu.
// GLOBAL PC1.2.1 0x00B3B298 XB1.2.1 ? PC1.2 0x00B3B298 PC1.1 0x00AFBE3C PC1.0 0x00AE2894 XB1.0 ?. Name src: inferred
bool g_bDialogVoicePaused;
// Dialogue camera zoom.
// GLOBAL PC1.2.1 0x00B13FCC XB1.2.1 ? PC1.2 0x00B13FCC PC1.1 0x00AD4A84 PC1.0 0x00ABF494 XB1.0 ?. Name src: inferred
static float g_fDialogZoomProgress = 1.0f;
// Delay after a voice line.
// GLOBAL PC1.2.1 0x00B36B00 XB1.2.1 ? PC1.2 0x00B36B00 PC1.1 0x00AFBE14 PC1.0 0x00AE286C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDialogSpeachDelay;
#include "TESShared/BSTimer.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0059F640 XB1.2.1 0x82306980 PC1.2 0x0059F4F0 PC1.1 0x00591F80 PC1.0 0x00592180 XB1.0 ?.
void DialogMenu::DoIdle()
{
#ifdef VIBLIVION  // Disable() (console or a script) deletes the speaker's AI process while this menu is up: end the conversation once
    BaseProcess* pspeakerProcess = pSpeaker ? pSpeaker->GetCurrentAIProcess() : 0;
    if (pSpeaker && !pspeakerProcess)
    {
        if (!bDisabledClosing)
        {
            bDisabledClosing = true;
            bDialogActive = 0;
            DialogMenu::Close();
        }
        else if (xFadeState != Menu::FADING_OUT)
        {
            StartFadeOut();
        }
    }
    TESGameSoundHandle* phandle = pspeakerProcess ? (TESGameSoundHandle*)pspeakerProcess->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE) : 0;
#else
    TESGameSoundHandle* phandle = (TESGameSoundHandle*)pSpeaker->GetCurrentAIProcess()->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
#endif
    Interface::enumMenus etop = Interface::GetTopMenuID();
    if (etop != 0x3F1 && etop != 0x3F0 && etop != 0x40D && etop != 0x404 && etop != 0x40B && etop != 0x419 && iZooming >= 0)
    {
        if (phandle && !g_bDialogVoicePaused)
        {
            phandle->Pause();
            g_bDialogVoicePaused = true;
        }
        return;
    }
    if (pScrollBar && pScrollMarker)
    {
        if ((SInt32)this->pScrollBar->GetFloat(Tile::eUser2) <= 0)
            this->pScrollMarker->Set(Tile::eVisible, 1.0f);
        else
            this->pScrollMarker->Set(Tile::eVisible, 2.0f);
    }
    if (phandle && g_bDialogVoicePaused)
    {
        phandle->Play(false);
        g_bDialogVoicePaused = false;
    }
#ifdef VIBLIVION
    if (pSpeaker && pspeakerProcess)
#else
    if (pSpeaker)
#endif
    {
        pSpeaker->UpdateActorInDialogue(0.0f, 0);
        pPlayer->UpdateCamera(0);
    }
    if (this->iZooming)
    {
        fElapsedTime += appTimer.GetSeconds();
        float ftimer_len = pMenu->GetFloat(Tile::eUser2);
        if (iZooming < 0)
            ftimer_len = this->pMenu->GetFloat(Tile::eUser3);
        if (ftimer_len <= 0.0f)
            ftimer_len = 0.001f;
        g_fDialogZoomProgress = this->fElapsedTime / ftimer_len < 1.0 ? this->fElapsedTime / ftimer_len : 1.0;
        if (iZooming < 0)
            g_fDialogZoomProgress = 1.0f - g_fDialogZoomProgress;
        if (fElapsedTime > ftimer_len)
            iZooming = 0;
    }
    if (pPlayer->IsInDialoguewithPlayer())
        pPlayer->FocusOnActor(pSpeaker, g_fDialogZoomProgress, false);
    else
        pPlayer->FocusOnActor(pSpeaker, g_fDialogZoomProgress, true);
#ifdef VIBLIVION
    if (!pSpeaker || !pspeakerProcess)
        return;
#else
    if (!pSpeaker)
        return;
#endif
    if (pTopics->GetFloat(Tile::eVisible) != 1.0f)
        return;
    if (iSpeakingMode == 3)
    {
        HighProcess* pHigh = dynamic_cast<HighProcess*>(pSpeaker->GetCurrentAIProcess());
        if (pHigh)
        {
            if (pHigh->GetSoundHandle((ACTOR_SOUND_HANDLE)ACTOR_SOUND_HANDLE_VOICE) && !((TESGameSoundHandle*)pHigh->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE))->IsPlaying())
            {
                this->iSpeakingMode = 4;
                fSpeakingTimer = *fDialogSpeachDelay.GetFloatPtr() + 1.0;
            }
            else if (!pHigh->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE))
            {
                iSpeakingMode = 4;
                this->fSpeakingTimer = pHigh->GetSoundDelay() + *fDialogSpeachDelay.GetFloatPtr() + 1.0;
            }
        }
    }
    if (iSpeakingMode == 4)
    {
        iSpeakingMode = 1;
        pSpeaker->GetCurrentAIProcess()->StopSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
        UpdateText();
    }
    else if (iSpeakingMode == 2)
    {
        fSpeakingTimer -= appTimer.GetSeconds();
        if (fSpeakingTimer <= 0.0f)
            iSpeakingMode = 3;
    }
}

// Service the next dialogue item is created for, or -1.
// Topic that ends the conversation.
// GLOBAL PC1.2.1 0x00B3B294 XB1.2.1 ? PC1.2 0x00B3B294 PC1.1 0x00AFBDD8 PC1.0 0x00AE2830 XB1.0 ?. Name src: OR PDB
static TESTopicInfo* ptopicinfo;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059D890 XB1.2.1 ? PC1.2 0x0059D7B0 PC1.1 0x005902D0 PC1.0 0x005904D0 XB1.0 ?.
void DialogMenu::ClearTopicInfoPointer()
{
    ptopicinfo = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0059EA10 XB1.2.1 0x82307288 PC1.2 0x0059E8C0 PC1.1 0x005913D0 PC1.0 0x005915D0 XB1.0 ?.
bool DialogMenu::UpdateTopics(bool abApplyCurrentTopic, bool abNoChoice)
{
    MenuTopicManager* pmanager = MenuTopicManager::Instance();
    if (bServiceMenu)
    {
        pmanager->pCurrentTopic = 0;
        EnableServiceButtons(true);
    }
    bForceGoodbye = pmanager->Update(abApplyCurrentTopic, abNoChoice);
    this->bServiceMenu = false;
    return UpdateTopicsList();
}

// Service menus opened from the dialog menu.
// GLOBAL PC1.2.1 0x00B13200 XB1.2.1 0x82A74C04 PC1.2 0x00B13200 PC1.1 0x00AFA9F8 PC1.0 0x00AE14A8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDialogueSubtitles;
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0059EB90 XB1.2.1 0x82307948 PC1.2 0x0059EA40 PC1.1 0x00591530 PC1.0 0x00591730 XB1.0 ?.
void DialogMenu::UpdateText()
{
    pFocus->Set(Tile::eVisible, 1.0f);
    MenuTopicManager* pmanager = MenuTopicManager::Instance();
    MenuTopic* ptopic = pmanager->GetCurrentTopic();
    DialogueResponse* presponse = ptopic ? ptopic->GetCurrentResponse() : 0;
    if (presponse)
    {
#ifdef VIBLIVION
        if (!pSpeaker || !pSpeaker->GetCurrentAIProcess())
            return;
#endif
        pSpeaker->UpdateActorInDialogue(0.0f, presponse);
        iSpeakingMode = 2;
        fSpeakingTimer = 2.0f;
        pmanager->pCurrentTopic = &pmanager->lTopics;
        while (pmanager->GetCurrentTopic() && pmanager->GetCurrentTopic() != ptopic)
            pmanager->NextTopic();
        ptopic->FirstResponse();
        while (ptopic->GetCurrentResponse() && ptopic->GetCurrentResponse() != presponse)
            ptopic->NextResponse();
        pText->Set(Tile::eVisible, (float)((bDialogueSubtitles.uValue.b != 0) + 1));
        this->pText->Set(Tile::eString, presponse->GetText().m_data);
        ptopic->NextResponse();
        pTopics->Set(Tile::eVisible, 1.0f);
        return;
    }
    this->pTopics->Set(Tile::eVisible, 2.0f);
    EnableServiceButtons(!(ptopic && ptopic->bTopicIsChoice ? true : false));
    UpdateTopics(true, false);
}

// Closes the dialog menu.
// The face node flag cleared when the dialog closes.
// GLOBAL PC1.2.1 0x00B36AE8 XB1.2.1 ? PC1.2 0x00B36AE8 PC1.1 0x00AF5B9C PC1.0 0x00ADCD70 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIGreetingTimer;
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0059F010 XB1.2.1 0x82305CA0 PC1.2 0x0059EEC0 PC1.1 0x00591960 PC1.0 0x00591B60 XB1.0 ?.
void DialogMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
#ifdef VIBLIVION
    if (pSpeaker && !pSpeaker->GetCurrentAIProcess())
    {
        if (!bDisabledClosing)
        {
            if (aiID == 3 || aiID == 0xA)
                InterfaceManager::PlayMenuSound(MENU_SOUND_CANCEL);
            bDisabledClosing = true;
            bDialogActive = 0;
            DialogMenu::Close();
            xLastTopic.Free(0);
        }
        return;
    }
#endif
    if ((SInt32)aiID >= 100)
    {
        xLastTopic = apTarget->GetString(Tile::eString);
        pFocus->Set(Tile::eVisible, 1.0f);
        MenuTopicManager* pmanager = MenuTopicManager::Instance();
        int topicIndex = (SInt32)apTarget->GetFloat(Tile::eListIndex);
        if (!pmanager->GoToTopic(topicIndex))
            return;
        pmanager->GetCurrentTopic()->FirstResponse();
        if (pmanager->GetCurrentTopic()->bGeneralTopic)
            pmanager->GetCurrentTopic()->bTopicIsNew = false;
        if (pmanager->GetCurrentTopic()->GetInfo()->IsGoodbye())
        {
            bForceGoodbye = 1;
            ptopicinfo = pmanager->GetCurrentTopic()->GetInfo();
        }
        UpdateText();
        return;
    }
    if (aiID == 4)
    {
        pSpeaker->StopCurrentDialogue();
        UpdateText();
        return;
    }
    else if (aiID == 7)
    {
        Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
        if (!ptile)
            return;
        InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(0, 0xFDD, 0);
        ptile->Set(Tile::eVisible, 1.0f);
        ptile->UpdateChildren(false);
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        DoLeave(7, apTarget);
        PersuasionMenu::Create(pSpeaker);
        xLastTopic.Free(0);
    }
    else if (aiID == 8)
    {
        Interface::iServiceFlag = 0;
        TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 0);
        if (pTopic)
        {
            DialogueItem* pvoice = pTopic->CreateDialogueItem(pSpeaker, pPlayer, pTopic, 0);
            Interface::iServiceFlag = -1;
            if (pvoice)
                { UpdateServiceRefusal(pvoice); xLastTopic.Free(0); return; }
            Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
            if (!ptile)
                return;
            InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(0, 0xFDD, 0);
            ptile->Set(Tile::eVisible, 1.0f);
            ptile->UpdateChildren(false);
            pPlayer->binBarter = 1;
            InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
            DoLeave(8, apTarget);
            Interface::CreateContainerMenu(pSpeaker, 1, 1, 0);
            xLastTopic.Free(0);
        }
        else
        {
            Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
            if (!ptile)
                return;
            ptile->Set(Tile::eVisible, 1.0f);
            ptile->UpdateChildren(false);
            pPlayer->binBarter = 1;
            InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
            DoLeave(8, apTarget);
            Interface::CreateContainerMenu(pSpeaker, 1, 1, 0);
            xLastTopic.Free(0);
        }
    }
    else if (aiID == 9)
    {
        TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 0);
        Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
        if (!ptile)
            return;
        if (pTopic)
        {
            Interface::iServiceFlag = 2;
            DialogueItem* pvoice = pTopic->CreateDialogueItem(pSpeaker, pPlayer, pTopic, 0);
            Interface::iServiceFlag = -1;
            if (pvoice)
                { UpdateServiceRefusal(pvoice); xLastTopic.Free(0); return; }
        }
        InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(0, 0xFDD, 0);
        ptile->Set(Tile::eVisible, 1.0f);
        ptile->UpdateChildren(false);
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        DoLeave(9, apTarget);
        Interface::CreateTrainingMenu(pSpeaker);
        xLastTopic.Free(0);
    }
    else if (aiID == 0xC)
    {
        TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 0);
        Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
        if (!ptile)
            return;
        if (pTopic)
        {
            Interface::iServiceFlag = 1;
            DialogueItem* pvoice = pTopic->CreateDialogueItem(pSpeaker, pPlayer, pTopic, 0);
            Interface::iServiceFlag = -1;
            if (pvoice)
                { UpdateServiceRefusal(pvoice); xLastTopic.Free(0); return; }
        }
        InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(0, 0xFDD, 0);
        ptile->Set(Tile::eVisible, 1.0f);
        ptile->UpdateChildren(false);
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        DoLeave(0xC, apTarget);
        RepairMenu::Create(REPAIR_BUY, 0, 0, pSpeaker);
        xLastTopic.Free(0);
    }
    else if (aiID == 0xD)
    {
        TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 0);
        Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
        if (!ptile)
            return;
        if (pTopic)
        {
            Interface::iServiceFlag = 3;
            DialogueItem* pvoice = pTopic->CreateDialogueItem(pSpeaker, pPlayer, pTopic, 0);
            Interface::iServiceFlag = -1;
            if (pvoice)
                { UpdateServiceRefusal(pvoice); xLastTopic.Free(0); return; }
        }
        InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(0, 0xFDD, 0);
        ptile->Set(Tile::eVisible, 1.0f);
        ptile->UpdateChildren(false);
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        DoLeave(0xD, apTarget);
        CreateRechargeMenu(pSpeaker);
        xLastTopic.Free(0);
    }
    else if (aiID == 0x10)
    {
        TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 0);
        Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
        if (!ptile)
            return;
        if (pTopic)
        {
            Interface::iServiceFlag = 4;
            DialogueItem* pvoice = pTopic->CreateDialogueItem(pSpeaker, pPlayer, pTopic, 0);
            Interface::iServiceFlag = -1;
            if (pvoice)
                { UpdateServiceRefusal(pvoice); xLastTopic.Free(0); return; }
        }
        InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(0, 0xFDD, 0);
        ptile->Set(Tile::eVisible, 1.0f);
        ptile->UpdateChildren(false);
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        DoLeave(0x10, apTarget);
        SpellPurchaseMenu::Create(pSpeaker);
        xLastTopic.Free(0);
    }
    else if (aiID == 3 || aiID == 0xA)
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_CANCEL);
        bDialogActive = 0;
        DialogMenu::Close();
        xLastTopic.Free(0);
    }
}

// FUNCTION PC1.2.1 0x0059E580 XB1.2.1 0x82305388 PC1.2 0x0059E430 PC1.1 0x00590F50 PC1.0 0x00591150 XB1.0 ?.
DialogMenu::~DialogMenu()
{
    if (appMain && !appMain->bQuitGame && !appMain->GameReset())
    {
        Main::spWorldRoot->SetCameraFOV(SceneGraph::fDefaultFOV.uValue.f, false);
        if (pPlayer)
            pPlayer->SetFirstPerson(!bIsIn3rdPerson);
    }
    if (iIsModal)
        InterfaceManager::Instance(false, true)->PopFromEnterStack(this->iIsModal, 0);
}

#ifndef XENON
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059F970 XB1.2.1 - PC1.2 0x0059F820 PC1.1 0x00592260 PC1.0 0x00592460 XB1.0 -.
void DialogMenu::RefreshTopicList()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
    MenuTopicManager* pList = MenuTopicManager::Instance();
    if (pTile && pList)
    {
        DialogMenu* pMenu = (DialogMenu*)pTile->GetMenu();
        if (pMenu)
        {
            pMenu->UpdateTopics(true, false);
            pMenu->EnableServiceButtons(true);
        }
    }
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059DD40 XB1.2.1 0x82306F10 PC1.2 0x0059DBF0 PC1.1 0x00590760 PC1.0 0x00590960 XB1.0 ?.
void DialogMenu::Close()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
    MenuTopicManager* list = MenuTopicManager::Instance();
    if (!tile || !list)
        return;
    DialogMenu* menu = (DialogMenu*)tile->GetMenu();
    if (!menu)
        return;
#ifdef VIBLIVION
    menu->bDisabledClosing = true;
#endif
    menu->iZooming = -1;
    menu->fElapsedTime = 0.0f;
    Actor* speaker = menu->pSpeaker;
    UInt8 farewell = menu->bForceGoodbye;
    if (speaker)
    {
        if (speaker->GetFaceNodeBiped(0))
            ((BSFaceGenNiNode*)speaker->GetFaceNodeBiped(0))->SetIAmInDialouge(false);
        if (speaker->GetFaceNodeSkinned(0))
            ((BSFaceGenNiNode*)speaker->GetFaceNodeSkinned(0))->SetIAmInDialouge(false);
    }
    tile->Set(0x1772, 2.0f);
    menu->StartFadeOut();
    if (ptopicinfo && !farewell)
    {
        ptopicinfo->RunResult(speaker);
        ptopicinfo->AddTopicList();
        ClearTopicInfoPointer();
    }
    speaker->StopCurrentDialogue();
#ifdef VIBLIVION  // a disabled speaker has no AI process (see DoIdle)
    if (speaker->GetCurrentAIProcess())
#endif
    speaker->SetDialoguewithPlayer(0);
    pPlayer->SetDialoguewithPlayer(0);
    speaker->EndDialogue();
    if (speaker->GetCurrentAIProcess())
    {
        speaker->GetCurrentAIProcess()->SetLastSpeakingEmotion(DE_NEUTRAL);
        if (!speaker->IsInCombat(true))
            speaker->GetCurrentAIProcess()->CheckforNewPackage(speaker, true);
    }
#ifdef VIBLIVION
    if (speaker->GetCurrentAIProcess())
    {
#endif
    if (!farewell)
        ((HighProcess*)speaker->GetCurrentAIProcess())->bSayGoodByePlayer = 1;
    else
        speaker->GetCurrentAIProcess()->ClearDialogHeadTrackTarget();
    speaker->GetCurrentAIProcess()->SetGreetingTimer(fAIGreetingTimer.uValue.f);
#ifdef VIBLIVION
    }
#endif
    speaker->ClearMoveMode(0x30);
    pPlayer->ResetPlayerGreetFlag();
    if (ptopicinfo && farewell)
    {
        ptopicinfo->RunResult(speaker);
        ptopicinfo->AddTopicList();
        ClearTopicInfoPointer();
        if (!speaker->IsInCombat(true))
        {
            if (speaker->GetCurrentAIProcess())
                speaker->GetCurrentAIProcess()->CheckforNewPackage(speaker, true);
        }
        Actor* horse = speaker->GetHorse();
        if (horse)
        {
            Animation* horseAnim = horse->GetAnimation();
            Animation* anim = speaker->GetAnimation();
            if (horseAnim && anim)
                horseAnim->SetTime(anim->GetTime());
        }
    }
    Interface::CheckGenericQueue();
    g_bGethitEnabled = true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0059EAA0 XB1.2.1 0x82307838 PC1.2 0x0059E950 PC1.1 0x00591460 PC1.0 0x00591660 XB1.0 ?.
void DialogMenu::UpdateServiceRefusal(DialogueItem* pvoice)
{
    pFocus->Set(Tile::eVisible, 1.0f);
    if (pvoice)
    {
        if (pvoice->FirstResponse())
        {
            DialogueResponse* presponse = pvoice->GetCurrentResponse();
            pSpeaker->UpdateActorInDialogue(0.0f, presponse);
            iSpeakingMode = 2;
            fSpeakingTimer = 2.0f;
            pText->Set(Tile::eVisible, (float)((bDialogueSubtitles.uValue.b != 0) + 1));
            this->pText->Set(Tile::eString, presponse->GetText().m_data);
            pTopics->Set(Tile::eVisible, 1.0f);
        }
        else
        {
            this->pTopics->Set(Tile::eVisible, 2.0f);
            EnableServiceButtons(true);
            UpdateTopics(true, false);
        }
    }
}

// Says the greeting line of the dialogue topic.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0059DF70 XB1.2.1 0x82307BA0 PC1.2 0x0059DE20 PC1.1 0x00590B80 PC1.0 0x00590D80 XB1.0 ?.
void DialogMenu::SayPersuasionGoodBye()
{
    TESTopic* pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x26);
    DialogueItem* pvoice = pTopic->CreateDialogueItem(pSpeaker, pPlayer, 0, 0);
    if (pvoice)
    {
        if (pvoice->FirstResponse())
        {
            DialogueResponse* presponse = pvoice->GetCurrentResponse();
            pSpeaker->UpdateActorInDialogue(0.0f, presponse);
            iSpeakingMode = 2;
            fSpeakingTimer = 2.0f;
            pText->Set(Tile::eVisible, (float)((bDialogueSubtitles.uValue.b != 0) + 1));
            this->pText->Set(Tile::eString, presponse->GetText().m_data);
        }
        delete pvoice;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0059E100 XB1.2.1 0x82307DF0 PC1.2 0x0059DEE0 PC1.1 0x00590D00 PC1.0 0x00590E30 XB1.0 ?.
void DialogMenu::SayTrainingGoodBye()
{
    TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 0xD);
    DialogueItem* pvoice = pTopic->CreateDialogueItem(pSpeaker, pPlayer, 0, 0);
    if (pvoice)
    {
        if (pvoice->FirstResponse())
        {
            DialogueResponse* presponse = pvoice->GetCurrentResponse();
            pSpeaker->UpdateActorInDialogue(0.0f, presponse);
            iSpeakingMode = 2;
            fSpeakingTimer = 2.0f;
            pText->Set(Tile::eVisible, (float)((bDialogueSubtitles.uValue.b != 0) + 1));
            this->pText->Set(Tile::eString, presponse->GetText().m_data);
            pTopics->Set(Tile::eVisible, 1.0f);
        }
        delete pvoice;
    }
}

// Whether every menu tile was found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059D8A0 XB1.2.1 ? PC1.2 0x0059D7C0 PC1.1 0x005902E0 PC1.0 0x005904E0 XB1.0 ?.
bool DialogMenu::IsWellFormedMenu()
{
    if (pTopicsList
        && pText
        && pContinue
        && pGoodbye
        && pFocus
        && pTopics
        && pPersuade
        && pScrollBar
        && pScrollMarker
        && pTraining
        && pBarter)
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059EA60 XB1.2.1 ? PC1.2 0x0059E910 PC1.1 0x00591420 PC1.0 0x00591620 XB1.0 ?.
void DialogMenu::InitializeTopics(TESTopic* apTopic)
{
    MenuTopicManager* pList = MenuTopicManager::Instance();
    bool bKept = pList->Initialize(pSpeaker, apTopic);
    bForceGoodbye = 0;
    UpdateTopicsList();
    this->bForceGoodbye = bKept;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059E1D0 XB1.2.1 0x82307F28 PC1.2 0x0059DFB0 PC1.1 0x00590DD0 PC1.0 0x00590F00 XB1.0 ?.
void DialogMenu::SayRepairRechargeGoodBye(SInt32 aitype)
{
    TESTopic* topic;
    if (!aitype)
        topic = TESTopic::GetTopic(DT_SERVICE, 0xA);
    else
        topic = TESTopic::GetTopic(DT_SERVICE, 0xC);
    DialogueItem* pvoice = topic->CreateDialogueItem(pSpeaker, pPlayer, 0, 0);
    if (pvoice)
    {
        if (pvoice->FirstResponse())
        {
            DialogueResponse* presponse = pvoice->GetCurrentResponse();
            pSpeaker->UpdateActorInDialogue(0.0f, presponse);
            iSpeakingMode = 2;
            fSpeakingTimer = 2.0f;
            pText->Set(Tile::eVisible, (float)((bDialogueSubtitles.uValue.b != 0) + 1));
            this->pText->Set(Tile::eString, presponse->GetText().m_data);
            pTopics->Set(Tile::eVisible, 1.0f);
        }
        delete pvoice;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0059E030 XB1.2.1 0x82307CB8 PC1.2 0x0059E090 PC1.1 0x00590C30 PC1.0 0x00590FE0 XB1.0 ?.
void DialogMenu::SayBarterGoodBye()
{
    TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 8);
    DialogueItem* pvoice = pTopic->CreateDialogueItem(pSpeaker, pPlayer, 0, 0);
    if (pvoice)
    {
        if (pvoice->FirstResponse())
        {
            DialogueResponse* presponse = pvoice->GetCurrentResponse();
            pSpeaker->UpdateActorInDialogue(0.0f, presponse);
            iSpeakingMode = 2;
            fSpeakingTimer = 2.0f;
            pText->Set(Tile::eVisible, (float)((bDialogueSubtitles.uValue.b != 0) + 1));
            this->pText->Set(Tile::eString, presponse->GetText().m_data);
            pTopics->Set(Tile::eVisible, 1.0f);
        }
        delete pvoice;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x0059E030 XB1.2.1 ? PC1.2 F0x0059E090 PC1.1 F0x00590C30 PC1.0 F0x00590FE0 XB1.0 ?.
void DialogMenu::SaySpellBuyGoodbye()
{
    TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 8);
    DialogueItem* pvoice = pTopic->CreateDialogueItem(pSpeaker, pPlayer, 0, 0);
    if (pvoice)
    {
        if (pvoice->FirstResponse())
        {
            DialogueResponse* presponse = pvoice->GetCurrentResponse();
            pSpeaker->UpdateActorInDialogue(0.0f, presponse);
            fSpeakingTimer = 2.0f;
            iSpeakingMode = 2;
            pText->Set(Tile::eVisible, (float)((bDialogueSubtitles.uValue.b != 0) + 1));
            this->pText->Set(Tile::eString, presponse->GetText().m_data);
            pTopics->Set(Tile::eVisible, 1.0f);
        }
        delete pvoice;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0059ED30 XB1.2.1 0x82305460 PC1.2 0x0059EBE0 PC1.1 0x00591690 PC1.0 0x00591890 XB1.0 ?.
Tile* DialogMenu::Create(Actor* apSpeaker, TESTopic* apGreetTopic)
{
    if (!apSpeaker)
        return 0;
    g_fGethitIntensity = 0.0f;
    g_afGethitBlurParams[3] = 0.0f;
    g_bGethitEnabled = false;
    if (apSpeaker->GetFaceNodeBiped(0))
        ((BSFaceGenNiNode*)apSpeaker->GetFaceNodeBiped(0))->SetIAmInDialouge(true);
    if (apSpeaker->GetFaceNodeSkinned(0))
        ((BSFaceGenNiNode*)apSpeaker->GetFaceNodeSkinned(0))->SetIAmInDialouge(true);
    apSpeaker->EndInterruptPackage();
    pPlayer->SetDialoguewithPlayer(1);
    apSpeaker->InitiateDialogue(pPlayer, true, 0);
    if (Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu))
        return pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile("Data\\Menus\\Dialog\\dialog_menu.xml");
    DialogMenu* pme = (DialogMenu*)ptile->GetMenu();
    if (!pme)
        return 0;
    if (pme->GetClass() == 0x3F1)
    {
        HUDSubtitleMenu::Hide();
        pme->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        if (!pme->IsWellFormedMenu())
        {
            Warning("Dialogue Menu Creation Failed... Are your menu and art resources up to date?");
            return 0;
        }
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        pme->pSpeaker = apSpeaker;
        pme->bDialogActive = true;
        pme->fElapsedTime = 0.0f;
        ptile->Set(Tile::eUser4, apSpeaker->GetFullName());
        pme->bIsIn3rdPerson = pPlayer->Is3rdPerson();
        pPlayer->FocusOnActor(apSpeaker, 0.0f, false);
        pme->PrepForVisibility(0);
        ptile->Set(Tile::eVisible, 2.0f);
        pme->InitializeTopics(apGreetTopic);
        pme->pTopics->Set(Tile::eVisible, 1.0f);
        MenuTopic* ptopic = MenuTopicManager::Instance()->GetFirstEntry();
        if (ptopic && ptopic->FirstResponse())
            pme->UpdateText();
        else if (pme->UpdateTopics(true, false))
            return 0;
        if (Tile* pinfo = (Tile*)Tile::GetMenuByClass(Interface::eHUDInfoMenu))
            pinfo->GetMenu()->StartFadeOut();
        pme->EnableServiceButtons(true);
        pme->PrepForVisibility(0);
        if (pFaderManager->GetFaderAlpha(FADER_TO_BLACK) > 0.0f)
        {
            tes->ShowLoadingMenu(false, 0, 0);
            ((FaderManager*)pFaderManager)->RemoveFader(FADER_TO_BLACK, false);
        }
        Interface::ToggleReticle(0);
        return ptile;
    }
    else if (pme->pMenu)
        delete pme;
    return 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float DialogMenu_ButtonState(bool abEnabled)
{
    return (float)(SInt32)(abEnabled ? 2 : 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059E680 XB1.2.1 0x823072F0 PC1.2 0x0059E530 PC1.1 0x00591030 PC1.0 0x00591230 XB1.0 ?.
bool DialogMenu::UpdateTopicsList()
{
    MenuTopicManager* pmanager = MenuTopicManager::Instance();
    NiTListItem<Tile*>* pos = pTopicsList->xChildren.m_pkHead;
    while (pos)
    {
        Tile* pChild = this->pTopicsList->xChildren.RemovePos(pos);
        if (pChild)
            delete pChild;
    }
    SInt32 iindex = 0;
    UInt8 bMore = pmanager->FirstTopic(true);
    Tile* pBar = pScrollBar;
    if (!bMore)
        pBar->Set(Tile::eVisible, 1.0f);
    else
        pBar->Set(Tile::eVisible, 2.0f);
    if (bForceGoodbye)
    {
        bDialogActive = 0;
        DialogMenu::Close();
        return true;
    }
    Tile* plast = this->pTopicsList;
    SInt32 a = 0;
    bool bmore = false;
    if (bMore)
    {
        do
        {
            BSStringT<char> xtemplate_name("topic_template");
            Tile* ptile = RenderTemplate(this->pTopicsList, xtemplate_name.m_data, plast);
            {
                BSStringT<char> kName(pmanager->GetCurrentTopic()->GetTopicText().String());
                ptile->SetName(kName.m_data);
            }
            ptile->Set(Tile::eString, pmanager->GetCurrentTopic()->GetTopicText().String());
            ptile->Set(Tile::eID, (float)(iindex + 0x65));
            ptile->Set(Tile::eListIndex, (float)iindex);
            ++iindex;
            if (!a)
            {
                InterfaceManager::Instance(false, true);
                UInt32& ruiLast = InterfaceManager::Instance(false, true)->iLastXDefault;
                ++ruiLast;
                ptile->Set(Tile::eXDefault, (float)ruiLast);
            }
            if (!pmanager->GetCurrentTopic()->bTopicIsNew)
            {
                ptile->Set(Tile::eUser2, 0.0f);
                ptile->Set(Tile::eRed, this->pTopicsList->GetFloat(Tile::eUser7));
                ptile->Set(Tile::eGreen, this->pTopicsList->GetFloat(Tile::eUser8));
                ptile->Set(Tile::eBlue, this->pTopicsList->GetFloat(Tile::eUser9));
                if (!xLastTopic.CompareI(pmanager->GetCurrentTopic()->GetTopicText().String()))
                {
                    InterfaceManager::Instance(false, true);
                    UInt32& ruiLast = InterfaceManager::Instance(false, true)->iLastXDefault;
                    ++ruiLast;
                    ptile->Set(Tile::eXDefault, (float)ruiLast);
                }
            }
            bMore = pmanager->NextTopic();
            ++a;
            plast = ptile;
        } while (bMore);
        if (a)
            bmore = true;
    }
    if (!bmore)
        pGoodbye->Set(Tile::eVisible, 2.0f);
    pmanager->FirstTopic(false);
    this->pTopicsList->UpdateChildren(0);
    if (!InterfaceManager::Instance(false, true)->bMouseInMotion)
        InterfaceManager::Instance(false, true)->GetDefaultFocus();
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void BSFaceGenNiNode::SetIAmInDialouge(bool a)
{
    bIAmInDialouge = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSStringT<char>& MenuTopic::GetTopicText()
{
    return cTopicText;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059E2B0 XB1.2.1 0x82308088 PC1.2 0x0059E160 PC1.1 0x00590960 PC1.0 0x00590B60 XB1.0 ?.
void DialogMenu::EnableServiceButtons(bool abEnable)
{
    float fState = (float)(abEnable ? 2 : 1);
    pPersuade->Set(Tile::eVisible, fState);
    pGoodbye->Set(Tile::eVisible, fState);
#ifdef VIBLIVION
    if (!pSpeaker || !pSpeaker->GetCurrentAIProcess())
        return;
#else
    if (!pSpeaker)
        return;
#endif
    if (pSpeaker->GetNoPersuasion())
        this->pPersuade->Set(Tile::eVisible, 1.0f);
    TESPackage* ppack = pSpeaker->GetCurrentAIProcess()->pCurrentPackage;
    if (!ppack)
        return;
    if (ppack->IsInterruptPackage())
        ppack = pSpeaker->GetExtra()->GetPackageExtra();
    if (!ppack || !(ppack->PackData.iPackFlags & 1))
        return;
    pBarter->Set(Tile::eVisible, (float)((abEnable && pSpeaker->GetOfferBarter()) ? 2 : 1));
    bool bshowflag = false;
    if (abEnable && pSpeaker->GetOfferTraining())
    {
        SInt32 iMaxTrain = pSpeaker->GetActorBase(false)->GetTrainingSkillLevel();
        bshowflag = true;
        if (SkillLevel::GetSkillLevel(iMaxTrain) == 4)
        {
            TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 0);
            if (pTopic)
            {
                Interface::iServiceFlag = 2;
                DialogueItem* pvoice = pTopic->CreateDialogueItem(pSpeaker, pPlayer, pTopic, 0);
                Interface::iServiceFlag = -1;
                if (pvoice)
                    bshowflag = false;
            }
        }
    }
    pTraining->Set(Tile::eVisible, (float)(bshowflag ? 2 : 1));
    SInt32 iRepair = (abEnable && pSpeaker->GetOfferRepair()) ? 2 : 1;
    pRepair->Set(Tile::eVisible, (float)iRepair);
    SInt32 iSpells = (abEnable && pSpeaker->GetOfferRecharge()) ? 2 : 1;
    pRecharge->Set(Tile::eVisible, (float)iSpells);
    SInt32 iRecharge = (abEnable && pSpeaker->GetActorBase(false)->GetOffersService(0x800)) ? 2 : 1;
    pSpellBuy->Set(Tile::eVisible, (float)iRecharge);
}
