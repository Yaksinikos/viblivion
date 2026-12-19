// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/HUDSubtitleMenu.cpp).
#include "Oblivion/AI/PlayerCharacter.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/HUDSubtitleMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"


// INIT PC1.2.1 0x009FC140 XB1.2.1 ? PC1.2 0x009FBE60 PC1.1 0x009CC0E0 PC1.0 0x009BC330 XB1.0 ?.
// DEST PC1.2.1 0x00A24B80 XB1.2.1 ? PC1.2 0x00A248A0 PC1.1 0x009F9960 PC1.0 0x009E82E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B3D0 XB1.2.1 ? PC1.2 0x00B3B3D0 PC1.1 0x00AFC270 PC1.0 0x00AE2C70 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSubtitleSpeachDelay("fSubtitleSpeachDelay", 0.15f);

// FUNCTION PC1.2.1 0x005A9960 XB1.2.1 0x82316060 PC1.2 0x005A9820 PC1.1 0x0059BC30 PC1.0 0x0059BDD0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005A8DF0 XB1.2.1 ? PC1.2 0x005A8CB0 PC1.1 0x0059B140 PC1.0 0x0059B2E0 XB1.0 ?.
HUDSubtitleMenu::HUDSubtitleMenu()
{
    pText = 0;
    pNotice = 0;
    fShowTimer = 0.0f;
    pSound = 0;
    cTimerRunning = 1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A8DC0 XB1.2.1 0x82316338 PC1.2 0x005A8C60 PC1.1 0x0059AFF0 PC1.0 0x0059B190 XB1.0 ?.
void HUDSubtitleMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 1)
        pText = apTile;
    else if (aiID == 2)
        pNotice = apTile;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A93B0 XB1.2.1 0x82316358 PC1.2 0x005A9270 PC1.1 0x0059B910 PC1.0 0x0059BAB0 XB1.0 ?.
void HUDSubtitleMenu::DoIdle()
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eHUDSubtitleMenu);
    if (!ptile)
        return;
    HUDSubtitleMenu* pme = (HUDSubtitleMenu*)ptile->GetMenu();
    if (Interface::IsMenuIDVisible(Interface::ePauseMenu, 0) || Interface::IsMenuIDVisible(Interface::eLoadingMenu, 0) || !pme)
        return;
    Tile* pstat = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
    if (pstat)
        pstat->GetMenu();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (!Interface::GetMenuMode() || (pstat && pstat->GetFloat(Tile::eVisible) != 2.0f))
#else
    if ((!Interface::GetMenuMode() || (pstat && pstat->GetFloat(Tile::eVisible) != 2.0f)) && pPlayer && !pPlayer->IsDead(false))
