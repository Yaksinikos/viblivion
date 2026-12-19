// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/HUDMainMenu.cpp).
#include "BSHavok/bhkBlendController.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#ifdef VIBLIVION_SDL
#include "Oblivion/Interface/GamepadUI.h"
#endif
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/IOManager.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/MapMarkerData.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "Oblivion/Interface/Interface.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void HUDMainMenu::PlayBracketSound()
{
    InterfaceManager::PlayMenuSound(MENU_SOUND_WHIR_CLICK);
}


// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FBE90 XB1.2.1 ? PC1.2 0x009FBBB0 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A24B20 XB1.2.1 ? PC1.2 0x00A24840 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B140B0 XB1.2.1 ? PC1.2 0x00B140B0 PC1.1 0x004F1B80 PC1.0 0x00402CB0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fXenonMenuStickSpeedPlayerRotMod("fXenonMenuStickSpeedPlayerRotMod:Controls", 3e+03f);
// INIT PC1.2.1 0x009FBEF0 XB1.2.1 ? PC1.2 0x009FBC10 PC1.1 0x009CBBF0 PC1.0 0x009BBE40 XB1.0 ?.
// DEST PC1.2.1 0x00A24B50 XB1.2.1 ? PC1.2 0x00A24870 PC1.1 0x009F9930 PC1.0 0x009E82B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B348 XB1.2.1 ? PC1.2 0x00B3B348 PC1.1 0x00AFC120 PC1.0 0x00AE2B20 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fEffectTimerBeginsCountdown("fEffectTimerBeginsCountdown", 6e+01f);

struct HUDEffectIcon;

