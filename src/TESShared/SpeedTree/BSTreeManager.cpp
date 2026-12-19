// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/SpeedTree/BSTreeManager.cpp).
#include "BSShader/ShadowLightShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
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
#include "BSShader/ImageSpaceManager.h"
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
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFogProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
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
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/Renderer.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SpeedTree/SpeedTreeRT.h"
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
#include "TESShared/BSTaskManager.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/DistantLODLoader.h"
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
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionList.h"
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
#include "TESShared/TESFile.h"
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
#include "TESShared/TESObject.h"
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
#include "BSShader/TallGrassShader.h"

class TESObjectTREE;
typedef NiTPointerMap<TESObjectTREE*, NiPointer<BSTreeModel>*> BSTreeModelMap;

// ---- settings this TU defines (initializer order) ----
// INIT PC1.2.1 0x009F9190 XB1.2.1 ? PC1.2 0x009F8EB0 PC1.1 0x009C5690 PC1.0 0x009B6F10 XB1.0 ?.
// DEST PC1.2.1 0x00A23660 XB1.2.1 ? PC1.2 0x00A23380 PC1.1 0x009F8AB0 PC1.0 0x009E7430 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B125F8 XB1.2.1 ? PC1.2 0x00B125F8 PC1.1 0x00AF9834 PC1.0 0x00AE07B4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSTreeManager::fTreeLODExponent("fTreeLODExponent:SpeedTree", 1.0f);
// INIT PC1.2.1 0x009F91F0 XB1.2.1 ? PC1.2 0x009F8F10 PC1.1 0x009C56B0 PC1.0 0x009B6F30 XB1.0 ?.
// DEST PC1.2.1 0x00A23690 XB1.2.1 ? PC1.2 0x00A233B0 PC1.1 0x009F8AC0 PC1.0 0x009E7440 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12600 XB1.2.1 ? PC1.2 0x00B12600 PC1.1 0x00AF9860 PC1.0 0x00AE07E0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSTreeManager::fTreeForceLLA("fTreeForceLLA:SpeedTree", -1.0f);
// INIT PC1.2.1 0x009F9250 XB1.2.1 ? PC1.2 0x009F8F70 PC1.1 0x009C56D0 PC1.0 0x009B6F50 XB1.0 ?.
// DEST PC1.2.1 0x00A236C0 XB1.2.1 ? PC1.2 0x00A233E0 PC1.1 0x009F8AD0 PC1.0 0x009E7450 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12608 XB1.2.1 ? PC1.2 0x00B12608 PC1.1 0x00AF98B8 PC1.0 0x00AE0838 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSTreeManager::fTreeForceCS("fTreeForceCS:SpeedTree", -1.0f);
// INIT PC1.2.1 0x009F92B0 XB1.2.1 ? PC1.2 0x009F8FD0 PC1.1 0x009C56F0 PC1.0 0x009B6F70 XB1.0 ?.
// DEST PC1.2.1 0x00A236F0 XB1.2.1 ? PC1.2 0x00A23410 PC1.1 0x009F8AE0 PC1.0 0x009E7460 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12610 XB1.2.1 ? PC1.2 0x00B12610 PC1.1 0x00AF98FC PC1.0 0x00AE087C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSTreeManager::fTreeForceBranchDimming("fTreeForceBranchDimming:SpeedTree", -1.0f);
// INIT PC1.2.1 0x009F9310 XB1.2.1 ? PC1.2 0x009F9030 PC1.1 0x009C5710 PC1.0 0x009B6F90 XB1.0 ?.
// DEST PC1.2.1 0x00A23720 XB1.2.1 ? PC1.2 0x00A23440 PC1.1 0x009F8AF0 PC1.0 0x009E7470 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12618 XB1.2.1 ? PC1.2 0x00B12618 PC1.1 0x00AF983C PC1.0 0x00AE07BC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSTreeManager::fTreeForceLeafDimming("fTreeForceLeafDimming:SpeedTree", -1.0f);
// INIT PC1.2.1 0x009F9370 XB1.2.1 ? PC1.2 0x009F9090 PC1.1 0x009C5730 PC1.0 0x009B6FB0 XB1.0 ?.
// DEST PC1.2.1 0x00A23750 XB1.2.1 ? PC1.2 0x00A23470 PC1.1 0x009F8B00 PC1.0 0x009E7480 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12620 XB1.2.1 ? PC1.2 0x00B12620 PC1.1 0x00AF988C PC1.0 0x00AE080C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSTreeManager::fTreeForceMinBudAngle("fTreeForceMinBudAngle:SpeedTree", -1.0f);
// INIT PC1.2.1 0x009F93D0 XB1.2.1 ? PC1.2 0x009F90F0 PC1.1 0x009C5750 PC1.0 0x009B6FD0 XB1.0 ?.
// DEST PC1.2.1 0x00A23780 XB1.2.1 ? PC1.2 0x00A234A0 PC1.1 0x009F8B10 PC1.0 0x009E7490 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12628 XB1.2.1 ? PC1.2 0x00B12628 PC1.1 0x00AF98E8 PC1.0 0x00AE0868 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSTreeManager::fTreeForceMaxBudAngle("fTreeForceMaxBudAngle:SpeedTree", -1.0f);
// INIT PC1.2.1 0x009F9430 XB1.2.1 ? PC1.2 0x009F9150 PC1.1 0x009C5770 PC1.0 0x009B6FF0 XB1.0 ?.
// DEST PC1.2.1 0x00A237B0 XB1.2.1 ? PC1.2 0x00A234D0 PC1.1 0x009F8B20 PC1.0 0x009E74A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12630 XB1.2.1 ? PC1.2 0x00B12630 PC1.1 0x00AF9880 PC1.0 0x00AE0800 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSTreeManager::iCanopyShadowScale("iCanopyShadowScale:SpeedTree", 512);
// INIT PC1.2.1 0x009F9490 XB1.2.1 ? PC1.2 0x009F91B0 PC1.1 0x009C5790 PC1.0 0x009B7010 XB1.0 ?.
// DEST PC1.2.1 0x00A237E0 XB1.2.1 ? PC1.2 0x00A23500 PC1.1 0x009F8B30 PC1.0 0x009E74B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12638 XB1.2.1 ? PC1.2 0x00B12638 PC1.1 0x00AF98D8 PC1.0 0x00AE0854 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSTreeManager::fCanopyShadowGrassMult("fCanopyShadowGrassMult:SpeedTree", 1.0f);

// Whether the main menu is shown on start.
// The camera of the world scene graph, for the face generation and the HUD.
// Camera BSTreeNode culls trees against.
// GLOBAL PC1.2.1 0x00B39E00 XB1.2.1 0x82AF1520 PC1.2 0x00B39E00 PC1.1 0x00AF9800 PC1.0 0x00AE0780 XB1.0 ?. Name src: FNV PDB
NiCamera* BSTreeManager::pWorldCamera;