#endif
        pText->Set(Tile::eVisible, 2.0f);
    else
        this->pText->Set(Tile::eVisible, 1.0f);
    if ((pme->cTimerRunning) == 2)
    {
        pme->fShowTimer -= appTimer.GetSeconds();
        if (pme->fShowTimer <= 0.0)
            pme->cTimerRunning = 3;
    }
    else if ((pme->cTimerRunning) == 3)
    {
        if (!pme->pSound || !pme->pSound->IsPlaying())
        {
            pme->fShowTimer = *fSubtitleSpeachDelay.GetFloatPtr();
            pme->cTimerRunning = 4;
        }
    }
    else if ((pme->cTimerRunning) == 4)
    {
        pme->fShowTimer -= appTimer.GetSeconds();
        if (pme->fShowTimer <= 0.0)
        {
            pme->cTimerRunning = 1;
            pme->HideText();
        }
    }
    if (!Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0))
    {
        BSSimpleList<HUDSubtitleMenu::NoticeData*>* pkList = &xNotices;
        if (!pkList->CountItems())
            return;
        pNotice->Set(Tile::eVisible, 2.0f);
        for (; pkList; pkList = pkList->m_pkNext)
        {
            HUDSubtitleMenu::NoticeData* item = pkList->m_item;
            if (item->String.IsEqualI(this->pNotice->GetString(Tile::eString)))
            {
                item->fNoticeTimer -= appTimer.GetSeconds();
                if (item->fNoticeTimer <= 0.0)
                {
                    HideNotice();
                    return;
                }
            }
        }
    }
    else
        this->pNotice->Set(Tile::eVisible, 1.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A8F30 XB1.2.1 0x82316D98 PC1.2 0x005A8DF0 PC1.1 0x0059B020 PC1.0 0x0059B1C0 XB1.0 ?.
void HUDSubtitleMenu::HideText()
{
    if (!Interface::IsMenuIDVisible(Interface::ePauseMenu, 0))
        pText->Set(Tile::eString, " ");
    this->pText->Set(Tile::eVisible, 1.0f);
    cTimerRunning = 1;
    pSound = 0;
    fShowTimer = 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A90E0 XB1.2.1 0x82316E38 PC1.2 0x005A8FA0 PC1.1 0x0059B670 PC1.0 0x0059B810 XB1.0 ?.
void HUDSubtitleMenu::HideNotice()
{
    if (xNotices.IsEmpty())
        return;
    HUDSubtitleMenu::NoticeData* item;
    BSSimpleList<HUDSubtitleMenu::NoticeData*>* pkList = &xNotices;
    for (;;)
    {
        if (!pkList)
            return;
        item = pkList->m_item;
        if (item->String == pNotice->GetString(Tile::eString))
            break;
        pkList = pkList->m_pkNext;
    }
    this->pNotice->Set(Tile::eString, " ");
    this->pNotice->Set(Tile::eUser2, 1.0f);
    this->pNotice->Set(Tile::eVisible, 1.0f);
    xNotices.Remove(item);
    delete item;
    if (xNotices.IsEmpty())
        return;
    xNotices.m_item->bDisplaying = 1;
    this->pNotice->Set(Tile::eString, xNotices.m_item->String.m_data);
    this->pNotice->Set(Tile::eVisible, 2.0f);
    this->pNotice->Set(Tile::eUser1, xNotices.m_item->IconFilename.m_data);
    if (xNotices.m_item->SoundName.Length())
    {
        TESGameSoundHandle* psoundHand = pPlayer->PlaySoundByEditorName(xNotices.m_item->SoundName.String(), 0, 0x121, 0);
        if (psoundHand)
            delete psoundHand;
    }
    if (!xNotices.m_item->IconFilename.String())
        this->pNotice->Set(Tile::eUser2, 1.0f);
    else
        this->pNotice->Set(Tile::eUser2, 2.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A8F80 XB1.2.1 ? PC1.2 0x005A8E40 PC1.1 0x0059B070 PC1.0 0x0059B210 XB1.0 ?.
bool HUDSubtitleMenu::SoundHandleMatch(TESGameSoundHandle* aphandle)
{
    return pSound && pSound->GetID() == aphandle->GetID();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A8FA0 XB1.2.1 ? PC1.2 0x005A8E60 PC1.1 0x0059B090 PC1.0 0x0059B230 XB1.0 ?.
void HUDSubtitleMenu::Hide()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eHUDSubtitleMenu);
    if (tile)
    {
        Menu* menu = tile->GetMenu();
        if (menu)
            menu->StartFadeOut();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A8FD0 XB1.2.1 ? PC1.2 0x005A8E90 PC1.1 0x0059B0C0 PC1.0 0x0059B260 XB1.0 ?.
void HUDSubtitleMenu::HideInstant()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eHUDSubtitleMenu);
    if (tile && tile->GetMenu())
        tile->Set(Tile::eVisible, 1.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A9010 XB1.2.1 ? PC1.2 0x005A8ED0 PC1.1 0x0059B100 PC1.0 0x0059B2A0 XB1.0 ?.
void HUDSubtitleMenu::Show()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eHUDSubtitleMenu);
    if (tile)
    {
        Menu* menu = tile->GetMenu();
        if (menu)
        {
            tile->Set(Tile::eVisible, 2.0f);
            menu->StartFadeIn();
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A9280 XB1.2.1 0x82317120 PC1.2 0x005A9140 PC1.1 0x0059B800 PC1.0 0x0059B9A0 XB1.0 ?.
void HUDSubtitleMenu::ClearAllTextAndNotices()
{
    BSSimpleList<HUDSubtitleMenu::NoticeData*>* plist = &xNotices;
    if (plist)
    {
        do
        {
            if (plist->IsEmpty())
                break;
            delete plist->m_item;
            plist = plist->m_pkNext;
        } while (plist);
    }
    xNotices.RemoveAll();
    pNotice->Set(Tile::eString, " ");
    this->pNotice->Set(Tile::eUser2, 1.0f);
    this->pNotice->Set(Tile::eVisible, 1.0f);
    HideText();
}

extern SettingT<GameSettingCollection> fDefaultNoticeTextDisplayTime;
extern SettingT<GameSettingCollection> fNoticeTextTimePerCharacter;

// FUNCTION PC1.2.1 0x005A9060 XB1.2.1 0x82316108 PC1.2 0x005A8F20 PC1.1 0x0059B280 PC1.0 0x0059B420 XB1.0 ?.
HUDSubtitleMenu::NoticeData::~NoticeData()
{
}

#define SUBTITLE_TIME(text) max(strlen(text) / 20.0 + 1.0, 3.0)

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A95C0 XB1.2.1 0x823168F0 PC1.2 0x005A9480 PC1.1 0x0059B2F0 PC1.0 0x0059B490 XB1.0 ?.
bool HUDSubtitleMenu::ShowNotify(const char* apString, float afShowSeconds, const char* apIconFilename, const char* apSoundName)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread updates the subtitle tiles this rewrites
#endif
    if (apString)
    {
        switch (xFadeState)
        {
        case Menu::FADING_OUT:
            CancelFadeOut();
            break;
        case Menu::FADE_HIDDEN:
            StartFadeIn();
            break;
        }
        HUDSubtitleMenu::NoticeData* nd = new HUDSubtitleMenu::NoticeData;
        nd->String.Set(0, 0);
        nd->String.operator+=(apString);
        nd->fNoticeTimer = SUBTITLE_TIME(apString);
        nd->bDisplaying = 0;
        nd->IconFilename.Set(apIconFilename, 0);
        if (apSoundName)
            nd->SoundName.Set(apSoundName, 0);
        else
            nd->SoundName.Set(0, 0);
        BSSimpleList<HUDSubtitleMenu::NoticeData*>* pkList = &xNotices;
        for (BSSimpleList<HUDSubtitleMenu::NoticeData*>* pnotices1 = pkList; pnotices1; pnotices1 = pnotices1->m_pkNext)
        {
            NoticeData* item = pnotices1->GetItem();
            if (pnotices1->m_pkNext && !item->String.CompareI(pnotices1->m_pkNext->GetItem()->String.m_data))
            {
                delete nd;
                return false;
            }
        }
        if (xNotices.IsEmpty())
        {
            pkList->Append(nd);
            pkList->GetItem()->bDisplaying = 1;
            pNotice->Set(Tile::eString, pkList->GetItem()->String.m_data);
            this->pNotice->Set(Tile::eVisible, 2.0f);
            this->pNotice->Set(Tile::eUser1, pkList->GetItem()->IconFilename.m_data);
            if (apSoundName)
            {
                TESGameSoundHandle* psoundHand = pPlayer->PlaySoundByEditorName(apSoundName, 0, 0x121, 0);
                if (psoundHand)
                    delete psoundHand;
            }
            if (!pkList->GetItem()->IconFilename.m_data)
                this->pNotice->Set(Tile::eUser2, 1.0f);
            else
                this->pNotice->Set(Tile::eUser2, 2.0f);
        }
        else
        {
            bool bAlreadyInList = false;
            while (pkList == pkList->m_pkNext)
            {
                if (!pkList->GetItem()->String.CompareI(nd->String.m_data))
                {
                    pkList->GetItem()->fNoticeTimer = SUBTITLE_TIME(apString);
                    bAlreadyInList = true;
                }
            }
            if (!bAlreadyInList)
                pkList->Append(nd);
            else
                delete nd;
        }
        fShowTimer = afShowSeconds;
        cTimerRunning = 2;
        return true;
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A9980 XB1.2.1 0x823166C8 PC1.2 0x005A9840 PC1.1 0x0059BAD0 PC1.0 0x0059BC70 XB1.0 ?.
bool HUDSubtitleMenu::ShowText(const char* apString, TESGameSoundHandle* aphandle, SInt32 aiMessageType, float afShowSeconds)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread updates the subtitle tiles this rewrites
#endif
    if (apString)
    {
        switch (xFadeState)
        {
        case Menu::FADING_OUT:
            CancelFadeOut();
            break;
        case Menu::FADE_HIDDEN:
            StartFadeIn();
            break;
        }
        if (aiMessageType == 2)
        {
            ShowNotify(apString, afShowSeconds, 0, 0);
            return true;
        }
        pText->Set(Tile::eString, apString);
        this->pText->Set(Tile::eVisible, 2.0f);
        this->pText->Set(Tile::eUser1, (float)HUDInfoMenu::GetTopOfInfo());
        if (aphandle && afShowSeconds <= 2.0f)
            fShowTimer = (UInt16)aphandle->GetDuration() / 1000.0;
        if (afShowSeconds < 2.0f && this->fShowTimer < 2.0f)
        {
            float fTempDisplayTime = strlen(apString) * fNoticeTextTimePerCharacter.uValue.f;
            this->fShowTimer = (fTempDisplayTime > fDefaultNoticeTextDisplayTime.uValue.f) ? fTempDisplayTime : *fDefaultNoticeTextDisplayTime.GetFloatPtr();
        }
        this->fShowTimer = (this->fShowTimer > 2.0f) ? this->fShowTimer : 2.0f;
        pSound = aphandle;
        cTimerRunning = 2;
        return true;
    }
    return false;
}

// FUNCTION PC1.2.1 0x005A9320 XB1.2.1 ? PC1.2 0x005A91E0 PC1.1 0x0059B890 PC1.0 0x0059BA30 XB1.0 ?.
HUDSubtitleMenu::~HUDSubtitleMenu()
{
    while (!xNotices.IsEmpty())
    {
        HUDSubtitleMenu::NoticeData* entry = xNotices.m_item;
        xNotices.Remove(entry);
        if (entry)
            delete entry;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0060E0D0 XB1.2.1 ? PC1.2 F0x0060DD70 PC1.1 F0x005FDAC0 PC1.0 F0x005116D0 XB1.0 ?.
void HUDSubtitleMenu::SetSoundHandle(TESGameSoundHandle* aphandle)
{
    pSound = aphandle;
}

extern void (Error)(const char* format, ...);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A8E30 XB1.2.1 0x82316180 PC1.2 0x005A8CF0 PC1.1 0x0059B180 PC1.0 0x0059B320 XB1.0 ?.
Tile* HUDSubtitleMenu::Create()
{
    Menu* old = (Menu*)Tile::GetMenuByClass(Interface::eHUDSubtitleMenu);
    if (old)
        delete old;
    Tile* pRoot = InterfaceManager::Instance(false, true)->GetMenusRoot();
    Tile* tile = pRoot->ReadFile(XENON_DATA_ROOT "Data\\Menus\\Main\\hud_subtitle_menu.xml");
    Menu* base = tile->GetMenu();
    if (!base)
        return 0;
    if (base->GetClass() == 0x3F2)
    {
        base->SetMenuTile(dynamic_cast<TileMenu*>(tile));
        HUDSubtitleMenu* menu = (HUDSubtitleMenu*)base;
        if (!menu->IsWellFormedMenu())
            Error("HUD-Subtitle Menu Creation Failed... Are your menu and art resources up to date?");
        menu->pText->Set(Tile::eUser9, menu->pText->GetFloat(Tile::eY));
        menu->pText->Set(Tile::eString, " ");
        menu->pNotice->Set(Tile::eString, " ");
        base->PrepForVisibility(0);
        return tile;
    }
    if (base->GetMenuTile())
        delete base;
    return 0;
}
