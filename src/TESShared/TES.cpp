// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TES.cpp).
#include <assert.h>
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCharacterListener.h"
#include "BSShared/BSCloningProcess.h"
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
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/DebugShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SkyShaderProperty.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/NiObjectGarbage.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionTraversals.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionUtils.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX92DBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElementsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#ifdef VIBLIVION
#include "BSShared/BSParentVelocityModifier.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticleMeshes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSwitchNode.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiMeshParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysTurbulenceFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysUpdateCtlr.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#endif
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiStaticDataManager.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkPhysicsSystem.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <io.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Audio/SoundCollisionListener.h"
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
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
#include "Oblivion/Interface/Menus/HUDSubtitleMenu.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#include "Oblivion/Interface/Menus/MainMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SleepWaitMenu.h"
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
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#ifndef XENON
#include <shlobj.h>
#endif
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSClearZNode.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/BSTimer.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/BSSearchPath.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/FileIO/BSFileLoader.h"
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/IOManager.h"
#include "TESShared/IOTaskObjectFromPath.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Sky/Atmosphere.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SleepManager.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "FpsUnlock.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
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
#include "TESShared/TESFile.h"
#ifdef XENON
#include "Oblivion/Misc/XFileCache.h"
#endif
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESObjectACTI.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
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
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSShader/WaterShader.h"
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/NiBSBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/AI/Procedure.h"
#include "Oblivion/AI/SpectatorPackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/LipSynchAnim.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESRace.h"
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Menus/VideoMenu.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Misc/MoviePlayer.h"
#include "TESShared/TESTerrainLODManager.h"
#include "BSShader/BSShaderProperty.h"
#include "TESShared/GlobalFunc.h"
#include "BSHavok/bhkUtilFunctions.h"

// Creates the interior water when it is missing.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TES::UpdateWater()
{
    if (!pInteriorWater) InitializeWater();
}

