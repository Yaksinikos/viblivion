// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/LockPickMenu.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"
#ifdef XENON
#include "Oblivion/Misc/XNotifyListener.h"
#endif
#if defined(XENON) || defined(VIBLIVION_SDL)
// GLOBAL PC1.2.1 0x00B13580 XB1.2.1 0x82A74C44 PC1.2 0x00B13580 PC1.1 0x00AFAB08 PC1.0 0x00AE15B8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fXenonMenuMouseXYMult;
#endif
#ifdef VIBLIVION_SDL
#include "Oblivion/Interface/GamepadUI.h"
static float s_fPadPickLift;   // stick lift not yet applied (whole steps per frame)
#endif
extern SettingT<GameSettingCollection> fLockPickAutoBase;
extern SettingT<GameSettingCollection> fLockpickAutoOffset;

// GLOBAL PC1.2.1 0x00B03E1C XB1.2.1 ? PC1.2 0x00B03E1C PC1.1 0x00AC5A2C PC1.0 0x00AB0434 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection>* pLockLevelNames[6];
// GLOBAL PC1.2.1 0x00B3B3F4 XB1.2.1 ? PC1.2 0x00B3B3F4 PC1.1 0x00AFC46A PC1.0 0x00AE2E6A XB1.0 ?. Name src: OR PDB
bool bPlayQuitClickedSound;
#include "TESShared/BSTimer.h"

// FUNCTION PC1.2.1 0x005AF410 XB1.2.1 0x82320120 PC1.2 0x005AF360 PC1.1 0x005A1BD0 PC1.0 0x005A1DB0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AF070 XB1.2.1 ? PC1.2 0x005AEFC0 PC1.1 0x005A10F0 PC1.0 0x005A12D0 XB1.0 ?.
bool LockPickMenu::IsWellFormedMenu()
{
    if (Lock.pBolt && pBackground && pAutoAttempt && pQuitButton && LockPick.pPick && pMeter && Lock.Tumblers[0].pTumblerTile
        && Lock.Tumblers[1].pTumblerTile && Lock.Tumblers[2].pTumblerTile && Lock.Tumblers[3].pTumblerTile && Lock.Tumblers[4].pTumblerTile)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AF0D0 XB1.2.1 0x82320B80 PC1.2 0x005AF020 PC1.1 0x005A1160 PC1.0 0x005A1340 XB1.0 ?.
void LockPickMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 1)
        pBackground = apTile;
    else if (aiID == 2)
        pQuitButton = apTile;
    else if (aiID == 5)
        pAutoAttempt = apTile;
    else if (aiID == 3)
        LockPick.pPick = apTile;
    else if (aiID == 4)
        pMeter = apTile;
    else if (aiID == 0xB)
        Lock.Tumblers[0].pTumblerTile = apTile;
    else if (aiID == 0xC)
        Lock.Tumblers[1].pTumblerTile = apTile;
    else if (aiID == 0xD)
        Lock.Tumblers[2].pTumblerTile = apTile;
    else if (aiID == 0xE)
        Lock.Tumblers[3].pTumblerTile = apTile;
    else if (aiID == 0xF)
        Lock.Tumblers[4].pTumblerTile = apTile;
    else if (aiID == 0x14)
        Lock.pBolt = apTile;
}

// GLOBAL PC1.2.1 0x00B3B3F5 XB1.2.1 ? PC1.2 0x00B3B3F5 PC1.1 0x00AFC468 PC1.0 0x00AE2E68 XB1.0 ?. Name src: OR PDB
bool bAutoAttempt;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AF960 XB1.2.1 0x82320A78 PC1.2 0x005AF8B0 PC1.1 0x005A2110 PC1.0 0x005A22F0 XB1.0 ?.
void LockPickMenu::Close()
{
    InterfaceManager::SetCursorAlpha(0xFF);
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eLockPickMenu);
    if (!tile)
        return;
    LockPickMenu* menu = (LockPickMenu*)tile->GetMenu();
    if (menu)
    {
        Tile3D* model = dynamic_cast<Tile3D*>(menu->Lock.pBolt);
        if (!model)
            return;
        if (!model->IsPlaying() && menu->LockPick.iPickState != 6)
        {
            for (SInt32 i = 0; i < 5; i++)
            {
                if (menu->Lock.Tumblers[i].psoundHand)
                {
                    menu->Lock.Tumblers[i].psoundHand->Release();
                    delete menu->Lock.Tumblers[i].psoundHand;
#ifdef VIBLIVION  // DoIdle keeps polling the handles while the menu fades out
                    menu->Lock.Tumblers[i].psoundHand = 0;
#endif
                }
            }
            tile->Set(0x1772, 2.0f);
            menu->StartFadeOut();
            menu->LockPick.iPickState = 6;
        }
    }
    InterfaceManager::SetCursorAlpha(0xFF);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B0A00 XB1.2.1 0x82320C30 PC1.2 0x005B0950 PC1.1 0x005A2820 PC1.0 0x005A2A00 XB1.0 ?.
void LockPickMenu::DoDownClick(SInt32 aiID, Tile* apTarget)
{
    Tile* menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eLockPickMenu);
    if (!menu_tile)
        return;
    Menu* pmenu = menu_tile->GetMenu();
    LockPickMenu* pme;
    if (!pmenu || !(pme = dynamic_cast<LockPickMenu*>(pmenu)))
        return;
    Controls* input = appMain->GetControls();
    if (aiID == 2 || input->CheckMenuButton(Interface::eButtonB) == 2)
    {
        QuitClicked();
        return;
    }
    if (LockPick.iPickState == 4)
        PickBreaking();
    if (((LockPick.pPick && !((Tile3D*)LockPick.pPick)->IsPlaying()) || pPlayer->GetItemCountinContainer((TESBoundObject*)pSkeletonKey)) && aiID == 5)
    {
        LockPick.pPick->Set(Tile::eUser0, 1.0f);
        LockPick.pPick->UpdateChildren(false);
        if (LockPick.iPickState == 1)
            return;
        if (pTarget->GetOwner() && !bAlarm)
        {
            if (pPlayer->TrespassAlarm(this->pTarget, this->pTarget->GetOwner(), -1) != -1)
                bAlarm = true;
        }
        bAutoAttempt = true;
        bAlarm = true;
        if (!AutoAttempt())
        {
            DropTumblers();
            return;
        }
        for (UInt32 i = 0; i < 5; i++)
        {
            Lock.Tumblers[i].bSolved = 1;
            Lock.Tumblers[i].bTumbling = 1;
        }
        PickedTumbler();
        return;
    }
    if (LockPick.iMouseCurrentTumbler < 0)
        return;
    if (pTarget->GetOwner() && !bAlarm)
    {
        if (pPlayer->TrespassAlarm(pTarget, pTarget->GetOwner(), -1) != -1)
            bAlarm = true;
    }
    SInt32 index = LockPick.iMouseCurrentTumbler;
    SInt32 value = Lock.Tumblers[index].iUpTimer;
    if (value != -1)
    {
        if (!Lock.Tumblers[index].bSolved && Lock.Tumblers[index].fAnimTime != 0.0f && Lock.Tumblers[index].bTumbling == 1)
        {
            pPlayer->UseSkill(ActorValue::SECURITY, SA_PICK_LOCK, 0.0f);
            SInt32 skill = pPlayer->GetActorValue((ActorValue::Index)ActorValue::SECURITY) > 100 ? 100 : pPlayer->GetActorValue(ActorValue::SECURITY);
            pBackground->Set(Tile::eUser4, (float)skill);
            LockPick.iPickState = 1;
            Lock.Tumblers[LockPick.iMouseCurrentTumbler].bSolved = 1;
            Lock.Tumblers[LockPick.iMouseCurrentTumbler].bTumbling = 0;
            if (Lock.Tumblers[LockPick.iMouseCurrentTumbler].psoundHand && Lock.Tumblers[LockPick.iMouseCurrentTumbler].psoundHand->IsPlaying())
                Lock.Tumblers[LockPick.iMouseCurrentTumbler].psoundHand->Stop();
            LockSound("UILockTumblerLock");
            return;
        }
    }
    if (!Lock.Tumblers[index].bSolved && value == -1 && Lock.Tumblers[index].bTumbling)
        DropTumblers();
    else
        LockSound("UILockPickAttempt");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AFD50 XB1.2.1 0x823227E8 PC1.2 0x005AFCA0 PC1.1 0x005A1500 PC1.0 0x005A16E0 XB1.0 ?.