// GLOBAL PC1.2.1 0x00B3B340 XB1.2.1 ? PC1.2 0x00B3B340 PC1.1 0x00AFC0F4 PC1.0 0x00AE2AF4 XB1.0 ?. Name src: inferred
TESRegion* g_pLastRegion;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A6040 XB1.2.1 0x82313B88 PC1.2 0x005A5F10 PC1.1 0x005982E0 PC1.0 0x005984A0 XB1.0 ?.
void HUDMainMenu::SetMenuMode(bool abInMenuMode, bool abForceFastFade)
{
    if (!pPlayer || pPlayer->GetControlsDisabled())
        return;
    Tile* pme = (Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu);
    if (!pme || !pme->GetMenu())
        return;
    HUDMainMenu* pmenu = dynamic_cast<HUDMainMenu*>(pme->GetMenu());
    if (!pmenu)
        return;
    if (abInMenuMode)
    {
        if (MenuManager::Instance(true)->IsMenuOpen(Interface::eStatsMenu) || MenuManager::Instance(true)->IsMenuOpen(Interface::eInventoryMenu)
            || MenuManager::Instance(true)->IsMenuOpen(Interface::eMagicMenu) || MenuManager::Instance(true)->IsMenuOpen(Interface::eMapMenu))
        {
            pmenu->pMenu->Set(Tile::eUser3, 0.0f);
            if (pmenu->xFadeState != Menu::FADE_SHOWN && pmenu->xFadeState != Menu::FADING_IN)
            {
                if (!abForceFastFade)
                {
                    pmenu->StartFadeIn();
                    return;
                }
                pme->Set(Tile::eVisible, 2.0f);
            }
            return;
        }
        if (pmenu->xFadeState != Menu::FADE_HIDDEN && pmenu->xFadeState != Menu::FADING_OUT && Interface::GetTopMenuID())
        {
            if (abForceFastFade)
            {
                pme->Set(Tile::eVisible, 1.0f);
                pmenu->pMenu->Set(Tile::eUser3, 1.0f);
                return;
            }
            pmenu->StartFadeOut();
        }
        pmenu->pMenu->Set(Tile::eUser3, 1.0f);
    }
    else
    {
        pmenu->pMenu->Set(Tile::eUser3, 1.0f);
        if (pmenu->xFadeState != Menu::FADE_SHOWN && pmenu->xFadeState != Menu::FADING_IN)
        {
            if (abForceFastFade)
                pme->Set(Tile::eVisible, 2.0f);
            else
                pmenu->StartFadeIn();
        }
        pme->Set(Tile::eVisible, 2.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A62B0 XB1.2.1 ? PC1.2 0x005A6180 PC1.1 0x00598580 PC1.0 0x00598740 XB1.0 ?.
void HUDMainMenu::SetMagicIcon(const char* apPathname)
{
    pSpell->Set(Tile::eFilename, apPathname);
}

extern SettingT<GameSettingCollection> sHandToHandIcon;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A6A40 XB1.2.1 ? PC1.2 0x005A6910 PC1.1 0x00598B80 PC1.0 0x00598D40 XB1.0 ?.
void HUDMainMenu::SetWeaponIcon(const char* apPathname)
{
    pWeapon->Set(Tile::eFilename, apPathname);
    UpdateWeaponStatus(_mbscmp((const unsigned char*)apPathname, (const unsigned char*)sHandToHandIcon.uValue.str));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A63F0 XB1.2.1 0x82314570 PC1.2 0x005A62C0 PC1.1 0x00598670 PC1.0 0x00598830 XB1.0 ?.
SInt32 HUDMainMenu::SortFunc(ActiveEffect* apA, ActiveEffect* apB)
{
    float remainingA = 0.0f;
    float remainingB = 0.0f;
    float totalA = 0.0f;
    float totalB = 0.0f;
    if (apA->FromWornEnchantment())
        pPlayer->GetWornEnchantmentTime(apA->GetSpell(), remainingA, totalA);
    else
        remainingA = apA->GetDuration() - apA->GetElapsedTime();
    if (apB->FromWornEnchantment())
        pPlayer->GetWornEnchantmentTime(apB->GetSpell(), remainingB, totalB);
    else
        remainingB = apB->GetDuration() - apB->GetElapsedTime();
    if (remainingA > remainingB)
        return -1;
    if (remainingA == remainingB)
        return 0;
    return 1;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A64B0 XB1.2.1 0x823146A8 PC1.2 0x005A6380 PC1.1 0x00598BC0 PC1.0 0x00598D80 XB1.0 ?.
void HUDMainMenu::SetRegionText(const HUDRegionData& aRegionData)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread updates the region tiles this rewrites
#endif
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu);
    if (!ptile)
        return;
    HUDMainMenu* pme = dynamic_cast<HUDMainMenu*>(ptile->GetMenu());
    if (!pme)
        return;
    if (aRegionData.bUpdateLastRegion && aRegionData.pRegion == g_pLastRegion)
        return;
    if (aRegionData.bUpdateLastRegion)
        g_pLastRegion = aRegionData.pRegion;
    if (aRegionData.strDisplayText.String())
    {
        ptile->Set(Tile::eUser8, aRegionData.strDisplayText.String());
        ptile->AddFadeControl(Tile::eUser7, ptile->GetFloat(Tile::eUser7), 192.0f, 0.25f);
        pme->uiKillRegionDisplay = GetTickCount() + 5000;
    }
    else
    {
        ptile->AddFadeControl(Tile::eUser7, ptile->GetFloat(Tile::eUser7), 0.0f, 0.25f);
        pme->uiKillRegionDisplay = 0;
    }
}

// FUNCTION PC1.2.1 0x005A6760 XB1.2.1 0x82314BF0 PC1.2 0x005A6630 PC1.1 0x00598D50 PC1.0 0x00598F10 XB1.0 ?.

// FUNCTION PC1.2.1 0x005A6AE0 XB1.2.1 0x82311298 PC1.2 0x005A6980 PC1.1 0x00598F40 PC1.0 0x00599100 XB1.0 ?.
// FUNCTION PC1.2.1 0x005A6780 XB1.2.1 ? PC1.2 0x005A6650 PC1.1 0x00598D70 PC1.0 0x00598F30 XB1.0 ?.
HUDMainMenu::HUDMainMenu()
{
    pBackground = 0;
    pHealth = 0;
    pMagic = 0;
    pFatigue = 0;
    pWeapon = 0;
    pSpell = 0;
    pCompass = 0;
    pCompassFace = 0;
    pFrame = 0;
    pPlayerGrab = 0;
    pActiveFXIcons = 0;
    pLevelupIcon = 0;
    pBrackets = 0;
    eCurrentLoc = MENU_POSITION_A;
    eDestLoc = MENU_POSITION_A;
    pQuestList = 0;
    fMouseDownX = 0.0f;
    fMouseDownY = 0.0f;
    uiKillRegionDisplay = 0;
    fZoomPos = 0.6f;
    activeFX.m_uiGrowBy = 8;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A55F0 XB1.2.1 0x82311718 PC1.2 0x005A5460 PC1.1 0x00597C40 PC1.0 0x00597E00 XB1.0 ?.
void HUDMainMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 1)
        pBackground = apTile;
    else if (aiID == 2)
        pHealth = apTile;
    else if (aiID == 3)
        pMagic = apTile;
    else if (aiID == 4)
        pFatigue = apTile;
    else if (aiID == 5)
        pWeapon = apTile;
    else if (aiID == 6)
        pSpell = apTile;
    else if (aiID == 7)
        pCompass = apTile;
    else if (aiID == 14)
        pCompassFace = apTile;
    else if (aiID == 8)
        pFrame = apTile;
    else if (aiID == 20)
        pBrackets = apTile;
    else if (aiID == 91)
        pPlayerGrab = apTile;
    else if (aiID == 16)
        pActiveFXIcons = apTile;
    else if (aiID == 18)
        pLevelupIcon = apTile;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A68C0 XB1.2.1 0x823117E8 PC1.2 0x005A6790 PC1.1 0x00598E90 PC1.0 0x00599050 XB1.0 ?.
void HUDMainMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    Tile* pme = (Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu);
    if (pme && pme->GetMenu() && pme->GetMenuTile()->GetFloat(Tile::eUser3) == 0.0f)
    {
        if (aiID == 9)
            ClickBars();
        else if (aiID == 0xA)
            ClickWeapon();
        else if (aiID == 0xB)
            ClickSpell();
        else if (aiID == 0xC)
            ClickCompass();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A5890 XB1.2.1 0x823118F8 PC1.2 0x005A5760 PC1.1 0x00597D10 PC1.0 0x00597ED0 XB1.0 ?.
void HUDMainMenu::DoDownClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0x5B)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        fMouseDownX = pim->GetCursorX();
        fMouseDownY = pim->GetCursorY();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A6940 XB1.2.1 0x823119A8 PC1.2 0x005A6810 PC1.1 0x005988F0 PC1.0 0x00598AB0 XB1.0 ?.
void HUDMainMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0x5B)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        GrabPlayer(pim->GetCursorX() - fMouseDownX, fMouseDownY - pim->GetCursorY());
        fMouseDownX = pim->GetCursorX();
        fMouseDownY = pim->GetCursorY();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A56C0 XB1.2.1 ? PC1.2 0x005A5530 PC1.1 0x005984C0 PC1.0 0x00598680 XB1.0 ?.
bool HUDMainMenu::IsLevelUpIconVisible()
{
    if (pLevelupIcon && pLevelupIcon->GetFloat(Tile::eVisible) == 2.0f)
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A6A80 XB1.2.1 ? PC1.2 0x005A6950 PC1.1 0x00598F10 PC1.0 0x005990D0 XB1.0 ?.
void HUDMainMenu::DeleteActiveEffectHUDIcons()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu);
    if (tile && tile->GetMenu())
        ((HUDMainMenu*)tile->GetMenu())->DeleteActiveEffectIcons();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A66A0 XB1.2.1 0x823149C0 PC1.2 0x005A6570 PC1.1 0x00598CA0 PC1.0 0x00598E60 XB1.0 ?.
void HUDMainMenu::DeleteActiveEffectIcons()
{
    for (UInt32 i = 0; i < activeFX.m_uiSize; i++)
        delete activeFX.RemoveAt(i);
}

// GLOBAL PC1.2.1 0x00B37BC0 XB1.2.1 ? PC1.2 0x00B37BC0 PC1.1 0x00AF6740 PC1.0 0x00ADE028 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iMapMarkerRevealDistance;
// GLOBAL PC1.2.1 0x00B37BC8 XB1.2.1 ? PC1.2 0x00B37BC8 PC1.1 0x00AF6FD0 PC1.0 0x00ADE110 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iMapMarkerVisibleDistance;
// GLOBAL PC1.2.1 0x00B38C20 XB1.2.1 ? PC1.2 0x00B38C20 PC1.1 0x00AF7A18 PC1.0 0x00ADF490 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sDiscoveredText;

// Active effect icon of the HUD.
// Type location src: inferred.
// CLASS HUDEffectIcon. Name src: OR PDB
struct HUDEffectIcon
{
    Tile* pTile;                     // 00. Name src: OR PDB
    BSSimpleList<ActiveEffect*>* pFXList;     // 04. Name src: OR PDB
};


// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x005A5810 XB1.2.1 0x82311090 PC1.2 0x005A56E0 PC1.1 0x00598870 PC1.0 0x00598A30 XB1.0 ?.
HUDEffectIcon* IconArray::RemoveAt(UInt32 uiIndex)
{
    if (uiIndex >= m_uiSize)
        return 0;
    HUDEffectIcon* icon = m_pBase[uiIndex];
    m_pBase[uiIndex] = 0;
    if (icon)
        m_uiESize--;
    if (uiIndex == m_uiSize - 1)
        m_uiSize--;
    if (icon)
    {
        if (icon->pFXList)
        {
            icon->pFXList->RemoveAll();
            delete icon->pFXList;
        }
        if (icon->pTile)
        {
            icon->pTile->Release();
            if (!bClosingAllSupportMenus && icon->pTile)
                delete icon->pTile;
        }
    }
    return icon;
}

// Compass angle from one point to another.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x005A62D0 XB1.2.1 0x82313F80 PC1.2 0x005A61A0 PC1.1 0x005985A0 PC1.0 0x00598760 XB1.0 ?.
float HUDMainMenu::HeadingBetweenLocations(const NiPoint3& aStart, const NiPoint3& aDest)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    NiPoint3 direction = aDest - aStart;
    float angle;
#else
    float angle = 0.0f;
    NiPoint3 direction = aDest - aStart;
#endif
    bool bWrapped = false;
    if (direction.y != 0.0f)
    {
        angle = (float)atan(direction.x / direction.y);
        if (direction.y < 0.0f)
            angle = angle + 3.1415927f;
        if (angle < 0.0f)
        {
            angle = fmodf(angle + 6.2831855f, 6.2831855f);
            bWrapped = true;
        }
    }
    else if (direction.x < 0.0f)
        angle = 3.1415927f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    else
        angle = 0.0f;
#endif
    if (!bWrapped && angle >= 6.2831855f)
        angle = fmodf(angle, 6.2831855f);
    return angle * 57.295776f;
}  // Updates the map menu entry of a marker.
// GLOBAL PC1.2.1 0x00B3B344 XB1.2.1 ? PC1.2 0x00B3B344 PC1.1 0x00AFC0F0 PC1.0 0x00AE2AF0 XB1.0 ?. Name src: inferred
TESObjectREFR* g_pLastMapMarker;
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A6DE0 XB1.2.1 0x82311D00 PC1.2 0x005A6C80 PC1.1 0x00599530 PC1.0 0x005996F0 XB1.0 ?.
void HUDMainMenu::DoIdle()
{
    if (!pPlayer->GetParentCell())
        return;
    if (pLevelupIcon)
        if (pPlayer->bReadyToLevelUp)
            pLevelupIcon->Set(Tile::eVisible, 2);
        else
            pLevelupIcon->Set(Tile::eVisible, 1);
    if (pPlayerGrab)
    {
        if (Interface::IsMenuIDVisible(Interface::eStatsMenu, 0) || Interface::IsMenuIDVisible(Interface::eInventoryMenu, 0)
            || Interface::IsMenuIDVisible(Interface::eMagicMenu, 0) || Interface::IsMenuIDVisible(Interface::eMapMenu, 0))
            pPlayerGrab->Set(Tile::eVisible, 2);
        else
            pPlayerGrab->Set(Tile::eVisible, 1);
    }
#if defined(XENON) || defined(VIBLIVION_SDL) // the right stick turns the player model shown behind the menu pages
    if (pPlayerGrab && pPlayerGrab->IsVisible() && !Interface::IsMenuIDVisible(Interface::eMapMenu, 0)
        && Interface::IsTopMenuID(Interface::eMainFour))
    {
        InterfaceManager::Instance(false, true);
        SInt32 iStickX = 0;
        SInt32 iStickY = 0;
        appMain->GetControls()->GetStickAxes(2, &iStickX, &iStickY);
        if (abs(iStickX) > XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE || abs(iStickY) > XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE)
        {
            Interface::HideMenuPopups();
            float fScale = 1.0f / fXenonMenuStickSpeedPlayerRotMod.uValue.f;
#ifndef XENON
            fScale *= GamepadUI::StickScale();   // per frame at 30 fps
#endif
            GrabPlayer((float)iStickX * fScale, (float)iStickY * fScale);
        }
    }
#endif
    Tile* pcompass = pCompassFace;
    if (pcompass)
    {
        NiPoint3 cPlayerLoc = pPlayer->GetLocationOnReference();
        double north = pPlayer->GetParentCell()->GetNorthRotation();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float fangle = (pPlayer->GetHeading() + north) * 57.2957763671875f;
#else
        float fangle = (pPlayer->GetHeading() + north) * 57.2957763671875;
#endif
        float fAbs = (float)fabs(fangle);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float degs = fangle - (SInt32)(fAbs / 360.0f) * 360;
#else
        float degs = fangle - (SInt32)(fAbs / 360.0) * 360;
#endif
        pCompass->Set(Tile::eUser0, degs);
        BSSimpleList<MAP_MARKER_STRUCT*>* pmarkers = pPlayer->GetMapMarkerStructList();
        NiTListItem<Tile*>* node = pcompass->xChildren.m_pkHead;
        SInt32 idepth = 1;
        for (BSSimpleList<MAP_MARKER_STRUCT*>* xelem = pmarkers; xelem;)
        {
            MAP_MARKER_STRUCT* pitem = xelem->m_item;
            if (!pitem)
                break;
            xelem = xelem->m_pkNext;
#ifdef VIBLIVION
            // look-ahead over the worldspace's markers: node and marker two on, the next marker's reference
            if (xelem)
            {
                if (BSSimpleList<MAP_MARKER_STRUCT*>* p2 = xelem->m_pkNext)
                {
                    VIBLIVION_PREFETCH(p2->m_pkNext);
                    VIBLIVION_PREFETCH(p2->m_item);
                }
                if (xelem->m_item)
                    VIBLIVION_PREFETCH(xelem->m_item->pRef);
            }
#endif
            if (pitem->pRef->GetDisabled())
                continue;
            float* pLoc = ((float*)&pitem->pRef->GetLocationOnReference());
            NiPoint3 vdist(pLoc[0] - cPlayerLoc.x, pLoc[1] - cPlayerLoc.y, pLoc[2] - cPlayerLoc.z);
            float distance = (float)fabs(vdist.Length());
            bool bMapMarkerDiscovered = false;
            if (!((MapMarkerData*)pitem->pData)->GetVisible() && distance < (float)iMapMarkerRevealDistance.uValue.i)
            {
#ifdef VIBLIVION_OBSE
                OBSEHooks::MapMarkerAdd(pitem->pRef);
#endif
                ((MapMarkerData*)pitem->pData)->SetVisible(true);
                pitem->pRef->AddChange(CHANGE_MAPMARKER_EXTRA_FLAGS);
                bMapMarkerDiscovered = true;
            }
            if (!((MapMarkerData*)pitem->pData)->GetTravelLoc() && distance < (float)iMapMarkerRevealDistance.uValue.i)
            {
                ((MapMarkerData*)pitem->pData)->SetTravelLoc(true);
                pitem->pRef->AddChange(CHANGE_MAPMARKER_EXTRA_FLAGS);
                bMapMarkerDiscovered = true;
            }
            if (bMapMarkerDiscovered && !pPlayer->IsDead(false))
            {
                BSStringT<char> message;
                const char* pDisc = sDiscoveredText.String();
                message.SPrintF("%s %s.", pDisc, ((TESModel*)pitem->pData)->TESModel::GetModel());
                Interface::ShowText(message.m_data, 0, 1, 5.0f);
                pPlayer->IncMiscStat(PlayerCharacter::MSL_PLACES_DISCOVERED, 1);
                HUDTravelLocData data;
                data.pMarker = pitem->pRef;
                data.bInRange = false;
                data.bForceLastLocation = true;
                SetLocationText(data);
            }
            else if (((MapMarkerData*)pitem->pData)->GetTravelLoc() && !pPlayer->IsDead(false))
            {
                HUDTravelLocData data;
                data.pMarker = pitem->pRef;
                data.bInRange = true;
                if (!(distance < (float)iMapMarkerRevealDistance.uValue.i))
                    data.bInRange = false;
                data.bForceLastLocation = false;
                SetLocationText(data);
            }
            if (distance > (float)iMapMarkerVisibleDistance.uValue.i)
                continue;
            Tile* ptile;
            if (node)
                ptile = pcompass->xChildren.GetNext(node);
            else
                ptile = RenderTemplate(pcompass, "hudmain_compass_icon", 0);
            if (!ptile)
                continue;
            bMapMarkerDiscovered |= ((MapMarkerData*)pitem->pData)->GetVisible();
            float fangle = HUDMainMenu::HeadingBetweenLocations(cPlayerLoc, pitem->pRef->GetLocationOnReference());
            ptile->SetName(((TESModel*)pitem->pData)->TESModel::GetModel());
            ptile->Set(Tile::eUser0, fangle);
            ptile->Set(Tile::eUser1, distance);
            ptile->Set(Tile::eUser2, 2);
            ptile->Set(Tile::eUser5, (SInt32)((MapMarkerData*)pitem->pData)->GetMarkerType());
            ptile->Set(Tile::eUser6, (((MapMarkerData*)pitem->pData)->GetTravelLoc() && bMapMarkerDiscovered) ? 2 : 1);
            ptile->Set(Tile::eUser9, 2);
            ptile->Set(Tile::eDepth, idepth++);
            ptile->Set(Tile::eVisible, 2);
            ptile->Set(Tile::eUser11, 1);
            ptile->Set(Tile::eUser12, 1);
        }
        BSSimpleList<TESQuestTarget*>* xqelem = pPlayer->GetCurrentTargetList();
        pQuestList = xqelem;
        SInt32 c = 0;
        for (BSSimpleList<TESQuestTarget*>* xelem = xqelem; xelem;)
        {
            TESQuestTarget* target = xelem->m_item;
            if (!target)
                break;
            xelem = xelem->m_pkNext;
            bool bisthroughdoor = false;
            TESObjectREFR* ptarget = target->GetClosestLoadDoor();
            if (ptarget)
                bisthroughdoor = true;
            else
                ptarget = target->GetReference(true);
            if (!ptarget)
                continue;
            NiPoint3 vdist = ptarget->GetLocationOnReference() - cPlayerLoc;
            float distance = (float)fabs(vdist.Length());
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float falpha = distance / iMapMarkerRevealDistance.uValue.i * 255.0f;
            if (falpha > 255.0f)
#else
            float falpha = distance / iMapMarkerRevealDistance.uValue.i * 255.0;
            if (falpha > 255.0)
#endif
                falpha = 255.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            falpha = 255.0f - falpha * 0.5f;
#else
            falpha = 255.0 - falpha * 0.5;
#endif
            Tile* ptile;
            if (node)
                ptile = pcompass->xChildren.GetNext(node);
            else
                ptile = RenderTemplate(pcompass, "hudmain_compass_icon", 0);
            if (!ptile)
                continue;
            double fangle = HUDMainMenu::HeadingBetweenLocations(cPlayerLoc, ptarget->GetLocationOnReference());
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float degs = pPlayer->GetParentCell()->GetNorthRotation() * 57.2957763671875f + fangle;
#else
            float degs = pPlayer->GetParentCell()->GetNorthRotation() * 57.2957763671875 + fangle;
#endif
            BSStringT<char> xname;
            xname.SPrintF("quest_%i", ++c);
            ptile->SetName(BSStringT<char>(xname.m_data));
            ptile->Set(Tile::eUser0, degs);
            ptile->Set(Tile::eUser5, 99);
            ptile->Set(Tile::eUser6, 1);
            ptile->Set(Tile::eUser9, 1);
            ptile->Set(Tile::eDepth, idepth++);
            ptile->Set(Tile::eVisible, 2);
            ptile->Set(Tile::eAlpha, falpha);
            ptile->Set(Tile::eUser10, (bisthroughdoor ? 1 : 0) + 1);
            ptile->Set(Tile::eUser11, 2);
            ptile->Set(Tile::eUser12, 1);
        }
        if (pPlayer->GetPlayerWorldMapMarkerSpace())
        {
            Tile* ptile;
            if (node)
                ptile = pcompass->xChildren.GetNext(node);
            else
                ptile = RenderTemplate(pcompass, "hudmain_compass_icon", 0);
            if (ptile)
            {
                NiPoint3 markpos;
                if (pPlayer->GetPlayerWorldMapMarkerDoor())
                    markpos = pPlayer->GetPlayerWorldMapMarkerDoor()->GetLocationOnReference();
                else
                    markpos = pPlayer->GetPlayerWorldMapMarkerLoc();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                double northAngle = pPlayer->GetParentCell()->GetNorthRotation() * 57.2957763671875f;
#else
                double northAngle = pPlayer->GetParentCell()->GetNorthRotation() * 57.2957763671875;
#endif
                float degs = HUDMainMenu::HeadingBetweenLocations(cPlayerLoc, markpos) + northAngle;
                BSStringT<char> xname;
                xname.SPrintF("player_target_%i", ++c);
                ptile->SetName(xname);
                ptile->Set(Tile::eUser0, degs);
                ptile->Set(Tile::eUser5, 99);
                ptile->Set(Tile::eUser6, 2);
                ptile->Set(Tile::eUser9, 1);
                ptile->Set(Tile::eDepth, idepth++);
                ptile->Set(Tile::eVisible, 2);
                ptile->Set(Tile::eUser11, 1);
                ptile->Set(Tile::eUser12, 2);
            }
        }
        pCompassFace->Set(Tile::eUser1, idepth);
        while (node)
            pcompass->xChildren.GetNext(node)->Set(Tile::eVisible, 1);
    }
    UInt8 ucOldNum = activeFX.GetFadeCount();
    if (ucOldNum)
    {
        for (UInt32 i = 0; i < activeFX.m_uiSize && activeFX.GetFadeCount() > 0; i++)
        {
            if (activeFX[i]->pTile->GetFloat(Tile::eAlpha) == 0.0f)
            {
                delete activeFX.RemoveAt(i);
                activeFX.DecrementFadeCount();
            }
        }
        if (ucOldNum - activeFX.GetFadeCount() > 0)
        {
            ((NiFormArray*)&activeFX)->Compact();
            for (UInt32 i = 0; i < activeFX.m_uiSize; i++)
                activeFX[i]->pTile->Set(Tile::eUser0, i);
        }
    }
    if (uiKillRegionDisplay && GetTickCount() >= uiKillRegionDisplay)
    {
        HUDRegionData hrd;
        memset(&hrd, 0, sizeof(hrd));
        SetRegionText(hrd);
    }
    float fHealthMod = 0.0 > pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::HEALTH) ? 0.0f : pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::HEALTH);
    float fHealth = 0.0f > pPlayer->GetBaseActorValue(ActorValue::HEALTH) + fHealthMod ? 0.0f : pPlayer->GetBaseActorValue(ActorValue::HEALTH) + fHealthMod;
    if (fHealth != 0.0f)
    {
        SInt32 iCurrent = pPlayer->GetActorValue(ActorValue::HEALTH) < 0 ? 0 : pPlayer->GetActorValue(ActorValue::HEALTH);
        fHealth = iCurrent / fHealth;
    }
    pHealth->Set(Tile::eUser0, fHealth);
    float fMagickaMod = 0.0 > pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::MAGICKA) ? 0.0f : pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::MAGICKA);
    float fMagicka = 0.0f > pPlayer->GetBaseActorValue(ActorValue::MAGICKA) + fMagickaMod ? 0.0f : pPlayer->GetBaseActorValue(ActorValue::MAGICKA) + fMagickaMod;
    if (fMagicka != 0.0f)
    {
        SInt32 iCurrent = pPlayer->GetActorValue(ActorValue::MAGICKA) < 0 ? 0 : pPlayer->GetActorValue(ActorValue::MAGICKA);
        fMagicka = iCurrent / fMagicka;
    }
    pMagic->Set(Tile::eUser0, fMagicka);
    float fFatigueMod = 0.0 > pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::FATIGUE) ? 0.0f : pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::FATIGUE);
    float fFatigue = 0.0f > pPlayer->GetBaseActorValue(ActorValue::FATIGUE) + fFatigueMod ? 0.0f : pPlayer->GetBaseActorValue(ActorValue::FATIGUE) + fFatigueMod;
    if (fFatigue != 0.0f)
    {
        SInt32 iCurrent = pPlayer->GetActorValue(ActorValue::FATIGUE) < 0 ? 0 : pPlayer->GetActorValue(ActorValue::FATIGUE);
        fFatigue = iCurrent / fFatigue;
    }
    pFatigue->Set(Tile::eUser0, fFatigue);
    float health = 100.0f;
    ItemChange* pweap = pPlayer->GetCurrentAIProcess()->GetCurrentWeapon(true);
    if (pweap)
        health = pweap->GetItemHealth(true);
    pWeapon->Set(Tile::eUser2, health);
    float ammoCount = 0.0f;
    ItemChange* pammo = pPlayer->GetCurrentAIProcess()->GetCurrentAmmo(true);
    TESObjectWEAP* pweap_obj;
    if (pammo && pweap && (pweap_obj = (TESObjectWEAP*)pweap->GetContainerObject()) != 0 && (UInt8)pweap_obj->GetWeaponType() == WEAPON_MARKSMAN_BOW)
        ammoCount = pammo->GetCount();
    pWeapon->Set(Tile::eUser3, ammoCount);
    pSpell->Set(Tile::eUser2, (pPlayer->CheckCast((MagicItem*)pPlayer->GetSelectedSpell(), 0, 0, 0) == true) + 1);
}

