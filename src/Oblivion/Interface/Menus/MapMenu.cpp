// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/MapMenu.cpp).
#include "BSShared/BSAssert.h"
#include "OblivionVersion.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/MapShader.h"
#include "BSShader/WaterShader.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include <intrin.h>
#include <malloc.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/InterfaceManager.h"
#ifdef VIBLIVION_SDL
#include "Oblivion/Interface/GamepadUI.h"
#endif
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#ifdef XENON
#include "Oblivion/Misc/XFileCache.h"
#endif
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/Renderer.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/BSScissorTriShape.h"
#include "TESShared/GridCell.h"
#include "TESShared/MapMarkerData.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TES.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWorldSpace.h"
#include <time.h>
#include "Types.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FC5A0 XB1.2.1 ? PC1.2 0x009FC2C0 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A24DB0 XB1.2.1 ? PC1.2 0x00A24AD0 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14380 XB1.2.1 0x82A74E2C PC1.2 0x00B14380 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fXenonMenuStickMapCursorGamma("fXenonMenuStickMapCursorGamma:Controls", 0.17f);
// INIT PC1.2.1 0x009FC600 XB1.2.1 ? PC1.2 0x009FC320 PC1.1 0x009CCF00 PC1.0 0x009BD150 XB1.0 ?.
// DEST PC1.2.1 0x00A24DE0 XB1.2.1 ? PC1.2 0x00A24B00 PC1.1 0x009F9A40 PC1.0 0x009E83C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14388 XB1.2.1 0x82A74E34 PC1.2 0x00B14388 PC1.1 0x00AFC660 PC1.0 0x00AE3060 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fXenonMenuStickMapCursorMaxSpeed("fXenonMenuStickMapCursorMaxSpeed:Controls", 15.0f);
// INIT PC1.2.1 0x009FC660 XB1.2.1 ? PC1.2 0x009FC380 PC1.1 0x009CCF20 PC1.0 0x009BD170 XB1.0 ?.
// DEST PC1.2.1 0x00A24E10 XB1.2.1 ? PC1.2 0x00A24B30 PC1.1 0x009F9A50 PC1.0 0x009E83D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14390 XB1.2.1 0x82A74E3C PC1.2 0x00B14390 PC1.1 0x00AFC624 PC1.0 0x00AE3024 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fXenonMenuStickMapCursorMinSpeed("fXenonMenuStickMapCursorMinSpeed:Controls", 1.0f);

#if defined(XENON) || defined(VIBLIVION_SDL)
extern SettingT<INISettingCollection> iXenonMenuStickDeadZone;
#endif

// GLOBAL PC1.2.1 0x00B38C68 XB1.2.1 ? PC1.2 0x00B38C68 PC1.1 0x00AF8038 PC1.0 0x00ADF0D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSetMarkerQuestion;
// GLOBAL PC1.2.1 0x00B38C70 XB1.2.1 ? PC1.2 0x00B38C70 PC1.1 0x00AF8578 PC1.0 0x00ADF628 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMoveMarkerQuestion;
// GLOBAL PC1.2.1 0x00B38C78 XB1.2.1 ? PC1.2 0x00B38C78 PC1.1 0x00AF8724 PC1.0 0x00ADF7B8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMoveMarker;
// GLOBAL PC1.2.1 0x00B38C80 XB1.2.1 ? PC1.2 0x00B38C80 PC1.1 0x00AF88D4 PC1.0 0x00ADF938 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sLeaveMarker;
// GLOBAL PC1.2.1 0x00B38C88 XB1.2.1 ? PC1.2 0x00B38C88 PC1.1 0x00AF7760 PC1.0 0x00ADE8B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sRemoveMarker;
// GLOBAL PC1.2.1 0x00B38D00 XB1.2.1 ? PC1.2 0x00B38D00 PC1.1 0x00AF80BC PC1.0 0x00ADF130 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNo;
// GLOBAL PC1.2.1 0x00B38CF8 XB1.2.1 ? PC1.2 0x00B38CF8 PC1.1 0x00AF8020 PC1.0 0x00ADF0C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sYes;

// FUNCTION PC1.2.1 0x005B87B0 XB1.2.1 0x8232B238 PC1.2 0x005B85C0 PC1.1 0x005AA7F0 PC1.0 0x005AAAF0 XB1.0 ?.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x005BB1B0 XB1.2.1 0x82331118 PC1.2 0x005BAFC0 PC1.1 0x005AC580 PC1.0 0x005AC890 XB1.0 ?.
void MapMenu::UpdateCurrentPage()
{
    Tile* pnewHighlight = (Tile*)Tile::GetMenuByClass(Interface::eMapMenu);
    if (!pnewHighlight)
        return;
    MapMenu* menu = (MapMenu*)pnewHighlight->GetMenu();
    SInt32 page = menu->pBackground->GetFloat(Tile::eUser0);
    if (page == 3 || page == 4 || page == 5)
        UpdateLog(0);
    else if (page == 2)
        UpdateWorldMap();
    else if (page == 1)
        UpdateLocalMap(page);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B6670 XB1.2.1 0x8232B6F0 PC1.2 0x005B6480 PC1.1 0x005A7FA0 PC1.0 0x005A82A0 XB1.0 ?.
void MapMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 9:
        pBackground = apTile;
        break;
    case 1:
        pLocalTab = apTile;
        break;
    case 2:
        pWorldTab = apTile;
        break;
    case 3:
        pActiveTab = apTile;
        break;
    case 4:
        pLogTab = apTile;
        break;
    case 5:
        pCompleteTab = apTile;
        break;
    case 11:
        pScrollBar = apTile;
        break;
    case 12:
        pScrollMarker = apTile;
        break;
    case 13:
        pItemList = apTile;
        break;
    case 23:
        pFocus = apTile;
        break;
    case 31:
        pMapIt = apTile;
        break;
    case 32:
        pBack = apTile;
        break;
    case 41:
        pWorldMap = apTile;
        break;
    case 42:
        pWorldFocus = apTile;
        break;
    case 46:
        pLocalLayout = apTile;
        break;
    case 47:
        pLocalMap = apTile;
        break;
    case 48:
        pLocalIcons = apTile;
        break;
    case 61:
        pWorldMapCursor = apTile;
        break;
    case 62:
        pLocalMapCursor = apTile;
        break;
    case 63:
        pWorldMapWindow = apTile;
        break;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005B68F0 XB1.2.1 0x8232B8B0 PC1.2 0x005B6700 PC1.1 0x005A8120 PC1.0 0x005A8420 XB1.0 ?.
void MapMenu::DoDownClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0x29 || aiID == 0x2D || (apTarget && apTarget->GetParent() == pWorldMap))
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        iMouseDownX = (float)pim->GetCursorX();
        iMouseDownY = (float)pim->GetCursorY();
        fWorlMapStartX = this->pWorldMap->GetFloat(Tile::eCropx);
        fWorlMapStartY = this->pWorldMap->GetFloat(Tile::eCropy);
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82331A68 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void MapMenu::SetMapPosition(float afX, float afY, bool abWorldMap)
{
    Tile* pmap = abWorldMap ? pWorldMap : pLocalLayout;
    pmap->Set(Tile::eUser10, afX);
    pmap->Set(Tile::eUser11, afY);
}

// Drags the scroll bar or pans the map with the cursor.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B69B0 XB1.2.1 0x8232BA08 PC1.2 0x005B67C0 PC1.1 0x005A8850 PC1.0 0x005A8B50 XB1.0 ?.
void MapMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0xC)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        float imarker = ((float)pim->GetCursorY() - pScrollBar->GetRealY()) / pScrollMarker->GetFloat(Tile::eUser8);
        this->pScrollMarker->Set(Tile::eUser9, -1000000000.0f);
        this->pScrollMarker->Set(Tile::eUser9, (float)(SInt32)(imarker / this->pScrollBar->GetFloat(Tile::eUser3)));
        this->pScrollMarker->Set(Tile::eUser9, 0.0f);
    }
    else if (aiID == 0x29 || (apTarget && apTarget->GetParent() == pWorldMap))
    {
        DoLeave(aiID, apTarget);
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        float fx = iMouseDownX - pim->GetCursorX();
        float fy = iMouseDownY - pim->GetCursorY();
        Tile* map = pWorldMap;
        map->Set(Tile::eUser10, map->GetFloat(Tile::eUser12) + fx);
        map->Set(Tile::eUser11, map->GetFloat(Tile::eUser13) + fy);
        this->iMouseDownX = pim->GetCursorX();
        this->iMouseDownY = pim->GetCursorY();
    }
    else if (aiID == 0x2D)
    {
        DoLeave(aiID, apTarget);
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        float fx = iMouseDownX - pim->GetCursorX();
        float fy = iMouseDownY - pim->GetCursorY();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        Tile* layout = pLocalLayout;
        layout->Set(Tile::eUser10, layout->GetFloat(Tile::eUser12) - fx);
        layout->Set(Tile::eUser11, layout->GetFloat(Tile::eUser13) - fy);
#else
        CenterMapAt(-fx, -fy, 0);
#endif
        iMouseDownX = pim->GetCursorX();
        iMouseDownY = pim->GetCursorY();
    }
}

