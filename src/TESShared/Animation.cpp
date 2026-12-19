// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Animation.cpp).
#define ANIMATION_SMART_MANAGER
#include "BSShared/BSAssert.h"
#ifdef XENON
#include "BSShared/NiObjectGarbage.h"
#endif
#include <assert.h>
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendAccumTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMultiTargetTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKeyExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDefaultAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/type/hkColor.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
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
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/SunDamageEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSBipNode.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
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
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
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
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TeleportData.h"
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
#include "TESShared/TESEyes.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHair.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectANIO.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSound.h"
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
// Explicit specialization defined below (declared before first use).
template <>
const BSAnimGroupSequence* NiTPointerListBase<DFALL<const BSAnimGroupSequence*>, const BSAnimGroupSequence*>::Remove(
    const BSAnimGroupSequence* const& element);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00471230 XB1.2.1 0x821A1DC8 PC1.2 0x00471120 PC1.1 0x00469F00 PC1.0 0x00469FE0 XB1.0 ?.
void Animation::UpdateBipOnly(float afTime, NiPoint3* apTranslate, bool abControllers)
{
    if (pAccumRoot)
        pAccumRoot->SetTranslate(AccumRootTranslate);
    ((BSBipNode*)pAnimRoot)->UpdateBipOnly(afTime, pAccumRoot);
    if (pAccumRoot)
    {
        if (apTranslate)
            *apTranslate = pAccumRoot->GetTranslate();
        pAccumRoot->SetTranslate(NiPoint3::ZERO);
    }
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DC040 XB1.2.1 0x829DDE48 PC1.2 0x009DBD60 PC1.1 0x009A1960 PC1.0 0x0099C400 XB1.0 ?.
// DEST PC1.2.1 0x00A18580 XB1.2.1 0x82A177C8 PC1.2 0x00A182A0 PC1.1 0x009F0130 PC1.0 0x009DEAE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06530 XB1.2.1 0x82A70264 PC1.2 0x00B06530 PC1.1 0x00AEE620 PC1.0 0x00AD7BD8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fAnimationMult("fAnimationMult:General", 1.0f);
// INIT PC1.2.1 0x009DC0A0 XB1.2.1 ? PC1.2 0x009DBDC0 PC1.1 0x009A1980 PC1.0 0x0099C420 XB1.0 ?.
// DEST PC1.2.1 0x00A185B0 XB1.2.1 ? PC1.2 0x00A182D0 PC1.1 0x009F0140 PC1.0 0x009DEAF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06538 XB1.2.1 ? PC1.2 0x00B06538 PC1.1 0x00AEE600 PC1.0 0x00AD7BB8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fAnimationDefaultBlend("fAnimationDefaultBlend:General", 0.1f);
// INIT PC1.2.1 0x009DC100 XB1.2.1 ? PC1.2 0x009DBE20 PC1.1 0x009A19A0 PC1.0 0x0099C440 XB1.0 ?.
// DEST PC1.2.1 0x00A185E0 XB1.2.1 ? PC1.2 0x00A18300 PC1.1 0x009F0150 PC1.0 0x009DEB00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06540 XB1.2.1 ? PC1.2 0x00B06540 PC1.1 0x00AEE608 PC1.0 0x00AD7BC0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fMenuModeAnimBlend("fMenuModeAnimBlend:Interface", 0.0f);
// INIT PC1.2.1 0x009DC160 XB1.2.1 ? PC1.2 0x009DBE80 PC1.1 0x009A19C0 PC1.0 0x0099C460 XB1.0 ?.
// DEST PC1.2.1 0x00A18610 XB1.2.1 ? PC1.2 0x00A18330 PC1.1 0x009F0160 PC1.0 0x009DEB10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06548 XB1.2.1 ? PC1.2 0x00B06548 PC1.1 0x00AEE630 PC1.0 0x00AD7BE8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iAnimationClonePerLoop("iAnimationClonePerLoop:BackgroundLoad", 5);

// FUNCTION PC1.2.1 0x00470B80 XB1.2.1 0x821A29A0 PC1.2 0x00470A70 PC1.1 0x00469C20 PC1.0 0x00469D00 XB1.0 ?.

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00473D90 XB1.2.1 0x82199980 PC1.2 0x00473C80 PC1.1 0x0046D6F0 PC1.0 0x0046D7C0 XB1.0 ?.
AnimSequenceMultiple::AnimSequenceMultiple(AnimSequenceSingle* apSingleSeq)
{
    pSeqList = new NiTList<BSAnimGroupSequence const * >;
    AnimSequenceMultiple::SetSequence(apSingleSeq->GetSequenceToPlay(-1));
    apSingleSeq->SetSequence(0);
    delete apSingleSeq;
}

// FUNCTION PC1.2.1 0x00473E30 XB1.2.1 0x82199A60 PC1.2 0x00473D20 PC1.1 0x0046EFA0 PC1.0 0x0046F040 XB1.0 ?.

// FUNCTION PC1.2.1 0x00473D70 XB1.2.1 0x821A29F8 PC1.2 0x00473C60 PC1.1 0x0046EF80 PC1.0 0x0046F020 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004706B0 XB1.2.1 0x82199928 PC1.2 0x004705A0 PC1.1 0x00469CB0 PC1.0 0x00469D90 XB1.0 ?.
bool AnimSequenceSingle::RemoveSequence(BSAnimGroupSequence* apSeq)
{
    if (pSeq == (NiRefObject*)apSeq)
    {
        SetSequence(0);
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00471710 XB1.2.1 ? PC1.2 0x00471620 PC1.1 0x0046A590 PC1.0 0x0046A620 XB1.0 ?.
BSAnimGroupSequence* AnimSequenceSingle::GetSequenceToPlay(char aiSequenceIndex)
{
    return (BSAnimGroupSequence*)pSeq;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00471720 XB1.2.1 ? PC1.2 0x00471630 PC1.1 0x0046A5A0 PC1.0 0x0046A630 XB1.0 ?.
char AnimSequenceSingle::GetSequenceIndex(BSAnimGroupSequence* apSeq)
{
    return 0xFF;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00470BF0 XB1.2.1 0x82199DE0 PC1.2 0x00470AE0 PC1.1 0x0046A5E0 PC1.0 0x0046A670 XB1.0 ?.
BSAnimGroupSequence* AnimSequenceMultiple::GetSequenceToPlay(char aiSequenceIndex)
{
    SInt32 irand;
    if ((SInt8)aiSequenceIndex == -1 || (irand = (SInt8)aiSequenceIndex) >= pSeqList->GetSize())
        irand = Random() % this->pSeqList->GetSize();
    for (NiTListItem<BSAnimGroupSequence const*>* listIt = pSeqList->m_pkHead; listIt; listIt = listIt->m_pkNext)
    {
        BSAnimGroupSequence* pseq = (BSAnimGroupSequence*)listIt->m_element;
        if (!irand--)
            return pseq;
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00470CB0 XB1.2.1 0x82199E70 PC1.2 0x00470BA0 PC1.1 0x0046A6A0 PC1.0 0x0046A730 XB1.0 ?.
char AnimSequenceMultiple::GetSequenceIndex(BSAnimGroupSequence* apSeq)
{
    NiTListItem<BSAnimGroupSequence const*>* listIt = pSeqList->m_pkHead;
    char icount = 0;
    while (listIt)
    {
        if (apSeq == listIt->m_element)
            return icount;
        listIt = listIt->m_pkNext;
        icount++;
    }
    return 0xFF;
}

// Time into the sequence.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00470CE0 XB1.2.1 ? PC1.2 0x00470BD0 PC1.1 0x00469CD0 PC1.0 0x00469DB0 XB1.0 ?.
float GetDuration(BSAnimGroupSequence* apSequence)
{
    if (!apSequence) return 0.0f;
    return apSequence->GetEndKeyTime() - apSequence->GetBeginKeyTime();
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00470A40 XB1.2.1 0x821A22F8 PC1.2 0x00470930 PC1.1 0x0046A200 PC1.0 0x0046A290 XB1.0 ?.
// FUNCTION PC1.2.1 0x00470A50 XB1.2.1 0x821A2318 PC1.2 0x00470940 PC1.1 0x0046A210 PC1.0 0x0046A2A0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00470A70 XB1.2.1 0x821A2338 PC1.2 0x00470960 PC1.1 0x0046A230 PC1.0 0x0046A2C0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >,unsigned short,AnimSequenceBase *>;

// FUNCTION PC1.2.1 0x00471340 XB1.2.1 ? PC1.2 0x00471250 PC1.1 0x0046CA80 PC1.0 0x0046CB70 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,unsigned short,AnimSequenceBase *>;

// FUNCTION PC1.2.1 0x00471360 XB1.2.1 0x821A23A0 PC1.2 0x00471270 PC1.1 0x0046CAA0 PC1.0 0x0046CB90 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned short, AnimSequenceBase * >;

// FUNCTION PC1.2.1 0x00473D00 XB1.2.1 ? PC1.2 0x00473BF0 PC1.1 0x0046D5D0 PC1.0 0x0046D6A0 XB1.0 ?.
template <>
NiTPointerMap<unsigned short, AnimSequenceBase * >::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x00475B40 XB1.2.1 0x821A1F00 PC1.2 0x00475A50 PC1.1 0x0046D5B0 PC1.0 0x0046D680 XB1.0 ?.
// FUNCTION PC1.2.1 0x00473CB0 XB1.2.1 ? PC1.2 0x00473BA0 PC1.1 0x0046D560 PC1.0 0x0046D630 XB1.0 ?.
template class NiTPointerMap<unsigned short, AnimSequenceBase * >;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00470BA0 XB1.2.1 0x821998A0 PC1.2 0x00470A90 PC1.1 0x00469C60 PC1.0 0x00469D40 XB1.0 ?.
void AnimSequenceSingle::SetSequence(BSAnimGroupSequence* apSeq)
{
    if (pSeq)
    {
#ifdef XENON
        // Xbox parks the last reference for NiObjectGarbage::Update instead of freeing it here.
        if (pSeq->GetRefCount() == 1)
            NiObjectGarbage::Add(pSeq);
#endif
        this->pSeq->DecRefCount();
    }
    pSeq = apSeq;
    if (pSeq)
        pSeq->IncRefCount();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00471930 XB1.2.1 0x82199C30 PC1.2 0x00471820 PC1.1 0x0046CB00 PC1.0 0x0046CBD0 XB1.0 ?.
void AnimSequenceMultiple::SetSequence(BSAnimGroupSequence* apSeq)
{
    ((NiRefObject*)apSeq)->IncRefCount();
    pSeqList->AddTail(apSeq);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00473E50 XB1.2.1 0x82199CD8 PC1.2 0x00473D60 PC1.1 0x0046D8C0 PC1.0 0x0046D960 XB1.0 ?.
bool AnimSequenceMultiple::RemoveSequence(BSAnimGroupSequence* apSeq)
{
#ifdef XENON
    if (((NiRefObject*)apSeq)->GetRefCount() == 1)
        NiObjectGarbage::Add(((NiRefObject*)apSeq));
#endif
    ((NiRefObject*)apSeq)->DecRefCount();
    pSeqList->Remove(apSeq);
    if (this->pSeqList->GetSize() == 0)
    {
        delete pSeqList;
        pSeqList = 0;
        return true;
    }
    return false;
}

// FUNCTION PC1.2.1 0x00473EB0 XB1.2.1 0x82199EB0 PC1.2 0x00473DC0 PC1.1 0x0046D920 PC1.0 0x0046D9C0 XB1.0 ?.
Animation::Animation() : spManager(0)
{
    pAnimRoot = 0;
    pAccumRoot = 0;
    movementDelta = NiPoint3::ZERO;
    AccumRootTranslate = NiPoint3::ZERO;
    m_fLooking = 0.0f;
    cSkipUpdate = 0xFF;
    cSkipNextBlend = 0;
    iState = 0;
    time = 0.0f;
    spManager = 0;
    pAnimIdle = 0;
    pAnimIdleQueued = 0;
    memset(&pAnimIdleFreeWhenInactive[0], 0, sizeof(pAnimIdleFreeWhenInactive));
    pAnimSequenceMap = new NiTPointerMap<unsigned short, AnimSequenceBase*>(0x65);
    memset(pSoundPriorityBone, 0, sizeof(pSoundPriorityBone));
    memset(pCurrentSequence, 0, sizeof(pCurrentSequence));
    memset(group, 0xFF, sizeof(group));
    memset(nextGroup, 0xFF, sizeof(nextGroup));
    memset(action, 0xFF, sizeof(action));
    memset(loopCount, 0xFF, sizeof(loopCount));
    memset(nextLoops, 0xFF, sizeof(nextLoops));
    m_fAttackSpeed = m_fMoveSpeed = 1.0f;
    pReloadPowerAttacks = 0;
#ifdef VIBLIVION
    dTimeRemainder = 0.0;
    fPrevObservedTime = 0.0f;
#endif
}
#ifdef VIBLIVION

void Animation::RebaseAnimationTime(float afNewTime)
{
    if (!_finite(afNewTime))
        return;
    float fOldTime = time;
    if (_finite(fOldTime) && fOldTime != afNewTime)
        BSShiftSceneSubtreeAppTime(pAnimRoot, fOldTime, afNewTime, (NiControllerManager*)spManager);
    time = afNewTime;
    dTimeRemainder = 0.0;
    fPrevObservedTime = afNewTime;
}
#endif

// FUNCTION PC1.2.1 0x00471760 XB1.2.1 ? PC1.2 0x00471670 PC1.1 0x0046D640 PC1.0 0x0046D710 XB1.0 ?.
AnimSequenceSingle::~AnimSequenceSingle()
{
    if (pSeq)
    {
        BSStringT<char> seqFilename;
        seqFilename.Set(((NiControllerSequence*)this->pSeq)->GetName(), 0);
#ifdef XENON
        if (pSeq->GetRefCount() == 1)
            NiObjectGarbage::Add(pSeq);
#endif
        pSeq->DecRefCount();
        char* pcName = seqFilename.m_data;
        ModelLoader* pLoader = pModelLoader;
        pLoader->ReleaseKFFile(pcName);
    }
}

// FUNCTION PC1.2.1 0x00471840 XB1.2.1 0x82199B20 PC1.2 0x00471730 PC1.1 0x0046D7D0 PC1.0 0x0046D870 XB1.0 ?.
AnimSequenceMultiple::~AnimSequenceMultiple()
{
    if (pSeqList)
    {
        NiTListItem<BSAnimGroupSequence const*>* pNode = this->pSeqList->m_pkHead;
        while (pNode)
        {
            NiRefObject* pSeq = (NiRefObject*)pNode->m_element;
            BSStringT<char> seqFilename;
            seqFilename.Set(((NiControllerSequence*)pSeq)->GetName(), 0);
#ifdef XENON
            if (pSeq->GetRefCount() == 1)
                NiObjectGarbage::Add(pSeq);
#endif
            pSeq->DecRefCount();
            ModelLoader* pLoader = pModelLoader;
            pLoader->ReleaseKFFile(seqFilename.m_data);
            pNode = pNode->m_pkNext;
        }
        delete pSeqList;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004709C0 XB1.2.1 ? PC1.2 0x004708B0 PC1.1 0x0046A190 PC1.0 0x0046A220 XB1.0 ?.

// FUNCTION PC1.2.1 0x00475B60 XB1.2.1 0x8219A0A8 PC1.2 0x00475A70 PC1.1 0x0046DAD0 PC1.0 0x0046DB70 XB1.0 ?.
Animation::~Animation()
{
    if (pAnimIdle)
        Animation::AnimIdleFree(pAnimIdle);
    if (pAnimIdleQueued)
        Animation::AnimIdleFree(pAnimIdleQueued);
    else
    {
        pAnimIdle = 0;
        pAnimIdleQueued = 0;
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // 1.2 addition
    for (UInt32 i = 0; i < 2; i++)
    {
        if ((&pAnimIdleFreeWhenInactive[0])[i])
        {
            Animation::AnimIdleFree((&pAnimIdleFreeWhenInactive[0])[i]);
            (&pAnimIdleFreeWhenInactive[0])[i] = 0;
        }
    }
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (spManager)
    {
        spManager->DeactivateAll(0.0f);
        spManager->RemoveAllSequences();
        NiObjectNET* net = spManager->GetTarget();
        if (net && net->IsNode())
            net->RemoveController(spManager);
        spManager = 0;
    }
#else
    NiControllerManager* pManager = spManager;
    if (pManager)
    {
        for (UInt32 i = 0; i < pManager->m_kActiveSequences.GetSize(); i++)
        {
            NiControllerSequence* pSequence = pManager->m_kActiveSequences.GetAt(i);
            pSequence->Deactivate(0.0f, false);
        }
        spManager->RemoveAllSequences();
        NiObjectNET* net = spManager->GetTarget();
        if (net && net->IsNode())
            net->RemoveController(spManager);
        spManager = 0;
    }
#endif
    NiTPointerMap<unsigned short, AnimSequenceBase*>* pMap = (NiTPointerMap<unsigned short, AnimSequenceBase*>*)pAnimSequenceMap;
    NiTMapIterator iterator = pMap->GetFirstPos();
    while (iterator)
    {
        unsigned short I;
        AnimSequenceBase* panimSeq = 0;
        ((NiTPointerMap<unsigned short, AnimSequenceBase*>*)pAnimSequenceMap)->GetNext(iterator, I, panimSeq);
        if (panimSeq)
            delete panimSeq;
    }
    kfModelList.RemoveAll();
    ((NiTPointerMap<unsigned short, AnimSequenceBase*>*)pAnimSequenceMap)->RemoveAll();
    if (pAnimSequenceMap)
        delete (NiTPointerMap<unsigned short, AnimSequenceBase*>*)pAnimSequenceMap;
    pAnimSequenceMap = 0;
    pAccumRoot = 0;
}

// GLOBAL PC1.2.1 0x00B06548 XB1.2.1 ? PC1.2 0x00B06548 PC1.1 0x00AEE630 PC1.0 0x00AD7BE8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iAnimationClonePerLoop;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00474510 XB1.2.1 INLINEE PC1.2 0x00474420 PC1.1 0x0046CD30 PC1.0 0x0046CE00 XB1.0 ?.
void Animation::UpdateMovement(TESObjectREFR* apRef)
{
    UpdateMovementNoWorldUpdate((Actor*)apRef);
    UpdateSceneGraphNoController();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004706E0 XB1.2.1 ? PC1.2 0x004705D0 PC1.1 0x00469D90 PC1.0 0x00469E70 XB1.0 ?.
BSAnimGroupSequence* Animation::GetCurrentSequence(ANIM_GROUP_SECTION aeSection)
{
    ANIM_GROUP_SECTION esection = aeSection;
    switch (esection)
    {
    case AGS_WHOLE_BODY:
        esection = AGS_LOWER_BODY;
        break;
    case AGS_UPPER_BODY:
        esection = AGS_RIGHT_ARM;
        break;
    }
    return pCurrentSequence[esection];
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00470720 XB1.2.1 ? PC1.2 0x00470610 PC1.1 0x00469DD0 PC1.0 0x00469EB0 XB1.0 ?.
UInt16 Animation::GetGroup(ANIM_GROUP_SECTION aeSection)
{
    ANIM_GROUP_SECTION esection = aeSection;
    switch (esection)
    {
    case AGS_WHOLE_BODY:
        esection = AGS_LOWER_BODY;
        break;
    case AGS_UPPER_BODY:
        esection = AGS_RIGHT_ARM;
        break;
    }
    return group[esection];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004711F0 XB1.2.1 ? PC1.2 0x004710E0 PC1.1 0x00469E90 PC1.0 0x00469F70 XB1.0 ?.
bool Animation::SpecialIdleLoaded()
{
    if (!pAnimIdle)
        return false;
    return pAnimIdle->GetFlag() == 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00471210 XB1.2.1 ? PC1.2 0x00471100 PC1.1 0x00469EB0 PC1.0 0x00469F90 XB1.0 ?.
bool Animation::SpecialIdlePlaying()
{
    if (!pAnimIdle)
        return false;
    return pAnimIdle->GetFlag() == 2;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00473200 XB1.2.1 0x821A0AF8 PC1.2 0x004730F0 PC1.1 0x0046BFD0 PC1.0 0x0046C060 XB1.0 ?.
void Animation::ReloadTargets(bool abReload)
{
    if (!spManager)
        return;
    ClearGroup(AGS_WHOLE_BODY, 0.0f);
    NiAVObjectPalette* ppalette = spManager->GetObjectPalette();
    if (ppalette)
    {
        NiDefaultAVObjectPalette* pdefaultPalette = (NiDefaultAVObjectPalette*)NiObject::DynamicCast(
            &NiDefaultAVObjectPalette::ms_RTTI, ppalette);
        if (!pdefaultPalette)
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\Animation.cpp", 4407);
        else
            pdefaultPalette->ResetAndFillFromScenegraph();
    }
    NiTimeController* pmulti = pAnimRoot->GetController(&NiMultiTargetTransformController::ms_RTTI);
    if (pmulti)
    {
        spManager->DeactivateAll(0.0f);
        pAnimRoot->RemoveController(pmulti);
    }
    UInt32 n = 0;
    if (n < spManager->GetSequenceCount())
    {
        do
        {
            NiControllerSequence* sequence = spManager->m_kSequenceArray.GetAt(n);
            if (sequence && _stricmp("__TempBlendSequence__", sequence->GetName()))
            {
                if (abReload)
                    sequence->StoreTargets(pAnimRoot);
                else
                {
                    BSAnimGroupSequence* pbsSeq = (BSAnimGroupSequence*)NiObject::DynamicCast(
                        &BSAnimGroupSequence::ms_RTTI, sequence);
                    if (pbsSeq)
                    {
                        pbsSeq->ValidateTargetsFromPalette();
                        pbsSeq->ResolveTransformInterpolators(pAnimRoot);
                    }
                }
            }
            n++;
        } while (n < spManager->GetSequenceCount());
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00473AA0 XB1.2.1 0x821A1AE8 PC1.2 0x00473990 PC1.1 0x0046C810 PC1.0 0x0046C8B0 XB1.0 ?.
void Animation::Revert(TESObjectREFR* apRef)
{
    ClearGroup(AGS_WHOLE_BODY, 0.0f);
    ZeroGlobalTransform();
    if (pAnimIdle)
        Animation::AnimIdleFree(pAnimIdle);
    pAnimIdle = 0;
    if (pAnimIdleQueued)
        Animation::AnimIdleFree(pAnimIdleQueued);
    pAnimIdleQueued = 0;
    pCurrentSequence[4] = 0;
    ClearGroup(AGS_SPECIAL_IDLE, 0.0f);
    if (spManager)
        spManager->DeactivateAll(0.0f);
    Animation::ClearControllersInterpolators(pAnimRoot);
    ClearBlendInterps();
    ReloadTargets(true);
}

// FUNCTION PC1.2.1 0x004712E0 XB1.2.1 ? PC1.2 0x004711F0 PC1.1 0x0046D780 PC1.0 0x0046CB20 XB1.0 ?.
template class NiTPointerListBase<DFALL<BSAnimGroupSequence const *>,BSAnimGroupSequence const *>;

// FUNCTION PC1.2.1 0x00471820 XB1.2.1 0x82199AC0 PC1.2 F0x005897F0 PC1.1 0x0046CAE0 PC1.0 0x0046D850 XB1.0 ?.

// Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00474C50 XB1.2.1 0x8219EC68 PC1.2 0x00474B60 PC1.1 0x0046E160 PC1.0 0x0046E200 XB1.0 ?.
AnimIdle::AnimIdle(TESIdleForm* apIdleForm, ANIM_GROUP_SECTION aeSection, AnimIdle::PLAY_TYPE_ENUM aeType, Actor* apActor, bool abForceLoad)
{
    pSeq = 0;
    eSection = aeSection;
    eType = aeType;
    pIdleForm = apIdleForm;
    eFlags = AnimIdle::ANIM_IDLE_QUEUED;
    SInt32 n;
    for (n = 0; n < 2; n++)
    {
        pAnimObj[n] = pDataHandler->GetAnimObject(apIdleForm, n);
        spAddOnObj[n] = 0;
    }
    pActor = apActor;
    BSStringT<char> filename;
    filename.SPrintF("%s\\%s", "Meshes", apIdleForm->GetModel());
    if (!abForceLoad)
        pKFModel = pModelLoader->QueueAnimIdle(filename.m_data, this, IO_TASK_PRIORITY_CRITICAL, apActor);
    else
        pKFModel = pModelLoader->LoadKF(filename.m_data);
    if (pKFModel)
    {
        for (n = 0; n < 2; n++)
        {
            if (pAnimObj[n] && apActor)
            {
                spAddOnObj[n] = BipedAnim::LoadAndAttachAddOn(pAnimObj[n]->GetModel(), BO_NONE, apActor, 0);
                RecurseAndAddObjectsToPalette(spAddOnObj[n], apActor->GetAnimation()->GetControllerManager()->GetObjectPalette());
            }
        }
        if (!abForceLoad)
            pKFModel->IncRefCount();
        eFlags = AnimIdle::ANIM_IDLE_LOADED;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004706D0 XB1.2.1 ? PC1.2 0x004705C0 PC1.1 0x00469CF0 PC1.0 0x00469DD0 XB1.0 ?.
void Animation::SkipUpdate(ANIM_GROUP_SECTION aeSection)
{
    cSkipUpdate = aeSection;
}

// Inlined RTTI chain walk used by the game code.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004712D0 XB1.2.1 ? PC1.2 0x004711C0 PC1.1 0x00469F80 PC1.0 0x0046A060 XB1.0 ?.
void Animation::RemoveObject(NiAVObject* apObject)
{
    if (pAnimRoot)
        ((BSBipNode*)pAnimRoot)->RemoveObject(apObject);
}

void RecurseAndRemoveObjectsFromPalette(NiAVObject* apObject, NiAVObjectPalette* apPalette);

// Detaches the add-on objects from the actor, releases the loaded models and stops the idle action.
// FUNCTION PC1.2.1 0x004729F0 XB1.2.1 0x8219F100 PC1.2 0x004728E0 PC1.1 0x0046B760 PC1.0 0x0046B7F0 XB1.0 ?.
AnimIdle::~AnimIdle()
{
    for (UInt32 i = 0; i < 2; i++)
    {
        if (!spAddOnObj[i])
            continue;
        BSShaderManager::GetShadowSceneNode(0)->RemoveObject((NiNode*)(NiAVObject*)spAddOnObj[i]);
        RecurseAndRemoveObjectsFromPalette(spAddOnObj[i], pActor->GetAnimation()->GetControllerManager()->GetObjectPalette());
        Animation* pa = pActor->GetAnimation();
        if (pa)
        {
            BSBipNode* pRoot = (BSBipNode*)pa->pAnimRoot;
            NiAVObject* pObj = spAddOnObj[i];
            if (pRoot)
                pRoot->RemoveObject(pObj);
        }
        spAddOnObj[i]->GetParent()->DetachChild(spAddOnObj[i]);
        pModelLoader->ReleaseFile(pAnimObj[i]->GetModel());
        spAddOnObj[i] = 0;
        if (pSeq)
            ((BSAnimGroupSequence*)pSeq)->ValidateTargets();
    }
    if (pKFModel && eType)
        pModelLoader->ReleaseKFFile(pKFModel->GetFileName());
    else if (!eFlags)
        pModelLoader->CancelAnimIdle(this);
    if (!pSaveLoadGame->GetLoading() && pActor && pActor->GetAnimAction() == ANIM_ACTION_WAIT_FOR_SPECIAL_IDLE
        && pActor->GetCurrentAIProcess()->GetAnimActionAnimSeq() == (BSAnimGroupSequence*)pSeq)
        pActor->SetAnimAction((ANIMATION_ACTION)((UInt32)-1), 0);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00434930 XB1.2.1 0x8215A088 PC1.2 0x00434800 PC1.1 0x00432580 PC1.0 0x00432630 XB1.0 ?.
void NiControllerSequence::SetSequenceName(const char* apName)
{
    delete m_pcName;
    UInt32 uiSize = strlen(apName) + 1;
    m_pcName = (char*)FormHeap_Allocate(uiSize);
    NiStrcpy(m_pcName, uiSize, apName);
}

// Names of the "Enum:" sound events of an animation group.
// GLOBAL PC1.2.1 0x00B109C0 XB1.2.1 ? PC1.2 0x00B109C0 PC1.1 0x00AD1990 PC1.0 0x00ABC390 XB1.0 ?. Name src: inferred
const char* g_apAnimGroupEnumNames[16] = { "Left", "Right", "BackLeft", "BackRight", "Idle", "Aware", "Attack", "Hit", "Death", "Equip", "Unequip", "Face", "StopSounds", "HitShader", "RiderSoft", "RiderLoud" };

// Slot of a sequence type in the action arrays.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline UInt32 GetActionSlot(ANIM_GROUP_SECTION auiType)
{
    switch (auiType)
    {
    case AGS_WHOLE_BODY:
        auiType = AGS_LOWER_BODY;
        break;
    case AGS_UPPER_BODY:
        auiType = AGS_RIGHT_ARM;
        break;
    }
    return auiType;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00470750 XB1.2.1 ? PC1.2 0x00470640 PC1.1 0x00469E00 PC1.0 0x00469EE0 XB1.0 ?.
ANIM_GROUP_ACTION Animation::GetGroupAction(ANIM_GROUP_SECTION aeSection)
{
    return (ANIM_GROUP_ACTION)(action[GetActionSlot(aeSection)]);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004712B0 XB1.2.1 ? PC1.2 0x004711A0 PC1.1 0x0046CA50 PC1.0 0x0046CAF0 XB1.0 ?.
UInt32 Animation::GetAnimsLoadingCount()
{
    UInt32 icount = 0;
    if (!kfModelList.IsEmpty())
    {
        for (BSSimpleList<KFModel*>* plist = &kfModelList; plist; plist = plist->m_pkNext)
            icount++;
    }
    return icount;
}

// Default blend time and the animation time scale.
// GLOBAL PC1.2.1 0x00B06538 XB1.2.1 ? PC1.2 0x00B06538 PC1.1 0x00AEE600 PC1.0 0x00AD7BB8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fAnimationDefaultBlend;
// GLOBAL PC1.2.1 0x00B06530 XB1.2.1 0x82A70264 PC1.2 0x00B06530 PC1.1 0x00AEE620 PC1.0 0x00AD7BD8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fAnimationMult;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00476080 XB1.2.1 0x8219A748 PC1.2 0x00475F90 PC1.1 0x0046F2B0 PC1.0 0x0046F350 XB1.0 ?.
void Animation::AddSpecialAnimations(BSSimpleList<const char*>* apFileList, const char* apPath)
{
    if (!apFileList)
        return;
    BSSimpleList<const char*>* pfileList = apFileList;
    do
    {
        char message[260];
        const char* pfilename = pfileList->GetItem();
        sprintf(message, "%s\\%s\\%s", apPath, "SpecialAnims", pfilename);
        KFModel* pkfModel = pModelLoader->LoadKF(message);
        bool bqueueAnims = true;
        if (!pPlayer || !pPlayer->Get3D(false) || !iAnimationClonePerLoop.uValue.i)
            bqueueAnims = false;
        else if (pAnimRoot == pPlayer->Get3D(false) || pAnimRoot == pPlayer->Get3D(true)
            || pAnimRoot == pPlayer->spInventoryPC)
            bqueueAnims = false;
        else if (pSaveLoadGame->GetLoading()
            || Interface::GetMenuMode() || tes->CellTestRunning())
            bqueueAnims = false;
        if (pkfModel)
            AddAnimation(pkfModel, bqueueAnims);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        // 1.2 change: a special anim that fails to load is logged.
        else
            Warning("Failed to load animation file '%s'.", message);
#endif
        pfileList = pfileList->GetNext();
    } while (pfileList);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00476380 XB1.2.1 0x821A0480 PC1.2 0x00476290 PC1.1 0x0046E960 PC1.0 0x0046EA00 XB1.0 ?.
bool Animation::SpecialIdlePlay()
{
    if (pAnimIdleQueued)
    {
        if (pAnimIdleQueued->GetFlag() == AnimIdle::ANIM_IDLE_LOADED)
            SpecialIdleFree(0, 0);
        else
            return false;
    }
    AnimIdle* pIdle = pAnimIdle;
    if (pIdle && pIdle->eFlags == AnimIdle::ANIM_IDLE_LOADED)
    {
        KFModel* pkfModel = pIdle->GetKFModel();
        if (AddAnimation(pkfModel, false))
        {
            UInt32 uiSection = pAnimIdle->GetSection();
            BSAnimGroupSequence* pseq = StartGroup(((TESAnimGroup*)pkfModel->GetAnimGroup())->GetType(), (ANIM_GROUP_SECTION)uiSection);
            if (pseq)
            {
                pAnimIdle->PlayAnim(pseq);
                return true;
            }
            pAnimIdle->eFlags = AnimIdle::ANIM_IDLE_DONE_PLAYING;
            return false;
        }
        pAnimIdle->eFlags = AnimIdle::ANIM_IDLE_DONE_PLAYING;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00470D20 XB1.2.1 0x8219E438 PC1.2 0x00470C10 PC1.1 0x0046B150 PC1.0 0x0046B1E0 XB1.0 ?.
UInt16 Animation::PickBestAnimation(UInt16 asAnimGroup, bool abRecursive)
{
    while (true)
    {
        NiTPointerMap<unsigned short, AnimSequenceBase*>* pMap = pAnimSequenceMap;
        AnimSequenceBase* panimSeq;
        if (pMap->GetAt(asAnimGroup, panimSeq) && panimSeq->GetSequenceToPlay(-1))
            return (UInt16)asAnimGroup;
        if (asAnimGroup & 0xF00)
        {
            switch (TESAnimGroup::GetWeapon(asAnimGroup))
            {
            case AGW_STAFF:
                if ((asAnimGroup & 0xF000) != 0x2000)
                {
                    if (pAnimSequenceMap->GetAt((asAnimGroup & 0xF3FF) | 0x300, panimSeq) && panimSeq->GetSequenceToPlay(-1))
                        return (UInt16)((asAnimGroup & 0xF0FF) | 0x300);
                }
            case AGW_TWO_HAND:
            case AGW_BOW:
                if (pAnimSequenceMap->GetAt((asAnimGroup & 0xF2FF) | 0x200, panimSeq) && panimSeq->GetSequenceToPlay(-1))
                    return (UInt16)((asAnimGroup & 0xF0FF) | 0x200);
            }
            if (pAnimSequenceMap->GetAt(asAnimGroup & 0xF0FF, panimSeq) && panimSeq->GetSequenceToPlay(-1))
                return (UInt16)(asAnimGroup & 0xF0FF);
        }
        if ((UInt16)asAnimGroup)
        {
            UInt16 stestGroup = asAnimGroup;
            bool bSkip = false;
            switch (TESAnimGroup::GetType(asAnimGroup))
            {
            case 7:
                stestGroup = (stestGroup & 0xFF00) | 3;
                break;
            case 8:
                stestGroup = (stestGroup & 0xFF00) | 4;
                break;
            case 9:
                stestGroup = (stestGroup & 0xFF00) | 5;
                break;
            case 10:
                stestGroup = (stestGroup & 0xFF00) | 6;
                break;
            default:
                bSkip = true;
                break;
            }
            if (!bSkip && (UInt16)stestGroup != 0xFF)
            {
                UInt16 sreturnGroup = Animation::PickBestAnimation(stestGroup, true);
                if (!(UInt8)(sreturnGroup ^ (UInt8)stestGroup))
                    return sreturnGroup;
            }
        }
        if (abRecursive)
            return 0;
        if (asAnimGroup & 0xF000)
        {
            UInt16 sreturnGroup = Animation::PickBestAnimation(asAnimGroup & 0xFFF, true);
            if (!(UInt8)(sreturnGroup ^ asAnimGroup))
                return sreturnGroup;
        }
        if (!(UInt8)asAnimGroup)
            return 0;
        abRecursive = false;
        asAnimGroup &= 0xFF00;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00472720 XB1.2.1 0x8219E7A0 PC1.2 0x00472610 PC1.1 0x0046B3E0 PC1.0 0x0046B470 XB1.0 ?.
SInt32 Animation::FindNoteKey(ANIM_GROUP_SECTION aeSection, char* apSearchKey, float* apKeyTime)
{
    if (apKeyTime)
        *apKeyTime = 0.0f;
    if (!pCurrentSequence[aeSection] || !apSearchKey)
        return -1;
    UInt32 inumKeys;
    NiTextKeyExtraData* ptext = pCurrentSequence[aeSection]->GetTextKeys();
    NiTextKey* pkeys = ptext->GetKeys(inumKeys);
    UInt32 isearchKeyLength = strlen(apSearchKey);
    if (!isearchKeyLength)
        return -1;
    for (UInt32 i = 0; i < inumKeys; i++) {
        const char* pkeyText = pkeys[i].GetText();
        if (pkeyText && !_strnicmp(pkeyText, apSearchKey, isearchKeyLength)) {
            if (apKeyTime)
                *apKeyTime = pkeys[i].GetTime();
            return i;
        }
    }
    return -1;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004729B0 XB1.2.1 0x8219EB78 PC1.2 0x004728A0 PC1.1 0x0046B730 PC1.0 0x0046B7C0 XB1.0 ?.
TESAnimGroup* Animation::GetTESAnimGroup(UInt16 asGroup)
{
    AnimSequenceBase* panimSeq;
    if (pAnimSequenceMap->GetAt(asGroup, panimSeq))
        return panimSeq->GetSequenceToPlay(-1)->GetAnimGroup();
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00477C40 XB1.2.1 0x8219F4D0 PC1.2 0x00477B50 PC1.1 0x0046F520 PC1.0 0x0046F5C0 XB1.0 ?.
void AnimIdle::Loaded(KFModel* apKFModel)
{
    pKFModel = apKFModel;
    if (apKFModel)
    {
        for (SInt32 i = 0; i < 2; i++)
        {
            if (pAnimObj[i] && pActor)
            {
                spAddOnObj[i] = BipedAnim::LoadAndAttachAddOn(pAnimObj[i]->GetModel(), BO_NONE, pActor, 0);
                Animation* anim = pActor->GetAnimation();
                RecurseAndAddObjectsToPalette(spAddOnObj[i], anim->GetControllerManager()->GetObjectPalette());
            }
        }
        apKFModel->IncRefCount();
        eFlags = AnimIdle::ANIM_IDLE_LOADED;
        if (pActor && (eType == AnimIdle::PLAY_TYPE_AUTO || eType == AnimIdle::PLAY_TYPE_AUTO_EXCLUSIVE))
        {
            Animation* panim = pActor->GetAnimation();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            if (!panim)
            {
#if OBLIVION_VERSION < OBLIVION_1_1_425
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\Animation.cpp", 3721);
#endif
                delete this;
            }
            else
#else
            if (panim)
#endif
            {
                if (panim->SpecialIdlePlay())
                {
                    if (eType == AnimIdle::PLAY_TYPE_AUTO_EXCLUSIVE)
                        pActor->SetAnimAction(ANIM_ACTION_WAIT_FOR_SPECIAL_IDLE, pSeq);
                }
                else
                    panim->SpecialIdleFree(1, 0);
            }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            else
                delete this;
#endif
        }
        else if (pActor && eType == AnimIdle::PLAY_TYPE_REPLACE)
        {
            Animation* panim = pActor->GetAnimation();
#if OBLIVION_VERSION < OBLIVION_1_1_425
            if (!panim)
            {
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\Animation.cpp", 3745);
                delete this;
            }
#else
            if (!panim)
                delete this;
#endif
            else
                panim->SpecialIdleReplace();
        }
    }
    else
        eFlags = AnimIdle::ANIM_IDLE_QUEUED;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00474E90 XB1.2.1 0x8219FAB8 PC1.2 0x00474DA0 PC1.1 0x0046E390 PC1.0 0x0046E430 XB1.0 ?.
void AnimIdle::LoadGame(float afTime, Animation* apAnimation)
{
    pSaveLoadGame->LoadGameData(&eFlags, 4);
    pSaveLoadGame->LoadGameData(&eType, 4);
    pSaveLoadGame->LoadGameData(&eSection, 4);
    bool bhasSequence;
    pSaveLoadGame->LoadGameData(&bhasSequence, 1);
    if (bhasSequence)
    {
        char csequenceIndex;
        pSaveLoadGame->LoadGameData(&csequenceIndex, 1);
#if OBLIVION_VERSION < OBLIVION_1_2_0416
        // 1.0 - 1.2.0214 have no null test; 1.2.0416 added the null test on the idle's animation file.
        if (apAnimation->AddAnimation(pKFModel, 0))
#else
        if (pKFModel && apAnimation->AddAnimation(pKFModel, 0))
#endif
        {
            if (eFlags == ANIM_IDLE_PLAYING)
            {
                AnimSequenceBase* panimSeq;
                NiTPointerMap<unsigned short, AnimSequenceBase*>* pMap = apAnimation->GetAnimSequenceMap();
                if (pMap->GetAt(
                        ((TESAnimGroup*)pKFModel->GetAnimGroup())->GetType(), panimSeq))
                {
                    apAnimation->cSkipNextBlend = 1;
                    pSeq = apAnimation->StartGroup(panimSeq->GetSequenceToPlay(csequenceIndex),
                        ((TESAnimGroup*)pKFModel->GetAnimGroup())->GetType(), eSection);
                }
            }
            else if (eFlags == ANIM_IDLE_QUEUED)
            {
                eFlags = ANIM_IDLE_LOADED;
            }
            else if (eFlags == ANIM_IDLE_DONE_PLAYING)
            {
                AnimSequenceBase* panimSeq;
                NiTPointerMap<unsigned short, AnimSequenceBase*>* pMap = apAnimation->GetAnimSequenceMap();
                if (pMap->GetAt(
                        ((TESAnimGroup*)pKFModel->GetAnimGroup())->GetType(), panimSeq))
                    pSeq = panimSeq->GetSequenceToPlay(csequenceIndex);
            }
        }
        if (pSeq)
            pSeq->LoadGame(afTime);
        else
            pSaveLoadGame->AdvanceBuffer(BSAnimGroupSequence::GetSequenceSaveSize());
    }
    else if (!eFlags && pSaveLoadGame->GetCurrentVersion() >= 0x4C)
    {
        eFlags = ANIM_IDLE_LOADED;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004733A0 XB1.2.1 0x821A0C48 PC1.2 0x00473290 PC1.1 0x0046C140 PC1.0 0x0046C1E0 XB1.0 ?.
void Animation::BlendOut(ANIM_GROUP_SECTION aeSection)
{
    BSAnimGroupSequence* pblendOutSeq = pCurrentSequence[GetActionSlot(aeSection)];
    float fduration = 0.0f;
    if (pblendOutSeq && !cSkipNextBlend)
    {
        char cblendFrames = (SInt8)pblendOutSeq->GetAnimGroup()->GetBlendFrames();
        fduration = fAnimationDefaultBlend.uValue.f;
        if (cblendFrames)
            fduration = (float)(cblendFrames / 30.0f);
        fduration = fduration / fAnimationMult.uValue.f;
    }
    ClearGroup(aeSection, fduration);
}

// Save size of an idle record.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00471130 XB1.2.1 0x8219FD48 PC1.2 0x00471020 PC1.1 0x0046BA80 PC1.0 0x0046BB10 XB1.0 ?.
UInt16 AnimIdle::GetAnimIdleSaveSize(Actor* apActor, AnimIdle* apAnimIdle)
{
    UInt16 size = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        size = 6;
    size += 4;
    if (apAnimIdle && apAnimIdle->GetIdleForm())
    {
        size += 2;
        UInt16 usIdle = 0xD;
        if (apAnimIdle->pSeq)
            usIdle = apAnimIdle->pSeq->GetSaveSize() + 0xE;
        size += usIdle;
    }
    LOG_SAVE_SIZE(size, OBLIVION_SRC_LINE(0xF57, 0xF45, 0xF45), "..\\TES Shared\\Animation.cpp");
    return size;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004727E0 XB1.2.1 0x8219E850 PC1.2 0x004726D0 PC1.1 0x0046B490 PC1.0 0x0046B520 XB1.0 ?.
char Animation::FindNextNoteKey(ANIM_GROUP_SECTION aeSection, char* apSearchKey, float* apKeyTime)
{
    if (apKeyTime)
        *apKeyTime = 0.0f;
    if (!pCurrentSequence[aeSection] || !apSearchKey)
        return 0;
    float fcurrentTime = pCurrentSequence[aeSection]->GetLastScaledTime();
    UInt32 inumKeys;
    NiTextKey* pkeys = pCurrentSequence[aeSection]->GetTextKeys()->GetKeys(inumKeys);
    UInt32 isearchKeyLength = strlen(apSearchKey);
    if (!isearchKeyLength)
        return 0;
    for (UInt32 i = 0; i < inumKeys; i++) {
        const char* pkeyText = pkeys[i].GetText();
        if (pkeyText && !_strnicmp(pkeyText, apSearchKey, isearchKeyLength) && pkeys[i].GetTime() >= fcurrentTime) {
            if (apKeyTime)
                *apKeyTime = pkeys[i].GetTime();
            return (char)tolower(pkeyText[isearchKeyLength]);
        }
    }
    return 0;
}

// Adds the loaded queued special idle's animation and frees the idle.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004753F0 XB1.2.1 0x821A0378 PC1.2 0x00475300 PC1.1 0x0046E900 PC1.0 0x0046E9A0 XB1.0 ?.
bool Animation::SpecialIdleReplace()
{
    AnimIdle* pIdle = pAnimIdleQueued;
    if (pIdle && pIdle->eFlags == AnimIdle::ANIM_IDLE_LOADED && AddAnimation(pIdle->GetKFModel(), false))
    {
        delete pAnimIdleQueued;
        pAnimIdleQueued = 0;
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004710B0 XB1.2.1 0x8219EBE0 PC1.2 0x00470FA0 PC1.1 0x00469E30 PC1.0 0x00469F10 XB1.0 ?.
float Animation::GetSmallestHavokBlendValue(NiNode* apNode)
{
    float fResult = 1.0f;
    if (apNode)
    {
        float fblendValue = bhkBlendCollisionObject::GetBlendValue(apNode, 0);
        if (fblendValue < 1.0f)
            fResult = fblendValue;
        if (apNode != pAccumRoot)
        {
            apNode = apNode->GetParent();
            float fParent = GetSmallestHavokBlendValue(apNode);
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
            if (fParent < fResult)
                return fParent;
#else
            if (fParent < fResult)
                fResult = fParent;
            else
                return fResult;
#endif
        }
    }
    return fResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00473420 XB1.2.1 0x821A0CF8 PC1.2 0x00473310 PC1.1 0x0046C1C0 PC1.0 0x0046C260 XB1.0 ?.
UInt16 Animation::GetSaveSize(TESObjectREFR* apRef)
{
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    isize += 0x1A;
    for (UInt32 i = 0; i < 5; i++)
    {
        if (group[i] != 0xFF && group[i] != 0xFFFF)
        {
            isize += 0x11;
            if (pCurrentSequence[i])
                isize += pCurrentSequence[i]->GetSaveSize();
        }
    }
    Actor* pactor = 0;
    if (apRef && apRef->IsActor())
        pactor = (Actor*)apRef;
    if (pAnimIdleQueued)
        isize += AnimIdle::GetAnimIdleSaveSize(pactor, pAnimIdleQueued);
    else
        isize += AnimIdle::GetAnimIdleSaveSize(pactor, pAnimIdle);
    isize += 1;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x40)
        isize += 1;
    if (pactor->GetCurrentSpell())
    {
        NiAVObject* pobj = ((NiControllerManager*)spManager)->GetObjectPalette()->GetAVObject("magicNode");
        if (pobj)
        {
            NiNode* pnode = pobj->IsNode();
            if (pnode && pnode->m_kChildren.GetSize() > 0)
            {
                NiAVObject* pdata3D = pnode->m_kChildren.GetAt(0);
                if (pdata3D)
                {
                    NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(
                        &NiControllerManager::ms_RTTI, pdata3D->GetControllers());
                    NiControllerSequence* pseq;
                    if (pmanager && pmanager->m_kStringMap.GetAt("SpecialIdle_Cast", pseq) && pseq)
                        isize += ((BSAnimGroupSequence*)pseq)->GetSaveSize() + 4;
                }
            }
        }
    }
    LOG_SAVE_SIZE(isize, OBLIVION_SRC_LINE(0x11E6, 0x11D4, 0x11D4), "..\\TES Shared\\Animation.cpp");
    return isize;
}

// Measures the root motion of an animation group from its accumulation root track and warns about groups
// exported with 'Animate in Place'.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00472030 XB1.2.1 0x8219D408 PC1.2 0x00471F20 PC1.1 0x0046AB50 PC1.0 0x0046ABE0 XB1.0 ?.
void Animation::InitGroupSpeed(TESAnimGroup* apAnimGroup)
{
    UInt16 sanimGroup = apAnimGroup->GetAnimGroupType();
    ANIM_GROUP_ENUM eanimGroup = apAnimGroup->GetType();
    if (!this->spManager)
        return;
    AnimSequenceBase* panimSeq;
    bool bSkip = !this->pAnimSequenceMap->GetAt(sanimGroup, panimSeq) || eanimGroup == 1 || eanimGroup == 2;
    if (bSkip)
        return;
    if (!this->spManager->GetAccumRoot())
    {
        Warning("Could not find AccumRoot in animation '%s'.", (const char*)this->pAnimRoot->GetName());
        return;
    }
    bool bPlay = panimSeq->GetSequenceToPlay(-1) && !animGroupInfo[eanimGroup].bMultipleSequences;
    if (bPlay)
    {
        switch (animGroupInfo[eanimGroup].eAction)
        {
        case 0:
        case 1:
        case 4:
        case 5:
        case 6:
        {
            NiPointer<BSAnimGroupSequence> spseq = panimSeq->GetSequenceToPlay(-1);
            for (UInt32 i = 0; i < spseq->GetArraySize(); i++)
            {
                if (spseq->GetTargetAt(i) == spseq->GetAccumRoot())
                {
                    NiInterpolator* pinterp = spseq->m_pkInterpArray[i].m_spInterpolator;
                    float fstartTime = spseq->GetBeginKeyTime();
                    float fstopTime = spseq->GetEndKeyTime();
                    NiQuatTransform quatStart;
                    NiQuatTransform quatStop;
                    pinterp->Update(fstartTime, 0, quatStart);
                    pinterp->Update(fstopTime, 0, quatStop);
                    if (quatStart.IsTranslateValid() && quatStop.IsTranslateValid())
                    {
                        NiPoint3 delta = quatStop.GetTranslate() - quatStart.GetTranslate();
                        delta /= fstopTime - fstartTime;
                        apAnimGroup->SetSpeed(&delta);
                    }
                    break;
                }
            }
            break;
        }
        }
    }
    eanimGroup = TESAnimGroup::GetType(sanimGroup);
    if (eanimGroup < 3 || eanimGroup > 0xE)
        return;
    if (apAnimGroup->GetSpeed() != 0.0f)
        return;
    Warning("AnimGroup '%s%s%s' for '%s' was exported with 'Animate in Place' from MAX.\r\n",
        animMoveInfo[apAnimGroup->GetMove()], animWeaponInfo[apAnimGroup->GetWeapon()],
        animGroupInfo[apAnimGroup->GetType()].pName, (const char*)this->pAnimRoot->GetName());
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00472640 XB1.2.1 ? PC1.2 0x00472530 PC1.1 0x0046B0E0 PC1.0 0x0046B170 XB1.0 ?.
void Animation::AddGroup(TESAnimGroup* pAnimGroup)
{
    if (!pAnimGroup)
        return;
    if (group[0] == 0xFF && nextGroup[0] == 0xFF && !pAnimGroup->GetAnimGroupType())
        nextGroup[0] = pAnimGroup->GetAnimGroupType();
    InitGroupSpeed(pAnimGroup);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00472330 XB1.2.1 0x8219D760 PC1.2 0x00472220 PC1.1 0x0046AE00 PC1.0 0x0046AE90 XB1.0 ?.
SInt16 Animation::GetGroupSpeed(UInt16 asAnimGroup)
{
    AnimSequenceBase* panimSeq;
    if (!pAnimSequenceMap->GetAt(asAnimGroup, panimSeq))
        return 0;
    if (panimSeq->IsSingleSeq() && panimSeq->GetSequenceToPlay(-1))
        return (SInt16)panimSeq->GetSequenceToPlay(-1)->GetAnimGroup()->GetSpeed();
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00470D00 XB1.2.1 ? PC1.2 0x00470BF0 PC1.1 0x0046B130 PC1.0 0x0046B1C0 XB1.0 ?.
bool Animation::GroupLoaded(UInt16 asTestGroup)
{
    AnimSequenceBase* pSequence;
    return pAnimSequenceMap->GetAt(asTestGroup, pSequence);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00474BE0 XB1.2.1 0x8219E6B8 PC1.2 0x00474AF0 PC1.1 0x0046D3A0 PC1.0 0x0046D470 XB1.0 ?.
BSAnimGroupSequence* Animation::SyncSequences(BSAnimGroupSequence* apSeq, UInt16 asGroup)
{
    if (asGroup != 0xFF)
    {
        AnimSequenceBase* panimSeq;
        if (pAnimSequenceMap->GetAt(asGroup, panimSeq))
        {
            if (panimSeq->IsSingleSeq())
                return 0;
            NiControllerSequence* pFound = (NiControllerSequence*)((AnimSequenceMultiple*)panimSeq)->GetCorrespondingSequence(apSeq);
            if (!pFound)
                return 0;
            return StartGroup((BSAnimGroupSequence*)pFound, asGroup, AGS_NONE);
        }
    }
    return 0;
}

// Inlined NiIsKindOf cast to BSAnimGroupSequence.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsAnimGroupSequence(NiControllerSequence* apSeq)
{
    for (const NiRTTI* pRTTI = apSeq->GetRTTI(); pRTTI; pRTTI = pRTTI->GetBaseRTTI())
    {
        if (pRTTI == &BSAnimGroupSequence::ms_RTTI)
            return true;
    }
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline BSAnimGroupSequence* AsAnimGroupSequence(NiControllerSequence* apSeq)
{
    return IsAnimGroupSequence(apSeq) ? (BSAnimGroupSequence*)apSeq : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00477DB0 XB1.2.1 0x821A02E0 PC1.2 0x00477CC0 PC1.1 0x0046F690 PC1.0 0x0046F750 XB1.0 ?.
void Animation::SpecialIdleAuto(TESIdleForm* apIdleForm, Actor* apActor, ANIM_GROUP_SECTION aeSection, AnimIdle::PLAY_TYPE_ENUM aeType)
{
    UInt32 eSection = aeSection;
    AnimIdle::PLAY_TYPE_ENUM etype = aeType;
    if (!aeSection || aeSection == AGS_WHOLE_BODY)
        etype = AnimIdle::PLAY_TYPE_AUTO_EXCLUSIVE;
    pAnimIdleQueued = (AnimIdle*)new AnimIdle(apIdleForm, (ANIM_GROUP_SECTION)eSection, etype, apActor, false);
    SpecialIdlePlay();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00472690 XB1.2.1 ? PC1.2 0x00472580 PC1.1 0x0046B350 PC1.0 0x0046B3E0 XB1.0 ?.
BSAnimGroupSequence* Animation::GetNextActiveSequence(BSAnimGroupSequence* apSeq)
{
    bool bFound = false;
    if (!apSeq)
        bFound = true;
    for (UInt32 i = 0; i < spManager->GetSequenceCount(); i++)
    {
        NiControllerSequence* pObject = spManager->m_kSequenceArray.GetAt(i);
        BSAnimGroupSequence* pSequence =
            0;
        if (pObject)
            pSequence = (BSAnimGroupSequence*)(pObject->IsKindOf(&BSAnimGroupSequence::ms_RTTI) ? pObject : 0);
        if (!bFound)
        {
            if (pSequence == apSeq)
                bFound = true;
        }
        else if (pSequence && pSequence->GetState() != NiControllerSequence::INACTIVE)
            return pSequence;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00474BD0 XB1.2.1 ? PC1.2 0x00474AE0 PC1.1 0x0046D390 PC1.0 0x0046D460 XB1.0 ?.
BSAnimGroupSequence* Animation::GetFirstActiveSequence()
{
    return GetNextActiveSequence(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004761C0 XB1.2.1 0x8219B390 PC1.2 0x004760D0 PC1.1 0x0046F3D0 PC1.0 0x0046F470 XB1.0 ?.
void Animation::AddPowerAttacks(BSSimpleList<const char*>* apFiles)
{
    if (!apFiles)
        return;
    while (!apFiles->IsEmpty())
    {
        const char* pFile = apFiles->m_item;
        KFModel* pModel = pModelLoader->LoadKF(pFile);
        if (((TESAnimGroup*)pModel->GetAnimGroup())->IsPowerAttack())
            AddAnimation(pModel, false);
        else
            pModel->DecRefCount();
        delete pFile;
        apFiles->RemoveHead();
    }
    delete apFiles;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00470C40 XB1.2.1 ? PC1.2 0x00470B30 PC1.1 0x0046A630 PC1.0 0x0046A6C0 XB1.0 ?.
BSAnimGroupSequence* AnimSequenceMultiple::GetCorrespondingSequence(BSAnimGroupSequence* apSeq)
{
    NiTListItem<BSAnimGroupSequence const*>* pNode = pSeqList->GetHeadPos();
    const char* pcFile = strrchr(apSeq->GetName(), '\\');
    if (!pcFile)
        return 0;
    while (pNode)
    {
        BSAnimGroupSequence* pSequence = (BSAnimGroupSequence*)pNode->m_element;
        const char* seqName = strrchr(pSequence->GetName(), '\\');
        if (seqName && !_stricmp(seqName, pcFile))
            return pSequence;
        pNode = pNode->m_pkNext;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00472EA0 XB1.2.1 0x821A0588 PC1.2 0x00472D90 PC1.1 0x0046BCD0 PC1.0 0x0046BD60 XB1.0 ?.
bool Animation::SpecialIdleDonePlaying()
{
    if (pAnimIdleQueued)
        return false;
    AnimIdle* pIdle = pAnimIdle;
    if (!pIdle)
        return true;
    else if (!pIdle->GetSequence())
        return false;
    else
        return (pIdle->GetFlag() == 3) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00477E50 XB1.2.1 0x821A0410 PC1.2 0x00477D60 PC1.1 0x0046F7E0 PC1.0 0x0046F8A0 XB1.0 ?.
bool Animation::SpecialIdlePlay(Actor* apActor)
{
    if (SpecialIdlePlay())
    {
        pAnimIdle->SetActor(apActor);
        apActor->SetAnimAction(ANIM_ACTION_WAIT_FOR_SPECIAL_IDLE, (BSAnimGroupSequence*)pAnimIdle->GetSequence());
        return true;
    }
    return false;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00472C00 XB1.2.1 0x8219F8E0 PC1.2 0x00472AF0 PC1.1 0x0046B940 PC1.0 0x0046B9D0 XB1.0 ?.
bool AnimIdle::PlayAnim(BSAnimGroupSequence* apSeq)
{
    if (eFlags != ANIM_IDLE_LOADED)
        return false;
    pSeq = apSeq;
    eFlags = ANIM_IDLE_PLAYING;
    if (eType == PLAY_TYPE_AUTO_EXCLUSIVE)
        pActor->SetAnimAction(ANIM_ACTION_WAIT_FOR_SPECIAL_IDLE, pSeq);
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00476260 XB1.2.1 0x8219DC68 PC1.2 0x00476170 PC1.1 0x0046E110 PC1.0 0x0046E1B0 XB1.0 ?.
BSAnimGroupSequence* Animation::StartGroup(UInt16 asNewGroup, ANIM_GROUP_SECTION aeSection)
{
    if (asNewGroup != 0xFF)
    {
        AnimSequenceBase* panimSeq;
        if (pAnimSequenceMap->GetAt(asNewGroup, panimSeq))
        {
            BSAnimGroupSequence* pseq = panimSeq->GetSequenceToPlay(-1);
            return StartGroup(pseq, asNewGroup, aeSection);
        }
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004730B0 XB1.2.1 0x821A0940 PC1.2 0x00472FA0 PC1.1 0x0046BE90 PC1.0 0x0046BF20 XB1.0 ?.
void Animation::ClearBlendInterps()
{
    if (!spManager)
        return;
    UInt32 uiCount = spManager->GetSequenceCount();
    for (UInt32 i = 0; i < uiCount; i++)
    {
        NiControllerSequence* pSeq = spManager->m_kSequenceArray.GetAt(i);
        if (pSeq)
        {
            BSAnimGroupSequence* pbsSeq = AsAnimGroupSequence(pSeq);
            if (pbsSeq)
                pbsSeq->ClearBlendInterp();
        }
    }
}

// Update mode of the Havok scene sync.

// Name src: EXE.
// FUNCTION PC1.2.1 0x00470960 XB1.2.1 0x821A2268 PC1.2 0x00470850 PC1.1 0x0046A130 PC1.0 0x0046A1C0 XB1.0 ?.
template bool NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned short, AnimSequenceBase*>::GetAt(unsigned short, AnimSequenceBase*&) const;
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004708B0 XB1.2.1 0x821A2110 PC1.2 0x004707A0 PC1.1 0x0046A080 PC1.0 0x0046A110 XB1.0 ?.
template bool NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned short, AnimSequenceBase*>::RemoveAt(unsigned short);

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00471990 XB1.2.1 0x8219B4A0 PC1.2 0x00471880 PC1.1 0x0046CB60 PC1.0 0x0046CC30 XB1.0 ?.
void Animation::FreePowerAttacks()
{
    for (SInt32 imove = 0; imove < 4; imove++)
    {
        for (SInt32 iweapon = 0; iweapon < 6; iweapon++)
        {
            for (SInt32 ipowerAttack = 0x16; ipowerAttack <= 0x1A; ipowerAttack++)
            {
                UInt16 sanimGroup = TESAnimGroup::AnimGroup((ANIM_GROUP_MOVE_ENUM)imove, (ANIM_GROUP_WEAPON_ENUM)iweapon, (ANIM_GROUP_ENUM)ipowerAttack);
                AnimSequenceBase* panimSeq;
                if (((NiTPointerMap<unsigned short, AnimSequenceBase*>*)pAnimSequenceMap)->GetAt(sanimGroup, panimSeq))
                {
                    BSAnimGroupSequence* pseq = panimSeq->GetSequenceToPlay(-1);
                    if (pCurrentSequence[3] == pseq)
                        ClearGroup(AGS_RIGHT_ARM, 0.0f);
                    KFModel* pkfModel = pModelLoader->FindKFModel(pseq);
                    if (pkfModel)
                        pkfModel->DecRefCount();
                    ((NiTPointerMap<unsigned short, AnimSequenceBase*>*)pAnimSequenceMap)->RemoveAt(sanimGroup);
                    spManager->RemoveSequence(pseq);
                    panimSeq->SetSequence(0);
                    delete panimSeq;
                }
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00471B80 XB1.2.1 0x8219BCF0 PC1.2 0x00471A70 PC1.1 0x0046A6D0 PC1.0 0x0046A760 XB1.0 ?.
bool Animation::FindSkinnedNode(NiNode* apNode)
{
    NiNode* node = apNode;
    if (!node)
        return false;
    for (UInt32 n = 0; n < node->GetArrayCount(); n++)
    {
        NiAVObject* pAVObj = node->GetAt(n);
        if (pAVObj)
        {
            NiNode* pChildNode = pAVObj->IsNode();
            if (pChildNode)
            {
                bool bretVal = FindSkinnedNode(pChildNode);
                if (bretVal)
                    return bretVal;
            }
            else
            {
                NiGeometry* pGeom = pAVObj->IsGeometry();
                if (pGeom && pGeom->GetSkinInstance())
                    return true;
            }
        }
    }
    return false;
}

// Name src: FNV PDB. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00473120 XB1.2.1 0x821A09F8 PC1.2 0x00473010 PC1.1 0x0046BF00 PC1.0 0x0046BF90 XB1.0 ?.
void Animation::ClearControllersInterpolators(NiNode* apObj)
{
    if (!apObj)
        return;
    for (NiTimeController* pcont = apObj->GetControllers(); pcont; pcont = pcont->GetNext())
    {
        NiSingleInterpController* pSingle = pcont->IsKindOf(&NiSingleInterpController::ms_RTTI) ?
            (NiSingleInterpController*)pcont : 0;
        if (pSingle)
            pSingle->SetInterpolator(0, 0);
        else
        {
            NiMultiTargetTransformController* pMulti = pcont->IsKindOf(&NiMultiTargetTransformController::ms_RTTI) ?
                (NiMultiTargetTransformController*)pcont : 0;
            if (pMulti)
                pMulti->ClearInterpolators();
        }
    }
    NiNode* pnode = apObj->IsNode();
    if (!pnode)
        return;
    for (UInt32 n = 0; n < pnode->GetArrayCount(); n++)
    {
        NiAVObject* pchild = pnode->GetAt(n);
        Animation::ClearControllersInterpolators((NiNode*)pchild);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00477B60 XB1.2.1 0x8219DB40 PC1.2 0x00477A70 PC1.1 0x0046F460 PC1.0 0x0046F500 XB1.0 ?.
void Animation::PlayGroup(UInt16 asNewGroup, ACTION_FLAGS aeFlags, SInt32 loops)
{
    ANIM_GROUP_ENUM enewGroup = (ANIM_GROUP_ENUM)TESAnimGroup::GetType(asNewGroup);
    ANIM_GROUP_SECTION esection = (ANIM_GROUP_SECTION)animGroupInfo[enewGroup].eSectionLayer;
    switch (esection)
    {
    case 5:
        esection = (ANIM_GROUP_SECTION)0;
        break;
    case 6:
        esection = (ANIM_GROUP_SECTION)3;
        break;
    }
    if (enewGroup == 0xFF)
        return;
    NiPoint3 movement;
    switch (animGroupInfo[enewGroup].eAction)
    {
    case 0:
    case 1:
        switch (aeFlags)
        {
        case ACTION_NORMAL:
            nextGroup[esection] = (UInt16)asNewGroup;
            nextLoops[esection] = loops;
            return;
        case ACTION_START:
            nextGroup[esection] = 0xFF;
            loopCount[esection] = loops;
            StartGroup((UInt16)asNewGroup, AGS_NONE);
            UpdateBipOnly(time, &movement, 1);
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        StartGroup((UInt16)asNewGroup, AGS_NONE);
        UpdateBipOnly(time, &movement, 1);
        break;
    }
}

// Accumulation interpolator view with the game's reset helper.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004728C0 XB1.2.1 0x8219EA70 PC1.2 0x004727B0 PC1.1 0x0046B640 PC1.0 0x0046B6D0 XB1.0 ?.
void Animation::ZeroGlobalTransform()
{
    if (!pAccumRoot)
        return;
    AccumRootTranslate = NiPoint3::ZERO;
    pAccumRoot->SetRotate(NiMatrix3::IDENTITY);
    pAccumRoot->SetTranslate(NiPoint3::ZERO);
    for (NiTimeController* pcont = pAccumRoot->GetControllers(); pcont; pcont = pcont->GetNext())
    {
        NiSingleInterpController* pSingle = NiObject::IsKindOf(&NiSingleInterpController::ms_RTTI, pcont) ? (NiSingleInterpController*)pcont : 0;
        if (!pSingle)
            continue;
        NiInterpolator* pinter2 = pSingle->GetInterpolator(0);
        if (!pinter2)
            continue;
        NiBlendAccumTransformInterpolator* pAccum = NiObject::IsKindOf(&NiBlendAccumTransformInterpolator::ms_RTTI, pinter2) ? (NiBlendAccumTransformInterpolator*)pinter2 : 0;
        if (pAccum)
            pAccum->ClearAccumulatedTransform();
    }
}

// Replaces the current idle with a new one for the idle form.

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00471F20 XB1.2.1 0x8219D318 PC1.2 0x00471E10 PC1.1 0x0046AA50 PC1.0 0x0046AAE0 XB1.0 ?.
void Animation::UpdateSceneGraphNoController()
{
    if (!pAnimRoot || !pAccumRoot)
        return;
    NiPointer<NiTimeController> spAnimRootCon = pAnimRoot->GetControllers();
    NiPointer<NiTimeController> spAccumRootCon = pAccumRoot->GetControllers();
    pAnimRoot->SetControllers(0);
    pAccumRoot->SetControllers(0);
    pAnimRoot->Update(time, true);
    pAnimRoot->SetControllers(spAnimRootCon);
    pAccumRoot->SetControllers(spAccumRootCon);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00474AB0 XB1.2.1 0x8219E2A8 PC1.2 0x004749C0 PC1.1 0x0046D290 PC1.0 0x0046D360 XB1.0 ?.
void Animation::ForceSection(ANIM_GROUP_SECTION aeSection, UInt16 asNewGroup, ANIM_GROUP_ACTION aeNewAction, float afNewTime, char aiSequenceIndex)
{
    ANIM_GROUP_SECTION esection = aeSection;
    switch (aeSection)
    {
    case AGS_WHOLE_BODY:
        esection = AGS_LOWER_BODY;
        break;
    case AGS_UPPER_BODY:
        esection = AGS_RIGHT_ARM;
        break;
    }
    if (aeNewAction == AGA_NONE)
    {
        AnimSequenceBase* panimSeq;
        ClearGroup(esection, 0.0f);
        if ((UInt16)asNewGroup != 0xFF
            && pAnimSequenceMap->GetAt(asNewGroup, panimSeq))
        {
            AnimSequenceBase* pBase = panimSeq;
            if (pBase->GetSequenceToPlay(aiSequenceIndex))
            {
                BSAnimGroupSequence* pseq = pBase->GetSequenceToPlay(aiSequenceIndex);
                pCurrentSequence[esection] = pseq;
                pseq->Activate(0, false, 1.0f, 0.0f, 0, false);
            }
        }
    }
    else
    {
        AnimSequenceBase* panimSeq;
        if (pAnimSequenceMap->GetAt(asNewGroup, panimSeq))
        {
        if (pAnimSequenceMap->GetAt(asNewGroup, panimSeq))
        {
            BSAnimGroupSequence* pseq = panimSeq->GetSequenceToPlay(aiSequenceIndex);
            StartGroup(pseq, asNewGroup, aeSection);
        }
        action[esection] = aeNewAction;
        }
    }
    group[esection] = asNewGroup;
    time = afNewTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00470F40 XB1.2.1 ? PC1.2 0x00470E30 PC1.1 0x00469D00 PC1.0 0x00469DE0 XB1.0 ?.
bool Animation::ShouldBeMoving()
{
    BSAnimGroupSequence** ppSequences = pCurrentSequence;
    if (pCurrentSequence[0] && pSoundPriorityBone[0])
    {
        const char* plowerBodyBone = pSoundPriorityBone[0]->GetName();
        SInt32 iType = TESAnimGroup::GetType(group[0]);
        if (iType >= 3 && iType <= 14)
        {
            BSAnimGroupSequence* phighestSeq = 0;
            UInt8 ctestPriority = 0;
            BSAnimGroupSequence** ppCurrent = ppSequences;
            for (UInt32 i = 5; i; i--)
            {
                if (*ppCurrent)
                {
                    UInt8 cpriority = (*ppCurrent)->GetPriority(plowerBodyBone);
                    if (cpriority > ctestPriority)
                    {
                        phighestSeq = *ppCurrent;
                        ctestPriority = cpriority;
                    }
                }
                ppCurrent++;
            }
            if (phighestSeq == *ppSequences)
                return true;
        }
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004762B0 XB1.2.1 ? PC1.2 0x004761C0 PC1.1 0x0046F720 PC1.0 0x0046F7E0 XB1.0 ?.
void Animation::SpecialIdleReplace(TESIdleForm* apIdleForm, Actor* apActor, ANIM_GROUP_SECTION aeSection)
{
    if (!pSaveLoadGame->GetSaveGameLoading())
        pAnimIdleQueued = (AnimIdle*)new AnimIdle(apIdleForm, aeSection, AnimIdle::PLAY_TYPE_REPLACE, apActor, false);
    else
        pAnimIdleQueued = (AnimIdle*)new AnimIdle(apIdleForm, aeSection, AnimIdle::PLAY_TYPE_REPLACE, apActor, true);
    SpecialIdleReplace();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00470FC0 XB1.2.1 0x8219E938 PC1.2 0x00470EB0 PC1.1 0x0046B570 PC1.0 0x0046B600 XB1.0 ?.
void Animation::ClearGroup(ANIM_GROUP_SECTION aeSection, float afEaseOutTime)
{
    SInt32 esection = aeSection;
    switch (aeSection)
    {
    case AGS_WHOLE_BODY:
        ClearGroup(AGS_SPECIAL_IDLE, afEaseOutTime);
        ClearGroup(AGS_LOWER_BODY, afEaseOutTime);
    case 6:
        ClearGroup(AGS_LEFT_ARM, afEaseOutTime);
        ClearGroup(AGS_LEFT_HAND, afEaseOutTime);
        esection = 3;
        break;
    }
    if (spManager && esection < 5 && pCurrentSequence[esection] && pCurrentSequence[esection]->GetState())
    {
        if (pCurrentSequence[esection]->GetPartnerSequence())
            spManager->DeactivateSequence(pCurrentSequence[esection]->GetPartnerSequence(), afEaseOutTime);
        if (pCurrentSequence[esection]->GetState() == 5)
            spManager->StopTransSourceSequence(afEaseOutTime);
        BSAnimGroupSequence* pSeq = pCurrentSequence[esection];
        pSeq->Deactivate(afEaseOutTime, false);
    }
    pCurrentSequence[esection] = 0;
    group[esection] = 0xFF;
    nextGroup[esection] = 0xFF;
    action[esection] = AGA_NONE;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00475300 XB1.2.1 0x821A01D8 PC1.2 0x00475210 PC1.1 0x0046E800 PC1.0 0x0046E8A0 XB1.0 ?.
void Animation::SpecialIdleQueue(TESIdleForm* apIdleForm, ANIM_GROUP_SECTION aeSection)
{
    AnimIdle*& rpIdle = pAnimIdle;
    if (rpIdle)
    {
        ANIM_GROUP_SECTION esection = rpIdle->GetSection();
        switch (esection)
        {
        case AGS_WHOLE_BODY:
            esection = AGS_LOWER_BODY;
            break;
        case AGS_UPPER_BODY:
            esection = AGS_RIGHT_ARM;
            break;
        }
        if (rpIdle->GetSequence() && pCurrentSequence[esection] == rpIdle->GetSequence())
            BlendOut((ANIM_GROUP_SECTION)esection);
        if (!pAnimIdleFreeWhenInactive[0])
        {
            pAnimIdleFreeWhenInactive[0] = rpIdle;
            rpIdle = 0;
        }
        else if (!pAnimIdleFreeWhenInactive[1])
        {
            pAnimIdleFreeWhenInactive[1] = rpIdle;
            rpIdle = 0;
        }
        else
            Animation::AnimIdleFree(rpIdle);
    }
    rpIdle = new AnimIdle(apIdleForm, aeSection, AnimIdle::PLAY_TYPE_QUEUE, 0, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00475440 XB1.2.1 0x821A0780 PC1.2 0x00475350 PC1.1 0x0046D410 PC1.0 0x0046D4E0 XB1.0 ?.
void Animation::SpecialIdleFree(bool abFreeQueued, bool abForceDelete)
{
    AnimIdle** ppIdle = &pAnimIdle;
    if (*ppIdle)
    {
        UInt32 esection = (*ppIdle)->GetSection();
        switch (esection)
        {
        case 5:
            esection = 0;
            break;
        case 6:
            esection = 3;
            break;
        }
        if (!abForceDelete)
        {
            BSAnimGroupSequence* pSeq = (*ppIdle)->GetSequence();
            if (pSeq && pCurrentSequence[esection] == pSeq)
                BlendOut((ANIM_GROUP_SECTION)esection);
            if (!pAnimIdleFreeWhenInactive[0])
            {
                pAnimIdleFreeWhenInactive[0] = *ppIdle;
                *ppIdle = 0;
            }
            else if (!pAnimIdleFreeWhenInactive[1])
            {
                pAnimIdleFreeWhenInactive[1] = *ppIdle;
                *ppIdle = 0;
            }
            else
                AnimIdleFree(*ppIdle);
        }
        else
            AnimIdleFree(*ppIdle);
    }
    if (abFreeQueued)
    {
        AnimIdle** ppQueued = &pAnimIdleQueued;
        if (*ppQueued)
        {
            UInt32 esection = (*ppQueued)->GetSection();
            switch (esection)
            {
            case 5:
                esection = 0;
                break;
            case 6:
                esection = 3;
                break;
            }
            if (!abForceDelete)
            {
                BSAnimGroupSequence* pSeq = (*ppQueued)->GetSequence();
                if (pSeq && pCurrentSequence[esection] == pSeq)
                    BlendOut((ANIM_GROUP_SECTION)esection);
                if (!pAnimIdleFreeWhenInactive[0])
                {
                    pAnimIdleFreeWhenInactive[0] = *ppQueued;
                    *ppQueued = 0;
                    return;
                }
                if (!pAnimIdleFreeWhenInactive[1])
                {
                    pAnimIdleFreeWhenInactive[1] = *ppQueued;
                    *ppQueued = 0;
                    return;
                }
            }
            AnimIdleFree(*ppQueued);
            return;
        }
    }
    *ppIdle = pAnimIdleQueued;
    pAnimIdleQueued = 0;
}

class BSAnimGroupSequence;

// NiTListBase::Remove instantiation for this element type.
// Name src: EXE. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00776690 XB1.2.1 ? PC1.2 F0x007FD640 PC1.1 F0x006FEBC0 PC1.0 F0x005B2CB0 XB1.0 ?.
template <>
const BSAnimGroupSequence* NiTPointerListBase<DFALL<const BSAnimGroupSequence*>, const BSAnimGroupSequence*>::Remove(
    const BSAnimGroupSequence* const& element)
{
    NiTListIterator pos = FindPos(element);
    if (pos)
        return RemovePos(pos);
    return element;
}

bool NodeInFrustum(NiNode* apNode, NiCamera* apCamera);

// Starts a sequence of a group in its section, morphing, cross fading or blending from the sequence that was
// playing there. Returns the sequence, or null for no sequence or an invalid group.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00474530 XB1.2.1 0x8219DCE8 PC1.2 0x00474440 PC1.1 0x0046CD50 PC1.0 0x0046CE20 XB1.0 ?.
BSAnimGroupSequence* Animation::StartGroup(BSAnimGroupSequence* apSeq, UInt16 asNewGroup, ANIM_GROUP_SECTION aeSection)
{
    ANIM_GROUP_ENUM egroup = (ANIM_GROUP_ENUM)TESAnimGroup::GetType(asNewGroup);
    UInt32 esection = aeSection;
    if (aeSection == (UInt32)-1)
        esection = animGroupInfo[egroup].eSectionLayer;
    ANIM_GROUP_SECTION eclearSection = (ANIM_GROUP_SECTION)esection;
    switch (eclearSection)
    {
    case 5:
        esection = 0;
        break;
    case 6:
        esection = 3;
        break;
    }
    BSAnimGroupSequence* plastSequence = pCurrentSequence[esection];
    bool bmorph = false;
    UInt32 eOldState = 0;
    if (plastSequence)
        eOldState = plastSequence->GetState();
    if (!apSeq || asNewGroup == 0xFF)
        return 0;
    if (apSeq->GetState() == 3)
        spManager->DeactivateSequence(apSeq, 0.0f);
    if (apSeq->GetState() != 0 && apSeq->GetCycleType() == NiTimeController::LOOP
        && !(Interface::GetMenuMode() && pAnimRoot == pPlayer->Get3D(false)))
    {
        action[esection] = AGA_START;
        return apSeq;
    }
    if (Interface::GetMenuMode() && pAnimRoot == pPlayer->Get3D(false) && !pSaveLoadGame->GetLoading())
    {
        ClearGroup(AGS_WHOLE_BODY, 0.0f);
        pPlayer->SetAnimAction((ANIMATION_ACTION)((UInt32)-1), 0);
        ZeroGlobalTransform();
    }
    else if (eOldState != 1)
    {
        ClearGroup(eclearSection, 0.0f);
        plastSequence = 0;
    }
    else if (eclearSection != esection || cSkipNextBlend || apSeq->GetState() != 0)
        ClearGroup(eclearSection, 0.0f);
    group[esection] = asNewGroup;
    pCurrentSequence[esection] = apSeq;
    bool bretVal = Interface::GetMenuMode() && pAnimRoot == pPlayer->Get3D(false);
    if (!bretVal && plastSequence)
    {
        NiPointer<TESAnimGroup> spcurrentAnimGroup = apSeq->GetAnimGroup();
        NiPointer<TESAnimGroup> splastAnimGroup = plastSequence->GetAnimGroup();
        if (splastAnimGroup->GetMorphType() && splastAnimGroup->GetMorphType() == spcurrentAnimGroup->GetMorphType())
        {
            if (plastSequence->GetArraySize() == apSeq->GetArraySize())
                bmorph = true;
            else
                Warning("Morph Error: Controller count not the same.\r\n'%s' has %d controllers and\r\n'%s' has %d on '%s'.",
                    plastSequence->GetName(), plastSequence->GetArraySize(), apSeq->GetName(), apSeq->GetArraySize(), pAnimRoot->GetName());
        }
        if (bmorph && apSeq == plastSequence)
        {
            Warning("Morph Error: Trying to morph from sequence to itself.\r\n'%s' on '%s'.", plastSequence->GetName(),
                    pAnimRoot->GetName());
            bmorph = false;
        }
    }
    float fduration = fAnimationDefaultBlend.uValue.f;
    UInt8 cblendFrames = 0;
    if (plastSequence)
        cblendFrames = plastSequence->GetAnimGroup()->GetBlendFrames();
    if (apSeq->GetAnimGroup()->GetBlendFrames() > cblendFrames)
        cblendFrames = apSeq->GetAnimGroup()->GetBlendFrames();
    if (cblendFrames)
        fduration = cblendFrames / 30.0f;
    if ((Interface::GetMenuMode() && pAnimRoot == pPlayer->spInventoryPC) || Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0))
        fduration = fMenuModeAnimBlend.uValue.f;
    if (cSkipNextBlend)
        fduration = 0.0f;
    fduration = fduration / fAnimationMult.uValue.f;
    apSeq->SetOffset((float)(apSeq->GetBeginKeyTime() + 0.0));
    if (fduration < 0.01f)
        apSeq->Activate(0, true, 1.0f, 0.0f, 0, false);
    else if (bmorph)
        spManager->Morph(plastSequence, apSeq, fduration, 0, 1.0f, 1.0f);
    else if (!plastSequence || !plastSequence->GetState() || !spManager->CrossFade(plastSequence, apSeq, fduration, 0, true, 1.0f, 0))
    {
        if (pAnimRoot != pPlayer->Get3D(true) && pAnimRoot != pPlayer->Get3D(false)
            && (!NodeInFrustum(pAnimRoot, (NiCamera*)Main::spWorldRoot->GetCamera()) || Main::GetSceneIsComplex()))
            spManager->ActivateSequence(apSeq, 0, true, 1.0f, 0.0f, 0);
        else
            spManager->BlendFromPose(apSeq, 0.0f, fduration, 0, 0);
    }
    switch (animGroupInfo[egroup].eAction)
    {
    case 0: case 1: case 2: case 3:
        action[esection] = AGA_START;
        break;
    case 4: case 5: case 6: case 7:
        action[esection] = AGA_START;
        break;
    }
    if (cSkipNextBlend)
    {
        cSkipNextBlend = 0;
        UpdateBipOnly(time, 0, 1);
    }
    return apSeq;
}

typedef NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned short, AnimSequenceBase*> AnimSequenceMap;

// Adds the sequence of a loaded animation file to the sequences of its group, or queues the file when abQueue
// is set. Returns whether the sequence was added or queued.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00474070 XB1.2.1 0x8219B678 PC1.2 0x00473F80 PC1.1 0x0046DC80 PC1.0 0x0046DD20 XB1.0 ?.
bool Animation::AddAnimation(KFModel* apKFModel, bool abDelaySequenceClone)
{
    NiPointer<TESAnimGroup> spanimGroup = apKFModel->GetAnimGroup();
    if (!spanimGroup)
        return false;
    UInt32 eanimGroup = spanimGroup->GetType();
    UInt16 sanimGroup = spanimGroup->GetAnimGroupType();
    if (eanimGroup == 0xFF)
    {
        if (apKFModel->GetSequence())
            Warning("Animation sequence '%s' not found in TESAnimGroup::GetSequenceType for file '%s'.",
                apKFModel->GetSequence()->GetName(), apKFModel->GetFileName());
        return false;
    }
    AnimSequenceBase* panimSeq = 0;
    if (!pAnimSequenceMap->GetAt(sanimGroup, panimSeq))
    {
        panimSeq = new AnimSequenceSingle;
        pAnimSequenceMap->SetAt(sanimGroup, panimSeq);
    }
    if (panimSeq->IsSingleSeq() && panimSeq->GetSequenceToPlay(-1))
    {
        if (animGroupInfo[eanimGroup].bMultipleSequences)
        {
            pAnimSequenceMap->RemoveAt(sanimGroup);
            panimSeq = new AnimSequenceMultiple((AnimSequenceSingle*)panimSeq);
            pAnimSequenceMap->SetAt(sanimGroup, panimSeq);
        }
        else
        {
            if (panimSeq->GetSequenceToPlay(-1)->GetAnimGroup() == (TESAnimGroup*)apKFModel->GetAnimGroup())
            {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                // 1.0/1.1 keep the dynamic idle's reference.
                if (((TESAnimGroup*)apKFModel->GetAnimGroup())->GetType() == ANIM_GROUP_DYNAMIC_IDLE)
                    apKFModel->DecRefCount();
#endif
                return true;
            }
            if (panimSeq->GetSequenceToPlay(-1)->GetAnimGroup()->GetType() == ANIM_GROUP_DYNAMIC_IDLE)
                pModelLoader->ReleaseKFFile(panimSeq->GetSequenceToPlay(-1)->GetName());
            if ((!pAnimIdleFreeWhenInactive[0] || (BSAnimGroupSequence*)pAnimIdleFreeWhenInactive[0]->GetSequence() != panimSeq->GetSequenceToPlay(-1))
                && (!pAnimIdleFreeWhenInactive[1] || (BSAnimGroupSequence*)pAnimIdleFreeWhenInactive[1]->GetSequence() != panimSeq->GetSequenceToPlay(-1)))
            {
                NiControllerManager* pManager = spManager;
                pManager->RemoveSequence(panimSeq->GetSequenceToPlay(-1));
            }
            BSAnimGroupSequence* pagSeq = panimSeq->GetSequenceToPlay(-1);
            if (pagSeq)
            {
                for (SInt32 i = 0; i < 5; i++)
                {
                    if (pCurrentSequence[i] == pagSeq)
                    {
                        pCurrentSequence[i] = 0;
                        group[i] = 0;
                    }
                }
            }
            panimSeq->SetSequence(0);
        }
    }
    if (abDelaySequenceClone && eanimGroup && !(Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0) && eanimGroup == 0x21) && eanimGroup != 0x20)
    {
        kfModelList.Append(apKFModel);
    }
    else
    {
    NiControllerSequence* pSequence = apKFModel->GetSequence();
    BSAnimGroupSequence* pseq = new BSAnimGroupSequence((TESAnimGroup*)apKFModel->GetAnimGroup(), pSequence);
    panimSeq->SetSequence(pseq);
    if (!spManager->AddSequence(pseq, 0, true))
    {
        Warning("Unable to add '%s' to keyframe manager on '%s'.\r\nMake sure the animation is not skinned to bones that don't exist in our skeleton.",
        pseq->GetName(), pAnimRoot->GetName());
        MessageHandler::SetDisableWarningMessageBox(1);
        for (UInt32 i = 0; i < pseq->GetArraySize(); i++)
        {
            char* pname;
            pseq->GetObjectNameAt(i, pname);
            if (!pAnimRoot->GetObjectByName(pname))
                Warning("Object '%s' in sequence but not skeleton.", pname);
            FormHeap_Free(pname);
        }
        MessageHandler::SetDisableWarningMessageBox(0);
        spManager->RemoveSequence(pseq);
        if (panimSeq->RemoveSequence(pseq))
        {
            pAnimSequenceMap->RemoveAt(sanimGroup);
            delete panimSeq;
        }
        return false;
    }
    if (!pAccumRoot)
        pAccumRoot = (NiNode*)spManager->GetAccumRoot();
    AddGroup((TESAnimGroup*)apKFModel->GetAnimGroup());
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00475590 XB1.2.1 0x821A1438 PC1.2 0x004754A0 PC1.1 0x0046E9F0 PC1.0 0x0046EA90 XB1.0 ?.
void Animation::LoadGame(TESObjectREFR* apRef)
{
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0x125E, 0x124C, 0x124C), "..\\TES Shared\\Animation.cpp");
    Actor* pactor = 0;
    if (apRef && apRef->IsActor())
        pactor = (Actor*)apRef;
    pSaveLoadGame->LoadGameData(&m_fMoveSpeed, 4);
    pSaveLoadGame->LoadGameData(&m_fAttackSpeed, 4);
    pSaveLoadGame->LoadGameData(&movementDelta, 0xC);
    pSaveLoadGame->LoadGameData(&m_fLooking, 4);
    pSaveLoadGame->LoadGameData(&cSkipUpdate, 1);
    char coccupied;
    pSaveLoadGame->LoadGameData(&coccupied, 1);
#ifdef VIBLIVION
    if (!_finite(time) || time < 0.0f || time >= kBSAppTimeRebaseThreshold)
        RebaseAnimationTime(BSNormalizeRebasedAppTime(time));
    else
    {
        dTimeRemainder = 0.0;
        fPrevObservedTime = time;
    }
#endif
    for (char i = 0; i < 5; ++i)
    {
        if (!(coccupied & (1 << i)))
            continue;
        pSaveLoadGame->LoadGameData(&group[i], 2);
        pSaveLoadGame->LoadGameData(&action[i], 4);
        pSaveLoadGame->LoadGameData(&loopCount[i], 4);
        pSaveLoadGame->LoadGameData(&nextGroup[i], 2);
        pSaveLoadGame->LoadGameData(&nextLoops[i], 4);
        char csequenceIndex;
        pSaveLoadGame->LoadGameData(&csequenceIndex, 1);
        pCurrentSequence[i] = 0;
        if ((UInt8)csequenceIndex == 0xFE)
            continue;
        cSkipNextBlend = 1;
        ForceSection((ANIM_GROUP_SECTION)i, group[i], (ANIM_GROUP_ACTION)action[i], time, csequenceIndex);
        BSAnimGroupSequence* pseq = pCurrentSequence[i];
        if (pseq)
            pseq->LoadGame(time);
        else
        {
            pSaveLoadGame->AdvanceBuffer(pCurrentSequence[i]->GetSaveSize());
            ClearGroup((ANIM_GROUP_SECTION)i, 0.0f);
        }
    }
    pAnimIdle = AnimIdle::LoadAnimIdle(pactor, this, time);
    if (pSaveLoadGame->GetCurrentVersion() < 0x4C)
        pAnimIdleQueued = (AnimIdle*)AnimIdle::LoadAnimIdle(pactor, this, time);
    if (pAnimIdle && pAnimIdle->eFlags == AnimIdle::ANIM_IDLE_LOADED)
        pCurrentSequence[4] = 0;
    pSaveLoadGame->LoadGameData(&cSkipNextBlend, 1);
    UInt8 ucHasCast = 1;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x40)
    {
        pSaveLoadGame->LoadGameData(&ucHasCast, 1);
    }
    if (ucHasCast)
    {
        bool bsavedMagicNode = false;
        if (pactor->GetCurrentSpell())
        {
            NiAVObject* pobj = ((NiControllerManager*)spManager)->GetObjectPalette()->GetAVObject("magicNode");
            if (pobj)
            {
                NiNode* pnode = pobj->IsNode();
                if (pnode && pnode->m_kChildren.GetSize() > 0)
                {
                    NiAVObject* pdata3D = pnode->m_kChildren.GetAt(0);
                    if (pdata3D)
                    {
                        NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(
                            &NiControllerManager::ms_RTTI, pdata3D->GetControllers());
                        NiControllerSequence* pSequence;
                        if (pmanager && pmanager->m_kStringMap.GetAt("SpecialIdle_Cast", pSequence) && pSequence)
                        {
                            pmanager->DeactivateAll(0.0f);
                            pmanager->ActivateSequence(pSequence, 0, 0, 1.0f, 0.0f, 0);
                            pmanager->m_uFlags |= 8;
                            ((BSAnimGroupSequence*)pSequence)->LoadGame(time);
                            float ffadeTimer;
                            pSaveLoadGame->LoadGameData(&ffadeTimer, 4);
                            MagicLight* plight = pactor->GetMagicLight();
                            if (plight)
                            {
                                plight->Fade(true, pSequence->GetEndKeyTime() * 0.75f);
                                plight->SetFadeTimer(ffadeTimer);
                            }
                            bsavedMagicNode = true;
                        }
                    }
                }
            }
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x40 && !bsavedMagicNode)
            pSaveLoadGame->AdvanceBuffer(BSAnimGroupSequence::GetSequenceSaveSize() + 4);
    }
    UpdateBipOnly(time, &AccumRootTranslate, 1);
    LOAD_BLOCK_END(OBLIVION_SRC_LINE(0x12DA, 0x12C8, 0x12C8), "..\\TES Shared\\Animation.cpp");
}

#include "TESShared/BSTimer.h"

// The movement of the accumulation root this frame, clamped for moving actors to four times the frame's walk or
// run distance, scaled down for some actor states, optionally without its z and turned by the root's rotation.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004723A0 XB1.2.1 0x8219D840 PC1.2 0x00472290 PC1.1 0x0046AE60 PC1.0 0x0046AEF0 XB1.0 ?.
bool Animation::GetDelta(NiPoint3* delta, TESObjectREFR* apRef, bool applyRot, bool zeroZ)
{
    if (!pAnimRoot)
        return false;
    NiPoint3 posIn = NiPoint3::ZERO;
    NiPoint3 offset = movementDelta;
    NiMatrix3 rot = pAnimRoot->GetLocalTransform().m_Rotate;
    if (!((Actor*)apRef)->IsCreature() && ((Actor*)apRef)->IsMoving() && pCurrentSequence[0]
        && (SInt32)pCurrentSequence[0]->GetAnimGroup()->GetType() >= 3
        && (SInt32)pCurrentSequence[0]->GetAnimGroup()->GetType() <= 0x10)
    {
        TESAnimGroup* pGroup = pCurrentSequence[0]->GetAnimGroup();
        float fTime = appTimer.GetSeconds();
        float fspeed = pGroup->GetSpeed() * m_fMoveSpeed * fTime;
        if (pCurrentSequence[3] && pCurrentSequence[3]->GetState() == 1)
        {
            TESAnimGroup* pOtherGroup = pCurrentSequence[3]->GetAnimGroup();
            float otherTime = appTimer.GetSeconds();
            float fattackSpeed = pOtherGroup->GetSpeed() * m_fAttackSpeed * otherTime;
            if (fattackSpeed > fspeed)
                fspeed = fattackSpeed;
        }
        float fmaxDelta = fspeed * 4.0f;
        if (fspeed > 0.0f)
        {
            if (offset.x > fmaxDelta)
                offset.x = fspeed;
            if (offset.y > fmaxDelta)
                offset.y = fspeed;
            if (offset.z > fmaxDelta)
                offset.z = fspeed;
            float fMin = -fmaxDelta;
            if (offset.x < fMin)
                offset.x = -fspeed;
            if (offset.y < fMin)
                offset.y = -fspeed;
            if (offset.z < fMin)
                offset.z = -fspeed;
        }
    }
    if (apRef)
    {
        switch (apRef->GetSitSleepState())
        {
        case SIT_SLEEP_WAITING_FOR_SIT_ANIM:
        case SIT_SLEEP_WANT_TO_STAND:
        case SIT_SLEEP_WAITING_FOR_SLEEP_ANIM:
        case SIT_SLEEP_WANT_TO_WAKE:
        {
            float fscale = apRef->GetScale();
            offset.x /= fscale;
            offset.y /= fscale;
            break;
        }
        }
    }
    if (zeroZ)
        offset.z = 0.0f;
    if (applyRot)
    {
        NiMatrix3::TransformVertices(rot, posIn, 1, &offset, delta);
        return true;
    }
    *delta = offset;
    return true;
}

// Saves the animation state: the times, the playing groups with their sequences, the idle and the spell cast
// sequence of the magic node.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00473600 XB1.2.1 0x821A0F78 PC1.2 0x004734F0 PC1.1 0x0046C370 PC1.0 0x0046C410 XB1.0 ?.
void Animation::SaveGame(TESObjectREFR* apRef)
{
    SAVE_BLOCK_BEGIN_LOG();
    pSaveLoadGame->SaveGameData(&m_fMoveSpeed, 4);
    pSaveLoadGame->SaveGameData(&m_fAttackSpeed, 4);
    pSaveLoadGame->SaveGameData(&movementDelta, 12);
    pSaveLoadGame->SaveGameData(&m_fLooking, 4);
    pSaveLoadGame->SaveGameData(&cSkipUpdate, 1);
    char coccupied = 0;
    for (char i = 0; 5 > i; i++)
        if (group[i] != 0xFF && group[i] != 0xFFFF)
            coccupied |= 1 << i;
    pSaveLoadGame->SaveGameData(&coccupied, 1);
    for (char i = 0; i < 5; i++)
    {
        if (group[i] == 0xFF || group[i] == 0xFFFF)
            continue;
        pSaveLoadGame->SaveGameData(&group[i], 2);
        pSaveLoadGame->SaveGameData(&action[i], 4);
        pSaveLoadGame->SaveGameData(&loopCount[i], 4);
        pSaveLoadGame->SaveGameData(&nextGroup[i], 2);
        pSaveLoadGame->SaveGameData(&nextLoops[i], 4);
        char csequenceIndex = 0xFF;
        AnimSequenceBase* panimSeq;
        if (pAnimSequenceMap->GetAt(group[i], panimSeq))
            csequenceIndex = panimSeq->GetSequenceIndex(pCurrentSequence[i]);
        if (!pCurrentSequence[i])
        {
            Warning("%s %08X has a sequence in slot %i with group %i and action %i, but the sequence is NULL.",
                apRef->GetFormEditorID(), apRef->GetFormID(), i, group[i], action[i]);
            csequenceIndex = 0xFE;
        }
        pSaveLoadGame->SaveGameData(&csequenceIndex, 1);
        if (pCurrentSequence[i])
            pCurrentSequence[i]->SaveGame(time);
    }
    Actor* pactor = 0;
    if (apRef && apRef->IsActor())
        pactor = (Actor*)apRef;
    if (pAnimIdleQueued)
        AnimIdle::SaveAnimIdle(pactor, pAnimIdleQueued, this, time);
    else
        AnimIdle::SaveAnimIdle(pactor, pAnimIdle, this, time);
    pSaveLoadGame->SaveGameData(&cSkipNextBlend, 1);
    bool bsavedMagicNode = false;
    if (pactor->GetCurrentSpell())
    {
        NiAVObject* pobj = ((NiControllerManager*)spManager)->GetObjectPalette()->GetAVObject("magicNode");
        NiNode* pnode;
        if (pobj && (pnode = pobj->IsNode()) != 0 && pnode->m_kChildren.GetSize() > 0
            && pnode->m_kChildren.GetAt(0))
        {
            NiTimeController* pController = pnode->m_kChildren.GetAt(0)->GetControllers();
            if (pController)
            {
                NiControllerManager* pmanager = (NiControllerManager*)pController->DynamicCast(&NiControllerManager::ms_RTTI);
                NiControllerSequence* pCast;
                if (pmanager && pmanager->m_kStringMap.GetAt("SpecialIdle_Cast", pCast) && pCast)
                {
                    bsavedMagicNode = true;
                    if (pSaveLoadGame->GetCurrentVersion() >= 0x40)
                        pSaveLoadGame->SaveGameData(&bsavedMagicNode, 1);
                    ((BSAnimGroupSequence*)pCast)->SaveGame(time);
                    float ffadeTimer = 0.0f;
                    MagicLight* plight = pactor->GetMagicLight();
                    if (plight)
                        ffadeTimer = plight->GetFadeTimer();
                    pSaveLoadGame->SaveGameData(&ffadeTimer, 4);
                }
            }
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x40 && !bsavedMagicNode)
        pSaveLoadGame->SaveGameData(&bsavedMagicNode, 1);
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x1256, 0x1244, 0x1244), "..\\TES Shared\\Animation.cpp");
}

// Set while a rider's animation updates.

bool NodeInFrustum(NiNode* node, NiCamera* apCamera);

// Updates the animation of an actor that is visible (or the player); otherwise only refits the bound of its 3D
// to the actor position. A rider's weapon is detached from its parent while the controllers update.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00471C00 XB1.2.1 0x8219CE70 PC1.2 0x00471AF0 PC1.1 0x0046A750 PC1.0 0x0046A7E0 XB1.0 ?.
void Animation::UpdateMovementNoWorldUpdate(TESObjectREFR* apRef)
{
    if (!pAnimRoot || !pAccumRoot || !iState)
        return;
    bool btestFrustum = apRef != (Actor*)pPlayer;
    bool bHide = false;
    if (!btestFrustum || (((Actor*)apRef)->GetLifeState() != ACTOR_LIFE_STATE_DYING && !((Actor*)apRef)->IsInCombat(true)))
    {
        NiNode* pref3D = (NiNode*)apRef->Get3D();
        if ((NiRTTI::IsObjectOfRTTIType(&BSFadeNode::ms_RTTI, pref3D) && ((BSFadeNode*)pref3D)->GetCurrentFade() <= 0.0f)
            || (btestFrustum && !NodeInFrustum(pAnimRoot, (NiCamera*)Main::spWorldRoot->GetCamera())))
            bHide = true;
    }
    if (!bHide)
    {
        ((Actor*)apRef)->SetVisibilityMask(true, 1);
        BSShaderAccumulator* paccum = BSShaderManager::GetAccumulator();
        if (paccum && paccum->IsBoundVolumeOccluded(apRef->GetFormID(), false))
            ((Actor*)apRef)->SetVisibilityMask(false, 2);
        else
            ((Actor*)apRef)->SetVisibilityMask(true, 2);
        BSFadeNode* pfn = NiDynamicCast(BSFadeNode, apRef->Get3D());
        if (pfn && pfn->GetCurrentFade() < 1e-5f)
            ((Actor*)apRef)->SetVisibilityMask(false, 4);
        else
            ((Actor*)apRef)->SetVisibilityMask(true, 4);
        Actor* phorse = 0;
        Actor* prider = 0;
        if (((Actor*)apRef)->GetActorType())
            prider = (Actor*)apRef;
        else
            phorse = (Actor*)apRef;
        NiPointer<NiAVObject> sptorchChild;
        NiNode* ptorchParent = 0;
        if (phorse && !prider)
            prider = phorse->GetRider();
        else if (!phorse && prider)
            phorse = prider->GetHorse();
        if (phorse && prider)
        {
            BipedAnim* pbiped = prider->GetBiped();
            if (pbiped)
            {
                sptorchChild = pbiped->GetBipedTorchClone();
                if (sptorchChild)
                {
                    ptorchParent = sptorchChild->GetParent();
                    ptorchParent->DetachChild(sptorchChild);
                }
            }
        }
        if (prider)
            NiBlendTransformInterpolator::bsAlwaysBlend = true;
        ((BSBipNode*)pAnimRoot)->UpdateAllButBip(time, pAccumRoot);
        NiBlendTransformInterpolator::bsAlwaysBlend = false;
        if (ptorchParent && sptorchChild)
            ptorchParent->AttachChild(sptorchChild, true);
        iState = 0;

    }
    else
    {
            ((Actor*)apRef)->SetVisibilityMask(false, 1);
            NiBound bound = pAnimRoot->GetWorldBound();
            NiPoint3 pos = apRef->GetLocationOnReference();
            float fmodelSize = TESModel::GetModelBoundSize(apRef->GetObjectReference()) * 2.0f;
            pos.z += 0.25f * fmodelSize;
            bound.m_kCenter = pos;
            if (fmodelSize > bound.m_fRadius)
                bound.m_fRadius = fmodelSize;
            pAnimRoot->SetWorldBound(bound);
            iState = 0;
    }
}

extern SettingT<GameSettingCollection> sFirstPersonSkeleton;

// Movement prefixes of the combat animations: none, sneak, swim, fly.
// Hand prefixes of the combat animations: none, hand to hand, one hand, two hand.
// Hand prefix index by weapon type.
// First person skeleton path.

// Queues a KF file name when the file is loaded.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool Animation_AddIfLoaded(BSSimpleList<const char*>* apList, const char* apPath)
{
    if (!pModelLoader->FindKFModel((char*)apPath))
        return false;
    char* pCopy = (char*)FormHeap_Allocate(strlen(apPath) + 1);
    strcpy(pCopy, apPath);
    apList->Append(pCopy);
    return true;
}

// Loads the attack animations of the actor's weapon skill: for each movement prefix and attack group, the file of
// the highest skill tier the actor reaches ("<hand>BladeSkill<tier><group>.kf", then "<hand>Skill<tier>"), else the
// untiered file. The actor's combat controller is refreshed afterwards.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00476410 XB1.2.1 0x8219A890 PC1.2 0x00476320 PC1.1 0x0046F820 PC1.0 0x0046F8E0 XB1.0 ?.
void Animation::LoadPowerAttacks(TESObjectREFR* apRef, bool abSkipUpdate)
{
    if (!apRef || !apRef->IsActor())
        return;
    if (!spManager)
    {
        pReloadPowerAttacks = (Actor*)apRef;
        return;
    }
    SInt32 eskill = 0x11;
    ANIM_GROUP_WEAPON_ENUM eweaponAnim = (ANIM_GROUP_WEAPON_ENUM)1;
    ItemChange* pweaponItem = ((BaseProcess*)((Actor*)apRef)->GetCurrentAIProcess())->GetCurrentWeapon(true);
    if (pweaponItem && pweaponItem->GetContainerObject())
    {
        SInt8 cType = (SInt8)((TESObjectWEAP*)(TESForm*)pweaponItem->GetContainerObject())->GetWeaponType();
        eweaponAnim = (ANIM_GROUP_WEAPON_ENUM)weaponToAnimGroupWeapon[cType];
        switch (cType)
        {
        case 0:
        case 1:
            eskill = 0xE;
            break;
        case 2:
        case 3:
            eskill = 0x10;
            break;
        default:
            return;
        }
    }
    const char* pmodelFilename;
    if (apRef == pPlayer && this == pPlayer->GetAnimation(true))
        pmodelFilename = sFirstPersonSkeleton.uValue.str;
    else
        pmodelFilename = TESModel::GetModel(apRef->GetObjectReference());
    if (!pmodelFilename)
        return;
    SInt32 eskillLevel = ((Actor*)apRef)->GetSkillLevel((ActorValue::Index)eskill);
    BSSimpleList<const char*>* pfileList = new BSSimpleList<const char*>;
    char testFilename[0x104];
    strcpy(testFilename, pmodelFilename);
    char* pslash = strrchr(testFilename, '\\');
    if (!pslash)
        return;
    char canimSkillString[2] = { '1', 0 };
    SInt32 eanimSkill[5] = { 1, 2, 2, 3, 4 };
    SInt32 eanimGroup[5] = { 0x16, 0x19, 0x1A, 0x18, 0x17 };
    for (SInt32 iMove = 0; iMove < 4; iMove++)
    {
        for (SInt32 i = 4; i >= 0; i--)
        {
            bool bFound = false;
            if (eanimSkill[i] <= eskillLevel)
            {
                switch (eskill)
                {
                case 0xE:
                    strcpy(pslash + 1, animMoveInfo[iMove]);
                    strcat(pslash, animWeaponInfo[eweaponAnim]);
                    strcat(pslash, "BladeSkill");
                    canimSkillString[0] = (char)(eanimSkill[i] + '0');
                    strcat(pslash, canimSkillString);
                    strcat(pslash, animGroupInfo[eanimGroup[i]].pName);
                    strcat(pslash, ".kf");
                    break;
                case 0x10:
                    strcpy(pslash + 1, animMoveInfo[iMove]);
                    strcat(pslash, animWeaponInfo[eweaponAnim]);
                    strcat(pslash, "BluntSkill");
                    canimSkillString[0] = (char)(eanimSkill[i] + '0');
                    strcat(pslash, canimSkillString);
                    strcat(pslash, animGroupInfo[eanimGroup[i]].pName);
                    strcat(pslash, ".kf");
                    break;
                }
                if (eskill != 0x11)
                        if (pModelLoader->FindKFModel(testFilename))
                            bFound = true;
                if (!bFound)
                {
                    strcpy(pslash + 1, animMoveInfo[iMove]);
                    strcat(pslash, animWeaponInfo[eweaponAnim]);
                    strcat(pslash, "Skill");
                    canimSkillString[0] = (char)(eanimSkill[i] + '0');
                    strcat(pslash, canimSkillString);
                    strcat(pslash, animGroupInfo[eanimGroup[i]].pName);
                    strcat(pslash, ".kf");
                    if (pModelLoader->FindKFModel(testFilename))
                        bFound = true;
                }
            }
            if (!bFound)
            {
                switch (eskill)
                {
                case 0xE:
                    strcpy(pslash + 1, animMoveInfo[iMove]);
                    strcat(pslash, animWeaponInfo[eweaponAnim]);
                    strcat(pslash, "Blade");
                    strcat(pslash, animGroupInfo[eanimGroup[i]].pName);
                    strcat(pslash, ".kf");
                    break;
                case 0x10:
                    strcpy(pslash + 1, animMoveInfo[iMove]);
                    strcat(pslash, animWeaponInfo[eweaponAnim]);
                    strcat(pslash, "Blunt");
                    strcat(pslash, animGroupInfo[eanimGroup[i]].pName);
                    strcat(pslash, ".kf");
                    break;
                }
                if (eskill != 0x11)
                    if (pModelLoader->FindKFModel(testFilename))
                        bFound = true;
            }
            if (!bFound)
            {
                strcpy(pslash + 1, animMoveInfo[iMove]);
                strcat(pslash, animWeaponInfo[eweaponAnim]);
                strcat(pslash, animGroupInfo[eanimGroup[i]].pName);
                strcat(pslash, ".kf");
                if (pModelLoader->FindKFModel(testFilename))
                    bFound = true;
            }
            if (bFound)
            {
                char* pfoundFilename = (char*)FormHeap_Allocate(strlen(testFilename) + 1);
                strcpy(pfoundFilename, testFilename);
                pfileList->Append(pfoundFilename);
            }
        }
    }
    AddPowerAttacks(pfileList);
    if (!abSkipUpdate)
        Update(apRef, 0.0f, -1.0f);
    if (!pSaveLoadGame->GetLoading() && ((Actor*)apRef)->GetCombatController())
        ((Actor*)apRef)->GetCombatController()->DeterminePowerAttackDeltas();
}

// The manager is assigned through the smart pointer.
#define ANIMATION_SMART_MANAGER

// GLOBAL PC1.2.1 0x00B06548 XB1.2.1 ? PC1.2 0x00B06548 PC1.1 0x00AEE630 PC1.0 0x00AD7BE8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iAnimationClonePerLoop;

// Binds the animation to the 3D of an actor: finds the bones, creates the controller manager, loads the queued KF
// files (and frees the list) and poses the idle. Fails when an idle is already loaded.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00475D80 XB1.2.1 0x8219A360 PC1.2 0x00475C90 PC1.1 0x0046EFC0 PC1.0 0x0046F060 XB1.0 ?.
bool Animation::Init(BSSimpleList<const char*>* apFileList, NiNode* apRoot, TESObjectREFR* apRef)
{
    if (!apFileList || !apRoot || !apRef)
        return false;
    AnimSequenceBase* panimSeq;
    if (pAnimSequenceMap->GetAt(0, panimSeq))
        return false;
    bool bCreature = apRef->GetObjectReference()->GetFormType() == NPC__ID;
    pAnimRoot = apRoot;
    char* pSoundPriorityBoneName[5] = { "Bip01", "Bip01 L ForearmTwist", "Torch", "Weapon", "Bip01 Head" };
    for (SInt32 i = 0; i < 5; i++)
        pSoundPriorityBone[i] = apRef->GetActorBone(apRoot, pSoundPriorityBoneName[i]);
    pAnimRoot->SetSelectiveUpdate(false);
    spManager = new NiControllerManager(pAnimRoot, true);
    while (!apFileList->IsEmpty())
    {
        const char* pfilename = apFileList->m_item;
        KFModel* pkfModel = pModelLoader->LoadKF(pfilename);
        if (pkfModel->GetAnimGroup())
        {
            if (((TESAnimGroup*)pkfModel->GetAnimGroup())->IsPowerAttack() && bCreature)
                pkfModel->DecRefCount();
            else
            {
                bool bqueueAnims = true;
                if (!pPlayer || !pPlayer->Get3D(false) || !iAnimationClonePerLoop.uValue.i)
                    bqueueAnims = false;
                else if (apRoot == pPlayer->Get3D(false) || apRoot == pPlayer->Get3D(true) || apRoot == pPlayer->spInventoryPC)
                {
                    if (!Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0))
                        bqueueAnims = false;
                }
                else if (pSaveLoadGame->GetLoading() || Interface::GetMenuMode()
                    || tes->CellTestRunning())
                    bqueueAnims = false;
                AddAnimation(pkfModel, bqueueAnims);
            }
        }
        delete (void*)pfilename;
        apFileList->RemoveHead();
    }
    if (pAccumRoot)
        pAccumRoot->SetRotate(NiMatrix3::IDENTITY);
    delete apFileList;
    bool bretVal = pAnimSequenceMap->GetAt(0, panimSeq);
    if (bretVal)
    {
        BSAnimGroupSequence* pseq = panimSeq->GetSequenceToPlay(-1);
        if (pseq)
        {
            pseq->Activate(100, true, 1.0f, 0.0f, 0, false);
            pAnimRoot->Update(0.0f, true);
            pseq->Deactivate(0.0f, false);
        }
    }
    return bretVal;
}

// The animated root node, seen through its controller update.

// GLOBAL PC1.2.1 0x00B06548 XB1.2.1 ? PC1.2 0x00B06548 PC1.1 0x00AEE630 PC1.0 0x00AD7BE8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iAnimationClonePerLoop;
// GLOBAL PC1.2.1 0x00B06530 XB1.2.1 0x82A70264 PC1.2 0x00B06530 PC1.1 0x00AEE620 PC1.0 0x00AD7BD8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fAnimationMult;

typedef NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned short, AnimSequenceBase*> AnimSequenceMap;

// Whether the ragdoll / knockdown state at 0x90 freezes a sequence type.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool Animation_IsFrozen(SInt8 acState, SInt32 aiType)
{
    switch (acState)
    {
    case 5:
        return true;
    case 6:
        if (aiType >= 1 && aiType <= 3)
            return true;
        break;
    default:
        if (aiType == acState)
            return true;
        break;
    }
    return false;
}

// Copies the local translation of a node to a point when there is one.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void Animation_GetTranslate(NiAVObject* apObject, NiPoint3* apOut)
{
    if (apOut)
        *apOut = apObject->GetTranslate();
}

// Advances the animation of a reference: loads the queued KF files up to the per-frame budget, reloads the weapon
// animations once the weapon actor is ready, frees finished idles, starts the queued next groups, advances the
// action times of the playing sequences (finishing, looping or chaining into the next group at their end), updates
// the root with the accumulated movement (or the group's movement speed while moving) and plays the sounds of the
// times passed. Ragdoll-only animations (state 5) just update the root.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00476D10 XB1.2.1 0x8219BDD0 PC1.2 0x00476C20 PC1.1 0x004700D0 PC1.0 0x00470190 XB1.0 ?.
void Animation::Update(TESObjectREFR* ownerObject, float fSecondsPassed, float forceTime)
{
    if (GetAnimsLoading())
    {
        while (Animation::iAnimationsCloned < iAnimationClonePerLoop.UInt())
        {
            AddAnimation((KFModel*)kfModelList.m_item, false);
            kfModelList.RemoveHead();
            if (!GetAnimsLoading())
                break;
            Animation::iAnimationsCloned++;
        }
    }
    else if (pReloadPowerAttacks)
    {
        BaseProcess* pProcess = pReloadPowerAttacks->GetCurrentAIProcess();
        if (pProcess && pProcess->GetAnimAction() == ANIM_ACTION_NONE && !pCurrentSequence[3])
        {
            Actor* pactor = pReloadPowerAttacks;
            pReloadPowerAttacks = 0;
            FreePowerAttacks();
            LoadPowerAttacks(pactor, 1);
        }
    }
    AnimIdle** ppIdle = &pAnimIdleFreeWhenInactive[0];
    for (SInt32 i = 2; i; ppIdle++, i--)
    {
        AnimIdle* pIdle = *ppIdle;
        if (pIdle)
        {
            if (pIdle->GetSequence())
            {
                if (pIdle->GetSequence()->GetState() != NiControllerSequence::INACTIVE)
                    continue;
            }
            else if (pIdle->GetFlag() == AnimIdle::ANIM_IDLE_QUEUED)
                continue;
            Animation::AnimIdleFree(*ppIdle);
        }
    }
    NiNode* pRoot = pAnimRoot;
    if (!pRoot)
        return;
#ifdef VIBLIVION
    if (forceTime == -1.0f)
    {
        if (time != fPrevObservedTime)
            dTimeRemainder = 0.0;
        if (!_finite(time) || time < 0.0f || time >= kBSAppTimeRebaseThreshold)
            RebaseAnimationTime(BSNormalizeRebasedAppTime(time));
    }
#endif
    iState = 1;
    movementDelta = NiPoint3::ZERO;
    if (cSkipUpdate == 5)
    {
        float fTime = forceTime == -1.0f ? time : forceTime;
        pRoot->Update(fTime, true);
        return;
    }

    // Queued next groups of finished sections, and the scaled times before the update.
    float flastScaledTime[5];
    BSAnimGroupSequence* ppreSeq[5];
    for (ANIM_GROUP_SECTION esection = (ANIM_GROUP_SECTION)0; esection < 5; esection = (ANIM_GROUP_SECTION)(esection + 1))
    {
        ANIM_GROUP_ENUM egroup = (ANIM_GROUP_ENUM)TESAnimGroup::GetType(group[esection]);
        ANIM_GROUP_ENUM enextGroup = (ANIM_GROUP_ENUM)TESAnimGroup::GetType(nextGroup[esection]);
        if (egroup == 0xFF && enextGroup != egroup)
        {
            loopCount[esection] = nextLoops[esection];
            UInt16 usNext = nextGroup[esection];
            if (usNext != 0xFF)
            {
                AnimSequenceBase* panimSeq;
                if (((AnimSequenceMap*)pAnimSequenceMap)->GetAt(usNext, panimSeq))
                {
                    BSAnimGroupSequence* pPlay = panimSeq->GetSequenceToPlay(-1);
                    StartGroup(pPlay, usNext, AGS_NONE);
                }
            }
            nextGroup[esection] = 0xFF;
            egroup = (ANIM_GROUP_ENUM)TESAnimGroup::GetType(group[esection]);
        }
        BSAnimGroupSequence* pseq = GetCurrentSequence(esection);
        flastScaledTime[esection] = 0.0f;
        ppreSeq[esection] = pseq;
        if (egroup != 0xFF && pseq)
            flastScaledTime[esection] = pseq->GetScaledTime(time);
    }
    if (forceTime != -1.0f)
    {
        time = forceTime;
#ifdef VIBLIVION
        dTimeRemainder = 0.0;
        fPrevObservedTime = forceTime;
#endif
        pAnimRoot->Update(forceTime, true);
        return;
    }
#ifdef VIBLIVION
    if (_finite(fSecondsPassed) && fSecondsPassed > 0.0f)
    {
        double dExact = (double)time + (dTimeRemainder + (double)fSecondsPassed);
        float fNext = (float)dExact;
        dTimeRemainder = dExact - (double)fNext;
        time = fNext;
    }
    else
    {
        time += fSecondsPassed;
        dTimeRemainder = 0.0;
    }
    fPrevObservedTime = time;
#else
    time += fSecondsPassed;
#endif

    // Action times of the playing sequences.
    for (ANIM_GROUP_SECTION esection = (ANIM_GROUP_SECTION)0; esection < 5; esection = (ANIM_GROUP_SECTION)(esection + 1))
    {
        BSAnimGroupSequence* pseq = GetCurrentSequence(esection);
        ANIM_GROUP_ENUM egroup = (ANIM_GROUP_ENUM)TESAnimGroup::GetType(group[esection]);
        ANIM_GROUP_ENUM enextGroup = (ANIM_GROUP_ENUM)TESAnimGroup::GetType(nextGroup[esection]);
        if (egroup == 0xFF || !pseq)
            continue;
        if (Animation_IsFrozen(cSkipUpdate, esection))
        {
            float fnewPhase = pseq->GetOffset() - pseq->GetBeginKeyTime();
            fnewPhase = fnewPhase - fSecondsPassed;
            pseq->SetOffset(fnewPhase + pseq->GetBeginKeyTime());
            continue;
        }
        if (pseq->GetState() != NiControllerSequence::ANIMATING)
            continue;
        // Unsigned range checks as in retail: idle groups 0-2 (GetUp included) keep normal speed.
        if ((UInt32)(egroup - 3) <= 0xD)
        {
            float fnewPhase = pseq->GetOffset() - pseq->GetBeginKeyTime();
            fnewPhase = (m_fMoveSpeed * fSecondsPassed - fSecondsPassed) + fnewPhase;
            pseq->SetOffset(fnewPhase + pseq->GetBeginKeyTime());
        }
        else if ((UInt32)(egroup - 0x11) <= 9)
        {
            float fnewPhase = pseq->GetOffset() - pseq->GetBeginKeyTime();
            fnewPhase = (m_fAttackSpeed * fSecondsPassed - fSecondsPassed) + fnewPhase;
            pseq->SetOffset(fnewPhase + pseq->GetBeginKeyTime());
        }
        if (pseq->GetState() != NiControllerSequence::ANIMATING)
            continue;
        TESAnimGroup* pGroup;
        double dTime;
        switch (animGroupInfo[egroup].eAction)
        {
        case 4:
            if (action[esection] < 3)
            {
                pGroup = pseq->GetAnimGroup();
                dTime = (float)(pseq->GetOffset() + time);
                if (pGroup->GetTime((ANIM_GROUP_ACTION)(action[esection] + 1)) < dTime)
                    action[esection] = (ANIM_GROUP_ACTION)(action[esection] + 1);
            }
            pGroup = pseq->GetAnimGroup();
            dTime = (float)(pseq->GetOffset() + time);
            if (!(enextGroup != 0xFF))
            {
                if (pGroup->GetTime(AGA_ATTACK_STOP) <= dTime)
                    {
                        BlendOut(esection);
                        continue;
                    }
            }
            else
            {
                if (pGroup->GetTime(AGA_ATTACK_STOP) <= dTime)
                    {
                        loopCount[esection] = nextLoops[esection];
                        StartGroup(nextGroup[esection], (ANIM_GROUP_SECTION)((UInt32)-1));
                        nextGroup[esection] = 0xFF;
                        continue;
                    }
            }
            break;
        case 7:
            if (action[esection] < 4)
            {
                pGroup = pseq->GetAnimGroup();
                dTime = (float)(pseq->GetOffset() + time);
                if (pGroup->GetTime((ANIM_GROUP_ACTION)(action[esection] + 1)) < dTime)
                {
                    action[esection] = (ANIM_GROUP_ACTION)(action[esection] + 1);
                    if (esection == 3 && action[3] == 2)
                    {
                        float fTime = time;
                        pseq->SetOffset(pseq->GetAnimGroup()->GetTime(AGA_ATTACK_SWITCH) - fTime);
                    }
                }
            }
            pGroup = pseq->GetAnimGroup();
            dTime = (float)(pseq->GetOffset() + time);
            if (enextGroup != 0xFF)
            {
                if (pGroup->GetTime(AGA_BOW_STOP) <= dTime)
                    {
                        loopCount[esection] = nextLoops[esection];
                        StartGroup(nextGroup[esection], (ANIM_GROUP_SECTION)((UInt32)-1));
                        nextGroup[esection] = 0xFF;
                        continue;
                    }
            }
            else if (pGroup->GetTime(AGA_BOW_STOP) <= dTime)
                {
                    BlendOut(esection);
                    continue;
                }
            break;
        case 2:
        case 3:
        case 5:
        case 6:
            if (action[esection] < 2)
            {
                pGroup = pseq->GetAnimGroup();
                dTime = (float)(pseq->GetOffset() + time);
                if (pGroup->GetTime((ANIM_GROUP_ACTION)(action[esection] + 1)) < dTime)
                    action[esection] = (ANIM_GROUP_ACTION)(action[esection] + 1);
            }
            pGroup = pseq->GetAnimGroup();
            dTime = (float)(pseq->GetOffset() + time);
            if (enextGroup != 0xFF)
            {
                if (pGroup->GetTime(AGA_ATTACK_SWITCH) <= dTime)
                    {
                        loopCount[esection] = nextLoops[esection];
                        StartGroup(nextGroup[esection], (ANIM_GROUP_SECTION)((UInt32)-1));
                        nextGroup[esection] = 0xFF;
                        continue;
                    }
            }
            else if (pGroup->GetTime(AGA_ATTACK_SWITCH) <= dTime)
                {
                    BlendOut(esection);
                    continue;
                }
            break;
        case 0:
        case 1:
            if (pseq->GetCycleType() == NiTimeController::LOOP)
            {
                while (action[esection] < 1)
                {
                    pGroup = pseq->GetAnimGroup();
                    dTime = (float)(pseq->GetOffset() + time);
                    if (!(pGroup->GetTime((ANIM_GROUP_ACTION)action[esection]) < dTime))
                        break;
                    switch (action[esection])
                    {
                    case 0:
                    case 1:
                        action[esection] = AGA_STOP;
                    }
                }
                pGroup = pseq->GetAnimGroup();
                dTime = (float)(pseq->GetOffset() + time);
                if (enextGroup != 0xFF)
                {
                    if (pGroup->GetTime(AGA_STOP) <= dTime)
                        {
                            loopCount[esection] = nextLoops[esection];
                            StartGroup(nextGroup[esection], (ANIM_GROUP_SECTION)((UInt32)-1));
                            nextGroup[esection] = 0xFF;
                            continue;
                        }
                }
                else if (pGroup->GetTime(AGA_STOP) <= dTime && loopCount[esection])
                {
                    action[esection] = AGA_START;
                    float fLength = -(pseq->GetEndKeyTime() - pseq->GetBeginKeyTime());
                    float fnewPhase = pseq->GetOffset() - pseq->GetBeginKeyTime();
                    fnewPhase = fLength + fnewPhase;
                    pseq->SetOffset(fnewPhase + pseq->GetBeginKeyTime());
                    if (loopCount[esection] != (UInt32)-1)
                        loopCount[esection]--;
                }
                else
                {
                    pGroup = pseq->GetAnimGroup();
                    dTime = (float)(pseq->GetOffset() + time);
                    if (pGroup->GetTime(AGA_STOP) <= dTime)
                        {
                            BlendOut(esection);
                            continue;
                        }
                }
            }
            else
            {
                if (!action[esection])
                {
                    pGroup = pseq->GetAnimGroup();
                    dTime = (float)(pseq->GetOffset() + time);
                    if (pGroup->GetTime(AGA_START) < dTime)
                        action[esection] = AGA_STOP;
                }
                pGroup = pseq->GetAnimGroup();
                dTime = (float)(pseq->GetOffset() + time);
                if (enextGroup != 0xFF)
                {
                    if (pGroup->GetTime(AGA_STOP) <= dTime)
                        {
                            loopCount[esection] = nextLoops[esection];
                            StartGroup(nextGroup[esection], (ANIM_GROUP_SECTION)((UInt32)-1));
                            nextGroup[esection] = 0xFF;
                            continue;
                        }
                }
                else if (pGroup->GetTime(AGA_STOP) <= dTime)
                    {
                        BlendOut(esection);
                        continue;
                    }
            }
            break;
        }
    }

    // Movement of the accumulation root.
    if (pAccumRoot)
    {
        Actor* pactor = 0;
        if (ownerObject && ownerObject->IsActor())
        {
            pactor = (Actor*)ownerObject;
            if (pactor->GetHorse() && pactor->GetSitSleepState() >= SIT_SLEEP_WANT_TO_SIT && pactor->GetSitSleepState() <= SIT_SLEEP_WANT_TO_STAND)
                ZeroGlobalTransform();
        }
        NiPoint3 lastPos = AccumRootTranslate;
        NiAVObject* pChild = pAccumRoot->GetAt(0);
        float flastZ = pChild->GetLocalTransform().m_Translate.z;
        NiPoint3 posFakeDelta = NiPoint3::ZERO;
        bool bfakeDelta = false;
        if (pactor->IsMoving() && !pactor->IsOverEncumbered())
        {
            UInt16 smoveMode = pactor->GetCurrentAIProcess()->GetMoveMode();
            if (pCurrentSequence[0] && (smoveMode & 0xF))
            {
                UInt32 uiType = 0;
                // Unsigned as in retail: other groups move by root motion unless the player is blending in.
                if ((UInt32)(pCurrentSequence[0]->GetAnimGroup()->GetType() - 0x28) <= 1
                    || ((pCurrentSequence[0]->GetState() == NiControllerSequence::EASEIN
                        || pCurrentSequence[0]->GetState() == NiControllerSequence::TRANSDEST) && pactor == (Actor*)pPlayer))
                {
                    bfakeDelta = true;
                    if (smoveMode & 0x200)
                    {
                        if (smoveMode & 1)
                            uiType = 7;
                        else if (smoveMode & 2)
                            uiType = 8;
                        else if (smoveMode & 4)
                            uiType = 9;
                        else if (smoveMode & 8)
                            uiType = 0xA;
                    }
                    else if (smoveMode & 0xFF00)
                    {
                        if (smoveMode & 1)
                            uiType = 3;
                        else if (smoveMode & 2)
                            uiType = 4;
                        else if (smoveMode & 4)
                            uiType = 5;
                        else if (smoveMode & 8)
                            uiType = 6;
                    }
                    if (uiType == pCurrentSequence[0]->GetAnimGroup()->GetType())
                    {
                        float fDelta = appTimer.GetSeconds();
                        NiPoint3 kDelta = pCurrentSequence[0]->GetAnimGroup()->GetDeltaPerSecond() * fDelta;
                        NiPoint3 kScaled = kDelta * fAnimationMult.uValue.f;
                        posFakeDelta = kScaled * m_fMoveSpeed;
                    }
                    else
                    {
                        UInt16 sanimGroup = pactor->GetAnimGroup((ANIM_GROUP_ENUM)uiType, 0, false);
                        AnimSequenceBase* panimSeq;
                        BSAnimGroupSequence* pGroupSeq;
                        if (TESAnimGroup::GetType(sanimGroup) && ((AnimSequenceMap*)pAnimSequenceMap)->GetAt(sanimGroup, panimSeq)
                            && (pGroupSeq = panimSeq->GetSequenceToPlay(-1)) != 0)
                        {
                            float fTime = appTimer.GetSeconds();
                            const NiPoint3& kRate = pGroupSeq->GetAnimGroup()->GetDeltaPerSecond();
                            NiPoint3 kDelta(fTime * kRate.x, fTime * kRate.y, fTime * kRate.z);
                            NiPoint3 kScaled(fAnimationMult.uValue.f * kDelta.x, fAnimationMult.uValue.f * kDelta.y, fAnimationMult.uValue.f * kDelta.z);
                            posFakeDelta = kScaled * m_fMoveSpeed;
                        }
                    }
                }
            }
        }
        float fTime = time;
        if (pAccumRoot)
            pAccumRoot->SetTranslate(AccumRootTranslate);
        ((BSBipNode*)pAnimRoot)->UpdateBipOnly(fTime, pAccumRoot);
        if (pAccumRoot)
        {
            Animation_GetTranslate(pAccumRoot, &AccumRootTranslate);
            pAccumRoot->SetTranslate(NiPoint3::ZERO);
        }
        if (bfakeDelta)
            movementDelta = posFakeDelta;
        else
            movementDelta = AccumRootTranslate - lastPos;
        float fScale = ownerObject->GetScale();
        movementDelta *= fScale;
        movementDelta.z = pAccumRoot->GetAt(0)->GetLocalTransform().m_Translate.z - flastZ;
    }

    // Sounds of the times passed by the sections that kept playing.
    if (!(pAnimRoot->m_uFlags & 1))
    {
        for (SInt32 i = 0; i < 5; i++)
        {
            if (Animation_IsFrozen(cSkipUpdate, i))
                continue;
            BSAnimGroupSequence* pseq = GetCurrentSequence((ANIM_GROUP_SECTION)i);
            if (!pseq || ppreSeq[i] != pseq)
                continue;
            if (pseq->GetState() != NiControllerSequence::ANIMATING && pseq->GetState() != NiControllerSequence::EASEIN
                && pseq->GetState() != NiControllerSequence::TRANSDEST)
                continue;
            NiAVObject** apBones = (NiAVObject**)&pSoundPriorityBone[0];
            if (apBones[i])
            {
                BSAnimGroupSequence* phighestSeq = 0;
                SInt32 ucBest = (UInt8)0;
                BSAnimGroupSequence** ppSeq = pCurrentSequence;
                for (SInt32 k = 5; k; k--, ppSeq++)
                {
                    if (*ppSeq && apBones[i] && apBones[i]->GetName())
                    {
                        UInt8 cpriority = (*ppSeq)->GetPriority(apBones[i]->GetName());
                        if (cpriority > ucBest)
                        {
                            phighestSeq = *ppSeq;
                            ucBest = cpriority;
                        }
                    }
                }
                if (!phighestSeq || phighestSeq != pseq)
                    continue;
            }
            float fScaled = pseq->GetScaledTime(time);
            float fInvalid = -FLT_MAX;
            if (fInvalid != fScaled && flastScaledTime[i] != fInvalid && flastScaledTime[i] != fScaled)
                pseq->GetAnimGroup()->PlaySounds(ownerObject, flastScaledTime[i], fScaled, pseq);
        }
    }

    // A playing idle whose sequence finished is done.
    AnimIdle* pIdle = pAnimIdle;
    if (pIdle && pIdle->eFlags == AnimIdle::ANIM_IDLE_PLAYING
        && (!pIdle->GetSequence() || pIdle->GetSequence()->GetState() == NiControllerSequence::INACTIVE))
    {
        pIdle->eFlags = AnimIdle::ANIM_IDLE_DONE_PLAYING;
        if (pIdle->GetActor() && pIdle->GetActor()->GetAnimAction() == ANIM_ACTION_WAIT_FOR_SPECIAL_IDLE)
            pIdle->GetActor()->SetAnimAction((ANIMATION_ACTION)((UInt32)-1), 0);
        if (pIdle->GetType() == AnimIdle::PLAY_TYPE_AUTO || pIdle->GetType() == AnimIdle::PLAY_TYPE_AUTO_EXCLUSIVE)
            SpecialIdleFree(1, 0);
    }
    cSkipUpdate = 0xFF;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00472C40 XB1.2.1 0x8219F9B0 PC1.2 0x00472B30 PC1.1 0x0046B9B0 PC1.0 0x0046BA40 XB1.0 ?.
void AnimIdle::SaveGame(float afTime, Animation* apAnimation)
{
    pSaveLoadGame->SaveGameData(&eFlags, 4);
    pSaveLoadGame->SaveGameData(&eType, 4);
    pSaveLoadGame->SaveGameData(&eSection, 4);
    bool bhasSequence = false;
    if (pSeq)
        bhasSequence = true;
    pSaveLoadGame->SaveGameData(&bhasSequence, 1);
    if (bhasSequence)
    {
        SInt8 ucIndex = -1;
        TESAnimGroup* group = pKFModel->GetAnimGroup();
        NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned short, AnimSequenceBase*>* map = (NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned short, AnimSequenceBase*>*)apAnimation->GetAnimSequenceMap();
        AnimSequenceBase* panimSeq;
        if (map->GetAt(group->GetType(), panimSeq))
            { BSAnimGroupSequence* sequence = pSeq; ucIndex = panimSeq->GetSequenceIndex(sequence); }
        pSaveLoadGame->SaveGameData(&ucIndex, 1);
        pSeq->SaveGame(afTime);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00472D10 XB1.2.1 0x8219FE38 PC1.2 0x00472C00 PC1.1 0x0046BB40 PC1.0 0x0046BBD0 XB1.0 ?.
void AnimIdle::SaveAnimIdle(Actor* apActor, AnimIdle* apAnimIdle, Animation* apAnimation, float afTime)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    SAVE_BLOCK_BEGIN_LOG();
#else
    SAVE_BLOCK_BEGIN();
#endif
    UInt32 iformID = 0;
    if (apAnimIdle && apAnimIdle->GetIdleForm())
        iformID = ((TESForm*)apAnimIdle->GetIdleForm())->GetFormID();
    pSaveLoadGame->SaveNumericID(&iformID, 4);
    if (iformID)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        UInt32 result = 0xD;
        if (apAnimIdle->GetSequence()) result = apAnimIdle->GetSequence()->GetSaveSize() + 0xE;
#else
        UInt16 result = 0xD;
        if (apAnimIdle->GetSequence()) result = (UInt16)(apAnimIdle->GetSequence()->GetSaveSize() + 0xE);
#endif
        UInt32 iblockHeader = result;
        pSaveLoadGame->SaveGameData(&iblockHeader, 2);
        apAnimIdle->SaveGame(afTime, apAnimation);
    }
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0xF72, 0xF60, 0xF60), "..\\TES Shared\\Animation.cpp");
}

// Removes the sequence of a loaded animation from the controller manager and the group map, then frees the state.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00472ED0 XB1.2.1 0x821A05D0 PC1.2 0x00472DC0 PC1.1 0x0046BD00 PC1.0 0x0046BD90 XB1.0 ?.
void Animation::AnimIdleFree(AnimIdle*& apAnimIdle)
{
    typedef NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned short, AnimSequenceBase*> SequenceMap;
    AnimSequenceBase* panimSeq = 0;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    UInt16 sanimGroup = 0xFF;
#else
    UInt32 sanimGroup = 0xFF;
#endif
    KFModel* pkfModel = apAnimIdle->GetKFModel();
    NiPointer<NiControllerSequence> pfadeSeq;
    if (pkfModel && pkfModel->GetAnimGroup())
    {
        sanimGroup = ((TESAnimGroup*)pkfModel->GetAnimGroup())->GetAnimGroupType();
        ((SequenceMap*)this->pAnimSequenceMap)->GetAt((UInt16)sanimGroup, panimSeq);
        if (panimSeq && (NiControllerSequence*)panimSeq->GetSequenceToPlay(-1) != (NiControllerSequence*)(BSAnimGroupSequence*)apAnimIdle->GetSequence())
            panimSeq = 0;
    }
    if (!panimSeq)
        pfadeSeq = (NiControllerSequence*)(BSAnimGroupSequence*)apAnimIdle->GetSequence();
    if (panimSeq)
        this->spManager->RemoveSequence(panimSeq->GetSequenceToPlay(-1));
    else if (pfadeSeq)
        this->spManager->RemoveSequence(pfadeSeq);
    if (apAnimIdle)
        delete apAnimIdle;
    apAnimIdle = 0;
    if (panimSeq)
    {
        ((SequenceMap*)this->pAnimSequenceMap)->RemoveAt((UInt16)sanimGroup);
        panimSeq->SetSequence(0);
        delete panimSeq;
        panimSeq = 0;
    }
    if (!pfadeSeq && !panimSeq)
        ((SequenceMap*)this->pAnimSequenceMap)->RemoveAt((UInt16)sanimGroup);
}

// Loads a saved idle animation. The trailing block overrun check is not reproduced.
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "TESShared/GlobalFunc.h"

extern ANIM_GROUP_INFO animGroupInfo[43];

// GLOBAL PC1.2.1 0x00B33C28 XB1.2.1 ? PC1.2 0x00B33C28 PC1.1 0x00AEE5D4 PC1.0 0x00AD7B8C XB1.0 ?. Name src: OR PDB
UInt32 Animation::iAnimationsCloned;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00475020 XB1.2.1 0x8219FFD0 PC1.2 0x00474F30 PC1.1 0x0046E510 PC1.0 0x0046E5B0 XB1.0 ?.
AnimIdle* AnimIdle::LoadAnimIdle(Actor* apActor, Animation* apAnimation, float afTime)
{
    AnimIdle* panimIdle = NULL;
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0xF7E, 0xF6C, 0xF6C), "..\\TES Shared\\Animation.cpp");
    UInt32 iformID;
    bool bforcedToZero = pSaveLoadGame->LoadNumericID(&iformID, 4);
    if (iformID || bforcedToZero)
    {
        UInt16 isize;
        pSaveLoadGame->LoadGameData(&isize, 2);
        TESIdleForm* pidle = iformID ? dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(iformID)) : NULL;
        if (pidle)
        {
            panimIdle = new AnimIdle(pidle, AGS_SPECIAL_IDLE, AnimIdle::PLAY_TYPE_QUEUE, apActor, true);
            panimIdle->LoadGame(afTime, apAnimation);
        }
        else
        {
            Warning("Could not find IdleForm %08X when loading actor %s", iformID, apActor->GetFormEditorID());
            pSaveLoadGame->AdvanceBuffer(isize);
        }
    }
    LOAD_BLOCK_END_NORETURN(OBLIVION_SRC_LINE(0xF99, 0xF87, 0xF87), "..\\TES Shared\\Animation.cpp");
    return panimIdle;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00473BF0 XB1.2.1 0x821A1BB0 PC1.2 0x00473AE0 PC1.1 0x0046C9A0 PC1.0 0x0046CA40 XB1.0 ?.
UInt16 Animation::GetAnimationSaveSize(TESObjectREFR* apRef, Animation* apAnimation)
{
    UInt16 result = 2;
    if (apAnimation && !apRef->IsDead(false))
        result += apAnimation->GetSaveSize(apRef);
    return result;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00473C40 XB1.2.1 0x821A1C20 PC1.2 0x00473B30 PC1.1 0x0046C9E0 PC1.0 0x0046CA80 XB1.0 ?.
void Animation::SaveAnimation(TESObjectREFR* apRef, Animation* apAnimation)
{
    UInt16 isize = 0;
    if (apAnimation && !apRef->IsDead(false))
        isize = apAnimation->GetSaveSize(apRef);
    pSaveLoadGame->SaveGameData(&isize, 2);
    if (apAnimation && !apRef->IsDead(false))
        apAnimation->SaveGame(apRef);
}

// This instantiation releases the old value and stores through SetValue when the key already exists.
// Name & locals src: OR PDB. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00470820 XB1.2.1 0x821A2000 PC1.2 0x00470710 PC1.1 0x00469FF0 PC1.0 0x0046A080 XB1.0 ?.
template <> void NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned short, AnimSequenceBase*>::SetAt(unsigned short key, AnimSequenceBase* val)
{
    const UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<unsigned short, AnimSequenceBase*>* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            ClearValue(pkItem);
            SetValue(pkItem, key, val);
            return;
        }
        pkItem = pkItem->m_pkNext;
    }
    pkItem = NewItem();
    SetValue(pkItem, key, val);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    ++m_uiCount;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00470780 XB1.2.1 0x821A1CE8 PC1.2 0x00470670 PC1.1 0x00469ED0 PC1.0 0x00469FB0 XB1.0 ?.
void Animation::LoadAnimation(TESObjectREFR* apRef, Animation* apAnimation)
{
    UInt16 isize;
    pSaveLoadGame->LoadGameData(&isize, 2);
    if (isize)
        pSaveLoadGame->QueueAnimationLoad(apRef, isize);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
MagicLight* MagicCaster::GetMagicLight()
{
    return pLight;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void ModelLoader::ReleaseKFFile(const char* apKFFileName)
{
    ReleaseKF(apKFFileName, true);
}