// FUNCTION PC1.2.1 0x005A6850 XB1.2.1 ? PC1.2 0x005A6720 PC1.1 0x00598E30 PC1.0 0x00598FF0 XB1.0 ?.
HUDMainMenu::~HUDMainMenu()
{
    DeleteActiveEffectIcons();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A65B0 XB1.2.1 0x82314848 PC1.2 0x005A6480 PC1.1 0x00598740 PC1.0 0x00598900 XB1.0 ?.
void HUDMainMenu::SetLocationText(const HUDTravelLocData& aLocationData)
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu);
    if (!ptile || !ptile->GetMenu())
        return;
    HUDMainMenu* pme = (HUDMainMenu*)ptile->GetMenu();
    if (aLocationData.bInRange && aLocationData.pMarker != g_pLastMapMarker)
    {
        g_pLastMapMarker = aLocationData.pMarker;
        if (g_pLastMapMarker && g_pLastMapMarker->GetMapMarkerData())
        {
            ptile->Set(Tile::eUser8, ((TESModel*)aLocationData.pMarker->GetMapMarkerData())->TESModel::GetModel());
            ptile->AddFadeControl(Tile::eUser7, ptile->GetFloat(Tile::eUser7), 192.0f, 0.25f);
            pme->uiKillRegionDisplay = GetTickCount() + 5000;
        }
        return;
    }
    if (!aLocationData.bInRange && aLocationData.pMarker == g_pLastMapMarker)
    {
        g_pLastMapMarker = 0;
        return;
    }
    if (aLocationData.bForceLastLocation)
        g_pLastMapMarker = aLocationData.pMarker;
}