// Positions the map tooltips and highlight frame over the hovered tile.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B6C90 XB1.2.1 0x8232CA08 PC1.2 0x005B6AA0 PC1.1 0x005A81E0 PC1.0 0x005A84E0 XB1.0 ?.
void MapMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0x33 || aiID == 0x34)
    {
        SInt32 iinset = (SInt32)apTarget->GetFloat(Tile::eFocusInset);
        float twoPad = (float)(iinset * 2);
        SInt32 h = (SInt32)(apTarget->GetFloat(Tile::eHeight) - twoPad);
        float fPad = (float)iinset;
        SInt32 y = (SInt32)(apTarget->GetRealY() + fPad);
        SInt32 top = (SInt32)pItemList->GetParent()->GetRealY();
        if (y < top)
        {
            h += y - top;
            y = top;
        }
        SInt32 h2 = (SInt32)this->pItemList->GetParent()->GetFloat(Tile::eHeight);
        if (h + y > h2 + top)
            h = h2 - y + top;
        pFocus->Set(Tile::eDepth, (float)(apTarget->GetRealDepth() - 0.5f));
        this->pFocus->Set(Tile::eWidth, (float)(apTarget->GetFloat(Tile::eWidth) - twoPad));
        this->pFocus->Set(Tile::eHeight, (float)h);
        this->pFocus->Set(Tile::eX, (float)(apTarget->GetRealX() + fPad));
        this->pFocus->Set(Tile::eY, (float)y);
        this->pFocus->Set(Tile::eVisible, 2.0f);
        pLastFocus = (Tile*)apTarget;
        cDelayFocusHide = -1;
    }
    else if (aiID == 0x2B)
    {
        apTarget->Set(Tile::eUser7, 100.0f);
        pWorldFocus->Set(Tile::eUser0, apTarget->GetRealDepth());
        this->pWorldFocus->Set(Tile::eUser1, apTarget->GetRealX());
        this->pWorldFocus->Set(Tile::eUser2, apTarget->GetRealY());
        this->pWorldFocus->Set(Tile::eString, apTarget->GetString(Tile::eUser4));
        this->pWorldFocus->Set(Tile::eVisible, 2.0f);
        this->pWorldFocus->Set(Tile::eUser6, apTarget->GetFloat(Tile::eUser6));
        this->pWorldFocus->UpdateChildren(false);
        pLastWorldFocus = apTarget;
    }
    else if (aiID == 0x31)
    {
        apTarget->Set(Tile::eUser7, 100.0f);
        this->pWorldFocus->Set(Tile::eUser0, apTarget->GetRealDepth());
        this->pWorldFocus->Set(Tile::eUser1, apTarget->GetRealX());
        this->pWorldFocus->Set(Tile::eUser2, apTarget->GetRealY());
        this->pWorldFocus->Set(Tile::eString, apTarget->GetString(Tile::eUser4));
        this->pWorldFocus->Set(Tile::eVisible, 2.0f);
        this->pWorldFocus->Set(Tile::eUser6, 1.0f);
        this->pWorldFocus->UpdateChildren(false);
        this->pLastWorldFocus = apTarget;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B6FA0 XB1.2.1 0x8232CFF8 PC1.2 0x005B6DB0 PC1.1 0x005A84C0 PC1.0 0x005A87C0 XB1.0 ?.
void MapMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    cDelayFocusHide = 2;
    pLastFocus = 0;
    pFocus->Set(Tile::eVisible, 1.0f);
    pWorldFocus->Set(Tile::eVisible, 1.0f);
    this->pWorldFocus->Set(Tile::eString, " ");
    if (pLastWorldFocus)
        this->pLastWorldFocus->Set(Tile::eUser7, 0.0f);
    pLastWorldFocus = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B7020 XB1.2.1 0x8232D0D0 PC1.2 0x005B6E30 PC1.1 0x005A8530 PC1.0 0x005A8830 XB1.0 ?.
void MapMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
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

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BC180 XB1.2.1 0x8232D268 PC1.2 0x005BBF90 PC1.1 0x005AD550 PC1.0 0x005AD860 XB1.0 ?.
bool MapMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    if (aiButton == Interface::eButtonLT)
    {
        if (afValue >= 1.0 && Interface::GetTopMenuID() == 1 && !Interface::IsMenuIDVisible(Interface::eMessageMenu, 0xB))
        {
            HUDMainMenu::ClickSpell();
            return true;
        }
    }
    else if (aiButton == Interface::eButtonRT)
    {
        if (afValue >= 1.0 && Interface::GetTopMenuID() == 1 && !Interface::IsMenuIDVisible(Interface::eMessageMenu, 0xB))
        {
            HUDMainMenu::ClickBars();
            return true;
        }
    }
    else if (aiButton == Interface::eButtonX && afValue >= 1.0 && Interface::GetTopMenuID() == 1)
    {
        if (pBackground->GetFloat(Tile::eUser0) == 2.0f)
        {
            bIsLocalMarker = 0;
            fMarkerX = pWorldMapCursor->GetFloat(Tile::eX) - pWorldMap->GetFloat(Tile::eX);
            fMarkerY = this->pWorldMapCursor->GetFloat(Tile::eY) - this->pWorldMap->GetFloat(Tile::eY);
            if (NiPoint3::ZERO == pPlayer->GetPlayerWorldMapMarkerLoc())
                Interface::CreateMessageMenu(sSetMarkerQuestion.uValue.str, MarkerSetFunc, 1, sYes.uValue.str, sNo.uValue.str, 0);
            else
                Interface::CreateMessageMenu(sMoveMarkerQuestion.uValue.str, MarkerSetFunc, 1, sMoveMarker.uValue.str, sLeaveMarker.uValue.str, sRemoveMarker.uValue.str, (const char*)0);
            return false;
        }
        if (this->pBackground->GetFloat(Tile::eUser0) == 1.0f)
        {
            this->bIsLocalMarker = 1;
            this->fMarkerX = pLocalMapCursor->GetFloat(Tile::eX) - pLocalLayout->GetFloat(Tile::eX);
            this->fMarkerY = this->pLocalMapCursor->GetFloat(Tile::eY) - this->pLocalLayout->GetFloat(Tile::eY);
            if (pPlayer->GetPlayerWorldMapMarkerLoc() == NiPoint3::ZERO)
                Interface::CreateMessageMenu(sSetMarkerQuestion.uValue.str, MarkerSetFunc, 1, sYes.uValue.str, sNo.uValue.str, 0);
            else
                Interface::CreateMessageMenu(sMoveMarkerQuestion.uValue.str, MarkerSetFunc, 1, sMoveMarker.uValue.str, sLeaveMarker.uValue.str, sRemoveMarker.uValue.str, (const char*)0);
            return false;
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B70F0 XB1.2.1 0x8232D770 PC1.2 0x005B6F00 PC1.1 0x005A85F0 PC1.0 0x005A88F0 XB1.0 ?.
void MapMenu::DoIdle()
{
    if (Interface::IsTopMenuID(Interface::eMapMenu) && QuickKeysMenu::bMenuVisible)
        QuickKeysMenu::HideSelectionMenu();
    if (!cDelayFocusHide && pFocus)
        this->pFocus->Set(Tile::eVisible, 1.0f);
    if (--this->cDelayFocusHide < -1)
        cDelayFocusHide = -1;
#if defined(XENON) || defined(VIBLIVION_SDL)  // the right stick moves the map cursor, scrolling the map once the cursor reaches the edge
    if (!PAD_UI())
        return;
    if (!Interface::GetMenuMode() || !pMenu->IsVisible() || !Interface::IsTopMenuID(Interface::eMapMenu))
        return;
    SInt32 iMode = (SInt32)pBackground->GetFloat(Tile::eUser0);
    if (iMode != 2 && iMode != 1)
        return;
    Tile* pCursorTile = pWorldMapCursor;
    Tile* pMapTile = pWorldMap;
    if (iMode == 1)
    {
        pCursorTile = pLocalMapCursor;
        pMapTile = pLocalMap;
    }
    InterfaceManager::Instance(false, true);
    Controls* pcontrols = appMain->GetControls();
    SInt32 iStickX = 0;
    SInt32 iStickY = 0;
    pcontrols->GetStickAxes(2, &iStickX, &iStickY);
    iStickY = -iStickY;
    SInt32 iAbsX = abs(iStickX);
    if (!iAbsX && !abs(iStickY))
        return;
    float fDeltaX = 0.0f;
    float fDeltaY = 0.0f;
    float fRange = fXenonMenuStickMapCursorGamma.uValue.f * 32767.0f;
    float fLength = sqrtf((float)pow((double)(float)iStickX, 2.0) + (float)pow((double)(float)iStickY, 2.0));
    float fSpeed = max(fXenonMenuStickMapCursorMinSpeed.uValue.f,
        (float)pow(2.7182817, (double)((fLength - (float)iXenonMenuStickDeadZone.uValue.i) / fRange))
            / (float)pow(2.7182817, (double)((32767.0f - (float)iXenonMenuStickDeadZone.uValue.i) / fRange))
            * fXenonMenuStickMapCursorMaxSpeed.uValue.f);
#ifndef XENON
    fSpeed *= GamepadUI::StickScale();   // per frame at 30 fps
#endif
    SInt32 iAbsY = abs(iStickY);
    float fRatio = (float)iAbsX / (float)(iAbsY + iAbsX);
    if (iAbsX > 0.001)
        fDeltaX = fRatio * fSpeed * (float)(iAbsX / iStickX);
    if (iAbsY > 0.001)
        fDeltaY = (1.0 - fRatio) * fSpeed * (iAbsY / iStickY);
    SInt32 iRThumb = pcontrols->CheckMenuButton(Interface::eButtonRThumb);
    SInt32 iLB = pcontrols->CheckMenuButton(Interface::eButtonLB);
    if (iRThumb != Interface::eButtonStillDownEvent && iRThumb != Interface::eButtonDownEvent
        && iLB != Interface::eButtonStillDownEvent && iLB != Interface::eButtonDownEvent)
    {
        InterfaceManager::Instance(false, true)->pCursor->GetModel()->SetAppCulled(true);
        SInt32 iOldX = (SInt32)pCursorTile->GetFloat(Tile::eX);
        SInt32 iOldY = (SInt32)pCursorTile->GetFloat(Tile::eY);
        pCursorTile->Set(Tile::eUser0, iOldX + fDeltaX);
        pCursorTile->Set(Tile::eUser1, iOldY + fDeltaY);
        SInt32 iNewX = (SInt32)pCursorTile->GetFloat(Tile::eX);
        SInt32 iNewY = (SInt32)pCursorTile->GetFloat(Tile::eY);
        SInt32 iOverX = (SInt32)(fDeltaX - (iNewX - iOldX) + pMapTile->GetFloat(Tile::eCropx));
        SInt32 iOverY = (SInt32)(fDeltaY - (iNewY - iOldY) + pMapTile->GetFloat(Tile::eCropy));
        float fCursorX = pCursorTile->GetRealX() / InterfaceManager::GetScreenWidth();
        float fCursorY = pCursorTile->GetRealY() / InterfaceManager::GetScreenHeight();
        InterfaceManager::Instance(false, true)->SetCursorPos(fCursorX, fCursorY);
        if (iMode == 2)
            ScrollMap(-iOverX, -iOverY, true);
        else
            ScrollMap(iOverX, iOverY, false);
        return;
    }
    if (iMode == 2)
        ScrollMap(-fDeltaX, -fDeltaY, true);
    else
        ScrollMap(fDeltaX, fDeltaY, false);
    if (pLastWorldFocus)
    {
        pWorldFocus->Set(Tile::eUser1, pLastWorldFocus->GetRealX());
        pWorldFocus->Set(Tile::eUser2, pLastWorldFocus->GetRealY());
    }
#endif
}

#if defined(XENON) || defined(VIBLIVION_SDL)
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82331210 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool MapMenu::IsMapCursorActive()
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eMapMenu);
    if (ptile && ptile->IsVisible())
    {
        MapMenu* pmenu = (MapMenu*)ptile->GetMenu();
        if (pmenu && pmenu->pBackground)
        {
            SInt32 iMode = (SInt32)pmenu->pBackground->GetFloat(Tile::eUser0);
            if (iMode == 2 || iMode == 1)
                return true;
        }
    }
    return false;
}

// Scrolls the map tile by the given offset.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82331960 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void MapMenu::ScrollMap(float afX, float afY, bool abWorldMap)
{
    Tile* pmap = abWorldMap ? pWorldMap : pLocalLayout;
    pmap->Set(Tile::eUser10, pmap->GetFloat(Tile::eUser12) - afX);
    pmap->Set(Tile::eUser11, pmap->GetFloat(Tile::eUser13) - afY);
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B7150 XB1.2.1 ? PC1.2 0x005B6F60 PC1.1 0x005A8650 PC1.0 0x005A8950 XB1.0 ?.
void MapMenu::Destroy()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eMapMenu);
    if (tile)
    {
        MapMenu* menu = (MapMenu*)tile->GetMenu();
        if (menu && menu->pMenu)
            delete menu->pMenu;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B67F0 XB1.2.1 ? PC1.2 0x005B6600 PC1.1 - PC1.0 - XB1.0 ?.
void MapMenu::CenterMapAt(float afX, float afY, bool abWorldMap)
{
    Tile* pmap = (UInt8)abWorldMap ? pWorldMap : pLocalLayout;
    float x = pmap->GetFloat(Tile::eUser12) + afX;
    pmap->Set(Tile::eUser10, x);
    float y = pmap->GetFloat(Tile::eUser13) + afY;
    pmap->Set(Tile::eUser11, y);
}

// GLOBAL PC1.2.1 0x00B38C60 XB1.2.1 ? PC1.2 0x00B38C60 PC1.1 0x00AF882C PC1.0 0x00ADF5E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sTravelQuestion;
// GLOBAL PC1.2.1 0x00B38C90 XB1.2.1 ? PC1.2 0x00B38C90 PC1.1 0x00AF7B0C PC1.0 0x00ADF3E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMapMarkerNotFound;

// FUNCTION PC1.2.1 0x005B7490 XB1.2.1 ? PC1.2 0x005B72A0 PC1.1 0x005A9F60 PC1.0 0x005AA260 XB1.0 ?.
MapMenu::~MapMenu()
{
    if (pMapMarkerList)
    {
        this->pMapMarkerList->RemoveAll();
        delete this->pMapMarkerList;
    }
    if (pTeleportDoorList)
    {
        this->pTeleportDoorList->RemoveAll();
        delete this->pTeleportDoorList;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BB880 XB1.2.1 0x8232BBB0 PC1.2 0x005BB690 PC1.1 0x005ACC10 PC1.0 0x005ACF20 XB1.0 ?.
void MapMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0x15)
    {
        if (!pLastWorldFocus)
            return;
        apTarget = pLastWorldFocus;
    }
    else if (aiID == 0x2B)
    {
        // Target comes from the click itself.
    }
    else
    {
        if ((SInt32)aiID >= 1 && (SInt32)aiID <= 5)
        {
            DoLeave(aiID, apTarget);
            SwitchTabs(aiID, apTarget);
            return;
        }
        if (aiID == 7 || aiID == 8)
        {
            SInt32 ipage = (SInt32)pBackground->GetFloat(Tile::eUser0);
            if (aiID == 7)
                ipage--;
            else
                ipage++;
            if (ipage < 1)
                ipage = 5;
            else if (ipage > 5)
                ipage = 1;
            this->pBackground->Set(Tile::eUser0, ipage);
            DoLeave(aiID, apTarget);
            SwitchTabs(ipage, 0);
            return;
        }
        if (aiID == 0x33)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            SInt32 igroup = (SInt32)(apTarget->GetFloat(Tile::eListIndex) + 1.0f);
#else
            SInt32 igroup = (SInt32)(apTarget->GetFloat(Tile::eListIndex) + 1.0);
#endif
            BSSimpleList<TESQuestStageItem*> questLog;
            TESQuest::GetQuestLog(&questLog, 0, false, true);
            SInt32 a = 1;
            for (BSSimpleList<TESQuestStageItem*>* plist = &questLog; plist->m_item; plist = plist->m_pkNext, a++)
            {
                if (igroup == a)
                {
                    pPlayer->SetActiveQuest((TESQuest*)plist->m_item->GetOwner());
                    UpdateLog(0);
                    break;
                }
                if (!plist->m_pkNext)
                    break;
            }
            questLog.RemoveAll();
            InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
            SwitchTabs(3, pActiveTab);
            return;
        }
        if (aiID == 0x34)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            SInt32 igroup = (SInt32)(apTarget->GetFloat(Tile::eListIndex) + 1.0f);
#else
            SInt32 igroup = (SInt32)(apTarget->GetFloat(Tile::eListIndex) + 1.0);
#endif
            BSSimpleList<TESQuestStageItem*> questLog;
            TESQuest::GetQuestLog(&questLog, 0, true, true);
            TESQuestStageItem* pitem = 0;
            SInt32 a = 1;
            for (BSSimpleList<TESQuestStageItem*>* plist = &questLog; plist->m_item; plist = plist->m_pkNext, a++)
            {
                pitem = plist->m_item;
                if (igroup == a)
                {
                    UpdateLog((TESQuest*)pitem->GetOwner());
                    break;
                }
                if (!plist->m_pkNext)
                    break;
            }
            pBack->Set(Tile::eVisible, 2);
            this->pMenu->Set(Tile::eUser3, ((TESQuest*)pitem->GetOwner())->GetFullName());
            InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
            return;
        }
        if (aiID == 0x29)
        {
            if (pWorldMap->GetFloat(Tile::eCropx) == fWorlMapStartX && pWorldMap->GetFloat(Tile::eCropy) == fWorlMapStartY
                && (bool)((InterfaceManager::Instance(false, true)->iModifierKeys & (1 << 2)) != 0))
            {
                DoLeave(aiID, apTarget);
                bIsLocalMarker = 0;
                fMarkerX = (float)(InterfaceManager::Instance(false, true)->GetCursorX() - this->pWorldMap->GetRealX() + this->pWorldMap->GetFloat(Tile::eCropx));
                fMarkerY = (float)(InterfaceManager::Instance(false, true)->GetCursorY() - this->pWorldMap->GetRealY() + this->pWorldMap->GetFloat(Tile::eCropy));
                if (pPlayer->GetPlayerWorldMapMarkerLoc() == NiPoint3::ZERO)
                    Interface::CreateMessageMenu(sSetMarkerQuestion.uValue.str, MarkerSetFunc, 1, sYes.uValue.str, sNo.uValue.str, 0);
                else
                    Interface::CreateMessageMenu(sMoveMarkerQuestion.uValue.str, MarkerSetFunc, 1, sMoveMarker.uValue.str, sLeaveMarker.uValue.str, sRemoveMarker.uValue.str, (const char*)0);
            }
            return;
        }
        if (aiID == 0x2D)
        {
            if ((bool)((InterfaceManager::Instance(false, true)->iModifierKeys & (1 << 2)) != 0))
            {
                DoLeave(aiID, apTarget);
                this->bIsLocalMarker = 1;
                this->fMarkerX = (float)(InterfaceManager::Instance(false, true)->GetCursorX() - pLocalMap->GetRealX() + pLocalMap->GetFloat(Tile::eCropx));
                this->fMarkerY = (float)(InterfaceManager::Instance(false, true)->GetCursorY() - this->pLocalMap->GetRealY() + this->pLocalMap->GetFloat(Tile::eCropy));
                if (pPlayer->GetPlayerWorldMapMarkerLoc() == NiPoint3::ZERO)
                    Interface::CreateMessageMenu(sSetMarkerQuestion.uValue.str, MarkerSetFunc, 1, sYes.uValue.str, sNo.uValue.str, 0);
                else
                    Interface::CreateMessageMenu(sMoveMarkerQuestion.uValue.str, MarkerSetFunc, 1, sMoveMarker.uValue.str, sLeaveMarker.uValue.str, sRemoveMarker.uValue.str, (const char*)0);
            }
            return;
        }
        if (aiID == 0x20)
        {
            UpdateLog(0);
            this->pBack->Set(Tile::eVisible, 1);
            pMapIt->Set(Tile::eVisible, 1);
            InterfaceManager::PlayMenuSound(MENU_SOUND_CANCEL);
            return;
        }
        if (aiID == 0x1F)
        {
            InterfaceManager::PlayMenuSound(MENU_SOUND_TAB);
            NiTListItem<Tile*>* first = pItemList->xChildren.m_pkHead;
            if (!first)
                return;
            BSStringT<char> xquest(first->m_element->GetString(Tile::eUser1));
            BSSimpleList<TESQuestStageItem*> questLog;
            TESQuest::GetQuestLog(&questLog, 0, false, true);
            for (BSSimpleList<TESQuestStageItem*>* plist = &questLog; plist->m_item; )
            {
                TESQuestStageItem* pitem = plist->m_item;
                plist = plist->m_pkNext;
                if (xquest.IsEqualI(((TESQuest*)pitem->GetOwner())->GetFullName()))
                {
                    pPlayer->SetActiveQuest((TESQuest*)pitem->GetOwner());
                    pFocus->Set(Tile::eVisible, 1.0f);
                    this->pBackground->Set(Tile::eUser0, 2.0f);
                    InterfaceManager::Instance(false, true)->cMapPageNumber = 2;
                    pWorldFocus->Set(Tile::eVisible, 1.0f);
                    this->pWorldFocus->Set(Tile::eString, " ");
                    if (this->pLastWorldFocus)
                        pLastWorldFocus->Set(Tile::eUser7, 0.0f);
                    pLastWorldFocus = 0;
                    UpdateWorldMap();
                    pScrollMarker->Set(Tile::eUser9, -9999999.0f);
                    this->pScrollMarker->Set(Tile::eUser9, 0.0f);
                    this->pBack->Set(Tile::eVisible, 1);
                    this->pMapIt->Set(Tile::eVisible, 1);
                    for (NiTListItem<Tile*>* node = this->pWorldMap->xChildren.m_pkHead; node; )
                    {
                        Tile* picon = this->pWorldMap->xChildren.GetNext(node);
                        if (picon->GetFloat(Tile::eUser5) == 99.0f && picon->GetFloat(Tile::eUser6) == 2.0f)
                        {
                            float x = picon->GetFloat(Tile::eUser1);
                            float y = picon->GetFloat(Tile::eUser2);
                            SetMapPosition(x, y, true);
                            break;
                        }
                    }
                    break;
                }
                if (!plist)
                    break;
            }
            questLog.RemoveAll();
        }
        return;
    }
    if (!apTarget)
        return;
    if (apTarget->GetParent() == this->pWorldMap && apTarget->GetFloat(Tile::eUser6) == 2.0f && pPlayer->CanFastTravel())
    {
        DoLeave(0x2B, apTarget);
        xTravelTargetName.operator=(apTarget->GetString(Tile::eUser4));
        xTravelTargetPos.x = apTarget->GetValue(Tile::eUser1)->GetFloat();
        xTravelTargetPos.y = apTarget->GetValue(Tile::eUser2)->GetFloat();
        BSStringT<char> xstr;
        xstr.SPrintF("%s %s?", sTravelQuestion.uValue.str, xTravelTargetName.String());
        Interface::CreateMessageMenu(xstr.m_data, MapMenu::HandleTravelResult, 1, sYes.uValue.str, sNo.uValue.str, 0);
    }
    if (apTarget->GetParent() == this->pWorldMap && apTarget->GetFloat(Tile::eUser6) == 1.0f)
    {
        BSStringT<char> message;
        message.SPrintF("%s", sMapMarkerNotFound.uValue.str);
        Interface::ShowNotify(message.m_data, -1.0f, 0, 0);
    }
}