// GLOBAL PC1.2.1 0x00B39E04 XB1.2.1 0x82AF1524 PC1.2 0x00B39E04 PC1.1 0x00AF9804 PC1.0 0x00AE0784 XB1.0 ?. Name src: OR PDB
BSTreeManager* pTreeManager;

// INIT PC1.2.1 0x009F9130 XB1.2.1 ? PC1.2 0x009F8E50 PC1.1 0x009C5670 PC1.0 0x009B6EF0 XB1.0 ?.
// DEST PC1.2.1 0x00A23630 XB1.2.1 ? PC1.2 0x00A23350 PC1.1 0x009F8AA0 PC1.0 0x009E7420 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B125F0 XB1.2.1 ? PC1.2 0x00B125F0 PC1.1 0x00AF98B0 PC1.0 0x00AE0830 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSTreeManager::bForceFullLOD("bForceFullLOD:SpeedTree", false);

// Frame time.
#include "TESShared/BSTimer.h"
// Accumulated tree time.
// GLOBAL PC1.2.1 0x00B39F18 XB1.2.1 ? PC1.2 0x00B39F18 PC1.1 0x00AF9A1C PC1.0 0x00AE099C XB1.0 ?. Name src: inferred
float g_fSpeedTreeTime;

#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: the background tree map
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055DF70 XB1.2.1 ? PC1.2 0x0055E480 PC1.1 - PC1.0 - XB1.0 ?.
void BSTreeManager::AddBackgroundLoadedTree(TESObjectREFR* apRef, BSTreeNode* apTreeNode)
{
    if (!pBackgroundLoadedTreeMap->SetAt(apRef, apTreeNode, false))
        delete apTreeNode;
}
#endif

// INIT PC1.2.1 0x009F94F0 XB1.2.1 0x82A04BF8 PC1.2 0x009F9210 PC1.1 0x009C57B0 PC1.0 0x009B7030 XB1.0 ?.
// DEST PC1.2.1 0x00A23550 XB1.2.1 0x82A20138 PC1.2 0x00A23270 PC1.1 0x009F89E0 PC1.0 0x009E7360 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39E80 XB1.2.1 0x82AF2D80 PC1.2 0x00B39E80 PC1.1 0x00AF9980 PC1.0 0x00AE0900 XB1.0 ?. Name src: OR PDB
BSCriticalSection BSTreeManager::TreeCritSection;

#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: the background tree map
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055DFA0 XB1.2.1 ? PC1.2 0x0055E4B0 PC1.1 - PC1.0 - XB1.0 ?.
void BSTreeManager::RemoveBackgoundLoadedTree(TESObjectREFR* apRef)
{
    BSTreeNode* ptreeNode = 0;
    BSTreeManager::TreeCritSection.Enter("na");
    LockFreeMap<TESObjectREFR*, BSTreeNode*>* pMap = pBackgroundLoadedTreeMap;
    if (pMap->GetAt(apRef, ptreeNode))
    {
        pBackgroundLoadedTreeMap->RemoveAt(apRef);
        if (ptreeNode)
            delete ptreeNode;
    }
    BSTreeManager::TreeCritSection.Leave();
}
#endif