// FUNCTION PC1.2.1 0x005A57E0 XB1.2.1 0x82314C50 PC1.2 0x005A56B0 PC1.1 0x00598840 PC1.0 0x00598A00 XB1.0 ?.

template UInt32 NiTLargeArray<HUDEffectIcon*>::Add(HUDEffectIcon* const& element);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A5900 XB1.2.1 0x82311AE8 PC1.2 0x005A57D0 PC1.1 0x00597D80 PC1.0 0x00597F40 XB1.0 ?.
void HUDMainMenu::GrabPlayer(float afXDelta, float afYDelta)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu);
    if (!ptile)
        return;
    HUDMainMenu* pme = dynamic_cast<HUDMainMenu*>(ptile->GetMenu());
    float x, y, z;
    pim->GetPlayer3D()->GetRotate().ToEulerAnglesXYZ(x, y, z);
    NiMatrix3 rot;
    // 1.0/1.1 use float literals throughout (fmul/fld dword), no double widening.
    float fdif = afXDelta * 0.5f;
    z -= fdif * 0.01745329238474369f;
    rot.FromEulerAnglesXYZ(x, y, z);
    pim->GetPlayer3D()->SetRotate(rot);
    float fNearScale = pPlayer->GetScale();
    NiPoint3 zoomed_in;
    zoomed_in.x = 14.0f * fNearScale;
    zoomed_in.y = 70.0f * fNearScale;
    zoomed_in.z = -117.0f * fNearScale;
    float fScale = pPlayer->GetScale();
    NiPoint3 zoomed_out;
    zoomed_out.x = 69.0f * fScale;
    zoomed_out.y = 350.0f * fScale;
    zoomed_out.z = -65.0f * fScale;
    pme->fZoomPos = afYDelta / 400.0f + pme->fZoomPos;
    pme->fZoomPos = ((0.0f) > (((pme->fZoomPos) < (1.0f)) ? (pme->fZoomPos) : (1.0f))) ? (0.0f) : (((pme->fZoomPos) < (1.0f)) ? (pme->fZoomPos) : (1.0f));
    pim->GetPlayer3D()->SetTranslate(zoomed_in + (zoomed_out - zoomed_in) * pme->fZoomPos);
    pim->GetPlayer3D()->Update(0.0f, true);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A6220 XB1.2.1 0x82313E88 PC1.2 0x005A60F0 PC1.1 0x005984F0 PC1.0 0x005986B0 XB1.0 ?.
