// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectREFR.cpp).
#include "BSHavok/bhkBinaryAction.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkConstraint.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkListShape.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkTransformShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSBound.h"
#include "BSShared/BSCloningProcess.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMultiTargetTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKeyExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLODNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/shape/List/hkListShape.h>
#include <hkcollide/shape/Transform/hkTransformShape.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/BSDoorHavokController.h"
#include "Oblivion/AI/BSPlayerDistanceCheckController.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "BSShared/BSTPersistentList.h"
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
#include "Oblivion/Magic/NonActorMagicCaster.h"
#include "Oblivion/Magic/NonActorMagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/zlib/zlib121/zlib.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/BSTimer.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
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
#include "TESShared/Havok/WeaponObject.h"
#include "TESShared/IOManager.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Message.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/RagDollData.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESAttributes.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESKey.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESMagicTargetForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESModelList.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectACTI.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESProduceForm.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESRaceForm.h"
#include "TESShared/TESReactionForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESSoundFile.h"
#include "TESShared/TESSpellList.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTexture.h"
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
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TESLevSpell.h"
#include "BSShared/BSAssert.h"
#include "BSHavok/bhkAvoidBox.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/HDRShader.h"
#include "BSShader/MapShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SourceTextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include <hkbase/memory/hkMemory.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/Menus/EnchantmentMenu.h"
#include "Oblivion/Interface/Menus/LevelUpMenu.h"
#include "Oblivion/Interface/Menus/PersuasionMenu.h"
#include "Oblivion/Interface/Menus/SpellMakingMenu.h"
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Misc/MoviePlayer.h"
#include "TESShared/GlobalFunc.h"
#include <stdarg.h>
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/MapMarkerData.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/Renderer.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Sky/Atmosphere.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/BipedAnim.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESObjectREFR::GetTargeted()
{
    return (GetFormFlags() & 0x40000) == 0x40000;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESObjectREFR::GetPersistFlagValue()
{
    return (GetFormFlags() & 0x400) == 0x400;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82219A10 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESObjectREFR::GetEnableStateInverse()
{
    return m_Extra.IsEnableStateInverse();
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESObjectREFR::GetDroppedRef()
{
    return (GetFormFlags() & 0x100) == 0x100;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESObjectREFR::GetCenterOnCreation()
{
    return (GetFormFlags() & 0x100000) == 0x100000;
}


//
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DC000 XB1.2.1 0x82219D50 PC1.2 0x004DC000 PC1.1 0x004D1870 PC1.0 0x004D1A70 XB1.0 ?.
void TESObjectREFR::SetDroppedItemData(TESObjectREFR* apDropper, TESObjectREFR* apDroppedItem)
{
    if (apDroppedItem && apDropper && apDropper != pPlayer && !apDroppedItem->GetRefPersists() && !apDroppedItem->GetQuestObject())
    {
        apDropper->GetExtra()->AddDroppedItem(apDroppedItem);
        apDroppedItem->GetExtra()->SetItemDropper(apDropper);
        if (!apDroppedItem->GetQuestObject())
            apDroppedItem->AddChange(CHANGEFLAG_OBJECT_DROPPED_NON_QUEST_ITEM);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DC270 XB1.2.1 0x8221AB58 PC1.2 0x004DC270 PC1.1 0x004D1960 PC1.0 0x004D1B60 XB1.0 ?.
TESObjectREFR* TESObjectREFR::FindReferenceFor3D(NiAVObject* apAVObjectIn)
{
    NiAVObject* p3D = apAVObjectIn;
    TESObjectREFR* pretref = 0;
    TESObjectExtraData* prefextra = 0;
    NiAVObject* p1stPerson = 0;
    if (pPlayer)
        p1stPerson = pPlayer->Get3D(true);
    if (p3D)
    {
        bool bFound = false;
        do
        {
            if (p3D == p1stPerson)
                return pPlayer;
            UInt32 idataindex = p3D->GetExtraDataSize();
            if (idataindex)
            {
                do
                {
                    idataindex--;
                    prefextra = (TESObjectExtraData*)p3D->GetExtraDataAt(idataindex);
                    if (prefextra)
                    {
                        prefextra = prefextra->IsKindOf(&TESObjectExtraData::ms_RTTI) ? prefextra : 0;
                        if (prefextra)
                        {
                            bFound = true;
                            break;
                        }
                    }
                } while (idataindex);
            }
            else if (prefextra)
                bFound = true;
            if (bFound)
                break;
            p3D = p3D->GetParent();
        } while (p3D);
        if (bFound)
        {
            pretref = prefextra->pReference;
            if (pretref && pretref->GetObjectReference() && pretref->GetObjectReference()->GetFormType() == AMMO_ID)
            {
                TESObjectREFR* pparentref = TESObjectREFR::FindReferenceFor3D(p3D->GetParent());
                if (pparentref)
                    pretref = pparentref;
            }
        }
    }
    return pretref;
}

// Moves a reference into an interior cell or into the cell of a worldspace at its position.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DD4B0 XB1.2.1 0x8221F300 PC1.2 0x004DD4B0 PC1.1 0x004D25E0 PC1.0 0x004D27E0 XB1.0 ?.
void TESObjectREFR::MoveRefToNewSpace(TESObjectREFR* apRef, TESObjectCELL* apInterior, TESWorldSpace* apWorld)
{
    if (apInterior && !apInterior->GetInterior())
        apInterior = 0;
    if (!apRef)
        return;
    if (!apInterior && !apWorld)
        return;
    bool bloaded = false;
    bool bdetachhavok = false;
    if (apRef->IsActor() && ((Actor*)apRef)->GetHorse() && ((Actor*)apRef)->GetHorse()->GetCurrentAIProcess())
        ((Actor*)apRef)->GetHorse()->GetCurrentAIProcess()->SetForceNextUpdate(true);
    TESWorldSpace* pOldWorld = 0;
    TESObjectCELL* prefcell = apRef->pParentCell;
    if (!prefcell)
        prefcell = apRef->GetSaveParentCell();
    if (prefcell)
        pOldWorld = prefcell->GetWorldSpace();
#ifdef VIBLIVION
    // The persistent list a reference is on can belong to another worldspace than its parent cell. Loading a
    // save rebuilds each reference from the master file: a persistent actor goes back onto its own worldspace's
    // persistent list, but keeps the parent cell of the worldspace it had walked into. Comparing worlds by the
    // parent cell then removes it from the wrong list and adds it to its own list a second time, so the
    // worldspace deletes it twice when the game quits. Use the world of the list it is actually on.
    TESWorldSpace* pOldPersistWorld = pOldWorld;
    if (apRef->GetRefPersists())
    {
        TESObjectCELL* pPersistCell = apRef->m_Extra.GetPersistentCell();
        // The global persistent cell has no worldspace: keep the parent cell's.
        if (pPersistCell && pPersistCell->GetWorldSpace())
            pOldPersistWorld = pPersistCell->GetWorldSpace();
    }
#else
    TESWorldSpace* pOldPersistWorld = pOldWorld;
#endif
    TESObjectCELL* pnewcell = apRef->pParentCell;
    if (apRef->IsDead(false))
    {
        apRef->m_Extra.RemoveSavedMovementData();
        apRef->SetHavokDeath(false);
    }
    if (apInterior)
    {
        if (pnewcell != apInterior)
        {
            bdetachhavok = true;
            if (pOldPersistWorld && apRef->GetRefPersists())
                pOldPersistWorld->RemovePersistentRef(apRef);
            apInterior->AddReference(apRef);
        }
        else
        {
            apRef->MoveHavok(0);
            if (apRef->IsMobileObject())
            {
                bhkCharacterController* pcon = ((MobileObject*)apRef)->GetCharController();
                if (pcon)
                    pcon->SetPosition(apRef->GetLocationOnReference());
            }
        }
        if (tes->IsCellLoaded(apInterior, true))
            bloaded = true;
    }
    else
    {
        if (pnewcell && pnewcell->GetInterior())
            bdetachhavok = true;
        if (apRef->GetRefPersists() && pOldPersistWorld != apWorld)
        {
            if (pOldPersistWorld)
                pOldPersistWorld->RemovePersistentRef(apRef);
            apWorld->AddPersistentRef(apRef);
        }
        SInt32 icellx = FastFloatToInt(apRef->GetLocationOnReference().x);
        SInt32 icelly = FastFloatToInt(apRef->GetLocationOnReference().y);
        apInterior = apWorld->GetCellFromCellCoord(icellx >> 12, icelly >> 12);
        if (apInterior)
        {
            apInterior->AddReference(apRef);
            if (tes->IsCellLoaded(apInterior, true))
            {
                if (pOldWorld != apWorld)
                {
                    bloaded = true;
                    bdetachhavok = true;
                    if (apRef->IsActor())
                    {
                        if (((MobileObject*)apRef)->GetCurrentAIProcess())
                            ((MobileObject*)apRef)->GetCurrentAIProcess()->ComputeLastTimeProcessed();
                    }
                }
                else if (bdetachhavok && pnewcell && tes->IsCellLoaded(pnewcell, true))
                    apRef->MoveHavok(0);
#if OBLIVION_VERSION >= OBLIVION_1_1_425 // 1.1 addition
                else if (!pnewcell || !tes->IsCellLoaded(pnewcell, true))
                {
                    if (apRef->Get3D())
                        bloaded = true;
                }
#endif
            }
        }
        else
        {
            if (pnewcell)
                pnewcell->RemoveReference(apRef);
            if (apRef->IsActor() && !pPlayer->IsSleepingorResting() && !pSaveLoadGame->GetTemporarilyMovingRef())
                apRef->Set3D(0);
        }
    }
    if (apRef->IsMobileObject() && !bloaded)
    {
        g_processManager.AddActorToTempChangeList((MobileObject*)apRef);
        if (!apInterior && ((MobileObject*)apRef)->GetDesiredProcessLevel() == PROCESS_TYPE_LOW && !apRef->GetRefPersists())
        {
            apRef->SetParentCell(pnewcell);
            pSaveLoadGame->UnloadForm(apRef);
            apRef->SetParentCell(apInterior);
        }
    }
    if (bdetachhavok)
        apRef->DetachHavok();
    if (bloaded)
        apRef->MoveHavok(0);
}

// Whether the node holds flame nodes.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DE320 XB1.2.1 0x82222C88 PC1.2 0x004DE320 PC1.1 0x004D30C0 PC1.0 0x004D3290 XB1.0 ?.
bool TESObjectREFR::HasFlames(NiNode* apNode)
{
    if (!apNode)
        return false;
    bool bhasFlame = false;
    const char* pname = apNode->GetName();
    if (pname && !_strnicmp(pname, "FlameNode", 9) && apNode->GetChildCount())
        bhasFlame = true;
    for (UInt32 n = 0; n < apNode->GetArrayCount(); n++)
    {
        NiAVObject* pobj = apNode->GetAt(n);
        if (pobj && pobj->IsExactKindOf(&NiNode::ms_RTTI) && !bhasFlame && TESObjectREFR::HasFlames((NiNode*)pobj))
            bhasFlame = true;
    }
    return bhasFlame;
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009E3280 XB1.2.1 ? PC1.2 0x009E2FA0 PC1.1 0x009AD890 PC1.0 0x009A26B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1BC30 XB1.2.1 ? PC1.2 0x00A1B950 PC1.1 0x009F1EB0 PC1.0 0x009E0830 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09868 XB1.2.1 ? PC1.2 0x00B09868 PC1.1 0x00AF377C PC1.0 0x00ADB4FC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bPreventHavokAddClutter("bPreventHavokAddClutter:HAVOK", false);
// INIT PC1.2.1 0x009E32E0 XB1.2.1 ? PC1.2 0x009E3000 PC1.1 0x009AD8B0 PC1.0 0x009A26D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1BC60 XB1.2.1 ? PC1.2 0x00A1B980 PC1.1 0x009F1EC0 PC1.0 0x009E0840 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09870 XB1.2.1 ? PC1.2 0x00B09870 PC1.1 0x00AF3794 PC1.0 0x00ADB514 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bPreventHavokAddAll("bPreventHavokAddAll:HAVOK", false);

// GLOBAL PC1.2.1 0x00B35E50 XB1.2.1 ? PC1.2 0x00B35E50 PC1.1 0x00AF36A0 PC1.0 0x00ADB420 XB1.0 ?. Name src: OR PDB
Model* pFlameNodeModel[21];

// GLOBAL PC1.2.1 0x00B35EA4 XB1.2.1 ? PC1.2 0x00B35EA4 PC1.1 0x00AF36F4 PC1.0 0x00ADB474 XB1.0 ?. Name src: OR PDB
TESObject* pDoorMarker;

// GLOBAL PC1.2.1 0x00B35EA8 XB1.2.1 0x82AF1434 PC1.2 0x00B35EA8 PC1.1 0x00AF36F8 PC1.0 0x00ADB478 XB1.0 ?. Name src: OR PDB
TESObject* pMapMarker;

// GLOBAL PC1.2.1 0x00B35EAC XB1.2.1 0x82AF1438 PC1.2 0x00B35EAC PC1.1 0x00AF36FC PC1.0 0x00ADB47C XB1.0 ?. Name src: OR PDB
TESObject* pXMarker;

// GLOBAL PC1.2.1 0x00B35EB0 XB1.2.1 0x82AF143C PC1.2 0x00B35EB0 PC1.1 0x00AF3700 PC1.0 0x00ADB480 XB1.0 ?. Name src: OR PDB
TESObject* pXMarkerHeading;

// GLOBAL PC1.2.1 0x00B35EB4 XB1.2.1 ? PC1.2 0x00B35EB4 PC1.1 0x00AF3704 PC1.0 0x00ADB484 XB1.0 ?. Name src: OR PDB
TESObject* pTravelMarker;

// GLOBAL PC1.2.1 0x00B35EB8 XB1.2.1 ? PC1.2 0x00B35EB8 PC1.1 0x00AF3708 PC1.0 0x00ADB488 XB1.0 ?. Name src: OR PDB
TESObject* pNorthMarker;

// Built-in marker objects.
// GLOBAL PC1.2.1 0x00B35EBC XB1.2.1 0x82AF1448 PC1.2 0x00B35EBC PC1.1 0x00AF370C PC1.0 0x00ADB48C XB1.0 ?. Name src: OR PDB
TESObject* pJailMarker;

// GLOBAL PC1.2.1 0x00B35EC0 XB1.2.1 ? PC1.2 0x00B35EC0 PC1.1 0x00AF3710 PC1.0 0x00ADB490 XB1.0 ?. Name src: OR PDB
TESObject* pTempleMarker;

// GLOBAL PC1.2.1 0x00B35EC4 XB1.2.1 ? PC1.2 0x00B35EC4 PC1.1 0x00AF3714 PC1.0 0x00ADB494 XB1.0 ?. Name src: OR PDB
TESObject* pHolyMarker;

// GLOBAL PC1.2.1 0x00B35EC8 XB1.2.1 ? PC1.2 0x00B35EC8 PC1.1 0x00AF3718 PC1.0 0x00ADB498 XB1.0 ?. Name src: OR PDB
TESForm* pLockpick;

// GLOBAL PC1.2.1 0x00B35ECC XB1.2.1 ? PC1.2 0x00B35ECC PC1.1 0x00AF371C PC1.0 0x00ADB49C XB1.0 ?. Name src: OR PDB
TESForm* pSkeletonKey;

// GLOBAL PC1.2.1 0x00B35ED0 XB1.2.1 ? PC1.2 0x00B35ED0 PC1.1 0x00AF3720 PC1.0 0x00ADB4A0 XB1.0 ?. Name src: OR PDB
TESForm* pRepairHammer;

// GLOBAL PC1.2.1 0x00B35ED4 XB1.2.1 0x82AF1460 PC1.2 0x00B35ED4 PC1.1 0x00AF3724 PC1.0 0x00ADB4A4 XB1.0 ?. Name src: OR PDB
TESObject* pHorseMarker;

// GLOBAL PC1.2.1 0x00B35ED8 XB1.2.1 ? PC1.2 0x00B35ED8 PC1.1 0x00AF3728 PC1.0 0x00ADB4A8 XB1.0 ?. Name src: OR PDB
TESForm* pWelkyndStone;

// GLOBAL PC1.2.1 0x00B35EDC XB1.2.1 ? PC1.2 0x00B35EDC PC1.1 0x00AF372C PC1.0 0x00ADB4AC XB1.0 ?. Name src: OR PDB
TESForm* pVarlaStone;

// GLOBAL PC1.2.1 0x00B35EE0 XB1.2.1 ? PC1.2 0x00B35EE0 PC1.1 0x00AF3730 PC1.0 0x00ADB4B0 XB1.0 ?. Name src: OR PDB
TESForm* pBlackSoulGem;

// GLOBAL PC1.2.1 0x00B35EE4 XB1.2.1 ? PC1.2 0x00B35EE4 PC1.1 0x00AF3734 PC1.0 0x00ADB4B4 XB1.0 ?. Name src: OR PDB
TESForm* pAzuraStone;

// FUNCTION PC1.2.1 0x004DEE70 XB1.2.1 ? PC1.2 0x004DEE70 PC1.1 0x004D40A0 PC1.0 0x004D4270 XB1.0 ?.
template <>
NiTPointerMap<TESObjectREFR*, bool>::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x004E2900 XB1.2.1 0x82224890 PC1.2 0x004E2900 PC1.1 0x004D6C70 PC1.0 0x004D6E30 XB1.0 ?.

// Lock function compiled to a stub.


// GLOBAL PC1.2.1 0x00B42EC0 XB1.2.1 ? PC1.2 0x00B9EA00 PC1.1 0x00B68E68 PC1.0 0x00B4F1B0 XB1.0 ?. Name src: inferred
extern BSShaderManager::SDInfo* g_apShaderSDInfo[28];

// Refreshes the 3D of the reference after it changes cell state.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DC100 XB1.2.1 0x8221A8C0 PC1.2 0x004DC100 PC1.1 0x004D59D0 PC1.0 0x004D5BA0 XB1.0 ?.
void TESObjectREFR::UpdateReference3D()
{
    bool bskipmarker = false;
    TESObject* pBase = (TESObject*)data.pObjectReference;
    if ((pBase ? pBase->IsMarker() : false) && GetObjectReference() && GetObjectReference()->GetFormType() != LIGH_ID)
        bskipmarker = true;
#if OBLIVION_VERSION < OBLIVION_1_1_425
    if (m_spData3D == 0)
#else
    if (!m_spData3D || HasTemp3D())
#endif
    {
        if (!pModelLoader->IsReferenceQueued(this) && !GetDeleted() && !bskipmarker)
        {
            if (!GetDisabled())
            {
                if (IsActor())
                {
                    ((MobileObject*)this)->MovetoHigh();
                    g_processManager.RemoveActorFromTempChangeList((MobileObject*)this);
                }
                TESObjectCELL* pCell = pParentCell;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: byte priority local
                UInt8 ucPriority = tes->GetCellPriority(pCell, 0);
                pModelLoader->QueueReference(this, ucPriority);
#else
                pModelLoader->QueueReference(this, tes->GetCellPriority(pCell, 0));
#endif
            }
            else if (!pSaveLoadGame->GetLoading())
            {
                Script::InitActionList(this, &m_Extra);
                Script::SetActionFlag(this, &this->m_Extra, 0x1000);
            }
        }
    }
    AttachSound(1);
    if (m_spData3D)
    {
        m_spData3D->Update(0.0f, false);
        InitHavok();
        if (IsActor())
        {
            if (!((Actor*)this)->CheckShouldSaveHavokData(-1) && ((Actor*)this)->GetActorValue(ActorValue::FATIGUE) > 0)
                m_Extra.RemoveSavedMovementData();
        }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        m_Extra.RestoreSavedHavokData(this);
#else
        if (this->pParentCell && (this->pParentCell->GetAttached() || this->pParentCell->GetAttaching()))
            m_Extra.RestoreSavedHavokData(this);
#endif
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DDDE0 XB1.2.1 0x82221528 PC1.2 0x004DDDE0 PC1.1 0x004D2CF0 PC1.0 0x004D2EC0 XB1.0 ?.
void TESObjectREFR::ReturnToOblivionEntryPoint()
{
    RemoveChange(CHANGE_REFR_OBLIVION_FLAG);
    ExtraOblivionEntry* pextra = m_Extra.GetOblivionEntry();
    if (!pextra || !pextra->pOblivionEntryGate)
        return;
    Actor* pActor = 0;
    if (IsActor())
    {
        pActor = (Actor*)this;
        if (pActor->GetCurrentAIProcess())
            pActor->EndInterruptPackage();
    }
    float* fangle = ((float*)&pextra->pOblivionEntryGate->GetLocationOnReference());
    NiPoint3 dir(fangle[0] - pextra->OblivionEntryCoord.x, fangle[1] - pextra->OblivionEntryCoord.y, fangle[2] - pextra->OblivionEntryCoord.z);
    NiPoint3 rot;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = PathHigh::GetZAngleFromVector(dir);
    data.Angle = rot;
    AddChange(CHANGE_REFR_MOVE);
    NiPoint3 pos = pextra->OblivionEntryCoord;
    data.Location = pos;
    AddChange(CHANGE_REFR_MOVE);
    TESWorldSpace* world = pextra->pOblivionEntryGate->GetWorldSpace();
    TESObjectCELL* pcell = pextra->pOblivionEntryGate->pParentCell;
    if (pcell && !pcell->GetInterior())
        pcell = 0;
    if (IsActor())
        ((Actor*)this)->SetForceUpdateQuest(0);
    TESObjectREFR::MoveRefToNewSpace(this, pcell, world);
    if (pActor && pActor->GetCurrentAIProcess())
        pActor->MovetoLow();
    if (IsDead(false))
    {
        m_Extra.RemoveSavedMovementData();
        SetHavokDeath(false);
    }
    this->m_Extra.SetOblivionEntry(this, 0);
    RemoveChange(0x4000);
}

// Health of a damaged object. Fields from xOBSE.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00422DE0 XB1.2.1 0x8213EA18 PC1.2 F0x008B8BE0 PC1.1 0x0041FB30 PC1.0 0x0041FCA0 XB1.0 ?.
NiAVObject* TESObjectREFR::Get3D()
{
    return (NiNode*)(NiAVObject*)m_spData3D;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D6EF0 XB1.2.1 0x82216A78 PC1.2 0x004D6F00 PC1.1 0x004CD4C0 PC1.0 0x004CD680 XB1.0 ?.
bool TESObjectREFR::GetCastShadows()
{
    UInt32 f = GetFormFlags();
    f >>= 9;
    UInt8 result = (UInt8)f;
    result &= 1;
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D6F80 XB1.2.1 ? PC1.2 0x004D6F90 PC1.1 0x004CD580 PC1.0 0x004CD740 XB1.0 ?.
void TESObjectREFR::SetTargeted(bool abVal)
{
    UInt32 f = GetFormFlags();
    if (abVal)
        f |= 0x40000;
    else
        f &= ~0x40000;
    this->SetFormFlags(f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D9B10 XB1.2.1 0x82224AE0 PC1.2 0x004D9B00 PC1.1 0x004D41D0 PC1.0 0x004D43A0 XB1.0 ?.
bool TESObjectREFR::GetQuestObject()
{
    if (GetObjectReference())
        return GetObjectReference()->GetQuestObject();
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D6FA0 XB1.2.1 0x82216B48 PC1.2 0x004D6FB0 PC1.1 0x004CD5B0 PC1.0 0x004CD770 XB1.0 ?.
bool TESObjectREFR::MustBeVisibleDistant()
{
    bool bretval = false;
    if (GetObjectReference())
    {
        if (GetObjectReference()->GetFormType() == TREE_ID)
            bretval = true;
    }
    return bretval;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004DBF00 XB1.2.1 ? PC1.2 0x004DBF00 PC1.1 0x004D1770 PC1.0 0x004D1970 XB1.0 ?.
void TESObjectREFR::SetRandomTeleportMarker(TESObjectREFR* apMarker)
{
    if (!apMarker || apMarker->GetRefPersists())
        m_Extra.SetRandomTeleportMarker(apMarker);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D6FD0 XB1.2.1 ? PC1.2 0x004D6FE0 PC1.1 0x004CD5E0 PC1.0 0x004CD7A0 XB1.0 ?.
bool TESObjectREFR::GetVisibleDistant()
{
    UInt32 f = GetFormFlags();
    f >>= 0xF;
    UInt8 result = (UInt8)f;
    result &= 1;
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7000 XB1.2.1 ? PC1.2 0x004EF860 PC1.1 0x004CD620 PC1.0 0x004E54F0 XB1.0 ?.
bool TESObjectREFR::HasTemp3D()
{
    if (GetFormFlags() & 0x80000)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D7010 XB1.2.1 ? PC1.2 0x004D7010 PC1.1 0x004CD630 PC1.0 0x004CD7E0 XB1.0 ?.
void TESObjectREFR::SetHasTemp3D(bool abVal)
{
    UInt32 f = GetFormFlags();
    if (abVal)
        f |= 0x80000;
    else
        f &= ~0x80000;
    this->SetFormFlags(f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7240 XB1.2.1 ? PC1.2 0x004D7230 PC1.1 0x004CD860 PC1.0 0x004CDA10 XB1.0 ?.
Script* TESObjectREFR::GetScriptPointer()
{
    return m_Extra.GetScript();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7250 XB1.2.1 ? PC1.2 0x004D7240 PC1.1 0x004CD870 PC1.0 0x004CDA20 XB1.0 ?.
ScriptLocals* TESObjectREFR::GetScriptVariables()
{
    return m_Extra.GetScriptLocals();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D72B0 XB1.2.1 ? PC1.2 0x004D72A0 PC1.1 0x004CD8D0 PC1.0 0x004CDA80 XB1.0 ?.
TESForm* TESObjectREFR::GetMyOwner()
{
    return m_Extra.GetOwner();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D74B0 XB1.2.1 0x82218E38 PC1.2 0x004D74A0 PC1.1 0x004CDAC0 PC1.0 0x004CDC70 XB1.0 ?.
bool TESObjectREFR::IsFurniture()
{
    if (data.pObjectReference && GetObjectReference()->GetFormType() == FURN_ID)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D7620 XB1.2.1 ? PC1.2 0x004D7610 PC1.1 0x004CDC00 PC1.0 0x004CDDB0 XB1.0 ?.
void TESObjectREFR::SetExtra(ExtraDataList* pextra)
{
    m_Extra.CopyList(pextra);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7730 XB1.2.1 0x82219630 PC1.2 0x004D7720 PC1.1 0x004CDD40 PC1.0 0x004CDEF0 XB1.0 ?.
MapMarkerData* TESObjectREFR::GetMapMarkerData()
{
    return m_Extra.GetMapMarkerData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7780 XB1.2.1 0x822197B0 PC1.2 0x004D7770 PC1.1 0x004CDD90 PC1.0 0x004CDF40 XB1.0 ?.
SInt32 TESObjectREFR::GetLockLevel()
{
    SInt32 iLevel = 0;
    REFR_LOCK* plock = m_Extra.GetLock();
    if (!plock)
    {
        DoorTeleportData* pTeleport = this->m_Extra.GetTeleport();
        if (pTeleport && pTeleport->GetLinkedDoor())
        {
            ExtraDataList* pList = pTeleport->GetLinkedDoor()->GetExtra();
            plock = pList->GetLock();
        }
    }
    if (plock)
        iLevel = plock->GetLevel();
    return iLevel;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7920 XB1.2.1 ? PC1.2 0x004D7910 PC1.1 0x004CDF20 PC1.0 0x004CE0D0 XB1.0 ?.
TESObjectREFR* TESObjectREFR::GetRandomTeleportMarker()
{
    return m_Extra.GetRandomTeleportMarker();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7930 XB1.2.1 ? PC1.2 0x004D7920 PC1.1 0x004CDF30 PC1.0 0x004CE0E0 XB1.0 ?.
TESObjectREFR* TESObjectREFR::GetTravelHorse()
{
    return m_Extra.GetTravelHorse();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D79A0 XB1.2.1 ? PC1.2 0x004D7990 PC1.1 0x004CDFA0 PC1.0 0x004CE150 XB1.0 ?.
BSSimpleList<TESObjectREFR*>* TESObjectREFR::GetEnableStateChildList()
{
    return m_Extra.GetEnableStateChildren();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D7A20 XB1.2.1 ? PC1.2 0x004D7A10 PC1.1 0x004CE010 PC1.0 0x004CE1C0 XB1.0 ?.
void TESObjectREFR::SetPackageStartLocation(TESWorldSpace* apWorld, TESObjectCELL* apIntCell, const NiPoint3& aPt, float afzrotation)
{
    m_Extra.SetPackageStartLocation(apWorld, apIntCell, aPt, afzrotation);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7AF0 XB1.2.1 0x8221AC70 PC1.2 0x004D7AE0 PC1.1 0x004CE0B0 PC1.0 0x004CE260 XB1.0 ?.
NiMatrix3 TESObjectREFR::GetOrientation()
{
    NiMatrix3 kResult = NiMatrix3::IDENTITY;
    NiMatrix3 tmp;
    if (!IsActor())
    {
        tmp.MakeXRotation(data.Angle.x);
        kResult = kResult * tmp;
        tmp.MakeYRotation(data.Angle.y);
        kResult = kResult * tmp;
    }
    tmp.MakeZRotation(data.Angle.z);
    kResult = kResult * tmp;
    TESNPC* pNPC = data.pObjectReference->GetFormType() == NPC__ID ? (TESNPC*)data.pObjectReference : 0;
    if (pNPC)
    {
        TESRace* race = pNPC->GetFormRace();
        if (race)
        {
            NiMatrix3 mod = NiMatrix3::ZERO;
            SInt32 sex = pNPC->GetSex();
            float fWeight = (sex >= 0 && sex < 2) ? race->GetData()->fWeight[sex] : 0.0f;
            mod.SetEntry(0, 0, fWeight);
            mod.SetEntry(1, 1, fWeight);
            float fHeight = (sex >= 0 && sex < 2) ? race->GetData()->fHeight[sex] : 0.0f;
            mod.SetEntry(2, 2, fHeight);
            kResult = kResult * mod;
        }
    }
    return kResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7FC0 XB1.2.1 ? PC1.2 0x004D7FB0 PC1.1 0x004CE3D0 PC1.0 0x004CE580 XB1.0 ?.
REFR_LIGHT* TESObjectREFR::GetLight()
{
    return m_Extra.GetLight();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7FD0 XB1.2.1 ? PC1.2 0x004D7FC0 PC1.1 0x004CE3E0 PC1.0 0x004CE590 XB1.0 ?.
REFR_LIGHT* TESObjectREFR::GetSpellEffectLight()
{
    return m_Extra.GetSpellEffectLight();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D8250 XB1.2.1 ? PC1.2 0x004D8240 PC1.1 0x004CE490 PC1.0 0x004CE640 XB1.0 ?.
UInt32 TESObjectREFR::GetActionFlag()
{
    return m_Extra.GetActionFlag();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D8260 XB1.2.1 0x8221EB60 PC1.2 0x004D8250 PC1.1 0x004CE4A0 PC1.0 0x004CE650 XB1.0 ?.
bool TESObjectREFR::GetAction(OBJECT_ACTION type)
{
    return m_Extra.GetAction(type);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D8350 XB1.2.1 0x8221ECB8 PC1.2 0x004D8340 PC1.1 0x004CE590 PC1.0 0x004CE740 XB1.0 ?.
void TESObjectREFR::SetActionRef(TESObjectREFR* apRefIn)
{
    m_Extra.SetActionRef(apRefIn);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D8360 XB1.2.1 ? PC1.2 0x004D8350 PC1.1 0x004CE5A0 PC1.0 0x004CE750 XB1.0 ?.
TESObjectREFR* TESObjectREFR::GetActionRef()
{
    return m_Extra.GetActionRef();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D87E0 XB1.2.1 0x822208C0 PC1.2 0x004D87D0 PC1.1 0x004CEA00 PC1.0 0x004CEBB0 XB1.0 ?.
void TESObjectREFR::RemoveItemType(ENUM_FORM_ID aeType, bool abStealing, SInt32 aiNumber)
{
    TESContainer* pCont = HasContainer();
    if (!pCont)
        return;
    InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, pCont);
    pinventory->RemoveItemByType(aeType, abStealing, aiNumber);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D8880 XB1.2.1 0x82220A20 PC1.2 0x004D8870 PC1.1 0x004CEAA0 PC1.0 0x004CEC50 XB1.0 ?.
bool TESObjectREFR::WearingObject(TESBoundObject* apObject)
{
    TESContainer* pCont = HasContainer();
    bool bflag = false;
    if (pCont)
    {
        InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, pCont);
        if (pinventory->WearingObject(apObject, false))
            bflag = true;
    }
    return bflag;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D88C0 XB1.2.1 0x82220A78 PC1.2 0x004D88B0 PC1.1 0x004CEAE0 PC1.0 0x004CEC90 XB1.0 ?.
bool TESObjectREFR::HasObjectId(UInt32 aId)
{
    TESContainer* pCont = HasContainer();
    bool bResult = false;
    if (pCont)
    {
        InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, pCont);
        bResult = pinventory->HasObjectId(aId);
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D89A0 XB1.2.1 0x82220BB8 PC1.2 0x004D89A0 PC1.1 0x004CEBC0 PC1.0 0x004CED70 XB1.0 ?.
void TESObjectREFR::SetAngleOnReference(NiPoint3 aPoint)
{
    data.Angle = aPoint;
    AddChange(CHANGE_REFR_MOVE);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D89D0 XB1.2.1 ? PC1.2 0x004D89D0 PC1.1 0x004CEBF0 PC1.0 0x004CEDA0 XB1.0 ?.
void TESObjectREFR::SetAngleOnReferenceX(float afx)
{
    data.Angle.x = afx;
    AddChange(CHANGE_REFR_MOVE);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D89F0 XB1.2.1 ? PC1.2 0x004D89F0 PC1.1 0x004CEC10 PC1.0 0x004CEDC0 XB1.0 ?.
void TESObjectREFR::SetAngleOnReferenceY(float afy)
{
    data.Angle.y = afy;
    AddChange(CHANGE_REFR_MOVE);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004D6F20 XB1.2.1 ? PC1.2 0x004D6F30 PC1.1 0x004CD520 PC1.0 0x004CD6E0 XB1.0 ?.
bool TESObjectREFR::GetRefIgnoreFriendlyHits()
{
    if (IsActor())
        return false;
    UInt32 f = iFormFlags;
    f >>= 0x14;
    UInt8 result = (UInt8)f;
    result &= 1;
    return result;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D8B90 XB1.2.1 0x82220DF8 PC1.2 0x004D8B90 PC1.1 0x004D2B90 PC1.0 0x004D2D60 XB1.0 ?.
bool TESObjectREFR::GetInterior()
{
    TESObjectCELL* pcell = pParentCell;
    if (pcell)
        return pcell->GetInterior();
    if (GetWorldSpace())
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D6670 XB1.2.1 0x82220E48 PC1.2 0x004D66E0 PC1.1 0x004CED00 PC1.0 0x004CEEB0 XB1.0 ?.
TESWorldSpace* TESObjectREFR::GetWorldSpace()
{
    TESWorldSpace* result = 0;
    TESObjectCELL* pcell = pParentCell;
    if (!pcell)
        pcell = GetSaveParentCell();
    if (pcell)
        result = pcell->GetWorldSpace();
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D8E60 XB1.2.1 0x822214B8 PC1.2 0x004D8E60 PC1.1 0x004CEFA0 PC1.0 0x004CF150 XB1.0 ?.
void TESObjectREFR::SetOblivionEntryPoint(TESObjectREFR* apGate)
{
    m_Extra.SetOblivionEntry(this, apGate);
    if (apGate)
        AddChange(0x4000);
    else
        RemoveChange(0x4000);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D9040 XB1.2.1 0x822226B0 PC1.2 0x004D9040 PC1.1 0x004CF1A0 PC1.0 0x004CF350 XB1.0 ?.
CPP_INLINE bool TESObjectREFR::HasQuestObject()
{
    bool bResult = false;
    TESContainer* pcont = HasContainer();
    if (pcont)
    {
        InventoryChanges* pchanges = InventoryChanges::GetInventoryChanges(this, pcont);
        bResult = pchanges->HasQuestObject();
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D90D0 XB1.2.1 0x82223600 PC1.2 0x004D90D0 PC1.1 0x004CF250 PC1.0 0x004CF400 XB1.0 ?.
void TESObjectREFR::SetLastFinishedSequence(const char* apSequenceName)
{
    if (!pSaveLoadGame->GetLoading() || !m_Extra.GetLastFinishedSequence())
        this->m_Extra.SetLastFinishedSequence(apSequenceName);
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D6DB0 XB1.2.1 0x82212950 PC1.2 0x004D6DC0 PC1.1 0x004CD380 PC1.0 0x004CD540 XB1.0 ?.
void TESObjectREFR::SetAltered(bool altered)
{
    UInt32 f = iFormFlags;
    f >>= 0xE;
    UInt8 wasAltered = (UInt8)f;
    wasAltered &= 1;
    if (!wasAltered && altered)
    {
        TESObjectCELL* pCell = GetSaveParentCell();
        if (pCell)
            pCell->SetAltered(true);
    }
    TESForm::SetAltered(altered);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D6E60 XB1.2.1 0x822166C0 PC1.2 0x004D6E70 PC1.1 0x004CD430 PC1.0 0x004CD5F0 XB1.0 ?.
bool TESObjectREFR::GetOriginalDoorOpenByDefaultState(UInt32 aiFlags)
{
    if (!aiFlags)
        aiFlags = pSaveLoadGame->GetChangeFlags(this, 0);
    if (aiFlags & 0x40000)
        return !m_Extra.GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
    return this->m_Extra.GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D6EA0 XB1.2.1 0x822169F0 PC1.2 0x004D6EB0 PC1.1 0x004CD470 PC1.0 0x004CD630 XB1.0 ?.
ENUM_FORM_ID TESObjectREFR::GetSavedFormType()
{
    UInt32 result = REFR_ID;
    if (GetObjectReference())
    {
        switch (GetObjectReference()->GetFormType())
        {
        case NPC__ID:
            result = ACHR_ID;
            break;
        case CREA_ID:
            result = ACRE_ID;
            break;
        }
    }
    return (ENUM_FORM_ID)result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D65E0 XB1.2.1 0x82216B08 PC1.2 0x004D6650 PC1.1 0x004CD4D0 PC1.0 0x004CD690 XB1.0 ?.
bool TESObjectREFR::GetDangerous()
{
    return GetObjectReference()->GetDangerous();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7190 XB1.2.1 0x82217098 PC1.2 0x004D7180 PC1.1 0x004CD7B0 PC1.0 0x004CD960 XB1.0 ?.
bool TESObjectREFR::RunScript()
{
    bool bInvalidateCellList = false;
    UInt32 f = iFormFlags;
    f >>= 5;
    UInt8 dead = (UInt8)f;
    if (dead & 1)
        return false;
    ENUM_FORM_ID type = GetObjectReference()->GetFormType();
    if (type == CONT_ID || (type > AMMO_ID && type <= CREA_ID))
    {
        TESContainer* container = HasContainer();
        if (container)
        {
            InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, container);
            if (pinventory && pinventory->RunScripts(this))
                bInvalidateCellList = true;
        }
    }
    ExtraDataList* pList = &m_Extra;
    Script* pScript = pList->GetScript();
    if (pScript)
    {
        ScriptLocals* pscriptlocals = pList->GetScriptLocals();
        if (pScript->Run(this, pscriptlocals, 0, 0))
            bInvalidateCellList = true;
        else if (pscriptlocals)
            AddChange(CHANGE_REFR_EXTRA_SCRIPT);
    }
    return bInvalidateCellList;
}

// Ownership global of the reference, its linked door or its cell.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DB7D0 XB1.2.1 0x822185A0 PC1.2 0x004DB7D0 PC1.1 0x004D1090 PC1.0 0x004D1290 XB1.0 ?.
TESGlobal* TESObjectREFR::GetOwnershipGlobal()
{
    ExtraDataList* pList = &m_Extra;
    TESGlobal* pGlobal = pList->GetGlobal();
    if (pGlobal)
        return pGlobal;
    DoorTeleportData* pTeleport = pList->GetTeleport();
    if (pTeleport && pTeleport->GetLinkedDoor())
    {
        pGlobal = pTeleport->GetLinkedDoor()->GetExtra()->GetGlobal();
        if (pGlobal)
            return pGlobal;
    }
    if (pParentCell)
        return this->pParentCell->GetOwnershipGlobal();
    return pGlobal;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D7260 XB1.2.1 0x822180C8 PC1.2 0x004D7250 PC1.1 0x004CD880 PC1.0 0x004CDA30 XB1.0 ?.
float TESObjectREFR::GetScale()
{
    float fscale = fRefScale;
    if (GetObjectReference() && GetObjectReference()->GetFormType() == CREA_ID)
    {
        TESCreature* pcrea = (TESCreature*)GetObjectReference();
        fscale = pcrea->GetBaseScale() * fscale;
    }
    return fscale;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D72C0 XB1.2.1 0x82218988 PC1.2 0x004D72B0 PC1.1 0x004CD8E0 PC1.0 0x004CDA90 XB1.0 ?.
bool TESObjectREFR::GetMarkerUsed(UInt32 aiMarkerIndex)
{
    bool result = false;
    if (GetObjectReference()->GetFormType() == FURN_ID)
    {
        ExtraUsedMarkers* pextra = (ExtraUsedMarkers*)m_Extra.GetExtraData(EXTRA_USEDMARKERS);
        if (pextra)
            result = pextra->GetMarkerUsed(aiMarkerIndex);
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DB9D0 XB1.2.1 ? PC1.2 0x004DB9D0 PC1.1 0x004D1280 PC1.0 0x004D1480 XB1.0 ?.
bool TESObjectREFR::GetMarkerAtIndex(SInt32 aiIndex, FurnitureMark& aOutMarker)
{
    bool bFound = false;
    if (GetObjectReference()->GetFormType() == FURN_ID && Get3D() && GetObjectReference())
    {
        BSFurnitureMarker* pmarkdata = BSFurnitureMarker::Find(Get3D());
        if (pmarkdata && pmarkdata->QNumMarks() > aiIndex)
        {
            aOutMarker = pmarkdata->aMarks.GetAt(aiIndex);
            NiPoint3 loc = aOutMarker.Position;
            bFound = true;
            NiMatrix3::TransformVertices(GetOrientation(), GetLocationOnReference(), 1, &loc, &aOutMarker.Position);
            float fHeading = (float)aOutMarker.sHeading / 1000.0f;
            fHeading = fHeading + data.Angle.z;
            aOutMarker.SetHeading(fHeading);
        }
    }
    return bFound;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7510 XB1.2.1 0x822192E0 PC1.2 0x004D7500 PC1.1 0x004CDB20 PC1.0 0x004CDCD0 XB1.0 ?.
char TESObjectREFR::GetUses()
{
    char result = -1;
    TESUsesForm* pUses = dynamic_cast<TESUsesForm*>((TESBoundObject*)GetObjectReference());
    if (pUses)
    {
        ExtraUses* pExtra = (ExtraUses*)m_Extra.GetExtraData(EXTRA_USES);
        if (pExtra)
            result = pExtra->cUses;
        else
            result = pUses->GetFormUses();
    }
    return result;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D6600 XB1.2.1 ? PC1.2 0x004D6670 PC1.1 0x004CDC10 PC1.0 0x004CDDC0 XB1.0 ?.
SInt32 TESObjectREFR::GetQuality()
{
    TESQualityForm* pqual = dynamic_cast<TESQualityForm*>(this);
    if (pqual)
        return TESQualityForm::GetFormQuality(GetObjectReference());
    return -1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D76D0 XB1.2.1 ? PC1.2 0x004D76C0 PC1.1 0x004CDCE0 PC1.0 0x004CDE90 XB1.0 ?.
void TESObjectREFR::RemoveTeleport()
{
    m_Extra.RemoveTeleportPtr();
    RemoveChange(CHANGE_DOOR_EXTRA_TELEPORT);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D7740 XB1.2.1 0x82219700 PC1.2 0x004D7730 PC1.1 0x004CDD50 PC1.0 0x004CDF00 XB1.0 ?.
REFR_LOCK* TESObjectREFR::GetLock()
{
    REFR_LOCK* plock = GetMyLock();
    if (!plock)
    {
        DoorTeleportData* pTel = m_Extra.GetTeleport();
        if (pTel && pTel->GetLinkedDoor())
            plock = pTel->GetLinkedDoor()->GetExtra()->GetLock();
    }
    return plock;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D77D0 XB1.2.1 0x82219800 PC1.2 0x004D77C0 PC1.1 0x004CDDE0 PC1.0 0x004CDF90 XB1.0 ?.
ExtraLock* TESObjectREFR::GetExtraLock()
{
    ExtraLock* plock = (ExtraLock*)GetExtraData(EXTRA_LOCK);
    if (!plock)
    {
        DoorTeleportData* pTel = m_Extra.GetTeleport();
        if (pTel && pTel->GetLinkedDoor())
            plock = pTel->GetLinkedDoor()->GetExtraLock();
    }
    return plock;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DBE40 XB1.2.1 0x82219700 PC1.2 0x004DBE40 PC1.1 0x004D16B0 PC1.0 0x004D18B0 XB1.0 ?.
void TESObjectREFR::Lock()
{
    ExtraDataList* pList = &m_Extra;
    ExtraLock* plock = (ExtraLock*)pList->GetExtraData(EXTRA_LOCK);
    if (!plock)
    {
        DoorTeleportData* pTeleport = pList->GetTeleport();
        if (!pTeleport || !pTeleport->GetLinkedDoor())
            return;
        plock = pTeleport->GetLinkedDoor()->GetExtraLock();
        if (!plock)
            return;
    }
    plock->LockDoor();
    AddLockChange();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DBEA0 XB1.2.1 0x82219880 PC1.2 0x004DBEA0 PC1.1 0x004D1710 PC1.0 0x004D1910 XB1.0 ?.
void TESObjectREFR::UnLock()
{
    ExtraDataList* pList = &m_Extra;
    ExtraLock* plock = (ExtraLock*)pList->GetExtraData(EXTRA_LOCK);
    if (!plock)
    {
        DoorTeleportData* pTeleport = pList->GetTeleport();
        if (!pTeleport || !pTeleport->GetLinkedDoor())
            return;
        plock = pTeleport->GetLinkedDoor()->GetExtraLock();
        if (!plock)
            return;
    }
    plock->UnLockDoor();
    AddLockChange();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D7880 XB1.2.1 ? PC1.2 0x004D7870 PC1.1 0x004CDE90 PC1.0 0x004CE040 XB1.0 ?.
void TESObjectREFR::SetSeed(UInt32 aiSeed)
{
    ExtraDataList* pList = &m_Extra;
    if (pList && GetObjectReference()->GetFormType() == TREE_ID)
    {
        TESObjectTREE* ptree = (TESObjectTREE*)GetObjectReference();
        if (ptree)
        {
            UInt8 iindex = ptree->GetIndexForSeed(aiSeed);
            pList->SetSeedIndex(iindex);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D78E0 XB1.2.1 ? PC1.2 0x004D78D0 PC1.1 0x004CDEE0 PC1.0 0x004CE090 XB1.0 ?.
TESObjectREFR* TESObjectREFR::GetXTarget()
{
    if (GetObjectReference() == pXMarker || GetObjectReference() == pXMarkerHeading)
        return m_Extra.GetXTarget();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DC070 XB1.2.1 0x82219EA0 PC1.2 0x004DC070 PC1.1 0x004D18D0 PC1.0 0x004D1AD0 XB1.0 ?.
bool TESObjectREFR::GetRespawn()
{
    bool result = false;
    if (!GetLeveledCreature())
    {
        switch (GetObjectReference()->GetFormType())
        {
        case CONT_ID:
        {
            TESObjectCONT* pcont = (TESObjectCONT*)GetObjectReference();
            if (pcont)
                result = pcont->GetRespawn();
            break;
        }
        case NPC__ID:
        case CREA_ID:
        {
            TESActorBase* pactorbase = (TESActorBase*)GetObjectReference();
            if (pactorbase)
                result = pactorbase->GetRespawn();
            break;
        }
        }
    }
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7A50 XB1.2.1 0x82219F68 PC1.2 0x004D7A40 PC1.1 0x004CE020 PC1.0 0x004CE1D0 XB1.0 ?.
CPP_INLINE bool TESObjectREFR::GetLeveledCreature()
{
    bool result = false;
    if (GetObjectReference())
    {
        SInt32 type = GetObjectReference()->GetFormType();
        if (type >= 0x23 && type <= 0x25)
            result = m_Extra.GetCanNotWear();
    }
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7470 XB1.2.1 0x82218CD0 PC1.2 0x004D7460 PC1.1 0x004CDA80 PC1.0 0x004CDC30 XB1.0 ?.
void TESObjectREFR::FreeUpAllMarkers()
{
    if (GetObjectReference()->GetFormType() == FURN_ID && GetObjectReference())
    {
        for (UInt32 i = 0; i < 0x1E; ++i)
            SetMarkerUsed(i, 0);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D7A90 XB1.2.1 0x8221A008 PC1.2 0x004D7A80 PC1.1 0x004CE060 PC1.0 0x004CE210 XB1.0 ?.
void TESObjectREFR::SetLeveledCreature(bool abVal)
{
    SInt32 type = GetObjectReference()->GetFormType();
    switch (type)
    {
    case NPC__ID:
    case CREA_ID:
    case LVLC_ID:
        if (abVal)
            AddChange(CHANGE_REFR_EXTRA_LEVELED_CREATURE);
        else
            RemoveChange(CHANGE_REFR_EXTRA_LEVELED_CREATURE);
        m_Extra.SetLeveledCreature(abVal);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DCE60 XB1.2.1 0x8221DD18 PC1.2 0x004DCE60 PC1.1 0x004D1D10 PC1.0 0x004D1F10 XB1.0 ?.
void TESObjectREFR::AttachRing(TESObjectCLOT* apRing, bool abLeft)
{
    if (!m_spData3D)
        return;
    BipedAnim* pbiped = GetBiped();
    SInt32 icount = 1;
    if (this == pPlayer)
        icount = 2;
    do
    {
        if (this == pPlayer && icount == 1)
        {
            pbiped = (BipedAnim*)pPlayer->GetBiped(pPlayer->Is3rdPerson());
        }
        if (pbiped)
            pbiped->AttachBipedRing(apRing, abLeft);
        else
            Warning("Creatures are not allowed to wear rings.");
    } while (--icount);
    if (IsActor())
    {
        ((Actor*)this)->InitLightingPropertyPtr(m_spData3D);
        ((Actor*)this)->UpdateAlpha();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DCF10 XB1.2.1 0x8221DDF8 PC1.2 0x004DCF10 PC1.1 0x004D1DC0 PC1.0 0x004D1FC0 XB1.0 ?.
void TESObjectREFR::RemoveRing(bool abLeft)
{
    if (!m_spData3D)
        return;
    BipedAnim* pbiped = GetBiped();
    if (this == pPlayer)
    {
        if (pbiped)
            pbiped->RemoveBipedRing(abLeft);
        pbiped = (BipedAnim*)pPlayer->GetBiped(pPlayer->Is3rdPerson());
    }
    if (pbiped)
        pbiped->RemoveBipedRing(abLeft);
    if (IsActor())
        ((Actor*)this)->InitLightingPropertyPtr(m_spData3D);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DCF90 XB1.2.1 0x8221DEF0 PC1.2 0x004DCF90 PC1.1 0x004D1E40 PC1.0 0x004D2040 XB1.0 ?.
void TESObjectREFR::AttachAmulet(TESObjectCLOT* apAmulet)
{
    if (!m_spData3D)
        return;
    BipedAnim* pbiped = GetBiped();
    if (this == pPlayer)
        pbiped = (BipedAnim*)pPlayer->GetBiped(false);
    if (pbiped)
        pbiped->AttachBipedAmulet(apAmulet);
    else
        Warning("Creatures are not allowed to wear amulets.");
    if (IsActor())
        ((Actor*)this)->InitLightingPropertyPtr(m_spData3D);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DD000 XB1.2.1 0x8221DF90 PC1.2 0x004DD000 PC1.1 0x004D1EA0 PC1.0 0x004D20A0 XB1.0 ?.
void TESObjectREFR::RemoveAmulet()
{
    if (!m_spData3D)
        return;
    BipedAnim* pbiped = GetBiped();
    if (this == pPlayer)
    {
        if (pbiped)
            pbiped->RemoveBipedAmulet();
        pbiped = (BipedAnim*)pPlayer->GetBiped(pPlayer->Is3rdPerson());
    }
    if (pbiped)
        pbiped->RemoveBipedAmulet();
    if (IsActor())
        ((Actor*)this)->InitLightingPropertyPtr(m_spData3D);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D7D80 XB1.2.1 0x8221E068 PC1.2 0x004D7D70 PC1.1 0x004D1F10 PC1.0 0x004D2110 XB1.0 ?.
void TESObjectREFR::MarkAsPickedUp()
{
    TESObjectREFR* pdropper = m_Extra.GetItemDropper();
    if (pdropper)
        pdropper->m_Extra.RemoveDroppedItem(this);
    SetDelete(true);
    SetAltered(true);
    Set3D(0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D7E30 XB1.2.1 ? PC1.2 0x004D7E20 PC1.1 0x004CE360 PC1.0 0x004CE510 XB1.0 ?.
float TESObjectREFR::GetDistanceFromPoint(const NiPoint3& aPt)
{
    NiPoint3 dist = aPt - data.Location;
    return dist.Length();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7F40 XB1.2.1 0x8221E488 PC1.2 0x004D7F30 PC1.1 0x004D20C0 PC1.0 0x004D22C0 XB1.0 ?.
bool TESObjectREFR::IsInOblivion()
{
    bool result = false;
    if (pParentCell)
        result = this->pParentCell->GetOblivion();
    else
    {
        TESObjectCELL* cell = GetSaveParentCell();
        if (cell)
        {
            TESWorldSpace* world = cell->GetWorldSpace();
            if (world)
                result = world->GetOblivion();
        }
    }
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7F80 XB1.2.1 0x8221E558 PC1.2 0x004D7F70 PC1.1 0x004CE390 PC1.0 0x004CE540 XB1.0 ?.
bool TESObjectREFR::IsNPC()
{
    if (IsActor() && GetObjectReference() && GetObjectReference()->GetFormType() == NPC__ID)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D82E0 XB1.2.1 0x8221EC38 PC1.2 0x004D82D0 PC1.1 0x004CE520 PC1.0 0x004CE6D0 XB1.0 ?.
void TESObjectREFR::SetAction(OBJECT_ACTION type)
{
    if (type == OBJECT_ACTION_OPEN_DOOR)
    {
        if (GetOriginalDoorOpenByDefaultState(0))
            AddChange(CHANGE_DOOR_OPEN_STATE);
        else
            RemoveChange(CHANGE_DOOR_OPEN_STATE);
    }
    m_Extra.ClearAction(type);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D8270 XB1.2.1 0x8221EBB8 PC1.2 0x004D8260 PC1.1 0x004CE4B0 PC1.0 0x004CE660 XB1.0 ?.
void TESObjectREFR::ClearAction(OBJECT_ACTION type)
{
    if (type == OBJECT_ACTION_OPEN_DOOR)
    {
        if (GetOriginalDoorOpenByDefaultState(0))
            RemoveChange(CHANGE_DOOR_OPEN_STATE);
        else
            AddChange(CHANGE_DOOR_OPEN_STATE);
    }
    m_Extra.SetAction(type);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D86D0 XB1.2.1 0x82220670 PC1.2 0x004D86C0 PC1.1 0x004CE8F0 PC1.0 0x004CEAA0 XB1.0 ?.
bool TESObjectREFR::AddWornItem(TESBoundObject* apObject, SInt32 aiNumber, ExtraDataList* apExtra, bool abForceEquip)
{
    bool result = false;
    TESContainer* pCont = HasContainer();
    if (pCont)
    {
        InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, pCont);
        Script::SetActionFlag(this, apExtra, 1);
        pinventory->AddWorn(apObject, aiNumber, (Actor*)this, apExtra, 0, 0);
        result = true;
    }
    return result;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D8720 XB1.2.1 0x822207A0 PC1.2 0x004D8710 PC1.1 0x004CE940 PC1.0 0x004CEAF0 XB1.0 ?.
void TESObjectREFR::AddBoundObjectItem(TESBoundObject* apObject, ExtraDataList* apExtra, SInt32 aiNumber)
{
    TESContainer* pCont = HasContainer();
    if (!pCont)
        return;
    Script::SetActionFlag(this, apExtra, 1);
    InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, pCont);
    pinventory->AddItem((TESBoundObject*)apObject, apExtra, aiNumber);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D8810 XB1.2.1 0x82220988 PC1.2 0x004D8800 PC1.1 0x004CEA30 PC1.0 0x004CEBE0 XB1.0 ?.
bool TESObjectREFR::RemoveWornItem(TESBoundObject* apObject, SInt32 aiNumber, ExtraDataList* apExtra)
{
    TESContainer* pCont = HasContainer();
    bool abflag = true;
    if (pCont)
    {
        InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, pCont);
        if (!pSaveLoadGame->GetLoading())
            Script::SetActionFlag(this, apExtra, 8);
        pinventory->RemoveWorn(abflag, (TESBoundObject*)apObject, aiNumber, (Actor*)this, (ExtraDataList*)apExtra, 0, 0);
    }
    return abflag;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D8950 XB1.2.1 0x82220B48 PC1.2 0x004D8940 PC1.1 0x004CEB70 PC1.0 0x004CED20 XB1.0 ?.
SInt32 TESObjectREFR::GetInventoryCount(bool abBarter)
{
    TESContainer* pCont = HasContainer();
    SInt32 iCount = -1;
    if (pCont)
    {
        InventoryChanges* pinventory;
        if (abBarter)
            pinventory = pDataHandler->GetBarterContainer();
        else
            pinventory = InventoryChanges::GetInventoryChanges(this, pCont);
        iCount = pinventory->GetCount();
    }
    return iCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7940 XB1.2.1 ? PC1.2 0x004D7930 PC1.1 0x004CDF40 PC1.0 0x004CE0F0 XB1.0 ?.
void TESObjectREFR::SetTravelHorse(TESObjectREFR* apRef)
{
    if (apRef)
    {
        if (!apRef->data.pObjectReference)
            return;
        if (apRef->GetObjectReference()->GetFormType() != CREA_ID)
            return;
        TESCreature* pCreature = (TESCreature*)apRef->GetObjectReference();
        if (!pCreature || pCreature->Data.eType != 4)
            return;
    }
    m_Extra.SetTravelHorse(apRef);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D8AA0 XB1.2.1 0x82220C68 PC1.2 0x004D8AA0 PC1.1 0x004CECC0 PC1.0 0x004CEE70 XB1.0 ?.
void TESObjectREFR::SetParentCell(TESObjectCELL* apCell)
{
    if (apCell && pParentCell != apCell)
        AddChange(CHANGE_REFR_MOVE);
    this->pParentCell = apCell;
    if (IsActor())
    {
        if (((MobileObject*)this)->GetCurrentAIProcess())
            ((MobileObject*)this)->GetCurrentAIProcess()->MoveAttachedArrowsToParentCell((Actor*)this);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D8F20 XB1.2.1 0x82221E00 PC1.2 0x004D8F20 PC1.1 0x004CF0A0 PC1.0 0x004CF250 XB1.0 ?.
bool TESObjectREFR::CheckAndAddHavokChangeFlag(NiAVObject* apRoot)
{
    bool result = false;
    if (apRoot && GetObjectReference() && GetObjectReference()->GetFormType() != DOOR_ID)
    {
        if (BSXFlags::GetFlags(apRoot, BSXFlags::COMPLEX))
            result = true;
        if (GetObjectReference()->GetFormType() == STAT_ID ? TESHavokUtilities::CheckForDynamicRigidBody(apRoot) : result)
        {
            ForceChange(8);
            return true;
        }
        return false;
    }
    return result;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DE880 XB1.2.1 0x822233A8 PC1.2 0x004DE880 PC1.1 0x004D35F0 PC1.0 0x004D37C0 XB1.0 ?.
bool TESObjectREFR::IsOwnerEvil(TESForm* apOwner)
{
    bool bretval = false;
    TESForm* pownership = apOwner;
    if (!pownership)
        pownership = GetOwner();
    if (pownership)
    {
        if (pownership->GetFormType() == FACT_ID)
        {
            if (((TESFaction*)pownership)->GetEvil())
                bretval = true;
        }
        else if (pownership->GetFormType() == NPC__ID)
        {
            if (((TESActorBaseData*)(TESNPC*)pownership)->IsInEvilFactionsOnly())
                bretval = true;
        }
    }
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D66E0 XB1.2.1 0x822234F8 PC1.2 0x004D6750 PC1.1 0x004CF1D0 PC1.0 0x004CF380 XB1.0 ?.
void TESObjectREFR::MoveHavok(bool abForceRec)
{
    bhkNiCollisionObject::ResetSim(Get3D(), abForceRec);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C8D00 XB1.2.1 0x8211B490 PC1.2 0x006D06F0 PC1.1 0x00405380 PC1.0 0x004055E0 XB1.0 ?.
const NiPoint3& TESObjectREFR::GetLocationOnReference()
{
    return data.Location;
}

// Table of shadow scene nodes by index.



// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D6BF0 XB1.2.1 0x822110D8 PC1.2 0x004D6C00 PC1.1 0x004CF620 PC1.0 0x004CF820 XB1.0 ?.
void TESObjectREFR::InitializeData()
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    TESBoundObject* pObjectReference = data.pObjectReference;
    memset(&data, 0, sizeof(data));
    data.pObjectReference = pObjectReference;
#endif
    fRefScale = 1.0f;
    if (!pSaveLoadGame || !((pSaveLoadGame->m_iSaveLoadStates & 4) ? true : false))
    {
        if (m_spData3D.m_pObject)
        {
            m_spData3D->DecRefCount();
            m_spData3D.m_pObject = 0;
        }
    }
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D6DF0 XB1.2.1 0x822129E0 PC1.2 0x004D6E00 PC1.1 0x004CD3C0 PC1.0 0x004CD580 XB1.0 ?.
const char* TESObjectREFR::GetFormEditorID()
{
    if (GetFormEditorIDLength())
        return "";
    if (data.pObjectReference && !pDataHandler->GetClearingData())
        return data.pObjectReference->GetFormEditorID();
    return "";
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D65D0 XB1.2.1 ? PC1.2 0x004D6640 PC1.1 0x004CD4B0 PC1.0 0x004CD670 XB1.0 ?.
void TESObjectREFR::SetDelete(bool abDeleted)
{
    TESForm::SetDelete(abDeleted);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DB360 XB1.2.1 0x82216A88 PC1.2 0x004DB360 PC1.1 0x004D0C90 PC1.0 0x004D0E90 XB1.0 ?.
void TESObjectREFR::SetCastShadows(bool abVal)
{
    UInt32 newFlags = GetFormFlags();
    if (abVal)
        newFlags |= 0x200;
    else
        newFlags &= ~0x200;
    REFR_LIGHT* plight = m_Extra.GetLight();
    if (plight)
    {
        if (!abVal)
            BSShaderManager::ClearAllShaderPassStages();
        BSShaderManager::GetShadowSceneNode(0)->SetLightCastShadows(plight->spLight, abVal);
    }
    this->SetFormFlags(newFlags);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E0E20 XB1.2.1 ? PC1.2 0x004E0E20 PC1.1 0x004D59B0 PC1.0 0x004D5B80 XB1.0 ?.
bool TESObjectREFR::GetClosestFreeSitMarker(const NiPoint3& aLocation, FurnitureMark& aOutMarker, UInt32& aiOutMarkerIndex)
{
    return GetClosestFreeMarker(aLocation, 1, 0, aOutMarker, aiOutMarkerIndex);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D7570 XB1.2.1 0x82219370 PC1.2 0x004D7560 PC1.1 0x004CDB70 PC1.0 0x004CDD20 XB1.0 ?.
float TESObjectREFR::GetHealth()
{
    float fVal = -1.0f;
    if (IsActor())
    {
        fVal = (float)((Actor*)this)->GetActorValue(ActorValue::HEALTH);
    }
    else
    {
        TESHealthForm* pHealth = dynamic_cast<TESHealthForm*>((TESBoundObject*)GetObjectReference());
        if (pHealth)
        {
            ExtraHealth* pExtra = (ExtraHealth*)m_Extra.GetExtraData(EXTRA_HEALTH);
            if (pExtra)
                fVal = pExtra->fHealth;
            else
                fVal = (float)pHealth->GetFormHealth();
        }
    }
    return fVal;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DBDF0 XB1.2.1 0x82219678 PC1.2 0x004DBDF0 PC1.1 0x004D1660 PC1.0 0x004D1860 XB1.0 ?.
REFR_LOCK* TESObjectREFR::AddLock()
{
    REFR_LOCK* pLock = GetMyLock();
    if (!pLock)
    {
        pLock = new REFR_LOCK;
        m_Extra.SetLockPtr(pLock);
    }
    return pLock;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DC8F0 XB1.2.1 0x8221CDD8 PC1.2 0x004DC8F0 PC1.1 0x004D5E50 PC1.0 0x004D6010 XB1.0 ?.
void TESObjectREFR::RemoveShield(bool bcheckshieldtorch)
{
    if (!m_spData3D)
        return;
    BipedAnim* pbiped = GetBiped();
    if (this == pPlayer)
    {
        if (pbiped)
            pbiped->RemoveBipedShield();
        bool bThird = pPlayer->Is3rdPerson();
        pbiped = (BipedAnim*)pPlayer->GetBiped(bThird);
    }
    Actor* pactor = 0;
    if (IsActor())
    {
        pactor = (Actor*)this;
        BaseProcess* pprocess = pactor->GetCurrentAIProcess();
        if (pprocess && pprocess->GetAnimAction() == ANIM_ACTION_BLOCK)
        {
            Animation* panim = GetAnimation();
            if (panim)
                panim->ClearGroup(AGS_LEFT_ARM, 0.0f);
            pactor->SetAnimAction(ANIM_ACTION_NONE, 0);
        }
    }
    if (pbiped)
        pbiped->RemoveBipedShield();
    else
    {
        NiAVObject* pobj = (NiAVObject*)BSUtilities::GetObjectByName(Get3D(), bipedBoneName[7]);
        NiNode* pnode = pobj ? pobj->IsNode() : 0;
        bool bhas3D;
        if (pnode && pnode->GetChildCount() != 0)
            bhas3D = true;
        else
            bhas3D = false;
        BSShaderManager::GetShadowSceneNode(0)->RemoveObject((NiNode*)pobj);
        if (pnode && bhas3D)
            pnode->m_kChildren.RemoveAll();
        InventoryChanges* pinventoryChanges = m_Extra.GetContainerChanges();
        if (pinventoryChanges)
        {
            ItemChange* pitem = pinventoryChanges->GetWornItem(BO_SHIELD, false);
            if (pitem)
            {
                TESBoundObject* pForm = (TESBoundObject*)pitem->GetContainerObject();
                TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>(pForm);
                if (pbipedModel && bhas3D)
                {
                    const char* pPath = pbipedModel->GetBipedModel(SEX_MALE);
                    pModelLoader->ReleaseFile(pPath);
                }
                delete pitem;
            }
        }
    }
    if (pactor)
    {
        if (bcheckshieldtorch)
            pactor->CheckShieldTorch(0, 0);
        pactor->InitLightingPropertyPtr(m_spData3D);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DCCF0 XB1.2.1 0x8221DB18 PC1.2 0x004DCCF0 PC1.1 0x004D6230 PC1.0 0x004D63F0 XB1.0 ?.
void TESObjectREFR::RemoveAmmo()
{
    if (!m_spData3D)
        return;
    BipedAnim* pbiped = GetBiped();
    if (this == pPlayer)
    {
        if (pbiped)
            pbiped->RemoveBipedAmmo();
        bool bThird = pPlayer->Is3rdPerson();
        pbiped = (BipedAnim*)pPlayer->GetBiped(bThird);
    }
    if (pbiped)
        pbiped->RemoveBipedAmmo();
    else
    {
        NiAVObject* pobj = (NiAVObject*)BSUtilities::GetObjectByName(Get3D(), bipedBoneName[6]);
        NiNode* pnode = pobj ? pobj->IsNode() : 0;
        bool bhas3D;
        if (pnode && pnode->GetChildCount() != 0)
            bhas3D = true;
        else
            bhas3D = false;
        InventoryChanges* pinventoryChanges = m_Extra.GetContainerChanges();
        if (pinventoryChanges)
        {
            ItemChange* pitem = pinventoryChanges->GetWornItem(BO_QUIVER, false);
            if (pitem)
            {
                TESBoundObject* pForm = (TESBoundObject*)pitem->GetContainerObject();
                TESModel* pmodel = dynamic_cast<TESModel*>(pForm);
                if (pmodel && bhas3D)
                {
                    const char* pPath = pmodel->GetModel();
                    pModelLoader->ReleaseFile(pPath);
                }
                delete pitem;
            }
        }
        BSShaderManager::GetShadowSceneNode(0)->RemoveObject((NiNode*)pobj);
        if (pnode && bhas3D)
            pnode->m_kChildren.RemoveAll();
    }
    if (IsActor())
        ((Actor*)this)->InitLightingPropertyPtr(m_spData3D);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D7DD0 XB1.2.1 0x8221E138 PC1.2 0x004D7DC0 PC1.1 0x004CE300 PC1.0 0x004CE4B0 XB1.0 ?.
bool TESObjectREFR::IsDead(bool bNotEssential)
{
    bool bretval = false;
    if (IsActor() && GetFormID() != 7)
    {
        float fhealth = (float)TESHealthForm::GetFormHealth(GetObjectReference());
        if (fhealth <= 0.0f)
            bretval = true;
    }
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D8050 XB1.2.1 0x8221E6F0 PC1.2 0x004D8040 PC1.1 0x004CE3F0 PC1.0 0x004CE5A0 XB1.0 ?.
void TESObjectREFR::UpdateRefLight()
{
    REFR_LIGHT* plightdata = m_Extra.GetLight();
    TESObjectLIGH* plight = 0;
    if (GetObjectReference()->GetFormType() == LIGH_ID)
        plight = (TESObjectLIGH*)GetObjectReference();
    if (plightdata && plight)
        plight->Update(plightdata, 0);
    REFR_LIGHT* pEffectLight = this->m_Extra.GetSpellEffectLight();
    if (pEffectLight && plight)
        plight->Update(pEffectLight, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D80C0 XB1.2.1 0x8221E7C0 PC1.2 0x004D80B0 PC1.1 0x004D2170 PC1.0 0x004D2370 XB1.0 ?.
void TESObjectREFR::AddLight(bool abMagic)
{
    UInt32 f = iFormFlags;
    UInt32 f2 = f;
    f2 >>= 5;
    UInt8 b5 = (UInt8)f2;
    if (b5 & 1)
        return;
    f >>= 11;
    UInt8 b11 = (UInt8)f;
    if (b11 & 1)
        return;
    REFR_LIGHT* lightPtr;
    if (abMagic)
        lightPtr = m_Extra.GetSpellEffectLight();
    else
        lightPtr = this->m_Extra.GetLight();
    if (!lightPtr)
        return;
    if (!lightPtr->spLight)
        return;
    NiLight* pLight = (NiLight*)lightPtr->spLight;
    ShadowSceneLight* pSceneLight = (ShadowSceneLight*)BSShaderManager::GetShadowSceneNode(0)->AddLight(pLight, 0);
    TESObjectLIGH* pBase = (TESObjectLIGH*)GetObjectReference();
    if (pBase)
    {
        pSceneLight->SetCastShadow(0);
        pSceneLight->bShadowSpotlight = 0;
        pSceneLight->fSpotlightFalloff = pBase->GetData()->fFallOffExponent;
        pSceneLight->fSpotlightFOV = pBase->GetData()->fFOV;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D8150 XB1.2.1 0x8221E8A0 PC1.2 0x004D8140 PC1.1 0x004D2200 PC1.0 0x004D2400 XB1.0 ?.
CPP_INLINE void TESObjectREFR::RemoveLight(bool abMagic)
{
    REFR_LIGHT* lightPtr;
    if (abMagic)
        lightPtr = m_Extra.GetSpellEffectLight();
    else
        lightPtr = this->m_Extra.GetLight();
    if (lightPtr && lightPtr->spLight)
        BSShaderManager::GetShadowSceneNode(0)->RemoveLight(lightPtr->spLight);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D8190 XB1.2.1 0x8221E908 PC1.2 0x004D8180 PC1.1 0x004D2240 PC1.0 0x004D2440 XB1.0 ?.
CPP_INLINE void TESObjectREFR::KillLight(bool abMagic)
{
    REFR_LIGHT* lightPtr;
    if (abMagic)
        lightPtr = m_Extra.GetSpellEffectLight();
    else
        lightPtr = this->m_Extra.GetLight();
    if (lightPtr)
    {
        if (lightPtr->spLight)
        {
            BSShaderManager::GetShadowSceneNode(0)->RemoveLight(lightPtr->spLight);
            lightPtr->spLight = (NiPointLight*)0;
        }
        if (abMagic)
            m_Extra.RemoveSpellEffectLightPtr();
        else
            m_Extra.RemoveLightPtr();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D8210 XB1.2.1 0x8221E9A8 PC1.2 0x004D8200 PC1.1 0x004CE450 PC1.0 0x004CE600 XB1.0 ?.
NiPoint3 TESObjectREFR::GetStartingAngle()
{
    return m_Extra.GetStartingAngle(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D8230 XB1.2.1 0x8221EA08 PC1.2 0x004D8220 PC1.1 0x004CE470 PC1.0 0x004CE620 XB1.0 ?.
NiPoint3 TESObjectREFR::GetStartingLocation()
{
    return m_Extra.GetStartingLocation(this);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DD1A0 XB1.2.1 0x8221EA68 PC1.2 0x004DD1A0 PC1.1 0x004D22C0 PC1.0 0x004D24C0 XB1.0 ?.
void TESObjectREFR::SetStartingPosition(NiPoint3 aposition)
{
    if (aposition != NiPoint3::ZERO)
        m_Extra.SetStartingLocation(this, aposition);
    else
        this->m_Extra.SetStartingLocation(this, GetLocationOnReference());
    NiPoint3 rot = data.Angle;
    m_Extra.SetStartingAngle(this, rot);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D8370 XB1.2.1 0x8221ED48 PC1.2 0x004D8360 PC1.1 0x004CE5B0 PC1.0 0x004CE760 XB1.0 ?.
Animation* TESObjectREFR::GetAnimation()
{
    SInt32 uiType = GetFormType();
    switch (uiType)
    {
    case 0x32:
    case 0x33:
    {
        if (((Actor*)this)->GetCurrentAIProcess())
        {
            switch (((Actor*)this)->GetCurrentAIProcess()->GetProcessLevel())
            {
            case PROCESS_TYPE_HIGH:
            case PROCESS_TYPE_MIDDLE_HIGH:
                return ((MiddleHighProcess*)((Actor*)this)->GetCurrentAIProcess())->GetAnimation();
            }
        }
    }
    }
    return m_Extra.GetAnimation();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D83B0 XB1.2.1 0x8221EDF0 PC1.2 0x004D83A0 PC1.1 0x004CE5F0 PC1.0 0x004CE7A0 XB1.0 ?.
Animation* TESObjectREFR::SetAnimation(Animation* apAnim)
{
    if (IsMobileObject())
    {
        if (apAnim)
            ForceChange(0x2000000);
        else
            RemoveChange(CHANGE_REFR_ANIMATION);
        if (((MobileObject*)this)->GetCurrentAIProcess())
        {
            SInt32 iLevel = ((MobileObject*)this)->GetCurrentAIProcess()->GetProcessLevel();
            if (iLevel >= PROCESS_TYPE_HIGH && iLevel <= PROCESS_TYPE_MIDDLE_HIGH && ((MobileObject*)this)->GetCurrentAIProcess())
            {
                MiddleHighProcess* pprocess = (MiddleHighProcess*)((MobileObject*)this)->GetCurrentAIProcess();
                pprocess->SetAnimation(apAnim);
                return apAnim;
            }
        }
    }
    Animation* panim = m_Extra.GetAnimation();
    if (panim != apAnim)
    {
        if (apAnim)
            this->m_Extra.SetAnimPtr(apAnim);
        else
            m_Extra.RemoveAnimPtr();
    }
    return apAnim;
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x004D8A60 XB1.2.1 ? PC1.2 0x004D8A60 PC1.1 0x004CEC80 PC1.0 0x004CEE30 XB1.0 ?.
void TESObjectREFR::SetLocationOnReferenceZ(float afZ)
{
    NiPoint3 loc = data.Location;
    loc.z = afZ;
    data.Location = loc;
    AddChange(CHANGE_REFR_MOVE);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D8760 XB1.2.1 0x82220800 PC1.2 0x004D8750 PC1.1 0x004CE980 PC1.0 0x004CEB30 XB1.0 ?.
TESObjectREFR* TESObjectREFR::RemoveItem(TESBoundObject* apObject, ExtraDataList* apExtra, SInt32 aiNumber, bool abStealing, bool abDropWorld, TESObjectREFR* apContainerObj, NiPoint3* apPoint, NiPoint3* apRotate, bool abDelete, bool abPreferStolen)
{
    TESObjectREFR* pdroppedref = 0;
    if (!apObject)
        return 0;
    TESContainer* pCont = HasContainer();
    if (pCont)
    {
        Script::SetActionFlag(this, apExtra, 4);
        InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, pCont);
        pdroppedref = pinventory->RemoveItem(this, apObject, abStealing, aiNumber, apExtra, abDropWorld, apContainerObj, apPoint, apRotate, abDelete, abPreferStolen);
#ifdef VIBLIVION_OBSE
        OBSEHooks::ItemDropped(this, pdroppedref);
#endif
    }
    return pdroppedref;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D8E40 XB1.2.1 ? PC1.2 0x004D8E40 PC1.1 0x004CEF80 PC1.0 0x004CF130 XB1.0 ?.
TESObjectREFR* TESObjectREFR::GetOblivionEntryGate()
{
    ExtraOblivionEntry* pextra = m_Extra.GetOblivionEntry();
    if (pextra)
        return pextra->pOblivionEntryGate;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D8D70 XB1.2.1 0x82221368 PC1.2 0x004D8D70 PC1.1 0x004CEED0 PC1.0 0x004CF080 XB1.0 ?.
ItemChange* TESObjectREFR::GetInventoryItem(TESBoundObject* apObject, UInt32 aId)
{
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    ItemChange* pResult = 0;
    if (pinventory)
        pResult = pinventory->GetInventoryItem(apObject, aId);
    return pResult;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004DBF30 XB1.2.1 ? PC1.2 0x004DBF30 PC1.1 0x004D17A0 PC1.0 0x004D19A0 XB1.0 ?.
void TESObjectREFR::SetMerchantContainer(TESObjectREFR* apRef)
{
    if (!apRef || apRef->GetRefPersists())
        m_Extra.SetMerchantContainer(apRef);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004DBF60 XB1.2.1 0x822199B0 PC1.2 0x004DBF60 PC1.1 0x004D17D0 PC1.0 0x004D19D0 XB1.0 ?.
void TESObjectREFR::SetEnableStateParent(TESObjectREFR* apParent)
{
    if (!apParent || apParent->GetRefPersists())
        m_Extra.SetEnableStateParent(apParent);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DDF90 XB1.2.1 0x82221748 PC1.2 0x004DDF90 PC1.1 0x004D2E80 PC1.0 0x004D3050 XB1.0 ?.
BSFaceGenNiNode* TESObjectREFR::GetFaceNodeBiped(NiNode* apHeadNode)
{
    if (!IsActor())
        return 0;
    if (!((Actor*)this)->GetActorType())
        return 0;
    return (BSFaceGenNiNode*)BSUtilities::GetObjectByName(m_spData3D, "BSFaceGenNiNodeBiped");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DDFD0 XB1.2.1 0x822217D0 PC1.2 0x004DDFD0 PC1.1 0x004D2EC0 PC1.0 0x004D3090 XB1.0 ?.
BSFaceGenNiNode* TESObjectREFR::GetFaceNodeSkinned(NiNode* apHeadNode)
{
    if (!IsActor())
        return 0;
    if (!((Actor*)this)->GetActorType())
        return 0;
    return (BSFaceGenNiNode*)BSUtilities::GetObjectByName(m_spData3D, "BSFaceGenNiNodeSkinned");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D66A0 XB1.2.1 0x82221858 PC1.2 0x004D6710 PC1.1 0x004CEFE0 PC1.0 0x004CF190 XB1.0 ?.
BSFaceGenNiNode* TESObjectREFR::GetFaceNode(NiNode* apHeadNode)
{
    return GetFaceNodeSkinned(apHeadNode);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D66B0 XB1.2.1 0x82221868 PC1.2 0x004D6720 PC1.1 0x004CEFF0 PC1.0 0x004CF1A0 XB1.0 ?.
BSFaceGenAnimationData* TESObjectREFR::GetFaceAnimationData(NiNode* apHeadNode)
{
    BSFaceGenNiNode* pfacenode = (BSFaceGenNiNode*)GetFaceNode(apHeadNode);
    if (pfacenode)
        return pfacenode->GetAnimationData();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D8EA0 XB1.2.1 0x822218C0 PC1.2 0x004D8EA0 PC1.1 0x004CF020 PC1.0 0x004CF1D0 XB1.0 ?.
bool TESObjectREFR::ClampToGround()
{
    bool result = false;
    TESObjectCELL* pcell = pParentCell;
    if (pcell)
    {
        NiPoint3 pos = GetLocationOnReference();
        float fheight;
        if (pcell->GetLandHeight(pos, fheight))
        {
            pos.z = fheight;
            data.Location = pos;
            AddChange(CHANGE_REFR_MOVE);
            result = true;
        }
    }
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E48B0 XB1.2.1 0x82221AE8 PC1.2 0x004E48B0 PC1.1 0x004D9440 PC1.0 0x004D95F0 XB1.0 ?.
bool TESObjectREFR::DetachHavok()
{
    bool bres = false;
    NiNode* proot = (NiNode*)Get3D();
    if (proot)
    {
        bhkWorld::RemoveObjects(proot, true, false);
        bres = true;
    }
    TESObjectCELL* pCell = pParentCell;
    if (pCell)
    {
        bhkWorld* pWorld;
        if (pCell->GetInterior())
            pWorld = (bhkWorld*)pCell->ExtraData.GetBHKWorld();
        else
            pWorld = TESObjectCELL::ExteriorWorld();
        if (pWorld)
        {
            TESTrapListener* pListener = static_cast<TESTrapListener*>(pWorld->pTrapListener);
            if (pListener)
                pListener->RemoveTrap(this);
        }
    }
    return bres;
}

// GLOBAL PC1.2.1 0x00B35EE8 XB1.2.1 ? PC1.2 0x00B35EE8 PC1.1 0x00AF3744 PC1.0 0x00ADB4C4 XB1.0 ?. Name src: inferred
static NiPoint3 g_kBoundMin;

// GLOBAL PC1.2.1 0x00B35EF4 XB1.2.1 ? PC1.2 0x00B35EF4 PC1.1 0x00AF3784 PC1.0 0x00ADB504 XB1.0 ?. Name src: inferred
static NiPoint3 g_kBoundMax;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D9B50 XB1.2.1 0x82211150 PC1.2 0x004D9B50 PC1.1 0x004D4200 PC1.0 0x004D43D0 XB1.0 ?.
void TESObjectREFR::ClearData()
{
    KillLight(false);
    TESObjectCELL* ppercell = m_Extra.GetPersistentCell();
    BSExtraData* penablechildextra = 0;
    if (pSaveLoadGame->GetConstructingObject())
    {
        penablechildextra = this->m_Extra.GetExtraData(EXTRA_ENABLESTATECHILDREN);
        if (penablechildextra)
            m_Extra.RemoveExtra(penablechildextra, false);
    }
    m_Extra.RemoveAll(true);
    if (penablechildextra)
        m_Extra.AddExtra(penablechildextra);
    if (ppercell)
        m_Extra.SetPersistentCell(ppercell);
    if (!pSaveLoadGame->GetConstructingObject())
        Set3D(0);
    TESForm::ClearData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D9C30 XB1.2.1 0x82211240 PC1.2 0x004D9C30 PC1.1 0x004CF690 PC1.0 0x004CF890 XB1.0 ?.
void TESObjectREFR::Save()
{
    FILE_POS_ROT refPosRot;
    StartForm();
    if (!(GetDelete()))
    {
        UInt32 iRefID = this->data.pObjectReference->GetFormID();
        AddChunk(NAME_ID, &iRefID, 4);
        m_Extra.Save();
        if (fRefScale != 1.0f)
            AddChunk(XSCL_ID, fRefScale);
        if (GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT))
            AddChunk(ONAM_ID);
        refPosRot.pos = data.Location;
        refPosRot.rot = data.Angle;
        AddChunk(DATA_ID, &refPosRot, 0x18);
    }
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D6C40 XB1.2.1 0x82212790 PC1.2 0x004D6C50 PC1.1 0x004CFCF0 PC1.0 0x004CFEF0 XB1.0 ?.
bool TESObjectREFR::Compare(TESForm* apCompare)
{
    TESObjectREFR* pComp = dynamic_cast<TESObjectREFR*>(apCompare);
    if (!pComp)
        return true;
    if (CompareAllComponents(pComp))
        return true;
    if (memcmp(&data.pObjectReference, &pComp->data.pObjectReference, 0x1C))
        return true;
    if (GetParentCell() != pComp->GetParentCell())
        return true;
    if (m_Extra.CompareList(&pComp->m_Extra))
        return true;
    if (fRefScale != pComp->fRefScale)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DFF40 XB1.2.1 0x82213428 PC1.2 0x004DFF40 PC1.1 0x004D5140 PC1.0 0x004D5310 XB1.0 ?.
bool TESObjectREFR::BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString)
    {
        TESObjectCELL* pparentcell = GetSaveParentCell();
        UInt32 groupType = apGroupFORM->iFormID;
        bool bCheck = true;
        switch (groupType)
        {
        case 6:
            if (!abAllowParentGroups)
            {
                bretval = false;
                bCheck = false;
            }
            break;
        case 8:
        case 9:
        case 10:
            break;
        default:
            if (abAllowParentGroups)
                bretval = pparentcell->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            return bretval;
        }
        if (bCheck && pparentcell->FormIDMatchesWithoutIndex(apGroupFORM->flags))
        {
            if (!abCurrentOnly || apGroupFORM->iFormID == 6)
                bretval = true;
            else if (GetRefPersists())
            {
                if (apGroupFORM->iFormID == 8)
                    bretval = true;
            }
            else if (GetFormFlags() & 0x8000)
            {
                if (apGroupFORM->iFormID == 10)
                    bretval = true;
            }
            else if (apGroupFORM->iFormID == 9)
                bretval = true;
        }
    }
    return bretval;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DFE70 XB1.2.1 0x822132E0 PC1.2 0x004DFE70 PC1.1 0x004D5070 PC1.0 0x004D5240 XB1.0 ?.
bool TESObjectREFR::SavesBefore(FORM* apGroupFORM)
{
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString)
    {
        switch (apGroupFORM->iFormID)
        {
        case 8:
        case 9:
        case 10:
        {
            TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(TESForm::GetFormByNumericID(apGroupFORM->flags));
            if (pcell && GetSaveParentCell() == pcell)
            {
                if (GetRefPersists())
                {
                    switch (apGroupFORM->iFormID)
                    {
                    case 9:
                    case 10:
                        bretval = true;
                    }
                }
                else if (GetFormFlags() & 0x8000)
                {
                    if (apGroupFORM->iFormID == 9)
                        bretval = true;
                }
                else
                    bretval = false;
            }
            break;
        }
        default:
            bretval = GetSaveParentCell()->SavesBefore(apGroupFORM);
        }
    }
    return bretval;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E0000 XB1.2.1 0x82213588 PC1.2 0x004E0000 PC1.1 0x004D5200 PC1.0 0x004D53D0 XB1.0 ?.
void TESObjectREFR::CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup)
{
    if (!apOutGroupFORM)
        return;
    apOutGroupFORM->form = 0;
    if (!apParentGroup)
        return;
    TESObjectCELL* pparentcell = GetSaveParentCell();
    UInt32 iparentID = pparentcell->GetFormID();
    bool bcellchild = false;
    switch (apParentGroup->GroupData.iFormID)
    {
    case 1:
        if (pparentcell->TESForm::GetQuestObject())
            bcellchild = true;
    case 3:
    case 5:
        if (apParentGroup->GroupData.flags == pparentcell->GetGroupSubBlockKey())
            bcellchild = true;
        if (bcellchild)
        {
            apOutGroupFORM->form = formEnumString[2].iFormString;
            apOutGroupFORM->iFormID = 6;
            apOutGroupFORM->flags = iparentID;
            apOutGroupFORM->length = 0;
            apOutGroupFORM->iVersionControl = 0;
        }
        break;
    case 6:
        if (apParentGroup->GroupData.flags == iparentID)
        {
            apOutGroupFORM->form = formEnumString[2].iFormString;
            if (GetRefPersists())
                apOutGroupFORM->iFormID = 8;
            else
                apOutGroupFORM->iFormID = (GetFormFlags() & 0x8000) ? 10 : 9;
            apOutGroupFORM->flags = iparentID;
            apOutGroupFORM->length = 0;
            apOutGroupFORM->iVersionControl = 0;
        }
        break;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E08D0 XB1.2.1 0x82214920 PC1.2 0x004E08D0 PC1.1 0x004D5380 PC1.0 0x004D5550 XB1.0 ?.
void TESObjectREFR::SaveAttachedAnimation()
{
    NiAVObject* pobj3D = (NiAVObject*)m_spData3D;
    NiNode* pNode = (NiNode*)pobj3D;
    NiControllerManager* pmanager = 0;
    if (pNode && pNode->GetArrayCount() > 0 && pNode->m_kChildren.m_pBase[0]
        && pNode->m_kChildren.m_pBase[0]->m_spControllers != NULL)
    {
        pmanager = NiDynamicCast(NiControllerManager, pNode->m_kChildren.m_pBase[0]->GetControllers());
    }
    SaveControllerManager(pmanager, -1.0f);
    NiControllerManager* pManager2 = 0;
    NiTimeController* pCtrl = pNode ? pNode->GetControllers() : 0;
    pManager2 = !pCtrl ? 0 : (NiControllerManager*)(NiObject::IsKindOf(&NiControllerManager::ms_RTTI, pCtrl) ? pCtrl : 0);
    SaveControllerManager(pManager2, -1.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E0970 XB1.2.1 0x82215580 PC1.2 0x004E0970 PC1.1 0x004D5420 PC1.0 0x004D55F0 XB1.0 ?.
UInt16 TESObjectREFR::GetHavokDataSaveSize(HavokSaveData* apHavokSaveData)
{
    NiAVObject* pobj3D = (NiAVObject*)m_spData3D;
    NiNode* pNode = (NiNode*)pobj3D;
    UInt16 isize = 0;
    if (pNode)
    {
        UInt16 uiBase = 3;
        HavokSaveData havokSaveData;
        if (!apHavokSaveData)
            apHavokSaveData = &havokSaveData;
        apHavokSaveData->pRef = this;
        apHavokSaveData->pObj3D = pNode;
        apHavokSaveData->pCollisionRoot = bhkNiCollisionObject::GetbhkNiCollisionObject(pNode);
        bhkWorld::ObjectRecData recData;
        recData.eAction = bhkWorld::OA_TOTAL;
        recData.bRecurse = true;
        recData.uDataA[0].p = apHavokSaveData;
        bhkWorld::DoObjectRec(pNode, recData, GetCollisionObjectSize);
        UInt16 usSum = apHavokSaveData->sActiveBoneCount + apHavokSaveData->sInactiveBoneCount;
        if (apHavokSaveData->sActiveBoneCount && apHavokSaveData->sInactiveBoneCount)
        {
            apHavokSaveData->cFlags |= 4;
            uiBase = usSum + 3;
        }
        else if (apHavokSaveData->sActiveBoneCount)
            apHavokSaveData->cFlags |= 1;
        if (apHavokSaveData->sActiveBoneCount)
            uiBase = uiBase + apHavokSaveData->sActiveBoneCount * 3 * 8;
        UInt32 uiCount = usSum;
        if (apHavokSaveData->cFlags & 2)
            uiCount = (UInt16)(usSum - 1);
        isize = uiBase + uiCount * 28;
    }
    return (UInt16)isize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E0A40 XB1.2.1 0x822156C0 PC1.2 0x004E0A40 PC1.1 0x004D54F0 PC1.0 0x004D56C0 XB1.0 ?.
void TESObjectREFR::SaveHavokData(HavokSaveData* apHavokSaveData)
{
    NiAVObject* pobj3D = (NiAVObject*)m_spData3D;
    NiNode* pNode = (NiNode*)pobj3D;
    if (pNode)
    {
        SaveGameData(apHavokSaveData, 1);
        UInt16 sboneCount = apHavokSaveData->sInactiveBoneCount + apHavokSaveData->sActiveBoneCount;
        SaveGameData(&sboneCount, 2);
        bhkWorld::ObjectRecData recData;
        recData.eAction = bhkWorld::OA_TOTAL;
        recData.bRecurse = true;
        recData.uDataA[0].p = apHavokSaveData;
        bhkWorld::DoObjectRec(pNode, recData, SaveHavokDataForCollisionObject);
    }
}

// Counts the active and inactive rigid bodies of the save data.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DAC00 XB1.2.1 0x82215A38 PC1.2 0x004DAC00 PC1.1 0x004D0650 PC1.0 0x004D0850 XB1.0 ?.
void TESObjectREFR::GetCollisionObjectSize(bhkNiCollisionObject* apCollision, bhkWorld::ObjectRecData& arData)
{
    bhkNiCollisionObject* pObject = apCollision;
    HavokSaveData* phavokSaveData = (HavokSaveData*)arData.uDataA[0].p;
    if (pObject && pObject->IsKindOf(&WeaponObject::ms_RTTI))
        phavokSaveData->cFlags |= 8;
    NiAVObject* psceneGraphObject = pObject->GetTargetObject();
    if (pObject != phavokSaveData->pCollisionRoot && psceneGraphObject && psceneGraphObject->GetName() && !strcmp(psceneGraphObject->GetName(), "Arrow"))
        return;
    if (phavokSaveData->pRef->IsActor() && psceneGraphObject && psceneGraphObject->IsKindOf(&BSFadeNode::ms_RTTI))
        return;
    bhkWorldObject* pworldObject = pObject->GetWorldObject();
    if (!pworldObject)
        return;
    bhkRigidBody* prigidBody = NiDynamicCast(bhkRigidBody, pworldObject);
    if (!prigidBody)
        return;
    if (pObject == phavokSaveData->pCollisionRoot)
        phavokSaveData->cFlags |= 2;
    if (prigidBody->IsActive())
        phavokSaveData->sActiveBoneCount++;
    else
        phavokSaveData->sInactiveBoneCount++;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DACF0 XB1.2.1 0x82215B98 PC1.2 0x004DACF0 PC1.1 0x004D0730 PC1.0 0x004D0930 XB1.0 ?.
void TESObjectREFR::SaveHavokDataForCollisionObject(bhkNiCollisionObject* apCollision, bhkWorld::ObjectRecData& arData)
{
    bhkNiCollisionObject* pObject = apCollision;
    HavokSaveData* phavokSaveData = (HavokSaveData*)arData.uDataA[0].p;
    NiAVObject* psceneGraphObject = pObject->GetTargetObject();
    if (pObject != phavokSaveData->pCollisionRoot && psceneGraphObject && psceneGraphObject->GetName() && !strcmp(psceneGraphObject->GetName(), "Arrow"))
        return;
    if (phavokSaveData->pRef->IsActor() && psceneGraphObject && psceneGraphObject->IsKindOf(&BSFadeNode::ms_RTTI))
        return;
    bhkWorldObject* pWorldObject = pObject->GetWorldObject();
    if (!pWorldObject)
        return;
    bhkRigidBody* prigidBody = NiDynamicCast(bhkRigidBody, pWorldObject);
    if (!prigidBody)
        return;
    NiPoint3 position;
    NiQuaternion rotation;
    if (pObject != phavokSaveData->pCollisionRoot)
    {
        static_cast<bhkRigidBody*>(prigidBody)->GetPosition(position);
        static_cast<bhkRigidBody*>(prigidBody)->GetRotation(rotation);
        pSaveLoadGame->SaveGameData(&position, 12);
        pSaveLoadGame->SaveGameData(&rotation, 16);
    }
    {
        bool bIsActive = prigidBody->IsActive();
        bool bactive = bIsActive;
        if (phavokSaveData->cFlags & 4)
            pSaveLoadGame->SaveGameData(&bactive, 1);
        if (bactive)
        {
            NiPoint3 linearVelocity;
            NiPoint3 angularVelocity;
            prigidBody->GetLinearVelocity(linearVelocity);
            prigidBody->GetAngularVelocity(angularVelocity);
            pSaveLoadGame->SaveGameData(&linearVelocity, 12);
            pSaveLoadGame->SaveGameData(&angularVelocity, 12);
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DC360 XB1.2.1 0x8221AF88 PC1.2 0x004DC360 PC1.1 0x004D1A50 PC1.0 0x004D1C50 XB1.0 ?.
NiPoint3 TESObjectREFR::GetBoundMin()
{
    NiAVObject*p3D = (NiNode*)(NiAVObject*)m_spData3D;
    if (p3D)
    {
        BSBound* pextraData = (BSBound*)p3D->GetExtraData(BSBound::pTag);
        if (pextraData)
        {
            return pextraData->GetPoint(0, g_kBoundMin);
        }
    }
    return NiPoint3::ZERO;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DC410 XB1.2.1 0x8221B068 PC1.2 0x004DC410 PC1.1 0x004D1B00 PC1.0 0x004D1D00 XB1.0 ?.
NiPoint3 TESObjectREFR::GetBoundMax()
{
    NiAVObject*p3D = (NiNode*)(NiAVObject*)m_spData3D;
    if (p3D)
    {
        BSBound* pextraData = (BSBound*)p3D->GetExtraData(BSBound::pTag);
        if (pextraData)
        {
            return pextraData->GetPoint(1, g_kBoundMax);
        }
    }
    return NiPoint3::ZERO;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D8BC0 XB1.2.1 0x82220F68 PC1.2 0x004D8BC0 PC1.1 0x004CED30 PC1.0 0x004CEEE0 XB1.0 ?.
MagicCaster* TESObjectREFR::GetMagicCaster()
{
    NonActorMagicCaster* pcaster = dynamic_cast<NonActorMagicCaster*>(m_Extra.GetExtraData(EXTRA_MAGICCASTER));
    if (!pcaster)
    {
        pcaster = new NonActorMagicCaster(this);
        this->m_Extra.AddExtra(pcaster);
        AddChange(CHANGE_OBJECT_EXTRA_MAGIC);
    }
    return pcaster;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D8C80 XB1.2.1 0x82221070 PC1.2 0x004D8C80 PC1.1 0x004CEDF0 PC1.0 0x004CEFA0 XB1.0 ?.
MagicTarget* TESObjectREFR::GetMagicTarget()
{
    TESForm* pBase = GetObjectReference();
    NonActorMagicTarget* ptarget = 0;
    if (TESMagicTargetForm::CanBeMagicTarget(pBase))
    {
        ptarget = dynamic_cast<NonActorMagicTarget*>(m_Extra.GetExtraData(EXTRA_MAGICTARGET));
        if (!ptarget)
        {
            ptarget = new NonActorMagicTarget(this);
            this->m_Extra.AddExtra(ptarget);
            AddChange(CHANGE_OBJECT_EXTRA_MAGIC);
        }
    }
    return ptarget;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DDCF0 XB1.2.1 0x822211B0 PC1.2 0x004DDCF0 PC1.1 0x004D2C00 PC1.0 0x004D2DD0 XB1.0 ?.
void TESObjectREFR::AddObjecttoContainer(TESBoundObject* apObj, ExtraDataList* apExtra, SInt32 aicount)
{
    if (apExtra)
    {
        if (apExtra->GetOwner())
        {
            if (apExtra->GetOwner() == GetOwner())
                apExtra->RemoveOwnership();
        }
        TESObjectREFR* pref = apExtra->GetReferencePointer();
        if (pref)
        {
            BSSimpleList<TESObjectREFR*>* pTemplist = g_processManager.GetActorTargetinganObject(pref->GetFormID(), (Actor*)this);
            BSSimpleList<TESObjectREFR*>* apactorlist = pTemplist;
            if (pTemplist)
            {
                do
                {
                    if (!pTemplist->GetItem())
                        break;
                    Actor* apactor = (Actor*)pTemplist->m_item;
                    if (apactor->GetCurrentPackageTarget())
                        apactor->SetCurrentTarget(this);
                    else
                        apactor->SetCurrentTarget(0);
                    pTemplist = pTemplist->m_pkNext;
                } while (pTemplist);
                apactorlist->RemoveAll();
                delete apactorlist;
            }
        }
    }
    TESContainer* container = HasContainer();
    if (container)
    {
        Script::SetActionFlag(this, apExtra, 1);
        InventoryChanges* changes = InventoryChanges::GetInventoryChanges(this, container);
        changes->AddItem(apObj, apExtra, aicount);
    }
    if (this == pPlayer)
        Interface::UpdateInventory(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D8D90 XB1.2.1 0x822213D8 PC1.2 0x004D8D90 PC1.1 0x004CEEF0 PC1.0 0x004CF0A0 XB1.0 ?.
NiPoint3 TESObjectREFR::GetLookingAtLocation()
{
    return GetLocationOnReference() + (GetBoundMin() + GetBoundMax()) * 0.5;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E1F80 XB1.2.1 0x82221B50 PC1.2 0x004E1F80 PC1.1 0x004D66B0 PC1.0 0x004D6870 XB1.0 ?.
void TESObjectREFR::CleanUpTraps()
{
    TESObjectCELL* pcell = pParentCell;
    if (pcell)
    {
        bhkWorld* pw;
        if (pcell->GetInterior())
            pw = (bhkWorld*)pcell->ExtraData.GetBHKWorld();
        else
            pw = TESObjectCELL::ExteriorWorld();
        if (pw)
        {
            TESTrapListener* ptrapListener = static_cast<TESTrapListener*>(pw->pTrapListener);
            if (ptrapListener)
                ptrapListener->RemoveTrap(this);
        }
    }
}

// GLOBAL PC1.2.1 0x00B09870 XB1.2.1 ? PC1.2 0x00B09870 PC1.1 0x00AF3794 PC1.0 0x00ADB514 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bPreventHavokAddAll;
// GLOBAL PC1.2.1 0x00B09868 XB1.2.1 ? PC1.2 0x00B09868 PC1.1 0x00AF377C PC1.0 0x00ADB4FC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bPreventHavokAddClutter;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DA2D0 XB1.2.1 0x822144E0 PC1.2 0x004DA2D0 PC1.1 0x004CFDA0 PC1.0 0x004CFFA0 XB1.0 ?.
void TESObjectREFR::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    TESObjectREFR* penableparent = m_Extra.GetEnableStateParent();
    if (penableparent)
    {
        if (GetEnableStateInverse())
            SetDisabled(!penableparent->GetDisabled());
        else
            SetDisabled(penableparent->GetDisabled());
    }
    if ((aiFlags & CHANGE_FORM_FLAGS) || penableparent)
    {
        bool bDisabled = GetDisabled();
        bool bDeleted = GetDeleted();
        if (bDisabled || bDeleted)
            Set3D(0);
    }
    if (aiFlags & CHANGE_REFR_INVENTORY)
    {
        TESContainer* pCont = HasContainer();
        if (pCont)
        {
            InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, pCont);
            pinventory->InitLoadGame();
        }
    }
    if (!IsMobileObject() && ((aiFlags & CHANGE_REFR_DISABLE_STATE) || (aiOldFlags & CHANGE_REFR_DISABLE_STATE)))
    {
        bool bDisabled = GetDisabled();
        bool bDeleted = (this->GetFormFlags() >> 5) & 1;
        if (bDisabled || bDeleted)
            Set3D(0);
    }
    if ((aiFlags & CHANGE_REFR_EXTRA_MASK) || IsActor())
        this->m_Extra.InitLoadGame(aiFlags, aiOldFlags, this, data.pObjectReference);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DA3E0 XB1.2.1 0x82214700 PC1.2 0x004DA3E0 PC1.1 0x004CFEB0 PC1.0 0x004D00B0 XB1.0 ?.
void TESObjectREFR::FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    if (aiFlags & CHANGE_REFR_INVENTORY)
    {
        TESContainer* pCont = HasContainer();
        if (pCont)
        {
            InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, pCont);
            pinventory->InitScripts();
        }
    }
    NiAVObject* obj3D = (NiAVObject*)m_spData3D;
    NiNode* pNode = (NiNode*)obj3D;
    if (pNode)
    {
        pNode->SetTranslate(GetLocationOnReference());
        pNode->SetRotate(GetOrientation());
        bhkWorld::UpdatePosition(pNode, 1, 0);
        pNode->Update(0.0f, false);
    }
    if (aiFlags & CHANGE_DOOR_OPEN_STATE)
    {
        UInt32 uiSaveFlags = aiFlags;
        if (!uiSaveFlags)
            uiSaveFlags = pSaveLoadGame->GetChangeFlags(this, 0);
        bool bSet;
        if (uiSaveFlags & 0x40000)
            bSet = !m_Extra.GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
        else
            bSet = this->m_Extra.GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
        if (bSet)
            SetAction(OBJECT_ACTION_OPEN_DOOR);
        else
            ClearAction(OBJECT_ACTION_OPEN_DOOR);
    }
    if ((aiFlags & CHANGE_REFR_EXTRA_MASK) || IsActor())
        m_Extra.FinishInitLoadGame(aiFlags, aiOldFlags, this);
    iFormFlags &= 0xFFDFFFFF;
}

#ifdef VIBLIVION
void TESObjectREFR::PrefetchAnimation(int aiStage)
{
    NiNode* p3d = (NiNode*)(NiAVObject*)m_spData3D;
    if (aiStage == 0)
    {
        VIBLIVION_PREFETCH(data.pObjectReference);
        VIBLIVION_PREFETCH(p3d);
        return;
    }
    if (!p3d || !p3d->m_kChildren.m_usSize)
        return;
    if (aiStage == 1)
        VIBLIVION_PREFETCH(p3d->m_kChildren.m_pBase);
    else if (NiAVObject* p0 = p3d->m_kChildren.m_pBase[0])
        VIBLIVION_PREFETCH(p0);
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E3F30 XB1.2.1 0x82217E50 PC1.2 0x004E3F30 PC1.1 0x004D8060 PC1.0 0x004D8220 XB1.0 ?.
void TESObjectREFR::UpdateAnimation()
{
    bool bDeleted = GetDeleted();
    bool bDisabled = (this->GetFormFlags() >> 11) & 1;
    if (bDeleted || bDisabled)
        return;
    ENUM_FORM_ID eType = (ENUM_FORM_ID)data.pObjectReference->GetFormType();
    if (eType == LIGH_ID || (eType > AMMO_ID && eType <= CREA_ID))
        UpdateRefLight();
    NiNode* p3d = (NiNode*)Get3D();
    NiAVObject* p3d0;
    if (p3d && p3d->m_kChildren.m_usSize > 0 && (p3d0 = p3d->m_kChildren.m_pBase[0]) != 0 && p3d0->GetControllers())
    {
        NiControllerManager* pmanager = NiDynamicCast(NiControllerManager, p3d0->GetControllers());
        UInt32 iactive = 0;
        if (pmanager)
        {
            if (pmanager->GetActive())
            {
                for (UInt32 n = 0; n < pmanager->m_kSequenceArray.m_usSize; ++n)
                {
                    NiControllerSequence* pseq = pmanager->m_kSequenceArray.m_pBase[n];
                    if (pseq && pseq->GetState())
                    {
                        if (BSAnimGroupSequence::PlaySounds(pseq, this))
                        {
                            EndSequence(pseq);
                            pseq->Deactivate(0.0f, false);
                            SetLastFinishedSequence(pseq->GetName());
                        }
                        else
                        {
                            ++iactive;
                        }
                    }
                }
                if (!iactive)
                    pmanager->m_uFlags &= 0xFFF7;
            }
        }
    }
    Animation* animPtr = GetAnimation();
    if (animPtr && m_spData3D && m_spData3D->GetParent())
        animPtr->Update(this, appTimer.GetSeconds(), -1.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DDCB0 XB1.2.1 0x82220ED0 PC1.2 0x004DDCB0 PC1.1 0x004D2BC0 PC1.0 0x004D2D90 XB1.0 ?.
TESObjectCELL* TESObjectREFR::GetSaveParentCell()
{
    TESObjectCELL* pretcell = pParentCell;
    bool bPersists = GetRefPersists();
    UInt32 uiFlags = iFormFlags;
    uiFlags >>= 14;
    UInt8 ucTemporary = (UInt8)uiFlags;
    if (bPersists || (ucTemporary & 1))
    {
        if (pretcell == 0 || !pretcell->GetInterior())
            pretcell = m_Extra.GetPersistentCell();
    }
    return pretcell;
}

// Collision walk callback that filters which objects are added to a container.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DE010 XB1.2.1 0x82221980 PC1.2 0x004DE010 PC1.1 0x004D2F00 PC1.0 0x004D30D0 XB1.0 ?.
void TESObjectREFR::FilteredAddObject(bhkNiCollisionObject* apCollision, bhkWorld::ObjectRecData& arData)
{
    if (!bPreventHavokAddAll.uValue.b)
    {
        if (bPreventHavokAddClutter.uValue.b && apCollision)
        {
            NiAVObject* p3D = apCollision->GetTargetObject();
            TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(p3D);
            TESObjectLIGH* plight;
            if (pref && pref->GetObjectReference() && TESContainer::ContainerCanHoldType(pref->GetObjectReference()->GetFormType())
                && (pref->GetObjectReference()->GetFormType() != LIGH_ID || !(plight = (TESObjectLIGH*)pref->GetObjectReference())
                    || plight->GetCanCarry()))
            {
                p3D->m_uFlags = (p3D->m_uFlags & 0xFFF9) | 0x10;
                arData.bRecurse = false;
                return;
            }
        }
        bhkWorld::AddObject(apCollision, arData);
        return;
    }
    NiAVObject* pTarget2 = apCollision->GetTargetObject();
    pTarget2->m_uFlags = (pTarget2->m_uFlags & 0xFFF9) | 0x10;
    arData.bRecurse = false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E1FD0 XB1.2.1 0x82221BE0 PC1.2 0x004E1FD0 PC1.1 0x004D6700 PC1.0 0x004D68C0 XB1.0 ?.
void TESObjectREFR::InitHavok()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)  // 1.2 addition
    if (pParentCell && !pParentCell->GetAttached() && pParentCell->GetState() != 5)
        return;
#endif
    NiAVObject* proot;
    NiAVObject* pav = proot = Get3D();
    if (!proot)
        return;
    NiNode* pLOD = (NiNode*)NiObject::DynamicCast(&NiBSLODNode::ms_RTTI, proot);
    if (pLOD)
    {
        if (pLOD->m_kChildren.m_usSize > 0)
            pav = pLOD->m_kChildren.m_pBase[0];
        else
            pav = 0;
    }
    else
    {
        NiNode* pn = proot->IsNode();
        bhkNiCollisionObject* pRootCol;
        if (!IsActor() && !(pRootCol = bhkNiCollisionObject::GetbhkNiCollisionObject(proot)) && pn && pn->m_kChildren.m_usSize != 0)
        {
            if (pn->GetAt(0))
            {
                pav = pn->GetAt(0);
                bhkNiCollisionObject* pGeomCol;
                if (!(pGeomCol = bhkNiCollisionObject::GetbhkNiCollisionObject(pav)) && pn->m_kChildren.m_usSize > 1
                    && pn->GetAt(1))
                    pav = pn->GetAt(1);
            }
        }
    }
    if (pav)
    {
        TESObjectCELL* pcell = this->pParentCell;
        if (!pcell)
            return;
        bhkWorld* pw = pcell->GetBHKWorld();
        if (!pw)
            return;
        pw->AddObjectsAndMoveController(pav, proot);
        if (GetDroppedRef())
        {
            bhkWorld::Activate((NiNode*)proot, true, true, true);
            iFormFlags &= 0xFFFFFEFF;
        }
        CheckAndAddHavokChangeFlag((NiNode*)proot);
        return;
    }
    if (proot->IsKindOf(&BSTreeNode::ms_RTTI))
    {
        TESObjectCELL* pcell = pParentCell;
        if (pcell)
        {
            bhkWorld* pw = pcell->GetBHKWorld();
            if (pw)
                pw->AddObjects(proot, false, false, 0, false);
        }
    }
}


// FUNCTION PC1.2.1 0x004E2920 XB1.2.1 0x82210BC0 PC1.2 0x004E2920 PC1.1 0x004D6C90 PC1.0 0x004D6E50 XB1.0 ?.
TESObjectREFR::~TESObjectREFR()
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
    UInt8 ballow = pSaveLoadGame->m_bAllowChanges;
#else
    UInt8 ballow = TLS_BYTE(0x185);
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
    pSaveLoadGame->m_bAllowChanges = 0;
#else
    TLS_BYTE(0x185) = 0;
#endif
    if (!GetTemporary())
    {
        CleanUpTraps();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
        g_processManager.NullOutReferenceInCrimeList(this);
#endif
        BSDoorHavokController::ReleaseDoor(this);
        pSaveLoadGame->RemoveFormFromInitFormArray(this);
        TESObjectREFR* pparent = GetEnableStateParent();
#ifdef VIBLIVION
        // (Original Oblivion Bug) Without InitItem the parent is still a form ID.
        if (pparent && !GetInitialized())
        {
            UInt32 uiParentID = (UInt32)(uintptr_t)pparent;
            TESForm::AddCompileIndex(uiParentID, GetFile(-1));
            pparent = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uiParentID));
        }
#endif
        if (pparent)
            pparent->m_Extra.RemoveEnableStateChild(this);
        BSSimpleList<TESObjectREFR*>* plist = GetEnableStateChildList();
        while (plist && !plist->IsEmpty())
        {
            TESObjectREFR* pchildref = plist->m_item;
            pchildref->SetEnableStateParent(0);
            plist = plist->m_pkNext;
        }
        TESObjectREFR* pdropper = m_Extra.GetItemDropper();
        if (pdropper)
            pdropper->m_Extra.RemoveDroppedItem(this);
        BSSimpleList<TESObjectREFR*>* pdroplist = m_Extra.GetDroppedItemList();
        while (pdroplist && (pdroplist->m_pkNext || pdroplist->m_item))
        {
            TESObjectREFR* pItem = pdroplist->m_item;
            pItem->m_Extra.SetItemDropper(0);
            pdroplist = pdroplist->m_pkNext;
        }
        Script::RemovePendingDisabledReference(this);
        tes->RemoveRunScriptOnceRef(this);
        if (!pDataHandler->GetClearingData())
        {
            if (GetTargeted())
                g_processManager.ReferDestructorNullOut(this);
            g_processManager.FinishMagicHitEffect(this);
        }
        if (IsRecentPCDrop())
            pPlayer->ClearDroppedReference(this);
        if (!pDataHandler->GetClearingData() && IsFurniture())
            tes->ListofBedsAndChairs.Remove(this);
    }
    SetDelete(true);
    ClearData();
    if (pParentCell)
        this->pParentCell->RemoveReference(this);
    if (GetRefPersists() && pDataHandler && !pDataHandler->GetClearingData())
    {
        TESObjectCELL* pSaveCell = GetSaveParentCell();
        if (pSaveCell)
            pSaveCell->RemoveReference(this);
    }
    if (InterfaceManager::Instance(0, 1))
        InterfaceManager::Instance(0, 1)->ClearReferencePointers(this);
    if (Main::pDebugTextReference == this)
        Main::pDebugTextReference = 0;
    if (HUDReticle::pCurrentEnemy == this)
        HUDReticle::SetEnemyActor(0);
    if (pPlayer)
        pPlayer->RemoveConflictingObject(this);
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
    pSaveLoadGame->m_bAllowChanges = ballow;
#else
    TLS_BYTE(0x185) = ballow;
#endif
}

// FUNCTION PC1.2.1 0x004E4920 XB1.2.1 0x82210B60 PC1.2 0x004E4920 PC1.1 0x004D99F0 PC1.0 0x004D9BA0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DB520 XB1.2.1 0x82218158 PC1.2 0x004DB520 PC1.1 0x004D0E30 PC1.0 0x004D1030 XB1.0 ?.
void TESObjectREFR::SetScale(float newscale)
{
    if (data.pObjectReference && ((TESObject*)data.pObjectReference)->IsMarker() && GetObjectReference()->GetFormType() != SBSP_ID)
        return;
    char* message = messageInstance.GetMessage();
    sprintf(message, "%.2f", newscale);
    newscale = atof(message);
    if (newscale < 0.01f)
        newscale = 0.01f;
    else if (newscale > 10.0f)
        newscale = 10.0f;
    fRefScale = newscale;
    AddChange(CHANGE_REFR_SCALE);
    newscale = GetScale();
    NiNode* pAV = (NiNode*)Get3D();
    if (!pAV)
        return;
    pAV->SetScale(newscale);
    pAV->Update(0.0f, 0);
    pAV->Update(0.0f, 0);
    if (!IsActor())
        return;
    MobileObject* pMobile = (MobileObject*)this;
    bhkCharacterController* pcon = pMobile->GetCharController();
    float fpitch = 0.0f;
    if (pcon)
        fpitch = pcon->fPitchAngle;
    pMobile->DetachCharController();
    if (pMobile->GetCurrentAIProcess())
        pMobile->GetCurrentAIProcess()->SetCharController(0);
    InitHavok();
    pcon = pMobile->GetCharController();
    if (pcon)
        pcon->fPitchAngle = fpitch;
    if (this == pPlayer)
        pPlayer->ResetShapeCasterInfo();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D6D40 XB1.2.1 0x82212880 PC1.2 0x004D6D50 PC1.1 0x004CD310 PC1.0 0x004CD4D0 XB1.0 ?.
TESContainer* TESObjectREFR::HasContainer()
{
    TESContainer* pcont = 0;
    if (GetObjectReference())
    {
        SInt32 type = GetObjectReference()->GetFormType();
        switch (type)
        {
        case 0x17:
            {
                TESForm* pform = GetObjectReference();
                pcont = pform ? static_cast<TESContainer*>((TESObjectCONT*)pform) : 0;
                break;
            }
        case 0x23:
        case 0x24:
            {
                TESForm* pform = GetObjectReference();
                pcont = pform ? static_cast<TESContainer*>((TESActorBase*)pform) : 0;
                break;
            }
        }
    }
    return pcont;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DB4A0 XB1.2.1 0x82216DD8 PC1.2 0x004DB4A0 PC1.1 0x004D0DD0 PC1.0 0x004D0FD0 XB1.0 ?.
bool TESObjectREFR::GetRefPersists()
{
    TESFile* pf = GetFile(-1);
    if (pf && !pDataHandler->GetSaveLoad())
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (!pSaveLoadGame->GetLoading()) // 1.0/1.1: no positioning exception
#else
        if (!pSaveLoadGame->GetLoading() || pSaveLoadGame->GetPositioning())
#endif
        {
            if (!pDataHandler->GetClearingData() && !pf->GetMaster())
                return true;
        }
    }
    UInt32 uiFlags = GetFormFlags();
    uiFlags >>= 10;
    UInt8 ucResult = (UInt8)uiFlags;
    ucResult &= 1;
    return ucResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DE160 XB1.2.1 ? PC1.2 0x004DE160 PC1.1 0x004D3060 PC1.0 0x004D3230 XB1.0 ?.
SInt32 TESObjectREFR::GetGoldCount()
{
    SInt32 iCount = 0;
    TESContainer* pCont = HasContainer();
    if (pCont)
    {
        InventoryChanges* pChanges = InventoryChanges::GetInventoryChanges(this, pCont);
        TESForm* pGold = pDataHandler->LookupForm(0xF);
        if (pGold)
            iCount = pChanges->GetObjectCount((TESBoundObject*)pGold);
        if (pChanges->IsEmpty())
            m_Extra.RemoveContainerChanges();
    }
    return iCount;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DB6B0 XB1.2.1 0x822183C8 PC1.2 0x004DB6B0 PC1.1 0x004D0F90 PC1.0 0x004D1190 XB1.0 ?.
TESForm* TESObjectREFR::GetOwner()
{
    TESForm* powner = GetMyOwner();
    if (IsActor() || powner)
        return powner;
    DoorTeleportData* pTel = GetTeleport();
    if (pTel && pTel->GetLinkedDoor())
        powner = pTel->GetLinkedDoor()->GetMyOwner();
    if (!powner && !IsFurniture() && GetObjectReference()->GetFormType() != DOOR_ID
        && GetObjectReference()->GetFormType() != ACTI_ID && pParentCell)
        powner = (TESForm*)this->pParentCell->GetOwner();
    return powner;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DB760 XB1.2.1 0x822184F8 PC1.2 0x004DB760 PC1.1 0x004D1030 PC1.0 0x004D1230 XB1.0 ?.
bool TESObjectREFR::IsPartofEvilFaction()
{
    TESForm* pownerform = GetOwner();
    bool bResult = false;
    if (pownerform)
    {
        UInt8 ucType = pownerform->GetFormType();
        if (ucType == 6)
            bResult = ((TESFaction*)pownerform)->GetEvil();
        else if (ucType == 0x23)
            bResult = ((TESNPC*)pownerform)->IsInEvilFactionsOnly();
    }
    else
    {
        TESBoundObject*pbase = GetTemplateActorBase();
        if (!pbase)
            pbase = GetObjectReference();
        if (pbase->GetFormType() == NPC__ID)
            bResult = ((TESNPC*)pbase)->IsInEvilFactionsOnly();
    }
    return bResult;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DC550 XB1.2.1 0x8221BDB8 PC1.2 0x004DC550 PC1.1 0x004D1CC0 PC1.0 0x004D1EC0 XB1.0 ?.
void TESObjectREFR::ClearInterpolators()
{
    Animation* panim = GetAnimation();
    if (panim)
    {
        panim->SpecialIdleFree(1, 0);
        panim->ClearGroup(AGS_WHOLE_BODY, 0.0f);
        panim->GetControllerManager()->DeactivateAll(0.0f);
        Animation::ClearControllersInterpolators(panim->pAnimRoot);
        panim->ClearBlendInterps();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DB830 XB1.2.1 0x82218678 PC1.2 0x004DB830 PC1.1 0x004D10F0 PC1.0 0x004D12F0 XB1.0 ?.
SInt32 TESObjectREFR::GetOwnershipRank()
{
    SInt32 iRank = m_Extra.GetRank();
    if (iRank != -1)
        return iRank;
    DoorTeleportData* pTeleport = this->m_Extra.GetTeleport();
    if (pTeleport && pTeleport->GetLinkedDoor())
    {
        iRank = pTeleport->GetLinkedDoor()->GetExtra()->GetRank();
        if (iRank != -1)
            return iRank;
    }
    if (GetParentCell())
    {
        iRank = this->pParentCell->GetOwnershipRank();
        if (iRank != -1)
            return iRank;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DE100 XB1.2.1 0x82221FB8 PC1.2 0x004DE100 PC1.1 0x004D3000 PC1.0 0x004D31D0 XB1.0 ?.
void TESObjectREFR::RestoreRagDollData(RagDollData* pragdata)
{
    if (m_spData3D)
    {
        if (pragdata || (pragdata = m_Extra.GetRagDollData()) != 0)
            pragdata->UpdateReferenceFromData(this);
        if (!IsDead(false))
            GetAnimation();
    }
    else if (pragdata)
    {
        this->m_Extra.SetRagDollDataFromCopy(pragdata);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D9070 XB1.2.1 0x82223538 PC1.2 0x004D9070 PC1.1 0x004CF1F0 PC1.0 0x004CF3A0 XB1.0 ?.
void TESObjectREFR::AddLockChange()
{
    if (GetMyLock())
    {
        AddChange(CHANGE_OBJECT_EXTRA_LOCK);
        return;
    }
    DoorTeleportData* pTel = m_Extra.GetTeleport();
    if (pTel && pTel->GetLinkedDoor())
    {
        if (pTel->GetLinkedDoor()->GetExtra()->GetLock())
            pTel->GetLinkedDoor()->AddChange(CHANGE_OBJECT_EXTRA_LOCK);
    }
}


#if OBLIVION_VERSION < OBLIVION_1_2_0214

// 1.0/1.1: fills the flame node model table once from the loaded models of the flame marker objects (1.2 leaves
// it empty).
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004CF350 PC1.0 0x004CF500 XB1.0 ?.
void InitFlameNodeModels()
{
    if (pFlameNodeModel[0])
        return;
    Model** ppModel = pFlameNodeModel;
    for (SInt32 i = 0; i < 21; i++)
    {
        TESObjectSTAT* pflame = (TESObjectSTAT*)TESForm::GetFormByNumericID(iFlameNodeFormID[i]);
        const char* pPath = pflame->GetModel();
        if (pPath && *pPath)
        {
            Model* pModel = pModelLoader->FindModel(pPath);
            if (pModel)
                *ppModel++ = pModel;
        }
    }
}
#endif

// Name src: inferred.
// FUNCTION PC1.2.1 0x004D6700 XB1.2.1 ? PC1.2 0x004D6770 PC1.1 0x004CF3B0 PC1.0 0x004CF560 XB1.0 ?.
bool TESObjectREFR::HasFlameNodeModel()
{
    if (!pFlameNodeModel[0])
        return false;
    const char* pPath = TESModel::GetModel(GetObjectReference());
    if (!pPath || !*pPath)
        return false;
    Model* pModel = pModelLoader->FindModel(pPath);
    if (!pModel)
        return false;
    for (Model** pp = pFlameNodeModel; (intptr_t)pp < (intptr_t)(pFlameNodeModel + 21); ++pp)
    {
        if (!*pp)
            return false;
        if (*pp == pModel)
            return true;
    }
    return false;
}


// Replaces the 3D of the reference. The old 3D is taken out of the scene (keeping its parent and transform for
// the new one), and when the reference loses its 3D its havok, light, animation, equipment and sounds are
// released and its model unloaded.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004E0F80 XB1.2.1 0x8221B218 PC1.2 0x004E0F80 PC1.1 0x004D82C0 PC1.0 0x004D8480 XB1.0 ?.
void TESObjectREFR::Set3D(NiAVObject* pNode)
{
    if ((NiNode*)(NiAVObject*)m_spData3D == pNode)
    {
        if (!pNode)
            pModelLoader->CancelReference(this);
        return;
    }
    NiPoint3 translation = data.Location;
    float scale = TESObjectREFR::GetScale();
    NiNode* pParent = 0;
    Actor* pactor = 0;
    NiMatrix3 rotation;
    if (IsActor())
        pactor = (Actor*)this;
    if (m_spData3D && pNode && data.pObjectReference && data.pObjectReference->GetFormType() == TREE_ID)
        return;
    if (!pDataHandler->GetClearingData() && pactor && pactor->GetHorse())
        pactor->GetHorse()->GetAnimation();
    NiPointer<NiNode> sp3D = (NiNode*)(NiAVObject*)m_spData3D;
    if (sp3D)
    {
        pParent = sp3D->GetParent();
        if (pParent)
        {
            if (!GetTemporary() || !data.pObjectReference || data.pObjectReference->GetFormType() != TREE_ID)
                pParent->DetachChild(sp3D);
            translation = sp3D->GetLocalTransform().m_Translate;
            scale = sp3D->GetLocalTransform().m_fScale;
            rotation = sp3D->GetLocalTransform().m_Rotate;
        }
        BSShaderManager::GetShadowSceneNode(0)->RemoveObject(sp3D);
        if (IsMobileObject())
            BSShaderManager::GetShadowSceneNode(0)->RemoveShadowLight(sp3D);
        if (!pNode)
        {
            FreeUpAllMarkers();
            if (!GetDelete())
            {
                if (pactor)
                {
                    if (IsDead(false))
                        pSaveLoadGame->SaveQueuedHavokData(this);
                }
                else
                {
                    pSaveLoadGame->SaveQueuedHavokData(this);
                    pSaveLoadGame->SaveQueuedAttachedAnimation(this);
                }
            }
            KillLight(false);
            SetAnimation(0);
            if (pactor)
            {
                RemoveWeapon();
                RemoveShield(0);
                RemoveTorch();
                RemoveAmmo();
            }
            SetBiped(0);
            if (IsFlameNodeModel(sp3D))
                RemoveFlames(sp3D);
            if (pactor)
            {
                bhkCharacterController* pcon = ((Actor*)this)->GetCharController();
                if (pcon)
                    pcon->SetPhantomObject(0);
                BaseProcess* pActorProcess = ((Actor*)this)->GetCurrentAIProcess();
                if (pActorProcess)
                    pActorProcess->SetBSBound(0);
            }
            if (appMain->GetAudioManager())
                appMain->GetAudioManager()->StopMovingSounds(this, 0.0f);
        }
        if (!pParentCell || pParentCell->GetState() != 1)
        {
            g_processManager.FinishMagicHitEffect(this);
            if (ArrowProjectile::GetArrowCount() > 0)
                ArrowProjectile::DeleteAttachedArrows(this, 1);
        }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        sp3D->RemoveExtraData("REF"); // 1.2 addition
#endif
        sp3D = 0;
        DetachHavok();
        SetDeviceThreadMode(3);
        m_spData3D = 0;
        SetDeviceThreadMode(2);
        if (!pNode)
        {
            if (data.pObjectReference)
            {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                if (HasTemp3D())
                    pModelLoader->CancelReference(this);
                else
                    ((TESObject*)data.pObjectReference)->UnClone3D(this);
#else
                // 1.0/1.1 drop the NPC's queued FaceGen head build
                ((TESObject*)data.pObjectReference)->UnClone3D(this);
                if (GetObjectReference() && GetObjectReference()->GetFormType() == NPC__ID
                    && BSFaceGenManager::GetUseMultiThreading() && kFaceGenQueue.GetSize())
                    BSFaceGenManager::MarkNodeForDeletion(this, false);
#endif
            }
            AttachSound(false);
        }
    }
    else if (!pNode)
    {
        pModelLoader->CancelReference(this);
        AttachSound(false);
    }
    Set3DSimple(pNode);
    if (pNode)
    {
        if (pParent)
        {
            pNode->SetTranslate(translation);
            pNode->SetScale(scale);
            pNode->SetRotate(rotation);
            pParent->AttachChild(pNode, true);
            bhkNiCollisionObject::ResetSim(pNode, 1);
            pNode->UpdateProperties();
            pNode->UpdateEffects();
            pNode->Update(0.0f, false);
        }
        if (data.pObjectReference && data.pObjectReference->GetFormType() != TREE_ID)
        {
            TESObjectExtraData* prefextra = 0;
            for (UInt32 idataindex = pNode->GetExtraDataSize(); idataindex && !prefextra;)
            {
                idataindex--;
                NiExtraData* pextra = pNode->GetExtraDataAt((UInt16)idataindex);
                if (pextra && pextra->IsKindOf(&TESObjectExtraData::ms_RTTI))
                    prefextra = (TESObjectExtraData*)pextra;
            }
            if (!prefextra)
                pNode->AddExtraData(new TESObjectExtraData(this));
            else
                prefextra->pReference = this;
        }
    }
    if (!pSaveLoadGame->GetLoading() && !pNode && m_Extra.GetTeleport()
        && m_Extra.GetTeleport()->GetTeleportCell())
    {
        DoorTeleportData* pTele = m_Extra.GetTeleport();
        pTele->GetTeleportCell()->SetLowestProcessToMiddleLow(false);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D7D10 XB1.2.1 0x8221B8B8 PC1.2 0x004D7D00 PC1.1 0x004D1C50 PC1.0 0x004D1E50 XB1.0 ?.
void TESObjectREFR::Set3DSimple(NiAVObject* ap3D)
{
    DetachHavok();
    SetDeviceThreadMode(3);
    NiPointer<NiNode>* pRef = (NiPointer<NiNode>*)&m_spData3D;
    *pRef = (NiNode*)ap3D;
    SetDeviceThreadMode(2);
}


// Creates the 3D of the reference from its base object and sets it up: name, flames, transform, havok, the
// reference extra data, animation, scale and, for actors, lighting, bone LOD and the dead pose. Returns the
// 3D, or null when the reference is deleted or disabled.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESObjectREFR::IsFlameNodeModel(NiAVObject* apObject)
{
    BSXFlags* pBSX = (BSXFlags*)apObject->GetExtraData(BSXFlags::pTag);
    return pBSX && pBSX->QFlame();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E0840 XB1.2.1 0x82214858 PC1.2 0x004E0840 PC1.1 0x004D52F0 PC1.0 0x004D54C0 XB1.0 ?.
UInt16 TESObjectREFR::GetAttachedAnimationSaveSize()
{
    if (m_Extra.GetSavedAttachedAnimation())
        return 0;
    NiAVObject* pobj3D = (NiAVObject*)m_spData3D;
    NiNode* pRoot = (NiNode*)pobj3D;
    NiControllerManager* pmanager = 0;
    if (pRoot && pRoot->m_kChildren.m_usSize > 0 && pRoot->m_kChildren.m_pBase[0] && pRoot->m_kChildren.m_pBase[0]->GetControllers())
        pmanager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI, pRoot->GetAt(0)->GetControllers());
    UInt16 isize = TESObjectREFR::GetControllerManagerSaveSize(pmanager);
    NiTimeController* pControllers = pRoot ? pRoot->GetControllers() : 0;
    UInt16 usOther = TESObjectREFR::GetControllerManagerSaveSize((NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI, pControllers));
    isize += usOther;
    return isize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DA760 XB1.2.1 0x82215050 PC1.2 0x004DA760 PC1.1 0x004D0200 PC1.0 0x004D0400 XB1.0 ?.
UInt16 TESObjectREFR::GetControllerManagerSaveSize(NiControllerManager* apManager)
{
    UInt16 isize = 2;
    if (apManager)
    {
        if (apManager->GetActive())
        {
            for (UInt32 i = 0; i < apManager->GetSequenceCount(); i++)
            {
                NiControllerSequence* pseq = apManager->m_kSequenceArray.GetAt(i);
                if (pseq && pseq->GetState())
                {
                    UInt32 n = strlen(pseq->GetName());
                    isize += (UInt16)(((BSAnimGroupSequence*)pseq)->GetSaveSize() + n + 1);
                }
            }
        }
    }
    return isize;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D7640 XB1.2.1 0x822194D0 PC1.2 0x004D7630 PC1.1 0x004CDC60 PC1.0 0x004CDE10 XB1.0 ?.
DoorTeleportData* TESObjectREFR::AddTeleport()
{
    DoorTeleportData* pTel = m_Extra.GetTeleport();
    if (!pTel)
    {
        pTel = new DoorTeleportData();
        this->m_Extra.SetTeleportPtr(pTel);
        AddChange(CHANGE_DOOR_EXTRA_TELEPORT);
    }
    return pTel;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DBF90 XB1.2.1 0x82219C60 PC1.2 0x004DBF90 PC1.1 0x004D1800 PC1.0 0x004D1A00 XB1.0 ?.
void TESObjectREFR::UpdateEnableStateChildrenFlagsRecursive()
{
    BSSimpleList<TESObjectREFR*>* plist = GetEnableStateChildList();
    if (!plist)
        return;
    do
    {
        TESObjectREFR* pref = plist->m_item;
        if (pref)
        {
            bool bdisable = GetDisabled();
            if (pref->GetEnableStateInverse())
                bdisable = !bdisable;
            UInt32 childFlags = pref->GetFormFlags();
            childFlags >>= 11;
            UInt8 bChildDisabled = (UInt8)childFlags;
            bChildDisabled &= 1;
            if (bChildDisabled != bdisable)
            {
                pref->SetDisabled(bdisable);
                pref->UpdateEnableStateChildrenFlagsRecursive();
            }
        }
        plist = plist->m_pkNext;
    } while (plist);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E4080 XB1.2.1 0x8221A098 PC1.2 0x004E4080 PC1.1 0x004DA3D0 PC1.0 0x004DA580 XB1.0 ?.
NiAVObject* TESObjectREFR::Load3D()
{
    bool bDisabled = GetDisabled();
    if (GetDelete() || bDisabled)
        return 0;
    NiPointer<NiNode> sp3D = (NiNode*)(NiAVObject*)m_spData3D;
    if (!sp3D && data.pObjectReference)
    {
        TESForm* pObject = data.pObjectReference;
        sp3D = (NiNode*)((TESBoundObject*)pObject)->Clone3D(this);
        Set3DSimple(sp3D);
        RemoveClonedNode(sp3D);
        if (sp3D)
        {
            Creature* pcreature = 0;
            if (IsActor())
            {
                BSStringT<char> newName;
                newName.SPrintF("(%08X) -> %s (%08X)", GetFormID(), GetFullName(), data.pObjectReference->GetFormID());
                sp3D->SetName(newName.m_data);
                if (data.pObjectReference->GetFormType() == CREA_ID)
                {
                    pcreature = (Creature*)this;
                    pcreature->SetRagDoll(pcreature->FindRagDoll((NiNode*)(NiAVObject*)m_spData3D));
                }
            }
            NiExtraData* pextraData = sp3D->GetExtraData(BSXFlags::pTag);
            BSXFlags* pBSX = (BSXFlags*)pextraData;
            if (pBSX && pBSX->QFlame())
            {
                if (!GetFireOff())
                    AddFlames(sp3D);
                else
                    RemoveFlames(sp3D);
            }
            else if (HasFlameNodeModel())
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                RandomizeFlames(sp3D, (float)((SInt32)Random() % 1000 / 100.0f));
#else
                RandomizeFlames(sp3D, (float)((SInt32)Random() % 1000 / 100.0));
#endif
            if (pObject->GetFormType() == WEAP_ID)
                RemoveScabard(sp3D);
            NiPoint3& rPos = data.Location;
            sp3D->SetTranslate(rPos);
            {
                sp3D->m_kLocal.m_Rotate = GetOrientation();
            }
            if (GetRefIgnoreFriendlyHits())
            {
                bhkWorld::Enable(sp3D, false, true, true);
                sp3D->Update(0.0f, false);
                sp3D->Update(0.0f, false);
                bhkWorld::Enable(sp3D, true, true, true);
                NiPoint3 kOffset = (rPos - sp3D->GetWorldBound().m_kCenter);
                rPos += kOffset;
                sp3D->SetTranslate(rPos);
            }
            bhkNiCollisionObject::ResetSim(sp3D, 1);
            NiExtraData* pdata = sp3D->GetExtraData("REF");
            TESObjectExtraData* pRefData = (TESObjectExtraData*)NiObject::DynamicCast(&TESObjectExtraData::ms_RTTI,
                pdata);
            if (pRefData)
                pRefData->pReference = this;
            else
                sp3D->AddExtraData(new TESObjectExtraData(this));
            BSShaderManager::SetObjectType(sp3D);
            if (data.pObjectReference == pDoorMarker || data.pObjectReference == pTravelMarker)
                sp3D->m_uFlags |= 1;
            if (GetObjectReference()->GetFormType() == NPC__ID)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            {
                // 1.0/1.1: hide the NPC until its facegen head is built (removed in 1.2, the dead fetch stayed).
                TESNPC* pNPC = (TESNPC*)GetObjectReference();
                if (pNPC && !pNPC->HasHeadModels() && BSFaceGenManager::GetUseMultiThreading())
                    sp3D->m_uFlags |= 1;
            }
#else
                GetObjectReference();
#endif
            ExtraDataList* pExtraList = &m_Extra;
            if (GetTeleport() && GetTeleport()->GetTeleportCell())
                GetTeleport()->GetTeleportCell()->SetLowestProcessToMiddleLow(true);
            InitAnimation();
            float fphase = TESObjectREFR::GetScale();
            sp3D->SetScale(fphase);
            sp3D->UpdateNodeBound();
            if (IsActor() && data.pObjectReference->GetFormType() == NPC__ID)
            {
                BSFaceGenAnimationData* panimdata = GetFaceAnimationData(0);
                if (panimdata)
                    panimdata->SetDead(IsDead(false), true);
                ((TESNPC*)data.pObjectReference)->FixNPCNormals((Actor*)this);
            }
            sp3D->UpdateProperties();
            if (IsActor())
            {
                Actor* pActor = (Actor*)this;
                pActor->InitLightingPropertyPtr((NiNode*)(NiAVObject*)m_spData3D);
                BaseProcess* pCurrent = pActor->pCurrentProcess;
                HighProcess* pprocess = pCurrent && !pCurrent->GetProcessLevel() ? (HighProcess*)pActor->pCurrentProcess : 0;
                if (pprocess)
                {
                    pprocess->InitBoneLOD(pActor);
                    pprocess->ClearFaceAnimationData();
                }
                if (pcreature)
                    pcreature->CheckMissingLimbs();
                if (IsDead(false) && GetAnimation() && GetAnimation()->GroupLoaded(0x20))
                {
                    Animation* panim = GetAnimation();
                    panim->ClearGroup(AGS_WHOLE_BODY, 0.0f);
                    panim->ForceSection(AGS_LOWER_BODY, 0x20, AGA_NONE, 0.0f, -1);
                    BSAnimGroupSequence* pseq = (BSAnimGroupSequence*)panim->GetCurrentSequence(AGS_LOWER_BODY);
                    if (pseq)
                    {
                        if (!pActor->HasRagDoll())
                        {
                            pseq->SetOffset(pseq->GetEndKeyTime());
                            panim->Update(this, 0.0f, pseq->GetEndKeyTime());
                            panim->UpdateMovement(this);
                        }
                        else
                        {
                            panim->Update(this, 0.0f, pseq->GetAnimGroup()->GetTime(AGA_STOP));
                            panim->UpdateMovement(this);
                            NiMatrix3 rot;
                            rot.MakeZRotation(data.Angle.z);
                            NiPoint3 dr;
                            dr.x = 0.0f;
                            dr.y = 1.0f;
                            dr.z = 0.0f;
                            dr = rot * dr;
                            bhkBlendController::DoKnockDown(sp3D, dr, true, 0.0f, false);
                        }
                    }
                }
                if (IsDead(false) || IsKnockedOut())
                    RestoreRagDollData(0);
            }
            pExtraList->RestoreSavedAnimationData(this);
        }
    }
    return sp3D;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D88F0 XB1.2.1 0x82220AD0 PC1.2 0x004D88E0 PC1.1 0x004CEB10 PC1.0 0x004CECC0 XB1.0 ?.
ItemChange* TESObjectREFR::GetInventoryItem(SInt32 aiIndex, bool abBarter)
{
    ItemChange* pResult = 0;
    TESContainer* pCont = HasContainer();
    if (pCont)
    {
        InventoryChanges* pinventory;
        if (abBarter)
            pinventory = pDataHandler->GetBarterContainer();
        else
            pinventory = InventoryChanges::GetInventoryChanges(this, pCont);
        pResult = pinventory->GetItembyIndex(aiIndex);
    }
    return pResult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DD130 XB1.2.1 0x8221E5E0 PC1.2 0x004DD130 PC1.1 0x004D2100 PC1.0 0x004D2300 XB1.0 ?.
void TESObjectREFR::SetLight(NiPointLight* pLight)
{
    REFR_LIGHT* light = new REFR_LIGHT();
    light->spLight = pLight;
    light->fWantDimmer = 1.0f;
    m_Extra.SetLightPtr(light);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D7FE0 XB1.2.1 ? PC1.2 0x004D7FD0 PC1.1 0x004D6390 PC1.0 0x004D6550 XB1.0 ?.
void TESObjectREFR::SetSpellEffectLight(NiPointLight* pLight)
{
    REFR_LIGHT* light = new REFR_LIGHT();
    light->spLight = pLight;
    light->fWantDimmer = 1.0f;
    m_Extra.SetSpellEffectLightPtr(light);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DDC40 XB1.2.1 0x822206F8 PC1.2 0x004DDC40 PC1.1 0x004D2A90 PC1.0 0x004D2C60 XB1.0 ?.
void TESObjectREFR::AddReferenceItem(TESObjectREFR* apObject, SInt32 aiNumber, bool abFlag, bool abWearit)
{
    TESContainer* pCont = HasContainer();
    if (!pCont)
        return;
    Script::SetActionFlag((TESForm*)this, &apObject->m_Extra, 1);
    InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, pCont);
    pinventory->AddItem(apObject, aiNumber, abFlag, abWearit);
    if (apObject->GetRefPersists())
    {
        apObject->m_Extra.SetReferencePointer(this);
        apObject->AddChange(CHANGE_REFR_ALL_EXTRA);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D8FB0 XB1.2.1 0x82221EE8 PC1.2 0x004D8FB0 PC1.1 0x004CF120 PC1.0 0x004CF2D0 XB1.0 ?.
float TESObjectREFR::GetWeightInContainer()
{
    float famount = 0.0f;
    if (HasContainer())
    {
        InventoryChanges* pinventory = m_Extra.GetContainerChanges();
        if (pinventory)
            famount = pinventory->GetInventoryWeight();
        else
            famount = HasContainer()->GetContainerWeight();
    }
    if (IsActor() && this != (TESObjectREFR*)pPlayer)
    {
        if (famount > ((Actor*)this)->GetMaxEncumbrance())
            famount = ((Actor*)this)->GetMaxEncumbrance();
    }
    return famount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DE1C0 XB1.2.1 0x82222A08 PC1.2 0x004DE1C0 PC1.1 0x004D6A80 PC1.0 0x004D6C40 XB1.0 ?.
bool TESObjectREFR::RemoveFlames(NiNode* apNode)
{
    if (!apNode)
        return false;
    bool bflameRemoved = false;
    const char* pname = apNode->GetName();
    if (pname)
    {
        if (!_strnicmp(pname, "FlameNode", 9))
        {
            bhkWorld::RemoveObjects(apNode, true, true);
            TESForm* pForm;
            if (isdigit(pname[9]))
                pForm = TESForm::GetFormByNumericID(pname[9] - 0x12);
            else if (isalpha(pname[9]))
                pForm = TESForm::GetFormByNumericID(tolower(pname[9]) - 0x39);
            else
                pForm = 0;
            if (pForm && ((TESObjectSTAT*)pForm)->GetModelLength() && apNode->GetChildCount())
            {
                SetDeviceThreadMode(3);
                ((TESObject*)pForm)->UnClone3D(0);
                apNode->m_kChildren.RemoveAll();
                SetDeviceThreadMode(2);
                bflameRemoved = true;
            }
        }
        else if (!_stricmp(pname, "FlameCap"))
            apNode->SetAppCulled(true);
    }
    for (UInt32 n = 0; n < apNode->GetArrayCount(); ++n)
    {
        NiAVObject* pobj = apNode->GetAt(n);
        if (NiIsExactKindOf(NiNode, pobj) && RemoveFlames((NiNode*)pobj))
            bflameRemoved = true;
    }
    return bflameRemoved;
}


#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.0/1.1 hold the Clone3D nodes as children of a global node, not in an NiTArray.
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AF2600 PC1.0 0x00ADA880 XB1.0 ?. Name src: inferred
extern NiNode g_kClonedNodeRoot;
#endif

// Name src: inferred.
// FUNCTION PC1.2.1 0x004D9800 XB1.2.1 0x821E5048 PC1.2 0x004D9800 PC1.1 0x004AA660 PC1.0 0x004AA850 XB1.0 ?.
void RemoveClonedNode(NiNode* node)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    g_kClonedNodeRoot.DetachChild(node);  // 1.0/1.1: NiNode::DetachChild (1.0 0x701F40)
#else
    NiPointer<NiAVObject> spNode = node;
    TESBoundObject::spNodeA.Remove(spNode);
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DB900 XB1.2.1 0x82218808 PC1.2 0x004DB900 PC1.1 0x004D11C0 PC1.0 0x004D13C0 XB1.0 ?.
void TESObjectREFR::RemoveOwner()
{
    m_Extra.SetOwnership(0);
    this->m_Extra.SetGlobal(0);
    m_Extra.SetRank(-1);
    AddChange(CHANGE_OBJECT_EXTRA_OWNER | CHANGE_OBJECT_EXTRA_GLOBAL | CHANGE_OBJECT_EXTRA_RANK);
    DoorTeleportData* ptel = m_Extra.GetTeleport();
    if (ptel && ptel->GetLinkedDoor())
    {
        ptel->GetLinkedDoor()->GetExtra()->SetOwnership(0);
        ptel->GetLinkedDoor()->GetExtra()->SetGlobal(0);
        ptel->GetLinkedDoor()->GetExtra()->SetRank(-1);
        ptel->GetLinkedDoor()->AddChange(CHANGE_OBJECT_EXTRA_OWNER | CHANGE_OBJECT_EXTRA_GLOBAL | CHANGE_OBJECT_EXTRA_RANK);
    }
}

// FUNCTION PC1.2.1 0x004D9A70 XB1.2.1 0x82210AA8 PC1.2 0x004D9A70 PC1.1 0x004D4150 PC1.0 0x004D4320 XB1.0 ?.
TESObjectREFR::TESObjectREFR()
{
    SetFormType(REFR_ID);
    TESObjectREFR::InitializeData();
#if OBLIVION_VERSION < OBLIVION_1_2_0416
    // 1.0 through 1.2.0214 clear only the base form; 1.2.0416 also clears the angle and location.
    data.pObjectReference = 0;
#else
    // OBJ_REFR data (base form, angle, location) cleared as one block; scale is set by InitializeData.
    memset(&data, 0, sizeof(OBJ_REFR));
#endif
    pParentCell = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D7040 XB1.2.1 0x82216EA0 PC1.2 0x004D7030 PC1.1 0x004CD660 PC1.0 0x004CD810 XB1.0 ?.
void TESObjectREFR::SetRefPersists(bool abVal)
{
    TESObjectCELL* pcell = GetSaveParentCell();
    UInt32 uiFlags = GetFormFlags();
    if (abVal)
        uiFlags |= kFlags_Persistent;
    else
        uiFlags &= ~kFlags_Persistent;
    this->SetFormFlags(uiFlags);
    if (abVal)
    {
        AddChange(CHANGE_FORM_FLAGS);
        if (pcell && !pcell->GetInterior() && !pcell->TESForm::GetQuestObject())
        {
            TESWorldSpace* pworld = pcell->GetWorldSpace();
            pworld->AddPersistentRef(this);
        }
    }
    else if (pcell && pcell->TESForm::GetQuestObject())
    {
        TESWorldSpace* pworld = pcell->GetWorldSpace();
        pworld->RemovePersistentRef(this);
        SetAltered(true);
    }
}

// Attaches a script and a fresh copy of its variables to an extra data list.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void AttachScript(ExtraDataList& arList, Script* apScript)
{
    if (apScript)
    {
        arList.SetScript(apScript);
        arList.SetScriptLocals(apScript->CloneLocals());
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D70E0 XB1.2.1 0x82216FB8 PC1.2 0x004D70D0 PC1.1 0x004CD700 PC1.0 0x004CD8B0 XB1.0 ?.
void TESObjectREFR::InitScript()
{
    if (GetDelete())
        return;
    ExtraScript* pExtra = (ExtraScript*)m_Extra.GetExtraData(EXTRA_SCRIPT);
    if (pExtra && pExtra->pScript)
        return;
    TESForm* pObj = GetTemplateActorBase();
    if (!pObj)
        pObj = GetObjectReference();
    TESScriptableForm* pScriptable = dynamic_cast<TESScriptableForm*>(pObj);
    Script* pScript = pScriptable ? pScriptable->GetFormScript() : 0;
    AttachScript(m_Extra, pScript);
    TESContainer* pCont = HasContainer();
    if (pCont)
    {
        InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, pCont);
        pinventory->InitScripts();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DE3C0 XB1.2.1 0x82222D70 PC1.2 0x004DE3C0 PC1.1 0x004D3150 PC1.0 0x004D3320 XB1.0 ?.
void TESObjectREFR::RandomizeFlames(NiAVObject* apObj, float afPhase)
{
    if (!apObj)
        return;
    for (NiTimeController* pcont = apObj->GetControllers(); pcont; pcont = pcont->GetNext())
        pcont->SetPhase(afPhase);
    NiProperty* pprop = apObj->GetProperty(NiProperty::TEXTURING);
    if (pprop)
    {
        for (NiTimeController* pcont = pprop->GetControllers(); pcont; pcont = pcont->GetNext())
            pcont->SetPhase(afPhase);
    }
    NiNode* pnode = apObj->IsNode();
    if (pnode)
    {
        for (UInt32 n = 0; n < pnode->GetArrayCount(); n++)
            {
                NiAVObject* pobj = pnode->GetAt(n);
                RandomizeFlames(pobj, afPhase);
            }
    }
}

// GLOBAL PC1.2.1 0x00A32048 XB1.2.1 0x82082DBC PC1.2 0x00A32070 PC1.1 0x00A0BE80 PC1.0 0x009FB12C XB1.0 ?. Name src: inferred
extern const float g_fFloatMax;

// Whether the base form is a horse creature.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D74D0 XB1.2.1 0x82218E88 PC1.2 0x004D74C0 PC1.1 0x004CDAE0 PC1.0 0x004CDC90 XB1.0 ?.
inline bool TESObjectREFR::IsHorse()
{
    if (data.pObjectReference && GetObjectReference()->GetFormType() == CREA_ID)
    {
        TESCreature* pcrea = (TESCreature*)GetObjectReference();
        if (pcrea && pcrea->Data.eType == 4)
            return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D7C50 XB1.2.1 0x8221AE28 PC1.2 0x004D7C40 PC1.1 0x004CE210 PC1.0 0x004CE3C0 XB1.0 ?.
NiMatrix3 TESObjectREFR::MultipleMatrixByRace(NiMatrix3& apRotIn, bool abInverse)
{
    TESForm* pBase = data.pObjectReference;
    if (pBase && pBase->GetFormType() == NPC__ID)
    {
        TESNPC* pnpc = (TESNPC*)pBase;
        TESRace* prace = pnpc->GetFormRace();
        if (prace)
        {
            NiMatrix3 mod = NiMatrix3::ZERO;
            SEX esex = ((TESActorBase*)pBase)->GetSex();
            if (abInverse)
            {
                mod.SetEntry(0, 0, 1.0f / prace->GetWeight(esex));
                mod.SetEntry(1, 1, mod.GetEntry(0, 0));
                mod.SetEntry(2, 2, 1.0f / prace->GetHeight(esex));
            }
            else
            {
                mod.SetEntry(0, 0, prace->GetWeight(esex));
                mod.SetEntry(1, 1, mod.GetEntry(0, 0));
                mod.SetEntry(2, 2, prace->GetHeight(esex));
            }
            apRotIn = apRotIn * mod;
        }
    }
    return apRotIn;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D7E90 XB1.2.1 0x8221E1D8 PC1.2 0x004D7E80 PC1.1 0x004D1F50 PC1.0 0x004D2150 XB1.0 ?.
float TESObjectREFR::GetDistanceFromReference(TESObjectREFR* apRef, bool abDisabled)
{
    float fretval = g_fFloatMax;
    if (apRef)
    {
        UInt32 uiFlags = apRef->GetFormFlags();
        uiFlags >>= 11;
        if ((UInt8(uiFlags) & 1) && !abDisabled)
            return fretval;
        if (apRef->GetDelete())
            return fretval;
        bool bSame = false;
        bool bInterior = apRef->pParentCell && pParentCell && (apRef->pParentCell->GetInterior() || pParentCell->GetInterior());
        if (bInterior && this->pParentCell == apRef->pParentCell)
            bSame = true;
        else if (!bInterior && GetWorldSpace() == apRef->GetWorldSpace() && GetWorldSpace() && apRef->GetWorldSpace())
            bSame = true;
        if (bSame)
            fretval = GetDistanceFromPoint(*((NiPoint3*)&apRef->GetLocationOnReference()));
    }
    return fretval;
}

// First child of a door root node.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline NiAVObject* GetDoorFirstChild(NiNode* apRoot)
{
    if (apRoot->GetArrayCount() > 0)
        return apRoot->GetAt(0);
    return 0;
}

// Opens or closes a door, playing its Open/Close sequence or jumping to its end.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DE460 XB1.2.1 0x82222E50 PC1.2 0x004DE460 PC1.1 0x004D31E0 PC1.0 0x004D33B0 XB1.0 ?.
void TESObjectREFR::SetDoorOpenState(bool abOpen, bool abSnap)
{
    if (!GetObjectReference() || GetObjectReference()->GetFormType() != DOOR_ID)
        return;
    if (abOpen)
        ClearAction(OBJECT_ACTION_OPEN_DOOR);
    else
        SetAction(OBJECT_ACTION_OPEN_DOOR);
    NiAVObject* ptopav = (NiNode*)Get3D() ? GetDoorFirstChild((NiNode*)Get3D()) : 0;
    NiTimeController* pCtrl = ptopav ? ptopav->GetControllers() : 0;
    NiControllerManager* pmanager = NiDynamicCast(NiControllerManager, pCtrl);
    if (pmanager)
    {
        NiControllerSequence* pOut;
        NiControllerSequence* popenseq = pmanager->m_kStringMap.GetAt("Open", pOut) ? pOut : 0;
        NiControllerSequence* pcloseseq = pmanager->m_kStringMap.GetAt("Close", pOut) ? pOut : 0;
        if (!popenseq || !pcloseseq)
            return;
        NiControllerSequence* pseqtoplay;
        NiControllerSequence* pseqtostop;
        if (abOpen)
        {
            pseqtoplay = popenseq;
            pseqtostop = pcloseseq;
        }
        else
        {
            pseqtoplay = pcloseseq;
            pseqtostop = popenseq;
        }
        pmanager->SetActive(true);
        pseqtostop->Deactivate(0.0f, false);
        if (abSnap)
        {
            pmanager->ActivateSequence(pseqtostop, 0, false, 1.0f, 0.0f, 0);
            pseqtostop->SetOffset(-NI_INFINITY);
            float fTime = pseqtoplay->GetBeginKeyTime();
            Get3D()->Update(fTime, true);
            pseqtostop->Deactivate(0.0f, false);
            SetLastFinishedSequence(pseqtoplay->m_pcName);
            bhkNiCollisionObject::ResetSim(Get3D(), 1);
        }
        else
        {
            pmanager->ActivateSequence(pseqtoplay, 0, false, 1.0f, 0.0f, 0);
            pseqtoplay->SetOffset(-NI_INFINITY);
            float fTime = pseqtoplay->GetBeginKeyTime();
            Get3D()->Update(fTime, true);
        }
    }
    else if (abOpen)
        SetLastFinishedSequence("Open");
    else
        SetLastFinishedSequence("Close");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DE660 XB1.2.1 0x822230C0 PC1.2 0x004DE660 PC1.1 0x004D33C0 PC1.0 0x004D3590 XB1.0 ?.
DOOR_OPEN_STATE TESObjectREFR::GetDoorOpenState()
{
    DOOR_OPEN_STATE iretval = DOOR_NONE;
    {
        if (GetObjectReference() && GetObjectReference()->GetFormType() == DOOR_ID)
        {
            bool bopen = GetAction(OBJECT_ACTION_OPEN_DOOR);
            iretval = bopen ? DOOR_OPEN : DOOR_CLOSED;
            NiNode* pNode;
            NiAVObject* ptopav = ((NiNode*)Get3D() && (pNode = (NiNode*)Get3D())->GetArrayCount() > 0) ? (NiAVObject*)pNode->m_kChildren.m_pBase[0] : 0;
            NiTimeController* pCtrl = ptopav ? ptopav->GetControllers() : 0;
            NiControllerManager* pmanager = NiDynamicCast(NiControllerManager, pCtrl);
            if (pmanager)
            {
                NiControllerSequence* pOpenOut;
                NiControllerSequence* pCloseOut;
                NiControllerSequence* popenseq = pmanager->m_kStringMap.GetAt("Open", pOpenOut) ? pOpenOut : 0;
                NiControllerSequence* pcloseseq = pmanager->m_kStringMap.GetAt("Close", pCloseOut) ? pCloseOut : 0;
                if (popenseq && pcloseseq)
                {
                    if (popenseq->GetState() == 1)
                        iretval = DOOR_OPENING;
                    else if (pcloseseq->GetState() == 1)
                        iretval = DOOR_CLOSING;
                }
            }
        }
    }
    return iretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DE770 XB1.2.1 0x82223250 PC1.2 0x004DE770 PC1.1 0x004D34D0 PC1.0 0x004D36A0 XB1.0 ?.
bool TESObjectREFR::IsAnOwner(Actor* pOwner, bool busefaction)
{
    bool bretval = false;
    if (GetOwner())
    {
        TESForm* pownership = GetOwner();
        SInt32 irank = GetOwnershipRank();
        TESGlobal* pglobal = GetOwnershipGlobal();
        if (pownership && pOwner)
        {
            bretval = true;
            TESBoundObject* pbase = (TESBoundObject*)pOwner->GetTemplateActorBase();
            if (!pbase)
                pbase = pOwner->GetObjectReference();
            TESActorBase* pactorbase = 0;
            ENUM_FORM_ID eType = (ENUM_FORM_ID)pbase->GetFormType();
            if (eType >= NPC__ID && eType <= CREA_ID)
                pactorbase = dynamic_cast<TESActorBase*>(pbase);
            if (pownership != pbase)
            {
                TESFaction* pfac = 0;
                if (pownership->GetFormType() == FACT_ID)
                    pfac = (TESFaction*)pownership;
                if (!pfac || !busefaction)
                {
                    if (!pglobal || pglobal->GetValue() == 0.0f)
                        bretval = false;
                }
                if (pfac && pactorbase)
                {
                    if (pactorbase->GetFactionRank(pfac, pOwner == (Actor*)pPlayer) < irank)
                        bretval = false;
                }
            }
        }
    }
    return bretval;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D96F0 XB1.2.1 0x822247E0 PC1.2 0x004D96F0 PC1.1 0x004CF280 PC1.0 0x004CF430 XB1.0 ?.
NiAVObject* TESObjectREFR::GetActorBone(NiAVObject* apRoot, char* apSearch)
{
    char horseString[0x40];
    if (IsHorse())
    {
        strcpy(horseString, apSearch);
        horseString[4] = '2';
        return (NiAVObject*)BSUtilities::GetObjectByName(apRoot, horseString);
    }
    NiAVObject* pobj = (NiAVObject*)BSUtilities::GetObjectByName(apRoot, apSearch);
    if (!pobj)
    {
        strcpy(horseString, apSearch);
        horseString[4] = '2';
        pobj = (NiAVObject*)BSUtilities::GetObjectByName(apRoot, horseString);
    }
    return pobj;
}

// GLOBAL PC1.2.1 0x00B35EF4 XB1.2.1 ? PC1.2 0x00B35EF4 PC1.1 0x00AF3784 PC1.0 0x00ADB504 XB1.0 ?. Name src: inferred
extern NiPoint3 g_kBoundMax;

// Writes the center of the BBX bound of an object.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DC4B0 XB1.2.1 0x8221B140 PC1.2 0x004DC4B0 PC1.1 0x004D1BB0 PC1.0 0x004D1DB0 XB1.0 ?.
NiPoint3 TESObjectREFR::GetBoundMax(NiAVObject* apObj)
{
    if (apObj)
    {
        NiExtraData* pextraData = apObj->GetExtraData(BSBound::pTag);
        if (pextraData)
        {
            g_kBoundMax.x = ((BSBound*)pextraData)->GetExtents().x;
            g_kBoundMax.y = ((BSBound*)pextraData)->GetExtents().y;
            g_kBoundMax.z = ((BSBound*)pextraData)->GetExtents().z;
            g_kBoundMax.x = ((BSBound*)pextraData)->GetCenter().x + g_kBoundMax.x;
            g_kBoundMax.y = ((BSBound*)pextraData)->GetCenter().y + g_kBoundMax.y;
            g_kBoundMax.z = ((BSBound*)pextraData)->GetCenter().z + g_kBoundMax.z;
            return g_kBoundMax;
        }
    }
    return NiPoint3::ZERO;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DA0A0 XB1.2.1 0x82211D70 PC1.2 0x004DA0A0 PC1.1 0x004CFAF0 PC1.0 0x004CFCF0 XB1.0 ?.
TESForm* TESObjectREFR::CreateDuplicateForm(bool abCreateEditorID, NiTPointerMap<TESForm*, TESForm*>* apCopyMap)
{
    ExtraTeleport* ptelextra = dynamic_cast<ExtraTeleport*>(m_Extra.GetExtraData(EXTRA_TELEPORT));
    if (ptelextra)
        this->m_Extra.RemoveExtra(ptelextra, false);
    ExtraEnableStateParent* penableextra = dynamic_cast<ExtraEnableStateParent*>(m_Extra.GetExtraData(EXTRA_ENABLESTATEPARENT));
    if (penableextra)
        m_Extra.RemoveExtra(penableextra, false);
    ExtraRandomTeleportMarker* ptelmarkerextra = dynamic_cast<ExtraRandomTeleportMarker*>(m_Extra.GetExtraData(EXTRA_TELEPORTMARKER));
    if (ptelmarkerextra)
        m_Extra.RemoveExtra(ptelmarkerextra, false);
    ExtraMerchantContainer* pmerchextra = dynamic_cast<ExtraMerchantContainer*>(m_Extra.GetExtraData(EXTRA_MERCHANTCONTAINER));
    if (pmerchextra)
        m_Extra.RemoveExtra(pmerchextra, false);
    ExtraTravelHorse* phorseextra = dynamic_cast<ExtraTravelHorse*>(m_Extra.GetExtraData(EXTRA_TRAVELHORSE));
    if (phorseextra)
        m_Extra.RemoveExtra(phorseextra, false);
    TESObjectCELL* pparentcell = pParentCell;
    SetParentCell(0);
    TESObjectREFR* pdupref = dynamic_cast<TESObjectREFR*>(TESForm::CreateDuplicateForm(false, apCopyMap));
    if (ptelextra)
        m_Extra.AddExtra(ptelextra);
    if (penableextra)
        m_Extra.AddExtra(penableextra);
    if (ptelmarkerextra)
        m_Extra.AddExtra(ptelmarkerextra);
    if (pmerchextra)
        m_Extra.AddExtra(pmerchextra);
    if (phorseextra)
        m_Extra.AddExtra(phorseextra);
    SetParentCell(pparentcell);
    pdupref->Set3D(0);
    TESObjectCELL* pDuplicateCell = pdupref->GetSaveParentCell();
    pdupref->iFormFlags &= ~0x400;
    if (pDuplicateCell && pDuplicateCell->TESForm::GetQuestObject())
    {
        TESWorldSpace* pWorld = pDuplicateCell->GetWorldSpace();
        pWorld->RemovePersistentRef(pdupref);
        pdupref->SetAltered(true);
    }
    return pdupref;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DA2A0 XB1.2.1 ? PC1.2 0x004DA2A0 PC1.1 0x004CFD70 PC1.0 0x004CFF70 XB1.0 ?.
const char* TESObjectREFR::GetFullName()
{
#ifdef XENON
    return TESFullName::GetFullName(data.pObjectReference);
#else
    TESForm* form = data.pObjectReference;
    TESFullName* pFullName = dynamic_cast<TESFullName*>(form);
    if (pFullName)
        return pFullName->GetFullName();
    return "";
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DF6A0 XB1.2.1 0x82212A68 PC1.2 0x004DF6A0 PC1.1 0x004D6F30 PC1.0 0x004D70F0 XB1.0 ?.
void TESObjectREFR::GetFormDetailedString(BSStringT<char>& aString)
{
    char pbasestring[0x104];
    char pworldstring[0x104];
    char pcellstring[0x104];
    pbasestring[0] = 0;
    TESBoundObject*pbase = GetObjectReference();
    if (pbase)
        sprintf(pbasestring, " to %s form '%s' (%08X)", TESForm::GetFormTypeString(pbase->GetFormType()),
            pbase->GetFormEditorID(), pbase->GetFormID());
    pworldstring[0] = 0;
    TESObjectCELL* pcell = pParentCell;
    if (!pcell)
        pcell = GetSaveParentCell();
    if (pcell)
    {
        TESWorldSpace* pworld = pcell->GetWorldSpace();
        if (pworld)
            sprintf(pworldstring, " in WorldSpace '%s' (%08X)", pworld->GetFormEditorID(), pworld->GetFormID());
    }
    TESObjectCELL* pOwnCell = this->pParentCell;
    pcellstring[0] = 0;
    if (pOwnCell)
    {
        if (pOwnCell->GetInterior())
            { UInt32 uiID = pOwnCell->GetFormID(); sprintf(pcellstring, " in Cell '%s' (%08X)", pOwnCell->GetFormEditorID(), uiID); }
        else
        {
            sprintf(pcellstring, " in Cell '%s' (%08X) (%i, %i)", pOwnCell->GetFormEditorID(), pOwnCell->GetFormID(),
                pOwnCell->GetDataX(), pOwnCell->GetDataY());
        }
    }
    aString.SPrintF("%s Form '%s' (%08X)%s%s%s", TESForm::GetFormTypeString(cFormType), "", GetFormID(), pbasestring,
        pcellstring, pworldstring);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E2BF0 XB1.2.1 0x822136E0 PC1.2 0x004E2BF0 PC1.1 0x004D70A0 PC1.0 0x004D7260 XB1.0 ?.
UInt16 TESObjectREFR::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = TESForm::GetSaveSize(aiFlags);
    UInt16 base = isize;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize += 6;
    if (aiFlags & CHANGE_REFR_INVENTORY)
        {
            InventoryChanges* pinventory = m_Extra.GetContainerChanges();
            isize += pinventory->GetSaveSize();
        }
    if ((aiFlags & CHANGE_REFR_EXTRA_MASK) || IsActor())
        isize += this->m_Extra.GetSaveSize(aiFlags, this);
    if ((aiFlags & CHANGE_REFR_ANIMATION) && !IsActor())
        isize += GetAttachedAnimationSaveSize() + 2;
    if (aiFlags & CHANGE_REFR_HAVOK_MOVE)
        isize += GetHavokDataSaveSize(0) + 2;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x43 && (aiFlags & CHANGE_REFR_SCALE))
        isize += 4;
    LOG_SAVE_SIZE(isize - base, OBLIVION_SRC_LINE(0x6E2, 0x6D4, 0x6D4), "..\\TES Shared\\TESObjectREFR.cpp");
    return isize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E2D60 XB1.2.1 0x822138A8 PC1.2 0x004E2D60 PC1.1 0x004D71D0 PC1.0 0x004D7390 XB1.0 ?.
void TESObjectREFR::SaveGame(UInt32 aiFlags)
{
    TESForm::SaveGame(aiFlags);
    SAVE_BLOCK_BEGIN_LOG();
    if (aiFlags & CHANGE_REFR_INVENTORY)
        {
            InventoryChanges* pinventory = m_Extra.GetContainerChanges();
            pinventory->SaveGame();
        }
    if ((aiFlags & CHANGE_REFR_EXTRA_MASK) || IsActor())
        this->m_Extra.SaveGame(aiFlags, this);
    if ((aiFlags & CHANGE_REFR_ANIMATION) && !IsActor())
    {
        UInt16 isize = GetAttachedAnimationSaveSize();
        TESForm::SaveGameData(&isize, 2);
        if ((UInt16)isize)
            SaveAttachedAnimation();
    }
    if (aiFlags & CHANGE_REFR_HAVOK_MOVE)
    {
        HavokSaveData havokSaveData;
        UInt16 isize = GetHavokDataSaveSize(&havokSaveData);
        TESForm::SaveGameData(&isize, 2);
        if ((UInt16)isize)
            SaveHavokData(&havokSaveData);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x43 && (aiFlags & CHANGE_REFR_SCALE))
        TESForm::SaveGameData(&fRefScale, 4);
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x713, 0x705, 0x705), "..\\TES Shared\\TESObjectREFR.cpp");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D6F00 XB1.2.1 ? PC1.2 0x004D6F10 PC1.1 0x004CD4F0 PC1.0 0x004CD6B0 XB1.0 ?.
void TESObjectREFR::SetDroppedRef(bool abVal)
{
    UInt32 uiFlags = GetFormFlags();
    if (abVal)
    {
        this->SetFormFlags(uiFlags | 0x100);
        return;
    }
    iFormFlags = uiFlags & ~0x100;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E0D90 XB1.2.1 0x82218028 PC1.2 0x004E0D90 PC1.1 0x004D5920 PC1.0 0x004D5AF0 XB1.0 ?.
void TESObjectREFR::EndSequence(NiControllerSequence* apSequence)
{
    SInt32 eType = data.pObjectReference->GetFormType();
    if (eType != 0x12 && eType != 0x18)
        return;
    const char* pName = apSequence->m_pcName;
    if (_stricmp(pName, animGroupInfo[18].pName))
        return;
    TESObjectCELL* pCell = pParentCell;
    if (!pCell)
        return;
    bhkWorld* pWorld;
    if (pCell->GetInterior())
        pWorld = pCell->ExtraData.GetBHKWorld();
    else
        pWorld = TESObjectCELL::spExteriorWorld;
    if (!pWorld)
        return;
    pCell = this->pParentCell;
    if (pCell->GetInterior())
        pCell->ExtraData.GetBHKWorld();
    bhkWorld::SetMotion(Get3D(), hkMotion::MOTION_DYNAMIC, true, false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7630 XB1.2.1 0x82219488 PC1.2 0x004D7620 PC1.1 0x004CDC50 PC1.0 0x004CDE00 XB1.0 ?.
DoorTeleportData* TESObjectREFR::GetTeleport()
{
    return m_Extra.GetTeleport();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7990 XB1.2.1 0x82219968 PC1.2 0x004D7980 PC1.1 0x004CDF90 PC1.0 0x004CE140 XB1.0 ?.
TESObjectREFR* TESObjectREFR::GetEnableStateParent()
{
    return m_Extra.GetEnableStateParent();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D79B0 XB1.2.1 ? PC1.2 0x004D79A0 PC1.1 0x004CDFB0 PC1.0 0x004CE160 XB1.0 ?.
TESWorldSpace* TESObjectREFR::GetPackageStartLocationWorld()
{
    WORLD_LOCATION* pLoc = m_Extra.GetPackageStartLocation();
    if (pLoc)
    {
        TESForm* pForm = pLoc->pLocationForm;
        if (pForm && pForm->GetFormType() == WRLD_ID)
            return (TESWorldSpace*)pForm;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D79D0 XB1.2.1 ? PC1.2 0x004D79C0 PC1.1 0x004CDFD0 PC1.0 0x004CE180 XB1.0 ?.
TESObjectCELL* TESObjectREFR::GetPackageStartLocationInteriorCell()
{
    WORLD_LOCATION* pLoc = m_Extra.GetPackageStartLocation();
    if (pLoc)
    {
        TESForm* pForm = pLoc->pLocationForm;
        if (pForm && pForm->GetFormType() == CELL_ID)
            return (TESObjectCELL*)pForm;
    }
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D79F0 XB1.2.1 0x82219E28 PC1.2 0x004D79E0 PC1.1 0x004CDFF0 PC1.0 0x004CE1A0 XB1.0 ?.
const NiPoint3& TESObjectREFR::GetPackageStartLocationCoord()
{
    WORLD_LOCATION* pLoc = m_Extra.GetPackageStartLocation();
    if (pLoc)
        return pLoc->locPt;
    return GetLocationOnReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D6640 XB1.2.1 0x8221E0C8 PC1.2 0x004D66B0 PC1.1 0x004CE2D0 PC1.0 0x004CE480 XB1.0 ?.
CPP_INLINE void TESObjectREFR::MarkAsDeleted()
{
    SetDelete(true);
    SetAltered(true);
    Set3D(0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DDB00 XB1.2.1 0x82220490 PC1.2 0x004DDB00 PC1.1 0x004D2950 PC1.0 0x004D2B20 XB1.0 ?.
void TESObjectREFR::ResetInventory(bool abLeveledOnly)
{
    if (!pSaveLoadGame->GetLoading() && HasQuestObject())
        abLeveledOnly = true;
    TESContainer* pcont = HasContainer();
    if (pcont)
    {
        InventoryChanges* pinventory;
        if (abLeveledOnly)
        {
            pinventory = InventoryChanges::GetInventoryChanges(this, pcont);
            pinventory->RemoveDefaultLeveledItems();
        }
        else
        {
            m_Extra.RemoveContainerChanges();
            pinventory = InventoryChanges::GetInventoryChanges(this, pcont);
        }
        if (IsActor())
            ((Actor*)this)->ClearProcessItems();
        pinventory->InitLeveledItems();
        pinventory->InitScripts();
        BSSimpleList<ItemChange*>* pEntries = pinventory->pListofChanges;
        if (pEntries->IsEmpty())
            m_Extra.RemoveContainerChanges();
        BSSimpleList<TESObjectREFR*>* pdroplist = this->m_Extra.GetDroppedItemList();
        if (pdroplist)
        {
            while (pdroplist && !pdroplist->IsEmpty())
            {
                TESObjectREFR* pdropref = pdroplist->m_item;
                pdropref->m_Extra.SetItemDropper(0);
                if (!pdropref->GetQuestObject())
                {
                    pdropref->MarkAsDeleted();
                }
                pdroplist->RemoveHead();
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DFD10 XB1.2.1 0x822130C8 PC1.2 0x004DFD10 PC1.1 0x004D4F20 PC1.0 0x004D50F0 XB1.0 ?.
bool TESObjectREFR::SavesBefore(TESForm* apForm)
{
    bool bretval = false;
    if (TESObjectCELL::IsFormTypeCellChild(apForm->GetFormType()))
    {
        TESChildCell* pcellchild = dynamic_cast<TESChildCell*>(apForm);
        TESObjectCELL* pformcell = pcellchild->GetSaveParentCell();
        if (pformcell == GetSaveParentCell())
        {
            SInt32 type = apForm->GetFormType();
            switch (type)
            {
            case 0x34:
            case 0x36:
                bretval = GetRefPersists() ? true : false;
                break;
            case 0x31:
            case 0x32:
            case 0x33:
                {
                    TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(apForm);
                    if (GetRefPersists())
                    {
                        if (pref && !pref->GetRefPersists())
                            bretval = true;
                    }
                    else if (GetFormFlags() & 0x8000)
                    {
                        if (pref)
                        {
                            if (pref->GetRefPersists())
                                bretval = false;
                            else if (!(pref->GetFormFlags() & 0x8000))
                                bretval = true;
                        }
                    }
                    else
                        bretval = false;
                }
                break;
            case 0x35:
                break;
            }
        }
        else
            bretval = GetSaveParentCell()->SavesBefore(pformcell);
    }
    else
        bretval = GetSaveParentCell()->SavesBefore(apForm);
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D8A10 XB1.2.1 ? PC1.2 0x004D8A10 PC1.1 0x004CEC30 PC1.0 0x004CEDE0 XB1.0 ?.
void TESObjectREFR::SetAngleOnReferenceZ(float afz)
{
    data.Angle.z = afz;
    AddChange(CHANGE_REFR_MOVE);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D8A30 XB1.2.1 0x82220C10 PC1.2 0x004D8A30 PC1.1 0x004CEC50 PC1.0 0x004CEE00 XB1.0 ?.
void TESObjectREFR::SetLocationOnReference(NiPoint3 aPoint)
{
    data.Location = aPoint;
    AddChange(CHANGE_REFR_MOVE);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D9100 XB1.2.1 0x82223688 PC1.2 0x004D9100 PC1.1 0x004D3640 PC1.0 0x004D3810 XB1.0 ?.
float TESObjectREFR::VoiceSoundFunction(TESTopic* apTopic, Actor* apTarget, bool abPlayerhead,
                                        bool abAlwaysPlay, bool abForceCorrectDuration)
{
    char wavFileName[0x200];
    float ftime = 0.0f;
    DialogueItem* pVoice = apTopic->CreateDialogueItem(apTarget, 0, 0, 0);
    if (pVoice)
    {
        AudioManager* pAudioManager = appMain->GetAudioManager();
        TESTopicInfo* ptopicinfo = pVoice->GetInfo();
        if (ptopicinfo)
        {
            ptopicinfo->RunResult(this);
            ptopicinfo->AddTopicList();
        }
        if (pAudioManager)
        {
            pVoice->FirstResponse();
            DialogueResponse* pResponse = pVoice->GetCurrentResponse();
            if (pResponse)
            {
#ifdef VIBLIVION
                // See the same guard in Actor::Say: a response with no built voice name has no string at all.
                if (!pResponse->GetVoice().m_data)
                    wavFileName[0] = 0;
                else
                    BSstrcpy(wavFileName, pResponse->GetVoice().m_data);
#else
                BSstrcpy(wavFileName, pResponse->GetVoice().m_data);
#endif
                TESGameSoundHandle* sound;
                if (!abPlayerhead && Get3D())
                {
                    if (abAlwaysPlay)
                        sound = pAudioManager->GetSoundHandle(wavFileName, 2, 0, 0.0f);
                    else
                        sound = pAudioManager->GetSoundHandle(wavFileName, 6, 0, 0.0f);
                }
                else if (abAlwaysPlay)
                    sound = pAudioManager->GetSoundHandle(wavFileName, 1, 0, 0.0f);
                else
                    sound = pAudioManager->GetSoundHandle(wavFileName, 5, 0, 0.0f);
                if (sound)
                {
                    if (!abPlayerhead && Get3D())
                    {
                        NiPoint3 loc = Get3D()->GetWorldTranslate();
                        sound->SetPosition(loc.x, loc.y, loc.z);
                        pAudioManager->SetMinMaxDistanceExact(sound->GetID(), AudioManager::fDialogAttenuationMin.uValue.f, AudioManager::fDialogAttenuationMax.uValue.f);
                        pAudioManager->RegisterMovingSound(sound->GetID(), this);
                    }
                    ftime = (UInt16)sound->GetDuration() / 1000.0f;
                    sound->Play(false);
                }
                if (bGeneralSubtitles.uValue.b)
                    Interface::ShowText(pResponse->GetText().m_data, sound, 0, -1.0f);
            }
        }
    }
    return ftime;
}

extern SettingT<INISettingCollection> bUseMultiThreadedTrees;

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004D9D00 XB1.2.1 0x82211360 PC1.2 0x004D9D00 PC1.1 0x004CF760 PC1.0 0x004CF960 XB1.0 ?.
bool TESObjectREFR::Load(TESFile* apFile)
{
    SetInitialized(0);
    bool bBadRef = false;
    UInt32 iRefID = 0;
    LoadForm(apFile);
    SetInitialized(0);
    UInt32 uiFlags = iFormFlags;
    if ((UInt8)(uiFlags >> 5) & 1)
    {
        TESObjectCELL* ppercell = m_Extra.GetPersistentCell();
        this->m_Extra.RemoveAll(true);
        if (ppercell)
            m_Extra.SetPersistentCell(ppercell);
        return GetObjectReference() != 0;
    }
    do
    {
        CHUNK_ID chunkid = apFile->GetTESChunk();
        if (!chunkid)
            break;
        switch (chunkid)
        {
        case 'ATAD':
            if (!bBadRef)
            {
                SetDelete(false);
                struct { NiPoint3 Location; NiPoint3 Angle; } kData;  // DATA chunk layout
                apFile->GetChunkData(&kData, 0x18);
                data.Location = kData.Location;
                data.Angle = kData.Angle;
            }
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'EMAN':
            {
                apFile->GetChunkData(iRefID);
                TESForm::AddCompileIndex(iRefID, apFile);
                TESForm* pBaseObj = 0;
#ifdef VIBLIVION
                {
                    TESForm::ScopedAllFormsLock kAllFormsLock;
                    TESForm::allForms.GetAt(iRefID, pBaseObj);
                }
#else
                TESForm::allForms.GetAt(iRefID, pBaseObj);
#endif
                data.pObjectReference = dynamic_cast<TESBoundObject*>(pBaseObj);
                if (!data.pObjectReference)
                {
                    Warning("Missing object (%08X) for reference (%08X)", iRefID, GetFormID());
                    bBadRef = true;
                }
            }
            break;
        case 'LCSX':
            apFile->GetChunkData(fRefScale);
            break;
        case 'MANO':
            m_Extra.SetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
            break;
        case 'LOSX': case 'ESUX': case 'DESX': case 'COLX': case 'BLGX': case 'CRMX':
        case 'DOLX': case 'DGRX': case 'KRMX': case 'ICPX': case 'GHCX': case 'GRTX':
        case 'KNRX': case 'LDEX': case 'LETX': case 'PSEX': case 'MITX': case 'MCCX':
        case 'LSPX': case 'MCLX': case 'NSPX': case 'MLCX': case 'MTRX': case 'NWOX':
        case 'TMCX': case 'TCAX': case 'RLCX': case 'SRHX': case 'TLHX': case 'TNCX':
        case 'TWCX': case 'WLCX':
            m_Extra.Load(apFile, this);
            break;
        default:
            Warning("TESObjectREFR::Load abnormally terminated.\n\n");
            break;
        }
    } while (apFile->NextChunk());
    if (IsActor() && GetDisabled() && !pSaveLoadGame->GetConstructingObject())
    {
        MobileObject* pMobile = (MobileObject*)this;
        g_processManager.RemoveReference(pMobile, pMobile->GetCurrentProccesType());
        if (pMobile->GetCurrentAIProcess())
            delete pMobile->GetCurrentAIProcess();
        pMobile->pCurrentProcess = 0;
    }
    return data.pObjectReference != 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DEEE0 XB1.2.1 0x82211970 PC1.2 0x004DEEE0 PC1.1 0x004D42E0 PC1.0 0x004D44B0 XB1.0 ?.
void TESObjectREFR::PostDuplicateProcess(NiTPointerMap<TESForm*, TESForm*>* apCopyMap)
{
    if (!apCopyMap)
        return;
    TESForm* pcopy = 0;
    if (!apCopyMap->GetAt(this, pcopy) || !pcopy)
        return;
    TESObjectREFR* pcopyref = dynamic_cast<TESObjectREFR*>(pcopy);
    if (!pcopyref)
        return;
    TESForm* ptemp;
    ExtraDataList* pList = &m_Extra;
    TESObjectREFR* pesparent = pList->GetEnableStateParent();
    if (pesparent)
    {
        ptemp = 0;
        if (apCopyMap->GetAt(pesparent, ptemp) && ptemp)
        {
            TESObjectREFR* pcopyesparent = dynamic_cast<TESObjectREFR*>(ptemp);
            if (pcopyesparent)
            {
                pcopyref->SetEnableStateParent(pcopyesparent);
                pcopyref->SetEnableStateInverse(pList->IsEnableStateInverse());
            }
        }
    }
    TESObjectREFR* ptelmark = pList->GetRandomTeleportMarker();
    if (ptelmark)
    {
        ptemp = 0;
        if (apCopyMap->GetAt(ptelmark, ptemp) && ptemp)
        {
            TESObjectREFR* pcopytelmark = dynamic_cast<TESObjectREFR*>(ptemp);
            if (pcopytelmark)
                pcopyref->SetRandomTeleportMarker(pcopytelmark);
        }
    }
    TESObjectREFR* pmerchcont = pList->GetMerchantContainer();
    if (pmerchcont)
    {
        ptemp = 0;
        if (apCopyMap->GetAt(pmerchcont, ptemp) && ptemp)
        {
            TESObjectREFR* pcopymerchcont = dynamic_cast<TESObjectREFR*>(ptemp);
            if (pcopymerchcont)
                pcopyref->SetMerchantContainer(pcopymerchcont);
        }
    }
    TESObjectREFR* ptravelhorse = pList->GetTravelHorse();
    if (ptravelhorse)
    {
        ptemp = 0;
        if (apCopyMap->GetAt(ptravelhorse, ptemp) && ptemp)
        {
            TESObjectREFR* pcopytravelhorse = dynamic_cast<TESObjectREFR*>(ptemp);
            if (pcopytravelhorse)
                pcopyref->SetTravelHorse(pcopytravelhorse);
        }
    }
    DoorTeleportData* ptel = pList->GetTeleport();
    if (ptel && ptel->GetLinkedDoor())
    {
        ptemp = 0;
        if (apCopyMap->GetAt(ptel->GetLinkedDoor(), ptemp) && ptemp)
        {
            TESObjectREFR* pcopylinkeddoor = dynamic_cast<TESObjectREFR*>(ptemp);
            if (pcopylinkeddoor)
            {
                DoorTeleportData* pcopytel = pcopyref->AddTeleport();
                pcopytel->SetLinkedDoor(pcopylinkeddoor);
                NiPoint3 telangle = ptel->GetTeleportRotation();
                float* pOldPos = ((float*)&ptel->GetLinkedDoor()->GetLocationOnReference());
                NiPoint3 kOffset = (ptel->GetTeleportPosition() - *(NiPoint3*)pOldPos);
                float* pDoorPos = ((float*)&pcopylinkeddoor->GetLocationOnReference());
                NiPoint3 telpos(pDoorPos[0] + kOffset.x, pDoorPos[1] + kOffset.y, pDoorPos[2] + kOffset.z);
                pcopytel->SetTeleportPosition(telpos);
                pcopytel->SetTeleportRotation(telangle);
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DF1A0 XB1.2.1 0x82211FE8 PC1.2 0x004DF1A0 PC1.1 0x004D4590 PC1.0 0x004D4760 XB1.0 ?.
void TESObjectREFR::Copy(TESForm* apCopy)
{
    TESObjectREFR* pCopy = dynamic_cast<TESObjectREFR*>(apCopy);
    if (!pCopy)
        return;
    SetRefPersists(pCopy->GetRefPersists());
    CopyAllComponents(apCopy);
    if (GetObjectReference() && GetObjectReference() != pCopy->GetObjectReference())
        Set3D(0);
    float fOldScale = fRefScale;
    memcpy(&data.pObjectReference, &pCopy->data.pObjectReference, sizeof(OBJ_REFR));
    if ((fOldScale != pCopy->fRefScale && !IsActor())
        || (GetObjectReference()->GetFormType() == AMMO_ID && m_Extra.GetCount() != pCopy->m_Extra.GetCount()))
        Set3D(0);
    if (Get3D())
    {
        NiPoint3* pPos = (NiPoint3*)&GetLocationOnReference();
        NiAVObject* p3D = Get3D();
        p3D->SetTranslate(*pPos);
        NiMatrix3 kRot;
        Get3D()->SetRotate(GetOrientation());
        bhkNiCollisionObject::ResetSim(Get3D(), 1);
        Get3D()->Update(0.0f, true);
    }
    if (pCopy->pParentCell)
    {
        pCopy->pParentCell->AddReference(this);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        if (!Get3D())
            pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW);
#endif
    }
    else if (this->pParentCell)
        pParentCell->RemoveReference(this);
    DoorTeleportData* pTel = this->m_Extra.GetTeleport();
    if (pTel)
    {
        DoorTeleportData* pCopyTel = pCopy->m_Extra.GetTeleport();
        if (!pCopyTel || pCopyTel->GetLinkedDoor() != pTel->GetLinkedDoor())
        {
            TESObjectREFR* pLinked = pTel->GetLinkedDoor();
            pLinked->m_Extra.RemoveTeleportPtr();
            pLinked->RemoveChange(CHANGE_DOOR_EXTRA_TELEPORT);
            pTel->SetLinkedDoor(0);
        }
    }
    m_Extra.CopyList(pCopy->GetExtra());
    SetScale(pCopy->fRefScale);
    if (pCopy->Get3D())
    {
        if (GetTemporary() && data.pObjectReference && data.pObjectReference->GetFormType() == TREE_ID)
            Set3D((NiNode*)((TESObject*)data.pObjectReference)->Clone3D(this, false));
        if (!Get3D() && pParentCell && tes->IsCellLoaded(pParentCell, false))
            tes->AttachModel(this, pParentCell, 0, 0);
        else if (!data.pObjectReference || data.pObjectReference->GetFormType() != TREE_ID)
        {
            NiNode* pNode = (NiNode*)Load3D();
            pNode->SetTranslate(GetLocationOnReference());
            NiMatrix3 kRot;
            pNode->SetRotate(GetOrientation());
            pNode->SetScale(TESObjectREFR::GetScale());
            if (pCopy->Get3D()->GetParent())
                pCopy->Get3D()->GetParent()->AttachChild(pNode, false);
        }
        if (Get3D() && GetObjectReference()->GetFormType() == LIGH_ID)
            ((TESObjectLIGH*)GetObjectReference())->GenDynamic(this, Get3D());
        if (GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT))
            SetDoorOpenState(1, true);
        else
            SetDoorOpenState(0, true);
        bhkNiCollisionObject::ResetSim(Get3D(), 1);
        Get3D()->Update(0.0f, true);
        Get3D()->UpdateProperties();
        Get3D()->UpdateEffects();
    }
    else
        Set3D(0);
    pTel = m_Extra.GetTeleport();
    if (pTel && !GetTemporary())
    {
        TESObjectREFR* pLinkedDoor = pTel->GetLinkedDoor();
        if (!pLinkedDoor)
        {
            RemoveTeleport();
            return;
        }
        if (!pLinkedDoor->GetRefPersists())
            pLinkedDoor->SetRefPersists(true);
        ExtraDataList* pDoorList = pLinkedDoor->GetExtra();
        DoorTeleportData* pLinkedTel = pDoorList->GetTeleport();
        if (!pLinkedTel)
            pLinkedTel = pLinkedDoor->AddTeleport();
        pLinkedTel->SetLinkedDoor(this);
        bool bWarn = false;
        if (GetMyLock() && pDoorList->GetLock())
        {
            pDoorList->RemoveLockPtr();
            bWarn = true;
        }
        if (GetMyOwner() && pDoorList->GetOwner())
        {
            pLinkedDoor->RemoveOwner();
            bWarn = true;
        }
        if (bWarn)
            Warning("Conflicting shared data removed from linked door reference.");
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DF820 XB1.2.1 0x82212C28 PC1.2 0x004DF820 PC1.1 0x004D4A50 PC1.0 0x004D4C20 XB1.0 ?.
void TESObjectREFR::InitItem()
{
    if (GetInitialized())
        return;
    bool savedFlag = MessageHandler::QDisableWarningMessageBox();
    SInt32 iprevwarnings = MessageHandler::QWarningCount();
    MessageHandler::SetDisableWarningMessageBox(true);
    MessageHandler::iWarningCount = 0;
    if (data.pObjectReference && ((data.pObjectReference->GetFormFlags() & 32) ? true : false))
        SetDelete(true);
    if (!_finite(data.Location.x) || !_finite(data.Location.y) || !_finite(data.Location.z) || _isnan(data.Location.x) || _isnan(data.Location.y) || _isnan(data.Location.z))
    {
        Warning("Corrupt location found on reference, setting to (0, 0, 0).");
        data.Location = NiPoint3::ZERO;
    }
    if (!_finite(data.Angle.x) || !_finite(data.Angle.y) || !_finite(data.Angle.z) || _isnan(data.Angle.x) || _isnan(data.Angle.y) || _isnan(data.Angle.z))
    {
        Warning("Corrupt angle found on reference, setting to (0, 0, 0).");
        data.Angle = NiPoint3::ZERO;
    }
    m_Extra.InitItem(this);
    if (GetObjectReference() && GetObjectReference()->GetFormType() == DOOR_ID)
    {
        AStarWorld::AddDoorToMap(this);
        if (GetObjectReference() == pJailMarker)
            pPlayer->AddJailMarker(this);
    }
    if (IsActor())
    {
        Actor* pActor = (Actor*)this;
        if (!pActor->HasEditorLocation())
            pActor->SetStartingPosition();
        if (!pActor->IsPc() && pActor->TESObjectREFR::IsDead(0))
        {
            pActor->SetLifeState(ACTOR_LIFE_STATE_DEAD);
            g_processManager.RemoveReference(pActor, PROCESS_TYPE_LOW);
        }
    }
    else
    {
        SInt32 uiType = GetObjectReference()->GetFormType();
        if (uiType != 0x1c && (uiType <= 0x1d || uiType > 0x20))
            SetStartingPosition(NiPoint3::ZERO);
    }
    if (!pSaveLoadGame->GetSaveGameLoading() || ((pSaveLoadGame->m_iSaveLoadStates & 64) ? true : false))
    {
        TESObjectREFR* penableparent = this->m_Extra.GetEnableStateParent();
        if (penableparent)
        {
            bool brestore = pSaveLoadGame->GetLoading();
            if (!((pSaveLoadGame->m_iSaveLoadStates & 64) ? true : false))
                pSaveLoadGame->SetLoading(false);
            if (GetEnableStateInverse())
                SetDisabled(!((penableparent->GetFormFlags() >> 11) & 1));
            else
                SetDisabled((penableparent->GetFormFlags() >> 11) & 1);
            pSaveLoadGame->SetLoading(brestore);
        }
    }
    UpdateEnableStateChildrenFlagsRecursive();
    SetInitialized(1);
    SInt32 irefwarnings = MessageHandler::QWarningCount();
    MessageHandler::SetDisableWarningMessageBox(savedFlag);
    MessageHandler::iWarningCount = iprevwarnings;
    if (irefwarnings)
    {
        if (pParentCell && pParentCell->GetInterior())
        {
            TESObjectCELL* pCell = this->pParentCell;
            TESForm* pBase = GetObjectReference();
            UInt32 uiCellID = pParentCell->GetFormID();
            UInt32 uiRefID = this->GetFormID();
            UInt32 uiBaseID = GetObjectReference()->GetFormID();
            Warning("Errors were encountered during InitItem for reference:\n\nBase: '%s' (%08X)\nRef: '%s' (%08X)\nCell: '%s' (%08X)\n\nSee Warnings file for more information.",
                         pBase->GetFormEditorID(), uiBaseID, "", uiRefID, pCell->GetFormEditorID(), uiCellID);
        }
        else
        {
            if (pParentCell)
            {
                Warning("Errors were encountered during InitItem for reference:\n\nBase: '%s' (%08X)\nRef: '%s' (%08X)\nCell: '%s' (%i, %i) (%08X)\n\nSee Warnings file for more information.",
                             GetObjectReference()->GetFormEditorID(), GetObjectReference()->GetFormID(), "", GetFormID(), GetParentCell()->GetFormEditorID(), GetParentCell()->GetDataX(), GetParentCell()->GetDataY(), GetParentCell()->GetFormID());
            }
            else
            {
                TESForm* pBase = GetObjectReference();
                UInt32 uiRefID = GetFormID();
                UInt32 uiBaseID = GetObjectReference()->GetFormID();
                Warning("Errors were encountered during InitItem for reference:\n\nBase: '%s' (%08X)\nRef: '%s' (%08X)\nCell: NONE\n\nSee Warnings file for more information.",
                             pBase->GetFormEditorID(), uiBaseID, "", uiRefID);
            }
        }
    }
    InitScript();
    TESContainer* pCont = HasContainer();
    if (pCont)
    {
        InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, pCont);
        pinventory->InitLeveledItems();
        pinventory->InitScripts();
        if (pinventory->IsEmpty())
            m_Extra.RemoveContainerChanges();
    }
    this->iFormFlags &= 0xFFDFFFFF;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E00F0 XB1.2.1 0x82213B20 PC1.2 0x004E00F0 PC1.1 0x004D73E0 PC1.0 0x004D75A0 XB1.0 ?.
void TESObjectREFR::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    TESForm::LoadGame(aiFlags, aiCurrentFlags);
    if (!IsActor() && (aiFlags & CHANGE_OBJECT_EMPTY))
        SetEmpty(true);
    LOAD_BLOCK_BEGIN(OBLIVION_SRC_LINE(0x722, 0x714, 0x714), "..\\TES Shared\\TESObjectREFR.cpp");
    if ((pSaveLoadGame->GetLoadingTempRefs()))
    {
        TESObjectREFR* penableparent = m_Extra.GetEnableStateParent();
        if (penableparent)
        {
            if (GetEnableStateInverse())
                SetDisabled(!penableparent->GetDisabled());
            else
                SetDisabled(penableparent->GetDisabled());
        }
    }
    if (aiFlags & CHANGE_FORM_FLAGS)
    {
        if (GetDisabled() || GetDeleted())
            Set3D(0);
    }
    if (aiFlags & CHANGE_REFR_INVENTORY)
    {
        TESContainer* pcont = HasContainer();
        if (pcont)
        {
            if (IsActor() && ((Actor*)this)->IsCreature())
            {
                RemoveWeapon();
                RemoveShield(1);
                RemoveTorch();
                RemoveAmmo();
            }
            this->m_Extra.RemoveContainerChanges();
            if (IsActor())
                ((Actor*)this)->ClearProcessItems();
            InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, pcont);
            pinventory->LoadGame();
        }
    }
    m_Extra.RemoveAllSaveableData(aiFlags | aiCurrentFlags, this);
    UInt32 uiMask = CHANGE_REFR_EXTRA_MASK;
    if (pSaveLoadGame->GetCurrentVersion() < 0x43)
        uiMask = CHANGE_REFR_EXTRA_MASK | CHANGE_REFR_SCALE;
    if ((aiFlags & uiMask) || IsActor())
        m_Extra.LoadGame(aiFlags, aiCurrentFlags, this);
    if ((aiFlags & CHANGE_REFR_ANIMATION) && !IsActor())
    {
        UInt16 isize;
        LoadGameData(&isize, 2);
        if (isize)
            pSaveLoadGame->QueueAttachedAnimationLoad(this, isize);
    }
    if (aiFlags & (CHANGE_REFR_HAVOK_MOVE | CHANGEFLAG_REFR_HAD_HAVOK_MOVE_FLAG))
    {
        UInt16 isize;
        LoadGameData(&isize, 2);
        if (isize)
        {
            if (!(aiFlags & CHANGEFLAG_REFR_HAD_HAVOK_MOVE_FLAG))
                pSaveLoadGame->QueueHavokDataLoad(this, isize);
            else
                pSaveLoadGame->AdvanceBuffer(isize);
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x43 && (aiFlags & CHANGE_REFR_SCALE))
    {
        LoadGameData(&fRefScale, 4);
        SetScale(fRefScale);
    }
    if (aiFlags & CHANGE_DOOR_OPEN_DEFAULT_STATE)
    {
        if (m_Extra.GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT))
            m_Extra.ClearAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
        else
            m_Extra.SetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
    }
    if (aiFlags & CHANGE_DOOR_OPEN_STATE)
    {
        m_Extra.RemoveLastFinishedSequence();
        UInt32 uiChangeFlags = aiFlags;
        if (!aiFlags)
            uiChangeFlags = pSaveLoadGame->GetChangeFlags(this, aiFlags);
        bool bState;
        if (uiChangeFlags & CHANGE_DOOR_OPEN_DEFAULT_STATE)
            bState = !m_Extra.GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
        else
            bState = m_Extra.GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
        if (bState)
            m_Extra.SetLastFinishedSequence("Close");
        else
            m_Extra.SetLastFinishedSequence("Open");
    }
    LOAD_BLOCK_END(OBLIVION_SRC_LINE(0x79A, 0x78C, 0x78C), "..\\TES Shared\\TESObjectREFR.cpp");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E0580 XB1.2.1 0x82214090 PC1.2 0x004E0580 PC1.1 0x004D7870 PC1.0 0x004D7A30 XB1.0 ?.
void TESObjectREFR::Revert(UInt32 aiFlags)
{
    TESForm::Revert(aiFlags);
    if (!IsActor() && (aiFlags & CHANGE_OBJECT_EMPTY))
        SetEmpty(false);
    bool bLoadFlag = pSaveLoadGame->GetRevertingCurrentChanges();
    if (bLoadFlag && (aiFlags & CHANGE_REFR_DISABLE_STATE))
    {
        if (!GetDisabled() && !GetDelete())
        {
            if (!m_spData3D && GetParentCell() && (pParentCell->GetAttached() || pParentCell->GetLoaded()))
            {
                if (!pModelLoader->IsReferenceQueued(this))
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                if (!bUseMultiThreadedTrees.uValue.b && GetObjectReference() && GetObjectReference()->GetFormType() == TREE_ID)
                    tes->AttachModel(this, pParentCell, 0, 0);
                else
#endif
                {
                    TESObjectCELL* pCell = pParentCell;
                    pModelLoader->QueueReference(this, tes->GetCellPriority(pCell, 0));
                }
            }
        }
        else
            Set3D(0);
    }
    if (aiFlags & CHANGE_REFR_ANIMATION)
    {
        if (!IsActor())
            ResetAttachedAnimation();
    }
    if ((aiFlags & CHANGE_REFR_EXTRA_MASK) || IsActor())
        m_Extra.Revert(aiFlags, this);
    if (aiFlags & CHANGE_REFR_INVENTORY)
    {
        if (IsActor() && ((Actor*)this)->IsCreature())
        {
            RemoveWeapon();
            RemoveShield(1);
            RemoveTorch();
            RemoveAmmo();
        }
        bool bLoadFlag2 = pSaveLoadGame->GetRevertingCurrentChanges();
        if (!bLoadFlag2)
            TESObjectREFR::ResetInventory(false);
        else
            ResetInventory(false);
    }
    if (GetObjectReference() && GetObjectReference()->GetFormType() == DOOR_ID)
    {
        if ((aiFlags & CHANGE_DOOR_OPEN_DEFAULT_STATE) && !pSaveLoadGame->GetReconstructedAllObjects())
        {
            if (this->m_Extra.GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT))
                m_Extra.ClearAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
            else
                m_Extra.SetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
        }
        if (pSaveLoadGame->GetRevertBefore())
            SetDoorOpenState(GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT), true);
    }
    if (pSaveLoadGame->GetRevertBefore())
    {
        if (IsDead(false))
            RestoreRagDollData(0);
    }
    if (pSaveLoadGame->GetRevertAfter())
    {
        if (GetObjectReference())
        {
            ENUM_FORM_ID uiType = GetObjectReference()->GetFormType();
            if (uiType == 0x12 || uiType == 0xA || uiType == 0x18)
            {
                if (GetDisabled() || GetDelete() || (uiType == 0x18 && GetDestroyed()))
                    AttachSound(0);
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D6F40 XB1.2.1 ? PC1.2 0x004D6F50 PC1.1 0x004CD540 PC1.0 0x004CD700 XB1.0 ?.
void TESObjectREFR::SetCenterOnCreation(bool abVal)
{
    if (!IsActor())
    {
        UInt32 uiFlags = GetFormFlags();
        if (abVal)
            this->SetFormFlags(uiFlags | 0x100000);
        else
            iFormFlags = uiFlags & ~0x100000;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DB3C0 XB1.2.1 0x82216BC0 PC1.2 0x004DB3C0 PC1.1 0x004D0CF0 PC1.0 0x004D0EF0 XB1.0 ?.
bool TESObjectREFR::MustRefPersist()
{
    TESForm* pbaseobj = GetObjectReference();
    if (!pbaseobj)
        return false;
    switch (pbaseobj->GetFormID())
    {
    case 0x04:
    case 0x05:
    case 0x06:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x34:
    case 0x3B:
        return true;
    }
    UInt8 ucType = pbaseobj->GetFormType();
    if (ucType == 0x29)
        return true;
    ENUM_FORM_ID eType = (ENUM_FORM_ID)ucType;
    if (eType >= NPC__ID && eType <= CREA_ID && ((TESActorBase*)pbaseobj)->GetRunsInLow())
        return true;
    if (ucType == 0x18)
    {
        if (((TESObjectDOOR*)pbaseobj)->IsRandomDoor())
            return true;
        if (m_Extra.GetTeleport())
            return true;
    }
    if (pbaseobj->GetFormType() == CREA_ID)
    {
        TESCreature* pcrea = dynamic_cast<TESCreature*>((TESBoundObject*)pbaseobj);
        if (pcrea->Data.eType == 4)
            return true;
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DB890 XB1.2.1 0x82218748 PC1.2 0x004DB890 PC1.1 0x004D1150 PC1.0 0x004D1350 XB1.0 ?.
void TESObjectREFR::SetOwner(TESForm* apOwner)
{
    m_Extra.SetOwnership(apOwner);
    AddChange(CHANGE_OBJECT_EXTRA_OWNER);
    DoorTeleportData* ptel = this->m_Extra.GetTeleport();
    if (ptel && ptel->GetLinkedDoor())
    {
        ptel->GetLinkedDoor()->GetExtra()->SetOwnership(0);
        ptel->GetLinkedDoor()->AddChange(CHANGE_OBJECT_EXTRA_OWNER);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D7300 XB1.2.1 0x82218A10 PC1.2 0x004D72F0 PC1.1 0x004CD920 PC1.0 0x004CDAD0 XB1.0 ?.
void TESObjectREFR::SetMarkerUsed(UInt32 aiMarkerIndex, bool abVal)
{
    if (GetObjectReference()->GetFormType() != FURN_ID)
        return;
    AddChange(CHANGE_OBJECT_EXTRA_FURNITURE_MARKER);
    ExtraUsedMarkers* pextra = (ExtraUsedMarkers*)GetExtra()->GetExtraData(EXTRA_USEDMARKERS);
    if (pextra)
    {
        pextra->SetMarkerUsed(aiMarkerIndex, abVal);
        if (!pextra->iUsedMarkers)
        {
            GetExtra()->RemoveExtra(pextra, true);
            RemoveChange(CHANGE_OBJECT_EXTRA_FURNITURE_MARKER);
        }
    }
    else if (abVal)
    {
        ExtraUsedMarkers* pNew = new ExtraUsedMarkers;
        GetExtra()->AddExtra(pNew);
        pNew->SetMarkerUsed(aiMarkerIndex, abVal);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DB9A0 XB1.2.1 0x82218B68 PC1.2 0x004DB9A0 PC1.1 0x004D1250 PC1.0 0x004D1450 XB1.0 ?.
bool TESObjectREFR::HasFreeMarker()
{
    bool bretval = false;
    if (GetObjectReference()->GetFormType() == FURN_ID)
        bretval = GetFirstFreeMarkerIndex() != -1;
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D73F0 XB1.2.1 0x82218BE0 PC1.2 0x004D73E0 PC1.1 0x004CDA10 PC1.0 0x004CDBC0 XB1.0 ?.
SInt32 TESObjectREFR::GetFirstFreeMarkerIndex()
{
    SInt32 iResult = -1;
    if (GetObjectReference()->GetFormType() == FURN_ID)
    {
        TESFurniture* pfurn = (TESFurniture*)GetObjectReference();
        if (pfurn)
        {
            ExtraUsedMarkers* pextra = (ExtraUsedMarkers*)m_Extra.GetExtraData(EXTRA_USEDMARKERS);
            for (UInt32 i = 0; i < 30; i++)
            {
                if (pfurn->GetMarkerEnabled(i) && (!pextra || !pextra->GetMarkerUsed(i)))
                {
                    iResult = i;
                    break;
                }
            }
        }
    }
    return iResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D76F0 XB1.2.1 0x822195C0 PC1.2 0x004D76E0 PC1.1 0x004CDD00 PC1.0 0x004CDEB0 XB1.0 ?.
const NiPoint3& TESObjectREFR::GetLinkedDoorTeleportPosition()
{
    DoorTeleportData* pTel = m_Extra.GetTeleport();
    if (pTel)
    {
        TESObjectREFR* pDoorRef = pTel->GetLinkedDoor();
        if (pDoorRef)
        {
            DoorTeleportData* pDoorTeleport = pDoorRef->m_Extra.GetTeleport();
            if (pDoorTeleport)
                return pDoorTeleport->GetTeleportPosition();
        }
    }
    else
        ((DoorTeleportData*)0)->GetTeleportPosition();
    return NiPoint3::ZERO;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DD070 XB1.2.1 0x8221E340 PC1.2 0x004DD070 PC1.1 0x004D2000 PC1.0 0x004D2200 XB1.0 ?.
NiPoint3 TESObjectREFR::GetDeltaForAngle(float afAngle)
{
    NiPoint3 delta;
    NiMatrix3 rot;
    float fangle = data.Angle.z + afAngle;
    if (fangle < 0.0f)
        fangle = fmod((float)(fangle + 6.2831854820251465f), 6.2831855f);
    else if (fangle >= 6.2831854820251465f)
        fangle = fmod(fangle, 6.2831855f);
    delta.x = 0.0f;
    delta.y = 1.0f;
    delta.z = 0.0f;
    rot.MakeZRotation(fangle);
    delta = rot * delta;
    delta.Unitize();
    return delta;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D8AF0 XB1.2.1 0x82220D08 PC1.2 0x004D8AF0 PC1.1 0x004D2B00 PC1.0 0x004D2CD0 XB1.0 ?.
TESForm* TESObjectREFR::GetSpace()
{
    TESForm* pSpace;
    TESForm* pretform = 0;
    TESObjectCELL* ppersistentCell = pParentCell;
    if (ppersistentCell && ppersistentCell->GetInterior())
    {
        pSpace = ppersistentCell;
        if (GetObjectReference()->GetFormType() != SBSP_ID)
            pretform = (TESForm*)ppersistentCell->GetSubSpaceForPoint(*((NiPoint3*)&GetLocationOnReference()));
    }
    else
    {
        pSpace = 0;
        ppersistentCell = this->pParentCell;
        if (!ppersistentCell)
            ppersistentCell = GetSaveParentCell();
        if (ppersistentCell)
        {
            pSpace = ppersistentCell->GetWorldSpace();
            if (pSpace && GetObjectReference()->GetFormType() != SBSP_ID)
                pretform = (TESForm*)((TESWorldSpace*)pSpace)->GetSubSpaceForPoint(*((NiPoint3*)&GetLocationOnReference()));
        }
    }
    if (!pretform)
        pretform = pSpace;
    return pretform;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DE8D0 XB1.2.1 0x82223448 PC1.2 0x004DE8D0 PC1.1 0x004D6BD0 PC1.0 0x004D6D90 XB1.0 ?.
void TESObjectREFR::GetMapNameForLocation(BSStringT<char>& aOutMapName)
{
    TESObjectCELL* pint = GetParentCell();
    if (pint && !pint->GetInterior())
        pint = 0;
    if (pint)
    {
        aOutMapName.Set(pint->GetFullName(), 0);
    }
    else
    {
        TESWorldSpace* pWorld = GetWorldSpace();
        if (pWorld)
            pWorld->GetMapNameForLocation(aOutMapName, GetLocationOnReference());
        else
            aOutMapName.Set("", 0);
    }
}


// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DA7F0 XB1.2.1 0x82215118 PC1.2 0x004DA7F0 PC1.1 0x004D0280 PC1.0 0x004D0480 XB1.0 ?.
void TESObjectREFR::SaveControllerManager(NiControllerManager* apManager, float afTime)
{
    if (afTime == -1.0f)
        afTime = fCellAppTime;
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    if (apManager && apManager->GetActive())
    {
        for (UInt32 n = 0; n < apManager->GetSequenceCount(); n++)
        {
            NiControllerSequence* pseq = apManager->m_kSequenceArray.GetAt(n);
            if (!pseq || !pseq->GetState())
                continue;
            UInt8 clength = (UInt8)strlen(pseq->GetName());
            pSaveLoadGame->SaveGameData(&clength, 1);
            pSaveLoadGame->SaveGameData((void*)pseq->GetName(), clength);
            ((BSAnimGroupSequence*)pseq)->SaveGame(afTime);
            icount++;
        }
    }
    *pcount = icount;
#ifdef XENON  // saves are little-endian
    NiEndian::Swap16((char*)pcount, 1);
#endif
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E1B40 XB1.2.1 0x8221CA48 PC1.2 0x004E1B40 PC1.1 0x004D8E30 PC1.0 0x004D8FF0 XB1.0 ?.
void TESObjectREFR::AttachShield(TESObjectARMO* apShield)
{
    if (!m_spData3D)
        return;
    BipedAnim* pbiped = GetBiped();
    if (this == pPlayer)
    {
        if (pbiped)
            pbiped->AttachBipedShield(apShield);
        bool bThird = pPlayer->Is3rdPerson();
        pbiped = (BipedAnim*)pPlayer->GetBiped(bThird);
    }
    if (pbiped)
        pbiped->AttachBipedShield(apShield);
    else if (apShield)
    {
        TESBipedModelForm* pBipedForm = (TESObjectARMO*)apShield;
        if (pBipedForm)
        {
            NiAVObject* pshield = BipedAnim::LoadAndAttachAddOn(pBipedForm->GetBipedModel(SEX_MALE), BO_SHIELD, this, 0);
            BSStringT<char> newName;
            newName.SPrintF("%s (%08X)", bipedObjectName[13], apShield->GetFormID());
            pshield->SetName(newName.m_data);
        }
    }
    Actor* pactor = 0;
    if (IsActor())
    {
        pactor = (Actor*)this;
        pactor->InitLightingPropertyPtr(m_spData3D);
    }
    pactor->UpdateAlpha();
}

// Names of the biped slots.

// Restores the saved transform and velocities of one rigid body of a reference.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DAE60 XB1.2.1 0x82215DA8 PC1.2 0x004DAE60 PC1.1 0x004D0890 PC1.0 0x004D0A90 XB1.0 ?.
void TESObjectREFR::LoadHavokDataForCollisionObject(bhkNiCollisionObject* apCollision, bhkWorld::ObjectRecData& arData)
{
    HavokSaveData* phavokSaveData = (HavokSaveData*)arData.uDataA[0].p;
    apCollision->m_uFlags &= 0xFFBF;
    bhkWorldObject* pObject = apCollision->GetWorldObject();
    NiAVObject* psceneGraphObject = apCollision->GetTargetObject();
    if (apCollision != phavokSaveData->pCollisionRoot && psceneGraphObject && psceneGraphObject->m_pcName && !strcmp(psceneGraphObject->m_pcName, "Arrow"))
        return;
    if (phavokSaveData->pRef->IsActor() && psceneGraphObject && psceneGraphObject->IsKindOf(&BSFadeNode::ms_RTTI))
        return;
    if (!pObject)
        return;
    bhkRigidBody* prigidBody = NiDynamicCast(bhkRigidBody, pObject);
    if (prigidBody)
    {
        bool battachedToWorld = prigidBody->GethkWorld() != 0;
        if (battachedToWorld)
        {
            hkEntity* pEntity = (hkEntity*)prigidBody->phkObject;
            if (pEntity)
            {
                prigidBody->MarkWrite();
                pEntity->deactivate();
                prigidBody->MarkWrite();
            }
        }
        if (phavokSaveData->cFlags & 2)
        {
            phavokSaveData->cFlags &= ~2;
            static_cast<bhkRigidBody*>(prigidBody)->SetPosition(phavokSaveData->pRef->GetLocationOnReference());
            NiQuaternion quat;
            quat.FromRotation(phavokSaveData->pRef->GetOrientation());
            static_cast<bhkRigidBody*>(prigidBody)->SetRotation(quat);
        }
        else
        {
            NiPoint3 position;
            NiQuaternion quat;
            pSaveLoadGame->LoadGameData(&position, 0xC);
            pSaveLoadGame->LoadGameData(&quat, 0x10);
            static_cast<bhkRigidBody*>(prigidBody)->SetPosition(position);
            static_cast<bhkRigidBody*>(prigidBody)->SetRotation(quat);
        }
        UInt8 cFlags = phavokSaveData->cFlags;
        bool bactive = false;
        if (cFlags & 4)
            pSaveLoadGame->LoadGameData(&bactive, 1);
        else if (cFlags & 1)
            bactive = true;
        if (bactive)
        {
            NiPoint3 linearVelocity;
            NiPoint3 angularVelocity;
            pSaveLoadGame->LoadGameData(&linearVelocity, 0xC);
            pSaveLoadGame->LoadGameData(&angularVelocity, 0xC);
            prigidBody->SetLinearVelocity(linearVelocity);
            prigidBody->SetAngularVelocity(angularVelocity);
            hkEntity* pEntity = (hkEntity*)prigidBody->phkObject;
            if (pEntity)
            {
                prigidBody->MarkWrite();
                pEntity->activate();
                prigidBody->MarkWrite();
            }
        }
        else
        {
            prigidBody->SetLinearVelocity(NiPoint3::ZERO);
            prigidBody->SetAngularVelocity(NiPoint3::ZERO);
            if (battachedToWorld)
            {
                hkEntity* pEntity = (hkEntity*)prigidBody->phkObject;
                if (pEntity)
                {
                    prigidBody->MarkWrite();
                    pEntity->deactivate();
                    prigidBody->MarkWrite();
                }
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DB080 XB1.2.1 0x822163B8 PC1.2 0x004DB080 PC1.1 0x004D0AB0 PC1.0 0x004D0CB0 XB1.0 ?.
void TESObjectREFR::LoadHavokDataForCollisionObjectPreVersion81(bhkNiCollisionObject* apCollision, bhkWorld::ObjectRecData& arData)
{
    NiPoint3 position;
    NiPoint3 linearVelocity;
    NiPoint3 angularVelocity;
    NiQuaternion rotation;
    NiQuaternion quat;
    bhkWorldObject* pworldObject = apCollision->GetWorldObject();
    apCollision->m_uFlags &= 0xFFBF;
    if (apCollision->GetTargetObject() && apCollision->GetTargetObject()->m_pcName &&
        !strcmp(apCollision->GetTargetObject()->GetName(), "Arrow"))
        return;
    TESObjectREFR* pref = (TESObjectREFR*)arData.uDataA[1].p;
    if (pref->IsActor())
    {
        NiAVObject* pTarget = apCollision->GetTargetObject();
        if (pTarget && pTarget->IsKindOf(&BSFadeNode::ms_RTTI))
            return;
        apCollision->SetMotionType(hkMotion::MOTION_DYNAMIC, 0);
    }
    if (!pworldObject)
        return;
    bhkRigidBody* prigidBody = NiDynamicCast(bhkRigidBody, pworldObject);
    if (!prigidBody)
        return;
    bool bLoadTransform = !((arData.uDataA[2].i >> 1) & 1);
    if (pSaveLoadGame->GetCurrentVersion() < 0x2B)
        bLoadTransform = apCollision != arData.uDataA[0].p;
    if (bLoadTransform)
    {
        pSaveLoadGame->LoadGameData(&position, 0xC);
        pSaveLoadGame->LoadGameData(&rotation, 0x10);
        static_cast<bhkRigidBody*>(prigidBody)->SetPosition(position);
        static_cast<bhkRigidBody*>(prigidBody)->SetRotation(rotation);
    }
    else
    {
        arData.uDataA[2].i &= ~2;
        static_cast<bhkRigidBody*>(prigidBody)->SetPosition(pref->GetLocationOnReference());
        quat.FromRotation(pref->GetOrientation());
        static_cast<bhkRigidBody*>(prigidBody)->SetRotation(quat);
    }
    if (arData.uDataA[2].i & 1)
    {
        pSaveLoadGame->LoadGameData(&linearVelocity, 0xC);
        pSaveLoadGame->LoadGameData(&angularVelocity, 0xC);
        prigidBody->SetLinearVelocity(linearVelocity);
        prigidBody->SetAngularVelocity(angularVelocity);
        hkEntity* pEntity = (hkEntity*)prigidBody->phkObject;
        if (pEntity)
        {
            prigidBody->MarkWrite();
            pEntity->activate();
            prigidBody->MarkWrite();
        }
    }
    else
    {
        prigidBody->SetLinearVelocity(NiPoint3::ZERO);
        prigidBody->SetAngularVelocity(NiPoint3::ZERO);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E0E40 XB1.2.1 ? PC1.2 0x004E0E40 PC1.1 0x004D81A0 PC1.0 0x004D8360 XB1.0 ?.
bool TESObjectREFR::CheckEnableParentLoop()
{
    bool bsafe = true;
    NiTPointerMap<TESObjectREFR*, bool> checkedmap;
    TESObjectREFR* pcheck = m_Extra.GetEnableStateParent();
    while (pcheck && bsafe)
    {
        if (pcheck == this)
        {
            bsafe = false;
            continue;
        }
        checkedmap.SetAt(pcheck, true);
        if (pcheck->GetInitialized())
            pcheck = pcheck->m_Extra.GetEnableStateParent();
        else
        {
            UInt32 uiParentID = (UInt32)pcheck->m_Extra.GetEnableStateParent();
            pcheck = uiParentID ? dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uiParentID)) : 0;
        }
        bool bVisited = false;
        if (!pcheck)
            break;
        if (checkedmap.GetAt(pcheck, bVisited) && bVisited)
            break;
    }
    return bsafe;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E1C70 XB1.2.1 0x8221D068 PC1.2 0x004E1C70 PC1.1 0x004D8F50 PC1.0 0x004D9110 XB1.0 ?.
void TESObjectREFR::AttachTorch(TESObjectLIGH* apTorch)
{
    if (!m_spData3D)
        return;
    BipedAnim* pbiped = GetBiped();
    if (!IsActor())
        return;
    Actor* pActor = (Actor*)this;
    BaseProcess* pProcess = pActor->GetCurrentAIProcess();
    if (!pProcess || pProcess->GetSoundHandle(ACTOR_SOUND_HANDLE_TORCH))
        return;
    if (this == pPlayer)
    {
        if (pbiped)
            pbiped->AttachBipedTorch(apTorch);
        bool bThird = pPlayer->Is3rdPerson();
        pbiped = (BipedAnim*)pPlayer->GetBiped(bThird);
    }
    if (pbiped)
        pbiped->AttachBipedTorch(apTorch);
    else
    {
        TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>((TESObjectLIGH*)apTorch);
        if (pbipedModel)
        {
            NiAVObject* ptorch = BipedAnim::LoadAndAttachAddOn(pbipedModel->GetBipedModel(SEX_MALE), BO_TORCH, this, 0);
            BSStringT<char> newName;
            newName.SPrintF("%s (%08X)", bipedObjectName[0xE], apTorch->GetFormID());
            ptorch->SetName(newName.m_data);
        }
    }
    pActor->GetCurrentAIProcess()->StartTorchSound(pActor);
    pActor->InitLightingPropertyPtr(m_spData3D);
    pActor->UpdateAlpha();
    if (this == pPlayer)
        pPlayer->EnableTorchLight();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004D9890 XB1.2.1 ? PC1.2 0x004D9890 PC1.1 0x004CF410 PC1.0 0x004CF610 XB1.0 ?.
UInt32 TESFullName::GetFullNameLength(TESForm* apObj)
{
    TESFullName* pName = dynamic_cast<TESFullName*>(apObj);
    if (pName)
        return pName->GetFullNameLength();
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E1DF0 XB1.2.1 0x8221D708 PC1.2 0x004E1DF0 PC1.1 0x004D90C0 PC1.0 0x004D9280 XB1.0 ?.
void TESObjectREFR::AttachAmmo(TESAmmo* apAmmo)
{
    if (!m_spData3D)
        return;
    BipedAnim* pbiped = GetBiped();
    SInt32 icount = 1;
    if (this == pPlayer)
        icount = 2;
    do
    {
        if (this == pPlayer && icount == 1)
        {
            bool bThird = pPlayer->Is3rdPerson();
            pbiped = (BipedAnim*)pPlayer->GetBiped(bThird);
        }
        if (pbiped)
            pbiped->AttachBipedAmmo(apAmmo);
        else if (apAmmo)
        {
            TESModel* pModel = (TESAmmo*)apAmmo;
            if (pModel)
            {
                NiAVObject* pammo = BipedAnim::LoadAndAttachAddOn(pModel->GetModel(), BO_QUIVER, this, 0);
                BSStringT<char> newName;
                newName.SPrintF("%s (%08X)", bipedObjectName[0xC], apAmmo->GetFormID());
                pammo->SetName(newName.m_data);
            }
        }
        if (IsActor())
            ((Actor*)this)->AdjustArrowsInQuiver(pbiped, 0);
    } while (--icount);
    if (IsActor())
    {
        ((Actor*)this)->InitLightingPropertyPtr(m_spData3D);
        ((Actor*)this)->UpdateAlpha();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E4690 XB1.2.1 0x822200D0 PC1.2 0x004E4690 PC1.1 0x004D9240 PC1.0 0x004D9400 XB1.0 ?.
void TESObjectREFR::Disable()
{
    if (GetDisabled())
        return;
    CleanUpTraps();
    SetAltered(true);
    AddChange(CHANGE_REFR_DISABLE_STATE);
    SetDisabled(true);
    if (IsMobileObject() && ((MobileObject*)this)->GetCurrentAIProcess())
    {
        if (IsActor())
        {
#if OBLIVION_VERSION >= OBLIVION_1_1_425
            if (this == pPlayer->pLastRiddenHorse)
                pPlayer->pLastRiddenHorse = 0;
#endif
            ((Actor*)this)->DispelPermanentMagic();
            ((Actor*)this)->MagicTarget::Dispel();
            if (ArrowProjectile::GetArrowCount() > 0)
                ArrowProjectile::DeleteAttachedArrows(this, true);
        }
        g_processManager.RemoveReference((MobileObject*)this, ((MobileObject*)this)->GetCurrentProccesType());
        BaseProcess* pProcess = ((MobileObject*)this)->GetCurrentAIProcess();
        if (((MobileObject*)this)->GetCurrentAIProcess() && pProcess->pCurrentPackage && pProcess->pCurrentPackage->IsInterruptPackage() && IsActor())
            ((Actor*)this)->EndInterruptPackage();
        pProcess = ((MobileObject*)this)->GetCurrentAIProcess();
        if (((MobileObject*)this)->GetCurrentAIProcess())
        {
            if (pProcess->GetCurrentFurniture())
            {
                BaseProcess* pFurnitureProcess = ((MobileObject*)this)->GetCurrentAIProcess();
                ((TESObjectREFR*)pFurnitureProcess->GetCurrentFurniture())->SetMarkerUsed(pFurnitureProcess->GetCurrentFurnitureIndex(), false);
            }
            if (((MobileObject*)this)->GetCurrentAIProcess())
                delete ((MobileObject*)this)->GetCurrentAIProcess();
            ((MobileObject*)this)->pCurrentProcess = 0;
        }
    }
    Set3D(0);
    pPlayer->CheckForQuestTargetUpdate(this);
    BSSimpleList<TESObjectREFR*>* plist = GetEnableStateChildList();
    while (plist && !plist->IsEmpty())
    {
        TESObjectREFR* pchild = plist->m_item;
        if (pchild->GetEnableStateInverse())
            pchild->Enable();
        else
            pchild->Disable();
        plist = plist->m_pkNext;
    }
    BSSimpleList<TESObjectREFR*>* pdroplist = m_Extra.GetDroppedItemList();
    while (pdroplist && !pdroplist->IsEmpty())
    {
        TESObjectREFR* pdropref = pdroplist->m_item;
        pdropref->m_Extra.SetItemDropper(0);
        pdropref->SetDelete(true);
        pdropref->SetAltered(true);
        pdropref->Set3D(0);
        pdroplist->RemoveHead();
    }
    AttachSound(false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
BipedAnim* TESObjectREFR::GetBiped()
{
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void TESObjectREFR::SetBiped(BipedAnim* apBiped)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void TESObjectREFR::DoTrap(TrapEntry* apTrap, TargetEntry* apTarget)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
SIT_SLEEP_STATE TESObjectREFR::GetSitSleepState()
{
    return SIT_SLEEP_NORMAL;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E26F0 XB1.2.1 0x82222708 PC1.2 0x004E26F0 PC1.1 0x004D6870 PC1.0 0x004D6A30 XB1.0 ?.
bool TESObjectREFR::AddFlames(NiNode* apNode)
{
    if (!apNode)
        return false;
    bool bflameAdded = false;
    const char* pname = apNode->GetName();
    if (pname)
    {
        if (!_strnicmp(pname, "FlameNode", 9))
        {
            TESObjectSTAT* pflameObj = 0;
            if (isdigit(pname[9]))
                pflameObj = (TESObjectSTAT*)TESForm::GetFormByNumericID(pname[9] - 0x12);
            else if (isalpha(pname[9]))
                pflameObj = (TESObjectSTAT*)TESForm::GetFormByNumericID(tolower(pname[9]) - 0x39);
            for (UInt32 n = 0; n < apNode->GetArrayCount(); ++n)
            {
                NiAVObject* pobj = apNode->GetAt(n);
                if (pobj && pobj->IsNode() && !strncmp(pobj->GetName(), "BASE", 4))
                    ((NiNode*)pobj)->DetachChildAt(n);
            }
            if (pflameObj && pflameObj->cModel.Length())
            {
                NiNode* pflameClone = (NiNode*)pflameObj->Clone3D((TESObjectREFR*)0);
                if (pflameClone)
                {
                    float fphase = (float)((SInt32)Random() % 1000 / 100.0f);
                    RandomizeFlames(pflameClone, fphase);
                    apNode->AttachChild(pflameClone, true);
                    bflameAdded = true;
                }
            }
        }
        else if (!_stricmp(pname, "FlameCap"))
            apNode->SetAppCulled(false);
    }
    for (UInt32 n = 0; n < apNode->GetArrayCount(); ++n)
    {
        NiAVObject* pobj = apNode->GetAt(n);
        if (NiObject::IsExactKindOf(&NiNode::ms_RTTI, pobj) && AddFlames((NiNode*)pobj))
            bflameAdded = true;
    }
    if (bflameAdded)
        apNode->m_uFlags = (apNode->m_uFlags & ~0x10) | 2;
    return bflameAdded;
}


// Moves a reference to where its havok-driven 3D ended up. With flag 1 the position is copied: a body fallen
// below the cell (under the room bound or the land) is put back at the reference's start, lowering its speed
// limit or disabling its collision, a light under water is put out and the reference changes cell when needed.
// With flag 2 the rotation is copied.
// Empty in Oblivion;
// Name src: FNV PDB. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void TESObjectREFR::DebugDisplayCallback(NiAVObject* ap3D)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E2160 XB1.2.1 0x822220A0 PC1.2 0x004E2160 PC1.1 0x004D94B0 PC1.0 0x004D9660 XB1.0 ?.
void TESObjectREFR::TransChangeCallback(bhkNiCollisionObject* apCollision, UInt32 aiChanged)
{
    NiAVObject* pSceneAV = apCollision->GetTargetObject();
    TESObjectREFR* pSceneRef = TESObjectREFR::FindReferenceFor3D(pSceneAV);
    if (!pSceneRef)
        return;
    if (aiChanged & 1)
    {
        TESObjectCELL* pCell = pSceneRef->GetParentCell();
        bool bMoved = false;
        bool bPlace = false;
        if (pCell)
        {
            NiPoint3 newloc = pSceneAV->GetWorldTranslate();
            if (_finite(newloc.x) && _finite(newloc.y) && _finite(newloc.z)
                && !_isnan(newloc.x) && !_isnan(newloc.y) && !_isnan(newloc.z))
            {
                if (pCell->GetInterior())
                {
                    SInt32 iquad = TESObjectCELL::GetQuadForRef(pSceneRef);
                    NiNode* pstatic3D = (NiNode*)pCell->QuadNodeChild(iquad, TESObjectCELL::QNC_STATIC);
                    if (!pstatic3D)
                        bMoved = true;
                    else
                    {
                        NiBound bound = pstatic3D->GetWorldBound();
                        if (!(bound.m_kCenter != NiPoint3::ZERO) || !(bound.m_kCenter.z - pSceneAV->GetWorldTranslate().z > bound.m_fRadius))
                            bMoved = true;
                        else if (bound.m_kCenter.z - pSceneRef->GetStartingLocation().z > bound.m_fRadius)
                            bPlace = true;
                    }
                }
                else if (!pCell->GetLand())
                    bMoved = true;
                else
                {
                    float fminHeight = pCell->GetLand()->GetMinMaxLandHeight().x - 128.0f;
                    if (!(fminHeight > pSceneAV->GetWorldTranslate().z))
                        bMoved = true;
                    else if (fminHeight > pSceneRef->GetStartingLocation().z)
                        bPlace = true;
                }
                if (bPlace)
                {
                    NiPoint3 ignore;
                    NiPoint3 safepos = NiPoint3::ZERO;
                    pCell->GetCOCPlacementInfo(safepos, ignore);
                    pSceneRef->SetStartingPosition(safepos);
                }
            }
            if (!bMoved)
            {
                NiNode* pav = (NiNode*)pSceneRef->Get3D();
                if (pav)
                {
                    pav->SetTranslate(pSceneRef->GetStartingLocation());
                    pav->SetRotate(NiMatrix3::IDENTITY);
                }
                bhkNiCollisionObject::ResetSim(pav, 1);
                pav->Update(0.0f, true);
                bhkRigidBody* pbody = (bhkRigidBody*)(bhkWorldObject*)apCollision->GetWorldObject();
                if (pbody)
                {
                    float fmaxVel = pbody->GethkMaxLinearVelocity() * 0.25f;
                    if (fmaxVel > 5.0f)
                        pbody->SethkMaxLinearVelocity(fmaxVel);
                    else
                    {
                        apCollision->SetMotionType(hkMotion::MOTION_KEYFRAMED, 0);
                        apCollision->m_uFlags &= ~4;
                        Warning("Disabling collision on ref '%s' (%08X).", pSceneRef->GetFormEditorID(), pSceneRef->GetFormID());
                    }
                }
            }
        }
        NiPoint3 oldloc = pSceneRef->GetLocationOnReference();
        UInt8 ucOld = TESForm::AllowChanges(0);
        pSceneRef->data.Location = NiPoint3(pSceneAV->GetWorldTranslate());
        pSceneRef->AddChange(CHANGE_REFR_MOVE);
        TESForm::AllowChanges(ucOld);
        pSceneRef->AddChange(CHANGE_REFR_HAVOK_MOVE);
        if (pSceneRef->GetObjectReference()->GetFormType() == LIGH_ID && !((UInt8)(pSceneRef->GetFormFlags() >> 7) & 1))
        {
            TESObjectCELL* prefcell = pSceneRef->pParentCell;
            if (pSceneRef->GetLocationOnReference().z < prefcell->GetWaterHeight())
            {
                pSceneRef->SetFireOff(true);
                TESObjectREFR::RemoveFlames((NiNode*)pSceneRef->Get3D());
                pSceneRef->RemoveLight(false);
            }
        }
        if (!tes->GetInterior())
        {
            TESWorldSpace* pworld = tes->GetWorldSpace();
            if (pSceneRef->IsActor())
                ((Actor*)pSceneRef)->SetForceUpdateQuest(0);
            float* pPos = ((float*)&pSceneRef->GetLocationOnReference());
            TESObjectCELL* pnewcell = pDataHandler->GetCellFromWorldCoord(pPos[0], pSceneRef->GetLocationOnReference().y, pworld, 0);
            if (pnewcell != pCell)
            {
                if (!pnewcell)
                {
                    UInt8 ucState = TESForm::AllowChanges(0);
                    pSceneRef->SetLocationOnReference(oldloc);
                    TESForm::AllowChanges(ucState);
                    pSceneAV->SetTranslate(oldloc);
                    apCollision->SetMotionType(hkMotion::MOTION_KEYFRAMED, 0);
                }
                else
                {
                    UInt8 ucState = TESForm::AllowChanges(0);
                    TESObjectREFR::MoveRefToNewSpace(pSceneRef, 0, pworld);
                    TESForm::AllowChanges(ucState);
                }
            }
        }
    }
    if (aiChanged & 2)
    {
        NiPoint3 rot;
        pSceneAV->GetWorldRotate().ToEulerAnglesXYZ(rot.x, rot.y, rot.z);
        UInt8 ucOld = TESForm::AllowChanges(0);
        pSceneRef->data.Angle = rot;
        pSceneRef->AddChange(CHANGE_REFR_MOVE);
        TESForm::AllowChanges(ucOld);
        pSceneRef->AddChange(CHANGE_REFR_HAVOK_MOVE);
    }
}

// Declarations of code that stayed in its original file.


void RunOnPreDisplayOnAllControllers(NiAVObject* apObject);


// Restores the animation of the reference's attached model: plays its last finished sequence to the end (or,
// without one, restarts the controllers), then for a morphing model replays that sequence on the first child.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E2F70 XB1.2.1 0x822149F0 PC1.2 0x004E2F70 PC1.1 0x004D7B70 PC1.0 0x004D7D30 XB1.0 ?.
void TESObjectREFR::LoadAttachedAnimation(bool abLoadLastFinishedSequenceOnly)
{
    NiAVObject* pobj3D = (NiAVObject*)m_spData3D;
    NiNode* pRoot = (NiNode*)pobj3D;
    NiControllerSequence* plastFinishedSequence = 0;
    NiControllerManager* pmanager = 0;
    if (pRoot && pRoot->GetArrayCount() > 0 && pRoot->GetAt(0)
        && pRoot->GetAt(0)->GetControllers())
    {
        pmanager = NiDynamicCast(NiControllerManager, pRoot->m_kChildren.m_pBase[0]->GetControllers());
        const char* plastFinishedSequenceName;
        if (pmanager && (plastFinishedSequenceName = (const char*)m_Extra.GetLastFinishedSequence()) != 0)
        {
            for (UInt32 n = 0; n < pmanager->GetSequenceCount(); n++)
            {
                NiControllerSequence* pseq = pmanager->m_kSequenceArray.m_pBase[n];
                if (!pseq || strcmp(pseq->GetName(), plastFinishedSequenceName))
                    continue;
                pmanager->DeactivateAll(0.0f);
                pmanager->m_uFlags |= 8;
                plastFinishedSequence = pseq;
                if (pseq->GetState() == NiControllerSequence::INACTIVE)
                    pseq->Activate(0, false, 1.0f, 0.0f, 0, false);
                pseq->SetOffset(pseq->GetEndKeyTime());
                pRoot->Update(pseq->GetEndKeyTime(), true);
                EndSequence(pseq);
                pseq->Deactivate(0.0f, false);
                pmanager->m_uFlags &= ~8;
                break;
            }
        }
    }
    if (!abLoadLastFinishedSequenceOnly)
    {
        if (pmanager)
            pmanager->DeactivateAll(0.0f);
        TESObjectREFR::LoadControllerManager(pmanager, pRoot, -1.0f);
        NiTimeController* pController = pRoot ? pRoot->GetControllers() : 0;
        NiControllerManager* pRootManager;
        if (!pController)
            pRootManager = 0;
        else
            pRootManager = pController->IsKindOf(&NiControllerManager::ms_RTTI) ? (NiControllerManager*)pController : 0;
        if (pRootManager)
            pRootManager->DeactivateAll(0.0f);
        TESObjectREFR::LoadControllerManager(pRootManager, pRoot, -1.0f);
    }
    if (plastFinishedSequence && HasMorpherController(pRoot) && plastFinishedSequence->GetState() == NiControllerSequence::INACTIVE)
    {
        NiControllerManager* pChildManager = NiDynamicCast(NiControllerManager,
            pRoot->GetAt(0)->GetControllers());
        plastFinishedSequence->Activate(0, false, 1.0f, 0.0f, 0, false);
        pChildManager->m_uFlags |= 8;
        pRoot->Update(plastFinishedSequence->GetEndKeyTime(), true);
        RunOnPreDisplayOnAllControllers(pRoot);
    }
}

// Resets the reference's model animation: reloads the 3D when it last finished "Unequip" (or that sequence is
// still active, or the model morphs), then winds the "Idle" and "SpecialIdle" sequences (else the first one)
// back to their start and stops the root's controllers.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DA4F0 XB1.2.1 0x82214CC0 PC1.2 0x004DA4F0 PC1.1 0x004CFFD0 PC1.0 0x004D01D0 XB1.0 ?.
void TESObjectREFR::ResetAttachedAnimation()
{
    NiAVObject* pobj3D = m_spData3D;
    if (pobj3D)
    {
        const char* seqname = (const char*)m_Extra.GetLastFinishedSequence();
        bool bReload = false;
        if (seqname && !_stricmp(seqname, animGroupInfo[18].pName))
            bReload = true;
        if (!bReload)
        {
            NiControllerManager* pmanager;
            NiControllerSequence* punequipSeq;
            if (((NiNode*)pobj3D)->GetArrayCount() > 0 && ((NiNode*)pobj3D)->GetAt(0) && ((NiNode*)pobj3D)->GetAt(0)->GetControllers()
                && (pmanager = NiDynamicCast(NiControllerManager, ((NiNode*)pobj3D)->GetAt(0)->GetControllers())) != 0
                && (punequipSeq = pmanager->GetSequenceByName(animGroupInfo[18].pName)) != 0
                && punequipSeq->GetState() != NiControllerSequence::INACTIVE)
                bReload = true;
            else if (HasMorpherController((NiNode*)pobj3D))
                bReload = true;
        }
        if (bReload)
        {
            NiAVObject* pnew3D = ((TESBoundObject*)data.pObjectReference)->Clone3D(this);
            Set3D(pnew3D);
            InitHavok();
        }
    }
    pobj3D = m_spData3D;
    if (!pobj3D)
        return;
    NiControllerManager* pmanager;
    if (((NiNode*)pobj3D)->GetAt(0) && ((NiNode*)pobj3D)->GetAt(0)->GetControllers() != 0
        && (pmanager = NiDynamicCast(NiControllerManager, ((NiNode*)pobj3D)->GetAt(0)->GetControllers())) != 0)
    {
        NiControllerSequence* pdefaultSeq1 = pmanager->GetSequenceByName(animGroupInfo[0].pName);
        NiControllerSequence* pdefaultSeq2 = pmanager->GetSequenceByName(animGroupInfo[2].pName);
        pmanager->DeactivateAll(0.0f);
        if (!pdefaultSeq1 && !pdefaultSeq2)
        {
            pmanager->m_uFlags |= 8;
            NiControllerSequence* pFirst = pmanager->m_kSequenceArray.m_pBase[0];
            if (pFirst)
            {
                pmanager->ActivateSequence(pFirst, 0, false, 1.0f, 0.0f, 0);
                pFirst->SetOffset(-NI_INFINITY);
                pobj3D->Update(pFirst->GetBeginKeyTime(), true);
            }
            pmanager->DeactivateAll(0.0f);
            pmanager->m_uFlags &= ~8;
        }
        else
        {
            pmanager->m_uFlags |= 8;
            if (pdefaultSeq1)
            {
                if (pdefaultSeq1->GetState() == NiControllerSequence::INACTIVE)
                    pmanager->ActivateSequence(pdefaultSeq1, 0, false, 1.0f, 0.0f, 0);
                pdefaultSeq1->SetOffset(-NI_INFINITY);
                pobj3D->Update(pdefaultSeq1->GetBeginKeyTime(), true);
            }
            if (pdefaultSeq2)
            {
                if (pdefaultSeq2->GetState() == NiControllerSequence::INACTIVE)
                    pmanager->ActivateSequence(pdefaultSeq2, 0, false, 1.0f, 0.0f, 0);
                pdefaultSeq2->SetOffset(-NI_INFINITY);
                pobj3D->Update(pdefaultSeq2->GetBeginKeyTime(), true);
            }
        }
    }
    NiTimeController* pControllers = pobj3D->GetControllers();
    if (pControllers)
    {
        NiControllerManager* pRootManager =
            pControllers->IsKindOf(&NiControllerManager::ms_RTTI) ? (NiControllerManager*)pControllers : 0;
        if (pRootManager)
            pRootManager->DeactivateAll(0.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D6FE0 XB1.2.1 ? PC1.2 0x004D6FF0 PC1.1 0x004CD5F0 PC1.0 0x004CD7B0 XB1.0 ?.
void TESObjectREFR::SetVisibleDistant(bool abVal)
{
    UInt32 value = GetFormFlags();
    if (abVal)
        this->SetFormFlags(value | 0x8000);
    else
        iFormFlags = value & ~0x8000u;
}

// Sets up the reference's animation: a creature or NPC gets a new Animation from its skeleton's KF files (just
// Idle and Death when dead) plus its special animations and weapon state; other models restart their Idle and
// SpecialIdle sequences (doors restore their open state). Then refreshes the weapon and the saved anim time.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E3490 XB1.2.1 0x822171D8 PC1.2 0x004E3490 PC1.1 0x004D9A10 PC1.0 0x004D9BC0 XB1.0 ?.
void TESObjectREFR::InitAnimation()
{
    BipedAnim* pbipedAnim;
    NiNode* obj3D = 0;
    if (m_spData3D)
        obj3D = m_spData3D->IsNode();
    pbipedAnim = GetBiped();
    Animation* panim = 0;
    SetAnimation(panim);
    if (!obj3D || GetDelete())
        return;
    TESForm* pBase = data.pObjectReference;
    if (data.pObjectReference->GetFormType() == NPC__ID || data.pObjectReference->GetFormType() == CREA_ID)
    {
        const char* pfilename = dynamic_cast<TESModel*>((TESBoundObject*)data.pObjectReference)->GetModel();
        const char* plastBackSlash = strrchr(pfilename, '\\');
        if (plastBackSlash && _strnicmp(plastBackSlash + 1, "Skeleton", 8))
            Warning("Actor '%s' needs to have a 'skeleton*.nif' model instead of '%s'.", data.pObjectReference->GetFormEditorID(),
                pfilename);
    }
    switch (data.pObjectReference->GetFormType())
    {
    case CREA_ID:
    {
        TESCreature* creature = (TESCreature*)pBase;
        panim = SetAnimation(new Animation());
        obj3D = m_spData3D ? m_spData3D->IsNode() : 0;
        if (!obj3D)
        {
            Warning("SetAnimation cleared 3D because %s (%08X) was moved", pBase->GetFormEditorID(), pBase->GetFormID());
            return;
        }
        ReplaceModel();
        BSSimpleList<const char*>* pfileList;
        char path[260];
        if (GetHealth() > 0.0f)
            pfileList = pModelLoader->BuildKFFileList(creature->GetModel(), 0);
        else
        {
            strcpy(path, "Data\\");
            strcat(path, "Meshes");
            strcat(path, "\\");
            strcat(path, TESModel::GetModel(GetObjectReference()));
            char* pslash = strrchr(path, '\\');
            strcpy(pslash, "\\Idle.KF");
            BSSimpleList<const char*>* pList = pModelLoader->BuildFileList(path, TESModel::GetModel(GetObjectReference()), 0);
            strcpy(pslash, "\\Death.KF");
            pfileList = pModelLoader->BuildFileList(path, TESModel::GetModel(GetObjectReference()), pList);
        }
        if (!panim->Init(pfileList, obj3D, (Actor*)this))
            Warning("Bad InitAnimation for Creature '%s' (%08X). Missing 'Idle' animation.", pBase->GetFormEditorID(),
        pBase->GetFormID());
        if (GetHealth() > 0.0f)
        {
            if (creature->HasKFFiles())
            {
                strcpy(path, creature->GetModel());
                char* pslash = strrchr(path, '\\');
                if (pslash)
                {
                    *pslash = 0;
                    panim->AddSpecialAnimations(creature->GetKFFiles(), path);
                }
            }
        }
        if (panim)
            panim->Update(this, 0.0f, -1.0f);
        break;
    }
    case NPC__ID:
    {
        if (!pbipedAnim)
            break;
        pbipedAnim->RemoveAllParts();
        panim = SetAnimation(new Animation());
        obj3D = m_spData3D ? m_spData3D->IsNode() : 0;
        if (!obj3D)
        {
            Warning("SetAnimation cleared 3D because %s (%08X) was moved", pBase->GetFormEditorID(), pBase->GetFormID());
            return;
        }
        ReplaceModel();
        BSSimpleList<const char*>* pfileList;
        char path[260];
        if (GetHealth() > 0.0f)
            pfileList = pModelLoader->BuildKFFileList(((TESActorBase*)pBase)->GetModel(), 0);
        else
        {
            strcpy(path, "Data\\");
            strcat(path, "Meshes");
            strcat(path, "\\");
            strcat(path, TESModel::GetModel(GetObjectReference()));
            char* pslash = strrchr(path, '\\');
            strcpy(pslash, "\\Idle.KF");
            BSSimpleList<const char*>* pList = pModelLoader->BuildFileList(path, TESModel::GetModel(GetObjectReference()), 0);
            strcpy(pslash, "\\Death.KF");
            pfileList = pModelLoader->BuildFileList(path, TESModel::GetModel(GetObjectReference()), pList);
        }
        if (!panim->Init(pfileList, obj3D, (Actor*)this))
            Warning("Bad InitAnimation for NPC '%s' (%08X). Missing 'Idle' animation.", pBase->GetFormEditorID(),
        pBase->GetFormID());
        if (GetHealth() > 0.0f)
        {
            if (((TESNPC*)pBase)->HasKFFiles())
            {
                strcpy(path, ((TESActorBase*)pBase)->GetModel());
                char* pslash = strrchr(path, '\\');
                if (pslash)
                {
                    *pslash = 0;
                    panim->AddSpecialAnimations(((TESNPC*)pBase)->GetKFFiles(), path);
                }
            }
        }
        BaseProcess* pprocess = ((Actor*)this)->pCurrentProcess;
        if (pprocess)
        {
            if (pprocess->GetWantWeaponDrawn())
                pprocess->SetWeaponDrawn(1);
            if (this == pPlayer && pbipedAnim == pPlayer->GetBiped(true))
                pprocess->ForceWeaponDrawnSheathed(((Actor*)this)->IsWeaponDrawn(), pbipedAnim, pPlayer->GetAnimation(true),
                    (Actor*)this);
            else
                pprocess->ForceWeaponDrawnSheathed(((Actor*)this)->IsWeaponDrawn(), pbipedAnim, TESObjectREFR::GetAnimation(),
                    (Actor*)this);
        }
        if (panim)
            panim->Update(this, 0.0f, -1.0f);
        break;
    }
    default:
    {
        if (obj3D->GetArrayCount() <= 0 || !obj3D->m_kChildren.m_pBase[0] || !obj3D->GetAt(0)->GetControllers())
        {
            obj3D->UpdateDownwardPass(0.0f, false);
            break;
        }
        ForceChange(0x2000000);
        NiControllerManager* pmanager = NiDynamicCast(NiControllerManager, obj3D->GetAt(0)->GetControllers());
        if (!pmanager)
            break;
        if (pmanager->GetCumulativeAnimations())
            Warning("%s '%s' is cumulative. This is not allowed. Re-export to correct this problem.",
                data.pObjectReference->GetFormTypeString(),
                TESModel::GetModel(GetObjectReference()));
        bool bdooranimset = false;
        if (GetObjectReference() && GetObjectReference()->GetFormType() == DOOR_ID)
        {
            bool bresetLoading = pSaveLoadGame->GetLoading();
            if (m_Extra.GetLastFinishedSequence())
                pSaveLoadGame->SetLoading(true);
            UInt32 ichangeFlags = pSaveLoadGame->GetChangeFlags(this, 1);
            SetDoorOpenState(GetOriginalDoorOpenByDefaultState(ichangeFlags) != (bool)((ichangeFlags >> 19) & 1), true);
            bdooranimset = true;
            pSaveLoadGame->SetLoading(bresetLoading);
        }
        NiControllerSequence* pdefaultSeq1 = pmanager->GetSequenceByName(animGroupInfo[0].pName);
        NiControllerSequence* pdefaultSeq2 = pmanager->GetSequenceByName(animGroupInfo[2].pName);
        if (!pdefaultSeq1)
        {
            if (!pdefaultSeq2)
            {
                if (!bdooranimset)
                {
                    pmanager->m_uFlags |= 8;
                    pmanager->DeactivateAll(0.0f);
                    NiControllerSequence* pFirst = pmanager->m_kSequenceArray.m_pBase[0];
                    pmanager->ActivateSequence(pFirst, 0, false, 1.0f, 0.0f, 0);
                    pFirst->SetOffset(-NI_INFINITY);
                    obj3D->Update(pFirst->GetBeginKeyTime(), true);
                }
                pmanager->DeactivateAll(0.0f);
                pmanager->m_uFlags &= ~8;
                break;
            }
        }
        else
        {
            if (pdefaultSeq1->GetCycleType() == NiTimeController::LOOP)
            {
                pmanager->ActivateSequence(pdefaultSeq1, 0, false, 1.0f, 0.0f, 0);
                pdefaultSeq1->SetOffset(-NI_INFINITY);
            }
            else
                Warning("Idle animation must be looping '%s'.", TESModel::GetModel(data.pObjectReference));
            if (!pdefaultSeq2)
                break;
        }
        pmanager->ActivateSequence(pdefaultSeq2, 0, false, 1.0f, 0.0f, 0);
        pdefaultSeq2->SetOffset(-NI_INFINITY);
        break;
    }
    }
    if (IsActor())
    {
        BaseProcess* pprocess = (((Actor*)this)->pCurrentProcess && (UInt32)((Actor*)this)->pCurrentProcess->GetProcessLevel() <= PROCESS_TYPE_MIDDLE_HIGH) ? ((Actor*)this)->pCurrentProcess : 0;
        if (pprocess)
        {
            pprocess->SetCurrentWeapon(pprocess->GetCurrentWeapon(true), 0);
            pprocess->SetArrowBone(panim);
            if (this == pPlayer)
                pprocess->SetArrowBone(pPlayer->GetAnimation(true));
        }
        NiTimeController* pcont = obj3D->GetController(&NiMultiTargetTransformController::ms_RTTI);
        if (pcont)
            pcont->m_uFlags |= 0x40;
    }
    ExtraAnimSave* pAnimSave = this->m_Extra.GetAnimSave();
    if (pAnimSave && panim)
    {
        m_spData3D->Update(pAnimSave->data.fTime, true);
        m_Extra.RemoveAnimSave();
    }
}

// Picks the enabled, unused furniture marker of a sit or sleep type closest to the position, in world space,
// with its heading turned by the reference's rotation; a reference without 3D gives its own position.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DBAE0 XB1.2.1 0x82218F08 PC1.2 0x004DBAE0 PC1.1 0x004D1380 PC1.0 0x004D1580 XB1.0 ?.
bool TESObjectREFR::GetClosestFreeMarker(const NiPoint3& aLocation, bool abSitOK, bool abSleepOK, FurnitureMark& aOutMarker, UInt32& aiOutMarkerIndex)
{
    bool bretval = false;
    if (GetObjectReference()->GetFormType() == FURN_ID)
    {
        FurnitureMark* pOut = &aOutMarker;
        if (Get3D())
        {
            TESFurniture* pfurn = (TESFurniture*)GetObjectReference();
            if (pfurn && ((abSitOK && pfurn->CanSitOn()) || (abSleepOK && pfurn->CanSleepOn())))
            {
                BSFurnitureMarker* pmarkdata = BSFurnitureMarker::Find(Get3D());
                if (pmarkdata)
                {
                    UInt32 icount = pmarkdata->QNumMarks();
                    if (icount)
                    {
                        NiPoint3* pbaselocs = (NiPoint3*)_alloca(icount * sizeof(NiPoint3));
                        UInt32* pindexes = (UInt32*)_alloca(icount * sizeof(UInt32));
                        UInt32 iindex = 0;
                        for (UInt32 i = 0; i < icount; i++)
                        {
                            if (!pfurn->GetMarkerEnabled(i) || GetMarkerUsed(i))
                                continue;
                            UInt32 inumber = pmarkdata->QMark(i).QNumber();
                            if (!(TESFurniture::IsSitMarker(inumber) && abSitOK) && !(TESFurniture::IsSleepMarker(inumber) && abSleepOK))
                                continue;
                            pbaselocs[iindex] = pmarkdata->QMark(i).QPosition();
                            pindexes[iindex++] = i;
                        }
                        if (iindex)
                        {
                            NiPoint3* preflocs = (NiPoint3*)_alloca(icount * sizeof(NiPoint3));
                            NiMatrix3::TransformVertices(GetOrientation(), GetLocationOnReference(), iindex, pbaselocs, preflocs);
                            float fclosedistance = FLT_MAX;
                            UInt8 icloseindex = 0x7F;
                            for (UInt32 i = 0; i < iindex; i++)
                            {
                                NiPoint3 kDelta; kDelta.x = aLocation.x - preflocs[i].x; kDelta.y = aLocation.y - preflocs[i].y; kDelta.z = aLocation.z - preflocs[i].z;
                                float fDist = kDelta.Length();
                                if (fDist < fclosedistance)
                                {
                                    fclosedistance = fDist;
                                    icloseindex = (UInt8)i;
                                }
                            }
                            if (icloseindex != 0x7F)
                            {
                                aiOutMarkerIndex = pindexes[icloseindex];
                                pOut->SetNumber(pmarkdata->QMark(aiOutMarkerIndex).QNumber());
                                pOut->SetPosition(preflocs[icloseindex]);
                                pOut->SetHeading((float)(pmarkdata->QMark(aiOutMarkerIndex).sHeading / 1000.0f) + data.Angle.z);
                                bretval = true;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            float* pPos = ((float*)&GetLocationOnReference());
            pOut->Position = *(NiPoint3*)pPos;
            pOut->cNumber = 0;
            pOut->SetHeading(0.0f);
            aiOutMarkerIndex = 0xFFFFFFFF;
            bretval = true;
        }
    }
    return bretval;
}

// Detaches the weapon from the 3D: through the biped (both of the player's), or by releasing the worn weapon's
// model and clearing the weapon, bow and sheath nodes; a drawn bow reloads the actor's targets. Arguments none.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DC5B0 XB1.2.1 0x8221C3C8 PC1.2 0x004DC5B0 PC1.1 0x004D5B30 PC1.0 0x004D5CF0 XB1.0 ?.
void TESObjectREFR::RemoveWeapon()
{
    if (!m_spData3D)
        return;
    BipedAnim* pbiped = GetBiped();
    Actor* pactor = 0;
    if (IsActor())
        pactor = (Actor*)this;
    if (this == pPlayer)
    {
        if (pbiped)
            pbiped->RemoveBipedWeapon();
        bool bThirdPerson = pPlayer->Is3rdPerson();
        pbiped = (BipedAnim*)pPlayer->GetBiped(bThirdPerson);
    }
    BaseProcess* pprocess = pactor->GetCurrentAIProcess();
    if (pbiped)
        pbiped->RemoveBipedWeapon();
    else if (pprocess)
    {
        InventoryChanges* pinventoryChanges = m_Extra.GetContainerChanges();
        if (pinventoryChanges)
        {
            ItemChange* pitem = pinventoryChanges->GetWornItem(BO_WEAPON, false);
            if (pitem)
            {
                // The missing-sheath path may already have released the model.
                // A remaining scabbard or other sibling does not own that reference.
                TESObjectWEAP* weapon = dynamic_cast<TESObjectWEAP*>(pitem->GetContainerObject());
                if (weapon)
                {
                    NiNode* hand = weapon->GetWeaponType() == WEAPON_MARKSMAN_BOW
                        ? pprocess->GetLeftWeaponBone(0) : pprocess->GetRightWeaponBone(0);
                    if (BipedAnim::FindNamedWeapon(hand, weapon)
                        || BipedAnim::FindNamedWeapon(pprocess->GetSheathedWeaponBone(0), weapon))
                        pModelLoader->ReleaseFile(weapon->GetModel());
                }
                delete pitem;
            }
        }
    }
    if (pprocess)
    {
        // The process caches the third-person bones independently of the active camera.
        BipedAnim* processBiped = this == pPlayer ? pPlayer->GetBiped(false) : pbiped;
        NiNode* pTorch = processBiped ? processBiped->GetBipedTorchClone() : 0;
        NiNode* pbone = pprocess->GetRightWeaponBone(0);
        if (pbone)
        {
            SetDeviceThreadMode(3);
            NiPointer<NiAVObject> spTorch = pTorch ? pbone->DetachChild(pTorch) : NiPointer<NiAVObject>(0);
            BSShaderManager::GetShadowSceneNode(0)->RemoveObject(pbone);
            pbone->m_kChildren.RemoveAll();
            if (spTorch)
                processBiped->RestoreTorch(spTorch, pbone);
            SetDeviceThreadMode(2);
        }
        NiNode* pbone2 = pprocess->GetLeftWeaponBone(0);
        if (NiAVObject* bow = BipedAnim::FindAttachedBow(pbone2))
        {
            SetDeviceThreadMode(3);
            BSShaderManager::GetShadowSceneNode(0)->RemoveObject(bow);
            pbone2->DetachChild(bow);
            SetDeviceThreadMode(2);
        }
        NiNode* pSheath = pprocess->GetSheathedWeaponBone(0);
        if (pSheath)
        {
            SetDeviceThreadMode(3);
            NiPointer<NiAVObject> spTorch = pTorch ? pSheath->DetachChild(pTorch) : NiPointer<NiAVObject>(0);
            BSShaderManager::GetShadowSceneNode(0)->RemoveObject(pSheath);
            pSheath->m_kChildren.RemoveAll();
            if (spTorch)
                processBiped->RestoreTorch(spTorch, pSheath);
            SetDeviceThreadMode(2);
        }
    }
    BaseProcess* pActorProcess = pactor->GetCurrentAIProcess();
    if (pActorProcess && !pDataHandler->GetClearingData() && !pSaveLoadGame->GetReconstructingObjects())
    {
        ItemChange* pcurrentWeaponItem = pActorProcess->GetCurrentWeapon(true);
        if (pcurrentWeaponItem)
        {
            TESObjectWEAP* pcurrentWeapon = (TESObjectWEAP*)pcurrentWeaponItem->pContainerObj;
            if (pcurrentWeapon && pcurrentWeapon->GetWeaponType() == WEAPON_MARKSMAN_BOW)
                pactor->ReloadTargets(false);
        }
    }
    pactor->InitLightingPropertyPtr(m_spData3D);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DCAB0 XB1.2.1 0x8221D440 PC1.2 0x004DCAB0 PC1.1 0x004D6000 PC1.0 0x004D61C0 XB1.0 ?.
void TESObjectREFR::RemoveTorch()
{
    if (!m_spData3D)
        return;
    BipedAnim* pbiped = GetBiped();
    if (!IsActor() || !((Actor*)this)->GetCurrentAIProcess())
        return;
    if (this == pPlayer)
    {
        if (pbiped)
            pbiped->RemoveBipedTorch();
        bool bThird = pPlayer->Is3rdPerson();
        pbiped = (BipedAnim*)pPlayer->GetBiped(bThird);
    }
    if (pbiped)
        pbiped->RemoveBipedTorch();
    else
    {
        NiAVObject* pBoneObject = (NiAVObject*)BSUtilities::GetObjectByName(Get3D(), bipedBoneName[8]);
        bool bhas3D = false;
        bool bisBow = false;
        NiNode* pnode = pBoneObject ? pBoneObject->IsNode() : 0;
        if (pnode)
        {
            bhas3D = pnode->GetChildCount() != 0;
            if (bhas3D)
            {
                UInt32 uiCount = pnode->GetArrayCount();
                for (UInt32 i = 0; i < uiCount; i++)
                {
                    NiAVObject* pAttachedObject = pnode->GetAt(i);
                    if (pAttachedObject && pAttachedObject->GetName() && !strcmp(pAttachedObject->GetName(), "Bow"))
                        bisBow = true;
                }
            }
        }
        InventoryChanges* pinventoryChanges = m_Extra.GetContainerChanges();
        if (pinventoryChanges)
        {
            ItemChange* pitem = pinventoryChanges->GetWornItem(BO_TORCH, false);
            if (pitem)
            {
                TESModel* pmodel = dynamic_cast<TESModel*>(pitem->GetContainerObject());
                if (pmodel && bhas3D)
                    pModelLoader->ReleaseFile(pmodel->GetModel());
                delete pitem;
            }
        }
        if (pnode)
        {
            if (!bisBow)
            {
                pnode->m_kChildren.RemoveAll();
                BSShaderManager::GetShadowSceneNode(0)->RemoveObject(pnode);
            }
        }
        else
            BSShaderManager::GetShadowSceneNode(0)->RemoveObject((NiNode*)pBoneObject);
    }
    KillLight(false);
    ((Actor*)this)->GetCurrentAIProcess()->StopSoundHandle(ACTOR_SOUND_HANDLE_TORCH);
    ((Actor*)this)->InitLightingPropertyPtr(m_spData3D);
}

// Crosshair target type of the reference from its base form type: 1 activate, 2 search, 3/5 furniture, 4 named
// activator, 6/1 container, 7 talk, 8 door, 9 ride, 0xA essential, 0xB feed. Arguments none.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DE980 XB1.2.1 0x82223970 PC1.2 0x004DE980 PC1.1 0x004D3820 PC1.0 0x004D39F0 XB1.0 ?.
SInt32 TESObjectREFR::GetTargetType()
{
    if (GetDestroyed())
        return 0;
    switch (GetObjectReference()->GetFormType())
    {
    case BOOK_ID:
        return ((TESObjectBOOK*)data.pObjectReference)->GetFormEnchanting() ? 1 : 6;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    case APPA_ID:
    case ARMO_ID:
    case CLOT_ID:
    case INGR_ID:
    case MISC_ID:
    case FLOR_ID:
    case WEAP_ID:
    case AMMO_ID:
    case SLGM_ID:
    case KEYM_ID:
    case ALCH_ID:
    case LVLI_ID:
        return 1;
    case CONT_ID:
        return 2;
#endif
    case DOOR_ID:
        return 8;
    case ACTI_ID:
        return TESFullName::GetFullNameLength(data.pObjectReference) ? 4 : 0;
    case FURN_ID:
        if (((TESFurniture*)data.pObjectReference)->CanSitOn())
            return 3;
        return ((TESFurniture*)data.pObjectReference)->CanSleepOn() ? 5 : 0;
    case NPC__ID:
    {
        Actor* pact = 0;
        if (IsActor())
            pact = (Actor*)this;
        if (pact == pPlayer)
            return 0;
        if (IsDead(false) && pact->GetLifeState() != ACTOR_LIFE_STATE_ESSENTIAL_DOWN)
            return 2;
        if (pact && pact->IsSleeping() && pPlayer->IsVampire())
            return 0xB;
        if (pPlayer->IsSneaking())
            return 1;
        if (pact && pact->GetEssential())
            return 0xA;
        return 7;
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
    case CONT_ID:
        return 2;
#endif
    case CREA_ID:
    {
        if (IsDead(false))
            return 2;
        if (IsHorse())
        {
            Actor* pact = 0;
            if (IsActor())
                pact = (Actor*)this;
            if (pact->GetRider())
            {
                if (pact->GetRider() == pPlayer || pact->GetRider()->IsDead(false)
                    || !pact->GetRider()->GetCurrentAIProcess())
                    return 0;
                if (pact->GetRider()->GetCurrentAIProcess()->GetSitSleepState() == SIT_SLEEP_IS_SITTING)
                    return 7;
                if (!pact->GetRider()->GetCurrentAIProcess()->GetSitSleepState())
                    return 9;
            }
            else
                return 9;
        }
        return Interface::eNone;
    }
    case LIGH_ID:
        if (((TESObjectLIGH*)data.pObjectReference)->GetCanCarry())
            return 1;
        break;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
    case APPA_ID:
    case ARMO_ID:
    case CLOT_ID:
    case INGR_ID:
    case MISC_ID:
    case FLOR_ID:
    case WEAP_ID:
    case AMMO_ID:
    case SLGM_ID:
    case KEYM_ID:
    case ALCH_ID:
    case LVLI_ID:
        return 1;
#endif
    }
    return 0;
}

// Whether activating the reference would be a crime.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DEBF0 XB1.2.1 0x82223DF0 PC1.2 0x004DEBF0 PC1.1 0x004D3A70 PC1.0 0x004D3C40 XB1.0 ?.
bool TESObjectREFR::IsCrimeToActivate()
{
    bool bflag = false;
    REFR_LOCK* plock = m_Extra.GetLock();
    if (!plock)
    {
        DoorTeleportData* pTel = this->m_Extra.GetTeleport();
        if (pTel && pTel->GetLinkedDoor())
            plock = pTel->GetLinkedDoor()->GetExtra()->GetLock();
    }
    if (IsOwnerEvil(GetOwner()))
        return false;
    if (GetObjectReference()->GetFormType() == DOOR_ID)
    {
        if (GetObjectReference() && !IsAnOwner(pPlayer, true) && GetOwner())
        {
            if (TESObjectDOOR::CanActorIgnoreLock(this, pPlayer, false, false))
                return false;
            if (plock && plock->IsLocked())
                bflag = true;
            else
            {
                DoorTeleportData* pTel = m_Extra.GetTeleport();
                bool bevilflag = false;
                if (pTel)
                {
                    TESObjectCELL* pcell = pTel->GetTeleportCell();
                    TESForm* pownership = 0;
                    if (pcell)
                        pownership = pcell->GetOwner();
                    if (pownership)
                    {
                        if (pownership->GetFormType() == FACT_ID)
                        {
                            if (((TESFaction*)pownership)->GetEvil())
                                bevilflag = true;
                        }
                        else if (pownership->GetFormType() == NPC__ID && static_cast<TESNPC*>(pownership)->IsInEvilFactionsOnly())
                            bevilflag = true;
                    }
                    if (pownership && pcell->GetInterior() && !pcell->GetPublicState() && !bevilflag)
                        bflag = true;
                    else
                        bflag = false;
                }
            }
        }
        else
        {
            bool bevilflag = false;
            DoorTeleportData* pTel = m_Extra.GetTeleport();
            TESObjectCELL* pcell;
            TESForm* pownership;
            if (pTel && (pcell = pTel->GetTeleportCell()) && (pownership = pcell->GetOwner()))
            {
                if (pownership->GetFormType() == FACT_ID)
                {
                    if (((TESFaction*)pownership)->GetEvil())
                        bevilflag = true;
                }
                else if (pownership->GetFormType() == NPC__ID && static_cast<TESNPC*>(pownership)->IsInEvilFactionsOnly())
                    bevilflag = true;
                bflag = pcell->GetInterior() && !pcell->GetPublicState() && !bevilflag && !pcell->IsActorCellOwner(pPlayer);
            }
            else
                bflag = false;
        }
    }
    else if (GetObjectReference()->GetFormType() == NPC__ID && pPlayer->IsSneaking() && !IsDead(false))
        bflag = true;
    else if (GetOwner() && !IsAnOwner(pPlayer, true))
    {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: owned actors other than horses are not a crime
        if (!IsActor() || IsHorse())
#endif
            bflag = true;
    }
    return bflag;
}

// Starts (or with false stops) the reference's loop sound: activators, enabled doors and lights get their
// loop sound kept in extra data; a sound reference plays its sound under its own form ID.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D9310 XB1.2.1 0x82224158 PC1.2 0x004D9310 PC1.1 0x004D3CD0 PC1.0 0x004D3EA0 XB1.0 ?.
void TESObjectREFR::AttachSound(bool abAttach)
{
    if (abAttach)
    {
        if (!GetObjectReference() || !appMain->GetAudioManager() || GetDisabled())
            return;
        if (GetObjectReference()->GetFormType() == ACTI_ID)
        {
            TESGameSoundHandle* pOld = m_Extra.GetSound();
            if (pOld)
            {
                if (pOld->IsValid())
                {
                    pOld->Stop();
                    pOld->Release();
                }
                if (!pOld->IsValid())
                    this->m_Extra.RemoveExtra(EXTRA_SOUND);
            }
            TESSound* pLoop = ((TESObjectACTI*)GetObjectReference())->pSoundLoop;
            AudioManager* pAudio = appMain->GetAudioManager();
            float* pPos = ((float*)&GetLocationOnReference());
            TESGameSoundHandle* phandle = pAudio->SpawnSoundReference(*(NiPoint3*)pPos, pLoop, 0, true, true);
            if (phandle)
                m_Extra.SetSound(phandle);
        }
        if (GetObjectReference()->GetFormType() == DOOR_ID && !(GetDestroyed()))
        {
            TESGameSoundHandle* pOld = m_Extra.GetSound();
            if (pOld)
            {
                if (pOld->IsValid())
                {
                    pOld->Stop();
                    pOld->Release();
                }
                if (!pOld->IsValid())
                    m_Extra.RemoveExtra(EXTRA_SOUND);
            }
            TESSound* pLoop = ((TESObjectDOOR*)GetObjectReference())->GetLoopSound();
            AudioManager* pAudio = appMain->GetAudioManager();
            float* pPos = ((float*)&GetLocationOnReference());
            TESGameSoundHandle* phandle = pAudio->SpawnSoundReference(*(NiPoint3*)pPos, pLoop, 0, true, false);
            if (phandle)
                m_Extra.SetSound(phandle);
        }
        if (GetObjectReference()->GetFormType() == LIGH_ID && !GetDestroyed())
        {
            TESGameSoundHandle* pOld = m_Extra.GetSound();
            if (pOld)
            {
                if (pOld->IsValid())
                {
                    pOld->Stop();
                    pOld->Release();
                }
                if (!pOld->IsValid())
                    m_Extra.RemoveExtra(EXTRA_SOUND);
            }
            TESSound* pLoop = ((TESObjectLIGH*)GetObjectReference())->m_pSound;
            AudioManager* pAudio = appMain->GetAudioManager();
            float* pPos = ((float*)&GetLocationOnReference());
            TESGameSoundHandle* phandle = pAudio->SpawnSoundReference(*(NiPoint3*)pPos, pLoop, 0, true, true);
            if (phandle)
                m_Extra.SetSound(phandle);
        }
        if (GetObjectReference()->GetFormType() == SOUN_ID)
        {
            TESGameSoundHandle* pOld = m_Extra.GetSound();
            if (pOld && pOld->IsValid())
            {
                pOld->Stop();
                pOld->Release();
            }
            UInt32 uiID = GetFormID();
            AudioManager* pAudio = appMain->GetAudioManager();
            float* pPos = ((float*)&GetLocationOnReference());
            TESGameSoundHandle* phandle = pAudio->SpawnSoundReference(*(NiPoint3*)pPos, (TESSound*)GetObjectReference(), uiID, false,
                true);
            if (phandle)
                delete phandle;
        }
        return;
    }
    if (GetObjectReference() && GetObjectReference()->GetFormType() == SOUN_ID && appMain->GetAudioManager() && appMain->GetAudioManager()->IsValid(GetFormID()))
    {
        appMain->GetAudioManager()->Stop(GetFormID());
        appMain->GetAudioManager()->DeleteTESGameSound(GetFormID());
    }
    if (!GetObjectReference() || !appMain->GetAudioManager())
        return;
    if (GetObjectReference()->GetFormType() == ACTI_ID || GetObjectReference()->GetFormType() == DOOR_ID || GetObjectReference()->GetFormType() == LIGH_ID)
    {
        TESGameSoundHandle* phandle = m_Extra.GetSound();
        if (phandle)
        {
            phandle->Stop();
            phandle->Release();
            m_Extra.RemoveExtra(EXTRA_SOUND);
        }
    }
}

class NiAVObject;
class TESObjectREFR;

// Builds a box of the given extents in a colour.

// GLOBAL PC1.2.1 0x00B06530 XB1.2.1 0x82A70264 PC1.2 0x00B06530 PC1.1 0x00AEE620 PC1.0 0x00AD7BD8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fAnimationMult;


// Asks a tree reference's base tree for the seed entry at the reference's seed index.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7820 XB1.2.1 0x822198D0 PC1.2 0x004D7810 PC1.1 0x004CDE30 PC1.0 0x004CDFE0 XB1.0 ?.
UInt32 TESObjectREFR::GetSeed()
{
    UInt32 result = 0;
    if (GetObjectReference()->GetFormType() == TREE_ID) {
        TESObjectTREE* ptree = (TESObjectTREE*)GetObjectReference();
        if (ptree) {
            UInt8 iseedindex = m_Extra.GetSeedIndex();
            result = ptree->GetSeedAtIndex(iseedindex);
        }
    }
    return result;
}

// Size of the saved state of a sequence, skipped for sequences that are not found.
// Loads the saved animation states of a controller manager: each named sequence is activated if needed and given its
// saved time, and the particle systems under the node are stepped up to that time.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004DA8F0 XB1.2.1 0x82215250 PC1.2 0x004DA8F0 PC1.1 0x004D0390 PC1.0 0x004D0590 XB1.0 ?.
void TESObjectREFR::LoadControllerManager(NiControllerManager* apManager, NiAVObject* apObj3D, float afTime)
{
    if (afTime == -1.0f)
        afTime = fCellAppTime;
    UInt16 icount;
    pSaveLoadGame->LoadGameData(&icount, 2);
    if (icount > 0xFDE8)
        icount = 0;
    UInt32 isequenceCount = 0;
    if (apManager)
    {
        isequenceCount = apManager->m_kSequenceArray.m_usSize;
        if (icount)
            apManager->m_uFlags |= 8;
    }
    bool banyFound = false;
    for (SInt32 i = 0; i < (SInt32)icount; i++)
    {
        char pname[0x104];
        if (pSaveLoadGame->GetCurrentVersion() >= 0x15 && pSaveLoadGame->GetCurrentVersion() < 0x17)
        {
            ANIM_GROUP_ENUM egroup;
            pSaveLoadGame->LoadGameData(&egroup, 4);
            if (egroup < ANIM_GROUP_COUNT)
                strcpy(pname, animGroupInfo[egroup].pName);
            else
                memset(pname, 0, MAX_PATH);
        }
        if (pSaveLoadGame->GetCurrentVersion() < 0x15 || pSaveLoadGame->GetCurrentVersion() >= 0x17)
        {
            UInt8 clength;
            pSaveLoadGame->LoadGameData(&clength, 1);
            memset(pname, 0, MAX_PATH);
            pSaveLoadGame->LoadGameData(pname, clength);
        }
        BSAnimGroupSequence* pseq = 0;
        if (apManager)
        {
            for (UInt32 n = 0; n < isequenceCount; n++)
            {
                NiControllerSequence* pCandidate = apManager->m_kSequenceArray.m_pBase[n];
                if (pCandidate && !strcmp(pCandidate->GetName(), pname))
                {
                    pseq = (BSAnimGroupSequence*)pCandidate;
                    break;
                }
            }
        }
        if (pseq)
        {
            if (!pseq->GetState())
                pseq->Activate(0, false, 1.0f, 0.0f, 0, false);
            pseq->LoadGame(afTime);
            if (apObj3D && HasParticleSystem(apObj3D))
            {
#ifdef VIBLIVION
                double dSequenceTime = (double)pseq->GetOffset() + (double)afTime;
                if (!_finite(dSequenceTime) || dSequenceTime < 0.0)
                    dSequenceTime = 0.0;
                else if (dSequenceTime > 300.0)
                    dSequenceTime = 300.0;
                float fstartTime = (float)((double)afTime - dSequenceTime);
                if (fstartTime < 0.0f)
                    fstartTime = 0.0f;
                float fStepTime = (float)(((double)afTime - (double)fstartTime) / 20.0);
                fStepTime = (fStepTime < 0.016666600480675697f) ? 0.016666600480675697f : fStepTime;
                float fCur = fstartTime;
                if (fCur < afTime)
                {
                    do
                    {
                        apObj3D->UpdateSelected(fCur);
                        float fNext = fCur + fStepTime;
                        if (fNext <= fCur)
                            break;
                        fCur = fNext;
                    } while (fCur < afTime);
                }
#else
                float fsequenceTime = pseq->GetOffset() + afTime;
                float fStepTime = fsequenceTime;
                float fstartTime = afTime - fsequenceTime;
                if (fstartTime < 0.0f)
                    fstartTime = 0.0f;
                fStepTime = (float)(fStepTime / 20.0f);
                fStepTime = (fStepTime < 0.016666600480675697f) ? 0.016666600480675697f : fStepTime;
                float fCur = fstartTime;
                if (fCur < afTime)
                {
                    do
                    {
                        apObj3D->UpdateSelected(fCur);
                        fCur += fStepTime;
                    } while (fCur < afTime);
                }
#endif
            }
            banyFound = true;
        }
        else
            pSaveLoadGame->AdvanceBuffer(BSAnimGroupSequence::GetSequenceSaveSize());
    }
    if (banyFound && apObj3D)
        apObj3D->Update(afTime, true);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E31E0 XB1.2.1 0x82215740 PC1.2 0x004E31E0 PC1.1 0x004D7DE0 PC1.0 0x004D7FA0 XB1.0 ?.
void TESObjectREFR::LoadHavokData(UInt16 aiSaveSize)
{
    UInt16 sboneCount;
    if (pSaveLoadGame->GetCurrentVersion() < 0x51)
    {
        LoadHavokDataPreVersion81(aiSaveSize);
        return;
    }
    NiAVObject* pobj3D = (NiAVObject*)m_spData3D;
    NiNode* pNode = (NiNode*)pobj3D;
    if (pNode)
    {
        HavokSaveData havokSaveData;
        LoadGameData(&havokSaveData, 1);
        LoadGameData(&sboneCount, 2);
        Actor* pactor = 0;
        if (IsActor())
        {
            pactor = (Actor*)this;
            if (havokSaveData.cFlags & 8)
                pactor->SetHavokWeapon(1);
            else
                pactor->SetHavokWeapon(0);
        }
        HavokSaveData currentHavokSaveData;
        GetHavokDataSaveSize(&currentHavokSaveData);
        UInt16 scurrentBoneCount = currentHavokSaveData.sActiveBoneCount + currentHavokSaveData.sInactiveBoneCount;
        if (sboneCount != scurrentBoneCount)
        {
            Warning("Havok data bone count differs on reference %s %08X.  Original count: %i, Current count: %i.  This should only happen with art changes.",
                GetFormEditorID(), GetFormID(), sboneCount, scurrentBoneCount);
            UInt8 ucCurrent = currentHavokSaveData.cFlags & 8;
            UInt8 ucSaved = havokSaveData.cFlags & 8;
            if (ucSaved != ucCurrent)
                Warning("Bone count difference likely due to weapon bone difference.  Saved: %s Current: %s",
                    ucSaved ? "true" : "false", ucCurrent ? "true" : "false");
            pSaveLoadGame->AdvanceBuffer(aiSaveSize - 3);
            if (IsActor())
                bhkBlendController::DoKnockDown(pNode, NiPoint3::ZERO, true, 0.0f, false);
            return;
        }
        // The walk data reuses the saved header, so its flags are the saved flags.
        havokSaveData.pRef = this;
        havokSaveData.pObj3D = pNode;
        havokSaveData.pCollisionRoot = bhkNiCollisionObject::GetbhkNiCollisionObject(pNode);
        bhkWorld::ObjectRecData recData;
        recData.eAction = bhkWorld::OA_TOTAL;
        recData.bRecurse = true;
        recData.uDataA[0].p = &havokSaveData;
        if (IsActor())
        {
            bhkWorld::SetMotion(pNode, hkMotion::MOTION_DYNAMIC, true, false);
            pNode->Update(0.0f, false);
        }
        bhkWorld::DoObjectRec(pNode, recData, TESObjectREFR::LoadHavokDataForCollisionObject);
        if (pactor && pactor->IsParalyzed())
        {
            bhkRigidBody::SetFixed(pNode, true);
            bhkWorld::SetMotion(pNode, hkMotion::MOTION_DYNAMIC, true, false);
            Animation* panim = pactor->GetAnimation();
            if (panim)
            {
                panim->ClearGroup(AGS_WHOLE_BODY, 0.0f);
                panim->ClearAccumRootTranslate();
            }
        }
        if (!IsActor())
            pNode->Update(0.0f, false);
    }
    else
    {
        Warning("Cannot load Havok data for reference %s %08X because it has no 3D.", GetFormEditorID(), GetFormID());
        pSaveLoadGame->AdvanceBuffer(aiSaveSize);
    }
}

// Reads the base form, position, scale and rotation of a REFR record.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D8440 XB1.2.1 0x8221F888 PC1.2 0x004D8430 PC1.1 0x004CE680 PC1.0 0x004CE830 XB1.0 ?.
bool TESObjectREFR::GetDistant3DDataFromFile(TESFile* apFile, DISTANT_3D_REF_DATA* apData)
{
    bool bResult = false;
    if (apData && apFile && apFile->GetTESForm() == REFR_ID)
    {
        FILE_POS_ROT refposrot;
        float fscale = 1.0f;
        NiPoint3 landnormal(0.0f, 0.0f, 0.97f);
        memset(&refposrot, 0, sizeof(refposrot));
        memset(apData, 0, sizeof(DISTANT_3D_REF_DATA));
        CHUNK_ID chunkid = apFile->GetTESChunk();
        while (chunkid)
        {
            switch (chunkid)
            {
            case 0x454D414E:
            {
                UInt32 irefID = 0;
                apFile->GetChunkData(irefID);
                apData->pBaseObj = (TESBoundObject*)TESForm::GetFormByNumericID(irefID);
                break;
            }
            case 0x444F4C58:
                apFile->GetChunkData(&landnormal, 0xC);
                break;
            case 0x4C435358:
                apFile->GetChunkData(fscale);
                break;
            case 0x41544144:
                apFile->GetChunkData(&refposrot, 0x18);
                break;
            }
            if (chunkid == 0x41544144)
                break;
            if (!apFile->NextChunk())
                break;
            chunkid = apFile->GetTESChunk();
        }
        if (apData->pBaseObj)
        {
            landnormal.x = landnormal.x * 0.5f + 0.5f;
            if (landnormal.x >= 0.97f)
                landnormal.x = 0.97f;
            landnormal.y = landnormal.y * 0.5f + 0.5f;
            if (landnormal.y >= 0.97f)
                landnormal.y = 0.97f;
            landnormal.z = landnormal.z * 0.5f + 0.5f;
            if (landnormal.z >= 0.97f)
                landnormal.z = 0.97f;
            apData->PosNorm = NiPoint3((float)FastFloatToInt(refposrot.pos.x), (float)FastFloatToInt(refposrot.pos.y), (float)FastFloatToInt(refposrot.pos.z));
            apData->PosNorm = apData->PosNorm + landnormal;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            fscale = fscale * 100.0f;
            fscale = floorf(fscale);
            apData->Rotation = refposrot.rot;
            apData->fScaleColor = fscale + 0.9700000286102295;
#else
            // 1.0/1.1 add a float 0.97 (fadd dword) and store the scale before the rotation.
            fscale = floorf(fscale * 100.0f);
            apData->fScaleColor = fscale + 0.97f;
            apData->Rotation = refposrot.rot;
#endif
            bResult = true;
        }
    }
    return bResult;
}




// Rebuilds the reference's 3D parts with the timer paused: a creature gets its default worn items (or a
// middle-high process takes them over) and each of its NIF files beside the skeleton cloned, scaled and
// attached under Bip01 (skinned parts through their skin attachment node); an NPC re-dresses; any other base
// form replaces its model.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E1580 XB1.2.1 0x8221B9A8 PC1.2 0x004E1580 PC1.1 0x004D88C0 PC1.0 0x004D8A80 XB1.0 ?.
bool TESObjectREFR::ReplaceModel()
{
    TESForm* pBase = data.pObjectReference;
    BipedAnim* bipedPtr = GetBiped();
    appTimer.Disable();
    Animation* panim = GetAnimation();
    if (panim)
        panim->ZeroGlobalTransform();
    bool breturn;
    NiAVObject* p3D = m_spData3D;
    switch (data.pObjectReference->GetFormType())
    {
    case CREA_ID:
    {
        if (p3D)
        {
            TESCreature* pcreature = (TESCreature*)pBase;
            bool abweararmor = true;
            bool abwearweapon = true;
            if (IsActor())
            {
                TESPackage* pPack = ((Actor*)this)->GetCurrentPackage();
                if (pPack)
                {
                    if (pPack->GetForceUnequipArmor())
                        abweararmor = false;
                    if (pPack->GetForceUnequipWeapon())
                        abwearweapon = false;
                }
            }
            if (pSaveLoadGame->GetAllowChanges() && (pSaveLoadGame->GetChangeFlags(this, 1) & 0x8000000))
                pcreature->InitWorn(this);
            else
                pcreature->InitDefaultWorn((Actor*)this, abweararmor, abwearweapon, 0);
            for (BSSimpleList<const char*>* pcreatureFileList = pcreature->GetNIFFiles(); pcreatureFileList; pcreatureFileList = pcreatureFileList->m_pkNext)
            {
                if (pcreatureFileList->IsEmpty())
                    break;
                char pfullPathFilename[260];
                strcpy(pfullPathFilename, pcreature->GetModel());
                char* pslash = strrchr(pfullPathFilename, '\\');
                strcpy(pslash + 1, pcreatureFileList->m_item);
                NiNode* pcreatureSkin = pModelLoader->LoadFile(pfullPathFilename, false, NiBSLODNode::LOD_MULT_ACTORS, 1);
                if (!pcreatureSkin)
                    continue;
                float fScale = GetScale();
                BSCloningProcess cloneData(fScale);
                NiPointer<NiAVObject> spdeepCopy;
                NiObject* pclone;
                if (HasMorpherController(pcreatureSkin))
                {
                    spdeepCopy = tes->CreateDeepCopySameTextures(pcreatureSkin, cloneData);
                    pclone = spdeepCopy;
                }
                else
                    pclone = pcreatureSkin->Clone(cloneData);
                bool bskinned = Animation::FindSkinnedNode((NiNode*)pclone);
                NiAVObject* pBone = GetActorBone(p3D, "Bip01");
                if (bskinned && pBone)
                {
                    NiAVObject* pparent = pBone->GetObjectByName("SkinAttachment");
                    if (pparent)
                        ((NiNode*)pparent)->AttachChild((NiNode*)pclone, true);
                    else
                        ((NiNode*)pBone->GetParent())->AttachChild((NiNode*)pclone, true);
                    BipedAnim::AttachToSkeleton((NiNode*)p3D, (NiNode*)pclone, 0);
                }
                else
                    BipedAnim::AttachToParent((NiNode*)p3D, (NiNode*)pclone, 0, 0, BO_NONE, 0);
            }
        }
        breturn = true;
        break;
    }
    case NPC__ID:
        if (bipedPtr)
            ((TESNPC*)pBase)->ReplaceRefModel(this);
        breturn = true;
        break;
    default:
        breturn = ((TESObject*)data.pObjectReference)->ReplaceModel();
        break;
    }
    appTimer.Enable();
    return breturn;
}

// Attaches a weapon to the reference: through the biped when it has one (both the first and third person
// biped for the player), else loads the weapon model on the weapon or bow node. Then sheathes or draws it to
// match the actor, reattaches the bow animation and refreshes the lighting and alpha.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E1900 XB1.2.1 0x8221BE40 PC1.2 0x004E1900 PC1.1 0x004D8C10 PC1.0 0x004D8DD0 XB1.0 ?.
void TESObjectREFR::AttachWeapon(TESObjectWEAP* apWeapon)
{
    if (!m_spData3D)
        return;
    BipedAnim* pbiped = GetBiped();
    Actor* pactor = 0;
    if (IsActor())
        pactor = (Actor*)this;
    if (this == pPlayer)
    {
        if (pbiped)
            pbiped->AttachBipedWeapon(apWeapon);
        bool bThird = pPlayer->Is3rdPerson();
        pbiped = (BipedAnim*)pPlayer->GetBiped(bThird);
    }
    if (pbiped)
        pbiped->AttachBipedWeapon(apWeapon);
    else if (apWeapon && static_cast<TESModel*>(apWeapon))
    {
        UInt32 uiSlot = 9;
        if ((UInt8)apWeapon->GetWeaponType() == WEAPON_MARKSMAN_BOW)
            uiSlot = 0xE;
        NiAVObject* pweapon = BipedAnim::LoadAndAttachAddOn(static_cast<TESModel*>(apWeapon)->GetModel(), (BIPED_OBJECT)uiSlot, this, 0);
        if ((UInt8)apWeapon->GetWeaponType() == WEAPON_MARKSMAN_BOW)
            pweapon->SetName("Bow");
        else
        {
            BSStringT<char> newName;
            newName.SPrintF("%s (%08X)", bipedObjectName[9], apWeapon->GetFormID());
            pweapon->SetName(newName.m_data);
        }
        if (!pSaveLoadGame->GetLoading())
        {
            bool bdrawn = pactor->IsWeaponDrawn();
            if (!bdrawn && !pactor->GetCurrentAIProcess()->GetSheathedWeaponBone(0))
            {
                bdrawn = 1;
                pactor->GetCurrentAIProcess()->SetWeaponDrawn(1);
            }
            BaseProcess* pDrawProcess = pactor->GetCurrentAIProcess();
            pDrawProcess->ForceWeaponDrawnSheathed(bdrawn, 0, pactor->GetAnimation(), pactor);
        }
    }
    if (!pactor)
        return;
    if ((UInt8)apWeapon->GetWeaponType() == WEAPON_MARKSMAN_BOW)
        pactor->ReloadTargets(true);
    BaseProcess* pprocess = pactor->GetCurrentAIProcess();
    if (pprocess && (UInt8)apWeapon->GetWeaponType() == WEAPON_MARKSMAN_BOW)
    {
        if (this == pPlayer)
            pprocess->SetArrowBone(pPlayer->GetAnimation(true));
        pprocess->SetArrowBone(TESObjectREFR::GetAnimation());
    }
    pactor->InitLightingPropertyPtr(m_spData3D);
    pactor->UpdateAlpha();
}

// GLOBAL PC1.2.1 0x00B35F04 XB1.2.1 ? PC1.2 0x00B35F04 PC1.1 0x00AF37BC PC1.0 0x00ADB53C XB1.0 ?. Name src: inferred
bool g_bActivateResult;
// GLOBAL PC1.2.1 0x00B35F00 XB1.2.1 ? PC1.2 0x00B35F00 PC1.1 0x00AF37B8 PC1.0 0x00ADB538 XB1.0 ?. Name src: inferred
SInt32 g_iActivateScriptDepth;

// Loads the saved Havok state of a reference's collision objects.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E0AB0 XB1.2.1 0x822160F0 PC1.2 0x004E0AB0 PC1.1 0x004D5560 PC1.0 0x004D5730 XB1.0 ?.
void TESObjectREFR::LoadHavokDataPreVersion81(UInt16 aiSaveSize)
{
    UInt8 chavokDataFlags = 0;
    UInt8 ccurrentBoneCount;
    if (pSaveLoadGame->GetCurrentVersion() < 0x16)
    {
        this->LoadGameData(&ccurrentBoneCount, 1);
        if (ccurrentBoneCount)
            chavokDataFlags |= 1;
    }
    NiAVObject* pobj3D = (NiAVObject*)this->m_spData3D;
    NiNode* pNode = (NiNode*)pobj3D;
    if (pNode)
    {
        if (pSaveLoadGame->GetCurrentVersion() >= 0x2B)
            this->LoadGameData(&chavokDataFlags, 1);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x16 && pSaveLoadGame->GetCurrentVersion() < 0x2B)
        {
            this->LoadGameData(&ccurrentBoneCount, 1);
            if (ccurrentBoneCount)
                chavokDataFlags |= 1;
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x18)
        {
            this->LoadGameData(&ccurrentBoneCount, 1);
            HavokSaveData havokSaveData;
            this->GetHavokDataSaveSize(&havokSaveData);
            UInt8 cboneCount = (UInt8)havokSaveData.sInactiveBoneCount + (UInt8)havokSaveData.sActiveBoneCount;
            if (cboneCount != ccurrentBoneCount)
            {
                UInt32 uiRefID = this->GetFormID();
                Warning("Havok data bone count differs on reference %s %08X.  Original count: %i, Current count: %i.  This should only happen with art changes.",
                    this->GetFormEditorID(), uiRefID, ccurrentBoneCount, cboneCount);
                pSaveLoadGame->AdvanceBuffer((UInt16)aiSaveSize - 2);
                if (this->IsActor())
                    bhkBlendController::DoKnockDown(pNode, NiPoint3::ZERO, true, 0.0f, false);
                return;
            }
        }
        bhkWorld::ObjectRecData recData;
        recData.eAction = bhkWorld::OA_TOTAL;
        recData.bRecurse = true;
        recData.uDataA[0].p = bhkNiCollisionObject::GetbhkNiCollisionObject(pNode);
        recData.uDataA[1].p = this;
        recData.uDataA[2].i = chavokDataFlags;
        recData.uDataA[3].i = 0;
        bhkWorld::DoObjectRec(pNode, recData, TESObjectREFR::LoadHavokDataForCollisionObjectPreVersion81);
        if (this->IsActor() && this->IsParalyzed())
        {
            bhkRigidBody::SetFixed(pNode, true);
            bhkWorld::SetMotion(pNode, hkMotion::MOTION_DYNAMIC, true, false);
            Animation* panim = this->GetAnimation();
            if (panim)
            {
                panim->ClearGroup(AGS_WHOLE_BODY, 0.0f);
                panim->ClearAccumRootTranslate();
            }
        }
        pNode->Update(0.0f, false);
    }
    else
    {
        Warning("Cannot load Havok data for reference %s %08X because it has no 3D.",
            this->GetFormEditorID(), this->GetFormID());
        pSaveLoadGame->AdvanceBuffer((UInt16)aiSaveSize);
    }
}

// Activates the reference: a scripted reference without an OnActivate block override gets the activate
// action and its script run (logged when it is the console selection); otherwise the base form's Activate.
// Unconscious activators skip the script; a mounted actor can't activate furniture.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DD260 XB1.2.1 0x8221EFB0 PC1.2 0x004DD260 PC1.1 0x004D2380 PC1.0 0x004D2580 XB1.0 ?.
bool TESObjectREFR::Activate(TESObjectREFR* apActionRef, bool abIdFlag, TESBoundObject* apObjecttoGet, SInt32 aiCount)
{
    bool bskipFadeOutActionCheck = false;
    g_bActivateResult = false;
#ifdef VIBLIVION_OBSE
    OBSEHooks::Activate(this, apActionRef);  // OBSE's OnActivate event
#endif
    if (apActionRef && apActionRef->IsActor() && ((Actor*)apActionRef)->GetCurrentAIProcess()
        && !((Actor*)apActionRef)->GetCurrentAIProcess()->GetProcessLevel() && ((Actor*)apActionRef)->GetCurrentAIProcess()->GetFadeState() == BaseProcess::FADE_TELEPORT_OUT)
        bskipFadeOutActionCheck = true;
    if (GetDestroyed())
        return true;
    if (apActionRef)
    {
        if (apActionRef->IsActor() && ((Actor*)apActionRef)->GetHorse()
            && GetObjectReference()->GetFormType() == ACTI_ID)
            return false;
        if (!bskipFadeOutActionCheck)
        {
            if (Interface::GetTargetREFR() == this)
            {
                char tempString[MAX_PATH];
                sprintf(tempString, "'%s' activated %s '%s'", TESFullName::GetFullName(apActionRef->GetObjectReference()), GetObjectReference()->GetFormTypeString(),
                    TESFullName::GetFullName(GetObjectReference()));
                Interface::PrintLine(tempString);
            }
            if ((apActionRef != pPlayer || !pPlayer->bHasGrabbedObject) && !m_Extra.GetAction(OBJECT_ACTION_USE_DEFAULT))
            {
                this->m_Extra.SetAction(OBJECT_ACTION_ACTIVATE);
                m_Extra.SetActionRef(apActionRef);
                if (g_iActivateScriptDepth < 5)
                {
                    g_iActivateScriptDepth++;
                    RunScript();
                    g_iActivateScriptDepth--;
                }
                return g_bActivateResult;
            }
        }
    }
    switch (GetObjectReference()->GetFormType())
    {
    case DOOR_ID:
    {
        DoorTeleportData* pTel = m_Extra.GetTeleport();
        if (pTel && apActionRef == pPlayer && pPlayer->GetCurrentAIProcess()->GetFadeState() != BaseProcess::FADE_TELEPORT_OUT)
        {
            TESObjectCELL* pcell = pTel->GetTeleportCell();
            if (pcell && pcell->GetInterior())
                pcell->ProcessActors();
        }
        break;
    }
    case STAT_ID:
    case TREE_ID:
        return false;
    }
    if (data.pObjectReference->Activate(this, apActionRef, abIdFlag, apObjecttoGet, aiCount))
    {
        pPlayer->CheckForQuestTargetUpdate(apActionRef);
        g_bActivateResult = true;
        return true;
    }
    return false;
}

// Enables the reference: clears the disabled flag, gives a mobile object without a process a low process,
// loads the 3D (or queues it) in an attached cell with its sound and light caster, ends the actor's package
// and processes it, then enables or disables its enable-state children.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004DD850 XB1.2.1 0x8221FC28 PC1.2 0x004DD850 PC1.1 0x004D6400 PC1.0 0x004D65C0 XB1.0 ?.
void TESObjectREFR::Enable()
{
    if (!GetDisabled())
        return;
    SetAltered(true);
    AddChange(CHANGE_REFR_DISABLE_STATE);
    SetDisabled(false);
    if (IsActor())
        ResetInventory(true);
    MobileObject* pmob = 0;
    if (IsMobileObject())
    {
        pmob = (MobileObject*)this;
        if (!pmob->GetCurrentAIProcess())
        {
            pmob->pCurrentProcess = new LowProcess();
            g_processManager.AddReference(pmob, PROCESS_TYPE_LOW, false, false, 0);
        }
    }
    if (GetParentCell() && GetParentCell()->GetAttached() && !Get3D() && !pModelLoader->IsReferenceQueued(this))
    {
        if (pmob && pmob->IsActor())
            pmob->MovetoHigh();
        AttachSound(true);
        if (!GetDelete() && GetObjectReference()
            && (GetObjectReference()->GetFormType() == LIGH_ID || GetObjectReference()->GetFormType() == ACTI_ID || !IsMarker()))
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            if (!bUseMultiThreadedTrees.uValue.b && GetObjectReference()->GetFormType() == TREE_ID)
                tes->AttachModel(this, pParentCell, 0, 0);
            else
#endif
            { TESObjectCELL* pCell = pParentCell; pModelLoader->QueueReference(this, tes->GetCellPriority(pCell, 0)); }
        }
        if (Get3D() && GetObjectReference() && GetObjectReference()->GetFormType() == LIGH_ID)
        {
            REFR_LIGHT* plight = m_Extra.GetLight();
            if (plight && plight->spLight)
                BSShaderManager::GetShadowSceneNode(0)->UpdateLight(plight->spLight);
        }
    }
    if (pmob)
    {
        pmob->ChangeProcessLevel();
        if (pmob->IsActor() && pmob->GetCurrentAIProcess())
        {
            pmob->GetCurrentAIProcess()->UpdateMissedPackages((Actor*)pmob, 1);
            ((Character*)pmob)->EvaluatePackage();
            if (pmob->GetCurrentAIProcess()->GetProcessLevel())
                pmob->Process(0.0f);
        }
    }
    pPlayer->CheckForQuestTargetUpdate(this);
    for (BSSimpleList<TESObjectREFR*>* plist = GetEnableStateChildList(); plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        TESObjectREFR* pchild = plist->m_item;
        if (pchild->GetEnableStateInverse())
            pchild->Disable();
        else
            pchild->Enable();
    }
}

class TESFile;
class TESObjectREFR;
class ChangeData;
struct LoadFormHeader;
struct ExpiredCellData;
template <class T> class NiTSimpleList;

// FUNCTION PC1.2.1 0x004D97B0 XB1.2.1 0x822248F0 PC1.2 0x004D97B0 PC1.1 0x004D4080 PC1.0 0x004D4250 XB1.0 ?.
template NiTMapBase<NiTPointerAllocator<unsigned int >, TESObjectREFR*, bool >::~NiTMapBase();


// FUNCTION PC1.2.1 0x004D97D0 XB1.2.1 0x82224A78 PC1.2 0x004D97D0 PC1.1 0x004D4110 PC1.0 0x004D42E0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006ECC80 XB1.2.1 ? PC1.2 F0x0051C110 PC1.1 F0x007B4860 PC1.0 F0x004A7AF0 XB1.0 ?.
TESObjectCELL* TESObjectREFR::GetParentCell()
{
    return pParentCell;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D9B40 XB1.2.1 ? PC1.2 F0x004D9B40 PC1.1 F0x00771F00 PC1.0 F0x007FF0E0 XB1.0 ?.
TESBoundObject* TESObjectREFR::GetObjectReference()
{
    return data.pObjectReference;
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x004A9720 XB1.2.1 ? PC1.2 F0x0065A6E0 PC1.1 F0x00646110 PC1.0 F0x004A20D0 XB1.0 ?.
float TESObjectREFR::GetAngleX()
{
    return data.Angle.x;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006C5420 XB1.2.1 ? PC1.2 0x004D8990 PC1.1 F0x007042D0 PC1.0 F0x0066AC90 XB1.0 ?.
void TESObjectREFR::SetObjectReference(TESBoundObject* apObject)
{
    data.pObjectReference = (TESBoundObject*)apObject;
}

// Creates a reference of a form type for loading.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004DB260 XB1.2.1 0x822168A8 PC1.2 0x004DB260 PC1.1 0x004D5840 PC1.0 0x004D5A10 XB1.0 ?.
TESObjectREFR* TESObjectREFR::CreateReference(UInt8 aeType, bool abadd)
{
    TESObjectREFR* pretref = 0;
    switch (aeType)
    {
    case 0x31:
        pretref = new TESObjectREFR;
        break;
    case 0x32:
        pretref = new Character(abadd);
        break;
    case 0x33:
        pretref = new Creature(abadd);
        break;
    }
    return pretref;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AB40 XB1.2.1 ? PC1.2 0x0046AA00 PC1.1 0x00464A60 PC1.0 0x00464AB0 XB1.0 ?.
void TESForm::SetStartsDead(bool abStartsDead)
{
    if (abStartsDead)
        iFormFlags |= 0x80000;
    else
        this->iFormFlags &= ~0x80000;
}

// Classifies the reference owning a scene object by its base form type.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004E0CF0 XB1.2.1 0x82216748 PC1.2 0x004E0CF0 PC1.1 0x004D57A0 PC1.0 0x004D5970 XB1.0 ?.
UInt32 TESObjectREFR::GetLightingObjectType(NiAVObject* ap3D)
{
    UInt32 result = 0;
    if (ap3D)
    {
        TESObjectREFR* pRef = TESObjectREFR::FindReferenceFor3D(ap3D);
        if (pRef)
        {
            switch (pRef->GetObjectReference()->GetFormType())
            {
            case ACTI_ID:
            case DOOR_ID:
            case STAT_ID:
                result = 1;
                break;
            case CONT_ID:
            case FURN_ID:
                result = 2;
                break;
            case NPC__ID:
            case CREA_ID:
                result = 3;
                break;
            case ARMO_ID:
            case CLOT_ID:
            case WEAP_ID:
            case AMMO_ID:
                result = 4;
                break;
            case INGR_ID:
            case MISC_ID:
            case KEYM_ID:
                result = 5;
                break;
            default:
                result = 6;
                break;
            }
        }
    }
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PlayerCharacter::ClearDroppedReference(TESObjectREFR* apRef)
{
    DroppedRefList.Remove(apRef);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float TESCreature::GetBaseScale()
{
    return this->fBaseScale;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESForm::IsRecentPCDrop()
{
    return ((iFormFlags >> 22) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESSaveLoadGame::GetReconstructedAllObjects()
{
    return m_bReconstructedAllObjects;
}
