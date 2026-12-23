// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/InventoryChanges.cpp).
#include "BSHavok/bhkBlendController.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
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
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/Animation.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/CombatFormulas.h"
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
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/TESScriptCompiler.h"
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
#include "Oblivion/AI/LowProcess.h"
#include "TESShared/Package.h"
#include "TESShared/TESForm.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include <malloc.h>
#include "BSShared/BSTPersistentList.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#include "SDK/zlib/zlib121/zlib.h"
#include <stdio.h>
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESObject.h"
#include <time.h>
#include "Oblivion/Interface/Menus/EnchantmentMenu.h"
#include "Oblivion/Interface/Menus/SkillsMenu.h"
#include "Oblivion/Interface/Menus/SpellMakingMenu.h"
#include "TESShared/ActorValue.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/SpellItem.h"
#include "BSShared/BSAssert.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Misc/SeenData.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESAttributes.h"
#include "TESShared/TESEyes.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFlora.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TESHair.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESKey.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/TESModelList.h"
#include "TESShared/TESObjectACTI.h"
#include "TESShared/TESObjectANIO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESProduceForm.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESRaceForm.h"
#include "TESShared/TESReactionForm.h"
#include "TESShared/TESRoad.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESSoundFile.h"
#include "TESShared/TESSpellList.h"
#include "TESShared/TESSubSpace.h"
#include "TESShared/TESTexture.h"
#include "TESShared/GamePlayFormulas.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "TESShared/GlobalFunc.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void InventoryChanges::ResetCachedWeights()
{
    fequippedweight = fcontainerweight = -1.0f;
}

extern SettingT<GameSettingCollection> fScrollCostMult;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESContainer* InventoryChanges::GetOriginalContainer()
{
    return pRef ? pRef->HasContainer() : 0;
}