void HUDMainMenu::UpdateWeaponStatus(SInt32 aiWeaponEquipped)
{
    if (!pWeapon)
        return;
    ItemChange* pitem;
    if (aiWeaponEquipped && pPlayer && pPlayer->GetCurrentAIProcess()
        && (pitem = pPlayer->GetCurrentAIProcess()->GetCurrentWeapon(true)) != 0)
    {
        SInt32 istatusflags = pitem->GetStatusFlags();
        pWeapon->Set(Tile::eUser0, (float)istatusflags);
        pWeapon->Set(Tile::eUser1, pitem->GetStatusIcon(istatusflags));
    }
    else
    {
        pWeapon->Set(Tile::eUser0, 0.0f);
    }
}

#ifdef VIBLIVION
// The head effect's remaining time, set on its icon every frame. While the render thread draws the HUD, main holds it
// here (latest per icon) and RenderThreadSync applies it once the render thread is done: a wait every frame would
// cost the whole overlap whenever an effect is up.
struct HUDIconPending
{
    Tile* pTile;
    float fRemaining;   // -1: disease, no time bar
    float fPct;
};
static HUDIconPending s_akIconPending[8];   // activeFX holds 8 icons at most
static UInt32 s_uiIconPending;

static void HUDApplyIconTime(Tile* apTile, float afRemaining, float afPct)
{
    apTile->Set(Tile::eUser1, afRemaining);
    if (afRemaining < 0.0f)
        return;
    Tile3D* p3D = dynamic_cast<Tile3D*>(Tile::SearchForTileByID(apTile, 0x11));
    if (!p3D)
        return;
    // a new icon's model can be without its sequence yet
    NiControllerSequence* pSeq = p3D->GetCurrentSequence();
    if (pSeq && pSeq->GetArraySize() && pSeq->GetControllerAt(0))
        p3D->SetTime((1.0f - afPct) * pSeq->GetControllerAt(0)->GetEndKeyTime());
}