void LockPickMenu::LockSound(const char* editorID)
{
    AudioManager* audio = appMain->GetAudioManager();
    if (!audio)
        return;
    TESGameSoundHandle* sound = audio->GetSoundHandleByEditorName(editorID, 0x121, true);
    if (sound && !sound->IsPlaying())
    {
        sound->Play(false);
        delete sound;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AFA40 XB1.2.1 ? PC1.2 0x005AF990 PC1.1 0x005A1220 PC1.0 0x005A1400 XB1.0 ?.
void LockPickMenu::PickResetting()
{
    if (LockPick.pPick && !((Tile3D*)LockPick.pPick)->IsPlaying())
    {
        LockPick.iPickState = 0;
        LockPick.pPick->Set(Tile::eUser0, 1.0f);
        LockPick.pPick->UpdateChildren(false);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B0D20 XB1.2.1 0x82321030 PC1.2 0x005B0C70 PC1.1 0x005A2B40 PC1.0 0x005A2D20 XB1.0 ?.
bool LockPickMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    if (Interface::IsTopMenuID(Interface::eLockPickMenu) && afValue == 2.0f)
    {
        if (aiButton == Interface::eButtonX)
        {
            if (!LockPick.pPick)
                return true;
            Tile3D* p3d = (Tile3D*)LockPick.pPick;
            if (p3d->IsPlaying() && !pPlayer->GetItemCountinContainer((TESBoundObject*)pSkeletonKey))
                return false;
            if (LockPick.iPickState != 1)
            {
                LockPick.pPick->Set(Tile::eUser0, 1.0f);
                LockPick.pPick->UpdateChildren(false);
                if (pTarget->GetOwner() && !bAlarm)
                {
                    if (pPlayer->TrespassAlarm(this->pTarget, this->pTarget->GetOwner(), -1) != -1)
                        bAlarm = true;
                }
                bAutoAttempt = true;
                if (!AutoAttempt())
                {
                    DropTumblers();
                    return true;
                }
                for (UInt32 i = 0; i < 5; i++)
                {
                    Lock.Tumblers[i].bSolved = 1;
                    Lock.Tumblers[i].bTumbling = 1;
                }
                PickedTumbler();
                return true;
            }
        }
        else if (aiButton == Interface::eButtonA)
        {
#ifdef VIBLIVION_SDL  // the PC menu acts on mouse presses: A sets the pin under the pick, X auto-attempts
            DoDownClick(ePick, 0);
#else
            DoClick(0, 0);
#endif
            return true;
        }
#ifdef VIBLIVION_SDL
        else if (aiButton == Interface::eButtonB)   // its xbuttonb click reaches no DoClick on the PC
        {
            QuitClicked();
            return true;
        }
#endif
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B11A0 XB1.2.1 0x82321200 PC1.2 0x005B10F0 PC1.1 0x005A2FC0 PC1.0 0x005A31A0 XB1.0 ?.
void LockPickMenu::DoIdle()
{
#ifdef XENON // the Xbox also pauses the tumbler sounds while the guide is up
    if (!Interface::IsTopMenuID(Interface::eLockPickMenu) || XNotifyListener::Instance()->XUIIsUp())
#else
    if (!Interface::IsTopMenuID(Interface::eLockPickMenu))
#endif
    {
        for (SInt32 a = 0; a < 5; a++)
        {
            if (Lock.Tumblers[a].psoundHand && Lock.Tumblers[a].psoundHand->IsPlaying())
                Lock.Tumblers[a].psoundHand->Pause();
        }
    }
    Setting* level = pLockLevelNames[REFR_LOCK::NumericValueToEnum(Lock.iLockLevel)];
    pBackground->Set(Tile::eUser2, level ? level->uValue.str : 0);
    if (appMain->GetControls()->CheckMenuButton(Interface::eButtonB) == 2)
        QuitClicked();
    iLastFrame = iCurrentTime;
    this->iCurrentTime = appTimer.GetTime();
    switch (LockPick.iPickState)
    {
    case 1:
        UpdateTumblerPosition();
        PickedTumbler();
        break;
    case 4:
        UpdateTumblerPosition();
        PickBreaking();
        break;
    case 3:
        UpdateTumblerPosition();
        PickResetting();
        break;
    case 0:
        if (Interface::IsTopMenuID(Interface::eLockPickMenu))
        {
            SetPickPosition();
            UpdateTumblerPosition();
        }
        break;
    }
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    bool bonly_lockpick = true;
    for (SInt32 a = 0; a < 10; a++)
    {
        if (pim->GetEnterStack(a) && pim->GetEnterStack(a) != 0x3F6)
            bonly_lockpick = false;
    }
    if (!bonly_lockpick)
        InterfaceManager::SetCursorAlpha(0xFF);
    // Step the pick one tumbler towards the target tumbler once it rests over the current one.
    SInt32 target = LockPick.iMouseClosestTumbler;
    if (target > -1 && LockPick.fCurrentVelY == 0.0f && LockPick.fPickYPos == 0.0f)
    {
        SInt32 current = LockPick.iMouseCurrentTumbler;
        if (target != current)
        {
            SInt32 position = (SInt32)LockPick.fPickXPos;
            if (current == GetClosestTumbler(position))
            {
                if (target < current)
                    LockPick.iMouseCurrentTumbler = current - 1;
                else
                    LockPick.iMouseCurrentTumbler = current + 1;
                if (!Lock.Tumblers[GetClosestTumbler(position)].bSolved)
                    LockSound("UILockPickScrape");
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B07E0 XB1.2.1 0x82321C50 PC1.2 0x005B0730 PC1.1 0x005A2630 PC1.0 0x005A2810 XB1.0 ?.
inline void LockPickMenu::QuitClicked()
{
    if (Interface::IsTopMenuID(Interface::eLockPickMenu))
    {
        if (bPlayQuitClickedSound)
        {
            LockSound("DRSLockOpenFail");
            bPlayQuitClickedSound = false;
        }
        InterfaceManager::SetCursorAlpha(0xFF);
        Close();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AF190 XB1.2.1 0x82322870 PC1.2 0x005AF0E0 PC1.1 0x005A1550 PC1.0 0x005A1730 XB1.0 ?.
SInt32 LockPickMenu::GetClosestTumbler(SInt32 iCursorX)
{
    float fTumblerDistance = (float)Lock.Tumblers[1].iTumblerCenter - Lock.Tumblers[0].iTumblerCenter;
    fTumblerDistance = fTumblerDistance * 0.5;
    SInt32 result = -1;
    for (SInt32 i = 0; i < 5; i++)
    {
        if (iCursorX < Lock.Tumblers[i].iTumblerCenter + (SInt32)fTumblerDistance)
        {
            result = i;
            break;
        }
    }
    if (result == -1)
        return 4;
    return result;
}

// GLOBAL PC1.2.1 0x00B3B3F6 XB1.2.1 ? PC1.2 0x00B3B3F6 PC1.1 0x00AFC45C PC1.0 0x00AE2E5C XB1.0 ?. Name src: OR PDB
bool bClose;
// GLOBAL PC1.2.1 0x00B3B3F7 XB1.2.1 ? PC1.2 0x00B3B3F7 PC1.1 0x00AFC469 PC1.0 0x00AE2E69 XB1.0 ?. Name src: inferred
bool g_bLockPickFinished;
#include "TESShared/BSTimer.h"

// FUNCTION PC1.2.1 0x005AF310 XB1.2.1 ? PC1.2 0x005AF260 PC1.1 0x005A0FE0 PC1.0 0x005A11C0 XB1.0 ?.
LockPickMenu::LockPickMenu()
{
    pBackground = 0;
    pQuitButton = 0;
    pAutoAttempt = 0;
    pMeter = 0;
    pTarget = 0;
    iNumberPicks = 0;
    Lock.iLockLevel = 0;
    Lock.iLockNumSteps = 0;
    Lock.fTumblerVelMax = 8.0f;
    Lock.fTumblerVelMin = 4.0f;
    Lock.pBolt = 0;
    for (int i = 0; i < 5; i++)
    {
        Lock.Tumblers[i].fAnimTime = 0.0f;
        Lock.Tumblers[i].fCurrentVelY = 0.0f;
        Lock.Tumblers[i].bSolved = 0;
        Lock.Tumblers[i].bTumbling = 0;
        Lock.Tumblers[i].bFirstFrame = 0;
        Lock.Tumblers[i].pTumblerTile = 0;
        Lock.fAnimMax = 0.0f;
        Lock.Tumblers[i].fInitialTumblerVelY = 1.5f;
        Lock.Tumblers[i].fTumblerGravity = 1.0f;
        Lock.fSpeedVariation = 0.0f;
    }
    LockPick.iMouseCurrentTumbler = 0;
    LockPick.iMouseClosestTumbler = -1;
    LockPick.fPickXPos = 0.0f;
    LockPick.fPickYPos = 0.0f;
    LockPick.iPickState = 0;
    LockPick.fInitialVelY = 5.0f;
    LockPick.fCurrentVelY = 0.0f;
    LockPick.fPickGravity = 1.0f;
    LockPick.pPickTumbler = 0;
    LockPick.pPick = 0;
    iCurrentTime = appTimer.GetTime();
    iLastFrame = this->iCurrentTime;
    g_bLockPickFinished = false;
    bClose = false;
    bAutoAttempt = false;
    bAlarm = false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B0830 XB1.2.1 0x823225C0 PC1.2 0x005B0780 PC1.1 0x005A2680 PC1.0 0x005A2860 XB1.0 ?.
void LockPickMenu::TumblerOffset()
{
    UInt32 uiElapsed = iCurrentTime - iLastFrame;
    UInt32 iDeltaTime;
    if (uiElapsed > 100)
        iDeltaTime = 100;
    else
        iDeltaTime = uiElapsed;
    for (SInt32 i = 0; i < 5; i++)
    {
        Tumbler& kTumbler = Lock.Tumblers[i];
        if (kTumbler.bTumbling == 1)
        {
            if (!kTumbler.bSolved)
            {
                if (kTumbler.iUpTimer == -1)
                {
                    float fTime;
                    float fSpeed = kTumbler.fCurrentVelY - kTumbler.fTumblerGravity * (kTumbler.bFirstFrame == 1 ? 47.0f : (float)iDeltaTime);
                    kTumbler.fCurrentVelY = fSpeed;
                    fTime = kTumbler.bFirstFrame == 1 ? 47.0f : (float)iDeltaTime;
                    kTumbler.fAnimTime += Lock.fAnimMax * kTumbler.fCurrentVelY * fTime;
                    kTumbler.bFirstFrame = 0;
                }
                if (kTumbler.fAnimTime > Lock.fAnimMax)
                {
                    if (kTumbler.iUpTimer == -1)
                    {
                        kTumbler.fCurrentVelY = 0.0f;
                        kTumbler.iUpTimer = appTimer.GetTime();
                        LockSound("UILockClickNow");
                    }
                    if (appTimer.GetTime() - kTumbler.iUpTimer > kTumbler.iPauseTime)
                    {
                        kTumbler.fAnimTime = Lock.fAnimMax;
                        kTumbler.iUpTimer = -1;
                    }
                }
                else if (kTumbler.fAnimTime <= 0.0f)
                {
                    if (kTumbler.psoundHand && kTumbler.psoundHand->IsPlaying())
                        kTumbler.psoundHand->Stop();
                    kTumbler.fAnimTime = 0.0f;
                    kTumbler.bTumbling = 0;
                    kTumbler.fCurrentVelY = 0.0f;
                }
            }
            else
            {
                float fPos = kTumbler.fInitialTumblerVelY * (float)iDeltaTime + kTumbler.fAnimTime;
                kTumbler.fAnimTime = fPos;
                if (kTumbler.fAnimTime > Lock.fAnimMax)
                    kTumbler.fAnimTime = Lock.fAnimMax;
            }
        }
        else if (!kTumbler.bSolved)
            kTumbler.fCurrentVelY = 0.0f;
        Tile3D* p3dtile = dynamic_cast<Tile3D*>(kTumbler.pTumblerTile);
        if (p3dtile)
            p3dtile->SetTime(kTumbler.fAnimTime);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AF200 XB1.2.1 0x82323088 PC1.2 0x005AF150 PC1.1 0x005A1AE0 PC1.0 0x005A1CC0 XB1.0 ?.
void LockPickMenu::DropTumblers()
{
    LockPick.iPickState = 4;
    LockPick.fCurrentVelY = 0.0f;
    LockPick.fPickYPos = 0.0f;
    if (!Lock.Tumblers[LockPick.iMouseCurrentTumbler].bSolved)
        Lock.Tumblers[LockPick.iMouseCurrentTumbler].fCurrentVelY = -Lock.fTumblerFallVel;
    SInt32 numLeftUp;
    SInt32 sl = pPlayer->GetSkillLevel(ActorValue::SECURITY);
    if (sl == 0)
        numLeftUp = 0;
    else if (sl == 1)
        numLeftUp = 1;
    else if (sl == 2)
        numLeftUp = 2;
    else if (sl == 3)
        numLeftUp = 3;
    else if (sl == 4)
        numLeftUp = 4;
    else
        numLeftUp = 0;
    if (pPlayer->GetItemCountinContainer((TESBoundObject*)pSkeletonKey))
        numLeftUp++;
    for (SInt32 i = 0; i < (SInt32)Lock.iLockNumSteps; i++)
    {
        Tumbler& rTumbler = Lock.Tumblers[i];
        if (!rTumbler.bSolved)
            continue;
        if (numLeftUp <= 0)
        {
            rTumbler.bSolved = 0;
            rTumbler.bTumbling = 1;
            rTumbler.bFirstFrame = 1;
            rTumbler.fCurrentVelY = -Lock.fTumblerFallVel;
            rTumbler.iUpTimer = -1;
            if (rTumbler.psoundHand && !rTumbler.psoundHand->IsPlaying())
                rTumbler.psoundHand->Play(true);
        }
        else
            numLeftUp--;
    }
}

#include "TESShared/GlobalFunc.h"
#include "Oblivion/Interface/Tile.h"
// Pick speed per Security tier (10 entries) for each lock level.
// GLOBAL PC1.2.1 0x00B14198 XB1.2.1 ? PC1.2 0x00B14198 PC1.1 0x00AD4C00 PC1.0 0x00ABF610 XB1.0 ?. Name src: OR PDB
float fDifficultyPercent[5][10] = {
    { 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f },
    { 0.9f, 0.8f, 0.8f, 0.7f, 0.6f, 0.4f, 0.1f, 0.1f, 0.1f, 0.1f },
    { 1.0f, 1.0f, 0.9f, 0.8f, 0.7f, 0.6f, 0.4f, 0.1f, 0.1f, 0.1f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.9f, 0.8f, 0.5f, 0.2f, 0.1f },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.9f, 0.6f, 0.3f, 0.1f }
};
// Last random roll of the tumbler setup.
// GLOBAL PC1.2.1 0x00B3B3FC XB1.2.1 0x82AF0FA4 PC1.2 0x00B3B3FC PC1.1 0x00AFC464 PC1.0 0x00AE2E64 XB1.0 ?. Name src: OR PDB
UInt32 iSeedValue;

// Rolls a time-seeded random number into iSeedValue without disturbing the random sequence.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x823215D8 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 LockPickMenu::GetRandom()
{
    UInt32 uiSeed = Random();
    iSeedValue = Random(appTimer.GetTime());
    Random(uiSeed);
    return iSeedValue;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float Remap(float afFromMin, float afToMin, float afMin, float afMax, float afValue)
{
    return afFromMin + (afToMin - afFromMin) * ((afValue - afMin) / (afMax - afMin));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AFDA0 XB1.2.1 0x82322908 PC1.2 0x005AFCF0 PC1.1 0x005A15B0 PC1.0 0x005A1790 XB1.0 ?.
void LockPickMenu::VaryTumbler(SInt32 aiTumbler)
{
    // Alternating tumbler height band (1 or 2).
    // GLOBAL PC1.2.1 0x00B3B400 XB1.2.1 ? PC1.2 0x00B3B400 PC1.1 0x00AFC4C4 PC1.0 0x00AE2EC4 XB1.0 ?. Name src: OR PDB
    static SInt32 iSpeedRange;
    GetRandom();
    SInt32 iBand = iSeedValue & 1;
    if (iSpeedRange <= iBand)
        iBand++;
    iSpeedRange = iBand;
    SInt32 iPlayerSkill = pPlayer->GetActorValue((ActorValue::Index)ActorValue::SECURITY) > 100 ? 100 : pPlayer->GetActorValue(ActorValue::SECURITY);
    SInt32 iSkillOffset = 0;
    if (iPlayerSkill >= 10)
    {
        if (iPlayerSkill < 20)
            iSkillOffset = 1;
        else if (iPlayerSkill < 30)
            iSkillOffset = 2;
        else if (iPlayerSkill < 40)
            iSkillOffset = 3;
        else if (iPlayerSkill < 50)
            iSkillOffset = 4;
        else if (iPlayerSkill < 60)
            iSkillOffset = 5;
        else if (iPlayerSkill < 70)
            iSkillOffset = 6;
        else if (iPlayerSkill < 80)
            iSkillOffset = 7;
        else if (iPlayerSkill < 90)
            iSkillOffset = 8;
        else if (iPlayerSkill <= 100)
            iSkillOffset = 9;
    }
    float fSkillLockPercent;
    switch (REFR_LOCK::NumericValueToEnum(Lock.iLockLevel))
    {
    case LL_VERYEASY:
        if (iSkillOffset > 0)
            fSkillLockPercent = FLerp(fDifficultyPercent[0][iSkillOffset - 1], fDifficultyPercent[0][iSkillOffset], (float)(iSkillOffset * 10), (float)(iSkillOffset * 10 + 10), (float)iPlayerSkill);
        else
            fSkillLockPercent = fDifficultyPercent[0][iSkillOffset];
        break;
    case LL_EASY:
        if (iSkillOffset > 0)
            fSkillLockPercent = FLerp(fDifficultyPercent[1][iSkillOffset - 1], fDifficultyPercent[1][iSkillOffset], (float)(iSkillOffset * 10), (float)(iSkillOffset * 10 + 10), (float)iPlayerSkill);
        else
            fSkillLockPercent = fDifficultyPercent[1][iSkillOffset];
        break;
    case LL_AVERAGE:
        if (iSkillOffset > 0)
            fSkillLockPercent = FLerp(fDifficultyPercent[2][iSkillOffset - 1], fDifficultyPercent[2][iSkillOffset], (float)(iSkillOffset * 10), (float)(iSkillOffset * 10 + 10), (float)iPlayerSkill);
        else
            fSkillLockPercent = fDifficultyPercent[2][iSkillOffset];
        break;
    case LL_HARD:
        if (iSkillOffset > 0)
            fSkillLockPercent = FLerp(fDifficultyPercent[3][iSkillOffset - 1], fDifficultyPercent[3][iSkillOffset], (float)(iSkillOffset * 10), (float)(iSkillOffset * 10 + 10), (float)iPlayerSkill);
        else
            fSkillLockPercent = fDifficultyPercent[3][iSkillOffset];
        break;
    case LL_VERYHARD:
        if (iSkillOffset > 0)
            fSkillLockPercent = FLerp(fDifficultyPercent[4][iSkillOffset - 1], fDifficultyPercent[4][iSkillOffset], (float)(iSkillOffset * 10), (float)(iSkillOffset * 10 + 10), (float)iPlayerSkill);
        else
            fSkillLockPercent = fDifficultyPercent[4][iSkillOffset];
        break;
    default:
        fSkillLockPercent = 1.0f;
        break;
    }
    float fUnitRange = fSkillLockPercent * 1000.0f;
    float fMaxRange = fUnitRange / 5.0f;
    GetRandom();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    SInt32 iRandomRange = iSeedValue % (UInt32)fMaxRange;
    SInt32 iVelRand = (SInt32)((float)(iSpeedRange * 2) * fMaxRange + iRandomRange);
#else
    SInt32 iVelRand = (SInt32)((float)(iSpeedRange * 2) * fMaxRange + (double)(SInt32)(iSeedValue % (UInt32)fMaxRange));
#endif
    float fVelMin = Remap(Lock.fTumblerVelMin, Lock.fAdjustedVelMin, 0.0f, 1.0f, fSkillLockPercent);
    float fStartVel = Remap(Lock.fTumblerVelMin, Lock.fTumblerVelMax, 0.0f, 1000.0f, (float)iVelRand);
    if (fVelMin > fStartVel)
        fStartVel = fVelMin;
    Lock.Tumblers[aiTumbler].iPauseTime = (UInt32)Remap((float)Lock.iMaxPause, (float)Lock.iMinPause, 0.0f, 1000.0f, (float)iVelRand);
    Lock.Tumblers[aiTumbler].fInitialTumblerVelY = fStartVel;
    Lock.Tumblers[aiTumbler].fTumblerGravity = fStartVel * (Lock.fGravity / Lock.fTumblerVelMin);
    AudioManager* paudioManager = appMain->GetAudioManager();
    if (!paudioManager)
        return;
    if (Lock.Tumblers[aiTumbler].psoundHand && !Lock.Tumblers[aiTumbler].psoundHand->IsPlaying())
    {
        Lock.Tumblers[aiTumbler].psoundHand->Release();
        delete Lock.Tumblers[aiTumbler].psoundHand;
    }
    Lock.Tumblers[aiTumbler].psoundHand = paudioManager->GetSoundHandleByEditorName("UILockTumblerMoveLP", 0x31, true);
}

extern SettingT<GameSettingCollection> fLockPickAutoDifficulty;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B0260 XB1.2.1 0x82322F40 PC1.2 0x005B01B0 PC1.1 0x005A19C0 PC1.0 0x005A1BA0 XB1.0 ?.
bool LockPickMenu::AutoAttempt()
{
    SInt32 inumTumblers = 0;
    bool* pFlag = &Lock.Tumblers[0].bSolved;
    for (SInt32 i = 5; i; i--)
    {
        if (!*pFlag)
            inumTumblers++;
        pFlag += sizeof(Tumbler);
    }
    float temp = GamePlayFormulas::GetLockPickAutoAttemptOdds(fLockPickAutoBase.uValue.f, fLockPickAutoDifficulty.uValue.f, fLockpickAutoOffset.uValue.f,
        pPlayer->GetActorValue(ActorValue::SECURITY), inumTumblers);
    SendProgramFlowMessage("odds %f, base %f, diff %f, player %i, lock %i", temp, fLockPickAutoBase.uValue.f,
        fLockPickAutoDifficulty.uValue.f, pPlayer->GetActorValue(ActorValue::SECURITY), Lock.iLockLevel);
    GetRandom();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fRand = (float)(iSeedValue % 10000) / 100.0f;
#else
    float fRand = (float)(iSeedValue % 10000) / 100.0;
#endif
    SendProgramFlowMessage("%f", fRand);
    pPlayer->UseSkill(ActorValue::SECURITY, SA_PICK_LOCK, 0.0f);
    return fRand < temp;
}

// GLOBAL PC1.2.1 0x00B38C48 XB1.2.1 ? PC1.2 0x00B38C48 PC1.1 0x00AF8018 PC1.0 0x00ADF0B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOutOfLockpicks;
// GLOBAL PC1.2.1 0x00B38CF0 XB1.2.1 0x82A73CBC PC1.2 0x00B38CF0 PC1.1 0x00AF78D8 PC1.0 0x00ADE800 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOk;

// Checks the tumblers: when all are set the lock opens; once the open sequence is done the menu closes and the door activates.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B03B0 XB1.2.1 0x82321668 PC1.2 0x005B0300 PC1.1 0x005A21F0 PC1.0 0x005A23D0 XB1.0 ?.
void LockPickMenu::PickedTumbler()
{
    if (!LockPick.pPick)
        return;
    Tile3D* p3d = (Tile3D*)LockPick.pPick;
    if (p3d->IsPlaying() && !pPlayer->GetItemCountinContainer((TESBoundObject*)pSkeletonKey) && !bAutoAttempt)
        return;
    bool unpicked = false;
    if (!Lock.Tumblers[0].bSolved)
        unpicked = true;
    if (!Lock.Tumblers[1].bSolved)
        unpicked = true;
    if (!Lock.Tumblers[2].bSolved)
        unpicked = true;
    if (!Lock.Tumblers[3].bSolved)
        unpicked = true;
    if (Lock.Tumblers[4].bSolved && !unpicked)
    {
        Tile3D* p3dtile = dynamic_cast<Tile3D*>(Lock.pBolt);
        if (p3dtile && !p3dtile->IsPlaying() && !bClose)
        {
            Lock.pBolt->Set(Tile::eDepth, (float)(SInt32)(LockPick.pPick->GetFloat(Tile::eDepth) + 1.0f));
            bPlayQuitClickedSound = false;
            bClose = true;
            p3dtile->PlaySequence("Open");
            p3dtile->UpdateChildren(0);
            pTarget->UnLock();
            LockSound("UILockSuccess");
            LockSound("DRSLockOpen");
            InterfaceManager::SetCursorAlpha(0xFF);
            LockPick.iPickState = 1;
            pPlayer->IncMiscStat(PlayerCharacter::MSL_LOCKS_PICKED, 1);
        }
    }
    else
    {
        LockPick.iPickState = 0;
    }
    Tile3D* p3dtile = dynamic_cast<Tile3D*>(Lock.pBolt);
    if (!p3dtile || p3dtile->IsPlaying() || !bClose)
        return;
    Close();
    if (bAlarm)
    {
        Crime* pcrime = g_processManager.GetCrimeinGlobalCrimeList(pPlayer, this->pTarget, TESPackage::CRIME_TYPE_TRESPASS);
        if (pcrime)
        {
            BSSimpleList<Actor*>* pgaurds = g_processManager.GetActorsProcessCrimeAlarm(pcrime, false);
            while (pgaurds && pgaurds->m_item)
            {
                if (pgaurds->m_item->GetDistanceFromReference(pPlayer) <= 400.0f)
                    return;
                BSSimpleList<Actor*>* pNext = pgaurds->m_pkNext;
                if (pNext)
                {
                    pgaurds->m_pkNext = pNext->m_pkNext;
                    pgaurds->m_item = pNext->m_item;
                    delete pNext;
                }
                else
                {
                    pgaurds->m_item = 0;
                }
            }
            if (pgaurds)
            {
                pgaurds->RemoveAll();
                delete pgaurds;
            }
        }
    }
    pPlayer->btransporting = true;
    pTarget->Activate(pPlayer, 0, 0, 1);
    pPlayer->btransporting = false;
}

// Resolves a pick attempt: breaks the pick when it missed, ends the menu when none are left.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005B0620 XB1.2.1 0x82321A00 PC1.2 0x005B0570 PC1.1 0x005A2470 PC1.0 0x005A2650 XB1.0 ?.
void LockPickMenu::PickBreaking()
{
    if (!LockPick.pPick)
        return;
    Tile3D* p3d = (Tile3D*)LockPick.pPick;
    if (p3d->IsPlaying() && !pPlayer->GetItemCountinContainer((TESBoundObject*)pSkeletonKey))
        return;
    if (Lock.Tumblers[GetClosestTumbler((SInt32)LockPick.fPickXPos)].fAnimTime != 0.0f && !bAutoAttempt)
        return;
    if (!pPlayer->GetItemCountinContainer((TESBoundObject*)pSkeletonKey))
    {
        LockSound("UILockPickBreak");
        LockSound("UILockTumblerFall");
        pPlayer->RemoveItem((TESBoundObject*)pLockpick, 0, 1, 0, 0, 0, 0, 0, 1, 1);
        iNumberPicks--;
        pBackground->Set(Tile::eUser3, (float)this->iNumberPicks);
        LockPick.pPickTumbler = 0;
    }
    else
        LockSound("UILockTumblerFall");
    if (iNumberPicks < 1)
    {
        LockSound("DRSLockOpenFail");
        InterfaceManager::SetCursorAlpha(0xFF);
        Close();
        Interface::CreateMessageMenu(sOutOfLockpicks.uValue.str, 0, 1, sOk.uValue.str, 0);
        pPlayer->IncMiscStat(PlayerCharacter::MSL_PICKS_BROKEN, 1);
        return;
    }
    if (!bAutoAttempt && !pPlayer->GetItemCountinContainer((TESBoundObject*)pSkeletonKey))
    {
        LockPick.pPick->Set(Tile::eUser0, 2.0f);
        LockPick.pPick->UpdateChildren(false);
        LockPick.iPickState = 3;
        pPlayer->IncMiscStat(PlayerCharacter::MSL_PICKS_BROKEN, 1);
    }
    else
        LockPick.iPickState = 0;
    bAutoAttempt = false;
}

// Moves the pick towards the current tumbler with the frame time, and lifts or drops the tumbler with the mouse.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AFA80 XB1.2.1 0x82321CC8 PC1.2 0x005AF9D0 PC1.1 0x005A1260 PC1.0 0x005A1440 XB1.0 ?.
void LockPickMenu::SetPickPosition()
{
    Controls* pcontrols = appMain->GetControls();
#if defined(XENON) || defined(VIBLIVION_SDL)  // the left stick lifts the pick; a d-pad up press gives a full flick
    SInt32 iDeltaY;
#ifndef XENON
    if (!PAD_UI())
    {
        pcontrols->GetMouseAxis(1);
        iDeltaY = pcontrols->GetMouseAxis(2);
    }
    else
#endif
    {
    SInt32 iStickX;
    SInt32 iStickY;
    pcontrols->GetStickAxes(1, &iStickX, &iStickY);
#ifdef XENON
    iDeltaY = (SInt32)((float)-iStickY * fXenonMenuMouseXYMult.uValue.f);
#else  // per frame at 30 fps; the fraction carries to the next frame
    s_fPadPickLift += (float)-iStickY * fXenonMenuMouseXYMult.uValue.f * GamepadUI::StickScale();
    iDeltaY = (SInt32)s_fPadPickLift;
    s_fPadPickLift -= (float)iDeltaY;
#endif
    if (iDeltaY >= -3 && pcontrols->CheckMenuButton(Interface::eButtonDPadUp) == Interface::eButtonDownEvent)
        iDeltaY = -4;
    }
#else
    pcontrols->GetMouseAxis(1);
    SInt32 iDeltaY = pcontrols->GetMouseAxis(2);
#endif
    UInt32 uiElapsed = iCurrentTime - iLastFrame;
    UInt32 iDeltaTime = uiElapsed > 100 ? 100 : uiElapsed;
    if (LockPick.fCurrentVelY == 0.0 && LockPick.fPickYPos == 0.0f)
    {
        float fDiff = Lock.Tumblers[LockPick.iMouseCurrentTumbler].iTumblerCenter - LockPick.fPickXPos;
        float fDist = (float)fabs((double)fDiff);
        if (fDist > 4.0f)
        {
            LockPick.bPickScrapeSound = false;
            if (LockPick.fPickXPos < Lock.Tumblers[LockPick.iMouseCurrentTumbler].iTumblerCenter)
                LockPick.fPickXPos = (float)(((float)Lock.Tumblers[1].iTumblerCenter - (float)(SInt32)Lock.Tumblers[0].iTumblerCenter) / 300.0 * (float)iDeltaTime + LockPick.fPickXPos);
            else
                LockPick.fPickXPos = (float)(LockPick.fPickXPos - ((float)Lock.Tumblers[1].iTumblerCenter - (float)(SInt32)Lock.Tumblers[0].iTumblerCenter) / 300.0 * (float)iDeltaTime);
        }
        else if (fDist > 1.0f)
        {
            LockPick.bPickScrapeSound = false;
            if (LockPick.fPickXPos < Lock.Tumblers[LockPick.iMouseCurrentTumbler].iTumblerCenter)
                LockPick.fPickXPos = (float)(((float)Lock.Tumblers[1].iTumblerCenter - (float)(SInt32)Lock.Tumblers[0].iTumblerCenter) / 900.0 * (float)iDeltaTime + LockPick.fPickXPos);
            else
                LockPick.fPickXPos = (float)(LockPick.fPickXPos - ((float)Lock.Tumblers[1].iTumblerCenter - (float)(SInt32)Lock.Tumblers[0].iTumblerCenter) / 900.0 * (float)iDeltaTime);
        }
        else
        {
            LockPick.bPickScrapeSound = true;
        }
        LockPick.pPick->Set(Tile::eUser2, LockPick.fPickXPos);
    }
    if (iDeltaY < -3 && LockPick.fCurrentVelY == 0.0f && (float)fabs(LockPick.fPickXPos - Lock.Tumblers[LockPick.iMouseCurrentTumbler].iTumblerCenter) <= 3.0)
    {
        LockPick.fCurrentVelY = LockPick.fInitialVelY;
    }
    else
    {
        float fDelta = (float)iDeltaTime;
        LockPick.fCurrentVelY = LockPick.fCurrentVelY - LockPick.fPickGravity * fDelta;
        LockPick.fPickYPos = LockPick.fCurrentVelY * fDelta + LockPick.fPickYPos;
        if (LockPick.fPickYPos < 0.0)
        {
            LockPick.fCurrentVelY = 0.0f;
            LockPick.fPickYPos = 0.0f;
        }
    }
    LockPick.pPick->Set(Tile::eUser3, (float)(0x122 - (SInt32)LockPick.fPickYPos));
}

// Picks the tumbler under the cursor and nudges the current one when the pick touches it.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B0E70 XB1.2.1 0x823220D0 PC1.2 0x005B0DC0 PC1.1 0x005A2C90 PC1.0 0x005A2E70 XB1.0 ?.
#if defined(XENON) || defined(VIBLIVION_SDL)
#ifdef XENON
void LockPickMenu::UpdateTumblerPosition()
#else
void LockPickMenu::UpdatePadTumblerPosition()
#endif
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    LockPick.iMouseClosestTumbler = -1;
    SInt32 iHalfSpacing = (SInt32)((float)(Lock.Tumblers[1].iTumblerCenter - Lock.Tumblers[0].iTumblerCenter) * 0.5f);
    float fMenuWidth = this->pBackground->GetFloat(Tile::eWidth);
    bool bTumblerTumbling = false;
    if (Lock.Tumblers[0].bTumbling)
        bTumblerTumbling = true;
    if (Lock.Tumblers[1].bTumbling)
        bTumblerTumbling = true;
    if (Lock.Tumblers[2].bTumbling)
        bTumblerTumbling = true;
    if (Lock.Tumblers[3].bTumbling)
        bTumblerTumbling = true;
    if (Lock.Tumblers[4].bTumbling)
        bTumblerTumbling = true;
    // the stick (once the pick rests on its tumbler) or the d-pad steps to the next tumbler
    Controls* pcontrols = appMain->GetControls();
    SInt32 iXCursorPos = 0;
    SInt32 iYCursorPos;
    pcontrols->GetStickAxes(1, &iXCursorPos, &iYCursorPos);
    SInt32 iTarget = 0;
    if (abs(iXCursorPos) > XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE)
    {
        if (iXCursorPos > 0)
        {
            if (fabs(Lock.Tumblers[LockPick.iMouseCurrentTumbler].iTumblerCenter - LockPick.fPickXPos) < 2.0f)
                iTarget = Lock.Tumblers[LockPick.iMouseCurrentTumbler == 4 ? 4 : LockPick.iMouseCurrentTumbler + 1].iTumblerCenter;
        }
        else if (iXCursorPos < 0)
        {
            if (fabs(Lock.Tumblers[LockPick.iMouseCurrentTumbler].iTumblerCenter - LockPick.fPickXPos) < 2.0f)
                iTarget = Lock.Tumblers[LockPick.iMouseCurrentTumbler == 0 ? 0 : LockPick.iMouseCurrentTumbler - 1].iTumblerCenter;
        }
    }
    else if (pcontrols->CheckMenuButton(Interface::eButtonDPadRight) == Interface::eButtonDownEvent)
        iTarget = Lock.Tumblers[LockPick.iMouseCurrentTumbler == 4 ? 4 : LockPick.iMouseCurrentTumbler + 1].iTumblerCenter;
    else if (pcontrols->CheckMenuButton(Interface::eButtonDPadLeft) == Interface::eButtonDownEvent)
        iTarget = Lock.Tumblers[LockPick.iMouseCurrentTumbler == 0 ? 0 : LockPick.iMouseCurrentTumbler - 1].iTumblerCenter;
    else
        iTarget = Lock.Tumblers[LockPick.iMouseCurrentTumbler].iTumblerCenter;
    for (SInt32 i = 0; i < 5; ++i)
    {
        if (iTarget >= Lock.Tumblers[i].iTumblerCenter - iHalfSpacing && iTarget <= Lock.Tumblers[i].iTumblerCenter + iHalfSpacing)
        {
            if (!bTumblerTumbling)
                LockPick.iMouseClosestTumbler = i;
            if (0.0f < LockPick.fPickYPos && LockPick.iMouseCurrentTumbler >= 0)
            {
                if (0.0f == Lock.Tumblers[LockPick.iMouseCurrentTumbler].fCurrentVelY && !Lock.Tumblers[LockPick.iMouseCurrentTumbler].bTumbling && !Lock.Tumblers[LockPick.iMouseCurrentTumbler].bSolved)
                {
                    LockSound("UILockTumblerNudge");
                    pcontrols->RumbleIfEnabled(0.5f, 0.5f, 100);
                    VaryTumbler(LockPick.iMouseCurrentTumbler);
                    if (Lock.Tumblers[LockPick.iMouseCurrentTumbler].psoundHand && !Lock.Tumblers[LockPick.iMouseCurrentTumbler].psoundHand->IsPlaying())
                        Lock.Tumblers[LockPick.iMouseCurrentTumbler].psoundHand->Play(true);
                    Lock.Tumblers[LockPick.iMouseCurrentTumbler].fCurrentVelY = Lock.Tumblers[LockPick.iMouseCurrentTumbler].fInitialTumblerVelY;
                    Lock.Tumblers[LockPick.iMouseCurrentTumbler].bFirstFrame = 1;
                    Lock.Tumblers[LockPick.iMouseCurrentTumbler].fAnimTime = 0.0f;
                    Lock.Tumblers[LockPick.iMouseCurrentTumbler].bTumbling = 1;
                    Lock.Tumblers[LockPick.iMouseCurrentTumbler].pTumblerTile->Set(Tile::eUser0, 1.0f);
                    Lock.Tumblers[LockPick.iMouseCurrentTumbler].pTumblerTile->UpdateChildren(0);
                }
            }
            if (LockPick.pPickTumbler != Lock.Tumblers[i].pTumblerTile)
                LockPick.pPickTumbler = Lock.Tumblers[i].pTumblerTile;
        }
    }
    TumblerOffset();
    for (SInt32 i = 0; i < 5; ++i)
        Lock.Tumblers[i].pTumblerTile->Set(Tile::eUser3, (float)(SInt32)Lock.Tumblers[i].fAnimTime);
}
#endif
#ifndef XENON
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B0E70 XB1.2.1 0x823220D0 PC1.2 0x005B0DC0 PC1.1 0x005A2C90 PC1.0 0x005A2E70 XB1.0 ?.
void LockPickMenu::UpdateTumblerPosition()
{
#ifdef VIBLIVION_SDL
    if (PAD_UI())
    {
        UpdatePadTumblerPosition();
        return;
    }
#endif
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    SInt32 iXCursorPos = pim->GetCursorX() - (SInt32)pBackground->GetFloat(Tile::eX);
    SInt32 iYCursorPos = pim->GetCursorY() - (SInt32)this->pBackground->GetFloat(Tile::eY);
    InterfaceManager::SetCursorAlpha(iYCursorPos < 650 ? 0 : 0xFF);
    LockPick.iMouseClosestTumbler = -1;
    float fMenuWidth = this->pBackground->GetFloat(Tile::eWidth);
    SInt32 ipin_right = (SInt32)fMenuWidth;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fMenuWidthUnit = (float)(fMenuWidth / 5.0f);
#else
    float fMenuWidthUnit = (float)(fMenuWidth / 5.0);
#endif
    bool bTumblerTumbling = false;
    if (Lock.Tumblers[0].bTumbling)
        bTumblerTumbling = true;
    if (Lock.Tumblers[1].bTumbling)
        bTumblerTumbling = true;
    if (Lock.Tumblers[2].bTumbling)
        bTumblerTumbling = true;
    if (Lock.Tumblers[3].bTumbling)
        bTumblerTumbling = true;
    if (Lock.Tumblers[4].bTumbling)
        bTumblerTumbling = true;
    if ((NiMax(iXCursorPos, 0)) < ipin_right)
        iXCursorPos = NiMax(iXCursorPos, 0);
    else
        iXCursorPos = ipin_right;
    for (SInt32 i = 0; i < 5; ++i)
    {
        if (iXCursorPos >= (SInt32)((float)(i + 1) * fMenuWidthUnit - fMenuWidthUnit) && iXCursorPos < (SInt32)((float)(i + 1) * fMenuWidthUnit))
        {
        }
        else if (!(i == 0))
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            if (i != 4 || !((float)iXCursorPos >= fMenuWidthUnit * 5.0f))
#else
            if (i != 4 || !((float)iXCursorPos >= fMenuWidthUnit * 5.0))
#endif
                continue;
        }
        else
        {
            if (iXCursorPos > 0)
                continue;
        }
        if (!bTumblerTumbling)
            LockPick.iMouseClosestTumbler = i;
        if (0.0f < LockPick.fPickYPos && LockPick.iMouseCurrentTumbler >= 0)
        {
            if (0.0f == Lock.Tumblers[LockPick.iMouseCurrentTumbler].fCurrentVelY && !Lock.Tumblers[LockPick.iMouseCurrentTumbler].bTumbling && !Lock.Tumblers[LockPick.iMouseCurrentTumbler].bSolved)
            {
                LockSound("UILockTumblerNudge");
                VaryTumbler(LockPick.iMouseCurrentTumbler);
                if (Lock.Tumblers[LockPick.iMouseCurrentTumbler].psoundHand && !Lock.Tumblers[LockPick.iMouseCurrentTumbler].psoundHand->IsPlaying())
                    Lock.Tumblers[LockPick.iMouseCurrentTumbler].psoundHand->Play(true);
                Lock.Tumblers[LockPick.iMouseCurrentTumbler].fCurrentVelY = Lock.Tumblers[LockPick.iMouseCurrentTumbler].fInitialTumblerVelY;
                Lock.Tumblers[LockPick.iMouseCurrentTumbler].bFirstFrame = 1;
                Lock.Tumblers[LockPick.iMouseCurrentTumbler].fAnimTime = 0.0f;
                Lock.Tumblers[LockPick.iMouseCurrentTumbler].bTumbling = 1;
                Lock.Tumblers[LockPick.iMouseCurrentTumbler].pTumblerTile->Set(Tile::eUser0, 1.0f);
                Lock.Tumblers[LockPick.iMouseCurrentTumbler].pTumblerTile->UpdateChildren(0);
            }
        }
        if (LockPick.pPickTumbler != Lock.Tumblers[i].pTumblerTile)
            LockPick.pPickTumbler = Lock.Tumblers[i].pTumblerTile;
    }
    TumblerOffset();
    for (SInt32 i = 0; i < 5; ++i)
        Lock.Tumblers[i].pTumblerTile->Set(Tile::eUser3, (float)(SInt32)Lock.Tumblers[i].fAnimTime);
}
#endif

// GLOBAL PC1.2.1 0x00B38920 XB1.2.1 ? PC1.2 0x00B38920 PC1.1 0x00AF7C28 PC1.0 0x00ADEC80 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCloseButton;
// GLOBAL PC1.2.1 0x00B38928 XB1.2.1 ? PC1.2 0x00B38928 PC1.1 0x00AF80A4 PC1.0 0x00ADF110 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sAutoAttempt;

// Opens the lockpicking menu for a locked reference: reads the menu file, sets the lock level, pick count
// and Security skill texts, lays out the tumblers and the pick model.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AF440 XB1.2.1 0x82320188 PC1.2 0x005AF390 PC1.1 0x005A1BF0 PC1.0 0x005A1DD0 XB1.0 ?.
Tile* LockPickMenu::Create(TESObjectREFR* apTarget)
{
    Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eLockPickMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\lockpick_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return 0;
    if (pmenu->GetClass() == 0x3F6)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        LockPickMenu* pme = dynamic_cast<LockPickMenu*>(pmenu);
        if (!pme->IsWellFormedMenu())
        {
            Warning("LockPick Menu Creation Failed... Are your menu and art resources up to date?");
            return 0;
        }
        if (ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        ptile->Set(Tile::eUser0, (float)(pin->IsInMenuMode()));
        pme->pTarget = apTarget;
        pme->iNumberPicks = pPlayer->GetItemCountinContainer((TESBoundObject*)pLockpick);
        pme->iNumberPicks += pPlayer->GetItemCountinContainer((TESBoundObject*)pSkeletonKey);
        pme->Lock.iLockLevel = apTarget->GetLockLevel();
        pme->pBackground->Set(Tile::eUser3, (float)pme->iNumberPicks);
        Setting* pLevel = pLockLevelNames[REFR_LOCK::NumericValueToEnum(pme->Lock.iLockLevel)];
        pme->pBackground->Set(Tile::eUser2, pLevel ? pLevel->String() : 0);
        SInt32 iSkill = pPlayer->GetActorValue((ActorValue::Index)ActorValue::SECURITY) > 100 ? 100 : pPlayer->GetActorValue(ActorValue::SECURITY);
        pme->pBackground->Set(Tile::eUser4, (float)iSkill);
        if (REFR_LOCK::NumericValueToEnum(pme->Lock.iLockLevel) == LL_VERYEASY)
            pme->Lock.iLockNumSteps = 1;
        else if (REFR_LOCK::NumericValueToEnum(pme->Lock.iLockLevel) == LL_EASY)
            pme->Lock.iLockNumSteps = 2;
        else if (REFR_LOCK::NumericValueToEnum(pme->Lock.iLockLevel) == LL_AVERAGE)
            pme->Lock.iLockNumSteps = 3;
        else if (REFR_LOCK::NumericValueToEnum(pme->Lock.iLockLevel) == LL_HARD)
            pme->Lock.iLockNumSteps = 4;
        else
            pme->Lock.iLockNumSteps = 5;
        pme->Lock.fAnimMax = 0.0f;
        for (SInt32 i = 0; i < 5; i++)
        {
            Tile3D* p3dtile = dynamic_cast<Tile3D*>(pme->Lock.Tumblers[i].pTumblerTile);
            if (p3dtile)
            {
                p3dtile->SetTime(0.0f);
                p3dtile->UpdateChildren(false);
                NiControllerSequence* pSequence = p3dtile->GetCurrentSequence();
                if (pSequence && pSequence->GetEndKeyTime() > 0.0f)
                    pme->Lock.fAnimMax = pSequence->GetEndKeyTime();
            }
        }
        if (pme->Lock.fAnimMax == 0.0f)
            pme->Lock.fAnimMax = 0.6666667f;
        for (SInt32 i = 4; i >= (SInt32)pme->Lock.iLockNumSteps; i--)
        {
            Tumbler& kTumbler = pme->Lock.Tumblers[i];
            kTumbler.bSolved = 1;
            kTumbler.fAnimTime = pme->Lock.fAnimMax;
            Tile3D* p3dtile = dynamic_cast<Tile3D*>(kTumbler.pTumblerTile);
            if (p3dtile)
            {
                kTumbler.fAnimTime = pme->Lock.fAnimMax;
                p3dtile->SetTime(pme->Lock.fAnimMax);
                p3dtile->UpdateChildren(false);
            }
        }
        AudioManager* paudioManager = appMain->GetAudioManager();
        for (SInt32 i = 0; i < 5; i++)
        {
            if (paudioManager)
                pme->Lock.Tumblers[i].psoundHand = paudioManager->GetSoundHandleByEditorName("UILockTumblerMoveLP", 0x31, true);
            pme->Lock.Tumblers[i].iUpTimer = -1;
        }
        pme->Lock.Tumblers[0].iTumblerCenter = (SInt32)pme->LockPick.pPick->GetFloat(Tile::eUser11);
        pme->Lock.Tumblers[1].iTumblerCenter = (SInt32)pme->LockPick.pPick->GetFloat(Tile::eUser12);
        pme->Lock.Tumblers[2].iTumblerCenter = (SInt32)pme->LockPick.pPick->GetFloat(Tile::eUser13);
        pme->Lock.Tumblers[3].iTumblerCenter = (SInt32)pme->LockPick.pPick->GetFloat(Tile::eUser14);
        pme->Lock.Tumblers[4].iTumblerCenter = (SInt32)pme->LockPick.pPick->GetFloat(Tile::eUser15);
        pme->Lock.fTumblerVelMin = 0.003f;
        pme->Lock.fAdjustedVelMin = 0.005f;
        pme->Lock.fTumblerFallVel = pme->Lock.fTumblerVelMax = 0.02f;
        pme->Lock.fPercentChange = 1.0f;
        pme->Lock.fGravity = 0.000001f;
        pme->Lock.iMinPause = 5;
        pme->Lock.iMaxPause = 300;
        pme->LockPick.fPickXPos = (float)pme->Lock.Tumblers[0].iTumblerCenter;
        pme->LockPick.fInitialVelY = 0.34f;
        pme->LockPick.fPickGravity = 0.0014f;
        pme->Lock.fSpeedVariation = 0.9f;
        pme->Lock.fRand = 15.0f;
        pme->iCurrentTime = appTimer.GetTime();
        pme->iLastFrame = pme->iCurrentTime;
        pme->pQuitButton->Set(Tile::eUser0, sCloseButton.uValue.str);
        pme->pAutoAttempt->Set(Tile::eUser0, sAutoAttempt.uValue.str);
        pme->LockPick.iMouseLastTumbler = pme->LockPick.iMouseCurrentTumbler;
        InterfaceManager::SetCursorAlpha(0);
        Interface::SetCursorPos(0.0f, 0.0f);
        bPlayQuitClickedSound = true;
        if (pPlayer->GetItemCountinContainer((TESBoundObject*)pSkeletonKey))
            pme->LockPick.pPick->Set(Tile::eFilename, "Lockpicking\\skeletonkeypick.nif");
        else
            pme->LockPick.pPick->Set(Tile::eFilename, "Lockpicking\\Pick.NIF");
        if (QuickKeysMenu::bMenuVisible)
            QuickKeysMenu::HideSelectionMenu();
        pmenu->PrepForVisibility(false);
        return ptile;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return 0;
}