// GLOBAL PC1.2.1 0x00B39458 XB1.2.1 ? PC1.2 0x00B39458 PC1.1 0x00AF82B0 PC1.0 0x00ADF2D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sJournalTitleActive;
// GLOBAL PC1.2.1 0x00B39460 XB1.2.1 ? PC1.2 0x00B39460 PC1.1 0x00AF7938 PC1.0 0x00ADE7E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sJournalTitleCurrent;
// GLOBAL PC1.2.1 0x00B39468 XB1.2.1 ? PC1.2 0x00B39468 PC1.1 0x00AF8160 PC1.0 0x00ADF988 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sJournalTitleCompleted;
// GLOBAL PC1.2.1 0x00B39470 XB1.2.1 ? PC1.2 0x00B39470 PC1.1 0x00AF7E98 PC1.0 0x00ADF3C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sJournalTitleCompletedDetails;

// FUNCTION PC1.2.1 0x005B7360 XB1.2.1 0x8232B0A8 PC1.2 0x005B7170 PC1.1 0x005A9E40 PC1.0 0x005AA140 XB1.0 ?.
MapMenu::MapMenu()
{
    pBackground = 0;
    pLocalTab = 0;
    pWorldTab = 0;
    pActiveTab = 0;
    pLogTab = 0;
    pCompleteTab = 0;
    pScrollBar = 0;
    pScrollMarker = 0;
    pItemList = 0;
    pFocus = 0;
    pMapIt = 0;
    pBack = 0;
    pWorldMap = 0;
    pWorldFocus = 0;
    pLocalLayout = 0;
    pLocalMap = 0;
    pLocalIcons = 0;
    pWorldMapCursor = 0;
    pLocalMapCursor = 0;
    pWorldMapWindow = 0;
    pLastFocus = 0;
    bIsLocalMarker = 0;
    cDelayFocusHide = -1;
    iMouseDownX = 0.0f;
    iMouseDownY = 0.0f;
    pMapMarkerList = 0;
    pWorldSpace = 0;
    pWorldMapMarker = 0;
    pLastWorldFocus = 0;
    pWorldMapPlayerArrow = 0;
    pLocalMapPlayerArrow = 0;
    pTeleportDoorList = new BSSimpleList<TESObjectREFR*>;
}

