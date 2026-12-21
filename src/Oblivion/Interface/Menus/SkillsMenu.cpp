// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/SkillsMenu.cpp).
#include "BSShared/BSUtilities.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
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
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ClassMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SkillsMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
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
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
extern SettingT<GameSettingCollection> sMagicDescription;
extern SettingT<GameSettingCollection> sStealthDescription;
extern SettingT<GameSettingCollection> sCombatImage;
extern SettingT<GameSettingCollection> sMagicImage;
extern SettingT<GameSettingCollection> sStealthImage;

// FUNCTION PC1.2.1 0x005D56F0 XB1.2.1 0x82357ED0 PC1.2 0x005D54C0 PC1.1 0x005C6280 PC1.0 0x005C64D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1475B XB1.2.1 ? PC1.2 0x00B1475B PC1.1 0x00AD518B PC1.0 0x00ABFB9B XB1.0 ?. Name src: inferred
static bool g_bSkillsMenuCreated;

// FUNCTION PC1.2.1 0x005D5610 XB1.2.1 ? PC1.2 0x005D53E0 PC1.1 0x005C5E80 PC1.0 0x005C60D0 XB1.0 ?.
SkillsMenu::SkillsMenu()
{
    pSkillsList = 0;
    pSkillsListScroll = 0;
    pSkillsListMarker = 0;
    pSelectedTile = 0;
    pClassMenu = 0;
    iMode = 0;
    iValue = 0;
    iNumToSelect = 1;
    g_bSkillsMenuCreated = true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D5650 XB1.2.1 0x82358878 PC1.2 0x005D5420 PC1.1 0x005C5F50 PC1.0 0x005C61A0 XB1.0 ?.
void SkillsMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 0x1:
        pSkillsList = apTile;
        break;
    case 0x3:
        pSkillsListMarker = apTile;
        break;
    case 0x2:
        pSkillsListScroll = apTile;
        break;
    case 0x4:
        pDoneButton = apTile;
        break;
    case 0x5:
        pBackButton = apTile;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D61D0 XB1.2.1 0x82358E70 PC1.2 0x005D5FA0 PC1.1 0x005C66B0 PC1.0 0x005C6840 XB1.0 ?.
void SkillsMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0x63)
    {
        UpdateDataDisplay((SInt32)apTarget->GetFloat(Tile::eUser2));
#ifndef XENON
        InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
#endif
    }
#ifndef XENON
    else if (aiID == 4 || aiID == 5 || aiID == 6 || (aiID == 7 && this->pMenu->GetFloat(Tile::eUser9) == 2.0f))
        InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D6250 XB1.2.1 0x82358EE8 PC1.2 0x005D6020 PC1.1 0x005C6730 PC1.0 0x005C68C0 XB1.0 ?.
void SkillsMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0x63 && NumSelected() > 0)
        UpdateDataDisplay(-1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D5790 XB1.2.1 0x82358F28 PC1.2 0x005D5560 PC1.1 0x005C5FB0 PC1.0 0x005C6200 XB1.0 ?.
void SkillsMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 3)
    {
        InterfaceManager* pInterfaceManager = InterfaceManager::Instance(false, true);
        float fMax = pSkillsListScroll->GetFloat(Tile::eUser2);
        float fMin = this->pSkillsListScroll->GetFloat(Tile::eUser1);
        int v = pInterfaceManager->GetCursorY();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        double offset = (float)v - this->pSkillsListScroll->GetRealY();
        float frac = offset / this->pSkillsListScroll->GetFloat(Tile::eHeight);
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
        float offset = (float)v - this->pSkillsListScroll->GetRealY();
        float frac = offset / this->pSkillsListScroll->GetFloat(Tile::eHeight);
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
        this->pSkillsListScroll->Set(Tile::eUser5, -1000000000.0f);
        this->pSkillsListScroll->Set(Tile::eUser5, (float)result);
        this->pSkillsListScroll->Set(Tile::eUser5, 0.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D5930 XB1.2.1 0x82359160 PC1.2 0x005D5700 PC1.1 0x005C6160 PC1.0 0x005C63B0 XB1.0 ?.
void SkillsMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    if (pSkillsListScroll)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        SInt32 scroll = (SInt32)pim->GetMouseWheel() / 120;
        float f7 = this->pSkillsListScroll->GetFloat(Tile::eUser7);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        double positionD = f7;
#else
        float positionD = f7;
#endif
        float f2 = this->pSkillsListScroll->GetFloat(Tile::eUser2);
        if ((positionD < f2 && scroll < 0) || (f7 > 0.0f && scroll > 0))
        {
            this->pSkillsListScroll->Set(Tile::eUser9, (float)-scroll);
            this->pSkillsListScroll->Set(Tile::eUser9, 0.0f);
            InterfaceManager::Instance(false, true)->ClearOverTileTarget(true);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D5AB0 XB1.2.1 0x823592E8 PC1.2 0x005D5880 PC1.1 0x005C6750 PC1.0 0x005C68E0 XB1.0 ?.
void SkillsMenu::DoIdle()
{
    if (Interface::GetTopMenuID() == GetClass() && pClassMenu && pDoneButton)
    {
        if (NumSelected() == iNumToSelect)
        {
            this->pDoneButton->Set(Tile::eUser1, 2.0f);
            this->pDoneButton->Set(Tile::eTarget, 2.0f);
        }
        else
        {
            this->pDoneButton->Set(Tile::eUser1, 1.0f);
            this->pDoneButton->Set(Tile::eTarget, 1.0f);
        }
#ifdef VIBLIVION_SDL
        // The pad hides Done: X continues through the console's continue tile (id 7) once user9 is set.
        this->pMenu->Set(Tile::eUser9, NumSelected() == iNumToSelect ? 2.0f : 1.0f);
#endif
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D6270 XB1.2.1 0x82359470 PC1.2 0x005D6040 PC1.1 0x005C6B90 PC1.0 0x005C6D20 XB1.0 ?.
Tile* SkillsMenu::AddItem(const char* apName, SInt32 aiIndex)
{
    Tile* pnew = RenderTemplate(pSkillsList, "chargen_skill_template", 0);
    if (pnew)
    {
        float fIndex = (float)(SInt32)(this->pSkillsList->GetFloat(Tile::eChildCount) - 1.0f);
        pnew->Set(Tile::eListIndex, fIndex);
        pnew->Set(Tile::eUser0, fIndex);
        char ptext[256];
        for (SInt32 ilistindex = 0; ilistindex < 256; ilistindex++)
        {
            ptext[ilistindex] = apName[ilistindex];
            if (ptext[ilistindex] == ' ')
                ptext[ilistindex] = '_';
            if (!ptext[ilistindex])
                break;
        }
        ptext[255] = 0;
        pnew->SetName(ptext);
        pnew->Set(Tile::eUser1, apName);
        pnew->Set(Tile::eUser2, (float)aiIndex);
        pnew->Set(Tile::eUser3, 1.0f);
        return pnew;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D5D40 XB1.2.1 0x82359A70 PC1.2 0x005D5B10 PC1.1 0x005C64F0 PC1.0 0x005C6740 XB1.0 ?.
void SkillsMenu::SelectCustomTiles()
{
    if (!pSkillsList || !pClassMenu)
        return;
    BSSimpleList<UInt32> valuesToCheck;
    switch (iMode)
    {
    case 0:
        for (SInt32 i = 0; i < 7; i++)
            valuesToCheck.AddHead(this->pClassMenu->tCustomData.eMajSkil[i] + 1);
        break;
    case 1:
        valuesToCheck.AddHead(this->pClassMenu->tCustomData.eFavAttr[0] + 1);
        valuesToCheck.AddHead(this->pClassMenu->tCustomData.eFavAttr[1] + 1);
        break;
    case 2:
        valuesToCheck.AddHead(this->pClassMenu->tCustomData.eSpecial + 1);
        break;
    }
    NiTListItem<Tile*>* pPos = this->pSkillsList->xChildren.m_pkHead;
    while (pPos)
    {
        Tile* ptile = this->pSkillsList->xChildren.GetNext(pPos);
        if (!ptile)
            continue;
        SInt32 iValue = (SInt32)ptile->GetFloat(Tile::eUser2) + 1;
        BSSimpleList<UInt32>* pNode = &valuesToCheck;
        while (pNode && pNode->m_item != (UInt32)iValue)
            pNode = pNode->m_pkNext;
        if (pNode)
        {
            if (this->iMode == 2)
                pSelectedTile = ptile;
            ptile->Set(Tile::eUser3, 2.0f);
        }
        else
            ptile->Set(Tile::eUser3, 1.0f);
    }
}

// GLOBAL PC1.2.1 0x00B38620 XB1.2.1 ? PC1.2 0x00B38620 PC1.1 0x00AF7F48 PC1.0 0x00ADEFE0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSlotsFull;
// GLOBAL PC1.2.1 0x00B38670 XB1.2.1 ? PC1.2 0x00B38670 PC1.1 0x00AF8508 PC1.0 0x00ADF630 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sConfirmBirthsign;
// GLOBAL PC1.2.1 0x00B38CF8 XB1.2.1 ? PC1.2 0x00B38CF8 PC1.1 0x00AF8020 PC1.0 0x00ADF0C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sYes;
// GLOBAL PC1.2.1 0x00B38D00 XB1.2.1 ? PC1.2 0x00B38D00 PC1.1 0x00AF80BC PC1.0 0x00ADF130 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNo;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D5720 XB1.2.1 0x82358790 PC1.2 0x005D54F0 PC1.1 0x005C5EE0 PC1.0 0x005C6130 XB1.0 ?.
void SkillsMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eSkillsMenu);
    if (pTile)
    {
        Menu* pMenu = pTile->GetMenu();
        if (pMenu)
        {
            if (pTile->GetFloat(Tile::eUser3) == 3.0f)
                pPlayer->SetSelectedSpell(0);
            pTile->Set(0x1772, 2.0f);
            pMenu->StartFadeOut();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D5E50 XB1.2.1 0x823588D8 PC1.2 0x005D5C20 PC1.1 0x005C67D0 PC1.0 0x005C6960 XB1.0 ?.
void SkillsMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (Interface::GetTopMenuID() != GetClass())
        return;
    if (aiID == 4 || aiID == 5 || aiID == 6 || (aiID == 7 && this->pMenu->GetFloat(Tile::eUser9) == 2.0f))
    {
        if (pClassMenu)
        {
            switch (iMode)
            {
            case 0:
            case 1:
            {
                ActorValue::Index* chosen = this->iMode == 1 ? this->pClassMenu->tCustomData.eFavAttr : this->pClassMenu->tCustomData.eMajSkil;
                SInt32 i = 0;
                for (NiTListItem<Tile*>* node = pSkillsList->xChildren.m_pkTail; node && i < iNumToSelect; )
                {
                    Tile** element = &node->m_element;
                    node = node->m_pkPrev;
                    Tile* ptile = *element;
                    if (ptile->GetFloat(Tile::eUser3) == 2.0f)
                    {
                        chosen[i] = (ActorValue::Index)(SInt32)ptile->GetFloat(Tile::eUser2);
                        i++;
                    }
                }
                break;
            }
            case 2:
                this->pClassMenu->tCustomData.eSpecial = (SPECIALIZATION)iValue;
                break;
            }
            if (aiID == 4 || (aiID == 7 && this->pMenu->GetFloat(Tile::eUser9) == 2.0f))
            {
                ++this->pClassMenu->eStage;
            }
            else
            {
                if (!--this->pClassMenu->eStage)
                    this->pClassMenu->StartFadeIn();
            }
            this->pClassMenu->iSaveValue[this->iMode] = this->iValue;
            Close();
        }
        else if (this->iMode == 3)
        {
            BirthSign* pbirth = pDataHandler->GetBirthSign(this->iValue);
            if (pbirth)
            {
                BSStringT<char> text;
                text.SPrintF("%s %s?", sConfirmBirthsign.uValue.str, pbirth->GetFullName());
                Interface::CreateMessageMenu(text.m_data, ConfirmBirthsign, 1, sNo.uValue.str, sYes.uValue.str, 0);
            }
        }
        else
        {
            Tile* pmenu_tile = (Tile*)Tile::GetMenuByClass(Interface::eEffectSettingMenu);
            if (pmenu_tile)
            {
                EffectSettingMenu* peffectmenu = dynamic_cast<EffectSettingMenu*>(pmenu_tile->GetMenu());
                if (peffectmenu)
                    peffectmenu->pEffect->data.iActorValue = (ActorValue::Index)this->iValue;
            }
            Close();
        }
        return;
    }
    if (aiID != 0x63)
        return;
    if (this->iNumToSelect == 1)
    {
        if (pSelectedTile)
            this->pSelectedTile->Set(Tile::eUser3, 1.0f);
        if (this->iMode == 3)
            InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
        apTarget->Set(Tile::eUser3, 2.0f);
        this->pSelectedTile = apTarget;
        this->iValue = (SInt32)apTarget->GetFloat(Tile::eUser2);
        UpdateDataDisplay(-1);
        return;
    }
    if (apTarget->GetFloat(Tile::eUser3) == 2.0f)
        apTarget->Set(Tile::eUser3, 1.0f);
    else if (NumSelected() < this->iNumToSelect)
    {
        apTarget->Set(Tile::eUser3, 2.0f);
        this->iValue = (SInt32)apTarget->GetFloat(Tile::eUser2);
        this->pSelectedTile = apTarget;
    }
    else
        Interface::CreateMessageMenu(sSlotsFull.uValue.str, 0, 1, sOk.uValue.str, 0);
    UpdateDataDisplay(-1);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005D5A00 XB1.2.1 0x823599E8 PC1.2 0x005D57D0 PC1.1 0x005C64A0 PC1.0 0x005C66F0 XB1.0 ?.
SInt32 SkillsMenu::NumSelected()
{
    SInt32 i = 0;
    if (pSkillsList)
    {
        NiTListItem<Tile*>* elem = this->pSkillsList->xChildren.m_pkHead;
        while (elem)
        {
            Tile* ptile = this->pSkillsList->xChildren.GetNext(elem);
            if (ptile && ptile->GetFloat(Tile::eUser3) == 2.0f)
                ++i;
        }
    }
    return i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D5A50 XB1.2.1 ? PC1.2 0x005D5820 PC1.1 0x005C6220 PC1.0 0x005C6470 XB1.0 ?.
void SkillsMenu::ConfirmBirthsign()
{
    SkillsMenu* pMenu = dynamic_cast<SkillsMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eSkillsMenu))->GetMenu());
    if (pMenu && Interface::GetMessageMenuResult() == 2)
    {
        pPlayer->SetBirthSign(pDataHandler->GetBirthSign(pMenu->iValue));
        Close();
    }
}

extern SettingT<GameSettingCollection> sCombatDescription;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D5B40 XB1.2.1 0x82359648 PC1.2 0x005D5910 PC1.1 0x005C62A0 PC1.0 0x005C64F0 XB1.0 ?.
void SkillsMenu::UpdateDataDisplay(SInt32 aiValue)
{
    if (aiValue == -1)
        aiValue = iValue;
    if (iMode == 0)
    {
        if (aiValue == -1 && pSkillsList && pSkillsList->xChildren.GetHead())
            aiValue = (SInt32)this->pSkillsList->xChildren.GetTail()->GetFloat(Tile::eUser2);
        TESSkill* pskill = pDataHandler->GetSkill(ActorValue::ToArrayIndex(ActorValue::SKILL, (ActorValue::Index)aiValue));
        if (!pskill)
            return;
        Tile* pTile = pMenu;
        pTile->Set(Tile::eUser1, static_cast<TESDescription*>(pskill)->GetDescription(0, DESC_ID));
        const char* pImage = pskill->GetTextureName();
        this->pMenu->Set(Tile::eUser2, pImage);
    }
    else if (this->iMode == 1)
    {
        SInt32 avWhich = aiValue;
        if (aiValue == -1 && this->pSkillsList && this->pSkillsList->xChildren.GetHead())
            avWhich = (SInt32)this->pSkillsList->xChildren.GetTail()->GetFloat(Tile::eUser2);
        Tile* pTile = pMenu;
        pTile->Set(Tile::eUser1, ActorValue::GetActorValueDesc((ActorValue::Index)avWhich));
        pTile = pMenu;
        pTile->Set(Tile::eUser2, ActorValue::GetActorValueIcon((ActorValue::Index)avWhich));
    }
    else if (this->iMode == 2)
    {
        if (aiValue == 0 || aiValue == -1)
        {
            pMenu->Set(Tile::eUser1, sCombatDescription.uValue.str);
            pMenu->Set(Tile::eUser2, sCombatImage.uValue.str);
        }
        else if (aiValue == 1)
        {
            pMenu->Set(Tile::eUser1, sMagicDescription.uValue.str);
            pMenu->Set(Tile::eUser2, sMagicImage.uValue.str);
        }
        else if (aiValue == 2)
        {
            pMenu->Set(Tile::eUser1, sStealthDescription.uValue.str);
            pMenu->Set(Tile::eUser2, sStealthImage.uValue.str);
        }
    }
    else if (this->iMode == 3)
    {
        BirthSign* pbirth = pDataHandler->GetBirthSign(aiValue);
        if (!pbirth)
            return;
        Tile* pTile = pMenu;
        pTile->Set(Tile::eUser1, static_cast<TESDescription*>(pbirth)->GetDescription(0, DESC_ID));
        const char* pImage = pbirth->GetTextureName();
        pMenu->Set(Tile::eUser2, pImage);
    }
}

// GLOBAL PC1.2.1 0x00B38CF0 XB1.2.1 0x82A73CBC PC1.2 0x00B38CF0 PC1.1 0x00AF78D8 PC1.0 0x00ADE800 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOk;
// GLOBAL PC1.2.1 0x00B38D38 XB1.2.1 ? PC1.2 0x00B38D38 PC1.1 0x00AF8030 PC1.0 0x00ADF0D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sDone;
// GLOBAL PC1.2.1 0x00B38630 XB1.2.1 ? PC1.2 0x00B38630 PC1.1 0x00AF8368 PC1.0 0x00ADF3A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMajorSkills;
// GLOBAL PC1.2.1 0x00B38638 XB1.2.1 ? PC1.2 0x00B38638 PC1.1 0x00AF7E14 PC1.0 0x00ADF498 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sFavoredAttributes;
// GLOBAL PC1.2.1 0x00B38640 XB1.2.1 ? PC1.2 0x00B38640 PC1.1 0x00AF84E8 PC1.0 0x00ADE860 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSpecialization;
// GLOBAL PC1.2.1 0x00B385D8 XB1.2.1 ? PC1.2 0x00B385D8 PC1.1 0x00AF8390 PC1.0 0x00ADF410 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCombatName;
// GLOBAL PC1.2.1 0x00B385E0 XB1.2.1 ? PC1.2 0x00B385E0 PC1.1 0x00AF7CEC PC1.0 0x00ADF3F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMagicName;
// GLOBAL PC1.2.1 0x00B385E8 XB1.2.1 ? PC1.2 0x00B385E8 PC1.1 0x00AF81F8 PC1.0 0x00ADF258 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sStealthName;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005D6390 XB1.2.1 0x82357F38 PC1.2 0x005D6160 PC1.1 0x005C6CC0 PC1.0 0x005C6E50 XB1.0 ?.
Tile* SkillsMenu::Create(SInt32 aiValue, SInt32 aiMode)
{
    Menu* pold_menu_tile = (Menu*)Tile::GetMenuByClass(Interface::eSkillsMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\CharGen\\skills_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (pmenu)
    {
        if (pmenu->GetClass() == 0x408)
        {
            pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
            SkillsMenu* pme = dynamic_cast<SkillsMenu*>(pmenu);
            if (!pme->IsWellFormedMenu())
            {
                Warning("Attribute Menu Creation Failed... Are your menu and art resources up to date?");
                return 0;
            }
            if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
                ptile->Set(Tile::eDepth, ftop_depth);
            Tile* pmenu_tile = (Tile*)Tile::GetMenuByClass(Interface::eClassMenu);
            pme->pClassMenu = pmenu_tile ? dynamic_cast<ClassMenu*>(pmenu_tile->GetMenu()) : 0;
            if (pme->pClassMenu)
            {
                ptile->Set(Tile::eUser8, 2.0f);
                pme->pDoneButton->Set(Tile::eUser0, sOk.uValue.str);
            }
            else
            {
                ptile->Set(Tile::eUser8, 1.0f);
                pme->pDoneButton->Set(Tile::eUser0, sDone.uValue.str);
            }
            pme->iValue = aiValue;
            pme->iMode = aiMode;
            if (aiMode == 0)
            {
                ptile->Set(Tile::eUser3, 0.0f);
                if (pme->pClassMenu)
                {
                    ptile->Set(Tile::eUser5, sMajorSkills.uValue.str);
                    pme->iNumToSelect = 7;
                }
                else
                    ptile->Set(Tile::eUser4, 1.0f);
                Tile* ptarget = 0;
                BSSimpleList<UInt32> skillList;
                for (SInt32 a = 0; a < 0x15; a++)
                    skillList.Insert(ActorValue::ToActorValue(ActorValue::SKILL, a), (int (*)(UInt32, UInt32))SkillsMenu::SortFunc);
                for (BSSimpleList<UInt32>* pnode = &skillList; pnode; pnode = pnode->m_pkNext)
                {
                    ActorValue::Index xindex = (ActorValue::Index)pnode->m_item;
                    Tile* pnew = pme->AddItem(ActorValue::GetActorValueName(xindex), xindex);
                    if (!ptarget || xindex == pme->iValue)
                        ptarget = pnew;
                }
                if (pme->pClassMenu)
                    pme->SelectCustomTiles();
                else if (ptarget)
                {
                    pme->DoClick((SInt32)ptarget->GetFloat(Tile::eID), ptarget);
                    ptarget->Set(Tile::eXDefault, 2.0f);
                }
            }
            else if (aiMode == 1)
            {
                ptile->Set(Tile::eUser3, 1.0f);
                if (pme->pClassMenu)
                {
                    ptile->Set(Tile::eUser5, sFavoredAttributes.uValue.str);
                    pme->iNumToSelect = 2;
                }
                else
                    ptile->Set(Tile::eUser4, 1.0f);
                Tile* ptarget = 0;
                for (SInt32 a = 0; a < 8; a++)
                {
                    ActorValue::Index xindex = ActorValue::ToActorValue(ActorValue::ATTRIBUTE, a);
                    Tile* pnew = pme->AddItem(ActorValue::GetActorValueName(xindex), xindex);
                    if (!ptarget || xindex == pme->iValue)
                        ptarget = pnew;
                }
                if (pme->pClassMenu)
                    pme->SelectCustomTiles();
                else if (ptarget)
                {
                    pme->DoClick((SInt32)ptarget->GetFloat(Tile::eID), ptarget);
                    ptarget->Set(Tile::eXDefault, 2.0f);
                }
            }
            else if (aiMode == 2)
            {
                ptile->Set(Tile::eUser3, 2.0f);
                ptile->Set(Tile::eUser5, sSpecialization.uValue.str);
                pme->AddItem(sCombatName.uValue.str, 0);
                pme->AddItem(sMagicName.uValue.str, 1);
                pme->AddItem(sStealthName.uValue.str, 2);
                pme->SelectCustomTiles();
            }
            else if (aiMode == 3)
            {
                Tile* ptarget = 0;
                ptile->Set(Tile::eUser3, 3.0f);
                ptile->Set(Tile::eUser4, 1.0f);
                BirthSign*psign = pPlayer->GetBirthSign();
                BSSimpleList<BirthSign*>* pbirthlist = (BSSimpleList<BirthSign*>*)pDataHandler->GetBirthSignList();
                while (pbirthlist && !pbirthlist->IsEmpty())
                {
                    BirthSign* pbirth = pbirthlist->m_item;
                    Tile* pnew = pme->AddItem(pbirth->GetFullName(), pbirth->GetFormID());
                    if (!ptarget || psign == pbirth)
                        ptarget = pnew;
                    pbirthlist = pbirthlist->m_pkNext;
                }
                if (ptarget)
                {
                    pme->DoClick((SInt32)ptarget->GetFloat(Tile::eID), ptarget);
                    ptarget->Set(Tile::eXDefault, 2.0f);
                }
            }
            pme->UpdateDataDisplay(-1);
            pmenu->PrepForVisibility(0);
            return ptile;
        }
        if (pmenu->GetMenuTile())
            delete pmenu;
    }
    return 0;
}


// Compares the names of two actor values.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D56C0 XB1.2.1 0x82359FA0 PC1.2 0x005D5490 PC1.1 0x005C5E50 PC1.0 0x005C60A0 XB1.0 ?.
int SkillsMenu::SortFunc(ActorValue::Index auiFirst, ActorValue::Index auiSecond)
{
    const char* pSecond = ActorValue::GetActorValueName(auiSecond);
    const char* pFirst = ActorValue::GetActorValueName(auiFirst);
    return _mbscmp((const unsigned char*)pFirst, (const unsigned char*)pSecond);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<BirthSign*>* TESDataHandler::GetBirthSignList()
{
    return &listBirthSigns;
}