extern SettingT<INISettingCollection> uGridsToLoad;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
extern SettingT<INISettingCollection> iExteriorPriority;
#endif
// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DAEA0 XB1.2.1 ? PC1.2 0x009DABC0 PC1.1 0x0099E020 PC1.0 0x0099B140 XB1.0 ?.
// DEST PC1.2.1 0x00A17CC0 XB1.2.1 ? PC1.2 0x00A179E0 PC1.1 0x009EFDC0 PC1.0 0x009DE770 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B051CC XB1.2.1 ? PC1.2 0x00B051CC PC1.1 0x00AED3DC PC1.0 0x00AD7384 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bPreemptivelyUnloadCells("bPreemptivelyUnloadCells:General", false);
// INIT PC1.2.1 0x009DAF00 XB1.2.1 ? PC1.2 0x009DAC20 PC1.1 0x0099E040 PC1.0 0x0099B160 XB1.0 ?.
// DEST PC1.2.1 0x00A17CF0 XB1.2.1 ? PC1.2 0x00A17A10 PC1.1 0x009EFDD0 PC1.0 0x009DE780 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B051D4 XB1.2.1 0x82A700FC PC1.2 0x00B051D4 PC1.1 0x00AED460 PC1.0 0x00AD7408 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iInteriorBufferSize("uInterior Cell Buffer:General", (SInt32)0x00000003);
// INIT PC1.2.1 0x009DAF60 XB1.2.1 ? PC1.2 0x009DAC80 PC1.1 0x0099E060 PC1.0 0x0099B180 XB1.0 ?.
// DEST PC1.2.1 0x00A17D20 XB1.2.1 ? PC1.2 0x00A17A40 PC1.1 0x009EFDE0 PC1.0 0x009DE790 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B051DC XB1.2.1 0x82A70104 PC1.2 0x00B051DC PC1.1 0x00AED3B8 PC1.0 0x00AD7360 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iExteriorBufferSize("uExterior Cell Buffer:General", (SInt32)((uGridsToLoad.uValue.u + 2) * uGridsToLoad.uValue.u + 1));
// INIT PC1.2.1 0x009DAFD0 XB1.2.1 ? PC1.2 0x009DACF0 PC1.1 0x0099E090 PC1.0 0x0099B1B0 XB1.0 ?.
// DEST PC1.2.1 0x00A17D50 XB1.2.1 ? PC1.2 0x00A17A70 PC1.1 0x009EFDF0 PC1.0 0x009DE7A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B051E4 XB1.2.1 ? PC1.2 0x00B051E4 PC1.1 0x00AED3B0 PC1.0 0x00AD7358 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sEnvReduceColor("sEnvReduceColor:Weather", "255,255,255,255");
// INIT PC1.2.1 0x009DB030 XB1.2.1 ? PC1.2 0x009DAD50 PC1.1 0x0099E0B0 PC1.0 0x0099B1D0 XB1.0 ?.
// DEST PC1.2.1 0x00A17D80 XB1.2.1 ? PC1.2 0x00A17AA0 PC1.1 0x009EFE00 PC1.0 0x009DE7B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B051EC XB1.2.1 ? PC1.2 0x00B051EC PC1.1 0x00AED370 PC1.0 0x00AD7318 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sLerpCloseColor("sLerpCloseColor:Weather", "255,255,255,255");
// INIT PC1.2.1 0x009DB090 XB1.2.1 ? PC1.2 0x009DADB0 PC1.1 0x0099E0D0 PC1.0 0x0099B1F0 XB1.0 ?.
// DEST PC1.2.1 0x00A17DB0 XB1.2.1 ? PC1.2 0x00A17AD0 PC1.1 0x009EFE10 PC1.0 0x009DE7C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B051F4 XB1.2.1 ? PC1.2 0x00B051F4 PC1.1 0x00AED448 PC1.0 0x00AD73F0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sBumpFadeColor("sBumpFadeColor:Weather", "255,255,255,255");
// INIT PC1.2.1 0x009DB0F0 XB1.2.1 ? PC1.2 0x009DAE10 PC1.1 0x0099E0F0 PC1.0 0x0099B210 XB1.0 ?.
// DEST PC1.2.1 0x00A17DE0 XB1.2.1 ? PC1.2 0x00A17B00 PC1.1 0x009EFE20 PC1.0 0x009DE7D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B051FC XB1.2.1 ? PC1.2 0x00B051FC PC1.1 0x00AED3EC PC1.0 0x00AD7394 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fAlphReduce("fAlphaReduce:Weather", 1.0f);
// INIT PC1.2.1 0x009DB150 XB1.2.1 ? PC1.2 0x009DAE70 PC1.1 0x0099E110 PC1.0 0x0099B230 XB1.0 ?.
// DEST PC1.2.1 0x00A17E10 XB1.2.1 ? PC1.2 0x00A17B30 PC1.1 0x009EFE30 PC1.0 0x009DE7E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05204 XB1.2.1 ? PC1.2 0x00B05204 PC1.1 0x00AED3D4 PC1.0 0x00AD737C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bHavokPick("bHavokPick:HAVOK", false);
// INIT PC1.2.1 0x009DB1B0 XB1.2.1 ? PC1.2 0x009DAED0 PC1.1 0x0099E130 PC1.0 0x0099B250 XB1.0 ?.
// DEST PC1.2.1 0x00A17E40 XB1.2.1 ? PC1.2 0x00A17B60 PC1.1 0x009EFE40 PC1.0 0x009DE7F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0520C XB1.2.1 ? PC1.2 0x00B0520C PC1.1 0x00AED3C4 PC1.0 0x00AD736C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iHavokUpdateType("iUpdateType:HAVOK", 0);
// INIT PC1.2.1 0x009DB210 XB1.2.1 ? PC1.2 0x009DAF30 PC1.1 0x0099E150 PC1.0 0x0099B270 XB1.0 ?.
// DEST PC1.2.1 0x00A17E70 XB1.2.1 ? PC1.2 0x00A17B90 PC1.1 0x009EFE50 PC1.0 0x009DE800 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05214 XB1.2.1 ? PC1.2 0x00B05214 PC1.1 0x00AED46C PC1.0 0x00AD7414 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fHavokMoveLimitMass("fMoveLimitMass:HAVOK", 95.0f);
// INIT PC1.2.1 0x009DB270 XB1.2.1 ? PC1.2 0x009DAF90 PC1.1 0x0099E170 PC1.0 0x0099B290 XB1.0 ?.
// DEST PC1.2.1 0x00A17EA0 XB1.2.1 ? PC1.2 0x00A17BC0 PC1.1 0x009EFE60 PC1.0 0x009DE810 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0521C XB1.2.1 ? PC1.2 0x00B0521C PC1.1 0x00AED414 PC1.0 0x00AD73BC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bAddBipedWhenKeyframed("bAddBipedWhenKeyframed:HAVOK", false);
// INIT PC1.2.1 0x009DB2D0 XB1.2.1 ? PC1.2 0x009DAFF0 PC1.1 0x0099E190 PC1.0 0x0099B2B0 XB1.0 ?.
// DEST PC1.2.1 0x00A17ED0 XB1.2.1 ? PC1.2 0x00A17BF0 PC1.1 0x009EFE70 PC1.0 0x009DE820 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05224 XB1.2.1 ? PC1.2 0x00B05224 PC1.1 0x00AED40C PC1.0 0x00AD73B4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iMaxPicks("iMaxPicks:HAVOK", 40);
// INIT PC1.2.1 0x009DB330 XB1.2.1 ? PC1.2 0x009DB050 PC1.1 0x0099E1B0 PC1.0 0x0099B2D0 XB1.0 ?.
// DEST PC1.2.1 0x00A17F00 XB1.2.1 ? PC1.2 0x00A17C20 PC1.1 0x009EFE80 PC1.0 0x009DE830 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0522C XB1.2.1 ? PC1.2 0x00B0522C PC1.1 0x00AED398 PC1.0 0x00AD7340 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iEntityBatchRemoveRate("iEntityBatchRemoveRate:HAVOK", 100);
// INIT PC1.2.1 0x009DB390 XB1.2.1 ? PC1.2 0x009DB0B0 PC1.1 0x0099E1D0 PC1.0 0x0099B2F0 XB1.0 ?.
// DEST PC1.2.1 0x00A17F30 XB1.2.1 ? PC1.2 0x00A17C50 PC1.1 0x009EFE90 PC1.0 0x009DE840 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05234 XB1.2.1 ? PC1.2 0x00B05234 PC1.1 0x00AED388 PC1.0 0x00AD7330 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fChaseDeltaMult("fChaseDeltaMult:HAVOK", 0.05f);
// INIT PC1.2.1 0x009DB3F0 XB1.2.1 ? PC1.2 0x009DB110 PC1.1 0x0099E1F0 PC1.0 0x0099B310 XB1.0 ?.
// DEST PC1.2.1 0x00A17F60 XB1.2.1 ? PC1.2 0x00A17C80 PC1.1 0x009EFEA0 PC1.0 0x009DE850 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33A38 XB1.2.1 ? PC1.2 0x00B33A38 PC1.1 0x00AED41C PC1.0 0x00AD73C4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDebrisMinExtent("fDebrisMinExtent", 2.0f);
// INIT PC1.2.1 0x009DB420 XB1.2.1 ? PC1.2 0x009DB140 PC1.1 0x0099E210 PC1.0 0x0099B330 XB1.0 ?.
// DEST PC1.2.1 0x00A17F70 XB1.2.1 ? PC1.2 0x00A17C90 PC1.1 0x009EFEB0 PC1.0 0x009DE860 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33A40 XB1.2.1 ? PC1.2 0x00B33A40 PC1.1 0x00AED47C PC1.0 0x00AD7424 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDebrisMaxVelocity("fDebrisMaxVelocity", 25.0f);
// INIT PC1.2.1 0x009DB450 XB1.2.1 ? PC1.2 0x009DB170 PC1.1 0x0099E230 PC1.0 0x0099B350 XB1.0 ?.
// DEST PC1.2.1 0x00A17F80 XB1.2.1 ? PC1.2 0x00A17CA0 PC1.1 0x009EFEC0 PC1.0 0x009DE870 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0523C XB1.2.1 ? PC1.2 0x00B0523C PC1.1 0x00AED3F8 PC1.0 0x00AD73A0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseMultiThreadedTrees("bUseMultiThreadedTrees:BackgroundLoad", true);
// INIT PC1.2.1 0x009DB4B0 XB1.2.1 ? PC1.2 0x009DB1D0 PC1.1 0x0099E250 PC1.0 0x0099B370 XB1.0 ?.
// DEST PC1.2.1 0x00A17FB0 XB1.2.1 ? PC1.2 0x00A17CD0 PC1.1 0x009EFED0 PC1.0 0x009DE880 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05244 XB1.2.1 ? PC1.2 0x00B05244 PC1.1 0x00AED424 PC1.0 0x00AD73CC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TES::bTintMipMaps("bTintMipMaps:General", false);
// INIT PC1.2.1 0x009DB510 XB1.2.1 ? PC1.2 0x009DB230 PC1.1 0x0099E270 PC1.0 0x0099B390 XB1.0 ?.
// DEST PC1.2.1 0x00A17FE0 XB1.2.1 ? PC1.2 0x00A17D00 PC1.1 0x009EFEE0 PC1.0 0x009DE890 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0524C XB1.2.1 ? PC1.2 0x00B0524C PC1.1 0x00AED458 PC1.0 0x00AD7400 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TES::iOMPLevel("iOpenMPLevel:OPENMP", 10);
// INIT PC1.2.1 0x009DB570 XB1.2.1 ? PC1.2 0x009DB290 PC1.1 0x0099E290 PC1.0 0x0099B3B0 XB1.0 ?.
// DEST PC1.2.1 0x00A18010 XB1.2.1 ? PC1.2 0x00A17D30 PC1.1 0x009EFEF0 PC1.0 0x009DE8A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05254 XB1.2.1 ? PC1.2 0x00B05254 PC1.1 0x00AED42C PC1.0 0x00AD73D4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TES::iOMPThreads("iThreads:OPENMP", 3);
// INIT PC1.2.1 0x009DB5D0 XB1.2.1 ? PC1.2 0x009DB2F0 PC1.1 0x0099E2B0 PC1.0 0x0099B3D0 XB1.0 ?.
// DEST PC1.2.1 0x00A18040 XB1.2.1 ? PC1.2 0x00A17D60 PC1.1 0x009EFF00 PC1.0 0x009DE8B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0525C XB1.2.1 ? PC1.2 0x00B0525C PC1.1 0x00AED3CC PC1.0 0x00AD7374 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TES::bSelectivePurgeUnusedOnFastTravel("bSelectivePurgeUnusedOnFastTravel:BackgroundLoad", false);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043F220 XB1.2.1 ? PC1.2 0x0043F4C0 PC1.1 0x0043A680 PC1.0 0x0043A6A0 XB1.0 ?.
void TES::InitVars()
{
    iCurrentGridX = 0x7FFFFFFF;
    iCurrentGridY = 0x7FFFFFFF;
    iCurrentQueuedX = 0x7FFFFFFF;
    iCurrentQueuedY = 0x7FFFFFFF;
    iSaveGridX = 0x7FFFFFFF;
    iSaveGridY = 0x7FFFFFFF;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043F8C0 XB1.2.1 0x8215B010 PC1.2 0x0043FB60 PC1.1 0x0043A7C0 PC1.0 0x0043A7E0 XB1.0 ?.
bool TES::IsCellLoaded(TESObjectCELL* apCell, bool abIgnorebuffered)
{
    if (apCell)
    {
        switch ((SInt8)apCell->GetState())
        {
        case 2:
        case 3:
        case 4:
            if (!abIgnorebuffered)
                return true;
            break;
        case 5:
        case 6:
            return true;
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043F270 XB1.2.1 ? PC1.2 0x0043F510 PC1.1 0x0043B230 PC1.0 0x0043B250 XB1.0 ?.
TESWorldSpace* TES::GetWorldSpace()
{
    return pWorldSpace;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043F2D0 XB1.2.1 ? PC1.2 0x0043F570 PC1.1 0x0043B600 PC1.0 0x0043B620 XB1.0 ?.
void TES::SetAllowUnusedPurge(bool abAllow)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: the flag is set even without a background file loader (1.2 drops the loader).
    if (FileFinder::pFinder && FileFinder::pFinder->GetFileLoader())
#endif
        bAllowUnusedPurge = abAllow;
}

// Entry of the list at 0x8C.
// Type location src: inferred.
// CLASS DeadCountObject. Name src: OR PDB
struct DeadCountObject
{
    TESActorBase* pActorBase; // 00. Name src: OR PDB
    SInt16 scount;          // 04. Name src: OR PDB
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00446A10 XB1.2.1 0x82161840 PC1.2 0x00446CB0 PC1.1 0x004418F0 PC1.0 0x00441970 XB1.0 ?.
NiAVObject* TES::Pick(bhkPickData& arResult)
{
    TESObjectCELL* pCell = pInteriorCell;
    if (!pCell)
    {
        UInt32 uiCenter = uGridsToLoad.uValue.u >> 1;
        pCell = pGridCellA->Get(uiCenter, uiCenter)->pCell;
    }
    if (pCell)
        return pCell->Pick(arResult);
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00441000 XB1.2.1 0x82161D68 PC1.2 0x004412A0 PC1.1 0x0043D780 PC1.0 0x0043D790 XB1.0 ?.
UInt16 TES::GetSaveSize()
{
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    isize += 4;
    isize += DeadCount.ItemsInList() * 6;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x32)
        isize += 4;
    LOG_SAVE_SIZE(isize, OBLIVION_SRC_LINE(0x1591, 0x154C, 0x1538), "..\\TES Shared\\TES.cpp");
    return isize;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004410D0 XB1.2.1 0x82161E60 PC1.2 0x00441370 PC1.1 0x0043D850 PC1.0 0x0043D860 XB1.0 ?.
void TES::SaveGame()
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    SAVE_BLOCK_BEGIN_LOG();
#else
    SAVE_BLOCK_BEGIN();
#endif
    BSSimpleList<DeadCountObject*>* plist = &DeadCount;
    UInt32 icount = plist->ItemsInList();
    pSaveLoadGame->SaveGameData(&icount, 4);
    for (; plist; plist = plist->m_pkNext)
    {
        DeadCountObject* pdeadCount = plist->m_item;
        if (pdeadCount)
        {
            UInt32 iactorBaseID = 0;
            if (pdeadCount->pActorBase)
                iactorBaseID = ((TESForm*)pdeadCount->pActorBase)->GetFormID();
            pSaveLoadGame->SaveNumericID(&iactorBaseID, 4);
            pSaveLoadGame->SaveGameData(&pdeadCount->scount, 2);
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x32)
        pSaveLoadGame->SaveGameData(&fCellAppTime, 4);
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x15F0, 0x15AB, 0x1597), "..\\TES Shared\\TES.cpp");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004416D0 XB1.2.1 ? PC1.2 0x00441970 PC1.1 0x0043DDA0 PC1.0 0x0043DDB0 XB1.0 ?.
void TES::RemoveRunScriptOnceRef(TESObjectREFR* apRef)
{
    if (apRef && pRunScriptOnceRefList)
        pRunScriptOnceRefList->Remove(apRef);
}

// Cell buffer sizes.
// GLOBAL PC1.2.1 0x00B051D4 XB1.2.1 0x82A700FC PC1.2 0x00B051D4 PC1.1 0x00AED460 PC1.0 0x00AD7408 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iInteriorBufferSize;
// GLOBAL PC1.2.1 0x00B051DC XB1.2.1 0x82A70104 PC1.2 0x00B051DC PC1.1 0x00AED3B8 PC1.0 0x00AD7360 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iExteriorBufferSize;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043FD20 XB1.2.1 ? PC1.2 0x0043FFC0 PC1.1 0x0043AA80 PC1.0 0x0043AAA0 XB1.0 ?.
UInt32 TES::GetExteriorBufferSize()
{
    return iExteriorBufferSize.uValue.u;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0043FD30 XB1.2.1 ? PC1.2 0x0043FFD0 PC1.1 0x0043AA90 PC1.0 0x0043AAB0 XB1.0 ?.
UInt32 TES_GetInteriorCellBufferSize()
{
    return iInteriorBufferSize.uValue.u;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043FD40 XB1.2.1 ? PC1.2 0x0043FFE0 PC1.1 0x0043AAA0 PC1.0 0x0043AAC0 XB1.0 ?.
bool TES::IsInteriorBuffered(TESObjectCELL* apCell)
{
    for (int n = 0; n < iInteriorBufferSize.UInt(); n++)
    {
        if (pInteriorBuffer[n] == apCell)
            return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043FEA0 XB1.2.1 ? PC1.2 0x00440140 PC1.1 0x0043ABF0 PC1.0 0x0043AC10 XB1.0 ?.
bool TES::IsExteriorBuffered(TESObjectCELL* apCell)
{
    UInt32 n = iExteriorBufferSize.uValue.u;
    for (UInt32 i = 0; i >= 0 && i < n; i++)
    {
        if (pExteriorBuffer[i] == apCell)
            return true;
    }
    return false;
}

// GLOBAL PC1.2.1 0x00B06A2C XB1.2.1 0x82A704CC PC1.2 0x00B06A2C PC1.1 0x00AEF1F0 PC1.0 0x00AD84C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> uGridsToLoad;
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043F900 XB1.2.1 0x8215B588 PC1.2 0x0043FBA0 PC1.1 0x0043A810 PC1.0 0x0043A830 XB1.0 ?.
GridCell* TES::FindFirstGridCellWithWater()
{
    GridCell* ppFound = 0;
    UInt32 uiCenter = uGridsToLoad.uValue.u >> 1;
    SInt32 istepcount = 0;
    while (istepcount < uiCenter)
    {
        if (istepcount == 0)
        {
            GridCell* pcheck = pGridCellA->Get(uiCenter, uiCenter);
            if (pcheck && pcheck->pCell && pcheck->pCell->HasWater())
                ppFound = pcheck;
        }
        else
        {
            UInt32 itop = uiCenter + istepcount;
            UInt32 ibottom = uiCenter - istepcount;
            for (UInt32 x = ibottom; x <= itop; x++)
            {
                GridCell* pcheck = pGridCellA->Get(x, itop);
                if (pcheck && pcheck->pCell && pcheck->pCell->HasWater())
                {
                    ppFound = pcheck;
                    break;
                }
                pcheck = pGridCellA->Get(x, ibottom);
                if (pcheck && pcheck->pCell && pcheck->pCell->HasWater())
                {
                    ppFound = pcheck;
                    break;
                }
            }
            if (ppFound)
                break;
            for (UInt32 y = ibottom + 1; y < itop; y++)
            {
                GridCell* pcheck = pGridCellA->Get(ibottom, y);
                if (pcheck && pcheck->pCell && pcheck->pCell->HasWater())
                {
                    ppFound = pcheck;
                    break;
                }
                pcheck = pGridCellA->Get(itop, y);
                if (pcheck && pcheck->pCell && pcheck->pCell->HasWater())
                {
                    ppFound = pcheck;
                    break;
                }
            }
        }
        if (ppFound)
            break;
        istepcount++;
    }
    return ppFound;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043FA40 XB1.2.1 0x8215B768 PC1.2 0x0043FCE0 PC1.1 0x0043BBD0 PC1.0 0x0043BBF0 XB1.0 ?.
TESObjectCELL* TES::GetGridCellCell(SInt32 aiCellX, SInt32 aiCellY)
{
    SInt32 igridX = (uGridsToLoad.uValue.u >> 1) - iCurrentGridX + aiCellX;
    SInt32 igridY = (uGridsToLoad.uValue.u >> 1) - iCurrentGridY + aiCellY;
    TESObjectCELL* pcell = 0;
    if ((UInt32)igridX < uGridsToLoad.uValue.u && (UInt32)igridY < uGridsToLoad.uValue.u && igridX >= 0 && igridY >= 0)
    {
        pcell = pGridCellA->Get(igridX, igridY)->pCell;
        if (pcell)
            return pcell;
    }
    if (GetWorldSpace())
        pcell = pDataHandler->GetCellFromCellCoord(aiCellX, aiCellY, pWorldSpace, 0);
    return pcell;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043FAB0 XB1.2.1 0x8215B7F8 PC1.2 0x0043FD50 PC1.1 0x0043A960 PC1.0 0x0043A980 XB1.0 ?.
GridCell* TES::GetGridCellForCell(TESObjectCELL* apCell)
{
    GridCell* pgridcell = 0;
    if (apCell && !apCell->GetInterior())
    {
        SInt32 igridX = apCell->GetDataX();
        SInt32 igridY = apCell->GetDataY();
        SInt32 ix = (uGridsToLoad.uValue.u >> 1) - iCurrentGridX + igridX;
        SInt32 iy = (uGridsToLoad.uValue.u >> 1) - iCurrentGridY + igridY;
        if ((UInt32)ix < uGridsToLoad.uValue.u && (UInt32)iy < uGridsToLoad.uValue.u && ix >= 0 && iy >= 0)
        {
            pgridcell = pGridCellA->Get(ix, iy);
            if (pgridcell && pgridcell->pCell != apCell)
                pgridcell = 0;
        }
    }
    return pgridcell;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043FCD0 XB1.2.1 ? PC1.2 0x0043FF70 PC1.1 - PC1.0 - XB1.0 ?.
void TES::UpdateCellLOD()
{
    for (UInt32 x = 0; x < uGridsToLoad.UInt(); ++x)
    {
        for (UInt32 y = 0; y < uGridsToLoad.UInt(); ++y)
        {
            GridCell* pgridcell = pGridCellA->Get(x, y);
            if (pgridcell)
            {
                TESObjectLAND* pland = pgridcell->pCell->GetLand();
                if (pland)
                    pland->InitLandscapeLODTexturing();
            }
        }
    }
}

// Moves a cell to the front of the exterior cell buffer, unloading the cell that falls off the end.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043FED0 XB1.2.1 0x8215E9C8 PC1.2 0x00440170 PC1.1 0x0043AC20 PC1.0 0x0043AC40 XB1.0 ?.
void TES::AddToExteriorBuffer(TESObjectCELL* apCell)
{
    bool bvisible = apCell->GetAttached() || apCell->GetState() == 5;
    UInt32 uiLast = uGridsToLoad.uValue.u * uGridsToLoad.uValue.u;
    if (!pExteriorBuffer[uiLast - 1])
        bvisible = true;
    TESObjectCELL* pmoveCell = apCell;
    UInt32 n = (!bvisible && uiLast < iExteriorBufferSize.uValue.u) ? uiLast : 0;
    for (; n >= 0 && n < iExteriorBufferSize.uValue.u; n++)
    {
        TESObjectCELL* ptempCell = pExteriorBuffer[n];
        pExteriorBuffer[n] = pmoveCell;
        if (ptempCell == apCell)
            return;
        pmoveCell = ptempCell;
    }
    if (!pmoveCell)
        return;
    if (pmoveCell->Get3D())
        pmoveCell->Get3D();
    for (n = 0; n >= 0 && n < iExteriorBufferSize.uValue.u; n++)
    {
        if (pExteriorBuffer[n] == pmoveCell)
            break;
    }
    pDataHandler->UnloadCell(pmoveCell);
    bUpdateGridString = true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool KeepBufferedCell(TESObjectCELL* cell)
{
    if (!cell) return false;
    switch ((SInt8)cell->GetState())
    {
    case 2: case 3: case 4: return false;
    case 5: case 6: return true;
    default: return false;
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0043FFF0 XB1.2.1 0x8215EAE8 PC1.2 0x00440290 PC1.1 0x0043AD40 PC1.0 0x0043AD60 XB1.0 ?.
UInt32 TES::FreeExteriorBuffer(bool abBufferedonly, TESWorldSpace* apWorldSpace)
{
    UInt32 uiCount = 0;
    for (int i = 0; i < iExteriorBufferSize.UInt(); ++i)
    {
        if (pExteriorBuffer[i])
        {
            if (abBufferedonly && KeepBufferedCell(pExteriorBuffer[i]))
                continue;
            if (!pExteriorBuffer[i]->GetRefListLocked())
            {
                if (!apWorldSpace || pExteriorBuffer[i]->GetWorldSpace() == apWorldSpace)
                {
                    pDataHandler->UnloadCell(pExteriorBuffer[i]);
                    pExteriorBuffer[i] = 0;
                    uiCount++;
                }
            }
        }
    }
    return uiCount;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00440270 XB1.2.1 ? PC1.2 0x00440510 PC1.1 0x0043AFB0 PC1.0 0x0043AFD0 XB1.0 ?.
void TES::CheckForExteriorWater()
{
    bool bfoundWater = false;
    for (UInt32 x = 0; x < uGridsToLoad.UInt(); x++)
    {
        for (UInt32 y = 0; y < uGridsToLoad.UInt(); y++)
        {
            TESObjectCELL* pgridcell = pGridCellA->Get(x, y)->pCell;
            if (pgridcell)
            {
                if (pgridcell->HasWater())
                {
                    bfoundWater = true;
                    break;
                }
            }
        }
    }
    if (bfoundWater)
    {
        if (!TESWaterSystem::GetWaterEnabled())
            pWaterSystem->EnableWaterSystem();
    }
    else if (TESWaterSystem::GetWaterEnabled())
        pWaterSystem->DisableWaterSystem(true);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043FB40 XB1.2.1 ? PC1.2 0x0043FDE0 PC1.1 0x0043A9F0 PC1.0 0x0043AA10 XB1.0 ?.
void TES::UpdateGridLights()
{
    for (int x = 0; x < uGridsToLoad.UInt(); x++)
    {
        for (int y = 0; y < uGridsToLoad.UInt(); y++)
        {
            TESObjectCELL* pCell = pGridCellA->Get(x, y)->pCell;
            if (pCell && pCell->cCellState == 6)
                pCell->AttachLights(true);
        }
    }
    (BSShaderManager::GetShadowSceneNode(0))->UpdateLighting(true, true);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004415C0 XB1.2.1 ? PC1.2 0x00441860 PC1.1 0x0043B4F0 PC1.0 0x0043B510 XB1.0 ?.
void TES::ClearPersistentRef3DInLoadedCells()
{
    UInt32 i;
    for (i = 0; i >= 0 && i < iExteriorBufferSize.uValue.u; i++)
    {
        TESObjectCELL* pcell = GetExteriorBufferCellByIndex(i);
        if (pcell)
            pcell->ClearPersistentRef3D();
    }
    for (i = 0; i >= 0 && i < iInteriorBufferSize.uValue.u; i++)
    {
        TESObjectCELL* pcell = GetInteriorBufferCellByIndex(i);
        if (pcell)
            pcell->ClearPersistentRef3D();
    }
}

// Particle effect models preloaded into the cache.
// GLOBAL PC1.2.1 0x00B37150 XB1.2.1 ? PC1.2 0x00B37150 PC1.1 0x00AF615C PC1.0 0x00ADD2E4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleStone;
// GLOBAL PC1.2.1 0x00B37158 XB1.2.1 ? PC1.2 0x00B37158 PC1.1 0x00AF6078 PC1.0 0x00ADD200 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleCloth;
// GLOBAL PC1.2.1 0x00B37160 XB1.2.1 ? PC1.2 0x00B37160 PC1.1 0x00AF6604 PC1.0 0x00ADD78C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleDirt;
// GLOBAL PC1.2.1 0x00B37168 XB1.2.1 ? PC1.2 0x00B37168 PC1.1 0x00AF6368 PC1.0 0x00ADD4F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleGlass;
// GLOBAL PC1.2.1 0x00B37170 XB1.2.1 ? PC1.2 0x00B37170 PC1.1 0x00AF64B0 PC1.0 0x00ADD638 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleGrass;
// GLOBAL PC1.2.1 0x00B37178 XB1.2.1 ? PC1.2 0x00B37178 PC1.1 0x00AF60FC PC1.0 0x00ADD284 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleMetal;
// GLOBAL PC1.2.1 0x00B37180 XB1.2.1 ? PC1.2 0x00B37180 PC1.1 0x00AF6488 PC1.0 0x00ADD610 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleOrganic;
// GLOBAL PC1.2.1 0x00B37188 XB1.2.1 ? PC1.2 0x00B37188 PC1.1 0x00AF65B0 PC1.0 0x00ADD738 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleSkin;
// GLOBAL PC1.2.1 0x00B37190 XB1.2.1 ? PC1.2 0x00B37190 PC1.1 0x00AF61F0 PC1.0 0x00ADD378 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleWater;
// GLOBAL PC1.2.1 0x00B37198 XB1.2.1 ? PC1.2 0x00B37198 PC1.1 0x00AF6684 PC1.0 0x00ADD80C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleWood;
// GLOBAL PC1.2.1 0x00B371A0 XB1.2.1 ? PC1.2 0x00B371A0 PC1.1 0x00AF6058 PC1.0 0x00ADD1E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleChain;
// GLOBAL PC1.2.1 0x00B371A8 XB1.2.1 ? PC1.2 0x00B371A8 PC1.1 0x00AF6288 PC1.0 0x00ADD410 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHitParticleSnow;
// GLOBAL PC1.2.1 0x00B371B8 XB1.2.1 ? PC1.2 0x00B371B8 PC1.1 0x00AF656C PC1.0 0x00ADD6F4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sBloodParticleExtra1;
// GLOBAL PC1.2.1 0x00B371C0 XB1.2.1 ? PC1.2 0x00B371C0 PC1.1 0x00AF6244 PC1.0 0x00ADD3CC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sBloodParticleExtra2;
extern SettingT<GameSettingCollection> sSplashParticles;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void PreloadTemporaryParticle(TES* apTES, const char* apPath)
{
    if (*apPath)
        apTES->AddTemporaryParticleObjectToCache(pModelLoader->LoadFile(apPath, false, NiBSLODNode::LOD_MULT_NONE, 1));
}

// Default blood textures.
// GLOBAL PC1.2.1 0x00B371C8 XB1.2.1 0x82A72194 PC1.2 0x00B371C8 PC1.1 0x00AF6120 PC1.0 0x00ADD2A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sBloodTextureDefault;
// GLOBAL PC1.2.1 0x00B371D0 XB1.2.1 ? PC1.2 0x00B371D0 PC1.1 0x00AF669C PC1.0 0x00ADD824 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sBloodTextureExtra1;
// GLOBAL PC1.2.1 0x00B371D8 XB1.2.1 ? PC1.2 0x00B371D8 PC1.1 0x00AF6418 PC1.0 0x00ADD5A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sBloodTextureExtra2;
extern UInt32 iFlameNodeFormID[21];
extern Model* pFlameNodeModel[21];

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void PreloadTemporaryParticleFile(const char* apPath)
{
    if (*apPath)
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.2 change: the particle files are queued through the IO manager.
        pModelLoader->PrecacheModelFlagged(apPath, true, 0xA);
#else
        NiPointer<QueuedModel> spFile = pModelLoader->QueueModel(apPath, IO_TASK_PRIORITY_VERY_LOW, 0, NiBSLODNode::LOD_MULT_NONE, 0, true, 1);
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00443550 XB1.2.1 0x82162A70 PC1.2 0x004437F0 PC1.1 0x0043EF50 PC1.0 0x0043EF60 XB1.0 ?.
void TES::PreloadTemporaryParticleEffects()
{
    char texname[MAX_PATH];
    PreloadTemporaryParticleFile(sHitParticleStone.String());
    PreloadTemporaryParticleFile(sHitParticleCloth.String());
    PreloadTemporaryParticleFile(sHitParticleDirt.String());
    PreloadTemporaryParticleFile(sHitParticleGlass.String());
    PreloadTemporaryParticleFile(sHitParticleGrass.String());
    PreloadTemporaryParticleFile(sHitParticleMetal.String());
    PreloadTemporaryParticleFile(sHitParticleOrganic.String());
    PreloadTemporaryParticleFile(sHitParticleSkin.String());
    PreloadTemporaryParticleFile(sHitParticleWater.String());
    PreloadTemporaryParticleFile(sHitParticleWood.String());
    PreloadTemporaryParticleFile(sHitParticleChain.String());
    PreloadTemporaryParticleFile(sHitParticleSnow.String());
    PreloadTemporaryParticleFile(sBloodParticleDefault.uValue.str);
    PreloadTemporaryParticleFile(sBloodParticleExtra1.String());
    PreloadTemporaryParticleFile(sBloodParticleExtra2.String());
    PreloadTemporaryParticleFile(sSplashParticles.String());
    if (*sBloodTextureDefault.uValue.str)
    {
        sprintf(texname, "%s\\%s\\%s", "Data", "Textures", sBloodTextureDefault.uValue.str);
        BloodDecalPreload1 = CreateTextureImage(texname, 0, 0);
    }
    if (*sBloodTextureExtra1.uValue.str)
    {
        sprintf(texname, "%s\\%s\\%s", "Data", "Textures", sBloodTextureExtra1.uValue.str);
        BloodDecalPreload2 = CreateTextureImage(texname, 0, 0);
    }
    if (*sBloodTextureExtra2.uValue.str)
    {
        sprintf(texname, "%s\\%s\\%s", "Data", "Textures", sBloodTextureExtra2.uValue.str);
        BloodDecalPreload3 = CreateTextureImage(texname, 0, 0);
    }
    for (SInt32 i = 0; i < 21; i++)
    {
        TESObjectSTAT* pflame = (TESObjectSTAT*)TESForm::GetFormByNumericID(iFlameNodeFormID[i]);
        if (pflame && pflame->cModel.Length())
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            pModelLoader->PrecacheModelFlagged(pflame->GetModel(), true, 0xA);
#else
            NiPointer<QueuedModel> spFile = pModelLoader->QueueModel(pflame->GetModel(), IO_TASK_PRIORITY_VERY_LOW, 0, NiBSLODNode::LOD_MULT_NONE, 0, true, 1);
#endif
        pFlameNodeModel[i] = 0;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00444A10 XB1.2.1 0x821634A8 PC1.2 0x00444CB0 PC1.1 0x00441160 PC1.0 0x004411F0 XB1.0 ?.
void TES::SetupTemporaryParticleCache()
{
    // GLOBAL PC1.2.1 0x00B33A68 XB1.2.1 ? PC1.2 0x00B33A68 PC1.1 0x00AED729 PC1.0 0x00AD76A9 XB1.0 ?. Name src: OR PDB
    static bool bdoOnce;
    if (bdoOnce)
        return;
    bdoOnce = true;
    PreloadTemporaryParticle(this, sHitParticleStone.String());
    PreloadTemporaryParticle(this, sHitParticleCloth.String());
    PreloadTemporaryParticle(this, sHitParticleDirt.String());
    PreloadTemporaryParticle(this, sHitParticleGlass.String());
    PreloadTemporaryParticle(this, sHitParticleGrass.String());
    PreloadTemporaryParticle(this, sHitParticleMetal.String());
    PreloadTemporaryParticle(this, sHitParticleOrganic.String());
    PreloadTemporaryParticle(this, sHitParticleSkin.String());
    PreloadTemporaryParticle(this, sHitParticleWater.String());
    PreloadTemporaryParticle(this, sHitParticleWood.String());
    PreloadTemporaryParticle(this, sHitParticleChain.String());
    PreloadTemporaryParticle(this, sHitParticleSnow.String());
    PreloadTemporaryParticle(this, sBloodParticleDefault.uValue.str);
    PreloadTemporaryParticle(this, sBloodParticleExtra1.String());
    PreloadTemporaryParticle(this, sBloodParticleExtra2.String());
    PreloadTemporaryParticle(this, sSplashParticles.String());
}

// Fade time of the reload fader.
// INIT PC1.2.1 0x009DB630 XB1.2.1 ? PC1.2 0x009DB350 PC1.1 0x0099E2D0 PC1.0 0x0099B3F0 XB1.0 ?.
// DEST PC1.2.1 0x00A18070 XB1.2.1 ? PC1.2 0x00A17D90 PC1.1 0x009EFF10 PC1.0 0x009DE8C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33A48 XB1.2.1 ? PC1.2 0x00B33A48 PC1.1 0x00AED434 PC1.0 0x00AD73DC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFadeToBlackFadeSeconds("fFadeToBlackFadeSeconds", 0.3f);

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00444C70 XB1.2.1 0x8215B078 PC1.2 0x00444F10 PC1.1 0x0043FA20 PC1.0 0x0043FA90 XB1.0 ?.
void TES::ReloadGridCells(const NiPoint3* apPos, bool abFullreload)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 keep it as a 32-bit flag.
    static BOOL bReloading;
#else
    // GLOBAL PC1.2.1 0x00B33A69 XB1.2.1 ? PC1.2 0x00B33A69 PC1.1 0x00AED704 PC1.0 0x00AD7684 XB1.0 ?. Name src: OR PDB
    static bool bReloading;
#endif
    if (!pDataHandler || pInteriorCell || bReloading)
        return;
    bReloading = true;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (FileFinder::pFinder && FileFinder::pFinder->GetFileLoader())
        FileFinder::pFinder->GetFileLoader()->SetRequestsEnabled(true);
#endif
    if (abFullreload)
    {
        pGridCellA->DetachAll();
        pGridDistantA->DetachAll();
        GridCellArray::SetRecreateCanopyShadowMaskTexture(true);
        g_spCanopyShadowMaskTexture = 0;
        pGridCellA->SetCenter(iCurrentGridX, iCurrentGridY);
        this->pGridDistantA->SetCenter(iCurrentGridX, iCurrentGridY);
        FreeExteriorBuffer(0, 0);
        CleanUpUnusedTextures(false);
        InitModelsToLoad((MODEL_COUNT_TYPE)false);
        GridArrayLoad();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pModelLoader->LoadQueuedPriority(iExteriorPriority.uValue.u, false);
#else
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_LOW);
#endif
        NiPoint3 kGrassPos;
        kGrassPos.x = apPos->x;
        kGrassPos.y = apPos->y;
        kGrassPos.z = 0.0f;
        GetLandHeight(*((NiPoint3*)apPos), kGrassPos.z);
        TallGrassShaderProperty::bUseBackgroundLoading = false;
        TESTerrainLODManager::UpdateGrass(kGrassPos, NiPoint3::UNIT_Y, 1.0f);
        TallGrassShaderProperty::bUseBackgroundLoading = true;
        if (!bRunningCellTests && !bRunningCellTests2)
            pFaderManager->CreateFader(FADER_TO_BLACK, *fFadeToBlackFadeSeconds.GetFloatPtr());
        CreateFurnitureList();
        g_processManager.PlaceActorsinBedsOrChairs();
        g_processManager.AnimateDeadActors();
        g_processManager.PutActorsonHorsesIfRiding();
    }
    else
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.0/1.1 update the LOD terrain before recentring the grids.
        pWorldSpace->GetTerrainLODManager();
        TESTerrainLODManager::UpdateLODTerrain(pPlayer->GetLocationOnReference(), true);
#endif
        pGridCellA->SetCenter(iCurrentGridX, iCurrentGridY);
        pGridDistantA->SetCenter(iCurrentGridX, iCurrentGridY);
        InitModelsToLoad((MODEL_COUNT_TYPE)true);
        GridArrayLoad();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        pWorldSpace->GetTerrainLODManager();
        TESTerrainLODManager::UpdateLODTerrain(pPlayer->GetLocationOnReference(), true);
#endif
    }
    RunScripts();
    pObjLandRoot->Update(0.0f, false);
    CleanUpUnusedTextures(false);
    pDataHandler->CloseAllTES();
    bReloading = false;
}

bool SetLODTreeCulled(bool abEnable);
// Set once the first cell transition has finished.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TES::HideInteriorWater()
{
    if (pInteriorWater)
        pInteriorWater->Hide();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004455E0 XB1.2.1 0x8215D7F8 PC1.2 0x00445880 PC1.1 0x004402E0 PC1.0 0x00440370 XB1.0 ?.
void TES::LoadInterior(TESObjectCELL* apNewInterior, const NiPoint3* apPos)
{
    ShadowSceneNode::bEnableSSNCrit = true;
    if (!bRunningCellTests && !bRunningCellTests2)
        appMain->RenderMenuBackground();
#ifdef XENON // leaving the exterior frees its cells and textures up front
    if (TESObjectCELL::ExteriorWorld()->bEnabled)
    {
        FreeExteriorBuffer(true, 0);
        CleanUpUnusedTextures(false);
        appMain->CleanUpMemory(true);
    }
#endif
    g_bHDRPassSelect = true;
    BSShaderManager::GetAccumulator()->ClearRenderPasses();
    TESObjectCELL::ExteriorWorld()->bEnabled = false;
    TESObjectCELL::ExteriorWorld()->SetVisualDebugger(false);
    TESObjectCELL* poldint = pInteriorCell;
    if (poldint == apNewInterior)
    {
        UpdateCurrentGridCell(apPos, false);
#ifndef VIBLIVION
        ShadowSceneNode::bEnableSSNCrit = false;
#endif
        return;
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (FileFinder::pFinder && FileFinder::pFinder->GetFileLoader())
        FileFinder::pFinder->GetFileLoader()->SetRequestsEnabled(true);
    // 1.0/1.1 keep the land textures.
    if (bPreemptivelyUnloadCells.uValue.b && !poldint)
    {
        if (FreeExteriorBuffer(true, 0))
            CleanUpUnusedTextures(false);
    }
#else
    if (bPreemptivelyUnloadCells.uValue.b && !poldint)
    {
        bool btexfreed = TESLandTexture::AttemptFreeAllLandTextures();
        if (FreeExteriorBuffer(true, 0) || btexfreed)
            CleanUpUnusedTextures(false);
    }
#endif
    appMain->ClearMemoryPassesRun();
    if (apNewInterior && !pSaveLoadGame->GetLoading() && !MoviePlayer::GetPlayingSequence())
        appMain->Swap();
    (BSShaderManager::GetShadowSceneNode(0))->RemoveAllLights();
    bool wasInterior = false;
    if (poldint)
    {
        wasInterior = true;
        poldint->Detach();
        SetDeviceThreadMode(3);
        BSShaderManager::ClearAllShaderPassStages();
        SetDeviceThreadMode(2);
        (BSShaderManager::GetShadowSceneNode(0))->AddShadowLight(pPlayer->Get3D(false));
    }
    if (!IsInteriorBuffered(apNewInterior))
    {
        TESObjectCELL* pint = pInteriorBuffer[iInteriorBufferSize.uValue.u - 1];
        if (pint)
            RemoveCellFromInteriorBuffer(pint);
    }
    pInteriorCell = apNewInterior;
    if (apNewInterior)
    {
        if (iSaveGridX == 0x7FFFFFFF && !wasInterior)
        {
            iSaveGridX = iCurrentGridX;
            iSaveGridY = iCurrentGridY;
            CullGridCells(true, 0);
        }
        iCurrentGridX = FastFloatToInt(apPos->x) >> 12;
        iCurrentGridY = FastFloatToInt(apPos->y) >> 12;
        apNewInterior->LoadAllTempData();
        bool bloadingSaveGame = pSaveLoadGame->GetLoading();
        bhkWorld* pw = apNewInterior->GetInterior() ? (bhkWorld*)apNewInterior->GetExtra()->GetBHKWorld()
                                                        : TESObjectCELL::ExteriorWorld();
        if (pw)
            ((bhkWorld*)pw)->StartBatchingAdds();
        UInt32 uiCount = apNewInterior->GetRefList()->ItemsInList();
        if (uiCount && !apNewInterior->GetLoaded())
            ShowLoadingMenu(true, 0, 0);
        apNewInterior->AttachToWorld(pObjRoot);
        TESPathGrid* pGrid = apNewInterior->GetPathGrid();
        if (pGrid)
            pGrid->LoadGrid();
        apNewInterior->AttachModels(true);
        if (pModelLoader->IsFileQueuedForCell(apNewInterior))
            ShowLoadingMenu(true, 0, 0);
        SetAtmosphere(apNewInterior);
        if (!bloadingSaveGame)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            pModelLoader->LoadQueuedPriority(10, false);
#else
            pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_HIGH);
#endif
        if (pw)
            ((bhkWorld*)pw)->StopBatchingAdds(false);
        if (!bRunningCellTests && !bRunningCellTests2)
        {
            if (!bloadingSaveGame)
            {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                LoadingMenu::WaitForBar();
#endif
                pFaderManager->CreateFader(FADER_TO_BLACK, fFadeToBlackFadeSeconds.uValue.f);
                g_processManager.HandleInvalidPositions();
                CreateFurnitureList();
                g_processManager.PlaceActorsinBedsOrChairs();
                g_processManager.AnimateDeadActors();
                g_processManager.PutActorsonHorsesIfRiding();
            }
        }
        else if (!bloadingSaveGame)
        {
            g_processManager.HandleInvalidPositions();
            CreateFurnitureList();
            g_processManager.PlaceActorsinBedsOrChairs();
            g_processManager.AnimateDeadActors();
            g_processManager.PutActorsonHorsesIfRiding();
        }
        CleanUpUnusedTextures(false);
        pDataHandler->CloseAllTES();
        NiNode* pRoot = apNewInterior->Load3D();
        pRoot->UpdateProperties();
        pRoot->UpdateEffects();
        if (!pRoot->m_kChildren.m_usESize)
            pRoot->Update(0.0f, false);
        apNewInterior->AttachLights(true);
        if (apNewInterior->HasWater())
        {
            if (pWaterSystem)
                pWaterSystem->EnableWaterSystem();
            pInteriorWater->UpdateFromCell(apNewInterior);
            MoveInteriorWater();
        }
        else
        {
            HideInteriorWater();
            if (pWaterSystem)
                pWaterSystem->DisableWaterSystem(true);
        }
        AddToInteriorBuffer(apNewInterior);
    }
    if (!wasInterior)
    {
        BSShaderAccumulator* pPool = BSShaderManager::GetAccumulator();
        if (pPool)
            pPool->ClearAllQueries();
        SetDeviceThreadMode(3);
        TallGrassShaderProperty::ClearStaticMaps();
        SetLODTreeCulled(true);
        SetDeviceThreadMode(2);
        pGridCellA->ClearCanopyShadowMaskTexture();
    }
    if (CellTestRunning())
    {
#ifdef XENON
        ShowLoadingMenu(false, 0, 0);
#else
        Interface::CloseLoadingMenu();
        HUDSubtitleMenu::Show();
        AudioManager* audio = appMain->GetAudioManager();
        if (audio)
            audio->UnMuteAllLoops();
#endif
    }
    CleanUpUnusedTextures(false);
    HUDReticle::SetEnemyActor(0);
#ifndef VIBLIVION
    ShadowSceneNode::bEnableSSNCrit = 0;
#endif
}

// Leaves the current interior (if any) for the exterior at a position: unloads or demotes the interior, re-centres
// the grid (or loads it around the position), rebuilds the exterior, restarts the weather sounds and finishes the
// loading screen.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00445A10 XB1.2.1 0x8215DFB8 PC1.2 0x00445CB0 PC1.1 0x00440720 PC1.0 0x004407B0 XB1.0 ?.
void TES::LeaveInterior(NiPoint3* apPos)
{
    ShadowSceneNode::bEnableSSNCrit = true;
    if (!bRunningCellTests && !bRunningCellTests2)
        appMain->RenderMenuBackground();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (FileFinder::pFinder && FileFinder::pFinder->GetFileLoader())
    {
        BSFileLoader* pLoader = FileFinder::pFinder->GetFileLoader();
        pLoader->kLock180.Lock();
        pLoader->bRequestsEnabled = true;
        pLoader->kLock180.Unlock();
    }
#endif
    g_bHDRPassSelect = false;
    BSShaderManager::GetAccumulator()->ClearRenderPasses();
    SetLODTreeCulled(false);
    TESObjectCELL::ExteriorWorld()->bEnabled = true;
    TESObjectCELL* pint = pInteriorCell;
    if (pint)
    {
        pint->Detach();
        HideInteriorWater();
        SetDeviceThreadMode(3);
        (BSShaderManager::GetShadowSceneNode(0))->RemoveAllLights();
        SetDeviceThreadMode(2);
        (BSShaderManager::GetShadowSceneNode(0))->AddShadowLight(pPlayer->Get3D(false));
        if (!IsInteriorBuffered(pint))
            pDataHandler->UnloadCell(pint);
        else
            pint->ChangeProcessLevel(true);
        pInteriorCell = 0;
        if (!pSaveLoadGame->GetSaveGameLoading())
        {
            if (iSaveGridX != 0x7FFFFFFF)
            {
                if (*pExteriorBuffer)
                {
                    iCurrentGridX = iSaveGridX;
                    iCurrentGridY = iSaveGridY;
                    CheckForExteriorWater();
                    CullGridCells(false, apPos);
                }
                else
                {
                    iCurrentGridX = 0x7FFFFFFF;
                    iCurrentGridY = 0x7FFFFFFF;
                    iCurrentQueuedX = 0x7FFFFFFF;
                    iCurrentQueuedY = 0x7FFFFFFF;
                }
                iSaveGridX = 0x7FFFFFFF;
                iSaveGridY = 0x7FFFFFFF;
            }
            else if (!GetLandGeometry(*apPos))
            {
                iCurrentGridX = 0x7FFFFFFF;
                iCurrentGridY = 0x7FFFFFFF;
                iCurrentQueuedX = 0x7FFFFFFF;
                iCurrentQueuedY = 0x7FFFFFFF;
            }
        }
    }
    if (pObjLandRoot)
    {
        if (pObjLandRoot->GetParent())
            pObjLandRoot->GetParent()->m_uFlags &= ~1;
    }
    TESObjectCELL::ExteriorWorld()->SetVisualDebugger(TESObjectCELL::bHavokDebug.uValue.b);
    bool bloadingSaveGame = pSaveLoadGame->GetLoading();
    UpdateCurrentGridCell(apPos, !bloadingSaveGame);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.0/1.1 have no grid array centre.
    NiPoint2 kCenter;
    kCenter.x = (iCurrentGridX + 0.5) * 4096.0;
    kCenter.y = (iCurrentGridY + 0.5) * 4096.0;
    BSShaderManager::kOldGridArrayCenter = kCenter;
    BSShaderManager::kGridArrayCenter = kCenter;
    BSShaderManager::kfGriddArrayLerpStart = BSShaderManager::pTimerFunction ? BSShaderManager::pTimerFunction(0, 0) : 0.0f;
#endif
    CheckForExteriorWater();
    if (pModelLoader->IsFileQueuedForCell(GetGridCellCell(iCurrentGridX, iCurrentGridY)))
        ShowLoadingMenu(true, 0, 0);
    if (!bloadingSaveGame)
    {
        if (TESObjectCELL::ExteriorWorld())
            ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StartBatchingAdds();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.0/1.1 flush at the background exterior priority and leave the land 3D to the queue.
        pModelLoader->LoadQueuedPriority(iExteriorPriority.uValue.u, false);
#else
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_LOW);
        pGridCellA->AttachAllLand3D();
#endif
        if (TESObjectCELL::ExteriorWorld())
            ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StopBatchingAdds(false);
        NiPoint3 kGrassPos;
        kGrassPos.x = apPos->x;
        kGrassPos.y = apPos->y;
        kGrassPos.z = 0.0f;
        GetLandHeight(*apPos, kGrassPos.z);
        TallGrassShaderProperty::bUseBackgroundLoading = false;
        TESTerrainLODManager::UpdateGrass(kGrassPos, NiPoint3::UNIT_Y, 1.0f);
        TallGrassShaderProperty::bUseBackgroundLoading = true;
    }
    if (!bRunningCellTests && !bRunningCellTests2)
    {
        if (!bloadingSaveGame)
        {
            pFaderManager->CreateFader(FADER_TO_BLACK, fFadeToBlackFadeSeconds.uValue.f);
            g_processManager.HandleInvalidPositions();
            CreateFurnitureList();
            g_processManager.PlaceActorsinBedsOrChairs();
            g_processManager.AnimateDeadActors();
            g_processManager.PutActorsonHorsesIfRiding();
        }
    }
    else if (!bloadingSaveGame)
    {
        g_processManager.HandleInvalidPositions();
        CreateFurnitureList();
        g_processManager.PlaceActorsinBedsOrChairs();
        g_processManager.AnimateDeadActors();
        g_processManager.PutActorsonHorsesIfRiding();
    }
    if (pint && !pint->GetFakeExterior())
    {
        pSky->ActivateWeatherSounds(pSky->GetCurrentWeather());
        pSky->ActivateWeatherSounds(pSky->GetLastWeather());
    }
    UpdateGridLights();
    if (pSky->GetMode())
        pSky->SetMode(Sky::SM_FULL);
    pObjRoot->UpdateProperties();
    pObjRoot->UpdateEffects();
    HUDReticle::SetEnemyActor(0);
    if (bRunningCellTests || bRunningCellTests2)
    {
        Interface::CloseLoadingMenu();
        HUDSubtitleMenu::Show();
        if (appMain->GetAudioManager())
            appMain->GetAudioManager()->UnMuteAllLoops();
    }
    CleanUpUnusedTextures(false);
    TESWaterSystem::bForceActiveWaterTypeUpdate = true;
#ifndef VIBLIVION
    ShadowSceneNode::bEnableSSNCrit = false;
#endif
}

// Enters an interior cell (or leaves the interior when apCell is null): unloads or buffers the previous interior,
// loads and attaches the new one with its havok world, path grid, water and 3D, fades in and finishes the loading
// screen.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TES::MoveInteriorWater()
{
    if (tes->pInteriorCell && pInteriorWater)
        pInteriorWater->Move(iCurrentGridX, iCurrentGridY);
}

// Game settings defined in this file.
// INIT PC1.2.1 0x009DB660 XB1.2.1 ? PC1.2 0x009DB380 PC1.1 0x0099E2F0 PC1.0 0x0099B410 XB1.0 ?.
// DEST PC1.2.1 0x00A18080 XB1.2.1 ? PC1.2 0x00A17DA0 PC1.1 0x009EFF20 PC1.0 0x009DE8D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33A50 XB1.2.1 ? PC1.2 0x00B33A50 PC1.1 0x00AED378 PC1.0 0x00AD7320 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed("fCharacterControllerMultipleStepSpeed", 25.0f);

// Drops an actor back to its own process level and off the temporary change list.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0043F240 XB1.2.1 ? PC1.2 0x0043F4E0 PC1.1 0x0043AA50 PC1.0 0x0043AA70 XB1.0 ?.
void TES::PreCloneMove(TESObjectREFR* apRef)
{
    if (apRef->IsActor())
    {
        MobileObject* pMobile = (MobileObject*)apRef;
        pMobile->ChangeProcessLevel();
        g_processManager.RemoveActorFromTempChangeList(pMobile);
    }
}

// FUNCTION PC1.2.1 0x0043F500 XB1.2.1 0x821641A8 PC1.2 F0x0043F7D0 PC1.1 0x0043A480 PC1.0 0x0043A4D0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0043F530 XB1.2.1 0x82163E50 PC1.2 0x0043F7D0 PC1.1 0x0043A4B0 PC1.0 0x0043A500 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043F560 XB1.2.1 0x8215A900 PC1.2 0x0043F800 PC1.1 0x0043A510 PC1.0 0x0043A530 XB1.0 ?.
void TES::InitializeWater()
{
    pWaterSystem = new TESWaterSystem();
    if (!pInteriorWater)
    {
        TESWater* pWater = new TESWater();
        pInteriorWater = pWater;
        pWater->Initialize((float)(uGridsToLoad.uValue.u << 11), "Interior Water Node");
        pInteriorWater->Hide();
    }
    for (UInt32 x = 0; x < uGridsToLoad.UInt(); x++)
    {
        for (UInt32 y = 0; y < uGridsToLoad.UInt(); y++)
        {
            GridCell* pgridcell = pGridCellA->Get(x, y);
            if (!pgridcell->pWater)
            {
                TESWater* pWater = new TESWater();
                pgridcell->pWater = pWater;
                pWater->Initialize(2048.0f, "Water Node");
                pgridcell->pWater->Hide();
            }
        }
    }
    if (TESWaterSystem::bUseWaterShader.uValue.b && BSShaderManager::bImageSpaceEffects && BSShaderManager::eShaderLevel >= 2)
        BSShaderManager::PrepareObject((NiAVObject*)TESWaterSystem::GetWaterRoot(), 0x11, 0, 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043F6E0 XB1.2.1 0x8215AAE0 PC1.2 0x0043F980 PC1.1 0x0043B9C0 PC1.0 0x0043B9E0 XB1.0 ?.
CPP_INLINE void TES::FreeWater()
{
    delete pWaterSystem;
    delete pInteriorWater;
    pInteriorWater = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00440530 XB1.2.1 0x8215FE10 PC1.2 0x004407D0 PC1.1 0x0043B070 PC1.0 0x0043B090 XB1.0 ?.
void TES::ShowLandBorders(bool abShow)
{
    if (bShowLANDborders != abShow)
    {
        bShowLANDborders = abShow;
        if (pDataHandler && !pInteriorCell)
            pGridCellA->ShowLandBorders(abShow);
    }
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043B830 PC1.0 0x0043B850 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043B620 PC1.0 0x0043B640 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043B6B0 PC1.0 0x0043B6D0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043B690 PC1.0 0x0043B6B0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043E3B0 PC1.0 0x0043E3C0 XB1.0 ?.
template class IOTaskObjectFromPath<NiSourceTexture>;
// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x0043E300 PC1.0 F0x0043E310 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043E4A0 PC1.0 0x0043E4B0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00865760 PC1.0 0x0043F580 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043F570 PC1.0 0x0043F5E0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043F590 PC1.0 0x0043F600 XB1.0 ?.
#endif

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043E240 PC1.0 0x0043E250 XB1.0 ?.
void TES::AddToTextureMap(NiTexture* apTexture)
{
    if (apTexture)
    {
        pTextureMapLock->Lock();
        pTextureMap->SetAt(apTexture, apTexture);
        pTextureMapLock->Unlock();
    }
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043E2B0 PC1.0 0x0043E2C0 XB1.0 ?.
void TES::ClearTextureMap()
{
    pTextureMapLock->Lock();
    pTextureMap->RemoveAll();
    pTextureMapLock->Unlock();
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043F470 PC1.0 0x0043F480 XB1.0 ?.
void TES::PreloadTextureEntry(BSFileEntry* apEntry)
{
    NiPointer<NiTexture> spTexture;
    char acPath[0x104];
    if (!FileFinder::pFinder)
        return;
    BSFileLoader* pLoader = FileFinder::pFinder->GetFileLoader();
    if (!pLoader)
        return;
    if (bSelectivePurgeUnusedOnFastTravel.uValue.b && !bAllowUnusedPurge)
    {
        spTexture = spTexturePalette->GetTexture(apEntry, 0);
        if (spTexture && ((NiSourceTexture*)(NiTexture*)spTexture)->m_pcFilename)
            AddToTextureMap(spTexture);
        else
            pLoader->RequestEntry(1, apEntry);
    }
    else if (!spTexturePalette->GetTexture(apEntry, 0))
    {
        pLoader->RequestEntry(1, apEntry);
    }
}
#endif

// Grid rectangle of the loaded cells, grown by a distance.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043F720 XB1.2.1 ? PC1.2 0x0043F9C0 PC1.1 0x0043A6A0 PC1.0 0x0043A6C0 XB1.0 ?.
void TES::GetLoadedAreaRect(struct tagRECT& aOutRect, float afOffsetInside)
{
    SInt32 startingCellX = iCurrentGridX - (uGridsToLoad.uValue.u >> 1);
    SInt32 startingCellY = iCurrentGridY - (uGridsToLoad.uValue.u >> 1);
    SInt32 endingCellX = iCurrentGridX + (uGridsToLoad.uValue.u >> 1);
    SInt32 endingCellY = iCurrentGridY + (uGridsToLoad.uValue.u >> 1);
    aOutRect.left = (SInt32)((float)(startingCellX << 12) + afOffsetInside);
    aOutRect.bottom = (SInt32)((float)(startingCellY << 12) + afOffsetInside);
    aOutRect.right = (SInt32)((float)((endingCellX + 1) << 12) - afOffsetInside);
    aOutRect.top = (SInt32)((float)((endingCellY + 1) << 12) - afOffsetInside);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00442740 XB1.2.1 ? PC1.2 0x004429E0 PC1.1 0x0043C5B0 PC1.0 0x0043C5C0 XB1.0 ?.
void TES::AddToBuffer(TESObjectCELL* apCell)
{
    if (apCell)
    {
        if (apCell->GetInterior())
            AddToInteriorBuffer(apCell);
        else
            AddToExteriorBuffer(apCell);
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00442890 XB1.2.1 0x8215FB68 PC1.2 0x00442B30 PC1.1 0x0043EB20 PC1.0 0x0043EB30 XB1.0 ?.
NiPointer<NiSourceTexture> TES::CreateTextureImage(const char* apfilename, bool abNoFileOK, bool abArchiveOnly)
{
    NiPointer<NiSourceTexture> pimage = 0;
    UInt32 uiLookIn = 0;
    NiSourceTexture* pCached = (NiSourceTexture*)spTexturePalette->GetTexture(apfilename, 0);
    if (pCached)
    {
        pimage = pCached;
        return pimage;
    }
    if (abArchiveOnly)
        uiLookIn = 6;
    FileFinder::FILE_LOCATION eLocation = FileFinder::NOTFOUND;
    if (FileFinder::pFinder)
        eLocation = FileFinder::pFinder->Exist(apfilename, 0, uiLookIn, 0xFFFFFFFF);
    if (eLocation == FileFinder::NOTFOUND && abNoFileOK)
        return 0;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    pimage = IOTaskObjectFromPath<NiSourceTexture>::Execute(apfilename);
#else
    bool bpaused = pIOManager->PauseIfNotInIOManagerThread();
    pimage = NiSourceTexture::Create(apfilename, NiSourceTexture::ms_kDefaultPrefs, true);
    if (bpaused)
        pIOManager->Resume();
#endif
    NiSourceTexture* pTexture = pimage;
    if (pTexture)
        spTexturePalette->SetTexture(apfilename, pTexture);
    else if (!abNoFileOK)
        Warning("TES::CreateTextureImage unable to create image for \"%s\".\r\n", apfilename);
    return pTexture;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004416F0 XB1.2.1 0x82162668 PC1.2 0x00441990 PC1.1 0x0043B590 PC1.0 0x0043B5B0 XB1.0 ?.
void TES::QueueReferencesForAttachedCells()
{
    if (pDataHandler)
    {
        if (GetInterior() && GetInterior()->GetAttached())
            GetInterior()->QueueReferences();
        for (int x = 0; x < uGridsToLoad.UInt(); x++)
        {
            for (int y = 0; y < uGridsToLoad.UInt(); y++)
            {
                GridCell* pgridcell = pGridCellA->Get(x, y);
                TESObjectCELL* pcell = pgridcell->pCell;
                if (pcell && pcell->GetAttached())
                    pcell->QueueReferences();
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00404F20 XB1.2.1 ? PC1.2 0x00404F50 PC1.1 0x00404770 PC1.0 0x00404760 XB1.0 ?.
bool TES::CellTestRunning()
{
    return bRunningCellTests || bRunningCellTests2;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043F7C0 XB1.2.1 0x8215AEB0 PC1.2 0x0043FA60 PC1.1 0x0043BB50 PC1.0 0x0043BB70 XB1.0 ?.
TESObjectCELL* TES::LineIntersectsLoadedCells(const NiPoint3& aStartPt, const NiPoint3& aEndPt, NiPoint3& aOutputIntersectPt, float afOffsetInside)
{
    if (tes->GetInterior())
        return 0;
    struct tagRECT loadedRect;
    TESObjectCELL* pIntersectCell = 0;
    GetLoadedAreaRect(loadedRect, afOffsetInside);
    if (LineVsRect(&loadedRect, (float*)&aStartPt, (NiPoint3*)&aEndPt, &aOutputIntersectPt))
        {
        pIntersectCell = pDataHandler->GetCellFromWorldCoord(aOutputIntersectPt.x, aOutputIntersectPt.y, GetWorldSpace(), 0);
    }
    return pIntersectCell;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043F840 XB1.2.1 0x8215AF70 PC1.2 0x0043FAE0 PC1.1 0x0043A740 PC1.0 0x0043A760 XB1.0 ?.
bool TES::IsCoordInLoadedArea(const NiPoint3& aCoord)
{
    if (GetInterior())
        return true;
    SInt32 icellx = FastFloatToInt(aCoord.x) >> 12;
    SInt32 icelly = FastFloatToInt(aCoord.y) >> 12;
    SInt32 istartingCellX = iCurrentGridX - (uGridsToLoad.uValue.u >> 1);
    SInt32 istartingCellY = iCurrentGridY - (uGridsToLoad.uValue.u >> 1);
    if (icellx < istartingCellX || icellx >= (SInt32)(istartingCellX + uGridsToLoad.uValue.u))
        return false;
    if (icelly < istartingCellY || icelly >= (SInt32)(istartingCellY + uGridsToLoad.uValue.u))
        return false;
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00444740 XB1.2.1 0x8224B458 PC1.2 0x004449E0 PC1.1 0x0043EC90 PC1.0 0x0043ECA0 XB1.0 ?.
void TES::SaveWorld(const char* apFileName)
{
    if (!apFileName)
        return;
    TESObjectCELL* pcell = tes->pInteriorCell;
    bhkWorld* pw;
    if (pcell && pcell->GetInterior())
        pw = (bhkWorld*)pcell->GetExtra()->GetBHKWorld();
    else
        pw = (bhkWorld*)TESObjectCELL::ExteriorWorld();
    if (pw)
    {
        char pfileName[0x104];
        strcpy(pfileName, apFileName);
        strcat(pfileName, ".hkx");
        pw->SaveSnapshot(pfileName);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00440590 XB1.2.1 0x82160598 PC1.2 0x00440830 PC1.1 0x0043CE40 PC1.0 0x0043CE50 XB1.0 ?.
bool TES::GetLandHeight(const NiPoint3& acoord, float& afHeight)
{
    SInt32 icellX = FastFloatToInt(acoord.x);
    SInt32 icellY = FastFloatToInt(acoord.y);
    if (!(icellX % 4096) && acoord.x < icellX)
        icellX += -1;
    if (!(icellY % 4096) && acoord.y < icellY)
        icellY += -1;
    afHeight = -2048.0f;
    icellX >>= 12;
    icellY >>= 12;
    if (!pLastTestCell || pLastTestCell->GetDataX() != icellX || pLastTestCell->GetDataY() != icellY)
        pLastTestCell = GetGridCellCell(icellX, icellY);
    if (!pLastTestCell)
        return false;
    switch ((SInt8)pLastTestCell->GetState())
    {
    case TESObjectCELL::CS_LOADING:
        break;
    case TESObjectCELL::CS_LOADED:
        break;
    case TESObjectCELL::CS_DETACHING:
        break;
    case TESObjectCELL::CS_ATTACHING:
        break;
    case TESObjectCELL::CS_ATTACHED:
        break;
    default:
        return false;
    }
    return pLastTestCell->GetLand()->GetLandHeight(acoord, afHeight);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004406A0 XB1.2.1 0x82160720 PC1.2 0x00440940 PC1.1 0x0043CF50 PC1.0 0x0043CF60 XB1.0 ?.
bool TES::GetLandNormal(const NiPoint3& aCoord, NiPoint3& aNormal, NiPoint3& aFaceNormal)
{
    SInt32 icellX = FastFloatToInt(aCoord.x);
    SInt32 icellY = FastFloatToInt(aCoord.y);
    if (!(icellX % 4096) && aCoord.x < icellX)
        icellX += -1;
    if (!(icellY % 4096) && aCoord.y < icellY)
        icellY += -1;
    aNormal = NiPoint3::ZERO;
    aNormal.z = 1.0f;
    icellX >>= 12;
    icellY >>= 12;
    if (!pLastTestCell || pLastTestCell->GetDataX() != icellX || pLastTestCell->GetDataY() != icellY)
        pLastTestCell = GetGridCellCell(icellX, icellY);
    if (pLastTestCell)
        return pLastTestCell->GetLand()->GetLandNormal(aCoord, aNormal, aFaceNormal);
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004407A0 XB1.2.1 0x821608B8 PC1.2 0x00440A40 PC1.1 0x0043D050 PC1.0 0x0043D060 XB1.0 ?.
bool TES::GetLandColor(const NiPoint3& acoord, NiColorA& acolor)
{
    SInt32 icellX = FastFloatToInt(acoord.x);
    SInt32 icellY = FastFloatToInt(acoord.y);
    if (!(icellX % 4096) && acoord.x < icellX)
        icellX += -1;
    if (!(icellY % 4096) && acoord.y < icellY)
        icellY += -1;
    icellX >>= 12;
    icellY >>= 12;
    if (!pLastTestCell || pLastTestCell->GetDataX() != icellX || pLastTestCell->GetDataY() != icellY)
        pLastTestCell = GetGridCellCell(icellX, icellY);
    if (!pLastTestCell)
        return false;
    return pLastTestCell->GetLand()->GetLandColor(acoord, acolor);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00440880 XB1.2.1 0x82160A18 PC1.2 0x00440B20 PC1.1 0x0043D130 PC1.0 0x0043D140 XB1.0 ?.
NiGeometry* TES::GetLandGeometry(const NiPoint3& acoord)
{
    SInt32 icellX = FastFloatToInt(acoord.x);
    SInt32 icellY = FastFloatToInt(acoord.y);
    if (!(icellX % 4096) && acoord.x < icellX)
        icellX += -1;
    if (!(icellY % 4096) && acoord.y < icellY)
        icellY += -1;
    icellX >>= 12;
    icellY >>= 12;
    if (!pLastTestCell || pLastTestCell->GetDataX() != icellX || pLastTestCell->GetDataY() != icellY)
        pLastTestCell = GetGridCellCell(icellX, icellY);
    if (pLastTestCell && !pLastTestCell->GetInterior() && (pLastTestCell->GetLoaded() || pLastTestCell->GetAttached()))
        return pLastTestCell->GetLand()->GetGeometry(acoord);
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00440970 XB1.2.1 0x82160C30 PC1.2 0x00440C10 PC1.1 0x0043D220 PC1.0 0x0043D230 XB1.0 ?.
TESLandTexture* TES::GetLandTexture(const NiPoint3& aCoord)
{
    // GLOBAL PC1.2.1 0x00B05198 XB1.2.1 ? PC1.2 0x00B05198 PC1.1 0x00AC6E70 PC1.0 0x00AB1878 XB1.0 ? `TES::GetLandTexture'::`2'::ilastshiftedx. Name src: OR PDB
    static SInt32 ilastshiftedx = 0x7FFFFFFF;
    // GLOBAL PC1.2.1 0x00B05194 XB1.2.1 ? PC1.2 0x00B05194 PC1.1 0x00AC6E6C PC1.0 0x00AB1874 XB1.0 ? `TES::GetLandTexture'::`2'::ilastshiftedy. Name src: OR PDB
    static SInt32 ilastshiftedy = 0x7FFFFFFF;
    // GLOBAL PC1.2.1 0x00B33A5C XB1.2.1 ? PC1.2 0x00B33A5C PC1.1 0x00AED490 PC1.0 0x00AD7438 XB1.0 ? `TES::GetLandTexture'::`2'::plasttex. Name src: OR PDB
    static TESLandTexture* plasttex;
    TESLandTexture* prettex = 0;
    SInt32 ix = FastFloatToInt(aCoord.x);
    SInt32 iy = FastFloatToInt(aCoord.y);
    if (!(ix % 4096) && aCoord.x < ix)
        ix += -1;
    if (!(iy % 4096) && aCoord.y < iy)
        iy += -1;
    SInt32 ishiftedx = ix - ix % 128;
    SInt32 ishiftedy = iy - iy % 128;
    if (ishiftedx == ilastshiftedx)
        prettex = plasttex;
    else
    {
        SInt32 icellX = ix >> 12;
        SInt32 icellY = iy >> 12;
        if (!pLastTestCell || pLastTestCell->GetDataX() != icellX || pLastTestCell->GetDataY() != icellY)
            pLastTestCell = GetGridCellCell(icellX, icellY);

        if (pLastTestCell && !pLastTestCell->GetInterior())
        {
            TESObjectLAND* pland = pLastTestCell->GetLand();
            prettex = pland->GetMainTexture(aCoord);
            if (prettex)
            {
                plasttex = prettex;
                ilastshiftedx = ishiftedx;
                ilastshiftedy = ishiftedy;
            }
        }
    }
    return prettex;
}

// GLOBAL PC1.2.1 0x00B33A30 XB1.2.1 0x82AF1240 PC1.2 0x00B33A30 PC1.1 0x00AED360 PC1.0 0x00AD7308 XB1.0 ?. Name src: OR PDB
float fCellAppTime;
#ifdef VIBLIVION
// Keep fCellAppTime below 16,384 s (float32 ULP <= 0.98 ms) by rebasing into [512, 4608) s (ULP <= 0.49 ms, while
// staying > 300 s so LoadControllerManager's 300 s particle pre-warm window never clips at 0) and accumulating
// sub-ULP high-FPS frame deltas in double.
static const float kCellAppTimeRebaseThreshold = 16384.0f;
static const float kCellAppTimeRebaseBase = 512.0f;
static const float kCellAppTimeRebasePeriod = 4096.0f;
static double s_dCellAppTimeRemainder = 0.0;
static float s_fPrevCellAppTime = 0.0f;
static float s_fPreRevertCellAppTime = 0.0f;

static inline bool IsShiftableCellTimestamp(float afVal)
{
    return _finite(afVal) && afVal != -NI_INFINITY && afVal != NI_INFINITY;
}

static inline float NormalizeCellAppTimeValue(float afTime)
{
    if (!_finite(afTime) || afTime < 0.0f)
        return kCellAppTimeRebaseBase;
    if (afTime >= kCellAppTimeRebaseThreshold)
    {
        float fMod = fmodf(afTime, kCellAppTimeRebasePeriod);
        if (!_finite(fMod) || fMod < 0.0f)
            fMod = 0.0f;
        return kCellAppTimeRebaseBase + fMod;
    }
    return afTime;
}

float BSNormalizeRebasedAppTime(float afTime)
{
    return NormalizeCellAppTimeValue(afTime);
}

namespace
{
    struct NiTimeControllerRebase : NiTimeController
    {
        static void Shift(NiTimeController* apCtlr, double adShift)
        {
            float& rfStart = apCtlr->*(&NiTimeControllerRebase::m_fStartTime);
            float& rfLast = apCtlr->*(&NiTimeControllerRebase::m_fLastTime);
            float& rfWeighted = apCtlr->*(&NiTimeControllerRebase::m_fWeightedLastTime);
            if (IsShiftableCellTimestamp(rfStart))
                rfStart = (float)((double)rfStart + adShift);
            if (IsShiftableCellTimestamp(rfLast))
                rfLast = (float)((double)rfLast + adShift);
            if (IsShiftableCellTimestamp(rfWeighted) && fabs((double)rfWeighted) >= 4096.0)
            {
                float fLo = apCtlr->GetBeginKeyTime();
                float fHi = apCtlr->GetEndKeyTime();
                if (IsShiftableCellTimestamp(fLo) && IsShiftableCellTimestamp(fHi) && fHi > fLo)
                {
                    double dSpan = (double)fHi - (double)fLo;
                    NiTimeController::CycleType eCycle = apCtlr->GetCycleType();
                    double dWrap = (eCycle == NiTimeController::LOOP) ? dSpan :
                        ((eCycle == NiTimeController::REVERSE) ? (2.0 * dSpan) : 0.0);
                    if (dWrap > 0.0)
                    {
                        double dCycles = floor((double)rfWeighted / dWrap);
                        rfWeighted = (float)((double)rfWeighted - dCycles * dWrap);
                    }
                }
            }
        }

        // NiPSysUpdateCtlr steps NiParticleSystem in its unbounded CLAMP m_fScaledTime (m_fWeightedLastTime + m_fPhase)
        // domain rather than raw fCellAppTime. Rebase that scaled timeline and return the matching particle delta.
        static bool RebasePSysUpdateCtlr(NiTimeController* apChain, double& ardPSysShift)
        {
            for (NiTimeController* pkCtlr = apChain; pkCtlr; pkCtlr = pkCtlr->GetNext())
            {
                if (!NiIsKindOf(NiPSysUpdateCtlr, pkCtlr))
                    continue;
                ardPSysShift = 0.0;
                float& rfWeighted = pkCtlr->*(&NiTimeControllerRebase::m_fWeightedLastTime);
                float& rfScaled = pkCtlr->*(&NiTimeControllerRebase::m_fScaledTime);
                if (IsShiftableCellTimestamp(rfWeighted) &&
                    (rfWeighted < 0.0f || rfWeighted >= kCellAppTimeRebaseThreshold))
                {
                    float fMod = fmodf(rfWeighted, kCellAppTimeRebasePeriod);
                    if (!_finite(fMod) || fMod < 0.0f)
                        fMod = 0.0f;
                    double dNewWeighted = (double)kCellAppTimeRebaseBase + (double)fMod;
                    ardPSysShift = dNewWeighted - (double)rfWeighted;
                    rfWeighted = (float)dNewWeighted;
                    if (IsShiftableCellTimestamp(rfScaled))
                        rfScaled = (float)((double)rfScaled + ardPSysShift);
                }
                return true;
            }
            return false;
        }
    };

    struct NiControllerSequenceRebase : NiControllerSequence
    {
        static void Shift(NiControllerSequence* apSeq, float afOldTime, float afNewTime, double adShift)
        {
            if (!apSeq || apSeq->GetState() == NiControllerSequence::INACTIVE)
                return;
            float& rfStart = apSeq->*(&NiControllerSequenceRebase::m_fStartTime);
            float& rfEnd = apSeq->*(&NiControllerSequenceRebase::m_fEndTime);
            float& rfOffset = apSeq->*(&NiControllerSequenceRebase::m_fOffset);
            float& rfLast = apSeq->*(&NiControllerSequenceRebase::m_fLastTime);
            float& rfWeighted = apSeq->*(&NiControllerSequenceRebase::m_fWeightedLastTime);
            NiControllerSequence* pkPartner = apSeq->*(&NiControllerSequenceRebase::m_pkPartnerSequence);
            if (IsShiftableCellTimestamp(rfStart))
            {
                rfStart = (float)((double)rfStart + adShift);
                if (IsShiftableCellTimestamp(rfEnd))
                    rfEnd = (float)((double)rfEnd + adShift);
            }
            if (IsShiftableCellTimestamp(rfOffset))
            {
                double dRel = (double)rfOffset + (double)afOldTime;
                double dSpan = (double)apSeq->GetEndKeyTime() - (double)apSeq->GetBeginKeyTime();
                float fFreq = apSeq->GetFrequency();
                if (apSeq->GetCycleType() == NiTimeController::LOOP && !pkPartner && fFreq > 0.0f && dSpan > 0.0)
                {
                    double dPeriod = dSpan / (double)fFreq;
                    double dMinKeep = 300.0;
                    if (2.0 * dPeriod > dMinKeep)
                        dMinKeep = 2.0 * dPeriod;
                    if (dPeriod > 0.0 && dRel > dMinKeep + dPeriod)
                    {
                        double dCycles = floor((dRel - dMinKeep) / dPeriod);
                        dRel -= dCycles * dPeriod;
                        if (IsShiftableCellTimestamp(rfLast))
                            rfLast = (float)((double)rfLast - dCycles * dPeriod);
                        if (IsShiftableCellTimestamp(rfWeighted))
                            rfWeighted = (float)((double)rfWeighted - dCycles * dSpan);
                    }
                }
                rfOffset = (float)(dRel - (double)afNewTime);
            }
        }
    };

    struct NiPSysAirFieldRebase : NiPSysAirFieldModifier
    {
        static void Shift(NiPSysAirFieldModifier* apMod, double adShift)
        {
            float& rfLast = apMod->*(&NiPSysAirFieldRebase::m_fLastUpdateTime);
            if (IsShiftableCellTimestamp(rfLast))
                rfLast = (float)((double)rfLast + adShift);
        }
    };

    struct NiPSysTurbulenceRebase : NiPSysTurbulenceFieldModifier
    {
        static void Shift(NiPSysTurbulenceFieldModifier* apMod, double adShift)
        {
            float& rfLast = apMod->*(&NiPSysTurbulenceRebase::m_fLastUpdateTime);
            if (IsShiftableCellTimestamp(rfLast))
                rfLast = (float)((double)rfLast + adShift);
        }
    };

    struct NiParticleSystemRebase : NiParticleSystem
    {
        static void Shift(NiParticleSystem* apPSys, double adShift)
        {
            float& rfLast = apPSys->*(&NiParticleSystemRebase::m_fLastTime);
            if (IsShiftableCellTimestamp(rfLast))
                rfLast = (float)((double)rfLast + adShift);
            NiPSysData* pkData = NiDynamicCast(NiPSysData, apPSys->GetModelData());
            if (pkData)
            {
                NiParticleInfo* pkInfo = pkData->GetParticleInfo();
                unsigned short usCount = pkData->GetNumParticles();
                if (pkInfo)
                {
                    for (unsigned short i = 0; i < usCount; i++)
                    {
                        if (IsShiftableCellTimestamp(pkInfo[i].m_fLastUpdate))
                            pkInfo[i].m_fLastUpdate = (float)((double)pkInfo[i].m_fLastUpdate + adShift);
                    }
                }
            }
            NiPSysModifierList& rkMods = apPSys->*(&NiParticleSystemRebase::m_kModifierList);
            NiTListIterator kIter = rkMods.GetHeadPos();
            while (kIter)
            {
                NiPSysModifier* pkMod = rkMods.GetNext(kIter);
                if (!pkMod)
                    continue;
                if (NiIsKindOf(BSParentVelocityModifier, pkMod))
                {
                    BSParentVelocityModifier* pkVel = (BSParentVelocityModifier*)pkMod;
                    if (IsShiftableCellTimestamp(pkVel->fTimeLast))
                        pkVel->fTimeLast = (float)((double)pkVel->fTimeLast + adShift);
                }
                else if (NiIsKindOf(NiPSysAirFieldModifier, pkMod))
                {
                    NiPSysAirFieldRebase::Shift((NiPSysAirFieldModifier*)pkMod, adShift);
                }
                else if (NiIsKindOf(NiPSysTurbulenceFieldModifier, pkMod))
                {
                    NiPSysTurbulenceRebase::Shift((NiPSysTurbulenceFieldModifier*)pkMod, adShift);
                }
            }
        }
    };

    struct NiMeshParticleSystemRebase : NiMeshParticleSystem
    {
        static void Shift(NiMeshParticleSystem* apPSys, double adShift)
        {
            float& rfTime = apPSys->*(&NiMeshParticleSystemRebase::m_fTime);
            if (IsShiftableCellTimestamp(rfTime))
                rfTime = (float)((double)rfTime + adShift);
        }
    };

    struct NiParticleMeshesRebase : NiParticleMeshes
    {
        static void Shift(NiParticleMeshes* apMeshes, double adShift)
        {
            float& rfTime = apMeshes->*(&NiParticleMeshesRebase::m_fTime);
            if (IsShiftableCellTimestamp(rfTime))
                rfTime = (float)((double)rfTime + adShift);
        }
    };

    struct NiSwitchNodeRebase : NiSwitchNode
    {
        static void Shift(NiSwitchNode* apNode, double adShift)
        {
            float& rfSaved = apNode->*(&NiSwitchNodeRebase::m_fSavedTime);
            if (IsShiftableCellTimestamp(rfSaved))
                rfSaved = (float)((double)rfSaved + adShift);
        }
    };

    struct NiBillboardNodeRebase : NiBillboardNode
    {
        static void Shift(NiBillboardNode* apNode, double adShift)
        {
            float& rfSaved = apNode->*(&NiBillboardNodeRebase::m_fSavedTime);
            if (IsShiftableCellTimestamp(rfSaved))
                rfSaved = (float)((double)rfSaved + adShift);
        }
    };

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    struct BSTreeNodeRebase : BSTreeNode
    {
        static void Shift(BSTreeNode* apTree, double adShift)
        {
            float& rfNext = apTree->*(&BSTreeNodeRebase::fNextCollisionCheck);
            if (rfNext != 0.0f && IsShiftableCellTimestamp(rfNext))
            {
                float fShifted = (float)((double)rfNext + adShift);
                rfNext = (fShifted > 0.0f) ? fShifted : 0.0f;
            }
        }
    };
#endif

    struct BSTempNodeManagerRebase : BSTempNodeManager
    {
        static void Shift(BSTempNodeManager* apMgr, double adShift)
        {
            float& rfPrev = apMgr->*(&BSTempNodeManagerRebase::fPrevTime);
            if (rfPrev != 0.0f && IsShiftableCellTimestamp(rfPrev))
            {
                float fShifted = (float)((double)rfPrev + adShift);
                rfPrev = (fShifted > 0.0f) ? fShifted : 0.0001f;
            }
        }
    };

    struct BSFaceGenNiNodeRebase : BSFaceGenNiNode
    {
        static void Shift(BSFaceGenNiNode* apNode, double adShift)
        {
            float& rfLast = apNode->*(&BSFaceGenNiNodeRebase::fLastTime);
            if (rfLast > 0.0f && IsShiftableCellTimestamp(rfLast))
                rfLast = (float)((double)rfLast + adShift);
        }
    };

    static void ShiftControllerChain(NiTimeController* apCtlr, float afOldTime, float afNewTime, double adShift, NiControllerManager* apTrackMgr = 0, bool* apbSawMgr = 0)
    {
        for (NiTimeController* pkCtlr = apCtlr; pkCtlr; pkCtlr = pkCtlr->GetNext())
        {
            if (apbSawMgr && pkCtlr == apTrackMgr)
                *apbSawMgr = true;
            NiTimeControllerRebase::Shift(pkCtlr, adShift);
            if (NiIsKindOf(NiControllerManager, pkCtlr))
            {
                NiControllerManager* pkMgr = (NiControllerManager*)pkCtlr;
                UInt32 uiCount = pkMgr->GetSequenceCount();
                for (UInt32 ui = 0; ui < uiCount; ui++)
                    NiControllerSequenceRebase::Shift(pkMgr->GetSequenceAt(ui), afOldTime, afNewTime, adShift);
            }
        }
    }

    // The 3D root of an actor other than apOwner: a rider under its horse, which its own Animation rebases.
    static bool IsOtherActorRoot(NiAVObject* apObj, TESObjectREFR* apOwner)
    {
        for (UInt16 i = 0; i < apObj->GetExtraDataSize(); i++)
        {
            if (NiIsKindOf(TESObjectExtraData, apObj->GetExtraDataAt(i)))
            {
                TESObjectREFR* pRef = TESObjectREFR::FindReferenceFor3D(apObj);
                return pRef && pRef != apOwner && pRef->IsActor();
            }
        }
        return false;
    }

    static void ShiftSceneSubtreeTime(NiAVObject* apObj, float afOldTime, float afNewTime, double adShift, NiControllerManager* apTrackMgr = 0, bool* apbSawMgr = 0, TESObjectREFR* apOwner = 0)
    {
        if (!apObj)
            return;
        ShiftControllerChain(apObj->GetControllers(), afOldTime, afNewTime, adShift, apTrackMgr, apbSawMgr);
        NiTListIterator kPropPos = apObj->GetPropertyList().GetHeadPos();
        while (kPropPos)
        {
            NiProperty* pkProp = apObj->GetPropertyList().GetNext(kPropPos);
            if (pkProp)
                ShiftControllerChain(pkProp->GetControllers(), afOldTime, afNewTime, adShift, apTrackMgr, apbSawMgr);
        }
        if (NiIsKindOf(NiParticleSystem, apObj))
        {
            double dPSysShift = adShift;
            if (NiTimeControllerRebase::RebasePSysUpdateCtlr(apObj->GetControllers(), dPSysShift))
            {
                if (dPSysShift != 0.0)
                {
                    NiParticleSystemRebase::Shift((NiParticleSystem*)apObj, dPSysShift);
                    if (NiIsKindOf(NiMeshParticleSystem, apObj))
                        NiMeshParticleSystemRebase::Shift((NiMeshParticleSystem*)apObj, dPSysShift);
                }
            }
            else
            {
                NiParticleSystemRebase::Shift((NiParticleSystem*)apObj, adShift);
                if (NiIsKindOf(NiMeshParticleSystem, apObj))
                    NiMeshParticleSystemRebase::Shift((NiMeshParticleSystem*)apObj, adShift);
            }
        }
        else if (NiIsKindOf(NiParticleMeshes, apObj))
        {
            NiParticleMeshesRebase::Shift((NiParticleMeshes*)apObj, adShift);
        }
        if (NiIsKindOf(NiNode, apObj))
        {
            if (NiIsKindOf(BSFaceGenNiNode, apObj))
                BSFaceGenNiNodeRebase::Shift((BSFaceGenNiNode*)apObj, adShift);
            else if (NiIsKindOf(NiSwitchNode, apObj))
                NiSwitchNodeRebase::Shift((NiSwitchNode*)apObj, adShift);
            else if (NiIsKindOf(NiBillboardNode, apObj))
                NiBillboardNodeRebase::Shift((NiBillboardNode*)apObj, adShift);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            else if (NiIsKindOf(BSTreeNode, apObj))
                BSTreeNodeRebase::Shift((BSTreeNode*)apObj, adShift);
#endif
            NiNode* pkNode = (NiNode*)apObj;
            UInt32 uiChildren = pkNode->GetArrayCount();
            for (UInt32 i = 0; i < uiChildren; i++)
            {
                NiAVObject* pkChild = pkNode->GetAt(i);
                if (pkChild && !(apOwner && IsOtherActorRoot(pkChild, apOwner)))
                    ShiftSceneSubtreeTime(pkChild, afOldTime, afNewTime, adShift, apTrackMgr, apbSawMgr, apOwner);
            }
        }
    }

    struct TESCellTimeRebase : TES
    {
        static void AddUniqueCell(TESObjectCELL* apCell, TESObjectCELL** appCells, UInt32& aruiCount, UInt32 auiCap)
        {
            if (!apCell || aruiCount >= auiCap)
                return;
            for (UInt32 i = 0; i < aruiCount; i++)
            {
                if (appCells[i] == apCell)
                    return;
            }
            appCells[aruiCount++] = apCell;
        }

        static void RebaseLoadedCells(TES* apTES, float afOldTime, float afNewTime)
        {
            if (!apTES || !_finite(afOldTime) || !_finite(afNewTime) || afOldTime == afNewTime)
                return;
            if (NiParallelUpdateTaskManager::Get() && NiParallelUpdateTaskManager::Get()->IsActive())
            {
                NiParallelUpdateTaskManager::EndUpdate_AddSignalRenderSemaTask();
                NiParallelUpdateTaskManager::BeginUpdate_WaitRenderSema();
            }
            double dShift = (double)afNewTime - (double)afOldTime;
            TESObjectCELL* apVisited[512];
            UInt32 uiVisited = 0;
            AddUniqueCell(apTES->*(&TESCellTimeRebase::pInteriorCell), apVisited, uiVisited, 512);
            TESObjectCELL** ppIntBuf = apTES->*(&TESCellTimeRebase::pInteriorBuffer);
            if (ppIntBuf)
            {
                UInt32 uiIntCap = iInteriorBufferSize.UInt();
                for (UInt32 i = 0; i < uiIntCap; i++)
                    AddUniqueCell(ppIntBuf[i], apVisited, uiVisited, 512);
            }
            GridCellArray* pkGrid = apTES->*(&TESCellTimeRebase::pGridCellA);
            if (pkGrid)
            {
                UInt32 uiDim = pkGrid->GetDimension();
                for (UInt32 x = 0; x < uiDim; x++)
                {
                    for (UInt32 y = 0; y < uiDim; y++)
                    {
                        GridCell* pkSlot = pkGrid->Get(x, y);
                        if (pkSlot)
                            AddUniqueCell(pkSlot->pCell, apVisited, uiVisited, 512);
                    }
                }
            }
            TESObjectCELL** ppExtBuf = apTES->*(&TESCellTimeRebase::pExteriorBuffer);
            if (ppExtBuf)
            {
                UInt32 uiExtCap = iExteriorBufferSize.UInt();
                for (UInt32 i = 0; i < uiExtCap; i++)
                    AddUniqueCell(ppExtBuf[i], apVisited, uiVisited, 512);
            }
            for (UInt32 c = 0; c < uiVisited; c++)
            {
                for (SInt32 q = 0; q < 4; q++)
                {
                    NiNode* pkActiveQuad = apVisited[c]->QuadNodeChild(q, TESObjectCELL::QNC_ACTIVE);
                    if (pkActiveQuad)
                        ShiftSceneSubtreeTime(pkActiveQuad, afOldTime, afNewTime, dShift);
                }
            }
            NiNode* pkTempMgr = apTES->*(&TESCellTimeRebase::pTempNodeManager);
            if (pkTempMgr)
            {
                if (NiIsKindOf(BSTempNodeManager, pkTempMgr))
                    BSTempNodeManagerRebase::Shift((BSTempNodeManager*)pkTempMgr, dShift);
                ShiftSceneSubtreeTime(pkTempMgr, afOldTime, afNewTime, dShift);
            }
            BSSimpleList<TES::ParticleObjectCache*>* pkCacheList = &(apTES->*(&TESCellTimeRebase::TempParticlesCache));
            for (; pkCacheList && !pkCacheList->IsEmpty(); pkCacheList = pkCacheList->m_pkNext)
            {
                TES::ParticleObjectCache* pkCache = pkCacheList->m_item;
                if (pkCache && pkCache->pspClones)
                {
                    for (SInt32 i = 0; i < 5; i++)
                    {
                        NiAVObject* pkClone = pkCache->pspClones[i];
                        if (pkClone && pkClone->GetRefCount() == 1)
                            ShiftSceneSubtreeTime(pkClone, afOldTime, afNewTime, dShift);
                    }
                }
            }
        }
    };
}

void BSShiftSceneSubtreeAppTime(NiAVObject* apObj, float afOldTime, float afNewTime, NiControllerManager* apExtraMgr)
{
    if (!_finite(afOldTime) || !_finite(afNewTime) || afOldTime == afNewTime)
        return;
    double dShift = (double)afNewTime - (double)afOldTime;
    bool bSawMgr = false;
    if (apObj)
        ShiftSceneSubtreeTime(apObj, afOldTime, afNewTime, dShift, apExtraMgr, &bSawMgr,
                              TESObjectREFR::FindReferenceFor3D(apObj));
    if (apExtraMgr && !bSawMgr)
    {
        NiTimeControllerRebase::Shift(apExtraMgr, dShift);
        UInt32 uiCount = apExtraMgr->GetSequenceCount();
        for (UInt32 ui = 0; ui < uiCount; ui++)
            NiControllerSequenceRebase::Shift(apExtraMgr->GetSequenceAt(ui), afOldTime, afNewTime, dShift);
    }
}
#endif

// Detaches the grids and frees the canopy shadow.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004425D0 XB1.2.1 0x8215D628 PC1.2 0x00442870 PC1.1 0x0043C460 PC1.0 0x0043C480 XB1.0 ?.
void TES::DetachGridCells()
{
    if (!pDataHandler)
        return;
    pGridCellA->DetachAll();
    pGridDistantA->DetachAll();
    g_spCanopyShadowMaskTexture = 0;
    GridCellArray::SetRecreateCanopyShadowMaskTexture(true);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    TallGrassShaderProperty::ClearStaticMaps();
#endif
}

// Whether a cell is attached (state 5 or 6).
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool TESCellIsAttached(TESObjectCELL* apCell)
{
    if (!apCell)
        return false;
    switch ((SInt8)apCell->GetState())
    {
    case 2:
        return false;
    case 3:
        return false;
    case 4:
        return false;
    case 5:
        return true;
    case 6:
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00442630 XB1.2.1 0x8215D6B8 PC1.2 0x004428D0 PC1.1 0x0043C4C0 PC1.0 0x0043C4E0 XB1.0 ?.
CPP_INLINE void TES::ClearAllCells(bool abBufferedonly, bool abDoNotSetInterior)
{
    listLastLoadedExteriors.RemoveAll();
    if (!abBufferedonly || pInteriorCell)
        DetachGridCells();
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    // Added in 1.1.
    if (!abBufferedonly)
        (BSShaderManager::GetShadowSceneNode(0))->RemoveAllLights();
#endif
    if (appMain->GetAudioManager())
        appMain->GetAudioManager()->PurgeMovingSounds();
    FreeExteriorBuffer(abBufferedonly, 0);
    TESObjectCELL* pCell = pInteriorCell;
    if (pCell && !abBufferedonly && !IsInteriorBuffered(pCell))
        pDataHandler->UnloadCell(pCell);
    FreeInteriorBuffer(abBufferedonly);
    if (!abBufferedonly)
    {
        if (!abDoNotSetInterior)
            pInteriorCell = 0;
    }
    bFadeWhenLoading = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00440560 XB1.2.1 0x821603F8 PC1.2 0x00440800 PC1.1 0x0043CD20 PC1.0 0x0043CD30 XB1.0 ?.
TESObjectCELL* TES::GetCurrentCell()
{
    if (GetInterior())
        return GetInterior();
    if (iCurrentGridX == 0x7FFFFFFF || iCurrentGridY == 0x7FFFFFFF)
        return 0;
    return GetGridCellCell(iCurrentGridX, iCurrentGridY);
}

// Deletes the entries of the list at 0x8C.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00440F20 XB1.2.1 0x82161C08 PC1.2 0x004411C0 PC1.1 - PC1.0 - XB1.0 ?.
void TES::ClearDeadCountList()
{
    BSSimpleList<DeadCountObject*>* plist = &DeadCount;
    while (plist && plist->m_item)
    {
        delete plist->m_item;
        plist = plist->m_pkNext;
    }
    DeadCount.RemoveAll();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00440F70 XB1.2.1 ? PC1.2 0x00441210 PC1.1 0x0043D6F0 PC1.0 0x0043D700 XB1.0 ?.
SInt16 TES::GetDeadCount(TESActorBase* apObject)
{
    for (BSSimpleList<DeadCountObject*>* plist = &DeadCount; plist; plist = plist->m_pkNext)
    {
        DeadCountObject* pdead = plist->m_item;
        if (!pdead)
            break;
        if (pdead->pActorBase == apObject)
            return pdead->scount;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00440FA0 XB1.2.1 0x82161C90 PC1.2 0x00441240 PC1.1 0x0043D720 PC1.0 0x0043D730 XB1.0 ?.
void TES::AddDeadCount(TESActorBase* apObject, SInt16 ascount)
{
    BSSimpleList<DeadCountObject*>* plist = &DeadCount;
    while (plist)
    {
        DeadCountObject* pdead = plist->m_item;
        if (!pdead)
            break;
        if (pdead->pActorBase == apObject)
        {
            pdead->scount += ascount;
            return;
        }
        plist = plist->m_pkNext;
    }
    DeadCountObject* pNew = new DeadCountObject;
    pNew->scount = ascount;
    pNew->pActorBase = apObject;
    DeadCount.AddHead(pNew);
}

// Attaches the sounds of the buffered cells that are loaded.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00441510 XB1.2.1 0x82162298 PC1.2 0x004417B0 PC1.1 0x0043B450 PC1.0 0x0043B470 XB1.0 ?.
void TES::FinishLoad()
{
    for (int i = 0; i < iInteriorBufferSize.Int(); i++)
    {
        if (pInteriorBuffer[i] && TESCellIsAttached(pInteriorBuffer[i]))
            pInteriorBuffer[i]->AttachSounds(true);
    }
    for (int i = 0; i < iExteriorBufferSize.Int(); i++)
    {
        if (pExteriorBuffer[i] && TESCellIsAttached(pExteriorBuffer[i]))
            pExteriorBuffer[i]->AttachSounds(true);
    }
}

// Unloads the buffered interior cells, keeping the current one when asked.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0043FE30 XB1.2.1 0x8215E8E0 PC1.2 0x004400D0 PC1.1 0x0043AB80 PC1.0 0x0043ABA0 XB1.0 ?.
UInt32 TES::FreeInteriorBuffer(bool abBufferedonly)
{
    UInt32 uiCount = 0;
    for (int i = 0; i < iInteriorBufferSize.UInt(); i++)
    {
        if (pInteriorBuffer[i] && (!abBufferedonly || !GetInterior() || pInteriorBuffer[i] != GetInterior()) && !pInteriorBuffer[i]->GetRefListLocked())
        {
            pDataHandler->UnloadCell(pInteriorBuffer[i]);
            pInteriorBuffer[i] = 0;
            uiCount++;
        }
    }
    return uiCount;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0043F280 XB1.2.1 0x821618C0 PC1.2 0x0043F520 PC1.1 0x0043B240 PC1.0 0x0043B260 XB1.0 ?.
bool TES::GetMapNameForLocation(BSStringT<char>& aMapName, NiPoint3 aWorldLoc, TESWorldSpace* apWorldSpace)
{
    TESWorldSpace* pworldspace = apWorldSpace ? apWorldSpace : pWorldSpace;
    if (!pworldspace)
        return false;
    return pworldspace->GetMapNameForLocation(aMapName, aWorldLoc);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00443300 XB1.2.1 0x821623F8 PC1.2 0x004435A0 PC1.1 0x0043DC90 PC1.0 0x0043DCA0 XB1.0 ?.
void TES::Revert()
{
    ClearDeadCountList();
    iSaveGridX = 0x7FFFFFFF;
    iSaveGridY = 0x7FFFFFFF;
#ifdef VIBLIVION
    s_fPreRevertCellAppTime = fCellAppTime;
#endif
    fCellAppTime = 0.0f;
#ifdef VIBLIVION
    s_dCellAppTimeRemainder = 0.0;
    s_fPrevCellAppTime = 0.0f;
#endif
    SetDeviceThreadMode(3);
    ClearAllCells(true, false);
    CleanUpUnusedTextures(false);
    SetDeviceThreadMode(2);
}

// Whether the collision is off.

// GLOBAL PC1.2.1 0x00B33A34 XB1.2.1 ? PC1.2 0x00B33A34 PC1.1 0x00AED364 PC1.0 0x00AD730C XB1.0 ?. Name src: OR PDB
bool TES::bCollisionDisable;

// Toggles the collision of the current Havok world.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004447F0 XB1.2.1 ? PC1.2 0x00444A90 PC1.1 0x0043ED30 PC1.0 0x0043ED40 XB1.0 ?.
void TES::ToggleCollision()
{
    bool bOff = !TES::bCollisionDisable;
    TES::bCollisionDisable = bOff;
    TESObjectCELL* pcell = tes->pInteriorCell;
    bhkWorld* pw;
    if (pcell && pcell->GetInterior())
        pw = (bhkWorld*)pcell->GetExtra()->GetBHKWorld();
    else
        pw = TESObjectCELL::ExteriorWorld();
    if (pw)
        pw->bEnabled = !bOff;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00441E90 XB1.2.1 0x8215BC58 PC1.2 0x00442130 PC1.1 0x0043BCC0 PC1.0 0x0043BCE0 XB1.0 ?.
int TES::CanAttach3D(TESObjectREFR* apRef)
{
    TESForm* pForm = apRef->GetObjectReference();
    bool bDeleted = apRef->GetDelete();
    bool bDisabled = apRef->GetDisabled();
    UInt8 type = pForm->GetFormType();
    if (!bDeleted && !bDisabled)
    {
        if (type == 0x1A || type == 0x12)
            return true;
        TESObject* pBase = (TESObject*)apRef->GetData()->pObjectReference;
        if (!pBase || !pBase->IsMarker())
            return true;
    }
    return false;
}

// Updates the water planes of the loaded cells.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00440200 XB1.2.1 ? PC1.2 0x004404A0 PC1.1 0x0043AF40 PC1.0 0x0043AF60 XB1.0 ?.
void TES::MoveWater()
{
    if (tes->pInteriorCell)
    {
        if (pInteriorWater)
            pInteriorWater->Move(iCurrentGridX, iCurrentGridY);
    }
    else
    {
        for (int i = 0; i < uGridsToLoad.UInt(); i++)
        {
            for (int j = 0; j < uGridsToLoad.UInt(); j++)
            {
                GridCell* pItem = tes->GetGridCell(i, j);
                pItem->pWater->UpdateFromCell(pItem->pCell);
            }
        }
    }
}

// Moves a buffered exterior cell back past the attached cells that follow it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043FF80 XB1.2.1 ? PC1.2 0x00440220 PC1.1 0x0043ACD0 PC1.0 0x0043ACF0 XB1.0 ?.
void TES::MoveToEndOfExteriorBuffer(TESObjectCELL* apCell)
{
    if (!apCell)
        return;
    SInt32 n = 0;
    SInt32 iend = iExteriorBufferSize.uValue.u - 1;
    if (iend <= 0)
        return;
    TESObjectCELL** ppSlot = pExteriorBuffer;
    do
    {
        if (apCell == *ppSlot)
        {
            for (; n < iend; n++)
            {
                TESObjectCELL* pmove = pExteriorBuffer[n + 1];
                if (!pmove || !pmove->GetAttached())
                    break;
                pExteriorBuffer[n] = pmove;
            }
            pExteriorBuffer[n] = apCell;
            return;
        }
        if (!*ppSlot)
            return;
        n++;
        ppSlot++;
    } while (n < iend);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004400A0 XB1.2.1 0x8215EC10 PC1.2 0x00440340 PC1.1 0x0043ADE0 PC1.0 0x0043AE00 XB1.0 ?.
void TES::RemoveCellFromExteriorBuffer(TESObjectCELL* apCell, bool abUnload)
{
    UInt32 n;
    for (n = 0; n >= 0 && n < iExteriorBufferSize.uValue.u; n++)
    {
        if (apCell == pExteriorBuffer[n])
        {
            pGridCellA->ClearItemForCell(apCell);
            if (abUnload)
                pDataHandler->UnloadCell(apCell);
            pExteriorBuffer[n] = 0;
            break;
        }
    }
    for (; n >= 0 && n < iExteriorBufferSize.uValue.u - 1; n++)
        pExteriorBuffer[n] = pExteriorBuffer[n + 1];
    pExteriorBuffer[iExteriorBufferSize.uValue.u - 1] = 0;
    bUpdateGridString = true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00440120 XB1.2.1 0x8215ED58 PC1.2 0x004403C0 PC1.1 0x0043AE60 PC1.0 0x0043AE80 XB1.0 ?.
void TES::RemoveCellFromInteriorBuffer(TESObjectCELL* apCell)
{
    UInt32 n;
    for (n = 0; n >= 0 && n < iInteriorBufferSize.uValue.u; n++)
    {
        if (apCell == pInteriorBuffer[n])
        {
            pDataHandler->UnloadCell(apCell);
            pInteriorBuffer[n] = 0;
            break;
        }
    }
    for (; n >= 0 && n < iInteriorBufferSize.uValue.u - 1; n++)
        pInteriorBuffer[n] = pInteriorBuffer[n + 1];
    pInteriorBuffer[iInteriorBufferSize.uValue.u - 1] = 0;
    bUpdateGridString = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00440400 XB1.2.1 ? PC1.2 0x004406A0 PC1.1 0x0043B030 PC1.0 0x0043B050 XB1.0 ?.
void TES::RunAnimations()
{
    Animation::iAnimationsCloned = 0;
    if (pInteriorCell)
        pInteriorCell->RunAnimations();
    else
        pGridCellA->RunAnimations();
}

// Detaches the temporary 3D of a reference from its parent.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0043FBA0 XB1.2.1 0x8215BB88 PC1.2 0x0043FE40 PC1.1 0x0043BC40 PC1.0 0x0043BC60 XB1.0 ?.
void __stdcall TES::CleanTemp3D(TESObjectREFR* apRef)
{
    if (apRef->GetVisibleDistant() && apRef->Get3D() && apRef->HasTemp3D())
    {
        NiNode* pParent = apRef->Get3D()->GetParent();
        if (pParent)
            pParent->DetachChild(apRef->Get3D());
        apRef->Set3DSimple(0);
        apRef->SetHasTemp3D(false);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00440510 XB1.2.1 0x8215FD10 PC1.2 0x004407B0 PC1.1 0x0043B050 PC1.0 0x0043B070 XB1.0 ?.
void TES::ToggleCollisionGeometry()
{
    if (pInteriorCell)
        pInteriorCell->ToggleCollisionGeometry();
    else
        pGridCellA->ToggleCollisionGeometry();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00440AF0 XB1.2.1 0x82161120 PC1.2 0x00440D90 PC1.1 0x0043B0A0 PC1.0 0x0043B0C0 XB1.0 ?.
bool TES::ShowLoadingMenu(bool abShow, bool abForceBar, TESForm* apForceRefPos)
{
    if (abShow)
    {
        if (Tile::GetMenuByClass(Interface::eLoadingMenu))
            return false;
        pSky->StopPlayingAllWeatherSounds();
        AudioManager* paudio = appMain->GetAudioManager();
        if (paudio)
        {
            paudio->MuteAllLoops();
            paudio->KillAllVoices();
        }
        bool bArg = abForceBar;
        TESForm* ploadInfo = 0;
        TESObjectCELL* pcell = 0;
        if (!pInteriorCell && !bArg)
        {
            ploadInfo = apForceRefPos;
            if (!ploadInfo)
            {
                if (iCurrentGridX != 0x7FFFFFFF && iCurrentGridY != 0x7FFFFFFF && (pcell = pWorldSpace->GetCellFromCellCoord(iCurrentGridX, iCurrentGridY)) != 0)
                    ploadInfo = pcell;
                else
                {
                    ploadInfo = pWorldSpace;
                    if (!ploadInfo)
                        return false;
                }
            }
        }
        else if (pInteriorCell && !bArg)
            ploadInfo = pInteriorCell;
#ifdef XENON
        appMain->GetControls()->StopRumbleIfEnabled();
#endif
        if (!MoviePlayer::GetPlayingSequence())
        {
            TESObjectCELL* pMusicCell;
            bool bPlay = false;
            if (pcell && paudio)
            {
                pMusicCell = pcell;
                bPlay = true;
            }
            else
            {
                pMusicCell = pInteriorCell;
                if (pMusicCell && paudio)
                    bPlay = true;
            }
            if (bPlay)
            {
                if (paudio->MediaOpen(pMusicCell->GetMusicType(0), 0, 0))
                    paudio->MediaPlay();
            }
        }
#ifdef XENON  // files opened from the cache partition go back to the disc while the cache runs
        for (BSSimpleList<TESFile*>* pNode = pDataHandler->GetFileList(); pNode; pNode = pNode->m_pkNext)
        {
            TESFile* pFile = pNode->m_item;
            if (pFile && (pFile->GetFlags() & 1) && pFile->bInFileCache && pFile->bCached)
                pFile->ReopenFromDisc();
        }
#endif
        Interface::CreateLoadingMenu(ploadInfo);
        float fSectionPercentage[4];
        fSectionPercentage[0] = 0.0f;
        fSectionPercentage[1] = 0.1f;
#ifdef XENON  // the last section shows the file cache copying essential files
        fSectionPercentage[2] = 0.8f;
        fSectionPercentage[3] = 0.1f;
        if (!(pXFileCache->bMounted && pXFileCache->IsStopped()))
        {
            fSectionPercentage[2] = 0.7f;
            fSectionPercentage[3] = 0.2f;
        }
#else
        fSectionPercentage[2] = 0.9f;
        fSectionPercentage[3] = 0.0f;
#endif
        Interface::SetSectionPercentages(fSectionPercentage);
#ifdef XENON
        if (pXFileCache->eState == XFileCache::ePaused)
        {
            pXFileCache->eState = XFileCache::eRunning;
            pXFileCache->RunInForeground(iFileCacheLoadScreenEssentialTime.uValue.i * 1000, -1, true, false);
            if (pXFileCache->eState == XFileCache::eRunning)
                pXFileCache->eState = XFileCache::ePaused;
        }
#endif
        return true;
    }
    Interface::CloseLoadingMenu();
    HUDSubtitleMenu::Show();
    AudioManager* paudio = appMain->GetAudioManager();
    if (paudio)
        paudio->UnMuteAllLoops();
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00440AC0 XB1.2.1 0x82160DF8 PC1.2 0x00440D60 PC1.1 0x0043D360 PC1.0 0x0043D370 XB1.0 ?.
MATERIAL_TYPE TES::GetLandMaterialType(const NiPoint3& aCoord)
{
    UInt32 uiMaterial = 2;
    TESLandTexture* ptex = GetLandTexture(aCoord);
    if (ptex)
        uiMaterial = ptex->GetHavokMaterialType();
    return (MATERIAL_TYPE)uiMaterial;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00441280 XB1.2.1 0x82162028 PC1.2 0x00441520 PC1.1 0x0043DA00 PC1.0 0x0043DA10 XB1.0 ?.
void TES::LoadGame()
{
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0x15F6, 0x15B1, 0x159D), "..\\TES Shared\\TES.cpp");
    if (pSaveLoadGame->GetCurrentVersion() >= 0x14)
    {
        UInt32 icount;
        pSaveLoadGame->LoadGameData(&icount, 4);
        for (UInt32 i = 0; i < icount; i++)
        {
            UInt32 iactorBaseID;
            SInt16 scount;
            pSaveLoadGame->LoadNumericID(&iactorBaseID, 4);
            pSaveLoadGame->LoadGameData(&scount, 2);
            if (iactorBaseID)
            {
                TESActorBase* pactorBase = dynamic_cast<TESActorBase*>(TESForm::GetFormByNumericID(iactorBaseID));
                if (pactorBase)
                    AddDeadCount(pactorBase, scount);
            }
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x32)
        pSaveLoadGame->LoadGameData(&fCellAppTime, 4);
#ifdef VIBLIVION
    fCellAppTime = NormalizeCellAppTimeValue(fCellAppTime);
    if (_finite(s_fPreRevertCellAppTime) && s_fPreRevertCellAppTime > 0.0f && fCellAppTime != s_fPreRevertCellAppTime)
        TESCellTimeRebase::RebaseLoadedCells(this, s_fPreRevertCellAppTime, fCellAppTime);
    s_fPreRevertCellAppTime = 0.0f;
    s_dCellAppTimeRemainder = 0.0;
    s_fPrevCellAppTime = fCellAppTime;
#endif
    LOAD_BLOCK_END(OBLIVION_SRC_LINE(0x16E4, 0x169F, 0x168B), "..\\TES Shared\\TES.cpp");
}

// Adds a reference to the run-script-once list unless already present.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00441670 XB1.2.1 0x821625A0 PC1.2 0x00441910 PC1.1 0x0043DD40 PC1.0 0x0043DD50 XB1.0 ?.
void TES::AddRunScriptOnceRef(TESObjectREFR* apRef)
{
    if (!apRef)
        return;
    if (!pRunScriptOnceRefList)
    {
        pRunScriptOnceRefList = new BSSimpleList<TESObjectREFR*>(apRef);
        return;
    }
    BSSimpleList<TESObjectREFR*>* pNode = pRunScriptOnceRefList;
    while (pNode)
    {
        if (pNode->m_item == apRef)
            return;
        pNode = pNode->m_pkNext;
    }
    pRunScriptOnceRefList->AddHead(apRef);
}

// Picks the sky mode for a cell: full outside, fake exterior or interior inside.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00440190 XB1.2.1 ? PC1.2 0x00440430 PC1.1 0x0043AED0 PC1.0 0x0043AEF0 XB1.0 ?.
void TES::SetAtmosphere(TESObjectCELL* apCell)
{
    if (pSky->GetMode())
    {
        if (apCell)
        {
            if (apCell->GetInterior())
            {
                if (apCell->GetFakeExterior())
                    pSky->SetMode(Sky::SM_FAKEEXTERIOR);
                else
                    pSky->SetMode(Sky::SM_INTERIOR);
            }
            else
                pSky->SetMode(Sky::SM_FULL);
        }
        else
            pSky->SetMode(Sky::SM_FULL);
    }
}

// FUNCTION PC1.2.1 0x004418E0 XB1.2.1 ? PC1.2 0x00441B80 PC1.1 - PC1.0 - XB1.0 ?.
TES::ParticleObjectCache::ParticleObjectCache()
{
    spModel = 0;
    pspClones = 0;
}

// Caches a particle model with five clones for reuse.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x007016A0 XB1.2.1 ? PC1.2 F0x004C1420 PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 0x00443F00 XB1.2.1 0x82163840 PC1.2 0x004441A0 PC1.1 0x0043F330 PC1.0 0x0043F340 XB1.0 ?.
void TES::AddTemporaryParticleObjectToCache(NiAVObject* apObject)
{
    if (!apObject)
        return;
    BSSimpleList<TES::ParticleObjectCache*>* plist = &TempParticlesCache;
    for (BSSimpleList<TES::ParticleObjectCache*>* pNode = plist; pNode;)
    {
        if (pNode->IsEmpty())
            break;
        TES::ParticleObjectCache* pcache = pNode->GetItem();
        if (pcache && pcache->spModel == apObject)
            return;
        pNode = pNode->GetNext();
    }
    TES::ParticleObjectCache* pcache = new TES::ParticleObjectCache;
    pcache->spModel = apObject;
    pcache->pspClones = new NiPointer<NiAVObject>[5];
    for (SInt32 i = 0; i < 5; i++)
        pcache->pspClones[i] = (NiAVObject*)apObject->Clone();
    plist->Append(pcache);
}

// FUNCTION PC1.2.1 F0x007C88A0 XB1.2.1 ? PC1.2 F0x00532A10 PC1.1 F0x005174E0 PC1.0 F0x0071AF20 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00441760 XB1.2.1 0x821639F0 PC1.2 0x00441A00 PC1.1 0x0043E1D0 PC1.0 0x0043E1E0 XB1.0 ?.
NiAVObject* TES::GetUnusedCachedParticleObject(NiAVObject* apModel)
{
    BSSimpleList<TES::ParticleObjectCache*>* plist = &TempParticlesCache;
    TES::ParticleObjectCache* pcache = 0;
    for (; plist && !pcache; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            return 0;
        TES::ParticleObjectCache* pitem = plist->m_item;
        if (pitem && (NiAVObject*)pitem->spModel == apModel)
            pcache = pitem;
    }
    if (pcache)
    {
        NiPointer<NiAVObject>* pspClones = pcache->pspClones;
        if (pspClones)
        {
            SInt32 i = 0;
            NiPointer<NiAVObject>* pspClone = pspClones;
            for (; i < 5; i++, pspClone++)
            {
                if (*pspClone && (*pspClone)->GetRefCount() == 1)
                    return pspClones[i];
            }
        }
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004417D0 XB1.2.1 ? PC1.2 0x00441A70 PC1.1 0x0043B8A0 PC1.0 0x0043B8C0 XB1.0 ?.
NiNode* TESObjectCELL::ChildNode(CELLNODECHILD index)
{
    NiNode* root = Get3D();
    if (root)
        return (NiNode*)root->GetAt(index);
    return 0;
}

// Prepares a cloned model's textures.
void MakeNewGeomData(NiAVObject* apModel);

// Clones a model for a form's 3D.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004430C0 XB1.2.1 ? PC1.2 0x00443360 PC1.1 0x0043D4D0 PC1.0 0x0043D4E0 XB1.0 ?.
NiAVObject* TES::CreateDeepCopySameTextures(NiAVObject* apObject, BSCloningProcess& arCloneData)
{
    NiAVObject* pnewObject = 0;
    if (apObject)
    {
        pnewObject = (NiAVObject*)apObject->Clone(arCloneData);
        MakeNewGeomData(pnewObject);
    }
    return pnewObject;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00441610 XB1.2.1 0x82162518 PC1.2 0x004418B0 PC1.1 0x0043B530 PC1.0 0x0043B550 XB1.0 ?.
void TES::CreateFurnitureList()
{
    if (pInteriorCell)
    {
        pInteriorCell->AddFurnitureToList(&ListofBedsAndChairs);
        return;
    }
    for (UInt32 x = 0; x < uGridsToLoad.UInt(); x++)
    {
        for (UInt32 y = 0; y < uGridsToLoad.UInt(); y++)
            {
                GridCell* pgridcell = pGridCellA->Get(x, y);
                pgridcell->pCell->AddFurnitureToList(&ListofBedsAndChairs);
            }
    }
}

// Type location src: inferred.
struct MemoryPool
{
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00402740 XB1.2.1 ? PC1.2 0x00402750 PC1.1 0x004027F0 PC1.0 0x00402750 XB1.0 ?.
    static void FreeUnusedPagesForAllPools();
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043FC20 XB1.2.1 0x8215C4A0 PC1.2 0x0043FEC0 PC1.1 0x0043C1F0 PC1.0 0x0043C210 XB1.0 ?.
void TES::CleanUpUnusedTextures(bool abWaitForCompletion)
{
    if (!Renderer::QCanResume())
        return;
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // before the palette lock (the render thread can purge under it): this clears the pass stages it binds
#endif
    SetDeviceThreadMode(3);
    spTexturePalette->Lock();
    BSTreeManager::ClearModelCache(1);
    BSShaderManager::ClearAllShaderPassStages();
    if (spTexturePalette && (bAllowUnusedPurge || abWaitForCompletion))
        spTexturePalette->PurgeUnusedTextures();
    MemoryPool::FreeUnusedPagesForAllPools();
    BSTreeManager::ClearModelCache(1);
    spTexturePalette->Unlock();
    SetDeviceThreadMode(2);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00442410 XB1.2.1 0x8215CE88 PC1.2 0x004426B0 PC1.1 0x0043C2B0 PC1.0 0x0043C2D0 XB1.0 ?.
bool TES::AllCellsInGridLoaded()
{
    if (!tes->pWorldSpace)
        return false;
    SInt32 iBaseX = iCurrentGridX - (uGridsToLoad.uValue.u >> 1);
    SInt32 iBaseY = iCurrentGridY - (uGridsToLoad.uValue.u >> 1);
    for (int i = 0; i < uGridsToLoad.UInt(); i++)
    {
        for (int j = 0; j < uGridsToLoad.UInt(); j++)
        {
            GridCell* ppCell = pGridCellA->Get(i, j);
            if (ppCell)
            {
                TESObjectCELL* pCell = ppCell->pCell;
                if (!pCell)
                {
                    TESWorldSpace* world = tes->pWorldSpace;
                    pCell = world->GetCellFromCellCoord(i + iBaseX, j + iBaseY);
                    if (!pCell)
                        return false;
                }
                if (!IsExteriorBuffered(pCell))
                    return false;
            }
        }
    }
    return true;
}


// Moves the loaded grid to a position, or reloads it around the current center.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00444EC0 XB1.2.1 0x8215B460 PC1.2 0x00445160 PC1.1 0x0043FC80 PC1.0 0x0043FCF0 XB1.0 ?.
void TES::InitGridCells(const NiPoint3* apPos, bool abFullreload)
{
    bool bFlag = pSaveLoadGame->GetSaveGameLoading();
    if ((pDataHandler && !pInteriorCell && !pDataHandler->GetSaveLoad()) || bFlag)
    {
        SInt32 iOldX = iCurrentGridX;
        SInt32 iOldY = iCurrentGridY;
        if (!pWorldSpace)
            SetWorldSpace((TESWorldSpace*)pDataHandler->GetWorldSpaceList()->m_item);
        if (apPos)
        {
            iCurrentGridX = FastFloatToInt(apPos->x) >> 12;
            iCurrentGridY = FastFloatToInt(apPos->y) >> 12;
        }
        else
        {
            iCurrentGridX = iOldX;
            iCurrentGridY = iOldY;
        }
        iCurrentQueuedX = iCurrentGridX;
        iCurrentQueuedY = iCurrentGridY;
        ReloadGridCells(apPos, abFullreload);
        if (!pInteriorCell)
            TESWaterSystem::UpdateLODWater();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (!FileFinder::pFinder || !FileFinder::pFinder->GetFileLoader() || !pSaveLoadGame->GetLoading())
#else
        if (!pSaveLoadGame->GetLoading())
#endif
            pWaterSystem->UpdateWaterDepth();
        TESWaterListener::RefreshExteriorWaterHeights();
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00442E70 XB1.2.1 0x82160468 PC1.2 0x00443110 PC1.1 0x0043CD50 PC1.0 0x0043CD60 XB1.0 ?.
bool TES::PickWorldDistance(NiPick* apPick, const NiPoint3& aOrigin, const NiPoint3& aDir, float afDistance, char acNodeFlags)
{
    bool bResult = false;
    if (apPick)
    {
        if (acNodeFlags)
        {
            apPick->m_spRoot = NULL;
            apPick->PickObjects(NiPoint3::ZERO, NiPoint3::ZERO, false);
            if (tes->GetInterior())
                bResult = tes->GetInterior()->PickWorldDistance(apPick, aOrigin, aDir, afDistance, acNodeFlags);
            else
            for (int x = 0; x < uGridsToLoad.UInt(); x++)
            {
                for (int y = 0; y < uGridsToLoad.UInt(); y++)
                {
                    TESObjectCELL* pCell = pGridCellA->Get(x, y)->pCell;
                    if (pCell && pCell->PickWorldDistance(apPick, aOrigin, aDir, afDistance, acNodeFlags))
                        bResult = true;
                }
            }
        }
    }
    return bResult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004441A0 XB1.2.1 0x8215B8D0 PC1.2 0x00444440 PC1.1 0x0043E5B0 PC1.0 0x0043E5C0 XB1.0 ?.
void TES::LoadGridCell(SInt32 aiGridX, SInt32 aiGridY, SInt32 aiCellX, SInt32 aiCellY)
{
    char pmessage[0x104];
    if (GetWorldSpace())
    {
#ifdef VIBLIVION
        FpsUnlock::SubMark(FpsUnlock::SUB_GRID_LOADCELL);
#endif
        TESObjectCELL* pcell = GetWorldSpace()->LoadCell(aiCellX, aiCellY);
        if (!pcell)
        {
            pcell = pDataHandler->GetCellFromCellCoord(aiCellX, aiCellY, GetWorldSpace(), 1);
            pcell->SetHasTempData(true);
        }
#ifdef VIBLIVION
        FpsUnlock::SubMark(FpsUnlock::SUB_GRID_CELLDATA);
#endif
        if (pGridCellA->GetAttached(aiGridX, aiGridY))
        {
            AddToBuffer(pcell);
        }
        else
        {
            sprintf(pmessage, "Loading cell...%s (%i, %i) (%08X)", "", pcell->GetDataX(), pcell->GetDataY(), pcell->GetFormID());
            pGridCellA->Set(aiGridX, aiGridY, pcell);
            pGridCellA->AttachToWorld(pObjRoot, aiGridX, aiGridY);
#ifdef VIBLIVION
            FpsUnlock::SubMark(FpsUnlock::SUB_GRID_LOADCELL);
#endif
            TESObjectLAND* pLand = pcell->GetLand();
            if (!pLand->LoadVertices(true))
                pLand->UpdateMesh(0, 0);
            NiPoint2 extents = pcell->GetLand()->GetMinMaxLandHeight();
            pcell->SetHasWater(extents.x < pcell->GetWaterHeight());
            if (!pcell->HasWater())
                pGridCellA->Get(aiGridX, aiGridY)->pWater->Hide();
            pLand->DrawLandBorder(bShowLANDborders);
#ifdef VIBLIVION
            FpsUnlock::SubMark(FpsUnlock::SUB_GRID_LAND);
#endif
            TESPathGrid* pGrid = pcell->GetPathGrid();
            if (pGrid)
                pGrid->LoadGrid();
#ifdef VIBLIVION
            FpsUnlock::SubMark(FpsUnlock::SUB_GRID_PATHGRID);
#endif
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00442770 XB1.2.1 0x8215F980 PC1.2 0x00442A10 PC1.1 0x0043C6F0 PC1.0 0x0043C700 XB1.0 ?.
SInt32 TES::GetFaceCount(NiNode* apRoot, bool abCountculled)
{
    UInt32 n = 0;
    if (!apRoot)
        return 0;
    for (UInt32 i = 0; i < apRoot->GetArrayCount(); i++)
    {
        NiPointer<NiAVObject> child = apRoot->GetAt(i);
        if (child)
        {
            if (child->IsNode())
            {
                n += GetFaceCount((NiNode*)(NiAVObject*)child, abCountculled);
            }
            else if (child->IsTriBasedGeom())
            {
                if (abCountculled || !child->GetAppCulled())
                {
                    NiTriBasedGeomData* data = (NiTriBasedGeomData*)((NiGeometry*)(NiAVObject*)child)->m_spModelData.m_pObject;
                    UInt16 icount = data->GetTriangleCount();
                    n += icount;
                }
            }
        }
    }
    return n;
}

// Gives every geometry under an object its own deep copy of the model data.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00442F70 XB1.2.1 0x82160E58 PC1.2 0x00443210 PC1.1 0x0043D390 PC1.0 0x0043D3A0 XB1.0 ?.
void MakeNewGeomData(NiAVObject* apObject)
{
    if (!apObject)
        return;
    NiGeometry* pgeom = apObject->IsGeometry();
    if (pgeom)
    {
        NiPointer<NiGeometryData> spdata = pgeom->GetModelData();
        if (spdata)
        {
            spdata = (NiGeometryData*)(NiObject*)spdata->CreateDeepCopy();
            pgeom->SetModelData(spdata);
        }
        return;
    }
    NiNode* pnode = apObject->IsNode();
    if (pnode)
    {
        UInt32 I = pnode->GetArrayCount();
        while (I)
        {
            I--;
            MakeNewGeomData(pnode->GetAt(I));
        }
    }
}

// Moves the player to the cell, logs how long it took, and advances the clock.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004433A0 XB1.2.1 0x821629B8 PC1.2 0x00443640 PC1.1 0x0043DDC0 PC1.0 0x0043DDD0 XB1.0 ?.
void TES::TestCell(TESObjectCELL* apCell, UInt32 aiOptions, UInt32 aiTestStartTime)
{
    if (!apCell)
        return;
    if (apCell->GetInterior())
    {
        const char* pcName = apCell->GetFullName();
        SendProgramFlowMessage("Moving to interior cell %08X %s", apCell->GetFormID(), pcName);
    }
    else
    {
        const char* pcName = apCell->GetFullName();
        UInt32 uiRefID = apCell->GetFormID();
        SendProgramFlowMessage("Moving to exterior cell %08X (%i,%i) %s", uiRefID, apCell->GetDataX(), apCell->GetDataY(), pcName);
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (FileFinder::pFinder && FileFinder::pFinder->GetFileLoader())
        FileFinder::pFinder->GetFileLoader()->SetRequestsEnabled(true);
#endif
    DWORD uiBefore = GetTickCount();
    pPlayer->CenterOnCell(0, apCell);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    pModelLoader->LoadQueuedPriority(0xFF, false);
#else
    pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW);
#endif
    DWORD uiLoadTicks = GetTickCount();
    DWORD uiTotal = GetTickCount() - aiTestStartTime;
    UInt32 uiHours = uiTotal / 3600000;
    uiTotal -= uiHours * 3600000;
    UInt32 uiMinutes = uiTotal / 60000;
    uiTotal -= uiMinutes * 60000;
    UInt32 uiSeconds = uiTotal / 1000;
    if (apCell->GetInterior())
        SendProgramFlowMessage("Interior cell finished loading in %.02f seconds.  Total test time: %02i:%02i:%02i", (float)(uiLoadTicks - uiBefore) / 1000.0f, uiHours, uiMinutes, uiSeconds);
    else
        SendProgramFlowMessage("Exterior cell (%i,%i) finished loading in %.02f seconds.  Total test time: %02i:%02i:%02i", apCell->GetDataX(), apCell->GetDataY(), (float)(uiLoadTicks - uiBefore) / 1000.0f, uiHours, uiMinutes, uiSeconds);
    appCalendar.Update(120.0f);
    g_processManager.ChangeProcessLevelTempList();
    g_processManager.UpdateProcessLists();
    g_processManager.ChangeProcessLevelTempList();
    switch (aiOptions)
    {
    case 4:
    case 5:
        pSaveLoadGame->TestAllCells(aiOptions);
        break;
    }
}

// GLOBAL PC1.2.1 0x00B06A2C XB1.2.1 0x82A704CC PC1.2 0x00B06A2C PC1.1 0x00AEF1F0 PC1.0 0x00AD84C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> uGridsToLoad;

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00441D50 XB1.2.1 0x8215ABE8 PC1.2 0x00441FF0 PC1.1 0x0043BA00 PC1.0 0x0043BA20 XB1.0 ?.
void TES::CullGridCells(bool abDisable, NiPoint3* apPos)
{
    if (!pDataHandler)
        return;
    if (((bhkWorld*)TESObjectCELL::ExteriorWorld()))
    {
        if (abDisable)
            ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StartBatchingRemovals();
        else
            ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StartBatchingAdds();
    }
    for (int y = 0; y < uGridsToLoad.UInt(); y++)
    {
        for (int x = 0; x < uGridsToLoad.UInt(); x++)
        {
            GridCell* ppCell = pGridCellA->Get(y, x);
            TESObjectCELL* pCell = ppCell->pCell;
            if (abDisable)
            {
                if (pCell && pCell->cCellState == 6)
                    pCell->Detach();
                ppCell->pWater->Hide();
            }
            else if (pCell && pCell->cCellState == 3)
            {
                pGridCellA->AttachToWorld(pObjRoot, y, x);
                pCell->AttachModels(false);
            }
        }
    }
    if (((bhkWorld*)TESObjectCELL::ExteriorWorld()))
    {
        if (abDisable)
            ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StopBatchingRemovals(false);
        else
            ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StopBatchingAdds(false);
    }
    if (!abDisable)
    {
        g_processManager.HandleInvalidPositions();
        if (TESWaterSystem::GetWaterEnabled())
            pWaterSystem->UpdateWaterDepth();
    }
    NiNode* pLODroot = pObjLandRoot->GetParent();
    if (pLODroot)
        pLODroot->SetAppCulled(abDisable);
    pObjLandRoot->Update(0.0f, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004430F0 XB1.2.1 0x82160F80 PC1.2 0x00443390 PC1.1 0x0043D500 PC1.0 0x0043D510 XB1.0 ?.
void TES::InitModelsToLoad(MODEL_COUNT_TYPE aeType)
{
    UInt32 imodelsToLoad = 0;
    UInt32 uiHalf = uGridsToLoad.uValue.u >> 1;
    SInt32 icellX = iCurrentGridX - uiHalf;
    SInt32 icellY = iCurrentGridY - uiHalf;
    for (int x = 0; x < uGridsToLoad.UInt(); x++)
    {
        for (int y = 0; y < uGridsToLoad.UInt(); y++)
        {
            switch (aeType)
            {
            case MODEL_COUNT_PRELOAD:
                if (pGridCellA->GetAttached(x, y))
                    continue;
                break;
            case MODEL_COUNT_NO_GRID_CELL:
                if (pGridCellA->Get(x, y))
                    continue;
                break;
            }
            if (!GetWorldSpace())
                continue;
            TESObjectCELL* pcell = pWorldSpace->LoadCell(icellX + x, icellY + y);
            if (!pcell)
            {
                TESWorldSpace* pWorld = pWorldSpace;
                pcell = pDataHandler->GetCellFromCellCoord(icellX + x, icellY + y, pWorld, 1);
            }
            if (pcell && !pcell->GetLoaded())
                imodelsToLoad += pcell->GetReferenceCount();
        }
    }
    if (imodelsToLoad)
        ShowLoadingMenu(true, 0, 0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00440E60 XB1.2.1 0x82161B48 PC1.2 0x00441100 PC1.1 0x0043B3A0 PC1.0 0x0043B3C0 XB1.0 ?.
void TES::AddTempDebugObject(NiAVObject* apObject, float afTime)
{
    if (!apObject)
        return;
    BSTempNode* pn = new BSTempNode(afTime);
    pn->AttachChild(apObject, true);
    pTempNodeManager->AttachChild(pn, true);
    pn->UpdateEffects();
    pn->UpdateProperties();
}

// Moves a cell to the front of the interior cell buffer, unloading the oldest one when it is new.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline SInt32 TES::GetIndexInBuffer(TESObjectCELL* apCell) const
{
    UInt32 i = 0;
    for (; i >= 0 && i < iInteriorBufferSize.uValue.u; ++i)
    {
        if (pInteriorBuffer[i] == apCell)
            break;
    }
    return i;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0043FD70 XB1.2.1 0x8215E790 PC1.2 0x00440010 PC1.1 0x0043AAD0 PC1.0 0x0043AAF0 XB1.0 ?.
void TES::AddToInteriorBuffer(TESObjectCELL* apCell)
{
    if (IsInteriorBuffered(apCell))
    {
        for (UInt32 i = 0; i >= 0 && i < static_cast<UInt32>(iInteriorBufferSize); ++i)
        {
            if (pInteriorBuffer[i] == apCell)
            {
                while (i)
                {
                    pInteriorBuffer[i] = pInteriorBuffer[i - 1];
                    --i;
                }
                pInteriorBuffer[0] = apCell;
                break;
            }
        }
    }
    else
    {
        SInt32 iLast = static_cast<SInt32>(iInteriorBufferSize) - 1;
        for (SInt32 i = iLast; i >= 0; i--)
        {
            if (i == iLast && pInteriorBuffer[i])
                pDataHandler->UnloadCell(pInteriorBuffer[i]);
            if (i)
                pInteriorBuffer[i] = pInteriorBuffer[i - 1];
            else
            {
                pInteriorBuffer[i] = 0;
            }
        }
        pInteriorBuffer[0] = apCell;
    }
}

// Compiled-out marker around the world space change.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004431F0 XB1.2.1 0x821615E8 PC1.2 0x00443490 PC1.1 0x0043D600 PC1.0 0x0043D610 XB1.0 ?.
void TES::SetWorldSpace(TESWorldSpace* apWorldSpace)
{
    if (!apWorldSpace || pWorldSpace == apWorldSpace)
        return;
    SetDeviceThreadMode(3);
    if (bPreemptivelyUnloadCells.uValue.b)
    {
        if (GetInterior())
            DetachGridCells();
        UInt32 inumFreedCells = FreeExteriorBuffer(true, pWorldSpace);
        if (!GetInterior())
            inumFreedCells += FreeInteriorBuffer(true);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (inumFreedCells)
#else
        bool btexfreed = TESLandTexture::AttemptFreeAllLandTextures();
        if (inumFreedCells || btexfreed)
#endif
            CleanUpUnusedTextures(false);
    }
    appMain->ClearMemoryPassesRun();
    pWorldSpace = apWorldSpace;
    DetachGridCells();
    iCurrentGridX = 0x7FFFFFFF;
    iCurrentGridY = 0x7FFFFFFF;
    iCurrentQueuedX = 0x7FFFFFFF;
    iCurrentQueuedY = 0x7FFFFFFF;
    iSaveGridX = 0x7FFFFFFF;
    iSaveGridY = 0x7FFFFFFF;
    for (BSSimpleList<TESWorldSpace*>* pworldSpaces = pDataHandler->GetWorldSpaceList(); pworldSpaces; pworldSpaces = pworldSpaces->m_pkNext)
    {
        if (!pworldSpaces)
            continue;
        if (((TESWorldSpace*)pworldSpaces->m_item)->GetTerrainLODManager() && pworldSpaces->m_item == apWorldSpace)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            ;
#else
            ((TESWorldSpace*)pworldSpaces->m_item)->GetTerrainLODManager()->InitLODLand();
#endif
        else if (((TESWorldSpace*)pworldSpaces->m_item)->GetTerrainLODManager() && pworldSpaces->m_item != apWorldSpace)
            ((TESWorldSpace*)pworldSpaces->m_item)->GetTerrainLODManager()->UnloadAllLOD();
    }
    Interface::PreloadWorldMap();
    SetDeviceThreadMode(2);
}

// Set while the frame scripts run.
// GLOBAL PC1.2.1 0x00B33A58 XB1.2.1 ? PC1.2 0x00B33A58 PC1.1 0x00AED48C PC1.0 0x00AD7434 XB1.0 ?. Name src: inferred
bool g_bRunningScripts;

// Runs the quest, cell and queued reference scripts of the frame.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004402F0 XB1.2.1 0x8215EFA0 PC1.2 0x00440590 PC1.1 0x0043C5E0 PC1.0 0x0043C5F0 XB1.0 ?.
void TES::RunScripts()
{
    if (g_bRunningScripts || !Script::GetProcessScripts())
        return;
    g_bRunningScripts = true;
    for (BSSimpleList<TESQuest*>* pQuestList = pDataHandler->GetQuestList(); pQuestList; )
    {
        TESQuest* pQuest = (TESQuest*)pQuestList->m_item;
        pQuestList = pQuestList->m_pkNext;
        if (pQuest && pQuest->GetEnabled())
            pQuest->RunScript();
    }
    if (pInteriorCell)
        pInteriorCell->RunScripts(false, false);
    else
    {
        bool bDone = false;
        for (UInt32 x = 0; x < uGridsToLoad.UInt(); x++)
        {
            for (UInt32 y = 0; y < uGridsToLoad.UInt(); y++)
            {
                TESObjectCELL* pGridCell = pGridCellA->Get(x, y)->pCell;
                if (pGridCell && pGridCell->GetAttached() && pGridCell->RunScripts(false, false))
                {
                    bDone = true;
                    break;
                }
            }
            if (bDone)
                break;
        }
    }
    BSSimpleList<TESObjectREFR*>* plist = pRunScriptOnceRefList;
    if (plist)
    {
        pRunScriptOnceRefList = 0;
        for (BSSimpleList<TESObjectREFR*>* ptempList = plist; ptempList; ptempList = ptempList->m_pkNext)
        {
            TESObjectREFR* pref = ptempList->m_item;
            if (pref)
                pref->RunScript();
        }
        plist->RemoveAll();
        delete plist;
    }
    Script::DisablePendingDisabledReferences();
    g_bRunningScripts = false;
}

// Load priority of a cell from its grid distance to the given position, or to
// GLOBAL PC1.2.1 0x00B33A60 XB1.2.1 ? PC1.2 0x00B33A60 PC1.1 0x00AED488 PC1.0 0x00AD7430 XB1.0 ? `TES::GetCellPriority'::`2'::elastPriority. Name src: OR PDB
// GLOBAL PC1.2.1 0x00B33A64 XB1.2.1 ? PC1.2 0x00B33A64 PC1.1 0x00AED484 PC1.0 0x00AD742C XB1.0 ? `TES::GetCellPriority'::`2'::plastCell. Name src: OR PDB
// the current cell. The last result is cached.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00440C80 XB1.2.1 0x82161928 PC1.2 0x00440F20 PC1.1 0x0043B290 PC1.0 0x0043B2B0 XB1.0 ?.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
IO_TASK_PRIORITY TES::GetCellPriority(TESObjectCELL* apCell, NiPoint3* apPos)
{
    static IO_TASK_PRIORITY elastPriority;
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00440C80 XB1.2.1 0x82161928 PC1.2 0x00440F20 PC1.1 0x0043B290 PC1.0 0x0043B2B0 XB1.0 ?.
UInt8 TES::GetCellPriority(TESObjectCELL* apCell, NiPoint3* apPos)
{
    static UInt8 elastPriority;
#endif
    static TESObjectCELL* plastCell;
    if (plastCell == apCell)
        return elastPriority;
    SInt32 igridX;
    SInt32 igridY;
    if (apCell->GetInterior())
    {
        igridX = uGridsToLoad.UInt() >> 1;
        igridY = uGridsToLoad.UInt() >> 1;
    }
    else if (apPos)
    {
        igridX = apCell->GetDataX() - ((FastFloatToInt(apPos->x) >> 12) - (uGridsToLoad.UInt() >> 1));
        igridY = apCell->GetDataY() - ((FastFloatToInt(apPos->y) >> 12) - (uGridsToLoad.UInt() >> 1));
    }
    else
    {
        igridX = apCell->GetDataX() - (iCurrentGridX - (uGridsToLoad.UInt() >> 1));
        igridY = apCell->GetDataY() - (iCurrentGridY - (uGridsToLoad.UInt() >> 1));
    }
    SInt32 igridPriorityX = igridX - (uGridsToLoad.UInt() >> 1);
    SInt32 igridPriorityY = igridY - (uGridsToLoad.UInt() >> 1);
    UInt8 ucDist;
    if (igridPriorityX > igridPriorityY)
        ucDist = abs(igridPriorityX) * 10 + 10;
    else
        ucDist = abs(igridPriorityY) * 10 + 10;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: near cells were queued at priority 10 and the rest at 40.
    elastPriority = ucDist <= 20 ? 10 : 40;
#else
    if (ucDist <= 20)
        ucDist = 20;
    else
        ucDist = 40;
    switch (ucDist)
    {
    case 10:
        elastPriority = IO_TASK_PRIORITY_CRITICAL;
        break;
    case 20:
        elastPriority = IO_TASK_PRIORITY_VERY_HIGH;
        break;
    case 30:
        elastPriority = IO_TASK_PRIORITY_HIGH;
        break;
    case 40:
        elastPriority = IO_TASK_PRIORITY_MID;
        break;
    case 50:
        elastPriority = IO_TASK_PRIORITY_LOW;
        break;
    }
#endif
    plastCell = apCell;
    return elastPriority;
}

// Debug cell test: visits every exterior cell of every worldspace, then every interior cell.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00444840 XB1.2.1 0x82162740 PC1.2 0x00444AE0 PC1.1 0x0043ED80 PC1.0 0x0043ED90 XB1.0 ?.
void TES::RunCellTest(UInt32 aiOptions)
{
    bRunningCellTests = true;
    PlayerCharacter::SetGodMode(true);
    SendProgramFlowMessage("Running Cell Test");
    Interface::EmergencyCloseAllMenusAndBreakStuff();
    UInt32 icellTestStartTime = GetTickCount();
    for (BSSimpleList<TESWorldSpace*>* plist = pDataHandler->GetWorldSpaceList(); plist && !plist->IsEmpty(); plist = plist->m_pkNext)
    {
        TESWorldSpace* pworld = (TESWorldSpace*)plist->m_item;
        if (!pworld)
            continue;
        SetWorldSpace(pworld);
        SInt32 iminX = (SInt32)pworld->GetMinimumXCoord() >> 12;
        SInt32 iminY = (SInt32)pworld->GetMinimumYCoord() >> 12;
        SInt32 imaxX = (SInt32)pworld->GetMaximumXCoord() >> 12;
        SInt32 imaxY = (SInt32)pworld->GetMaximumYCoord() >> 12;
        const char* pcName = pworld->GetFullName();
        if (!pcName || !strlen(pcName))
            pcName = pworld->GetFormEditorID();
        SendProgramFlowMessage("Starting world %08X %s with bounds (%i,%i) to (%i,%i)", pworld->GetFormID(), pcName, iminX, iminY, imaxX, imaxY);
        for (SInt32 x = iminX; x < imaxX; x += uGridsToLoad.uValue.u)
        {
            for (SInt32 y = iminY; y < imaxY; y += uGridsToLoad.uValue.u)
            {
                TESObjectCELL* cell = pworld->GetCellFromCellCoord(x, y);
                if (cell || (cell = pworld->LoadCell(x, y)) != 0)
                    TestCell(cell, aiOptions, icellTestStartTime);
            }
        }
    }
    pDataHandler->SortInteriorCells();
    UInt32 iinteriorCount = pDataHandler->GetInteriorCellCount();
    for (UInt32 i = 0; i < iinteriorCount; i++)
    {
        TESObjectCELL* pcell = pDataHandler->GetInteriorCellByIndex(i);
        TestCell(pcell, aiOptions, icellTestStartTime);
    }
    bRunningCellTests2 = false;
}

extern SettingT<INISettingCollection> uGridsToLoad;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00441EF0 XB1.2.1 0x8215BD08 PC1.2 0x00442190 PC1.1 0x0043BD20 PC1.0 0x0043BD40 XB1.0 ?.
void TES::AttachModel(TESObjectREFR* apRef, TESObjectCELL* apCell, NiAVObject* apObject, bool abMoved)
{
    if (!apRef)
        return;
    CleanTemp3D(apRef);
    UInt8 type = apRef->GetObjectReference()->GetFormType();
    if (!apRef->GetDelete() && !apRef->GetDisabled() && type == 0x0A)
    {
        AudioManager* paudio = appMain->GetAudioManager();
        if (paudio)
        {
            UInt32 uiRefID = apRef->GetFormID();
            float* pPos = ((float*)&apRef->GetLocationOnReference());
            paudio->SpawnSoundReference(*(NiPoint3*)pPos, (TESSound*)apRef->GetObjectReference(), uiRefID, false, true);
        }
    }
    if (!apRef->GetDelete() && !apRef->GetDisabled() && type == 0x12)
    {
        AudioManager* paudio = appMain->GetAudioManager();
        ExtraDataList* pExtra = apRef->GetExtra();
        TESGameSoundHandle* phandle = pExtra->GetSound();
        if (phandle)
            phandle->Play(true);
        else if (paudio)
        {
            TESSound* pBaseSound = static_cast<TESObjectACTI*>(apRef->GetObjectReference())->GetLoopingSound();
            float* pPos = ((float*)&apRef->GetLocationOnReference());
            pExtra->SetSound(paudio->SpawnSoundReference(*(NiPoint3*)pPos, pBaseSound, 0, true, true));
        }
    }
    if (!apRef->GetDelete() && !apRef->GetDisabled() && type == 0x18 && !apRef->GetDestroyed()
        && static_cast<TESObjectDOOR*>(apRef->GetObjectReference())->GetLoopSound())
    {
        AudioManager* paudio = appMain->GetAudioManager();
        ExtraDataList* pExtra = apRef->GetExtra();
        TESGameSoundHandle* phandle = pExtra->GetSound();
        if (phandle)
            phandle->Play(true);
        else if (paudio)
        {
            TESSound* pBaseSound = static_cast<TESObjectDOOR*>(apRef->GetObjectReference())->GetLoopSound();
            float* pPos = ((float*)&apRef->GetLocationOnReference());
            pExtra->SetSound(paudio->SpawnSoundReference(*(NiPoint3*)pPos, pBaseSound, 0, true, false));
        }
    }
    if (!apRef->GetDelete() && !apRef->GetDisabled() && type == 0x1A && !apRef->GetDestroyed()
        && ((TESObjectLIGH*)apRef->GetObjectReference())->m_pSound)
    {
        AudioManager* paudio = appMain->GetAudioManager();
        ExtraDataList* pExtra = apRef->GetExtra();
        TESGameSoundHandle* phandle = pExtra->GetSound();
        if (phandle)
            phandle->Play(true);
        else if (paudio)
        {
            TESSound* pBaseSound = ((TESObjectLIGH*)apRef->GetObjectReference())->m_pSound;
            float* pPos = ((float*)&apRef->GetLocationOnReference());
            pExtra->SetSound(paudio->SpawnSoundReference(*(NiPoint3*)pPos, pBaseSound, 0, true, true));
        }
    }
    if (!(UInt8)CanAttach3D(apRef))
        return;
    if (!abMoved)
        PreCloneMove(apRef);
    NiNode* pObj = (NiNode*)apObject;
    if (pObj)
    {
        if (!apRef->m_spData3D)
            apRef->Set3DSimple(pObj);
    }
    else
        pObj = (NiNode*)apRef->Load3D();
    if (pObj)
    {
        if (type == 0x25)
        {
            NiNode* pParent = pObj->GetParent();
            if (pParent)
                pParent->DetachChild(pObj);
        }
        else
        {
            apCell->Load3D();
            (BSShaderManager::GetShadowSceneNode(0))->AddObject(pObj);
            apCell->AttachReference3DToQuad(apRef);
            apRef->UpdateReference3D();
            if (!pInteriorCell && !pSaveLoadGame->GetLoading() && !Interface::IsMenuIDVisible(Interface::eLoadingMenu, 0))
                pPlayer->AddConflictingObject(apRef);
            if (apRef->IsActor())
                ((Actor*)apRef)->HandleInvalidPosition();
            if (type == 0x1A)
                ((TESObjectLIGH*)apRef->GetObjectReference())->FixGravity(apRef->GetAngleOnReference());
            else
            {
                bool bdidLock = false;
                if (ShadowSceneNode::bEnableSSNCrit)
                {
                    ShadowSceneNode::SSNCrit.Lock();
                    bdidLock = true;
                }
                BSShaderManager::GetShadowSceneNode(0)->UpdateQueuedObjectLightingList(pObj, 0);
                if (bdidLock)
                    ShadowSceneNode::SSNCrit.Unlock();
            }
        }
    }
    apRef->InitScript();
    if (!pSaveLoadGame->GetLoading())
    {
        Script::InitActionList(apRef, apRef->GetExtra());
        Script::SetActionFlag(apRef, apRef->GetExtra(), 0x1000);
    }
    if (type == 0x1E)
    {
        TESObjectTREE* ptree = dynamic_cast<TESObjectTREE*>(apRef->GetObjectReference());
        if (ptree)
        {
            NiPoint2 kSize = ptree->GetBillboardSize();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            if (kSize.x > 200.0f && kSize.y > 200.0f)
#else
            if (kSize.x > 200.0 && kSize.y > 200.0)
#endif
        {
            double dScale = apRef->GetScale();
            float* pPos = ((float*)&apRef->GetLocationOnReference());
            apCell->PlaceCanopyShadow(*(NiPoint3*)pPos, (SInt32)(ptree->GetShadowRadius() * dScale), 1.0f);
        }
        }
    }
    if (apRef->IsActor())
    {
        ((Actor*)apRef)->UpdateAlpha();
        if (apRef != pPlayer)
            SetReferenceIDOnScenegraph((NiNode*)(NiAVObject*)apRef->m_spData3D, apRef->GetFormID());
    }
}

// Loads the cells of the grid around the center cell.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00444340 XB1.2.1 0x8215CFF8 PC1.2 0x004445E0 PC1.1 0x0043E750 PC1.0 0x0043E760 XB1.0 ?.
void TES::GridArrayLoad()
{
    SInt32 icellX = iCurrentGridX - (uGridsToLoad.UInt() >> 1);
    SInt32 icellY = iCurrentGridY - (uGridsToLoad.UInt() >> 1);
    SInt32 icellsLoaded = 0;
    bool bFirstLoad = false;
    if (Interface::GetLoadingMenuVisible())
        bFirstLoad = true;
    bool bshowLoadingBar = Interface::GetLoadingMenuVisible();
    if (TESTerrainLODManager::IsLandLODEnabled())
        pGridDistantA->UpdateDistant3DForWorld(GetWorldSpace());
#ifdef VIBLIVION
    FpsUnlock::SubMark(FpsUnlock::SUB_GRID_DISTANT);
#endif
    pSaveLoadGame->SetDeferInitForms(true);
    if (TESObjectCELL::ExteriorWorld())
        ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StartBatchingAdds();
    for (SInt32 x = 0; x < uGridsToLoad.UInt(); x++)
    {
        for (SInt32 y = 0; y < uGridsToLoad.UInt(); y++)
        {
#ifdef VIBLIVION
            if (!pGridCellA->GetAttached(x, y))
            {
                TESObjectCELL* pold = GetWorldSpace() ? pDataHandler->GetCellFromCellCoord(icellX + x, icellY + y, GetWorldSpace(), 0) : 0;
                FpsUnlock::SubCount(FpsUnlock::SUBC_CELL_ATTACH);
                if (!pold || pold->GetState() < TESObjectCELL::CS_LOADED)
                    FpsUnlock::SubCount(FpsUnlock::SUBC_CELL_SYNC);
            }
#endif
            LoadGridCell(x, y, icellX + x, icellY + y);
            TESObjectCELL* pcell = pDataHandler->GetCellFromCellCoord(icellX + x, icellY + y, GetWorldSpace(), 0);
            if (tes->IsBuffered(pcell))
                AddToBuffer(pcell);
            if (bshowLoadingBar || (pSaveLoadGame->GetLoading() && pSaveLoadGame->GetSaveGameLoading()))
            {
                icellsLoaded++;
                float fpercent = (float)icellsLoaded / (float)(uGridsToLoad.UInt() * uGridsToLoad.UInt()) * 100.0f;
                if (pSaveLoadGame->GetLoading() && pSaveLoadGame->GetSaveGameLoading())
                    pSaveLoadGame->UpdateLoadingSequence(1, fpercent);
                else
                    Interface::LoadingPercent(Interface::eLoadingCellGrid, fpercent);
            }
        }
    }
#ifdef VIBLIVION
    FpsUnlock::SubMark(FpsUnlock::SUB_GRID_LOADCELL);
#endif
    if (TESObjectCELL::ExteriorWorld())
        ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StopBatchingAdds(false);
    pSaveLoadGame->SetDeferInitForms(false);
#ifdef VIBLIVION
    FpsUnlock::SubMark(FpsUnlock::SUB_GRID_HAVOK);
#endif
    if (pSaveLoadGame->GetInitArrayExists())
    {
        bool bLoading = pSaveLoadGame->GetLoading();
        bool bFlag = pSaveLoadGame->GetLoadingTempRefs();
        pSaveLoadGame->SetLoading(true);
        pSaveLoadGame->SetLoadingTempRefs(true);
        pSaveLoadGame->InitForms(0, 0, false);
        pSaveLoadGame->LoadQueuedData(0);
        pSaveLoadGame->SetLoadingTempRefs(bFlag);
        pSaveLoadGame->SetLoading(bLoading);
    }
    if (TESObjectCELL::ExteriorWorld())
        ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StartBatchingAdds();
    for (SInt32 x = 0; x < uGridsToLoad.UInt(); x++)
    {
        for (SInt32 y = 0; y < uGridsToLoad.UInt(); y++)
        {
            if (!GetWorldSpace())
                continue;
            TESObjectCELL* pcell = pDataHandler->GetCellFromCellCoord(icellX + x, icellY + y, GetWorldSpace(), 0);
            if (!pcell)
                continue;
            if (pcell->GetState() == 5)
            {
                pcell->AttachModels(!bFirstLoad);
                AddToBuffer(pcell);
                NiNode* pRoot = (NiNode*)pcell->Load3D();
                pRoot->UpdateProperties();
                pRoot->UpdateEffects();
                pObjLandRoot->UpdateProperties();
                pObjLandRoot->UpdateEffects();
                if (!pRoot->GetChildCount())
                    pRoot->Update(0.0f, false);
            }
            GetLastLoadedExteriors()->AddHead(pcell);
        }
    }
    if (TESObjectCELL::ExteriorWorld())
        ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StopBatchingAdds(false);
#ifdef VIBLIVION
    FpsUnlock::SubMark(FpsUnlock::SUB_GRID_ATTACH);
#endif
    g_spCanopyShadowMaskTexture = 0;
    GridCellArray::SetRecreateCanopyShadowMaskTexture(true);
}

extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bBackgroundCellLoads;

#ifdef VIBLIVION
static bool s_bQuestUpdateNextFrame;  // a grid step left the quest target update to the next frame

// [General] fGridPrefetchSeconds: queue the next grid row this long ahead along the player's motion (0 = off).
SettingT<INISettingCollection> fGridPrefetchSeconds("fGridPrefetchSeconds:General", 2.0f);
static NiPoint3 s_kPrefetchLastPos;
static LONGLONG s_iPrefetchLastTime;
static float s_afPrefetchVel[2];

// UpdateCurrentGridCell's queueing check on the predicted position; the queue state is left for the normal check.
void TES::PrefetchGridRow(const NiPoint3* apPos, float afLoadDistance, double afHalf)
{
    LARGE_INTEGER inow;
    QueryPerformanceCounter(&inow);
    LARGE_INTEGER ifreq;
    QueryPerformanceFrequency(&ifreq);
    float fdt = s_iPrefetchLastTime ? (float)((double)(inow.QuadPart - s_iPrefetchLastTime) / (double)ifreq.QuadPart) : 0.0f;
    if (fdt > 0.0f && fdt < 0.5f)
    {
        // Smoothed velocity; a jump (teleport) resets it.
        float vx = (apPos->x - s_kPrefetchLastPos.x) / fdt, vy = (apPos->y - s_kPrefetchLastPos.y) / fdt;
        if (vx * vx + vy * vy > 20000.0f * 20000.0f)
            vx = vy = 0.0f;
        float fk = fdt / (fdt + 0.25f);
        s_afPrefetchVel[0] += (vx - s_afPrefetchVel[0]) * fk;
        s_afPrefetchVel[1] += (vy - s_afPrefetchVel[1]) * fk;
    }
    else
        s_afPrefetchVel[0] = s_afPrefetchVel[1] = 0.0f;
    s_kPrefetchLastPos = *apPos;
    s_iPrefetchLastTime = inow.QuadPart;
    float ft = fGridPrefetchSeconds.uValue.f;
    if (ft <= 0.0f || (s_afPrefetchVel[0] == 0.0f && s_afPrefetchVel[1] == 0.0f))
        return;
    SInt32 ix = FastFloatToInt(apPos->x + s_afPrefetchVel[0] * ft);
    SInt32 iy = FastFloatToInt(apPos->y + s_afPrefetchVel[1] * ft);
    float fdx = afLoadDistance - abs((SInt32)(ix - 4096u * iCurrentGridX - 2048u));
    float fdy = afLoadDistance - abs((SInt32)(iy - 4096u * iCurrentGridY - 2048u));
    if (!(fdx < afHalf || fdy < afHalf))
        return;
    SInt32 ihalfgrid = (SInt32)(uGridsToLoad.uValue.u >> 1);
    SInt32 ideltax = (ix >> 12) - iCurrentQueuedX;
    SInt32 ideltay = (iy >> 12) - iCurrentQueuedY;
    if (abs(ideltax) > 1 || abs(ideltay) > 1)
        return;
    SInt32 iqueuex = iCurrentQueuedX + (ihalfgrid + 1) * ideltax;
    SInt32 iqueuey = iCurrentQueuedY + (ihalfgrid + 1) * ideltay;
    for (SInt32 i = -ihalfgrid; i <= ihalfgrid; ++i)
    {
        if (ideltax)
            pExteriorCellLoader->QueueCellLoad(pWorldSpace, iqueuex, iCurrentQueuedY + i);
        if (ideltay)
            pExteriorCellLoader->QueueCellLoad(pWorldSpace, iCurrentQueuedX + ideltax + i, iqueuey);
    }
    if (ideltax && ideltay)
        pExteriorCellLoader->QueueCellLoad(pWorldSpace, iqueuex, iqueuey);
}
#endif

// Follows the player across the exterior grid.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00444FB0 XB1.2.1 0x8215C660 PC1.2 0x00445250 PC1.1 0x0043FD70 PC1.0 0x0043FDE0 XB1.0 ?.
SInt32 TES::UpdateCurrentGridCell(const NiPoint3* apPos, bool abAllowPartialRemovals)
{
    listLastLoadedExteriors.RemoveAll();
    if (!pDataHandler)
        return false;
#ifdef VIBLIVION
    if (s_bQuestUpdateNextFrame)
    {
        s_bQuestUpdateNextFrame = false;
        if (!pSaveLoadGame->GetLoading())
            pPlayer->CheckForQuestTargetUpdate(pPlayer);
    }
#endif
    if (iCurrentGridX == 0x7FFFFFFF || iCurrentGridY == 0x7FFFFFFF)
    {
        if (apPos)
        {
            iCurrentGridX = FastFloatToInt(apPos->x) >> 12;
            iCurrentGridY = FastFloatToInt(apPos->y) >> 12;
            iCurrentQueuedX = iCurrentGridX;
            iCurrentQueuedY = iCurrentGridY;
        }
        ShowLoadingMenu(true, false, 0);
        InitGridCells(apPos, false);
        return true;
    }
    SInt32 ix = FastFloatToInt(apPos->x);
    SInt32 iy = FastFloatToInt(apPos->y);
    SInt32 iOffsetX = (SInt32)(ix - 4096u * iCurrentGridX - 2048u);
    SInt32 iOffsetY = (SInt32)(iy - 4096u * iCurrentGridY - 2048u);
    float floadDistance = 4096.0f;
    if (uGridsToLoad.uValue.u == 3)
        floadDistance = 3072.0f;
    fCell_delta_x = floadDistance - abs(iOffsetX);
    fCell_delta_y = floadDistance - abs(iOffsetY);
    if (fCell_delta_x > 0.0f && fCell_delta_y > 0.0f && !pSaveLoadGame->GetSaveGameLoading())
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (bBackgroundCellLoads.uValue.b && !pSaveLoadGame->GetLoading())
        {
            // 1.0/1.1 flush the finished background cell and distant LOD loads before the interior check.
            pExteriorCellLoader->PostProcessFinishedTasks();
            if (TESTerrainLODManager::IsLandLODEnabled() && !Interface::GetLoadingMenuVisible())
                pDistantLODLoader->PostProcessFinishedTasks();
            if (pInteriorCell)
                return false;
#else
        if (bBackgroundCellLoads.uValue.b && !pSaveLoadGame->GetLoading() && !pInteriorCell)
        {
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            double fHalf = floadDistance * 0.5f;
#else
            double fHalf = floadDistance * 0.5;
#endif
            SInt32 icellx = ix >> 12;
            SInt32 icelly = iy >> 12;
            if (fCell_delta_x < fHalf || fCell_delta_y < fHalf)
            {
                UInt32 ihalfgrid = uGridsToLoad.uValue.u >> 1;
                SInt32 iqueuex = iCurrentQueuedX;
                SInt32 ideltax = icellx - iqueuex;
                if (ideltax)
                {
                    iqueuex += (ihalfgrid + 1) * ideltax;
                    for (SInt32 i = -(SInt32)ihalfgrid; i <= (SInt32)ihalfgrid; ++i)
                        pExteriorCellLoader->QueueCellLoad(pWorldSpace, iqueuex, iCurrentQueuedY + i);
                    iCurrentQueuedX = icellx;
                }
                SInt32 iRow = iCurrentQueuedY;
                SInt32 ideltay = icelly - iRow;
                if (ideltay)
                {
                    iRow += (ihalfgrid + 1) * ideltay;
                    for (SInt32 i = -(SInt32)ihalfgrid; i <= (SInt32)ihalfgrid; ++i)
                        pExteriorCellLoader->QueueCellLoad(pWorldSpace, iCurrentQueuedX + i, iRow);
                    iCurrentQueuedY = icelly;
                }
                if (ideltax && ideltay)
                    pExteriorCellLoader->QueueCellLoad(pWorldSpace, iqueuex, iRow);
            }
#ifdef VIBLIVION
            PrefetchGridRow(apPos, floadDistance, fHalf);
#endif
        }
        return false;
    }
    bool bmenudisplayed = Interface::GetLoadingMenuVisible();
    if (!bmenudisplayed && pExteriorCellLoader->QueuedCellCount())
    {
        ShowLoadingMenu();
        bmenudisplayed = true;
    }
#ifdef VIBLIVION
    FpsUnlock::SubMark(FpsUnlock::SUB_START);
#endif
    pIOManager->Pause();
    pExteriorCellLoader->PostProcessFinishedTasks();
#ifdef VIBLIVION
    FpsUnlock::SubMark(FpsUnlock::SUB_GRID_POSTPROCESS);
#endif
    SInt32 icellx = ix >> 12;
    SInt32 icelly = iy >> 12;
    if (pSaveLoadGame->GetSaveGameLoading() && (((pSaveLoadGame->m_iSaveLoadStates & 0x80000) ? true : false)))
    {
        icellx = iCurrentGridX;
        icelly = iCurrentGridY;
    }
    SInt32 ideltax = icellx - iCurrentGridX;
    SInt32 ideltay = icelly - iCurrentGridY;
    iCurrentGridX = icellx;
    iCurrentGridY = icelly;
    iCurrentQueuedX = icellx;
    iCurrentQueuedY = icelly;
    pExteriorCellLoader->CancelGrid(icellx, icelly);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.0/1.1 have no grid array centre.
    BSShaderManager::kGridArrayCenter = BSShaderManager::kOldGridArrayCenter;
    NiPoint2 kCenter;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    kCenter.x = (iCurrentGridX + 0.5f) * 4096.0;
    kCenter.y = (iCurrentGridY + 0.5f) * 4096.0;
#else
    kCenter.x = (iCurrentGridX + 0.5) * 4096.0;
    kCenter.y = (iCurrentGridY + 0.5) * 4096.0;
#endif
    BSShaderManager::kOldGridArrayCenter = kCenter;
    if (BSShaderManager::kGridArrayCenter == NiPoint2::ZERO || abs(ideltax) > 1 || abs(ideltay) > 1)
        BSShaderManager::kGridArrayCenter = kCenter;
    BSShaderManager::kfGriddArrayLerpStart = BSShaderManager::GetTimer(0, 0);
#endif
    if (!pInteriorCell || pSaveLoadGame->GetSaveGameLoading())
    {
        if (bPreemptivelyUnloadCells.uValue.b && FreeInteriorBuffer(true))
            CleanUpUnusedTextures(false);
        appMain->ClearMemoryPassesRun();
        if (!pWorldSpace)
            SetWorldSpace((TESWorldSpace*)pDataHandler->GetWorldSpaceList()->m_item);
        bool bmoveImmediate = false;
        if (abs(ideltax) > 1 || abs(ideltay) > 1)
            bmoveImmediate = true;
        if (((bhkWorld*)TESObjectCELL::ExteriorWorld()))
        {
            if (bmoveImmediate || !abAllowPartialRemovals)
            {
                ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StopBatchingAdds(false);
                ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StopBatchingRemovals(false);
            }
            ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StartBatchingRemovals();
        }
        ((GridArray*)pGridCellA)->SetCenter(icellx, icelly);
        if (((bhkWorld*)TESObjectCELL::ExteriorWorld()))
        {
            if (!bmenudisplayed && bmoveImmediate && pExteriorCellLoader->QueuedCellCount())
            {
                ShowLoadingMenu();
                bmenudisplayed = true;
            }
            if (bmoveImmediate)
                ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StopBatchingRemovals(false);
            else
                ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StopBatchingRemovals(abAllowPartialRemovals);
        }
#ifdef VIBLIVION
        FpsUnlock::SubMark(FpsUnlock::SUB_GRID_DETACH);
#endif
        ((GridArray*)pGridDistantA)->SetCenter(icellx, icelly);
#ifdef VIBLIVION
        FpsUnlock::SubMark(FpsUnlock::SUB_GRID_DISTANT);
#endif
        if (!bmenudisplayed && !AllCellsInGridLoaded())
            ShowLoadingMenu();
        if (abs(ideltax) > 1 || abs(ideltay) > 1)
            InitModelsToLoad(MODEL_COUNT_PRELOAD);
        if (((bhkWorld*)TESObjectCELL::ExteriorWorld()))
            ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StartBatchingAdds();
        GridArrayLoad();
        bUpdateGridString = true;
        if (((bhkWorld*)TESObjectCELL::ExteriorWorld()))
        {
            if (bmoveImmediate)
                ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StopBatchingAdds(false);
            else
                ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StopBatchingAdds(abAllowPartialRemovals);
        }
#ifdef VIBLIVION
        FpsUnlock::SubMark(FpsUnlock::SUB_GRID_HAVOK);
#endif
        CheckForExteriorWater();
#ifdef VIBLIVION
        FpsUnlock::SubMark(FpsUnlock::SUB_GRID_EXTWATER);
        // A normal grid step leaves the quest target paths (A* to the map markers) to the next frame.
        if (!pSaveLoadGame->GetLoading())
        {
            if (abAllowPartialRemovals && !bmoveImmediate)
                s_bQuestUpdateNextFrame = true;
            else
                pPlayer->CheckForQuestTargetUpdate(pPlayer);
        }
#else
        if (!pSaveLoadGame->GetLoading())
            pPlayer->CheckForQuestTargetUpdate(pPlayer);
#endif
#ifdef VIBLIVION
        FpsUnlock::SubMark(FpsUnlock::SUB_GRID_QUEST);
#endif
    }
    CleanUpUnusedTextures(false);
#ifdef VIBLIVION
    FpsUnlock::SubMark(FpsUnlock::SUB_GRID_TEXTURES);
#endif
    MoveWater();
    if (!pInteriorCell)
        TESWaterSystem::UpdateLODWater();
    if (!pSaveLoadGame->GetLoading())
        pWaterSystem->UpdateWaterDepth();
    TESWaterListener::RefreshExteriorWaterHeights();
#ifdef VIBLIVION
    FpsUnlock::SubMark(FpsUnlock::SUB_GRID_WATER);
#endif
    TESTerrainLODManager::UpdateLODTerrain(pPlayer->GetLocationOnReference(), false);
#ifdef VIBLIVION
    FpsUnlock::SubMark(FpsUnlock::SUB_GRID_LODTERRAIN);
#endif
    pIOManager->Resume();
    return true;
}

// Whether the base object models and textures were already listed.
// GLOBAL PC1.2.1 0x00B33A8C XB1.2.1 ? PC1.2 0x00B33A8C PC1.1 0x00AED728 PC1.0 0x00AD76A8 XB1.0 ?. Name src: inferred
bool g_bTestAllCellsListed;
// Mode of the running cell test.
// GLOBAL PC1.2.1 0x00B33A88 XB1.2.1 ? PC1.2 0x00B33A88 PC1.1 0x00AED724 PC1.0 0x00AD76A4 XB1.0 ?. Name src: inferred
SInt32 g_iTestAllCellsMode;
// Whether a cell test runs.
// Worldspace node of the cell test.
// GLOBAL PC1.2.1 0x00B33A84 XB1.2.1 ? PC1.2 0x00B33A84 PC1.1 0x00AED720 PC1.0 0x00AD76A0 XB1.0 ?. Name src: inferred
BSSimpleList<TESWorldSpace*>* g_pTestAllCellsWorld;
// Number of interior cells of the cell test.
// GLOBAL PC1.2.1 0x00B33A80 XB1.2.1 ? PC1.2 0x00B33A80 PC1.1 0x00AED71C PC1.0 0x00AD769C XB1.0 ?. Name src: inferred
UInt32 g_uiTestAllCellsInteriors;
// Whether the cell test enters a new worldspace.
// GLOBAL PC1.2.1 0x00B33A7C XB1.2.1 ? PC1.2 0x00B33A7C PC1.1 0x00AED718 PC1.0 0x00AD7698 XB1.0 ?. Name src: inferred
bool g_bTestAllCellsNewWorld;
// Next interior cell of the cell test.
// GLOBAL PC1.2.1 0x00B33A78 XB1.2.1 ? PC1.2 0x00B33A78 PC1.1 0x00AED714 PC1.0 0x00AD7694 XB1.0 ?. Name src: inferred
UInt32 g_uiTestAllCellsInterior;
// Exterior cell coordinates of the cell test.
// GLOBAL PC1.2.1 0x00B33A74 XB1.2.1 ? PC1.2 0x00B33A74 PC1.1 0x00AED710 PC1.0 0x00AD7690 XB1.0 ?. Name src: inferred
SInt32 g_iTestAllCellsX;
// GLOBAL PC1.2.1 0x00B33A70 XB1.2.1 ? PC1.2 0x00B33A70 PC1.1 0x00AED70C PC1.0 0x00AD768C XB1.0 ?. Name src: inferred
SInt32 g_iTestAllCellsY;
// Number of exterior cells tested.
// GLOBAL PC1.2.1 0x00B33A6C XB1.2.1 ? PC1.2 0x00B33A6C PC1.1 0x00AED708 PC1.0 0x00AD7688 XB1.0 ?. Name src: inferred
UInt32 g_uiTestAllCellsExteriors;

void TES_AppendToFile(const char* apcFile, const char* apcFormat, ...);

// One step of the TestAllCells debug test: with a mode it starts (1, 4, 5 every worldspace, 3 the current
// worldspace, 2 the interiors) or stops (-1) the test; while it runs it loads the next cell, moves the player
// there, unloads it again and logs its vertex count and load time to TestAllCells.xls.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00445DF0 XB1.2.1 0x8215F1B0 PC1.2 0x00446090 PC1.1 0x00440AE0 PC1.0 0x00440B70 XB1.0 ?.
void TES::TestAllCells(SInt32 aiControl, TESFile* apFile)
{
    if (aiControl == 4 || aiControl == 5)
        g_bTestAllCellsListed = true;
    if (aiControl != -1)
    {
    if (aiControl)
    {
        bool bListed = g_bTestAllCellsListed;
        bRunningCellTests = true;
        g_iTestAllCellsMode = aiControl;
        MessageHandler::SetDisableWarningMessageBox(true);
        if (!bListed)
        {
            DeleteFileA("TestAllCells.xls");
            Warning("\r\n\r\n**************** Base Object Models ****************");
            pDataHandler->CheckModels(false);
            Warning("\r\n\r\n**************** Base Object Icons/Textures ****************");
            pDataHandler->CheckIcons();
            g_bTestAllCellsListed = true;
        }
        if ((aiControl == 1 || aiControl == 4 || aiControl == 5) && !g_pTestAllCellsWorld && !g_uiTestAllCellsInteriors)
        {
            g_pTestAllCellsWorld = pDataHandler->GetWorldSpaceList();
            g_bTestAllCellsNewWorld = true;
            pDataHandler->SortInteriorCells();
            g_uiTestAllCellsInteriors = pDataHandler->GetInteriorCellCount();
            g_uiTestAllCellsInterior = 0;
        }
        else if (aiControl == 3)
        {
            if (g_pTestAllCellsWorld && g_pTestAllCellsWorld->m_item == pWorldSpace)
            {
                g_bTestAllCellsNewWorld = true;
                pDataHandler->SortInteriorCells();
                g_uiTestAllCellsInteriors = pDataHandler->GetInteriorCellCount();
                g_uiTestAllCellsInterior = 0;
            }
            else
            {
                for (g_pTestAllCellsWorld = pDataHandler->GetWorldSpaceList(); g_pTestAllCellsWorld; g_pTestAllCellsWorld = g_pTestAllCellsWorld->m_pkNext)
                {
                    if (g_pTestAllCellsWorld->m_item && g_pTestAllCellsWorld->m_item == pWorldSpace)
                        break;
                }
                if (g_pTestAllCellsWorld)
                {
                    g_bTestAllCellsNewWorld = true;
                    pDataHandler->SortInteriorCells();
                    g_uiTestAllCellsInteriors = pDataHandler->GetInteriorCellCount();
                    g_uiTestAllCellsInterior = 0;
                }
            }
        }
        else if (aiControl == 2)
        {
            if (g_pTestAllCellsWorld)
            {
                g_pTestAllCellsWorld = 0;
                g_bTestAllCellsNewWorld = false;
            }
            if (!g_uiTestAllCellsInteriors)
            {
                pDataHandler->SortInteriorCells();
                g_uiTestAllCellsInteriors = pDataHandler->GetInteriorCellCount();
                g_uiTestAllCellsInterior = 0;
            }
        }
    }
    }
    else
    {
        bRunningCellTests = false;
        MessageHandler::SetDisableWarningMessageBox(false);
    }
    if (!bRunningCellTests)
        return;
    long start = clock();
    TESObjectCELL* pcell;
    if (g_bTestAllCellsNewWorld)
    {
        if (g_pTestAllCellsWorld)
        {
            SetWorldSpace((TESWorldSpace*)g_pTestAllCellsWorld->m_item);
            TESWorldSpace* pws = pWorldSpace;
            g_iTestAllCellsX = (SInt32)pws->GetMinimumXCoord() >> 12;
            g_iTestAllCellsY = (SInt32)pws->GetMinimumYCoord() >> 12;
            SInt32 imaxX = (SInt32)pws->GetMaximumXCoord() >> 12;
            SInt32 imaxY = (SInt32)pws->GetMaximumYCoord() >> 12;
            Warning("\r\n\r\n**************** %s (%d,%d) - (%d,%d) ****************", pws->GetFormEditorID(),
                g_iTestAllCellsX, g_iTestAllCellsY, imaxX, imaxY);
        }
        g_bTestAllCellsNewWorld = false;
    }
    if (g_pTestAllCellsWorld)
    {
        pcell = pWorldSpace->LoadCell(g_iTestAllCellsX, g_iTestAllCellsY);
        if (pcell)
            AddToExteriorBuffer(pcell);
        TESWorldSpace* pws = pWorldSpace;
        if (++g_iTestAllCellsY > (SInt32)pws->GetMaximumYCoord() >> 12)
        {
            g_iTestAllCellsY = (SInt32)pws->GetMinimumYCoord() >> 12;
            if (++g_iTestAllCellsX > (SInt32)pws->GetMaximumXCoord() >> 12)
            {
                g_pTestAllCellsWorld = g_pTestAllCellsWorld->m_pkNext;
                if (g_pTestAllCellsWorld)
                    g_bTestAllCellsNewWorld = true;
            }
        }
    }
    else
    {
        if (!g_uiTestAllCellsInterior)
            Warning("\r\n\r\n**************** Interiors ****************");
        pcell = pDataHandler->GetInteriorCellByIndex(g_uiTestAllCellsInterior);
        g_uiTestAllCellsInterior++;
    }
    if (pcell && !pcell->GetDelete() && pcell->GetFirstRefr())
    {
        appCalendar.Update(10.0f);
        NiPoint3 pos = NiPoint3::ZERO;
        if (!pcell->GetInterior())
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            pos = NiPoint3((pcell->GetDataX() << 12) + 2048.0f, (pcell->GetDataY() << 12) + 2048.0f, 0.0f);
#else
            pos = NiPoint3((pcell->GetDataX() << 12) + 2048.0, (pcell->GetDataY() << 12) + 2048.0, 0.0f);
#endif
        }
        if (pcell->GetInterior())
        {
            pcell->LoadAllTempData();
            TESObjectREFR* pfirstRef = pcell->GetFirstRefrType(0x1C, true);
            if (pfirstRef || (pfirstRef = pcell->GetFirstRefr()) != 0)
                pos = pfirstRef->GetLocationOnReference();
            LoadInterior(pcell, &pos);
        }
        else
        {
            if (pInteriorCell)
                LeaveInterior(&pos);
            else
                UpdateCurrentGridCell(&pos, false);
            float z;
            pcell->GetLand()->GetLandHeight(pos, z);
            if (z >= 0.0f)
                pos.z = z;
        }
        pPlayer->PositionPlayer(pos, pPlayer->GetData()->Angle, pcell, 0);
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW);
        long stop = clock();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float time = (stop - start) / 1000.0f;
#else
        float time = (stop - start) / 1000.0;
#endif
        UInt32 ivertCount = NiBSLODNode::RecursiveGetVertexCount(pcell->Get3D(), false);
        tes->listLastLoadedExteriors.RemoveAll();
        if (tes->pInteriorCell)
            tes->DetachGridCells();
        AudioManager* pAudio = appMain->GetAudioManager();
        if (pAudio)
            pAudio->PurgeMovingSounds();
        tes->FreeExteriorBuffer(1, 0);
        tes->FreeInteriorBuffer(1);
        tes->bFadeWhenLoading = true;
        tes->CleanUpUnusedTextures(false);
        appMain->CleanUpMemory(true);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        tes->CleanUpUnusedTextures(false);
#endif
        if (pcell->GetInterior())
        {
            Warning("Cell \"%s\" (Interior) Verts: %d Time: %.1f Lights: %d", pcell->GetFormEditorID(), ivertCount,
                time, pcell->GetLightCount());
            TES_AppendToFile("TestAllCells.xls", "%s\tInterior\t%d\t%.1f\t%d\t%d\t%d\t%d\r\n", pcell->GetFormEditorID(),
                ivertCount, time, pcell->GetLightCount(), 0, 0, 0);
        }
        else
        {
            ++g_uiTestAllCellsExteriors;
            Warning("Cell \"%s\" (%d, %d) Verts: %d Time: %.1f", pcell->GetFormEditorID(), pcell->GetDataX(),
                pcell->GetDataY(), ivertCount, time);
            TES_AppendToFile("TestAllCells.xls", "%s\t%d, %d\t%d\t%.1f\t%d\t%d\t%d\r\n", pcell->GetFormEditorID(),
                pcell->GetDataX(), pcell->GetDataY(), ivertCount, time, 0, 0, 0);
        }
        if (g_iTestAllCellsMode == 4 || g_iTestAllCellsMode == 5)
            pSaveLoadGame->TestAllCells(g_iTestAllCellsMode);
    }
    if (g_uiTestAllCellsInterior >= g_uiTestAllCellsInteriors)
    {
        bRunningCellTests = false;
        g_uiTestAllCellsInteriors = 0;
        MessageHandler::SetDisableWarningMessageBox(false);
        bhkWorld* pew = (bhkWorld*)TESObjectCELL::ExteriorWorld();
        if (pew)
        {
            hkPhysicsSystem* physSys = ((hkWorld*)pew->GethkWorld())->getWorldAsOneSystem();
            char text[MAX_PATH];
            sprintf(text, "RBs = %d, Phantoms = %d\r\n", physSys->getRigidBodies().getSize(),
                physSys->getPhantoms().getSize());
            OutputDebugStringA(text);
            DebugBreak();
        }
    }
}

// Declarations of code that stayed in its original file.
class bhkNiCollisionObject;
typedef void (*TransformChangedFn)(bhkNiCollisionObject*, UInt32);
void KillHavokSystem();
void InitHavokSystem();

extern SettingT<GameSettingCollection> sLoadingArea;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00440C40 XB1.2.1 0x82161588 PC1.2 0x00440EE0 PC1.1 0x0043B1F0 PC1.0 0x0043B210 XB1.0 ?.
void TES::ShowLoadingMenu()
{
    Interface::ShowText(sLoadingArea.uValue.str, 0, 0, 0.1f);
    Interface::PreIdleStuff();
    Interface::Idle();
    Interface::PostIdleStuff();
    TESWaterSystem::SkipNextUpdate();
    appMain->Swap();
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
extern SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed;
extern SettingT<INISettingCollection> uGridsToLoad;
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

// GLOBAL PC1.2.1 0x00B051DC XB1.2.1 0x82A70104 PC1.2 0x00B051DC PC1.1 0x00AED3B8 PC1.0 0x00AD7360 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iExteriorBufferSize;

class NiAVObject;
class TESObjectREFR;

extern SettingT<INISettingCollection> bPrecipitation;

extern TES* tes;


NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);
NiLines* MakeLine(const NiPoint3& aStart, const NiColorA& aStartColor, const NiPoint3& aEnd, const NiColorA& aEndColor);
// Builds a box of the given extents in a colour.

// GLOBAL PC1.2.1 0x00B06530 XB1.2.1 0x82A70264 PC1.2 0x00B06530 PC1.1 0x00AEE620 PC1.0 0x00AD7BD8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fAnimationMult;
// GLOBAL PC1.2.1 0x00B3BD00 XB1.2.1 0x82AF34FC PC1.2 0x00B3BD00 PC1.1 0x00AFE438 PC1.0 0x00AE4C60 XB1.0 ?. Name src: inferred
extern ProcessLists g_processManager;

// GLOBAL PC1.2.1 0x00B06A2C XB1.2.1 0x82A704CC PC1.2 0x00B06A2C PC1.1 0x00AEF1F0 PC1.0 0x00AD84C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> uGridsToLoad;
// Declarations of code that stayed in its original file.
bool PickDistanceRecursive(NiPick* apPick, NiPoint3* apOrigin, NiPoint3* apDirection, float afRadius, NiAVObject* apObject);
__declspec(noreturn) void ThrowVectorLengthError();

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004426F0 XB1.2.1 ? PC1.2 0x00442990 PC1.1 0x0043C560 PC1.0 0x0043C570 XB1.0 ?.
void TES::ClearCellsForWorld(TESWorldSpace* apWorld)
{
    for (int i = 0; i < iExteriorBufferSize.UInt(); i++)
    {
        TESObjectCELL* pcell = pExteriorBuffer[i];
        if (pcell && pcell->GetWorldSpace() == apWorld)
        {
            RemoveCellFromExteriorBuffer(pcell, true);
            i--;
        }
    }
}

// Removes a palette texture whose only references are the palette's own plus aiExtra.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00440420 XB1.2.1 0x8215FAD0 PC1.2 0x004406C0 PC1.1 0x0043C800 PC1.0 0x0043C810 XB1.0 ?.
bool TES::RemoveTextureImage(const char* apfilename, UInt32 aiOtherRefs)
{
    NiPointer<NiTexture> ptexture = spTexturePalette->GetTexture(apfilename, 0);
    if (ptexture && ptexture->GetRefCount() <= aiOtherRefs + 2)
    {
        spTexturePalette->RemoveTexture(apfilename);
        return true;
    }
    return false;
}

// FUNCTION PC1.2.1 0x004440E0 XB1.2.1 ? PC1.2 0x00444380 PC1.1 0x0043E500 PC1.0 0x0043E510 XB1.0 ?.
TES::ParticleObjectCache::~ParticleObjectCache()
{
    spModel = 0;
    delete[] pspClones;
}

// Creates the world: the Havok settings, the grids, the IO manager, the model loader, the data handler (loading the
// data path) and the save game, and sizes the cell buffers to the loaded grid.
// GLOBAL PC1.2.1 0x00B051D4 XB1.2.1 0x82A700FC PC1.2 0x00B051D4 PC1.1 0x00AED460 PC1.0 0x00AD7408 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iInteriorBufferSize;
// GLOBAL PC1.2.1 0x00B051DC XB1.2.1 0x82A70104 PC1.2 0x00B051DC PC1.1 0x00AED3B8 PC1.0 0x00AD7360 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iExteriorBufferSize;
// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00441970 XB1.2.1 0x8215A108 PC1.2 0x00441C10 PC1.1 0x0043F600 PC1.0 0x0043F670 XB1.0 ?.
TES::TES(char* apPathname, NiNode* apRoot, NiNode* apLandRoot, Sky* apSky)
{
    // GLOBAL PC1.2.1 0x00B33A2C XB1.2.1 ? PC1.2 0x00B33A2C PC1.1 0x00AED35C PC1.0 0x00AD7304 XB1.0 ?. Name src: inferred
    static UInt32 g_uiMaxGridCells;
	memset(this, 0, sizeof(TES));
	NiObjectNET::ms_eCopyType = NiObjectNET::COPY_EXACT;
	InitHavokSystem();
	TESTrapListener::InitCallback();
	bhkWorld::fDebrisMaxVelocity = fDebrisMaxVelocity.uValue.f;
	bhkWorld::fDebrisMinExtent = fDebrisMinExtent.uValue.f;
	bhkWorld::iUpdateType = iHavokUpdateType.uValue.i;
#ifdef VIBLIVION
	FpsUnlock::ApplyPhysicsSettings();
#endif
	bhkWorld::fChaseDeltaMultPerFrame = fChaseDeltaMult.uValue.f;
	bhkCharacterListener::fMoveLimitMass = fHavokMoveLimitMass.uValue.f;
	bhkWorld::SetRecFunction(bhkWorld::OA_ADD, TESObjectREFR::FilteredAddObject);
	bhkWorld::bAddBipedWhenKeyframed = bAddBipedWhenKeyframed.uValue.b;
	bhkWorld::iMaxPicks = iMaxPicks.uValue.u;
	bhkWorld::iEntityBatchRemoveRate = iEntityBatchRemoveRate.uValue.u;
	bhkNiCollisionObject::SetTransChangeCallback(TESObjectREFR::TransChangeCallback);
	bhkCharacterController::fMultipleStepSpeedSquared = fCharacterControllerMultipleStepSpeed.uValue.f * fCharacterControllerMultipleStepSpeed.uValue.f;
	bhkNiCollisionObject::SetDebugDisplayCallback(TESObjectREFR::DebugDisplayCallback);
	pGridCellA = new GridCellArray;
	pGridCellA->Init();
	pGridDistantA = new GridDistantArray;
	this->pGridDistantA->Init();
	ExteriorCellLoader::Initialize();
	DistantLODLoader::Initialize();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
	pIOManager = new IOManager;
#endif
	pModelLoader = new ModelLoader;
	pDataHandler = new TESDataHandler;
	pDataHandler->BuildFileList((char*)apPathname);
	pSaveLoadGame = new TESSaveLoadGame;
	UInt32 n = uGridsToLoad.uValue.u;
	if (iExteriorBufferSize.uValue.u < (n + 2) * n + 1)
		iExteriorBufferSize.uValue.u = (n + 2) * n + 1;
	if (iInteriorBufferSize.uValue.u < 1)
		iInteriorBufferSize.uValue.u = 1;
	pInteriorBuffer = new TESObjectCELL*[iInteriorBufferSize.uValue.u];
	pExteriorBuffer = new TESObjectCELL*[iExteriorBufferSize.uValue.u];
	for (int i = 0; i < iInteriorBufferSize.UInt(); i++)
		pInteriorBuffer[i] = 0;
	for (int i = 0; i < iExteriorBufferSize.UInt(); i++)
		pExteriorBuffer[i] = 0;
	iCurrentGridX = 0x7FFFFFFF;
	iCurrentGridY = 0x7FFFFFFF;
	iCurrentQueuedX = 0x7FFFFFFF;
	iCurrentQueuedY = 0x7FFFFFFF;
	iSaveGridX = 0x7FFFFFFF;
	iSaveGridY = 0x7FFFFFFF;
	iTempExteriorBufferSize = 0;
	iTempInteriorBufferSize = 0;
	pObjRoot = apRoot;
	pTempNodeManager = new BSTempNodeManager;
	if (pObjRoot)
		pObjRoot->AttachChild(pTempNodeManager, false);
	pObjLandRoot = apLandRoot;
	pSky = apSky;
	pObjLight = pSky->GetLight();
	pObjFog = pSky->GetFog();
	bUpdateGridString = false;
	pWorldSpace = 0;
	pLastTestCell = 0;
	bFadeWhenLoading = true;
	if (g_uiMaxGridCells < uGridsToLoad.uValue.u * uGridsToLoad.uValue.u)
		g_uiMaxGridCells = uGridsToLoad.uValue.u * uGridsToLoad.uValue.u;
	bShowLANDborders = 0;
	pInteriorWater = 0;
	if (!TES::bTintMipMaps.uValue.b)
		NiSourceTexture::SetDestroyAppDataFlag(true);
	pRunScriptOnceRefList = 0;
	bRunningCellTests = false;
	bRunningCellTests2 = false;
	bAllowUnusedPurge = true;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
	pTextureMap = new NiTPointerMap<NiTexture*, NiPointer<NiTexture> >(37);
	pTextureMapLock = new NiCriticalSection;
#endif
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004424D0 XB1.2.1 0x8215D508 PC1.2 0x00442770 PC1.1 0x0043C370 PC1.0 0x0043C390 XB1.0 ?.
void TES::UpdateCellAnimations(float afTime)
{
    TESObjectCELL* pcell = pInteriorCell;
    if (pcell) {
        BSWindModifier::SetWind(0.0f, 0.0f);
        bhkWindListener::SetWind(0.0f, 0.0f);
    } else {
        float fwindSpeed = pSky->GetWindSpeed();
        float fwindAngle = pSky->GetWindAngle();
        BSWindModifier::SetWind(fwindSpeed, fwindAngle);
        bhkWindListener::SetWind(fwindSpeed, fwindAngle);
    }
#ifdef VIBLIVION
    if (fCellAppTime != s_fPrevCellAppTime)
        s_dCellAppTimeRemainder = 0.0;
    if (!_finite(fCellAppTime) || fCellAppTime < 0.0f || fCellAppTime >= kCellAppTimeRebaseThreshold)
    {
        float fOldCellTime = fCellAppTime;
        float fRebasedCellTime = NormalizeCellAppTimeValue(fOldCellTime);
        if (_finite(fOldCellTime) && fOldCellTime > 0.0f)
            TESCellTimeRebase::RebaseLoadedCells(this, fOldCellTime, fRebasedCellTime);
        fCellAppTime = fRebasedCellTime;
    }
    if (_finite(afTime) && afTime > 0.0f)
    {
        double dTargetDelta = (double)afTime + s_dCellAppTimeRemainder;
        float fPrevCellTime = fCellAppTime;
        float fNextCellTime = (float)((double)fPrevCellTime + dTargetDelta);
        if (_finite(fNextCellTime))
        {
            s_dCellAppTimeRemainder = dTargetDelta - ((double)fNextCellTime - (double)fPrevCellTime);
            fCellAppTime = fNextCellTime;
        }
    }
    s_fPrevCellAppTime = fCellAppTime;
#else
    fCellAppTime += afTime;
#endif
    if (pcell)
        pcell->UpdateManagedNodes(fCellAppTime);
    else
        pGridCellA->UpdateManagedNodes(fCellAppTime);
    tes->UpdateWater();
    pSky->Update(Interface::InDialog() ? appTimer.fDelta * fAnimationMult.uValue.f : afTime);
    ((NiAVObject*)pTempNodeManager)->Update(fCellAppTime, true);
    g_processManager.PostProcessProjectiles();
}

// Shows or hides a scene layer in every loaded cell (the current interior, the interior buffer and the exterior
// buffer, or the loaded grid when abGrid is set) and records it in the hidden-layer mask; layer 3 is the water.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00442A30 XB1.2.1 0x8215FEF8 PC1.2 0x00442CD0 PC1.1 0x0043C8D0 PC1.0 0x0043C8E0 XB1.0 ?.
void TES::ShowCellNode(SInt32 aiNode, bool abShow, bool abActiveCellsOnly)
{
    TESObjectCELL::SetNodeCulled((TESObjectCELL::CELL_CULL_NODE)aiNode, !abShow);
    if (aiNode == 3)
    {
        TESObjectCELL* pcell = tes->pInteriorCell;
        if (pcell && pcell->HasWater())
            return;
        TESWaterSystem::GetWaterRoot()->SetAppCulled(!abShow);
        return;
    }
    SInt32 ibuffercount = 0;
    if (!abActiveCellsOnly)
        ibuffercount = iInteriorBufferSize.uValue.u;
    for (SInt32 icell = -1; icell < ibuffercount; icell++)
    {
        TESObjectCELL* pcell = icell == -1 ? pInteriorCell : pInteriorBuffer[icell];
        if (pcell)
        {
            switch (aiNode)
            {
            case 0:
            case 1:
            {
                NiNode* pnode = pcell->ChildNode((TESObjectCELL::CELLNODECHILD)aiNode);
                if (pnode)
                    pnode->SetAppCulled(!abShow);
                break;
            }
            case 2:
            case 4:
            case 5:
                for (SInt32 iquadchild = 0; iquadchild < 4; iquadchild++)
                {
                    NiNode* pnode = pcell->QuadNodeChild(iquadchild, (TESObjectCELL::QUADNODECHILD)(aiNode - 2));
                    if (pnode)
                        pnode->SetAppCulled(!abShow);
                }
                break;
            }
        }
    }
    if (!abActiveCellsOnly)
    {
        for (SInt32 icell = 0; icell < (SInt32)iExteriorBufferSize.uValue.u; icell++)
        {
            TESObjectCELL* pcell = pExteriorBuffer[icell];
            if (pcell)
            {
                switch (aiNode)
                {
                case 0:
                case 1:
                {
                    NiNode* pnode = pcell->ChildNode((TESObjectCELL::CELLNODECHILD)aiNode);
                    if (pnode)
                        pnode->SetAppCulled(!abShow);
                    break;
                }
                case 2:
                case 4:
                case 5:
                    for (SInt32 iquadchild = 0; iquadchild < 4; iquadchild++)
                    {
                        NiNode* pnode = pcell->QuadNodeChild(iquadchild, (TESObjectCELL::QUADNODECHILD)(aiNode - 2));
                        if (pnode)
                            pnode->SetAppCulled(!abShow);
                    }
                    break;
                }
            }
        }
    }
    else
    {
        for (SInt32 a = 0; a < uGridsToLoad.UInt(); a++)
            for (SInt32 b = 0; b < uGridsToLoad.UInt(); b++)
            {
                GridCell* pgridcell = tes->GetGridCell(a, b);
                TESObjectCELL* pcell = pgridcell->pCell;
                if (pcell)
                {
                    switch (aiNode)
                    {
                    case 0:
                    case 1:
                    {
                        NiNode* pnode = pcell->ChildNode((TESObjectCELL::CELLNODECHILD)aiNode);
                        if (pnode)
                            pnode->SetAppCulled(!abShow);
                        break;
                    }
                    case 2:
                    case 4:
                    case 5:
                        for (SInt32 iquadchild = 0; iquadchild < 4; iquadchild++)
                        {
                            NiNode* pnode = pcell->QuadNodeChild(iquadchild, (TESObjectCELL::QUADNODECHILD)(aiNode - 2));
                            if (pnode)
                                pnode->SetAppCulled(!abShow);
                        }
                        break;
                    }
                }
            }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004464F0 XB1.2.1 0x82163AC8 PC1.2 0x00446790 PC1.1 0x004413E0 PC1.0 0x00441470 XB1.0 ?.
void TES::CleanupTemporaryParticleCache()
{
    BSSimpleList<TES::ParticleObjectCache*>* plist = &TempParticlesCache;
    if (plist)
    {
        for (; plist && !plist->IsEmpty();)
        {
            TES::ParticleObjectCache* pitem = plist->m_item;
            if (pitem)
            {
                delete pitem;
            }
            plist->RemoveHead();
        }
    }
	if (*sHitParticleStone.uValue.str) pModelLoader->ReleaseFile(sHitParticleStone.uValue.str);
	if (*sHitParticleCloth.uValue.str) pModelLoader->ReleaseFile(sHitParticleCloth.uValue.str);
	if (*sHitParticleDirt.uValue.str) pModelLoader->ReleaseFile(sHitParticleDirt.uValue.str);
	if (*sHitParticleGlass.uValue.str) pModelLoader->ReleaseFile(sHitParticleGlass.uValue.str);
	if (*sHitParticleGrass.uValue.str) pModelLoader->ReleaseFile(sHitParticleGrass.uValue.str);
	if (*sHitParticleMetal.uValue.str) pModelLoader->ReleaseFile(sHitParticleMetal.uValue.str);
	if (*sHitParticleOrganic.uValue.str) pModelLoader->ReleaseFile(sHitParticleOrganic.uValue.str);
	if (*sHitParticleSkin.uValue.str) pModelLoader->ReleaseFile(sHitParticleSkin.uValue.str);
	if (*sHitParticleWater.uValue.str) pModelLoader->ReleaseFile(sHitParticleWater.uValue.str);
	if (*sHitParticleWood.uValue.str) pModelLoader->ReleaseFile(sHitParticleWood.uValue.str);
	if (*sHitParticleChain.uValue.str) pModelLoader->ReleaseFile(sHitParticleChain.uValue.str);
	if (*sHitParticleSnow.uValue.str) pModelLoader->ReleaseFile(sHitParticleSnow.uValue.str);
	if (*sBloodParticleDefault.uValue.str) pModelLoader->ReleaseFile(sBloodParticleDefault.uValue.str);
	if (*sBloodParticleExtra1.uValue.str) pModelLoader->ReleaseFile(sBloodParticleExtra1.uValue.str);
	if (*sBloodParticleExtra2.uValue.str) pModelLoader->ReleaseFile(sBloodParticleExtra2.uValue.str);
	if (*sSplashParticles.uValue.str) pModelLoader->ReleaseFile(sSplashParticles.uValue.str);
}

// FUNCTION PC1.2.1 0x004466F0 XB1.2.1 0x8215A628 PC1.2 0x00446990 PC1.1 0x00441600 PC1.0 0x00441690 XB1.0 ?.
TES::~TES()
{
	pDataHandler->SetClearingData(true);
#ifdef VIBLIVION
	BSTaskThread::StopAll();   // stop IO and clone workers before releasing loaders, bound objects, or forms
	BackgroundLoaderThread::StopAll();
#endif
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: the bound object data is cleaned up first.
	TESBoundObject::CleanUp();
#endif
	ExteriorCellLoader::Release();
	DistantLODLoader::Release();
	pPlayer->Set3D(0);
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
	pSaveLoadGame->m_bAllowChanges = 0;
#else
	TLS_BYTE(0x185) = 0;
#endif
	if (pRunScriptOnceRefList)
	{
		pRunScriptOnceRefList->RemoveAll();
		delete pRunScriptOnceRefList;
#ifdef VIBLIVION
		pRunScriptOnceRefList = 0;   // port fix: the cell unloads below still call RemoveRunScriptOnceRef
#endif
	}
	pObjFog = 0;
	pObjLight = 0;
	pSky = 0;
	g_processManager.UnloadAllActorPermanentMagic();
	FreeWater();
	listLastLoadedExteriors.RemoveAll();
	DetachGridCells();
#if OBLIVION_VERSION >= OBLIVION_1_1_425 // 1.1 change: the scene lights are removed with the grid cells.
	(BSShaderManager::GetShadowSceneNode(0))->RemoveAllLights();
#endif
	AudioManager* audio = appMain->GetAudioManager();
	if (audio)
		audio->PurgeMovingSounds();
	FreeExteriorBuffer(false, 0);
	TESObjectCELL* interior = pInteriorCell;
	if (interior && !IsInteriorBuffered(interior))
		pDataHandler->UnloadCell(interior);
	FreeInteriorBuffer(false);
	pInteriorCell = 0;
	bFadeWhenLoading = true;
	ClearBedChairList();
	ClearDeadCountList();
	BSFaceGenManager::ClearModelCache();
	BSTreeManager::ClearModelCache(0);
	CleanupTemporaryParticleCache();
	UnloadTemporaryParticleEffects();
	pDataHandler->ClearData();
	pDataHandler->SetClearingData(true);
	delete pModelLoader;
	pModelLoader = 0;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: the IO manager is owned by TES.
	delete (IOManager*)pIOManager;
	pIOManager = 0;
#endif
	delete pGridCellA;
	delete pGridDistantA;
	delete pSaveLoadGame;
	pSaveLoadGame = 0;
	delete pDataHandler;
	pDataHandler = 0;
	delete[] pInteriorBuffer;
	delete[] pExteriorBuffer;
	listLastLoadedExteriors.RemoveAll();
	TESWaterSystem::ClearWaterRoot();
#if !defined(XENON) && OBLIVION_VERSION >= OBLIVION_1_2_0214
	// PurgeMovingSounds can queue scene nodes that still own Havok constraints.
	NiObjectGarbage::ClearAll();
#endif
	KillHavokSystem();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: the distant model texture lists and fade node data are freed.
	TESBoundObject::DeleteDistantModelTextureLists();
	BSFadeNode::Shutdown();
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214
	delete pTextureMap;
	delete pTextureMapLock;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004418A0 XB1.2.1 ? PC1.2 0x00441B40 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TES::ClearBedChairList()
{
    ListofBedsAndChairs.RemoveAll();
}

// Releases the preloaded hit/blood/splash particle models, the blood decal textures and the furniture marker models.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00443C70 XB1.2.1 0x82163158 PC1.2 0x00443F10 PC1.1 0x0043DF90 PC1.0 0x0043DFA0 XB1.0 ?.
void TES::UnloadTemporaryParticleEffects()
{
	if (*sHitParticleStone.uValue.str) pModelLoader->ReleaseFile(sHitParticleStone.uValue.str);
	if (*sHitParticleCloth.uValue.str) pModelLoader->ReleaseFile(sHitParticleCloth.uValue.str);
	if (*sHitParticleDirt.uValue.str) pModelLoader->ReleaseFile(sHitParticleDirt.uValue.str);
	if (*sHitParticleGlass.uValue.str) pModelLoader->ReleaseFile(sHitParticleGlass.uValue.str);
	if (*sHitParticleGrass.uValue.str) pModelLoader->ReleaseFile(sHitParticleGrass.uValue.str);
	if (*sHitParticleMetal.uValue.str) pModelLoader->ReleaseFile(sHitParticleMetal.uValue.str);
	if (*sHitParticleOrganic.uValue.str) pModelLoader->ReleaseFile(sHitParticleOrganic.uValue.str);
	if (*sHitParticleSkin.uValue.str) pModelLoader->ReleaseFile(sHitParticleSkin.uValue.str);
	if (*sHitParticleWater.uValue.str) pModelLoader->ReleaseFile(sHitParticleWater.uValue.str);
	if (*sHitParticleWood.uValue.str) pModelLoader->ReleaseFile(sHitParticleWood.uValue.str);
	if (*sHitParticleChain.uValue.str) pModelLoader->ReleaseFile(sHitParticleChain.uValue.str);
	if (*sHitParticleSnow.uValue.str) pModelLoader->ReleaseFile(sHitParticleSnow.uValue.str);
	if (*sBloodParticleDefault.uValue.str) pModelLoader->ReleaseFile(sBloodParticleDefault.uValue.str);
	if (*sBloodParticleExtra1.uValue.str) pModelLoader->ReleaseFile(sBloodParticleExtra1.uValue.str);
	if (*sBloodParticleExtra2.uValue.str) pModelLoader->ReleaseFile(sBloodParticleExtra2.uValue.str);
	if (*sSplashParticles.uValue.str) pModelLoader->ReleaseFile(sSplashParticles.uValue.str);
	BloodDecalPreload1 = 0;
	BloodDecalPreload2 = 0;
	BloodDecalPreload3 = 0;
	for (SInt32 i = 0; i < 21; i++)
	{
		TESObjectSTAT* pflame = (TESObjectSTAT*)TESForm::GetFormByNumericID(iFlameNodeFormID[i]);
		if (pflame && pflame->cModel.Length())
		{
			const char* pModel = pflame->GetModel();
			pModelLoader->ReleaseFile(pModel);
		}
		pFlameNodeModel[i] = 0;
	}
}

// Maximum number of picks.

// Minimum size of a cell attach budget, at least the loaded grid area.

// Name src: inferred.
// FUNCTION PC1.2.1 0x00441850 XB1.2.1 ? PC1.2 0x00441AF0 PC1.1 0x0043B920 PC1.0 0x0043B940 XB1.0 ?.
void SetGlobalCanopyShadowMaskTexture(NiTexture* apTexture)
{
    g_spCanopyShadowMaskTexture = apTexture;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043F490 XB1.2.1 ? PC1.2 0x0043F730 PC1.1 - PC1.0 - XB1.0 -.
float BSShaderManager::GetTimer(bool abFrame, bool abGameTime)
{
    float result;
    if (BSShaderManager::pTimerFunction)
        result = BSShaderManager::pTimerFunction(abFrame, abGameTime);
    else
        result = 0.0f;
    return result;
}
#endif

// Whether the water shader and the shader accumulator are both on.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0043F4D0 XB1.2.1 0x82164178 PC1.2 0x0043F770 PC1.1 0x0043A450 PC1.0 0x0043A4A0 XB1.0 ?.
bool IsWaterImageSpaceEnabled()
{
    return TESWaterSystem::bUseWaterShader.uValue.b && BSShaderManager::bImageSpaceEffects;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void Main::ClearMemoryPassesRun()
{
    iMemoryPassesRun = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float Sky::GetWindAngle() const
{
    return fWindAngle;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESObjectCELL::SetHasWater(bool abHasWater)
{
    if (abHasWater) cCellFlags |= 2;
    else cCellFlags &= ~2;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const NiPoint2& TESObjectTREE::GetBillboardSize()
{
    return BillboardSize;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::SetDeferInitForms(bool abSet)
{
    if (abSet) m_iSaveLoadStates |= 0x100;
    else m_iSaveLoadStates &= ~0x100;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESWaterSystem::SkipNextUpdate()
{
    bSkipNextUpdate = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkNiCollisionObject::SetDebugDisplayCallback(void (*apFunc)(NiAVObject*))
{
    pDebugDispFunc = apFunc;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkNiCollisionObject::SetTransChangeCallback(void (*apFunc)(bhkNiCollisionObject*, UInt32))
{
    pTransChangeFunc = apFunc;
}