// Main, the render thread idle: icons removed since are skipped.
void HUDApplyIconPending()
{
    UInt32 uiCount = s_uiIconPending;
    s_uiIconPending = 0;
    if (!uiCount)
        return;
    Tile* pMenuTile = Tile::GetMenuByClass(Interface::eHUDMainMenu);
    HUDMainMenu* pHud = pMenuTile ? (HUDMainMenu*)pMenuTile->GetMenu() : 0;
    if (!pHud)
        return;
    for (UInt32 i = 0; i < uiCount; i++)
    {
        for (UInt32 j = 0; j < pHud->activeFX.m_uiSize; j++)
        {
            if (pHud->activeFX[j] && pHud->activeFX[j]->pTile == s_akIconPending[i].pTile)
            {
                HUDApplyIconTime(s_akIconPending[i].pTile, s_akIconPending[i].fRemaining, s_akIconPending[i].fPct);
                break;
            }
        }
    }
}

static void HUDHoldIconTime(Tile* apTile, float afRemaining, float afPct)
{
    UInt32 i = 0;
    while (i < s_uiIconPending && s_akIconPending[i].pTile != apTile)
        i++;
    if (i == s_uiIconPending)
    {
        if (i == 8)
            return;
        s_uiIconPending++;
    }
    s_akIconPending[i].pTile = apTile;
    s_akIconPending[i].fRemaining = afRemaining;
    s_akIconPending[i].fPct = afPct;
}
#endif