// Name src: inferred.
// FUNCTION PC1.2.1 0x0055E340 XB1.2.1 ? PC1.2 0x0055E7B0 PC1.1 0x005526B0 PC1.0 0x00552CA0 XB1.0 ?.
void SetGlobalCanopyShadowTexture(NiTexture* apTexture)
{
    g_spCanopyShadowTexture = apTexture;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055F7E0 XB1.2.1 ? PC1.2 0x0055F770 PC1.1 0x00552DA0 PC1.0 0x00553390 XB1.0 ?.
BSTreeManager* BSTreeManager::GetInstance(bool abCreateIfNotFound)
{
    if (!pTreeManager && abCreateIfNotFound)
        Create(false);
    return pTreeManager;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055F750 XB1.2.1 0x822B6CB0 PC1.2 0x0055F6E0 PC1.1 0x00552BF0 PC1.0 0x005531E0 XB1.0 ?.
void BSTreeManager::Create(bool abRecreateIfFound)
{
    if (pTreeManager)
    {
        if (!abRecreateIfFound)
            return;
        Destroy();
    }
    pTreeManager = new BSTreeManager;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSTreeManager::Destroy()
{
    delete pTreeManager;
    pTreeManager = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055FA50 XB1.2.1 0x822B7620 PC1.2 0x0055F9E0 PC1.1 0x005530A0 PC1.0 0x00553690 XB1.0 ?.
void BSTreeManager::Update(NiCamera* apCamera, bool abMenuMode)
{
    if (!abMenuMode)
    {
        g_fSpeedTreeTime += appTimer.GetSeconds();
        CSpeedTreeRT::SetTime(g_fSpeedTreeTime);
    }
    float fcamDir[3];
    float fcamLoc[3];
    if (apCamera)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON) // 1.0/1.1 and Xbox: float path
        fcamLoc[0] = apCamera->GetWorldLocation().x;
        fcamLoc[1] = apCamera->GetWorldLocation().y;
        fcamLoc[2] = apCamera->GetWorldLocation().z;
        NiPoint3 kNeg; kNeg = apCamera->GetWorldDirection() * -1.0f;
        fcamDir[0] = kNeg.x;
        fcamDir[1] = kNeg.y;
        fcamDir[2] = kNeg.z;
#else
        fcamLoc[0] = apCamera->GetWorldTranslate().x;
        fcamLoc[1] = apCamera->GetWorldTranslate().y;
        fcamLoc[2] = apCamera->GetWorldTransform().m_Translate.z;
        NiPoint3 kDir;
        kDir.x = apCamera->GetWorldTransform().m_Rotate.GetEntry(0, 0);
        kDir.y = apCamera->m_kWorld.m_Rotate.GetEntry(1, 0);
        kDir.z = apCamera->GetWorldTransform().m_Rotate.GetEntry(2, 0);
        NiPoint3 kNeg;
        kNeg.x = kDir.x * -1.0;
        kNeg.y = kDir.y * -1.0;
        kNeg.z = kDir.z * -1.0;
        fcamDir[0] = kNeg.x;
        fcamDir[1] = kNeg.y;
        fcamDir[2] = kNeg.z;
#endif
        CSpeedTreeRT::SetCamera(fcamLoc, const_cast<float*>(fcamDir));
    }
    if (!abMenuMode)
    {
        if (tes && tes->GetSky())
        {
            if (tes->GetInterior())
                GetInstance(true)->fWindSpeed = 0.0f;
            else
            {
                float ftime = tes->GetSky()->GetWindSpeed();
                GetInstance(true)->fWindSpeed = ftime;
            }
            if (GetInstance(true)->spBillboardMatProp && tes->GetSky()->GetFog())
            {
                NiFogProperty* pFog = tes->GetSky()->GetFog();
                NiColor col = pFog->GetFogColor();
                GetInstance(true)->spBillboardMatProp->SetAmbientColor(col);
                GetInstance(true)->spBillboardMatProp->SetDiffuseColor(col);
                GetInstance(true)->spBillboardMatProp->SetEmittance(col);
            }
        }
        GetInstance(true)->UpdateWindMatrices();
    }
    ShadowLightShader::ShadowProjTransform.w = (float)BSTreeManager::iCanopyShadowScale.uValue.u;
    if (BSTreeManager::fCanopyShadowGrassMult.uValue.f >= 0.0f)
    {
        if (BSTreeManager::fCanopyShadowGrassMult.uValue.f <= 1.0f)
            g_fCanopyShadowGrassMult = BSTreeManager::fCanopyShadowGrassMult.uValue.f;
        else
            g_fCanopyShadowGrassMult = 1.0f;
    }
    else
        g_fCanopyShadowGrassMult = 0.0f;
}

// Reapplies the tree LOD distance limits to every cached tree model.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0055FCB0 XB1.2.1 ? PC1.2 0x0055FC40 PC1.1 0x00553350 PC1.0 0x00553940 XB1.0 ?.
void BSTreeManager::ResetTreeLODLimits()
{
    if (!BSTreeManager::GetInstance(true)->pModelMap)
        return;
    NiTMapIterator pos = BSTreeManager::GetInstance(true)->pModelMap->GetFirstPos();
    while (pos)
    {
        TESObjectTREE* pTree;
        NiPointer<BSTreeModel>* pSlots;
        BSTreeManager::GetInstance(true)->pModelMap->GetNext(pos, pTree, pSlots);
        if (pSlots && pSlots[0] && pSlots[0]->pSpeedTree)
            pSlots[0]->pSpeedTree->SetLodLimits(BSTreeManager::fTreeNearDistanceBase.uValue.f * NiBSLODNode::fLODMultTrees.uValue.f, BSTreeManager::fTreeFarDistanceBase.uValue.f * NiBSLODNode::fLODMultTrees.uValue.f);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00560110 XB1.2.1 0x822B7AD8 PC1.2 0x005600A0 PC1.1 0x00553770 PC1.0 0x00553D60 XB1.0 ?.
void BSTreeManager::ClearCanopyShadow()
{
    if (BSTreeManager::GetInstance(true)->spCanopyShadow)
    {
        SetDeviceThreadMode(3);
        BSTreeManager::GetInstance(true)->spCanopyShadow = 0;
        g_spCanopyShadowTexture = 0;
        tes->RemoveTextureImage("Data\\Textures\\Trees\\CanopyShadow.dds", 0);
        SetDeviceThreadMode(2);
    }
}

// Returns the model slot of a tree, creating the map and the slot on first use.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0055EC20 XB1.2.1 0x822B6D98 PC1.2 0x0055F050 PC1.1 0x00553AF0 PC1.0 0x005540E0 XB1.0 ?.
NiPointer<BSTreeModel>* BSTreeManager::GetModelArray(TESObjectTREE* apTree)
{
    NiPointer<BSTreeModel>* pretval = 0;
    if (!apTree)
        return 0;
    if (!pModelMap)
        pModelMap = new BSTreeModelMap(37);
    if (pModelMap->GetAt(apTree, pretval))
        return pretval;
    pretval = new NiPointer<BSTreeModel>[1];
    pModelMap->SetAt(apTree, pretval);
    return pretval;
}

// Releases the cached tree models; with abUnusedOnly set only models no tree still references.

// Returns the model of a tree for a seed, creating one in a free slot or reusing the first.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055ED30 XB1.2.1 0x822B6EC8 PC1.2 0x0055F160 PC1.1 0x00553BF0 PC1.0 0x005541E0 XB1.0 ?.
NiPointer<BSTreeModel> BSTreeManager::GetModel(TESObjectTREE* apTree, UInt32 aiSeed)
{
    BSTreeManager::TreeCritSection.Enter("na");
    NiPointer<BSTreeModel> spModel = 0;
    if (apTree)
    {
        NiPointer<BSTreeModel>* pmodelarray = GetModelArray(apTree);
        SInt32 iemptyslot = -1;
        for (SInt32 i = 0; i < 1; i++)
        {
            BSTreeModel* ptree = pmodelarray[i];
            if (ptree)
            {
                if (ptree->iSeed == aiSeed)
                {
                    spModel = ptree;
                    break;
                }
            }
            else if (iemptyslot == -1)
                iemptyslot = i;
        }
        if (!(BSTreeModel*)spModel)
        {
            if (iemptyslot < 0)
            {
                spModel = pmodelarray[0];
            }
            else
            {
                spModel = new BSTreeModel;
                pmodelarray[iemptyslot] = spModel;
            }
        }
    }
    BSTreeManager::TreeCritSection.Leave();
    return spModel;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00554020 PC1.0 0x00554610 XB1.0 ?.
#endif
// Name & args src: EXE.
// FUNCTION PC1.2.1 0x0055F550 XB1.2.1 0x822B6B78 PC1.2 0x0055F4E0 PC1.1 0x00553950 PC1.0 0x00553F40 XB1.0 ?.
BSTreeManager::~BSTreeManager()
{
    BSTreeManager::ClearModelCache(false);
    g_spCanopyShadowTexture = 0;
    g_spCanopyShadowMaskTexture = 0;
    GridCellArray::SetRecreateCanopyShadowMaskTexture(true);
    TESRegionDataLandscape::ClearDefaultTextureProps();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: the background tree map
    delete pBackgroundLoadedTreeMap;
#endif
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0055E390 XB1.2.1 0x822B6FD8 PC1.2 0x0055E800 PC1.1 0x00552DC0 PC1.0 0x005533B0 XB1.0 ?.
void BSTreeManager::ClearModelCache(bool abClearManagerOnlyHeldOnly)
{
    if (!BSTreeManager::GetInstance(true)->pModelMap)
        return;
    BSTreeManager::TreeCritSection.Enter("na");
    if (abClearManagerOnlyHeldOnly)
    {
        NiTMapIterator iter = BSTreeManager::GetInstance(true)->pModelMap->GetFirstPos();
        while (iter)
        {
            TESObjectTREE* pkey;
            NiPointer<BSTreeModel>* pmodelarray;
            BSTreeManager::GetInstance(true)->pModelMap->GetNext(iter, pkey, pmodelarray);
            if (pmodelarray)
            {
                if (pmodelarray[0])
                {
                    if (pmodelarray[0]->GetRefCount() > 1)
                        continue;
                    pmodelarray[0] = 0;
                }
                delete[] pmodelarray;
                pmodelarray = 0;
                BSTreeManager::GetInstance(true)->pModelMap->RemoveAt(pkey);
                iter = BSTreeManager::GetInstance(true)->pModelMap->GetFirstPos();
            }
        }
        if (!BSTreeManager::GetInstance(true)->pModelMap->GetCount())
        {
            BSTreeManager::GetInstance(true)->pModelMap->RemoveAll();
            delete BSTreeManager::GetInstance(true)->pModelMap;
            BSTreeManager::GetInstance(true)->pModelMap = 0;
        }
    }
    else
    {
        NiTMapIterator iter = BSTreeManager::GetInstance(true)->pModelMap->GetFirstPos();
        while (iter)
        {
            TESObjectTREE* pkey;
            NiPointer<BSTreeModel>* pmodelarray;
            BSTreeManager::GetInstance(true)->pModelMap->GetNext(iter, pkey, pmodelarray);
            if (pmodelarray)
                delete[] pmodelarray;
        }
        BSTreeManager::GetInstance(true)->pModelMap->RemoveAll();
        delete BSTreeManager::GetInstance(true)->pModelMap;
        BSTreeManager::GetInstance(true)->pModelMap = 0;
    }
    BSTreeManager::TreeCritSection.Leave();
}

// Wind state of the trees.
// GLOBAL PC1.2.1 0x00B39F00 XB1.2.1 ? PC1.2 0x00B39F00 PC1.1 0x00AF9A04 PC1.0 0x00AE0984 XB1.0 ?. Name src: inferred
float g_afWindPhase[4];
// GLOBAL PC1.2.1 0x00B12538 XB1.2.1 ? PC1.2 0x00B12538 PC1.1 0x00AF9824 PC1.0 0x00AE07A4 XB1.0 ?. Name src: inferred
float g_afWindFrequency[4][2] = { { 0.15f, 0.17f }, { 0.25f, 0.15f }, { 0.19f, 0.05f }, { 0.15f, 0.22f } };

// Sway scale of a leaf setting for the summed wind strength. Inlined by the game.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float GetSwayScale(float afInfluence, float afTotal)
{
    return 1.0f - afInfluence + afInfluence * afTotal * 0.5f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0055E060 XB1.2.1 0x822B7C30 PC1.2 0x0055E520 PC1.1 0x005524A0 PC1.0 0x00552A60 XB1.0 ?.
void BSTreeManager::UpdateWindMatrices()
{
    // GLOBAL PC1.2.1 0x00B39F10 XB1.2.1 ? PC1.2 0x00B39F10 PC1.1 0x00AF9A14 PC1.0 0x00AE0994 XB1.0 ?. Name src: inferred
    static float s_fLastWindSpeed = fWindSpeed;
    float fStrength = fWindSpeed * 0.61f;
    float fTotal = 0.0f;
    for (SInt32 i = 0; i < 4; i++)
    {
#ifdef VIBLIVION
        static double s_adWindPhase[4];
        static float s_afPrevWindPhase[4];
        if (g_afWindPhase[i] != s_afPrevWindPhase[i])
            s_adWindPhase[i] = _finite(g_afWindPhase[i]) ? (double)g_afWindPhase[i] : 0.0;
        double dPhase = s_adWindPhase[i];
        if (_finite(appTimer.fDelta))
            dPhase += (double)appTimer.fDelta;
        if (fWindSpeed != 0.0f && _finite(fWindSpeed) && _finite(s_fLastWindSpeed))
            dPhase = dPhase * (double)s_fLastWindSpeed / (double)fWindSpeed;
        s_adWindPhase[i] = dPhase;
        g_afWindPhase[i] = (float)dPhase;
        s_afPrevWindPhase[i] = g_afWindPhase[i];
        double dScale = (double)fWindSpeed * 20.0;
        float fSin = (float)sin(fmod((double)g_afWindFrequency[i][0] * dScale * dPhase, 6.2831853071795865));
        float fCos = (float)cos(fmod((double)g_afWindFrequency[i][1] * dScale * dPhase, 6.2831853071795865));
#else
        float fPhase = g_afWindPhase[i] + appTimer.fDelta;
        g_afWindPhase[i] = fPhase;
        if (fWindSpeed != 0.0f)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            // 1.0/1.1: re-reads the stored phase, multiplied before the divide.
            g_afWindPhase[i] = (g_afWindPhase[i] * s_fLastWindSpeed) / fWindSpeed;
#else
            g_afWindPhase[i] = fPhase * s_fLastWindSpeed / fWindSpeed;
#endif
        float fScale = fWindSpeed * 20.0f;
        float fSin = sinf(g_afWindFrequency[i][0] * fScale * g_afWindPhase[i]);
        float fCos = cosf(g_afWindFrequency[i][1] * fScale * g_afWindPhase[i]);
#endif
        if (i == 2)
        {
            float fAbsSin = fabsf(fSin);
            float fPartial = fAbsSin + fTotal;
            float fAbsCos = fabsf(fCos);
            fTotal = fPartial + fAbsCos;
        }
        SpeedTreeShader::SetMatrixRotation(i, fSin * fStrength, fCos * fStrength);
    }
    SpeedTreeLeafShader::UpdateWindTimers(GetSwayScale(BSTreeManager::fLeafRockAmountSwayInfluence.uValue.f, fTotal) * fWindSpeed,
        GetSwayScale(BSTreeManager::fLeafRustleAmountSwayInfluence.uValue.f, fTotal) * fWindSpeed,
        BSTreeManager::fLeafRockTimeScale.uValue.f * appTimer.fDelta * GetSwayScale(BSTreeManager::fLeafRockSpeedSwayInfluence.uValue.f, fTotal),
        BSTreeManager::fLeafRustleTimeScale.uValue.f * appTimer.fDelta * GetSwayScale(BSTreeManager::fLeafRustleSpeedSwayInfluence.uValue.f, fTotal));
    s_fLastWindSpeed = fWindSpeed;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "TESShared/TESTerrainLODQuad.h" // BackgroundTask
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00552660 PC1.0 0x00552C20 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00552680 PC1.0 0x00552C40 XB1.0 ?.

// Type location src: inferred.
// CLASS BSTreeManagerIOTask. Name src: EXE
class BSTreeManagerIOTask : public IOInterface<BSTreeLoadData>::Task
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    BSTreeManagerIOTask(BSTreeManager* apManager) { pOwner = apManager; }
    // Name src: EXE.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void* operator new(size_t uiSize) { return FormHeap_Allocate(uiSize); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00554000 PC1.0 0x005545F0 XB1.0 ?.
    virtual void Run();
};
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00552720 PC1.0 0x00552D10 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00552700 PC1.0 0x00552CF0 XB1.0 ? BSTreeManagerIOTask::`scalar deleting destructor'.

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00554000 PC1.0 0x005545F0 XB1.0 ?.
void BSTreeManagerIOTask::Run()
{
    if (pOwner)
        ((BSTreeManager*)pOwner)->BackgroundLoadTree(pData.pRef, pData.pTree);
}
#endif

// FUNCTION PC1.2.1 0x0055E850 XB1.2.1 0x822B67E8 PC1.2 0x0055EC80 PC1.1 0x00552790 PC1.0 0x00552D80 XB1.0 ?.
BSTreeManager::BSTreeManager()
{
    pModelMap = 0;
    fWindSpeed = 0.0f;
    bShowLeaves = true;
    bShowTrees = true;
    bForceCompute = false;
    m_bForceFullLOD = BSTreeManager::bForceFullLOD.uValue.b;
    spLeafZBufferProp = new NiZBufferProperty;
    NiZBufferProperty* pZBuffer = spLeafZBufferProp;
    pZBuffer->SetZBufferTest(true);
    spLeafZBufferProp->SetZBufferWrite(true);
    spLeafZBufferProp->SetTestFunction(NiZBufferProperty::TEST_LESSEQUAL);
    spBillboardMatProp = new NiMaterialProperty;
    spBillboardMatProp->SetDiffuseColor(NiColor(1.0f, 1.0f, 1.0f));
    spBillboardMatProp->SetAmbientColor(NiColor(1.0f, 1.0f, 1.0f));
    spBillboardMatProp->SetEmissiveColor(NiColor(1.0f, 1.0f, 1.0f));
    spBillboardVertProp = new NiVertexColorProperty;
    spBillboardVertProp->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    spBillboardVertProp->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    spDistantAlphaProp = new NiAlphaProperty;
    spDistantAlphaProp->SetAlphaTesting(true);
    spDistantAlphaProp->SetTestMode(NiAlphaProperty::TEST_GREATER);
    spDistantAlphaProp->SetTestRef(0x54);
    spDistantAlphaProp->SetAlphaBlending(false);
    spHavokFlags = new BSXFlags(3);
    CSpeedTreeRT::SetNumWindMatrices(4);
    CSpeedTreeRT::SetDropToBillboard(true);
    CSpeedTreeRT::SetTextureFlip(true);
    ShadowLightShader::ShadowProjTransform.w = (float)BSTreeManager::iCanopyShadowScale.uValue.u;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    pTask = new BSTreeManagerIOTask(this);
    pBackgroundLoadedTree = 0;
#else
    pBackgroundLoadedTreeMap = new LockFreeMap<TESObjectREFR*, BSTreeNode*>(2, 0x25, 0xC);
#endif
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0055F800 XB1.2.1 0x822B7368 PC1.2 0x0055F790 PC1.1 0x00553D60 PC1.0 0x00554350 XB1.0 ?.
BSTreeNode* BSTreeManager::CreateTreeForReference(TESObjectREFR* apTreeRefr, TESObjectTREE* apTreeObj)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: hand over the node the background task built for this reference
    if (pBackgroundLoadedTree && pTask && pTask->pData.pRef == apTreeRefr)
    {
        pBackgroundLoadedTree = 0;
        return pBackgroundLoadedTree;
    }
#endif
    NiPointer<BSTreeModel> spbasemodel;
    if (!BSTreeManager::bEnableTrees.uValue.b || !apTreeObj)
        return 0;
    if (!apTreeObj->GetModel() || !apTreeObj->cModel.Length() || (apTreeRefr && apTreeRefr->GetObjectReference() != apTreeObj))
        return 0;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: the background tree map
    BSTreeNode* ptreeNode = 0;
    BSTreeManager::TreeCritSection.Enter("na");
    if (pBackgroundLoadedTreeMap->GetAt(apTreeRefr, ptreeNode))
    {
        pBackgroundLoadedTreeMap->RemoveAt(apTreeRefr);
        BSTreeManager::TreeCritSection.Leave();
        return ptreeNode;
    }
    BSTreeManager::TreeCritSection.Leave();
#endif
    UInt32 iseed = 1;
    if (apTreeRefr)
        iseed = apTreeRefr->GetSeed();
    spbasemodel = GetInstance(true)->GetModel(apTreeObj, iseed);
    if (!spbasemodel)
        return 0;
    BSTreeModel* pmodel;
    if (spbasemodel->GetRefCount() > 2)
    {
        pmodel = new BSTreeModel;
        if (!pmodel->InitAsInstance(spbasemodel))
        {
            if (pmodel)
                delete pmodel;
            return 0;
        }
    }
    else
    {
        if (!spbasemodel->InitFromBase(apTreeObj, iseed))
            return 0;
        pmodel = spbasemodel;
    }
    float fscale = 1.0f;
    if (apTreeRefr)
        fscale = apTreeRefr->GetScale();
    BSTreeNode* pretnode = pmodel->CreateArt(fscale);
    if (pretnode)
        ((NiObjectNET*)pretnode)->SetName(apTreeObj->GetModel());
    pmodel->bInitialized = true;
    return pretnode;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0055F720 XB1.2.1 0x822B6D38 PC1.2 0x0055F6B0 PC1.1 0x00552480 PC1.0 0x00552A40 XB1.0 ?.
void DestroyTreeManager()
{
    if (pTreeManager)
    {
        delete pTreeManager;
        pTreeManager = NULL;
    }
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00552C80 PC1.0 0x00553270 XB1.0 ?.
bool BSTreeManager::IsTreeLoadPending(TESObjectREFR* apRef)
{
    bool bResult = false;
    if (!apRef || apRef->GetObjectReference()->GetFormType() != TREE_ID)
        return bResult;
    if (pTask && pTask->PollFinished())
        return bResult;
    TESObjectTREE* pTree = (TESObjectTREE*)apRef->GetObjectReference();
    if (!pTree || !pModelMap)
        return bResult;
    NiPointer<BSTreeModel>* pModels = 0;
    if (!pModelMap->GetAt(pTree, pModels) || !pModels)
        return bResult;
    UInt32 uiSeed = apRef->GetSeed();
    bool bEmptySlot = false;
    bool bAllInitialized = true;
    BSTreeModel* pFound = 0;
    for (SInt32 i = 0; i < 1; i++)
    {
        BSTreeModel* pModel = pModels[i];
        if (pModel)
        {
            if (pModel->iSeed == uiSeed)
            {
                pFound = pModel;
                break;
            }
            if (!pModel->bInitialized)
                bAllInitialized = false;
        }
        else
            bEmptySlot = true;
    }
    if ((pFound && pFound->bInitialized) || (!bEmptySlot && bAllInitialized))
        bResult = true;
    return bResult;
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00553830 PC1.0 0x00553E20 XB1.0 ?.
void BSTreeManager::QueueTreeLoad(TESObjectREFR* apRef, TESObjectTREE* apTree)
{
    if (pBackgroundLoadedTree)
    {
        delete pBackgroundLoadedTree;
        pBackgroundLoadedTree = 0;
    }
    IOInterface<BSTreeLoadData>::Task* pLoad = pTask;
    if (pLoad)
    {
        pLoad->pData.pRef = apRef;
        pLoad->pData.pTree = apTree;
        BackgroundTaskManager::Get()->AddTask(pLoad);
    }
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00553F70 PC1.0 0x00554560 XB1.0 ?.
void BSTreeManager::BackgroundLoadTree(TESObjectREFR* apRef, TESObjectTREE* apTree)
{
    pBackgroundLoadedTree = CreateTreeForReference(apRef, apTree);
    if (apTree)
    {
        char acPath[0x100];
        apTree->GetBillboardTextureFilename(acPath);
        tes->CreateTextureImage(acPath, false, true);
    }
}
#endif

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0055E2A0 XB1.2.1 0x822B6768 PC1.2 0x007D7640 PC1.1 0x00711910 PC1.0 0x006FD120 XB1.0 ?.

template <>
inline NiPointer<QueuedReference>& NiPointer<QueuedReference>::operator=(const NiPointer<QueuedReference>& arOther)
{
    if (m_pObject != arOther.m_pObject)
    {
        if (GetPointer())
            m_pObject->DecRefCount();
        m_pObject = arOther.m_pObject;
        if (GetPointer())
            m_pObject->IncRefCount();
    }
    return *this;
}

typedef LockFreeMap<TESObjectREFR *, NiPointer<QueuedReference > > RefMap;
typedef RefMap::HashListNode RefMapNode;

// The reference-map destructor has the same body, but a different vtable.

// FUNCTION PC1.2.1 0x0055E6B0 XB1.2.1 ? PC1.2 0x0055EB20 PC1.1 0x005538E0 PC1.0 0x00553ED0 XB1.0 ?.
template NiTPointerMap<TESObjectTREE *, NiPointer<BSTreeModel > *>::~NiTPointerMap();

// FUNCTION PC1.2.1 0x0055E720 XB1.2.1 ? PC1.2 0x0055EB90 PC1.1 - PC1.0 0x007189E0 XB1.0 ?.
LockFreeMap<TESObjectREFR*, BSTreeNode*>::LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize)
{
    iCount = 0;
    iNumBuckets = auiNumBuckets;
    pBuckets = new Bucket[auiNumBuckets];
    pReferencedNodes = (void**)new void*[auiMaxThreads * 3];
    iDeleteBatchSize = auiDeleteBatchSize;
    pInterfaceManager = new ThreadSpecificInterfaceManager(auiMaxThreads);
}

void FormHeap_Free(void* apMem);

// Clears the lock-free map: destroys the thread interfaces, frees every node (releasing its key) and, unless
// abKeepExtra, recreates the interface manager for the same thread count. Nothing happens without a manager.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0055F3C0 XB1.2.1 ? PC1.2 F0x0043C790 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// FUNCTION PC1.2.1 F0x0055F3C0 XB1.2.1 ? PC1.2 F0x0043C790 PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 0x0055F3C0 XB1.2.1 0x82159240 PC1.2 0x0043C790 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<char const *, Model * >::RemoveAll(bool abCalledByDestructor)
{
    ThreadSpecificInterfaceManager* pManager = (ThreadSpecificInterfaceManager*)pInterfaceManager;
    if (!pManager)
        return;
    UInt32 imaxThreads = *(UInt32*)pManager;
    pManager->DestroyModelMapInterfaces();
    operator delete(pManager);
    pInterfaceManager = 0;
    iCount = 0;
    for (UInt32 i = 0; i < iNumBuckets; i++) {
        HashListNode* pEntry = pBuckets[i].GetPointer();
        pBuckets[i].Clear();
        while (pEntry) {
            HashListNode* pnext = pEntry->pNext.GetPointer();
            pEntry->pNext.Clear();
            pEntry->Data = 0;
            DeleteKey(pEntry->Key);
            delete pEntry;
            pEntry = pnext;
        }
    }
    if (!abCalledByDestructor)
        pInterfaceManager = new ThreadSpecificInterfaceManager(imaxThreads);
}

// Returns the canopy shadow texture of the tree manager: loaded from CanopyShadow.dds the first time, or a 16x16
// white texture when it cannot be loaded.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0055FDF0 XB1.2.1 0x822B7890 PC1.2 0x0055FD80 PC1.1 0x00553430 PC1.0 0x00553A20 XB1.0 ?.
NiTexture* BSTreeManager::GetCanopyShadow()
{
	if (!BSTreeManager::GetInstance(true)->spCanopyShadow)
	{
		BSTreeManager::GetInstance(true)->spCanopyShadow = (NiSourceTexture*)(tes
			? tes->CreateTextureImage("Data\\Textures\\Trees\\CanopyShadow.dds", 1, 0)
			: NiPointer<NiSourceTexture>(0));
		SetGlobalCanopyShadowTexture(BSTreeManager::GetInstance(true)->spCanopyShadow);
	}
	if (!BSTreeManager::GetInstance(true)->spCanopyShadow)
	{
		NiPixelData* pPixels = new NiPixelData(16, 16, NiPixelFormat::RGB24, 1, 1);
		UInt8* pRow = pPixels->GetPixels();
		for (UInt32 y = 0; y < 16; y++)
		{
			for (UInt32 x = 0; x < 16; x++)
			{
				pRow[x * 3] = 0xFF;
				pRow[x * 3 + 1] = 0xFF;
				pRow[x * 3 + 2] = 0xFF;
			}
			pRow += 48;
		}
		pPixels->MarkAsChanged();
		BSTreeManager::GetInstance(true)->spCanopyShadow =
			NiSourceTexture::Create(pPixels, NiSourceTexture::ms_kDefaultPrefs);
		g_spCanopyShadowTexture = (NiSourceTexture*)(NiTexture*)BSTreeManager::GetInstance(true)->spCanopyShadow;
	}
	if (!pTreeManager)
		pTreeManager = new BSTreeManager;
	return pTreeManager->spCanopyShadow;
}

typedef LockFreeMap<char const *, Model * > ModelMap;
typedef ModelMap::HashListNode ModelMapNode;

typedef LockFreeMap<__int64, NiPointer<BSTask<__int64 > > > TaskMap;
typedef TaskMap::HashListNode TaskMapNode;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0055F4C0 XB1.2.1 0x822B7E00 PC1.2 0x0043C600 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelMap::SetAt(const char* aKey, Model* aValue, bool abReplace)
{
    LockFreeMapInterface* pInterface = GetInterface();
    return pInterface->SetAt(pInterface->pOwner->GetBucketForKey(aKey), aKey, aValue, abReplace);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055F510 XB1.2.1 0x82159538 PC1.2 0x0043C570 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelMap::RemoveAt(const char* aKey)
{
    LockFreeMapInterface* pInterface = GetInterface();
    return pInterface->RemoveAt(pInterface->pOwner->GetBucketForKey(aKey), aKey);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0055E810 XB1.2.1 0x82158620 PC1.2 0x00438C70 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelMap::Remove(Model* aValue)
{
    for (UInt32 i = 0; i < iNumBuckets; i++)
    {
        if (Remove(i, aValue))
            return true;
    }
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0055F0B0 XB1.2.1 0x82159300 PC1.2 0x0043A990 PC1.1 - PC1.0 - XB1.0 ?.
void ThreadSpecificInterfaceManager::DestroyModelMapInterfaces()
{
    for (UInt32 i = 0; i < uiMaxThreads; i++)
    {
        ModelMap::LockFreeMapInterface* volatile pEntry = (ModelMap::LockFreeMapInterface*)pEntries[i].pInterface;
        ModelMap::LockFreeMapInterface* volatile pDelete = pEntry;
        if (pDelete)
        {
            ModelMap::LockFreeMapInterface* pCur = pDelete;
            while (pCur->iDeleteCount)
                pCur->ScanForDeletedNodes();
            delete pCur;
        }
    }
    delete pEntries;
    TlsFree(dwTlsIndex);
}

typedef LockFreeMap<char const *, Model * > ModelMap;

// Inserts a node, or replaces the value of an existing one when abReplace is set.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0055F120 XB1.2.1 0x822B81B0 PC1.2 0x0043A6E0 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelMap::LockFreeMapInterface::SetAt(UInt32 aiBucket, const char* aKey, Model* const& arData, bool abReplaceExisting)
{
    MarkedPointer<HashListNode> UnmarkedCurrent;
    MarkedPointer<HashListNode> UnmarkedNode;
    bool bresult = true;
    HashListNode* pnode = 0;
    for (;;)
    {
        if (Find(aiBucket, aKey))
        {
            delete pnode;
            if (abReplaceExisting)
                Current.GetPointer()->Data = arData;
            else
                bresult = false;
            break;
        }
        if (!pnode)
            pnode = new HashListNode(pOwner->CopyKey(aKey), arData);
        UnmarkedCurrent.pPointer = Current.GetPointer();
        UnmarkedCurrent.SetMark(false);
        UnmarkedNode.pPointer = pnode;
        UnmarkedNode.SetMark(false);
        pnode->pNext = UnmarkedCurrent;
        if (CompareAndSwapPtrEx((void* volatile*)pPrev, (void*)(intptr_t)UnmarkedNode, (void*)(intptr_t)UnmarkedCurrent))
        {
            pOwner->IncrementCount();
            break;
        }
    }
    ClearReferencedNodes();
    return bresult;
}

// Marks the key's node deleted, then unlinks it.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0055F270 XB1.2.1 0x821595A0 PC1.2 0x0043A470 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelMap::LockFreeMapInterface::RemoveAt(UInt32 aiBucket, const char* aKey)
{
    bool bResult;
    for (;;)
    {
        if (!Find(aiBucket, aKey))
        {
            bResult = false;
            break;
        }
        MarkedPointer<HashListNode> UnmarkedNext(Next.GetPointer());
        UnmarkedNext.SetMark(false);
        MarkedPointer<HashListNode> MarkedNext(Next.GetPointer());
        MarkedNext.SetMark(true);
        if (!CompareAndSwapPtrEx((void* volatile*)&Current.GetPointer()->pNext, (void*)(intptr_t)MarkedNext, (void*)(intptr_t)UnmarkedNext))
            continue;
        Current.GetPointer()->Data = 0;
        MarkedPointer<HashListNode> UnmarkedCurrent(Current.GetPointer());
        UnmarkedCurrent.SetMark(false);
        if (CompareAndSwapPtrEx((void* volatile*)pPrev, (void*)(intptr_t)UnmarkedNext, (void*)(intptr_t)UnmarkedCurrent))
            DeleteNode(Current.GetPointer());
        else
            Find(aiBucket, aKey);
        pOwner->DecrementCount();
        bResult = true;
        break;
    }
    ClearReferencedNodes();
    return bResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0055F380 XB1.2.1 0x822B7ED0 PC1.2 0x0043ABD0 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelMap::SetAt(UInt32 aiBucket, const char* aKey, Model* aValue, bool abReplace)
{
    return GetInterface()->SetAt(aiBucket, aKey, aValue, abReplace);
}

// INIT PC1.2.1 0x009F90D0 XB1.2.1 ? PC1.2 0x009F8DF0 PC1.1 0x009C5650 PC1.0 0x009B6ED0 XB1.0 ?.
// DEST PC1.2.1 0x00A23600 XB1.2.1 ? PC1.2 0x00A23320 PC1.1 0x009F8A90 PC1.0 0x009E7410 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B125E8 XB1.2.1 0x82A74650 PC1.2 0x00B125E8 PC1.1 0x00AF9878 PC1.0 0x00AE07F8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSTreeManager::bEnableTrees("bEnableTrees:SpeedTree", true);

// Game settings defined in this file.
// INIT PC1.2.1 0x009F8EF0 XB1.2.1 ? PC1.2 0x009F8C10 PC1.1 0x009C5510 PC1.0 0x009B6D90 XB1.0 ?.
// DEST PC1.2.1 0x00A23560 XB1.2.1 ? PC1.2 0x00A23280 PC1.1 0x009F89F0 PC1.0 0x009E7370 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39E08 XB1.2.1 ? PC1.2 0x00B39E08 PC1.1 0x00AF98A8 PC1.0 0x00AE0828 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSTreeManager::fTreeNearDistanceBase("fTreeNearDistanceBase", 2048.0f);

// INIT PC1.2.1 0x009F8F20 XB1.2.1 ? PC1.2 0x009F8C40 PC1.1 0x009C5530 PC1.0 0x009B6DB0 XB1.0 ?.
// DEST PC1.2.1 0x00A23570 XB1.2.1 ? PC1.2 0x00A23290 PC1.1 0x009F8A00 PC1.0 0x009E7380 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39E10 XB1.2.1 ? PC1.2 0x00B39E10 PC1.1 0x00AF9868 PC1.0 0x00AE07E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSTreeManager::fTreeFarDistanceBase("fTreeFarDistanceBase", 16384.0f);

// Game settings defined in this file.
// INIT PC1.2.1 0x009F8F50 XB1.2.1 ? PC1.2 0x009F8C70 PC1.1 0x009C5550 PC1.0 0x009B6DD0 XB1.0 ?.
// DEST PC1.2.1 0x00A23580 XB1.2.1 ? PC1.2 0x00A232A0 PC1.1 0x009F8A10 PC1.0 0x009E7390 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39E18 XB1.2.1 ? PC1.2 0x00B39E18 PC1.1 0x00AF98C0 PC1.0 0x00AE0840 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSTreeManager::fTreeSizeConversion("fTreeSizeConversion", 1e+01f);

// INIT PC1.2.1 0x009F8F80 XB1.2.1 ? PC1.2 0x009F8CA0 PC1.1 0x009C5570 PC1.0 0x009B6DF0 XB1.0 ?.
// DEST PC1.2.1 0x00A23590 XB1.2.1 ? PC1.2 0x00A232B0 PC1.1 0x009F8A20 PC1.0 0x009E73A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39E20 XB1.2.1 ? PC1.2 0x00B39E20 PC1.1 0x00AF9810 PC1.0 0x00AE0790 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSTreeManager::fTreeWindVariance("fTreeWindVariance", 0.05f);

// INIT PC1.2.1 0x009F8FB0 XB1.2.1 ? PC1.2 0x009F8CD0 PC1.1 0x009C5590 PC1.0 0x009B6E10 XB1.0 ?.
// DEST PC1.2.1 0x00A235A0 XB1.2.1 ? PC1.2 0x00A232C0 PC1.1 0x009F8A30 PC1.0 0x009E73B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39E28 XB1.2.1 ? PC1.2 0x00B39E28 PC1.1 0x00AF9818 PC1.0 0x00AE0798 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSTreeManager::fLeafRockTimeScale("fLeafRockTimeScale", 2.0f);

// INIT PC1.2.1 0x009F8FE0 XB1.2.1 ? PC1.2 0x009F8D00 PC1.1 0x009C55B0 PC1.0 0x009B6E30 XB1.0 ?.
// DEST PC1.2.1 0x00A235B0 XB1.2.1 ? PC1.2 0x00A232D0 PC1.1 0x009F8A40 PC1.0 0x009E73C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39E30 XB1.2.1 ? PC1.2 0x00B39E30 PC1.1 0x00AF9870 PC1.0 0x00AE07F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSTreeManager::fLeafRustleTimeScale("fLeafRustleTimeScale", 0.5f);

// INIT PC1.2.1 0x009F9010 XB1.2.1 ? PC1.2 0x009F8D30 PC1.1 0x009C55D0 PC1.0 0x009B6E50 XB1.0 ?.
// DEST PC1.2.1 0x00A235C0 XB1.2.1 ? PC1.2 0x00A232E0 PC1.1 0x009F8A50 PC1.0 0x009E73D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39E38 XB1.2.1 ? PC1.2 0x00B39E38 PC1.1 0x00AF9824 PC1.0 0x00AE07A4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSTreeManager::fLeafRockSpeedSwayInfluence("fLeafRockSpeedSwayInfluence", 1.0f);

// INIT PC1.2.1 0x009F9040 XB1.2.1 ? PC1.2 0x009F8D60 PC1.1 0x009C55F0 PC1.0 0x009B6E70 XB1.0 ?.
// DEST PC1.2.1 0x00A235D0 XB1.2.1 ? PC1.2 0x00A232F0 PC1.1 0x009F8A60 PC1.0 0x009E73E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39E40 XB1.2.1 ? PC1.2 0x00B39E40 PC1.1 0x00AF9898 PC1.0 0x00AE0818 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSTreeManager::fLeafRustleSpeedSwayInfluence("fLeafRustleSpeedSwayInfluence", 1.0f);

// INIT PC1.2.1 0x009F9070 XB1.2.1 ? PC1.2 0x009F8D90 PC1.1 0x009C5610 PC1.0 0x009B6E90 XB1.0 ?.
// DEST PC1.2.1 0x00A235E0 XB1.2.1 ? PC1.2 0x00A23300 PC1.1 0x009F8A70 PC1.0 0x009E73F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39E48 XB1.2.1 ? PC1.2 0x00B39E48 PC1.1 0x00AF9808 PC1.0 0x00AE0788 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSTreeManager::fLeafRockAmountSwayInfluence("fLeafRockAmountSwayInfluence", 1.0f);

// INIT PC1.2.1 0x009F90A0 XB1.2.1 ? PC1.2 0x009F8DC0 PC1.1 0x009C5630 PC1.0 0x009B6EB0 XB1.0 ?.
// DEST PC1.2.1 0x00A235F0 XB1.2.1 ? PC1.2 0x00A23310 PC1.1 0x009F8A80 PC1.0 0x009E7400 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39E50 XB1.2.1 ? PC1.2 0x00B39E50 PC1.1 0x00AF98C8 PC1.0 0x00AE0848 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> BSTreeManager::fLeafRustleAmountSwayInfluence("fLeafRustleAmountSwayInfluence", 1.0f);

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0055E810 XB1.2.1 0x82158620 PC1.2 F0x00438C70 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,BSTreeNode*>::Remove(BSTreeNode* aValue)
{
    return reinterpret_cast<LockFreeMap<const char*, Model*>*>(this)->LockFreeMap<const char*, Model*>::Remove(reinterpret_cast<Model*>(aValue));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0055E810 XB1.2.1 0x82158620 PC1.2 F0x00438C70 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<const char*,KFModel*>::Remove(KFModel* aValue)
{
    return reinterpret_cast<LockFreeMap<const char*, Model*>*>(this)->LockFreeMap<const char*, Model*>::Remove(reinterpret_cast<Model*>(aValue));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0055F510 XB1.2.1 0x82159538 PC1.2 F0x0043C570 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,BSTreeNode*>::RemoveAt(TESObjectREFR* aKey)
{
    return reinterpret_cast<LockFreeMap<const char*, Model*>*>(this)->LockFreeMap<const char*, Model*>::RemoveAt(reinterpret_cast<const char*>(aKey));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0055F510 XB1.2.1 0x82159538 PC1.2 F0x0043C570 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<const char*,KFModel*>::RemoveAt(const char* aKey)
{
    return reinterpret_cast<LockFreeMap<const char*, Model*>*>(this)->LockFreeMap<const char*, Model*>::RemoveAt(aKey);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0055F380 XB1.2.1 0x822B7ED0 PC1.2 F0x0043ABD0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,BSTreeNode*>::SetAt(unsigned int auiThread, TESObjectREFR* aKey, BSTreeNode* aValue, bool abReplace)
{
    return reinterpret_cast<LockFreeMap<const char*, Model*>*>(this)->LockFreeMap<const char*, Model*>::SetAt(auiThread, reinterpret_cast<const char*>(aKey), reinterpret_cast<Model*>(aValue), abReplace);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0055F4C0 XB1.2.1 0x822B7E00 PC1.2 F0x0043C600 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,BSTreeNode*>::SetAt(TESObjectREFR* aKey, BSTreeNode* aValue, bool abReplace)
{
    return reinterpret_cast<LockFreeMap<const char*, Model*>*>(this)->LockFreeMap<const char*, Model*>::SetAt(reinterpret_cast<const char*>(aKey), reinterpret_cast<Model*>(aValue), abReplace);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0055F380 XB1.2.1 0x822B7ED0 PC1.2 F0x0043ABD0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<const char*,KFModel*>::SetAt(unsigned int auiThread, const char* aKey, KFModel* aValue, bool abReplace)
{
    return reinterpret_cast<LockFreeMap<const char*, Model*>*>(this)->LockFreeMap<const char*, Model*>::SetAt(auiThread, aKey, reinterpret_cast<Model*>(aValue), abReplace);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0055F4C0 XB1.2.1 0x822B7E00 PC1.2 F0x0043C600 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<const char*,KFModel*>::SetAt(const char* aKey, KFModel* aValue, bool abReplace)
{
    return reinterpret_cast<LockFreeMap<const char*, Model*>*>(this)->LockFreeMap<const char*, Model*>::SetAt(aKey, reinterpret_cast<Model*>(aValue), abReplace);
}