// FUNCTION PC1.2.1 0x00484470 XB1.2.1 ? PC1.2 0x004842A0 PC1.1 0x0047D330 PC1.0 0x0047D4C0 XB1.0 ?.
ItemChange::~ItemChange()
{
    if (pExtraObjectList)
        this->pExtraObjectList->RemoveAll();
    delete pExtraObjectList;
    pExtraObjectList = 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004845D0 XB1.2.1 0x821B0360 PC1.2 0x00484400 PC1.1 0x0047D480 PC1.0 0x0047D610 XB1.0 ?.
SInt32 ItemChange::GetExtraTotalCount()
{
    SInt32 icount = 0;
    BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList;
    if (pkFirst)
    {
        do
        {
            if (!pkFirst->GetItem())
                break;
            ExtraDataList* pExtra = pkFirst->m_item;
            if (!pExtra->IsExtraDefaultforContainer(false) && !pExtra->GetWorn(false))
                icount += pExtra->GetCount();
            pkFirst = pkFirst->m_pkNext;
        } while (pkFirst);
    }
    return icount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline SInt32 ItemChange::GetAmountDefaultExtra()
{
    SInt32 iCount = 0;
    for (BSSimpleList<ExtraDataList*>* pNode = pExtraObjectList; pNode; pNode = pNode->m_pkNext)
    {
        if (!pNode->m_item)
            break;
        if (pNode->m_item->IsExtraDefaultforContainer(false))
            iCount++;
    }
    return iCount;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484620 XB1.2.1 0x821B03F8 PC1.2 0x00484450 PC1.1 0x0047D4D0 PC1.0 0x0047D660 XB1.0 ?.
SInt32 ItemChange::GetExtraTotalDefaultCount()
{
    SInt32 icount = 0;
    BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList;
    if (pkFirst)
    {
        do
        {
            if (!pkFirst->GetItem())
                break;
            ExtraDataList* pExtra = pkFirst->m_item;
            if (pExtra->IsExtraDefaultforContainer(false))
                icount += pExtra->GetCount();
            pkFirst = pkFirst->m_pkNext;
        } while (pkFirst);
    }
    return icount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00484700 XB1.2.1 0x821B05B0 PC1.2 0x00484530 PC1.1 0x0047D5B0 PC1.0 0x0047D740 XB1.0 ?.
bool ItemChange::IsWornStolen()
{
    for (BSSimpleList<ExtraDataList*>* pNode = pExtraObjectList; pNode; pNode = pNode->m_pkNext)
    {
        if (!pNode->GetItem())
            break;
        ExtraDataList* pList = pNode->m_item;
        if (pList->GetOwner() && pList->GetWorn(false))
            return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00484740 XB1.2.1 ? PC1.2 0x00484570 PC1.1 0x0047D5F0 PC1.0 0x0047D780 XB1.0 ?.
SInt32 ItemChange::NumberLeveledExtra()
{
    SInt32 iCount = 0;
    BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList;
    if (pkFirst)
    {
        do
        {
            ExtraDataList* pList = pkFirst->m_item;
            if (!pList)
                break;
            if (pList->HasLeveledItem())
                iCount += pList->GetCount();
            pkFirst = pkFirst->m_pkNext;
        } while (pkFirst);
    }
    return iCount;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484660 XB1.2.1 0x821B0478 PC1.2 0x00484490 PC1.1 0x0047D510 PC1.0 0x0047D6A0 XB1.0 ?.
SInt32 ItemChange::GetAmountNonDefaultExtra()
{
    SInt32 icount = 0;
    BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList;
    while (pkFirst && pkFirst->GetItem())
    {
        ExtraDataList* pExtra = pkFirst->m_item;
        if (!pExtra->IsExtraDefaultforContainer(false))
            icount++;
        pkFirst = pkFirst->m_pkNext;
        if (pExtra->ItemsInList() == 1 && pExtra->GetCount() > 1)
        {
            pExtra->RemoveCount();
            this->pExtraObjectList->Remove(pExtra);
            delete pExtra;
            pkFirst = pExtraObjectList;
            icount = 0;
        }
    }
    return icount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004842E0 XB1.2.1 ? PC1.2 0x004840F0 PC1.1 0x0047D200 PC1.0 0x0047D390 XB1.0 ?.
SInt32 ItemChange::GetItemValue()
{
    return TESValueForm::GetFormValue(pContainerObj);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484B70 XB1.2.1 0x821B1118 PC1.2 0x004849A0 PC1.1 0x0047DA00 PC1.0 0x0047DB90 XB1.0 ?.
TESForm* ItemChange::GetItemOwnership()
{
    BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList;
    if (pkFirst && pkFirst->GetItem())
    {
        ExtraDataList* pextra = pkFirst->GetItem();
        if (pextra->GetOwner())
            return pextra->GetOwner();
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00484F80 XB1.2.1 0x821B18C8 PC1.2 0x00484DB0 PC1.1 0x0047DE00 PC1.0 0x0047DF90 XB1.0 ?.
float ItemChange::GetModifiedAttackDamage(Actor* apActor, float afDamageMultiplier)
{
    float fvalue = -1.0f;
    TESForm* pType = pContainerObj;
    UInt8 ucType = pType->GetFormType();
    if (ucType == 0x21)
    {
        float fluck = apActor->GetActorFloatValue(ActorValue::LUCK);
        float ffatigue = apActor->GetFatiguePercentage();
        TESObjectWEAP* pweap = (TESObjectWEAP*)this->pContainerObj;
        float fstrength;
        if ((UInt8)pweap->GetWeaponType() == WEAPON_MARKSMAN_BOW)
            fstrength = apActor->GetActorFloatValue(ActorValue::AGILITY);
        else
            fstrength = apActor->GetActorFloatValue(ActorValue::STRENGTH);
        float fskill = apActor->GetActorFloatValue(pweap->GetWeaponSkill());
        SInt32 fattack = pweap->GetAttackDamage();
        float fcondition = GetItemHealth(false) / TESHealthForm::GetFormHealth(pweap);
        fvalue = CombatFormulas::CalcWeaponDamage(fskill, fluck, fstrength, ffatigue, fattack, fcondition, afDamageMultiplier, false);
    }
    else if (ucType == 0x22)
    {
        float fluck = apActor->GetActorFloatValue(ActorValue::LUCK);
        float fAgility = apActor->GetActorFloatValue(ActorValue::AGILITY);
        float ffatigue = apActor->GetFatiguePercentage();
        float fskill = apActor->GetActorFloatValue(ActorValue::MARKSMAN);
        SInt32 fattack = ((TESAmmo*)pType)->GetAttackDamage();
        fvalue = CombatFormulas::CalcWeaponDamage(fskill, fluck, fAgility, ffatigue, fattack, 1.0f, afDamageMultiplier, false);
    }
    return fvalue + apActor->GetActorValue(ActorValue::ATTACK_BONUS);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00485150 XB1.2.1 0x82353A28 PC1.2 0x00484F80 PC1.1 0x0047D210 PC1.0 0x0047D3A0 XB1.0 ?.
SInt32 ItemChange::GetTypeforMenu()
{
    switch (pContainerObj->GetFormType())
    {
    case WEAP_ID:
    case AMMO_ID:
        return 1;
    case ARMO_ID:
    case CLOT_ID:
        return 2;
    case APPA_ID:
    case INGR_ID:
    case ALCH_ID:
        return 4;
    }
    return 8;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004846D0 XB1.2.1 ? PC1.2 0x00484500 PC1.1 0x0047D580 PC1.0 0x0047D710 XB1.0 ?.
bool ItemChange::IsEnChanted()
{
    for (BSSimpleList<ExtraDataList*>* pNode = pExtraObjectList; pNode; pNode = pNode->m_pkNext)
    {
        if (!pNode->m_item)
            return false;
        if (pNode->m_item->HasLeveledItem())
            return true;
    }
    return false;
}

// FUNCTION PC1.2.1 0x004894D0 XB1.2.1 0x821B3720 PC1.2 0x00489300 PC1.1 0x004857B0 PC1.0 0x00485940 XB1.0 ?.
InventoryChanges::~InventoryChanges()
{
    BSSimpleList<ItemChange*>* pkFirst = pListofChanges;
    while (pkFirst)
    {
        if (!pkFirst->GetItem())
            break;
        ItemChange* pitem = pkFirst->m_item;
        pkFirst = pkFirst->m_pkNext;
        pitem->DeleteAllExtra();
        if (pitem->pExtraObjectList)
            pitem->pExtraObjectList->RemoveAll();
        operator delete(pitem->pExtraObjectList);
        pitem->pExtraObjectList = 0;
        operator delete(pitem);
    }
    this->pListofChanges->RemoveAll();
    if (pRef)
        this->pRef->RemoveChange(CHANGE_REFR_INVENTORY);
    operator delete(pListofChanges);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00485FA0 XB1.2.1 0x821B4320 PC1.2 0x00485DD0 PC1.1 0x0047F450 PC1.0 0x0047F5E0 XB1.0 ?.
ExtraDataList* InventoryChanges::WearingObject(TESBoundObject* apObj, bool bshouldwear)
{
    BSSimpleList<ItemChange*>* node = pListofChanges;
    BSSimpleList<ExtraDataList*>* pkFirst;
    ExtraDataList* pExtra;
    bool searching = true;
    while (node)
    {
        if (!searching)
            break;
        ItemChange* pitem = node->m_item;
        if (pitem && pitem->GetContainerObject() == apObj)
            searching = false;
        else
            node = node->m_pkNext;
    }
    if (node && node->m_item)
    {
        for (pkFirst = node->m_item->pExtraObjectList; pkFirst; pkFirst = pkFirst->m_pkNext)
        {
            pExtra = pkFirst->m_item;
            if (!pExtra)
                break;
            if (pExtra->GetWorn(false))
                return pExtra;
            if (pExtra->GetLeveledCreature() && bshouldwear)
            {
                pExtra->SetWorn(true, false);
                return pExtra;
            }
        }
    }
    return 0;
}

// Moves the extra data of the first extra list of an entry into the next one until the entry has no more lists
// than items, then drops the lists that have no extra data left.
// Fixes the inventory after loading: for the base container items and then for every changed entry, full health
// is dropped from the extra lists, gold stays unsplit for the player, extra lists that appear twice get a copy
// with their own script locals, the scripted items get extra lists with running scripts, worn weapons keep their
// counts, and surplus extra lists are merged.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00491CE0 XB1.2.1 0x821BE538 PC1.2 0x00491B10 PC1.1 0x00489F50 PC1.0 0x0048A080 XB1.0 ?.
void InventoryChanges::CleanUpBadData()
{
    InventoryChanges* pThis = this;
    TESContainer* pContainer = GetOriginalContainer();
    for (BSSimpleList<ContainerObject*>* pList = pContainer->GetObjectList(); pList; pList = pList->m_pkNext)
    {
        if (pList->IsEmpty())
            break;
        TESBoundObject* pObj = pList->m_item->pObj;
        TESLevItem* pleveled = dynamic_cast<TESLevItem*>((TESBoundObject*)pObj);
        TESBipedModelForm* pbipedform = TESBipedModelForm::GetFormAsBipedModel(pObj);
        if (!pObj || pleveled || (pbipedform && !pbipedform->GetPlayable()))
            continue;
        ItemChange* pInventoryItem = pThis->GetObjectInList(pObj, true, 0);
        if (pInventoryItem)
        {
            TESHealthForm* phealth = dynamic_cast<TESHealthForm*>(pInventoryItem->GetContainerObject());
            if (phealth)
            {
                BSSimpleList<ExtraDataList*>* pNode = pInventoryItem->pExtraObjectList;
                while (pNode)
                {
                    ExtraDataList* pExtraList = pNode->m_item;
                    if (!pExtraList)
                        break;
                    if (pExtraList->GetHealth() > -1.0f)
                    {
                        double dHealth = pExtraList->GetHealth();
                        if ((float)phealth->GetFormHealth() == dHealth)
                        {
                            pExtraList->RemoveHealth();
                            SInt32 icount = pExtraList->GetCount();
                            pExtraList->RemoveCount();
                            if (pExtraList->IsExtraListEmpty())
                            {
                                pNode->Remove(pExtraList);
                                delete pExtraList;
                                pNode = pInventoryItem->pExtraObjectList;
                                continue;
                            }
                            pExtraList->SetCount(icount);
                        }
                    }
                    pNode = pNode->m_pkNext;
                }
            }
            if (TESContainer::IsGold(pObj) && pThis->pRef == pPlayer)
            {
                BSSimpleList<ExtraDataList*>* pNode = pInventoryItem->pExtraObjectList;
                if (pNode)
                {
                    ExtraDataList* pExtraList;
                    while (pExtraList = pNode->m_item)
                    {
                        pNode->RemoveHead();
                        if (pExtraList)
                            delete pExtraList;
                    }
                }
            }
            if (pInventoryItem->GetScript())
            {
                BSSimpleList<ExtraDataList*>* pOuter = pInventoryItem->pExtraObjectList;
                while (pOuter)
                {
                    ExtraDataList* pExtraList = pOuter->m_item;
                    if (!pExtraList)
                        break;
                    if (!pExtraList->GetScript())
                    {
                        pOuter = pOuter->m_pkNext;
                        continue;
                    }
                    BSSimpleList<ExtraDataList*>* pInner = pOuter->m_pkNext;
                    while (pInner)
                    {
                        ExtraDataList* pOther = pInner->m_item;
                        if (!pOther)
                            break;
                        if (pExtraList == pOther)
                        {
                            pInner->RemoveHead();
                            ExtraDataList* pCopy = new ExtraDataList;
                            pCopy->SetScript(pExtraList->GetScript());
                            pCopy->SetScriptLocals(pCopy->GetScript()->CloneLocals());
                            TESObjectREFR* pref = new TESObjectREFR;
                            pref->SetTemporary();
                            pExtraList->GetScript()->Run(pref, pCopy->GetScriptLocals(), 0, 0);
                            pInner->Append(pCopy);
                            pInner = pOuter->m_pkNext;
                        }
                        else
                            pInner = pInner->m_pkNext;
                    }
                    pOuter = pOuter->m_pkNext;
                }
            }
        }
        TESScriptableForm* pScriptable = dynamic_cast<TESScriptableForm*>((TESForm*)pObj);
        Script* pScript = pScriptable ? pScriptable->GetFormScript() : 0;
        if (!pInventoryItem)
        {
            if (pScript)
                pThis->InitScripts();
        }
        else
        {
            SInt32 iDelta = pInventoryItem->iNumber;
            if (iDelta >= 0 && pScript)
            {
                BSSimpleList<ExtraDataList*>* pNode = pInventoryItem->pExtraObjectList;
                if (!pNode || pNode->IsEmpty())
                    pThis->InitScripts();
                else
                {
                    SInt32 iMissing = iDelta - pNode->CountItems();
                    while (pNode)
                    {
                        ExtraDataList* pExtraList = pNode->m_item;
                        if (!pExtraList)
                            break;
                        if (pExtraList->GetScript())
                        {
                            pNode = pNode->m_pkNext;
                            continue;
                        }
                        pExtraList->SetScript(pScript);
                        pExtraList->SetScriptLocals(pExtraList->GetScript()->CloneLocals());
                        TESObjectREFR* pref = new TESObjectREFR;
                        pref->SetTemporary();
                        pInventoryItem->GetScript()->Run(pref, pExtraList->GetScriptLocals(), 0, 0);
                        if (pref)
                            delete pref;
                        pNode = pNode->m_pkNext;
                    }
                    pNode = pInventoryItem->pExtraObjectList;
                    for (; iMissing > 0; iMissing--)
                    {
                        ExtraDataList* pExtraList = new ExtraDataList;
                        pExtraList->SetScript(pInventoryItem->GetScript());
                        pExtraList->SetScriptLocals(pExtraList->GetScript()->CloneLocals());
                        TESObjectREFR* pref = new TESObjectREFR;
                        pref->SetTemporary();
                        pScript->Run(pref, pExtraList->GetScriptLocals(), 0, 0);
                        if (pref)
                            delete pref;
                        pNode->AddHead(pExtraList);
                    }
                }
            }
            if (pObj->GetFormType() == AMMO_ID)
            {
                ExtraDataList* pWorn = 0;
                if (pThis->pRef == pPlayer)
                {
                    for (BSSimpleList<ExtraDataList*>* pNode = pInventoryItem->pExtraObjectList; pNode;)
                    {
                        if (!pNode->m_item)
                            break;
                        pWorn = pNode->m_item;
                        pNode = pNode->m_pkNext;
                        pWorn->RemoveOwnership();
                    }
                }
                if (pInventoryItem->GetWorn(false) && !pInventoryItem->IsEnChanted())
                {
                    if (pInventoryItem->iNumber > 0 && pInventoryItem->iNumber >= pList->m_item->i_count)
                        pInventoryItem->iNumber = 0;
                }
                else if (pInventoryItem->GetWorn(false) && pInventoryItem->IsEnChanted())
                {
                    if (pInventoryItem->iNumber < 0)
                        pInventoryItem->SetWorn(false, false, true);
                    if (pInventoryItem->GetAmountNonDefaultExtra() > 1)
                    {
                        for (BSSimpleList<ExtraDataList*>* pNode = pInventoryItem->pExtraObjectList; pNode;)
                        {
                            ExtraDataList* pExtraList = pNode->m_item;
                            if (!pExtraList)
                                break;
                            pNode = pNode->m_pkNext;
                            if (pExtraList->GetWorn(false))
                            {
                                if (!pWorn)
                                {
                                    pWorn = pExtraList;
                                    continue;
                                }
                            }
                            else if (!pWorn)
                                continue;
                            pWorn->RemoveAll(true);
                            pWorn->DuplicateExtraListForContainer(pExtraList);
                            pWorn->SetWorn(true, false);
                            pInventoryItem->pExtraObjectList->RemoveAll();
                            pInventoryItem->pExtraObjectList->AddHead(pWorn);
                        }
                    }
                    if (pInventoryItem->iNumber < pInventoryItem->GetExtraTotalCount())
                        pInventoryItem->iNumber = pInventoryItem->GetExtraTotalCount();
                }
                else if (pInventoryItem->GetWorn(false))
                {
                    if (pInventoryItem->iNumber < pInventoryItem->GetExtraTotalCount())
                        pInventoryItem->iNumber = pInventoryItem->GetExtraTotalCount();
                    else if (pInventoryItem->iNumber > pInventoryItem->GetExtraTotalCount())
                    {
                        for (BSSimpleList<ExtraDataList*>* pNode = pInventoryItem->pExtraObjectList; pNode;)
                        {
                            ExtraDataList* pExtraList = pNode->m_item;
                            if (!pExtraList)
                                break;
                            pNode = pNode->m_pkNext;
                            if (pExtraList->GetWorn(false))
                                pExtraList->SetCount((UInt16)pInventoryItem->iNumber);
                        }
                    }
                }
            }
        }
        SInt32 iBaseCount = pList->m_item->i_count;
        if (iBaseCount < 0)
            iBaseCount = -iBaseCount;
        SInt32 iTotal = pInventoryItem ? pInventoryItem->iNumber + iBaseCount : iBaseCount;
        if (iTotal <= 0 || !pInventoryItem)
            continue;
        BSSimpleList<ExtraDataList*>* pNode = pInventoryItem->pExtraObjectList;
        if (!pNode || !pNode->CountItems())
            continue;
        while ((UInt32)iTotal < pNode->CountItems())
        {
            ExtraDataList* pFirst = pNode->m_item;
            pNode->RemoveHead();
            if (!pFirst)
                continue;
            ExtraDataList* pNext = pNode->m_item;
            if (pNext)
            {
                for (BSExtraData* pData = pFirst->GetHead(); pData; pData = pFirst->GetHead())
                {
                    if (pNext->GetExtraData(pData->GetExtraType()))
                        pFirst->RemoveExtra(pData, true);
                    else
                    {
                        pFirst->RemoveExtra(pData, false);
                        pNext->AddExtra(pData);
                    }
                }
            }
            delete pFirst;
        }
        if (pNode->IsEmpty())
        {
            delete pInventoryItem->pExtraObjectList;
            pInventoryItem->pExtraObjectList = 0;
        }
        else
            pNode = pInventoryItem->pExtraObjectList;
        for (; pNode && pNode->m_item;)
        {
            if (!pNode->m_item)
                break;
            if (pNode->m_item->ItemsInList() >= 1)
            {
                pNode = pNode->m_pkNext;
                continue;
            }
            pNode->RemoveHead();
            BSSimpleList<ExtraDataList*>* pHead = pInventoryItem->pExtraObjectList;
            if (pHead->IsEmpty())
            {
                pNode->RemoveAll();
                delete pNode;
                pInventoryItem->pExtraObjectList = 0;
                break;
            }
            pNode = pHead;
        }
    }
    for (BSSimpleList<ItemChange*>* pListInv = pThis->pListofChanges; pListInv; pListInv = pListInv->m_pkNext)
    {
        if (pListInv->IsEmpty())
            break;
        ItemChange* pInventoryItem = pListInv->m_item;
        SInt32 iBaseCount = 0;
        if (pThis->pRef && pThis->pRef->HasContainer() && pInventoryItem)
            iBaseCount = (pThis->pRef ? pThis->pRef->HasContainer() : 0)->GetObjectCount(pInventoryItem->GetContainerObject());
        SInt32 iTotal = pInventoryItem->iNumber + iBaseCount;
        TESHealthForm* phealth = dynamic_cast<TESHealthForm*>(pInventoryItem->GetContainerObject());
        if (phealth)
        {
            BSSimpleList<ExtraDataList*>* pNode = pInventoryItem->pExtraObjectList;
            while (pNode)
            {
                ExtraDataList* pExtraList = pNode->m_item;
                if (!pExtraList)
                    break;
                if (pExtraList->GetHealth() > -1.0f)
                {
                    double dHealth = pExtraList->GetHealth();
                    if ((float)phealth->GetFormHealth() == dHealth)
                    {
                        pExtraList->RemoveHealth();
                        SInt32 icount = pExtraList->GetCount();
                        pExtraList->RemoveCount();
                        if (pExtraList->IsExtraListEmpty())
                        {
                            pNode->Remove(pExtraList);
                            delete pExtraList;
                            pNode = pInventoryItem->pExtraObjectList;
                            continue;
                        }
                        pExtraList->SetCount(icount);
                    }
                }
                pNode = pNode->m_pkNext;
            }
        }
        SInt32 iExtraTotal = pInventoryItem->GetExtraTotalCount();
        TESBoundObject* pType = pInventoryItem->GetContainerObject();
        if (pInventoryItem->GetScript())
        {
            for (BSSimpleList<ExtraDataList*>* pOuter = pInventoryItem->pExtraObjectList; pOuter; pOuter = pOuter->m_pkNext)
            {
                ExtraDataList* pExtraList = pOuter->m_item;
                if (!pExtraList)
                    break;
                if (!pExtraList || !pExtraList->GetScript())
                    continue;
                BSSimpleList<ExtraDataList*>* pInner = pOuter->m_pkNext;
                while (pInner)
                {
                    ExtraDataList* pOther = pInner->m_item;
                    if (!pOther)
                        break;
                    if (pExtraList == pOther)
                    {
                        pInner->RemoveHead();
                        ExtraDataList* pCopy = new ExtraDataList;
                        pCopy->SetScript(pExtraList->GetScript());
                        pCopy->SetScriptLocals(pCopy->GetScript()->CloneLocals());
                        TESObjectREFR* pref = new TESObjectREFR;
                        pref->SetTemporary();
                        pExtraList->GetScript()->Run(pref, pCopy->GetScriptLocals(), 0, 0);
                        if (pCopy)
                            pInner->AddTail(pCopy);
                        pInner = pOuter->m_pkNext;
                    }
                    else
                        pInner = pInner->m_pkNext;
                }
            }
        }
        if (pInventoryItem->iNumber >= 0)
        {
            TESScriptableForm* pScriptable = dynamic_cast<TESScriptableForm*>((TESForm*)pInventoryItem->GetContainerObject());
            Script* pScript = pScriptable ? pScriptable->GetFormScript() : 0;
            if (pScript)
            {
                BSSimpleList<ExtraDataList*>* pNode = pInventoryItem->pExtraObjectList;
                if (!pNode || pNode->IsEmpty())
                    pThis->InitScripts();
                else
                {
                    SInt32 iMissing = pInventoryItem->iNumber - pNode->ItemsInList();
                    for (; pNode; pNode = pNode->m_pkNext)
                    {
                        ExtraDataList* pExtraList = pNode->m_item;
                        if (!pExtraList)
                            break;
                        if (pExtraList->GetScript())
                            continue;
                        pExtraList->SetScript(pScript);
                        pExtraList->SetScriptLocals(pExtraList->GetScript()->CloneLocals());
                        TESObjectREFR* pref = new TESObjectREFR;
                        pref->SetTemporary();
                        pInventoryItem->GetScript()->Run(pref, pExtraList->GetScriptLocals(), 0, 0);
                    }
                    pNode = pInventoryItem->pExtraObjectList;
                    for (SInt32 i = iMissing; i > 0; i--)
                    {
                        ExtraDataList* pExtraList = new ExtraDataList;
                        pExtraList->SetScript(pInventoryItem->GetScript());
                        pExtraList->SetScriptLocals(pExtraList->GetScript()->CloneLocals());
                        TESObjectREFR* pref = new TESObjectREFR;
                        pref->SetTemporary();
                        pScript->Run(pref, pExtraList->GetScriptLocals(), 0, 0);
                        if (pref)
                            delete pref;
                        pNode->AddHead(pExtraList);
                    }
                }
            }
        }
        if (pType->GetFormType() == AMMO_ID)
        {
            SInt32 iContainerCount = 0;
            if (pThis->pRef && pThis->pRef->HasContainer())
                iContainerCount = (pThis->pRef ? pThis->pRef->HasContainer() : 0)->GetObjectCount(pInventoryItem->GetContainerObject());
            if (pThis->pRef == pPlayer)
            {
                for (BSSimpleList<ExtraDataList*>* pNode = pInventoryItem->pExtraObjectList; pNode;)
                {
                    ExtraDataList* pExtraList = pNode->m_item;
                    if (!pExtraList)
                        break;
                    pNode = pNode->m_pkNext;
                    pExtraList->RemoveOwnership();
                }
            }
            for (BSSimpleList<ExtraDataList*>* pNode = pInventoryItem->pExtraObjectList; pNode; pNode = pNode->m_pkNext)
            {
                if (!pNode->m_item)
                    break;
                if (!pNode->m_item->GetWorn(false))
                    continue;
                SInt32 iSum = 0;
                for (BSSimpleList<ExtraDataList*>* pCount = pInventoryItem->pExtraObjectList; pCount; pCount = pCount->m_pkNext)
                {
                    if (!pCount->m_item)
                        break;
                    iSum += pCount->m_item->GetCount();
                }
                if (pInventoryItem->iNumber + iContainerCount < iSum)
                    pInventoryItem->iNumber = iSum - pInventoryItem->iNumber - iContainerCount;
                else if (pInventoryItem->iNumber + iContainerCount > iSum)
                {
                    for (BSSimpleList<ExtraDataList*>* pWorn = pInventoryItem->pExtraObjectList; pWorn;)
                    {
                        ExtraDataList* pExtraList = pWorn->m_item;
                        if (!pExtraList)
                            break;
                        pWorn = pWorn->m_pkNext;
                        if (pExtraList->GetWorn(false))
                            pExtraList->SetCount((UInt16)pInventoryItem->iNumber);
                    }
                }
                break;
            }
        }
        for (BSSimpleList<ExtraDataList*>* pNode = pInventoryItem->pExtraObjectList; pNode; pNode = pNode->m_pkNext)
        {
            ExtraDataList* pExtraList = pNode->m_item;
            if (!pExtraList)
                break;
            if (pExtraList->GetScript())
                pExtraList->RemoveCount();
        }
        if (TESContainer::IsGold(pType) && pThis->pRef == pPlayer)
        {
            BSSimpleList<ExtraDataList*>* pNode = pInventoryItem->pExtraObjectList;
            if (pNode)
            {
                ExtraDataList* pExtraList;
                while (pExtraList = pNode->m_item)
                {
                    pNode->RemoveHead();
                    if (pExtraList)
                        delete pExtraList;
                }
            }
        }
        if (iTotal > -1 && iTotal < iExtraTotal)
        {
            SInt32 iSum = 0;
            for (BSSimpleList<ExtraDataList*>* pCount = pInventoryItem->pExtraObjectList; pCount; pCount = pCount->m_pkNext)
            {
                if (!pCount->m_item)
                    break;
                iSum += pCount->m_item->GetCount();
            }
            pInventoryItem->iNumber = iSum;
        }
        if (iTotal <= 0)
            continue;
        BSSimpleList<ExtraDataList*>* pNode = pInventoryItem->pExtraObjectList;
        if (!pNode || !pNode->m_item)
            continue;
        while ((UInt32)iTotal < pNode->CountItems())
        {
            ExtraDataList* pFirst = pNode->m_item;
            pNode->RemoveHead();
            if (!pFirst)
                continue;
            ExtraDataList* pNext = pNode->m_item;
            if (pNext)
            {
                for (BSExtraData* pData = pFirst->GetHead(); pData; pData = pFirst->GetHead())
                {
                    if (pNext->GetExtraData(pData->GetExtraType()))
                        pFirst->RemoveExtra(pData, true);
                    else
                    {
                        pFirst->RemoveExtra(pData, false);
                        pNext->AddExtra(pData);
                    }
                }
            }
            delete pFirst;
        }
        if (pNode->IsEmpty())
        {
            delete pInventoryItem->pExtraObjectList;
            pInventoryItem->pExtraObjectList = 0;
        }
        else
            pNode = pInventoryItem->pExtraObjectList;
        while (pNode)
        {
            if (!pNode->m_item)
                break;
            if (pNode->m_item->ItemsInList() >= 1)
            {
                pNode = pNode->m_pkNext;
                continue;
            }
            pNode->RemoveHead();
            BSSimpleList<ExtraDataList*>* pHead = pInventoryItem->pExtraObjectList;
            if (!pHead->IsEmpty())
            {
                pNode = pHead;
                continue;
            }
            pNode->RemoveAll();
            delete pNode;
            pInventoryItem->pExtraObjectList = 0;
            break;
        }
    }
}

extern TESForm* pBlackSoulGem;
// GLOBAL PC1.2.1 0x00B38C28 XB1.2.1 ? PC1.2 0x00B38C28 PC1.1 0x00AF8658 PC1.0 0x00ADF228 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sYouGotNoSoul;


// Node of the stack of an item.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline BSSimpleList<ItemChange*>* FindEntryNode(BSSimpleList<ItemChange*>* node, TESForm* item)
{
    bool searching = true;
    while (node)
    {
        if (!searching)
            break;
        ItemChange* entry = node->m_item;
        if (entry && entry->GetContainerObject() == item)
            searching = false;
        else
            node = node->m_pkNext;
    }
    return node;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484F20 XB1.2.1 0x821B17A8 PC1.2 0x00484D50 PC1.1 0x0047DDA0 PC1.0 0x0047DF30 XB1.0 ?.
Script* ItemChange::GetScript()
{
    for (BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList; pkFirst; pkFirst = pkFirst->m_pkNext)
    {
        if (!pkFirst->GetItem())
            break;
        ExtraDataList* pextra = pkFirst->m_item;
        if (pextra->GetScript())
            return pextra->GetScript();
    }
    return 0;
}

// Creates a reference of a base form in front of a dropper.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0048B080 XB1.2.1 0x821B9178 PC1.2 0x0048AEB0 PC1.1 0x00480C00 PC1.0 0x00480D90 XB1.0 ?.
TESObjectREFR* __stdcall InventoryChanges::DropItemIntoWorld(TESObjectREFR* apRef, TESBoundObject* apObject, SInt32 ainumber,
    TESObjectREFR* apCreatedRef, NiPoint3* apPoint, NiPoint3* apRotate)
{
    float _cA;
    NiPoint3 point;
    if (apPoint)
    {
        point.x = apPoint->x;
        point.y = apPoint->y;
        point.z = apPoint->z;
    }
    else
    {
        float* pDropPos = ((float*)&apRef->GetLocationOnReference());
        point = *(NiPoint3*)pDropPos;
        NiMatrix3 rot;
        NiPoint3 angleOnRef = apRef->GetData()->Angle;
        (_cA = angleOnRef.x, rot.FromEulerAnglesXYZ(_cA, angleOnRef.y, angleOnRef.z));
        NiPoint3 inFrontAndUp;
        inFrontAndUp.x = 0.0f;
        inFrontAndUp.y = 50.0f;
        inFrontAndUp.z = 30.0f;
        point += rot * inFrontAndUp;
    }
    if (!apRotate)
        apRotate = apRef ? &apRef->GetData()->Angle : (NiPoint3*)&NiPoint3::ZERO;
    NiPoint3 angle = *apRotate;
    TESObjectREFR* pObjectRef = pDataHandler->CreateReferenceAtLocation((TESBoundObject*)apObject, point, angle,
        apRef->GetParentCell(), apRef->GetWorldSpace(), apCreatedRef);
    if (ainumber > 1)
        pObjectRef->GetExtra()->SetCount(ainumber);
    pObjectRef->AddChange(CHANGE_REFR_ALL_EXTRA);
    return pObjectRef;
}

// Fills the smallest empty soul gem that holds the soul of an actor; NPC souls need a
// black soul gem.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0048B1D0 XB1.2.1 0x821B9340 PC1.2 0x0048B000 PC1.1 0x00480D30 PC1.0 0x00480EC0 XB1.0 ?.
bool InventoryChanges::SetBestSoulGem(Actor* apActor)
{
    float fHighDesire;
    SOUL_LEVEL psoullevel;
    TESCreature* pCreature = dynamic_cast<TESCreature*>(apActor->GetObjectReference());
    TESNPC* pNpc = dynamic_cast<TESNPC*>(apActor->GetObjectReference());
    if (pCreature)
    {
        psoullevel = pCreature->GetSoul();
        fHighDesire = (float)TESSoulGem::GetSoulLevelValue(psoullevel);
    }
    else
    {
        psoullevel = SOUL_GRAND;
        fHighDesire = (float)TESSoulGem::GetSoulLevelValue(SOUL_GRAND);
    }

    TESSoulGem* pBest = 0;
    for (BSSimpleList<ContainerObject*>* pList = GetOriginalContainer()->GetObjectList(); pList; pList = pList->m_pkNext)
    {
        ContainerObject* pcontainer = pList->m_item;
        if (!pcontainer)
            continue;
        TESSoulGem* papp = dynamic_cast<TESSoulGem*>((TESBoundObject*)pcontainer->pObj);
        if (!papp)
            continue;
        ItemChange* pitem = GetObjectInList(papp, true, 0);
        SInt32 inumber = pcontainer->i_count;
        if (pitem)
            inumber += pitem->iNumber;
        if (papp->GetSoul())
            continue;
        if (pitem)
        {
            if (pList->m_item->i_count >= 0)
                continue;
            inumber = pitem->iNumber;
            BSSimpleList<ExtraDataList*>* pextralist = pitem->pExtraObjectList;
            while (pextralist)
            {
                if (ExtraDataList* pextra = pextralist->m_item)
                {
                    if (!pextra->GetSoul())
                        break;
                    pextralist = pextralist->m_pkNext;
                    inumber--;
                }
            }
        }
        if (inumber <= 0)
            continue;
        if (pNpc && pitem->GetContainerObject() != pBlackSoulGem)
            continue;
        float fDesire = (float)TESSoulGem::GetSoulLevelValue((SOUL_LEVEL)papp->GetSoulCapacity());
        if (fDesire >= fHighDesire)
        {
            if (!pBest || (float)TESSoulGem::GetSoulLevelValue((SOUL_LEVEL)pBest->GetSoulCapacity()) > fDesire)
                pBest = papp;
        }
    }

    TESSoulGem* pTemp = 0;
    for (BSSimpleList<ItemChange*>* pListInv = this->pListofChanges; pListInv; pListInv = pListInv->m_pkNext)
    {
        ItemChange* pitem = pListInv->m_item;
        if (!pitem)
            continue;
        TESSoulGem* papp = dynamic_cast<TESSoulGem*>((TESBoundObject*)pitem->GetContainerObject());
        if (!papp || papp->GetSoul() || !pitem->iNumber)
            continue;
        if (GetOriginalContainer()->HasObject(papp))
            continue;
        SInt32 inumber = pitem->iNumber;
        for (BSSimpleList<ExtraDataList*>* pextralist = pitem->pExtraObjectList; pextralist; pextralist = pextralist->m_pkNext)
        {
            ExtraDataList* pextra = pextralist->m_item;
            if (!pextra || !pextra->GetSoul())
                break;
            inumber -= pextra->GetCount();
        }
        if (inumber <= 0)
            continue;
        if (pNpc && pitem->GetContainerObject() != pBlackSoulGem)
            continue;
        float fDesire = (float)TESSoulGem::GetSoulLevelValue((SOUL_LEVEL)papp->GetSoulCapacity());
        if (fDesire >= fHighDesire)
        {
            if (!pTemp || (float)TESSoulGem::GetSoulLevelValue((SOUL_LEVEL)pTemp->GetSoulCapacity()) > fDesire)
                pTemp = papp;
        }
    }

    if (pTemp && pTemp != pBest)
    {
        if (!pBest || (float)TESSoulGem::GetSoulLevelValue((SOUL_LEVEL)pTemp->GetSoulCapacity()) < (float)TESSoulGem::GetSoulLevelValue((SOUL_LEVEL)pBest->GetSoulCapacity()))
            pBest = pTemp;
    }

    ItemChange* pchange = GetObjectInList(pBest, true, 0);
    ItemChange* ptemp = 0;
    if (pBest)
        ptemp = new ItemChange;
    if (pchange)
    {
        pchange->SetSoul((SOUL_LEVEL)psoullevel);
        return true;
    }
    if (pBest)
    {
        ptemp->pContainerObj = pBest;
        ptemp->iNumber = GetOriginalContainer()->GetObjectCount(pBest);
        ptemp->SetSoul((SOUL_LEVEL)psoullevel);
        AddChangeItem(ptemp, true);
        return true;
    }
    if (pRef->IsActor() && pRef == (TESObjectREFR*)pPlayer)
        Interface::ShowText(sYouGotNoSoul.uValue.str, 0, 1, -1.0f);
    return false;
}

static const SInt32 kMaxScriptInitCount = 0x7FFF;

static SInt32 BoundedScriptInitCount(SInt32 aiCount)
{
    const UInt32 uiCount = aiCount < 0 ? 0u - static_cast<UInt32>(aiCount)
                                       : static_cast<UInt32>(aiCount);
    if (uiCount > kMaxScriptInitCount)
    {
        Warning("InitScripts: item count %d clamped to %d.", aiCount, kMaxScriptInitCount);
        return kMaxScriptInitCount;
    }
    return static_cast<SInt32>(uiCount);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0048E060 XB1.2.1 0x821C2778 PC1.2 0x0048DE90 PC1.1 0x00483D70 PC1.0 0x00483F00 XB1.0 ?.
void InventoryChanges::InitScripts()
{
    for (BSSimpleList<ContainerObject*>* pList = GetOriginalContainer()->GetObjectList();
         pList && !pList->IsEmpty(); pList = pList->m_pkNext)
    {
        ContainerObject* pcont = pList->m_item;
        TESBoundObject* pObj = pcont->pObj;
        TESScriptableForm* scriptable = dynamic_cast<TESScriptableForm*>((TESForm*)pObj);
        Script* pScript = scriptable ? scriptable->GetFormScript() : 0;
        SInt32 tmpcount = BoundedScriptInitCount(pcont->i_count);
        if (!pScript || tmpcount <= 0)
            continue;
        ItemChange* pchange = GetObjectInList(pList->m_item->pObj, true, 0);
        if (!pchange || !pchange->GetScript())
        {
            bool badd = false;
            if (!pchange)
            {
                badd = true;
                pchange = new ItemChange(pcont->pObj, 0);
            }
            if (!pchange->pExtraObjectList)
                pchange->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
            else
            {
                for (BSSimpleList<ExtraDataList*>* plist = pchange->pExtraObjectList; plist; plist = plist->m_pkNext)
                {
                    ExtraDataList* pextra = plist->m_item;
                    if (!pextra)
                        break;
                    if (pextra->GetScript())
                        continue;
                    pextra->SetScript(pScript);
                    pextra->SetScriptLocals(pextra->GetScript()->CloneLocals());
                    TESObjectREFR* pref = new TESObjectREFR;
                    pref->SetTemporary();
                    pScript->Run(pref, pextra->GetScriptLocals(), 0, false);
                    delete pref;
                    tmpcount--;
                }
            }
            for (SInt32 i = tmpcount; i > 0; i--)
            {
                ExtraDataList* pextra = new ExtraDataList;
                pchange->pExtraObjectList->AddHead(pextra);
                pextra->SetCount(1);
                if (pextra && !pextra->GetScript())
                {
                    pextra->SetScript(pScript);
                    pextra->SetScriptLocals(pextra->GetScript()->CloneLocals());
                    TESObjectREFR* pref = new TESObjectREFR;
                    pref->SetTemporary();
                    pScript->Run(pref, pextra->GetScriptLocals(), 0, false);
                    delete pref;
                }
            }
            if (badd)
                AddChangeItem(pchange, true);
        }
        else
        {
            for (BSSimpleList<ExtraDataList*>* plist = pchange->pExtraObjectList; plist; plist = plist->m_pkNext)
            {
                ExtraDataList* pextra = plist->m_item;
                if (!pextra)
                    break;
                TESObjectREFR* pref = new TESObjectREFR;
                pref->SetTemporary();
                pScript->Run(pref, pextra->GetScriptLocals(), 0, false);
                delete pref;
            }
        }
    }
    for (BSSimpleList<ItemChange*>* pList = pListofChanges; pList; pList = pList->m_pkNext)
    {
        ItemChange* pchange = pList->m_item;
        if (!pchange)
            break;
        TESScriptableForm* scriptable = dynamic_cast<TESScriptableForm*>((TESForm*)pchange->GetContainerObject());
        Script* pScript = scriptable ? scriptable->GetFormScript() : 0;
        SInt32 tmpcount = BoundedScriptInitCount(pchange->iNumber);
        if (!pScript || tmpcount <= 0)
            continue;
        if (!pchange->GetScript())
        {
            if (!pchange->pExtraObjectList)
                pchange->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
            else
            {
                for (BSSimpleList<ExtraDataList*>* plist = pchange->pExtraObjectList; plist; plist = plist->m_pkNext)
                {
                    ExtraDataList* pextra = plist->m_item;
                    if (!pextra)
                        break;
                    if (pextra->GetScript())
                        continue;
                    pextra->SetScript(pScript);
                    pextra->SetScriptLocals(pextra->GetScript()->CloneLocals());
                    TESObjectREFR* pref = new TESObjectREFR;
                    pref->SetTemporary();
                    pScript->Run(pref, pextra->GetScriptLocals(), 0, false);
                    delete pref;
                    tmpcount--;
                }
            }
            for (SInt32 i = tmpcount; i > 0; i--)
            {
                ExtraDataList* pextra = new ExtraDataList;
                pchange->pExtraObjectList->AddHead(pextra);
                pextra->SetCount(1);
                if (pextra && !pextra->GetScript())
                {
                    pextra->SetScript(pScript);
                    pextra->SetScriptLocals(pextra->GetScript()->CloneLocals());
                    TESObjectREFR* pref = new TESObjectREFR;
                    pref->SetTemporary();
                    pScript->Run(pref, pextra->GetScriptLocals(), 0, false);
                    delete pref;
                }
            }
        }
        else
        {
            for (BSSimpleList<ExtraDataList*>* plist = pchange->pExtraObjectList; plist; plist = plist->m_pkNext)
            {
                ExtraDataList* pextra = plist->m_item;
                if (!pextra)
                    break;
                TESObjectREFR* pref = new TESObjectREFR;
                pref->SetTemporary();
                pScript->Run(pref, pextra->GetScriptLocals(), 0, false);
                delete pref;
            }
        }
    }
}

// Dummy reference the inventory item scripts run on.
// GLOBAL PC1.2.1 0x00B34428 XB1.2.1 0x82AF12B4 PC1.2 0x00B34428 PC1.1 0x00AEF2B8 PC1.0 0x00AD8588 XB1.0 ?. Name src: OR PDB
TESObjectREFR* InventoryChanges::pTempRef;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484780 XB1.2.1 0x821B0648 PC1.2 0x004845B0 PC1.1 0x0047D630 PC1.0 0x0047D7C0 XB1.0 ?.
SInt32 ItemChange::NumberStolenData()
{
    SInt32 icount = 0;
    for (BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList; pkFirst && pkFirst->GetItem(); pkFirst = pkFirst->m_pkNext)
    {
        ExtraDataList* pExtra = pkFirst->m_item;
        if (pExtra->HasOnlyOwnershipNonDefault())
            icount += pExtra->GetCount();
    }
    return icount;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004847C0 XB1.2.1 0x821B06C8 PC1.2 0x004845F0 PC1.1 0x0047D670 PC1.0 0x0047D800 XB1.0 ?.
bool ItemChange::HasStolenData()
{
    for (BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList; pkFirst; pkFirst = pkFirst->m_pkNext)
    {
        ExtraDataList* pExtra = pkFirst->GetItem();
        if (!pExtra)
            break;
        if (pExtra->HasOnlyOwnershipNonDefault())
            return true;
    }
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484BA0 XB1.2.1 ? PC1.2 0x004849D0 PC1.1 0x0047DA30 PC1.0 0x0047DBC0 XB1.0 ?.
SInt32 ItemChange::GetQuickKey()
{
    SInt32 ivalue = -1;
    if (pExtraObjectList)
    {
        ExtraDataList* pextra = this->pExtraObjectList->m_item;
        if (pextra)
            ivalue = pextra->GetQuickKey();
    }
    return ivalue;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484E20 XB1.2.1 0x821B1598 PC1.2 0x00484C50 PC1.1 0x0047DCA0 PC1.0 0x0047DE30 XB1.0 ?.
void ItemChange::SetPoison(AlchemyItem* apPoison)
{
    if (pExtraObjectList && pExtraObjectList->GetItem())
    {
        ExtraDataList* pextra = this->pExtraObjectList->GetItem();
        if (!pextra->GetPoison())
        {
            pextra->SetPoison(apPoison);
            Interface::UpdateWeaponStatus();
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484E80 XB1.2.1 0x821B1680 PC1.2 0x00484CB0 PC1.1 0x0047DD00 PC1.0 0x0047DE90 XB1.0 ?.
bool ItemChange::GetWorn(bool ableft) const
{
    BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList;
    if (pkFirst)
    {
        do
        {
            ExtraDataList* pextra = pkFirst->GetItem();
            if (!pextra)
                break;
            if (pextra->GetWorn(ableft))
                return true;
            pkFirst = pkFirst->m_pkNext;
        } while (pkFirst);
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484EC0 XB1.2.1 0x821B16F0 PC1.2 0x00484CF0 PC1.1 0x0047DD40 PC1.0 0x0047DED0 XB1.0 ?.
bool ItemChange::IsWornDefault(bool ableft)
{
    for (BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList; pkFirst && pkFirst->GetItem(); pkFirst = pkFirst->m_pkNext)
    {
        ExtraDataList* pextra = pkFirst->m_item;
        if (pextra->GetWorn(ableft))
        {
            if (pextra->IsExtraDefaultforContainer(false) && !pextra->GetOwner())
                return true;
            return false;
        }
    }
    return true;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESScriptableForm::SetFormScript(TESForm* apForm, Script* apScript)
{
    TESScriptableForm* pSF = dynamic_cast<TESScriptableForm*>(apForm);
    if (pSF)
        pSF->SetFormScript(apScript);
}

// Adds a worn extra list to the stack, or removes the worn one.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004853B0 XB1.2.1 0x821B2AA8 PC1.2 0x004851E0 PC1.1 0x0047E890 PC1.0 0x0047EA20 XB1.0 ?.
void ItemChange::SetWorn(bool abflag, bool ableft, bool abdelete)
{
    if (abflag)
    {
        ExtraDataList* pworn = new ExtraDataList;
        pworn->SetWorn(true, ableft);
        if (!pExtraObjectList)
            this->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
        pExtraObjectList->AddHead(pworn);
    }
    else if (GetWorn(ableft))
    {
        for (BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList; pkFirst; pkFirst = pkFirst->m_pkNext)
        {
            ExtraDataList* pExtra = pkFirst->m_item;
            if (!pExtra)
                return;
            if (pExtra->GetWorn(ableft))
            {
                pkFirst->Remove(pExtra);
                if (abdelete)
                    delete pExtra;
                return;
            }
        }
    }
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00484420 XB1.2.1 0x821B0178 PC1.2 0x00484250 PC1.1 0x0047D2E0 PC1.0 0x0047D470 XB1.0 ?.
ItemChange::ItemChange(TESBoundObject* apObject, SInt32 aiNumber)
{
    this->pContainerObj = (TESBoundObject*)apObject;
    pExtraObjectList = new BSSimpleList<ExtraDataList*>;
    iNumber = aiNumber;
}

// Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004844A0 XB1.2.1 0x821B01F8 PC1.2 0x004842D0 PC1.1 0x0047D360 PC1.0 0x0047D4F0 XB1.0 ?.
ItemChange::ItemChange(const ItemChange& apCopy)
{
    pContainerObj = apCopy.pContainerObj;
    pExtraObjectList = new BSSimpleList<ExtraDataList*>;
    BSSimpleList<ExtraDataList*>* pkFirst = apCopy.pExtraObjectList;
    while (pkFirst && pkFirst->m_item)
    {
        ExtraDataList* pExtra = new ExtraDataList;
        pExtra->DuplicateExtraListForContainer(pkFirst->m_item);
        if (pExtra)
            this->pExtraObjectList->AddTail(pExtra);
        pkFirst = pkFirst->m_pkNext;
    }
    iNumber = apCopy.iNumber;
}

// The stack at an index of the inventory as the inventory menu lists it: container items first, with their
// separately listed extra lists, then the changed items not in the container. The stack is a new copy, or 0 when
// the index is past the end.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00486A40 XB1.2.1 0x821BC848 PC1.2 0x00486870 PC1.1 0x00481AF0 PC1.0 0x00481C80 XB1.0 ?.
ItemChange* InventoryChanges::GetItembyIndex(SInt32 aiIndex)
{
    BSSimpleList<ContainerObject*>* pContainerObjectList = 0;
    if (GetOriginalContainer())
        pContainerObjectList = &GetOriginalContainer()->objectList;
    SInt32 inumber = 0;
    ItemChange* preturnitem = 0;
    for (; pContainerObjectList; pContainerObjectList = pContainerObjectList->m_pkNext)
    {
        ContainerObject* pobject = pContainerObjectList->m_item;
        if (!pobject)
            break;
        if (preturnitem)
            return preturnitem;
        TESBoundObject* pForm = pobject->pObj;
        if (pForm->GetFormType() == LVLI_ID && pobject->pObj)
            continue;
        ItemChange* pitem = GetObjectInList(pForm, true, 0);
        SInt32 icount = pobject->i_count;
        if (icount < 0)
            icount = -icount;
        if (pitem && icount <= 0)
        {
            preturnitem = 0;
            continue;
        }
        if (pobject->i_count < 0 ? pitem != 0
                : pitem && (pitem->iNumber + pobject->i_count <= 0
                    || pitem->pExtraObjectList && pitem->pExtraObjectList->m_item && pitem->pExtraObjectList->m_item->HasLeveledItem()))
        {
            preturnitem = 0;
            continue;
        }
        if (inumber == aiIndex && !(pitem && pitem->GetAmountNonDefaultExtra()))
        {
            preturnitem = new ItemChange();
            if (pitem)
            {
                if (pobject->i_count < 0)
                    preturnitem->iNumber = pitem->iNumber + icount;
                else
                    preturnitem->iNumber = pitem->iNumber + pobject->i_count - pitem->GetAmountNonDefaultExtra();
            }
            else
            {
                SInt32 iAbs = pobject->i_count;
                if (iAbs < 0)
                    iAbs = -iAbs;
                preturnitem->iNumber = iAbs;
            }
            preturnitem->pContainerObj = (TESBoundObject*)pobject->pObj;
            if (pitem)
                if (pitem->GetScript() && pitem->pExtraObjectList && pitem->pExtraObjectList->CountItems())
                {
                    if (!preturnitem->pExtraObjectList)
                        preturnitem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                    for (BSSimpleList<ExtraDataList*>* pList = pitem->pExtraObjectList; pList && pList->m_item;
                        pList = pList->m_pkNext)
                        preturnitem->pExtraObjectList->AddHead(pList->m_item);
                }
            continue;
        }
        if (!pitem)
        {
            inumber++;
            continue;
        }
        SInt32 iExtra = pitem->pExtraObjectList ? pitem->GetAmountNonDefaultExtra() : 0;
        if (aiIndex < inumber + iExtra)
        {
            for (BSSimpleList<ExtraDataList*>* pList = pitem->pExtraObjectList; pList; pList = pList->m_pkNext)
            {
                ExtraDataList* pExtra = pList->m_item;
                if (!pExtra || preturnitem)
                    break;
                if (inumber == aiIndex)
                {
                    if (!pExtra->IsExtraDefaultforContainer(false))
                    {
                        SInt32 iStack = pExtra->GetCount();
                        if (iStack > pitem->iNumber + icount)
                            iStack = pitem->iNumber + icount;
                        preturnitem = new ItemChange(pitem->GetItemChangeObject(), iStack);
                        preturnitem->pExtraObjectList->AddHead(pExtra);
                    }
                    else
                        inumber--;
                }
                inumber++;
            }
            continue;
        }
        inumber += pitem->GetAmountNonDefaultExtra();
        if (!pitem->GetExtraTotalCount() && pitem->GetWorn(false)
            && (pitem->iNumber <= 0 || pitem->GetItemChangeObject()->GetFormType() == AMMO_ID))
            continue;
        if (pitem->GetExtraTotalCount() >= pitem->iNumber + pobject->i_count)
            continue;
        if (pitem->IsEnChanted() && pitem->iNumber > pobject->i_count)
            continue;
        if (inumber != aiIndex)
        {
            inumber++;
            continue;
        }
        preturnitem = new ItemChange();
        preturnitem->iNumber = pitem->iNumber + pobject->i_count - pitem->GetAmountNonDefaultExtra();
        preturnitem->pContainerObj = (TESBoundObject*)pobject->pObj;
        if (pitem->GetScript() && pitem->pExtraObjectList && pitem->pExtraObjectList->CountItems())
        {
            if (!preturnitem->pExtraObjectList)
                preturnitem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
            for (BSSimpleList<ExtraDataList*>* pList = pitem->pExtraObjectList; pList && pList->m_item;
                pList = pList->m_pkNext)
                preturnitem->pExtraObjectList->AddHead(pList->m_item);
        }
    }
    if (preturnitem)
        return preturnitem;
    for (BSSimpleList<ItemChange*>* pkInventoryChangeFirst = this->pListofChanges; pkInventoryChangeFirst; pkInventoryChangeFirst = pkInventoryChangeFirst->m_pkNext)
    {
        ItemChange* pitem = pkInventoryChangeFirst->m_item;
        if (!pitem || preturnitem)
            return preturnitem;
        SInt32 iContainerCount = 0;
        if (pRef && pRef->HasContainer())
        {
            if (!pitem)
                continue;
            iContainerCount = (pRef ? pRef->HasContainer() : 0)->GetObjectCount(pitem->GetItemChangeObject());
            if (iContainerCount < 0)
            {
                for (BSSimpleList<ExtraDataList*>* pList = pitem->pExtraObjectList; pList && pList->m_item;
                    pList = pList->m_pkNext)
                {
                    if (pList->m_item->GetWorn(false))
                    {
                        pitem->pExtraObjectList->m_item->SetCount(-iContainerCount);
                        break;
                    }
                }
            }
        }
        if (!pitem)
            continue;
        if (pitem->iNumber <= 0 && iContainerCount >= 0)
            continue;
        if (!(pitem->pExtraObjectList && pitem->pExtraObjectList->m_item && pitem->pExtraObjectList->m_item->HasLeveledItem())
            && iContainerCount >= 0 && pRef && pRef->HasContainer()
            && (pRef ? pRef->HasContainer() : 0)->HasObject(pitem->GetItemChangeObject()))
            continue;
        if (pitem->pExtraObjectList && pitem->pExtraObjectList->m_item
            && aiIndex < pitem->GetAmountNonDefaultExtra() + inumber)
        {
            for (BSSimpleList<ExtraDataList*>* pList = pitem->pExtraObjectList; pList; pList = pList->m_pkNext)
            {
                ExtraDataList* pExtra = pList->m_item;
                if (!pExtra || preturnitem)
                    break;
                bool bDefault = pExtra->IsExtraDefaultforContainer(false);
                if (inumber == aiIndex)
                {
                    if (!bDefault && pExtra->GetCount() > 0)
                    {
                        preturnitem = new ItemChange(pitem->pContainerObj, pExtra->GetCount());
                        preturnitem->pExtraObjectList->AddHead(pExtra);
                    }
                }
                else if (!bDefault)
                    inumber++;
            }
            continue;
        }
        if (pitem->iNumber <= pitem->GetAmountNonDefaultExtra())
        {
            inumber += pitem->GetAmountNonDefaultExtra();
            continue;
        }
        SInt32 iListed = 0;
        bool bHasDefault = false;
        BSSimpleList<ExtraDataList*>* pList = pitem->pExtraObjectList;
        while (pList && pList->m_item)
        {
            if (pList->m_item->HasOnlyOwnershipNonDefault())
            {
                bHasDefault = true;
                break;
            }
            pList = pList->m_pkNext;
        }
        if (bHasDefault)
        {
            if (pitem->GetWorn(false) && !pitem->IsWornStolen())
                inumber++;
            if (inumber == aiIndex)
            {
                preturnitem = new ItemChange(pitem->GetItemChangeObject(), 0);
                preturnitem->iNumber = pitem->NumberStolenData();
                BSSimpleList<ExtraDataList*>* pIter = pitem->pExtraObjectList;
                while (pIter && pIter->m_item)
                {
                    if (pIter->m_item->HasOnlyOwnershipNonDefault())
                        preturnitem->pExtraObjectList->Append(pIter->m_item);
                    pIter = pIter->m_pkNext;
                }
            }
            if (pitem->NumberStolenData() < pitem->iNumber + iContainerCount)
            {
                iListed = pitem->NumberStolenData();
                if (pitem->IsWornStolen())
                    inumber++;
                else if (!pitem->GetWorn(false))
                    inumber++;
            }
        }
        else if (pitem->iNumber > pitem->GetAmountNonDefaultExtra() && pitem->GetAmountNonDefaultExtra() > 0)
        {
            BSSimpleList<ExtraDataList*>* pIter = pitem->pExtraObjectList;
            while (pIter && pIter->m_item)
            {
                if (!pIter->m_item->IsExtraDefaultforContainer(false))
                    iListed += pIter->m_item->GetCount();
                pIter = pIter->m_pkNext;
            }
            inumber += pitem->GetAmountNonDefaultExtra();
            if (pitem->GetWorn(false))
            {
                if (!pitem->IsWornDefault(false))
                    inumber--;
            }
            else if (pitem->GetWorn(true) && !pitem->IsWornDefault(true))
                inumber--;
        }
        if (pitem->GetWorn(false) && pitem->iNumber > 1 && iListed != pitem->iNumber
            && !pitem->HasStolenData())
            inumber++;
        if (inumber == aiIndex && !preturnitem && pitem->iNumber - iListed > 0)
        {
            preturnitem = new ItemChange(pitem->GetItemChangeObject(), 0);
            preturnitem->iNumber = pitem->iNumber - iListed;
            if (pitem->pExtraObjectList)
            {
                if (pitem->HasStolenData())
                {
                    for (BSSimpleList<ExtraDataList*>* pList = pitem->pExtraObjectList; pList && pList->m_item;
                        pList = pList->m_pkNext)
                    {
                        ExtraDataList* pExtra = pList->m_item;
                        if (!pExtra->GetWorn(false) && pExtra->IsExtraDefaultforContainer(true)
                            && !pExtra->HasOnlyOwnershipNonDefault())
                            preturnitem->pExtraObjectList->Append(pExtra);
                    }
                }
                else
                {
                    for (BSSimpleList<ExtraDataList*>* pList = pitem->pExtraObjectList; pList && pList->m_item;
                        pList = pList->m_pkNext)
                    {
                        ExtraDataList* pExtra = pList->m_item;
                        if (!pExtra->GetWorn(false) && pExtra->IsExtraDefaultforContainer(true))
                            preturnitem->pExtraObjectList->Append(pExtra);
                    }
                }
            }
        }
        else
            inumber++;
    }
    return preturnitem;
}

// Owner given to taken items: the base form of an actor, else the owner of the reference.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline TESForm* GetTakeOwner(TESObjectREFR* apRef)
{
    return apRef->IsActor() ? apRef->GetObjectReference() : apRef->GetOwner();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0048DA00 XB1.2.1 0x821BFDE8 PC1.2 0x0048D830 PC1.1 0x004829B0 PC1.0 0x00482B40 XB1.0 ?.
void InventoryChanges::DuplicateAllItems(TESObjectREFR* apRef, TESObjectREFR* apDupContainer)
{
    if (!apDupContainer || !apRef)
        return;
    InventoryChanges* pdupchange = InventoryChanges::GetInventoryChanges(apDupContainer, apDupContainer->HasContainer());
    if (!pdupchange)
        return;
    TESContainer* pContainer = GetOriginalContainer();
    BSSimpleList<ContainerObject*>* pEntry = pContainer->GetObjectList();
    for (; pEntry && !pEntry->IsEmpty(); pEntry = pEntry->m_pkNext)
    {
        TESBoundObject* pObj = pEntry->m_item->pObj;
        dynamic_cast<TESLevItem*>((TESBoundObject*)pObj);
        if (pObj)
        {
            ItemChange* pitem = GetObjectInList(pObj, true, 0);
            SInt32 icount = pEntry->m_item->i_count;
            if (icount < 0)
                icount = -icount;
            SInt32 iamount = pitem ? pitem->iNumber + icount : icount;
            if (iamount > 0)
            {
                ItemChange* pNewItem;
                TESScriptableForm* pScriptable = dynamic_cast<TESScriptableForm*>((TESForm*)pObj);
                if (pScriptable && pScriptable->GetFormScript())
                {
                    TESForm* pNewForm = TESDataHandler::CreateFormOfType(pObj->GetFormType());
                    pNewForm->Copy(pObj);
                    TESScriptableForm::SetFormScript(pNewForm, 0);
                    pDataHandler->AddFormToDataHandler(pNewForm);
                    pSaveLoadGame->AddCreatedBaseObject(pNewForm);
                    SInt32 iNewCount = pEntry->m_item->i_count;
                    if (pitem)
                        iNewCount += pitem->iNumber;
                    pNewItem = new ItemChange((TESBoundObject*)pNewForm, iNewCount);
                    if (pitem)
                    {
                        BSSimpleList<ExtraDataList*>* pList = pitem->pExtraObjectList;
                        if (pList && pList->ItemsInList())
                        {
                            for (; pList && pList->m_item; pList = pList->m_pkNext)
                            {
                                ExtraDataList* pextra = new ExtraDataList;
                                BSExtraData* pscriptExtra = pList->m_item->GetExtraData(EXTRA_SCRIPT);
                                if (pscriptExtra)
                                    pList->m_item->RemoveExtra(pscriptExtra, false);
                                pextra->CopyListForContainer(pList->m_item, true);
                                pNewItem->pExtraObjectList->Append(pextra);
                                if (pscriptExtra)
                                    pList->m_item->AddExtra(pscriptExtra);
                            }
                        }
                    }
                }
                else
                {
                    pNewItem = new ItemChange(pObj, iamount);
                    if (pitem)
                    {
                        BSSimpleList<ExtraDataList*>* pList = pitem->pExtraObjectList;
                        if (pList && pList->ItemsInList())
                        {
                            for (; pList && pList->m_item; pList = pList->m_pkNext)
                            {
                                ExtraDataList* pextra = new ExtraDataList;
                                pextra->CopyListForContainer(pList->m_item, true);
                                pNewItem->pExtraObjectList->Append(pextra);
                            }
                        }
                    }
                }
                pdupchange->AddChangeItem(pNewItem, true);
            }
        }
    }
    for (BSSimpleList<ItemChange*>* pListInv = pListofChanges; pListInv && !pListInv->IsEmpty(); pListInv = pListInv->m_pkNext)
    {
        ItemChange* pitem = pListInv->m_item;
        if (!pitem || pitem->iNumber <= 0)
            continue;
        pitem->RemoveLeveledItemExtra();
        ItemChange* pNewItem;
        if (pitem->GetScript())
        {
            TESForm* pNewForm = TESDataHandler::CreateFormOfType(pitem->GetContainerObject()->GetFormType());
            pNewForm->Copy(pitem->GetContainerObject());
            TESScriptableForm::SetFormScript(pNewForm, 0);
            pDataHandler->AddFormToDataHandler(pNewForm);
            pSaveLoadGame->AddCreatedBaseObject(pNewForm);
            pNewItem = new ItemChange((TESBoundObject*)pNewForm, pitem->iNumber);
            BSSimpleList<ExtraDataList*>* pList = pitem->pExtraObjectList;
            if (pList && pList->ItemsInList())
            {
                for (; pList && pList->m_item; pList = pList->m_pkNext)
                {
                    ExtraDataList* pextra = new ExtraDataList;
                    BSExtraData* pscriptExtra = pList->m_item->GetExtraData(EXTRA_SCRIPT);
                    if (pscriptExtra)
                        pList->m_item->RemoveExtra(pscriptExtra, false);
                    pextra->CopyListForContainer(pList->m_item, true);
                    pNewItem->pExtraObjectList->Append(pextra);
                    if (pscriptExtra)
                        pList->m_item->AddExtra(pscriptExtra);
                }
            }
        }
        else
        {
            pNewItem = new ItemChange(pitem->GetContainerObject(), pitem->iNumber);
            BSSimpleList<ExtraDataList*>* pList = pitem->pExtraObjectList;
            if (pList && pList->ItemsInList())
            {
                for (; pList && pList->m_item; pList = pList->m_pkNext)
                {
                    ExtraDataList* pextra = new ExtraDataList;
                    pextra->CopyListForContainer(pList->m_item, true);
                    pNewItem->pExtraObjectList->Append(pextra);
                }
            }
        }
        pdupchange->AddChangeItem(pNewItem, true);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void ItemChange::RemoveOriginalChanges()
{
    for (BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList; pkFirst; pkFirst = pkFirst->m_pkNext)
    {
        ExtraDataList* pExtra = pkFirst->m_item;
        if (!pExtra)
            break;
        if (pExtra->GetOriginalReference())
            pExtra->RemoveOriginalReferenceExtra();
    }
}

// Moves every playable item of a container to the taker and returns the summed value of what was taken. Quest
// items in the player's inventory are only unequipped. With abStealing or abowner the taken stacks keep the container's
// owner; with abRemoveOwnership their ownership is cleared.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00492E70 XB1.2.1 0x821C0538 PC1.2 0x00492CA0 PC1.1 0x0048B0F0 PC1.0 0x0048B220 XB1.0 ?.
float InventoryChanges::RemoveAllItems(TESObjectREFR* apRef, TESObjectREFR* apStolenContainer, bool abStealing, bool abowner,
    bool abRemoveOwnership)
{
    float fvalue = 0.0f;
    bool bJailed = false;
    if (apRef == pPlayer && pPlayer->GetisInJail())
        bJailed = true;
    BSSimpleList<ContainerObject*>* pEntry = &GetOriginalContainer()->objectList;
    for (; pEntry; pEntry = pEntry->m_pkNext)
    {
        if (pEntry->IsEmpty())
            break;
        TESBoundObject* pObj = pEntry->m_item->pObj;
        TESLevItem* pleveled = dynamic_cast<TESLevItem*>((TESBoundObject*)pObj);
        TESBipedModelForm* pbipedform = TESBipedModelForm::GetFormAsBipedModel(pObj);
        if (pObj->GetQuestObject() && apRef == pPlayer)
        {
            ItemChange* pitem = GetObjectInList(pObj, true, 0);
            if (pitem && pitem->GetWorn(false))
            {
                bool bremoved;
                RemoveWorn(bremoved, pObj, pEntry->m_item->i_count + pitem->iNumber, (Actor*)apRef, 0, 0,
                    0);
            }
            continue;
        }
        if (pleveled || (pbipedform && !pbipedform->GetPlayable()))
            continue;
        ItemChange* pitem = GetObjectInList(pObj, true, 0);
        if (pitem)
        {
            bool bSkip = false;
            for (BSSimpleList<ExtraDataList*>* pList = pitem->pExtraObjectList; pList && pList->m_item;
                pList = pList->m_pkNext)
            {
                if (pList->m_item->HasLeveledItem())
                {
                    bSkip = true;
                    break;
                }
            }
            if (bSkip)
            continue;
        }
        SInt32 ioriginalcount = pEntry->m_item->i_count;
        if (ioriginalcount < 0)
            ioriginalcount = -ioriginalcount;
        SInt32 inumberremove = pitem ? pitem->iNumber + ioriginalcount : ioriginalcount;
        if (inumberremove <= 0)
            continue;
        fvalue += (float)(TESValueForm::GetFormValue(pObj) * inumberremove);
        if (pitem && pitem->pExtraObjectList && pitem->pExtraObjectList->m_item)
        {
            UInt32 uiItems = pitem->pExtraObjectList->ItemsInList();
            if (uiItems)
            {
                bool bDone = false;
                BSSimpleList<ExtraDataList*>* pList = pitem->pExtraObjectList;
                while (pList && pList->m_item)
                {
                    ExtraDataList* pextra = pList->m_item;
                    if (!pextra)
                        break;
                    if (pextra->ItemsInList() < 1)
                    {
                        pList->RemoveHead();
                        if (pList->IsEmpty())
                        {
                            pList->RemoveAll();
                            delete pList;
                            pitem->pExtraObjectList = 0;
                            break;
                        }
                        pList = pitem->pExtraObjectList;
                        {
                            pEntry = pEntry->m_pkNext;
                            continue;
                        }
                    }
                    bool bRestart = false;
                    if (pitem->pExtraObjectList->CountItems() <= 1)
                        bDone = true;
                    else
                        bRestart = true;
                    TESForm* powner = GetTakeOwner(apRef);
                    if ((abStealing || abowner) && !TESContainer::IsGold(pObj) && !apRef->IsOwnerEvil(powner)
                        && pObj->GetFormType() != AMMO_ID)
                    {
                        if (!pextra->GetOwner())
                            pextra->SetOwnership(powner);
                    }
                    else if (abRemoveOwnership)
                    {
                        SInt32 iExtraItems = pextra->ItemsInList();
                        if (pextra->GetOwner() && ((pextra->GetCount() > 1 && iExtraItems <= 2) || iExtraItems <= 1))
                        {
                            pextra->RemoveOwnership();
                            pextra = 0;
                        }
                        else
                            pextra->RemoveOwnership();
                    }
                    inumberremove -= pextra->GetCount();
                    RemoveItem(apRef, pObj, abStealing, pextra->GetCount(), pextra, 0, apStolenContainer, 0, 0, 1, 0);
                    if (bDone)
                        break;
                    if (bRestart)
                        pList = pitem->pExtraObjectList;
                    else
                        pList = pList->m_pkNext;
                }
            }
        }
        if (inumberremove <= 0)
            continue;
        if (!abStealing && !abowner)
            RemoveItem(apRef, pObj, 0, inumberremove, 0, 0, apStolenContainer, 0, 0, 1, 0);
        else
        {
            ItemChange* pInventoryItem = new ItemChange(pObj, inumberremove);
            pInventoryItem->SetItemOwnership(apRef);
            ExtraDataList* pextra = pInventoryItem->pExtraObjectList->m_item;
            pextra->SetCount(inumberremove);
            RemoveItem(apRef, pObj, abStealing, pextra->GetCount(), pextra, 0, apStolenContainer, 0, 0, 1, 0);
        }
    }
    BSSimpleList<ItemChange*>* pListInv = pListofChanges;
    if (pListInv)
    do
    {
        if (pListInv->IsEmpty())
            break;
        ItemChange* pitem = pListInv->m_item;
        if (pitem)
        {
            TESBipedModelForm* pbipedform = TESBipedModelForm::GetFormAsBipedModel(pitem->pContainerObj);
            if (pbipedform && !pbipedform->GetPlayable())
            {
                pListInv = pListInv->m_pkNext;
                continue;
            }
            if (!pitem->HasLeveledExtra() && this->pRef && this->pRef->HasContainer()
                && GetOriginalContainer()->HasObject(pitem->pContainerObj))
            {
                pListInv = pListInv->m_pkNext;
                continue;
            }
            if (pitem->pContainerObj->GetQuestObject() && apRef == pPlayer)
            {
                if (pitem->GetWorn(false))
                {
                    bool bremoved;
                    RemoveWorn(bremoved, pitem->pContainerObj, pitem->iNumber, (Actor*)apRef, 0,
                        pitem->GetWorn(true), 0);
                }
                pListInv = pListInv->m_pkNext;
                continue;
            }
            if (pitem->iNumber <= 0 || (bJailed && pitem->pContainerObj->GetQuestObject()))
            {
                pListInv = pListInv->m_pkNext;
                continue;
            }
            TESBoundObject* pObj = pitem->pContainerObj;
            fvalue += (float)(TESValueForm::GetFormValue(pObj) * pitem->iNumber);
            SInt32 iContainerCount = 0;
            bool bDone = false;
            if (pRef && pRef->HasContainer())
                iContainerCount = GetOriginalContainer()->GetObjectCount(pObj);
            SInt32 inumberremove = pitem->iNumber + iContainerCount;
            BSSimpleList<ExtraDataList*>* pList = pitem->pExtraObjectList;
            if (!pList || !pList->m_item)
            {
                ExtraDataList* pextra = 0;
                TESForm* powner = GetTakeOwner(apRef);
                if ((abStealing || abowner) && !TESContainer::IsGold(pObj) && !apRef->IsOwnerEvil(powner)
                    && pObj->GetFormType() != AMMO_ID)
                {
                    pextra = new ExtraDataList;
                    pextra->SetOwnership(powner);
                }
                RemoveItem(apRef, pObj, abStealing, pitem->iNumber, pextra, 0, apStolenContainer, 0, 0, 1, 0);
                pListInv = pListofChanges;
                continue;
            }
            bool bRestart = false;
            while (true)
            {
                ExtraDataList* pextra = pList->m_item;
                if (!pextra || bDone)
                    break;
                if (pextra->GetCount() < 1)
                {
                    pList = pList->m_pkNext;
                    if (pList)
                        continue;
                    RemoveItem(apRef, pObj, abStealing, pitem->iNumber, 0, 0, apStolenContainer, 0, 0, 1, 0);
                    bRestart = true;
                    break;
                }
                if (pextra->ItemsInList() < 1)
                {
                    pList->RemoveHead();
                    if (pList->IsEmpty())
                    {
                        pList->RemoveAll();
                        delete pList;
                        pitem->pExtraObjectList = 0;
                        break;
                    }
                }
                else
                {
                    UInt32 uiItems = pList->ItemsInList();
                    if (uiItems <= 1)
                        bDone = true;
                    TESForm* powner = GetTakeOwner(apRef);
                    if ((abStealing || abowner) && !TESContainer::IsGold(pObj) && !apRef->IsOwnerEvil(powner)
                        && pObj->GetFormType() != AMMO_ID)
                    {
                        if (!pextra->GetOwner())
                            pextra->SetOwnership(powner);
                    }
                    else if (abRemoveOwnership)
                    {
                        SInt32 iExtraItems = pextra->ItemsInList();
                        if (pextra->GetOwner() && ((pextra->GetCount() > 1 && iExtraItems <= 2) || iExtraItems <= 1))
                        {
                            pextra->RemoveOwnership();
                            pextra = 0;
                        }
                        else
                            pextra->RemoveOwnership();
                    }
                    if (pextra)
                    {
                        inumberremove -= pextra->GetCount();
                        RemoveItem(apRef, pObj, abStealing, pextra->GetCount(), pextra, 0, apStolenContainer, 0, 0, 1, 0);
                    }
                    pListInv = pListofChanges;
                    pitem = GetObjectInList(pObj, true, 0);
                    if (!pitem)
                        break;
                }
                pList = pitem->pExtraObjectList;
                if (!pList)
                    break;
            }
            if (bRestart)
                pListInv = pListofChanges;
            else if (inumberremove > 0)
            {
                RemoveItem(apRef, pObj, abStealing, inumberremove, 0, 0, apStolenContainer, 0, 0, 1, 0);
                pListInv = pListofChanges;
            }
        }
        else
            pListInv = pListInv->m_pkNext;
    } while (pListInv);
    return fvalue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0048E740 XB1.2.1 0x821C3058 PC1.2 0x0048E570 PC1.1 0x00484460 PC1.0 0x004845F0 XB1.0 ?.
bool InventoryChanges::RunScripts(TESObjectREFR* pOwner)
{
    if (!pOwner)
        return false;
    TESObjectCELL* pCell = pOwner->GetParentCell();
    BSSimpleList<ItemChange*>* pInvList = pListofChanges;
    int itempnumber = this->pListofChanges->ItemsInList();
    int inumber = pListofChanges->ItemsInList();
    if (!pCell)
        return false;
    bool bInvalidateCellList = false;
    pTempRef->SetParentCell(pCell);
    pTempRef->SetLocationOnReference(pOwner->GetData()->Location);
    for (; pInvList; pInvList = pInvList->m_pkNext)
    {
        ItemChange* pitem = pInvList->m_item;
        if (!pitem)
            break;
        BSSimpleList<ExtraDataList*>* pkFirst = pitem->pExtraObjectList;
        UInt32 oldExtraCount = pitem->pExtraObjectList->ItemsInList();
        UInt32 newExtraCount = 0;
        for (; pkFirst; pkFirst = pkFirst->m_pkNext)
        {
            ExtraDataList* pextra = pkFirst->m_item;
            if (!pextra)
                break;
            Script* script = pextra->GetScript();
            if (!script || !script->GetInitialized())
                continue;
            if (script->GetFormType() == SCPT_ID)
            {
                pTempRef->SetExtra(pextra);
                pTempRef->SetObjectReference(pitem->GetContainerObject());
                if (script->Run(pTempRef, pextra->GetScriptLocals(), pOwner, 0))
                    bInvalidateCellList = true;
                inumber = pListofChanges->ItemsInList();
                if (itempnumber == inumber)
                    newExtraCount = pitem->pExtraObjectList->ItemsInList();
                pTempRef->GetExtra()->SetScriptLocals(0);
                pTempRef->GetExtra()->RemoveAllCopyableExtra(1);
            }
            if (newExtraCount != oldExtraCount)
                break;
            if (itempnumber != inumber)
                break;
        }
        if (itempnumber != inumber)
        {
            pInvList = pListofChanges;
            itempnumber = pInvList->ItemsInList();
            inumber = itempnumber;
        }
    }
    pTempRef->SetParentCell(0);
    pTempRef->SetObjectReference(0);
    return bInvalidateCellList;
}

// FUNCTION PC1.2.1 0x004842D0 XB1.2.1 ? PC1.2 0x0097A5F0 PC1.1 0x0077DEB0 PC1.0 0x0077E080 XB1.0 ?.
ItemChange::ItemChange()
{
    pContainerObj = 0;
    pExtraObjectList = 0;
    iNumber = 0;
}

// Copies the items into another inventory: the container items with their counts net of the changes, then the
// changed items not in the container; every copied stack records this inventory's owner as its original
// reference. With abSkipQuest quest items of the container are left out.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0048E9A0 XB1.2.1 0x821C3378 PC1.2 0x0048E7D0 PC1.1 0x004846D0 PC1.0 0x00484860 XB1.0 ?.
void InventoryChanges::CreateCopyofList(InventoryChanges* apCopy, TESObjectREFR* apRef, bool bdontcopyquestitems)
{
    TESContainer* pContainer = GetOriginalContainer();
    for (BSSimpleList<ContainerObject*>* pEntry = &pContainer->objectList; pEntry; pEntry = pEntry->m_pkNext)
    {
        ContainerObject* pobject = pEntry->m_item;
        if (!pobject)
            break;
        TESLevItem* pObj = dynamic_cast<TESLevItem*>(pobject->pObj);
        ItemChange* preturnitem = new ItemChange();
        if (!preturnitem->pExtraObjectList)
            preturnitem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
        if (pObj)
        {
            delete preturnitem;
            continue;
        }
        ItemChange* pitem = GetObjectInList(pobject->pObj, true, 0);
        if (pitem)
        {
            pitem->RemoveOriginalChanges();
            if ((!(pitem->IsEnChanted() && pitem->NumberLeveledExtra() >= 1) && !(pitem->iNumber + pobject->i_count))
                || (pitem->pContainerObj->GetQuestObject() && bdontcopyquestitems) || pitem->GetWorn(false))
            {
                delete preturnitem;
                continue;
            }
            if (pitem->GetExtraTotalCount())
            {
                if (pitem->GetExtraTotalCount() < pobject->i_count + pitem->iNumber)
                {
                    if (!preturnitem->pExtraObjectList)
                        preturnitem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                    preturnitem->iNumber = pobject->i_count + pitem->iNumber - pitem->GetExtraTotalCount();
                    preturnitem->pContainerObj = (TESBoundObject*)pobject->pObj;
                    if (preturnitem->GetWorn(false))
                    {
                        delete preturnitem;
                        continue;
                    }
                    ExtraDataList* pNewExtra = new ExtraDataList;
                    pNewExtra->SetOriginalReferenceExtra(apRef);
                    pNewExtra->SetCount(preturnitem->iNumber);
                    preturnitem->pExtraObjectList->AddHead(pNewExtra);
                    apCopy->AddChangeItem(preturnitem, true);
                }
                continue;
            }
        }
        SInt32 icount = pobject->i_count;
        if (icount < 0)
            icount = -icount;
        if (pitem)
            preturnitem->iNumber = pitem->iNumber + icount - pitem->GetExtraTotalCount();
        else
            preturnitem->iNumber = icount;
        preturnitem->pContainerObj = (TESBoundObject*)pobject->pObj;
        if (pitem && pitem->GetScript())
        {
            BSSimpleList<ExtraDataList*>* plist = pitem->pExtraObjectList;
            while (plist && plist->m_item)
            {
                plist->m_item->SetOriginalReferenceExtra(apRef);
                preturnitem->pExtraObjectList->Append(plist->m_item);
                plist = plist->m_pkNext;
            }
            apCopy->AddChangeItem(preturnitem, true);
            continue;
        }
        if (preturnitem->GetWorn(false))
        {
            delete preturnitem;
            continue;
        }
        ExtraDataList* pNewExtra = new ExtraDataList;
        pNewExtra->SetOriginalReferenceExtra(apRef);
        pNewExtra->SetCount(preturnitem->iNumber);
        preturnitem->pExtraObjectList->AddHead(pNewExtra);
        apCopy->AddChangeItem(preturnitem, true);
    }
    for (BSSimpleList<ItemChange*>* pkFirst = this->pListofChanges; pkFirst && pkFirst->m_item; pkFirst = pkFirst->m_pkNext)
    {
        ItemChange* preturnitem = new ItemChange();
        if (!preturnitem->pExtraObjectList)
            preturnitem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
        ItemChange* pitem = pkFirst->m_item;
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        if (!pitem || pitem->iNumber <= 0
            || (pRef && pRef->HasContainer()
                && (this->pRef ? this->pRef->HasContainer() : 0)->HasObject(pitem->pContainerObj)))
        {
            delete preturnitem;
            continue;
        }
        if (pitem->GetExtraTotalCount())
        {
            SInt32 inumb = 0;
            BSSimpleList<ExtraDataList*>* plist = pitem->pExtraObjectList;
            while (plist && plist->m_item)
            {
                ExtraDataList* pNewExtra = plist->m_item;
                pNewExtra->SetOriginalReferenceExtra(apRef);
                preturnitem->pExtraObjectList->AddHead(pNewExtra);
                inumb += pNewExtra->GetCount();
                plist = plist->m_pkNext;
            }
            preturnitem->pContainerObj = pitem->pContainerObj;
            preturnitem->iNumber = pitem->iNumber;
            if (!preturnitem->GetWorn(false) && inumb < pitem->iNumber)
            {
                ExtraDataList* pNewExtra = new ExtraDataList;
                pNewExtra->SetOriginalReferenceExtra(apRef);
                pNewExtra->SetCount((UInt16)pitem->iNumber - (UInt16)inumb);
                preturnitem->pExtraObjectList->AddHead(pNewExtra);
            }
            if (!preturnitem->GetWorn(false))
            {
                apCopy->AddChangeItem(preturnitem, true);
                {
                    continue;
                }
            }
            if (preturnitem->pExtraObjectList->m_item)
                preturnitem->pExtraObjectList->m_item->RemoveOriginalReferenceExtra();
        }
        else
        {
            BSSimpleList<ExtraDataList*>* plist = pitem->pExtraObjectList;
            if (!plist)
            {
                preturnitem->pContainerObj = pitem->pContainerObj;
                preturnitem->iNumber = pitem->iNumber;
                ExtraDataList* pNewExtra = new ExtraDataList;
                pNewExtra->SetOriginalReferenceExtra(apRef);
                pNewExtra->SetCount(preturnitem->iNumber);
                preturnitem->pExtraObjectList->AddHead(pNewExtra);
                apCopy->AddChangeItem(preturnitem, true);
                {
                    continue;
                }
            }
            ExtraDataList* pcurextra = 0;
            SInt32 inumb = 0;
            while (plist && plist->m_item && !pcurextra)
            {
                pcurextra = plist->m_item;
                inumb += pcurextra->GetCount();
                if (!pcurextra->IsExtraDefaultforContainer(false))
                    pcurextra = 0;
                plist = plist->m_pkNext;
            }
            if (pcurextra)
            {
                if (!preturnitem->pExtraObjectList)
                    preturnitem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                pcurextra->SetOriginalReferenceExtra(apRef);
                preturnitem->pExtraObjectList->AddHead(pcurextra);
                if (!preturnitem->GetWorn(false) && inumb < pitem->iNumber)
                {
                    ExtraDataList* pNewExtra = new ExtraDataList;
                    pNewExtra->SetOriginalReferenceExtra(apRef);
                    pNewExtra->SetCount((UInt16)pitem->iNumber - (UInt16)inumb);
                    preturnitem->pExtraObjectList->AddHead(pNewExtra);
                }
            }
            else
            {
                ExtraDataList* pNewExtra = new ExtraDataList;
                pNewExtra->SetOriginalReferenceExtra(apRef);
                pNewExtra->SetCount(preturnitem->iNumber);
                preturnitem->pExtraObjectList->AddHead(pNewExtra);
            }
            preturnitem->pContainerObj = pitem->pContainerObj;
            preturnitem->iNumber = pitem->iNumber;
            if (!preturnitem->GetWorn(false))
            {
                preturnitem->iNumber = pitem->iNumber;
                apCopy->AddChangeItem(preturnitem, true);
                {
                    continue;
                }
            }
            if (preturnitem->pExtraObjectList->m_item)
                preturnitem->pExtraObjectList->m_item->RemoveOriginalReferenceExtra();
        }
        delete preturnitem;
    }
}

float CeilF(float);
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484970 XB1.2.1 0x821B0B80 PC1.2 0x004847A0 PC1.1 0x0047D810 PC1.0 0x0047D9A0 XB1.0 ?.
SInt32 ItemChange::GetItemUses()
{
    TESUsesForm* puses = dynamic_cast<TESUsesForm*>((TESBoundObject*)pContainerObj);
    if (puses)
    {
        BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList;
        if (pkFirst && pkFirst->GetItem())
        {
            ExtraDataList* pextra = pkFirst->m_item;
            if (pextra->GetUses())
                return pextra->GetUses();
        }
        else
            return puses->GetFormUses();
    }
    return -1;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004849C0 XB1.2.1 0x821B0C80 PC1.2 0x004847F0 PC1.1 0x0047D860 PC1.0 0x0047D9F0 XB1.0 ?.
float ItemChange::GetItemCharge()
{
    TESEnchantableForm* pcharge = dynamic_cast<TESEnchantableForm*>((TESBoundObject*)pContainerObj);
    if (pcharge)
    {
        BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList;
        if (pkFirst && pkFirst->GetItem())
        {
            ExtraDataList* pextra = pkFirst->GetItem();
            {
                if (pextra->GetCharge() != -1.0f)
                    return pextra->GetCharge();
                return (float)pcharge->iAmountofEnchantment;
            }
        }
        return (float)pcharge->iAmountofEnchantment;
    }
    return -1.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00484DF0 XB1.2.1 0x821B1508 PC1.2 0x00484C20 PC1.1 0x0047DC70 PC1.0 0x0047DE00 XB1.0 ?.
AlchemyItem* ItemChange::GetPoison()
{
    AlchemyItem* pPoison = 0;
    BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList;
    if (pkFirst && pkFirst->GetItem())
    {
        ExtraDataList* pextra = pkFirst->GetItem();
        if (pextra->GetPoison())
            pPoison = pextra->GetPoison();
    }
    return pPoison;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00488CB0 XB1.2.1 0x821B1B20 PC1.2 0x00488AE0 PC1.1 0x0047DFB0 PC1.0 0x0047E140 XB1.0 ?.
float ItemChange::GetModifiedArmorRating(Actor* apActor)
{
    float fvalue = -1.0f;
    if (pContainerObj->GetFormType() == ARMO_ID)
    {
        float fluck = apActor->GetActorFloatValue(ActorValue::LUCK);
        TESObjectARMO* parmor = (TESObjectARMO*)this->pContainerObj;
        float fskill = apActor->GetActorFloatValue(parmor->GetArmorSkill());
        float fbaseHealth = (float)TESHealthForm::GetFormHealth(parmor);
        float fcondition = fbaseHealth == 0.0f ? 0.0f : GetItemHealth(false) / fbaseHealth;
        fvalue = CombatFormulas::CalcArmorRating((UInt16)(SInt32)parmor->GetCalculatedArmorRating(), fskill, fluck, fcondition);
    }
    return CeilF(fvalue);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004852B0 XB1.2.1 0x821B2730 PC1.2 0x004850E0 PC1.1 0x0047E7A0 PC1.0 0x0047E930 XB1.0 ?.
float ItemChange::GetValueforMenuCol4(bool abCurrent, bool abBarter, Actor* apActor, bool abBuy)
{
    float fvalue = -1.0f;
    TESHealthForm* phealth = dynamic_cast<TESHealthForm*>((TESBoundObject*)pContainerObj);
    TESUsesForm* puses = dynamic_cast<TESUsesForm*>((TESBoundObject*)this->pContainerObj);
    TESSigilStone* psigil = dynamic_cast<TESSigilStone*>((TESBoundObject*)pContainerObj);
    if (phealth)
    {
        fvalue = GetItemHealth(false) / (float)phealth->GetFormHealth() * 100.0f;

    }
    else if (puses && !psigil)
    {
        if (abCurrent)
        {
            if (GetItemUses())
            {
                fvalue = (float)GetItemUses();
        
            }
        }
        else
            fvalue = (float)puses->GetFormUses();
    }
    return fvalue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00487C30 XB1.2.1 0x821C1968 PC1.2 0x00487A60 PC1.1 0x00483360 PC1.0 0x004834F0 XB1.0 ?.
ItemChange* InventoryChanges::GetInventoryObject(TESBoundObject* apObj, UInt32 aId)
{
    ItemChange* pitem = GetObjectInList(apObj, true, aId);
    if (!pitem && !aId)
    {
        TESContainer* container = GetOriginalContainer();
        BSSimpleList<ContainerObject*>* pList = &container->objectList;
        while (pList && (!pList->IsEmpty()))
        {
            ContainerObject* data = pList->m_item;
            if (data->pObj == apObj)
            {
                ItemChange* entry = new ItemChange(apObj, 0);
                pitem = entry;
                entry->iNumber = pList->m_item->i_count;
            }
            pList = pList->m_pkNext;
        }
    }
    return pitem;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00488420 XB1.2.1 0x821C2380 PC1.2 0x00488250 PC1.1 0x00483B30 PC1.0 0x00483CC0 XB1.0 ?.
void InventoryChanges::InitLeveledItems()
{
    BSSimpleList<ContainerObject*>* pList = &GetOriginalContainer()->objectList;
    SInt32 index = 0;
    TESForm* pplayerForm = TESForm::GetFormByNumericID(7);
    TESNPC* pplayer = dynamic_cast<TESNPC*>(pplayerForm);
    short icalclevel = pplayer->GetLevel();
    TESActorBase* pcontactor = dynamic_cast<TESActorBase*>(GetOriginalContainer());
    if (pcontactor && pcontactor->GetLevel() < icalclevel)
        icalclevel = pcontactor->GetLevel();
    for (; pList; pList = pList->m_pkNext)
    {
        if (pList->IsEmpty())
            break;
        if (!pList->m_item->pObj)
            continue;
        ContainerObject* pcont = pList->m_item;
        if (pcont->pObj->GetFormType() != LVLI_ID)
            continue;
        TESLevItem* pObj = (TESLevItem*)pcont->pObj;
        if (!pObj)
            continue;
        if (!IsLevelItemInited(index))
        {
            TESContainer tempcont;
            pObj->CalculateCurrentFormList(icalclevel, abs(pcont->i_count), &tempcont);
            tempcont.AddLevItemContainerToChanges(index, this);
        }
        index++;
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004883D0 XB1.2.1 ? PC1.2 0x00488200 PC1.1 0x00483AD0 PC1.0 0x00483C60 XB1.0 ?.
bool InventoryChanges::IsLevelItemInited(SInt32 aiIndex)
{
    bool bFound = false;
    for (BSSimpleList<ItemChange*>* pNode = pListofChanges; pNode && !pNode->IsEmpty() && pNode->m_item && !bFound; pNode = pNode->m_pkNext)
    {
        ItemChange* pItem = pNode->m_item;
        for (BSSimpleList<ExtraDataList*>* pExtra = pItem->pExtraObjectList; pExtra; pExtra = pExtra->m_pkNext)
        {
            if (!pExtra->m_item)
                break;
            if (pExtra->m_item->GetExtraLevelItemIndex() == aiIndex)
                bFound = true;
        }
    }
    return bFound;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00488650 XB1.2.1 0x821C4098 PC1.2 0x00488480 PC1.1 0x00485190 PC1.0 0x00485320 XB1.0 ?.
void InventoryChanges::SaveGame()
{
    SAVE_BLOCK_BEGIN_LOG();
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    for (BSSimpleList<ItemChange*>* plist = pListofChanges; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        ItemChange* pchange = plist->m_item;
        if (pchange)
        {
            pchange->SaveGame();
            ++icount;
        }
    }
#ifdef XENON  // saves are little-endian
    *pcount = SwapSaveUInt16((UInt16)icount);
#else
    *pcount = (UInt16)icount;
#endif
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x214D, 0x2145, 0x2131), "..\\TES Shared\\InventoryChanges.cpp");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004937E0 XB1.2.1 0x821C4220 PC1.2 0x00493610 PC1.1 0x0048BA40 PC1.0 0x0048BB70 XB1.0 ?.
void InventoryChanges::LoadGame()
{
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0x2154, 0x214C, 0x2138), "..\\TES Shared\\InventoryChanges.cpp");
    UInt16 icount;
    pSaveLoadGame->LoadGameData(&icount, 2);
    for (SInt32 i = 0; i < icount; i++)
    {
        ItemChange* pchange = new ItemChange;
        pchange->LoadGame();
        if (pchange->pContainerObj)
            pListofChanges->AddHead(pchange);
        else
        {
            pchange->DeleteAllExtra();
            delete pchange;
        }
    }
    CleanUpBadData();
    LOAD_BLOCK_END(OBLIVION_SRC_LINE(0x2167, 0x215F, 0x214B), "..\\TES Shared\\InventoryChanges.cpp");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004887C0 XB1.2.1 0x821B33F8 PC1.2 0x004885F0 PC1.1 0x00485300 PC1.0 0x00485490 XB1.0 ?.
void InventoryChanges::InitLoadGame()
{
    for (BSSimpleList<ItemChange*>* plist = pListofChanges; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        ItemChange* pchange = plist->m_item;
        if (pchange)
            pchange->InitLoadGame();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0048F390 XB1.2.1 0x821C43E8 PC1.2 0x0048F1C0 PC1.1 0x0048BD30 PC1.0 0x0048BE60 XB1.0 ?.
void InventoryChanges::RemoveAllHealth()
{
    for (BSSimpleList<ItemChange*>* pkFirst = pListofChanges; pkFirst; pkFirst = pkFirst->m_pkNext)
    {
        if (!pkFirst->GetItem())
            break;
        ItemChange* pitem = pkFirst->m_item;
        ENUM_FORM_ID uiType = pitem->pContainerObj->GetFormType();
        if (uiType != 0x14 && uiType != 0x21)
            continue;
        for (BSSimpleList<ExtraDataList*>* plist = pitem->pExtraObjectList; plist; )
        {
            ExtraDataList* pextra = plist->m_item;
            TESBoundObject* pType = pitem->GetContainerObject();
            pitem->SetItemHealth((float)TESHealthForm::GetFormHealth(pType),
                pPlayer->GetExtra()->GetContainerChanges(), pextra, false);
            if (pextra && pextra->IsExtraListEmpty())
            {
                pitem->pExtraObjectList->Remove(pextra);
                delete pextra;
                plist = pitem->pExtraObjectList;
            }
            else
                plist = plist->m_pkNext;
        }
    }
}

// GLOBAL PC1.2.1 0x00B374D8 XB1.2.1 ? PC1.2 0x00B374D8 PC1.1 0x00AF70A4 PC1.0 0x00ADE1D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkHeavyArmorExpertSpeedMult;
// GLOBAL PC1.2.1 0x00B374E0 XB1.2.1 ? PC1.2 0x00B374E0 PC1.1 0x00AF7054 PC1.0 0x00ADE180 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkHeavyArmorMasterSpeedMult;
// Name & locals src: OR PDB. GLOBAL PC1.2.1 0x00B374E8 XB1.2.1 ? PC1.2 0x00B374E8 PC1.1 0x00AF67B0 PC1.0 0x00ADD9B8 XB1.0 ?
extern SettingT<GameSettingCollection> fPerkLightArmorExpertSpeedMult;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004845A0 XB1.2.1 0x821B02E0 PC1.2 0x004843D0 PC1.1 0x0047D450 PC1.0 0x0047D5E0 XB1.0 ?.
void ItemChange::DeleteAllExtra()
{
    BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList;
    if (pkFirst)
    {
        do
        {
            if (!pkFirst->GetItem())
                break;
            ExtraDataList* pExtra = pkFirst->m_item;
            pkFirst = pkFirst->m_pkNext;
            pExtra->RemoveAll(true);
            if (pExtra)
                delete pExtra;
        } while (pkFirst);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484BC0 XB1.2.1 0x821B11A8 PC1.2 0x004849F0 PC1.1 0x0047DA50 PC1.0 0x0047DBE0 XB1.0 ?.
void ItemChange::SetQuickKey(SInt32 aicount)
{
    if (pExtraObjectList && pExtraObjectList->GetItem())
    {
        ExtraDataList* pextra = this->pExtraObjectList->GetItem();
        if (pextra->GetQuickKey() != -1)
            pextra->SetQuickKey(aicount);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484BF0 XB1.2.1 0x821B1210 PC1.2 0x00484A20 PC1.1 0x0047DA80 PC1.0 0x0047DC10 XB1.0 ?.
SOUL_LEVEL ItemChange::GetSoul()
{
    UInt32 esoul = 0;
    if (pExtraObjectList)
    {
        ExtraDataList* pextra = this->pExtraObjectList->m_item;
        if (pextra && pextra->GetSoul())
            return pextra->GetSoul();
    }
    TESSoulGem* pgem = dynamic_cast<TESSoulGem*>((TESBoundObject*)pContainerObj);
    if (pgem && pgem->GetSoul())
        esoul = pgem->GetSoul();
    return (SOUL_LEVEL)esoul;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484D70 XB1.2.1 0x821B1418 PC1.2 0x00484BA0 PC1.1 0x0047DBF0 PC1.0 0x0047DD80 XB1.0 ?.
SInt32 ItemChange::GetSoulValue()
{
    SInt32 ivalue = -1;
    if (pExtraObjectList)
    {
        ExtraDataList* pextra = this->pExtraObjectList->m_item;
        if (pextra && pextra->GetSoul())
        {
            ivalue = TESSoulGem::GetSoulLevelValue(pextra->GetSoul());
            if (ivalue != -1)
                return ivalue;
        }
    }
    TESSoulGem* pgem = dynamic_cast<TESSoulGem*>((TESBoundObject*)pContainerObj);
    if (pgem && pgem->GetSoul())
    {
        return TESSoulGem::GetSoulLevelValue((SOUL_LEVEL)pgem->GetSoul());
    }
    return ivalue;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484E50 XB1.2.1 0x821B1610 PC1.2 0x00484C80 PC1.1 0x0047DCD0 PC1.0 0x0047DE60 XB1.0 ?.
void ItemChange::RemovePoison()
{
    if (pExtraObjectList && pExtraObjectList->GetItem())
    {
        ExtraDataList* pextra = this->pExtraObjectList->GetItem();
        if (pextra->GetPoison())
        {
            pextra->RemovePoison();
            Interface::UpdateWeaponStatus();
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484F50 XB1.2.1 0x821B1838 PC1.2 0x00484D80 PC1.1 0x0047DDD0 PC1.0 0x0047DF60 XB1.0 ?.
ScriptLocals* ItemChange::GetScriptLocals()
{
    for (BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList; pkFirst; pkFirst = pkFirst->m_pkNext)
    {
        if (!pkFirst->GetItem())
            break;
        ExtraDataList* pextra = pkFirst->m_item;
        if (pextra->GetScriptLocals())
            return pextra->GetScriptLocals();
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004851B0 XB1.2.1 0x821B1D10 PC1.2 0x00484FE0 PC1.1 0x0047E0C0 PC1.0 0x0047E250 XB1.0 ?.
const char* ItemChange::GetIconOne(TESObjectREFR* apRef)
{
    TESForm* powner;
    ExtraDataList* pList;
    if (pExtraObjectList && (pList = pExtraObjectList->m_item) != 0 && pList->GetOwner())
        powner = pList->GetOwner();
    else
        powner = 0;
    TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>((TESBoundObject*)pContainerObj);
    const char* piconFilename;
    TESNPC* pownerNPC;
    if (!powner || !pbipedModel || !(pownerNPC = dynamic_cast<TESNPC*>(powner))
        || !(piconFilename = pbipedModel->GetIcon((SEX)pownerNPC->GetSex())) || !*piconFilename)
        piconFilename = TESTexture::GetTextureName(this->pContainerObj, apRef);
    if (!piconFilename || !*piconFilename)
        return 0;
    return piconFilename;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00485260 XB1.2.1 0x821B22F0 PC1.2 0x00485090 PC1.1 0x0047D270 PC1.0 0x0047D400 XB1.0 ?.
float ItemChange::GetValueforMenuCol2(bool abBarter, Actor* apActor, bool abBuy)
{
    float fvalue = -1.0f;
    TESWeightForm* pweight = dynamic_cast<TESWeightForm*>((TESBoundObject*)pContainerObj);
    if (pweight)
    {
        fvalue = pweight->GetFormWeight();
        if (this->pContainerObj->GetQuestObject())
            fvalue = 0.0f;
    }
    return fvalue;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00485660 XB1.2.1 0x821B2EA0 PC1.2 0x00485490 PC1.1 0x0047EB30 PC1.0 0x0047ECC0 XB1.0 ?.
UInt16 ItemChange::GetSaveSize()
{
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    isize += 0xC;
    for (BSSimpleList<ExtraDataList*>* plist = pExtraObjectList; plist && !plist->IsEmpty(); plist = plist->m_pkNext)
        isize += plist->m_item->GetSaveSize(0x20, 0);
    LOG_SAVE_SIZE(isize, 0x58C, "..\\TES Shared\\InventoryChanges.cpp");
    return isize;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00485730 XB1.2.1 0x821B2F88 PC1.2 0x00485560 PC1.1 0x0047EBF0 PC1.0 0x0047ED80 XB1.0 ?.
void ItemChange::SaveGame()
{
    SAVE_BLOCK_BEGIN_LOG();
    UInt32 iboundID = pContainerObj->GetFormID();
    pSaveLoadGame->SaveNumericID(&iboundID, 4);
    pSaveLoadGame->SaveGameData(&iNumber, 4);
    SInt32 icount = 0;
    int* pcount = (int*)((UInt32*)pSaveLoadGame->GetBufferPointer());
    pSaveLoadGame->SaveGameData(&icount, 4);
    for (BSSimpleList<ExtraDataList*>* plist = pExtraObjectList; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        plist->m_item->SaveGame(0x20, 0);
        ++icount;
    }
    *pcount = icount;
    SAVE_BLOCK_END(0x5AB, "..\\TES Shared\\InventoryChanges.cpp");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004858D0 XB1.2.1 0x821B3138 PC1.2 0x00485700 PC1.1 0x0047ED90 PC1.0 0x0047EF20 XB1.0 ?.
void ItemChange::LoadGame()
{
    LOAD_BLOCK_BEGIN_OUTER(0x5B1, "..\\TES Shared\\InventoryChanges.cpp");
    UInt32 iboundID;
    pSaveLoadGame->LoadNumericID(&iboundID, 4);
    pSaveLoadGame->LoadGameData(&iNumber, 4);
    pContainerObj = dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(iboundID));
    pExtraObjectList = 0;
    SInt32 icount;
    pSaveLoadGame->LoadGameData(&icount, 4);
    if (icount)
    {
        this->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
        for (SInt32 i = 0; i < icount; i++)
        {
            ExtraDataList* pextraDataList = new ExtraDataList;
            pextraDataList->LoadGame(0x20, 0, 0);
            pExtraObjectList->Append(pextraDataList);
        }
    }
    LOAD_BLOCK_END(0x5D5, "..\\TES Shared\\InventoryChanges.cpp");
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00485BC0 XB1.2.1 0x821B33F8 PC1.2 0x004859F0 PC1.1 0x0047F070 PC1.0 0x0047F200 XB1.0 ?.
void ItemChange::InitLoadGame()
{
    BSSimpleList<ExtraDataList*>* plist = pExtraObjectList;
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        ExtraDataList* pextraDataList = plist->m_item;
        if (pextraDataList)
            pextraDataList->InitLoadGame(0x20, 0, 0, pContainerObj);
        plist = plist->m_pkNext;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0048F6A0 XB1.2.1 0x821B3538 PC1.2 0x0048F4D0 PC1.1 0x0048C310 PC1.0 0x0048C440 XB1.0 ?.
const char* ItemChange::GetStatusIcon(SInt32 aiStatusFlags)
{
    static BSStringT<char> strfilename;
    strfilename.Free();
    if (aiStatusFlags == 1)
        strfilename.SPrintF("%s\\icon_small_item_pickup.dds", "Icons");
    else if (aiStatusFlags == 2)
        strfilename.SPrintF("%s\\icon_enchanted_item.dds", "Icons");
    else if (aiStatusFlags == 4)
        strfilename.SPrintF("%s\\icon_poisoned_weapon.dds", "Icons");
    else if (aiStatusFlags == 8)
        strfilename.SPrintF("%s\\icon_broken_item.dds", "Icons");
    else if (aiStatusFlags > 0)
        strfilename.SPrintF("%s\\icon_image_set_%d.dds", "Icons", aiStatusFlags);
    return strfilename.m_data;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00485D50 XB1.2.1 0x821B3670 PC1.2 0x00485B80 PC1.1 0x0047F200 PC1.0 0x0047F390 XB1.0 ?.
InventoryChanges::InventoryChanges(TESObjectREFR* apRef)
{
    pRef = apRef;
    pListofChanges = new BSSimpleList<ItemChange*>;
    if (!pTempRef)
    {
        pTempRef = new TESObjectREFR;
        pTempRef->SetTemporary();
    }
    ResetCachedWeights();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00485E00 XB1.2.1 0x821B37F8 PC1.2 0x00485C30 PC1.1 0x0047F2B0 PC1.0 0x0047F440 XB1.0 ?.
InventoryChanges* InventoryChanges::GetInventoryChanges(TESObjectREFR* apRef, TESContainer* apObject)
{
    InventoryChanges* pinventory = apRef->GetExtra()->GetContainerChanges();
    if (!pinventory)
    {
        pinventory = new InventoryChanges(apRef);
        apRef->GetExtra()->SetContainerChanges(pinventory);
    }
    return pinventory;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00485E80 XB1.2.1 0x821B4110 PC1.2 0x00485CB0 PC1.1 0x0047F330 PC1.0 0x0047F4C0 XB1.0 ?.
ItemChange* InventoryChanges::GetObjectInList(TESBoundObject* apObj, bool ableveled, UInt32 aId)
{
    BSSimpleList<ItemChange*>* pkFirstInventoryChange = pListofChanges;
    bool bSearching = true;
    while (pkFirstInventoryChange && bSearching)
    {
        ItemChange* pchange = pkFirstInventoryChange->m_item;
        if (pchange && pchange->pContainerObj == apObj)
            bSearching = false;
        else
            pkFirstInventoryChange = pkFirstInventoryChange->m_pkNext;
    }
    if (bSearching || !pkFirstInventoryChange)
        return 0;
    ItemChange* pchange = pkFirstInventoryChange->m_item;
    if (!pchange || !aId)
        return pchange;
    for (BSSimpleList<ExtraDataList*>* pkFirstExtraObject = pchange->pExtraObjectList; pkFirstExtraObject; pkFirstExtraObject = pkFirstExtraObject->m_pkNext)
    {
        ExtraDataList* pextra = pkFirstExtraObject->m_item;
        if (pextra && pextra->GetReferencePointer() && pextra->GetReferencePointer()->GetFormID() == aId)
            return pchange;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00485F10 XB1.2.1 0x821B4218 PC1.2 0x00485D40 PC1.1 0x0047F3C0 PC1.0 0x0047F550 XB1.0 ?.
ItemChange* InventoryChanges::WearingRing(bool ableft)
{
    for (BSSimpleList<ItemChange*>* pkFirst = pListofChanges; pkFirst; pkFirst = pkFirst->m_pkNext)
    {
        if (!pkFirst->GetItem())
            return 0;
        ItemChange* pchange = pkFirst->m_item;
        TESBipedModelForm* pObject = TESBipedModelForm::GetFormAsBipedModel(pchange->pContainerObj);
        if (pObject && (pObject->FillsBipedSlot((BIPED_OBJECT)BO_LEFT_RING, false) || pObject->FillsBipedSlot(BO_RIGHT_RING, false)))
        {
            for (BSSimpleList<ExtraDataList*>* pkExtra = pchange->pExtraObjectList; pkExtra; pkExtra = pkExtra->m_pkNext)
            {
                if (!pkExtra->GetItem())
                    break;
                ExtraDataList* pextra = pkExtra->m_item;
                BSExtraData* pData;
                if (ableft)
                    pData = pextra->GetExtraData(EXTRA_WORN_LEFT);
                else
                    pData = pextra->GetExtraData(EXTRA_WORN);
                if (pData)
                    return pchange;
            }
        }
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00486030 XB1.2.1 0x821B43F8 PC1.2 0x00485E60 PC1.1 0x0047F4E0 PC1.0 0x0047F670 XB1.0 ?.
void InventoryChanges::RemoveAllObjectsWorn(bool abSkipCanNotWear)
{
    BSSimpleList<ItemChange*>* pInvList = pListofChanges;
    while (pInvList)
    {
        ItemChange* pitem = pInvList->m_item;
        if (pitem)
        {
            BSSimpleList<ExtraDataList*>* pkFirst = pitem->pExtraObjectList;
            while (pkFirst)
            {
                ExtraDataList* pextra = pkFirst->m_item;
                if (pextra && pextra->GetWorn(false) && !(abSkipCanNotWear && pextra->GetLeveledCreature()))
                {
                    pextra->RemoveWorn(false);
                    pextra->SetCount(0);
                    if (pextra->IsExtraListEmpty())
                    {
                        pkFirst->RemoveHead();
                        delete pextra;
                        continue;
                    }
                }
                pkFirst = pkFirst->m_pkNext;
            }
            if (pitem->pExtraObjectList && pitem->pExtraObjectList->IsEmpty() && pitem->iNumber == 0)
            {
                pInvList->RemoveHead();
                pitem->DeleteAllExtra();
                if (pitem->pExtraObjectList)
                    pitem->pExtraObjectList->RemoveAll();
                operator delete(pitem->pExtraObjectList);
                pitem->pExtraObjectList = 0;
                operator delete(pitem);
                continue;
            }
        }
        pInvList = pInvList->m_pkNext;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00486150 XB1.2.1 0x821B8E40 PC1.2 0x00485F80 PC1.1 0x00480A10 PC1.0 0x00480BA0 XB1.0 ?.
TESBoundObject* InventoryChanges::GetObjectbyPackObjType(PACKAGE_OBJECT_TYPE aeObjectType, SInt32& ainumb)
{
    TESContainer* pContainer = GetOriginalContainer();
    TESBoundObject* pObj = 0;
    for (BSSimpleList<ContainerObject*>* pList = &pContainer->objectList; pList && !pObj; pList = pList->m_pkNext)
    {
        pObj = pList->m_item->pObj;
        if (pObj && TESPackage::GetObjectTypeFromForm(pObj) == aeObjectType)
        {
            BSSimpleList<ItemChange*>* pListInv = FindEntryNode(pListofChanges, pObj);
            ItemChange* pitem = pListInv ? pListInv->m_item : 0;
            if (pitem)
            {
                if (pitem->iNumber + pList->m_item->i_count)
                    ainumb = pitem->iNumber + pList->m_item->i_count;
            }
            else
            {
                ainumb = pList->m_item->i_count;
            }
        }
        else
        {
            pObj = 0;
        }
    }
    for (BSSimpleList<ItemChange*>* pList = this->pListofChanges; pList && !pObj; pList = pList->m_pkNext)
    {
        pObj = pList->m_item->pContainerObj;
        if (pObj && TESPackage::GetObjectTypeFromForm(pObj) == aeObjectType)
        {
            // Name src: inferred.
            // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
            if (!(pRef ? pRef->HasContainer() : 0)->HasObject(pObj))
            {
                SInt32 iCount = pList->m_item->iNumber;
                if (iCount > 0)
                    ainumb = iCount;
            }
        }
        else
        {
            pObj = 0;
        }
    }
    return pObj;
}

// First item of a form type, from the container or the changes, and its count.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00486240 XB1.2.1 0x821B8FD8 PC1.2 0x00486070 PC1.1 0x00480B10 PC1.0 0x00480CA0 XB1.0 ?.
TESBoundObject* InventoryChanges::GetObjectbyType(ENUM_FORM_ID aeFormID, SInt32& ainumb)
{
    TESContainer* pContainer = GetOriginalContainer();
    TESBoundObject* pObj = 0;
    for (BSSimpleList<ContainerObject*>* pList = &pContainer->objectList; pList && !pObj; pList = pList->m_pkNext)
    {
        if (!pList->GetItem())
            break;
        ContainerObject* pData = pList->m_item;
        pObj = pData->pObj;
        if (pObj && pObj->GetFormType() == aeFormID)
        {
            BSSimpleList<ItemChange*>* pListInv = FindEntryNode(pListofChanges, pObj);
            ItemChange* pChange = pListInv ? pListInv->m_item : 0;
            if (pChange)
            {
                if (pChange->iNumber + pData->i_count)
                    ainumb = pChange->iNumber + pData->i_count;
            }
            else
            {
                ainumb = pData->i_count;
            }
        }
        else
        {
            pObj = 0;
        }
    }
    for (BSSimpleList<ItemChange*>* pList = this->pListofChanges; pList && !pObj; pList = pList->m_pkNext)
    {
        if (!pList->GetItem())
            break;
        pObj = pList->m_item->pContainerObj;
        if (pObj && pObj->GetFormType() == aeFormID)
        {
            // Name src: inferred.
            // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
            if (!(pRef ? pRef->HasContainer() : 0)->HasObject(pObj))
            {
                SInt32 iCount = pList->m_item->iNumber;
                if (iCount > 0)
                    ainumb = iCount;
            }
        }
        else
        {
            pObj = 0;
        }
    }
    return pObj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0048B660 XB1.2.1 0x821B9CD0 PC1.2 0x0048B490 PC1.1 0x00487DF0 PC1.0 0x00487F20 XB1.0 ?.
ItemChange* InventoryChanges::GetBestLight(TESActorBase* apActorBase, bool abUseCanNotWear)
{
    float fHighDesire = -FLT_MAX;
    TESObjectLIGH* pBest = 0;
    TESObjectLIGH* pTemp = 0;
    if (abUseCanNotWear)
    {
        ItemChange* pitem = GetWornItem(BO_TORCH, false);
        if (pitem)
        {
            if (pitem->IsFirstExtraLeveledCreature())
                return pitem;
            delete pitem;
        }
    }
    TESContainer* pContainer = GetOriginalContainer();
    BSSimpleList<ContainerObject*>* pList = &pContainer->objectList;
    while (pList)
    {
        ContainerObject* pcontainer = pList->m_item;
        if (!pcontainer)
        {
            pList = pList->m_pkNext;
            continue;
        }
        TESObjectLIGH* plight = dynamic_cast<TESObjectLIGH*>((TESBoundObject*)pcontainer->pObj);
        if (!plight)
        {
            pList = pList->m_pkNext;
            continue;
        }
        BSSimpleList<ItemChange*>* pListInv = pListofChanges;
        bool bSearching = true;
        while (pListInv && bSearching)
        {
            if (pListInv->m_item && pListInv->m_item->pContainerObj == (TESBoundObject*)plight)
                bSearching = false;
            else
                pListInv = pListInv->m_pkNext;
        }
        ItemChange* pchange;
        if (pListInv && (pchange = pListInv->m_item) != 0)
        {
            if (pchange->GetItemOwnership() && pchange->GetItemOwnership() != (TESForm*)apActorBase)
            {
                pList = pList->m_pkNext;
                continue;
            }
            if (pchange->iNumber + pList->m_item->i_count <= 0 && pList->m_item->i_count >= 0)
            {
                pList = pList->m_pkNext;
                continue;
            }
        }
        float fDesire = apActorBase->GetDesirability((TESBoundObject*)plight);
        if (fDesire > fHighDesire)
        {
            fHighDesire = fDesire;
            pBest = plight;
        }
        pList = pList->m_pkNext;
    }
    BSSimpleList<ItemChange*>* pListInv = this->pListofChanges;
    while (pListInv)
    {
        ItemChange* pchange = pListInv->m_item;
        if (pchange)
        {
            TESObjectLIGH* plight = dynamic_cast<TESObjectLIGH*>((TESBoundObject*)pchange->pContainerObj);
            if (plight && (!pchange->GetItemOwnership() || pchange->GetItemOwnership() == (TESForm*)apActorBase) && pchange->iNumber)
            {
                TESContainer* pOwnContainer = GetOriginalContainer();
                if (!pOwnContainer->HasObject(plight))
                {
                    float fDesire = apActorBase->GetDesirability((TESBoundObject*)plight);
                    if (fDesire > fHighDesire)
                    {
                        fHighDesire = fDesire;
                        pTemp = plight;
                    }
                }
            }
        }
        pListInv = pListInv->m_pkNext;
    }
    if (pTemp && pTemp != pBest)
    {
        if (apActorBase->GetDesirability((TESBoundObject*)pTemp) > apActorBase->GetDesirability((TESBoundObject*)pBest))
            pBest = pTemp;
    }
    ItemChange* pFound = GetObjectInList(pBest, true, 0);
    ItemChange* pResult = 0;
    if (pBest)
        pResult = new ItemChange();
    if (pFound)
    {
        pResult->pContainerObj = pFound->pContainerObj;
        if (pFound->pExtraObjectList && pFound->pExtraObjectList->m_item)
        {
            pResult->pExtraObjectList = new BSSimpleList<ExtraDataList*>();
            pResult->pExtraObjectList->AddHead(pFound->pExtraObjectList->m_item);
            pResult->iNumber = pFound->iNumber;
        }
    }
    else if (pBest)
    {
        pResult->pContainerObj = (TESBoundObject*)pBest;
        TESContainer* pOwnContainer = GetOriginalContainer();
        pResult->iNumber = pOwnContainer->GetObjectCount(pBest);
    }
    return pResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004869C0 XB1.2.1 0x821BC4D0 PC1.2 0x004867F0 PC1.1 0x00481810 PC1.0 0x004819A0 XB1.0 ?.
SInt32 InventoryChanges::GetObjectCount(TESBoundObject* apObject)
{
    TESContainer* pContainer = GetOriginalContainer();
    SInt32 icount = pContainer->GetObjectCount(apObject);
    if (icount < 0)
        icount = -icount;
    BSSimpleList<ItemChange*>* pNode = pListofChanges;
    bool bSearching = true;
    while (pNode)
    {
        if (!bSearching)
            break;
        ItemChange* pEntry = pNode->m_item;
        if (pEntry && pEntry->pContainerObj == apObject)
            bSearching = false;
        else
            pNode = pNode->m_pkNext;
    }
    if (pNode)
    {
        ItemChange* pEntry = pNode->m_item;
        if (pEntry)
        {
            if (!icount && !pEntry->iNumber)
                return 1;
            icount += pEntry->iNumber;
        }
    }
    return icount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00487350 XB1.2.1 0x821B4110 PC1.2 0x00487180 PC1.1 0x004823F0 PC1.0 0x00482580 XB1.0 ?.
void InventoryChanges::AddAmountToItemChange(TESBoundObject* apObj, SInt32 iAmount)
{
    BSSimpleList<ItemChange*>* pNode = pListofChanges;
    bool bSearching = true;
    while (pNode)
    {
        if (!bSearching)
            break;
        ItemChange* pitem = pNode->m_item;
        if (pitem && pitem->pContainerObj == apObj)
            bSearching = false;
        else
            pNode = pNode->m_pkNext;
    }
    if (!bSearching && pNode && pNode->m_item)
        pNode->m_item->iNumber += iAmount;
}

// Marks the cached weights as stale.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00484310 XB1.2.1 ? PC1.2 0x00484120 PC1.1 0x0047D2D0 PC1.0 0x0047D460 XB1.0 ?.
void InventoryChanges::ForceWeightRecalculation()
{
    ResetCachedWeights();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004875C0 XB1.2.1 0x821BD750 PC1.2 0x004873F0 PC1.1 0x00482650 PC1.0 0x004827E0 XB1.0 ?.
SInt32 InventoryChanges::GetGoldAmount()
{
    SInt32 iamount = 0;
    TESContainer* porigContainer = GetOriginalContainer();
    for (BSSimpleList<ContainerObject*>* pList = &porigContainer->objectList; pList; pList = pList->m_pkNext)
    {
        if (pList->IsEmpty())
            break;
        TESBoundObject* pObj = pList->m_item->pObj;
        if (!pObj || !TESContainer::IsGold(pObj))
            continue;
        BSSimpleList<ItemChange*>* pListInv = pListofChanges;
        bool bSearching = true;
        while (pListInv && bSearching)
        {
            if (pListInv->m_item && pListInv->m_item->pContainerObj == pObj)
                bSearching = false;
            else
                pListInv = pListInv->m_pkNext;
        }
        ItemChange* pitem = pListInv ? pListInv->m_item : 0;
        if (pitem)
            iamount += pitem->iNumber + pList->m_item->i_count;
        else
        {
            iamount += pList->m_item->i_count;
            if (iamount < 0)
                iamount = -iamount;
        }
    }
    for (BSSimpleList<ItemChange*>* pListInv = this->pListofChanges; pListInv; pListInv = pListInv->m_pkNext)
    {
        if (pListInv->IsEmpty())
            break;
        TESBoundObject* pObj = pListInv->m_item->pContainerObj;
        if (!pObj || !TESContainer::IsGold(pObj))
            continue;
        if (!pRef || !pRef->HasContainer()
            || (!(this->pRef ? this->pRef->HasContainer() : 0)->HasObject(pObj) && pListInv->m_item->iNumber > 0))
            iamount += pListInv->m_item->iNumber;
    }
    return iamount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0048D910 XB1.2.1 0x821BE0F0 PC1.2 0x0048D740 PC1.1 0x00482750 PC1.0 0x004828E0 XB1.0 ?.
bool InventoryChanges::RechargeAll()
{
    bool bret = false;
    bool bRecharged = bret;
    BSSimpleList<ItemChange*>* pInvList = pListofChanges;
    while (pInvList)
    {
        if (pInvList->IsEmpty() || !pInvList->m_item)
            break;
        ItemChange* pitem = pInvList->m_item;
        BSSimpleList<ExtraDataList*>* pkFirst = pitem->pExtraObjectList;
        while (pkFirst)
        {
            if (!pkFirst->GetItem())
                break;
            ExtraDataList* pextra = pkFirst->m_item;
            if (pextra->GetCharge() != -1.0f)
            {
                bRecharged = true;
                pextra->RemoveCharge();
                pextra->SetCount(0);
                if (pextra->IsExtraListEmpty())
                {
                    pkFirst->Remove(pextra);
                    delete pextra;
                    pkFirst = pitem->pExtraObjectList;
                    continue;
                }
            }
            pkFirst = pkFirst->m_pkNext;
        }
        BSSimpleList<ExtraDataList*>* pRemaining = pitem->pExtraObjectList;
        if (pRemaining && pRemaining->IsEmpty() && !pitem->iNumber)
        {
            this->pListofChanges->Remove(pitem);
            pitem->DeleteAllExtra();
            if (pitem->pExtraObjectList)
                pitem->pExtraObjectList->RemoveAll();
            delete pitem->pExtraObjectList;
            pitem->pExtraObjectList = 0;
            operator delete(pitem);
            pInvList = pListofChanges;
        }
        else
            pInvList = pInvList->m_pkNext;
        bret = bRecharged;
    }
    return bret;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00484370 XB1.2.1 ? PC1.2 0x004841A0 PC1.1 0x0047D180 PC1.0 0x0047D2F0 XB1.0 ?.
float CeilF(float afValue)
{
    float fWhole = (float)(int)afValue;
    return (float)(fWhole - afValue >= 0.0f ? fWhole : fWhole + 1.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00487820 XB1.2.1 0x821C1338 PC1.2 0x00487650 PC1.1 0x00482F30 PC1.0 0x004830C0 XB1.0 ?.
bool InventoryChanges::HasObjectId(UInt32 aId)
{
    SInt32 iamount = 0;
    TESContainer* pContainer = GetOriginalContainer();
    BSSimpleList<ContainerObject*>* pNode = &pContainer->objectList;
    if (pNode)
    {
        do
        {
            if (pNode->IsEmpty())
                break;
            ContainerObject* pData = pNode->m_item;
            TESForm* pForm = pData->pObj;
            if (pForm && pForm->GetFormID() == aId)
            {
                BSSimpleList<ItemChange*>* pListInv = FindEntryNode(pListofChanges, pForm);
                ItemChange* pitem = pListInv ? pListInv->m_item : 0;
                SInt32 iCount = pData->i_count;
                if (iCount < 0)
                    return true;
                if (pitem && pitem->iNumber + iCount)
                    iamount += pitem->iNumber + iCount;
                else
                    iamount += iCount;
                if (iamount > 0)
                    return true;
            }
            pNode = pNode->m_pkNext;
        } while (pNode);
    }
    BSSimpleList<ItemChange*>* pListInv = this->pListofChanges;
    if (pListInv)
    {
        do
        {
            if (pListInv->IsEmpty())
                break;
            for (BSSimpleList<ExtraDataList*>* pList = pListInv->m_item->pExtraObjectList; pList; pList = pList->m_pkNext)
            {
                if (!pList->GetItem())
                    break;
                ExtraDataList* pextra = pList->m_item;
                if (pextra->GetReferencePointer() && pextra->GetReferencePointer()->GetFormID() == aId)
                    return true;
            }
            pListInv = pListInv->m_pkNext;
        } while (pListInv);
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00488280 XB1.2.1 0x821C21B8 PC1.2 0x004880B0 PC1.1 0x00483970 PC1.0 0x00483B00 XB1.0 ?.
float InventoryChanges::GetEquippedWeight(Actor* apOwner)
{
    if (fequippedweight == -1.0f)
    {
        float famount = 0.0f;
		BSSimpleList<ItemChange*>* pInvList = pListofChanges;
        while (pInvList)
        {
            if (pInvList->IsEmpty() || !pInvList->m_item)
                break;
            ItemChange* pitem = pInvList->m_item;
            TESObject* pObj = (TESObject*)pitem->pContainerObj;
            if (pitem->GetWorn(false) && pObj->GetFormType() != AMMO_ID)
            {
                float fweight = TESWeightForm::GetFormWeight(pObj);
                if (pObj->GetFormType() == ARMO_ID)
                {
                    TESObjectARMO* parmor = dynamic_cast<TESObjectARMO*>(pObj);
                    if (parmor)
                    {
                        if (parmor->GetArmorWeight() == true)
                        {
                            if (apOwner->GetSkillLevel(ActorValue::HEAVYARMOR) == SkillLevel::EXPERT)
                                fweight *= fPerkHeavyArmorExpertSpeedMult.uValue.f;
							else if (apOwner->GetSkillLevel(ActorValue::HEAVYARMOR) == SkillLevel::MASTER)
                                fweight *= fPerkHeavyArmorMasterSpeedMult.uValue.f;
                        }
                        else if (!parmor->GetArmorWeight() && apOwner->GetSkillLevel(ActorValue::LIGHTARMOR) >= 3)
                        {
                            fweight *= fPerkLightArmorExpertSpeedMult.uValue.f;
                        }
                    }
                }
                famount += pitem->iNumber * fweight;
            }
			pInvList = pInvList->m_pkNext;
        }
        this->fequippedweight = famount;
    }
    return fequippedweight;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00488580 XB1.2.1 0x821C3FB0 PC1.2 0x004883B0 PC1.1 0x004850D0 PC1.0 0x00485260 XB1.0 ?.
UInt16 InventoryChanges::GetSaveSize()
{
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    isize += 2;
    for (BSSimpleList<ItemChange*>* plist = pListofChanges; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        ItemChange* pchange = plist->m_item;
        if (pchange)
            isize += pchange->GetSaveSize();
    }
    LOG_SAVE_SIZE(isize, OBLIVION_SRC_LINE(0x2131, 0x2129, 0x2115), "..\\TES Shared\\InventoryChanges.cpp");
    return isize;
}

// GLOBAL PC1.2.1 0x00B38D30 XB1.2.1 ? PC1.2 0x00B38D30 PC1.1 0x00AF8040 PC1.0 0x00ADF0E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMissingName;

// Display name of the item, or a fallback setting string.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00488DF0 XB1.2.1 0x821B1DF8 PC1.2 0x00488C20 PC1.1 0x0047E170 PC1.0 0x0047E300 XB1.0 ?.
const char* ItemChange::GetFullName()
{
    TESBoundObject* object = pContainerObj;
    TESFullName* pfull = dynamic_cast<TESFullName*>(object);
    if (pfull && pfull->GetFullNameLength())
        return pfull->GetFullName();
    return sMissingName.uValue.str;
}

// Strips the leveled item data from the stack, dropping emptied extra lists.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004847F0 XB1.2.1 ? PC1.2 0x00484620 PC1.1 0x0047D6A0 PC1.0 0x0047D830 XB1.0 ?.
ExtraLeveledItem* ItemChange::RemoveLeveledItemExtra()
{
    ExtraLeveledItem* pData = 0;
    for (BSSimpleList<ExtraDataList*>* pNode = pExtraObjectList; pNode && pNode->m_item; pNode = pNode->m_pkNext)
    {
        ExtraDataList* pList = pNode->m_item;
        if (pList->GetLeveledItem())
        {
            pData = pList->GetLeveledItem();
            pList->RemoveExtra(pData, false);
            if (pList->IsExtraListEmpty())
                this->pExtraObjectList->Remove(pList);
            pNode = pExtraObjectList;
        }
    }
    return pData;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004876C0 XB1.2.1 0x821BE280 PC1.2 0x004874F0 PC1.1 0x00482850 PC1.0 0x004829E0 XB1.0 ?.
void InventoryChanges::CleanUpBoundItems(Actor* apActor)
{
    BSSimpleList<ItemChange*>* pListInv = pListofChanges;
    while (pListInv && (!pListInv->IsEmpty()))
    {
        ItemChange* pInventoryItem = pListInv->m_item;
        bool bRestart = false;
        if (pInventoryItem && pInventoryItem->iNumber > 0)
        {
            TESBoundObject* pObj = pInventoryItem->pContainerObj;
            for (BSSimpleList<ExtraDataList*>* plistextra = pInventoryItem->pExtraObjectList; plistextra; plistextra = plistextra->m_pkNext)
            {
                ExtraDataList* pextra = plistextra->m_item;
                if (!pextra) break;
                if (pextra->GetBoundArmor())
                {
                    pextra->SetCanNotWear(false);
                    apActor->RemoveItem(pObj, pextra, pInventoryItem->iNumber, 0, 0, 0, 0, 0, 1, 0);
                    pListInv = this->pListofChanges;
                    bRestart = true;
                    break;
                }
            }
        }
        if (!bRestart)
            pListInv = pListInv->m_pkNext;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00491690 XB1.2.1 ? PC1.2 0x004914C0 PC1.1 0x00487D80 PC1.0 0x00487EB0 XB1.0 ?.
void InventoryChanges::RemoveItemByType(UInt32 formType, bool useOwnership, UInt32 count)
{
    fcontainerweight = -1.0f;
    SInt32 iCount = 0;
    for (SInt32 iRemaining = count; iRemaining > 0; iRemaining -= iCount)
    {
        TESBoundObject* pItem = GetObjectbyType((ENUM_FORM_ID)formType, iCount);
        if (iCount > iRemaining)
            iCount = iRemaining;
        RemoveItem(0, pItem, useOwnership, iCount, 0, 0, 0, 0, 0, 1, 0);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00487760 XB1.2.1 0x821BE3C8 PC1.2 0x00487590 PC1.1 0x004828F0 PC1.0 0x00482A80 XB1.0 ?.
TESBoundObject* InventoryChanges::GetLeveledCalculatedBaseObject(TESLevItem* apLevelItem)
{
    TESBoundObject* pObject = 0;
    if (apLevelItem)
    {
        TESContainer* pContainer = GetOriginalContainer();
        BSSimpleList<ContainerObject*>* pList = &pContainer->objectList;
        SInt32 index = 0;
        while (pList)
        {
            if (pList->IsEmpty())
                break;
            ContainerObject* pData = pList->m_item;
            TESLevItem* pObj = dynamic_cast<TESLevItem*>(pData->pObj);
            if (pObj)
            {
                if (pObj == apLevelItem)
                    break;
                index++;
            }
            pList = pList->m_pkNext;
        }
        for (BSSimpleList<ItemChange*>* pInvList = pListofChanges; pInvList; pInvList = pInvList->m_pkNext)
        {
            if (pInvList->IsEmpty() || !pInvList->GetItem())
                break;
            ItemChange* pitem = pInvList->m_item;
            for (BSSimpleList<ExtraDataList*>* pkFirst = pitem->pExtraObjectList; pkFirst; pkFirst = pkFirst->m_pkNext)
            {
                if (!pkFirst->GetItem())
                    break;
                if (pkFirst->m_item->GetExtraLevelItemIndex() == index)
                {
                    pObject = pitem->pContainerObj;
                    break;
                }
            }
        }
    }
    return pObject;
}

extern SettingT<GameSettingCollection> iLowResponsibility;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004854F0 XB1.2.1 0x821B2C20 PC1.2 0x00485320 PC1.1 0x0047E9C0 PC1.0 0x0047EB50 XB1.0 ?.
bool ItemChange::ShouldDisplayItem(Actor* apActor, bool abBarter, SInt32 aiRandNumber, bool bOnlyPlayCheck, bool abPickpocket)
{
    bool bResult = false;
    TESBipedModelForm* pbipedform = TESBipedModelForm::GetFormAsBipedModel(pContainerObj);
    if (pbipedform && !pbipedform->GetPlayable())
        return false;
    bool abflag = true;
    if (this->pContainerObj && this->pContainerObj->GetQuestObject() && pPlayer->GetShowQuestItems())
    {
        if ((TESObjectREFR*)apActor == (TESObjectREFR*)pPlayer)
            return false;
    }
    else if ((TESObjectREFR*)apActor == (TESObjectREFR*)pPlayer)
        abflag = false;
    if (abflag)
    {
        BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList;
        if (pkFirst)
        {
            ExtraDataList* pextra = pkFirst->m_item;
            if (pextra && pextra->GetBoundArmor())
                return false;
        }
    }
    if (bOnlyPlayCheck)
        return true;
    if (!abBarter)
    {
        bResult = !GetWorn(false);
    }
    else
    {
        ExtraDataList* pextra = this->pExtraObjectList ? this->pExtraObjectList->m_item : 0;
        if (pextra && pextra->GetOwner() && pextra->GetOwner())
        {
            if (GetItemOwnership() != pPlayer->GetObjectReference() && apActor->GetActorValue(ActorValue::RESPONSIBILITY) > iLowResponsibility.uValue.i)
                return false;
        }
        if (apActor->GetActorBase(false)->SellBuysItem(pContainerObj))
            bResult = true;
#ifdef VIBLIVION_OBSE
        if (pPlayer->GetSkillLevel(ActorValue::MERCANTILE) >= 2 && OBSEHooks::SkillPerkEnabled(ActorValue::MERCANTILE, 2))
#else
        if (pPlayer->GetSkillLevel(ActorValue::MERCANTILE) >= 2)
#endif
            bResult = true;
        pextra = pExtraObjectList ? pExtraObjectList->m_item : 0;
        if (GetWorn(false) && pextra && pextra->GetLeveledCreature())
            bResult = false;
    }
    return bResult;
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00484A40 XB1.2.1 0x821B0FD8 PC1.2 0x00484870 PC1.1 0x0047D8E0 PC1.0 0x0047DA70 XB1.0 ?.
void ItemChange::SetItemOwnership(TESForm* apowner)
{
    if (apowner)
    {
        if (pExtraObjectList && pExtraObjectList->m_item)
        {
            this->pExtraObjectList->m_item->SetOwnership(apowner);
            return;
        }
        ExtraDataList* pextra = new ExtraDataList;
        pextra->SetOwnership(apowner);
        if (!pExtraObjectList)
            pExtraObjectList = new BSSimpleList<ExtraDataList*>;
        pExtraObjectList->AddHead(pextra);
    }
    else if (pExtraObjectList)
    {
        ExtraDataList* pextra = pExtraObjectList->m_item;
        if (pextra)
        {
            pExtraObjectList->Remove(pextra);
            delete pextra;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00485C00 XB1.2.1 0x821B3490 PC1.2 0x00485A30 PC1.1 0x0047F0B0 PC1.0 0x0047F240 XB1.0 ?.
SInt32 ItemChange::GetStatusFlags()
{
    SInt32 iflags = 0;
    if (GetItemOwnership() && GetItemOwnership() != pPlayer->GetObjectReference())
        iflags = SF_STOLEN;
    if (TESEnchantableForm::GetFormEnchanting(pContainerObj))
        iflags |= SF_ENCHANTED;
    if (GetPoison())
        iflags |= SF_POISONED;
    if (GetItemHealth(false) == 0.0f)
        iflags |= SF_BROKEN;
    return iflags;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00A18950 XB1.2.1 ? PC1.2 0x00A18670 PC1.1 0x009F02E0 PC1.0 0x009DEC90 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00487B60 XB1.2.1 0x821C1810 PC1.2 0x00487990 PC1.1 0x00483290 PC1.0 0x00483420 XB1.0 ?.
bool InventoryChanges::HasQuestObject()
{
    bool bfound = false;
    TESContainer* pContainer = GetOriginalContainer();
    for (BSSimpleList<ContainerObject*>* plist = &pContainer->objectList; plist; plist = plist->m_pkNext)
    {
        if (!plist->GetItem())
            break;
        ContainerObject* pco = plist->m_item;
        if (bfound)
            return bfound;
        if (pco->pObj->GetQuestObject())
        {
            TESForm* pForm = pco->pObj;
            BSSimpleList<ItemChange*>* pclist = pListofChanges;
            bfound = true;
            bool bLooking = true;
            while (pclist && bLooking)
            {
                ItemChange* pchange = pclist->m_item;
                if (pchange && pchange->pContainerObj == pForm)
                    bLooking = false;
                else
                    pclist = pclist->m_pkNext;
            }
            if (pclist && pclist->m_item && pclist->m_item->iNumber + pco->i_count == 0)
                bfound = false;
        }
    }
    if (bfound)
        return bfound;
    for (BSSimpleList<ItemChange*>* pclist = this->pListofChanges; pclist && !pclist->IsEmpty(); pclist = pclist->m_pkNext)
    {
        if (bfound)
            break;
        ItemChange* pchange = pclist->m_item;
        if (pchange && pchange->pContainerObj->GetQuestObject() && pchange->iNumber > 0)
            bfound = true;
    }
    return bfound;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484C50 XB1.2.1 0x821B12D0 PC1.2 0x00484A80 PC1.1 0x0047DAE0 PC1.0 0x0047DC70 XB1.0 ?.
void ItemChange::SetSoul(SOUL_LEVEL aeSoul)
{
    TESSoulGem* pgem = dynamic_cast<TESSoulGem*>((TESBoundObject*)pContainerObj);
    if (pgem && pgem->GetSoul())
        return;
    if (!pExtraObjectList)
        this->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
    BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList;
    while (pkFirst && pkFirst->m_item)
    {
        ExtraDataList* pExtra = pkFirst->m_item;
        if (!pExtra->GetSoul())
        {
#ifdef VIBLIVION_OBSE
            OBSEHooks::SoulGemFilled(this, pExtra);
#endif
            pExtra->SetSoul(aeSoul);
            return;
        }
        pkFirst = pkFirst->m_pkNext;
    }
    ExtraDataList* pextra = new ExtraDataList;
    pextra->SetSoul(aeSoul);
    pExtraObjectList->AddHead(pextra);
#ifdef VIBLIVION_OBSE
    OBSEHooks::SoulGemFilled(this, pextra);
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004895B0 XB1.2.1 0x821B38F8 PC1.2 0x004893E0 PC1.1 0x00485870 PC1.0 0x00485A00 XB1.0 ?.
void InventoryChanges::RemoveQuickKeyItem(TESBoundObject* pobject, SInt32 aikey)
{
    BSSimpleList<ItemChange*>* pNode = pListofChanges;
    bool bSearching = true;
    if (!pNode)
        return;
    while (pNode && bSearching)
    {
        ItemChange* pitem = pNode->m_item;
        if (pitem && pitem->pContainerObj == pobject)
            bSearching = false;
        else
            pNode = pNode->m_pkNext;
    }
    if (!pNode)
        return;
    if (!pNode->GetItem())
        return;
    ItemChange* pitem = pNode->m_item;
    for (BSSimpleList<ExtraDataList*>* pkFirst = pitem->pExtraObjectList; pkFirst; pkFirst = pkFirst->m_pkNext)
    {
        ExtraDataList* pextra = pkFirst->m_item;
        if (pextra->GetQuickKey() != (SInt32)aikey)
            continue;
        pextra->RemoveQuickKey();
        if (pextra->IsExtraListEmpty() || (pextra->GetCount() > 1 && pextra->ItemsInList() == 1))
        {
            pitem->pExtraObjectList->Remove(pextra);
            break;
        }
    }
    if (pitem->pExtraObjectList->IsEmpty())
    {
        delete pitem->pExtraObjectList;
        pitem->pExtraObjectList = 0;
        if (!pitem->iNumber)
        {
            this->pListofChanges->Remove(pitem);
            delete pitem;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004896B0 XB1.2.1 0x821B3A50 PC1.2 0x004894E0 PC1.1 0x00485970 PC1.0 0x00485B00 XB1.0 ?.
ItemChange* InventoryChanges::GetQuickKeyItem(TESBoundObject* apObject, SInt32 aiKey)
{
    BSSimpleList<ItemChange*>* pNode = pListofChanges;
    bool bSearching = true;
    while (pNode && bSearching)
    {
        if (pNode->m_item && pNode->m_item->pContainerObj == apObject)
            bSearching = false;
        else
            pNode = pNode->m_pkNext;
    }
    ItemChange* pEntry = pNode ? pNode->m_item : 0;
    ItemChange* pQuickkey = 0;
    if (pEntry)
    {
        BSSimpleList<ExtraDataList*>* pkFirst = pEntry->pExtraObjectList;
        while (pkFirst && !pQuickkey)
        {
            ExtraDataList* pextra = pkFirst->m_item;
            if (pextra && pextra->GetQuickKey() == (SInt32)aiKey)
            {
                pQuickkey = new ItemChange(apObject, pextra->GetCount());
                if (!pQuickkey->pExtraObjectList)
                    pQuickkey->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                pQuickkey->pExtraObjectList->AddHead(pextra);
            }
            pkFirst = pkFirst->m_pkNext;
        }
    }
    return pQuickkey;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00491700 XB1.2.1 0x821BD908 PC1.2 0x00491530 PC1.1 0x00489C80 PC1.0 0x00489DB0 XB1.0 ?.
void InventoryChanges::RemoveGold(TESObjectREFR* apRef, SInt32 aiamount, TESObjectREFR* apCont)
{
    for (BSSimpleList<ContainerObject*>* pList = &GetOriginalContainer()->objectList; pList; pList = pList->m_pkNext)
    {
        if (pList->IsEmpty())
            break;
        TESBoundObject* pObj = pList->m_item->pObj;
        if (pObj && TESContainer::IsGold(pObj))
        {
            RemoveItem(apRef, pObj, 0, aiamount, 0, 0, apCont, 0, 0, 1, 0);
            return;
        }
    }
    for (BSSimpleList<ItemChange*>* pListInv = pListofChanges; pListInv; pListInv = pListInv->m_pkNext)
    {
        if (pListInv->IsEmpty())
            break;
        TESBoundObject* pObj = pListInv->m_item->pContainerObj;
        if (pObj && TESContainer::IsGold(pObj))
        {
            RemoveItem(apRef, pObj, 0, aiamount, 0, 0, apCont, 0, 0, 1, 0);
            return;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00487D20 XB1.2.1 0x821C1A60 PC1.2 0x00487B50 PC1.1 0x00483440 PC1.0 0x004835D0 XB1.0 ?.
ItemChange* InventoryChanges::GetInventoryItem(TESBoundObject* apObject, UInt32 aId)
{
    ItemChange* pResult = 0;
    ItemChange* pitem = GetInventoryObject(apObject, aId);
    if (pitem)
    {
    pResult = new ItemChange(apObject, pitem->GetCount());
    if (pitem->GetExtraDataList() && pitem->pExtraObjectList->ItemsInList())
    {
        if (!pResult->GetExtraDataList())
            pResult->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
        ExtraDataList* pextra = pitem->pExtraObjectList->m_item;
        if (pextra->IsExtraDefaultforContainer(false))
        {
            for (BSSimpleList<ExtraDataList*>* plist = pitem->pExtraObjectList; plist && plist->GetItem(); plist = plist->m_pkNext)
                pResult->pExtraObjectList->Append(plist->GetItem());
        }
        else
            pResult->pExtraObjectList->AddHead(pextra);
    }
    else if (pResult->GetExtraDataList())
    {
        delete pResult->pExtraObjectList;
        pResult->pExtraObjectList = 0;
    }
    }
    return pResult;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0048DF80 XB1.2.1 0x821C25F0 PC1.2 0x0048DDB0 PC1.1 0x00483C90 PC1.0 0x00483E20 XB1.0 ?.
void InventoryChanges::RemoveDefaultLeveledItems()
{
    pRef->AddChange(CHANGE_REFR_INVENTORY);
    BSSimpleList<ItemChange*>* pInvList = pListofChanges;
    while (pInvList)
    {
        if (pInvList->IsEmpty() || !pInvList->GetItem())
            break;
        ItemChange* pitem = pInvList->m_item;
        BSSimpleList<ExtraDataList*>* pkFirst = pitem->pExtraObjectList;
        while (pkFirst)
        {
            ExtraDataList* pextra = pkFirst->m_item;
            if (!pextra)
                break;
            if (pextra->GetLeveledItem())
            {
                pextra->RemoveLevelItemExtra();
                pextra->SetCount(0);
                pitem->iNumber--;
                pkFirst->Remove(pextra);
                delete pextra;
                pkFirst = pitem->pExtraObjectList;
            }
            else
                pkFirst = pkFirst->m_pkNext;
        }
        if (pitem->pExtraObjectList && pitem->pExtraObjectList->IsEmpty() && !pitem->iNumber)
        {
            this->pListofChanges->Remove(pitem);
            if (pitem->pExtraObjectList)
                pitem->pExtraObjectList->RemoveAll();
            delete pitem->pExtraObjectList;
            pitem->pExtraObjectList = 0;
            operator delete(pitem);
            pInvList = pListofChanges;
        }
        else
            pInvList = pInvList->m_pkNext;
    }
}


// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00484850 XB1.2.1 0x821B0740 PC1.2 0x00484680 PC1.1 0x0047D700 PC1.0 0x0047D890 XB1.0 ?.
float ItemChange::GetItemHealth(bool abPercentage)
{
    TESHealthForm* phealth = dynamic_cast<TESHealthForm*>(pContainerObj);
    if (phealth)
    {
        BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList;
        if (pkFirst && pkFirst->GetItem())
        {
            ExtraDataList* pextra = pkFirst->GetItem();
            {
                if (pextra->GetHealth() != -1.0f)
                {
                    if (!abPercentage)
                        return pextra->GetHealth();
                    return FloorF((float)(pextra->GetHealth() / (float)phealth->GetFormHealth() * 100.0f));
                }
                if (!abPercentage) return (float)phealth->GetFormHealth();
                return 100.0f;
            }
        }
        if (!abPercentage)
            return (float)phealth->GetFormHealth();
        return 100.0f;
    }
    return -1.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00488830 XB1.2.1 0x821B08D0 PC1.2 0x00488660 PC1.1 0x00485330 PC1.0 0x004854C0 XB1.0 ?.
void ItemChange::SetItemHealth(float afHealth, InventoryChanges* pchange, ExtraDataList* apextra, bool abdelete)
{
    TESHealthForm* phealth = dynamic_cast<TESHealthForm*>(pContainerObj);
    SInt32 iMaxHealth = TESHealthForm::GetFormHealth(this->pContainerObj);
    SInt32 ihealth = (SInt32)GetItemHealth(false);
    TESObjectREFR* pOwner = pchange->GetRef();
    if (pOwner)
        pOwner->AddChange(CHANGE_REFR_INVENTORY);
    if (!phealth)
        return;
    if (!(afHealth < (float)iMaxHealth) && ihealth <= iMaxHealth)
    {
        BSSimpleList<ExtraDataList*>* pkFirst = this->pExtraObjectList;
        while (pkFirst)
        {
            ExtraDataList* pextra = pkFirst->m_item;
            if (!pextra)
                return;
            if (pextra == apextra)
            {
                pextra->RemoveHealth();
                if (pextra->IsExtraListEmpty() && abdelete)
                {
                    pchange->GetObjectInList(GetContainerObject(), true, 0)->pExtraObjectList->Remove(pextra);
                    delete pextra;
                }
                return;
            }
            pkFirst = pkFirst->m_pkNext;
        }
        return;
    }
    if (!pExtraObjectList)
    {
        ExtraDataList* pextra = new ExtraDataList;
        BSSimpleList<ExtraDataList*>* pList = new BSSimpleList<ExtraDataList*>;
        pextra->SetCharge(afHealth);
        pList->AddHead(pextra);
        pExtraObjectList = pList;
        return;
    }
    BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList;
    while (pkFirst)
    {
        ExtraDataList* pextra = pkFirst->m_item;
        if (!pextra)
            break;
        if (pextra == apextra)
        {
            pextra->SetHealth(afHealth);
            return;
        }
        pkFirst = pkFirst->m_pkNext;
    }
    ExtraDataList* pextra = new ExtraDataList;
    pextra->SetHealth(afHealth);
    pExtraObjectList->AddHead(pextra);
}

// Sets the charge of an enchanted stack, or removes it once it is over the maximum.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00488AA0 XB1.2.1 0x821B0D88 PC1.2 0x004888D0 PC1.1 0x004855D0 PC1.0 0x00485760 XB1.0 ?.
void ItemChange::SetItemCharge(float afNewCharge, InventoryChanges* pchange, ExtraDataList* apextra)
{
    TESEnchantableForm* pcharge = dynamic_cast<TESEnchantableForm*>(pContainerObj);
    if (!pcharge)
        return;
    float fmaxCharge = pcharge->GetFormEnchantmentAmount();
    if (afNewCharge <= fmaxCharge)
    {
        if (!pExtraObjectList)
        {
            ExtraDataList* pextra = new ExtraDataList;
            BSSimpleList<ExtraDataList*>* pLists = new BSSimpleList<ExtraDataList*>;
            pextra->SetCharge(afNewCharge);
            pLists->AddHead(pextra);
            this->pExtraObjectList = pLists;
            return;
        }
        BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList;
        while (pkFirst && pkFirst->m_item)
        {
            if (pkFirst->m_item == apextra)
            {
                pkFirst->m_item->SetCharge(afNewCharge);
                return;
            }
            pkFirst = pkFirst->m_pkNext;
        }
        ExtraDataList* pextra = new ExtraDataList;
        pextra->SetCharge(afNewCharge);
        pExtraObjectList->AddHead(pextra);
    }
    else
    {
        BSSimpleList<ExtraDataList*>* pkFirst = pExtraObjectList;
        while (pkFirst && pkFirst->m_item)
        {
            if (pkFirst->m_item == apextra)
            {
                ExtraDataList* pextra = pkFirst->m_item;
                pextra->RemoveCharge();
                if (pextra->IsExtraListEmpty())
                {
                    ItemChange* pitem = pchange->GetObjectInList(this->pContainerObj, true, 0);
                    pitem->pExtraObjectList->Remove(pextra);
                    delete pextra;
                }
                return;
            }
            pkFirst = pkFirst->m_pkNext;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0048AE30 XB1.2.1 0x821B64B8 PC1.2 0x0048AC60 PC1.1 0x004807C0 PC1.0 0x00480950 XB1.0 ?.
void InventoryChanges::AddChangeItem(ItemChange* apChange, bool abDelete)
{
    fcontainerweight = -1.0f;
    if (!apChange)
        return;
    if (pRef)
        this->pRef->AddChange(CHANGE_REFR_INVENTORY);
    ItemChange* pitem = GetObjectInList(apChange->GetContainerObject(), true, 0);
    TESBoundObject* pobject = apChange->GetContainerObject();
    if (apChange->pExtraObjectList && apChange->pExtraObjectList->IsEmpty())
    {
        delete apChange->pExtraObjectList;
        apChange->pExtraObjectList = 0;
    }
    if (pitem)
    {
        pitem->iNumber += apChange->iNumber;
        if (!apChange->pExtraObjectList || !apChange->pExtraObjectList->IsEmpty())
        {
            BSSimpleList<ExtraDataList*>* pkFirst = pitem->pExtraObjectList;
            BSSimpleList<ExtraDataList*>* pChangeFirst = apChange->pExtraObjectList;
            while (pChangeFirst && pChangeFirst->m_item)
            {
                ExtraDataList* pCurrent = pChangeFirst->m_item;
                bool bflag = true;
                if (pCurrent->GetReferencePointer())
                    pCurrent->SetReferencePointer(pRef);
                if (pkFirst)
                {
                    do
                    {
                        if (!pkFirst->GetItem())
                            break;
                        ExtraDataList* pcompare = pkFirst->m_item;
                        if (!bflag)
                            break;
                        if (pCurrent && !pCurrent->CompareListForContainer(pcompare))
                        {
                            pcompare->SetCount(pcompare->GetCount() + pCurrent->GetCount());
                            bflag = false;
                        }
                        else
                            pkFirst = pkFirst->m_pkNext;
                    } while (pkFirst);
                }
                if (bflag)
                {
                    if (!pitem->pExtraObjectList)
                        pitem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                    BSSimpleList<ExtraDataList*>* destination = pitem->pExtraObjectList;
                    destination->AddHead(pCurrent);
                }
                pChangeFirst = pChangeFirst->m_pkNext;
            }
            if (abDelete)
            {
                delete apChange;
                apChange = 0;
            }
        }
        ItemChange* pCheck = GetObjectInList(pobject, true, 0);
        if (pCheck && (!pCheck->pExtraObjectList || pCheck->pExtraObjectList->IsEmpty()) && !pCheck->iNumber)
        {
            pListofChanges->Remove(pCheck);
            delete pCheck;
            if (apChange)
                delete apChange;
        }
    }
    else
        this->pListofChanges->Append(apChange);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00486790 XB1.2.1 0x821BC198 PC1.2 0x004865C0 PC1.1 0x004815E0 PC1.0 0x00481770 XB1.0 ?.
ItemChange* InventoryChanges::GetWornItem(BIPED_OBJECT aeBodyPart, bool bOnlyArmor)
{
    ItemChange* pitem;
    ExtraDataList* pExtra;
    bool bflag = false;
    for (BSSimpleList<ItemChange*>* pList = pListofChanges; pList; pList = pList->m_pkNext)
    {
        pitem = pList->m_item;
        if (!pitem)
            break;
        pExtra = 0;
        if (pitem->HasLeveledExtra() && pitem->iNumber < 0)
            pitem->SetWorn(false, false, true);
        for (BSSimpleList<ExtraDataList*>* pkFirst = pitem->pExtraObjectList; pkFirst; pkFirst = pkFirst->m_pkNext)
        {
            if (!pkFirst->m_item)
                break;
            if (bflag)
                break;
            pExtra = pkFirst->m_item;
            if (!pExtra->GetWorn(false))
                continue;
            switch (aeBodyPart)
            {
            case BO_WEAPON:
                if (pitem->pContainerObj->GetFormType() == WEAP_ID)
                    bflag = true;
                break;
            case BO_TORCH:
                if (pitem->pContainerObj->GetFormType() == LIGH_ID)
                    bflag = true;
                break;
            case BO_QUIVER:
                if (pitem->pContainerObj->GetFormType() == AMMO_ID)
                    bflag = true;
                break;
            case BO_RIGHT_RING:
            case BO_LEFT_RING:
            {
                TESBipedModelForm* pform = TESBipedModelForm::GetFormAsBipedModel(pitem->pContainerObj);
                if (!pform)
                    break;
                if (!pform->FillsBipedSlot((BIPED_OBJECT)BO_LEFT_RING, false) && !pform->FillsBipedSlot(BO_RIGHT_RING, false))
                    break;
                if (aeBodyPart == BO_LEFT_RING)
                {
                    if (pExtra->GetWorn(true))
                        bflag = true;
                }
                else if (aeBodyPart == BO_RIGHT_RING)
                {
                    if (!pExtra->GetWorn(true))
                        bflag = true;
                }
                break;
            }
            case BO_BACK_WEAPON:
            case BO_SIDE_WEAPON:
                break;
            default:
            {
                TESBipedModelForm* pform = TESBipedModelForm::GetFormAsBipedModel(pitem->pContainerObj);
                if (pform && pform->FillsBipedSlot(aeBodyPart, false))
                    bflag = true;
                break;
            }
            }
        }
        if (bflag)
            break;
    }
    if (!bflag)
        return 0;
    if (bOnlyArmor && pitem->pContainerObj->GetFormType() != ARMO_ID)
        return 0;
    ItemChange* pitemreturn = new ItemChange();
    pitemreturn->pContainerObj = pitem->pContainerObj;
    if (!pitemreturn->pExtraObjectList)
        pitemreturn->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
    pitemreturn->pExtraObjectList->AddHead(pExtra);
    pitemreturn->iNumber = pExtra->GetCount();
    return pitemreturn;

}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0048D6C0 XB1.2.1 0x821BC5A0 PC1.2 0x0048D4F0 PC1.1 0x00481890 PC1.0 0x00481A20 XB1.0 ?.
SInt32 InventoryChanges::GetCount()
{
    SInt32 icount = 0;
    if (GetOriginalContainer())
    {
        TESContainer* pContainer = GetOriginalContainer();
        BSSimpleList<ContainerObject*>* plist = &pContainer->objectList;
        while (plist)
        {
            ContainerObject* pobject = plist->m_item;
            if (!pobject)
                break;
            TESLevItem* pObj = dynamic_cast<TESLevItem*>((TESBoundObject*)pobject->pObj);
            if (!pObj)
            {
                ItemChange* pitem = GetObjectInList(pobject->pObj, true, 0);
                SInt32 iBase = pobject->i_count;
                SInt32 iAbs = iBase < 0 ? -iBase : iBase;
                if (!pitem)
                    icount++;
                else if (iAbs + pitem->iNumber > 0 && (iBase >= 0 || pitem->iNumber > iBase))
                {
                    if (pitem->pExtraObjectList && pitem->pExtraObjectList->m_item)
                    {
                        icount += pitem->GetAmountNonDefaultExtra();
                        if (pitem->HasStolenData())
                            icount++;
                        if (pitem->GetExtraTotalCount() < pitem->iNumber + pobject->i_count && !pitem->GetWorn(false))
                            icount++;
                    }
                    else
                        icount++;
                }
            }
            plist = plist->m_pkNext;
        }
    }
    SInt32 itempcount = icount;
    BSSimpleList<ItemChange*>* pkFirst = this->pListofChanges;
    while (pkFirst)
    {
        ItemChange* pitem = pkFirst->m_item;
        if (!pitem)
            break;
        if (pitem->iNumber > 0)
        {
            if (!GetOriginalContainer() || !GetOriginalContainer()->HasObject(pitem->pContainerObj))
            {
                icount += pitem->GetAmountNonDefaultExtra();
                if (pitem->HasStolenData())
                    icount++;
                if (pitem->GetExtraTotalCount() < pitem->iNumber)
                    icount++;
                if (pitem->iNumber < 0 && !(pitem->pExtraObjectList && pitem->pExtraObjectList->GetItem() && pitem->pExtraObjectList->GetItem()->HasLeveledItem()))
                {
                    pListofChanges->Remove(pitem);
                    pitem->DeleteAllExtra();
                    delete pitem;
                    pkFirst = pListofChanges;
                    icount = itempcount;
                    continue;
                }
            }
        }
        pkFirst = pkFirst->m_pkNext;
    }
    return icount + 1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00487930 XB1.2.1 0x821C14E0 PC1.2 0x00487760 PC1.1 0x00483040 PC1.0 0x004831D0 XB1.0 ?.
bool InventoryChanges::ContainerHasObjects(TESBoundObject* apObj, PACKAGE_OBJECT_TYPE aeObjectType, SInt32 ainumber, PACKAGE_OBJECT_TYPE& aeMatchId, UInt32 aId, TESObjectREFR* apRef)
{
    SInt32 iamount = 0;
    if (aId)
        return HasObjectId(aId);
    Actor* pactor = 0;
    if (apRef)
        pactor = dynamic_cast<Actor*>(apRef);
    SInt32 iNeeded = (SInt32)ainumber;
    TESContainer* pContainer = GetOriginalContainer();
    for (BSSimpleList<ContainerObject*>* pList = &pContainer->objectList; pList; pList = pList->m_pkNext)
    {
        if (pList->IsEmpty())
            break;
        TESBoundObject* pObj = pList->m_item->pObj;
        if (!pObj)
            continue;
        if (!((apObj && pObj == apObj) || (!apObj && aeObjectType && TESPackage::FormMatchesPackageObjectType(pObj, aeObjectType))))
            continue;
        ItemChange* pitem = GetObjectInList(pObj, true, aId);
        if (!pitem)
        {
            if (pactor)
            {
                BaseProcess* pProcess = pactor->GetCurrentAIProcess();
                if (pProcess)
                    pProcess->SetItemBeingUsed((TESBoundObject*)pObj);
            }
            aeMatchId = TESPackage::GetObjectTypeFromForm(pObj);
            return true;
        }
        SInt32 iCount = pList->m_item->i_count;
        if (iCount < 0)
            return true;
        iamount += pitem->iNumber + iCount;
        if (pactor)
        {
            BaseProcess* pProcess = pactor->GetCurrentAIProcess();
            if (pProcess)
                pProcess->SetItemBeingUsed(pitem->GetContainerObject());
        }
        aeMatchId = TESPackage::GetObjectTypeFromForm(pitem->GetContainerObject());
    }
    if (iamount >= iNeeded)
        return true;
    if (apObj)
    {
        ItemChange* pitem = GetObjectInList(apObj, true, aId);
        if (!pitem || pitem->iNumber < iNeeded)
            return false;
        if (pactor)
        {
            BaseProcess* pProcess = pactor->GetCurrentAIProcess();
            if (pProcess)
                pProcess->SetItemBeingUsed(pitem->GetContainerObject());
        }
        aeMatchId = TESPackage::GetObjectTypeFromForm(pitem->GetContainerObject());
        return true;
    }
    for (BSSimpleList<ItemChange*>* pList = pListofChanges; pList && pList->m_item; pList = pList->m_pkNext)
    {
        if (pList->m_item->GetContainerObject() && aeObjectType && TESPackage::FormMatchesPackageObjectType(pList->m_item->GetContainerObject(), aeObjectType) && pList->m_item->iNumber >= iNeeded)
        {
            if (pactor)
            {
                BaseProcess* pProcess = pactor->GetCurrentAIProcess();
                if (pProcess)
                    pProcess->SetItemBeingUsed(pList->m_item->GetContainerObject());
            }
            aeMatchId = TESPackage::GetObjectTypeFromForm(pList->m_item->GetContainerObject());
            return true;
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0048F180 XB1.2.1 0x821C3CE8 PC1.2 0x0048EFB0 PC1.1 0x00484EC0 PC1.0 0x00485050 XB1.0 ?.
void InventoryChanges::ClearAllChangeItems()
{
    BSSimpleList<ItemChange*>* pkFirst = pListofChanges;
    ItemChange* pitem;
    while (pkFirst && (pitem = pkFirst->m_item) != 0)
    {
        while (pitem->pExtraObjectList && pitem->pExtraObjectList->GetItem())
        {
            ExtraDataList* pextra = pitem->pExtraObjectList->GetItem();
            pitem->pExtraObjectList->RemoveHead();
            if (!pextra)
                continue;
            TESObjectREFR* pref = pextra->GetOriginalReference();
            if (!pref)
                continue;
            if (pref->HasContainer())
            {
                pextra->RemoveOriginalReferenceExtra();
                if (pextra->ItemsInList() < 2 && pextra->GetCount())
                    pextra->RemoveCount();
                pitem->pExtraObjectList->Remove(pextra);
                InventoryChanges* pchangeref = pref->GetExtra()->GetContainerChanges();
                bool bdelete = true;
                if (pchangeref)
                {
                    ItemChange* pChange = pchangeref->GetObjectInList(pitem->pContainerObj, true, 0);
                    if (pChange && pChange->pExtraObjectList)
                    {
                        BSSimpleList<ExtraDataList*>* ptempObj = pChange->pExtraObjectList;
                        do
                        {
                            if (!ptempObj->m_item || !bdelete)
                                break;
                            if (ptempObj->m_item == pextra)
                                bdelete = false;
                            else
                                ptempObj = ptempObj->m_pkNext;
                        } while (ptempObj);
                    }
                }
                pchangeref = pPlayer->GetExtra()->GetContainerChanges();
                if (pchangeref)
                {
                    ItemChange* pChange = pchangeref->GetObjectInList(pitem->pContainerObj, true, 0);
                    if (pChange && pChange->pExtraObjectList)
                    {
                        BSSimpleList<ExtraDataList*>* ptempObj = pChange->pExtraObjectList;
                        do
                        {
                            if (!ptempObj->m_item || !bdelete)
                                break;
                            if (ptempObj->m_item == pextra)
                                bdelete = false;
                            else
                                ptempObj = ptempObj->m_pkNext;
                        } while (ptempObj);
                    }
                }
                if (!bdelete)
                    continue;
            }
            else
            {
                pextra->RemoveOriginalReferenceExtra();
                if (pextra->GetScript())
                    continue;
            }
            delete pextra;
        }
        pkFirst->Remove(pitem);
        delete pitem;
    }
}

static inline ItemChange* FindItemChange(BSSimpleList<ItemChange*>*, TESForm*);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00487E40 XB1.2.1 0x821C1BD0 PC1.2 0x00487C70 PC1.1 0x00483550 PC1.0 0x004836E0 XB1.0 ?.
float InventoryChanges::GetInventoryWeight()
{
    Actor* pActor = 0;
    if (pRef->IsActor())
        pActor = (Actor*)this->pRef;
    if (fcontainerweight != -1.0f)
        return this->fcontainerweight;
    float famount = 0.0f;
    float fweight;
    TESContainer* pContainer = GetOriginalContainer();
    BSSimpleList<ContainerObject*>* pList = &pContainer->objectList;
    while (pList)
    {
        if (pList->IsEmpty())
            break;
        TESBoundObject* pObj = pList->m_item->pObj;
        if (!pObj->GetQuestObject())
        {
            fweight = TESWeightForm::GetFormWeight(pObj);
            if (fweight == -1.0f)
                fweight = 0.0f;
            ItemChange* pitem = GetObjectInList(pObj, true, 0);
            if (!pitem)
                famount += fweight * pList->m_item->i_count;
            else if (pitem && pitem->iNumber + pList->m_item->i_count)
                famount += fweight * (pitem->iNumber + pList->m_item->i_count);
        }
        pList = pList->m_pkNext;
    }
    for (BSSimpleList<ItemChange*>* pInvList = this->pListofChanges; pInvList; pInvList = pInvList->m_pkNext)
    {
        if (pInvList->IsEmpty() || !pInvList->m_item)
            break;
        ItemChange* pitem = pInvList->m_item;
        TESBoundObject* pObj = pitem->GetContainerObject();
        if (!pObj)
            continue;
        if (GetOriginalContainer() && GetOriginalContainer()->HasObject(pObj))
            continue;
        if (pObj->GetQuestObject())
            continue;
        fweight = TESWeightForm::GetFormWeight(pObj);
        TESObjectARMO* parmor = 0;
        if (pObj->GetFormType() == ARMO_ID)
            parmor = (TESObjectARMO*)pObj;
        SInt32 count = pitem->iNumber;
        if (pActor && parmor && pitem->GetWorn(false))
        {
            float fweightWithPerk = fweight;
            if (parmor->GetArmorWeight() == 1)
            {
                if (pActor->GetSkillLevel(ActorValue::HEAVYARMOR) == SkillLevel::EXPERT)
                    fweightWithPerk = fweight * *fPerkHeavyArmorExpertSpeedMult.GetFloatPtr();
                else if (pActor->GetSkillLevel(ActorValue::HEAVYARMOR) == SkillLevel::MASTER)
                    fweightWithPerk = *fPerkHeavyArmorMasterSpeedMult.GetFloatPtr() * fweight;
            }
            else if (!parmor->GetArmorWeight() && pActor->GetSkillLevel(ActorValue::LIGHTARMOR) >= 3)
                fweightWithPerk = fweight * *fPerkLightArmorExpertSpeedMult.GetFloatPtr();
            if (count > 0)
            {
                famount += fweightWithPerk;
                count--;
            }
        }
        if (count > 0)
            famount += count * fweight;
    }
    fcontainerweight = famount;
    if (pRef->IsActor() && pRef)
    {
        Actor* pactor = (Actor*)pRef;
        BaseProcess* pProcess = pactor->GetCurrentAIProcess();
        if (pProcess)
            pProcess->ResetEncumbrance();
    }
    return fcontainerweight;
}

float CeilF(float afValue);

// Damage or armor rating of the item shown in the inventory menu.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004891C0 XB1.2.1 0x821B2388 PC1.2 0x00488FF0 PC1.1 0x0047E510 PC1.0 0x0047E6A0 XB1.0 ?.
float ItemChange::GetValueforMenuCol3(bool abBarter, Actor* apActor, bool abBuy)
{
    float fvalue = -1.0f;
    UInt32 itype = GetTypeforMenu();
    TESQualityForm* pquality = dynamic_cast<TESQualityForm*>((TESBoundObject*)pContainerObj);
    if (!pquality)
    {
    float fluck = pPlayer->GetActorFloatValue(ActorValue::LUCK);
    float fstrength = (float)pPlayer->GetActorValue(ActorValue::STRENGTH);
    float fagility = (float)pPlayer->GetActorValue(ActorValue::AGILITY);
    float ffatigue = pPlayer->GetFatiguePercentage();
    if (itype == 1)
    {
        if (this->pContainerObj->GetFormType() == WEAP_ID)
        {
            TESObjectWEAP* pweap = (TESObjectWEAP*)pContainerObj;
            if (pweap->GetWeaponType() == WEAPON_STAFF)
                fvalue = -1.0f;
            else
            {
                float fskill = pPlayer->GetActorFloatValue(pweap->GetWeaponSkill());
                UInt32 uiDamage = pweap->GetAttackDamage();
#if (OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)) // Xbox: pre-1.2 float path
                float dHealth = GetItemHealth(false);
#else
                double dHealth = GetItemHealth(false);
#endif
                float fcondition = dHealth / (float)(UInt32)TESHealthForm::GetFormHealth(pweap);
                float fAttribute = pweap->GetWeaponType() == WEAPON_MARKSMAN_BOW ? fagility : fstrength;
                fvalue = CombatFormulas::CalcWeaponDamage((SInt32)fskill, (SInt32)fluck, (SInt32)fAttribute, ffatigue, uiDamage, fcondition, 1.0f, true);
            }
        }
        else
        {
            TESAmmo* pAmmo = (TESAmmo*)pContainerObj;
            float fskill = pPlayer->GetActorFloatValue(ActorValue::MARKSMAN);
            UInt32 uiDamage = pAmmo->GetAttackDamage();
            fvalue = CombatFormulas::CalcWeaponDamage((SInt32)fskill, (SInt32)fluck, (SInt32)fagility, ffatigue, uiDamage, 1.0f, 1.0f, true);
        }
        fvalue = RoundToMultiple(fvalue, 1.0f);
    }
    else if (pContainerObj->GetFormType() == ARMO_ID)
    {
        TESObjectARMO* parmor = (TESObjectARMO*)pContainerObj;
        float fskill = pPlayer->GetActorFloatValue(parmor->GetArmorSkill());
#if (OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)) // Xbox: pre-1.2 float path
        float dHealth = GetItemHealth(false);
#else
        double dHealth = GetItemHealth(false);
#endif
        float fcondition = dHealth / (float)(UInt32)TESHealthForm::GetFormHealth(parmor);
        fvalue = CeilF(CombatFormulas::CalcArmorRating((UInt16)(SInt32)parmor->GetCalculatedArmorRating(), fskill, fluck, fcondition));
    }
    }
    else
        fvalue = (float)(UInt8)(SInt32)pquality->cQuality;
    return fvalue;
}

extern SettingT<GameSettingCollection> fMagicCEEnchantMagOffset;

// Barter value of the item, adjusted for buying or selling.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00488E50 XB1.2.1 0x821B1EA8 PC1.2 0x00488C80 PC1.1 0x0047E1D0 PC1.0 0x0047E360 XB1.0 ?.
float ItemChange::GetValueforMenuCol1(bool abBarter, Actor* apActor, bool abBuy)
{
    float fvalue = -1.0f;
    TESValueForm* pvalue = dynamic_cast<TESValueForm*>((TESBoundObject*)pContainerObj);
    MagicItem* pmagicItem = dynamic_cast<MagicItem*>((TESBoundObject*)this->pContainerObj);
    TESEnchantableForm* penchant = dynamic_cast<TESEnchantableForm*>((TESBoundObject*)pContainerObj);
    EnchantmentItem* pitemenc = TESEnchantableForm::GetFormEnchanting(pContainerObj);
    if (pvalue || pmagicItem)
    {
        if (pvalue)
        {
            if (!penchant || !pitemenc)
                fvalue = (float)pvalue->GetFormValue();
            else if (pitemenc->data.eCastingType == MagicSystem::CONSTANT_EFFECT)
            {
                fvalue = (float)pvalue->GetFormValue();
                if (fvalue != 0.0f)
                {
                    for (EffectItemList* plist = pitemenc; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
                    {
                        EffectItem* peffectItem = plist->m_item;
                        if (!peffectItem)
                            break;
                        EffectSetting* psetting = peffectItem->GetEffectSetting();
                        SInt32 imag = (((psetting->IsFlagSet(EffectSetting::NO_MAGNITUDE)) ? true : false)) ? (SInt32)*fMagicCEEnchantMagOffset.GetFloatPtr() : peffectItem->GetMagnitude();
                        fvalue += psetting->GetConstantEffectBarterFactor() * imag;
                    }
                }
            }
            else
            {
                float fenchantpoints = (float)(UInt16)TESEnchantableForm::GetFormEnchantmentAmount(pContainerObj);
                float feffectcost = pitemenc->GetCost(0);
                if (pContainerObj->GetFormType() == BOOK_ID)
                {
                    fvalue = feffectcost * *fScrollCostMult.GetFloatPtr();
                    fvalue = pvalue->GetFormValue() + fvalue;
                }
                else
                    fvalue = GamePlayFormulas::CalculateEnchantmentCost((float)pvalue->GetFormValue(), fenchantpoints, feffectcost);
            }
        }
        else
        {
            fvalue = pmagicItem->GetCost(0);
        }
        float foriginalvalue = fvalue;
        if ((UInt8)abBarter)
        {
            // The barter price is rounded up; it never goes past the base value in the trader's favour,
            // and a master of mercantile (level 4) trades at the base value.
            if ((UInt8)abBuy)
            {
                float fRate = pPlayer->GetBuyValuePercentage((Actor*)apActor);
                float fpercent = fRate - pPlayer->ibuypercent * 0.01;
                fvalue = fpercent * foriginalvalue;
                fvalue = CeilF(fvalue);
#ifdef VIBLIVION_OBSE
                if (fvalue < foriginalvalue || (pPlayer->GetSkillLevel((ActorValue::Index)((UInt32)0x1D)) >= 4 && OBSEHooks::SkillPerkEnabled(0x1D, 4)))
#else
                if (fvalue < foriginalvalue || pPlayer->GetSkillLevel((ActorValue::Index)((UInt32)0x1D)) >= 4)
#endif
                    fvalue = foriginalvalue;
            }
            else
            {
                Actor* pVendor = (Actor*)apActor;
                float fRate = pPlayer->GetSellValuePercentage(pVendor);
                float fpercent = fRate + pPlayer->ibuypercent * 0.01;
                fvalue = fpercent * foriginalvalue;
                if (pPlayer->GetSkillLevel((ActorValue::Index)((UInt32)0x1D)) < 1)
                {
                    float fhealth = GetItemHealth(true);
                    if (fhealth >= 0.0f)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        fvalue = (fhealth * 0.01f) * fvalue;
#else
                        fvalue = fhealth * 0.009999999776482582 * fvalue;
#endif
                }
                fvalue = CeilF(fvalue);
                if (fvalue > foriginalvalue || pPlayer->GetSkillLevel((ActorValue::Index)((UInt32)0x1D)) >= 4)
                    fvalue = foriginalvalue;
                float fbarterGoldCurrent = (float)(UInt32)pVendor->GetBarterGoldBase();
                if (fvalue > fbarterGoldCurrent)
                    fvalue = fbarterGoldCurrent;
            }
        }
    }
    return fvalue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0048B9C0 XB1.2.1 0x821BA090 PC1.2 0x0048B7F0 PC1.1 0x00488160 PC1.0 0x00488290 XB1.0 ?.
ItemChange* InventoryChanges::GetBestAmmo(TESActorBase* apActorBase, bool abUseCanNotWear)
{
    float fHighDesire = -FLT_MAX;
    TESAmmo* pBest = 0;
    TESAmmo* pTemp = 0;
    TESActorBase* pBase = (TESActorBase*)apActorBase;
    if (abUseCanNotWear)
    {
        ItemChange* pitem = GetWornItem(BO_QUIVER, false);
        if (pitem)
        {
            if (pitem->IsFirstExtraLeveledCreature())
                return pitem;
            delete pitem;
        }
    }
    TESContainer* pContainer = GetOriginalContainer();
    BSSimpleList<ContainerObject*>* pList = &pContainer->objectList;
    while (pList)
    {
        ContainerObject* pcont = pList->m_item;
        if (!pcont)
        {
            pList = pList->m_pkNext;
            continue;
        }
        TESAmmo* pObj = dynamic_cast<TESAmmo*>((TESBoundObject*)pcont->pObj);
        if (!pObj)
        {
            pList = pList->m_pkNext;
            continue;
        }
        ItemChange* pChange = GetObjectInList(pObj, true, 0);
        SInt32 inum = 0;
        if (pChange)
        {
            ExtraDataList* pcurextra;
            TESForm* pOwner = pChange->GetItemOwnership();
            if (pOwner != apActorBase && pChange->iNumber > 0)
            {
                BSSimpleList<ExtraDataList*>* pextralist = pChange->pExtraObjectList;
                while (pextralist && pextralist->m_item)
                {
                    if (pextralist->m_item->GetOwner())
                        inum++;
                    pextralist = pextralist->m_pkNext;
                }
            }
            if (pChange->GetItemOwnership())
            {
                if (inum >= pChange->iNumber + pList->m_item->i_count)
                {
                    pList = pList->m_pkNext;
                    continue;
                }
            }
            if (pChange->iNumber + pList->m_item->i_count <= 0 && pList->m_item->i_count >= 0)
            {
                pList = pList->m_pkNext;
                continue;
            }
        }
        float fDesire = pBase->GetDesirability(pObj);
        if (fDesire > fHighDesire)
        {
            fHighDesire = fDesire;
            pBest = pObj;
        }
        pList = pList->m_pkNext;
    }
    BSSimpleList<ItemChange*>* pListInv = this->pListofChanges;
    while (pListInv)
    {
        ItemChange* pChange = pListInv->m_item;
        if (!pChange)
        {
            pListInv = pListInv->m_pkNext;
            continue;
        }
        TESAmmo* pObj = dynamic_cast<TESAmmo*>(pChange->pContainerObj);
        if (!pObj)
        {
            pListInv = pListInv->m_pkNext;
            continue;
        }
        if (pChange->HasLeveledExtra() && pChange->iNumber < 0)
        {
            pListInv = pListInv->m_pkNext;
            continue;
        }
        ExtraDataList* pcurextra;
        if (pChange->GetItemOwnership())
        {
            TESForm* pOwner = pChange->GetItemOwnership();
            if (pOwner != apActorBase)
            {
                pListInv = pListInv->m_pkNext;
                continue;
            }
        }
        if (!pChange->iNumber)
        {
            pListInv = pListInv->m_pkNext;
            continue;
        }
        if (GetOriginalContainer()->HasObject(pObj))
        {
            pListInv = pListInv->m_pkNext;
            continue;
        }
        float fDesire = pBase->GetDesirability(pObj);
        if (fDesire > fHighDesire)
        {
            fHighDesire = fDesire;
            pTemp = pObj;
        }
        pListInv = pListInv->m_pkNext;
    }
    if (pTemp && pTemp != pBest)
    {
        double dChanged = pBase->GetDesirability(pTemp);
        if (pBase->GetDesirability(pBest) < dChanged)
            pBest = pTemp;
    }
    ItemChange* pchange = GetObjectInList(pBest, true, 0);
    ItemChange* ptemp = 0;
    if (pBest)
        ptemp = new ItemChange();
    if (pchange)
    {
        ptemp->pContainerObj = pchange->pContainerObj;
        if (pchange->pExtraObjectList && pchange->pExtraObjectList->m_item)
        {
            ptemp->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
            ptemp->pExtraObjectList->AddHead(pchange->pExtraObjectList->m_item);
            ptemp->iNumber = pchange->iNumber;
        }
    }
    else if (pBest)
    {
        ptemp->pContainerObj = pBest;
        SInt32 iorgcount = GetOriginalContainer()->GetObjectCount(pBest);
        if (iorgcount < 0)
            iorgcount = -iorgcount;
        ptemp->iNumber = iorgcount;
    }
    return ptemp;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0048F7C0 XB1.2.1 0x821B5EA8 PC1.2 0x0048F5F0 PC1.1 0x00485ED0 PC1.0 0x00486060 XB1.0 ?.
void InventoryChanges::AddItem(TESBoundObject* apObject, ExtraDataList* pextra, SInt32 ainumber)
{
    fcontainerweight = -1.0f;
    if (pextra && !pextra->ItemsInList())
    {
        delete pextra;
        pextra = 0;
    }
    if (!ainumber)
        ainumber = 1;
    BSSimpleList<ItemChange*>* pkItemExtraObjectFirst = pListofChanges;
    bool bflag = true;
    while (pkItemExtraObjectFirst && bflag)
    {
        if (pkItemExtraObjectFirst->GetItem() && pkItemExtraObjectFirst->GetItem()->pContainerObj == apObject)
            bflag = false;
        else
            pkItemExtraObjectFirst = pkItemExtraObjectFirst->m_pkNext;
    }
    ItemChange* pFoundItem = pkItemExtraObjectFirst ? pkItemExtraObjectFirst->GetItem() : 0;
    if (pextra && pextra->GetOwner() == pPlayer && pRef == pPlayer)
        pextra->RemoveOwnership();
    if (this->pRef->IsActor())
    {
        Actor* pact = (Actor*)pRef;
        if (pact && pact->GetCurrentAIProcess() && !pSaveLoadGame->GetLoading() && !pSaveLoadGame->GetReconstructingObjects())
        {
            ItemChange* parrows = pact->GetCurrentAIProcess()->GetCurrentAmmo(false);
            if (parrows && parrows->pContainerObj == apObject)
            {
                parrows->pExtraObjectList->GetItem()->SetCount(parrows->pExtraObjectList->GetItem()->GetCount() + (SInt16)ainumber);
                parrows->SetCount(parrows->GetCount() + ainumber);
            }
        }
    }
    if (pextra && pextra->GetReferencePointer())
    {
        TESObjectREFR* pref = pextra->GetReferencePointer();
        if (pref)
            pref->GetExtra()->SetReferencePointer(this->pRef);
    }
    if (!pFoundItem)
    {
        ItemChange* pNewItem = new ItemChange(apObject, ainumber);
        if (!pNewItem->pExtraObjectList)
            pNewItem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
        pNewItem->pExtraObjectList->AddHead(pextra);
        AddChangeItem(pNewItem, true);
        return;
    }
    BSSimpleList<ExtraDataList*>* pkFirst;
    if (pFoundItem->iNumber < 0 && pextra && !pextra->GetOwner() && (pkFirst = pFoundItem->pExtraObjectList) != 0
        && pkFirst->CountItems() && pkFirst->GetItem()->HasLeveledItem())
    {
        delete pextra;
    }
    else if (pextra)
    {
        if (pFoundItem->pExtraObjectList)
        {
            BSSimpleList<ExtraDataList*>* pkItemExtraObjectFirst = pFoundItem->pExtraObjectList;
            bool bflag = true;
            ExtraDataList* pExtra;
            while (pkItemExtraObjectFirst && (pExtra = pkItemExtraObjectFirst->GetItem()) != 0 && bflag)
            {
                if (pextra->CompareListForContainer(pExtra))
                    pkItemExtraObjectFirst = pkItemExtraObjectFirst->m_pkNext;
                else
                {
                    pExtra->SetCount(pExtra->GetCount() + (SInt16)ainumber);
                    if (pExtra->IsExtraListEmpty())
                    {
                        pFoundItem->pExtraObjectList->Remove(pExtra);
                        delete pExtra;
                    }
                    bflag = false;
                }
            }
            if (bflag)
            {
                if (pextra->IsExtraListEmpty())
                    delete pextra;
                else
                {
                    if (!pFoundItem->pExtraObjectList)
                        pFoundItem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                    pFoundItem->pExtraObjectList->AddHead(pextra);
                }
            }
            else
            {
                Tile* pstat = (Tile*)Tile::GetMenuByClass(Interface::eContainerMenu);
                ContainerMenu* pmenu;
                if (!pstat || (pmenu = (ContainerMenu*)pstat->GetMenu()) == 0 || !pmenu->bIsBarter)
                    delete pextra;
            }
        }
        else
        {
            pFoundItem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
            pFoundItem->pExtraObjectList->AddHead(pextra);
        }
    }
    SInt32 iorgCount = (pRef ? pRef->HasContainer() : 0)->GetObjectCount((TESObject*)apObject);
    if (pFoundItem->iNumber < 0 && iorgCount <= 0)
        pFoundItem->iNumber = ainumber;
    else
        pFoundItem->iNumber += ainumber;
    if (pFoundItem->pExtraObjectList && pFoundItem->pExtraObjectList->IsEmpty() && !pFoundItem->iNumber)
    {
        this->pListofChanges->Remove(pFoundItem);
        if (pFoundItem->pExtraObjectList)
            pFoundItem->pExtraObjectList->RemoveAll();
        operator delete(pFoundItem->pExtraObjectList);
        pFoundItem->pExtraObjectList = 0;
        operator delete(pFoundItem);
    }
}

extern SettingT<GameSettingCollection> sQuickKeyCantEquipBound;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00489820 XB1.2.1 0x821B3B88 PC1.2 0x00489650 PC1.1 0x00485AF0 PC1.0 0x00485C80 XB1.0 ?.
void InventoryChanges::SetQuickKeyItem(TESBoundObject* apObject, ExtraDataList* apextra, SInt32 aikey)
{
    ItemChange* pitem = GetObjectInList(apObject, true, 0);
    GetOriginalContainer();
    if (apextra && apextra->GetLeveledCreature())
    {
        char message[0x104] = { 0 };
        sprintf(message, "%s", sQuickKeyCantEquipBound.uValue.str);
        Interface::ShowNotify(message, 2.0f, 0, 0);
        return;
    }
    ContainerObject* pobject = 0;
    if (GetOriginalContainer())
        pobject = GetOriginalContainer()->GetContainerObject(apObject);
    if (pitem)
    {
        BSSimpleList<ExtraDataList*>* pkFirst = pitem->pExtraObjectList;
        while (pkFirst && apextra)
        {
            ExtraDataList* pList = pkFirst->m_item;
            if (pList == apextra)
            {
                pList->SetQuickKey(aikey);
                if (!pList->GetWorn(false))
                    return;
                ItemChange* pweap;
                switch (pitem->pContainerObj->GetFormType())
                {
                case WEAP_ID:
                    if (!pPlayer->GetCurrentAIProcess()->GetCurrentWeapon(true))
                        return;
                    pweap = pPlayer->GetCurrentAIProcess()->GetCurrentWeapon(true);
                    break;
                case AMMO_ID:
                    if (!pPlayer->GetCurrentAIProcess()->GetCurrentAmmo(true))
                        return;
                    pweap = pPlayer->GetCurrentAIProcess()->GetCurrentAmmo(true);
                    break;
                case ARMO_ID:
                    if (!pPlayer->GetCurrentAIProcess()->GetCurrentShield(true))
                        return;
                    pweap = pPlayer->GetCurrentAIProcess()->GetCurrentShield(true);
                    break;
                case LIGH_ID:
                    if (!pPlayer->GetCurrentAIProcess()->GetCurrentTorch(true))
                        return;
                    pweap = pPlayer->GetCurrentAIProcess()->GetCurrentTorch(true);
                    break;
                default:
                    return;
                }
                if (pitem->pContainerObj == pweap->pContainerObj)
                    pweap->pExtraObjectList->GetItem()->SetQuickKey(aikey);
                return;
            }
            pkFirst = pkFirst->m_pkNext;
        }
        ExtraDataList* pextra = new ExtraDataList;
        pextra->SetQuickKey(aikey);
        SInt32 iorgcount = 0;
        if (pobject)
            iorgcount = pobject->i_count;
        pextra->SetCount((SInt16)(pitem->iNumber + iorgcount));
        if (!pitem->pExtraObjectList)
            pitem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
        pitem->pExtraObjectList->AddHead(pextra);
    }
    else
    {
        pitem = new ItemChange(apObject, 0);
        ExtraDataList* pextra = new ExtraDataList;
        pextra->SetQuickKey(aikey);
        pextra->SetCount((SInt16)pobject->i_count);
        if (!pitem->pExtraObjectList)
            pitem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
        pitem->pExtraObjectList->AddHead(pextra);
        this->pListofChanges->AddHead(pitem);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0048AA10 XB1.2.1 0x821B5900 PC1.2 0x0048A840 PC1.1 0x004803A0 PC1.0 0x00480530 XB1.0 ?.
void InventoryChanges::AddItem(TESObjectREFR* apObject, SInt32 ainumber, bool abAddRefId, bool abWearit)
{
    fcontainerweight = -1.0f;
    if (pRef)
        this->pRef->AddChange(CHANGE_REFR_INVENTORY);
    TESBoundObject* pBase = apObject->GetObjectReference();
    ItemChange* pFoundItem = GetObjectInList(pBase, true, 0);
    apObject->GetExtra()->RemoveCount();
    ExtraDataList* pList = new ExtraDataList;
    if (apObject->GetExtra()->GetHead())
    {
        pList->CopyListForContainer(apObject->GetExtra(), false);
        float fScale = apObject->fRefScale;
        pList->SetScale(fScale);
        if (pList->GetOwner() == pPlayer && pRef == pPlayer)
            pList->RemoveOwnership();
    }
    bool bWorn = abWearit;
    if (pRef->IsActor() && pRef)
    {
        Actor* pact = (Actor*)pRef;
        if (pact->GetCurrentAIProcess())
        {
            ItemChange* parrows = pact->GetCurrentAIProcess()->GetCurrentAmmo(false);
            if (parrows)
            {
                TESForm* pAmmoType = parrows->pContainerObj;
                if (pAmmoType == apObject->GetObjectReference())
                    bWorn = true;
            }
        }
    }
    if (bWorn)
        pList->SetWorn(true, false);
    if (pFoundItem)
    {
        pFoundItem->iNumber += ainumber;
        if (apObject->GetRefPersists())
        {
            pList->SetReferencePointer(apObject);
            if (ainumber > 1)
                pList->SetCount((SInt16)ainumber);
            if (!pFoundItem->pExtraObjectList)
                pFoundItem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
            pFoundItem->pExtraObjectList->AddHead(pList);
        }
        else
        {
            BSSimpleList<ExtraDataList*>* pNode = pFoundItem->pExtraObjectList;
            bool bflag = true;
            while (pNode && pNode->m_item && bflag)
            {
                ExtraDataList* pCurrent = pNode->m_item;
                bool bcomp = !pList || pList->CompareListForContainer(pCurrent);
                if (bcomp)
                    pNode = pNode->m_pkNext;
                else
                {
                    pCurrent->SetCount(pCurrent->GetCount() + (SInt16)ainumber);
                    if (pCurrent->IsExtraListEmpty())
                    {
                        pFoundItem->pExtraObjectList->Remove(pCurrent);
                        delete pCurrent;
                    }
                    bflag = false;
                }
            }
            if (bflag)
            {
                if (!pList || !pList->IsExtraListEmpty())
                {
                    if (!pFoundItem->pExtraObjectList)
                        pFoundItem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                    pFoundItem->pExtraObjectList->AddHead(pList);
                }
                else
                {
                    delete pList;
                    pList = 0;
                }
            }
            else
            {
                if (pList)
                    delete pList;
                pList = 0;
            }
        }
        if (pFoundItem->pExtraObjectList && !pFoundItem->pExtraObjectList->m_pkNext && !pFoundItem->pExtraObjectList->m_item && !pFoundItem->iNumber)
        {
            this->pListofChanges->Remove(pFoundItem);
            if (pList)
                delete pList;
            if (pFoundItem->pExtraObjectList)
                pFoundItem->pExtraObjectList->RemoveAll();
            operator delete(pFoundItem->pExtraObjectList);
            pFoundItem->pExtraObjectList = 0;
            operator delete(pFoundItem);
            return;
        }
    }
    else
    {
        ItemChange* pNewItem = new ItemChange(apObject->GetObjectReference(), ainumber);
        if (ainumber > 1)
            pList->SetCount((SInt16)ainumber);
        if (apObject->GetRefPersists())
        {
            pList->SetReferencePointer(apObject);
            if (!pNewItem->pExtraObjectList)
                pNewItem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
            pNewItem->pExtraObjectList->AddHead(pList);
        }
        else if (pList)
        {
            if (pList->IsExtraListEmpty())
            {
                delete pList;
                pList = 0;
            }
            else
            {
                if (!pNewItem->pExtraObjectList)
                    pNewItem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                pNewItem->pExtraObjectList->AddHead(pList);
            }
        }
        pListofChanges->Append(pNewItem);
    }
    if (pList && pList->IsExtraListEmpty())
        delete pList;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0048A540 XB1.2.1 0x821B5258 PC1.2 0x0048A370 PC1.1 0x0047FED0 PC1.0 0x00480060 XB1.0 ?.
bool InventoryChanges::RemoveWorn(bool& abRemoved, TESBoundObject* apObject, SInt32 aiNumber, Actor* apActor,
                                   ExtraDataList* apExtra, bool ableft, bool abforce)
{
    ResetCachedWeights();
    ItemChange* pchangeItem = GetObjectInList(apObject, true, 0);
    if (!pchangeItem)
        return true;
    abRemoved = true;
    bool bResult = true;
    BSSimpleList<ExtraDataList*>* pkExtraObjectFirst = pchangeItem->pExtraObjectList;
    ExtraDataList* pExtra;
    bool bLeveled = false;
    while (pkExtraObjectFirst)
    {
        pExtra = pkExtraObjectFirst->m_item;
        if (!pExtra)
            break;
        if (pExtra->GetLeveledCreature() && !apActor->IsDead(false))
        {
            bLeveled = true;
            break;
        }
        if (!pExtra->GetWorn(ableft) || (apExtra && apExtra != pExtra))
            pkExtraObjectFirst = pkExtraObjectFirst->m_pkNext;
        else
        {
            TESBipedModelForm* pmodel = TESBipedModelForm::GetFormAsBipedModel(apObject);
            BaseProcess* pProcess = apActor->GetCurrentAIProcess();
            if (pProcess)
            {
                switch (apObject->GetFormType())
                {
                case CLOT_ID:
                    if (pmodel->FillsBipedSlot((BIPED_OBJECT)BO_LEFT_RING, 0) || pmodel->FillsBipedSlot(BO_RIGHT_RING, 0))
                    {
                        if (!apActor->GetCurrentAIProcess()->Get3DUpdateFlag())
                            apActor->RemoveRing(ableft);
                    }
                    else if (pmodel->FillsBipedSlot(BO_AMULET, 0))
                    {
                        if (!apActor->GetCurrentAIProcess()->Get3DUpdateFlag())
                            apActor->RemoveAmulet();
                    }
                    else
                        apActor->GetCurrentAIProcess()->Set3DUpdateFlag(1);
                    break;
                case WEAP_ID:
                {
                    ItemChange* pWeapon = pProcess->GetCurrentWeapon(true);
                    if (pWeapon && (pWeapon->pExtraObjectList->m_item == pExtra || !apExtra))
                    {
                        apActor->RemoveWeapon();
                        apActor->GetCurrentAIProcess()->SetCurrentWeapon(0, 0);
                    }
                    break;
                }
                case LIGH_ID:
                    if (pProcess->GetCurrentTorch(false))
                    {
                        apActor->RemoveTorch();
                        apActor->GetCurrentAIProcess()->SetCurrentTorch(0);
                    }
                    break;
                case ARMO_ID:
                    if (pmodel->FillsBipedSlot(BO_SHIELD, 0))
                    {
                        if (apActor->GetCurrentAIProcess()->GetCurrentShield(false))
                        {
                            apActor->GetCurrentAIProcess()->SetCurrentShield(0);
                            apActor->RemoveShield(1);
                        }
                    }
                    else
                        apActor->GetCurrentAIProcess()->Set3DUpdateFlag(1);
                    break;
                case AMMO_ID:
                {
                    ItemChange* pAmmo = pProcess->GetCurrentAmmo(true);
                    if (pAmmo && pAmmo->pExtraObjectList->m_item == pExtra)
                    {
                        apActor->RemoveAmmo();
                        apActor->GetCurrentAIProcess()->SetCurrentAmmo(0);
                    }
                    break;
                }
                }
            }
            pExtra->SetWorn(false, ableft);
            if (pExtra->ItemsInList() <= 1)
                pExtra->SetCount(0);
            if (!pExtra->IsExtraListEmpty())
            {
                BSSimpleList<ExtraDataList*>* pkItemExtraObjectFirst = pchangeItem->pExtraObjectList;
                while (pkItemExtraObjectFirst && pkItemExtraObjectFirst->m_item && bResult)
                {
                    ExtraDataList* pCurrent = pkItemExtraObjectFirst->m_item;
                    if (pExtra && !pExtra->CompareListForContainer(pCurrent) && pExtra != pCurrent)
                    {
                        pCurrent->SetCount(pCurrent->GetCount() + (SInt16)aiNumber);
                        if (pCurrent->IsExtraListEmpty())
                        {
                            pchangeItem->pExtraObjectList->Remove(pCurrent);
                            delete pCurrent;
                        }
                        else
                            pchangeItem->pExtraObjectList->Remove(pExtra);
                        delete pExtra;
                        pExtra = 0;
                        bResult = false;
                    }
                    else
                        pkItemExtraObjectFirst = pkItemExtraObjectFirst->m_pkNext;
                }
            }
            else
            {
                pchangeItem->pExtraObjectList->Remove(pExtra);
                delete pExtra;
                bResult = false;
            }
            break;
        }
    }
    if (bLeveled)
    {
        abRemoved = false;
        return true;
    }
    if (pRef)
    {
        this->pRef->AddChange(CHANGE_REFR_INVENTORY);
        if (apObject->GetFormType() == CLOT_ID || apObject->GetFormType() == ARMO_ID)
        {
            TESBipedModelForm* pmodel = TESBipedModelForm::GetFormAsBipedModel(apObject);
            if (!pmodel->FillsBipedSlot((BIPED_OBJECT)BO_LEFT_RING, 0) && !pmodel->FillsBipedSlot(BO_RIGHT_RING, 0) && !pmodel->FillsBipedSlot(BO_AMULET, 0)
                && !pmodel->FillsBipedSlot(BO_SHIELD, 0))
                pRef->AddChange(CHANGE_ACTOR_EQUIPMENT);
        }
    }
    SInt32 iorgCount = GetOriginalContainer()->GetObjectCount(apObject);
    BSSimpleList<ExtraDataList*>* pList = pchangeItem->pExtraObjectList;
    if (pList && pList->IsEmpty() && (!pchangeItem->iNumber || iorgCount == pchangeItem->iNumber))
    {
        this->pListofChanges->Remove(pchangeItem);
        delete pchangeItem;
        return false;
    }
    if (pchangeItem->iNumber < 0 && pList)
        pList->RemoveAll();
    apActor->InitLightingPropertyPtr(apActor->m_spData3D);
    return bResult;
}


// Returns a new entry for the best rated armor the actor can wear in a slot, from the base container and the
// inventory changes; with arg set an armor flagged as worn in that slot is returned instead.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0048C870 XB1.2.1 0x821BB2F0 PC1.2 0x0048C6A0 PC1.1 0x00488F20 PC1.0 0x00489050 XB1.0 ?.
ItemChange* InventoryChanges::GetBestArmor(TESActorBase* apActorBase, BIPED_OBJECT aeBodySlot, bool abUseCanNotWear)
{
    float fHighDesire = -FLT_MAX;
    ItemChange* pResult = 0;
    if (abUseCanNotWear)
    {
        ItemChange* pitem = GetWornItem(aeBodySlot, false);
        if (pitem)
        {
            if (pitem->IsFirstExtraLeveledCreature())
                return pitem;
            delete pitem;
        }
    }
    TESContainer* pContainer = GetOriginalContainer();
    for (BSSimpleList<ContainerObject*>* pList = &pContainer->objectList; pList && (pList->m_pkNext || pList->GetItem());
         pList = pList->m_pkNext)
    {
        TESObjectARMO* pObj = dynamic_cast<TESObjectARMO*>((TESBoundObject*)pList->GetItem()->pObj);
        ItemChange* pchange = GetObjectInList((TESBoundObject*)pObj, true, 0);
        SInt32 inum = 0;
        if (pchange)
        {
            if (pchange->GetItemOwnership() != apActorBase && pchange->iNumber > 0)
            {
                for (BSSimpleList<ExtraDataList*>* pextralist = pchange->pExtraObjectList; pextralist && pextralist->GetItem();
                     pextralist = pextralist->m_pkNext)
                {
                    if (pextralist->GetItem()->GetOwner())
                        inum++;
                }
            }
            if (pchange->GetItemOwnership() && inum >= pchange->iNumber + pList->GetItem()->i_count)
                continue;
            if (pchange->iNumber + pList->GetItem()->i_count <= 0 && pList->GetItem()->i_count >= 0)
                continue;
        }
        if (!pObj || aeBodySlot == (UInt32)-1 || !((TESBipedModelForm*)pObj)->FillsBipedSlot(aeBodySlot, false))
            continue;
        if (pchange && pchange->pExtraObjectList && pchange->pExtraObjectList->GetItem())
        {
            for (BSSimpleList<ExtraDataList*>* pextralist = pchange->pExtraObjectList; pextralist; pextralist = pextralist->m_pkNext)
            {
                ExtraDataList* pcurextra = pextralist->GetItem();
                if (!pcurextra)
                    break;
                if (pcurextra->GetOwner() && pcurextra->GetOwner() != apActorBase)
                    continue;
                ExtraHealth* pHealth = (ExtraHealth*)pcurextra->GetExtraData(EXTRA_HEALTH);
                float fhealth = pHealth ? pcurextra->GetHealth() : (float)TESHealthForm::GetFormHealth(pObj);
                if (!(fhealth > 0.0f))
                    continue;
                float frating = CombatFormulas::CalcArmorRating((UInt16)(SInt32)pObj->GetCalculatedArmorRating(),
                    ((TESActorBase*)apActorBase)->GetActorFloatValue((ActorValue::Index)pObj->GetArmorSkill()),
                    ((TESActorBase*)apActorBase)->GetActorFloatValue(ActorValue::LUCK), fhealth);
                if (frating > fHighDesire)
                {
                    fHighDesire = frating;
                    delete pResult;
                    pResult = new ItemChange();
                    pResult->pContainerObj = (TESBoundObject*)pObj;
                    pResult->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                    pResult->pExtraObjectList->AddHead(pcurextra);
                }
            }
        }
        else
        {
            float frating = CombatFormulas::CalcArmorRating((UInt16)(SInt32)pObj->GetCalculatedArmorRating(),
                ((TESActorBase*)apActorBase)->GetActorFloatValue((ActorValue::Index)pObj->GetArmorSkill()),
                ((TESActorBase*)apActorBase)->GetActorFloatValue(ActorValue::LUCK), (float)TESHealthForm::GetFormHealth(pObj));
            if (frating > fHighDesire)
            {
                fHighDesire = frating;
                delete pResult;
                pResult = new ItemChange();
                pResult->pContainerObj = (TESBoundObject*)pObj;
            }
        }
    }
    for (BSSimpleList<ItemChange*>* pList = this->pListofChanges; pList && (pList->m_pkNext || pList->GetItem());
         pList = pList->m_pkNext)
    {
        ItemChange* pchange = pList->GetItem();
        TESObjectARMO* pObj = dynamic_cast<TESObjectARMO*>((TESBoundObject*)pchange->pContainerObj);
        if (!pObj)
            continue;
        if (pchange->GetItemOwnership() && pchange->GetItemOwnership() != apActorBase)
            continue;
        if (!pchange->iNumber)
            continue;
        TESContainer* pOwnContainer = GetOriginalContainer();
        if (pOwnContainer->HasObject(pObj))
            continue;
        if (aeBodySlot == (UInt32)-1 || !((TESBipedModelForm*)pObj)->FillsBipedSlot(aeBodySlot, false))
            continue;
        if (pchange->iNumber < 0)
            continue;
        if (pchange->pExtraObjectList && pchange->pExtraObjectList->GetItem())
        {
            for (BSSimpleList<ExtraDataList*>* pextralist = pchange->pExtraObjectList; pextralist; pextralist = pextralist->m_pkNext)
            {
                ExtraDataList* pcurextra = pextralist->GetItem();
                if (!pcurextra)
                    break;
                if (pcurextra->GetOwner() && pcurextra->GetOwner() != apActorBase)
                    continue;
                ExtraHealth* pHealth = (ExtraHealth*)pcurextra->GetExtraData(EXTRA_HEALTH);
                float fhealth = pHealth ? pcurextra->GetHealth() : (float)TESHealthForm::GetFormHealth(pObj);
                if (!(fhealth > 0.0f))
                    continue;
                float frating = CombatFormulas::CalcArmorRating((UInt16)(SInt32)pObj->GetCalculatedArmorRating(),
                    ((TESActorBase*)apActorBase)->GetActorFloatValue((ActorValue::Index)pObj->GetArmorSkill()),
                    ((TESActorBase*)apActorBase)->GetActorFloatValue(ActorValue::LUCK), fhealth);
                if (frating > fHighDesire)
                {
                    fHighDesire = frating;
                    delete pResult;
                    pResult = new ItemChange();
                    pResult->pContainerObj = (TESBoundObject*)pObj;
                    pResult->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                    pResult->pExtraObjectList->AddHead(pcurextra);
                }
            }
        }
        else
        {
            float frating = CombatFormulas::CalcArmorRating((UInt16)(SInt32)pObj->GetCalculatedArmorRating(),
                ((TESActorBase*)apActorBase)->GetActorFloatValue((ActorValue::Index)pObj->GetArmorSkill()),
                ((TESActorBase*)apActorBase)->GetActorFloatValue(ActorValue::LUCK), (float)TESHealthForm::GetFormHealth(pObj));
            if (frating > fHighDesire)
            {
                fHighDesire = frating;
                delete pResult;
                pResult = new ItemChange();
                pResult->pContainerObj = (TESBoundObject*)pObj;
            }
        }
    }
    return pResult;
}

// Returns a new entry for the most valuable clothing the actor can wear in a slot, from the base container and
// the inventory changes; with arg set a clothing flagged as worn in that slot is returned instead.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0048D110 XB1.2.1 0x821BBBE0 PC1.2 0x0048CF40 PC1.1 0x004896F0 PC1.0 0x00489820 XB1.0 ?.
ItemChange* InventoryChanges::GetBestClothing(TESActorBase* apActorBase, BIPED_OBJECT aeBodySlot, bool abUseCanNotWear)
{
    float fHighDesire = -FLT_MAX;
    ItemChange* pResult = 0;
    if (abUseCanNotWear)
    {
        ItemChange* pitem = GetWornItem(aeBodySlot, false);
        if (pitem)
        {
            if (pitem->IsFirstExtraLeveledCreature())
                return pitem;
            delete pitem;
        }
    }
    TESContainer* pContainer = GetOriginalContainer();
    for (BSSimpleList<ContainerObject*>* pList = &pContainer->objectList; pList && (pList->m_pkNext || pList->GetItem());
         pList = pList->m_pkNext)
    {
        TESObjectCLOT* pObj = dynamic_cast<TESObjectCLOT*>((TESBoundObject*)pList->GetItem()->pObj);
        ItemChange* pchange = GetObjectInList((TESBoundObject*)pObj, true, 0);
        SInt32 inum = 0;
        if (pchange)
        {
            if (pchange->GetItemOwnership() != apActorBase && pchange->iNumber > 0)
            {
                for (BSSimpleList<ExtraDataList*>* pextralist = pchange->pExtraObjectList; pextralist && pextralist->GetItem();
                     pextralist = pextralist->m_pkNext)
                {
                    if (pextralist->GetItem()->GetOwner())
                        inum++;
                }
            }
            if (pchange->GetItemOwnership() && inum >= pchange->iNumber + pList->GetItem()->i_count)
                continue;
            if (pchange->iNumber + pList->GetItem()->i_count <= 0 && pList->GetItem()->i_count >= 0)
                continue;
        }
        if (!pObj || aeBodySlot == (UInt32)-1 || !((TESBipedModelForm*)pObj)->FillsBipedSlot(aeBodySlot, false))
            continue;
        if (pchange && pchange->pExtraObjectList && pchange->pExtraObjectList->GetItem())
        {
            for (BSSimpleList<ExtraDataList*>* pextralist = pchange->pExtraObjectList; pextralist; pextralist = pextralist->m_pkNext)
            {
                ExtraDataList* pcurextra = pextralist->GetItem();
                if (!pcurextra)
                    break;
                float fDesire = GamePlayFormulas::GetActorClothingDesirability(TESValueForm::GetFormValue(pObj));
                if (fDesire > fHighDesire)
                {
                    fHighDesire = fDesire;
                    delete pResult;
                    pResult = new ItemChange();
                    pResult->pContainerObj = (TESBoundObject*)pObj;
                    pResult->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                    pResult->pExtraObjectList->AddHead(pcurextra);
                }
            }
        }
        else
        {
            float fDesire = GamePlayFormulas::GetActorClothingDesirability(TESValueForm::GetFormValue(pObj));
            if (fDesire > fHighDesire)
            {
                fHighDesire = fDesire;
                delete pResult;
                pResult = new ItemChange();
                pResult->pContainerObj = (TESBoundObject*)pObj;
            }
        }
    }
    for (BSSimpleList<ItemChange*>* pList = this->pListofChanges; pList && (pList->m_pkNext || pList->GetItem());
         pList = pList->m_pkNext)
    {
        ItemChange* pchange = pList->GetItem();
        TESObjectCLOT* pObj = dynamic_cast<TESObjectCLOT*>((TESBoundObject*)pchange->pContainerObj);
        if (!pObj)
            continue;
        if (pchange->GetItemOwnership() && pchange->GetItemOwnership() != apActorBase)
            continue;
        if (!pchange->iNumber)
            continue;
        TESContainer* pOwnContainer = GetOriginalContainer();
        if (pOwnContainer->HasObject(pObj))
            continue;
        if (aeBodySlot == (UInt32)-1 || !((TESBipedModelForm*)pObj)->FillsBipedSlot(aeBodySlot, false))
            continue;
        if (pchange->IsEnChanted() && pchange->iNumber < 0)
            continue;
        if (pchange && pchange->pExtraObjectList && pchange->pExtraObjectList->GetItem())
        {
            for (BSSimpleList<ExtraDataList*>* pextralist = pchange->pExtraObjectList; pextralist; pextralist = pextralist->m_pkNext)
            {
                ExtraDataList* pcurextra = pextralist->GetItem();
                if (!pcurextra)
                    break;
                float fDesire = GamePlayFormulas::GetActorClothingDesirability(TESValueForm::GetFormValue(pObj));
                if (fDesire > fHighDesire)
                {
                    fHighDesire = fDesire;
                    delete pResult;
                    pResult = new ItemChange();
                    pResult->pContainerObj = (TESBoundObject*)pObj;
                    pResult->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                    pResult->pExtraObjectList->AddHead(pcurextra);
                }
            }
        }
        else
        {
            float fDesire = GamePlayFormulas::GetActorClothingDesirability(TESValueForm::GetFormValue(pObj));
            if (fDesire > fHighDesire)
            {
                fHighDesire = fDesire;
                delete pResult;
                pResult = new ItemChange();
                pResult->pContainerObj = (TESBoundObject*)pObj;
            }
        }
    }
    return pResult;
}


// Marks a stack of an item as worn (splitting a single item off a stack that is not ammo) and hands it to the
// actor's process: clothing goes to the ring or amulet slot, armor to the shield slot, and weapons, lights and
// ammo to their current slots, attaching the 3D when it is loaded.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00489C30 XB1.2.1 0x821B45B8 PC1.2 0x00489A60 PC1.1 0x0047F600 PC1.0 0x0047F790 XB1.0 ?.
void InventoryChanges::AddWorn(TESBoundObject* apObject, SInt32 aiNumber, Actor* apActor, ExtraDataList* apExtra, bool ableft,
    bool abForceEquip)
{
    ResetCachedWeights();
    if (pRef)
    {
        this->pRef->AddChange(CHANGE_REFR_INVENTORY);
        if (apObject->GetFormType() == CLOT_ID || apObject->GetFormType() == ARMO_ID)
        {
            TESBipedModelForm* pmodel = TESBipedModelForm::GetFormAsBipedModel(apObject);
            if (!pmodel->FillsBipedSlot((BIPED_OBJECT)BO_LEFT_RING, false) && !pmodel->FillsBipedSlot(BO_RIGHT_RING, false)
                && !pmodel->FillsBipedSlot((BIPED_OBJECT)BO_AMULET, false) && !pmodel->FillsBipedSlot(BO_SHIELD, false))
            {
                if (apExtra && apExtra->HasLeveledItem())
                    pRef->ForceChange(0x20000000);
                else
                    pRef->AddChange(CHANGE_ACTOR_EQUIPMENT);
            }
        }
    }
    ItemChange* pchangeItem = GetObjectInList((TESBoundObject*)apObject, true, 0);
    TESContainer* pContainer = GetOriginalContainer();
    SInt32 iorgCount = pContainer->GetObjectCount(apObject);
    SInt32 icount = iorgCount;
    if (iorgCount < 0)
        iorgCount = -iorgCount;
    if (pchangeItem)
        icount += pchangeItem->iNumber;
    SInt32 iextracount = 0;
    if (pchangeItem && pchangeItem->pExtraObjectList)
        iextracount = pchangeItem->GetExtraTotalCount() + pchangeItem->GetExtraTotalDefaultCount();
    SInt32 idefaultcount = icount - iextracount;
    if (pchangeItem && pchangeItem->pExtraObjectList)
    {
        if (pchangeItem->pExtraObjectList->m_item && pchangeItem->pExtraObjectList->m_item->HasLeveledItem())
            idefaultcount = iorgCount - iextracount;
        if (apExtra && !pchangeItem->pExtraObjectList->IsInList(apExtra))
        {
            bool bMatch = false;
            for (BSSimpleList<ExtraDataList*>* plist = pchangeItem->pExtraObjectList; plist && plist->m_item;
                 plist = plist->m_pkNext)
            {
                ExtraDataList* pextra = plist->m_item;
                if (!pextra->CompareList(apExtra))
                {
                    apExtra = pextra;
                    bMatch = true;
                    break;
                }
            }
            if (!bMatch)
                apExtra = 0;
        }
    }
    ExtraDataList* pExtra = apExtra;
    ExtraDataList* pTarget = 0;
    bool bNewList = true;
    if ((!pExtra && idefaultcount > 0) || !pchangeItem)
    {
        if (!pchangeItem)
        {
            pchangeItem = new ItemChange(apObject, 0);
            this->pListofChanges->Append(pchangeItem);
        }
    }
    else
    {
        if (pchangeItem->GetWorn(false))
            return;
        for (BSSimpleList<ExtraDataList*>* plist = pchangeItem->pExtraObjectList; plist && bNewList;)
        {
            ExtraDataList* pExtraList = plist->m_item;
            if (pExtra && pExtra == pExtraList)
            {
                if (pExtraList->GetCount() > 1 && apObject->GetFormType() != AMMO_ID)
                {
                    ExtraDataList* pSplit = new ExtraDataList();
                    pSplit->CopyList(pExtraList);
                    pSplit->SetCount(1);
                    pExtraList->SetCount(pExtraList->GetCount() - 1);
                    pExtra = pSplit;
                }
                else
                {
                    pExtraList->SetWorn(true, ableft);
                    pExtraList->SetCount(pchangeItem->iNumber);
                }
                bNewList = false;
            }
            else if (pExtraList && !pExtra)
            {
                pExtra = pExtraList;
                bNewList = false;
            }
            else
                plist = plist->m_pkNext;
        }
        if (pExtra && !pExtra->GetLeveledCreature())
        {
            pExtra->SetWorn(true, ableft);
            pExtra->SetCount((SInt16)aiNumber);
            if (!pchangeItem->pExtraObjectList)
                pchangeItem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
            if (!pchangeItem->pExtraObjectList->IsInList(pExtra))
                pchangeItem->pExtraObjectList->AddHead(pExtra);
            pTarget = pExtra;
            bNewList = false;
        }
    }
    if (bNewList)
    {
        pTarget = new ExtraDataList();
        pTarget->SetWorn(true, ableft);
        if ((SInt32)aiNumber > 1)
            pTarget->SetCount((SInt16)aiNumber);
        if (!pchangeItem->pExtraObjectList)
            pchangeItem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
        if (!pchangeItem->pExtraObjectList->IsInList(pTarget))
            pchangeItem->pExtraObjectList->AddHead(pTarget);
    }
    if (pTarget)
        pTarget->SetCanNotWear(abForceEquip);
    Actor* pActor = apActor;
    BaseProcess* pProcess = pActor->GetCurrentAIProcess();
    if (!pProcess)
        return;
    TESBipedModelForm* pmodel = TESBipedModelForm::GetFormAsBipedModel(apObject);
    switch (apObject->GetFormType())
    {
    case CLOT_ID:
        if (pmodel->FillsBipedSlot((BIPED_OBJECT)BO_LEFT_RING, false) || pmodel->FillsBipedSlot(BO_RIGHT_RING, false))
        {
            if (!pActor->GetCurrentAIProcess()->Get3DUpdateFlag())
                apActor->AttachRing((TESObjectCLOT*)apObject, ableft);
        }
        else if (pmodel->FillsBipedSlot(BO_AMULET, false))
        {
            if (!pActor->GetCurrentAIProcess()->Get3DUpdateFlag())
                apActor->AttachAmulet((TESObjectCLOT*)apObject);
        }
        else
            pActor->GetCurrentAIProcess()->Set3DUpdateFlag(1);
        break;
    case WEAP_ID:
    {
        ItemChange* pweapon = pActor->GetCurrentAIProcess()->GetCurrentWeapon(true);
        if (pweapon)
        {
            bool bDrawn = pActor->GetCurrentAIProcess()->IsCurrentWeaponBow();
            pweapon->pExtraObjectList->RemoveAll();
            pweapon->pExtraObjectList->AddHead(pTarget);
            pweapon->pContainerObj = (TESBoundObject*)apObject;
            if (bDrawn)
                pActor->ReloadTargets(false);
        }
        else
        {
            pweapon = new ItemChange(apObject, aiNumber);
            pweapon->pExtraObjectList->AddHead(pTarget);
            if (!pActor->GetCurrentAIProcess()->SetCurrentWeapon(pweapon, (NiNode*)apActor->Get3D()))
            {
                delete pweapon;
                pweapon = 0;
            }
            else
            {
                Animation* panim = apActor->TESObjectREFR::GetAnimation();
                if (panim)
                    panim->SetAttackSpeed(((TESObjectWEAP*)pweapon->pContainerObj)->GetData()->fSpeed);
            }
        }
        if (!pActor->GetCurrentAIProcess()->Get3DUpdateFlag() && pweapon)
            apActor->AttachWeapon((TESObjectWEAP*)pweapon->pContainerObj);
        break;
    }
    case LIGH_ID:
    {
        ItemChange* ptorch = pActor->GetCurrentAIProcess()->GetCurrentTorch(true);
        if (ptorch)
        {
            ptorch->pExtraObjectList->RemoveAll();
            ptorch->pExtraObjectList->AddHead(pTarget);
            ptorch->pContainerObj = (TESBoundObject*)apObject;
        }
        else
        {
            ptorch = new ItemChange(apObject, aiNumber);
            ptorch->pExtraObjectList->AddHead(pTarget);
            if (!pActor->GetCurrentAIProcess()->SetCurrentTorch(ptorch))
            {
                delete ptorch;
                ptorch = 0;
            }
        }
        if (!pActor->GetCurrentAIProcess()->Get3DUpdateFlag() && ptorch)
            apActor->AttachTorch((TESObjectLIGH*)ptorch->pContainerObj);
        break;
    }
    case ARMO_ID:
        if (pmodel->FillsBipedSlot(BO_SHIELD, false))
        {
            ItemChange* pshield = pActor->GetCurrentAIProcess()->GetCurrentShield(true);
            if (pshield)
            {
                pshield->pExtraObjectList->RemoveAll();
                pshield->pExtraObjectList->AddHead(pTarget);
                pshield->pContainerObj = (TESBoundObject*)apObject;
            }
            else
            {
                pshield = new ItemChange(apObject, aiNumber);
                pshield->pExtraObjectList->AddHead(pTarget);
                if (!pActor->GetCurrentAIProcess()->SetCurrentShield(pshield))
                {
                    delete pshield;
                }
            }
            pshield = pActor->GetCurrentAIProcess()->GetCurrentShield(true);
            if (!pActor->GetCurrentAIProcess()->Get3DUpdateFlag() && pshield)
                apActor->AttachShield((TESObjectARMO*)pshield->pContainerObj);
        }
        else
            pActor->GetCurrentAIProcess()->Set3DUpdateFlag(1);
        break;
    case AMMO_ID:
    {
        ItemChange* pitem = pActor->GetCurrentAIProcess()->GetCurrentAmmo(true);
        if (pitem)
        {
            pitem->pExtraObjectList->RemoveAll();
            pitem->pExtraObjectList->AddHead(pTarget);
            pitem->pContainerObj = (TESBoundObject*)apObject;
        }
        else
        {
            pitem = new ItemChange(apObject, 0);
            pitem->pExtraObjectList->AddHead(pTarget);
            pitem->iNumber = aiNumber;
            if (!pActor->GetCurrentAIProcess()->SetCurrentAmmo(pitem))
            {
                delete pitem;
                pitem = 0;
            }
        }
        if (!pActor->GetCurrentAIProcess()->Get3DUpdateFlag() && pitem)
            apActor->AttachAmmo((TESAmmo*)pitem->pContainerObj);
        break;
    }
    }
    pActor->InitLightingPropertyPtr(apActor->m_spData3D);
}


// GLOBAL PC1.2.1 0x00B38560 XB1.2.1 ? PC1.2 0x00B38560 PC1.1 0x00AF7F10 PC1.0 0x00ADEF98 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCantRemoveWornItem;

// Removes a count of an item (from one extra data list when given) from the inventory, dropping the stacks into
// the world next to the reference or handing them to another container. Worn items are unequipped first. Returns
// the dropped reference, if any.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0048FBC0 XB1.2.1 0x821B67D0 PC1.2 0x0048F9F0 PC1.1 0x004862D0 PC1.0 0x00486460 XB1.0 ?.
TESObjectREFR* InventoryChanges::RemoveItem(TESObjectREFR* apRef, TESBoundObject* apObject, bool abstealing, SInt32 ainumber,
    ExtraDataList* apExtra, bool abDropWorld, TESObjectREFR* apOtherContainer, NiPoint3* apPoint, NiPoint3* apRotate, bool abDelete,
    bool abPreferStolen)
{
    TESObjectREFR* pdroppedref = 0;
    bool bdonotdelete = false;
    fcontainerweight = -1.0f;
    if (pRef)
        this->pRef->AddChange(CHANGE_REFR_INVENTORY);
    if (apOtherContainer)
        apOtherContainer->AddChange(CHANGE_REFR_INVENTORY);
    ItemChange* pitem = GetObjectInList(apObject, true, 0);
    ItemChange* pnewitem = 0;
    if (apExtra && !apExtra->ItemsInList())
    {
        if (pitem && pitem->pExtraObjectList)
            pitem->pExtraObjectList->Remove(apExtra);
        delete apExtra;
        apExtra = 0;
    }
    SInt32 iBase = 0;
    if (apRef)
    {
        TESContainer* pContainer = GetOriginalContainer();
        iBase = pContainer->GetObjectCount(apObject);
        if (pitem && !pitem->GetWorn(false)
            && pitem->iNumber + iBase > pitem->GetExtraTotalCount() + pitem->GetExtraTotalDefaultCount()
            && pitem->GetScript())
            iBase = 0;
    }
    // Set when the base count was negative (a dead actor without changes keeps its magnitude).
    SInt32 inegativecount = 0;
    if (iBase < 0)
    {
        if (pRef->IsActor() && pRef->IsDead(false))
        {
            if (pitem)
            {
                iBase = 0;
                bdonotdelete = true;
            }
            else
            {
                iBase = -iBase;
                inegativecount = iBase;
            }
        }
        else
        {
            inegativecount = iBase;
            iBase = -iBase;
        }
        if (iBase < 0 && apOtherContainer != (TESObjectREFR*)pPlayer)
            return 0;
    }
    if (pitem)
    {
        if (pitem->iNumber && !(pitem->iNumber + iBase))
            return 0;
    }
    else if (!iBase)
        return 0;
    ExtraLeveledItem* plevelextra = 0;
    bool bPartial = false;
    while (pitem && ainumber > 0 && pitem->iNumber + iBase > 0)
    {
        if (pnewitem)
            delete pnewitem;
        pnewitem = new ItemChange();
        pnewitem->pContainerObj = pitem->pContainerObj;
        BSSimpleList<ExtraDataList*>* pIter = pitem->pExtraObjectList;
        bool bflag = true;
        if (((apExtra && apExtra->ItemsInList()) || abPreferStolen) && pIter && pIter->m_item)
        {
            // Take from the given list (or the first unowned one), at most one list per pass.
            while (pIter->m_item && bflag)
            {
                ExtraDataList* pExtraList = pIter->m_item;
                if (pExtraList != apExtra && (apExtra || !abPreferStolen || !pExtraList->GetOwner()))
                    pIter = pIter->m_pkNext;
                else
                {
                    apExtra = 0;
                    bflag = false;
                    SInt32 iorgCount = pExtraList->GetCount();
                    if (pExtraList->GetWorn(false))
                    {
                        // A worn stack is unequipped first, then removed by a plain pass.
                        bool bSplit = pExtraList->ItemsInList() <= 1 || (pExtraList->ItemsInList() == 2 && pExtraList->GetCount() > 1)
                            || (pExtraList->HasLeveledItem() && pExtraList->ItemsInList() == 2);
                        bool bRemoved;
                        if (apRef->IsActor() && !((apRef->GetFormFlags() >> 11) & 1))
                        {
                            Actor* ptemp = dynamic_cast<Actor*>(apRef);
                            bRemoved = ptemp->pCurrentProcess
                                && ptemp->UnEquipObject(pitem->pContainerObj, pExtraList->GetCount(), pExtraList, true, false, false);
                        }
                        else
                            bRemoved = apRef->RemoveWornItem(pitem->pContainerObj, pExtraList->GetCount(), pExtraList);
                        if (!bRemoved || bSplit)
                            pExtraList = 0;
                        TESObjectREFR* pResult;
                        ItemChange* pNow = GetObjectInList(apObject, true, 0);
                        if (pNow && pNow->GetWorn(false))
                            pResult = pdroppedref;
                        else
                            pResult = RemoveItem(apRef, apObject, abstealing, ainumber, pExtraList, abDropWorld, apOtherContainer, apPoint,
                                apRotate, 1, 0);
                        if (pnewitem)
                        {
                            delete pnewitem;
                        }
                        return pResult;
                    }
                    ExtraDataList* pTaken;
                    bool bWhole = false;
                    if (iorgCount <= ainumber && !pExtraList->GetLeveledItem())
                    {
                        pitem->iNumber -= iorgCount;
                        pnewitem->iNumber += iorgCount;
                        ainumber -= iorgCount;
                        pitem->pExtraObjectList->Remove(pExtraList);
                        pTaken = pExtraList;
                        bWhole = true;
                        Script::SetActionFlag(apRef, pTaken, 4);
                        if (pTaken->IsExtraListEmpty())
                        {
                            delete pTaken;
                            pTaken = 0;
                        }
                    }
                    else
                    {
                        plevelextra = pExtraList->GetLeveledItem();
                        if (pExtraList->GetLeveledItem() && pExtraList->GetScript())
                        {
                            pitem->pExtraObjectList->Remove(pExtraList);
                            pTaken = pExtraList;
                            ExtraDataList* plevel = new ExtraDataList();
                            plevel->SetLevelItemExtra(pExtraList->GetLeveledItem()->iIndex);
                            pitem->pExtraObjectList->AddHead(plevel);
                            pExtraList->RemoveLevelItemExtra();
                            pitem->iNumber = -pExtraList->GetCount();
                        }
                        else
                        {
                            if (pExtraList->HasLeveledItem() && ainumber == iorgCount)
                            {
                                pitem->iNumber -= iorgCount;
                                pExtraList->SetCount(-iorgCount);
                            }
                            else
                            {
                                pitem->iNumber -= ainumber;
                                pExtraList->SetCount(iorgCount - ainumber);
                            }
                            pTaken = new ExtraDataList();
                            pTaken->CopyListForReference(pExtraList, false);
                            pTaken->RemoveLevelItemExtra();
                            pTaken->SetCount(ainumber);
                            if ((pTaken->ItemsInList() == 1 && pTaken->GetCount() <= 1) || !pTaken->ItemsInList())
                            {
                                delete pTaken;
                                pTaken = 0;
                            }
                        }
                        Script::SetActionFlag(apRef, pTaken, 4);
                        iorgCount = ainumber;
                        ainumber = 0;
                    }
                    if (pTaken && pTaken->ItemsInList())
                    {
                        if (!pnewitem->pExtraObjectList)
                            pnewitem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                        pnewitem->pExtraObjectList->AddHead(pTaken);
                    }
                    if (abDropWorld)
                    {
                        if (pTaken && pTaken->GetReferencePointer())
                        {
                            TESObjectREFR* pRef = pTaken->GetReferencePointer();
                            pdroppedref = pRef;
                            pRef->SetDelete(false);
                            pTaken->RemoveReferencePointer();
                            pRef->SetScale(pTaken->GetScale());
                            pRef->GetExtra()->CopyListForReference(pTaken, bWhole);
                            pRef->GetExtra()->RemoveScale();
                            pRef->GetExtra()->RemoveReferencePointer();
                            if (!pRef->GetExtra()->GetStartingWorldOrCell())
                            {
                                pRef->GetExtra()->SetStartingWorldOrCellForRef(pRef);
                                pRef->AddChange(CHANGE_REFR_ALL_EXTRA);
                            }
                            InventoryChanges::DropItemIntoWorld(apRef, pitem->pContainerObj, iorgCount, pRef, apPoint, apRotate);
                            if (pnewitem)
                            {
                                delete pnewitem;
                            }
                            pnewitem = 0;
                            delete pTaken;
                            {
                                TESObjectCELL* pcell = apRef->GetParentCell();
                                if (!pRef->GetMyOwner() && pcell && pcell->GetOwner() && !pcell->IsActorCellOwner((Actor*)apRef))
                                    pRef->SetOwner(apRef->GetObjectReference());
                                else if (apRef->GetObjectReference()->GetFormType() == NPC__ID && ((TESActorBase*)apRef->GetObjectReference())->GetSex() == SEX_FEMALE)
                                {
                                    TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>(pRef->GetObjectReference());
                                    if (pbipedModel && pbipedModel->GetWorldTESModel(SEX_FEMALE) != pbipedModel->GetWorldTESModel(SEX_MALE))
                                        pRef->SetOwner(apRef->GetObjectReference());
                                }
                            }
                        }
                        else
                        {
                            pdroppedref = InventoryChanges::DropItemIntoWorld(apRef, pitem->pContainerObj, iorgCount, 0, apPoint,
                                apRotate);
                            pdroppedref->AddChange(CHANGE_REFR_ALL_EXTRA);
                            if (pTaken && pTaken->ItemsInList())
                            {
                                pdroppedref->SetScale(pTaken->GetScale());
                                pdroppedref->GetExtra()->CopyListForReference(pTaken, true);
                                pdroppedref->GetExtra()->RemoveScale();
                            }
                            {
                                bool baddOwnership = false;
                                TESObjectCELL* pcell = apRef->GetParentCell();
                                if (!pdroppedref->GetMyOwner() && pcell && pcell->GetOwner() && !pcell->IsActorCellOwner((Actor*)apRef))
                                    baddOwnership = true;
                                if (baddOwnership)
                                    pdroppedref->SetOwner(apRef->GetObjectReference());
                                else if (!pdroppedref->GetOwner() && apRef->GetObjectReference()->GetFormType() == NPC__ID
                                    && ((TESActorBase*)apRef->GetObjectReference())->GetSex() == SEX_FEMALE)
                                {
                                    TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>(pdroppedref->GetObjectReference());
                                    if (pbipedModel && pbipedModel->GetWorldTESModel(SEX_FEMALE) != pbipedModel->GetWorldTESModel(SEX_MALE))
                                        pdroppedref->SetOwner(apRef->GetObjectReference());
                                }
                            }
                            if (pnewitem)
                            {
                                delete pnewitem;
                            }
                            pnewitem = 0;
                            if (pTaken)
                                delete pTaken;
                        }
                    }
                    else if (apOtherContainer)
                    {
                        if (pnewitem->pExtraObjectList)
                        {
                            BSSimpleList<ExtraDataList*>* pMovedIter = pnewitem->pExtraObjectList;
                            while (pMovedIter)
                            {
                                ExtraDataList* pMovedList = pMovedIter->m_item;
                                if (!pMovedList)
                                    break;
                                if (!pMovedList->GetOwner())
                                {
                                    TESForm* powner = (apRef->IsActor() ? apRef->GetObjectReference() : apRef->GetOwner());
                                    if (abstealing && !TESContainer::IsGold(pnewitem->pContainerObj)
                                        && !apRef->IsOwnerEvil(powner) && ((TESForm*)pnewitem->pContainerObj)->GetFormType() != AMMO_ID)
                                        pMovedList->SetOwnership(powner);
                                }
                                apOtherContainer->AddObjecttoContainer(pnewitem->pContainerObj, pMovedList, iorgCount);
                                pMovedIter = pMovedIter->m_pkNext;
                            }
                        }
                        else
                        {
                            ExtraDataList* pNewList = 0;
                            TESForm* powner = (apRef->IsActor() ? apRef->GetObjectReference() : apRef->GetOwner());
                            if (abstealing && !TESContainer::IsGold(pnewitem->pContainerObj)
                                && !apRef->IsOwnerEvil(powner) && ((TESForm*)pnewitem->pContainerObj)->GetFormType() != AMMO_ID)
                            {
                                pNewList = new ExtraDataList();
                                pNewList->SetOwnership(powner);
                                pNewList->SetCount(ainumber);
                            }
                            apOtherContainer->AddObjecttoContainer(pnewitem->pContainerObj, pNewList, iorgCount);
                        }
                        delete pnewitem;
                        pnewitem = 0;
                    }
                    else
                    {
                        Tile* pstat = (Tile*)Tile::GetMenuByClass(Interface::eContainerMenu);
                        ContainerMenu* pmenu = pstat ? (ContainerMenu*)pstat->GetMenu() : 0;
                        if (!pmenu || !pmenu->bIsBarter)
                            pnewitem->DeleteAllExtra();
                        if (pnewitem)
                        {
                            delete pnewitem;
                        }
                        pnewitem = 0;
                    }
                }
                if (ainumber > 0 && abPreferStolen)
                    return RemoveItem(apRef, apObject, abstealing, ainumber, 0, abDropWorld, apOtherContainer, apPoint, apRotate, 1, 0);
                if (!(ainumber >= 1))
                {
                    if (!pIter)
                        break;
                }
                else
                {
                    if (pdroppedref)
                        return pdroppedref;
                    if (!pIter)
                    {
                        apExtra = 0;
                        break;
                    }
                }
            }
        }
        else
        {
            // Loose items first: the part of the count not held in extra data lists.
            SInt32 iAvailable = iBase < 0 ? pitem->iNumber - iBase : pitem->iNumber + iBase;
            if (iAvailable < 0 && iBase >= 0)
                return pdroppedref;
            if (pitem->pExtraObjectList)
            {
                SInt32 iHeld = pitem->GetExtraTotalDefaultCount();
                if (iHeld > 0)
                    iAvailable -= iHeld;
            }
            if (iAvailable < 0)
                iAvailable = 0;
            ExtraDataList* pTaken = 0;
            if (iAvailable > 0)
            {
                SInt32 iorgCount;
                if (iAvailable >= ainumber)
                {
                    if (!inegativecount)
                        pitem->iNumber -= ainumber;
                    iorgCount = ainumber;
                    ainumber = 0;
                }
                else
                {
                    TESContainer* pContainer = GetOriginalContainer();
                    if (pContainer->GetObjectCount(apObject) > 0)
                        pitem->iNumber -= iAvailable;
                    ainumber -= iAvailable;
                    iorgCount = iAvailable;
                }
                if (pitem->iNumber + iBase < 0)
                    pitem->iNumber = iBase ? -iBase : 0;
                if (abDropWorld)
                {
                    pdroppedref = InventoryChanges::DropItemIntoWorld(apRef, apObject, iorgCount, 0, apPoint, apRotate);
                    {
                        TESObjectCELL* pcell = apRef->GetParentCell();
                        if (!pdroppedref->GetMyOwner() && pcell && pcell->GetOwner() && !pcell->IsActorCellOwner((Actor*)apRef))
                            pdroppedref->SetOwner(apRef->GetObjectReference());
                        else if (apRef->GetObjectReference()->GetFormType() == NPC__ID && ((TESActorBase*)apRef->GetObjectReference())->GetSex() == SEX_FEMALE)
                        {
                            TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>(pdroppedref->GetObjectReference());
                            if (pbipedModel && pbipedModel->GetWorldTESModel(SEX_FEMALE) != pbipedModel->GetWorldTESModel(SEX_MALE))
                                pdroppedref->SetOwner(apRef->GetObjectReference());
                        }
                    }
                }
                else if (apOtherContainer)
                {
                    TESForm* powner = (apRef->IsActor() ? apRef->GetObjectReference() : apRef->GetOwner());
                    if (abstealing && !TESContainer::IsGold(apObject) && !apRef->IsOwnerEvil(powner) && apObject->GetFormType() != AMMO_ID)
                    {
                        if (!apExtra)
                            apExtra = new ExtraDataList();
                        apExtra->SetOwnership(powner);
                        apExtra->SetCount(iorgCount);
                    }
                    apOtherContainer->AddObjecttoContainer(apObject, apExtra, iorgCount);
                }
                delete pnewitem;
                pnewitem = 0;
            }
            // Then the extra data lists, one stack at a time.
            if (ainumber > 0 && pitem->pExtraObjectList && !pitem->pExtraObjectList->IsEmpty())
            {
                BSSimpleList<ExtraDataList*>* pListIter = pitem->pExtraObjectList;
                while (pListIter->m_item && ainumber > 0)
                {
                    ExtraDataList* pExtraList = pListIter->m_item;
                    if (pnewitem)
                    {
                        delete pnewitem;
                    }
                    pnewitem = new ItemChange();
                    pnewitem->pContainerObj = pitem->pContainerObj;
                    if (pExtraList->GetCount() < 0)
                    {
                        pListIter = pListIter->m_pkNext;
                        delete pnewitem;
                        pnewitem = 0;
                        if (pTaken)
                            delete pTaken;
                        pTaken = 0;
                    }
                    else
                    {
                        if (pExtraList->GetWorn(false))
                        {
                            if (pExtraList->ItemsInList() <= 1 || (pExtraList->ItemsInList() == 2 && pExtraList->GetCount()))
                                apExtra = 0;
                            TESObjectREFR* pResult;
                            if (apRef->RemoveWornItem(pitem->pContainerObj, pExtraList->GetCount(), pExtraList))
                                pResult = RemoveItem(apRef, apObject, abstealing, ainumber, apExtra, abDropWorld, apOtherContainer,
                                    apPoint, apRotate, 1, 0);
                            else
                            {
                                Interface::ShowText(sCantRemoveWornItem.uValue.str, 0, 1, -1.0f);
                                pResult = pdroppedref;
                            }
                            delete pnewitem;
                            return pResult;
                        }
                        SInt32 iorgCount = pExtraList->GetCount();
                        bool bWhole = false;
                        if (iorgCount <= ainumber && !pExtraList->GetLeveledItem())
                        {
                            pitem->iNumber -= iorgCount;
                            ainumber -= iorgCount;
                            pnewitem->iNumber += iorgCount;
                            pitem->pExtraObjectList->Remove(pExtraList);
                            pTaken = pExtraList;
                            bWhole = true;
                            if (pExtraList->IsExtraListEmpty())
                            {
                                delete pExtraList;
                                pTaken = 0;
                            }
                            else
                            {
                                if (!pnewitem->pExtraObjectList)
                                    pnewitem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                                pnewitem->pExtraObjectList->AddHead(pExtraList);
                            }
                        }
                        else
                        {
                            plevelextra = pExtraList->GetLeveledItem();
                            if (plevelextra && ainumber >= iorgCount)
                            {
                                pitem->iNumber -= iorgCount;
                                pExtraList->SetCount(-iorgCount);
                            }
                            else
                            {
                                pitem->iNumber -= ainumber;
                                pExtraList->SetCount(iorgCount - ainumber);
                            }
                            pTaken = new ExtraDataList();
                            pTaken->CopyListForReference(pExtraList, false);
                            pTaken->RemoveLevelItemExtra();
                            pTaken->SetCount(NiMin(ainumber, iorgCount));
                            if (ainumber < iorgCount)
                                iorgCount = ainumber;
                            ainumber -= iorgCount;
                        }
                        if (abDropWorld)
                        {
                            if (pTaken && pTaken->GetReferencePointer())
                            {
                                TESObjectREFR* pRef = pTaken->GetReferencePointer();
                                pdroppedref = pRef;
                                pRef->SetDelete(false);
                                pTaken->RemoveReferencePointer();
                                pRef->SetScale(pTaken->GetScale());
                                pRef->GetExtra()->CopyListForReference(pTaken, bWhole);
                                pRef->GetExtra()->RemoveScale();
                                pRef->GetExtra()->RemoveReferencePointer();
                                if (!pRef->GetExtra()->GetStartingWorldOrCell())
                                {
                                    pRef->GetExtra()->SetStartingWorldOrCellForRef(pRef);
                                    pRef->AddChange(CHANGE_REFR_ALL_EXTRA);
                                }
                                pdroppedref = InventoryChanges::DropItemIntoWorld(apRef, pitem->pContainerObj, iorgCount, pRef, apPoint,
                                    apRotate);
                                delete pnewitem;
                                delete pTaken;
                                pTaken = 0;
                                {
                                    TESObjectCELL* pcell = apRef->GetParentCell();
                                    if (!pdroppedref->GetMyOwner() && pcell && pcell->GetOwner() && !pcell->IsActorCellOwner((Actor*)apRef))
                                        pdroppedref->SetOwner(apRef->GetObjectReference());
                                    else if (apRef->GetObjectReference()->GetFormType() == NPC__ID && ((TESActorBase*)apRef->GetObjectReference())->GetSex() == SEX_FEMALE)
                                    {
                                        TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>(pdroppedref->GetObjectReference());
                                        if (pbipedModel && pbipedModel->GetWorldTESModel(SEX_FEMALE) != pbipedModel->GetWorldTESModel(SEX_MALE))
                                            pdroppedref->SetOwner(apRef->GetObjectReference());
                                    }
                                }
                            }
                            else
                            {
                                pdroppedref = InventoryChanges::DropItemIntoWorld(apRef, pitem->pContainerObj, iorgCount, 0, apPoint,
                                    apRotate);
                                {
                                    TESObjectCELL* pcell = apRef->GetParentCell();
                                    if (!pdroppedref->GetMyOwner() && pcell && pcell->GetOwner() && !pcell->IsActorCellOwner((Actor*)apRef))
                                        pdroppedref->SetOwner(apRef->GetObjectReference());
                                    else if (apRef->GetObjectReference()->GetFormType() == NPC__ID && ((TESActorBase*)apRef->GetObjectReference())->GetSex() == SEX_FEMALE)
                                    {
                                        TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>(pdroppedref->GetObjectReference());
                                        if (pbipedModel && pbipedModel->GetWorldTESModel(SEX_FEMALE) != pbipedModel->GetWorldTESModel(SEX_MALE))
                                            pdroppedref->SetOwner(apRef->GetObjectReference());
                                    }
                                }
                                delete pnewitem;
                                if (pTaken)
                                    delete pTaken;
                                pTaken = 0;
                            }
                        }
                        else
                        {
                            if (apOtherContainer)
                            {
                                ExtraDataList* pDestList;
                                if (pnewitem->pExtraObjectList)
                                    pDestList = pnewitem->pExtraObjectList->m_item;
                                else
                                {
                                    pDestList = new ExtraDataList();
                                    pnewitem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                                    pnewitem->pExtraObjectList->AddHead(pDestList);
                                }
                                TESForm* powner = (apRef->IsActor() ? apRef->GetObjectReference() : apRef->GetOwner());
                                if (abstealing && !TESContainer::IsGold(pnewitem->pContainerObj)
                                    && !apRef->IsOwnerEvil(powner) && ((TESForm*)pnewitem->pContainerObj)->GetFormType() != AMMO_ID)
                                {
                                    pDestList->SetOwnership(powner);
                                    pDestList->SetCount(iorgCount);
                                }
                                else
                                    pDestList->RemoveOwnership();
                                apOtherContainer->AddObjecttoContainer(pnewitem->pContainerObj, pDestList, iorgCount);
                            }
                            else if (abDelete)
                                pnewitem->DeleteAllExtra();
                            delete pnewitem;
                        }
                        // A stack removed from the list leaves the iterator on the next one already.
                        if (!bWhole)
                            pListIter = pListIter->m_pkNext;
                        pnewitem = 0;
                        if (ainumber)
                            bPartial = true;
                    }
                    if (!pListIter)
                        break;
                }
            }
        }
        pitem = GetObjectInList(apObject, true, 0);
    }
    if (abPreferStolen && ainumber > 0)
        return RemoveItem(apRef, apObject, abstealing, ainumber, apExtra, abDropWorld, apOtherContainer, apPoint, apRotate, 1, 0);
    if ((!pitem || bPartial) && iBase)
    {
        if (pitem)
            iBase += pitem->iNumber;
        if (!iBase)
        {
            pitem->pExtraObjectList->RemoveAll();
            return pdroppedref;
        }
        if (abDropWorld)
        {
            pdroppedref = InventoryChanges::DropItemIntoWorld(apRef, apObject, ainumber, 0, apPoint, apRotate);
            {
                TESObjectCELL* pcell = apRef->GetParentCell();
                if (!pdroppedref->GetMyOwner() && pcell && pcell->GetOwner() && !pcell->IsActorCellOwner((Actor*)apRef))
                    pdroppedref->SetOwner(apRef->GetObjectReference());
                else if (apRef->GetObjectReference()->GetFormType() == NPC__ID && ((TESActorBase*)apRef->GetObjectReference())->GetSex() == SEX_FEMALE)
                {
                    TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>(pdroppedref->GetObjectReference());
                    if (pbipedModel && pbipedModel->GetWorldTESModel(SEX_FEMALE) != pbipedModel->GetWorldTESModel(SEX_MALE))
                        pdroppedref->SetOwner(apRef->GetObjectReference());
                }
            }
        }
        else if (apOtherContainer)
        {
            ExtraDataList* pExtraList;
            TESForm* powner = (apRef->IsActor() ? apRef->GetObjectReference() : apRef->GetOwner());
            if (abstealing && !TESContainer::IsGold(apObject) && !apRef->IsOwnerEvil(powner) && apObject->GetFormType() != AMMO_ID)
            {
                pExtraList = apExtra ? apExtra : new ExtraDataList();
                pExtraList->SetOwnership(powner);
                pExtraList->SetCount(ainumber);
            }
            else
            {
                pExtraList = apExtra;
                if (pExtraList)
                    pExtraList->RemoveOwnership();
            }
            if (ainumber > 0)
                apOtherContainer->AddObjecttoContainer(apObject, pExtraList, ainumber);
        }
        if (pnewitem)
            delete pnewitem;
        if (!pitem)
            pListofChanges->Append(new ItemChange(apObject, -ainumber));
        else
            pitem->iNumber -= ainumber;
    }
    pitem = GetObjectInList(apObject, true, 0);
    if (pitem)
    {
        if (!bdonotdelete && !plevelextra
            && ((!pitem->iNumber && !iBase)
                || (pitem->pExtraObjectList && pitem->pExtraObjectList->IsEmpty() && !pitem->iNumber)))
        {
            Tile* pstat = (Tile*)Tile::GetMenuByClass(Interface::eContainerMenu);
            ContainerMenu* pmenu = pstat ? (ContainerMenu*)pstat->GetMenu() : 0;
            if (!pmenu || !pmenu->bIsBarter)
                pitem->DeleteAllExtra();
            pListofChanges->Remove(pitem);
            delete pitem;
        }
        else if (pitem->iNumber + iBase < 0 && !pitem->GetWorn(false) && pitem->pExtraObjectList && !plevelextra)
            pitem->pExtraObjectList->RemoveAll();
    }
    return pdroppedref;
}


class MagicItem;

// Returns a new entry for the best weapon of a type (-1 for any) the actor can use, rated by its damage, skill,
// health and enchantment charge; bows need arrows. The rating of the result goes to apOutValue.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0048BDA0 XB1.2.1 0x821BA4E8 PC1.2 0x0048BBD0 PC1.1 0x00488540 PC1.0 0x00488670 XB1.0 ?.
ItemChange* InventoryChanges::GetBestWeapon(TESActorBase* apActorBase, float& afvalue, WEAPON_TYPE aeType, bool abUseCanNotWear)
{
    float fHighDesire = -FLT_MAX;
    ItemChange* pAmmoChange = 0;
    Actor* apactor = dynamic_cast<Actor*>(GetOriginalContainer());
    if ((UInt8)abUseCanNotWear)
    {
        ItemChange* pitem = GetWornItem(BO_WEAPON, false);
        if (pitem)
        {
            if (pitem->IsFirstExtraLeveledCreature())
                return pitem;
            delete pitem;
        }
    }
    TESActorBase* pBase = (TESActorBase*)apActorBase;
    bool bRangedPefere = false;
    TESCombatStyle* pstyle = pBase->GetCombatStyle();
    if (pstyle || (pstyle = TESCombatStyle::GetDefaultCombatStyle()) != 0)
        bRangedPefere = pstyle->IsFlagSet(TESCombatStyle::PREFER_RANGED);
    BSSimpleList<ContainerObject*>* pList = &GetOriginalContainer()->objectList;
    float fluck = pBase->GetActorFloatValue(ActorValue::LUCK);
    float fstrength = (float)pBase->GetActorValue(ActorValue::STRENGTH);
    float ffatigue = apactor ? apactor->GetFatiguePercentage() : 1.0f;
    float condition = 1.0f;
    for (; pList; pList = pList->m_pkNext)
    {
        if (!pList->m_item)
            continue;
        TESObjectWEAP* pObj = dynamic_cast<TESObjectWEAP*>((TESBoundObject*)pList->m_item->pObj);
        if (!pObj)
            continue;
        if ((UInt8)pObj->GetWeaponType() == WEAPON_STAFF)
        {
            TESEnchantableForm* penchantable = pObj;
            EnchantmentItem* pStaff = penchantable ? penchantable->GetFormEnchanting() : 0;
            if (pStaff && !((MagicItem*)pStaff)->IsHostile())
                continue;
        }
        ItemChange* pChange = GetObjectInList((TESBoundObject*)pObj, true, 0);
        TESAmmo* pObjArrow = 0;
        ItemChange* parrow = GetBestAmmo(apActorBase, (UInt8)abUseCanNotWear);
        if (parrow)
            pObjArrow = dynamic_cast<TESAmmo*>((TESBoundObject*)parrow->pContainerObj);
        SInt32 inum = 0;
        bool bSkip = false;
        if (pChange)
        {
            if (pChange->GetItemOwnership() != apActorBase && pChange->iNumber > 0)
            {
                for (BSSimpleList<ExtraDataList*>* pextralist = pChange->pExtraObjectList; pextralist && pextralist->m_item;
                     pextralist = pextralist->m_pkNext)
                {
                    if (pextralist->m_item->GetOwner())
                        inum++;
                }
            }
            if ((pChange->GetItemOwnership() && inum >= pChange->iNumber + pList->m_item->i_count)
                || (pChange->iNumber + pList->m_item->i_count <= 0 && pList->m_item->i_count >= 0))
                bSkip = true;
        }
        if (bSkip || (aeType != (UInt32)-1 && (SInt32)aeType != (SInt8)pObj->GetWeaponType()))
        {
            delete parrow;
            continue;
        }
        if ((UInt8)pObj->GetWeaponType() == WEAPON_MARKSMAN_BOW && !parrow)
            continue;
        SInt32 fattack = ((TESAttackDamageForm*)pObj)->GetAttackDamage();
        if (pObjArrow && (UInt8)pObj->GetWeaponType() == WEAPON_MARKSMAN_BOW)
            fattack += ((TESAttackDamageForm*)pObjArrow)->GetAttackDamage();
        if (bRangedPefere && ((UInt8)pObj->GetWeaponType() == WEAPON_MARKSMAN_BOW || (UInt8)pObj->GetWeaponType() == WEAPON_STAFF))
            fattack += 3000.0f;
        TESEnchantableForm* penchantable = pObj;
        EnchantmentItem* penchantment = penchantable ? penchantable->GetFormEnchanting() : 0;
        float fskill = pBase->GetActorFloatValue(pObj->GetWeaponSkill());
        if (pChange && pChange->pExtraObjectList && pChange->pExtraObjectList->m_item)
        {
            if (penchantment
                && pChange->GetItemCharge() < penchantment->GetCost(0))
                penchantment = 0;
            for (BSSimpleList<ExtraDataList*>* pextralist = pChange->pExtraObjectList; pextralist; pextralist = pextralist->m_pkNext)
            {
                ExtraDataList* pcurextra = pextralist->m_item;
                if (!pcurextra)
                    break;
                ExtraHealth* pHealth = (ExtraHealth*)pcurextra->GetExtraData(EXTRA_HEALTH);
                float fhealth = pHealth ? pcurextra->GetHealth() : (float)TESHealthForm::GetFormHealth(pObj);
                if (!(fhealth > 0.0f))
                    continue;
                condition = (double)fhealth / (float)TESHealthForm::GetFormHealth(pObj);
                float fDesire = CombatFormulas::CalcWeaponScore(pObj, penchantment ? (MagicItem*)penchantment : 0, condition, (SInt32)fskill,
                    (SInt32)fluck, (SInt32)fstrength, ffatigue, (float)fattack);
                if (fDesire > fHighDesire)
                {
                    fHighDesire = fDesire;
                    delete pAmmoChange;
                    pAmmoChange = new ItemChange();
                    pAmmoChange->pContainerObj = (TESBoundObject*)pObj;
                    pAmmoChange->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                    pAmmoChange->pExtraObjectList->AddHead(pcurextra);
                }
            }
        }
        else
        {
            float fDesire = CombatFormulas::CalcWeaponScore(pObj, penchantment ? (MagicItem*)penchantment : 0, condition, (SInt32)fskill,
                (SInt32)fluck, (SInt32)fstrength, ffatigue, (float)fattack);
            if (fDesire > fHighDesire)
            {
                fHighDesire = fDesire;
                delete pAmmoChange;
                pAmmoChange = new ItemChange();
                pAmmoChange->pContainerObj = (TESBoundObject*)pObj;
            }
        }
        delete parrow;
    }
    for (BSSimpleList<ItemChange*>* pList = this->pListofChanges; pList && (!pList->IsEmpty());
         pList = pList->m_pkNext)
    {
        ItemChange* pChange = pList->m_item;
        TESObjectWEAP* pObj = dynamic_cast<TESObjectWEAP*>((TESBoundObject*)pChange->pContainerObj);
        if (!pObj)
            continue;
        if (aeType != (UInt32)-1 && (SInt32)aeType != (SInt8)pObj->GetWeaponType())
            continue;
        if (pChange->GetItemOwnership() && pChange->GetItemOwnership() != apActorBase)
            continue;
        if (!pChange->iNumber)
            continue;
        TESContainer* pOwnContainer = GetOriginalContainer();
        if (pOwnContainer->HasObject(pObj))
            continue;
        if (pChange->HasLeveledExtra() && pChange->iNumber < 0)
            continue;
        if ((UInt8)pObj->GetWeaponType() == WEAPON_MARKSMAN_BOW)
        {
            ItemChange* parrow = GetBestAmmo(apActorBase, (UInt8)abUseCanNotWear);
            if (!parrow)
                continue;
            delete parrow;
        }
        float fskill = pBase->GetActorFloatValue(pObj->GetWeaponSkill());
        SInt32 fattack = ((TESAttackDamageForm*)pObj)->GetAttackDamage();
        if (bRangedPefere && ((UInt8)pObj->GetWeaponType() == WEAPON_MARKSMAN_BOW || (UInt8)pObj->GetWeaponType() == WEAPON_STAFF))
            fattack += 3000.0f;
        if (pChange->pExtraObjectList && pChange->pExtraObjectList->m_item)
        {
            for (BSSimpleList<ExtraDataList*>* pextralist = pChange->pExtraObjectList; pextralist; pextralist = pextralist->m_pkNext)
            {
                ExtraDataList* pcurextra = pextralist->m_item;
                if (!pcurextra)
                    break;
                ExtraHealth* pHealth = (ExtraHealth*)pcurextra->GetExtraData(EXTRA_HEALTH);
                float fhealth = pHealth ? pcurextra->GetHealth() : (float)TESHealthForm::GetFormHealth(pObj);
                if (!(fhealth > 0.0f))
                    continue;
                TESEnchantableForm* penchantable = pObj;
        EnchantmentItem* penchantment = penchantable ? penchantable->GetFormEnchanting() : 0;
                condition = (double)fhealth / (float)TESHealthForm::GetFormHealth(pObj);
                float fDesire = CombatFormulas::CalcWeaponScore(pObj, penchantment ? (MagicItem*)penchantment : 0, condition, (SInt32)fskill,
                    (SInt32)fluck, (SInt32)fstrength, ffatigue, -1.0f);
                if (fDesire > fHighDesire)
                {
                    fHighDesire = fDesire;
                    delete pAmmoChange;
                    pAmmoChange = new ItemChange();
                    pAmmoChange->pContainerObj = (TESBoundObject*)pObj;
                    pAmmoChange->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                    pAmmoChange->pExtraObjectList->AddHead(pcurextra);
                }
            }
        }
        else
        {
            float fDesire = CombatFormulas::CalcWeaponDamage((SInt32)fskill, (SInt32)fluck, (SInt32)fstrength, ffatigue, fattack, condition,
                1.0f, false);
            if (fDesire > fHighDesire)
            {
                fHighDesire = fDesire;
                delete pAmmoChange;
                pAmmoChange = new ItemChange();
                pAmmoChange->pContainerObj = (TESBoundObject*)pObj;
            }
        }
    }
    afvalue = CombatFormulas::ChooseMeleeWeapon(fHighDesire, 0, false);
    return pAmmoChange;
}

class NiAVObject;
class TESObjectREFR;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline ItemChange* FindItemChange(BSSimpleList<ItemChange*>* apNode, TESForm* apType)
{
	bool bSearching = true;
	while (apNode && bSearching)
	{
		if (apNode->m_item && apNode->m_item->GetContainerObject() == apType)
			bSearching = false;
		else
			apNode = apNode->m_pkNext;
	}
	return apNode ? apNode->m_item : NULL;
}

// Builds a box of the given extents in a colour.

// Total value of the items held: the base container entries (with their change counts) and the added items,
// skipping quest items and gold unless asked for.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00488100 XB1.2.1 0x821C1F70 PC1.2 0x00487F30 PC1.1 0x004837F0 PC1.0 0x00483980 XB1.0 ?.
UInt32 InventoryChanges::GetInventoryValue(bool abCountQuest, bool abCountGold)
{
    UInt32 uiTotal = 0;
    TESContainer* pContainer = pRef ? pRef->HasContainer() : 0;
    for (BSSimpleList<ContainerObject*>* pNode = &pContainer->objectList; pNode && (pNode->m_pkNext || pNode->m_item); pNode = pNode->m_pkNext)
    {
        TESForm* pItem = pNode->m_item->pObj;
        if (!abCountQuest && pItem->GetQuestObject())
            continue;
        if (!abCountGold && pItem->GetFormID() == 0xF)
            continue;
        SInt32 iValue = TESValueForm::GetFormValue(pItem);
        if (iValue == -1 || !iValue)
            continue;
        ItemChange* pChange = FindItemChange(pListofChanges, pItem);
        if (!pChange)
            uiTotal += pNode->m_item->i_count * iValue;
        else
        {
            if (pChange->iNumber + pNode->m_item->i_count)
                uiTotal += (pChange->iNumber + pNode->m_item->i_count) * iValue;
        }
    }
    for (BSSimpleList<ItemChange*>* pNode = this->pListofChanges; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->IsEmpty() || !pNode->GetItem())
            break;
        ItemChange* pChange = pNode->m_item;
        TESBoundObject* pItem = pChange->GetContainerObject();
        if (!pItem)
            continue;
        if (this->pRef && this->pRef->HasContainer() && (this->pRef ? this->pRef->HasContainer() : 0)->HasObject(pItem))
            continue;
        if (!abCountQuest && pItem->GetQuestObject())
            continue;
        if (!abCountGold && pItem->GetFormID() == 0xF)
            continue;
        SInt32 iValue = TESValueForm::GetFormValue(pItem);
        if (iValue == -1 || !iValue)
            continue;
        if (pChange->iNumber)
            uiTotal += pChange->iNumber * iValue;
    }
    return uiTotal;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0048F450 XB1.2.1 0x821B2868 PC1.2 0x0048F280 PC1.1 0x0048C0F0 PC1.0 0x0048C220 XB1.0 ?.
const char* ItemChange::GetValueforMenu(SInt32 aiCol, bool abCurrent, bool abBarter, Actor* apActor, bool abBuy)
{
    // GLOBAL PC1.2.1 0x00B34434 XB1.2.1 ? PC1.2 0x00B34434 PC1.1 0x00AEF31C PC1.0 0x00AD85EC XB1.0 ? `ItemChange::GetValueforMenu'::`2'::$S2. Name src: EXE
    // GLOBAL PC1.2.1 0x00B3442C XB1.2.1 ? PC1.2 0x00B3442C PC1.1 0x00AEF314 PC1.0 0x00AD85E4 XB1.0 ? `ItemChange::GetValueforMenu'::`2'::sText. Name src: inferred
    static BSStringT<char> strValue;
    strValue.Free();
    if (aiCol == 0) {
        SInt32 icount = iNumber;
        if (icount > 999999)
            strValue.SPrintF("%iM", icount / 1000000);
        else if (icount > 999)
            strValue.SPrintF("%iK", icount / 1000);
        else if (icount > 1)
            strValue.SPrintF("%i", icount);
        else
            strValue.SPrintF(" ");
        return strValue.m_data;
    }
    float fvalue;
    bool bValid = true;
    if (aiCol == 1) {
        fvalue = GetValueforMenuCol1(abBarter, apActor, abBuy);
    } else if (aiCol == 2) {
        fvalue = GetValueforMenuCol2(abBarter, apActor, abBuy);
    } else if (aiCol == 3) {
        fvalue = GetValueforMenuCol3(abBarter, apActor, abBuy);
    } else if (aiCol == 4) {
        fvalue = GetValueforMenuCol4(abCurrent, abBarter, apActor, abBuy);
    } else {
        bValid = false;
    }
    if (bValid && fvalue >= 0.0f) {
        if (0.0f < fvalue && fvalue < 1.0f)
            fvalue = RoundToMultiple(fvalue, 0.1f);
        if (0.0f < fvalue && fvalue < 1.0f)
            strValue.SPrintF("%.1f", (double)fvalue);
        else
            strValue.SPrintF("%d", (int)fvalue);
    }
    return strValue.m_data;
}

// Returns a stack of a food (an ingredient or a non-poison potion flagged as food) held:
// from the base container unless all of it was removed, else from the added items.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004873A0 XB1.2.1 0x821BD440 PC1.2 0x004871D0 PC1.1 0x00482440 PC1.0 0x004825D0 XB1.0 ?.
ItemChange* InventoryChanges::GetBestFood()
{
	BSSimpleList<ContainerObject*>* pList = &GetOriginalContainer()->objectList;
	AlchemyItem* ppotion = NULL;
	for (; pList && !pList->IsEmpty(); pList = pList->m_pkNext)
	{
		TESBoundObject* pObj;
		IngredientItem* pingredient = dynamic_cast<IngredientItem*>((TESBoundObject*)pList->GetItem()->pObj);
		if (!pingredient)
		{
			ppotion = dynamic_cast<AlchemyItem*>((TESBoundObject*)pList->GetItem()->pObj);
			pObj = ppotion;
		}
		else
			pObj = pingredient;
		bool bEdible = (ppotion && ppotion->IsFood()) ||
			(pingredient && (pingredient->data.iFlags & 2));
		if (bEdible)
		{
			ItemChange* pchange = GetObjectInList(pObj, true, 0);
			if (!pchange || pchange->GetCount() + pList->GetItem()->i_count)
			{
				ItemChange* pResult;
				if (!pchange)
					pResult = new ItemChange(pObj, 0);
				else
					pResult = pchange;
				return pResult;
			}
		}
	}
	for (BSSimpleList<ItemChange*>* pListInv = this->pListofChanges; pListInv && !pListInv->IsEmpty(); pListInv = pListInv->m_pkNext)
	{
		TESBoundObject* pObj;
		IngredientItem* pingredient = dynamic_cast<IngredientItem*>(pListInv->GetItem()->pContainerObj);
		if (!pingredient)
		{
			ppotion = dynamic_cast<AlchemyItem*>(pListInv->GetItem()->pContainerObj);
			pObj = ppotion;
		}
		else
			pObj = pingredient;
		if ((pingredient && (pingredient->data.iFlags & 2)) ||
			(ppotion && ppotion->IsFood()))
		{
			if (!GetOriginalContainer()->HasObject(pObj) && pListInv->GetItem()->iNumber > 0)
				return pListInv->GetItem();
		}
	}
	return NULL;
}

__declspec(noreturn) void ThrowVectorLengthError();
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fPotionT3RetMagMult;
extern SettingT<GameSettingCollection> fPotionT3AleMagMult;
extern SettingT<GameSettingCollection> fPotionT3CalMagMult;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fSneakBootWeightMult;
extern SettingT<GameSettingCollection> fSneakBootWeightBase;
extern SettingT<GameSettingCollection> fSneakTargetInCombatBonus;
extern SettingT<GameSettingCollection> fSneakRunningMult;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fSneakSkillMult;
extern SettingT<GameSettingCollection> fSneakTargetAttackBonus;
extern SettingT<GameSettingCollection> fSneakSwimmingLightMult;
extern SettingT<GameSettingCollection> fSneakSleepBonus;
extern SettingT<GameSettingCollection> fSneakBaseValue;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bFileSkipIconChecks;
extern SettingT<INISettingCollection> bFileShowIcons;
extern SettingT<INISettingCollection> bFileShowTextures;
extern SettingT<GameSettingCollection> fDebrisMinExtent;
extern SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed;
extern SettingT<INISettingCollection> iHavokUpdateType;
extern SettingT<INISettingCollection> bAddBipedWhenKeyframed;
extern SettingT<INISettingCollection> iMaxPicks;
extern SettingT<INISettingCollection> fChaseDeltaMult;
extern SettingT<INISettingCollection> iEntityBatchRemoveRate;
extern SettingT<INISettingCollection> fHavokMoveLimitMass;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> iInteriorBufferSize;
extern SettingT<INISettingCollection> iExteriorBufferSize;
extern SettingT<INISettingCollection> sSurfaceTexture;
extern SettingT<GameSettingCollection> sPlural;
extern SettingT<GameSettingCollection> sRemoveItemfromInventory;
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
extern SettingT<GameSettingCollection> fPotionT1MagMult;
extern SettingT<GameSettingCollection> fPotionT1RetMagMult;
extern SettingT<GameSettingCollection> fPotionT1RetDurMult;
extern SettingT<GameSettingCollection> fPotionT1CalMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleDurMult;
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fMagicDurMagBaseCostMult;
extern SettingT<GameSettingCollection> fWeatherTransMax;
extern SettingT<GameSettingCollection> fWeatherTransMin;
extern SettingT<GameSettingCollection> fWeatherTransAccel;


// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Returns a new stack of the highest quality apparatus of a type held: from the base container (unless all of it was
// removed) or from the added items, with the extra data and count of its change entry when it has one.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00486330 XB1.2.1 0x821B9970 PC1.2 0x00486160 PC1.1 0x00481190 PC1.0 0x00481320 XB1.0 ?.
ItemChange* InventoryChanges::GetBestApparatus(APPARATUS_TYPE_ENUM aeType)
{
	float fHighDesire = -FLT_MAX;
	TESObjectAPPA* pBest = NULL;
	TESObjectAPPA* pTemp = NULL;
	BSSimpleList<ContainerObject*>* pList = &GetOriginalContainer()->objectList;
	while (pList)
	{
		if (pList->GetItem())
		{
			TESObjectAPPA* papp = dynamic_cast<TESObjectAPPA*>((TESBoundObject*)pList->m_item->pObj);
			if (papp)
			{
				ItemChange* pchange = GetObjectInList(papp, true, 0);
				if (papp->GetData()->eType == aeType
					&& (!pchange || pList->m_item->i_count + pchange->iNumber > 0 || pList->m_item->i_count < 0))
				{
					float fDesire = (float)TESQualityForm::GetFormQuality(papp);
					if (fDesire > fHighDesire)
					{
						fHighDesire = fDesire;
						pBest = papp;
					}
				}
			}
		}
		pList = pList->m_pkNext;
	}
	for (BSSimpleList<ItemChange*>* pList = this->pListofChanges; pList; pList = pList->m_pkNext)
	{
		if (!pList->m_item)
			continue;
		ItemChange* pchange = pList->m_item;
		TESObjectAPPA* papp = dynamic_cast<TESObjectAPPA*>((TESBoundObject*)pchange->pContainerObj);
		if (!papp || papp->GetData()->eType != aeType || !pchange->iNumber)
			continue;
		if (GetOriginalContainer()->HasObject(papp))
			continue;
		float fDesire = (float)TESQualityForm::GetFormQuality(papp);
		if (fDesire > fHighDesire)
		{
			fHighDesire = fDesire;
			pTemp = papp;
		}
	}
	if (pTemp && pTemp != pBest && (!pBest || TESQualityForm::GetFormQuality(pTemp) > TESQualityForm::GetFormQuality(pBest)))
		pBest = pTemp;
	ItemChange* pchange = GetObjectInList(pBest, true, 0);
	ItemChange* ptemp = NULL;
	if (pBest)
		ptemp = new ItemChange;
	if (pchange)
	{
		ptemp->pContainerObj = pchange->GetContainerObject();
		if (pchange->GetExtraDataList() && pchange->GetExtraDataList()->GetItem())
		{
			ptemp->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
			ptemp->pExtraObjectList->AddHead(pchange->pExtraObjectList->m_item);
			ptemp->iNumber = pchange->iNumber;
		}
	}
	else if (pBest)
	{
		ptemp->pContainerObj = pBest;
		ptemp->iNumber = GetOriginalContainer()->GetObjectCount(pBest);
	}
	return ptemp;
}

// Returns the change entry of a potion held with an effect: the base container potions first (unless all of them
// were removed), then the added ones.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004865F0 XB1.2.1 0x821BB028 PC1.2 0x00486420 PC1.1 0x00481430 PC1.0 0x004815C0 XB1.0 ?.
ItemChange* InventoryChanges::GetPotion(MagicSystem::EffectID aeEffect)
{
	ItemChange* ppotion = NULL;
	for (BSSimpleList<ContainerObject*>* pList = &GetOriginalContainer()->objectList; pList && !pList->IsEmpty() && !ppotion; pList = pList->m_pkNext)
	{
		ContainerObject* pData = pList->m_item;
		AlchemyItem* pObj = dynamic_cast<AlchemyItem*>((TESBoundObject*)pData->pObj);
		ItemChange* pitem = GetObjectInList(pObj, true, 0);
		if (pitem && !(pitem->iNumber + pList->m_item->i_count > 0) && pList->m_item->i_count >= 0)
			continue;
		if (!pObj)
			continue;
		for (EffectItemList* plist = pObj; plist && !plist->IsEmpty(); plist = static_cast<EffectItemList*>(plist->m_pkNext))
		{
			if (plist->m_item->GetEffectSetting()->GetEffectID() == aeEffect)
			{
				ppotion = pitem;
				break;
			}
		}
	}
	for (BSSimpleList<ItemChange*>* pList = this->pListofChanges; pList && !pList->IsEmpty() && !ppotion; pList = pList->m_pkNext)
	{
		TESBoundObject* pForm = pList->m_item->pContainerObj;
		AlchemyItem* pObj = dynamic_cast<AlchemyItem*>(pForm);
		ItemChange* pitem = pList->m_item;
		if (!pObj || !pitem->iNumber)
			continue;
		if (GetOriginalContainer()->HasObject(pObj))
			continue;
		for (EffectItemList* plist = pObj; plist && !plist->IsEmpty(); plist = static_cast<EffectItemList*>(plist->m_pkNext))
		{
			if (plist->m_item->GetEffectSetting()->GetEffectID() == aeEffect)
			{
				ppotion = pitem;
				break;
			}
		}
	}
	return ppotion;
}

// Moves the items of a container to another reference, leaving behind the extra-data stacks owned by a
// form other than the destination's base.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004917E0 XB1.2.1 0x821BDA98 PC1.2 0x00491610 PC1.1 0x00489D60 PC1.0 0x00489E90 XB1.0 ?.
void InventoryChanges::RemoveNonStolenItems(TESObjectREFR* apRef, TESObjectREFR* apNewContainer)
{
    BSSimpleList<ItemChange*>* pListInv = this->pListofChanges;
    while (pListInv && !pListInv->IsEmpty())
    {
        bool bflag = false;
        ItemChange* pInventoryItem = pListInv->m_item;
        if (!pInventoryItem || pInventoryItem->iNumber <= 0)
        {
            pListInv = pListInv->m_pkNext;
            continue;
        }
        BSSimpleList<ExtraDataList*>* plistextra = pInventoryItem->pExtraObjectList;
        TESBoundObject* pObj = pInventoryItem->pContainerObj;
        if (!plistextra || !plistextra->m_item)
        {
            this->RemoveItem(apRef, pObj, 0, pInventoryItem->iNumber, 0, 0, apNewContainer, 0, 0, 1, 0);
            pListInv = this->pListofChanges;
            continue;
        }
        while (plistextra)
        {
            ExtraDataList* pextra = plistextra->m_item;
            if (!pextra)
                break;
            bool bReset = false;
            if (pextra->GetOwner() && pextra->GetOwner() != apNewContainer->GetObjectReference())
            {
                SInt32 inumber = pInventoryItem->GetAmountNonDefaultExtra() + pInventoryItem->GetAmountDefaultExtra();
                if (inumber > 0)
                    this->RemoveItem(apRef, pObj, 0, pInventoryItem->iNumber - inumber, 0, 0, apNewContainer, 0, 0, 1, 0);
            }
            else
            {
            UInt32 uiStacks = pInventoryItem->pExtraObjectList->ItemsInList();
            if (uiStacks <= 1) bflag = true;
            else bReset = true;
            this->RemoveItem(apRef, pObj, 0, pextra->GetCount(), pextra, 0, apNewContainer, 0, 0, 1, 0);
            }
            if (bflag)
            {
                pListInv = this->pListofChanges;
                plistextra = 0;
            }
            else if (bReset)
                plistextra = pInventoryItem->pExtraObjectList;
            else
            {
                plistextra = plistextra->m_pkNext;
                if (!plistextra)
                    pListInv = pListInv->m_pkNext;
            }
        }
    }
}

// Moves every stack owned by someone other than the reference (or only the stacks of one owner, announcing each) out of
// the inventory, restarting the walks whenever a removal changes the lists.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004919E0 XB1.2.1 0x821BDD60 PC1.2 0x00491810 PC1.1 0x0048BE10 PC1.0 0x0048BF40 XB1.0 ?.
void InventoryChanges::RemoveStolenItems(TESObjectREFR* apRef, TESObjectREFR* apStolenContainer, TESForm* apOwner)
{
    TESForm* pFilter = apOwner;
    BSSimpleList<ItemChange*>* pListInv = pListofChanges;
    while (pListInv)
    {
        BSSimpleList<ItemChange*>* pnext = pListInv->m_pkNext;
        if (pListInv->IsEmpty())
            return;
        ItemChange* pInventoryItem = pListInv->GetItem();
        bool bOnly = false;
        bool bflag = false;
        if (pInventoryItem && pInventoryItem->iNumber > 0 && !pInventoryItem->pContainerObj->GetQuestObject())
        {
            TESBoundObject* pObj = pInventoryItem->pContainerObj;
            BSSimpleList<ExtraDataList*>* plistextra = pInventoryItem->pExtraObjectList;
            if (plistextra && plistextra->GetItem())
            {
                do
                {
                    ExtraDataList* pextra = plistextra->GetItem();
                    if (!pextra)
                        break;
                    BSSimpleList<ExtraDataList*>* plistextranext = plistextra->m_pkNext;
                    bool bMore = false;
                    if ((!pFilter || pFilter == pextra->GetOwner()) && pextra->GetOwner()
                        && pextra->GetOwner() != (TESForm*)apRef)
                    {
                        UInt32 uiCount = pInventoryItem->pExtraObjectList->ItemsInList();
                        if (uiCount <= 1)
                            bOnly = true;
                        else
                            bMore = true;
                        if (pFilter)
                        {
                            BSStringT<char> pstring;
                            SInt32 iCount = pextra->GetCount();
                            const char* pszRemove = sRemoveItemfromInventory.String();
                            if (iCount > 1)
                                pstring.SPrintF("%i %s%s %s", iCount, TESFullName::GetFullName(pObj), sPlural.String(), pszRemove);
                            else
                                pstring.SPrintF("%s %s", TESFullName::GetFullName(pObj), pszRemove);
                            char icon[260];
                            sprintf(icon, "%s\\%s", "Icons", TESTexture::GetTextureName(pObj, pPlayer));
                            Interface::ShowNotify(pstring.m_data, 2.0f, (const char*)icon, (const char*)pPlayer->GetPickUpSoundName(pObj, 0, 0));
                        }
                        RemoveItem(apRef, pObj, 0, pextra->GetCount(), pextra, 0, apStolenContainer, 0, 0, 1, 0);
                        pListInv = this->pListofChanges;
                        if (bOnly)
                        {
                            bflag = true;  // the list changed: start over from its head
                            break;
                        }
                        if (bMore)
                        {
                            plistextra = pInventoryItem->pExtraObjectList;
                            if (!plistextra)
                            {
                                bflag = true;
                                break;
                            }
                            continue;
                        }
                    }
                    plistextra = plistextranext == plistextra->m_pkNext ? plistextranext : pInventoryItem->pExtraObjectList;
                } while (plistextra);
            }
            if (!bflag)
                pListInv = pnext == pListInv->m_pkNext ? pnext : pListofChanges;
        }
        else
            pListInv = pnext == pListInv->m_pkNext ? pnext : pListofChanges;
    }
}

// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00A18920 XB1.2.1 ? PC1.2 0x00A18640 PC1.1 0x009F02B0 PC1.0 0x009DEC60 XB1.0 ?.

// Name src: OR PDB
void ItemChange::SetCount(SInt32 ainumber)
{
    iNumber = ainumber;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
SInt32 ItemChange::GetCount()
{
    return iNumber;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D020 XB1.2.1 ? PC1.2 F0x006125C0 PC1.1 F0x006E0950 PC1.0 F0x00668B20 XB1.0 ?.
void ItemChange::SetCountDelta(SInt32 count)
{
    iNumber = count;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060D020 XB1.2.1 0x827DFCC8 PC1.2 F0x006125C0 PC1.1 0x006E0950 PC1.0 0x00668B20 XB1.0 ?.
void BaseProcess::SetProcedureIndexRunning(SInt32 ainumb)
{
    iCurrentProcedureIndex = ainumb;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004843B0 XB1.2.1 ? PC1.2 0x004841E0 PC1.1 0x0047D1B0 PC1.0 0x0047D320 XB1.0 ?.
float RoundToMultiple(float value, float divisor)
{
    float fQuotient = value / divisor;
    SInt32 iRound = (fQuotient - ((SInt32)fQuotient) < 0.5f) ? 0 : 1;
    return divisor * (((SInt32)fQuotient) + iRound);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004842F0 XB1.2.1 ? PC1.2 0x00484100 PC1.1 0x0047D110 PC1.0 0x0047D2A0 XB1.0 ?.
float FloorF(float value)
{
    value = (float)floor(value);
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float TESObjectARMO::GetCalculatedArmorRating()
{
    return data.sRating / 100.0f;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESScriptableForm::SetFormScript(Script* apScript)
{
    pFormScript = apScript;
}