// Adds or removes an active effect on the HUD effect icons.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A7CD0 XB1.2.1 0x82314098 PC1.2 0x005A7B70 PC1.1 0x00599230 PC1.0 0x005993F0 XB1.0 ?.
void HUDMainMenu::UpdateActiveEffectIconList(ActiveEffect* apEffect, bool abDelete)
{
    if (!apEffect || apEffect->GetDuration() == 0.0f || apEffect->FromWornEnchantment())
        return;
    UInt32 uiIndex;
    for (uiIndex = 0; uiIndex < activeFX.m_uiSize; uiIndex++)
    {
        HUDEffectIcon* pNewIcon = activeFX[uiIndex];
        if (pNewIcon && pNewIcon->pFXList && pNewIcon->pFXList->GetItem())
        {
            ActiveEffect* pCurrentEffect = pNewIcon->pFXList->GetItem();
            if (pCurrentEffect->GetEffectSetting()->GetEffectID() == apEffect->GetEffectSetting()->GetEffectID())
            {
                if (!apEffect->GetEffectSetting()->IsFlagSetAny(0x180000) || pCurrentEffect->GetEffectItem()->GetActorValueIndex() == apEffect->GetEffectItem()->GetActorValueIndex())
                    break;
            }
        }
    }
    if (abDelete)
    {
        if (uiIndex < activeFX.m_uiSize)
        {
#ifdef VIBLIVION
            RenderThreadTouch(RT_TOUCH_GENERAL);   // icon set changes: the render thread updates these tiles
#endif
            activeFX[uiIndex]->pFXList->Remove(apEffect);
            if (activeFX[uiIndex]->pFXList->IsEmpty())
            {
                activeFX[uiIndex]->pTile->AddFadeControl(Tile::eAlpha, activeFX[uiIndex]->pTile->GetFloat(Tile::eAlpha), 0.0f, pMenu->GetFloat(Tile::eMenuFade));
                activeFX.IncrementFadeCount();
            }
        }
        return;
    }
    if (uiIndex == activeFX.m_uiSize)
    {
        if (uiIndex >= 8)
            return;
#ifdef VIBLIVION
        RenderThreadTouch(RT_TOUCH_GENERAL);
#endif
        HUDEffectIcon* pNewIcon = new HUDEffectIcon;
        pNewIcon->pFXList = new BSSimpleList<ActiveEffect*>;
        pNewIcon->pTile = RenderTemplate(pActiveFXIcons, "icon_template", 0);
        const char* pcIcon = apEffect->GetEffectItem()->GetEffectSetting()->TESIcon::GetTextureName();
        char picon[260];
        sprintf(picon, "%s\\%s", "Icons", pcIcon);
        pNewIcon->pTile->Set(Tile::eFilename, picon);
        pNewIcon->pTile->Set(Tile::eUser0, (float)uiIndex);
        uiIndex = activeFX.Add(pNewIcon);
        pNewIcon->pTile->UpdateChildren(0);
    }
    if (!activeFX[uiIndex]->pFXList->IsInList(apEffect))
        activeFX[uiIndex]->pFXList->Insert(apEffect, HUDMainMenu::SortFunc);
    if (apEffect != activeFX[uiIndex]->pFXList->m_item)
        return;
#ifdef VIBLIVION
    {
        float fremaining = -1.0f;
        float fpct = 0.0f;
        if (apEffect->GetSpell()->GetSpellType() != MagicSystem::DISEASE)
        {
            fremaining = apEffect->GetDuration() - apEffect->GetElapsedTime();
            fpct = fremaining / apEffect->GetDuration();
        }
        if (RenderThreadBusyOnMain())
            HUDHoldIconTime(activeFX[uiIndex]->pTile, fremaining, fpct);
        else
            HUDApplyIconTime(activeFX[uiIndex]->pTile, fremaining, fpct);
    }
#else
    if (apEffect->GetSpell()->GetSpellType() == MagicSystem::DISEASE)
    {
        activeFX[uiIndex]->pTile->Set(Tile::eUser1, -1.0f);
        return;
    }
    float fremaining = apEffect->GetDuration() - apEffect->GetElapsedTime();
    float fDuration = apEffect->GetDuration();
    activeFX[uiIndex]->pTile->Set(Tile::eUser1, fremaining);
    Tile3D* p3D = dynamic_cast<Tile3D*>(Tile::SearchForTileByID(activeFX[uiIndex]->pTile, 0x11));
    if (p3D)
    {
        float fpct = fremaining / fDuration;
        p3D->SetTime((1.0f - fpct) * p3D->GetCurrentSequence()->GetControllerAt(0)->GetEndKeyTime());
    }
#endif
}

void (Error)(const char* format, ...);
// GLOBAL PC1.2.1 0x00B33D84 XB1.2.1 ? PC1.2 0x00B33D84 PC1.1 0x00AEE898 PC1.0 0x00AD7E98 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHandToHandIcon;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A6B00 XB1.2.1 0x82311310 PC1.2 0x005A69A0 PC1.1 0x00598F60 PC1.0 0x00599120 XB1.0 ?.
Tile* HUDMainMenu::Create()
{
    if (!InterfaceManager::Instance(false, true) || !InterfaceManager::Instance(false, true)->GetPlayer3D())
        return 0;
    if (Menu* pold_menu_tile = (Menu*)Tile::GetMenuByClass(Interface::eHUDMainMenu))
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\Main\\hud_main_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return 0;
    if (pmenu->GetClass() == 0x3EC)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        HUDMainMenu* pme = dynamic_cast<HUDMainMenu*>(pmenu);
        if (!pme->IsWellFormedMenu())
            Error("Hud Menu Creation Failed... Are your menu and art resources up to date?");
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        pme->UpdateActorValue(ActorValue::HEALTH);
        pme->UpdateActorValue(ActorValue::MAGICKA);
        pme->UpdateActorValue(ActorValue::FATIGUE);
        bool bweapon = false;
        BaseProcess* phigh;
        ItemChange* pitem;
        if (pPlayer && (phigh = pPlayer->GetCurrentAIProcess()) != 0 && !phigh->GetProcessLevel()
            && (pitem = pPlayer->GetCurrentAIProcess()->GetCurrentWeapon(true)) != 0)
        {
            const char* pfilename = TESTexture::GetTextureName(pitem->GetContainerObject(), pPlayer);
            if (strlen(pfilename))
            {
                BSStringT<char> fullIconPath;
                fullIconPath.SPrintF("%s\\%s", "Icons", pfilename);
                Interface::SetHUDWeaponIcon(fullIconPath.m_data);
                bweapon = true;
            }
        }
        pme->pCompassFace->Set(Tile::eUser2, (float)iMapMarkerRevealDistance.uValue.i);
        pme->pCompassFace->Set(Tile::eUser3, (float)iMapMarkerVisibleDistance.uValue.i);
        if (!bweapon)
            Interface::SetHUDWeaponIcon(sHandToHandIcon.uValue.str);
        pme->fZoomPos = 1.0f - ptile->GetFloat(Tile::eUser6) / 100.0f;
        HUDMainMenu::GrabPlayer(0.0f, 0.0f);
        pmenu->PrepForVisibility(1);
        return ptile;
    }
    else if (pmenu->GetMenuTile())
        delete pmenu;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A5B50 XB1.2.1 0x82313368 PC1.2 0x005A5A20 PC1.1 0x00597F50 PC1.0 0x00598110 XB1.0 ?.