// Places a local map icon for a world position when it lies on the local map around the player: reuses a free
// icon tile (or renders a new one from map_local_icon), names it after the marker and sets its traits.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B87D0 XB1.2.1 0x823302F0 PC1.2 0x005B85E0 PC1.1 0x005AA010 PC1.0 0x005AA310 XB1.0 ?.
Tile* MapMenu::AddIconToLocalMap(float afX, float afY, const char* apLabel, SInt32 aiType, bool abFastTravel, SInt32 aiDepthAdj,
                            bool abTarget, SInt32 aiAlpha, bool abThroughLoadDoor, bool abIsQuestMarker, bool abIsPlayerMarker)
{
    NiPoint3 xpos;
    xpos.x = afX;
    xpos.y = afY;
    xpos.z = 0.0f;
    pPlayer->GetParentCell()->AdjustCoordForNorthRotation(xpos, xpos, true);
    SInt32 isize = (uGridsToLoad.uValue.u - 1) >> 1;
    NiPoint3 xplayerloc = pPlayer->GetLocationOnReference();
    pPlayer->GetParentCell()->AdjustCoordForNorthRotation(xplayerloc, xplayerloc, true);
    SInt32 ipcellx;
    SInt32 ipcelly;
    SInt32 icellx;
    SInt32 icelly;
    if (pPlayer->GetInterior())
    {
        ipcellx = (FastFloatToInt(xplayerloc.x) - 0x800) >> 12;
        ipcelly = (FastFloatToInt(xplayerloc.y) - 0x800) >> 12;
        icellx = (FastFloatToInt(xpos.x) - 0x800) >> 12;
        icelly = (FastFloatToInt(xpos.y) - 0x800) >> 12;
    }
    else
    {
        ipcellx = FastFloatToInt(xplayerloc.x) >> 12;
        ipcelly = FastFloatToInt(xplayerloc.y) >> 12;
        icellx = FastFloatToInt(xpos.x) >> 12;
        icelly = FastFloatToInt(xpos.y) >> 12;
        TESObjectCELL* pCell = tes->GetGridCellCell(isize + 1, isize + 1);
        if (pCell)
        {
            icellx = pCell->GetDataX();
            icelly = pCell->GetDataY();
        }
    }
    if (icellx >= ipcellx - isize && icellx <= ipcellx + isize && icelly >= ipcelly - isize && icelly <= ipcelly + isize)
    {
        NiPoint3 kOrigin;
        if (pPlayer->GetInterior())
            kOrigin = NiPoint3((float)(((ipcellx - isize) << 12) + 0x800), (float)(((ipcelly - isize) << 12) + 0x800), 0.0f);
        else
            kOrigin = NiPoint3((float)((ipcellx - isize) << 12), (float)((ipcelly - isize) << 12), 0.0f);
        Tile* pnew = 0;
        for (NiTListItem<Tile*>* xelem_icon = pLocalIcons->xChildren.m_pkHead; xelem_icon; )
        {
            Tile* pitem = pLocalIcons->xChildren.GetNext(xelem_icon);
            if (pitem->GetFloat(Tile::eAlpha) == 0.0f)
            {
                pnew = pitem;
                break;
            }
        }
        if (!pnew)
        {
            pnew = RenderTemplate(this->pLocalIcons, "map_local_icon", 0);
            if (!pnew)
                return pnew;
        }
        NiNode* pmodel = pnew->GetModel();
        pnew->bManualUpdateTris = false;
        if (pmodel)
        {
            pmodel->SetRotate(NiMatrix3::IDENTITY);
            for (UInt32 i = 0; i < pmodel->GetChildCount(); i++)
            {
                NiTriShape* ptri = (NiTriShape*)NiObject::DynamicCast(&NiTriShape::ms_RTTI, pmodel->GetAt(i));
                if (ptri)
                    ptri->SetRotate(NiMatrix3::IDENTITY);
            }
        }
        NiPoint3 kDelta = xpos - kOrigin;
        float fDX = kDelta.x;
        float fDY = kDelta.y;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float fIconX = fDX / 4096.0f * 512.0f;
        float fIconY = (4096.0f - fDY) / 4096.0f * 512.0f + (float)(uGridsToLoad.uValue.u - 1) * 512.0f;
#else
        float fIconX = fDX / 4096.0 * 512.0;
        float fIconY = (4096.0 - fDY) / 4096.0 * 512.0 + (float)(uGridsToLoad.uValue.u - 1) * 512.0;
#endif
        char name[64];
        SInt32 i;
        for (i = 0; i < 63; i++)
        {
            if (!apLabel || !apLabel[i])
                break;
            if ((apLabel[i] >= '0' && apLabel[i] <= '9') || (apLabel[i] >= 'A' && apLabel[i] <= 'Z') || (apLabel[i] >= 'a' && apLabel[i] <= 'z'))
                name[i] = apLabel[i];
            else
                name[i] = '_';
        }
        name[i] = 0;
        pnew->SetName(name);
        pnew->Set(Tile::eUser0, 2.0f);
        pnew->Set(Tile::eUser1, fIconX);
        pnew->Set(Tile::eUser2, fIconY);
        pnew->Set(Tile::eUser4, apLabel);
        pnew->Set(Tile::eUser5, (float)aiType);
        pnew->Set(Tile::eUser6, (float)((abFastTravel != 0) + 1));
        pnew->Set(Tile::eUser7, (float)aiDepthAdj);
        pnew->Set(Tile::eUser8, (float)((abTarget != 0) + 1));
        pnew->Set(Tile::eAlpha, (float)aiAlpha);
        pnew->Set(Tile::eUser10, (float)((abThroughLoadDoor != 0) + 1));
        pnew->Set(Tile::eUser11, (float)((abIsQuestMarker != 0) + 1));
        pnew->Set(Tile::eUser12, (float)((abIsPlayerMarker != 0) + 1));
        return pnew;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B8D00 XB1.2.1 0x823312F8 PC1.2 0x005B8B10 PC1.1 0x005AA520 PC1.0 0x005AA820 XB1.0 ?.
Tile* MapMenu::InsertItem(const char* apName, SInt32 aiID)
{
    char pname[256];
    Tile* pnew = RenderTemplate(pItemList, "item_template", 0);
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
    }
    pnew->Set(Tile::eID, (float)aiID);
    return pnew;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B7180 XB1.2.1 0x82333B18 PC1.2 0x005B6F90 PC1.1 0x005A8680 PC1.0 0x005A8980 XB1.0 ?.
void MapMenu::CreatePlayerMarker(float* apX, float* apY)
{
    SInt32 iHalf = (uGridsToLoad.uValue.u - 1) >> 1;
    NiPoint3 kPos = pPlayer->GetLocationOnReference();
    pPlayer->GetParentCell()->AdjustCoordForNorthRotation(kPos, kPos, true);
    SInt32 iX;
    SInt32 iY;
    if (pPlayer->GetInterior())
    {
        iX = (FastFloatToInt(kPos.x) - 0x800) >> 12;
        iY = (FastFloatToInt(kPos.y) - 0x800) >> 12;
    }
    else
    {
        iX = FastFloatToInt(kPos.x) >> 12;
        iY = FastFloatToInt(kPos.y) >> 12;
    }
    NiPoint3 kOrigin;
    if (pPlayer->GetInterior())
        kOrigin = NiPoint3((float)(((iX - iHalf) << 12) + 0x800), (float)(((iY - iHalf) << 12) + 0x800), 0.0f);
    else
        kOrigin = NiPoint3((float)((iX - iHalf) << 12), (float)((iY - iHalf) << 12), 0.0f);
    NiPoint3 kOffset = NiPoint3::ZERO;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    kOffset.x = *apX * 4096.0 / 512.0f;
    kOffset.y = 4096.0 - (float)(*apY - (float)(uGridsToLoad.uValue.u - 1) * 512.0f) / 512.0f * 4096.0;
#else
    // 1.2 change: the marker offset was computed in float, not double.
    kOffset.x = (float)(*apX * 4096.0f) / 512.0f;
    kOffset.y = 4096.0f - (float)((*apY - (float)(uGridsToLoad.uValue.u - 1) * 512.0f) / 512.0f) * 4096.0f;
#endif
    NiPoint3 kWorld = kOffset + kOrigin;
    pPlayer->GetParentCell()->AdjustCoordForNorthRotation(kWorld, kWorld, false);
    *apX = kWorld.x;
    *apY = kWorld.y;
}

// Sets the map title from the page (or the player's location) and the current date and time.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B8FC0 XB1.2.1 0x82331F10 PC1.2 0x005B8DD0 PC1.1 0x005AA5D0 PC1.0 0x005AA8D0 XB1.0 ?.
void MapMenu::UpdatePlaceAndTime(SInt32 aiPage)
{
    BSStringT<char> xlocation;
    if (aiPage == 0x34)
        xlocation.Set(sJournalTitleCompleted.uValue.str, 0);
    else if (aiPage == 0x33)
        xlocation.Set(sJournalTitleCurrent.uValue.str, 0);
    else if (aiPage == 0x36)
        xlocation.Set(sJournalTitleActive.uValue.str, 0);
    else if (aiPage == 0x35)
        xlocation.Set(sJournalTitleCompletedDetails.uValue.str, 0);
    else
        pPlayer->GetMapNameForLocation(xlocation);
    if (!xlocation.m_data || !xlocation.Length())
        xlocation.Set("Tamriel", 0);
    pMenu->Set(Tile::eUser1, xlocation.m_data);
    float time = appCalendar.GetHour();
    SInt32 hour = (SInt32)time;
    SInt32 minute = (SInt32)((time - hour) * 60.0f);
    if (hour < 1)
        hour = 12;
    else if (hour > 12)
        hour -= 12;
    BSStringT<char> xdate(NULL);
    const double kfNoon = 12.0;
    const char* pAmPm;
    if (minute < 10)
    {
        pAmPm = (time >= kfNoon) ? "pm" : "am";
        xdate.SPrintF("%s %i:0%i %s", appCalendar.GetDateString().String(), hour, minute, pAmPm);
    }
    else
    {
        pAmPm = (time >= kfNoon) ? "pm" : "am";
        xdate.SPrintF("%s %i:%i %s", appCalendar.GetDateString().String(), hour, minute, pAmPm);
    }
    this->pMenu->Set(Tile::eUser2, xdate.m_data);
}

// GLOBAL PC1.2.1 0x00B06A2C XB1.2.1 0x82A704CC PC1.2 0x00B06A2C PC1.1 0x00AEF1F0 PC1.0 0x00AD84C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> uGridsToLoad;
// GLOBAL PC1.2.1 0x00B02020 XB1.2.1 ? PC1.2 0x00B02020 PC1.1 0x00AC3EC0 PC1.0 0x00AAE940 XB1.0 ?. Name src: inferred
extern MemoryHeap g_formHeap;

// GLOBAL PC1.2.1 0x00B1437C XB1.2.1 ? PC1.2 0x00B1437C PC1.1 0x00AD4DC4 PC1.0 0x00ABF7D4 XB1.0 ?. Name src: OR PDB
bool MapMenu::bFogOfWarEnabled = true;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline int AtLeastOne(int page) { return page < 1 ? 1 : page; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BB6C0 XB1.2.1 0x8232B2E8 PC1.2 0x005BB4D0 PC1.1 0x005ACA60 PC1.0 0x005ACD70 XB1.0 ?.
Tile* MapMenu::Create()
{
    Tile* old = (Tile*)Tile::GetMenuByClass(Interface::eMapMenu);
    if (old)
        delete old;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float depth = Tile::GetMaximumDepth();
    Tile* tile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\Main\\map_menu.xml");
    Menu* base = tile->GetMenu();
    Menu::RemoveFromXMLArchive(XENON_DATA_ROOT "Data\\Menus\\Main\\map_menu.xml", base);
    if (!base)
        return 0;
    if (base->GetClass() == 0x3FF)
    {
        base->SetMenuTile(dynamic_cast<TileMenu*>(tile));
        MapMenu* menu = dynamic_cast<MapMenu*>(base);
        if (!menu->IsWellFormedMenu())
        {
            Warning("Map Menu Creation Failed... Are your menu and art resources up to date?");
            return 0;
        }
        if (tile->GetFloat(Tile::eStackingType) == 6006.0f || tile->GetFloat(Tile::eStackingType) == 102.0f)
            tile->Set(Tile::eDepth, depth);
        menu->pScrollBar->Set(Tile::eUser5, 0.0f);
        menu->UpdatePlaceAndTime(0);
        base->PrepForVisibility(1);
        tile->UpdateChildren(0);
        char cPage = InterfaceManager::Instance(false, true)->GetMapPageNumber();
        if (cPage == -1)
            cPage = (char)menu->pBackground->GetFloat(Tile::eUser0);
        if (cPage <= 5) cPage = (char)AtLeastOne(cPage);
        else cPage = 5;
        menu->SwitchTabs(cPage, 0);
        return tile;
    }
    if (base->GetMenuTile())
        delete base;
    return 0;
}

// Rebuilds the local map page: renders the local map, places the seen map markers, the doors, the quest targets,
// the player's own marker and the player arrow (turned to the player's heading), and with abCenter scrolls the map
// to the arrow.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BA4D0 XB1.2.1 0x8232F838 PC1.2 0x005BA2E0 PC1.1 0x005AB960 PC1.0 0x005ABC70 XB1.0 ?.
void MapMenu::UpdateLocalMap(bool abRecenter)
{
    Tile* pMenuTile = (Tile*)Tile::GetMenuByClass(Interface::eMapMenu);
    if (!pMenuTile)
        return;
    MapMenu* pme = (MapMenu*)pMenuTile->GetMenu();
    if (!pMenuTile->IsVisible() && pme->xFadeState != Menu::FADING_IN && pme->xFadeState != Menu::FADE_SHOWN)
        return;
    pme->UpdatePlaceAndTime(0);
    if (!pPlayer->GetParentCell())
        return;
    Tile* pWorldMap = pme->pWorldMap;
    pWorldMap->Set(Tile::eVisible, 1.0f);
    Tile* pLocalLayout = pme->pLocalLayout;
    pLocalLayout->Set(Tile::eVisible, 2.0f);
    NiNode* pmap = pme->CreateLocalMap();
    if (pmap)
    {
        Tile* pMapTile = pme->pLocalMap;
        pMapTile->Set(Tile::eVisible, 1.0f);
        Tile* pMap2 = pme->pLocalMap;
        pMap2->Set(Tile::eVisible, 2.0f);
        for (NiTListItem<Tile*>* pNode = pme->pLocalIcons->xChildren.m_pkHead; pNode;)
        {
            Tile* ptile = pme->pLocalIcons->xChildren.GetNext(pNode);
            if (ptile)
                delete ptile;
        }
        pme->pLocalIcons->xChildren.RemoveAll();
        TESWorldSpace* pworld = pPlayer->GetWorldSpace();
        NiPoint3 xwordpos = NiPoint3::ZERO;
        if (!pworld)
            pworld = pDataHandler->FindEntryPoint(pPlayer->GetParentCell(), xwordpos, 0);
        if (pme->pMapMarkerList)
        {
            pme->pMapMarkerList->RemoveAll();
            delete pme->pMapMarkerList;
        }
        pme->pMapMarkerList = 0;
        if (pworld)
            pme->pMapMarkerList = (BSSimpleList<TESObjectREFR*>*)pworld->BuildMapMarkerList();
        for (BSSimpleList<TESObjectREFR*>* xelem = (BSSimpleList<TESObjectREFR*>*)pme->pMapMarkerList; xelem;)
        {
            TESObjectREFR* pitem = xelem->m_item;
            if (!pitem)
                break;
            xelem = xelem->m_pkNext;
            if (!pitem->GetMapMarkerData()->GetVisible())
                continue;
            if (pitem->GetDisabled())
                continue;
            NiPoint3 pos = pitem->GetLocationOnReference();
            NiPoint3 intpos;
            pPlayer->GetParentCell()->AdjustCoordForNorthRotation(pos, intpos, true);
            SInt32 ialpha = TESObjectCELL::GetSeenValue(intpos) * 0.25f * 255.0f;
            if (ialpha > 0 && !pitem->GetMapMarkerData()->GetTravelLoc())
                pme->AddIconToLocalMap(pos.x, pos.y, ((TESModel*)pitem->GetMapMarkerData())->TESModel::GetModel(),
                    pitem->GetMapMarkerData()->GetMarkerType(), pitem->GetMapMarkerData()->GetTravelLoc(), 1, 1, ialpha,
                    0, 0, 0);
        }
        BSStringT<char> strDest;
        for (BSSimpleList<TESObjectREFR*>* xelem = (BSSimpleList<TESObjectREFR*>*)pme->pTeleportDoorList; xelem;)
        {
            TESObjectREFR* pitem = xelem->m_item;
            if (!pitem)
                break;
            xelem = xelem->m_pkNext;
            TESObjectDOOR* pdoor = 0;
            if (pitem->GetObjectReference()->GetFormType() == DOOR_ID)
                pdoor = (TESObjectDOOR*)pitem->GetObjectReference();
            if (pitem->GetDestroyed() || !pdoor || pdoor->IsHidden())
                continue;
            NiPoint3 pos = pitem->GetLocationOnReference();
            NiPoint3 intpos;
            pPlayer->GetParentCell()->AdjustCoordForNorthRotation(pos, intpos, true);
            SInt32 ialpha = TESObjectCELL::GetSeenValue(intpos) * 0.25f * 255.0f;
            if (ialpha <= 0)
                continue;
            DoorTeleportData* ptel = pitem->GetTeleport();
            if (ptel)
                ptel->GetTeleportCellMapName(strDest);
            else
                strDest.Set(TESFullName::GetFullName(pitem->GetObjectReference()), 0);
            pme->AddIconToLocalMap(pos.x, pos.y, strDest.m_data, 0xC, 0, 1, 1, ialpha, 0, 0, 0);
        }
        pme->pTeleportDoorList->RemoveAll();
        pme->pQuestList = pPlayer->GetCurrentTargetList();
        for (BSSimpleList<TESQuestTarget*>* xelem = pme->pQuestList; xelem;)
        {
            TESQuestTarget* ptarget = xelem->m_item;
            if (!ptarget)
                break;
            xelem = xelem->m_pkNext;
            TESObjectREFR* pitem = ptarget->GetClosestLoadDoor();
            bool isthroughloaddoor = true;
            if (!pitem)
            {
                pitem = ptarget->GetReference(true);
                isthroughloaddoor = false;
                if (!pitem)
                    continue;
            }
            NiPoint3 pos = pitem->GetLocationOnReference();
            pme->AddIconToLocalMap(pos.x, pos.y, 0, 0x63, 1, 2, 0, 0xFF, isthroughloaddoor, 1, 0);
        }
        {
            NiPoint3 pos = pPlayer->GetPlayerWorldMapMarkerLoc();
            if (pos != NiPoint3::ZERO)
            {
                TESForm* pSpace = pPlayer->GetPlayerWorldMapMarkerSpace();
                if (pSpace == pPlayer->GetSpace())
                    pme->AddIconToLocalMap(pos.x, pos.y, "local_set", 0x63, 0, 3, 0, 0xFF, 0, 0, 1);
                pPlayer = pPlayer;
            }
        }
        NiPoint3 pos = pPlayer->GetLocationOnReference();
        Tile* parrow = pme->AddIconToLocalMap(pos.x, pos.y, "local_player", 0x62, 0, 4, 0, 0xFF, 0, 0, 0);
        if (parrow)
        {
            pme->pLocalMapPlayerArrow = parrow;
            parrow->UpdateTile();
        }
        else
            pme->pLocalMapPlayerArrow = 0;
        Tile* pPlayerTile = (Tile*)pme->pLocalMapPlayerArrow;
        NiNode* pmodel;
        if (pPlayerTile && (pmodel = pPlayerTile->GetModel()) != 0)
        {
            float fangle = pPlayer->GetHeading() + pPlayer->GetParentCell()->GetNorthRotation();
            NiMatrix3 mrot;
            mrot.MakeYRotation(-fangle);
            float fcenterx = pPlayerTile->GetFloat(Tile::eWidth) * 0.5f;
            float fcentery = pPlayerTile->GetFloat(Tile::eHeight) * 0.5f;
            pPlayerTile->bManualUpdateTris = true;
            for (UInt32 a = 0; a < pmodel->m_kChildren.GetEffectiveSize(); a++)
            {
                NiTriShape* ptri = NiDynamicCast(NiTriShape, pmodel->GetAt(a));
                if (ptri)
                {
                    NiPoint3 kPivot;
                    kPivot.x = fcenterx;
                    kPivot.y = 0.0f;
                    kPivot.z = -fcentery;
                    ptri->SetRotateAboutCenter(mrot, kPivot, NiPoint3::ZERO);
                }
            }
            if (parrow && parrow->GetModel())
                parrow->GetModel()->Update(0.0f, true);
        }
        if (parrow && abRecenter)
        {
            SInt32 iw = pme->pLocalMap->GetFloat(Tile::eUser0);
            SInt32 ih = pme->pLocalMap->GetFloat(Tile::eUser1);
            float fX = (float)iw - parrow->GetFloat(Tile::eX);
            float fY = (float)ih - parrow->GetFloat(Tile::eY);
            pme->SetMapPosition(fX, fY, false);
            Tile* pCursor0 = pme->pLocalMapCursor;
            pCursor0->Set(Tile::eUser0, iw / 2);
            Tile* pCursor = pme->pLocalMapCursor;
            pCursor->Set(Tile::eUser1, ih / 2);
        }
    }
    else
        pme->pLocalMap->Set(Tile::eVisible, 1.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BACB0 XB1.2.1 0x82330A30 PC1.2 0x005BAAC0 PC1.1 0x005AC0A0 PC1.0 0x005AC3B0 XB1.0 ?.
void MapMenu::UpdateLog(TESQuest* apQuest)
{
    if (pSaveLoadGame->GetLoading())
        return;
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eMapMenu);
    if (!ptile)
        return;
    MapMenu* pme = (MapMenu*)ptile->GetMenu();
    TESQuest* pActive = pPlayer->GetActiveQuest();
    if (pActive && pActive->GetCompleted())
        pPlayer->SetActiveQuest(0);
    SInt32 itype = (SInt32)pme->pBackground->GetFloat(Tile::eUser0);
    UInt32 iid = 0x34;
    if (itype == 4)
        iid = 0x33;
    else if (itype == 3)
    {
        apQuest = pPlayer->GetActiveQuest();
        iid = 0x36;
    }
    else if (apQuest)
        iid = 0x35;
    pme->UpdatePlaceAndTime(iid);
    pme->pLocalLayout->Set(Tile::eVisible, 1);
    pme->pWorldMap->Set(Tile::eVisible, 1);
#ifdef XENON // building the log reads quest text from the DVD
    XFileCachePause kPause;
#endif
    if (!pPlayer)
        return;
    pme->pLastFocus = 0;
    pme->pFocus->Set(Tile::eVisible, 1);
    for (NiTListItem<Tile*>* pNode = pme->pItemList->xChildren.m_pkHead; pNode; )
    {
        Tile*& pelem = pNode->m_element;
        pNode = pNode->m_pkNext;
        if (pelem)
            delete pelem;
    }
    pme->pItemList->xChildren.RemoveAll();
    if (!pPlayer->GetActiveQuest() && iid == 0x36)
        return;
    BSSimpleList<TESQuestStageItem*> OwningQuestLog;
    TESQuest::GetQuestLog(&OwningQuestLog, apQuest, itype == 5, true);
    SInt32 LoopIndex = 0;
    SInt32 iposy = 0;
    for (BSSimpleList<TESQuestStageItem*>* pNode = &OwningQuestLog; pNode && pNode->m_item; )
    {
        TESQuestStageItem* pitem = pNode->m_item;
        Date* plog_date = pitem->GetLogDate();
        pNode = pNode->m_pkNext;
        TESQuest* powner = pitem->GetOwner();
        BSStringT<char> xstr("");
        xstr.SPrintF("%s_%i", pitem->GetOwner()->TESFullName::GetFullName(), LoopIndex);
        Tile* pnew = pme->InsertItem(xstr.m_data, iid);
        char pname[0x100];
        BSStringT<char> xname(pitem->GetOwner()->TESFullName::GetFullName());
        if (xname.m_data)
        {
            for (UInt32 a = 0; a < 0x100; a++)
            {
                pname[a] = xname[a];
                if (pname[a] == ' ')
                    pname[a] = '_';
                if (!pname[a])
                    break;
            }
            pname[0xFF] = 0;
        }
        else
            pname[0] = 0;
        pnew->SetName(pname);
        pnew->Set(Tile::eListIndex, LoopIndex);
        LoopIndex++;
        pnew->Set(Tile::eUser1, pitem->GetOwner()->TESFullName::GetFullName());
        pnew->Set(Tile::eUser2, plog_date->GetDateString().String());
        pnew->Set(Tile::eUser3, pitem->GetLogEntry(powner));
        char acIcon[MAX_PATH];
        sprintf(acIcon, "%s", powner->TESIcon::GetTextureName());
        char pfile[MAX_PATH];
        pfile[0] = 0;
        if (acIcon[0])
            sprintf(pfile, "%s\\%s", "Icons", acIcon);
        pnew->Set(Tile::eUser4, pfile);
        pnew->Set(Tile::eUser5, iposy);
        pnew->Set(Tile::eUser6, (pPlayer->GetActiveQuest() == powner) + 1);
        pnew->UpdateChildren(0);
        iposy = (SInt32)(pnew->GetFloat(Tile::eHeight) + iposy);
    }
    pme->pItemList->Set(Tile::eHeight, iposy);
    pme->pItemList->Set(Tile::eUser0, LoopIndex - 2);
    pme->pScrollMarker->Set(Tile::eUser9, -9999999);
    pme->pScrollMarker->Set(Tile::eUser9, 0);
    OwningQuestLog.RemoveAll();
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BB210 XB1.2.1 0x823313D8 PC1.2 0x005BB020 PC1.1 0x005AC5E0 PC1.0 0x005AC8F0 XB1.0 ?.
void MapMenu::SwitchTabs(SInt32 aiID, Tile* apTarget)
{
    pFocus->Set(Tile::eVisible, 1.0f);
    pBackground->Set(Tile::eUser0, (float)aiID);
    InterfaceManager::Instance(false, true)->cMapPageNumber = (char)aiID;
    pWorldFocus->Set(Tile::eVisible, 1.0f);
    this->pWorldFocus->Set(Tile::eString, " ");
    if (pLastWorldFocus)
        this->pLastWorldFocus->Set(Tile::eUser7, 0.0f);
    pLastWorldFocus = 0;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (aiID == 4)
    {
        UpdateLog(0);
        pMapIt->Set(Tile::eVisible, 1.0f);
        pBack->Set(Tile::eVisible, 1.0f);
    }
    else if (aiID == 5)
#else
    bool bLog = aiID == 4 || aiID == 5;
    if (bLog)
#endif
    {
        UpdateLog(0);
        pMapIt->Set(Tile::eVisible, 1.0f);
        pBack->Set(Tile::eVisible, 1.0f);
    }
    else if (aiID == 3)
    {
        UpdateLog(0);
        this->pMapIt->Set(Tile::eVisible, (float)(pPlayer->GetCurrentTargetList() ? 2 : 1));
        this->pBack->Set(Tile::eVisible, 1.0f);
    }
    else if (aiID == 2)
        UpdateWorldMap();
    else if (aiID == 1)
        UpdateLocalMap(1);
    pScrollMarker->Set(Tile::eUser9, -9999999.0f);
    pScrollMarker->Set(Tile::eUser9, 0.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BB350 XB1.2.1 0x82331AF8 PC1.2 0x005BB160 PC1.1 0x005AC710 PC1.0 0x005ACA20 XB1.0 ?.
void MapMenu::MarkerSetFunc()
{
    Tile* pMenuTile = (Tile*)Tile::GetMenuByClass(Interface::eMapMenu);
    if (!pMenuTile)
        return;
    MapMenu* pMenu = (MapMenu*)pMenuTile->GetMenu();
    SInt32 iButton = (SInt8)Interface::GetMessageMenuResult();
    if (iButton == 1)
    {
        if (!pMenu->bIsLocalMarker)
        {
            NiPoint3 kPos = NiPoint3::ZERO;
            kPos.x = pMenu->fMarkerX;
            kPos.y = pMenu->fMarkerY;
            kPos.x = (pMenu->iWorldMapXMax - pMenu->iWorldMapXMin) * (kPos.x / (float)pMenu->iWorldMapWidth) + pMenu->iWorldMapXMin;
            double dY = -(kPos.y / (float)pMenu->iWorldMapHeight - 1.0f);
            kPos.y = -(dY * (float)(pMenu->iWorldMapYMin - pMenu->iWorldMapYMax) - (float)pMenu->iWorldMapYMin);
            pPlayer->SetPlayerWorldMapMarkerLoc(kPos);
            pPlayer->SetPlayerWorldMapMarkerSpace((TESForm*)pMenu->pWorldSpace);
            pPlayer->CalcPlayerWorldMapMarkerDoor();
            kPos.x = (float)pMenu->iWorldMapWidth * ((kPos.x - pMenu->iWorldMapXMin) / (pMenu->iWorldMapXMax - pMenu->iWorldMapXMin));
            kPos.y = (1.0 - (pMenu->iWorldMapYMin - kPos.y) / (pMenu->iWorldMapYMin - pMenu->iWorldMapYMax)) * (double)pMenu->iWorldMapHeight;
            ((Tile*)pMenu->pWorldMapMarker)->Set(Tile::eUser1, kPos.x);
            ((Tile*)pMenu->pWorldMapMarker)->Set(Tile::eUser2, kPos.y);
            ((Tile*)pMenu->pWorldMapMarker)->Set(Tile::eAlpha, 255.0f);
            ((Tile*)pMenu->pWorldMapMarker)->Set(Tile::eUser8, 2.0f);
        }
        else
        {
            TESForm* pSpace;
            if (pPlayer->GetInterior())
                pSpace = (TESForm*)pPlayer->GetParentCell();
            else
                pSpace = (TESForm*)pPlayer->GetWorldSpace();
            NiPoint3 kPos = NiPoint3::ZERO;
            kPos.x = pMenu->fMarkerX;
            kPos.y = pMenu->fMarkerY;
            pMenu->CreatePlayerMarker(&kPos.x, &kPos.y);
            pPlayer->SetPlayerWorldMapMarkerLoc(kPos);
            pPlayer->SetPlayerWorldMapMarkerSpace(pSpace);
            pPlayer->CalcPlayerWorldMapMarkerDoor();
            UpdateLocalMap(0);
        }
        pMenu->pMenu->UpdateChildren(0);
    }
    else if (iButton == 3)
    {
        pPlayer->SetPlayerWorldMapMarkerLoc(NiPoint3::ZERO);
        pPlayer->SetPlayerWorldMapMarkerSpace(0);
        pPlayer->CalcPlayerWorldMapMarkerDoor();
        if (pMenu->pWorldMapMarker)
        {
            ((Tile*)pMenu->pWorldMapMarker)->Set(Tile::eAlpha, 0.0f);
            ((Tile*)pMenu->pWorldMapMarker)->Set(Tile::eUser8, 1.0f);
        }
        if (pMenu->bIsLocalMarker)
            UpdateLocalMap(0);
    }
}

// Builds the local map: one 17x17 grid of map tiles per loaded grid square around the player (or the interior
// cells), textured by each cell's rendered map texture and shaded by the land height when asked, with an optional
// paper layer drawn under it. The water and the loaded cells' marked parts are hidden while it is built and the
// water colour is set to the distant LOD default. Returns the node the tiles are attached to.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B7550 XB1.2.1 0x823321E8 PC1.2 0x005B7360 PC1.1 0x005A8D20 PC1.0 0x005A9020 XB1.0 ?.
NiNode* MapMenu::CreateLocalMap()
{
    pTeleportDoorList->RemoveAll();
    NiNode* pnode = pLocalMap->GetModel();
    if (!pnode)
        return 0;
    SetDeviceThreadMode(3);
    for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
    {
        NiAVObject* pChild = pnode->GetAt(i);
        if (pChild)
            NiPointer<NiAVObject> pobj = pnode->DetachChild(pChild);
    }
    SetDeviceThreadMode(2);
    NiPoint3 playerloc = pPlayer->GetLocationOnReference();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    playerloc.z = playerloc.z + 10.0f;
#else
    playerloc.z = playerloc.z + 10.0;
#endif
    SInt32 imapsize = uGridsToLoad.uValue.i;
    SInt32 iTiles = imapsize * imapsize;
    SInt32 iMapExtent = imapsize << 9;
    bool bPaper = g_bUseLocalMapShader && BSShaderManager::bImageSpaceEffects && BSShaderManager::eShaderLevel >= 2;
    bool bfirst_local_door_pass = true;
    float fpossize = ((SeenData*)0)->GetSeenPosSize();
    if (bPaper)
    {
        MapShader::spMapBackgroundTexture = BSShaderManager::GetTexture("Data\\Textures\\Menus\\Map\\local\\MapPaper01.dds", 1, 0);
    }
    NiColorA oldSunColor = WaterShader::pSunColor;
    WaterShader::pSunColor = NiColorA::BLACK;
    bool boldReflection = WaterShader::bNoReflections;
    WaterShader::bNoReflections = true;
    bool bwaterCulled = true;
    if (NiNode* plandnode = TESWaterSystem::GetWaterLODRoot())
    {
        bwaterCulled = plandnode->m_uFlags & 1;
        plandnode->m_uFlags |= 1;
    }
    NiNode* plandlod = Main::LandLODNode();
    bool blandCulled = plandlod->m_uFlags & 1;
    if (!blandCulled)
        plandlod->m_uFlags |= 1;
    UInt8* pHidden = 0;
    if (!tes->GetInterior())
    {
        // Hide the marked parts of the loaded cells, remembering which ones were shown.
        pHidden = (UInt8*)g_formHeap.AllocateMemory(iTiles * 4, 1);
        UInt32 uiPart = 0;
        for (SInt32 x = 0; x < imapsize; x++)
        {
            for (SInt32 y = 0; y < imapsize; y++)
            {
                GridCell* pgc = tes->GetGridCell(x, y);
                if (!pgc || !pgc->pCell)
                    continue;
                for (SInt32 j = 0; j < 4; j++)
                {
                    NiAVObject* pPart = pgc->pCell->QuadNodeChild(j, TESObjectCELL::QNC_LAND);
                    if (pPart && pPart->GetAppCulled())
                    {
                        pPart->SetAppCulled(false);
                        pHidden[uiPart] = 1;
                    }
                    else
                        pHidden[uiPart] = 0;
                    uiPart++;
                }
            }
        }
    }
    for (SInt32 iTile = 0; iTile < iTiles; iTile++)
    {
        NiPoint3 kNormal;
        kNormal.x = 0.0f;
        kNormal.y = 1.0f;
        kNormal.z = 0.0f;
        NiPoint3 kVertex;
        kVertex.y = 0.0f;
        double dSeenSize = fpossize;
        float fMapExtent = (float)iMapExtent;
        float fTileHeight = -0.0080000004f;
        SInt32 iColumn = iTile % uGridsToLoad.uValue.u;
        SInt32 iRow = iTile / uGridsToLoad.uValue.u;
        NiPointer<NiTexture> spmaptex;
        NiPoint3 kOrigin = NiPoint3::ZERO;
        if (pPlayer->GetInterior())
        {
            if (TESObjectCELL* pCell = pPlayer->GetParentCell())
            {
                NiPoint3 playerintloc;
                pCell->AdjustCoordForNorthRotation(playerloc, playerintloc, true);
                SInt32 icellx = ((FastFloatToInt(playerintloc.x) - 0x800) >> 12) - (imapsize >> 1) + iColumn;
                SInt32 icelly = ((FastFloatToInt(playerintloc.y) - 0x800) >> 12) - (imapsize >> 1) + iRow;
                kOrigin = NiPoint3((float)((icellx << 12) + 0x800), (float)((icelly << 12) + 0x800), 0.0f);
                pCell->GetIntSeenSection(icellx, icelly, false);
                spmaptex = pCell->GetInteriorLocalMapTexture(icellx, icelly);
                if (bfirst_local_door_pass)
                {
                    pCell->BuildLocalMapDoorList((BSSimpleList<TESObjectREFR*>*)this->pTeleportDoorList);
                    bfirst_local_door_pass = false;
                }
            }
        }
        else
        {
            TESWorldSpace* pworld = pPlayer->GetWorldSpace();
            SInt32 icellx = (FastFloatToInt(playerloc.x) >> 12) - (imapsize >> 1) + iColumn;
            SInt32 icelly = (FastFloatToInt(playerloc.y) >> 12) - (imapsize >> 1) + iRow;
            kOrigin = NiPoint3((float)(icellx << 12), (float)(icelly << 12), 0.0f);
            if (pworld)
            {
                if (TESObjectCELL* pCell = pworld->GetCellFromCellCoord(icellx, icelly))
                {
                    pCell->GetSeenData();
                    spmaptex = pCell->GetExteriorLocalMapTexture();
                    pCell->BuildLocalMapDoorList((BSSimpleList<TESObjectREFR*>*)this->pTeleportDoorList);
                }
            }
        }
        UInt32 uiVertices = 0x121;
        UInt32 uiIndices = 0x600;
        NiPoint3* pverts = new NiPoint3[uiVertices];
        NiPoint3* pnorm = new NiPoint3[uiVertices];
        NiPoint2* ptex = new NiPoint2[uiVertices];
        NiColorA* pColors = new NiColorA[uiVertices];
        UInt16* ptrilist = new UInt16[uiIndices];
        NiPoint3* pPaperVertices = 0;
        NiPoint3* pPaperNormals = 0;
        NiPoint2* pPaperTexCoords = 0;
        UInt16* pPaperTriangles = 0;
        if (bPaper)
        {
            pPaperVertices = new NiPoint3[uiVertices];
            pPaperNormals = new NiPoint3[uiVertices];
            pPaperTexCoords = new NiPoint2[uiVertices];
            pPaperTriangles = new UInt16[uiIndices];
        }
        NiPoint3* pVertex = pverts;
        for (SInt32 iZ = 0; iZ < 0x220; iZ += 0x20)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            kVertex.z = (float)(iZ - 256.0f);
#else
            kVertex.z = (float)(iZ - 256.0);
#endif
            for (SInt32 ix = 0; ix < 0x220; ix += 0x20)
            {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                kVertex.x = (float)(ix - 256.0f);
#else
                kVertex.x = (float)(ix - 256.0);
#endif
                *pVertex = kVertex;
                pVertex++;
            }
        }
        if (bPaper)
            NiMemcpy(pPaperVertices, pverts, 0xD8C);
        float fHeightZ = (float)(kOrigin.z + 0.0);
        for (SInt32 iV = 0; iV < 0x11; iV++)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fV = (float)(1.0f - iV / 17.0f);
#else
            float fV = (float)(1.0 - iV / 17.0);
#endif
            float fOffsetY = (float)(iV * dSeenSize);
            NiPoint3* pNormal = &pnorm[iV * 0x11];
            NiPoint2* pTexCoord = &ptex[iV * 0x11];
            NiColorA* pcolor = &pColors[iV * 0x11];
            for (SInt32 iU = 0; iU < 0x11; iU++)
            {
                float fU = (float)iU;
                *pNormal = kNormal;
                pTexCoord->y = fV;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                pTexCoord->x = (float)(fU / 17.0f);
#else
                pTexCoord->x = (float)(fU / 17.0);
#endif
                dSeenSize = fpossize;
                NiPoint3 worldcoord;
                worldcoord.x = (float)(fU * dSeenSize);
                worldcoord.y = fOffsetY;
                worldcoord.x = worldcoord.x + kOrigin.x;
                worldcoord.y = kOrigin.y + worldcoord.y;
                worldcoord.z = fHeightZ;
                float fseenval = 4.0f;
                if (MapMenu::bFogOfWarEnabled)
                    fseenval = (float)TESObjectCELL::GetSeenValue(worldcoord);
                if (bPaper)
                {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    *pcolor = NiColorA(1.0f, 1.0f, 1.0f, (float)(fseenval * 0.25f));
#else
                    *pcolor = NiColorA(1.0f, 1.0f, 1.0f, (float)(fseenval * 0.25));
#endif
                }
                else
                {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    fseenval = (float)(fseenval * 0.25f);
#else
                    fseenval = (float)(fseenval * 0.25);
#endif
                    *pcolor = NiColorA(fseenval, fseenval, fseenval, 1.0f);
                }
                pNormal++;
                pTexCoord++;
                pcolor++;
            }
        }
        if (bPaper)
        {
            NiMemcpy(pPaperNormals, pnorm, 0xD8C);
            NiMemcpy(pPaperTexCoords, ptex, 0x908);
        }
        // Two triangles per quad, the diagonal alternating like a checkerboard.
        UInt32 index = 0;
        for (SInt32 iV = 0; iV < 0x10; iV++)
        {
            SInt32 iRowParity = iV % 2;
            UInt16 usRow = (UInt16)(iV * 0x11);
            UInt16 usNextRow = (UInt16)((iV + 1) * 0x11);
            for (SInt32 iU = 0; iU < 0x10; iU++)
            {
                if (iU % 2 != iRowParity)
                {
                    ptrilist[index++] = usNextRow + (UInt16)iU;
                    ptrilist[index++] = (UInt16)iU + usRow;
                    ptrilist[index++] = (UInt16)iU + usRow + 1;
                    ptrilist[index++] = (UInt16)iU + usRow + 1;
                    ptrilist[index++] = usNextRow + (UInt16)iU + 1;
                    ptrilist[index++] = usNextRow + (UInt16)iU;
                }
                else
                {
                    UInt16 usCorner = usNextRow + (UInt16)iU + 1;
                    ptrilist[index++] = usCorner;
                    ptrilist[index++] = usNextRow + (UInt16)iU;
                    ptrilist[index++] = (UInt16)iU + usRow;
                    ptrilist[index++] = (UInt16)iU + usRow;
                    ptrilist[index++] = (UInt16)iU + usRow + 1;
                    ptrilist[index++] = usCorner;
                }
            }
        }
        if (bPaper)
        {
            NiMemcpy(pPaperTriangles, ptrilist, 0xC00);
            BSScissorTriShape* pPaperShape = new BSScissorTriShape(0x121, pPaperVertices, pPaperNormals, 0,
                pPaperTexCoords, 1, NiGeometryData::NBT_METHOD_NONE, 0x200, pPaperTriangles, 0, 0, (SInt32)InterfaceManager::GetScreenWidth(), (SInt32)InterfaceManager::GetScreenHeight());
            NiTexturingProperty* pPaperTexturing = new NiTexturingProperty;
            pPaperTexturing->SetBaseTexture(MapShader::spMapBackgroundTexture);
            pPaperTexturing->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
            pPaperTexturing->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
            pPaperShape->AttachProperty(pPaperTexturing);
            pPaperShape->UpdateProperties();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            pPaperShape->m_kLocal.m_Translate.x = (float)(iColumn << 9) + 256.0f;
#else
            pPaperShape->m_kLocal.m_Translate.x = (float)(iColumn << 9) + 256.0;
#endif
            pPaperShape->m_kLocal.m_Translate.y = 0.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            pPaperShape->m_kLocal.m_Translate.z = (float)(256.0f + (iRow << 9) - fMapExtent);
#else
            pPaperShape->m_kLocal.m_Translate.z = (float)(256.0 + (iRow << 9) - fMapExtent);
#endif
            pnode->AttachChild(pPaperShape, true);
        }
        BSScissorTriShape* ptri = new BSScissorTriShape(0x121, pverts, pnorm, pColors, ptex, 1, NiGeometryData::NBT_METHOD_NONE,
            0x200, ptrilist, 0, 0, (SInt32)InterfaceManager::GetScreenWidth(), (SInt32)InterfaceManager::GetScreenHeight());
        if (spmaptex)
        {
            NiTexturingProperty* ptexprop = new NiTexturingProperty;
            ptexprop->SetBaseTexture(spmaptex);
            ptexprop->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
            ptexprop->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
            ptri->AttachProperty(ptexprop);
            spmaptex = 0;
        }
        if (!ptri->GetProperty(NiProperty::VERTEX_COLOR))
            ptri->AttachProperty(TESPathGrid::GetVertexColorProperty());
        if (bPaper)
        {
            NiAlphaProperty* pAlpha = new NiAlphaProperty;
            pAlpha->SetAlphaBlending(true);
            pAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
            pAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
            ptri->AttachProperty(pAlpha);
        }
        ptri->UpdateProperties();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        ptri->m_kLocal.m_Translate.x = (float)(iColumn << 9) + 256.0f;
#else
        ptri->m_kLocal.m_Translate.x = (float)(iColumn << 9) + 256.0;
#endif
        ptri->m_kLocal.m_Translate.y = fTileHeight;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        ptri->m_kLocal.m_Translate.z = (float)(256.0f + (iRow << 9) - fMapExtent);
#else
        ptri->m_kLocal.m_Translate.z = (float)(256.0 + (iRow << 9) - fMapExtent);
#endif
        pnode->AttachChild(ptri, true);
    }
    if (!tes->GetInterior())
    {
        // Show the cell parts again.
        UInt32 uiPart = 0;
        for (SInt32 x = 0; x < imapsize; x++)
        {
            for (SInt32 y = 0; y < imapsize; y++)
            {
                GridCell* pgc = tes->GetGridCell(x, y);
                if (!pgc || !pgc->pCell)
                    continue;
                for (SInt32 j = 0; j < 4; j++)
                {
                    if (pHidden[uiPart])
                    {
                        if (NiAVObject* pPart = pgc->pCell->QuadNodeChild(j, TESObjectCELL::QNC_LAND))
                            pPart->SetAppCulled(true);
                    }
                    uiPart++;
                }
            }
        }
        g_formHeap.FreeIfNotNull(pHidden);
    }
    WaterShader::pSunColor = oldSunColor;
    WaterShader::bNoReflections = boldReflection;
    if (!bwaterCulled)
        TESWaterSystem::GetWaterLODRoot()->SetAppCulled(false);
    if (!blandCulled)
        plandlod->m_uFlags &= ~1;
    MapShader::spMapBackgroundTexture = 0;
    this->pLocalMap->Set(Tile::eClips, 1.0f);
    this->pLocalMap->Set(Tile::eClips, 2.0f);
    float fExtent = (float)iMapExtent;
    this->pLocalMap->Set(Tile::eUser0, fExtent);
    this->pLocalMap->Set(Tile::eUser1, fExtent);
    return pnode;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B65F0 XB1.2.1 0x8232B5F0 PC1.2 0x005B6400 PC1.1 0x005A7F00 PC1.0 0x005A8200 XB1.0 ?.
bool MapMenu::IsWellFormedMenu()
{
    if (pBackground && pLocalTab && pWorldTab && pActiveTab && pLogTab && pCompleteTab && pScrollBar && pScrollMarker
        && pItemList && pFocus && pMapIt && pBack && pWorldMap && pWorldFocus && pLocalLayout && pLocalMap
        && pLocalIcons && pWorldMapCursor && pLocalMapCursor && pWorldMapWindow)
        return true;
    return false;
}

// Refreshes the world map page: picks the map world space (the current root world space, else the default one)
// and its map bounds, places a "map_world_icon" for each known map marker, one for each quest target (at the door
// toward it when it is in another space), the player's set marker and the player arrow turned to the player's
// heading, and centres the page on the player.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B91E0 XB1.2.1 0x8232DFA0 PC1.2 0x005B8FF0 PC1.1 0x005AA810 PC1.0 0x005AAB10 XB1.0 ?.
Tile* MapMenu::UpdateWorldMap()
{
    Tile* pMenuTile = (Tile*)Tile::GetMenuByClass(Interface::eMapMenu);
    if (pMenuTile)
    {
        MapMenu* pme = (MapMenu*)pMenuTile->GetMenu();
        if (pPlayer->GetParentCell())
        {
            pme->UpdatePlaceAndTime(0);
            Tile* pT1 = pme->pLocalLayout;
            pT1->Set(Tile::eVisible, 1.0f);
            Tile* pT2 = pme->pWorldMap;
            pT2->Set(Tile::eVisible, 2.0f);
            if (pPlayer)
            {
                TESWorldSpace* pCurrentWorld = tes->GetWorldSpace();
                if (pCurrentWorld && pCurrentWorld->GetParent())
                    pCurrentWorld = pCurrentWorld->GetParent();
                if (pCurrentWorld && !*pCurrentWorld->GetWorldMapTextureName())
                    pCurrentWorld = 0;
                if (pCurrentWorld)
                {
                    if ((TESWorldSpace*)pme->pWorldSpace != pCurrentWorld)
                    {
                        pme->pWorldSpace = (TESWorldSpace*)pCurrentWorld;
                        float zoom = pme->pWorldMap->GetFloat(Tile::eZoom);
                        pme->pWorldMap->Set(Tile::eFilename, ((TESWorldSpace*)pme->pWorldSpace)->GetWorldMapTextureName());
                        WORLD_MAP_DATA* pworlddata = ((TESWorldSpace*)pme->pWorldSpace)->GetWorldMapData();
                        pme->iWorldMapWidth = (UInt32)((float)pworlddata->iUsableWidth * (zoom / 100.0));
                        pme->iWorldMapHeight = (UInt32)((float)pworlddata->iUsableHeight * (zoom / 100.0));
                        pme->iWorldMapXMin = pworlddata->sNWCellX << 12;
                        pme->iWorldMapXMax = (pworlddata->sSECellX + 1) << 12;
                        pme->iWorldMapYMax = (pworlddata->sNWCellY + 1) << 12;
                        pme->iWorldMapYMin = pworlddata->sSECellY << 12;
                        Tile* pT3 = pme->pWorldMap;
                        pT3->Set(Tile::eVisible, 2.0f);
                        pme->pWorldMap->Set(0xFCB, pme->iWorldMapWidth);
                        pme->pWorldMap->Set(0xFCA, pme->iWorldMapHeight);
                    }
                }
                else
                {
                    float zoom = pme->pWorldMap->GetFloat(Tile::eZoom);
                    if (!pme->pWorldSpace)
                    {
                        pme->pWorldSpace = (TESWorldSpace*)dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(0x3C));
                        if (!pme->pWorldSpace)
                            pme->pWorldSpace = (TESWorldSpace*)pDataHandler->GetWorldSpaceList()->m_item;
                    }
                    if (pme->pWorldSpace)
                    {
                        pme->pWorldMap->Set(Tile::eFilename, ((TESWorldSpace*)pme->pWorldSpace)->GetWorldMapTextureName());
                        pme->iWorldMapWidth = (UInt32)((float)((TESWorldSpace*)pme->pWorldSpace)->GetWorldMapData()->iUsableWidth * (zoom / 100.0));
                        pme->iWorldMapHeight = (UInt32)((float)((TESWorldSpace*)pme->pWorldSpace)->GetWorldMapData()->iUsableHeight * (zoom / 100.0));
                        pme->iWorldMapXMin = ((TESWorldSpace*)pme->pWorldSpace)->GetWorldMapData()->sNWCellX << 12;
                        pme->iWorldMapXMax = (((TESWorldSpace*)pme->pWorldSpace)->GetWorldMapData()->sSECellX + 1) << 12;
                        pme->iWorldMapYMax = (((TESWorldSpace*)pme->pWorldSpace)->GetWorldMapData()->sNWCellY + 1) << 12;
                        pme->iWorldMapYMin = ((TESWorldSpace*)pme->pWorldSpace)->GetWorldMapData()->sSECellY << 12;
                        Tile* pT4 = pme->pWorldMap;
                        pT4->Set(Tile::eVisible, 2.0f);
                        pme->pWorldMap->Set(0xFCB, pme->iWorldMapWidth);
                        pme->pWorldMap->Set(0xFCA, pme->iWorldMapHeight);
                        pCurrentWorld = (TESWorldSpace*)pme->pWorldSpace;
                    }
                    else
                    {
                        Tile* pT5 = pme->pWorldMap;
                        pT5->Set(Tile::eVisible, 1.0f);
                    }
                }
                if (pme->pMapMarkerList)
                {
                    pme->pMapMarkerList->RemoveAll();
                    delete pme->pMapMarkerList;
                }
                pme->pMapMarkerList = 0;
                if (pCurrentWorld)
                    pme->pMapMarkerList = (BSSimpleList<TESObjectREFR*>*)pCurrentWorld->BuildMapMarkerList();
                for (NiTListItem<Tile*>* pNode = pme->pWorldMap->xChildren.m_pkHead; pNode;)
                {
                    Tile* ptile = pme->pWorldMap->xChildren.GetNext(pNode);
                    if (ptile)
                        delete ptile;
                }
                pme->pWorldMap->xChildren.RemoveAll();
                NiPoint3 pos;
                for (BSSimpleList<TESObjectREFR*>* xelem = (BSSimpleList<TESObjectREFR*>*)pme->pMapMarkerList; xelem;)
                {
                    TESObjectREFR* pmarkref = xelem->m_item;
                    if (!pmarkref)
                        break;
                    xelem = xelem->m_pkNext;
                    if (!pmarkref->GetMapMarkerData()->GetVisible())
                        continue;
                    if (pmarkref->GetDisabled())
                        continue;
                    Tile* pnew = pme->RenderTemplate(pme->pWorldMap, "map_world_icon", 0);
                    if (!pnew)
                        continue;
                    BSStringT<char> name(((TESModel*)pmarkref->GetMapMarkerData())->TESModel::GetModel());
                    char str[0x400];
                    UInt32 a;
                    for (a = 0; a < 0x400; a++)
                    {
                        char c = name.m_data[name.m_data ? a : 0];
                        if (!c)
                            break;
                        if (c == ' ')
                            str[a] = '_';
                        else
                            str[a] = c;
                    }
                    str[a] = 0;
                    pnew->SetName(str);
                    pos = pmarkref->GetLocationOnReference();
                    pos.x = (pos.x - pme->iWorldMapXMin) / (pme->iWorldMapXMax - pme->iWorldMapXMin) * pme->iWorldMapWidth;
                    pos.y = (1.0 - (pme->iWorldMapYMin - pos.y) / (pme->iWorldMapYMin - pme->iWorldMapYMax)) * pme->iWorldMapHeight;
                    pnew->Set(Tile::eUser0, (float)((pmarkref->GetMapMarkerData()->GetVisible() != 0) + 1));
                    pnew->Set(Tile::eUser1, pos.x);
                    pnew->Set(Tile::eUser2, pos.y);
                    pnew->Set(Tile::eUser4, ((TESModel*)pmarkref->GetMapMarkerData())->TESModel::GetModel());
                    pnew->Set(Tile::eUser5, (float)(SInt32)pmarkref->GetMapMarkerData()->GetMarkerType());
                    pnew->Set(Tile::eUser6, (float)((pmarkref->GetMapMarkerData()->GetTravelLoc() != 0) + 1));
                    pnew->Set(Tile::eUser7, 1.0f);
                    pnew->Set(Tile::eUser8, 2.0f);
                    pnew->Set(Tile::eUser10, 1.0f);
                    pnew->Set(Tile::eUser11, 1.0f);
                    pnew->Set(Tile::eUser12, 1.0f);
                }
                BSSimpleList<TESQuestTarget*>* xqelem = pPlayer->GetCurrentTargetList();
                pme->pQuestList = xqelem;
                for (BSSimpleList<TESQuestTarget*>* xelem = xqelem; xelem;)
                {
                    TESQuestTarget* ptarget = xelem->m_item;
                    if (!ptarget)
                        break;
                    xelem = xelem->m_pkNext;
                    bool bDirect = ptarget->GetClosestLoadDoor() != 0;
                    TESObjectREFR* pmarkref = ptarget->GetReference(true);
                    if (!pmarkref)
                        continue;
                    pos = pmarkref->GetLocationOnReference();
                    TESWorldSpace* pmarkworld = pmarkref->GetWorldSpace();
                    if (!pmarkworld || (pmarkworld != (TESWorldSpace*)pme->pWorldSpace
                        && pmarkworld->GetParent() != (TESWorldSpace*)pme->pWorldSpace))
                    {
                        bool boldlock = AStarWorld::GetIgnoringLocks();
                        AStarWorld::SetIgnoringLocks(ptarget->GetIgnoreLocks());
                        bool bolddisable = AStarWorld::GetAllowDisabledDoors();
                        AStarWorld::SetAllowDisabledDoors(true);
                        bool boldminuse = AStarWorld::GetIgnoreMinimalUse();
                        AStarWorld::SetIgnoreMinimalUse(false);
                        PathLow temppath;
                        temppath.BuildLowPathForActor(pPlayer, pmarkref->GetLocationOnReference(), pmarkref->GetParentCell(), pmarkworld);
                        TESObjectREFR* pitem = temppath.FindWorldSpaceDoor((TESWorldSpace*)pme->pWorldSpace, true);
                        if (pitem)
                            pos = pitem->GetLocationOnReference();
                        else
                        {
                            temppath.BuildLowPathForActor(pPlayer, NiPoint3(FLT_MAX, FLT_MAX, FLT_MAX), 0, (TESWorldSpace*)pme->pWorldSpace);
                            pitem = temppath.FindWorldSpaceDoor((TESWorldSpace*)pme->pWorldSpace, false);
                            pos = pitem ? pitem->GetLocationOnReference() : NiPoint3(NiPoint3::ZERO);
                        }
                        AStarWorld::SetAllowDisabledDoors(bolddisable);
                        AStarWorld::SetIgnoringLocks(boldlock);
                        AStarWorld::SetIgnoreMinimalUse(boldminuse);
                    }
                    Tile* pnew = pme->RenderTemplate(pme->pWorldMap, "map_world_icon", 0);
                    if (!pnew)
                        continue;
                    pos.x = (pos.x - pme->iWorldMapXMin) / (pme->iWorldMapXMax - pme->iWorldMapXMin) * pme->iWorldMapWidth;
                    pos.y = (1.0 - (pme->iWorldMapYMin - pos.y) / (pme->iWorldMapYMin - pme->iWorldMapYMax)) * pme->iWorldMapHeight;
                    pnew->Set(Tile::eUser0, 2.0f);
                    pnew->Set(Tile::eUser1, pos.x);
                    pnew->Set(Tile::eUser2, pos.y);
                    pnew->Set(Tile::eUser4, 0.0f);
                    pnew->Set(Tile::eUser5, 99.0f);
                    pnew->Set(Tile::eUser6, 2.0f);
                    pnew->Set(Tile::eUser7, 2.0f);
                    pnew->Set(Tile::eUser8, 1.0f);
                    pnew->Set(Tile::eUser10, (float)((bDirect != 0) + 1));
                    pnew->Set(Tile::eUser11, 2.0f);
                    pnew->Set(Tile::eUser12, 1.0f);
                }
                Tile* pMarker = pme->RenderTemplate(pme->pWorldMap, "map_world_icon", 0);
                if (pMarker)
                {
                    pMarker->SetName("player_set_marker");
                    pMarker->Set(Tile::eUser0, 2.0f);
                    pMarker->Set(Tile::eUser1, 0.0f);
                    pMarker->Set(Tile::eUser2, 0.0f);
                    pMarker->Set(Tile::eUser4, 0.0f);
                    pMarker->Set(Tile::eUser5, 99.0f);
                    pMarker->Set(Tile::eUser6, 1.0f);
                    pMarker->Set(Tile::eUser7, 3.0f);
                    pMarker->Set(Tile::eUser8, 1.0f);
                    pMarker->Set(Tile::eUser10, 1.0f);
                    pMarker->Set(Tile::eUser11, 1.0f);
                    pMarker->Set(Tile::eUser12, 2.0f);
                    NiPoint3 pos = pPlayer->GetPlayerWorldMapMarkerLoc();
                    TESForm* pmarkspace = pPlayer->GetPlayerWorldMapMarkerSpace();
                    if (pmarkspace && pmarkspace != (TESForm*)pme->pWorldSpace)
                    {
                        bool boldlock = AStarWorld::GetIgnoringLocks();
                        AStarWorld::SetIgnoringLocks(true);
                        bool bolddisable = AStarWorld::GetAllowDisabledDoors();
                        AStarWorld::SetAllowDisabledDoors(true);
                        bool boldminuse = AStarWorld::GetIgnoreMinimalUse();
                        AStarWorld::SetIgnoreMinimalUse(false);
                        TESObjectCELL* pmarkint = 0;
                        TESWorldSpace* pSpaceWorld = 0;
                        if (pmarkspace->GetFormType() == CELL_ID)
                            pmarkint = (TESObjectCELL*)pmarkspace;
                        else if (pmarkspace->GetFormType() == WRLD_ID)
                            pSpaceWorld = (TESWorldSpace*)pmarkspace;
                        PathLow temppath;
                        temppath.BuildLowPathForActor(pPlayer, pos, pmarkint, pSpaceWorld);
                        TESObjectREFR* pitem = temppath.FindWorldSpaceDoor((TESWorldSpace*)pme->pWorldSpace, true);
                        if (pitem)
                            pos = pitem->GetLocationOnReference();
                        else
                        {
                            temppath.BuildLowPathForActor(pPlayer, NiPoint3(FLT_MAX, FLT_MAX, FLT_MAX), 0, (TESWorldSpace*)pme->pWorldSpace);
                            pitem = temppath.FindWorldSpaceDoor((TESWorldSpace*)pme->pWorldSpace, false);
                            pos = pitem ? pitem->GetLocationOnReference() : NiPoint3(NiPoint3::ZERO);
                        }
                        AStarWorld::SetAllowDisabledDoors(bolddisable);
                        AStarWorld::SetIgnoringLocks(boldlock);
                        AStarWorld::SetIgnoreMinimalUse(boldminuse);
                    }
                    if (pos != NiPoint3::ZERO)
                    {
                        pos.x = (pos.x - pme->iWorldMapXMin) / (pme->iWorldMapXMax - pme->iWorldMapXMin) * pme->iWorldMapWidth;
                        pos.y = (1.0 - (pme->iWorldMapYMin - pos.y) / (pme->iWorldMapYMin - pme->iWorldMapYMax)) * pme->iWorldMapHeight;
                        pMarker->Set(Tile::eUser1, pos.x);
                        pMarker->Set(Tile::eUser2, pos.y);
                        pMarker->Set(Tile::eAlpha, 255.0f);
                        pMarker->Set(Tile::eUser8, 1.0f);
                    }
                    else
                    {
                        pMarker->Set(Tile::eAlpha, 0.0f);
                        pMarker->Set(Tile::eUser8, 2.0f);
                    }
                    pme->pWorldMapMarker = (Tile*)pMarker;
                }
                Tile* parrow = pme->RenderTemplate(pme->pWorldMap, "map_world_icon", 0);
                if (parrow)
                {
                    parrow->SetName("map_world_player");
                    NiPoint3 pos = pPlayer->GetLocationOnReference();
                    TESWorldSpace* pworld = pPlayer->GetWorldSpace();
                    if (pworld && pworld->GetParent())
                        pworld = pworld->GetParent();
                    if (pworld != (TESWorldSpace*)pme->pWorldSpace)
                    {
                        bool boldlock = AStarWorld::GetIgnoringLocks();
                        AStarWorld::SetIgnoringLocks(true);
                        bool bolddisable = AStarWorld::GetAllowDisabledDoors();
                        AStarWorld::SetAllowDisabledDoors(true);
                        bool boldminuse = AStarWorld::GetIgnoreMinimalUse();
                        AStarWorld::SetIgnoreMinimalUse(false);
                        PathLow temppath;
                        temppath.BuildLowPathForActor(pPlayer, NiPoint3(FLT_MAX, FLT_MAX, FLT_MAX), 0, (TESWorldSpace*)pme->pWorldSpace);
                        AStarWorld::SetAllowDisabledDoors(bolddisable);
                        AStarWorld::SetIgnoringLocks(boldlock);
                        AStarWorld::SetIgnoreMinimalUse(boldminuse);
                        TESObjectREFR* pitem = temppath.FindWorldSpaceDoor((TESWorldSpace*)pme->pWorldSpace, false);
                        pos = pitem ? NiPoint3(pitem->GetLocationOnReference()) : NiPoint3::ZERO;
                    }
                    pos.x = (pos.x - pme->iWorldMapXMin) / (pme->iWorldMapXMax - pme->iWorldMapXMin) * pme->iWorldMapWidth;
                    pos.y = (1.0 - (pme->iWorldMapYMin - pos.y) / (pme->iWorldMapYMin - pme->iWorldMapYMax)) * pme->iWorldMapHeight;
                    parrow->Set(Tile::eAlpha, 255.0f);
                    parrow->Set(Tile::eUser0, 2.0f);
                    parrow->Set(Tile::eUser1, (float)(pos.x - 24.0));
                    parrow->Set(Tile::eUser2, pos.y);
                    parrow->Set(Tile::eUser4, 0.0f);
                    parrow->Set(Tile::eUser5, 98.0f);
                    parrow->Set(Tile::eUser6, 1.0f);
                    parrow->Set(Tile::eUser7, 4.0f);
                    parrow->Set(Tile::eUser8, 1.0f);
                    parrow->Set(Tile::eUser10, 1.0f);
                    parrow->Set(Tile::eUser11, 1.0f);
                    parrow->Set(Tile::eUser12, 1.0f);
                    pme->pWorldMapPlayerArrow = (Tile*)parrow;
                    parrow->UpdateTile();
                    Tile* pPlayerTile = (Tile*)pme->pWorldMapPlayerArrow;
                    NiNode* pmodel;
#if OBLIVION_VERSION < OBLIVION_1_1_425
                    if (pPlayerTile)
                    {
                    if ((pmodel = pPlayerTile->GetModel()) != 0 && pPlayer->GetParentCell())
#else
                    if (pPlayerTile && (pmodel = pPlayerTile->GetModel()) != 0 && pPlayer->GetParentCell())
#endif
                    {
                        double dNorth = pPlayer->GetParentCell()->GetNorthRotation();
                        float fangle = pPlayer->GetHeading() + dNorth;
                        NiMatrix3 mrot;
                        mrot.MakeYRotation(-fangle);
                        float fcenterx = pPlayerTile->GetFloat(Tile::eWidth) * 0.5;
                        float fcentery = pPlayerTile->GetFloat(Tile::eHeight) * 0.5;
                        pPlayerTile->bManualUpdateTris = true;
                        for (UInt32 a = 0; a < pmodel->GetChildCount(); a++)
                        {
                            NiTriShape* ptri = NiDynamicCast(NiTriShape, pmodel->GetAt(a));
                            if (ptri)
                            {
                                NiPoint3 xworldpos;
                                xworldpos.x = fcenterx;
                                xworldpos.y = 0.0f;
                                xworldpos.z = -fcentery;
                                ptri->SetRotateAboutCenter(mrot, xworldpos, NiPoint3::ZERO);
                            }
                        }
                    }
#if OBLIVION_VERSION < OBLIVION_1_1_425
                    else
                        BS_ASSERT_FAIL("C:\\Projects\\tes4\\Oblivion\\Interface\\Menus\\MapMenu.cpp", 1283);
                    }
#endif
                    pme->SetMapPosition(pos.x, pos.y, true);
                }
                Tile* pT6 = pme->pWorldMap;
                pT6->Set(Tile::eUser2, 5.0f);
                return pme->pWorldMap;
            }
        }
    }
    return 0;
}

// Answers the travel question.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B8DC0 XB1.2.1 0x82331658 PC1.2 0x005B8BD0 PC1.1 0x005A8B20 PC1.0 0x005A8E20 XB1.0 ?.
void MapMenu::HandleTravelResult()
{
    if (Interface::GetMessageMenuResult() != 1)
        return;
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eMapMenu);
    if (!ptile)
        return;
    MapMenu* pme = (MapMenu*)ptile->GetMenu();
    BSSimpleList<TESObjectREFR*>* node = pme->pMapMarkerList;
    while (node)
    {
        TESObjectREFR* pitem = (TESObjectREFR*)node->m_item;
        if (!pitem)
            return;
        NiPoint3 pos = pitem->GetLocationOnReference();
        node = node->m_pkNext;
        pos.x = (pos.x - pme->iWorldMapXMin) / (pme->iWorldMapXMax - pme->iWorldMapXMin) * pme->iWorldMapWidth;
        pos.y = (1.0 - (pme->iWorldMapYMin - pos.y) / (pme->iWorldMapYMin - pme->iWorldMapYMax)) * pme->iWorldMapHeight;
        const char* name = ((TESModel*)pitem->GetMapMarkerData())->TESModel::GetModel();
        SInt32 cmp = (name && pme->xTravelTargetName.m_data) ? _stricmp(pme->xTravelTargetName.m_data, name) : (name ? -1 : 1);
        if (!cmp && pme->xTravelTargetPos.x == pos.x && pme->xTravelTargetPos.y == pos.y)
        {
            if (pme->pLastWorldFocus)
                pme->DoLeave((SInt32)pme->pLastWorldFocus->GetFloat(Tile::eID), pme->pLastWorldFocus);
            ptile->Set(Tile::eVisible, 1.0f);
            InterfaceManager::Instance(false, true)->PopFromEnterStack(1, 0);
            InterfaceManager::Instance(false, true)->PreIdleStuff();
            InterfaceManager::Instance(false, true)->Idle();
            InterfaceManager::Instance(false, true)->PostIdleStuff();
            pPlayer->FastTravel(pitem);
            return;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiNode* Main::LandLODNode()
{
    return pLandLOD;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PlayerCharacter::SetPlayerWorldMapMarkerLoc(const NiPoint3& arLoc)
{
    vPlayerMapMarkerLoc = arLoc;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PlayerCharacter::SetPlayerWorldMapMarkerSpace(TESForm* apSpace)
{
    pPlayerMapMarkerSpace = apSpace;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiNode* TESWaterSystem::GetWaterLODRoot()
{
    return spLODWaterRoot;
}