void HUDMainMenu::UpdateActorValue(ActorValue::Index aiWhich)
{
    switch (aiWhich)
    {
    case ActorValue::HEALTH:
    {
        float fMax = pPlayer->GetBaseActorValue(ActorValue::HEALTH) + pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::HEALTH) < 0.0f ? 0.0f : pPlayer->GetBaseActorValue(ActorValue::HEALTH) + pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::HEALTH);
        if (fMax)
        {
            SInt32 iCur = pPlayer->GetActorValue(ActorValue::HEALTH) < 0 ? 0 : pPlayer->GetActorValue(ActorValue::HEALTH);
            pHealth->Set(Tile::eUser0, (float)iCur / fMax);
        }
        else
            pHealth->Set(Tile::eUser0, 0.0f);
        break;
    }
    case ActorValue::MAGICKA:
    {
        float fMax = pPlayer->GetBaseActorValue(ActorValue::MAGICKA) + pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::MAGICKA) < 0.0f ? 0.0f : pPlayer->GetBaseActorValue(ActorValue::MAGICKA) + pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::MAGICKA);
        if (fMax)
        {
            SInt32 iCur = pPlayer->GetActorValue(ActorValue::MAGICKA) < 0 ? 0 : pPlayer->GetActorValue(ActorValue::MAGICKA);
            pMagic->Set(Tile::eUser0, (float)iCur / fMax);
        }
        else
            pMagic->Set(Tile::eUser0, 0.0f);
        break;
    }
    case ActorValue::FATIGUE:
    {
        float fMax = pPlayer->GetBaseActorValue(ActorValue::FATIGUE) + pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::FATIGUE) < 0.0f ? 0.0f : pPlayer->GetBaseActorValue(ActorValue::FATIGUE) + pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::FATIGUE);
        if (fMax)
        {
            SInt32 iCur = pPlayer->GetActorValue(ActorValue::FATIGUE) < 0 ? 0 : pPlayer->GetActorValue(ActorValue::FATIGUE);
            pFatigue->Set(Tile::eUser0, (float)iCur / fMax);
        }
        else
            pFatigue->Set(Tile::eUser0, 0.0f);
        break;
    }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A55A0 XB1.2.1 ? PC1.2 0x005A5410 PC1.1 0x00597BF0 PC1.0 0x00597DB0 XB1.0 ?.
bool HUDMainMenu::IsWellFormedMenu()
{
    if (!pBackground || !pHealth || !pMagic || !pFatigue || !pWeapon || !pSpell || !pCompass || !pCompassFace
        || !pFrame || !pBrackets)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void IconArray::DecrementFadeCount()
{
    --ucNumFading;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt8 IconArray::GetFadeCount() const
{
    return ucNumFading;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void IconArray::IncrementFadeCount()
{
    ++ucNumFading;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
TESObjectREFR* PlayerCharacter::GetPlayerWorldMapMarkerDoor()
{
    return pPlayerMapMarkerDoor;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A5E00 XB1.2.1 0x82313688 PC1.2 0x005A5CD0 PC1.1 0x00598270 PC1.0 0x00598430 XB1.0 ?.
void HUDMainMenu::SetBrackets(SInt32 aiPosition)
{
    Tile* pme = (Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu);
    if (!pme)
        return;
    pme->Set(Tile::eUser5, pme->GetFloat(Tile::eUser4));
    pme->Set(Tile::eUser4, (float)aiPosition);
    if (pme->GetMenu() && ((HUDMainMenu*)pme->GetMenu())->pBrackets)
        ((Tile3D*)((HUDMainMenu*)pme->GetMenu())->pBrackets)->SetTime(-1.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A5E80 XB1.2.1 0x823137A8 PC1.2 0x005A5D50 PC1.1 0x005989C0 PC1.0 0x00598B80 XB1.0 ?.
void HUDMainMenu::ClickBars()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu);
    if (pTile && !Interface::GetStatsMenuVisible())
    {
        Interface::SetStatsMenuVisible(true, false);
        pTile->Set(Tile::eUser5, pTile->GetFloat(Tile::eUser4));
        pTile->Set(Tile::eUser4, 1.0f);
        ((HUDMainMenu*)pTile->GetMenu())->PlayBracketSound();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A5EF0 XB1.2.1 0x823138A0 PC1.2 0x005A5DC0 PC1.1 0x00598A30 PC1.0 0x00598BF0 XB1.0 ?.
void HUDMainMenu::ClickWeapon()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu);
    if (pTile && !Interface::GetInventoryMenuVisible())
    {
        Interface::SetInventoryMenuVisible(true, false);
        pTile->Set(Tile::eUser5, pTile->GetFloat(Tile::eUser4));
        pTile->Set(Tile::eUser4, 2.0f);
        ((HUDMainMenu*)pTile->GetMenu())->PlayBracketSound();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A5F60 XB1.2.1 0x82313998 PC1.2 0x005A5E30 PC1.1 0x00598AA0 PC1.0 0x00598C60 XB1.0 ?.
void HUDMainMenu::ClickSpell()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu);
    if (pTile && !Interface::GetMagicMenuVisible())
    {
        Interface::SetMagicMenuVisible(true, false);
        pTile->Set(Tile::eUser5, pTile->GetFloat(Tile::eUser4));
        pTile->Set(Tile::eUser4, 3.0f);
        ((HUDMainMenu*)pTile->GetMenu())->PlayBracketSound();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A5FD0 XB1.2.1 0x82313A90 PC1.2 0x005A5EA0 PC1.1 0x00598B10 PC1.0 0x00598CD0 XB1.0 ?.
void HUDMainMenu::ClickCompass()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu);
    if (pTile && !Interface::GetMapMenuVisible())
    {
        Interface::SetMapMenuVisible(true, false);
        pTile->Set(Tile::eUser5, pTile->GetFloat(Tile::eUser4));
        pTile->Set(Tile::eUser4, 4.0f);
        ((HUDMainMenu*)pTile->GetMenu())->PlayBracketSound();
    }
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00598820 PC1.0 0x005989E0 XB1.0 ?.
