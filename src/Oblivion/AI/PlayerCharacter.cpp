// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/PlayerCharacter.cpp).
#include "BSHavok/bhkBlendController.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkForceController.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "TESShared/Havok/ViewCaster.h"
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
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCloningProcess.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElementsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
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
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/type/hkColor.h>
#include <intrin.h>
#include <io.h>
#include <malloc.h>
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
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Misc/calendar.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/LevelUpMenu.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#include "Oblivion/Interface/Menus/LoadMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/PauseMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/NightEyeEffect.h"
#include "Oblivion/Magic/ShieldEffect.h"
#include "Oblivion/Magic/SunDamageEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/Misc/MoviePlayer.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathLow.h"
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
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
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
#include "TESShared/GamePlayFormulas.h"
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
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffect.h"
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
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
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
#include "xmmintrin.h"
#include "TESShared/GlobalFunc.h"
#include "TESShared/BipedAnim.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSShader/BSShader.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FDAC0 XB1.2.1 ? PC1.2 0x009FD7E0 PC1.1 0x009D1220 PC1.0 0x009C1050 XB1.0 ?.
// DEST PC1.2.1 0x00A25860 XB1.2.1 ? PC1.2 0x00A25580 PC1.1 0x009F9E80 PC1.0 0x009E8800 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14E88 XB1.2.1 ? PC1.2 0x00B14E88 PC1.1 0x00AFDF84 PC1.0 0x00AE482C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bInstantLevelUp("bInstantLevelUp:GamePlay", false);
// INIT PC1.2.1 0x009FDB20 XB1.2.1 ? PC1.2 0x009FD840 PC1.1 0x009D1240 PC1.0 0x009C1070 XB1.0 ?.
// DEST PC1.2.1 0x00A25890 XB1.2.1 ? PC1.2 0x00A255B0 PC1.1 0x009F9E90 PC1.0 0x009E8810 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14E90 XB1.2.1 ? PC1.2 0x00B14E90 PC1.1 0x00AFDF4C PC1.0 0x00AE47F4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bHealthBarShowing("bHealthBarShowing:GamePlay", false);
// INIT PC1.2.1 0x009FDB80 XB1.2.1 ? PC1.2 0x009FD8A0 PC1.1 0x009D1260 PC1.0 0x009C1090 XB1.0 ?.
// DEST PC1.2.1 0x00A258C0 XB1.2.1 ? PC1.2 0x00A255E0 PC1.1 0x009F9EA0 PC1.0 0x009E8820 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14E98 XB1.2.1 0x82A74FEC PC1.2 0x00B14E98 PC1.1 0x00AFDF3C PC1.0 0x00AE47E4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bEssentialTakeNoDamage("bEssentialTakeNoDamage:GamePlay", true);
// INIT PC1.2.1 0x009FDBE0 XB1.2.1 ? PC1.2 0x009FD900 PC1.1 0x009D1280 PC1.0 0x009C10B0 XB1.0 ?.
// DEST PC1.2.1 0x00A258F0 XB1.2.1 ? PC1.2 0x00A25610 PC1.1 0x009F9EB0 PC1.0 0x009E8830 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14EA0 XB1.2.1 ? PC1.2 0x00B14EA0 PC1.1 0x00AFDEEC PC1.0 0x00AE4794 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bAllowHavokGrabTheLiving("bAllowHavokGrabTheLiving:GamePlay", false);
// INIT PC1.2.1 0x009FDC40 XB1.2.1 ? PC1.2 0x009FD960 PC1.1 0x009D12A0 PC1.0 0x009C10D0 XB1.0 ?.
// DEST PC1.2.1 0x00A25920 XB1.2.1 ? PC1.2 0x00A25640 PC1.1 0x009F9EC0 PC1.0 0x009E8840 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14EA8 XB1.2.1 ? PC1.2 0x00B14EA8 PC1.1 0x00AFDF14 PC1.0 0x00AE47B4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bTrackLevelUps("bTrackLevelUps:GamePlay", true);
// INIT PC1.2.1 0x009FDCA0 XB1.2.1 ? PC1.2 0x009FD9C0 PC1.1 0x009D12C0 PC1.0 0x009C10F0 XB1.0 ?.
// DEST PC1.2.1 0x00A25950 XB1.2.1 ? PC1.2 0x00A25670 PC1.1 0x009F9ED0 PC1.0 0x009E8850 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14EB0 XB1.2.1 ? PC1.2 0x00B14EB0 PC1.1 0x00AFDF44 PC1.0 0x00AE47EC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fDifficulty("fDifficulty:GamePlay", 0.0f);
// INIT PC1.2.1 0x009FDD00 XB1.2.1 ? PC1.2 0x009FDA20 PC1.1 0x009D12E0 PC1.0 0x009C1110 XB1.0 ?.
// DEST PC1.2.1 0x00A25980 XB1.2.1 ? PC1.2 0x00A256A0 PC1.1 0x009F9EE0 PC1.0 0x009E8860 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14EB8 XB1.2.1 ? PC1.2 0x00B14EB8 PC1.1 0x00AFDF00 PC1.0 0x00AE47A0 XB1.0 ?. Name src: OR PDB
#if OBLIVION_VERSION < OBLIVION_1_1_425
// 1.1 change: 1.0 default path is empty (level-up log goes to the working directory).
SettingT<INISettingCollection> sTrackLevelUpPath("sTrackLevelUpPath:GamePlay", "");
#else
SettingT<INISettingCollection> sTrackLevelUpPath("sTrackLevelUpPath:GamePlay", "\\\\vault\\TES4\\LevelData\\");
#endif
// INIT PC1.2.1 0x009FDD60 XB1.2.1 ? PC1.2 0x009FDA80 PC1.1 0x009D1300 PC1.0 0x009C1130 XB1.0 ?.
// DEST PC1.2.1 0x00A259B0 XB1.2.1 ? PC1.2 0x00A256D0 PC1.1 0x009F9EF0 PC1.0 0x009E8870 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14EC0 XB1.2.1 ? PC1.2 0x00B14EC0 PC1.1 0x00AFDF74 PC1.0 0x00AE481C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fCameraCasterSize("fCameraCasterSize:HAVOK", 1.0f);
// INIT PC1.2.1 0x009FDDC0 XB1.2.1 ? PC1.2 0x009FDAE0 PC1.1 0x009D1320 PC1.0 0x009C1150 XB1.0 ?.
// DEST PC1.2.1 0x00A259E0 XB1.2.1 ? PC1.2 0x00A25700 PC1.1 0x009F9F00 PC1.0 0x009E8880 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14EC8 XB1.2.1 ? PC1.2 0x00B14EC8 PC1.1 0x00AFDF30 PC1.0 0x00AE47D0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iJoystickMoveFrontBack("iJoystickMoveFrontBack:Controls", 2);
// INIT PC1.2.1 0x009FDE20 XB1.2.1 ? PC1.2 0x009FDB40 PC1.1 0x009D1340 PC1.0 0x009C1170 XB1.0 ?.
// DEST PC1.2.1 0x00A25A10 XB1.2.1 ? PC1.2 0x00A25730 PC1.1 0x009F9F10 PC1.0 0x009E8890 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14ED0 XB1.2.1 ? PC1.2 0x00B14ED0 PC1.1 0x00AFDF54 PC1.0 0x00AE47FC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iJoystickMoveLeftRight("iJoystickMoveLeftRight:Controls", 1);
// INIT PC1.2.1 0x009FDE80 XB1.2.1 ? PC1.2 0x009FDBA0 PC1.1 0x009D1360 PC1.0 0x009C1190 XB1.0 ?.
// DEST PC1.2.1 0x00A25A40 XB1.2.1 ? PC1.2 0x00A25760 PC1.1 0x009F9F20 PC1.0 0x009E88A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14ED8 XB1.2.1 ? PC1.2 0x00B14ED8 PC1.1 0x00AFDED4 PC1.0 0x00AE477C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iJoystickLookUpDown("iJoystickLookUpDown:Controls", 6);
// INIT PC1.2.1 0x009FDEE0 XB1.2.1 ? PC1.2 0x009FDC00 PC1.1 0x009D1380 PC1.0 0x009C11B0 XB1.0 ?.
// DEST PC1.2.1 0x00A25A70 XB1.2.1 ? PC1.2 0x00A25790 PC1.1 0x009F9F30 PC1.0 0x009E88B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14EE0 XB1.2.1 ? PC1.2 0x00B14EE0 PC1.1 0x00AFDF94 PC1.0 0x00AE483C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iJoystickLookLeftRight("iJoystickLookLeftRight:Controls", 3);
// INIT PC1.2.1 0x009FDF40 XB1.2.1 ? PC1.2 0x009FDC60 PC1.1 0x009D13A0 PC1.0 0x009C1250 XB1.0 ?.
// DEST PC1.2.1 0x00A25AA0 XB1.2.1 ? PC1.2 0x00A257C0 PC1.1 0x009F9F40 PC1.0 0x009E8900 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14EE8 XB1.2.1 ? PC1.2 0x00B14EE8 PC1.1 0x00AFDFA4 PC1.0 0x00AE484C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fMouseSensitivity("fMouseSensitivity:Controls", 0.002f);
// INIT PC1.2.1 0x009FDFA0 XB1.2.1 ? PC1.2 0x009FDCC0 PC1.1 0x009D13C0 PC1.0 0x009C11D0 XB1.0 ?.
// DEST PC1.2.1 0x00A25AD0 XB1.2.1 ? PC1.2 0x00A257F0 PC1.1 0x009F9F50 PC1.0 0x009E88C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14EF0 XB1.2.1 ? PC1.2 0x00B14EF0 PC1.1 0x00AFE030 PC1.0 0x00AE48D8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fJoystickMoveFBMult("fJoystickMoveFBMult:Controls", 1.0f);
// INIT PC1.2.1 0x009FE000 XB1.2.1 ? PC1.2 0x009FDD20 PC1.1 0x009D13E0 PC1.0 0x009C11F0 XB1.0 ?.
// DEST PC1.2.1 0x00A25B00 XB1.2.1 ? PC1.2 0x00A25820 PC1.1 0x009F9F60 PC1.0 0x009E88D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14EF8 XB1.2.1 ? PC1.2 0x00B14EF8 PC1.1 0x00AFDEDC PC1.0 0x00AE47DC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fJoystickMoveLRMult("fJoystickMoveLRMult:Controls", 1.0f);
// INIT PC1.2.1 0x009FE060 XB1.2.1 ? PC1.2 0x009FDD80 PC1.1 0x009D1400 PC1.0 0x009C1210 XB1.0 ?.
// DEST PC1.2.1 0x00A25B30 XB1.2.1 ? PC1.2 0x00A25850 PC1.1 0x009F9F70 PC1.0 0x009E88E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14F00 XB1.2.1 ? PC1.2 0x00B14F00 PC1.1 0x00AFDFC4 PC1.0 0x00AE4784 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fJoystickLookUDMult("fJoystickLookUDMult:Controls", 0.02f);
// INIT PC1.2.1 0x009FE0C0 XB1.2.1 ? PC1.2 0x009FDDE0 PC1.1 0x009D1420 PC1.0 0x009C1230 XB1.0 ?.
// DEST PC1.2.1 0x00A25B60 XB1.2.1 ? PC1.2 0x00A25880 PC1.1 0x009F9F80 PC1.0 0x009E88F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14F08 XB1.2.1 ? PC1.2 0x00B14F08 PC1.1 0x00AFDEF4 PC1.0 0x00AE486C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fJoystickLookLRMult("fJoystickLookLRMult:Controls", 0.02f);
#ifdef VIBLIVION_SDL
// Stick look's own sensitivity (Controls menu), in place of fMouseSensitivity; the default is that one's.
SettingT<INISettingCollection> fJoystickLookSensitivity("fJoystickLookSensitivity:Controls", 0.002f);
// Move along the stick's angle rather than the nearest of 8 directions (HighProcess::Move).
SettingT<INISettingCollection> bAnalogMovement("bAnalogMovement:Controls", true);
// Stick look starts at fJoystickLookAccelStart of full speed and reaches it after fJoystickLookAccelTime seconds held.
SettingT<INISettingCollection> fJoystickLookAccelStart("fJoystickLookAccelStart:Controls", 0.5f);
SettingT<INISettingCollection> fJoystickLookAccelTime("fJoystickLookAccelTime:Controls", 0.4f);
#endif
// INIT PC1.2.1 0x009FE120 XB1.2.1 ? PC1.2 0x009FDE40 PC1.1 0x009D1440 PC1.0 0x009C1270 XB1.0 ?.
// DEST PC1.2.1 0x00A25B90 XB1.2.1 ? PC1.2 0x00A258B0 PC1.1 0x009F9F90 PC1.0 0x009E8910 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14F10 XB1.2.1 ? PC1.2 0x00B14F10 PC1.1 0x00AFE054 PC1.0 0x00AE48FC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fDlgFocus("fDlgFocus:Interface", 2.1f);
// INIT PC1.2.1 0x009FE180 XB1.2.1 ? PC1.2 0x009FDEA0 PC1.1 0x009D1460 PC1.0 0x009C1290 XB1.0 ?.
// DEST PC1.2.1 0x00A25BC0 XB1.2.1 ? PC1.2 0x00A258E0 PC1.1 0x009F9FA0 PC1.0 0x009E8920 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14F18 XB1.2.1 ? PC1.2 0x00B14F18 PC1.1 0x00AFE018 PC1.0 0x00AE48C0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fDlgLookDegStart("fDlgLookDegStart:Interface", 2.0f);
// INIT PC1.2.1 0x009FE1E0 XB1.2.1 ? PC1.2 0x009FDF00 PC1.1 0x009D1480 PC1.0 0x009C12B0 XB1.0 ?.
// DEST PC1.2.1 0x00A25BF0 XB1.2.1 ? PC1.2 0x00A25910 PC1.1 0x009F9FB0 PC1.0 0x009E8930 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14F20 XB1.2.1 ? PC1.2 0x00B14F20 PC1.1 0x00AFDF5C PC1.0 0x00AE4804 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fDlgLookDegStop("fDlgLookDegStop:Interface", 0.2f);
// INIT PC1.2.1 0x009FE240 XB1.2.1 ? PC1.2 0x009FDF60 PC1.1 0x009D14A0 PC1.0 0x009C12D0 XB1.0 ?.
// DEST PC1.2.1 0x00A25C20 XB1.2.1 ? PC1.2 0x00A25940 PC1.1 0x009F9FC0 PC1.0 0x009E8940 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14F28 XB1.2.1 ? PC1.2 0x00B14F28 PC1.1 0x00AFDEE4 PC1.0 0x00AE478C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fDlgLookAdj("fDlgLookAdj:Interface", 0.0f);
// INIT PC1.2.1 0x009FE2A0 XB1.2.1 ? PC1.2 0x009FDFC0 PC1.1 0x009D14C0 PC1.0 0x009C12F0 XB1.0 ?.
// DEST PC1.2.1 0x00A25C50 XB1.2.1 ? PC1.2 0x00A25970 PC1.1 0x009F9FD0 PC1.0 0x009E8950 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14F30 XB1.2.1 ? PC1.2 0x00B14F30 PC1.1 0x00AFDF64 PC1.0 0x00AE480C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fDlgLookMult("fDlgLookMult:Interface", 0.3f);
// INIT PC1.2.1 0x009FE300 XB1.2.1 ? PC1.2 0x009FE020 PC1.1 0x009D14E0 PC1.0 0x009C1310 XB1.0 ?.
// DEST PC1.2.1 0x00A25C80 XB1.2.1 ? PC1.2 0x00A259A0 PC1.1 0x009F9FE0 PC1.0 0x009E8960 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14F38 XB1.2.1 ? PC1.2 0x00B14F38 PC1.1 0x00AFDF9C PC1.0 0x00AE4844 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bInvertYValues("bInvertYValues:Controls", false);
#ifdef VIBLIVION_SDL
// Swap raw-joystick look axes for 4-axis pads whose Z/Rz are reversed (Controls menu, InputSDL).
SettingT<INISettingCollection> bSwapJoystickLookAxes("bSwapJoystickLookAxes:Controls", false);
#endif
// INIT PC1.2.1 0x009FE360 XB1.2.1 ? PC1.2 0x009FE080 PC1.1 0x009D1500 PC1.0 0x009C1330 XB1.0 ?.
// DEST PC1.2.1 0x00A25CB0 XB1.2.1 ? PC1.2 0x00A259D0 PC1.1 0x009F9FF0 PC1.0 0x009E8970 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14F40 XB1.2.1 ? PC1.2 0x00B14F40 PC1.1 0x00AFE038 PC1.0 0x00AE48E0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDisablePlayerCollision("bDisablePlayerCollision:HAVOK", false);
// INIT PC1.2.1 0x009FE3C0 XB1.2.1 ? PC1.2 0x009FE0E0 PC1.1 0x009D1520 PC1.0 0x009C1350 XB1.0 ?.
// DEST PC1.2.1 0x00A25CE0 XB1.2.1 ? PC1.2 0x00A25A00 PC1.1 0x009FA000 PC1.0 0x009E8980 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14F48 XB1.2.1 ? PC1.2 0x00B14F48 PC1.1 0x00AFDFBC PC1.0 0x00AE4864 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bEnableBowZoom("bEnableBowZoom:Combat", true);
// INIT PC1.2.1 0x009FE420 XB1.2.1 ? PC1.2 0x009FE140 PC1.1 0x009D1540 PC1.0 0x009C1370 XB1.0 ?.
// DEST PC1.2.1 0x00A25D10 XB1.2.1 ? PC1.2 0x00A25A30 PC1.1 0x009FA010 PC1.0 0x009E8990 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14F50 XB1.2.1 ? PC1.2 0x00B14F50 PC1.1 0x00AFDFAC PC1.0 0x00AE4854 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iHoursToSleep("iHoursToSleep:General", 3);
// INIT PC1.2.1 0x009FE480 XB1.2.1 ? PC1.2 0x009FE1A0 PC1.1 0x009D1560 PC1.0 0x009C1390 XB1.0 ?.
// DEST PC1.2.1 0x00A25D40 XB1.2.1 ? PC1.2 0x00A25A60 PC1.1 0x009FA020 PC1.0 0x009E89A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14F58 XB1.2.1 0x82A7508C PC1.2 0x00B14F58 PC1.1 0x00AFDF8C PC1.0 0x00AE4834 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bEnableBorderRegion("bBorderRegionsEnabled:General", true);

// Defined in TESShared/Magic/MagicFormulas.cpp.

// Defined in Oblivion/Interface/Interface.cpp.
extern SettingT<GameSettingCollection> sNo;
extern SettingT<GameSettingCollection> sFirstPersonSkeleton;
extern SettingT<GameSettingCollection> iPlayerCustomClass;

struct DISTANT_3D_DATA;

extern SettingT<GameSettingCollection> sAttributeNameStrength;
extern SettingT<GameSettingCollection> sAttributeNameIntelligence;
extern SettingT<GameSettingCollection> sAttributeNameWillpower;
extern SettingT<GameSettingCollection> sAttributeNameAgility;
extern SettingT<GameSettingCollection> sAttributeNameSpeed;
extern SettingT<GameSettingCollection> sAttributeNameEndurance;
extern SettingT<GameSettingCollection> sAttributeNamePersonality;
extern SettingT<GameSettingCollection> sAttributeNameLuck;
extern SettingT<GameSettingCollection> sDerivedAttributeNameHealth;
extern SettingT<GameSettingCollection> sDerivedAttributeNameMagicka;
extern SettingT<GameSettingCollection> sDerivedAttributeNameFatigue;
extern SettingT<GameSettingCollection> sDerivedAttributeNameEncumbrance;
extern SettingT<GameSettingCollection> sSkillNameArmorer;
extern SettingT<GameSettingCollection> sSkillNameAthletics;
extern SettingT<GameSettingCollection> sSkillNameBlade;
extern SettingT<GameSettingCollection> sSkillNameBlock;
extern SettingT<GameSettingCollection> sSkillNameBlunt;
extern SettingT<GameSettingCollection> sSkillNameHandToHand;
extern SettingT<GameSettingCollection> sSkillNameHeavyArmor;
extern SettingT<GameSettingCollection> sSkillNameAlchemy;
extern SettingT<GameSettingCollection> sSkillNameAlteration;
extern SettingT<GameSettingCollection> sSkillNameConjuration;
extern SettingT<GameSettingCollection> sSkillNameDestruction;
extern SettingT<GameSettingCollection> sSkillNameIllusion;
extern SettingT<GameSettingCollection> sSkillNameMysticism;
extern SettingT<GameSettingCollection> sSkillNameRestoration;
extern SettingT<GameSettingCollection> sSkillNameAcrobatics;
extern SettingT<GameSettingCollection> sSkillNameLightArmor;
extern SettingT<GameSettingCollection> sSkillNameMarksman;
extern SettingT<GameSettingCollection> sSkillNameMercantile;
extern SettingT<GameSettingCollection> sSkillNameSecurity;
extern SettingT<GameSettingCollection> sSkillNameSneak;
extern SettingT<GameSettingCollection> sSkillNameSpeechcraft;
extern SettingT<GameSettingCollection> sTraitNameAggression;
extern SettingT<GameSettingCollection> sTraitNameConfidence;
extern SettingT<GameSettingCollection> sTraitNameEnergy;
extern SettingT<GameSettingCollection> sTraitNameResponsibility;
extern SettingT<GameSettingCollection> sVirtueNameBounty;
extern SettingT<GameSettingCollection> sVirtueNameFame;
extern SettingT<GameSettingCollection> sVirtueNameInfamy;

#ifndef XENON // the Xbox build compiles these messages out
// Reports an error message.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00404EC0 XB1.2.1 - PC1.2 0x00404ED0 PC1.1 0x004046F0 PC1.0 0x004046C0 XB1.0 ?.
void Error(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    MessageHandler::VSend(M_ERROR, format, args);
}
#endif

// Name of the node hidden in first person.

// Reference an actor can touch within a reach.

// Scores an actor in reach and keeps the best one.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void ReachTarget_Consider(Actor* actor, Actor* other, float reach, float& best, Actor*& result)
{
    if (CombatController::GetDistanceBetweenFacingActors(actor, other, false) <= reach)
    {
        float score = 3.402823466e+38F;
        if (CombatController::IsTargetWithinStrikeAngle(actor, other, &score) && score <= best)
        {
            best = score;
            result = other;
        }
    }
}

// Inlined NiIsKindOf of NiNode.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsNiNode(NiObject* object)
{
    for (const NiRTTI* rtti = object->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
    {
        if (rtti == &NiNode::ms_RTTI)
            return true;
    }
    return false;
}

template <class T> class SettingT;
class GameSettingCollection;
// GLOBAL PC1.2.1 0x00B37DC8 XB1.2.1 ? PC1.2 0x00B37DC8 PC1.1 0x00AF7348 PC1.0 0x00ADE518 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicFatigueDrainMult;

// GLOBAL PC1.2.1 0x00B37DC0 XB1.2.1 ? PC1.2 0x00B37DC0 PC1.1 0x00AF75C4 PC1.0 0x00ADE6A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicFatigueDrainBase;

namespace SkillLevel { SInt32 GetSkillLevelMinimum(Value aeLevel); }

// GLOBAL PC1.2.1 0x00B37F58 XB1.2.1 ? PC1.2 0x00B37F58 PC1.1 0x00AF73F0 PC1.0 0x00ADE4E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicArmorPenaltyMax;

// GLOBAL PC1.2.1 0x00B37F50 XB1.2.1 ? PC1.2 0x00B37F50 PC1.1 0x00AF7394 PC1.0 0x00ADE378 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicArmorPenaltyMin;

extern Main* appMain;

// First-person model path.

#ifndef __clang__   // folded in LinkFixes.cpp; clang instantiates the primary
template <>
void BSSimpleList<void*>::AddHead(void* item);
#endif

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00662EE0 XB1.2.1 ? PC1.2 0x00662990 PC1.1 0x0064A490 PC1.0 0x0064A700 XB1.0 ?.
void PlayerCharacter::Preload1stPersonAnimsFileList()
{
    char p1stPersonAnimsDirectory[0x104];
    strcpy(p1stPersonAnimsDirectory, sFirstPersonSkeleton.uValue.str);
    char* pslash = strrchr(p1stPersonAnimsDirectory, '\\');
    if (pslash)
        strcpy(pslash + 1, "IdleAnims");
    pIdleManager->AddRootIdleArray(p1stPersonAnimsDirectory);
}

// GLOBAL PC1.2.1 0x00B3BB10 XB1.2.1 ? PC1.2 0x00B3BB10 PC1.1 0x00AFDEC4 PC1.0 0x00AE476C XB1.0 ?. Name src: OR PDB
NiAVObject* p3rdPersonCamera;

// GLOBAL PC1.2.1 0x00B3BB14 XB1.2.1 ? PC1.2 0x00B3BB14 PC1.1 0x00AFDEC8 PC1.0 0x00AE4770 XB1.0 ?. Name src: OR PDB
NiAVObject* p1stPersonBip;

// State cleared on load.
// GLOBAL PC1.2.1 0x00B3BB08 XB1.2.1 ? PC1.2 0x00B3BB08 PC1.1 0x00AFDEBC PC1.0 0x00AE4764 XB1.0 ?. Name src: OR PDB
static float fautoVanityDelay;

// GLOBAL PC1.2.1 0x00B3BAD4 XB1.2.1 ? PC1.2 0x00B3BAD4 PC1.1 0x00AFDE7C PC1.0 0x00AE4724 XB1.0 ?. Name src: OR PDB
TESObjectREFR* PlayerCharacter::pPrisonContainer;

// GLOBAL PC1.2.1 0x00B3BAD0 XB1.2.1 ? PC1.2 0x00B3BAD0 PC1.1 0x00AFDE78 PC1.0 0x00AE4720 XB1.0 ?. Name src: OR PDB
static TESObjectREFR* pPrisonMarker;

// GLOBAL PC1.2.1 0x00B3BB05 XB1.2.1 ? PC1.2 0x00B3BB05 PC1.1 0x00AFDEB6 PC1.0 0x00AE475E XB1.0 ?. Name src: OR PDB
static bool bAutoVanityMode;

// GLOBAL PC1.2.1 0x00B3BB04 XB1.2.1 ? PC1.2 0x00B3BB04 PC1.1 0x00AFDEB5 PC1.0 0x00AE475D XB1.0 ?. Name src: OR PDB
static bool bVanityMode;

// GLOBAL PC1.2.1 0x00B3BB07 XB1.2.1 0x82AF1641 PC1.2 0x00B3BB07 PC1.1 0x00AFDEB8 PC1.0 0x00AE4760 XB1.0 ?. Name src: OR PDB
static bool bShowDeathMessage;

// GLOBAL PC1.2.1 0x00B3BB44 XB1.2.1 ? PC1.2 0x00B3BB44 PC1.1 0x00AFDFB4 PC1.0 0x00AE485C XB1.0 ?. Name src: OR PDB
BSSimpleList<TESObjectREFR*> ConflictingObjects;


// The pick the overlap test reuses.
// INIT PC1.2.1 0x009FE570 XB1.2.1 ? PC1.2 0x009FE290 PC1.1 0x009D1610 PC1.0 0x009C1440 XB1.0 ?.
// DEST PC1.2.1 0x00A25840 XB1.2.1 ? PC1.2 0x00A25560 PC1.1 0x009F9E60 PC1.0 0x009E87E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3BB4C XB1.2.1 ? PC1.2 0x00B3BB4C PC1.1 0x00AFDFE4 PC1.0 0x00AE488C XB1.0 ?. Name src: inferred
NiPick g_kConflictingPick;
// GLOBAL PC1.2.1 0x00B3BB88 XB1.2.1 ? PC1.2 0x00B3BB88 PC1.1 0x00AFE06C PC1.0 0x00AE4914 XB1.0 ?. Name src: OR PDB
NiPick* ConflictingPick;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006670F0 XB1.2.1 0x824251C0 PC1.2 0x00666BA0 PC1.1 0x00650300 PC1.0 0x00650590 XB1.0 ?.
bool PlayerCharacter::IsConflictingObject(NiAVObject* apObj)
{
    if (!apObj)
        return false;
    if (!ConflictingPick)
    {
            ConflictingPick = &g_kConflictingPick;
            g_kConflictingPick.SetFrontOnly(false);
            g_kConflictingPick.SetReturnNormal(true);
    }
    NiPoint3 pos = GetLocationOnReference();
    NiPoint3 dir(0.0f, 24.0f, 0.0f);
    pos.z += pPlayer->GetHeight() * 0.25f;
    ConflictingPick->SetTarget(apObj);
    {
    const NiPoint3& start = pos + dir;
    if (ConflictingPick->PickObjects(start, dir, false))
    {
        NiPoint3 normal = ConflictingPick->GetResults().m_pBase[0]->GetNormal();
        if (normal * dir > 0.0f)
        {
            NiNode* pParent = ConflictingPick->GetResults().m_pBase[0]->GetAVObject()->GetParent();
            if (!NiIsExactKindOf(NiBillboardNode, pParent))
                return true;
        }
    }
    }
    dir = NiPoint3(24.0f, -24.0f, 0.0f);
    const NiPoint3& start = pos + dir;
    if (ConflictingPick->PickObjects(start, dir, false))
    {
        NiPoint3 normal = ConflictingPick->GetResults().m_pBase[0]->GetNormal();
        if (normal * dir > 0.0f)
        {
            NiNode* pParent = ConflictingPick->GetResults().m_pBase[0]->GetAVObject()->GetParent();
            if (!NiIsExactKindOf(NiBillboardNode, pParent))
                return true;
        }
    }
    dir = NiPoint3(-24.0f, -24.0f, 0.0f);
    if (ConflictingPick->PickObjects(pos + dir, dir, false))
    {
        NiPoint3 normal = ConflictingPick->GetResults().m_pBase[0]->GetNormal();
        if (normal * dir > 0.0f)
        {
            NiNode* pParent = ConflictingPick->GetResults().m_pBase[0]->GetAVObject()->GetParent();
            if (!NiIsExactKindOf(NiBillboardNode, pParent))
                return true;
        }
    }
    return GetCharController()->CheckInsideOfObject();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00667420 XB1.2.1 0x82425528 PC1.2 0x00666ED0 PC1.1 0x00650650 PC1.0 0x006508E0 XB1.0 ?.
void PlayerCharacter::AddConflictingObject(TESObjectREFR* apRef)
{
    if (apRef->IsActor())
        return;
    if (!Character::Get3D())
        return;
    NiNode* pobj = (NiNode*)apRef->Get3D();
    NiBound objBound = pobj->GetWorldBound();
    NiPoint3 delta = Character::Get3D()->GetTranslate() - objBound.GetCenter();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
    double dRadius = objBound.GetRadius();
#else
    float dRadius = objBound.GetRadius();
#endif
    if (dRadius > delta.Length() && IsConflictingObject(pobj))
    {
        pobj->SetAppCulled(true);
        bhkWorld::EnableCollision(pobj, 0, 1, 0);
        ConflictingObjects.Append(apRef);
    }
}

// Form ID of the class reset on load.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065DAD0 XB1.2.1 0x8241BB80 PC1.2 0x0065D580 PC1.1 0x00649BF0 PC1.0 0x00649E60 XB1.0 ?.
bool PlayerCharacter::HasBeenAttacked()
{
    return bBeenAttacked;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065DAE0 XB1.2.1 0x8241BB88 PC1.2 0x0065D590 PC1.1 0x00649C00 PC1.0 0x00649E70 XB1.0 ?.
void PlayerCharacter::SetBeenAttacked(bool abFlag)
{
    bBeenAttacked = abFlag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065D310 XB1.2.1 ? PC1.2 0x0065CDC0 PC1.1 0x006490C0 PC1.0 0x00649350 XB1.0 ?.
void PlayerCharacter::AlterModifier(PlayerCharacter::ModifierGroup eGroup, ActorValue::Index aiWhich, float afValue, ModifierList::ClampStyle aeClampStyle)
{
    switch (eGroup)
    {
    case MAGIC:
        if (aiWhich != ActorValue::VALUE_NONE)
            MagicActorValueModifiers[aiWhich] = ModifierList::ModifyAndClamp(MagicActorValueModifiers[aiWhich], afValue, aeClampStyle);
        break;
    case SCRIPTS:
        if (aiWhich != ActorValue::VALUE_NONE)
            ScriptActorValueModifiers[aiWhich] = ModifierList::ModifyAndClamp(ScriptActorValueModifiers[aiWhich], afValue, aeClampStyle);
        break;
    case GAME:
        switch (aiWhich)
        {
        case ActorValue::HEALTH:
            fHealthModifier = ModifierList::ModifyAndClamp(fHealthModifier, afValue, aeClampStyle);
            return;
        case ActorValue::MAGICKA:
            fMagickaModifier = ModifierList::ModifyAndClamp(fMagickaModifier, afValue, aeClampStyle);
            return;
        case ActorValue::FATIGUE:
            fFatigueModifier = ModifierList::ModifyAndClamp(fFatigueModifier, afValue, aeClampStyle);
            return;
        }
        if (aiWhich != ActorValue::VALUE_NONE)
            GameActorValueModifiers[aiWhich] = ModifierList::ModifyAndClamp(GameActorValueModifiers[aiWhich], afValue, aeClampStyle);
        break;
    }
}

// FUNCTION PC1.2.1 0x0066EAD0 XB1.2.1 0x8240AF70 PC1.2 0x0066E590 PC1.1 0x0065B7E0 PC1.0 0x0065BA30 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D6D0 XB1.2.1 0x82417990 PC1.2 0x0065D180 PC1.1 0x006496B0 PC1.0 0x00649920 XB1.0 ?.
bool PlayerCharacter::WouldAcceptYield(Actor* apYieldingOpponent)
{
    return IsParalyzed() ? false : true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PlayerCharacter::SetActorBaseValue(ActorValue::Index aiWhich, SInt32 aiValue)
{
    GetActorBase(false)->SetActorValue(aiWhich, aiValue);
    Interface::UpdateActorValue(aiWhich);
    CheckSkillLevelChange(aiWhich, true);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D220 XB1.2.1 0x8240BC98 PC1.2 0x0065CCD0 PC1.1 0x00648880 PC1.0 0x00648B10 XB1.0 ?.
void PlayerCharacter::SetActorValue(ActorValue::Index aiWhich, float afValue)
{
    GetActorBase(false)->SetActorValue(aiWhich, afValue);
    Interface::UpdateActorValue(aiWhich);
    CheckSkillLevelChange(aiWhich, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D1E0 XB1.2.1 0x8240BB80 PC1.2 0x0065CC10 PC1.1 0x006487C0 PC1.0 0x00648A50 XB1.0 ?.
void PlayerCharacter::SetActorValue(ActorValue::Index aiWhich, SInt32 aiValue)
{
    GetActorBase(false)->SetActorValue(aiWhich, (SInt32)aiValue);
    Interface::UpdateActorValue(aiWhich);
    CheckSkillLevelChange(aiWhich, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D1A0 XB1.2.1 0x8240B920 PC1.2 0x0065CC90 PC1.1 0x00648840 PC1.0 0x00648AD0 XB1.0 ?.
void PlayerCharacter::ModActorBaseValue(ActorValue::Index aiWhich, float afValue)
{
    GetActorBase(false)->ModActorValue(aiWhich, afValue);
    Interface::UpdateActorValue(aiWhich);
    CheckSkillLevelChange(aiWhich, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D160 XB1.2.1 0x8240B8C8 PC1.2 0x0065CC50 PC1.1 0x00648800 PC1.0 0x00648A90 XB1.0 ?.
void PlayerCharacter::ModActorBaseValue(ActorValue::Index aiWhich, SInt32 aiValue)
{
    GetActorBase(false)->ModActorValue(aiWhich, aiValue);
    Interface::UpdateActorValue(aiWhich);
    CheckSkillLevelChange(aiWhich, 1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006646D0 XB1.2.1 0x82413510 PC1.2 0x00664180 PC1.1 0x00650C00 PC1.0 0x00650E90 XB1.0 ?.
bool PlayerCharacter::AddSpell(SpellItem* apSpellIn)
{
    bool bresult = Actor::AddSpell(apSpellIn);
    if (bresult)
        SpellLearned(apSpellIn);
    return bresult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065D720 XB1.2.1 0x82417C18 PC1.2 0x0065D1D0 PC1.1 0x00649700 PC1.0 0x00649970 XB1.0 ?.
Animation* PlayerCharacter::GetAnimation()
{
    if (pInventoryAnimation)
        return pInventoryAnimation;
    if (!b3rdPerson && p1stPersonAnimation)
        return p1stPersonAnimation;
    return Character::GetAnimation();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065FF10 XB1.2.1 0x824179C8 PC1.2 0x0065F9C0 PC1.1 0x0064C890 PC1.0 0x0064CB20 XB1.0 ?.
bool PlayerCharacter::DamageEquipment(ItemChange* apEquipment, float afDamage, bool abIgnoreArmorSkill)
{
    if (IsGodMode())
        return false;
    return Actor::DamageEquipment(apEquipment, afDamage, abIgnoreArmorSkill);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D6F0 XB1.2.1 0x824179E8 PC1.2 0x0065D1A0 PC1.1 0x006496D0 PC1.0 0x00649940 XB1.0 ?.
void PlayerCharacter::HandleHealthDamage(Actor* apAttacker, float afDamage)
{
    Actor::HandleHealthDamage(apAttacker, afDamage);
    static_cast<TESObjectREFR*>(this)->IsDead(false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006600F0 XB1.2.1 0x82417C78 PC1.2 0x0065FBA0 PC1.1 0x0064C9F0 PC1.0 0x0064CC80 XB1.0 ?.
NiAVObject* PlayerCharacter::Get3D()
{
    if (!b3rdPerson && sp1stPerson3D)
        return (NiNode*)(NiAVObject*)sp1stPerson3D;
    return Character::Get3D();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006600B0 XB1.2.1 0x82417C50 PC1.2 0x0065FB60 PC1.1 0x00649750 PC1.0 0x006499C0 XB1.0 ?.
BipedAnim* PlayerCharacter::GetBiped()
{
    if (!b3rdPerson && p1stPersonBipedAnim)
        return p1stPersonBipedAnim;
    return pBiped;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00660880 XB1.2.1 0x8241B960 PC1.2 0x00660330 PC1.1 0x0064D470 PC1.0 0x0064D700 XB1.0 ?.
void PlayerCharacter::InitiateGetUpPackage()
{
    SetAIControlledFromPosition(true);
    Actor::InitiateGetUpPackage();
}

// Uses up one piece of the equipped ammo.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00662590 XB1.2.1 0x82420628 PC1.2 0x00662040 PC1.1 0x0064EDB0 PC1.0 0x0064F040 XB1.0 ?.
void PlayerCharacter::UseAmmo()
{
    if (IsGodMode())
        return;
    SInt32 icount = pCurrentProcess->GetCurrentAmmo(1)->pExtraObjectList->m_item->GetCount() - 1;
    if (icount < 1)
    {
        ExtraDataList* extraList = this->pCurrentProcess->GetCurrentAmmo(1)->pExtraObjectList->m_item;
        RemoveItem(pCurrentProcess->GetCurrentAmmo(1)->GetContainerObject(), extraList, 1, 0, 0, 0, 0, 0, 1, 0);
        QuickKeysMenu::CheckForItemsGone();
        pCurrentProcess->SetCurrentAmmo(0);
        return;
    }
    pCurrentProcess->GetCurrentAmmo(1)->pExtraObjectList->m_item->SetCount(icount);
    pCurrentProcess->GetCurrentAmmo(1)->SetCountDelta(icount);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.0/1.1 don't resync the container count.
    if (TESContainer* pCont = HasContainer())
    {
        if (InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, pCont))
        {
            SInt32 icurrent = pinventory->GetObjectCount(pCurrentProcess->GetCurrentAmmo(1)->GetContainerObject());
            if (icurrent != icount + 1)
                pinventory->AddAmountToItemChange(pCurrentProcess->GetCurrentAmmo(1)->GetContainerObject(), icount - icurrent + 1);
        }
    }
#endif
    RemoveItem(pCurrentProcess->GetCurrentAmmo(1)->GetContainerObject(), 0, 1, 0, 0, 0, 0, 0, 1, 0);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006606A0 XB1.2.1 0x8241A820 PC1.2 0x00660150 PC1.1 0x0064D310 PC1.0 0x0064D5A0 XB1.0 ?.
bool PlayerCharacter::IsInCombatWithGuard()
{
    bool bflag = false;
    for (BSSimpleList<TESObjectREFR*>* plist = pPlayerCombatList; plist && plist->GetItem() && !bflag; plist = plist->m_pkNext)
    {
        if (plist->m_item->IsActor() && plist->m_item)
        {
            Actor* pactor = (Actor*)plist->m_item;
            if (pactor->IsActoraGuard())
                bflag = true;
        }
    }
    return bflag;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065DC10 XB1.2.1 0x82423CB0 PC1.2 0x0065D6C0 PC1.1 0x0064A760 PC1.0 0x0064A9D0 XB1.0 ?.
void PlayerCharacter::SetDialoguewithPlayer(bool abFlag)
{
    if (abFlag)
        g_fSavedSitHeadingDelta = fSitHeadingDelta;
    else
        fSitHeadingDelta = g_fSavedSitHeadingDelta;
    Actor::SetDialoguewithPlayer(abFlag);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065DC50 XB1.2.1 0x824243B8 PC1.2 0x0065D700 PC1.1 0x0064AB30 PC1.0 0x0064ADA0 XB1.0 ?.
void PlayerCharacter::PlayImpactBasedHitShader(TESObjectREFR* apRef)
{
    if (!apRef || !apRef->Get3D())
        return;
    float* pPos = ((float*)&GetLocationOnReference());
    float* pRefPos = ((float*)&apRef->GetLocationOnReference());
    NiPoint3 distance;
    distance.x = pRefPos[0] - pPos[0];
    distance.y = pRefPos[1] - pPos[1];
    distance.z = pRefPos[2] - pPos[2];
    float fMagnitude = GamePlayFormulas::CalcImpactShaderAmount(distance.Length());
    if (fMagnitude > 0.0f)
        StartGethitEffect(fMagnitude);
}

// First-person camera node.
// GLOBAL PC1.2.1 0x00B3BB0C XB1.2.1 0x82AF1648 PC1.2 0x00B3BB0C PC1.1 0x00AFDEC0 PC1.0 0x00AE4768 XB1.0 ?. Name src: OR PDB
NiNode* p1stPersonCamera;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065E110 XB1.2.1 0x8240BBD8 PC1.2 0x0065DBC0 PC1.1 0x0064B170 PC1.0 0x0064B400 XB1.0 ?.
float PlayerCharacter::GetActorFloatValue(ActorValue::Index aiWhich)
{
    if (aiWhich == ActorValue::ENCUMBRANCE)
    {
        // Encumbrance: weight carried on top of the modifiers.
        float maxModifier = MagicActorValueModifiers[11];
        float modifier = ScriptActorValueModifiers[11];
        float other = GameActorValueModifiers[11];
        return GetWeightInContainer() + maxModifier + modifier + other;
    }
    float maxModifier = this->MagicActorValueModifiers[aiWhich];
    float modifier = this->ScriptActorValueModifiers[aiWhich];
    float other;
    switch (aiWhich)
    {
    case ActorValue::HEALTH:
        other = fHealthModifier;
        break;
    case ActorValue::MAGICKA:
        other = fMagickaModifier;
        break;
    case ActorValue::FATIGUE:
        other = fFatigueModifier;
        break;
    default:
        other = GameActorValueModifiers[aiWhich];
        break;
    }
    return GetBaseActorFloatValue(aiWhich) + maxModifier + modifier + other;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006675B0 XB1.2.1 0x82413658 PC1.2 0x00667060 PC1.1 0x00654CE0 PC1.0 0x00654F60 XB1.0 ?.
bool PlayerCharacter::RemoveSpell(SpellItem* apSpellIn)
{
    bool bresult = Actor::RemoveSpell(apSpellIn);
    if (bresult)
    {
        MagicItem* item = apSpellIn;
        MagicItem* active = pSelectedSpell;
        if (!active)
            active = MagicSystem::GetDefaultPlayerSpell();
        if (item == active)
            SetSelectedSpell(0);
    }
    return bresult;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0065F950 XB1.2.1 0x82414B60 PC1.2 0x0065F400 PC1.1 0x0064C120 PC1.0 0x0064C3B0 XB1.0 ?.
void PlayerCharacter::Set3D(NiAVObject* apObject)
{
    if (appMain && !appMain->GameOver() && !apObject)
    {
        Warning("PlayerCharacter::Set3D( 0 ) called before the game was over.");
        return;
    }
    Character::Set3D(apObject);
    if (!apObject)
    {
        delete p1stPersonBipedAnim;
        p1stPersonBipedAnim = 0;
        delete p1stPersonAnimation;
        p1stPersonAnimation = 0;
        sp1stPerson3D = 0;
        p1stPersonCamera = 0;
        p3rdPersonCamera = 0;
        p1stPersonBip = 0;
        pModelLoader->ReleaseFile(sFirstPersonSkeleton.uValue.str);
        Interface::ToggleReticle(0);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006604C0 XB1.2.1 0x8241A060 PC1.2 0x0065FF70 PC1.1 0x006499F0 PC1.0 0x00649C60 XB1.0 ?.
NiPoint3 PlayerCharacter::GetLookingAtLocation()
{
    if (!b3rdPerson && p1stPersonCamera)
    {
        NiPoint3 retval = p1stPersonCamera->GetWorldTransform().m_Translate;
        retval.z -= 6.0f;
        return retval;
    }
    return Actor::GetLookingAtLocation();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066CEB0 XB1.2.1 0x8241B9B0 PC1.2 0x0066C970 PC1.1 0x00656D50 PC1.0 0x00656FB0 XB1.0 ?.
void PlayerCharacter::InitiateMountHorsePackage(Creature* apHorse)
{
    bTemp3rdPerson = true;
    if (vanityModePos.y < fVanityModeForceDefault.uValue.f)
        vanityModePos.y = fVanityModeForceDefault.uValue.f;
    if (!b3rdPerson)
    {
        bTemp3rdPersonSwitchBack = true;
        SetFirstPerson(0);
    }
    pLastRiddenHorse = apHorse;
    SetAIControlledToPosition(true);
    Character::InitiateMountHorsePackage(apHorse);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0066CF20 XB1.2.1 0x8241BA40 PC1.2 0x0066C9E0 PC1.1 0x00656DC0 PC1.0 0x00657020 XB1.0 ?.
void PlayerCharacter::InitiateDisMountHorsePackage()
{
    bTemp3rdPerson = true;
    if (vanityModePos.y < fVanityModeForceDefault.uValue.f)
        vanityModePos.y = fVanityModeForceDefault.uValue.f;
    if (!b3rdPerson)
    {
        bTemp3rdPersonSwitchBack = true;
        SetFirstPerson(0);
    }
    SetAIControlledFromPosition(true);
    Character::InitiateDisMountHorsePackage();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006608A0 XB1.2.1 0x8241BAD8 PC1.2 0x00660350 PC1.1 0x00649B50 PC1.0 0x00649DC0 XB1.0 ?.
void PlayerCharacter::CombatVocalization(Actor* apTarget, SInt32 aiDialogueTopic, bool abInterrupt)
{
    if (IsSneaking())
        return;
    TESGameSoundHandle* psound = pCurrentProcess->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
    SpeakCombatTopic(&psound, this, apTarget, aiDialogueTopic, abInterrupt);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065E260 XB1.2.1 0x8240BE00 PC1.2 0x0065DD10 PC1.1 0x0064B2A0 PC1.0 0x0064B530 XB1.0 ?.
void PlayerCharacter::MagicModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker)
{
    afValue = DifficultyLevelCheckModHealth(aiWhich, afValue, apAttacker);
    if (aiWhich != ActorValue::VALUE_NONE)
        MagicActorValueModifiers[aiWhich] = ModifierList::ModifyAndClamp(MagicActorValueModifiers[aiWhich], afValue, (ModifierList::ClampStyle)true);
    Interface::UpdateActorValue(aiWhich);
    if (aiWhich == ActorValue::HEALTH && afValue < 0.0f)
        HandleHealthDamage(apAttacker, afValue);
    CheckSkillLevelChange(aiWhich, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065E530 XB1.2.1 0x8240C270 PC1.2 0x0065DFE0 PC1.1 0x0064B520 PC1.0 0x0064B7B0 XB1.0 ?.
void PlayerCharacter::GameModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker)
{
    if (CheckGodMode(aiWhich, afValue))
        return;
    afValue = DifficultyLevelCheckModHealth((ActorValue::Index)aiWhich, afValue, apAttacker);
    AlterModifier(GAME, aiWhich, afValue, ModifierList::LE_ZERO);
    Interface::UpdateActorValue(aiWhich);
    if (aiWhich == ActorValue::HEALTH && afValue < 0.0f)
        HandleHealthDamage(apAttacker, afValue);
    CheckSkillLevelChange((ActorValue::Index)aiWhich, 0);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065DA60 XB1.2.1 0x8241BB40 PC1.2 0x0065D510 PC1.1 0x00649B90 PC1.0 0x00649E00 XB1.0 ?.
float PlayerCharacter::GetHeading()
{
    float fheading = MobileObject::GetHeading();
    fheading = fSitHeadingDelta + fheading;
    if (fheading < 0.0f)
        return fheading + 6.2831854820251465f;
    if (fheading > 6.2831854820251465f)
        return fheading - 6.2831854820251465f;
    return fheading;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00660F10 XB1.2.1 0x8241C840 PC1.2 0x006609C0 PC1.1 0x00649D80 PC1.0 0x00649FF0 XB1.0 ?.
bool PlayerCharacter::IsActorFollowingEscortingPlayer(Actor* apActor, bool bAll)
{
    if (apActor->IsDead(false) || apActor->GetDisabled() || apActor->IsParalyzed()
        || apActor->IsRestrained())
        return false;
    apActor->GetCurrentAIProcess()->CheckforNewPackage(apActor, true);
    TESPackage* pPack = apActor->GetPackageSetAsPcurrent();
    if (bAll)
    {
        TESObjectREFR* pref = 0;
        if (pPack && pPack->GetPackageTarget())
        {
            pref = pPack->GetPackageTarget()->GetTargReference();
            if (!pref)
            {
                TESForm* pobject = pPack->GetPackageTarget()->GetTargObject();
                if (pobject && pobject == pPlayer->GetObjectReference())
                    pref = pPlayer;
            }
        }
        if (!pPack || pPack->GetLocationReference(apActor) != pPlayer)
        {
            if (pref != pPlayer && (PlayerCharacter*)apActor->GetCurrentAIProcess()->GetTarget() != pPlayer)
                return false;
            if (pPack->GetPackType() == 9)
                return false;
        }
        if (pref != pPlayer)
            return true;
    }
    else
    {
        if (!pPack || (pPack->GetPackType() != 1 && pPack->GetPackType() != 7) || !pPack->GetPackageTarget())
            return false;
        TESObjectREFR* pref = pPack->GetPackageTarget()->GetTargReference();
        if (!pref)
        {
            TESForm* pobject = pPack->GetPackageTarget()->GetTargObject();
            if (pobject && pobject == pPlayer->GetObjectReference())
                return apActor->IsWaiting() ? false : true;
        }
        if (pref != pPlayer)
            return false;
    }
    return apActor->IsWaiting() ? false : true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00661080 XB1.2.1 0x8241CA60 PC1.2 0x00660B30 PC1.1 0x00649EE0 PC1.0 0x0064A150 XB1.0 ?.
bool PlayerCharacter::IsOverEncumbered()
{
    bool bretVal;
    if (IsGodMode())
        bretVal = false;
    else
    {
        bretVal = GetActorFloatValue(ActorValue::ENCUMBRANCE) > GetMaxEncumbrance();
        if (bretVal && !ParentIsHorse())
            Interface::ShowText(sOverEncumbered.uValue.str, 0, 1, 3.0f);
    }
    return bretVal;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00666820 XB1.2.1 0x82420E70 PC1.2 0x006662D0 PC1.1 0x006535C0 PC1.0 0x00653850 XB1.0 ?.
void PlayerCharacter::CastScroll(TESObjectBOOK* apScroll, MagicTarget* apTarget)
{
    Actor::CastScroll(apScroll, apTarget);
    UInt32 formID = apScroll->GetFormID();
    ItemChange* pscrollItem = GetInventoryItem(apScroll, formID);
    if (pscrollItem)
    {
        delete pscrollItem;
        SetSelectedScroll(apScroll);
        return;
    }
    if (pSelectedScroll)
        SetSelectedSpell(0);
    pSelectedScroll = 0;
    SetSelectedSpell(0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00663870 XB1.2.1 ? PC1.2 0x00663320 PC1.1 0x0064FE60 PC1.0 0x006500F0 XB1.0 ?.
void PlayerCharacter::SetLightPointer(NiPointLight* apLight, bool abFirstPerson)
{
    if (abFirstPerson)
        sp1stPersonLight = apLight;
    else
        sp3rdPersonLight = apLight;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006638A0 XB1.2.1 0x82424800 PC1.2 0x00663350 PC1.1 0x0064FEF0 PC1.0 0x00650180 XB1.0 ?.
void PlayerCharacter::UpdateRefLight()
{
    REFR_LIGHT* plightData = m_Extra.GetLight();
    if (!plightData)
        return;
    if (plightData->spLight == sp1stPersonLight && sp1stPerson3D->GetAppCulled())
        plightData->spLight = sp3rdPersonLight;
    else if (plightData->spLight == sp3rdPersonLight && (Character::Get3D()->m_uFlags & 1))
        plightData->spLight = sp1stPersonLight;
    Actor::UpdateRefLight();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00668C30 XB1.2.1 0x82416818 PC1.2 0x006686E0 PC1.1 0x006517A0 PC1.0 0x00651A30 XB1.0 ?.
void PlayerCharacter::UseSkill(ActorValue::Index aiWhichSkill, SKILL_ACTION aeSkillAction, float afModifer)
{
    TESSkill* pskill = pDataHandler->GetSkill(ActorValue::ToArrayIndex(ActorValue::SKILL, aiWhichSkill));
    float amount = pskill->GetActionValue(aeSkillAction);
    SInt32 ivalue = GetBaseActorValue((ActorValue::Index)aiWhichSkill);
    if (ivalue >= 100)
        return;
    if (afModifer != 0.0f)
        amount *= afModifer;
    if (pskill && amount > 0.0f)
        UseSkill(aiWhichSkill, amount, pskill, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065E1C0 XB1.2.1 0x8240BD10 PC1.2 0x0065DC70 PC1.1 0x0064B210 PC1.0 0x0064B4A0 XB1.0 ?.
void PlayerCharacter::MagicModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker)
{
    aiValue = DifficultyLevelCheckModHealth(aiWhich, aiValue, apAttacker);
    AlterModifier(MAGIC, aiWhich, (float)aiValue, ModifierList::NO_CLAMP);
    Interface::UpdateActorValue(aiWhich);
    if (aiWhich == ActorValue::HEALTH && aiValue < 0)
        HandleHealthDamage(apAttacker, (float)aiValue);
    CheckSkillLevelChange(aiWhich, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool PlayerCharacter::CheckGodMode(ActorValue::Index aiWhich, float afValue)
{
    if (IsGodMode() && afValue < 0.0f)
    {
        switch (aiWhich)
        {
        case ActorValue::HEALTH:
        case ActorValue::MAGICKA:
        case ActorValue::FATIGUE:
            return true;
        }
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065E490 XB1.2.1 0x8240C0B8 PC1.2 0x0065DF40 PC1.1 0x0064B480 PC1.0 0x0064B710 XB1.0 ?.
void PlayerCharacter::GameModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker)
{
    if (CheckGodMode(aiWhich, aiValue))
        return;
    SInt32 applied = DifficultyLevelCheckModHealth((ActorValue::Index)aiWhich, aiValue, apAttacker);
    float delta = applied;
    AlterModifier(GAME, aiWhich, delta, ModifierList::LE_ZERO);
    Interface::UpdateActorValue(aiWhich);
    if (aiWhich == ActorValue::HEALTH && applied < 0)
        HandleHealthDamage(apAttacker, delta);
    CheckSkillLevelChange((ActorValue::Index)aiWhich, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065E030 XB1.2.1 0x8240BA50 PC1.2 0x0065DAE0 PC1.1 0x0064B090 PC1.0 0x0064B320 XB1.0 ?.
SInt32 PlayerCharacter::GetActorValue(ActorValue::Index aiWhich)
{
    if (aiWhich == ActorValue::ENCUMBRANCE)
    {
        float maxMod = MagicActorValueModifiers[0xB];
        float mod = ScriptActorValueModifiers[0xB];
        float scriptMod = GameActorValueModifiers[0xB];
        return GetWeightInContainer() + maxMod + mod + scriptMod;
    }
    if (GetActorBase(false))
    {
        float maxMod = this->MagicActorValueModifiers[aiWhich];
        float mod = this->ScriptActorValueModifiers[aiWhich];
        float scriptMod;
        switch (aiWhich)
        {
        case ActorValue::HEALTH:
            scriptMod = fHealthModifier;
            break;
        case ActorValue::MAGICKA:
            scriptMod = fMagickaModifier;
            break;
        case ActorValue::FATIGUE:
            scriptMod = fFatigueModifier;
            break;
        default:
            scriptMod = GameActorValueModifiers[aiWhich];
            break;
        }
        return GetBaseActorValue(aiWhich) + maxMod + mod + scriptMod;
        }
        return 0;
    }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D480 XB1.2.1 0x82413760 PC1.2 0x0065CF30 PC1.1 0x006491F0 PC1.0 0x00649480 XB1.0 ?.
void PlayerCharacter::CastAbility(SpellItem* apSpell, bool abLoadCast)
{
    MagicCaster::CastAbility(apSpell, abLoadCast);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D490 XB1.2.1 0x82413768 PC1.2 0x0065CF40 PC1.1 0x00649200 PC1.0 0x00649490 XB1.0 ?.
void PlayerCharacter::TransferDisease(SpellItem* apSpell, MagicTarget* apDesiredTarget, bool abLoadCast)
{
    MagicCaster::TransferDisease(apSpell, apDesiredTarget, abLoadCast);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D4D0 XB1.2.1 0x82413970 PC1.2 0x0065CF80 PC1.1 0x00649240 PC1.0 0x006494D0 XB1.0 ?.
bool PlayerCharacter::AddTarget(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect, bool abAreaTarget)
{
    return MagicTarget::AddTarget(apCaster, apSpell, apActiveEffect, abAreaTarget);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0066B0B0 XB1.2.1 0x824257B8 PC1.2 0x0066AB70 PC1.1 0x006542B0 PC1.0 0x00654530 XB1.0 ?.
BSSimpleList<ActiveEffect*>* PlayerCharacter::GetActiveEffectList()
{
    return (BSSimpleList<ActiveEffect*>*)pActiveEffectList;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0066B130 XB1.2.1 0x824257C8 PC1.2 0x0066ABF0 PC1.1 0x00654330 PC1.0 0x006545B0 XB1.0 ?.
MagicItem* PlayerCharacter::GetCurrentSpell()
{
    return pCurrentSpell;
}

// Plays the animation group on the first person animation too.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D790 XB1.2.1 0x82419170 PC1.2 0x0065D240 PC1.1 0x006497B0 PC1.0 0x00649A20 XB1.0 ?.
void PlayerCharacter::StartAnimOn1stPerson(UInt16 asAnimGroup, ACTION_FLAGS aeFlags)
{
    UInt32 eanimGroup = TESAnimGroup::GetType(asAnimGroup);
    Animation* panim1st = p1stPersonAnimation;
    bool played = false;
    if (animGroupInfo[eanimGroup].bMultipleSequences)
    {
        Animation* panim = TESObjectREFR::GetAnimation();
        BSAnimGroupSequence* pseq = panim->GetSequence(animGroupInfo[eanimGroup]);
        played = panim1st->SyncSequences(pseq, asAnimGroup) ? true : false;
    }
    if (!played && panim1st->GroupLoaded(asAnimGroup))
        panim1st->PlayGroup(asAnimGroup, aeFlags, -1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065E3C0 XB1.2.1 0x8240BFE0 PC1.2 0x0065DE70 PC1.1 0x0064B3D0 PC1.0 0x0064B660 XB1.0 ?.
void PlayerCharacter::ScriptModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker)
{
    if (CheckGodMode(aiWhich, afValue))
        return;
    afValue = DifficultyLevelCheckModHealth(aiWhich, afValue, apAttacker);
    if (aiWhich != ActorValue::VALUE_NONE)
        ScriptActorValueModifiers[aiWhich] = ModifierList::ModifyAndClamp(ScriptActorValueModifiers[aiWhich], afValue, (ModifierList::ClampStyle)true);
    Interface::UpdateActorValue(aiWhich);
    if (aiWhich == ActorValue::HEALTH && afValue < 0.0f)
        HandleHealthDamage(apAttacker, afValue);
    CheckSkillLevelChange(aiWhich, 0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00663070 XB1.2.1 0x82421B38 PC1.2 0x00662B20 PC1.1 0x0064A5E0 PC1.0 0x0064A850 XB1.0 ?.
void PlayerCharacter::SetControlsDisabled(bool abDisable)
{
    Tile* phudInfoTile = (Tile*)Tile::GetMenuByClass(Interface::eHUDInfoMenu);
    HUDInfoMenu* phudInfoMenu = 0;
    if (phudInfoTile)
        phudInfoMenu = dynamic_cast<HUDInfoMenu*>(phudInfoTile->GetMenu());
    Tile* phudMainTile = (Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu);
    HUDMainMenu* phudMainMenu = 0;
    if (phudMainTile)
        phudMainMenu = dynamic_cast<HUDMainMenu*>(phudMainTile->GetMenu());
    bControlsDisabled = abDisable;
    if (abDisable)
    {
        if (phudInfoMenu && phudInfoMenu->xFadeState != Menu::FADE_HIDDEN && phudInfoMenu->xFadeState != Menu::FADING_OUT)
            phudInfoMenu->StartFadeOut();
        if (phudMainMenu && phudMainMenu->xFadeState != Menu::FADE_HIDDEN && phudMainMenu->xFadeState != Menu::FADING_OUT)
            phudMainMenu->StartFadeOut();
        Interface::ToggleReticle(0);
        pFaderManager->CreateFader(FADER_LETTER_BOX, 1.0f);
        GetCharController()->iPriority = 0;
    }
    else
    {
        if (phudMainMenu && phudMainMenu->xFadeState == Menu::FADE_HIDDEN && !MenuConsole::Instance(true)->IsVisible())
            phudMainMenu->StartFadeIn();
        if (!MenuConsole::Instance(true)->IsVisible() && !Interface::GetMenuMode())
            Interface::ToggleReticle(1);
        pFaderManager->RemoveFader(FADER_LETTER_BOX, false);
        GetCharController()->iPriority = 1000;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006631B0 XB1.2.1 0x82423B40 PC1.2 0x00662C60 PC1.1 0x0064F4E0 PC1.0 0x0064F770 XB1.0 ?.
void PlayerCharacter::SetRefraction(bool abEnable, float afRefractionPower)
{
    float fpower = afRefractionPower;
    if (abEnable && afRefractionPower <= 0.0f)
    {
        BaseProcess* currentProcess = pCurrentProcess;
        if (GetCurrentAIProcess())
            fpower = currentProcess->GetScriptRefractionPower();
    }
    bool fade = abEnable;
    if (abEnable && fpower <= 0.0f)
        fade = false;
    BSShaderPPLightingProperty::SetRefractionRecurse((NiNode*)(NiAVObject*)sp1stPerson3D, fade, fpower, 0, 0.0f);
    NiNode* node = (NiNode*)Character::Get3D();
    BSShaderPPLightingProperty::SetRefractionRecurse(node, fade, fpower, 0, 0.0f);
    if (ExtraDataList* pextraDataList = &m_Extra)
        pextraDataList->SetRefractionPropertyExtra(fade, afRefractionPower);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065E300 XB1.2.1 0x8240BE98 PC1.2 0x0065DDB0 PC1.1 0x0064B320 PC1.0 0x0064B5B0 XB1.0 ?.
void PlayerCharacter::ScriptModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker)
{
    if (CheckGodMode(aiWhich, aiValue))
        return;
    SInt32 applied = DifficultyLevelCheckModHealth(aiWhich, aiValue, apAttacker);
    AlterModifier(SCRIPTS, aiWhich, (float)applied, ModifierList::NO_CLAMP);
    Interface::UpdateActorValue(aiWhich);
    if (aiWhich == ActorValue::HEALTH && applied < 0)
        HandleHealthDamage(apAttacker, (float)applied);
    CheckSkillLevelChange(aiWhich, 0);
}

// Returns the maximum alpha the "MAL" extra data of the node sets, or 1.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006634D0 XB1.2.1 0x82423F70 PC1.2 0x00662F80 PC1.1 0x0064F590 PC1.0 0x0064F820 XB1.0 ?.
float PlayerCharacter::GetAlpha()
{
    NiNode* p3D = (NiNode*)Character::Get3D();
    NiExtraData* pdata = p3D->GetExtraData("MAL");
    if (!pdata)
        return 1.0f;
    if (FadeNodeMaxAlphaExtraData* data = FadeNodeMaxAlphaExtraData::IsKindOf(pdata) ? (FadeNodeMaxAlphaExtraData*)pdata : 0)
        return data->GetValue();
    return 1.0f;
}

// Sleep/wait counter state: set once the sleep or wait is over.
// GLOBAL PC1.2.1 0x00B14E4C XB1.2.1 ? PC1.2 0x00B14E4C PC1.1 0x00AD5654 PC1.0 0x00AC0064 XB1.0 ?. Name src: OR PDB
static bool bsleep = true;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065F720 XB1.2.1 0x824136D8 PC1.2 0x0065F1D0 PC1.1 0x0064C0D0 PC1.0 0x0064C360 XB1.0 ?.
bool PlayerCharacter::CheckCast(MagicItem* apSpell, float* afEffectStrength, MagicItem::CannotCastReason* apReason, bool abUseBaseMagicka)
{
    MagicItem::CannotCastReason ereason = MagicItem::NOCAST_OK;
    bool bresult = Actor::CheckCast(apSpell, afEffectStrength, &ereason, abUseBaseMagicka);
    if (apReason)
        *apReason = ereason;
    if (!bresult && ereason == MagicItem::NOCAST_MULTIPLEBOUNDEFFECTS)
        return false;
    if (IsGodMode())
        bresult = true;
    return bresult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065D4E0 XB1.2.1 0x82413978 PC1.2 0x0065CF90 PC1.1 0x00649250 PC1.0 0x006494E0 XB1.0 ?.
MagicTarget* PlayerCharacter::GetTouchTarget()
{
    MagicTarget* result = 0;
    float freach = GetReach() * GetScale();
    TESObjectREFR* ptargetRef = CombatController::GetFacingTarget(pPlayer, freach);
    if (!ptargetRef)
        ptargetRef = Interface::GetActivateREFR();
    if (ptargetRef)
        result = ptargetRef->GetMagicTarget();
    return result;
}

// One hour of sleeping or waiting: advances the clocks and heals the player.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065F770 XB1.2.1 0x82414508 PC1.2 0x0065F220 PC1.1 0x006492C0 PC1.0 0x00649550 XB1.0 ?.
void PlayerCharacter::PlayerSleep()
{
    appMain->GetAudioManager()->KillAllVoices();
    InterruptCast();
    float ftime = 3600.0f / appCalendar.GetTimeScale();
    g_processManager.SetSystemTimeClock(g_processManager.GetSystemTimeClock() + ftime);
    if (bsleep)
    {
        if (!bChargen)
        {
            if (g_processManager.bRunScheduals)
            {
                g_processManager.UpdateHighList(3600.0f, 1);
                g_processManager.UpdateMiddleHighList(3600.0f, 1);
                g_processManager.UpdateMiddleLowList(3600.0f, 1);
                g_processManager.UpdateLowList(3600.0f, 1);
            }
        }
        else
            UpdateTarget(3600.0f);
        pPlayer->RestoreHealth(3600.0f);
        pPlayer->RestoreMagicka(3600.0f, true);
        pPlayer->RestoreFatigue(3600.0f);
    }
    appCalendar.Update(ftime);
    tes->GetSky()->Update(appTimer.GetSeconds());
    UpdateTimedSystems(g_processManager.GetSystemTimeClock());
    iSleepTime--;
    if (bIsSleeping)
        IncMiscStat(MSL_HOURS_SLEPT, 1);
    else
        IncMiscStat(MSL_HOURS_WAITED, 1);
    if ((SInt32)iSleepTime <= 0)
    {
        bsleep = true;
        bIsSleeping = false;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00664A80 XB1.2.1 0x82417790 PC1.2 0x00664530 PC1.1 0x0064C6F0 PC1.0 0x0064C980 XB1.0 ?.
void PlayerCharacter::Resurrect(bool abResetInventory, bool abAttach3D, bool abGetupResurect)
{
    fMagickaModifier = fHealthModifier = fFatigueModifier = 0.0f;
    Interface::UpdateActorValue(ActorValue::FATIGUE);
    Interface::UpdateActorValue(ActorValue::HEALTH);
    Interface::UpdateActorValue(ActorValue::MAGICKA);
    delete pCurrentProcess;
    this->pCurrentProcess = new LowProcess;
    HighProcess* phighProcess = new HighProcess;
    phighProcess->Copy(pCurrentProcess);
    g_processManager.RemoveReference(this, GetCurrentProccesType());
    delete pCurrentProcess;
    pCurrentProcess = phighProcess;
    g_processManager.RemoveReference(this, GetCurrentProccesType());
    InitHavok();
    bhkCharacterController* pcon = GetCharController();
    if (pcon)
    {
        CFilter kFilter;
        kFilter = pcon->GetCollisionFilter();
        pCameraCaster = new CameraCaster(8.0f, kFilter.GetGroup());
    }
    else
        this->pCameraCaster = 0;
    Actor::Resurrect(0, 0, 0);
    InitAnimation();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065FF40 XB1.2.1 0x82417A30 PC1.2 0x0065F9F0 PC1.1 0x0064C8B0 PC1.0 0x0064CB40 XB1.0 ?.
void PlayerCharacter::UpdateAnimation()
{
    float fsecondsPassed = appTimer.GetSeconds();
    if (p1stPersonAnimation)
        p1stPersonAnimation->Update(this, fsecondsPassed, -1.0f);
    Animation* panim = TESObjectREFR::GetAnimation();
    if (panim)
        panim->Update(this, fsecondsPassed, -1.0f);
    UpdateRefLight();
    ItemChange* ptorch = pCurrentProcess->GetCurrentTorch(1);
    if (ptorch)
    {
        TESObjectLIGH* plight = (TESObjectLIGH*)ptorch->GetContainerObject();
        if ((float)plight->data.time >= 0.0f && ptorch->pExtraObjectList)
        {
            ExtraDataList* pextra = ptorch->pExtraObjectList->m_item;
            if (pextra)
            {
                float ftimeLeft = pextra->GetTimeLeft();
                ftimeLeft -= appTimer.GetSeconds();
                pextra->SetTimeLeft(ftimeLeft);
                if (ftimeLeft <= 0.0f)
                {
                    TESForm* psound = pDataHandler->GetSound("ITMTorchHeldExt");
                    if (psound)
                    {
                        UInt32 id = psound->GetFormID();
                        TESGameSoundHandle* phandle = PlaySoundA(id, 0, 0x102, 1);
                        if (phandle)
                            delete phandle;
                    }
                    if (pextra->GetWorn(1))
                    {
                        pextra->RemoveWorn(1);
                        pextra->SetWorn(1, 0);
                    }
                    this->RemoveItem(plight, pextra, 1, 0, 0, 0, 0, 0, 1, 0);
                }
            }
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0066CC40 XB1.2.1 0x8241B468 PC1.2 0x0066C700 PC1.1 0x00656AF0 PC1.0 0x00656D50 XB1.0 ?.
void PlayerCharacter::InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apfurniture, FurnitureMark* aMarker, UInt8 auiIndex)
{
    IncMiscStat(MSL_PEOPLE_FED_ON, 1);
    SetAIControlledToPosition(true);
    bTemp3rdPerson = true;
    if (vanityModePos.y < fVanityModeForceDefault.uValue.f)
        vanityModePos.y = fVanityModeForceDefault.uValue.f;
    if (!b3rdPerson)
    {
        bTemp3rdPersonSwitchBack = true;
        SetFirstPerson(0);
    }
    if (pCurrentProcess->GetAnimAction() == ANIM_ACTION_BLOCK)
        Actor::SetBlock(0);
    this->pCurrentProcess->SetRunOncePackage(0);
    pCurrentProcess->ClearActionHeadTrackTarget();
    if (GetCurrentPackage() && GetCurrentPackage()->IsInterruptPackage())
        EndDialogue();
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_VAMPIRE_FEED);
    ppack->SetMustReachLocation(true);
    ppack->SetMustComplete(true);
    PackageLocation* ploc = new PackageLocation;
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetLocReference(this);
    ppack->SetPackageLocation(ploc);
    delete ploc;
    PackageTarget* pnew = new PackageTarget;
    ppack->SetPackageTarget(pnew);
    delete pnew;
    ppack->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_FEED;
    ppack->GetPackageTarget()->SetTargType(PTT_REFERENCE);
    ppack->GetPackageTarget()->SetTargReference(apTarget);
    ppack->GetPackageTarget()->SetTargValue(0);
    pCurrentProcess->ComputeLastTimeProcessed();
    if (pCurrentProcess->pCurrentPackage)
        GetExtra()->SetPackageExtra(pCurrentProcess->pCurrentPackage, pCurrentProcess->iCurrentProcedureIndex, pCurrentProcess->GetTarget(),
            pCurrentProcess->GetCurrentActionComplete(), pCurrentProcess->IsTargetActivated());
    pCurrentProcess->SetFurniture(apfurniture, auiIndex, aMarker);
    PutCreatedPackage(ppack, 0, 1);
    apTarget->InitiateDoNothingPackage();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00660CC0 XB1.2.1 0x8241C170 PC1.2 0x00660770 PC1.1 0x0064D810 PC1.0 0x0064DAA0 XB1.0 ?.
TESObjectREFR* PlayerCharacter::DropObject(TESObject* apobject, ExtraDataList* apExtra, SInt32 ainumber, NiPoint3* apPoint, NiPoint3* apRotate)
{
    TESObjectCELL* pparentcell = GetParentCell();
    if (IsFormHeapMemoryLow() && pparentcell)
    {
        TESObjectREFR* plootbag = pparentcell->GetLootBag();
        if (plootbag || (plootbag = pparentcell->CreateLootBagAtRef(this)) != 0)
        {
            RemoveItem((TESBoundObject*)apobject, apExtra, ainumber, 0, 0, plootbag, 0, 0, 1, 0);
            return 0;
        }
    }
    TESObjectREFR* pobjREFR = RemoveItem((TESBoundObject*)apobject, apExtra, ainumber, 0, 1, 0, apPoint, apRotate, 1, 0);
    if (pobjREFR)
    {
        NiNode* pav = (NiNode*)pobjREFR->Get3D();
        if (pav)
        {
            bhkWorld::Enable(pav, false, true, true);
            pav->Update(0.0f, false);
            bhkWorld::Enable(pav, true, true, true);
            NiPoint3 location = pobjREFR->GetLocationOnReference();
            location += location - pav->GetWorldBound().m_kCenter;
            pav->SetTranslate(location);
            pobjREFR->SetLocationOnReference(location);
            bhkNiCollisionObject::ResetSim(pav, 1);
            bhkWorld::Activate(pav, true, true, false);
            QuickKeysMenu::CheckForItemsGone();
            return pobjREFR;
        }
        DroppedRefList.AddHead(pobjREFR);
        pobjREFR->iFormFlags |= 0x400000;
        pobjREFR->SetCenterOnCreation(true);
    }
    QuickKeysMenu::CheckForItemsGone();
    return pobjREFR;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00670F50 XB1.2.1 0x8241C408 PC1.2 0x00670A10 PC1.1 0x0065A710 PC1.0 0x0065A960 XB1.0 ?.
void PlayerCharacter::ReturnToOblivionEntryPoint()
{
    ExtraOblivionEntry* pextra = m_Extra.GetOblivionEntry();
    if (!pextra || !pextra->pOblivionEntryGate)
        return;
    g_processManager.StopCombatandAlarmonActor(this, 0);
    NiPoint3 placementcoord = pextra->pOblivionEntryGate->GetLinkedDoorTeleportPosition();
    const NiPoint3* targetPos = (NiPoint3*)&pextra->pOblivionEntryGate->GetLocationOnReference();
    NiPoint3 dir(targetPos->x - placementcoord.x, (targetPos->y - placementcoord.y), (targetPos->z - placementcoord.z));
    NiPoint3 angle;
    angle.x = 0;
    angle.y = 0;
    float fangle = PathHigh::GetZAngleFromVector(dir);
    angle.z = fangle;
#ifdef XENON
    PurgeCellsForTravel(pextra->pOblivionEntryGate);
#endif
    TESWorldSpace* pworld = pextra->pOblivionEntryGate->GetWorldSpace();
    if (pworld)
        PositionPlayerExterior(placementcoord, angle, pworld, 0);
    else
    {
        TESObjectCELL* pcell = pextra->pOblivionEntryGate->GetParentCell();
        if (pcell && pcell->GetInterior())
            PositionPlayer(placementcoord, angle, pcell, 0);
    }
    SetOblivionEntryPoint(0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065DAF0 XB1.2.1 0x8241C598 PC1.2 0x0065D5A0 PC1.1 0x00649C10 PC1.0 0x00649E80 XB1.0 ?.
float PlayerCharacter::GetMagicEffectivenessModifier(bool abJustArmor, float afUseThisFatigue)
#ifdef VIBLIVION_OBSE
{
    // OBSE's ModPCSpellEffectiveness adds to the game's value
    return OBSEHooks::PlayerSpellEffectiveness(GetMagicEffectivenessModifierBase(abJustArmor, afUseThisFatigue));
}

float PlayerCharacter::GetMagicEffectivenessModifierBase(bool abJustArmor, float afUseThisFatigue)
#endif
{
    if (IsGodMode())
        return MagicCaster::GetMagicEffectivenessModifier(abJustArmor, 0.0f);
    SInt32 icurrentFatigue;
    if (afUseThisFatigue > 0.0f)
        icurrentFatigue = (SInt32)afUseThisFatigue;
    else
        icurrentFatigue = GetActorValue(ActorValue::FATIGUE);
    SInt32 ibaseFatigue = GetBaseActorValue(ActorValue::FATIGUE);
    float ffatigueMult = 1.0f;
    if (ibaseFatigue && ibaseFatigue != icurrentFatigue)
        ffatigueMult = MagicFormulas::GetMagicFatigueModifier((float)icurrentFatigue / ibaseFatigue);
    float farmorMult = MagicFormulas::GetMagicArmorModifier(GetActorValue(ActorValue::LIGHTARMOR), GetWornArmorSum((ENUM_ARMOR_WEIGHT)false),
        GetActorValue((ActorValue::Index)ActorValue::HEAVYARMOR), GetWornArmorSum((ENUM_ARMOR_WEIGHT)true), GetActorValue(ActorValue::LUCK));
    if (abJustArmor)
        return farmorMult;
    return farmorMult * ffatigueMult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066CF80 XB1.2.1 0x824200A0 PC1.2 0x0066CA40 PC1.1 0x00656E20 PC1.0 0x00657080 XB1.0 ?.
void PlayerCharacter::Revert(UInt32 aiFlags)
{
    Character::Revert(aiFlags);
    if (!pSaveLoadGame->GetRevertBefore())
        return;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON) // 1.2 addition
    m_Extra.RemoveCrimeGoldExtra();
#endif
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
    fautoVanityDelay = 0.0f;
#endif
    PlayerCharacter::pPrisonContainer = 0;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
    fCrimeGoldSE = 0.0f;
#endif
    float* data = pchargenskilluses;
    pPrisonMarker = 0;
    iNumberActorsInCombat = -1;
    bAutoVanityMode = 0;
    bVanityMode = 0;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
    bInSEWorld = false;
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    fautoVanityDelay = 0.0f;
#endif
    if (data)
    {
        delete[] data;
        pchargenskilluses = 0;
        pchargenskilluses = new float[0x15];
        SInt32 i = 0;
        do
        {
            pchargenskilluses[i] = 0.0f;
            i++;
        } while (i < 0x15);
    }
    if (pPlayerCombatList)
    {
        pPlayerCombatList->RemoveAll();
        delete pPlayerCombatList;
        pPlayerCombatList = 0;
    }
    while (ConflictingObjects.m_pkNext)
    {
        BSSimpleList<TESObjectREFR*>* next = ConflictingObjects.m_pkNext->m_pkNext;
        delete ConflictingObjects.m_pkNext;
        ConflictingObjects.m_pkNext = next;
    }
    ConflictingObjects.m_item = 0;
    ActiveEffect::RevertActiveEffectList(pActiveEffectList, this);
    if ((aiFlags & CHANGE_REFR_ANIMATION) && p1stPersonAnimation)
        p1stPersonAnimation->Revert(this);
    ResetLastPlayingTimeUpdate();
    DestroyMouseSpring();
    while (DroppedRefList.m_pkNext)
    {
        BSSimpleList<TESObjectREFR*>* next = DroppedRefList.m_pkNext->m_pkNext;
        delete DroppedRefList.m_pkNext;
        DroppedRefList.m_pkNext = next;
    }
    DroppedRefList.m_item = 0;
    InterfaceManager::Instance(false, true)->SetJailSpeaker(0);
    InterfaceManager::Instance(false, true)->SetPayFineSpeaker(0);
    TESClass* pcustomClass = pDataHandler->GetClass(iPlayerCustomClass.uValue.u);
    if (pcustomClass)
        pcustomClass->SetPlayable(false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066E950 XB1.2.1 0x82424018 PC1.2 0x0066E410 PC1.1 0x00657770 PC1.0 0x006579D0 XB1.0 ?.
void PlayerCharacter::SetAlpha(float afNewAlpha)
{
    NiNode* pnode = (NiNode*)Character::Get3D();
    if (pnode)
    {
        if (afNewAlpha >= 1.0f)
        {
            pnode->RemoveExtraData("MAL"); // 0x6FFAC0
        }
        else
        {
            NiExtraData* pdata = pnode->GetExtraData("MAL");
            FadeNodeMaxAlphaExtraData* palphaExtra = (FadeNodeMaxAlphaExtraData*)NiObject::DynamicCast(&FadeNodeMaxAlphaExtraData::ms_RTTI, pdata);
            if (palphaExtra)
                palphaExtra->SetValue(afNewAlpha);
            else
                pnode->AddExtraData(new FadeNodeMaxAlphaExtraData(afNewAlpha)); // 0x6FF8A0, ctor 0x5E1570
        }
    }
    NiAVObject* p3D = (NiAVObject*)sp1stPerson3D;
    NiNode* firstPerson = (NiNode*)p3D;
    if (!firstPerson)
        return;
    firstPerson = IsNiNode(firstPerson) ? firstPerson : 0;
    if (firstPerson)
    {
        if (afNewAlpha >= 1.0f)
        {
            firstPerson->DetachProperty(firstPerson->GetProperty(NiProperty::ALPHA)); // 0x4A1220, GetProperty 0x707530
            firstPerson->UpdateProperties(); // 0x707610
        }
        else if (!firstPerson->GetProperty(NiProperty::ALPHA))
        {
            NiAlphaProperty* pAlphaProp = new NiAlphaProperty;
            pAlphaProp->SetAlphaBlending(true);
            firstPerson->AttachProperty(pAlphaProp); // 0x405680
            firstPerson->UpdateProperties();
        }
        NiBSLODNode::RecursiveSetMaterialAlpha(firstPerson, afNewAlpha); // 0x4A2A90
    }
}

// Rebuilds the max actor value modifiers from the active value modifier effects.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00666A70 XB1.2.1 0x824245C8 PC1.2 0x00666520 PC1.1 0x0064F760 PC1.0 0x0064F9F0 XB1.0 ?.
void PlayerCharacter::CleanOrphanedMagicModifiers()
{
    float RebuiltList[0x48];
    memset(RebuiltList, 0, sizeof(RebuiltList));
    for (BSSimpleList<ActiveEffect*>* plist = GetActiveEffectList();
         plist && plist->GetItem(); plist = plist->m_pkNext)
    {
        ActiveEffect* peffect = plist->GetItem();
        if (!dynamic_cast<ValueModifierEffect*>(peffect))
            continue;
        ShieldEffect* pshieldEffect;
        if ((peffect->GetEffectItem())->data.iEffectID == 'HSIF' || (peffect->GetEffectItem())->data.iEffectID == 'HSIL' || (peffect->GetEffectItem())->data.iEffectID == 'HSRF')
            pshieldEffect = (ShieldEffect*)peffect;
        else
            pshieldEffect = 0;
        if (peffect->GetSpellType() == MagicSystem::ABILITY)
            continue;
        if (!(peffect->GetEffectItem())->GetEffectSetting()->IsFlagSet(EffectSetting::RECOVER))
            continue;
        SInt32 actorValue = (peffect->GetEffectItem())->data.iActorValue;
        if (actorValue < 0x48)
            RebuiltList[actorValue] += peffect->GetMagnitude();
        if (pshieldEffect)
        {
            actorValue = pshieldEffect->GetAdditionalActorValue();
            if (actorValue < 0x48)
                RebuiltList[actorValue] += peffect->GetMagnitude();
        }
    }
    memcpy(MagicActorValueModifiers, RebuiltList, sizeof(RebuiltList));
}

// GLOBAL PC1.2.1 0x00B3BAF0 XB1.2.1 ? PC1.2 0x00B3BAF0 PC1.1 0x00AFDE9C PC1.0 0x00AE4744 XB1.0 ?. Name src: OR PDB
static TESObjectREFR* pContainerOwner;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00660910 XB1.2.1 0x8241BB90 PC1.2 0x006603C0 PC1.1 0x0064D490 PC1.0 0x0064D720 XB1.0 ?.
void PlayerCharacter::PickUpObject(TESObjectREFR* apobjREFR, SInt32 aicount, bool abflag)
{
    PlayPickUpSound(apobjREFR->GetObjectReference(), 1, 0);
    bhkWorld::Activate(apobjREFR->Get3D(), true, true, false);
    BSSimpleList<TESObjectREFR*>* apactorlist = g_processManager.GetActorTargetinganObject(apobjREFR->GetFormID(), this);
    BSSimpleList<TESObjectREFR*>* pTemp = apactorlist;
    if (apactorlist)
    {
        while (apactorlist)
        {
            Actor* apactor = (Actor*)apactorlist->m_item;
            if (!apactor)
                break;
            if (apactor->GetCurrentPackageTarget() == apobjREFR)
                apactor->SetCurrentTarget(this);
            else
                apactor->SetCurrentTarget(0);
            apactorlist = apactorlist->m_pkNext;
        }
        pTemp->RemoveAll();
        delete pTemp;
    }
    TESFile* pfile = apobjREFR->GetFile(-1);
    Tile* ptile = Tile::GetMenuByClass(Interface::eDialogMenu);
    if (!ptile && !pPlayer->binBarter)
    {
        TESForm* pownership = apobjREFR->GetOwner();
        ArrowProjectile* parrow = dynamic_cast<ArrowProjectile*>(apobjREFR);
        if (pownership && !apobjREFR->IsAnOwner(this, true) && !parrow && apobjREFR->GetObjectReference()->GetFormID() != 0xF)
        {
            pContainerOwner = g_processManager.FindOwnerSellsObject(apobjREFR);
            if (!(apobjREFR->GetMaster()) && !pfile && !apobjREFR->GetAction(OBJECT_ACTION_ACTIVATE))
            {
                if (pContainerOwner)
                    StealAlarm(pContainerOwner, apobjREFR->GetObjectReference(), aicount, 0, pownership);
            }
            else
                StealAlarm(apobjREFR, apobjREFR->GetObjectReference(), aicount, 0, pownership);
            if (apobjREFR->IsOwnerEvil(false))
                apobjREFR->GetExtra()->RemoveOwnership();
            else
                apobjREFR->GetExtra()->SetOwnership(pownership);
        }
        else
            apobjREFR->GetExtra()->RemoveOwnership();
    }
    bool bwearit = false;
    if (pCurrentProcess->GetCurrentAmmo(1))
    {
        TESForm* ammoType = this->pCurrentProcess->GetCurrentAmmo(1)->GetContainerObject();
        if (apobjREFR->GetObjectReference() == ammoType)
        {
        if (!pCurrentProcess->GetCurrentAmmo(1)->HasStolenData() || apobjREFR->GetExtra()->GetOwner())
        {
            SInt32 icount = apobjREFR->GetExtra()->GetCount();
            icount += pCurrentProcess->GetCurrentAmmo(1)->GetCount();
            pCurrentProcess->GetCurrentAmmo(1)->SetCountDelta(icount);
            TESBoundObject* ammo = pCurrentProcess->GetCurrentAmmo(1)->GetContainerObject();
            pPlayer->GetExtra()->GetContainerChanges()->AddAmountToItemChange(ammo, apobjREFR->GetExtra()->GetCount());
            pCurrentProcess->GetCurrentAmmo(1)->pExtraObjectList->m_item->SetCount(icount);
            bwearit = true;
        }
        }
    }
    if (!(apobjREFR->GetMaster()) && !pfile)
    {
        if (apobjREFR->GetAction(OBJECT_ACTION_ACTIVATE))
        {
            apobjREFR->MarkAsPickedUp();
            if (!bwearit)
            {
                AddReferenceItem(apobjREFR, aicount, 0, 0);
                Interface::UpdateInventory(0);
                return;
            }
        }
        else
        {
            if (!bwearit)
                AddReferenceItem(apobjREFR, aicount, 0, 0);
            delete apobjREFR;
            if (!bwearit)
            {
                Interface::UpdateInventory(0);
                return;
            }
        }
    }
    else
    {
        apobjREFR->MarkAsPickedUp();
        if (!bwearit)
        {
            AddReferenceItem(apobjREFR, aicount, abflag, 0);
            Interface::UpdateInventory(0);
            return;
        }
    }
    AdjustArrowsInQuiver(pBiped, 0);
    AdjustArrowsInQuiver(p1stPersonBipedAnim, 0);
    Interface::UpdateInventory(0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006610F0 XB1.2.1 0x8241CB18 PC1.2 0x00660BA0 PC1.1 0x0064D9D0 PC1.0 0x0064DC60 XB1.0 ?.
UInt16 PlayerCharacter::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    isize += 0x240;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x31)
        isize += 0x120;
    isize += 0xC;
    LOG_SAVE_SIZE(isize, OBLIVION_SRC_LINE(0x222E, 0x21E9, 0x21DB), ".\\AI\\PlayerCharacter.cpp");
    isize += Character::GetSaveSize(aiFlags);
    UInt16 base = isize;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize += 6;
    if (aiFlags & CHANGE_REFR_ANIMATION)
        isize += Animation::GetAnimationSaveSize(this, p1stPersonAnimation);
    isize += 0x66;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x28 && pSaveLoadGame->GetCurrentVersion() < 0x2D)
        isize += 0x18;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x39)
        isize += 0x88;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x3F)
        isize += 1;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x40)
        isize += 0xC;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x49)
        isize += 5;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x63)
    {
        UInt8 count = 0;
        if (pchargenskilluses)
            count = 0x15;
        isize += count * 4 + 1;
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
        isize += 0xA;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x78)
        isize += 5;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x7A)
        isize += 4;
    isize += 0x2C;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x28 && pSaveLoadGame->GetCurrentVersion() < 0x2D)
        isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x40)
        isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x42)
        isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x57)
        isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x60)
        isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x63)
    {
        isize += 2;
        if (pPlayerCombatList)
            isize += pPlayerCombatList->ItemsInList() * 4;
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6C)
        isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6F)
        isize += RandomDoorSpaceMap.GetCount() * 5 + 2;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x73)
    {
        isize += 2;
        isize += ConflictingObjects.ItemsInList() * 4;
    }
    isize += ActiveEffect::GetActiveEffectListSaveSize(
        reinterpret_cast<BSSimpleList<ActiveEffect*>*>(pActiveEffectList), this) + 0x54;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x58)
    {
        isize += 4;
        if (pAttributeSkillCounts)
            isize += pAttributeSkillCounts->ItemsInList() * 8;
    }
    if (pSaveLoadGame->GetCurrentVersion() < 0x58)
        isize += 8;
    isize += 0x62;
    isize += listTopics.ItemsInList() * 4 + 2;
    isize += EffectSettingCollection::GetKnownEffectsSaveSize() + listQuestLog.ItemsInList() * 6;
    TESNPC* pnpc = (TESNPC*)GetObjectReference();
    isize += pnpc->GetFaceGenSaveSize(this);
    const char* pfullname = GetFullName();
    isize += (UInt8)(strlen(pfullname) + 1) + 1;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x2C)
    {
        TESClass* pclass = ((TESNPC*)GetActorBase(false))->GetClass();
        TESClass* pcustomClass = pDataHandler->GetClass(iPlayerCustomClass.uValue.u);
        isize += 4;
        if (pclass && pclass == pcustomClass)
            isize += pclass->GetSaveSize();
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x45)
        isize += 4;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (pSaveLoadGame->GetCurrentVersion() >= 0x7E)
        isize += 5;
#endif
    LOG_SAVE_SIZE(isize - base, OBLIVION_SRC_LINE(0x2338, 0x22EC, 0x22DE), ".\\AI\\PlayerCharacter.cpp");
    return isize;
}

// GLOBAL PC1.2.1 0x00B3BAEA XB1.2.1 ? PC1.2 0x00B3BAEA PC1.1 0x00AFDEA8 PC1.0 0x00AE4750 XB1.0 ?. Name src: OR PDB
static bool bBowZoomedIn;

// GLOBAL PC1.2.1 0x00B3BAEB XB1.2.1 0x82AF1635 PC1.2 0x00B3BAEB PC1.1 0x00AFDEB4 PC1.0 0x00AE475C XB1.0 ?. Name src: OR PDB
bool bReleaseTheArrow;

// GLOBAL PC1.2.1 0x00B3BAFC XB1.2.1 ? PC1.2 0x00B3BAFC PC1.1 0x00AFDEAC PC1.0 0x00AE4754 XB1.0 ?. Name src: OR PDB
float fBowZoomTimer;

// Actor whose alpha is forced.
// GLOBAL PC1.2.1 0x00B3BB00 XB1.2.1 ? PC1.2 0x00B3BB00 PC1.1 0x00AFDEB0 PC1.0 0x00AE4758 XB1.0 ?. Name src: OR PDB
Actor* pHorseAlpha;

// Level-up increases per attribute, one entry per level.
// Type location src: inferred.
// CLASS AttributeSkillCounts. Name src: OR PDB
struct AttributeSkillCounts
{
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    AttributeSkillCounts()
    {
        for (UInt32 i = 0; i < 8; i++)
            icounts[i] = 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void IncrementCount(ActorValue::Index aeAttribute)
    {
        if (ActorValue::IsAttribute(aeAttribute))
        {
            SInt32 iIndex = ActorValue::ToArrayIndex(ActorValue::ATTRIBUTE, aeAttribute);
            icounts[iIndex]++;
        }
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetCount(ActorValue::Index aeAttribute)
    {
        SInt32 iCount = 0;
        if (ActorValue::IsAttribute(aeAttribute))
            iCount = icounts[ActorValue::ToArrayIndex(ActorValue::ATTRIBUTE, aeAttribute)];
        return iCount;
    }

    char icounts[8];   // 00. Name src: OR PDB
};

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bhkWorld* GetHavokWorld(bhkCharacterController* controller)
{
    hkCharacterProxy* hkObject = (hkCharacterProxy*)controller->GethkObject();
    ahkWorld* worldObject = (ahkWorld*)(hkObject ? hkObject->getShapePhantom() : 0)->getWorld();
    bhkWorld* pWorld = worldObject ? worldObject->GetbhkWorld() : 0;
    return pWorld;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00667BE0 XB1.2.1 0x824146E0 PC1.2 0x00667690 PC1.1 0x00650E00 PC1.0 0x00651090 XB1.0 ?.
NiAVObject* PlayerCharacter::Load3D()
{
    TESNPC* pnpc = (TESNPC*)GetObjectReference();
    if (!pSaveLoadGame->GetIniting())
    {
        pnpc->InitDefaultWorn(this, true, true, false, false);
        ComputeSkillAdvancesInChargen();
    }
    NiNode* p1stPersonArt = pModelLoader->LoadFile(sFirstPersonSkeleton.uValue.str, true, NiBSLODNode::LOD_MULT_ACTORS, 1);
    NiNode* p1stPersonNode = new NiNode(0);
    p1stPersonNode->SetPickOff(true);
    sp1stPerson3D = p1stPersonNode;
    sp1stPerson3D->SetName("Player1stPerson");
    p1stPersonNode->AttachChild(p1stPersonArt, true);
    p1stPersonCamera = (NiNode*)sp1stPerson3D->GetObjectByName("Camera01");
    p1stPersonBip = sp1stPerson3D->GetObjectByName("Bip");
    if (!p1stPersonCamera)
        Error("Missing 'Camera01' on '%s'.", sFirstPersonSkeleton.uValue.str);
    if (!p1stPersonBip)
        Error("Missing 'Bip' on '%s'.", sFirstPersonSkeleton.uValue.str);
    p1stPersonNode->Update(0.0f, true);
    float height = p1stPersonCamera->GetWorldTransform().m_Translate.z;
    fEyeHeight = height;
    float negHeight = -height;
    NiPoint3 offset;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = negHeight;
    p1stPersonArt->SetTranslate(offset);
    NiMatrix3 rot = NiMatrix3::IDENTITY;
    p1stPersonArt->SetRotate(MultipleMatrixByRace(rot, 0));
    NiAVObject* pquiver = p1stPersonNode->GetObjectByName(bipedBoneName[6]);
    if (pquiver)
        pquiver->SetAppCulled(true);
    p1stPersonBipedAnim = new BipedAnim(this, p1stPersonNode);
    p1stPersonAnimation = new Animation;
    bool bsave3rdPerson = b3rdPerson;
    this->b3rdPerson = true;
    NiNode* ppcObj = (NiNode*)MobileObject::Load3D();
    b3rdPerson = bsave3rdPerson;
    BSSimpleList<const char*>* pkfFiles = pModelLoader->BuildKFFileList(sFirstPersonSkeleton.uValue.str, 0);
    p1stPersonAnimation->Init(pkfFiles, p1stPersonNode, this);
    BaseProcess* proc = pCurrentProcess;
    proc->SetCurrentWeapon(proc->GetCurrentWeapon(1), 0);
    proc = this->pCurrentProcess;
    Animation* anim = TESObjectREFR::GetAnimation();
    proc->SetArrowBone(anim);
    pCurrentProcess->SetArrowBone(p1stPersonAnimation);
#if OBLIVION_VERSION < OBLIVION_1_1_425
    pModelLoader->LoadQueuedPriority(10, false);
#endif
    ppcObj->SetName("Player");
    ppcObj->SetAppCulled(true);
    p3rdPersonCamera = ppcObj->GetObjectByName("Camera01");
    if (!p3rdPersonCamera)
        Error("Missing 'Camera01' on '%s'.", TESModel::GetModel(GetObjectReference()));
    Interface::ToggleReticle(1);
    Actor::PreloadPermanentMagic();
    if (GetActorValue(ActorValue::VAMPIRISM))
    {
        pCurrentProcess->Set3DUpdateFlag(1);
        pCurrentProcess->ClearFaceAnimationData();
        bBipedAnimUpdateSkins = true;
        pCurrentProcess->Update3dModel(this);
        bBipedAnimUpdateSkins = false;
    }
    pCurrentProcess->Set3DUpdateFlag(0);
    InitLightingPropertyPtr(p1stPersonArt);
    InitHavok();
    bhkCharacterController* pcon = GetCharController();
    if (pcon)
    {
        bhkWorld* pw = GetHavokWorld(pcon);
        if (pw)
        {
            UInt32 layer = pcon->GetCollisionFilter().GetGroup();
            pw->AddObjects(ppcObj, 1, 0, layer, 0);
        }
    }
    return ppcObj;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006670C0 XB1.2.1 0x82424E48 PC1.2 0x00666B70 PC1.1 0x00650230 PC1.0 0x006504C0 XB1.0 ?.
void PlayerCharacter::ComputeSkillAdvancesInChargen()
{
    for (SInt32 i = 0; i < 0x15; i++)
        CalculateSkillAdvancementUses(ActorValue::ToActorValue(ActorValue::SKILL, i));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00661540 XB1.2.1 0x8241D178 PC1.2 0x00660FF0 PC1.1 0x0064DD60 PC1.0 0x0064DFF0 XB1.0 ?.
void PlayerCharacter::SaveGame(UInt32 aiFlags)
{
    {
        SAVE_BLOCK_BEGIN();
        SaveGameData(MagicActorValueModifiers, 0x120);
        SaveGameData(ScriptActorValueModifiers, 0x120);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x31)
            SaveGameData(GameActorValueModifiers, 0x120);
        SaveGameData(&fHealthModifier, 4);
        SaveGameData(&fMagickaModifier, 4);
        SaveGameData(&fFatigueModifier, 4);
        SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x234D, 0x2301, 0x22F3), ".\\AI\\PlayerCharacter.cpp");
    }
    Character::SaveGame(aiFlags);
    SAVE_BLOCK_BEGIN_LOG();
    if (aiFlags & CHANGE_REFR_ANIMATION)
        Animation::SaveAnimation(this, p1stPersonAnimation);
    SaveGameData(&b3rdPerson, 1);
    SaveGameData(&bTemp3rdPerson, 1);
    SaveGameData(&bAlwaysRun, 1);
    SaveGameData(&bAutoMove, 1);
    SaveGameData(&iSleepTime, 4);
    SaveGameData(&fsecondRunning, 4);
    SaveGameData(&fsecondSwimming, 4);
    SaveGameData(&fsecondSneaking, 4);
    SaveGameData(&bActorinSneakRange, 1);
    SaveGameData(&bGreetingPlayer, 1);
    SaveGameData(&fGreetTimer, 4);
    SaveGameData(&idaysinprison, 4);
    SaveGameData(&ihourstosleep, 4);
    SaveGameData(&bEscapedfromJail, 1);
    SaveGameData(&cMurder, 1);
    SaveGameData(&iAmountStolenSold, 4);
    SaveGameData(&bBeenAttacked, 1);
    SaveGameData(&fSitHeadingDelta, 4);
    SaveGameData(&vPlayerMapMarkerLoc, 0xC);
    SaveGameData(&fEyeHeight, 4);
    SaveGameData(&fBowTimer, 4);
    SaveGameData(&iNumberTraining, 4);
    SaveGameData(&iNumAdvance, 4);
    pSaveLoadGame->SaveGameData(&eskilladvance, 4);
    SaveGameData(&bIsSleeping, 1);
    SaveGameData(&fFOV, 4);
    SaveGameData(&bVampireFed, 1);
    SaveGameData(&bChargen, 1);
    SaveGameData(&bTelekinesisSelected, 1);
    SaveGameData(&iPCFame, 4);
    SaveGameData(&iPCInfamy, 4);
    SaveGameData(&iCrimeGoldAcum, 4);
    SaveGameData(&iTotalPlayingTime, 4);
    SaveGameData(&bControlsDisabled, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x28 && pSaveLoadGame->GetCurrentVersion() < 0x2D)
    {
        SaveGameData(&LastKnownGoodPosition, 0xC);
        SaveGameData(&this->LastKnownGoodPosition, 0xC);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x39)
    {
        SaveGameData(pMiscStats, 0x70);
        SaveGameData(pCrimeCounts, 0x18);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x3F)
        SaveGameData(&bBeingChased, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x40)
    {
        pSaveLoadGame->SaveGameData(&eGrabType, 4);
        SaveGameData(&fGrabObjectWeight, 4);
        SaveGameData(&fGrabDistance, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x49)
    {
        SaveGameData(&iCombatPersue, 4);
        SaveGameData(&bShowQuestItemsInInventory, 1);
    }
    {
        if (pSaveLoadGame->GetCurrentVersion() >= 0x63)
        {
            UInt8 ccount = 0;
            if (pchargenskilluses)
                ccount = 0x15;
            SaveGameData(&ccount, 1);
            if (ccount)
                SaveGameData(pchargenskilluses, ccount * 4);
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
        {
            SaveGameData(&bTemp3rdPersonSwitchBack, 1);
            SaveGameData(&bCanFastTravel, 1);
            SaveGameData(&iCharacterSeed, 4);
            SaveNumericID(&iSelectedSpellCastSoundID, 4);
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x78)
        {
            SaveGameData(&bBowZoomedIn, 1);
            SaveGameData(&fBowZoomTimer, 4);
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x7A)
            SaveGameData(&vanityModePos.y, 4);
        UInt32 iconversationID = 0;
        if (pClosesConversation)
            iconversationID = this->pClosesConversation->GetFormID();
        SaveNumericID(&iconversationID, 4);
        UInt32 ibirthsignID = 0;
        if (pBirthSign)
            ibirthsignID = pBirthSign->GetFormID();
        SaveNumericID(&ibirthsignID, 4);
        UInt32 iprisonMarkerID = 0;
        if (pPrisonMarker)
            iprisonMarkerID = pPrisonMarker->GetFormID();
        SaveNumericID(&iprisonMarkerID, 4);
        UInt32 iselectedSpellID = 0;
        if (pSelectedSpell)
        {
            SpellItem* pspell = dynamic_cast<SpellItem*>(pSelectedSpell);
            if (pspell)
                iselectedSpellID = pspell->GetFormID();
        }
        SaveNumericID(&iselectedSpellID, 4);
        UInt32 icurrentSpellID = 0;
        if (pCurrentSpell)
            icurrentSpellID = this->pCurrentSpell->GetMagicItemFormID();
        SaveNumericID(&icurrentSpellID, 4);
        UInt32 idesiredTargetID = 0;
        if (pDesiredTarget)
            idesiredTargetID = pDesiredTarget->GetMagicTargetFormID();
        SaveNumericID(&idesiredTargetID, 4);
        UInt32 ilastRiddenHorseID = 0;
        if (pLastRiddenHorse)
            ilastRiddenHorseID = this->pLastRiddenHorse->GetFormID();
        SaveNumericID(&ilastRiddenHorseID, 4);
        UInt32 ioccupiedRegionID = 0;
        if (pOccupiedRegion)
            ioccupiedRegionID = pOccupiedRegion->GetFormID();
        SaveNumericID(&ioccupiedRegionID, 4);
        UInt32 iselectedScrollID = 0;
        if (pSelectedScroll)
            iselectedScrollID = ((TESForm*)pSelectedScroll)->GetFormID();
        SaveNumericID(&iselectedScrollID, 4);
        UInt32 idefaultClassID = 0;
        if (pDefaultClass)
            idefaultClassID = pDefaultClass->GetFormID();
        SaveNumericID(&idefaultClassID, 4);
        UInt32 ipendingPoisonID = 0;
        if (pPendingPoison)
            ipendingPoisonID = pPendingPoison->GetFormID();
        SaveNumericID(&ipendingPoisonID, 4);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x28 && pSaveLoadGame->GetCurrentVersion() < 0x2D)
        {
            UInt32 ilastKnownGoodLocationID = 0;
            if (pLastKnownGoodLocation)
                ilastKnownGoodLocationID = this->pLastKnownGoodLocation->GetFormID();
            SaveNumericID(&ilastKnownGoodLocationID, 4);
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x40)
        {
            UInt32 igrabbedObjectID = 0;
            if (pGrabbedObject)
                igrabbedObjectID = this->pGrabbedObject->GetFormID();
            SaveNumericID(&igrabbedObjectID, 4);
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x42)
        {
            UInt32 iprisonContainedID = 0;
            if (PlayerCharacter::pPrisonContainer)
                iprisonContainedID = PlayerCharacter::pPrisonContainer->GetFormID();
            SaveNumericID(&iprisonContainedID, 4);
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x57)
        {
            UInt32 ilastDoorActivated = 0;
            if (pLastDoorActivated)
                ilastDoorActivated = pLastDoorActivated->GetFormID();
            SaveNumericID(&ilastDoorActivated, 4);
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x60)
        {
            UInt32 ispaceid = 0;
            if (pPlayerMapMarkerSpace)
                ispaceid = pPlayerMapMarkerSpace->GetFormID();
            SaveNumericID(&ispaceid, 4);
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x63)
        {
            UInt16 icount = 0;
            UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
            SaveGameData(&icount, 2);
            for (BSSimpleList<TESObjectREFR*>* plist = pPlayerCombatList; plist; plist = plist->m_pkNext)
            {
                if (plist->IsEmpty())
                    break;
                UInt32 irefID = 0;
                TESObjectREFR* pref = plist->m_item;
                if (pref)
                    irefID = pref->GetFormID();
                SaveNumericID(&irefID, 4);
                icount++;
            }
            *pcount = icount;
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x6C)
        {
            UInt32 ioccupiedRegionWeatherID = 0;
            if (pOccupiedRegion && pOccupiedRegion->GetCurrentWeather())
                ioccupiedRegionWeatherID = pOccupiedRegion->GetCurrentWeather()->GetFormID();
            SaveNumericID(&ioccupiedRegionWeatherID, 4);
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x6F)
        {
            UInt16 icount = RandomDoorSpaceMap.GetCount();
            SaveGameData(&icount, 2);
            void* pos = RandomDoorSpaceMap.GetFirstPos();
            while (pos)
            {
                UInt32 iformID = 0;
                UInt8 cindex = 0;
                RandomDoorSpaceMap.GetNext(pos, iformID, cindex);
                SaveNumericID(&iformID, 4);
                SaveGameData(&cindex, 1);
            }
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x73)
        {
            UInt16 icount = 0;
            UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
            SaveGameData(&icount, 2);
            for (BSSimpleList<TESObjectREFR*>* plist = &ConflictingObjects; plist; plist = plist->m_pkNext)
            {
                if (!plist->m_pkNext && !plist->m_item)
                    break;
                UInt32 irefID = 0;
                if (plist->m_item)
                    irefID = ((TESForm*)plist->m_item)->GetFormID();
                SaveNumericID(&irefID, 4);
                icount++;
            }
            *pcount = icount;
        }
    }
    ActiveEffect::SaveActiveEffectList(pActiveEffectList, this);
    SaveGameData(fSkillUsage, 0x54);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x58)
    {
        SInt32 ilevelUpCount = 0;
        if (pAttributeSkillCounts)
            ilevelUpCount = pAttributeSkillCounts->ItemsInList();
        SaveGameData(&ilevelUpCount, 4);
        if (ilevelUpCount > 0)
        {
            for (BSSimpleList<AttributeSkillCounts*>* plist = pAttributeSkillCounts; plist; plist = plist->m_pkNext)
            {
                if (!plist->m_pkNext && !plist->m_item)
                    break;
                if (plist->m_item)
                    SaveGameData(plist->m_item, 8);
            }
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() < 0x58)
    {
        void* pstageitem;
        if (pAttributeSkillCounts)
            pstageitem = pAttributeSkillCounts->m_item;
        else
            pstageitem = new AttributeSkillCounts;
        SaveGameData(pstageitem, 8);
        if (!pAttributeSkillCounts)
            delete pstageitem;
    }
    SaveGameData(iSpecializationCount, 3);
    SaveGameData(fSkillLevels, 0x54);
    SaveGameData(&iSkillAdvanceCount, 4);
    SaveGameData(&bReadyToLevelUp, 1);
    {
        UInt32 iactivequestID = 0;
        if (pActiveQuest)
            iactivequestID = pActiveQuest->GetFormID();
        SaveNumericID(&iactivequestID, 4);
    }
    {
        UInt16 icount = 0;
        UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
        SaveGameData(&icount, 2);
        for (BSSimpleList<TESTopic*>* plist = &listTopics; plist; plist = plist->m_pkNext)
        {
            if (!plist->m_pkNext && !plist->m_item)
                break;
            UInt32 itopicId = ((TESForm*)plist->m_item)->GetFormID();
            SaveNumericID(&itopicId, 4);
            icount++;
        }
        *pcount = icount;
    }
    {
        UInt16 icount = 0;
        UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
        SaveGameData(&icount, 2);
        for (BSSimpleList<TESQuestStageItem*>* plist = &listQuestLog; plist; plist = plist->m_pkNext)
        {
            if (!plist->m_pkNext && !plist->m_item)
                break;
            TESQuestStageItem* pstageitem = (TESQuestStageItem*)plist->m_item;
            TESQuest* pquest = (TESQuest*)pstageitem->GetOwner();
            UInt32 iquestId = pquest->GetFormID();
            UInt8 cstageIndex = 0;
            UInt8 cstageitemIndex = pstageitem->GetIndex();
            for (BSSimpleList<TESQuestStage*>* pstages = pquest->GetStageList(); pstages; pstages = pstages->m_pkNext)
            {
                if (pstages->IsEmpty())
                    break;
                TESQuestStage* pstage = pstages->m_item;
                if (pstageitem == pstage->GetStageItem(cstageitemIndex))
                {
                    cstageIndex = pstage->m_Data.ucIndex;
                    break;
                }
            }
            SaveNumericID(&iquestId, 4);
            SaveGameData(&cstageIndex, 1);
            SaveGameData(&cstageitemIndex, 1);
            icount++;
        }
        *pcount = icount;
    }
    EffectSettingCollection::SaveKnownEffects();
    TESNPC* pnpc = (TESNPC*)GetObjectReference();
    pnpc->SaveFaceGen(this);
    {
        const char* pfullname = GetFullName();
        UInt8 clength = strlen(pfullname) + 1;
        SaveGameData(&clength, 1);
        void* it = (void*)pfullname;
        SaveGameData(it, clength);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x2C)
    {
        TESClass* pclass = ((TESNPC*)GetActorBase(false))->GetClass();
        TESClass* pcustomClass = pDataHandler->GetClass(iPlayerCustomClass.uValue.u);
        UInt32 iclassID = 0;
        if (pclass)
            iclassID = pclass->GetFormID();
        SaveNumericID(&iclassID, 4);
        if (pclass && pclass == pcustomClass)
            pclass->SaveGame();
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x45)
    {
        UInt32 iclassBasedOnID = 0;
        if (pClassBasedOn)
            iclassBasedOnID = pClassBasedOn->GetFormID();
        SaveNumericID(&iclassBasedOnID, 4);
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // save version 0x7E (1.2) adds the Shivering Isles state
    if (pSaveLoadGame->GetCurrentVersion() >= 0x7E)
    {
        SaveGameData(&bInSEWorld, 1);
        SaveGameData(&fCrimeGoldSE, 4);
    }
#endif
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x251A, 0x24C6, 0x24B8), ".\\AI\\PlayerCharacter.cpp");
}

// Links the form IDs read by LoadGame to their forms.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00669D30 XB1.2.1 0x8241F7D8 PC1.2 0x006697E0 PC1.1 0x00652DF0 PC1.0 0x00653080 XB1.0 ?.
void PlayerCharacter::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    Character::InitLoadGame(aiFlags, aiOldFlags);
    UInt32 iconversationID = (UInt32)(uintptr_t)pClosesConversation;
    if (iconversationID)
        this->pClosesConversation = dynamic_cast<DialoguePackage*>(TESForm::GetFormByNumericID(iconversationID));
    UInt32 ibirthsignID = (UInt32)(uintptr_t)pBirthSign;
    if (ibirthsignID)
        pBirthSign = dynamic_cast<BirthSign*>(TESForm::GetFormByNumericID(ibirthsignID));
    UInt32 iprisonMarkerID = (UInt32)(uintptr_t)pPrisonMarker;
    if (iprisonMarkerID)
        pPrisonMarker = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(iprisonMarkerID));
    UInt32 iselectedSpellID = (UInt32)(uintptr_t)pSelectedSpell;
    pSelectedSpell = 0;
    if (iselectedSpellID)
    {
        TESForm* pform = TESForm::GetFormByNumericID(iselectedSpellID);
        MagicItemForm* pmagicItemForm = dynamic_cast<MagicItemForm*>(pform);
        MagicItemObject* pmagicItemObject = dynamic_cast<MagicItemObject*>(pform);
        if (pmagicItemForm)
            SetSelectedSpell(static_cast<MagicItem*>(pmagicItemForm));
        else if (pmagicItemObject)
            SetSelectedSpell(static_cast<MagicItem*>(pmagicItemObject));
    }
    UInt32 icurrentSpellID = (UInt32)(uintptr_t)pCurrentSpell;
    if (icurrentSpellID)
        this->pCurrentSpell = MagicItem::GetMagicItemByNumericID(icurrentSpellID);
    UInt32 idesiredTargetID = (UInt32)(uintptr_t)pDesiredTarget;
    if (idesiredTargetID)
        pDesiredTarget = MagicTarget::GetMagicTargetByNumericID(idesiredTargetID);
    UInt32 ilastRiddenHorseID = (UInt32)(uintptr_t)pLastRiddenHorse;
    if (ilastRiddenHorseID)
        this->pLastRiddenHorse = dynamic_cast<Creature*>(TESForm::GetFormByNumericID(ilastRiddenHorseID));
    UInt32 iselectedScrollID = (UInt32)(uintptr_t)pSelectedScroll;
    if (iselectedScrollID)
        SetSelectedScroll(dynamic_cast<TESObjectBOOK*>(TESForm::GetFormByNumericID(iselectedScrollID)));
    UInt32 idefaultClassID = (UInt32)(uintptr_t)pDefaultClass;
    if (idefaultClassID)
        pDefaultClass = dynamic_cast<TESClass*>(TESForm::GetFormByNumericID(idefaultClassID));
    UInt32 ipendingPoisonID = (UInt32)(uintptr_t)pPendingPoison;
    if (ipendingPoisonID)
        pPendingPoison = dynamic_cast<AlchemyItem*>(TESForm::GetFormByNumericID(ipendingPoisonID));
    if (pSaveLoadGame->GetCurrentVersion() >= 0x40)
    {
        UInt32 igrabbedObjectID = (UInt32)(uintptr_t)this->pGrabbedObject;
        if (igrabbedObjectID)
            this->pGrabbedObject = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(igrabbedObjectID));
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x42)
    {
        UInt32 iprisonContainedID = (UInt32)(uintptr_t)PlayerCharacter::pPrisonContainer;
        if (iprisonContainedID)
            PlayerCharacter::pPrisonContainer = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(iprisonContainedID));
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x63 && pPlayerCombatList)
    {
        BSSimpleList<TESObjectREFR*>* plastList = 0;
        BSSimpleList<TESObjectREFR*>* plist = pPlayerCombatList;
        while (plist && !plist->IsEmpty())
        {
            Actor* item = (Actor*)plist->m_item;
            TESObjectREFR* pref = item ? dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)item)) : 0;
            if (pref)
            {
                plist->SetItem((Actor*)pref);
                plastList = plist;
                plist = plist->m_pkNext;
            }
            else
            {
                if (!plastList)
                    plist->RemoveHead();
                else
                {
                    plastList->Remove(item);
                    plist = plastList->m_pkNext;
                }
            }
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x73)
    {
        BSSimpleList<TESObjectREFR*>* plastList = 0;
        BSSimpleList<TESObjectREFR*>* plist = &ConflictingObjects;
        while (plist && !plist->IsEmpty())
        {
            TESObjectREFR* item = plist->m_item;
            TESObjectREFR* pref = item ? dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)item)) : 0;
            if (pref)
            {
                plist->SetItem(pref);
                plastList = plist;
                plist = plist->m_pkNext;
            }
            else
            {
                if (!plastList)
                    plist->RemoveHead();
                else
                {
                    plastList->Remove(item);
                    plist = plastList->m_pkNext;
                }
            }
        }
    }
    ActiveEffect::InitLoadGameActiveEffectList(pActiveEffectList, this);
    pCurrentProcess->ClearFaceAnimationData();
    TESNPC* pnpc = (TESNPC*)GetObjectReference();
    pnpc->InitLoadFaceGen(this);
    SetAIControlledToPosition(false);
    SetAIControlledFromPosition(false);
    SetControlsDisabled(bControlsDisabled);
    if (pSaveLoadGame->GetCurrentVersion() < 0x5C)
    {
        float fmodifier = 0.0f;
        float fmult = 1.0f;
        GetDerivedAttributeValues(ActorValue::HEALTH, fmodifier, fmult);
        {
            SInt32 iAV = GetActorBase(false)->GetActorValue(ActorValue::HEALTH);
            float fnew = iAV - FloatFloor(fmult * fmodifier);
            if (fnew < 0.0f)
                fnew = 0.0f;
            GetActorBase(false)->SetActorValue(ActorValue::HEALTH, fnew);
        }
        GetDerivedAttributeValues(ActorValue::FATIGUE, fmodifier, fmult);
        {
            SInt32 iAV = GetActorBase(false)->GetActorValue(ActorValue::FATIGUE);
            float fnew = iAV - FloatFloor(fmult * fmodifier);
            if (fnew < 0.0f)
                fnew = 0.0f;
            GetActorBase(false)->SetActorValue(ActorValue::FATIGUE, fnew);
        }
        GetDerivedAttributeValues(ActorValue::ENCUMBRANCE, fmodifier, fmult);
        {
            SInt32 iAV = GetActorBase(false)->GetActorValue(ActorValue::ENCUMBRANCE);
            float fnew = iAV - FloatFloor(fmult * fmodifier);
            if (fnew < 0.0f)
                fnew = 0.0f;
            GetActorBase(false)->SetActorValue(ActorValue::ENCUMBRANCE, fnew);
        }
    }
    ComputeSkillAdvancesInChargen();
}

// GLOBAL PC1.2.1 0x00B14F58 XB1.2.1 0x82A7508C PC1.2 0x00B14F58 PC1.1 0x00AFDF8C PC1.0 0x00AE4834 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bEnableBorderRegion;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00667600 XB1.2.1 0x82413A20 PC1.2 0x006670B0 PC1.1 0x006590B0 PC1.0 0x00659310 XB1.0 ?.
void PlayerCharacter::SetParentCell(TESObjectCELL* apCell)
{
    if (apCell == GetParentCell())
        return;
    MobileObject::SetParentCell(apCell);
    if (apCell)
    {
    if (!apCell->GetInterior())
        pOccupiedRegion = 0;
    MoveHavok(0);
    pModelLoader->UpdateQueuedReferencePriorities();
    TESClimate* pclimate = apCell->GetClimate();
    if (pclimate || !apCell->GetInterior() || apCell->GetFakeExterior())
        Sky::GetInstance()->SetCurrentClimate(pclimate, false);
    TESWorldSpace* pworld = apCell->GetWorldSpace();
    bool binBorderRegion = false;
    bInBorderContainedCell = false;
    if (pBorderRegions)
    {
        this->pBorderRegions->RemoveAll();
        delete this->pBorderRegions;
        this->pBorderRegions = 0;
    }
    SInt32 iX = apCell->GetDataX();
    SInt32 iY = apCell->GetDataY();
    iY <<= 12;
    iX <<= 12;
    float fLowX = iX;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fHighX = fLowX + 4096.0f;
#else
    float fHighX = fLowX + 4096.0;
#endif
    float fLowY = iY;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fHighY = fLowY + 4096.0f;
#else
    float fHighY = fLowY + 4096.0;
#endif
    TESRegionPoint sw(fLowX, fLowY);
    TESRegionPoint nw(fLowX, fHighY);
    TESRegionPoint se(fHighX, fLowY);
    TESRegionPoint ne(fHighX, fHighY);
    CurrentRegionSoundList.RemoveAll();
    TESRegionList* regions = apCell->GetRegionList(true);
    if (regions)
    {
        for (BSSimpleList<TESRegion*>* pCurrentNode = regions; pCurrentNode; pCurrentNode = pCurrentNode->m_pkNext)
        {
            TESRegion* pCurrentRegion = pCurrentNode->m_item;
            if (!pCurrentRegion)
                break;
            TESRegionPoint testPoint(data.Location);
            if (pCurrentRegion->GetDelete() || (pCurrentRegion->GetWorldSpace() && pCurrentRegion->GetWorldSpace() != GetWorldSpace())
                || !pCurrentRegion->GetRegionPointLists() || (!pCurrentRegion->GetRegionPointLists()->m_pkNext && !pCurrentRegion->GetRegionPointLists()->m_item))
                continue;
            bool found = false;
            BSSimpleList<TESRegionPointList*>* pListNode = pCurrentRegion->GetRegionPointLists();
            do
            {
                if (!pListNode)
                    break;
                TESRegionPointList* pRPL = pListNode->m_item;
                if (!pRPL)
                    break;
                if (pRPL->IsInsideRegion(&testPoint))
                {
                    TESRegionDataSound* pRSD = (TESRegionDataSound*)pCurrentRegion->GetRegionDataList()->Find(REGION_DATA_SOUND_ID);
                    if (pRSD)
                    {
                        for (BSSimpleList<TESRegionSound*>* pRegSounds = pRSD->GetSoundList(); pRegSounds && pRegSounds->m_item; pRegSounds = pRegSounds->m_pkNext)
                            CurrentRegionSoundList.AddHead(pRegSounds->m_item);
                    }
                    if (pCurrentRegion->GetBorderRegion())
                    {
                        binBorderRegion = true;
                        if (pRPL->IsInsideRegion(&sw) && pRPL->IsInsideRegion(&nw)
                            && pRPL->IsInsideRegion(&se) && pRPL->IsInsideRegion(&ne))
                            this->bInBorderContainedCell = true;
                    }
                    if (pOccupiedRegion)
                    {
                        TESRegionData* current = pOccupiedRegion->GetRegionDataList()->Find(REGION_DATA_WEATHER_ID);
                        TESRegionData* weather = pCurrentRegion->GetRegionDataList()->Find(REGION_DATA_WEATHER_ID);
                        if (weather && (!current || (weather->GetOverride() && !current->GetOverride())
                            || (weather->GetOverride() == current->GetOverride() && weather->GetPriority() > current->GetPriority())))
                            pOccupiedRegion = pCurrentRegion;
                    }
                    else
                        pOccupiedRegion = pCurrentRegion;
                    found = true;
                }
                pListNode = pListNode->m_pkNext;
            } while (!found);
            if (pCurrentRegion->GetBorderRegion())
            {
                if (!this->pBorderRegions)
                    this->pBorderRegions = new NiTArray<TESRegion*>(1, 1);
                this->pBorderRegions->Add(pCurrentRegion);
            }
        }
    }
    if (bEnableBorderRegion.uValue.b && pworld && pworld->GetHasBorderRegion() && !tes->bRunningCellTests && !tes->CellTestRunning2() && !binBorderRegion)
    {
        TESForm* last = pLastKnownGoodLocation;
        if (last && last->GetFormType() == CELL_ID && last != apCell)
            bReturnToLastKnownGoodPosition = true;
        else if (last && last->GetFormType() == WRLD_ID && last != apCell->GetWorldSpace())
            bReturnToLastKnownGoodPosition = true;
        else
        {
            NiPoint3 loc = GetLocationOnReference();
            (loc -= LastKnownGoodPosition);
            if (loc.Length() > 2048.0f)
                this->bReturnToLastKnownGoodPosition = true;
        }
    }
    TESRegionDataMap* pMapData = pOccupiedRegion ? (TESRegionDataMap*)pOccupiedRegion->GetRegionDataList()->Find(REGION_DATA_MAP_ID) : 0;
    HUDMainMenu::HUDRegionData hrd;
    hrd.bUpdateLastRegion = true;
    hrd.pRegion = pOccupiedRegion;
    hrd.strDisplayText.Set((pMapData ? pMapData->GetMapName() : BSStringT<char>((const char*)0)).m_data, 0);
    HUDMainMenu::SetRegionText(hrd);
    ResetMapMarkerStructList();
        return;
    }
    CurrentRegionSoundList.RemoveAll();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065D550 XB1.2.1 0x824144F0 PC1.2 0x0065D000 PC1.1 0x006492B0 PC1.0 0x00649540 XB1.0 ?.
bool PlayerCharacter::IsSleepingorResting()
{
    if ((SInt32)iSleepTime > 0)
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065D660 XB1.2.1 ? PC1.2 0x0065D110 PC1.1 0x00649640 PC1.0 0x006498B0 XB1.0 ?.
void PlayerCharacter::StopVanityMode()
{
    bVanityMode = 0;
    bSnapChaseCamera = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065D820 XB1.2.1 ? PC1.2 0x0065D2D0 PC1.1 0x00649840 PC1.0 0x00649AB0 XB1.0 ?.
bool PlayerCharacter::IsGodMode()
{
    return bGodMode;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065DA50 XB1.2.1 ? PC1.2 0x0065D500 PC1.1 0x00649B40 PC1.0 0x00649DB0 XB1.0 ?.
bool PlayerCharacter::GetisInJail()
{
    return (SInt32)idaysinprison > 0 ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00665340 XB1.2.1 0x8241E350 PC1.2 0x00664DF0 PC1.1 0x00651B40 PC1.0 0x00651DD0 XB1.0 ?.
void PlayerCharacter::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    {
        LOAD_BLOCK_BEGIN(OBLIVION_SRC_LINE(0x2525, 0x24D1, 0x24C3), ".\\AI\\PlayerCharacter.cpp");
        if (pSaveLoadGame->GetCurrentVersion() < 0x3B)
        {
            LoadGameData(MagicActorValueModifiers, 0x11C);
            this->MagicActorValueModifiers[0x47] = 0.0f;
            LoadGameData(ScriptActorValueModifiers, 0x11C);
            this->ScriptActorValueModifiers[0x47] = 0.0f;
            if (pSaveLoadGame->GetCurrentVersion() >= 0x31)
            {
                LoadGameData(GameActorValueModifiers, 0x11C);
                GameActorValueModifiers[0x47] = 0.0f;
            }
        }
        else
        {
            LoadGameData(MagicActorValueModifiers, 0x120);
            LoadGameData(ScriptActorValueModifiers, 0x120);
            LoadGameData(GameActorValueModifiers, 0x120);
        }
        LoadGameData(&fHealthModifier, 4);
        LoadGameData(&fMagickaModifier, 4);
        LoadGameData(&fFatigueModifier, 4);
        LOAD_BLOCK_END_NORETURN(OBLIVION_SRC_LINE(0x253F, 0x24EB, 0x24DD), ".\\AI\\PlayerCharacter.cpp");
    }
    LoadingMenu::ChaseBarUpdate(0);
    Character::LoadGame(aiFlags, aiCurrentFlags);
    LoadingMenu::ChaseBarUpdate(0);
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0x2546, 0x24F2, 0x24E4), ".\\AI\\PlayerCharacter.cpp");
    if (aiFlags & CHANGE_REFR_ANIMATION)
        Animation::LoadAnimation(this, p1stPersonAnimation);
    LoadGameData(&b3rdPerson, 1);
    LoadGameData(&bTemp3rdPerson, 1);
    LoadGameData(&bAlwaysRun, 1);
    LoadGameData(&bAutoMove, 1);
    LoadGameData(&iSleepTime, 4);
    LoadGameData(&fsecondRunning, 4);
    LoadGameData(&fsecondSwimming, 4);
    LoadGameData(&fsecondSneaking, 4);
    LoadGameData(&bActorinSneakRange, 1);
    LoadGameData(&bGreetingPlayer, 1);
    LoadGameData(&fGreetTimer, 4);
    LoadGameData(&idaysinprison, 4);
    LoadGameData(&ihourstosleep, 4);
    LoadGameData(&bEscapedfromJail, 1);
    LoadGameData(&cMurder, 1);
    LoadGameData(&iAmountStolenSold, 4);
    LoadGameData(&bBeenAttacked, 1);
    LoadGameData(&fSitHeadingDelta, 4);
    LoadGameData(&vPlayerMapMarkerLoc, 0xC);
    LoadGameData(&fEyeHeight, 4);
    LoadGameData(&fBowTimer, 4);
    LoadGameData(&iNumberTraining, 4);
    LoadGameData(&iNumAdvance, 4);
    pSaveLoadGame->LoadGameData(&eskilladvance, 4);
    LoadGameData(&bIsSleeping, 1);
    LoadGameData(&fFOV, 4);
    LoadGameData(&bVampireFed, 1);
    LoadGameData(&bChargen, 1);
    LoadGameData(&bTelekinesisSelected, 1);
    LoadGameData(&iPCFame, 4);
    LoadGameData(&iPCInfamy, 4);
    LoadGameData(&iCrimeGoldAcum, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x1D)
        LoadGameData(&iTotalPlayingTime, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x22)
        LoadGameData(&bControlsDisabled, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x28 && pSaveLoadGame->GetCurrentVersion() < 0x2D)
    {
        pSaveLoadGame->AdvanceBuffer(1);
        LoadGameData(&LastKnownGoodPosition, 0xC);
        LoadGameData(&this->LastKnownGoodPosition, 0xC);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x35 && pSaveLoadGame->GetCurrentVersion() < 0x71)
        pSaveLoadGame->AdvanceBuffer(4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x39)
    {
        LoadGameData(pMiscStats, 0x70);
        LoadGameData(pCrimeCounts, 0x18);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x3F)
        LoadGameData(&bBeingChased, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x40)
    {
        pSaveLoadGame->LoadGameData(&eGrabType, 4);
        LoadGameData(&fGrabObjectWeight, 4);
        LoadGameData(&fGrabDistance, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x49)
    {
        LoadGameData(&iCombatPersue, 4);
        LoadGameData(&bShowQuestItemsInInventory, 1);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x4A && pSaveLoadGame->GetCurrentVersion() < 0x59)
        pSaveLoadGame->AdvanceBuffer(8);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x59 && pSaveLoadGame->GetCurrentVersion() < 0x5A)
        pSaveLoadGame->AdvanceBuffer(4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x63)
    {
        UInt8 ccount;
        LoadGameData(&ccount, 1);
        if (ccount)
        {
            if (!pchargenskilluses)
                pchargenskilluses = new float[ccount];
            LoadGameData(pchargenskilluses, ccount * 4);
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
    {
        LoadGameData(&bTemp3rdPersonSwitchBack, 1);
        LoadGameData(&bCanFastTravel, 1);
        LoadGameData(&iCharacterSeed, 4);
        LoadNumericID(&iSelectedSpellCastSoundID, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x78)
    {
        LoadGameData(&bBowZoomedIn, 1);
        LoadGameData(&fBowZoomTimer, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x7A)
        LoadGameData(&vanityModePos.y, 4);
    {
        UInt32 iconversationID;
        LoadNumericID(&iconversationID, 4);
        pClosesConversation = (DialoguePackage*)(uintptr_t)iconversationID;
        UInt32 ibirthsignID;
        LoadNumericID(&ibirthsignID, 4);
        pBirthSign = (BirthSign*)(TESForm*)(uintptr_t)ibirthsignID;
        UInt32 iprisonMarkerID;
        LoadNumericID(&iprisonMarkerID, 4);
        pPrisonMarker = (TESObjectREFR*)(uintptr_t)iprisonMarkerID;
        SetSelectedSpell(0);
        UInt32 iselectedSpellID;
        LoadNumericID(&iselectedSpellID, 4);
        pSelectedSpell = (MagicItem*)(uintptr_t)iselectedSpellID;
        UInt32 icurrentSpellID;
        LoadNumericID(&icurrentSpellID, 4);
        pCurrentSpell = (MagicItem*)(uintptr_t)icurrentSpellID;
        UInt32 idesiredTargetID;
        LoadNumericID(&idesiredTargetID, 4);
        pDesiredTarget = (MagicTarget*)(uintptr_t)idesiredTargetID;
        UInt32 ilastRiddenHorseID;
        LoadNumericID(&ilastRiddenHorseID, 4);
        pLastRiddenHorse = (Creature*)(Actor*)(uintptr_t)ilastRiddenHorseID;
        UInt32 ioccupiedRegionID;
        LoadNumericID(&ioccupiedRegionID, 4);
        pOccupiedRegion = dynamic_cast<TESRegion*>(TESForm::GetFormByNumericID(ioccupiedRegionID));
        UInt32 iselectedScrollID;
        LoadNumericID(&iselectedScrollID, 4);
        pSelectedScroll = (TESObjectBOOK*)(uintptr_t)iselectedScrollID;
        UInt32 iclassBasedOnID;
        LoadNumericID(&iclassBasedOnID, 4);
        pDefaultClass = (TESClass*)(TESForm*)(uintptr_t)iclassBasedOnID;
        UInt32 ipendingPoisonID;
        LoadNumericID(&ipendingPoisonID, 4);
        pPendingPoison = (AlchemyItem*)(uintptr_t)ipendingPoisonID;
        if (pSaveLoadGame->GetCurrentVersion() >= 0x28 && pSaveLoadGame->GetCurrentVersion() < 0x2D)
        {
            UInt32 ilastKnownGoodLocationID;
            LoadNumericID(&ilastKnownGoodLocationID, 4);
            pLastKnownGoodLocation = TESForm::GetFormByNumericID(ilastKnownGoodLocationID);
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x40)
        {
            UInt32 igrabbedObjectID;
            LoadNumericID(&igrabbedObjectID, 4);
            pGrabbedObject = (TESObjectREFR*)(TESForm*)(uintptr_t)igrabbedObjectID;
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x42)
        {
            UInt32 iprisonContainedID;
            LoadNumericID(&iprisonContainedID, 4);
            PlayerCharacter::pPrisonContainer = (TESObjectREFR*)(uintptr_t)iprisonContainedID;
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x57)
        {
            UInt32 ilastDoorActivated;
            LoadNumericID(&ilastDoorActivated, 4);
            pLastDoorActivated = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(ilastDoorActivated));
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x60)
        {
            UInt32 ispaceid;
            LoadNumericID(&ispaceid, 4);
            pPlayerMapMarkerSpace = TESForm::GetFormByNumericID(ispaceid);
            if (pPlayerMapMarkerSpace)
                CalcPlayerWorldMapMarkerDoor();
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x63)
        {
            UInt16 icount;
            LoadGameData(&icount, 2);
            if (icount)
                pPlayerCombatList = new BSSimpleList<TESObjectREFR*>;
            for (UInt32 i = 0; i < icount; i++)
            {
                UInt32 irefID;
                LoadNumericID(&irefID, 4);
                pPlayerCombatList->AddHead((Actor*)(uintptr_t)irefID);
            }
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x6C)
        {
            UInt32 ioccupiedRegionWeatherID;
            LoadNumericID(&ioccupiedRegionWeatherID, 4);
            TESWeather* poccupiedRegionWeather = dynamic_cast<TESWeather*>(TESForm::GetFormByNumericID(ioccupiedRegionWeatherID));
            if (pOccupiedRegion && poccupiedRegionWeather)
                pOccupiedRegion->SetCurrentWeather(poccupiedRegionWeather);
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x6F)
        {
            RandomDoorSpaceMap.RemoveAll();
            UInt16 icount;
            LoadGameData(&icount, 2);
            for (UInt32 i = 0; i < icount; i++)
            {
                UInt8 cindex;
                UInt32 key;
                LoadNumericID(&key, 4);
                LoadGameData(&cindex, 1);
                if (key)
                    RandomDoorSpaceMap.SetAt(key, cindex);
            }
        }
        if (pSaveLoadGame->GetCurrentVersion() >= 0x73)
        {
            UInt16 icount;
            LoadGameData(&icount, 2);
            for (UInt32 i = 0; i < icount; i++)
            {
                UInt32 iformID;
                LoadNumericID(&iformID, 4);
                ConflictingObjects.AddHead((TESObjectREFR*)(uintptr_t)iformID);
            }
        }
    }
    ActiveEffect::LoadActiveEffectList(pActiveEffectList, this);
    LoadGameData(fSkillUsage, 0x54);
    ClearAttributeSkillCounts();
    if (pSaveLoadGame->GetCurrentVersion() >= 0x58)
    {
        SInt32 ilevelUpCount = 0;
        LoadGameData(&ilevelUpCount, 4);
        if (ilevelUpCount > 0)
        {
            if (!pAttributeSkillCounts)
                pAttributeSkillCounts = new BSSimpleList<AttributeSkillCounts*>;
            for (SInt32 i = 0; i < ilevelUpCount; i++)
            {
                AttributeSkillCounts* pstageitem = new AttributeSkillCounts;
                LoadGameData(pstageitem, 8);
                if (pstageitem)
                    pAttributeSkillCounts->AddTail(pstageitem);
            }
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() < 0x58)
    {
        if (!pAttributeSkillCounts)
            pAttributeSkillCounts = new BSSimpleList<AttributeSkillCounts*>;
        AttributeSkillCounts* pstageitem = new AttributeSkillCounts;
        LoadGameData(pstageitem, 8);
        if (pstageitem)
            pAttributeSkillCounts->AddTail(pstageitem);
    }
    LoadGameData(iSpecializationCount, 3);
    LoadGameData(fSkillLevels, 0x54);
    LoadGameData(&iSkillAdvanceCount, 4);
    LoadGameData(&bReadyToLevelUp, 1);
    {
        UInt32 iquestId;
        LoadNumericID(&iquestId, 4);
        if (iquestId)
        {
            TESQuest* pquest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(iquestId));
            pActiveQuest = pquest;
            if (pquest)
                pquest->UpdateCurrentTargetList(&listQuestTargets);
        }
        else
            pActiveQuest = 0;
    }
    {
        listTopics.RemoveAll();
        UInt16 icount;
        LoadGameData(&icount, 2);
        for (SInt32 i = 0; i < icount; i++)
        {
            UInt32 itopicId;
            LoadNumericID(&itopicId, 4);
            listTopics.AddHead(dynamic_cast<TESTopic*>(TESForm::GetFormByNumericID(itopicId)));
        }
        TESTopic::SortTopics(&listTopics);
    }
    {
        listQuestLog.RemoveAll();
        UInt16 icount;
        LoadGameData(&icount, 2);
        for (SInt32 i = 0; i < icount; i++)
        {
            UInt8 cstageIndex;
            UInt8 cstageitemIndex;
            UInt32 iactivequestID;
            LoadNumericID(&iactivequestID, 4);
            LoadGameData(&cstageIndex, 1);
            LoadGameData(&cstageitemIndex, 1);
            TESQuest* pquest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(iactivequestID));
            if (pquest)
            {
                TESQuestStage* pstage = pquest->GetStage(cstageIndex);
                if (pstage)
                {
                    TESQuestStageItem* pstageitem = pstage->GetStageItem(cstageitemIndex);
                    if (pstageitem)
                        listQuestLog.AddTail(pstageitem);
                }
            }
        }
    }
    EffectSettingCollection::LoadKnownEffects();
    TESNPC* pnpc = (TESNPC*)GetObjectReference();
    pnpc->LoadFaceGen(this);
    {
        UInt8 clength;
        LoadGameData(&clength, 1);
        char pfullname[260];
        LoadGameData(pfullname, clength);
        TESNPC* base = (TESNPC*)GetObjectReference();
        base->SetFullName(pfullname);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x2C)
    {
        TESNPC* npc = (TESNPC*)GetActorBase(false);
        TESClass* pcustomClass = pDataHandler->GetClass(iPlayerCustomClass.uValue.u);
        UInt32 iclassID;
        LoadNumericID(&iclassID, 4);
        TESClass* pclass = dynamic_cast<TESClass*>(TESForm::GetFormByNumericID(iclassID));
        if (pclass)
        {
            npc->pCl = pclass;
            if (pclass == pcustomClass)
                pclass->LoadGame();
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x45)
    {
        UInt32 iclassID;
        LoadNumericID(&iclassID, 4);
        if (iclassID)
            pClassBasedOn = dynamic_cast<TESClass*>(TESForm::GetFormByNumericID(iclassID));
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (pSaveLoadGame->GetCurrentVersion() >= 0x7E)
    {
        LoadGameData(&bInSEWorld, 1);
        LoadGameData(&fCrimeGoldSE, 4);
    }
#endif
    LOAD_BLOCK_END(OBLIVION_SRC_LINE(0x2709, 0x26AE, 0x26A0), ".\\AI\\PlayerCharacter.cpp");
}

extern SettingT<GameSettingCollection> sTopicAdded;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065DF40 XB1.2.1 0x8240B7B0 PC1.2 0x0065D9F0 PC1.1 0x0064AFB0 PC1.0 0x0064B240 XB1.0 ?.
void PlayerCharacter::AddActorToPlayerCombatList(TESObjectREFR* apRef)
{
    if (!pPlayerCombatList)
        pPlayerCombatList = new BSSimpleList<TESObjectREFR*>;
    if (!pPlayerCombatList->IsInList(apRef))
        pPlayerCombatList->AddHead(apRef);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065F6A0 XB1.2.1 0x82413550 PC1.2 0x0065F150 PC1.1 0x0064C060 PC1.0 0x0064C2F0 XB1.0 ?.
void PlayerCharacter::SpellLearned(SpellItem* apSpellIn)
{
    if (apSpellIn->GetSpellType() == MagicSystem::SPELL || apSpellIn->GetSpellType() == MagicSystem::ABILITY
        || apSpellIn->GetSpellType() == MagicSystem::POWER || apSpellIn->GetSpellType() == MagicSystem::LESSER_POWER)
    {
        for (SpellItem* plist = apSpellIn; plist->m_pkNext || plist->m_item; )
        {
            EffectItem* pitem = plist->m_item;
            if (pitem)
                pitem->GetEffectSetting()->SetFlag(EffectSetting::PLAYER_KNOWS, true);
            plist = static_cast<SpellItem*>(plist->m_pkNext);
            if (!plist)
                break;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00664700 XB1.2.1 0x82413770 PC1.2 0x006641B0 PC1.1 0x00650C30 PC1.0 0x00650EC0 XB1.0 ?.
void PlayerCharacter::SetSelectedSpell(MagicItem* apSelectedSpell)
{
    MagicItem* pOld = pSelectedSpell;
    if (pOld == apSelectedSpell)
        return;
    if (pOld)
        pOld->Unload(1);
    pSelectedSpell = apSelectedSpell;
    char picon[MAX_PATH];
    if (pSelectedSpell)
        sprintf(picon, "%s\\%s", "Icons", pSelectedSpell->GetCostliestEffect((MagicSystem::Range)3, false)->GetEffectSetting()->GetTextureName());
    else if (MagicSystem::GetDefaultPlayerSpell())
        sprintf(picon, "%s\\%s", "Icons",
            MagicSystem::GetDefaultPlayerSpell()->GetCostliestEffect((MagicSystem::Range)3, false)->GetEffectSetting()->GetTextureName());
    else
        sprintf(picon, "%s\\icon_hud_default_magic.dds", "Icons");
    Interface::SetHUDMagicIcon(picon);
    if (pSelectedSpell)
        pSelectedSpell->Preload(0);
    ReviseTelekinesisSelected();
    ResetMagicCastSound();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00664850 XB1.2.1 0x824138C8 PC1.2 0x00664300 PC1.1 0x00650D80 PC1.0 0x00651010 XB1.0 ?.
void PlayerCharacter::SetSelectedScroll(TESObjectBOOK* apScroll)
{
    if (apScroll && !apScroll->GetFormEnchanting())
    {
        pSelectedScroll = 0;
        return;
    }
    if (pSelectedScroll && pSelectedScroll == apScroll)
        return;
    if (pSelectedScroll && !apScroll)
        SetSelectedSpell(0);
    pSelectedScroll = apScroll;
    if (apScroll)
        SetSelectedSpell(apScroll->GetFormEnchanting());
    else
        SetSelectedSpell(0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0066C580 XB1.2.1 0x82416B48 PC1.2 0x0066C040 PC1.1 0x00655560 PC1.0 0x006557C0 XB1.0 ?.
bool PlayerCharacter::SetFirstPerson(bool abFirst)
{
    bool bchanged = b3rdPerson == abFirst;
    this->b3rdPerson = !abFirst;
    if (b3rdPerson && IsDead(false))
        vanityModePos.y = fVanityModeWheelDeadMin.uValue.f;
    if (!bVanityMode && sp1stPerson3D)
    {
        bSnapChaseCamera = true;
        UpdateCamera(0);
        Show1stPerson(!b3rdPerson);
    }
    return bchanged;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065FD20 XB1.2.1 0x82416D60 PC1.2 0x0065F7D0 PC1.1 0x0064C540 PC1.0 0x0064C7D0 XB1.0 ?.
void PlayerCharacter::AddJailMarker(TESObjectREFR* apJailMarker)
{
    if (!apJailMarker || apJailMarker->GetObjectReference() != pJailMarker || !apJailMarker->GetTeleport())
        return;
    if (apJailMarker->GetParentCell() && apJailMarker->GetParentCell()->GetInterior() && !apJailMarker->GetParentCell()->GetFakeExterior())
        return;
    if (!JailMarkerList.IsInList(apJailMarker))
        JailMarkerList.AddHead(apJailMarker);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D670 XB1.2.1 0x82417718 PC1.2 0x0065D120 PC1.1 0x00649650 PC1.0 0x006498C0 XB1.0 ?.
void PlayerCharacter::SetEscaped(bool abflag)
{
    if (!abflag && !pSaveLoadGame->GetLoading())
    {
        g_processManager.MoveActorsToJailMarker(0, (TESObjectREFR*)pPrisonMarker, true);
        idaysinprison = 0;
        PlayerCharacter::pPrisonContainer = 0;
        pPrisonMarker = 0;
    }
    bEscapedfromJail = abflag;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0066C6A0 XB1.2.1 0x82285AD8 PC1.2 0x0066C160 PC1.1 0x00659FC0 PC1.0 0x0065A210 XB1.0 ?.
void PlayerCharacter::AddTopics(BSSimpleList<TESTopic*>* apAddTopicList)
{
    if (!apAddTopicList)
        return;
    bool bNeedsResort = false;
    for (BSSimpleList<TESTopic*>* pList = apAddTopicList; pList; pList = pList->m_pkNext)
    {
        if (!pList->m_item)
            break;
        if (AddTopic(pList->m_item, false, true))
            bNeedsResort = true;
    }
    if (bNeedsResort)
        TESTopic::SortTopics(&listTopics);
}

// Adds a topic the player knows, telling the player when asked.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00669690 XB1.2.1 0x82419538 PC1.2 0x00669140 PC1.1 0x00655F80 PC1.0 0x006561E0 XB1.0 ?.
bool PlayerCharacter::AddTopic(TESTopic* apNewTopic, bool abResort, bool abDisplayMessage)
{
    TESTopic* pTopic = (TESTopic*)apNewTopic;
    if (!pTopic)
        return false;
    BSSimpleList<TESTopic*>* pList = &listTopics;
    while (pList && pList->GetItem())
    {
        if (pList->m_item == pTopic)
            return false;
        pList = pList->m_pkNext;
    }
    listTopics.AddHead(pTopic);
    if (abDisplayMessage && Interface::GetTopMenuID() != 0x3F1)
    {
        BSStringT<char> kText;
        kText.SPrintF("%s: %s", sTopicAdded.uValue.str, pTopic->GetFullName());
        Interface::ShowText(kText.m_data, 0, 1, 10.0f);
    }
    if (abResort)
        TESTopic::SortTopics(&listTopics);
    return true;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00663340 XB1.2.1 0x82423DB8 PC1.2 0x00662DF0 PC1.1 0x0064A840 PC1.0 0x0064AAB0 XB1.0 ?.
void PlayerCharacter::RestoreInitialState(UInt32 aiFlags)
{
    if (appMain->GameReload())
        return;
    if (!pInitialStateBuffer)
    {
        Warning(" PlayerCharacter::RestoreInitialState(): Attempting to restore player's initial state, but the initial state buffer is empty");
        return;
    }
    pSaveLoadGame->ResetCurrentVersion();
    pSaveLoadGame->m_cCurrentVersion = pSaveLoadGame->m_cMinorVersion;
    bShowDeathMessage = 0;
    bool brestoreLoadingState = pSaveLoadGame->GetLoading();
    pSaveLoadGame->SetLoading(true);
    RevertStateInfo* prevertStateInfo = pSaveLoadGame->GetRevertStateInfo(this);
    pSaveLoadGame->m_iRevertState = TESSaveLoadGame::REVERT_BEFORE;
    Revert(aiFlags & TESSaveLoadGame::REVERT_BEFORE);
    pSaveLoadGame->SetBufferPointer((UInt8*)pInitialStateBuffer);
    UInt32 iflags;
    LoadGameData(&iflags, 4);
    pSaveLoadGame->SetUseNumericIDArray(0);
    LoadGame(iflags, aiFlags);
    pSaveLoadGame->SetBufferPointer(0);
    pSaveLoadGame->m_iRevertState = 0x60000000;
    Revert(aiFlags & 0x60000000);
    pSaveLoadGame->ProcessRevertStateInfo(this, prevertStateInfo);
    InitLoadGame(iflags, aiFlags);
    FinishInitLoadGame(iflags, aiFlags);
    pSaveLoadGame->LoadQueuedData(0);
    pSaveLoadGame->SetUseNumericIDArray(1);
    ForceChange(iflags);
    Interface::UpdateActorValue(ActorValue::VALUE_NONE);
    Interface::UpdateActorValue(ActorValue::FATIGUE);
    Interface::UpdateActorValue(ActorValue::HEALTH);
    Interface::UpdateActorValue(ActorValue::MAGICKA);
    pSaveLoadGame->SetLoading(brestoreLoadingState);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00663980 XB1.2.1 0x82424988 PC1.2 0x00663430 PC1.1 0x0064FF70 PC1.0 0x00650200 XB1.0 ?.
void PlayerCharacter::ClearAttributeSkillCounts()
{
    if (pAttributeSkillCounts)
    {
        while (pAttributeSkillCounts && (!pAttributeSkillCounts->IsEmpty()))
        {
            delete pAttributeSkillCounts->m_item;
            pAttributeSkillCounts->RemoveHead();
        }
        delete pAttributeSkillCounts;
        pAttributeSkillCounts = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00663A60 XB1.2.1 0x82424B10 PC1.2 0x00663510 PC1.1 0x00650050 PC1.0 0x006502E0 XB1.0 ?.
bool PlayerCharacter::IsPlayerFollower(Actor* apActor)
{
    ExtraFollower* pfollower = pPlayer->GetExtra()->GetFollowerExtra();
    if (pfollower)
    {
        for (BSSimpleList<Actor*>* plist = pfollower->pActorlist; plist && plist->GetItem(); plist = plist->m_pkNext)
        {
            Actor* actor = plist->GetItem();
            if (actor == apActor)
                return true;
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00663F00 XB1.2.1 ? PC1.2 0x006639B0 PC1.1 0x006502B0 PC1.0 0x00650540 XB1.0 ?.
void PlayerCharacter::HaveFollowersRecheckPackages()
{
    ExtraFollower* pfollower = pPlayer->GetExtra()->GetFollowerExtra();
    if (!pfollower)
        return;
    BSSimpleList<Actor*>* plist = pfollower->pActorlist;
    while (plist)
    {
        Actor* pact = plist->m_item;
        if (!pact)
            break;
        BSSimpleList<Actor*>* pnext = plist->m_pkNext;
        BaseProcess* pCurrentProcess = pact->GetCurrentAIProcess();
        if (pCurrentProcess)
        {
            pCurrentProcess->CheckforNewPackage(pact, 1);
            if (pnext != plist->m_pkNext)
            {
                plist = pfollower->pActorlist;
                continue;
            }
        }
        plist = pnext;
    }
}

// Detaches a sound from its node.

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065E800 XB1.2.1 0x82411188 PC1.2 0x0065E2B0 PC1.1 0x0064B630 PC1.0 0x0064B8C0 XB1.0 ?.
void PlayerCharacter::ClearMapMarkerStructList()
{
    BSSimpleList<MAP_MARKER_STRUCT*>* plist = &MapMarkerList;
    while (plist)
    {
        delete plist->m_item;
        plist = plist->m_pkNext;
    }
    MapMarkerList.RemoveAll();
    pMapWorld = 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065E860 XB1.2.1 0x82411218 PC1.2 0x0065E310 PC1.1 0x0064B670 PC1.0 0x0064B900 XB1.0 ?.
void PlayerCharacter::ResetMapMarkerStructList()
{
    TESWorldSpace* pworld = GetWorldSpace();
    if (pMapWorld == pworld)
        return;
    ClearMapMarkerStructList();
    if (pworld)
    {
        BSSimpleList<TESObjectREFR*>* plist = pworld->BuildMapMarkerList();
        BSSimpleList<TESObjectREFR*>* pmapmarkerlist = plist;
        while (pmapmarkerlist)
        {
            TESObjectREFR* pref = pmapmarkerlist->m_item;
            if (pref)
            {
                MAP_MARKER_STRUCT* pdata = (MAP_MARKER_STRUCT*)FormHeap_Allocate(sizeof(MAP_MARKER_STRUCT));
                pdata->pData = pref->GetMapMarkerData();
                pdata->pRef = pref;
                if (pdata->pData)
                    MapMarkerList.AddHead(pdata);
                else
                    delete pdata;
            }
            pmapmarkerlist = pmapmarkerlist->m_pkNext;
        }
        plist->RemoveAll();
        delete plist;
    }
    this->pMapWorld = pworld;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D270 XB1.2.1 0x82416638 PC1.2 0x0065CD20 PC1.1 0x00649040 PC1.0 0x006492D0 XB1.0 ?.
float PlayerCharacter::GetModifier(PlayerCharacter::ModifierGroup eGroup, ActorValue::Index aiWhich)
{
    float result = 0.0f;
    switch (eGroup)
    {
    case 0:
        result = MagicActorValueModifiers[aiWhich];
        break;
    case 1:
        result = ScriptActorValueModifiers[aiWhich];
        break;
    case 2:
        switch (aiWhich)
        {
        case ActorValue::HEALTH:
            result = fHealthModifier;
            break;
        case ActorValue::MAGICKA:
            result = fMagickaModifier;
            break;
        case ActorValue::FATIGUE:
            result = fFatigueModifier;
            break;
        default:
            result = GameActorValueModifiers[aiWhich];
            break;
        }
        break;
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00663520 XB1.2.1 0x824241C8 PC1.2 0x00662FD0 PC1.1 0x0064A9D0 PC1.0 0x0064AC40 XB1.0 ?.
void PlayerCharacter::PlayMagicCastSound(UInt32 aiSoundID)
{
    if (pSelectedSpellCastSound && pSelectedSpellCastSound->IsPlaying())
        this->pSelectedSpellCastSound->Stop();
    if (this->pSelectedSpellCastSound && aiSoundID == iSelectedSpellCastSoundID && this->pSelectedSpellCastSound->IsValid())
    {
        AudioManager* soundManager = appMain->GetAudioManager();
        if (soundManager)
            soundManager->RegisterMovingSound(this->pSelectedSpellCastSound->GetID(), this);
        this->pSelectedSpellCastSound->Play(false);
        return;
    }
    TESGameSoundHandle* sound = this->pSelectedSpellCastSound;
    if (sound)
    {
        delete sound;
        this->pSelectedSpellCastSound = 0;
        this->iSelectedSpellCastSoundID = 0;
    }
    this->iSelectedSpellCastSoundID = aiSoundID;
    this->pSelectedSpellCastSound = PlaySoundA(aiSoundID, 0, 2, 1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006635E0 XB1.2.1 0x82424248 PC1.2 0x00663090 PC1.1 0x0064AA90 PC1.0 0x0064AD00 XB1.0 ?.
void PlayerCharacter::PlayMagicFailureSound(MagicSystem::School aeSchool)
{
    if (pMagicFailureSounds[aeSchool])
    {
        this->pMagicFailureSounds[aeSchool]->Stop();
        NiPoint3 loc = GetLocationOnReference();
        this->pMagicFailureSounds[aeSchool]->SetPosition(loc.x, loc.y, loc.z);
        AudioManager* paudio = appMain->GetAudioManager();
        if (paudio)
            paudio->RegisterMovingSound(this->pMagicFailureSounds[aeSchool]->GetID(), this);
        this->pMagicFailureSounds[aeSchool]->Play(false);
        return;
    }
    TESSound* psound = MagicSystem::GetMagicFailureSound(aeSchool);
    if (psound)
    {
        this->pMagicFailureSounds[aeSchool] = PlaySoundA(psound->GetFormID(), 0, 2, 1);
    }
}

// Skill use multiplier for a skill level.
// GLOBAL PC1.2.1 0x00B37670 XB1.2.1 ? PC1.2 0x00B37670 PC1.1 0x00AF6E08 PC1.0 0x00ADE070 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSkillUseSpecMult;

// GLOBAL PC1.2.1 0x00B37678 XB1.2.1 ? PC1.2 0x00B37678 PC1.1 0x00AF67C0 PC1.0 0x00ADD978 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSkillUseMajorMult;

// GLOBAL PC1.2.1 0x00B37680 XB1.2.1 ? PC1.2 0x00B37680 PC1.1 0x00AF6864 PC1.0 0x00ADD890 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSkillUseMinorMult;

// GLOBAL PC1.2.1 0x00B37D98 XB1.2.1 ? PC1.2 0x00B37D98 PC1.1 0x00AF68EC PC1.0 0x00ADD900 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSkillUseFactor;

// GLOBAL PC1.2.1 0x00B37D90 XB1.2.1 ? PC1.2 0x00B37D90 PC1.1 0x00AF6E98 PC1.0 0x00ADDFF0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSkillUseExp;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00663C50 XB1.2.1 0x82424E98 PC1.2 0x00663700 PC1.1 0x0064AC10 PC1.0 0x0064AE80 XB1.0 ?.
void PlayerCharacter::CalculateSkillAdvancementUses(ActorValue::Index aiWhich)
{
    if (!ActorValue::IsSkill(aiWhich))
        return;
    SInt32 iindex = ActorValue::ToArrayIndex(ActorValue::SKILL, aiWhich);
    TESSkill* pskill = pDataHandler->GetSkill(iindex);
    if (!pskill)
        return;
    SInt32 iskillLevel = GetBaseActorValue((ActorValue::Index)pskill->GetIndex());
    bool bisSpecialization = false;
    bool bisMajorSkill = false;
    if (GetClass()->GetFormID() != iClassCharactergenClass.uValue.u)
    {
        UInt32 i = pskill->GetSpecialization();
        bisSpecialization = GetClass()->GetSpecialization() == i;
        bisMajorSkill = GetClass()->IsMajorSkill((ActorValue::Index)pskill->GetIndex());
    }
    float fresult = GamePlayFormulas::GetSkillAdvancementUses(iskillLevel, bisSpecialization, bisMajorSkill);
    if (fresult == 0.0f)
        fresult = 1.0f;
    fSkillAdvancementUses[iindex] = fresult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065DEF0 XB1.2.1 0x8240B738 PC1.2 0x0065D9A0 PC1.1 0x0064AF60 PC1.0 0x0064B1F0 XB1.0 ?.
void PlayerCharacter::RemoveActorFromPlayercombatList(TESObjectREFR* apRef)
{
    if (!pPlayerCombatList)
        return;
    pPlayerCombatList->Remove(apRef);
    if (!pPlayerCombatList->GetItem())
    {
        pPlayerCombatList->RemoveAll();
        delete pPlayerCombatList;
        pPlayerCombatList = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065E5E0 XB1.2.1 0x8240C3C0 PC1.2 0x0065E090 PC1.1 0x006488C0 PC1.0 0x00648B50 XB1.0 ?.
TESObjectCELL* PlayerCharacter::GetWaterCell(float afCheckRadius)
{
    bool bLimited = false;
    if (afCheckRadius > 2048.0f)
    {
        afCheckRadius = 2048.0f;
        bLimited = true;
    }
    TESObjectCELL* pretcell = GetParentCell();
    if (!pretcell || (!pretcell->GetInterior() && !pretcell->HasWater() && tes->GetWorldSpace()))
    {
        NiPoint3 playerloc = data.Location;
        SInt32 icellx = FastFloatToInt(playerloc.x) >> 12;
        SInt32 icelly = FastFloatToInt(playerloc.y) >> 12;
        NiPoint2 cellmin((float)(icellx << 12), (float)(icelly << 12));
        NiPoint2 cellmax((float)(icellx << 12) + 4096.0f, (float)(icelly << 12) + 4096.0f);
        SInt32 ixshift = 0;
        if (playerloc.x - afCheckRadius <= cellmin.x)
            ixshift = -1;
        else if (playerloc.x + afCheckRadius >= cellmax.x)
            ixshift = 1;
        if (ixshift)
            pretcell = tes->GetGridCellCell(icellx + ixshift, icelly);
        if (!pretcell || !pretcell->HasWater())
        {
            SInt32 iyshift = 0;
            if (playerloc.y - afCheckRadius <= cellmin.y)
                iyshift = -1;
            else if (playerloc.y + afCheckRadius >= cellmax.y)
                iyshift = 1;
            if (iyshift)
                pretcell = tes->GetGridCellCell(icellx, icelly + iyshift);
            if ((!pretcell || !pretcell->HasWater()) && ixshift && iyshift)
            {
                pretcell = tes->GetGridCellCell(icellx + ixshift, icelly + iyshift);
                if ((!pretcell || !pretcell->HasWater()) && bLimited)
                {
                    GridCell* pgridcell = tes->FindFirstGridCellWithWater();
                    if (pgridcell)
                        pretcell = pgridcell->pCell;
                }
            }
        }
    }
    if (pretcell && !pretcell->HasWater())
        return 0;
    return pretcell;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0066F370 XB1.2.1 0x8240D158 PC1.2 0x0066EE30 PC1.1 0x006585E0 PC1.0 0x00658840 XB1.0 ?.
void PlayerCharacter::PositionPlayerExterior(NiPoint3 aPos, NiPoint3 aAngle, TESWorldSpace* aWorld, bool abResetWeather)
{
    if (!aWorld)
        return;
    if (pExteriorCellLoader)
        pExteriorCellLoader->CancelAllCellLoads();
    if (pDistantLODLoader)
        pDistantLODLoader->CancelAllCellLoads();
    SInt32 icellx = FastFloatToInt(aPos.x) >> 12;
    SInt32 icelly = FastFloatToInt(aPos.y) >> 12;
    TESObjectCELL* ptelcell = aWorld->GetCellFromCellCoord(icellx, icelly);
    if (!ptelcell)
    {
        ptelcell = aWorld->LoadCell(icellx, icelly);
        if (!ptelcell)
            return;
    }
    pPlayer->PositionPlayer(aPos, aAngle, ptelcell, abResetWeather);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00660110 XB1.2.1 ? PC1.2 0x0065FBC0 PC1.1 0x0064CA10 PC1.0 0x0064CCA0 XB1.0 ?.
NiAVObject* PlayerCharacter::Get3D(bool abFirstPerson)
{
    if (abFirstPerson)
        return sp1stPerson3D;
    return Character::Get3D();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D750 XB1.2.1 ? PC1.2 0x0065D200 PC1.1 0x00649730 PC1.0 0x006499A0 XB1.0 ?.
Animation* PlayerCharacter::GetAnimation(bool abFirstPerson)
{
    if (abFirstPerson)
        return p1stPersonAnimation;
    return TESObjectREFR::GetAnimation();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006600D0 XB1.2.1 ? PC1.2 0x0065FB80 PC1.1 0x00649770 PC1.0 0x006499E0 XB1.0 ?.
BipedAnim* PlayerCharacter::GetBiped(bool abFirstPerson)
{
    if (abFirstPerson)
        return p1stPersonBipedAnim;
    return pBiped;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065D260 XB1.2.1 ? PC1.2 0x0065CD10 PC1.1 0x00648AC0 PC1.0 0x00648D50 XB1.0 ?.
BSSimpleList<MAP_MARKER_STRUCT*>* PlayerCharacter::GetMapMarkerStructList()
{
    return &MapMarkerList;
}

// Drops actors that no longer qualify from the head of a list; true if any are left.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006605A0 XB1.2.1 0x8241A698 PC1.2 0x00660050 PC1.1 0x0064D210 PC1.0 0x0064D4A0 XB1.0 ?.
bool PlayerCharacter::IsPlayerCharacterInCombat(bool abIgnoreFleeing)
{
    bool result = false;
    BSSimpleList<TESObjectREFR*>* pList = pPlayerCombatList;
    if (pList && pList->GetItem())
    {
        Actor* actor = (Actor*)pList->m_item;
        if (actor->IsActor())
        {
            do
            {
                if (actor->IsInCombat(false))
                    break;
                if (actor->IsFleeing(false) && !(actor->GetDistanceFromReference(pPlayer) > 1500.0f))
                {
                    if (!abIgnoreFleeing)
                        break;
                    if (!actor->IsFleeing(false))
                        break;
                }
                pPlayerCombatList->RemoveHead();
                actor = (Actor*)pPlayerCombatList->m_item;
            } while (actor && actor->IsActor());
        }
        if (!pPlayerCombatList->IsEmpty())
            result = true;
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00660710 XB1.2.1 ? PC1.2 0x006601C0 PC1.1 0x00649AF0 PC1.0 0x00649D60 XB1.0 ?.
void PlayerCharacter::SetInfamy(SInt32 aiVal)
{
    if (aiVal > 0)
        iCrimeGoldAcum += aiVal;
    float total = (float)iCrimeGoldAcum;
    if (total >= fInfamyBountyMod.uValue.f)
    {
        iCrimeGoldAcum = (SInt32)(total - fInfamyBountyMod.uValue.f);
        iPCInfamy += 1;
    }
}

// Adds skill experience.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00668B30 XB1.2.1 0x824166B8 PC1.2 0x006685E0 PC1.1 0x006516B0 PC1.0 0x00651930 XB1.0 ?.
void PlayerCharacter::UseSkill(ActorValue::Index aiWhichSkill, float afUsage, TESSkill* apSkill, bool abDontIncrementChargenSkillUses)
{
    if (GetBaseActorValue((ActorValue::Index)aiWhichSkill) >= 100)
        return;
    if (!apSkill)
        apSkill = pDataHandler->GetSkill(ActorValue::ToArrayIndex(ActorValue::SKILL, aiWhichSkill));
    if (apSkill)
    {
        float exp = 0.0f;
        if (ActorValue::IsSkill(aiWhichSkill))
            exp = fSkillUsage[ActorValue::ToArrayIndex(ActorValue::SKILL, aiWhichSkill)];
        exp += afUsage;
        SetSkillUsage(aiWhichSkill, exp);
        if (exp > GetSkillAdvancementUses(apSkill))
            AdvanceSkill(apSkill, 0, !abDontIncrementChargenSkillUses);
        if (bChargen && !abDontIncrementChargenSkillUses)
        {
            float& fUses = pchargenskilluses[ActorValue::ToArrayIndex(ActorValue::SKILL, aiWhichSkill)];
            fUses += afUsage;
        }
    }
    Interface::UpdateActorValue((ActorValue::Index)aiWhichSkill);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00663E80 XB1.2.1 0x82425168 PC1.2 0x00663930 PC1.1 0x0064AE40 PC1.0 0x0064B0B0 XB1.0 ?.
void PlayerCharacter::ShowInsufficientChargeMessage()
{
    if (!bInsufficientChargeMessageShown)
    {
        this->bInsufficientChargeMessageShown = 1;
        Interface::ShowText(sNoCharge.uValue.str, 0, 1, -1.0f);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065DD20 XB1.2.1 ? PC1.2 0x0065D7D0 PC1.1 0x0064AE70 PC1.0 0x0064B0E0 XB1.0 ?.
void PlayerCharacter::ResetInsufficientChargeMessage()
{
    bInsufficientChargeMessageShown = 0;
}

// GLOBAL PC1.2.1 0x00B37DB8 XB1.2.1 0x82A72D84 PC1.2 0x00B37DB8 PC1.1 0x00AF7400 PC1.0 0x00ADE338 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00662DA0 XB1.2.1 0x824216C0 PC1.2 0x00662850 PC1.1 0x0064F3B0 PC1.0 0x0064F640 XB1.0 ?.
void PlayerCharacter::ReviseTelekinesisSelected()
{
    SInt32 ispellMagnitude = 0;
    SInt32 istaffMagnitude = 0;
    MagicItem* pspell = pSelectedSpell ? pSelectedSpell : MagicSystem::GetDefaultPlayerSpell();
    for (EffectItemList* plist = pspell; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        if (plist->IsEmpty())
            break;
        if (plist->m_item->GetEffectSetting()->GetEffectID() == 'ELET')
            ispellMagnitude += plist->m_item->GetMagnitude();
    }
    if (pCurrentProcess->IsCurrentWeaponStaff())
    {
        ItemChange* pstaffItem = this->pCurrentProcess->GetCurrentWeapon(1);
        TESEnchantableForm* penchantable = 0;
        EnchantmentItem* penchantment =
            pstaffItem && (penchantable = dynamic_cast<TESObjectWEAP*>(static_cast<TESBoundObject*>(pstaffItem->GetContainerObject())))
                ? penchantable->GetFormEnchanting() : 0;
        if (penchantment)
        {
            for (EffectItemList* plist = penchantment; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
            {
                if (plist->IsEmpty())
                    break;
                if (plist->m_item->GetEffectSetting()->GetEffectID() == 'ELET')
                    istaffMagnitude += plist->m_item->GetMagnitude();
            }
        }
    }
    SInt32 imagnitude = NiMax(ispellMagnitude, istaffMagnitude);
    bTelekinesisSelected = imagnitude > 0;
    SetActorValue(ActorValue::TELEKINESIS, (SInt32)((float)imagnitude * fMagicUnitsPerFoot.uValue.f));
}

extern SettingT<INISettingCollection> iConsoleFont;
extern SettingT<INISettingCollection> iConsoleVisibleLines;
extern SettingT<INISettingCollection> iConsoleHistorySize;

// GLOBAL PC1.2.1 0x00B37618 XB1.2.1 ? PC1.2 0x00B37618 PC1.1 0x00AF6CF0 PC1.0 0x00ADDE38 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iLevelUpSkillCount;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065D4A0 XB1.2.1 ? PC1.2 0x0065CF50 PC1.1 0x00649210 PC1.0 0x006494A0 XB1.0 ?.
MagicItem* PlayerCharacter::GetSelectedSpell()
{
    if (pSelectedSpell)
        return pSelectedSpell;
    return MagicSystem::GetDefaultPlayerSpell();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065D610 XB1.2.1 ? PC1.2 0x0065D0C0 PC1.1 0x00649580 PC1.0 0x006497F0 XB1.0 ?.
void PlayerCharacter::ResetSpecializationUses()
{
    for (UInt32 i = 0; i < 3; i++)
        iSpecializationCount[i] = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065FD00 XB1.2.1 ? PC1.2 0x0065F7B0 PC1.1 0x006495F0 PC1.0 0x00649860 XB1.0 ?.
float PlayerCharacter::GetLevelProgression()
{
    return (float)iSkillAdvanceCount / iLevelUpSkillCount.uValue.i;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D770 XB1.2.1 ? PC1.2 0x0065D220 PC1.1 0x00649790 PC1.0 0x00649A00 XB1.0 ?.
bool PlayerCharacter::Is1stPersonBiped(BipedAnim* apBiped)
{
    if (p1stPersonBipedAnim && p1stPersonBipedAnim == apBiped)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D810 XB1.2.1 ? PC1.2 0x0065D2C0 PC1.1 0x00649830 PC1.0 0x00649AA0 XB1.0 ?.
void PlayerCharacter::SetGodMode(bool abGodMode)
{
    bGodMode = abGodMode;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065DAC0 XB1.2.1 ? PC1.2 0x0065D570 PC1.1 0x00649BD0 PC1.0 0x00649E40 XB1.0 ?.
bool PlayerCharacter::IsAMurderer()
{
    return (bool)cMurder;
}

// GLOBAL PC1.2.1 0x00B37D28 XB1.2.1 0x82A72CF4 PC1.2 0x00B37D28 PC1.1 0x00AF6FD8 PC1.0 0x00ADDB80 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPlayerDropDistance;

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0066DFD0 XB1.2.1 0x82423258 PC1.2 0x0066DA90 PC1.1 0x0065AF60 PC1.0 0x0065B1B0 XB1.0 ?.
bool PlayerCharacter::UpdateDropSpring(float afTimeDelta)
{
    if (eGrabType == PlayerCharacter::GRAB_INVENTORY_DROP)
    {
        Controls* input = appMain->GetControls();
        if (!spGrabSpring)
        {
            CreateMouseSpring((TESObjectREFR*)pGrabbedObject, PlayerCharacter::GRAB_INVENTORY_DROP, GetScale() * fPlayerDropDistance.uValue.f);
        }
        if (spGrabSpring)
        {
            if (!input->GetUserAction((USERACTIONS)UACTN_USE, (TOGGLE_FLAGS)TF_RELEASED) && (input->GetUserAction(UACTN_USE, TF_PRESSED) || input->GetUserAction(UACTN_USE, TF_NORMAL)))
                PlayerCharacter::UpdateMouseSpring(afTimeDelta);
            else
                DestroyMouseSpring();
        }
    }
    return this->eGrabType == PlayerCharacter::GRAB_INVENTORY_DROP;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065D140 XB1.2.1 ? PC1.2 0x0065CBF0 PC1.1 0x006487A0 PC1.0 0x00648A30 XB1.0 ?.
UInt32 PlayerCharacter::GetUnderAIControl()
{
    if (bAiControlledFromPos || bAiControlledToPos)
        return 1;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065FA90 XB1.2.1 0x82414CD8 PC1.2 0x0065F540 PC1.1 0x006494C0 PC1.0 0x00649730 XB1.0 ?.
float PlayerCharacter::GetSkillUsage(ActorValue::Index aiWhichSkill)
{
    float usage = 0.0f;
    if (ActorValue::IsSkill(aiWhichSkill))
        usage = fSkillUsage[ActorValue::ToArrayIndex(ActorValue::SKILL, aiWhichSkill)];
    return usage;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82414D38 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float PlayerCharacter::GetSkillAdvancementUses(ActorValue::Index aiWhichSkill)
{
    float uses = 1.0f;
    if (ActorValue::IsSkill(aiWhichSkill))
        uses = fSkillAdvancementUses[ActorValue::ToArrayIndex(ActorValue::SKILL, aiWhichSkill)];
    return uses;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D5F0 XB1.2.1 ? PC1.2 0x0065D0A0 PC1.1 0x00649560 PC1.0 0x006497D0 XB1.0 ?.
void PlayerCharacter::AdvanceSpecializationUses(SInt32 aiSpecial)
{
    if (aiSpecial >= 0 && aiSpecial < 3)
        iSpecializationCount[aiSpecial]++;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065FCA0 XB1.2.1 ? PC1.2 0x0065F750 PC1.1 0x00649590 PC1.0 0x00649800 XB1.0 ?.
float PlayerCharacter::GetSkillProgression(ActorValue::Index aiWhichSkill)
{
    if (ActorValue::IsSkill(aiWhichSkill))
        return GetSkillUsage(aiWhichSkill) / GetSkillAdvancementUses(aiWhichSkill);
    return 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065D830 XB1.2.1 0x82419D48 PC1.2 0x0065D2E0 PC1.1 0x00649850 PC1.0 0x00649AC0 XB1.0 ?.
BSSimpleList<TESQuestTarget*>* PlayerCharacter::GetCurrentTargetList()
{
    if (!pActiveQuest)
        return 0;
    if (bForceQuestTargetUpdate || !pActiveQuest->ValidateTargetList(&listQuestTargets))
    {
        pActiveQuest->UpdateCurrentTargetList(&listQuestTargets);
        this->bForceQuestTargetUpdate = 0;
    }
    return &listQuestTargets;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006626E0 XB1.2.1 ? PC1.2 0x00662190 PC1.1 0x0064F0C0 PC1.0 0x0064F350 XB1.0 ?.
void PlayerCharacter::SetRaceSpells()
{
    for (BSSimpleList<SpellItem*>* plist = GetRace()->GetSpellList(); plist && plist->m_item; plist = plist->m_pkNext)
        AddSpell(plist->m_item);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00662710 XB1.2.1 ? PC1.2 0x006621C0 PC1.1 0x0064F0F0 PC1.0 0x0064F380 XB1.0 ?.
void PlayerCharacter::RemoveRaceSpells()
{
    if (GetRace())
    {
        for (BSSimpleList<SpellItem*>* plist = GetRace()->GetSpellList(); plist && plist->m_item; plist = plist->m_pkNext)
            RemoveSpell(plist->m_item);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066E090 XB1.2.1 ? PC1.2 0x0066DB50 PC1.1 0x00657730 PC1.0 0x00657990 XB1.0 ?.
void PlayerCharacter::CreateDropSpring(TESObjectREFR* apDroppedRef)
{
    if (!eGrabType)
        CreateMouseSpring(apDroppedRef, PlayerCharacter::GRAB_INVENTORY_DROP, GetScale() * fPlayerDropDistance.uValue.f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00663EB0 XB1.2.1 ? PC1.2 0x00663960 PC1.1 0x00650260 PC1.0 0x006504F0 XB1.0 ?.
UInt8 PlayerCharacter::GetLastSpaceForDoor(TESObjectDOOR* apDoor)
{
    UInt8 cindex = 0xFF;
    if (apDoor)
        RandomDoorSpaceMap.GetAt(apDoor->GetFormID(), cindex);
    return cindex;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065FA40 XB1.2.1 0x82414C68 PC1.2 0x0065F4F0 PC1.1 0x00649470 PC1.0 0x00649700 XB1.0 ?.
void PlayerCharacter::SetSkillUsage(ActorValue::Index aiWhichSkill, float afValue)
{
#if OBLIVION_VERSION >= OBLIVION_1_1_425  // 1.0 stores negative usage as given
    if (afValue < 0.0f)
        afValue = 0.0f;
#endif
    if (ActorValue::IsSkill(aiWhichSkill))
        fSkillUsage[ActorValue::ToArrayIndex(ActorValue::SKILL, aiWhichSkill)] = afValue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065FAD0 XB1.2.1 0x82414D98 PC1.2 0x0065F580 PC1.1 0x00649500 PC1.0 0x00649770 XB1.0 ?.
float PlayerCharacter::GetSkillAdvancementUses(TESSkill* apSkill)
{
    float result = 1.0f;
    if (apSkill && GetClass())
    {
        ActorValue::Index actorValue = apSkill->GetIndex();
        float value = 1.0f;
        if (ActorValue::IsSkill(actorValue))
            value = fSkillAdvancementUses[ActorValue::ToArrayIndex(ActorValue::SKILL, actorValue)];
        result = value;
    }
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0066C600 XB1.2.1 ? PC1.2 0x0066C0C0 PC1.1 0x006555E0 PC1.0 0x00655840 XB1.0 ?.
bool PlayerCharacter::ForceTemp3rdPerson()
{
    bTemp3rdPerson = true;
    if (vanityModePos.y < fVanityModeForceDefault.uValue.f)
        vanityModePos.y = fVanityModeForceDefault.uValue.f;
    if (b3rdPerson)
        return false;
    bTemp3rdPersonSwitchBack = true;
    return SetFirstPerson(false);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065D880 XB1.2.1 0x82419EE8 PC1.2 0x0065D330 PC1.1 0x006498A0 PC1.0 0x00649B10 XB1.0 ?.
bool PlayerCharacter::BuildPathToReference(PathLow* apPathSystem, TESObjectREFR* apTargetRef)
{
    bool bretval = false;
    if (apPathSystem && apTargetRef)
    {
        apPathSystem->ClearLowPathTargets();
        bretval = apPathSystem->BuildLowPathForActor(this, apTargetRef->GetLocationOnReference(), apTargetRef->GetParentCell(), apTargetRef->GetWorldSpace());
    }
    return bretval;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065D8D0 XB1.2.1 0x82419F60 PC1.2 0x0065D380 PC1.1 0x006498F0 PC1.0 0x00649B60 XB1.0 ?.
TESObjectREFR* PlayerCharacter::GetTrackingReference(TESQuestTarget* apTarget)
{
    TESObjectREFR* pretref = 0;
    if (apTarget && apTarget->GetReference(true))
    {
        bool boldlock = AStarWorld::GetIgnoringLocks();
        AStarWorld::SetIgnoringLocks(apTarget->GetIgnoreLocks());
        bool boldminuse = AStarWorld::GetIgnoreMinimalUse();
        AStarWorld::SetIgnoreMinimalUse(false);
        PathLow pathsystem;
        TESObjectREFR* ptargref = apTarget->GetReference(true);
        if (BuildPathToReference(&pathsystem, (Actor*)ptargref))
        {
            pretref = pathsystem.GetFirstReference();
            if (!pretref)
                pretref = ptargref;
        }
        else
            pretref = 0;
        AStarWorld::SetIgnoringLocks(boldlock);
        AStarWorld::SetIgnoreMinimalUse(boldminuse);
    }
    return pretref;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065DA10 XB1.2.1 ? PC1.2 0x0065D4C0 PC1.1 0x00649A90 PC1.0 0x00649D00 XB1.0 ?.
void PlayerCharacter::ResetPlayerGreetFlag()
{
    bGreetingPlayer = 0;
    fGreetTimer = 0.0f;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00660E90 XB1.2.1 0x8241C768 PC1.2 0x00660940 PC1.1 0x00649D00 PC1.0 0x00649F70 XB1.0 ?.
bool PlayerCharacter::IsActorFollowingPlayer(Actor* apActor)
{
    bool bflag = false;
    if (!apActor->IsDead(false) && !apActor->GetDisabled() && !apActor->IsParalyzed() && !apActor->IsRestrained())
    {
        TESPackage* pPack = apActor->GetPackageSetAsPcurrent();
        if (pPack && (pPack->GetPackType() == 1 || pPack->GetPackType() == 7) && apActor->GetCurrentAIProcess()->GetTarget() == pPlayer && !apActor->IsWaiting())
            bflag = true;
    }
    return bflag;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006710B0 XB1.2.1 0x8241FF60 PC1.2 0x00670B70 PC1.1 0x0065A860 PC1.0 0x0065AAB0 XB1.0 ?.
void PlayerCharacter::FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    Character::FinishInitLoadGame(aiFlags, aiOldFlags);
    if (sp1stPerson3D)
    {
        SetFirstPerson(!b3rdPerson);
        if (bTemp3rdPerson)
            ForceTemp3rdPerson();
    }
    ActiveEffect::FinishInitLoadGameActiveEffectList((BSSimpleList<ActiveEffect*>*)pActiveEffectList, this);
    if (pGrabbedObject && eGrabType != PlayerCharacter::GRAB_TELEKINESIS)
        CreateMouseSpring((TESObjectREFR*)this->pGrabbedObject, (PlayerCharacter::GrabbingType)this->eGrabType, fGrabDistance);
    DetectLifeEffect::CheckPlayerRunningDetectLife();
    NightEyeEffect::ApplyVisualEffect();
    SetLastKnownGoodPosition();
    SetFOV(fFOV);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065D4C0 XB1.2.1 ? PC1.2 0x0065CF70 PC1.1 0x00649230 PC1.0 0x006494C0 XB1.0 ?.
TESObjectBOOK* PlayerCharacter::GetSelectedScroll()
{
    return pSelectedScroll;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00663A00 XB1.2.1 0x82424A50 PC1.2 0x006634B0 PC1.1 0x0064FFF0 PC1.0 0x00650280 XB1.0 ?.
SInt32 PlayerCharacter::GetNumberOfFollowers()
{
    SInt32 ifollowers = 0;
    ExtraFollower* pfollower = pPlayer->GetExtra()->GetFollowerExtra();
    if (pfollower && pfollower->pActorlist)
    {
        for (BSSimpleList<Actor*>* plist = pfollower->pActorlist; plist && plist->GetItem(); plist = plist->m_pkNext)
        {
            Actor* pact = plist->GetItem();
            if (pact->GetCurrentAIProcess() && pact->GetCurrentPackage() && pact->GetCurrentPackage()->GetPackType() == 1)
                ifollowers++;
        }
    }
    return ifollowers;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00663D30 XB1.2.1 0x82425038 PC1.2 0x006637E0 PC1.1 0x0064AD00 PC1.0 0x0064AF70 XB1.0 ?.
void PlayerCharacter::CalcPlayerWorldMapMarkerDoor()
{
    TESForm* pMarker = pPlayerMapMarkerSpace;
    pPlayerMapMarkerDoor = 0;
    if (!pMarker || pMarker == GetParentCell() || pMarker == GetWorldSpace())
        return;
    bool boldlock = AStarWorld::GetIgnoringLocks();
    AStarWorld::SetIgnoringLocks(true);
    bool bolddisable = AStarWorld::GetAllowDisabledDoors();
    AStarWorld::SetAllowDisabledDoors(true);
    bool boldminuse = AStarWorld::GetIgnoreMinimalUse();
    AStarWorld::SetIgnoreMinimalUse(false);
    TESObjectCELL* pmarkint = 0;
    TESWorldSpace* pmarkworld = 0;
    if (pPlayerMapMarkerSpace->GetFormType() == CELL_ID)
        pmarkint = (TESObjectCELL*)pPlayerMapMarkerSpace;
    else if (pPlayerMapMarkerSpace->GetFormType() == WRLD_ID)
        pmarkworld = (TESWorldSpace*)pPlayerMapMarkerSpace;
    PathLow temppath;
    NiPoint3 kPos = vPlayerMapMarkerLoc;
    temppath.BuildLowPathForActor(pPlayer, kPos, pmarkint, pmarkworld);
    pPlayerMapMarkerDoor = temppath.GetFirstReference();
    AStarWorld::SetAllowDisabledDoors(bolddisable);
    AStarWorld::SetIgnoringLocks(boldlock);
    AStarWorld::SetIgnoreMinimalUse(boldminuse);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00663FA0 XB1.2.1 ? PC1.2 0x00663A50 PC1.1 0x00650730 PC1.0 0x006509C0 XB1.0 ?.
void PlayerCharacter::RemoveConflictingObject(TESObjectREFR* apRef)
{
    if (apRef)
        ConflictingObjects.Remove(apRef);
}

extern SettingT<GameSettingCollection> fVanityModeWheelDefault;
// GLOBAL PC1.2.1 0x00B3BACC XB1.2.1 ? PC1.2 0x00B3BACC PC1.1 0x00AFDE70 PC1.0 0x00AE4718 XB1.0 ?. Name src: OR PDB
float fChaseDistance;

// FUNCTION PC1.2.1 0x0066A740 XB1.2.1 0x8240A618 PC1.2 0x0066A1F0 PC1.1 0x006538F0 PC1.0 0x00653B80 XB1.0 ?.
PlayerCharacter::PlayerCharacter() : spGrabSpring(0), sp1stPerson3D(0), spInventoryPC(0)
{
    SetInitialized(0);
    vanityModePos.y = fVanityModeWheelDefault.uValue.f;
    for (SInt32 i = 0; i < 0x48; i++)
    {
        MagicActorValueModifiers[i] = 0.0f;
        ScriptActorValueModifiers[i] = 0.0f;
        GameActorValueModifiers[i] = 0.0f;
    }
    fFatigueModifier = 0.0f;
    fHealthModifier = 0.0f;
    fMagickaModifier = 0.0f;
    iSleepTime = 0;
    ibuypercent = 0;
    fsecondRunning = 0.0f;
    isellpercent = 0;
    fsecondSwimming = 0.0f;
    pBarterContainer = 0;
    fsecondSneaking = 0.0f;
    bHasGrabbedObject = false;
    iAmountStolenSold = 0;
    iNumAdvance = 0;
    btransporting = false;
    bCanFastTravel = true;
    bChargen = false;
    pLastRiddenHorse = 0;
    eskilladvance = ActorValue::ACTOR_VALUE_COUNT;
    pDefaultClass = 0;
    pchargenskilluses = new float[0x15];
    SInt32 i = 0;
    do
    {
        pchargenskilluses[i] = 0.0f;
        i++;
    } while (i < 0x15);
    iPCFame = 0;
    iPCInfamy = 0;
    pClassBasedOn = 0;
    bTravelUseDoor = 0;
    sp1stPersonLight = 0;
    sp3rdPersonLight = 0;
    bOnElevator = true;
    HighProcess* phighProcess = new HighProcess;
    phighProcess->Copy(pCurrentProcess);
    g_processManager.RemoveReference(this, GetCurrentProccesType());
    delete this->pCurrentProcess;
    pCurrentProcess = phighProcess;
    g_processManager.RemoveReference(this, GetCurrentProccesType());
    pCurrentSpell = 0;
    pDesiredTarget = 0;
    pActiveEffectList = new BSSimpleList<ActiveEffect*>;
    InitHavok();
    bhkCharacterController* pcon = GetCharController();
    if (pcon)
    {
        pcon->iPriority = 1000;
        MobileObject::SetAvoidanceDisabled(true);
        pcon->SetCollisionGroup(9);
        pCameraCaster = new CameraCaster(8.0f, 9);
        pHitCaster = new HitCaster(2.0f, 9);
    }
    else
    {
        this->pCameraCaster = 0;
        pHitCaster = 0;
    }
    b3rdPerson = false;
    bTemp3rdPerson = false;
    bTemp3rdPersonSwitchBack = false;
    bAlwaysRun = false;
    bAutoMove = false;
    SetFOV(SceneGraph::fDefaultFOV.uValue.f);
    p1stPersonBipedAnim = 0;
    p1stPersonAnimation = 0;
    sp1stPerson3D = 0;
    fEyeHeight = 118.0f;
    spInventoryPC = 0;
    pInventoryAnimation = 0;
    binBarter = false;
    fChaseDistance = vanityModePos.y;
    chaseCameraPos = NiPoint3::ZERO;
    bSnapChaseCamera = true;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    fCrimeGoldSE = 0.0f;
#endif
    iCrimeGoldAcum = 0;
    ResetSkillUsage();
    pAttributeSkillCounts = 0;
    ResetAttributeSkillCount();
    ResetSpecializationUses();
    ResetSkillLevels();
    ClearSitHeadingDelta();
    iSkillAdvanceCount = 0;
    bReadyToLevelUp = false;
    bGreetingPlayer = false;
    bControlsDisabled = false;
    pClosesConversation = 0;
    idaysinprison = 0;
    ihourstosleep = 0;
    bEscapedfromJail = 0;
    cMurder = 0;
    bBeenAttacked = 0;
    pSelectedSpell = 0;
    pSelectedScroll = 0;
    vPlayerMapMarkerLoc = NiPoint3::ZERO;
    pPlayerMapMarkerSpace = 0;
    pPlayerMapMarkerDoor = 0;
    pActiveQuest = 0;
    EatDrinkItems = new BSSimpleList<MagicItem*>;
    fBowTimer = 0.0f;
    QueuedWornEnchantments = 0;
    fBowZoomTimer = 0.0f;
    pBirthSign = 0;
    iNumberTraining = 0;
    pForceActivateRef = 0;
    bIsSleeping = false;
    pPendingPoison = 0;
    bVampireFed = false;
    bTelekinesisSelected = false;
    pOccupiedRegion = 0;
    spGrabSpring = 0;
    fGrabObjectWeight = 0.0f;
    pGrabbedObject = 0;
    fGrabDistance = 0.0f;
    eGrabType = PlayerCharacter::GRAB_NONE;
    pInitialStateBuffer = 0;
    iTotalPlayingTime = 0;
    ResetLastPlayingTimeUpdate();
    // The misc stats saved together, 658 to 6DC.
    for (SInt32 i = 0; i < TESPackage::CRIME_TYPE_COUNT; i++)
        pCrimeCounts[i] = 0;
    for (SInt32 i = 0; i < MSL_COUNT; i++)
        pMiscStats[i] = 0;
    for (SInt32 i = 0; i < 21; i++)
        fSkillAdvancementUses[i] = 0.0f;
    iCharacterSeed = (UInt32)_time64(0);
    SetAIControlledToPosition(false);
    SetAIControlledFromPosition(false);
    bInBorderContainedCell = false;
    bReturnToLastKnownGoodPosition = false;
    LastKnownGoodPosition = NiPoint3::ZERO;
    pLastKnownGoodLocation = 0;
    pBorderRegions = 0;
    fDifficultyLevel = fDifficulty.uValue.f;
    pInventoryWeaponEffect = 0;
    bBeingChased = false;
    iCombatPersue = 0;
    pMapWorld = 0;
    bUFOMode = false;
    fUFOCameraHeading = 0.0f;
    fUFOCameraPitch = 0.0f;
    UFOCameraPos = NiPoint3::ZERO;
    bShowQuestItemsInInventory = false;
    iSelectedSpellCastSoundID = 0;
    pSelectedSpellCastSound = 0;
    i = 0;
    do
    {
        pMagicFailureSounds[i] = 0;
        i++;
    } while (i < 6);
    pLastDoorActivated = 0;
    DroppedRefList.RemoveAll();
    iNumberActorsInCombat = 0;
    bLoadingFromMainMenu = 0;
    pPlayerCombatList = 0;
    bInsufficientChargeMessageShown = 0;
    fSortActorDistanceTimer = 0.0f;
    fDropAngleMod = 0.0f;
    fLastDropAngleMod = 0.0f;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    bInSEWorld = false;
#endif
    iFormFlags |= 0x400;
}

// NiPointer destructor body for the raw refcounted members.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void PlayerCharacter_ReleaseRef(void* apObject)
{
    NiRefObject* pObject = (NiRefObject*)apObject;
    if (pObject)
    {
        if (!InterlockedDecrement((LONG*)&pObject->m_uiRefCount) && pObject)
            delete pObject;
    }
}

// FUNCTION PC1.2.1 0x0066B150 XB1.2.1 0x8240AFD0 PC1.2 0x0066AC10 PC1.1 0x006578E0 PC1.0 0x00657B40 XB1.0 ?.
PlayerCharacter::~PlayerCharacter()
{
    ClearMapMarkerStructList();
    CloneInventory3D(false);
    if (pPlayerCombatList)
        pPlayerCombatList->RemoveAll();
    delete pPlayerCombatList;
    delete (NiRefObject*)(void*)pCurrentProcess;
    this->pCurrentProcess = 0;
    if (pchargenskilluses)
        delete[] pchargenskilluses;
    if (this->EatDrinkItems)
    {
        this->EatDrinkItems->RemoveAll();
        delete this->EatDrinkItems;
    }
    if (this->QueuedWornEnchantments)
    {
        this->QueuedWornEnchantments->RemoveAll();
        delete this->QueuedWornEnchantments;
    }
    delete this->pCameraCaster;
    delete pHitCaster;
    spGrabSpring = 0;
    if (pSelectedSpell)
        pSelectedSpell->Unload(1);
    if (this->pActiveEffectList)
    {
        while (this->pActiveEffectList && !((BSSimpleList<ActiveEffect*>*)this->pActiveEffectList)->IsEmpty())
        {
            ActiveEffect* pEffect = ((BSSimpleList<ActiveEffect*>*)this->pActiveEffectList)->m_item;
            if (pEffect)
                delete pEffect;
            ((BSSimpleList<ActiveEffect*>*)this->pActiveEffectList)->RemoveHead();
        }
        delete (BSSimpleList<ActiveEffect*>*)this->pActiveEffectList;
    }
    listTopics.RemoveAll();
    listQuestLog.RemoveAll();
    ((BSSimpleList<TESQuestTarget*>*)&listQuestTargets)->RemoveAll();
    delete (NiRefObject*)pInventoryWeaponEffect;
    PlayerCharacter::Set3D(0);
    JailMarkerList.RemoveAll();
    if (pInitialStateBuffer)
        pSaveLoadGame->DestroyBuffer((void*)pInitialStateBuffer);
    if (this->pBorderRegions)
    {
        this->pBorderRegions->RemoveAll();
        delete this->pBorderRegions;
        this->pBorderRegions = 0;
    }
    if (this->pSelectedSpellCastSound)
    {
        delete this->pSelectedSpellCastSound;
        this->pSelectedSpellCastSound = 0;
        this->iSelectedSpellCastSoundID = 0;
    }
    for (UInt32 i = 0; i < 6; i++)
    {
        if (this->pMagicFailureSounds[i])
        {
            this->pMagicFailureSounds[i]->Stop();
            delete this->pMagicFailureSounds[i];
            this->pMagicFailureSounds[i] = 0;
        }
    }
    ClearAttributeSkillCounts();
    DroppedRefList.RemoveAll();
    sp1stPersonLight = 0;
    sp3rdPersonLight = 0;
    g_kConflictingPick.RemoveTarget();
    g_kConflictingPick.PickObjects(NiPoint3::ZERO, NiPoint3::ZERO, false);
}

// Fatigue cost of a jump for an encumbrance ratio.

// GLOBAL PC1.2.1 0x00B378A8 XB1.2.1 ? PC1.2 0x00B378A8 PC1.1 0x00AF6908 PC1.0 0x00ADDA80 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDetectionTimerSetting;

#include "TESShared/BSTimer.h"

// GLOBAL PC1.2.1 0x00B3BB1C XB1.2.1 ? PC1.2 0x00B3BB1C PC1.1 0x00AFDED0 PC1.0 0x00AE4778 XB1.0 ?. Name src: OR PDB
bhkRigidBody* pPlayerSphere;

// GLOBAL PC1.2.1 0x00B3BAC4 XB1.2.1 ? PC1.2 0x00B3BAC4 PC1.1 0x00AFDE6C PC1.0 0x00AE4714 XB1.0 ?. Name src: OR PDB
float fLooking;

// GLOBAL PC1.2.1 0x00B3BAC8 XB1.2.1 ? PC1.2 0x00B3BAC8 PC1.1 0x00AFDE74 PC1.0 0x00AE471C XB1.0 ?. Name src: inferred
static float g_fCameraHeading;

// GLOBAL PC1.2.1 0x00B3BAE0 XB1.2.1 ? PC1.2 0x00B3BAE0 PC1.1 0x00AFDE88 PC1.0 0x00AE4730 XB1.0 ?. Name src: OR PDB
float fAiControlTimer;

// GLOBAL PC1.2.1 0x00B3BAF4 XB1.2.1 ? PC1.2 0x00B3BAF4 PC1.1 0x00AFDEA0 PC1.0 0x00AE4748 XB1.0 ?. Name src: OR PDB
UInt32 inextAttack;

// GLOBAL PC1.2.1 0x00B3BAF8 XB1.2.1 ? PC1.2 0x00B3BAF8 PC1.1 0x00AFDEA4 PC1.0 0x00AE474C XB1.0 ?. Name src: OR PDB
float fpowerTimer;

// GLOBAL PC1.2.1 0x00B3BCD4 XB1.2.1 ? PC1.2 0x00B3BCD4 PC1.1 0x00AFE38C PC1.0 0x00AE4C0C XB1.0 ?. Name src: inferred
TESObjectCELL* g_pLastPlayerCell;

// GLOBAL PC1.2.1 0x00B3BCD8 XB1.2.1 ? PC1.2 0x00B3BCD8 PC1.1 0x00AFE390 PC1.0 0x00AE4C10 XB1.0 ?. Name src: inferred
UInt32 g_uiPlayerSphereUpdateCount;

// GLOBAL PC1.2.1 0x00B3BCDC XB1.2.1 ? PC1.2 0x00B3BCDC PC1.1 0x00AFE394 PC1.0 0x00AE4C14 XB1.0 ?. Name src: inferred
float g_fAutoVanityModeAngle;

// GLOBAL PC1.2.1 0x00B3BCE0 XB1.2.1 ? PC1.2 0x00B3BCE0 PC1.1 0x00AFE398 PC1.0 0x00AE4C18 XB1.0 ?. Name src: inferred
float g_fVanityModeTimer;

// GLOBAL PC1.2.1 0x00B3BCE4 XB1.2.1 ? PC1.2 0x00B3BCE4 PC1.1 0x00AFE39C PC1.0 0x00AE4C1C XB1.0 ?. Name src: inferred
UInt8 g_bCastFailed;

// GLOBAL PC1.2.1 0x00B3BCE8 XB1.2.1 ? PC1.2 0x00B3BCE8 PC1.1 0x00AFE3A0 PC1.0 0x00AE4C20 XB1.0 ?. Name src: inferred
float g_fHorseTurnRightSpeed;

// GLOBAL PC1.2.1 0x00B3BCEC XB1.2.1 ? PC1.2 0x00B3BCEC PC1.1 0x00AFE3A4 PC1.0 0x00AE4C24 XB1.0 ?. Name src: inferred
float g_fHorseTurnLeftSpeed;

// GLOBAL PC1.2.1 0x00B14E4D XB1.2.1 ? PC1.2 0x00B14E4D PC1.1 0x00AD5668 PC1.0 0x00AC0078 XB1.0 ?. Name src: OR PDB
bool bSnapChaseCamera = true;

// Scale of the player's alpha.
// GLOBAL PC1.2.1 0x00B14E50 XB1.2.1 0x82A66A70 PC1.2 0x00B14E50 PC1.1 0x00AD5658 PC1.0 0x00AC0068 XB1.0 ?. Name src: OR PDB
float fPlayerCameraAlpha = 1.0f;

// Alpha forced on the actor below.
// GLOBAL PC1.2.1 0x00B14E54 XB1.2.1 ? PC1.2 0x00B14E54 PC1.1 0x00AD565C PC1.0 0x00AC006C XB1.0 ?. Name src: OR PDB
float fHorseAlpha = 1.0f;

// GLOBAL PC1.2.1 0x00B14E58 XB1.2.1 ? PC1.2 0x00B14E58 PC1.1 0x00AD5660 PC1.0 0x00AC0070 XB1.0 ?. Name src: OR PDB
float fPCMoveScale = 1.0f;
#ifdef VIBLIVION_SDL
static float g_fStickLookHeld = 0.0f;   // seconds the look stick has been off centre
#endif

// GLOBAL PC1.2.1 0x00B14E5C XB1.2.1 ? PC1.2 0x00B14E5C PC1.1 0x00AD5664 PC1.0 0x00AC0074 XB1.0 ?. Name src: OR PDB
float fPCTurnScale = 1.0f;

// GLOBAL PC1.2.1 0x00B14E88 XB1.2.1 ? PC1.2 0x00B14E88 PC1.1 0x00A41470 PC1.0 0x00A307C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bInstantLevelUp;

// GLOBAL PC1.2.1 0x00B14F40 XB1.2.1 ? PC1.2 0x00B14F40 PC1.1 0x00AFE038 PC1.0 0x00AE48E0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDisablePlayerCollision;

// GLOBAL PC1.2.1 0x00B15018 XB1.2.1 ? PC1.2 0x00B15018 PC1.1 0x00AD574C PC1.0 0x00AC015C XB1.0 ?. Name src: inferred
float g_fDeathReloadTime = -1.0f;

// GLOBAL PC1.2.1 0x00B1501C XB1.2.1 ? PC1.2 0x00B1501C PC1.1 0x00AD5750 PC1.0 0x00AC0160 XB1.0 ?. Name src: inferred
UInt8 g_bCanBowZoom = 1;

// GLOBAL PC1.2.1 0x00B37518 XB1.2.1 ? PC1.2 0x00B37518 PC1.1 0x00AF6CD0 PC1.0 0x00ADD9C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iHorseTurnDegreesPerSecond;

// GLOBAL PC1.2.1 0x00B37520 XB1.2.1 ? PC1.2 0x00B37520 PC1.1 0x00AF6B94 PC1.0 0x00ADDC30 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iHorseTurnDegreesRampUpPerSecond;

// GLOBAL PC1.2.1 0x00B37D30 XB1.2.1 ? PC1.2 0x00B37D30 PC1.1 0x00AF6EE0 PC1.0 0x00ADE038 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iActivatePickLength;

// GLOBAL PC1.2.1 0x00B14EC8 XB1.2.1 ? PC1.2 0x00B14EC8 PC1.1 0x00AFDF30 PC1.0 0x00AE47D0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iJoystickMoveFrontBack;

// GLOBAL PC1.2.1 0x00B14ED0 XB1.2.1 ? PC1.2 0x00B14ED0 PC1.1 0x00AFDF54 PC1.0 0x00AE47FC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iJoystickMoveLeftRight;

// GLOBAL PC1.2.1 0x00B14ED8 XB1.2.1 ? PC1.2 0x00B14ED8 PC1.1 0x00AFDED4 PC1.0 0x00AE477C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iJoystickLookUpDown;

// GLOBAL PC1.2.1 0x00B14EE0 XB1.2.1 ? PC1.2 0x00B14EE0 PC1.1 0x00AFDF94 PC1.0 0x00AE483C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iJoystickLookLeftRight;

// GLOBAL PC1.2.1 0x00B14EE8 XB1.2.1 ? PC1.2 0x00B14EE8 PC1.1 0x00AFDFA4 PC1.0 0x00AE484C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fMouseSensitivity;

// GLOBAL PC1.2.1 0x00B14EF0 XB1.2.1 ? PC1.2 0x00B14EF0 PC1.1 0x00AFE030 PC1.0 0x00AE48D8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fJoystickMoveFBMult;

// GLOBAL PC1.2.1 0x00B14EF8 XB1.2.1 ? PC1.2 0x00B14EF8 PC1.1 0x00AFDEDC PC1.0 0x00AE47DC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fJoystickMoveLRMult;

// GLOBAL PC1.2.1 0x00B14F00 XB1.2.1 ? PC1.2 0x00B14F00 PC1.1 0x00AFDFC4 PC1.0 0x00AE4784 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fJoystickLookUDMult;

// GLOBAL PC1.2.1 0x00B14F08 XB1.2.1 ? PC1.2 0x00B14F08 PC1.1 0x00AFDEF4 PC1.0 0x00AE486C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fJoystickLookLRMult;

// GLOBAL PC1.2.1 0x00B14F38 XB1.2.1 ? PC1.2 0x00B14F38 PC1.1 0x00AFDF9C PC1.0 0x00AE4844 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bInvertYValues;

// GLOBAL PC1.2.1 0x00B36B50 XB1.2.1 ? PC1.2 0x00B36B50 PC1.1 0x00AF5E40 PC1.0 0x00ADD000 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeDelay;

// GLOBAL PC1.2.1 0x00B36B58 XB1.2.1 ? PC1.2 0x00B36B58 PC1.1 0x00AF5CA8 PC1.0 0x00ADCC28 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeWheelMult;

// GLOBAL PC1.2.1 0x00B36B60 XB1.2.1 ? PC1.2 0x00B36B60 PC1.1 0x00AF5A94 PC1.0 0x00ADCC70 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeWheelMin;

// GLOBAL PC1.2.1 0x00B36B68 XB1.2.1 ? PC1.2 0x00B36B68 PC1.1 0x00AF5F44 PC1.0 0x00ADD0C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeWheelMax;

// GLOBAL PC1.2.1 0x00B36B88 XB1.2.1 ? PC1.2 0x00B36B88 PC1.1 0x00AF5FB4 PC1.0 0x00ADD0A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeXMult;

// GLOBAL PC1.2.1 0x00B36B90 XB1.2.1 ? PC1.2 0x00B36B90 PC1.1 0x00AF59E0 PC1.0 0x00ADCB80 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeYMult;

// GLOBAL PC1.2.1 0x00B36B98 XB1.2.1 ? PC1.2 0x00B36B98 PC1.1 0x00AF5C08 PC1.0 0x00ADCB68 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeAutoDelay;

// GLOBAL PC1.2.1 0x00B36BA0 XB1.2.1 ? PC1.2 0x00B36BA0 PC1.1 0x00AF5BD0 PC1.0 0x00ADCDC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeAutoXSpeed;

// GLOBAL PC1.2.1 0x00B36BA8 XB1.2.1 ? PC1.2 0x00B36BA8 PC1.1 0x00AF5ECC PC1.0 0x00ADD0E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeAutoYSpeed;

// GLOBAL PC1.2.1 0x00B36BB0 XB1.2.1 ? PC1.2 0x00B36BB0 PC1.1 0x00AF5D98 PC1.0 0x00ADCF40 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeAutoYDegrees;

// GLOBAL PC1.2.1 0x00B36C90 XB1.2.1 ? PC1.2 0x00B36C90 PC1.1 0x00AF5C28 PC1.0 0x00ADD128 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPlayerDeathReloadTime;

// GLOBAL PC1.2.1 0x00B36CE0 XB1.2.1 ? PC1.2 0x00B36CE0 PC1.1 0x00AF5D30 PC1.0 0x00ADCED0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSortActorDistanceListTimer;

// GLOBAL PC1.2.1 0x00B370A0 XB1.2.1 ? PC1.2 0x00B370A0 PC1.1 0x00AF6510 PC1.0 0x00ADD698 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fArrowFOVZoom;

// GLOBAL PC1.2.1 0x00B370A8 XB1.2.1 ? PC1.2 0x00B370A8 PC1.1 0x00AF60A8 PC1.0 0x00ADD230 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fArrowFOVTimeChange;

// GLOBAL PC1.2.1 0x00B370B0 XB1.2.1 ? PC1.2 0x00B370B0 PC1.1 0x00AF6314 PC1.0 0x00ADD49C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fArrowFOVTimeStart;

// GLOBAL PC1.2.1 0x00B37510 XB1.2.1 ? PC1.2 0x00B37510 PC1.1 0x00AF66C8 PC1.0 0x00ADDAF8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkJumpFatigueExpertMult;

// GLOBAL PC1.2.1 0x00B38AD0 XB1.2.1 ? PC1.2 0x00B38AD0 PC1.1 0x00AF82D0 PC1.0 0x00ADF2F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoWaitInJail;

// GLOBAL PC1.2.1 0x00B38AD8 XB1.2.1 ? PC1.2 0x00B38AD8 PC1.1 0x00AF8400 PC1.0 0x00ADEB68 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoWaitWhileAlarmSounding;

// GLOBAL PC1.2.1 0x00B38AE0 XB1.2.1 ? PC1.2 0x00B38AE0 PC1.1 0x00AF7E1C PC1.0 0x00ADEE90 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoWaitInCombat;

// GLOBAL PC1.2.1 0x00B38AE8 XB1.2.1 ? PC1.2 0x00B38AE8 PC1.1 0x00AF8598 PC1.0 0x00ADF638 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoWaitTrespass;

// GLOBAL PC1.2.1 0x00B38AF0 XB1.2.1 ? PC1.2 0x00B38AF0 PC1.1 0x00AF8708 PC1.0 0x00ADF7A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoWaitUnderWater;

// GLOBAL PC1.2.1 0x00B38AF8 XB1.2.1 ? PC1.2 0x00B38AF8 PC1.1 0x00AF8614 PC1.0 0x00ADF450 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoWaitHostilActorsNear;

// GLOBAL PC1.2.1 0x00B38B00 XB1.2.1 ? PC1.2 0x00B38B00 PC1.1 0x00AF7C78 PC1.0 0x00ADF838 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoWaitInAir;

// GLOBAL PC1.2.1 0x00B38B08 XB1.2.1 ? PC1.2 0x00B38B08 PC1.1 0x00AF7A6C PC1.0 0x00ADEDD0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoWaitInCell;

// GLOBAL PC1.2.1 0x00B38C08 XB1.2.1 ? PC1.2 0x00B38C08 PC1.1 0x00AF7E04 PC1.0 0x00ADE848 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscPlayerDeadMessage;

// GLOBAL PC1.2.1 0x00B38C10 XB1.2.1 ? PC1.2 0x00B38C10 PC1.1 0x00AF7A10 PC1.0 0x00ADEA28 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscPlayerDeadLoadOption;

// GLOBAL PC1.2.1 0x00B38C18 XB1.2.1 ? PC1.2 0x00B38C18 PC1.1 0x00AF8448 PC1.0 0x00ADF4F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscPlayerDeadMenuOption;

#ifdef VIBLIVION
static void AdvanceSecondSkillTimer(PlayerCharacter* apPlayer, float& afTimer, float afDelta,
                                    ActorValue::Index aeSkill, SKILL_ACTION aeAction)
{
    // fsecond* wraps every 1.0s, so float32 already keeps ~6e-8s ULP precision without shadow fields or ABI changes.
    if (!(afTimer >= 0.0f && afTimer < 60.0f))
        afTimer = 0.0f;
    afTimer += afDelta;
    while (afTimer >= 1.0f)
    {
        apPlayer->UseSkill(aeSkill, aeAction, 0.0f);
        afTimer -= 1.0f;
    }
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00671620 XB1.2.1 0x8240E290 PC1.2 0x006710E0 PC1.1 0x0065BC50 PC1.0 0x0065BEA0 XB1.0 ?.
void PlayerCharacter::Update(float afDelta)
{
    Controls* pControls = appMain->GetControls();
    NiNode* pWorldRoot = Main::spWorldRoot;
    fDropAngleMod = 0.0f;
    fLastDropAngleMod = 0.0f;
    Actor* pHorse = 0;
    bool handled = false;
    UpdateConflictingObjects();
    bhkCharacterController* pcon = GetCharController();
    if (pcon && pcon->QOnElevator())
    {
        if (!bOnElevator)
        {
            g_processManager.MoveFollowersOnToPlayer();
            this->bOnElevator = true;
        }
    }
    else
        this->bOnElevator = false;
    {
        float timer = pCurrentProcess->GetDetectionModifierTimer();
        if (timer > 0.0f)
            this->pCurrentProcess->ModDetectionModifierTimer();
        else
            pCurrentProcess->SetDetectionModifier(timer);
    }
    if (bBeingChased)
    {
        if (GetDetectionTimer() <= 0.0f)
        {
            CheckGetAwayFromGuards();
            pCurrentProcess->SetDetectionTimer(fDetectionTimerSetting.uValue.f);
        }
        else
            ReduceDetectionTimer();
    }
    if (fSortActorDistanceTimer > 0.0f)
        fSortActorDistanceTimer = fSortActorDistanceTimer - appTimer.GetSeconds();
    else
    {
        g_processManager.SortActorsCloseToPlayer();
        fSortActorDistanceTimer = fSortActorDistanceListTimer.uValue.f;
    }
    InterfaceManager::Instance(false, true)->SetPickDistance(iActivatePickLength.uValue.u);
    InterfaceManager::Instance(false, true)->RefreshActivateREFR();
    if (bReturnToLastKnownGoodPosition)
    {
        this->bReturnToLastKnownGoodPosition = false;
        ReturnToLastKnownGoodPosition(true);
    }
    if (pForceActivateRef)
    {
        pForceActivateRef->Activate(this, 0, 0, 1);
        pForceActivateRef = 0;
        return;
    }
    if (bUFOMode)
        UpdateUFOCamera();
    if (b3rdPerson)
        pCurrentProcess->RandomlyPlaySpecialIdles(this);
    if (pCurrentProcess->GetSitSleepState() == SIT_SLEEP_IS_SITTING)
        pHorse = GetHorse();
    UInt16 smoveMode = (pHorse ? pHorse->GetCurrentAIProcess() : pCurrentProcess)->GetMoveMode();
#ifdef VIBLIVION
    // Carry sub-frame remainder across 1.0s skill ticks instead of resetting to 0.0f.
    const float fSkillDelta = appTimer.GetSeconds();
    if (IsSneaking() && !pHorse && IsMoving())
    {
        if (HUDReticle::iDetectionLevel < 3 && bActorinSneakRange)
            AdvanceSecondSkillTimer(this, fsecondSneaking, fSkillDelta, ActorValue::SNEAK, SA_AVOID_NOTICE);
    }
    else if (IsSwimming() && !pHorse && IsMoving())
        AdvanceSecondSkillTimer(this, fsecondSwimming, fSkillDelta, ActorValue::ATHLETICS, SA_SECOND_OF_SWIMMING);
    else if ((smoveMode & 0x200) && !pHorse && IsMoving())
        AdvanceSecondSkillTimer(this, fsecondRunning, fSkillDelta, ActorValue::ATHLETICS, SA_SECOND_OF_RUNNING);
#else
    if (IsSneaking() && !pHorse && IsMoving())
    {
        if (HUDReticle::iDetectionLevel < 3 && bActorinSneakRange)
        {
            if (1.0f < fsecondSneaking)
            {
                UseSkill(ActorValue::SNEAK, SA_AVOID_NOTICE, 0.0f);
                fsecondSneaking = 0.0f;
            }
            else
                fsecondSneaking = appTimer.GetSeconds() + fsecondSneaking;
        }
    }
    else if (IsSwimming() && !pHorse && IsMoving())
    {
        if (1.0f < fsecondSwimming)
        {
            UseSkill(ActorValue::ATHLETICS, SA_SECOND_OF_SWIMMING, 0.0f);
            fsecondSwimming = 0.0f;
        }
        else
            fsecondSwimming = appTimer.GetSeconds() + fsecondSwimming;
    }
    else if ((smoveMode & 0x200) && !pHorse && IsMoving())
    {
        if (1.0f < fsecondRunning)
        {
            UseSkill(ActorValue::ATHLETICS, SA_SECOND_OF_RUNNING, 0.0f);
            fsecondRunning = 0.0f;
        }
        else
            fsecondRunning = fsecondRunning + appTimer.GetSeconds();
    }
#endif
    UInt32 icnt = smoveMode & 0xCC00;
    SInt32 imouseX = pControls->GetMouseAxis(1);
    SInt32 imouseY = pControls->GetMouseAxis(2);
    SInt32 imouseZ = pControls->GetMouseAxis(3);
#ifdef VIBLIVION_SDL  // the stick stays a float delta, turned by fJoystickLookSensitivity where the mouse's applies
    float fAxisX = (float)pControls->GetJoystickAxis(0, iJoystickLookLeftRight.uValue.u);
    float fAxisY = (float)pControls->GetJoystickAxis(0, iJoystickLookUpDown.uValue.u);
    // Cardinal snap: within about 8.5 degrees of an axis the look runs straight along it.
    if (fabsf(fAxisY) < fabsf(fAxisX) * 0.15f)
        fAxisY = 0.0f;
    else if (fabsf(fAxisX) < fabsf(fAxisY) * 0.15f)
        fAxisX = 0.0f;
    float fStickRateX = fAxisX * fJoystickLookLRMult.uValue.f;
    float fStickRateY = fAxisY * fJoystickLookUDMult.uValue.f;
    float fAccelTime = fJoystickLookAccelTime.uValue.f;
    if (fAxisX == 0.0f && fAxisY == 0.0f)
        g_fStickLookHeld = 0.0f;
    else if (fAccelTime > 0.0f)
    {
        g_fStickLookHeld = min(g_fStickLookHeld + afDelta, fAccelTime);
        float fStart = fJoystickLookAccelStart.uValue.f;
        float fScale = fStart + (1.0f - fStart) * (g_fStickLookHeld / fAccelTime);
        fStickRateX *= fScale;
        fStickRateY *= fScale;
    }
    // A turn rate, not a step per frame: as fast at any frame rate as at the 60 fps the sensitivity was set at.
    // Keep fractional precision in float instead of truncating via (SInt32) so turn flags/vanity/look work at high FPS.
    float fStickX = fStickRateX * (afDelta * 60.0f);
    float fStickY = fStickRateY * (afDelta * 60.0f);
#elif defined(VIBLIVION)
    float fStickRateX = (float)pControls->GetJoystickAxis(0, iJoystickLookLeftRight.uValue.u) * fJoystickLookLRMult.uValue.f;
    float fStickRateY = (float)pControls->GetJoystickAxis(0, iJoystickLookUpDown.uValue.u) * fJoystickLookUDMult.uValue.f;
    float fStickX = fStickRateX * (afDelta * 60.0f);
    float fStickY = fStickRateY * (afDelta * 60.0f);
#else
    imouseX += (SInt32)(pControls->GetJoystickAxis(0, iJoystickLookLeftRight.uValue.u) * fJoystickLookLRMult.uValue.f);
    imouseY += (SInt32)(pControls->GetJoystickAxis(0, iJoystickLookUpDown.uValue.u) * fJoystickLookUDMult.uValue.f);
#endif
    if (this->bUFOMode)
    {
        imouseY = 0;
        imouseX = 0;
        imouseZ = 0;
#ifdef VIBLIVION
        fStickRateX = fStickRateY = 0.0f;
        fStickX = fStickY = 0.0f;
#endif
    }
    if (bInvertYValues.uValue.b)
    {
        imouseY = -imouseY;
#ifdef VIBLIVION
        fStickRateY = -fStickRateY;
        fStickY = -fStickY;
#endif
    }
    {
        float zoom = (float)imouseZ;
        if (zoom != 0.0f)
        {
            bool adjust = true;
            if (!bVanityMode)
            {
                handled = true;
                if (!this->b3rdPerson)
                    adjust = false;
            }
            if (adjust)
            {
                vanityModePos.y = vanityModePos.y - zoom * fVanityModeWheelMult.uValue.f;
                if (IsDead(false))
                {
                    if (fVanityModeWheelDeadMin.uValue.f > vanityModePos.y)
                        vanityModePos.y = fVanityModeWheelDeadMin.uValue.f;
                }
                else if (!(fVanityModeWheelMin.uValue.f <= vanityModePos.y))
                {
                    if (!bVanityMode)
                        SetFirstPerson(true);
                    vanityModePos.y = fVanityModeWheelMin.uValue.f;
                }
                if (fVanityModeWheelMax.uValue.f < vanityModePos.y)
                    vanityModePos.y = fVanityModeWheelMax.uValue.f;
            }
            if (!b3rdPerson && zoom * fVanityModeWheelMult.uValue.f < 0.0)
            {
                SetFirstPerson(false);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                if (vanityModePos.y < 50.0f)
#else
                if (vanityModePos.y < 50.0)
#endif
                    vanityModePos.y = 50.0f;
            }
        }
    }
    g_fCameraHeading = GetHeading();
    fLooking = GetAngleX();
    if (bVanityMode && !pCurrentProcess->GetFadeState())
    {
        float rad = (float)0.017453292519943295;
#ifdef VIBLIVION
        // Vanity camera multiplies its input by afDelta, so add the un-dt-scaled stick rate to avoid double-scaling by dt.
        float fVanityX = (float)imouseX + fStickRateX;
        float fVanityY = (float)imouseY + fStickRateY;
        vanityModePos.z = fVanityX * rad * fVanityModeXMult.uValue.f * afDelta + vanityModePos.z;
        vanityModePos.x = afDelta * (rad * fVanityY * fVanityModeYMult.uValue.f) + vanityModePos.x;
#else
        vanityModePos.z = imouseX * rad * fVanityModeXMult.uValue.f * afDelta + vanityModePos.z;
        vanityModePos.x = afDelta * (rad * imouseY * fVanityModeYMult.uValue.f) + vanityModePos.x;
#endif
    }
    else
    {
#ifdef VIBLIVION
        if (imouseX || fStickX != 0.0f || pHorse)
        {
#ifdef VIBLIVION_SDL
            float turn = imouseX * fMouseSensitivity.uValue.f + fStickX * fJoystickLookSensitivity.uValue.f;
#else
            float turn = ((float)imouseX + fStickX) * fMouseSensitivity.uValue.f;
#endif
            if (imouseX || fStickX != 0.0f)
            {
                if (0.0f <= turn)
                    icnt |= 0x20;
                else
                    icnt |= 0x10;
            }
#else
        if (imouseX || pHorse)
        {
            float turn = imouseX * fMouseSensitivity.uValue.f;
            if (imouseX)
            {
                if (0.0f <= turn)
                    icnt |= 0x20;
                else
                    icnt |= 0x10;
            }
#endif
            if (!GetLifeState() && GetAnimAction() != ANIM_ACTION_STAGGER && !GetUnderAIControl())
            {
                UInt32 state = pCurrentProcess->GetSitSleepState();
                if (state)
                {
                    if (state == 4)
                    {
                        float pitch = fSitHeadingDelta + turn;
                        fSitHeadingDelta = pitch;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        if (pitch < -1.5707963705062866f)
#else
                        if (pitch < -1.5707963705062866)
#endif
                            fSitHeadingDelta = -1.5707964f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        else if (pitch > 1.5707963705062866f)
#else
                        else if (pitch > 1.5707963705062866)
#endif
                            fSitHeadingDelta = 1.5707964f;
                        if (pHorse)
                            fPCTurnScale = 1.5f;
                    }
                }
                else
                {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    fPCTurnScale = (float)fabs(turn) / (float)(*fMouseSensitivity.GetFloatPtr() * 24.0f);
#else
                    fPCTurnScale = (float)fabs(turn) / (float)(*fMouseSensitivity.GetFloatPtr() * 24.0);
#endif
#ifdef VIBLIVION
                    const float fRefTurnStep = 1.0f / 60.0f;
                    if (afDelta > 0.0f && fRefTurnStep - afDelta > 1e-3f)
                        fPCTurnScale *= fRefTurnStep / afDelta;
#endif
                    if (fPCTurnScale > 1.5f)
                        fPCTurnScale = 1.5f;
                    ModHeading(turn);
                }
            }
        }
#ifdef VIBLIVION_SDL
        if (imouseY || fStickY != 0.0f)
            ModLooking(imouseY * fMouseSensitivity.uValue.f + fStickY * fJoystickLookSensitivity.uValue.f);
#elif defined(VIBLIVION)
        if (imouseY || fStickY != 0.0f)
            ModLooking(((float)imouseY + fStickY) * fMouseSensitivity.uValue.f);
#else
        if (imouseY)
            ModLooking(imouseY * fMouseSensitivity.uValue.f);
#endif
        if (static_cast<HighProcess*>(pCurrentProcess)->FadeUpdate(this))
        {
            if (spGrabSpring)
                DestroyMouseSpring();
            ForceBowHold();
            b3rdPerson = !b3rdPerson;
            Actor::Update(afDelta);
            b3rdPerson = !b3rdPerson;
            Actor::Update(afDelta);
            UpdateCamera(0);
            return;
        }
    }
    if (!GetUnderAIControl() && !IsDead(false))
    {
        if (pPlayer->pCurrentProcess->pCurrentPackage)
        {
            // Only delete dynamically created packages; static ESM packages (e.g. via AddScriptPackage) are owned by TESDataHandler::listPackages.
            if (pPlayer->pCurrentProcess->pCurrentPackage->GetIsCreated())
                delete pPlayer->pCurrentProcess->pCurrentPackage;
            pPlayer->pCurrentProcess->pCurrentPackage = 0;
        }
        if (pPlayer->pCurrentProcess->GetRunOncePackage())
            pPlayer->pCurrentProcess->SetRunOncePackage(0);
        if (bReadyToLevelUp && bInstantLevelUp.uValue.b)
        {
            LevelUpMenu::Create();
            return;
        }
        ModPlayerGreetTimer();
        CheckPlayerGreetFlag();
        if (pControls->GetUserAction(UACTN_RDYITEM, TF_PRESSED) && CanMove() && !bControlsDisabled && GetAnimAction() == ANIM_ACTION_NONE)
            SetWantWeaponDrawn(!pCurrentProcess->GetWantWeaponDrawn());
        if (pControls->GetUserAction(UACTN_TOGGLERUN, TF_PRESSED))
            bAlwaysRun = !bAlwaysRun;
        if (pControls->GetUserAction(UACTN_AUTOMOVE, TF_PRESSED))
            bAutoMove = !bAutoMove;
        if (this->bAutoMove)
        {
            if (pControls->GetUserAction((USERACTIONS)UACTN_FORWARD, (TOGGLE_FLAGS)TF_NORMAL) || pControls->GetUserAction(UACTN_BACK, TF_NORMAL)
                || ((pControls->GetUserAction((USERACTIONS)UACTN_SLDRIGHT, (TOGGLE_FLAGS)TF_NORMAL) || pControls->GetUserAction(UACTN_SLDLEFT, TF_NORMAL)) && !pHorse))
                this->bAutoMove = false;
            else
                pControls->ForceUserAction(UACTN_FORWARD);
        }
        if (!pHorse && pControls->GetUserAction(UACTN_CROUCH, TF_PRESSED) && !IsParalyzed() && !IsDead(false) && !IsKnockedOut()
            && !IsRestrained() && !IsUnConscious())
        {
            if (icnt & 0x400)
                icnt &= 0xFBFF;
            else
                icnt |= 0x400;
        }
        {
            NiAVObject* camera = pWorldRoot->GetAt(0);
            NiMatrix3 currentMatrix = camera->GetLocalTransform().m_Rotate;
            NiPoint3 forwardVec;
            forwardVec.x = 1.0f;
            forwardVec.y = 0.0f;
            forwardVec.z = 0.0f;
            NiPoint3 currentPos = data.Location;
            NiPoint3 oldPos = currentPos;
            NiPoint3 sideVec = forwardVec;
            forwardVec.x = currentMatrix.GetEntry(0, 1);
            forwardVec.y = currentMatrix.GetEntry(1, 1);
            forwardVec.z = currentMatrix.GetEntry(2, 1);
            if (!GetNoCollision())
            {
                forwardVec.z = 0.0f;
                forwardVec.Unitize();
            }
            else
            {
                sideVec.x = currentMatrix.GetEntry(0, 0);
                sideVec.y = currentMatrix.GetEntry(1, 0);
                sideVec.z = currentMatrix.GetEntry(2, 0);
            }
            UInt8 swimStep = 0;
            if (eGrabType == PlayerCharacter::GRAB_INVENTORY_DROP)
                swimStep = UpdateDropSpring(afDelta);
            HavokActivateDroppedReference();
            SInt32 ijoyX = (SInt32)(pControls->GetJoystickAxis(0, iJoystickMoveLeftRight.uValue.u) * fJoystickMoveLRMult.uValue.f);
            SInt32 ijoyY = (SInt32)(pControls->GetJoystickAxis(0, iJoystickMoveFrontBack.uValue.u) * fJoystickMoveFBMult.uValue.f);
            if (ijoyX)
            {
                if (ijoyX > 0)
                    pControls->ForceUserAction(UACTN_SLDRIGHT);
                else if (ijoyX < 0)
                    pControls->ForceUserAction(UACTN_SLDLEFT);
                fPCTurnScale = (float)(abs(ijoyX) * 0.02f);
                if (fPCTurnScale > 1.5f)
                    fPCTurnScale = 1.5f;
            }
            SInt32 absY = abs(ijoyY);
            SInt32 absX = abs(ijoyX);
            if (absY < absX)
            {
                fPCMoveScale = (float)(absX * 0.02f);
                if (ijoyX < 0)
                    icnt |= 4;
                else
                    icnt |= 8;
            }
            else if (ijoyY)
            {
                if (ijoyY < 0)
                    pControls->ForceUserAction(UACTN_FORWARD);
                else if (ijoyY > 0)
                    pControls->ForceUserAction(UACTN_BACK);
                fPCMoveScale = (float)(absY * 0.02f);
            }
#ifdef VIBLIVION_SDL
            else
                fPCMoveScale = 1.0f;   // stick at rest: keys move at full speed, not the stick's last tilt
#endif
            if (fPCMoveScale > 1.0f)
                fPCMoveScale = 1.0f;
#ifdef VIBLIVION_SDL
            // By raw tilt, before the move multipliers (capped under 0.98), so a full push on a round gate runs.
            SInt32 iRawX = pControls->GetJoystickAxis(0, iJoystickMoveLeftRight.uValue.u);
            SInt32 iRawY = pControls->GetJoystickAxis(0, iJoystickMoveFrontBack.uValue.u);
            if (iRawX * iRawX + iRawY * iRawY >= 90 * 90)
#else
            if (absX > 0x62 || absY > 0x62)
#endif
                pControls->ForceUserAction(UACTN_RUN);
#ifdef VIBLIVION_SDL
            // Stick movement runs by tilt alone: Always Run would read a full tilt as Run held and walk.
            if (absX || absY)
            {
                if (pControls->GetUserAction((USERACTIONS)UACTN_RUN, (TOGGLE_FLAGS)TF_PRESSED) || pControls->GetUserAction(UACTN_RUN, TF_NORMAL))
                    icnt |= 0x200;
            }
            else
#endif
            if (this->bAlwaysRun)
            {
                if (!pControls->GetUserAction((USERACTIONS)UACTN_RUN, (TOGGLE_FLAGS)TF_PRESSED) && !pControls->GetUserAction(UACTN_RUN, TF_NORMAL))
                {
                    pControls->ForceUserAction(UACTN_RUN);
                    icnt |= 0x200;
                }
            }
            else if (pControls->GetUserAction((USERACTIONS)UACTN_RUN, (TOGGLE_FLAGS)TF_PRESSED) || pControls->GetUserAction(UACTN_RUN, TF_NORMAL))
                icnt |= 0x200;
            float fspeed = Actor::GetCurrentSpeed() * fPCMoveScale;
            sideVec.x = fspeed * sideVec.x;
            sideVec.y = fspeed * sideVec.y;
            sideVec.z = fspeed * sideVec.z;
            forwardVec.x = fspeed * forwardVec.x;
            forwardVec.y = fspeed * forwardVec.y;
            forwardVec.z = fspeed * forwardVec.z;
            if (!this->bUFOMode)
            {
                if (pControls->GetUserAction((USERACTIONS)UACTN_FORWARD, (TOGGLE_FLAGS)TF_PRESSED) || pControls->GetUserAction(UACTN_FORWARD, TF_NORMAL))
                {
                    currentPos = currentPos + forwardVec;
                    if (!(icnt & 0x200))
                        icnt |= 0x100;
                    icnt |= 1;
                }
                if (pControls->GetUserAction((USERACTIONS)UACTN_BACK, (TOGGLE_FLAGS)TF_PRESSED) || pControls->GetUserAction(UACTN_BACK, TF_NORMAL))
                {
                    currentPos.x = currentPos.x - forwardVec.x;
                    currentPos.y = currentPos.y - forwardVec.y;
                    currentPos.z = currentPos.z - forwardVec.z;
                    if (!(icnt & 0x200))
                        icnt |= 0x100;
                    icnt |= 2;
                }
                if (pControls->GetUserAction((USERACTIONS)UACTN_SLDLEFT, (TOGGLE_FLAGS)TF_PRESSED) || pControls->GetUserAction(UACTN_SLDLEFT, TF_NORMAL))
                {
                    currentPos.x = currentPos.x - sideVec.x;
                    currentPos.y = currentPos.y - sideVec.y;
                    currentPos.z = currentPos.z - sideVec.z;
                    if (!(icnt & 0x200))
                        icnt |= 0x100;
                    icnt |= 4;
                }
                if (pControls->GetUserAction((USERACTIONS)UACTN_SLDRIGHT, (TOGGLE_FLAGS)TF_PRESSED) || pControls->GetUserAction(UACTN_SLDRIGHT, TF_NORMAL))
                {
                    currentPos.x = currentPos.x + sideVec.x;
                    currentPos.y = currentPos.y + sideVec.y;
                    currentPos.z = currentPos.z + sideVec.z;
                    if (!(icnt & 0x200))
                        icnt |= 0x100;
                    icnt |= 8;
                }
            }
            if (pHorse)
            {
                icnt &= 0xFFCF;
                if (icnt & 4)
                {
                    g_fHorseTurnLeftSpeed = iHorseTurnDegreesRampUpPerSecond.uValue.i * afDelta + g_fHorseTurnLeftSpeed;
                    if ((float)iHorseTurnDegreesPerSecond.uValue.i < g_fHorseTurnLeftSpeed)
                        g_fHorseTurnLeftSpeed = (float)iHorseTurnDegreesPerSecond.uValue.i;
                    pHorse->ModHeading(g_fHorseTurnLeftSpeed * -0.017453292519943295f * afDelta * fPCTurnScale);
                    icnt |= 0x10;
                }
                else
                    g_fHorseTurnLeftSpeed = 0.0f;
                if (icnt & 8)
                {
                    g_fHorseTurnRightSpeed = iHorseTurnDegreesRampUpPerSecond.uValue.i * afDelta + g_fHorseTurnRightSpeed;
                    if ((float)iHorseTurnDegreesPerSecond.uValue.i < g_fHorseTurnRightSpeed)
                        g_fHorseTurnRightSpeed = (float)iHorseTurnDegreesPerSecond.uValue.i;
                    pHorse->ModHeading(g_fHorseTurnRightSpeed * 0.017453292519943295f * afDelta * fPCTurnScale);
                    icnt |= 0x20;
                }
                else
                    g_fHorseTurnRightSpeed = 0.0f;
                icnt &= 0xFFF3;
                pHorse->GetCurrentAIProcess()->SetMoveMode((UInt16)icnt);
                if ((icnt & 1) && !(icnt & 0x3E) && pControls->GetUserAction(UACTN_JUMP, TF_PRESSED) && !IsOverEncumbered())
                {
                    if (pHorse->GetCharController()->QCanJump())
                        pHorse->Jump();
                    handled = true;
                }
                pHorse->SetLooking(GetAngleX());
            }
            else
                pCurrentProcess->SetMoveMode((UInt16)icnt);
            UpdateTemp3rdPerson();
            bool bsave3rdPerson = b3rdPerson;
            b3rdPerson = true;
            if (!IsKnockedOut() && !bControlsDisabled && !IsParalyzed() && !GetLifeState() && GetAnimAction() != ANIM_ACTION_STAGGER
                && !pCurrentProcess->GetSitSleepState())
            {
                if (this->eGrabType != PlayerCharacter::GRAB_INVENTORY_DROP && this->eGrabType != PlayerCharacter::GRAB_TELEKINESIS)
                {
                    if (pCurrentProcess->CanAttack() && (!bVanityMode || bAutoVanityMode))
                    {
                        if (CheckUserInputAttacks())
                            handled = true;
                    }
                    else
                    {
                        inextAttack = 0;
                        fpowerTimer = 0.0f;
                    }
                    if ((pControls->GetUserAction((USERACTIONS)UACTN_BLOCK, (TOGGLE_FLAGS)TF_PRESSED) || pControls->GetUserAction(UACTN_BLOCK, TF_NORMAL)) && pCurrentProcess->GetAnimAction() != ANIM_ACTION_BLOCK)
                    {
                        if (g_bCanBowZoom && GetAnimAction() == ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED)
                        {
                            bBowZoomedIn = 1;
                            g_bCanBowZoom = 0;
                            if (!(*SceneGraph::fDefaultFOV.GetFloatPtr() <= (double)fFOV))
                            {
                                double range = *SceneGraph::fDefaultFOV.GetFloatPtr();
                                float span = (float)NiAbs(range - *fArrowFOVZoom.GetFloatPtr());
                                double ratio = (*SceneGraph::fDefaultFOV.GetFloatPtr() - fFOV) / span;
                                ratio = *fArrowFOVTimeChange.GetFloatPtr() * ratio;
                                fBowZoomTimer = (float)(*fArrowFOVTimeStart.GetFloatPtr() + ratio);
                            }
                            else if (*fArrowFOVTimeStart.GetFloatPtr() < fBowZoomTimer)
                                fBowZoomTimer = *fArrowFOVTimeStart.GetFloatPtr();
                        }
                        else
                        {
                            g_bCanBowZoom = 1;
                            if (!bBowZoomedIn && (!bVanityMode || bAutoVanityMode))
                            {
                                Actor::SetBlock(1);
                                handled = true;
                            }
                        }
                    }
                    else if (pControls->GetUserAction((USERACTIONS)UACTN_BLOCK, (TOGGLE_FLAGS)TF_RELEASED) || !pControls->GetUserAction(UACTN_BLOCK, TF_NORMAL))
                    {
                        bBowZoomedIn = 0;
                        if (pCurrentProcess->GetAnimAction() == ANIM_ACTION_BLOCK)
                        {
                            Actor::SetBlock(0);
                            handled = true;
                        }
                    }
                    if (GetSelectedSpell() && pCurrentProcess->CanAttack())
                    {
                        if ((pControls->GetUserAction((USERACTIONS)UACTN_CAST, (TOGGLE_FLAGS)TF_PRESSED) || pControls->GetUserAction(UACTN_CAST, TF_NORMAL)) && GetAnimAction() != ANIM_ACTION_ATTACK
                            && GetAnimAction() != ANIM_ACTION_ATTACK_BOW && GetAnimAction() != ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED && GetAnimAction() != ANIM_ACTION_ATTACK_FOLLOW_THROUGH)
                        {
                            if (pSelectedScroll)
                                CastScroll((TESObjectBOOK*)pSelectedScroll, 0);
                            else if (!g_bCastFailed)
                            {
                                MagicCaster* caster = this;
                                bool castable = caster->CheckCast((MagicItem*)GetSelectedSpell(), 0, 0, 0);
                                caster->CastSpell(GetSelectedSpell(), 0, 0);
                                if (!castable)
                                    g_bCastFailed = 1;
                            }
                            handled = true;
                        }
                        else
                            g_bCastFailed = 0;
                    }
                }
                else
                {
                    inextAttack = 0;
                    fpowerTimer = 0.0f;
                }
                bool bKeysChecked = false;
                if (!pHorse && pControls->GetUserAction(UACTN_JUMP, TF_PRESSED) && !IsOverEncumbered()
                    && !TESAnimGroup::IsPowerAttackAction(GetAnimation()->GetGroup(AGS_RIGHT_ARM)) && GetAnimAction() != ANIM_ACTION_DODGE
                    && (!IsAttacking() || GetSkillLevel(ActorValue::ACROBATICS) > 0))
                {
                    bool canJump = !IsJumping() && !IsSwimming();
                    handled = false;
                    bool bblocking = pControls->GetUserAction(UACTN_BLOCK, TF_NORMAL) != 0;
                    bool blocked = GetBlocked();
                    if (bblocking)
                    {
                        if (!Interface::GetActivateREFR() && GetSkillLevel(ActorValue::ACROBATICS) >= 2 && (UInt16)(icnt | 0xF))
                        {
                            if (!GetCharController()->getState())
                                {
                                    ANIM_GROUP_ENUM eresult = Dodge(icnt);
                                    handled = eresult != 0xFF;
                                }
                        }
                        else if (!blocked && GetCharController()->QCanJump())
                            handled = Jump() != 0;
                    }
                    else if (GetCharController()->QCanJump())
                        handled = Jump() != 0;
                    DestroyMouseSpring();
                    if (canJump && handled)
                    {
                        if (GetCharController()->QCanJump())
                            UseSkill(ActorValue::ACROBATICS, SA_JUMP, 0.0f);
                    }
                    if (handled)
                    {
                        float fencumbrancePercent = (float)(GetActorValue(ActorValue::ENCUMBRANCE) / GetMaxEncumbrance());
                        float cost = GamePlayFormulas::CalcFatigueJump(fencumbrancePercent);
                        if (GetSkillLevel(ActorValue::ACROBATICS) >= 3)
                            cost = cost * *fPerkJumpFatigueExpertMult.GetFloatPtr();
                        if (GetCharController()->QCanJump())
                        {
                            if (cost > 0.0f)
                            {
                                DrainFatigue(-cost);
                                handled = true;
                                QuickKeysMenu::CheckQuickKeys();
                                bKeysChecked = true;
                            }
                        }
                    }
                    handled = true;
                }
                if (!bKeysChecked)
                    QuickKeysMenu::CheckQuickKeys();
            }
            else
            {
                pCurrentProcess->SetMoveMode(0x33F, false);
                if (pCurrentProcess->GetSitSleepState() == SIT_SLEEP_IS_SITTING)
                    QuickKeysMenu::CheckQuickKeys();
                else if (QuickKeysMenu::bMenuVisible)
                    QuickKeysMenu::HideSelectionMenu();
            }
            if (pControls->GetUserAction(UACTN_RESTMENU, TF_PRESSED) && !bControlsDisabled)
            {
                if (idaysinprison)
                    Interface::CreateMessageMenu(sNoWaitInJail.uValue.str, 0, 1, sOk.uValue.str, 0);
                else if (IsPlayerCharacterInCombat(false))
                    Interface::ShowText(sNoWaitInCombat.uValue.str, 0, 1, 2.0f);
                else if (IsTresPassing())
                    Interface::CreateMessageMenu(sNoWaitTrespass.uValue.str, 0, 1, sOk.uValue.str, 0);
                else if (IsAlarmForPlayerCharactaer())
                    Interface::CreateMessageMenu(sNoWaitWhileAlarmSounding.uValue.str, 0, 1, sOk.uValue.str, 0);
                else if (IsPointDeepUnderwater(*((NiPoint3*)&GetLocationOnReference()), GetParentCell(), 0.875f))
                    Interface::CreateMessageMenu(sNoWaitUnderWater.uValue.str, 0, 1, sOk.uValue.str, 0);
                else if (g_processManager.AreHostilActorsNear(pPlayer->GetInterior()))
                    Interface::ShowText(sNoWaitHostilActorsNear.uValue.str, 0, 1, 2.0f);
                else if (pPlayer->GetCharController()->getState() == 1
                    || pPlayer->GetCharController()->getState() == 2)
                    Interface::CreateMessageMenu(sNoWaitInAir.uValue.str, 0, 1, sOk.uValue.str, 0);
                else if (pPlayer->GetParentCell()->GetCantWaitHere())
                    Interface::CreateMessageMenu(sNoWaitInCell.uValue.str, 0, 1, sOk.uValue.str, 0);
                else
                {
                    g_processManager.KillAllProjectiles();
                    Interface::CreateSleepMenu(0);
                }
            }
            if (GetSitSleepState() == SIT_SLEEP_IS_SITTING && pHorse)
            {
                Animation* panim = GetAnimation();
                Animation* phorseanim = pHorse->GetAnimation();
                if (phorseanim && panim)
                    phorseanim->SetTime(panim->GetTime());
                pHorse->Update(afDelta);
            }
            b3rdPerson = true;
            PickAnimations(fPCMoveScale, fPCTurnScale);
            b3rdPerson = bsave3rdPerson;
            if (bIsSleeping)
                PlayerSleep();
            if (!TES::QCollisionDisableFlag() && !bDisablePlayerCollision.uValue.b)
                SetNoCollision(false);
            else
            {
                if (!this->GetNoCollision())
                {
                    bhkCharacterController* pcharacterController = GetCharController();
                    if (pcharacterController)
                    {
                        pcharacterController->SetPosition(currentPos);
                        hkCharacterProxy* object = (hkCharacterProxy*)pcharacterController->phkObject;
                        if (object)
                            object->setLinearVelocity(hkVector4Zero);
                    }
                    SetNoCollision(true);
                }
                float rise = currentPos.z - oldPos.z;
                NiPoint3 next;
                next.x = oldPos.x + 0.0f;
                next.y = 0.0f + oldPos.y;
                next.z = oldPos.z + rise * afDelta;
                SetPosition(next);
            }
            DoNothing();
            pCurrentProcess->Move(this, sideVec);
            CheckBorderRegion();
#ifdef VIBLIVION
            if (imouseX || imouseY || fStickX != 0.0f || fStickY != 0.0f || (icnt & 0xF))
#else
            if (imouseX || imouseY || (icnt & 0xF))
#endif
                handled = true;
            if (pControls->GetUserAction(UACTN_QUICKSAVE, TF_PRESSED))
                pSaveLoadGame->Quicksave();
            if (pControls->GetUserAction(UACTN_QUICKLOAD, TF_PRESSED))
                pSaveLoadGame->Quickload();
            if (pControls->GetUserAction((USERACTIONS)UACTN_TOGGLEPOV, (TOGGLE_FLAGS)TF_PRESSED) || pControls->GetUserAction(UACTN_TOGGLEPOV, TF_NORMAL))
            {
                if (!Interface::GetMenuMode())
                {
                    handled = true;
                    float hold = *fVanityModeDelay.GetFloatPtr();
                    if (!(hold > g_fVanityModeTimer) && !bVanityMode)
                    {
                        bVanityMode = 1;
                        bSnapChaseCamera = true;
                        Show1stPerson(false);
                    }
                    else
                        g_fVanityModeTimer = g_fVanityModeTimer + afDelta;
                }
            }
            else if (pControls->GetUserAction(UACTN_TOGGLEPOV, TF_RELEASED) || (bVanityMode && !bAutoVanityMode))
            {
                if (!(*fVanityModeDelay.GetFloatPtr() <= g_fVanityModeTimer))
                {
                    b3rdPerson ^= 1;
                    bSnapChaseCamera = true;
                    Show1stPerson(!b3rdPerson);
                }
                else if (bVanityMode)
                {
                    bSnapChaseCamera = true;
                    bVanityMode = 0;
                    Show1stPerson(!b3rdPerson);
                }
                g_fVanityModeTimer = 0.0f;
                handled = true;
            }
            if (pControls->GetUserAction(UACTN_ACTIVATE, TF_PRESSED) && !Interface::GetMenuMode() && !bControlsDisabled && !IsParalyzed() && !swimStep)
            {
                TESObjectREFR* pref = Interface::GetActivateREFR();
                if (GetActorValue(ActorValue::INVISIBILITY) > 0)
                    MagicTarget::Dispel(MagicSystem::INVISIBILITY, (MagicCaster*)0);
                bool skip = false;
                if (pref)
                {
                    if (pref->IsProjectile())
                    {
                        ArrowProjectile* parrow = dynamic_cast<ArrowProjectile*>(pref);
                        if (parrow && !parrow->GetState())
                            skip = true;
                    }
                    if (pref->IsActor())
                    {
                        BaseProcess* pprocess = ((Actor*)pref)->GetCurrentAIProcess();
                        if (pprocess->GetFadeState() == BaseProcess::FADE_OUT_DISABLE || pprocess->GetFadeState() == BaseProcess::FADE_OUT_DELETE)
                            skip = true;
                    }
                }
                if (!skip)
                {
                    HUDInfoMenu::SetInfoForRef(0, false, 0);
                    bool bActivated = false;
                    if (pref)
                    {
                        if (pref->Activate(this, 0, 0, 1))
                            bActivated = true;
                        else if (GetHorse() && (pref->GetTeleport() || pref->GetObjectReference()->GetFormType() == ACTI_ID))
                            GetHorse()->Activate(this, 0, 0, 1);
                    }
                    if (!bActivated)
                    {
                        if (pCurrentProcess->GetCurrentFurniture())
                            ((TESObjectREFR*)pCurrentProcess->GetCurrentFurniture())->Activate(this, 0, 0, 1);
                        else if (GetHorse())
                            GetHorse()->Activate(this, 0, 0, 1);
                    }
                }
                handled = true;
            }
            if (bAutoVanityMode)
            {
                if (handled)
                {
                    fautoVanityDelay = 0.0f;
                    bAutoVanityMode = 0;
                    bVanityMode = 0;
                    Show1stPerson(!b3rdPerson);
                }
                else
                {
                    float rad = (float)0.017453292519943295;
                    autoVanityModePos.z = autoVanityModePos.z - *fVanityModeAutoXSpeed.GetFloatPtr() * rad * afDelta;
                    g_fAutoVanityModeAngle = *fVanityModeAutoYSpeed.GetFloatPtr() * rad * afDelta + g_fAutoVanityModeAngle;
                    float* amplitude = fVanityModeAutoYDegrees.GetFloatPtr();
                    autoVanityModePos.x = (float)sin(g_fAutoVanityModeAngle) * *amplitude * rad;
                    if (g_fAutoVanityModeAngle > 6.283185307179586f)
                        g_fAutoVanityModeAngle = (float)(g_fAutoVanityModeAngle - 6.283185307179586f);
                }
            }
            else if (!bVanityMode)
            {
                fautoVanityDelay = handled ? 0.0f : fautoVanityDelay + afDelta;
                if (*fVanityModeAutoDelay.GetFloatPtr() < fautoVanityDelay)
                {
                    autoVanityModePos.z = 0.0f;
                    autoVanityModePos.x = b3rdPerson ? GetAngleX() : 0.0f;
                    bSnapChaseCamera = true;
                    bAutoVanityMode = 1;
                    bVanityMode = 1;
                    if (!b3rdPerson)
                        Show1stPerson(false);
                }
            }
            PlayerCharacter::HandlePhysicsGrab(afDelta);
            if (pPlayerSphere && g_uiPlayerSphereUpdateCount++ < 0x14)
            {
                NiPoint3 offset;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                offset.x = currentPos.x + 64.0f;
                offset.y = currentPos.y + 64.0f;
                offset.z = currentPos.z + 128.0f;
#else
                offset.x = currentPos.x + 64.0;
                offset.y = currentPos.y + 64.0;
                offset.z = currentPos.z + 128.0;
#endif
                pPlayerSphere->SetPosition(offset);
                pPlayerSphere->SetLinearVelocity(NiPoint3::ZERO);
            }
        }
        Interface::ToggleReticle(!bVanityMode && !b3rdPerson && !bAutoVanityMode && !Interface::GetMenuMode());
        if (!IsDead(false) && !IsDying())
            UpdateTimedSystems(g_processManager.GetSystemTimeClock());
        {
            Animation* panim = TESObjectREFR::GetAnimation();
            p1stPersonAnimation->SetMoveSpeed(panim->GetMoveSpeed());
            p1stPersonAnimation->SetAttackSpeed(panim->GetAttackSpeed());
        }
        DoBowZoom(afDelta);
        b3rdPerson = !b3rdPerson;
        Actor::Update(afDelta);
        b3rdPerson = !b3rdPerson;
        Actor::Update(afDelta);
        if (!this->bUFOMode)
            UpdateCamera(0);
        if ((pCurrentProcess->GetKnockState() || IsParalyzed()) && !b3rdPerson)
            ForceTemp3rdPerson();
        if (!b3rdPerson && IsDead(false))
            SetFirstPerson(false);
        TESObjectCELL::UpdateSeenDataForPlayer();
        if (!g_pLastPlayerCell || g_pLastPlayerCell != GetParentCell())
        {
            g_pLastPlayerCell = GetParentCell();
            if (pModelLoader->IsFileQueuedForCell(GetParentCell()))
            {
                tes->ShowLoadingMenu();
                pModelLoader->UpdateQueuedReferencePriorities();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                pModelLoader->LoadQueuedPriority(10, true);
#else
                pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_HIGH);
#endif
            }
        }
        return;
    }
    if (fAiControlTimer > 10.0f)
    {
        if (bAiControlledFromPos && pCurrentProcess->GetSitSleepState() == SIT_SLEEP_IS_SITTING)
        {
            SetAIControlledFromPosition(false);
            pCurrentProcess->SetRunOncePackage(0);
        }
        else if (IsDead(false) || !pCurrentProcess->GetSitSleepState())
        {
            Actor::EndInterruptPackage();
            SetAIControlledToPosition(false);
            pCurrentProcess->SetSitSleepState(this, SIT_SLEEP_NORMAL, 0, 0x7F);
        }
        fAiControlTimer = 0.0f;
        return;
    }
    if (bAiControlledToPos)
    {
        fAiControlTimer = fAiControlTimer + appTimer.GetSeconds();
        if (pCurrentProcess->GetSitSleepState() == SIT_SLEEP_IS_SITTING || pCurrentProcess->GetSitSleepState() == SIT_SLEEP_IS_SLEEPING || !pCurrentProcess->GetPackageThatIsRunning())
        {
            SetAIControlledToPosition(false);
            pCurrentProcess->SetRunOncePackage(0);
            fAiControlTimer = 0.0f;
            return;
        }
    }
    else if (bAiControlledFromPos)
    {
        fAiControlTimer = fAiControlTimer + appTimer.GetSeconds();
        if (!pCurrentProcess->GetSitSleepState())
        {
            SetAIControlledFromPosition(false);
            pCurrentProcess->SetRunOncePackage(0);
            fAiControlTimer = 0.0f;
        }
    }
    Actor::Process(afDelta);
    pCurrentProcess->Move(this, NiPoint3::ZERO);
    if (fPlayerDeathReloadTime.uValue.f > 0.0f)
    {
        if (GetLifeState() != ACTOR_LIFE_STATE_DEAD && GetLifeState() != ACTOR_LIFE_STATE_DYING)
            g_fDeathReloadTime = -1.0f;
        else
        {
            UInt32 now = appTimer.GetTime();
            if (!(0.0f <= g_fDeathReloadTime))
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                g_fDeathReloadTime = (float)(now / 1000.0f + *fPlayerDeathReloadTime.GetFloatPtr());
            if (g_fDeathReloadTime < now / 1000.0f)
#else
                g_fDeathReloadTime = (float)(now / 1000.0 + *fPlayerDeathReloadTime.GetFloatPtr());
            if (g_fDeathReloadTime < now / 1000.0)
#endif
            {
                g_fDeathReloadTime = -1.0f;
                if (pSaveLoadGame->GetMostRecentSaveGame())
                {
                    PauseMenu::Create();
                    LoadgameMenu::Create(0);
                }
                else
                    appMain->bResetGame = 1;
            }
        }
    }
    else if (GetLifeState() == ACTOR_LIFE_STATE_DEAD && !bShowDeathMessage)
    {
        DetachCharController();
        if (pSaveLoadGame->GetMostRecentSaveGame())
            Interface::CreateMessageMenu(sMiscPlayerDeadMessage.uValue.str, DeathMenu, 1, sMiscPlayerDeadLoadOption.uValue.str, sMiscPlayerDeadMenuOption.uValue.str, 0);
        else
            appMain->bResetGame = 1;
        bShowDeathMessage = 1;
    }
    UpdateCamera(0);
    if (pControls->GetUserAction(UACTN_QUICKLOAD, TF_PRESSED) && pSaveLoadGame->Quickload())
        g_fDeathReloadTime = -1.0f;
}

// FUNCTION PC1.2.1 0x0068E0E0 XB1.2.1 0x82447518 PC1.2 0x0068DAD0 PC1.1 0x00677A10 PC1.0 0x00677CA0 XB1.0 ?.
template <>
NiTPointerMap<MagicSystem::EffectID,ActiveEffect * (*)(MagicCaster *,MagicItem *,EffectItem *)>::~NiTPointerMap()
{
    this->RemoveAll();
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00677E70 PC1.0 0x00678100 XB1.0 ?.
// FUNCTION PC1.2.1 0x0068E150 XB1.2.1 0x824474B8 PC1.2 0x0068DB40 PC1.1 0x00677EC0 PC1.0 0x00678150 XB1.0 ?.
template class NiTPointerMap<MagicSystem::EffectID,ActiveEffect * (*)(MagicCaster *,MagicItem *,EffectItem *)>;

// Name src: EXE.
// FUNCTION PC1.2.1 0x00663FC0 XB1.2.1 0x824258E0 PC1.2 0x00663A70 PC1.1 0x00650870 PC1.0 0x00650B00 XB1.0 ?.
// FUNCTION PC1.2.1 0x00663FD0 XB1.2.1 0x82425918 PC1.2 0x00663A80 PC1.1 0x00650880 PC1.0 0x00650B10 XB1.0 ?.
// FUNCTION PC1.2.1 0x00664040 XB1.2.1 0x82425940 PC1.2 0x00663AF0 PC1.1 0x00650800 PC1.0 0x00650A90 XB1.0 ?.
template class NiTMap<unsigned int,unsigned char>;

// FUNCTION PC1.2.1 0x005855B0 XB1.2.1 ? PC1.2 0x00585580 PC1.1 0x00578A60 PC1.0 0x00578C10 XB1.0 ?.
// FUNCTION PC1.2.1 0x005855C0 XB1.2.1 0x822E59C8 PC1.2 0x00585590 PC1.1 0x00578AC0 PC1.0 0x00578C70 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00585A70 XB1.2.1 0x822E57E8 PC1.2 0x00585A40 PC1.1 0x00578F20 PC1.0 0x005790D0 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00585AC0 XB1.2.1 0x822E5860 PC1.2 0x00585A90 PC1.1 0x00578F80 PC1.0 0x00579130 XB1.0 ?.
template class NiTListBase<DFALL<BSStringT<char> >, BSStringT<char> >;

// FUNCTION PC1.2.1 0x00585920 XB1.2.1 0x822E5A20 PC1.2 0x005858F0 PC1.1 0x00578AE0 PC1.0 0x00579000 XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 0x00585F00 XB1.2.1 ? PC1.2 0x00585ED0 PC1.1 0x00579400 PC1.0 0x005795B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00585FB0 XB1.2.1 0x822E58E8 PC1.2 0x00585F80 PC1.1 0x0057A8B0 PC1.0 0x0057AA60 XB1.0 ?.

// FUNCTION PC1.2.1 0x006AA660 XB1.2.1 ? PC1.2 0x006AA020 PC1.1 0x00694F20 PC1.0 0x00694C60 XB1.0 ?.
template class NiTPointerListBase<DFALL<unsigned int>,unsigned int>;

template class NiTList<unsigned int>;

// FUNCTION PC1.2.1 0x006AC000 XB1.2.1 0x8246DA20 PC1.2 0x005897F0 PC1.1 0x006927A0 PC1.0 0x006925A0 XB1.0 ?.

#if OBLIVION_VERSION >= OBLIVION_1_1_425
#endif

// FUNCTION PC1.2.1 0x006A9070 XB1.2.1 ? PC1.2 0x006A8BA0 PC1.1 0x00690B40 PC1.0 0x00690AB0 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int>,AudioManager::SoundMessage *>;

// FUNCTION PC1.2.1 0x006A9080 XB1.2.1 0x8246D808 PC1.2 0x006A8BB0 PC1.1 0x00690B70 PC1.0 0x00690AE0 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, AudioManager::SoundMessage * >;

// FUNCTION PC1.2.1 0x0065DEA0 XB1.2.1 ? PC1.2 0x0065D950 PC1.1 0x006507E0 PC1.0 0x00650A70 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0065DDC0 XB1.2.1 ? PC1.2 0x0065D870 PC1.1 0x0064AE80 PC1.0 0x0064B0F0 XB1.0 ?.
template class NiTMapBase<DFALL<unsigned char>,unsigned int,unsigned char>;

// FUNCTION PC1.2.1 0x0065DEC0 XB1.2.1 0x82425818 PC1.2 0x0065D970 PC1.1 0x006508A0 PC1.0 0x00650B30 XB1.0 ?.
template class NiTMapBase<DFALL<unsigned char >, unsigned int, unsigned char >;

// FUNCTION PC1.2.1 0x006640B0 XB1.2.1 0x82425880 PC1.2 0x00663B60 PC1.1 0x006538D0 PC1.0 0x00653B60 XB1.0 ?.
template class NiTMap<unsigned int, unsigned char >;

// FUNCTION PC1.2.1 0x004BCBE0 XB1.2.1 ? PC1.2 0x004BC900 PC1.1 0x004B3D90 PC1.0 0x004B3ED0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,TESBoundObject *,DISTANT_3D_DATA *>;

// FUNCTION PC1.2.1 0x004BCC30 XB1.2.1 0x821F1C18 PC1.2 0x004BC950 PC1.1 0x004B3EB0 PC1.0 0x004B3FF0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, TESBoundObject *, DISTANT_3D_DATA * >;

// FUNCTION PC1.2.1 0x006AA390 XB1.2.1 ? PC1.2 0x006A9E70 PC1.1 0x00692700 PC1.0 0x00692500 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,int,NiPointer<NiAVObject> >;

// FUNCTION PC1.2.1 0x006AA560 XB1.2.1 0x8246D7A0 PC1.2 0x006A9F20 PC1.1 0x00692760 PC1.0 0x00692560 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, int, NiPointer<NiAVObject > >;

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x006AA370 XB1.2.1 ? PC1.2 0x006A9E50 PC1.1 0x006926E0 PC1.0 0x008616C0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,int,TESGameSound *>;

// FUNCTION PC1.2.1 0x006AA530 XB1.2.1 0x8246D738 PC1.2 0x006A9EF0 PC1.1 0x00692720 PC1.0 0x00692520 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, int, TESGameSound * >;

// FUNCTION PC1.2.1 0x006AA4D0 XB1.2.1 ? PC1.2 0x006A9E90 PC1.1 0x00694F70 PC1.0 0x00694CB0 XB1.0 ?.
template NiTPointerListBase<NiTPointerAllocator<UInt32>, AudioManager::SoundMessage * >::~NiTPointerListBase();

// FUNCTION PC1.2.1 0x006AA6D0 XB1.2.1 0x82468010 PC1.2 0x006AA090 PC1.1 0x006927C0 PC1.0 0x006925C0 XB1.0 ?.

// FUNCTION PC1.2.1 0x004BCDE0 XB1.2.1 0x821F1C80 PC1.2 0x004BCB00 PC1.1 0x004B4220 PC1.0 0x004B4360 XB1.0 ?.
template class NiTPointerMap<TESBoundObject *, DISTANT_3D_DATA * >;

// FUNCTION PC1.2.1 0x006ABC10 XB1.2.1 ? PC1.2 0x006AB5F0 PC1.1 0x00694B70 PC1.0 0x006948A0 XB1.0 ?.
template <>
NiTPointerMap<int, NiPointer<NiAVObject > >::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x006ABBA0 XB1.2.1 ? PC1.2 0x006AB580 PC1.1 0x00694AE0 PC1.0 0x00694810 XB1.0 ?.
template <>
NiTPointerMap<int, TESGameSound * >::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x006ADE30 XB1.2.1 0x8246D3A8 PC1.2 0x006AD810 PC1.1 0x00694B50 PC1.0 0x00694880 XB1.0 ?.
template class NiTPointerMap<int, NiPointer<NiAVObject > >;

// FUNCTION PC1.2.1 0x006ADE10 XB1.2.1 0x8246D330 PC1.2 0x006AD7F0 PC1.1 0x00694AC0 PC1.0 0x006947F0 XB1.0 ?.
template class NiTPointerMap<int, TESGameSound * >;

// Current and maximum encumbrance; negative modifiers raise the maximum.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065DFA0 XB1.2.1 0x8240B998 PC1.2 0x0065DA50 PC1.1 0x0064B010 PC1.0 0x0064B2A0 XB1.0 ?.
void PlayerCharacter::GetInventoryEncumbrance(float& afCurrentEncumbrance, float& afMaxEncumbrance)
{
    float fbaseEncumbrance = GetMaxEncumbrance();
    float fweightInContainer = GetWeightInContainer();
    float fMaxMod = GetModifier(MAGIC, ActorValue::ENCUMBRANCE);
    float fMod = GetModifier(SCRIPTS, ActorValue::ENCUMBRANCE);
    float fScriptMod = GetModifier(GAME, ActorValue::ENCUMBRANCE);
    float fmodifiers = fMod + fMaxMod + fScriptMod;
    if (fmodifiers >= 0.0f)
    {
        afCurrentEncumbrance = fmodifiers + fweightInContainer;
        afMaxEncumbrance = fbaseEncumbrance;
        return;
    }
    afCurrentEncumbrance = fweightInContainer;
    fmodifiers = -fmodifiers;
    afMaxEncumbrance = fmodifiers + fbaseEncumbrance;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065F910 XB1.2.1 ? PC1.2 0x0065F3C0 PC1.1 0x00649430 PC1.0 0x006496C0 XB1.0 ?.
void PlayerCharacter::Setup3rdPerson3D(NiAVObject* ap3rdPerson3D, bool abCull3rdPerson3D)
{
    ap3rdPerson3D->SetName("Player");
    if (abCull3rdPerson3D)
        ap3rdPerson3D->SetAppCulled(true);
    p3rdPersonCamera = ap3rdPerson3D->GetObjectByName("Camera01");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00668030 XB1.2.1 ? PC1.2 0x00667AE0 PC1.1 0x00651240 PC1.0 0x006514D0 XB1.0 ?.
void PlayerCharacter::ResetSkillUsage()
{
    for (SInt32 i = 0; i < 0x15; i++)
    {
        ActorValue::Index uiSkill = ActorValue::ToActorValue(ActorValue::SKILL, i);
        if (ActorValue::IsSkill(uiSkill))
            fSkillUsage[ActorValue::ToArrayIndex(ActorValue::SKILL, uiSkill)] = 0.0f;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00668440 XB1.2.1 0x82415880 PC1.2 0x00667EF0 PC1.1 0x00651640 PC1.0 0x006518C0 XB1.0 ?.
void PlayerCharacter::LevelUpAttribute(ActorValue::Index aiWhichAttribute)
{
    if (!ActorValue::IsAttribute(aiWhichAttribute))
        return;
    SInt32 iattributeValue = GetBaseActorValue(aiWhichAttribute);
    SInt32 iCount = GetAttributeSkillCount(aiWhichAttribute);
    iattributeValue += GamePlayFormulas::GetLevelUpBonusMult(iCount);
    if (iattributeValue > 100)
        iattributeValue = 100;
    PlayerCharacter::SetActorValue(aiWhichAttribute, iattributeValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006608F0 XB1.2.1 ? PC1.2 0x006603A0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PlayerCharacter::SetIsAMurderer()
{
    cMurder = 1;
    IncNumCrimes(TESPackage::CRIME_TYPE_MURDER, 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00663740 XB1.2.1 0x824244C8 PC1.2 0x006631F0 PC1.1 0x0064F6E0 PC1.0 0x0064F970 XB1.0 ?.
void PlayerCharacter::HavokActivateDroppedReference()
{
    if (DroppedRefList.IsEmpty())
        return;
    BSSimpleList<TESObjectREFR*>* pPrev = &DroppedRefList;
    BSSimpleList<TESObjectREFR*>* pNode = pPrev;
    while (pNode)
    {
        if (pNode->IsEmpty())
            break;
        TESObjectREFR* pref = pNode->m_item;
        if (pref && pref->Get3D())
        {
            bhkWorld::Activate(pref->Get3D(), true, true, false);
            DroppedRefList.Remove(pref);
            pref->iFormFlags &= 0xFFBFFFFF;
            pNode = pPrev->m_pkNext;
        }
        else
        {
            pPrev = pNode;
            pNode = pNode->m_pkNext;
        }
    }
}

// Collision filter info of a world object view.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 GetPhantomFilterInfo(bhkShapePhantom* apObject)
{
    hkWorldObject* pObject = (hkWorldObject*)apObject->phkObject;
    const hkCollidable* pCollidable = pObject ? pObject->getCollidable() : 0;
    return pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00662C70 XB1.2.1 0x824213C8 PC1.2 0x00662720 PC1.1 0x0064F280 PC1.0 0x0064F510 XB1.0 ?.
void PlayerCharacter::RemoveQueuedEnchantment(TESBoundObject* apObject, ExtraDataList* apExtra)
{
    UInt8 ucType = apObject->GetFormType();
    if ((ucType == 0x14 || ucType == 0x16) && QueuedWornEnchantments)
    {
        TESEnchantableForm* penchantable = dynamic_cast<TESEnchantableForm*>(apObject);
        EnchantmentItem* penchantment = penchantable ? penchantable->GetFormEnchanting() : 0;
        if (penchantment)
        {
            if (IsSpellTarget(penchantment))
                Dispel(apObject, false);
            this->QueuedWornEnchantments->Remove(apObject);
            if (this->QueuedWornEnchantments->IsEmpty())
            {
                delete this->QueuedWornEnchantments;
                this->QueuedWornEnchantments = 0;
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0066A5E0 XB1.2.1 0x82421660 PC1.2 0x0066A090 PC1.1 0x00653780 PC1.0 0x00653A10 XB1.0 ?.
void PlayerCharacter::Setup3rdPersonCameraCaster()
{
    if (!pCameraCaster || !GetParentCell())
        return;
    TESObjectCELL* pCell = GetParentCell();
    bhkWorld* pWorld;
    if (pCell->GetInterior())
        pWorld = (bhkWorld*)pCell->GetExtra()->GetBHKWorld();
    else
        pWorld = TESObjectCELL::ExteriorWorld();
    if (this->pCameraCaster->GetWorld() == pWorld)
        return;
    pCell = GetParentCell();
    if (pCell->GetInterior())
        this->pCameraCaster->Add((bhkWorld*)pCell->GetExtra()->GetBHKWorld());
    else
        this->pCameraCaster->Add(TESObjectCELL::ExteriorWorld());
}

// Name src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006632A0 XB1.2.1 0x82423CE8 PC1.2 0x00662D50 PC1.1 0x0064A7A0 PC1.0 0x0064AA10 XB1.0 ?.
void PlayerCharacter::SaveInitialState()
{
    if (pInitialStateBuffer)
    {
        Warning(" PlayerCharacter::SaveInitialState(): Attempting to save player's initial state when the initial state buffer already exists.");
        return;
    }
    UInt32 iflags = pSaveLoadGame->GetChangeFlags(this, 0);
    UInt16 isize = GetSaveSize(iflags);
    pInitialStateBuffer = pSaveLoadGame->CreateBuffer(isize + 4);
    SaveGameData(&iflags, 4);
    pSaveLoadGame->SetUseNumericIDArray(0);
    SaveGame(iflags);
    pSaveLoadGame->SetUseNumericIDArray(1);
    pSaveLoadGame->SetBufferPointer(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00666B50 XB1.2.1 ? PC1.2 0x00666600 PC1.1 0x0064F830 PC1.0 0x0064FAC0 XB1.0 ?.
void PlayerCharacter::ResetShapeCasterInfo()
{
    bhkCharacterController* pcon = GetCharController();
    if (pcon)
    {
        bhkShapePhantom* pObject = pcon->GetShapePhantom();
        pCameraCaster->SetPlayerGroup(pObject ? GetPhantomFilterInfo(pObject) >> 16 : 0);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065FB30 XB1.2.1 0x82415430 PC1.2 0x0065F5E0 PC1.1 0x0064C200 PC1.0 0x0064C490 XB1.0 ?.
void PlayerCharacter::CheckIncrementedSkillAdvanceCount()
{
    if (iSkillAdvanceCount % iLevelUpSkillCount.uValue.i == 0)
    {
        if (!pAttributeSkillCounts)
            pAttributeSkillCounts = new BSSimpleList<AttributeSkillCounts*>;
        pAttributeSkillCounts->AddHead(new AttributeSkillCounts);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006637C0 XB1.2.1 0x82424718 PC1.2 0x00663270 PC1.1 0x0064FDB0 PC1.0 0x00650040 XB1.0 ?.
void PlayerCharacter::EnableTorchLight()
{
    bool b1stperson = Get3D(false)->GetAppCulled();
    BipedAnim* ptorchbiped = GetBiped(b1stperson);
    if (ptorchbiped && ptorchbiped->GetParentBone(BIPED_BONE_TORCH))
        BSShaderManager::GetShadowSceneNode(0)->FindAndCullLight(ptorchbiped->GetParentBone(BIPED_BONE_TORCH), false);
    ptorchbiped = GetBiped(!b1stperson);
    if (ptorchbiped && ptorchbiped->GetParentBone(BIPED_BONE_TORCH))
        BSShaderManager::GetShadowSceneNode(0)->FindAndCullLight(ptorchbiped->GetParentBone(BIPED_BONE_TORCH), true);
    SetLight((NiPointLight*)(b1stperson ? sp1stPersonLight : sp3rdPersonLight));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00663AA0 XB1.2.1 0x82424BA0 PC1.2 0x00663550 PC1.1 0x00650090 PC1.0 0x00650320 XB1.0 ?.
void PlayerCharacter::AdjustEffectSettingList(BSSimpleList<EffectSetting*>* apEffects)
{
    TESActorBase* pbase = GetActorBase(0);
    if (pbase)
    {
        BSSimpleList<SpellItem*>* pplayerSpells = pbase->GetSpellList();
        BSSimpleList<EffectSetting*>* premoveList = 0;
        if (pplayerSpells && apEffects)
        {
            BSSimpleList<EffectSetting*>* peffectSettingList = apEffects;
            do
            {
                if (peffectSettingList->IsEmpty())
                    break;
                EffectSetting* psetting = peffectSettingList->m_item;
                peffectSettingList = peffectSettingList->m_pkNext;
                UInt32 total = 0;
                UInt32 unusable = 0;
                BSSimpleList<SpellItem*>* plist = pplayerSpells;
                do
                {
                    if (plist->IsEmpty())
                        break;
                    SpellItem* pspell = plist->m_item;
                    plist = plist->m_pkNext;
                    if (pspell && pspell->HasEffect(psetting->GetEffectID(), ActorValue::ACTOR_VALUE_COUNT))
                    {
                        total++;
                        if (pspell->GetSpellType() != MagicSystem::POWER
                            && pspell->GetSpellType() != MagicSystem::LESSER_POWER)
                        {
                            bool bCanCast = GetSkillLevel(pspell->GetAssociatedSkill()) >= (SInt32)pspell->GetLevel();
                            if (!bCanCast)
                                unusable++;
                        }
                    }
                } while (plist);
                if (unusable == total)
                {
                    if (!premoveList)
                        premoveList = new BSSimpleList<EffectSetting*>;
                    if (psetting)
                        premoveList->AddHead(psetting);
                }
            } while (peffectSettingList);
            if (premoveList)
            {
                BSSimpleList<EffectSetting*>* node = premoveList;
                do
                {
                    if (node->IsEmpty())
                        break;
                    apEffects->Remove(node->m_item);
                    node = node->m_pkNext;
                } while (node);
                premoveList->RemoveAll();
                delete premoveList;
            }
        }
    }
}

// GLOBAL PC1.2.1 0x00B388F0 XB1.2.1 0x82A738BC PC1.2 0x00B388F0 PC1.1 0x00AF7EF0 PC1.0 0x00ADEF78 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMaxPotionsExceeded;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006665E0 XB1.2.1 0x82420290 PC1.2 0x00666090 PC1.1 0x00653470 PC1.0 0x00653700 XB1.0 ?.
bool PlayerCharacter::AddEatDrinkItem(MagicItem* apItem)
{
    bool result = true;
    if (apItem->GetSpellType() == MagicSystem::POTION)
    {
        SInt32 imaxPotions = MagicFormulas::GetMaxPotionCount(GetActorValue(ActorValue::ALCHEMY));
        if (GetCurrentPotionCount() < imaxPotions)
        {
            EatDrinkItems->AddHead(apItem);
            CastAlchemy(apItem, true);
        }
        else
        {
            Interface::CreateMessageMenu(sMaxPotionsExceeded.uValue.str, 0, 1, sOk.uValue.str, 0);
            result = false;
        }
    }
    else
        CastAlchemy(apItem, true);
    if (result)
        StartSpell(apItem);
    return result;
}

// Enchantment of a bound object, as TESEnchantableForm::GetFormEnchanting.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline EnchantmentItem* PlayerCharacter_GetEnchantment(TESBoundObject* apObject)
{
    TESEnchantableForm* pEnchantable = dynamic_cast<TESEnchantableForm*>(apObject);
    return pEnchantable ? pEnchantable->GetFormEnchanting() : 0;
}

// Number of potions in effect: the queued ones plus each active alchemy item, counted once per
// effect it carries, up to the potion limit.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006623D0 XB1.2.1 0x82420360 PC1.2 0x00661E80 PC1.1 0x0064EBF0 PC1.0 0x0064EE80 XB1.0 ?.
SInt32 PlayerCharacter::GetCurrentPotionCount()
{
    SInt32 isum = 0;
    SInt32 imaxPotions = MagicFormulas::GetMaxPotionCount(GetActorValue(ActorValue::ALCHEMY));
    for (BSSimpleList<MagicItem*>* plist = EatDrinkItems; plist && !plist->IsEmpty(); plist = plist->m_pkNext)
    {
        if (plist->m_item && plist->m_item->GetSpellType() == MagicSystem::POTION)
            isum++;
    }
    MagicItem** ppotions = (MagicItem**)_alloca(imaxPotions * sizeof(MagicItem*));
    UInt32* peffectCounts = (UInt32*)_alloca(imaxPotions * sizeof(UInt32));
    if (!ppotions || !peffectCounts)
        return isum;
    for (SInt32 j = 0; j < imaxPotions; j++)
    {
        ppotions[j] = 0;
        peffectCounts[j] = 0;
    }
    BSSimpleList<ActiveEffect*>* peffects = GetActiveEffectList();
    for (; peffects && !peffects->IsEmpty(); peffects = peffects->m_pkNext)
    {
        MagicItem* pspell = peffects->m_item ? peffects->m_item->GetSpell() : 0;
        if (!pspell || pspell->GetSpellType() != MagicSystem::POTION)
            continue;
        if (this->EatDrinkItems->IsInList(pspell))
            continue;
        bool bdone = false;
        for (SInt32 i = 0; i < imaxPotions; i++)
        {
            if (bdone)
                break;
            if (!ppotions[i])
            {
                ppotions[i] = pspell;
                peffectCounts[i] = 1;
                isum++;
                bdone = true;
            }
            else if (ppotions[i] == pspell && peffectCounts[i] < ppotions[i]->ItemsInList())
            {
                peffectCounts[i]++;
                bdone = true;
            }
        }
    }
    return isum;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00662D10 XB1.2.1 0x82421560 PC1.2 0x006627C0 PC1.1 0x0064F320 PC1.0 0x0064F5B0 XB1.0 ?.
void PlayerCharacter::CastQueuedEnchantments()
{
    if (!QueuedWornEnchantments)
        return;
    BSSimpleList<TESBoundObject*>* plist = this->QueuedWornEnchantments;
    while (plist && !plist->IsEmpty())
    {
        if (plist->GetItem())
        {
            EnchantmentItem* penchantment = PlayerCharacter_GetEnchantment(plist->m_item);
            if (penchantment)
                CastWornEnchantment(penchantment, plist->m_item, 0);
        }
        plist = plist->m_pkNext;
    }
    this->QueuedWornEnchantments->RemoveAll();
    delete this->QueuedWornEnchantments;
    this->QueuedWornEnchantments = 0;
}

// GLOBAL PC1.2.1 0x00B37708 XB1.2.1 ? PC1.2 0x00B37708 PC1.1 0x00AF66D0 PC1.0 0x00ADDB58 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fStatsHealthLevelMult;
// GLOBAL PC1.2.1 0x00B14EA8 XB1.2.1 ? PC1.2 0x00B14EA8 PC1.1 0x00AFDF14 PC1.0 0x00AE47B4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bTrackLevelUps;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065FBB0 XB1.2.1 0x82415518 PC1.2 0x0065F660 PC1.1 0x0064C280 PC1.0 0x0064C510 XB1.0 ?.
void PlayerCharacter::ResetAttributeSkillCount()
{
    if (pAttributeSkillCounts)
    {
        if (pAttributeSkillCounts->ItemsInList() == 1)
        {
            delete pAttributeSkillCounts->m_item;
            pAttributeSkillCounts->RemoveHead();
        }
        else
        {
            BSSimpleList<AttributeSkillCounts*>* plist = pAttributeSkillCounts;
            while (plist->m_pkNext)
                plist = plist->m_pkNext;
            AttributeSkillCounts* pcount = plist->m_item;
            if (pcount)
            {
                pAttributeSkillCounts->Remove(pcount);
                delete pcount;
            }
        }
    }
    else
        pAttributeSkillCounts = new BSSimpleList<AttributeSkillCounts*>;
    if (pAttributeSkillCounts->IsEmpty())
        pAttributeSkillCounts->AddHead(new AttributeSkillCounts());
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066C3E0 XB1.2.1 0x82415908 PC1.2 0x0066BEA0 PC1.1 0x006598D0 PC1.0 0x00659B30 XB1.0 ?.
void PlayerCharacter::LevelUp(ActorValue::Index aiAttribute1, ActorValue::Index aiAttribute2, ActorValue::Index aiAttribute3)
{
    LevelUpAttribute(aiAttribute1);
    LevelUpAttribute(aiAttribute2);
    LevelUpAttribute(aiAttribute3);
    // 1.2 change: the selected spell and scroll are cleared around the level change and then restored.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    MagicItem* pspell = GetSelectedSpell();
    TESObjectBOOK* pscroll = pSelectedScroll;
    SetSelectedSpell(0);
    if (pSelectedScroll)
        SetSelectedSpell(0);
    pSelectedScroll = 0;
    SetSelectedSpell(0);
#endif
    GetActorBase(0)->SetLevel(GetActorBase(0)->GetLevel() + 1);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (pspell)
        SetSelectedSpell(pspell);
    if (pscroll)
        SetSelectedScroll(pscroll);
#endif
    ResetAttributeSkillCount();
    SInt32 aiSpecial = 0;
    SInt32 icount = 0;
    while (icount < iLevelUpSkillCount.Int())
    {
        if ((SInt8)iSpecializationCount[aiSpecial] > 0)
            iSpecializationCount[aiSpecial]--;
        ++icount;
        ++aiSpecial;
        if (aiSpecial > 3)
            aiSpecial = 0;
    }
    iSkillAdvanceCount -= iLevelUpSkillCount.uValue.i;
    ResetSkillLevels();
    iNumberTraining = 0;
    if (iSkillAdvanceCount < iLevelUpSkillCount.uValue.i)
        bReadyToLevelUp = false;
    TESActorBase* pBase = (TESActorBase*)GetObjectReference();
    if (pBase)
    {
        UInt8 ucEndurance = pBase->GetAttributeValue(ActorValue::ENDURANCE);
        pBase->SetHealth((SInt32)((SInt32)pBase->GetHealth() + fStatsHealthLevelMult.uValue.f * ucEndurance));
    }
    pDataHandler->UpdateAutoCalcNPCs();
    g_processManager.InitActorLeveledItems();
    if (bTrackLevelUps.uValue.b)
        ExportProgressData();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0066A400 XB1.2.1 0x82359C58 PC1.2 0x00669EB0 PC1.1 0x00653530 PC1.0 0x006537C0 XB1.0 ?.
void PlayerCharacter::SetBirthSign(BirthSign* apsign)
{
    if (pBirthSign)
    {
        for (BSSimpleList<SpellItem*>* plist = pBirthSign->GetSpellList(); plist && plist->m_item; plist = plist->m_pkNext)
            RemoveSpell(plist->m_item);
    }
    MagicTarget::UpdateTarget(0.0f);
    pBirthSign = (BirthSign*)apsign;
    if (apsign)
    {
        for (BSSimpleList<SpellItem*>* plist = apsign->GetSpellList(); plist && plist->m_item; plist = plist->m_pkNext)
            AddSpell(plist->m_item);
    }
    ComputeSkillAdvancesInChargen();
}

// Minimum skill for the player to know a starting spell of that school.
// GLOBAL PC1.2.1 0x00B37A70 XB1.2.1 0x82A72A3C PC1.2 0x00B37A70 PC1.1 0x00AF66F0 PC1.0 0x00ADD9A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iPCStartSpellSkillLevel;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006645C0 XB1.2.1 0x82413310 PC1.2 0x00664070 PC1.1 0x00650B00 PC1.0 0x00650D90 XB1.0 ?.
void PlayerCharacter::SetPlayerStartSpells()
{
    TESActorBase* pbase = GetActorBase(false);
    if (!pbase)
        return;
    BSSimpleList<SpellItem*>* pplayerspells = pbase->GetSpellList();
    if (!pplayerspells)
        return;
    EffectSettingCollection::ClearKnownEffects();
    BSSimpleList<SpellItem*>* plist = pplayerspells;
    BSSimpleList<SpellItem*>* plastlist = 0;
    do
    {
        BSSimpleList<SpellItem*>* next = plist->m_pkNext;
        if (!next && !plist->m_item)
            break;
        SpellItem* pspell = plist->m_item;
        if (pspell->data.iFlags & SpellItem::PC_STARTSPELL)
        {
            if (plastlist)
            {
                plastlist->Remove(pspell);
                plist = plastlist->m_pkNext;
            }
            else if (next)
            {
                plist->m_pkNext = next->m_pkNext;
                plist->m_item = next->m_item;
                delete next;
            }
            else
                plist->m_item = 0;
        }
        else
        {
            plastlist = plist;
            plist = next;
        }
    } while (plist);
    plist = pplayerspells;
    do
    {
        if (plist->IsEmpty())
            break;
        SpellLearned(plist->m_item);
        plist = plist->m_pkNext;
    } while (plist);
    for (plist = (BSSimpleList<SpellItem*>*)pDataHandler->GetSpellItemList(); plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        SpellItem* pspell = plist->m_item;
        if ((pspell->data.iFlags & SpellItem::PC_STARTSPELL) && !pspell->GetSpellType())
        {
            UInt32 spellskill = pspell->GetAssociatedSkill();
            SInt32 iskilllevel = GetActorValue((ActorValue::Index)spellskill);
            if (iskilllevel >= iPCStartSpellSkillLevel.uValue.i)
                AddSpell(pspell);
        }
    }
}

// Poison message box strings.
// GLOBAL PC1.2.1 0x00B388B0 XB1.2.1 ? PC1.2 0x00B388B0 PC1.1 0x00AF8388 PC1.0 0x00ADF9B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sPoisonNoWeaponMessage;
// GLOBAL PC1.2.1 0x00B388B8 XB1.2.1 ? PC1.2 0x00B388B8 PC1.1 0x00AF7B2C PC1.0 0x00ADEB50 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sPoisonAlreadyPoisonedMessage;
// GLOBAL PC1.2.1 0x00B388C0 XB1.2.1 ? PC1.2 0x00B388C0 PC1.1 0x00AF7A54 PC1.0 0x00ADE7B8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sPoisonConfirmMessage;
// GLOBAL PC1.2.1 0x00B388C8 XB1.2.1 ? PC1.2 0x00B388C8 PC1.1 0x00AF7778 PC1.0 0x00ADE7F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sPoisonBowConfirmMessage;
// GLOBAL PC1.2.1 0x00B388D0 XB1.2.1 ? PC1.2 0x00B388D0 PC1.1 0x00AF8460 PC1.0 0x00ADF520 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sPoisonStaffsNotAllowedMessage;
extern SettingT<GameSettingCollection> sYes;
// GLOBAL PC1.2.1 0x00B38BA8 XB1.2.1 ? PC1.2 0x00B38BA8 PC1.1 0x00AF7738 PC1.0 0x00ADEFB8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sQuickKeyUsedString;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066A490 XB1.2.1 0x82420F08 PC1.2 0x00669F40 PC1.1 0x00653630 PC1.0 0x006538C0 XB1.0 ?.
void PlayerCharacter::CheckPoisonWeapon(AlchemyItem* apPoison)
{
    char acText[256];
    if (!apPoison)
        return;
    ItemChange* pweaponItem = pCurrentProcess->GetCurrentWeapon(true);
    TESObjectWEAP* pweapon = pweaponItem ? dynamic_cast<TESObjectWEAP*>(pweaponItem->GetContainerObject()) : 0;
    if (!pweapon)
    {
        Interface::CreateMessageMenu(sPoisonNoWeaponMessage.uValue.str, PlayerCharacter::PoisonWeapon, 1, sOk.uValue.str, 0);
        return;
    }
    if (pweaponItem->GetPoison())
    {
        Interface::CreateMessageMenu(sPoisonAlreadyPoisonedMessage.uValue.str, PlayerCharacter::PoisonWeapon, 1, sOk.uValue.str, 0);
        return;
    }
    if ((UInt8)pweapon->GetWeaponType() == WEAPON_STAFF)
    {
        Interface::CreateMessageMenu(sPoisonStaffsNotAllowedMessage.uValue.str, PlayerCharacter::PoisonWeapon, 1, sOk.uValue.str, 0);
        return;
    }
    pPendingPoison = apPoison;
    sprintf(acText, "%s%s?", (UInt8)pweapon->GetWeaponType() == WEAPON_MARKSMAN_BOW ? sPoisonBowConfirmMessage.uValue.str : sPoisonConfirmMessage.uValue.str, pweapon->GetFullName());
    Interface::CreateMessageMenu(acText, PlayerCharacter::PoisonWeapon, 2, sYes.uValue.str, sNo.uValue.str, 0);
}

// Message box callback of the poison question.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00666890 XB1.2.1 0x82421098 PC1.2 0x00666340 PC1.1 0x0064F130 PC1.0 0x0064F3C0 XB1.0 ?.
void PlayerCharacter::PoisonWeapon()
{
    if (!pPlayer->pPendingPoison)
        return;
    if (Interface::GetMessageMenuResult() == 2)
    {
        char acText[260] = "";
        const char* pSuffix = sQuickKeyUsedString.uValue.str;
        AlchemyItem* pPoison = pPlayer->pPendingPoison;
        TESFullName* pName = dynamic_cast<TESFullName*>((TESForm*)pPoison);
        sprintf(acText, "%s %s", pName ? pName->GetFullName() : "", pSuffix);
        Interface::ShowNotify(acText, 2.0f, 0, 0);
        ItemChange* pweaponItem = pPlayer->pCurrentProcess->GetCurrentWeapon(true);
        if (pweaponItem && dynamic_cast<TESObjectWEAP*>(pweaponItem->GetItemChangeObject()))
        {
            pweaponItem->SetPoison(pPlayer->pPendingPoison);
            pPlayer->RemoveItem(pPlayer->pPendingPoison, 0, 1, 0, 0, 0, 0, 0, 1, 0);
            InventoryMenu::UpdateList();
        }
    }
    pPlayer->pPendingPoison = 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065FDA0 XB1.2.1 0x82416E48 PC1.2 0x0065F850 PC1.1 0x0064C5C0 PC1.0 0x0064C850 XB1.0 ?.
bool PlayerCharacter::FindClosestJailData()
{
    float fbestdist = FLT_MAX;
    TESObjectREFR* pbestref = 0;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 do not skip disabled markers.
    BSSimpleList<TESObjectREFR*>* plist = &JailMarkerList;
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        TESObjectREFR* pref = (TESObjectREFR*)plist->m_item;
        PathLow temppath;
        if (temppath.BuildLowPathForActor(pPlayer, pref->GetLocationOnReference(), pref->GetParentCell(), pref->GetWorldSpace()))
        {
            float flen = temppath.CalcTotalLowPathLength(pPlayer);
            if (flen < fbestdist)
            {
                fbestdist = flen;
                pbestref = pref;
            }
        }
        plist = plist->m_pkNext;
    }
#else
    for (BSSimpleList<TESObjectREFR*>* plist = &JailMarkerList; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        TESObjectREFR* pref = (TESObjectREFR*)plist->m_item;
        if (pref->GetDisabled())
            continue;
        if (Script::IsPendingDisabledReference(pref))
            continue;
        PathLow temppath;
        if (temppath.BuildLowPathForActor(pPlayer, pref->GetLocationOnReference(), pref->GetParentCell(), pref->GetWorldSpace()))
        {
            float flen = temppath.CalcTotalLowPathLength(pPlayer);
            if (flen < fbestdist)
            {
                fbestdist = flen;
                pbestref = pref;
            }
        }
    }
#endif
    pPrisonMarker = pbestref;
    if (pbestref)
    {
        TESObjectREFR* pinsideprison = pbestref->GetTeleport()->GetLinkedDoor();
        if (pinsideprison)
        {
            TESObjectCELL* pprisoncell = pinsideprison->GetParentCell();
            if (pprisoncell)
            {
                PlayerCharacter::pPrisonContainer = pprisoncell->GetFirstRefr((TESObject*)pStolenGoods, true);
                if (PlayerCharacter::pPrisonContainer)
                    return true;
            }
        }
    }
    return false;
}

// Worn equipment slots checked for the enchantment.
// GLOBAL PC1.2.1 0x00B14E60 XB1.2.1 ? PC1.2 0x00B14E60 PC1.1 0x00AD566C PC1.0 0x00AC007C XB1.0 ?. Name src: inferred
UInt32 g_auiWornEnchantmentSlots[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 13 };

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0066FD90 XB1.2.1 0x8240E0D0 PC1.2 0x0066F850 PC1.1 0x00658F20 PC1.0 0x00659180 XB1.0 ?.
bool PlayerCharacter::CenterOnCell(char* apCellID, TESObjectCELL* apCellIn)
{
    Interface::AboutToChangeCells();
    if (!apCellIn)
        apCellIn = pDataHandler->GetCellByEditorID(apCellID);
    if (pExteriorCellLoader)
        pExteriorCellLoader->CancelAllCellLoads();
    if (pDistantLODLoader)
        pDistantLODLoader->CancelAllCellLoads();
    if (!apCellIn)
    {
        SInt32 ix = 0;
        SInt32 iy = 0;
        TESWorldSpace* pworld = pDataHandler->GetExtCellDataFromFileByEditorID(apCellID, ix, iy);
        if (!pworld)
            return false;
        apCellIn = pworld->LoadCell(ix, iy);
    }
    else if (!apCellIn->GetInterior())
    {
        TESWorldSpace* pworld = apCellIn->GetWorldSpace();
        if (pworld)
            pworld->LoadCell(apCellIn->GetDataX(), apCellIn->GetDataY());
    }
    if (!apCellIn)
        return false;
    NiPoint3 pos;
    NiPoint3 rot = NiPoint3::ZERO;
    apCellIn->GetCOCPlacementInfo(pos, rot);
    PositionPlayer(pos, rot, apCellIn, 1);
    if (!apCellIn->GetInterior())
    {
        float z;
        tes->GetLandHeight(pos, z);
        pos.z = z >= 0.0f ? z : 0.0f;
        SetPosition(pos);
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00670CA0 XB1.2.1 0x8241B120 PC1.2 0x00670760 PC1.1 0x0065A4F0 PC1.0 0x0065A740 XB1.0 ?.
void PlayerCharacter::PayFine(bool bmove)
{
    if (!bmove)
    {
        InventoryChanges* pinventory = m_Extra.GetContainerChanges();
        pinventory->RemoveGold(this, (SInt32)GetCrimeGold(), 0);
        if (IsTresPassing())
            this->m_Extra.RemoveTrespassPackage();
        ModCrimeGold(GetCrimeGold() * -1.0f);
        g_processManager.StopCombatandAlarmonActor(this, 0);
        btransporting = 1;
        FindClosestJailData();
        if (PlayerCharacter::pPrisonContainer)
        {
            pinventory->RemoveStolenItems(this, PlayerCharacter::pPrisonContainer, 0);
            Interface::UpdateInventory(0);
        }
        g_processManager.RemoveAllCrimesforAnActor(this);
        return;
    }
    this->btransporting = 0;
    if (!pPrisonMarker)
        return;
    if (pExteriorCellLoader)
        pExteriorCellLoader->CancelAllCellLoads();
    if (pDistantLODLoader)
        pDistantLODLoader->CancelAllCellLoads();
    TESWorldSpace* pjailworld = 0;
    SInt32 icellx = 0;
    SInt32 icelly = 0;
    TESObjectCELL* pjailcell = ((TESObjectREFR*)pPrisonMarker)->GetParentCell();
    if (!pjailcell)
    {
        pjailworld = ((TESObjectREFR*)pPrisonMarker)->GetWorldSpace();
        if (!pjailworld)
            return;
        icellx = FastFloatToInt(((TESObjectREFR*)pPrisonMarker)->GetLocationOnReference().x) >> 12;
        icelly = FastFloatToInt(((TESObjectREFR*)pPrisonMarker)->GetLocationOnReference().y) >> 12;
        pjailcell = pjailworld->LoadCell(icellx, icelly);
        if (!pjailcell)
            return;
    }
    if (GetHorse() || GetRider())
        GetOffHorseQuick();
    GetOutofFurnitureQuick();
    TESObjectREFR* pInsideprison = ((TESObjectREFR*)pPrisonMarker)->GetTeleport()->GetLinkedDoor();
    DoorTeleportData* ptel = pInsideprison->GetTeleport();
    if (!ptel)
        return;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.0/1.1 keep the marker's cell instead of the linked door's.
    if (!ptel->GetTeleportCell())
    {
        SInt32 ixvalue = FastFloatToInt(ptel->GetTeleportPosition().x) >> 12;
        SInt32 iyvalue = FastFloatToInt(ptel->GetTeleportPosition().y) >> 12;
        if (ixvalue != icellx || icelly != iyvalue)
            pjailcell = pjailworld->LoadCell(ixvalue, iyvalue);
    }
    else
        pjailcell = ptel->GetTeleportCell();
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    pPlayer->PositionPlayer(ptel->GetTeleportPosition(), ptel->GetTeleportRotation(), ptel->GetTeleportCell(), 1);
#else
    const NiPoint3* pRot = &ptel->GetTeleportRotation();
    pPlayer->PositionPlayer(ptel->GetTeleportPosition(), *pRot, pjailcell, 1);
#endif
    g_processManager.MoveActorsToJailMarker((TESObjectREFR*)pPrisonMarker, 0, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00662AA0 XB1.2.1 0x824211D8 PC1.2 0x00662550 PC1.1 0x0064A2A0 PC1.0 0x0064A510 XB1.0 ?.
bool PlayerCharacter::GetWornEnchantmentTime(MagicItem* apEnchantment, float& afRemainingTime, float& afTotalTime)
{
    EnchantmentItem* pgivenEnchantment = dynamic_cast<EnchantmentItem*>(apEnchantment);
    if (pgivenEnchantment && pgivenEnchantment->data.eCastingType == MagicSystem::CONSTANT_EFFECT)
    {
        InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(this, GetActorBase(0));
        for (UInt32 i = 0; i < 10; i++)
        {
            ItemChange* pitem = pinventory->GetWornItem((BIPED_OBJECT)g_auiWornEnchantmentSlots[i], 0);
            if (pitem)
            {
                TESEnchantableForm* penchantable = dynamic_cast<TESEnchantableForm*>(pitem->GetContainerObject());
                EnchantmentItem* pitemEnchantment = penchantable ? penchantable->GetFormEnchanting() : 0;
                if (pitemEnchantment == pgivenEnchantment)
                {
                    pitemEnchantment->GetCost(0);
                    float fcurrentCharge = pitem->GetItemCharge();
                    float ftotalCharge = penchantable->GetFormEnchantmentAmount();
                    float fdrainRate = MagicFormulas::CalcConstantEffectEnchantmentDrain(pitemEnchantment->GetCost(this));
                    if (fdrainRate == 0.0f)
                        fdrainRate = ftotalCharge;
                    float fTotal = ftotalCharge / fdrainRate;
                    afTotalTime = fTotal;
                    if (fcurrentCharge >= 0.0f)
                        afRemainingTime = fcurrentCharge / fdrainRate;
                    else
                        afRemainingTime = fTotal;
                    return true;
                }
            }
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0066C200 XB1.2.1 0x82414E08 PC1.2 0x0066BCC0 PC1.1 0x00654D30 PC1.0 0x00654FB0 XB1.0 ?.
void PlayerCharacter::CalculateSkillAdvancementUses()
{
    float uses;
    SetMiscStat(MSL_SKILL_INCREASES, 0);
    ResetAttributeSkillCount();
    ComputeSkillAdvancesInChargen();
    ResetSkillUsage();
    memset(iSpecializationCount, 0, sizeof(iSpecializationCount));
    for (SInt32 i = 12; i < 33; i++)
    {
        uses = pchargenskilluses[ActorValue::ToArrayIndex(ActorValue::SKILL, (ActorValue::Index)i)];
        while (uses > 0.0f)
        {
            float step;
            if (uses > 1.0f)
            {
                step = 1.0f;
                uses = uses - 1.0f;
            }
            else
            {
                step = uses;
                uses = 0.0f;
            }
            if (GetBaseActorValue((ActorValue::Index)i) < 100)
            {
                TESSkill* pskill = pDataHandler->GetSkill(ActorValue::ToArrayIndex(ActorValue::SKILL, (ActorValue::Index)i));
                if (pskill)
                {
                    float cur = 0.0f;
                    if (ActorValue::IsSkill((ActorValue::Index)i))
                        cur = fSkillUsage[ActorValue::ToArrayIndex(ActorValue::SKILL, (ActorValue::Index)i)];
                    float exp = cur + step;
                    float stored = exp;
                    if (stored < 0.0f)
                        stored = 0.0f;
                    if (ActorValue::IsSkill((ActorValue::Index)i))
                        this->fSkillUsage[ActorValue::ToArrayIndex(ActorValue::SKILL, (ActorValue::Index)i)] = stored;
                    float needed = 1.0f;
                    if (GetClass())
                    {
                        ActorValue::Index skillValue = pskill->GetIndex();
                        float value = 1.0f;
                        if (ActorValue::IsSkill(skillValue))
                            value = fSkillAdvancementUses[ActorValue::ToArrayIndex(ActorValue::SKILL, skillValue)];
                        needed = value;
                    }
                    if (exp > needed)
                        AdvanceSkill(pskill, 0, false);
                }
                Interface::UpdateActorValue((ActorValue::Index)i);
            }
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065E900 XB1.2.1 0x82411368 PC1.2 0x0065E3B0 PC1.1 0x0064B710 PC1.0 0x0064B9A0 XB1.0 ?.
void PlayerCharacter::ForceBowHold()
{
    Animation* panim = TESObjectREFR::GetAnimation();
    Animation* panim1stPerson = p1stPersonAnimation;
    if (panim && panim1stPerson && pCurrentProcess->IsCurrentWeaponBow() && pCurrentProcess->GetWeaponDrawn() && panim->GetGroupAction(AGS_RIGHT_ARM) == AGA_ATTACK_SWITCH)
    {
        panim->SkipUpdate(AGS_RIGHT_ARM);
        panim1stPerson->SkipUpdate(AGS_RIGHT_ARM);
    }
}

// Counts a level-up increase of an attribute in the newest pAttributeSkillCounts entry.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006648D0 XB1.2.1 0x82415760 PC1.2 0x00664380 PC1.1 0x0064C370 PC1.0 0x0064C600 XB1.0 ?.
void PlayerCharacter::AdvanceAttributeSkillCount(ActorValue::Index aiWhichAttribute)
{
    if (!pAttributeSkillCounts)
        pAttributeSkillCounts = new BSSimpleList<AttributeSkillCounts*>;
    if (pAttributeSkillCounts->IsEmpty())
        pAttributeSkillCounts->AddHead(new AttributeSkillCounts());
    AttributeSkillCounts* pcounts = (AttributeSkillCounts*)pAttributeSkillCounts->m_item;
    if (pcounts)
        pcounts->IncrementCount(aiWhichAttribute);
}

// Level-up increase counted for an attribute in the newest unk5B4 entry.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00664970 XB1.2.1 0x82416988 PC1.2 0x00664420 PC1.1 0x0064C410 PC1.0 0x0064C6A0 XB1.0 ?.
SInt32 PlayerCharacter::GetAttributeSkillCount(ActorValue::Index auiAttribute)
{
    AttributeSkillCounts* pEntry = 0;
    SInt32 iResult = 0;
    if (!pAttributeSkillCounts)
    {
        pAttributeSkillCounts = new BSSimpleList<AttributeSkillCounts*>;
        pEntry = new AttributeSkillCounts();
        pAttributeSkillCounts->AddHead(pEntry);
    }
    else
    {
        for (BSSimpleList<AttributeSkillCounts*>* node = pAttributeSkillCounts; node; node = node->m_pkNext)
        {
            if (node->IsEmpty())
                break;
            pEntry = node->m_item;
        }
    }
    if (pEntry)
        iResult = pEntry->GetCount(auiAttribute);
    return iResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00664A20 XB1.2.1 ? PC1.2 0x006644D0 PC1.1 0x0064C4D0 PC1.0 0x0064C760 XB1.0 ?.
SInt32 PlayerCharacter::GetLevelUpBonus(ActorValue::Index aiWhichAttribute)
{
    SInt32 iResult = 1;
    if (ActorValue::IsAttribute(aiWhichAttribute))
        iResult = GamePlayFormulas::GetLevelUpBonusMult(GetAttributeSkillCount(aiWhichAttribute));
    return iResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065DA20 XB1.2.1 ? PC1.2 0x0065D4D0 PC1.1 0x00649AA0 PC1.0 0x00649D10 XB1.0 ?.
void PlayerCharacter::CheckPlayerGreetFlag()
{
    if (bGreetingPlayer && fGreetTimer > 5.0f)
    {
        bGreetingPlayer = false;
        fGreetTimer = 0.0f;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00668CC0 XB1.2.1 0x82416AC8 PC1.2 0x00668770 PC1.1 0x00651830 PC1.0 0x00651AC0 XB1.0 ?.
void PlayerCharacter::UpdatePlayer3d()
{
    if (!pCurrentProcess->Get3DUpdateFlag() && Interface::GetInventoryMenuVisible())
        RecloneInventory3D();
    this->pCurrentProcess->Update3dModel(this);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00664D70 XB1.2.1 0x82418B20 PC1.2 0x00664820 PC1.1 0x0064CB50 PC1.0 0x0064CDE0 XB1.0 ?.
void PlayerCharacter::RecursiveReadyInventoryNode(NiNode* apNode)
{
    if (!apNode)
        return;
    NiTimeController* pcont = apNode->GetControllers();
    while (pcont)
    {
        NiTimeController* pnext = pcont->GetNext();
        if (!pcont->IsKindOf(&NiTransformController::ms_RTTI))
            apNode->RemoveController(pcont);
        pcont = pnext;
    }
    apNode->m_spCollisionObject = 0;
    if (apNode->GetCollisionObject() && apNode->GetCollisionObject()->GetSceneGraphObject() != apNode)
        apNode->GetCollisionObject()->SetSceneGraphObject(apNode);
    for (UInt32 n = 0; n < apNode->GetArrayCount(); n++)
    {
        NiAVObject* pobj = apNode->GetAt(n);
        if (pobj)
        {
            pobj->SetAppCulled(false);
            NiNode* pnode = pobj->IsNode();
            if (pnode)
                RecursiveReadyInventoryNode(pnode);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006606F0 XB1.2.1 ? PC1.2 0x006601A0 PC1.1 0x00649AD0 PC1.0 0x00649D40 XB1.0 ?.
void PlayerCharacter::ModPlayerGreetTimer()
{
    if (bGreetingPlayer)
        fGreetTimer = appTimer.GetSeconds() + fGreetTimer;
}

// Rebuilds the inventory player model, keeping the current animation section.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00664E60 XB1.2.1 0x82418C08 PC1.2 0x00664910 PC1.1 0x0064CC40 PC1.0 0x0064CED0 XB1.0 ?.
void PlayerCharacter::RecloneInventory3D()
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    if (!spInventoryPC || !pCurrentProcess || !pim || !pim->GetPlayer3D() || pim->GetPlayer3D()->GetAppCulled())
        return;
    UInt16 sanimGroup = pInventoryAnimation->GetGroup(AGS_LOWER_BODY);
    UInt32 eaction = pInventoryAnimation->GetGroupAction(AGS_LOWER_BODY);
    NiControllerSequence* pSequence = (NiControllerSequence*)pInventoryAnimation->GetCurrentSequence(AGS_LOWER_BODY);
    float ftime = pInventoryAnimation->GetTime();
    ftime += pSequence->GetOffset();
    pim->ReturnPlayerModel();
    pim->StealPlayerModel();
    if ((UInt16)sanimGroup == pInventoryAnimation->GetGroup(AGS_LOWER_BODY))
        pInventoryAnimation->ForceSection(AGS_LOWER_BODY, sanimGroup, (ANIM_GROUP_ACTION)eaction, ftime, -1);
    Animation* panim = GetAnimation(!b3rdPerson);
    panim->UpdateMovement(this);
    NiNode* pobj = (NiNode*)Get3D();
    if (!this->b3rdPerson)
        pobj = (NiNode*)pobj->GetAt(0);
    InitLightingPropertyPtr(pobj);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00660450 XB1.2.1 0x82419CB8 PC1.2 0x0065FF00 PC1.1 0x0064D050 PC1.0 0x0064D2E0 XB1.0 ?.
void PlayerCharacter::SetActiveQuest(TESQuest* apActiveQuest)
{
    if (apActiveQuest != pActiveQuest)
    {
        pActiveQuest = apActiveQuest;
        if (apActiveQuest)
            apActiveQuest->UpdateCurrentTargetList(&listQuestTargets);
        else
            listQuestTargets.RemoveAll();
    }
    else if (pActiveQuest && !pActiveQuest->ValidateTargetList(&listQuestTargets))
        pActiveQuest->UpdateCurrentTargetList(&listQuestTargets);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00665260 XB1.2.1 0x82419DC8 PC1.2 0x00664D10 PC1.1 0x0064D0C0 PC1.0 0x0064D350 XB1.0 ?.
void PlayerCharacter::CheckForQuestTargetUpdate(TESObjectREFR* apMovingRef)
{
    if (apMovingRef == pPlayer)
    {
        if (pPlayerMapMarkerSpace)
            CalcPlayerWorldMapMarkerDoor();
        bForceQuestTargetUpdate = 1;
    }
    if (!pActiveQuest)
        return;
    if (this->bForceQuestTargetUpdate || !pActiveQuest->ValidateTargetList(&listQuestTargets))
    {
        pActiveQuest->UpdateCurrentTargetList(&listQuestTargets);
        this->bForceQuestTargetUpdate = 0;
    }
    BSSimpleList<TESQuestTarget*>* pList = &listQuestTargets;
    while (pList)
    {
        TESQuestTarget* pTarget = pList->m_item;
        if (!pTarget || this->bForceQuestTargetUpdate)
            break;
        pList = pList->m_pkNext;
        TESObjectREFR* ptargref = pTarget->GetReference(true);
        if (ptargref == apMovingRef)
            this->bForceQuestTargetUpdate = 1;
        if (ptargref && ptargref->HasContainer())
        {
            TESContainer* pCont = ptargref->HasContainer();
            if (pCont)
            {
                InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(ptargref, pCont);
                if (pinventory)
                {
                    UInt32 refID = ptargref->GetFormID();
                    if (pinventory->HasObjectId(refID))
                        this->bForceQuestTargetUpdate = 1;
                }
            }
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00660530 XB1.2.1 ? PC1.2 0x0065FFE0 PC1.1 0x0064D1A0 PC1.0 0x0064D430 XB1.0 ?.
SInt32 PlayerCharacter::GetNumberActorsInCombat()
{
    if (pPlayerCombatList)
        iNumberActorsInCombat = pPlayerCombatList->ItemsInList();
    else
    {
        BSSimpleList<TESObjectREFR*>* plist = g_processManager.IsActorTargetingREFinPackage(this, PTYPE_COMBAT, 0);
        if (plist)
            iNumberActorsInCombat = plist->ItemsInList();
        else
            iNumberActorsInCombat = 0;
    }
    return iNumberActorsInCombat;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00664320 XB1.2.1 0x82411100 PC1.2 0x00663DD0 PC1.1 0x0064B5C0 PC1.0 0x0064B850 XB1.0 ?.
void PlayerCharacter::SetLastKnownGoodPosition()
{
    TESObjectREFR* pSource = this;
    if (pHorseRider)
        pSource = this->pHorseRider;
    LastKnownGoodPosition = pSource->GetData()->Location;
    if (GetParentCell() && GetParentCell()->GetWorldSpace())
        pLastKnownGoodLocation = (TESForm*)GetParentCell()->GetWorldSpace();
    else
        this->pLastKnownGoodLocation = (TESForm*)GetParentCell();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066A3D0 XB1.2.1 ? PC1.2 0x00669E80 PC1.1 0x00653500 PC1.0 0x00653790 XB1.0 ?.
void PlayerCharacter::TrainPlayer(TESSkill* pskill)
{
    AdvanceSkill(pskill, 1, true);
    iNumberTraining++;
    IncMiscStat(MSL_TRAINING_SESSIONS, 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065D9E0 XB1.2.1 ? PC1.2 0x0065D490 PC1.1 0x00649A60 PC1.0 0x00649CD0 XB1.0 ?.
bool PlayerCharacter::IsAlarmForPlayerCharactaer()
{
    bool result = false;
    void* pList = g_processManager.IsActorTargetingREFinPackage(this, PTYPE_ALARM, 0);
    if (pList)
        result = true;
    delete pList;
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0066A670 XB1.2.1 0x82423178 PC1.2 0x0066A120 PC1.1 0x00653810 PC1.0 0x00653AA0 XB1.0 ?.
void PlayerCharacter::DestroyMouseSpring()
{
    bhkMouseSpringAction* pAction = spGrabSpring;
    if (pAction)
    {
        TESObjectCELL* pcell = GetParentCell();
        bhkWorld* pw;
        if (pcell)
        {
            if (pcell->GetInterior())
                pw = (bhkWorld*)pcell->GetExtra()->GetBHKWorld();
            else
                pw = (bhkWorld*)TESObjectCELL::spExteriorWorld;
        }
        else
            pw = 0;
        spGrabSpring->Remove();
        pw->MarkForWrite();
        hkUnaryAction* pHkAction = spGrabSpring ? (hkUnaryAction*)spGrabSpring->phkObject : 0;
        hkEntity* pEntity = pHkAction ? pHkAction->getEntity() : 0;
        if (pEntity)
            pEntity->activate();
        pw->UnMarkForWrite();
    }
    spGrabSpring = 0;
    eGrabType = PlayerCharacter::GRAB_NONE;
    pGrabbedObject = 0;
}

// Message box callback asking to reload after death.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00663270 XB1.2.1 0x82423C40 PC1.2 0x00662D20 PC1.1 0x0064A730 PC1.0 0x0064A9A0 XB1.0 ?.
void PlayerCharacter::DeathMenu()
{
    bShowDeathMessage = 0;
    SInt8 ucButton = Interface::GetMessageMenuResult();
    if (ucButton == 1)
        pSaveLoadGame->LoadMostRecentSaveGame();
    else if (ucButton == 2)
        appMain->bResetGame = 1;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0065D650 XB1.2.1 ? PC1.2 0x0065D100 PC1.1 0x00649630 PC1.0 0x006498A0 XB1.0 ?.
UInt8 GetVanityMode()
{
    return bVanityMode;
}

// Requests a return to the main menu.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00662ED0 XB1.2.1 ? PC1.2 0x00662980 PC1.1 0x0064A480 PC1.0 0x0064A6F0 XB1.0 ?.
void ResetGameCallback()
{
    appMain->bResetGame = 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065D560 XB1.2.1 ? PC1.2 0x0065D010 PC1.1 - PC1.0 - XB1.0 ?.
void PlayerCharacter::ResetSkillLevels()
{
    for (UInt32 i = 0; i < 0x54 / 4; i++)
        fSkillLevels[i] = 0;
}

// Restores the conflicting objects that no longer overlap the player.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00667520 XB1.2.1 0x82425670 PC1.2 0x00666FD0 PC1.1 0x00650750 PC1.0 0x006509E0 XB1.0 ?.
void PlayerCharacter::UpdateConflictingObjects()
{
    // One loop that restarts from the list head after each removal; the two Remove calls are merged by the
    // optimizer after register allocation (which is why `this` lives in a stack slot).
    if (ConflictingObjects.IsEmpty())
        return;
    BSSimpleList<TESObjectREFR*>* plist = &ConflictingObjects;
    while (plist)
    {
        TESObjectREFR* pref = (TESObjectREFR*)plist->m_item;
        NiNode* p3D = (NiNode*)pref->Get3D();
        if (p3D)
        {
            if (!IsConflictingObject(p3D))
            {
                p3D->SetBit(false, 1);
                bhkWorld::EnableCollision(p3D, 1, 1, false);
                ConflictingObjects.Remove(pref);
                if (ConflictingObjects.IsEmpty())
                    return;
                plist = &ConflictingObjects;
                continue;
            }
        }
        else
        {
            ConflictingObjects.Remove(pref);
            if (ConflictingObjects.IsEmpty())
                return;
            plist = &ConflictingObjects;
            continue;
        }
        plist = plist->m_pkNext;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006636B0 XB1.2.1 0x824242B8 PC1.2 0x00663160 PC1.1 0x0064F650 PC1.0 0x0064F8E0 XB1.0 ?.
void PlayerCharacter::CheckGetAwayFromGuards()
{
    BSSimpleList<TESObjectREFR*>* pList = g_processManager.IsActorTargetingREFinPackage(pPlayer, PTYPE_COMBAT, 0);
    BSSimpleList<TESObjectREFR*>* pNode = pList;
    pPlayer->bBeingChased = false;
    if (!pList)
        return;
    while (pNode)
    {
        if (pNode->GetItem() && pNode->GetItem()->IsActor() && pNode->m_item && ((Actor*)pNode->m_item)->IsActoraGuard())
        {
            pPlayer->bBeingChased = true;
            pList->RemoveAll();
            delete pList;
            return;
        }
        pNode = pNode->m_pkNext;
    }
    pList->RemoveAll();
    delete pList;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006669F0 XB1.2.1 ? PC1.2 0x006664A0 PC1.1 0x0064F5E0 PC1.0 0x0064F870 XB1.0 ?.
bool PlayerCharacter::ToggleFlyCam()
{
    bUFOMode = !bUFOMode;
    if (this->bUFOMode)
    {
        UFOCameraPos = GetLocationOnReference();
        this->UFOCameraPos.z += GetScale() * fEyeHeight;
        fUFOCameraHeading = data.Angle.z;
        fUFOCameraPitch = data.Angle.x;
    }
    return this->bUFOMode;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00663F50 XB1.2.1 0x82425670 PC1.2 0x00663A00 PC1.1 - PC1.0 - XB1.0 ?.
void PlayerCharacter::DisableConflictingObjects()
{
    if (ConflictingObjects.IsEmpty())
        return;
    for (BSSimpleList<TESObjectREFR*>* plist = &ConflictingObjects; plist; plist = plist->m_pkNext)
    {
        TESObjectREFR* pref = (TESObjectREFR*)plist->m_item;
        NiNode* pobj = (NiNode*)pref->Get3D();
        if (pobj)
        {
            pobj->SetAppCulled(true);
            bhkWorld::EnableCollision(pobj, 0, 1, 0);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0066C650 XB1.2.1 0x82416C70 PC1.2 0x0066C110 PC1.1 0x00655620 PC1.0 0x00655880 XB1.0 ?.
void PlayerCharacter::UpdateTemp3rdPerson()
{
    if (bTemp3rdPerson && pCurrentProcess->GetAnimAction() == ANIM_ACTION_NONE && !pCurrentProcess->GetKnockState())
    {
        this->bTemp3rdPerson = false;
        if (bTemp3rdPersonSwitchBack)
            SetFirstPerson(true);
        this->bTemp3rdPersonSwitchBack = false;
    }
}

// GLOBAL PC1.2.1 0x00B38B68 XB1.2.1 ? PC1.2 0x00B38B68 PC1.1 0x00AF8914 PC1.0 0x00ADF2B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNPCModelBeast;
// GLOBAL PC1.2.1 0x00B38B70 XB1.2.1 ? PC1.2 0x00B38B70 PC1.1 0x00AF7698 PC1.0 0x00ADF8F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNPCModel;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00660760 XB1.2.1 0x8241B7D0 PC1.2 0x00660210 PC1.1 0x0064D360 PC1.0 0x0064D5F0 XB1.0 ?.
void PlayerCharacter::InitiateSitSleepPackage(TESObjectREFR* apCurrentFurniture)
{
    SetAIControlledToPosition(true);
    if (pCurrentProcess->GetAnimAction() == ANIM_ACTION_BLOCK)
        Actor::SetBlock(0);
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_TRAVEL);
    ppack->SetMustReachLocation(false);
    ppack->SetMustComplete(true);
    PackageLocation* ploc = new PackageLocation;
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetLocReference(apCurrentFurniture);
    ppack->SetPackageLocation(ploc);
    delete ploc;
    ppack->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_EXPLORE_TRAVEL;
    PutCreatedPackage(ppack, 0, 1);
}

// 1.2 change: queues through the IO task system with a priority and parent task.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00662F60 XB1.2.1 0x82421930 PC1.2 0x00662A10 PC1.1 0x0064A510 PC1.0 0x0064A780 XB1.0 ?.
void PlayerCharacter::QueuePlayerAnims(
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    IO_TASK_PRIORITY aePriority, QueuedFile* apParent
#endif
)
{
    TESBoundObject* pref = GetObjectReference();
    TESNPC* pnpc = (TESNPC*)pref;
    if (pnpc->GetFormRace() && pnpc->GetFormRace()->GetTailModel(SEX_MALE))
        static_cast<TESModel*>(pnpc)->SetModel(sNPCModelBeast.uValue.str);
    else
        static_cast<TESModel*>(pnpc)->SetModel(sNPCModel.uValue.str);
    BSSimpleList<const char*>* pfileList = pModelLoader->BuildKFFileList(sFirstPersonSkeleton.uValue.str, 1);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    pModelLoader->QueueKFList(pfileList, aePriority, apParent, 0);
    delete pfileList;
    pModelLoader->QueueModel(sFirstPersonSkeleton.uValue.str, aePriority, apParent, NiBSLODNode::LOD_MULT_NONE, 0, true, 0);
    pfileList = pModelLoader->BuildKFFileList(TESModel::GetModel(pnpc), 1);
    pModelLoader->QueueKFList(pfileList, aePriority, apParent, 0);
#else
    pModelLoader->QueueModelList((BSSimpleList<char*>*)pfileList, 0, 5, this, true, 0);
    delete pfileList;
    pModelLoader->PrecacheModel(sFirstPersonSkeleton.uValue.str, false, 0xA);
    pfileList = pModelLoader->BuildKFFileList(TESModel::GetModel(pnpc), 1);
    pModelLoader->QueueModelList((BSSimpleList<char*>*)pfileList, 0, 5, this, true, 0);
#endif
    delete pfileList;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006714E0 XB1.2.1 0x82410F60 PC1.2 0x00670FA0 PC1.1 0x0065B800 PC1.0 0x0065BA50 XB1.0 ?.
void PlayerCharacter::CheckBorderRegion()
{
    if (!bEnableBorderRegion.uValue.b || tes->bRunningCellTests || tes->CellTestRunning2())
        return;
    bool bInside = false;
    if (!bInBorderContainedCell)
    {
        if (pBorderRegions)
        {
            TESObjectREFR* pRef = this;
            if (pHorseRider)
                pRef = this->pHorseRider;
            TESRegionPoint testPoint(pRef->GetData()->Location);
            UInt32 uiCount = this->pBorderRegions->GetSize();
            for (UInt32 i = 0; i < uiCount; i++)
            {
                TESRegion* pRegion = this->pBorderRegions->GetAt(i);
                bool bOff = (pRegion->GetFormFlags() >> 5) & 1;
                if (bOff)
                    continue;
                BSSimpleList<TESRegionPointList*>* pNode = pRegion->GetRegionPointLists();
                do
                {
                    if (!pNode || pNode->IsEmpty())
                        break;
                    if (pNode->m_item->IsInsideRegion(&testPoint))
                        bInside = true;
                    pNode = pNode->m_pkNext;
                } while (!bInside);
                if (bInside)
                    break;
            }
        }
        else
        {
            TESWorldSpace* pWorld = GetWorldSpace();
            if (!pWorld || !pWorld->GetHasBorderRegion())
            {
                SetLastKnownGoodPosition();
                return;
            }
        }
        if (!bInside)
        {
            ReturnToLastKnownGoodPosition(false);
            return;
        }
    }
    SetLastKnownGoodPosition();
}

// FUNCTION PC1.2.1 0x005858B0 XB1.2.1 ? PC1.2 0x00585880 PC1.1 0x00578A70 PC1.0 0x00578C20 XB1.0 ?.
template class NiTPointerListBase<DFALL<BSStringT<char> >, BSStringT<char> >;

// FUNCTION PC1.2.1 0x00585910 XB1.2.1 ? PC1.2 0x005858E0 PC1.1 ? PC1.0 ? XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00663EE0 XB1.2.1 ? PC1.2 0x00663990 PC1.1 0x00650290 PC1.0 0x00650520 XB1.0 ?.
void PlayerCharacter::SetLastSpaceForDoor(TESObjectDOOR* apDoor, UInt8 acSpaceIndex)
{
    if (apDoor)
        RandomDoorSpaceMap.SetAt(apDoor->GetFormID(), acSpaceIndex);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065DE60 XB1.2.1 ? PC1.2 0x0065D910 PC1.1 0x00648760 PC1.0 0x006489F0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00664C40 XB1.2.1 0x82417D18 PC1.2 0x006646F0 PC1.1 0x0064CA30 PC1.0 0x0064CCC0 XB1.0 ?.
void PlayerCharacter::PlayInventoryAnimations()
{
    Interface::ToggleReticle(0);
    if (!pInventoryAnimation)
        return;
    if (pInventoryAnimation->SpecialIdleDonePlaying())
    {
        UInt16 sanimGroup = GetAnimGroup(ANIM_GROUP_IDLE, 0, 0);
        if (pInventoryAnimation->GetGroup(AGS_WHOLE_BODY) != (UInt16)sanimGroup || Interface::GetEnteringMenuMode())
            pInventoryAnimation->PlayGroup(sanimGroup, ACTION_START, -1);
        if (pCurrentProcess->GetCurrentTorch(1))
        {
            UInt16 usTorch = GetAnimGroup(ANIM_GROUP_TORCH_IDLE, 0, 0);
            if (TESAnimGroup::GetType(usTorch) == 0x21
                && (pInventoryAnimation->GetGroup(AGS_LEFT_HAND) != (UInt16)usTorch || Interface::GetEnteringMenuMode()))
                pInventoryAnimation->PlayGroup(usTorch, ACTION_START, -1);
        }
    }
    pInventoryAnimation->Update(this, appTimer.GetSeconds(), -1.0f);
    pInventoryAnimation->UpdateMovement(this);
    if (pInventoryWeaponEffect)
    {
        ((MagicShaderHitEffect*)pInventoryWeaponEffect)->Update(appTimer.GetSeconds());
        if (((MagicShaderHitEffect*)pInventoryWeaponEffect)->spParticleNode)
            ((MagicShaderHitEffect*)pInventoryWeaponEffect)->spParticleNode->Update(appTimer.GetSeconds(), false);
    }
}

// Turns the player data at 5B0 on or off; off frees it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065D620 XB1.2.1 0x82416918 PC1.2 0x0065D0D0 PC1.1 0x00649600 PC1.0 0x00649870 XB1.0 ?.
void PlayerCharacter::SetInChargen(bool abflag)
{
    if (!abflag)
    {
        delete pchargenskilluses;
        pchargenskilluses = 0;
    }
    bChargen = abflag;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00664A40 XB1.2.1 0x82416D08 PC1.2 0x006644F0 PC1.1 0x0064C500 PC1.0 0x0064C790 XB1.0 ?.
float PlayerCharacter::SetFOV(float afFOV)
{
    fFOV = afFOV;
    Main::spWorldRoot->SetCameraFOV(fFOV, false);
    BSShaderManager::SetFOV(afFOV);
    return fFOV;
}

// Bow zoom: narrows the camera FOV while an aimed bow is held, widens it back otherwise.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00666670 XB1.2.1 0x82420888 PC1.2 0x00666120 PC1.1 0x0064EE90 PC1.0 0x0064F120 XB1.0 ?.
void PlayerCharacter::DoBowZoom(float afDelta)
{
    if (!bEnableBowZoom.uValue.b)
        return;
    float fDefault;
    float fRate;
    float fMin;
    float fBase;
    fDefault = SceneGraph::fDefaultFOV.uValue.f;
    Controls* input = appMain->GetControls();
    fMin = fArrowFOVZoom.uValue.f;
    fRate = fArrowFOVTimeChange.uValue.f;
    fBase = fArrowFOVTimeStart.uValue.f;
    if (b3rdPerson || bVanityMode)
    {
        if (Main::spWorldRoot->fCurrentFOV != fDefault)
            SetFOV(fDefault);
        return;
    }
    if (pCurrentProcess->GetAnimAction() == ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED)
    {
        if (input->GetUserAction(UACTN_BLOCK, TF_NORMAL))
        {
            if (!bBowZoomedIn || GetSkillLevel(ActorValue::MARKSMAN) < 2)
                return;
            if (!(fBowZoomTimer >= fBase))
                return;
            if (!((double)fFOV > *fArrowFOVZoom.GetFloatPtr()))
                return;
            float fNew = (fBowZoomTimer - fBase) / fRate * (fMin - fDefault) + fDefault;
            if (fNew < fMin)
                fNew = fMin;
            SetFOV(fNew);
            return;
        }
    }
    else if (input->GetUserAction(UACTN_BLOCK, TF_NORMAL) && bBowZoomedIn)
        return;
    if (fFOV < fDefault)
    {
        float fNew = (fDefault - fMin) * (afDelta / fRate) + fFOV;
        if (fNew > fDefault)
            fNew = fDefault;
        SetFOV(fNew);
    }
}

#if defined(XENON) || defined(VIBLIVION_SDL)
// Strongest deflection along one axis across the sources picked by auiSticks (1 left stick, 2 right stick,
// 4 the d-pad value), with the XInput dead zones applied to the sticks. Index 0 of each pair is the Y axis.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211F2C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Controls::GetStickAxes(UInt32 auiSticks, SInt32* apiX, SInt32* apiY)
{
    if (bPadActive)
    {
        if (apiX)
        {
            SInt32 iPad = (auiSticks & 4) ? GetButtonValue(3) : 0;
            SInt32 iLeft = (auiSticks & 1) ? GetButtonValue(21) : 0;
            SInt32 iRight = (auiSticks & 2) ? GetButtonValue(27) : 0;
            if (abs(iLeft) < XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE)
                iLeft = 0;
            if (abs(iRight) < XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE)
                iRight = 0;
            SInt32 iStick = abs(iLeft) <= abs(iRight) ? iRight : iLeft;
            *apiX = abs(iStick) > abs(iPad) ? iStick : iPad;
        }
        if (apiY)
        {
            SInt32 iPad = (auiSticks & 4) ? GetButtonValue(0) : 0;
            SInt32 iLeft = (auiSticks & 1) ? GetButtonValue(18) : 0;
            SInt32 iRight = (auiSticks & 2) ? GetButtonValue(24) : 0;
            if (abs(iLeft) < XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE)
                iLeft = 0;
            if (abs(iRight) < XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE)
                iRight = 0;
            SInt32 iStick = abs(iLeft) <= abs(iRight) ? iRight : iLeft;
            *apiY = abs(iStick) > abs(iPad) ? iStick : iPad;
        }
    }
    else
    {
        *apiX = 0;
        *apiY = 0;
    }
}

// Menu state of a gamepad button: -1 with no pad, 2 pressed this frame, 1 held, 0 released, -1 up.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211F560 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SInt32 Controls::CheckMenuButton(Interface::enumGamepadButtons eAction)
{
#ifndef XENON
    if (!bPadActive)
        return 1;   // keyboard menu keys: the PC stub's answer
#endif
    SInt32 iButton = NUM_BUTTONS;
    SInt32 iButton2 = NUM_BUTTONS;
    switch (eAction)
    {
    case Interface::eButtonA:
        iButton = 10;
        break;
    case Interface::eButtonX:
        iButton = 12;
        break;
    case Interface::eButtonY:
        iButton = 13;
        break;
    case Interface::eButtonStart:
        iButton = 6;
        break;
    case Interface::eButtonLB:
        iButton = 15;
        break;
    case Interface::eButtonRB:
        iButton = 14;
        break;
    case Interface::eButtonDPadUp:
        iButton = 1;
        break;
    case Interface::eButtonDPadDown:
        iButton = 2;
        break;
    case Interface::eButtonDPadLeft:
        iButton = 5;
        break;
    case Interface::eButtonDPadRight:
        iButton = 4;
        break;
    case Interface::eButtonLT:
        iButton = 16;
        break;
    case Interface::eButtonRT:
        iButton = 17;
        break;
    case Interface::eButtonLThumb:
        iButton = 8;
        break;
    case Interface::eButtonRThumb:
        iButton = 9;
        break;
    case Interface::eButtonBack:
    case Interface::eButtonB:
        iButton = 11;
        iButton2 = 7;
        break;
    }
    if (bPadActive)
    {
        UInt32 uiState = 0;
        if (iButton != NUM_BUTTONS)
            uiState = GetButtonStateChecked(iButton);
        if (iButton2 != NUM_BUTTONS)
            uiState |= GetButtonStateChecked(iButton2);
        if (uiState & 8)
            return (uiState & 0x10) ? 2 : 1;
        return (uiState & 1) ? 0 : -1;
    }
    return -1;
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006DA150 XB1.2.1 - PC1.2 F0x00976770 PC1.1 F0x004039F0 PC1.0 F0x00758EC0 XB1.0 -.
SInt32 Controls::CheckMenuButton(Interface::enumGamepadButtons eAction)
{
    return 1;
}
#endif

#if defined(XENON) || defined(VIBLIVION_SDL)
// Drops the pressed/held bits of a gamepad button so later menus do not see the press again.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211F708 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Controls::ClearMenuButton(Interface::enumGamepadButtons eAction)
{
    SInt32 iButton = NUM_BUTTONS;
    switch (eAction)
    {
    case Interface::eButtonA:
        iButton = 10;
        break;
    case Interface::eButtonB:
        iButton = 11;
        break;
    case Interface::eButtonX:
        iButton = 12;
        break;
    case Interface::eButtonY:
        iButton = 13;
        break;
    case Interface::eButtonBack:
        iButton = 7;
        break;
    case Interface::eButtonStart:
        iButton = 6;
        break;
    case Interface::eButtonRB:
        iButton = 14;
        break;
    case Interface::eButtonLB:
        iButton = 15;
        break;
    case Interface::eButtonDPadUp:
        iButton = 1;
        break;
    case Interface::eButtonDPadDown:
        iButton = 2;
        break;
    case Interface::eButtonDPadLeft:
        iButton = 5;
        break;
    case Interface::eButtonDPadRight:
        iButton = 4;
        break;
    case Interface::eButtonLT:
        iButton = 16;
        break;
    case Interface::eButtonRT:
        iButton = 17;
        break;
    case Interface::eButtonLThumb:
        iButton = 8;
        break;
    case Interface::eButtonRThumb:
        iButton = 9;
        break;
    }
    if (!bPadActive)
        return;
    UInt32 uiState = GetButtonStateChecked(iButton);
    if (uiState)
        SetButtonState(iButton, uiState & ~0x18);
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 - PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 -.
void Controls::ClearMenuButton(Interface::enumGamepadButtons eAction)
{
}
#endif

// Whether skill messages are shown.
// Jail marker and the evidence chest of the current arrest.
extern SettingT<GameSettingCollection> sSkillDecreased;
extern SettingT<GameSettingCollection> sSkillIncreased;
extern SettingT<GameSettingCollection> sYour;
extern SettingT<GameSettingCollection> sOk;

// Serves the jail sentence: passes a day per crime gold step, lowers random skills (sneak and security go up),
// returns the confiscated items, moves the player out of the exterior jail door, clears the bounty and reports the
// skill changes.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00670700 XB1.2.1 0x8241A918 PC1.2 0x006701C0 PC1.1 0x0065A010 PC1.0 0x0065A260 XB1.0 ?.
void PlayerCharacter::GoToExteriorJailMarker()
{
    char pstring[2000];
    SetSleeping(idaysinprison * 24, true);
    IncMiscStat(MSL_HOURS_IN_PRISON, this->idaysinprison);
    bsleep = false;
    sprintf(pstring, "\n");
    bShowQuestItemsInInventory = false;
    Sky::GetInstance()->UpdateMoonPhase(false);
    while (IsSleepingorResting())
        pPlayer->PlayerSleep();
    Sky::GetInstance()->UpdateMoonPhase(true);
    float fTempUsage[21];
    for (SInt32 i = 0; i < 21; i++)
        fTempUsage[i] = 0.0f;
    if ((SInt32)idaysinprison > 10)
        idaysinprison = 10;
    while (idaysinprison)
    {
        SInt32 irandom = Random();
        SInt32 iSkill = irandom % 21;
        while (iSkill < 12)
            iSkill += Random() % 10;
        TESSkill* pskill = pDataHandler->GetSkill(ActorValue::ToArrayIndex(ActorValue::SKILL, (ActorValue::Index)iSkill));
        if ((SInt32)GetActorFloatValue((ActorValue::Index)pskill->GetIndex()) > 1)
        {
            if (iSkill != 0x1F && iSkill != 0x1E)
            {
                fTempUsage[ActorValue::ToArrayIndex(ActorValue::SKILL, (ActorValue::Index)iSkill)] -= 1.0;
                SetActorBaseValue(pskill->GetIndex(), GetBaseActorValue(pskill->GetIndex()) - 1);
            }
            else
            {
                SetActorBaseValue(pskill->GetIndex(), GetBaseActorValue(pskill->GetIndex()) + 1);
                fTempUsage[ActorValue::ToArrayIndex(ActorValue::SKILL, (ActorValue::Index)iSkill)] += 1.0;
            }
        }
        --idaysinprison;
    }
    g_processManager.MoveActorsToJailMarker(0, (TESObjectREFR*)pPrisonMarker, true);
    if (PlayerCharacter::pPrisonContainer)
    {
        InventoryChanges* pinventory = ((TESObjectREFR*)PlayerCharacter::pPrisonContainer)->GetExtra()->GetContainerChanges();
        if (pinventory)
            pinventory->RemoveNonStolenItems((TESObjectREFR*)PlayerCharacter::pPrisonContainer, pPlayer);
        Interface::UpdateInventory(0);
    }
    if (pPrisonMarker)
    {
        if (pExteriorCellLoader)
            pExteriorCellLoader->CancelAllCellLoads();
        if (pDistantLODLoader)
            pDistantLODLoader->CancelAllCellLoads();
        SInt32 icellx = 0x7FFFFFFF;
        SInt32 icelly = 0x7FFFFFFF;
        TESWorldSpace* pjailworld = ((TESObjectREFR*)pPrisonMarker)->GetWorldSpace();
        TESObjectCELL* pjailcell = ((TESObjectREFR*)pPrisonMarker)->GetParentCell();
        if (!pjailcell && pjailworld)
        {
            icellx = FastFloatToInt(((TESObjectREFR*)pPrisonMarker)->GetLocationOnReference().x) >> 12;
            icelly = FastFloatToInt(((TESObjectREFR*)pPrisonMarker)->GetLocationOnReference().y) >> 12;
            pjailcell = pjailworld->LoadCell(icellx, icelly);
        }
        if (pjailcell)
        {
            DoorTeleportData* ptel = ((TESObjectREFR*)pPrisonMarker)->GetTeleport()->GetLinkedDoor()->GetTeleport();
            if (ptel)
            {
                if (!ptel->GetTeleportCell())
                {
                    SInt32 ixvalue = FastFloatToInt(ptel->GetTeleportPosition().x) >> 12;
                    SInt32 iyvalue = FastFloatToInt(ptel->GetTeleportPosition().y) >> 12;
                    if (ixvalue != icellx || icelly != iyvalue)
                        pjailcell = pjailworld->LoadCell(ixvalue, iyvalue);
                }
                else
                    pjailcell = ptel->GetTeleportCell();
                const NiPoint3* pRotation = &ptel->GetTeleportRotation();
                const NiPoint3* pPosition = &ptel->GetTeleportPosition();
                pPlayer->PositionPlayer(*pPosition, *pRotation, pjailcell, 1);
            }
        }
    }
    pPlayer->ModCrimeGold(pPlayer->GetCrimeGold() * -1.0);
    idaysinprison = 0;
    PlayerCharacter::pPrisonContainer = 0;
    pPrisonMarker = 0;
    g_processManager.RemoveAllCrimesforAnActor(this);
    for (SInt32 i = 12; i < 0x21; ++i)
    {
        TESSkill* pskill = pDataHandler->GetSkill(ActorValue::ToArrayIndex(ActorValue::SKILL, (ActorValue::Index)i));
        SInt32 iamount = FloatToInt(fTempUsage[ActorValue::ToArrayIndex(ActorValue::SKILL, (ActorValue::Index)i)]);
        if (iamount > 0 || iamount < 0)
        {
            if (i != 0x1F && i != 0x1E)
                sprintf(pstring, "%s %s %s %s by %d.\n", pstring, sYour.String(), pskill->GetSkillName(), sSkillDecreased.String(), -iamount);
            else
                sprintf(pstring, "%s %s %s %s by %d.\n", pstring, sYour.String(), pskill->GetSkillName(), sSkillIncreased.String(), iamount);
        }
    }
    Interface::CreateMessageMenu(pstring, 0, 1, sOk.uValue.str, 0);
    for (BSSimpleList<ActiveEffect*>* peffectList = GetActiveEffectList(); peffectList && !peffectList->IsEmpty(); peffectList = peffectList->m_pkNext)
    {
        ActiveEffect* pactiveEffect = peffectList->m_item;
        if (pactiveEffect->GetEffectItem()->GetEffectSetting()->GetEffectID() == 'GDUS')
            dynamic_cast<SunDamageEffect*>(pactiveEffect)->bDoNotTakeDamageNextUpdate = 1;
    }
}

extern SettingT<GameSettingCollection> iCrimeDaysInPrisonMod;
extern SettingT<GameSettingCollection> sFastTravelHorseatGate;
extern SettingT<INISettingCollection> bSaveOnTravel;

#ifdef XENON
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8240DD30 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void PlayerCharacter::PurgeCellsForTravel(TESObjectREFR* apRef)
{
    if (apRef->GetParentCell() && tes->IsCellLoaded(apRef->GetParentCell(), false))
        return;
    if (pPlayer->GetParentCell())
        pPlayer->GetParentCell()->RemoveReference(pPlayer);
    NiAVObject* p1st3D = sp1stPerson3D;
    if (p1st3D)
    {
        NiNode* pnode = p1st3D->IsNode();
        if (pnode && pnode->GetParent())
            pnode->GetParent()->DetachChild(p1st3D);
    }
    tes->ClearAllCells(false, true);
    TESLandTexture::AttemptFreeAllLandTextures();
    tes->CleanUpUnusedTextures(false);
}
#endif

// Fast travels to a map marker: the horse and the package mount are settled, casting and movement stop, the time
// the run would take passes hour by hour on the loading screen (half with a horse), the actors follow, and the
// player is placed at the marker with the horse brought along or stabled outside.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066F420 XB1.2.1 0x8240D248 PC1.2 0x0066EEE0 PC1.1 0x00658690 PC1.0 0x006588F0 XB1.0 ?.
void PlayerCharacter::FastTravel(TESObjectREFR* apRef)
{
    if (IsOverEncumbered())
        return;
    if (bSaveOnTravel.uValue.b)
        pSaveLoadGame->Autosave();
    pPlayer->btransporting = 1;
    bool bRiding = false;
    Creature* pHorsetoBring;
    if (GetHorse())
    {
        bRiding = true;
        pHorsetoBring = GetHorse();
        if (GetHorse()->IsAnOwner(pPlayer, true))
            pLastRiddenHorse = GetHorse();
    }
    else
    {
        if (this->pLastRiddenHorse && this->pLastRiddenHorse->GetOwner() && !this->pLastRiddenHorse->IsAnOwner(pPlayer, true))
            this->pLastRiddenHorse = 0;
        pHorsetoBring = this->pLastRiddenHorse;
    }
    TESPackage* ppack = pCurrentProcess->GetPackageThatIsRunning();
    if (ppack && pHorsetoBring)
    {
        if (ppack->GetPackType() == 0x16)
        {
            PlaceActorOnHorse(pHorsetoBring);
            bRiding = true;
        }
        else if (ppack->GetPackType() == 0x17)
            GetOffHorseQuick();
    }
    if (this->pLastRiddenHorse && (this->pLastRiddenHorse->IsDead(false) || this->pLastRiddenHorse->GetDisabled() || this->pLastRiddenHorse->GetDelete()))
        this->pLastRiddenHorse = 0;
    if (GetCurrentSpell())
    {
        InterruptCast();
        Animation* panim = TESObjectREFR::GetAnimation();
        UInt32 n = TESAnimGroup::GetType(panim->GetGroup(AGS_LEFT_ARM));
        if (n >= 0x22 && n <= 0x27)
        {
            panim->ClearGroup(AGS_LEFT_ARM, 0.0f);
            panim->Update(this, 0.0f, -1.0f);
            panim->UpdateMovement(this);
        }
        panim = p1stPersonAnimation;
        n = TESAnimGroup::GetType(panim->GetGroup(AGS_LEFT_ARM));
        if (n >= 0x22 && n <= 0x27)
        {
            panim->ClearGroup(AGS_LEFT_ARM, 0.0f);
            panim->Update(this, 0.0f, -1.0f);
            panim->UpdateMovement(this);
        }
    }
    ClearMoveMode(0x800);
    GetCharController()->eWantState = HK_CHARACTER_ON_GROUND;
    if (GetHorse())
    {
        GetHorse()->ClearMoveMode(0x800);
        GetHorse()->GetCharController()->eWantState = HK_CHARACTER_ON_GROUND;
    }
    GetOutofFurnitureQuick();
    float ftotaldist = 0.0f;
    NiPoint3 lastcoord;
    lastcoord.x = pPlayer->GetLocationOnReference().x;
    lastcoord.y = pPlayer->GetLocationOnReference().y;
    lastcoord.z = pPlayer->GetLocationOnReference().z;
    PlaceHorseAtMarker(apRef, ftotaldist, lastcoord);
    PathLow temppath;
    if (temppath.BuildLowPathForActor(pPlayer, apRef->GetLocationOnReference(), apRef->GetParentCell(), apRef->GetWorldSpace()))
        ftotaldist = temppath.CalcTotalLowPathLength(pPlayer);
    TESGlobal* ptimescale = (TESGlobal*)TESForm::GetFormByNumericID(0x3A);
    double dDistance = ftotaldist;
    float ftime = dDistance / pPlayer->GetRunSpeed();
    ftime = ftime / 3600.0f;
    float fScale = ptimescale->GetValue();
    ftime = fScale * ftime;
    if (bRiding)
        ftime = ftime * 0.5f;
    iSleepTime = (SInt32)ftime;
    bIsSleeping = 0;
    tes->ShowLoadingMenu(true, false, apRef);
    if (iSleepTime)
    {
        SInt32 itotalSleepTime = iSleepTime;
        float fSectionPercentage[4];
        fSectionPercentage[0] = 0.2f;
        fSectionPercentage[1] = 0.1f;
        fSectionPercentage[2] = 0.7f;
        fSectionPercentage[3] = 0.0f;
        Interface::SetSectionPercentages(fSectionPercentage);
        while (iSleepTime > 0)
            {
                Interface::LoadingPercent(Interface::eLoadingTESDataHandler, 100.0f - iSleepTime * 100.0f / (float)itotalSleepTime);
                float fSeconds = 3600.0f / appCalendar.GetTimeScale();
                g_processManager.SetSystemTimeClock(g_processManager.GetSystemTimeClock() + fSeconds);
                appCalendar.Update(fSeconds);
                g_processManager.UpdateHighList(3600.0f, 1);
                g_processManager.UpdateMiddleHighList(3600.0f, 1);
                g_processManager.UpdateMiddleLowList(3600.0f, 1);
                g_processManager.UpdateLowList(3600.0f, 1);
                g_processManager.ChangeProcessLevelTempList();
                iSleepTime--;
                pPlayer->RestoreHealth(2.0f);
                pPlayer->RestoreMagicka(2.0f, true);
                pPlayer->RestoreFatigue(2.0f);
            }
    }
    else
    {
        float fSeconds = ftime * 3600.0f / appCalendar.GetTimeScale();
        g_processManager.SetSystemTimeClock(g_processManager.GetSystemTimeClock() + fSeconds);
        appCalendar.Update(fSeconds);
    }
    iSleepTime = 10;
    g_processManager.MoveActorsToReference(apRef);
    iSleepTime = 0;
    if (pHorsetoBring && apRef->GetSpace() == pHorsetoBring->GetSpace() && !GetHorse())
    {
        TESObjectCELL* ptelcell = apRef->GetParentCell();
        TESWorldSpace* ptelworld = apRef->GetWorldSpace();
        pHorsetoBring->SetLocationOnReference(apRef->GetLocationOnReference());
        TESObjectREFR::MoveRefToNewSpace(pHorsetoBring, ptelcell, ptelworld);
        if (tes->IsCellLoaded(ptelcell, true))
            pHorsetoBring->MoveHavok(0);
    }
    if (TES::bSelectivePurgeUnusedOnFastTravel.uValue.b)
        tes->SetAllowUnusedPurge(false);
#ifdef XENON
    PurgeCellsForTravel(apRef);
#endif
    Sky::GetInstance()->SetFastTravel(true);
    Interface::bIsFastTraveling = true;
    NiPoint3* pPos = (NiPoint3*)&apRef->GetLocationOnReference();
    pPlayer->PositionPlayerExterior(*pPos, apRef->GetData()->Angle, apRef->GetWorldSpace(), 0);
    Interface::bIsFastTraveling = false;
    Sky::GetInstance()->SetFastTravel(false);
    if (TES::bSelectivePurgeUnusedOnFastTravel.uValue.b)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        tes->ClearTextureMap();
#endif
        tes->SetAllowUnusedPurge(true);
    }
    g_processManager.HandleInvalidPostionAfterFastTravel();
    tes->CreateFurnitureList();
    g_processManager.PlaceActorsinBedsOrChairs();
    g_processManager.ProcessActors(
        (BSSimpleList<TESObjectREFR*>*)(&g_processManager.HighReferenceProcessList)->GetHead());
    if (
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)  // no horse follows the player out of the Shivering Isles
        !pPlayer->bInSEWorld &&
#endif
        bRiding && this->pLastRiddenHorse && this->pLastRiddenHorse->Get3D()
        && apRef->GetSpace() == this->pLastRiddenHorse->GetSpace() && !GetHorse())
    {
        pPlayer->SetWantWeaponDrawn(0);
        if (pPlayer->pCurrentProcess->GetWeaponDrawn())
        {
            BaseProcess* pproc = pPlayer->pCurrentProcess;
            pproc->ForceWeaponDrawnSheathed(0, pPlayer->GetBiped(), pPlayer->GetAnimation(), pPlayer);
        }
        pPlayer->SetHorse(this->pLastRiddenHorse);
        this->pLastRiddenHorse->SetRider(pPlayer);
        PlaceActorOnHorse(this->pLastRiddenHorse);
    }
    else if (
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
        !pPlayer->bInSEWorld &&
#endif
        this->pLastRiddenHorse && pPlayer->GetSpace() != this->pLastRiddenHorse->GetSpace())
        Interface::ShowText(sFastTravelHorseatGate.uValue.str, 0, 1, -1.0f);
    for (BSSimpleList<ActiveEffect*>* peffectList = GetActiveEffectList(); peffectList && !peffectList->IsEmpty(); peffectList = peffectList->m_pkNext)
    {
        ActiveEffect* pactiveEffect = peffectList->m_item;
        if (pactiveEffect->GetEffectItem()->GetEffectSetting()->GetEffectID() == 'GDUS')
        {
            SunDamageEffect* pactiveSunDamageEffect = dynamic_cast<SunDamageEffect*>(pactiveEffect);
            pactiveSunDamageEffect->bDoNotTakeDamageNextUpdate = 1;
        }
    }
    pPlayer->btransporting = 0;
    g_processManager.Update3DAfterResting();
    g_processManager.UpdateHighList(0.0f, 0);
    CleanOrphanedMagicModifiers();
    ResetMagicCastSound();
    pPlayer->bTravelUseDoor = 0;
}

// Lockpick and the prison clothes.

// Arrests the player. Without going to jail the crime is settled in place: the jail marker is cleared, combat and
// alarms stop, and the jail days come from the bounty. Going to jail moves the stolen goods to the evidence chest
// (keeping one lockpick), dresses the player in prison clothes, sheathes and unequips the weapons, and teleports
// to the interior jail marker.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006701B0 XB1.2.1 0x82417028 PC1.2 0x0066FC70 PC1.1 0x00659A80 PC1.0 0x00659CE0 XB1.0 ?.
void PlayerCharacter::GoToJail(bool bMove)
{
    if (!bMove)
    {
        btransporting = true;
        bBeingChased = false;
        SetEscaped(false);
        g_processManager.StopCombatandAlarmonActor(0, 0);
        bShowQuestItemsInInventory = true;
        pPrisonMarker = 0;
        idaysinprison = (SInt32)(GetCrimeGold() / iCrimeDaysInPrisonMod.uValue.i);
        if (IsTresPassing())
            m_Extra.RemoveTrespassPackage();
        FindClosestJailData();
        GetOffHorseQuick();
#if OBLIVION_VERSION >= OBLIVION_1_1_425
        // 1.1 change: the player is stripped and dispelled on the move to jail, not when arrested.
        return;
    }
    DispelAllSpells(true);
#endif
    if ((SInt32)this->idaysinprison < 1)
        idaysinprison = 1;
    if (pPrisonMarker)
    {
        TESObjectREFR* pInsideprison = ((TESObjectREFR*)pPrisonMarker)->GetTeleport()->GetLinkedDoor();
        if (pInsideprison)
        {
            InventoryChanges* pinventory = this->m_Extra.GetContainerChanges();
            if (PlayerCharacter::pPrisonContainer)
            {
                ItemChange* pchange = pinventory->GetInventoryItem((TESBoundObject*)pLockpick, 0);
                if (pchange)
                    pinventory->RemoveItem(this, (TESBoundObject*)pLockpick, 0, 1, 0, 0, 0, 0, 0, 0, 0);
                pinventory->RemoveAllItems(this, (TESObjectREFR*)PlayerCharacter::pPrisonContainer, false, false, 0);
                TESBoundObject* pItem = (TESBoundObject*)pJailShirt;
                if (pchange)
                    pinventory->AddItem((TESBoundObject*)pLockpick, 0, 1);
                ExtraDataList* pExtra = 0;
                {
                Script* pScript = TESScriptableForm::GetFormScript(pItem);
                if (pScript)
                {
                    pExtra = new ExtraDataList;
                    pExtra->SetCount(1);
                    if (pExtra && !pExtra->GetScript())
                    {
                        pExtra->SetScript(pScript);
                        pExtra->SetScriptLocals(pScript->CloneLocals());
                    }
                }
                AddObjecttoContainer(pItem, pExtra, 1);
                EquipObject((TESBoundObject*)pItem, 1, 0, 1, false);
                }
                {
                TESBoundObject* pItem = (TESBoundObject*)pJailPants;
                Script* pScript = TESScriptableForm::GetFormScript(pItem);
                if (pScript)
                {
                    pExtra = new ExtraDataList;
                    pExtra->SetCount(1);
                    if (pExtra && !pExtra->GetScript())
                    {
                        pExtra->SetScript(pScript);
                        pExtra->SetScriptLocals(pScript->CloneLocals());
                    }
                }
                AddObjecttoContainer(pItem, pExtra, 1);
                EquipObject((TESBoundObject*)pItem, 1, 0, 1, false);
                }
                {
                TESBoundObject* pItem = (TESBoundObject*)pJailShoes;
                Script* pScript = TESScriptableForm::GetFormScript(pItem);
                if (pScript)
                {
                    pExtra = new ExtraDataList;
                    pExtra->SetCount(1);
                    if (pExtra && !pExtra->GetScript())
                    {
                        pExtra->SetScript(pScript);
                        pExtra->SetScriptLocals(pScript->CloneLocals());
                    }
                }
                AddObjecttoContainer(pItem, pExtra, 1);
                EquipObject((TESBoundObject*)pItem, 1, 0, 1, false);
                }
                pCurrentProcess->SetWeaponDrawn(0);
                BipedAnim* pbiped = this->pBiped;
                Animation* panim = TESObjectREFR::GetAnimation();
                for (SInt32 ibipedCount = 2; ibipedCount; --ibipedCount)
                {
                    if (ibipedCount == 1)
                    {
                        pbiped = GetBiped(true);
                        panim = p1stPersonAnimation;
                    }
                    this->pCurrentProcess->ForceWeaponDrawnSheathed(0, pbiped, panim, this);
                }
                pCurrentProcess->SetCurrentAmmo(0);
                pCurrentProcess->SetCurrentShield(0);
                pCurrentProcess->SetCurrentTorch(0);
                pCurrentProcess->SetCurrentWeapon(0, 0);
                pCurrentProcess->SetWeaponDrawn(0);
                pCurrentProcess->SetWantWeaponDrawn(0);
                Interface::UpdateInventory(0);
#if OBLIVION_VERSION < OBLIVION_1_1_425
                // 1.1 change: spells are dispelled on the move to jail.
                DispelAllSpells();
#endif
            }
        }
        else
        {
            idaysinprison = 0;
            Warning("No interior linked to Jail Marker");
        }
    }
    else
    {
        Warning("No Jail marker was found to put the Player");
        idaysinprison = 0;
    }
#if OBLIVION_VERSION < OBLIVION_1_1_425
        // 1.1 change: the move to jail went through without a sentence check.
        return;
    }
#endif
    this->btransporting = false;
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    if ((SInt32)idaysinprison <= 0)
        return;
#endif
    DoorTeleportData* ptel = ((TESObjectREFR*)pPrisonMarker)->GetTeleport();
    if (ptel)
    {
        g_processManager.MoveActorsToJailMarker((TESObjectREFR*)pPrisonMarker, 0, true);
        const NiPoint3* pRotation = &ptel->GetTeleportRotation();
        const NiPoint3* pPosition = &ptel->GetTeleportPosition();
        pPlayer->PositionPlayer(*pPosition, *pRotation, ptel->GetTeleportCell(), 1);
        GetOutofFurnitureQuick();
        if (
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            !pPlayer->bInSEWorld &&
#endif
            pLastRiddenHorse && pLastRiddenHorse->IsAnOwner(pPlayer, true))
        {
            TESWorldSpace* pHorseWorld = this->pLastRiddenHorse->GetWorldSpace();
            if (pPlayer->GetWorldSpace() != pHorseWorld)
                Interface::ShowText(sFastTravelHorseatGate.uValue.str, 0, 1, -1.0f);
        }
    }
    else
    {
        Warning("no teleport on the interior jail marker");
        idaysinprison = 0;
    }
}

// Declarations of code that stayed in its original file.
int __stdcall InitializeJoystickProperties(UInt8* apInstance, Controls* apInput);

// GLOBAL PC1.2.1 0x00B383B8 XB1.2.1 ? PC1.2 0x00B383B8 PC1.1 0x00AF87A4 PC1.0 0x00ADF820 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMeditate;
// GLOBAL PC1.2.1 0x00B383A8 XB1.2.1 ? PC1.2 0x00B383A8 PC1.1 0x00AF8170 PC1.0 0x00ADF1E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSkillIncreased;
// GLOBAL PC1.2.1 0x00B38D28 XB1.2.1 ? PC1.2 0x00B38D28 PC1.1 0x00AF7B70 PC1.0 0x00ADEBC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sYour;
// GLOBAL PC1.2.1 0x00B38CF0 XB1.2.1 0x82A73CBC PC1.2 0x00B38CF0 PC1.1 0x00AF78D8 PC1.0 0x00ADE800 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOk;

// Plays the skill up sound once.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void PlayerAdvanceSkill_PlaySound(bool abNewInstance, bool abSkipPlaying)
{
    AudioManager* pAudio = appMain->GetAudioManager();
    if (!pAudio)
        return;
    TESGameSoundHandle* pHandle = pAudio->GetSoundHandleByEditorName("UIStatsSkillUp", 0x121, abNewInstance);
    if (!pHandle || (abSkipPlaying && pHandle->IsPlaying()))
        return;
    pHandle->Play(false);
    delete pHandle;
}

// Raises a skill by one: carries the experience over (unless the advance was forced), raises the base value and
// counts the advance for the attribute, specialization and (for major skills) the level. Shows the skill increase
// or level up message, the perk menu at a new skill tier, and reloads the attack animations of a weapon skill.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00668070 XB1.2.1 0x82414F20 PC1.2 0x00667B20 PC1.1 0x00651280 PC1.0 0x00651510 XB1.0 ?.
void PlayerCharacter::AdvanceSkill(TESSkill* apSkill, bool abUsedBook, bool abShowMessage)
{
    IncMiscStat(MSL_SKILL_INCREASES, 1);
#ifdef VIBLIVION_OBSE
    OBSEHooks::SkillUp(apSkill->GetIndex());  // OBSE's OnSkillUp event
#endif
    if (!abUsedBook)
    {
        float fskillUsage = GetSkillUsage((ActorValue::Index)apSkill->GetIndex()) - GetSkillAdvancementUses(apSkill);
        SetSkillUsage((ActorValue::Index)apSkill->GetIndex(), fskillUsage);
    }
    SInt32 eoldlevel = GetSkillLevel((ActorValue::Index)apSkill->GetIndex());
    ActorValue::Index uiSkill = apSkill->GetIndex();
    SetActorBaseValue(uiSkill, GetBaseActorValue(uiSkill) + 1);
    SkillLevel::Value ecurrentlevel = (SkillLevel::Value)GetSkillLevel((ActorValue::Index)apSkill->GetIndex());
    CalculateSkillAdvancementUses((ActorValue::Index)apSkill->GetIndex());
    fSkillLevels[apSkill->GetIndex() - 0xC]++;
    SInt32 iSpecialization = apSkill->GetSpecialization();
    if (iSpecialization >= 0 && iSpecialization < 3)
        iSpecializationCount[iSpecialization]++;
    AdvanceAttributeSkillCount((ActorValue::Index)apSkill->GetAttribute());
    bool bMajor = false;
    if (pPlayer->GetClass() && pPlayer->GetClass()->IsMajorSkill((ActorValue::Index)apSkill->GetIndex()))
    {
        iSkillAdvanceCount++;
        bMajor = true;
        CheckIncrementedSkillAdvanceCount();
    }
    {
        HUDMainMenu* phudMainMenu = 0;
        Tile* phudMainTile = (Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu);
        if (phudMainTile)
            phudMainMenu = dynamic_cast<HUDMainMenu*>(phudMainTile->GetMenu());
        char pstring[500];
        bool bShowIncreased = false;
        if (bMajor && iSkillAdvanceCount >= iLevelUpSkillCount.uValue.i)
        {
            if (phudMainMenu->IsLevelUpIconVisible())
            {
                if (abShowMessage)
                    bShowIncreased = true;
                else
                    bReadyToLevelUp = true;
            }
            else
            {
                if (abShowMessage)
                {
                    sprintf(pstring, "%s %s %s.  %s", sYour.String(), apSkill->GetSkillName(), sSkillIncreased.String(), sMeditate.String());
                    Interface::ShowText(pstring, 0, 1, 4.0f);
                    PlayerAdvanceSkill_PlaySound(true, false);
                }
                this->bReadyToLevelUp = true;
            }
        }
        else if (abShowMessage)
            bShowIncreased = true;
        if (bShowIncreased)
        {
            sprintf(pstring, "%s %s %s.", sYour.String(), apSkill->GetSkillName(), sSkillIncreased.String());
            PlayerAdvanceSkill_PlaySound(false, true);
            Interface::ShowText(pstring, 0, 1, -1.0f);
        }
    }
    if (ecurrentlevel != eoldlevel)
    {
        const char* pszOk = sOk.String();
        const char* pszIcon = apSkill->GetTextureName();
        Interface::CreateGenericMenu("skill_perk.xml", 0, true, 0, Interface::eSTRING, pszIcon, 2,
            apSkill->GetLevelText(ecurrentlevel), 2, pszOk, 3);
        ActorValue::Index eWeaponSkill = apSkill->GetIndex();
        if (eWeaponSkill == ActorValue::BLADE || (eWeaponSkill > ActorValue::BLOCK && eWeaponSkill <= ActorValue::HANDTOHAND))
        {
            Animation* panim = TESObjectREFR::GetAnimation();
            panim->FreePowerAttacks();
            panim->LoadPowerAttacks(this, 0);
            Animation* pFirstPerson = p1stPersonAnimation;
            pFirstPerson->FreePowerAttacks();
            pFirstPerson->LoadPowerAttacks(this, 0);
        }
    }
    Interface::UpdateLevelProgression();
}

// GLOBAL PC1.2.1 0x00B36BC0 XB1.2.1 ? PC1.2 0x00B36BC0 PC1.1 0x00AF5C5C PC1.0 0x00ADCE48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFirstPersonHandFollowMult;
// GLOBAL PC1.2.1 0x00B36BC8 XB1.2.1 ? PC1.2 0x00B36BC8 PC1.1 0x00AF5F1C PC1.0 0x00ADD0B8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFirstPersonScaleSeconds;

// Rotates the first person arms with the player's heading and pitch. While an attack or block group plays the arms
// blend towards following the pitch fully; the pitch is softened as the view points up or down.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00660130 XB1.2.1 0x82419248 PC1.2 0x0065FBE0 PC1.1 0x0064CD50 PC1.0 0x0064CFE0 XB1.0 ?.
void PlayerCharacter::UpdateArmRotation()
{
    // Arm pitch blend of the first person arms.
    // GLOBAL PC1.2.1 0x00B14FB4 XB1.2.1 ? PC1.2 0x00B14FB4 PC1.1 0x00AD56E8 PC1.0 0x00AC00F8 XB1.0 ?. Name src: OR PDB
    static float fpercent = 1.0f;
    float fchaseDelta = fFirstPersonHandFollowMult.uValue.f;
    Animation* panim = TESObjectREFR::GetAnimation();
    UInt16 sgroup = panim->GetGroup(AGS_RIGHT_ARM);
    UInt32 uiWeapon = TESAnimGroup::GetType(sgroup);
    sgroup = panim->GetGroup(AGS_LEFT_ARM);
    UInt32 uiArms = TESAnimGroup::GetType(sgroup);
    if ((GetAnimAction() != ANIM_ACTION_ATTACK_FOLLOW_THROUGH && uiWeapon - 0x11 <= 9) || (GetAnimAction() != ANIM_ACTION_ATTACK_FOLLOW_THROUGH && uiArms - 0x22 <= 5))
        fchaseDelta = 1.0f;
    if (fpercent != fchaseDelta)
    {
        float fchaseTime = fFirstPersonScaleSeconds.uValue.f;
        if (fchaseDelta == 1.0f)
            fchaseTime = 0.1f;
#ifdef VIBLIVION
        const float fArmDt = appTimer.GetSeconds();
        const float fRefArmStep = 1.0f / 60.0f;
        const float fArmGain60 = (fchaseTime > 0.0f) ? (fRefArmStep / fchaseTime) : 1.0f;
        if (fArmDt > 0.0f && fRefArmStep - fArmDt > 1e-3f && fArmGain60 > 0.0f && fArmGain60 < 1.0f)
            fchaseTime = (1.0f - powf(1.0f - fArmGain60, fArmDt / fRefArmStep)) * (fchaseDelta - fpercent);
        else
            fchaseTime = (fArmDt / fchaseTime) * (fchaseDelta - fpercent);
#else
        fchaseTime = (appTimer.GetSeconds() / fchaseTime) * (fchaseDelta - fpercent);
#endif
        fpercent = fpercent + fchaseTime;
        if (fchaseTime < 0.0f && fpercent < fchaseDelta)
            fpercent = fchaseDelta;
        else if (fchaseTime > 0.0f && fpercent > fchaseDelta)
            fpercent = fchaseDelta;
        fchaseDelta = fpercent;
    }
    float fheading = GetHeading();
    if (GetHorse() && ((BaseProcess*)pCurrentProcess)->GetSitSleepState() == SIT_SLEEP_IS_SITTING)
        fheading = fSitHeadingDelta;
    NiMatrix3 cameraRot;
    cameraRot.MakeZRotation(fheading);
    NiMatrix3 xrot;
    xrot.MakeXRotation(GetAngleX());
    cameraRot = cameraRot * xrot;
    NiPoint3 p1(0.0f, 1.0f, 0.0f);
    NiPoint3 p2 = p1 = cameraRot * p1;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    float dot = (float)(p2.y * p1.y + p2.x * p1.x + p1.z * 0.0);
#else
    float dot = p1.y * p2.y + p2.x * p1.x + p1.z * 0.0f;
#endif
    if (dot < -1.0f)
        dot = -1.0f;
    else if (dot > 1.0f)
        dot = 1.0f;
    dot = (float)acos(dot);
    dot = dot * (1.0f - fchaseDelta);
    if (p1.z < 0.0f)
        dot = dot * -1.0f;
    NiMatrix3 rotMod;
    rotMod.MakeXRotation(dot);
    NiMatrix3 rot = cameraRot;
    rot = rot * rotMod;
    sp1stPerson3D->SetRotate(rot);
}

// Attack chain state: 0 none, 1 attack pressed during an attack, 2 power attack held.
// Time the attack control has been held.
// Bow zoom timer.
// GLOBAL PC1.2.1 0x00B36B48 XB1.2.1 ? PC1.2 0x00B36B48 PC1.1 0x00AF59F8 PC1.0 0x00ADCB88 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPowerAttackDelay;
// GLOBAL PC1.2.1 0x00B36F40 XB1.2.1 ? PC1.2 0x00B36F40 PC1.1 0x00AF655C PC1.0 0x00ADD6E4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatSpeakPowerAttackChance;
// GLOBAL PC1.2.1 0x00B370B0 XB1.2.1 ? PC1.2 0x00B370B0 PC1.1 0x00AF6314 PC1.0 0x00ADD49C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fArrowFOVTimeStart;

// Reads the attack controls of the player. During a forced dialogue view it only reports whether attack was used.
// Otherwise it picks the attack action: continuing a chained attack (the next swing of the sequence, or a power
// attack), starting a bow draw or a swing on a new press (drawing the weapon first when sheathed), or a directional
// power attack once the control is held past the power attack delay (sneak attacks of a skilled player are power
// attacks); a power attack may be voiced. While attack is used it holds the current swing at its hit key until it
// may chain, and when nothing is used it clears the chain flags. Returns whether the control started an action.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065E960 XB1.2.1 0x824113F8 PC1.2 0x0065E410 PC1.1 0x0064B770 PC1.0 0x0064BA00 XB1.0 ?.
bool PlayerCharacter::CheckUserInputAttacks()
{
    // GLOBAL PC1.2.1 0x00B3BB84 XB1.2.1 ? PC1.2 0x00B3BB84 PC1.1 0x00AFE068 PC1.0 0x00AE4910 XB1.0 ?. Name src: inferred
    static UInt8 g_bAttackStarted;
    // GLOBAL PC1.2.1 0x00B3BB80 XB1.2.1 ? PC1.2 0x00B3BB80 PC1.1 0x00AFE064 PC1.0 0x00AE490C XB1.0 ?. Name src: inferred
    static UInt32 g_uiAttackChargeTime;
    ANIM_GROUP_ENUM eattack = (ANIM_GROUP_ENUM)0xFF;
    Animation* panim = TESObjectREFR::GetAnimation();
    Animation* panim1stPerson = p1stPersonAnimation;
    Controls* pcontrols = appMain->GetControls();
    bool buserDebounceBow = false;
    if (pCurrentProcess->IsCurrentWeaponBow() && bVanityMode && GetAnimAction() != ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED)
    {
        if (!pcontrols->GetUserAction((USERACTIONS)UACTN_USE, (TOGGLE_FLAGS)TF_NORMAL) && !pcontrols->GetUserAction(UACTN_USE, TF_PRESSED))
            return false;
        return bAutoVanityMode;
    }
    enum { STEP_TAIL, STEP_START, STEP_CHAIN, STEP_RESET_HOLD, STEP_HANDLED, STEP_CHECK };
    UInt32 eStep = STEP_TAIL;
    if (inextAttack)
    {
        if (TESAnimGroup::IsAttackAction(panim->GetGroup(AGS_RIGHT_ARM)))
        {
            if (!TESAnimGroup::IsPowerAttackAction(panim->GetGroup(AGS_RIGHT_ARM)))
            {
                if (this->pCurrentProcess->IsCurrentWeaponBow())
                {
                    if (panim->GetGroupAction(AGS_RIGHT_ARM) == AGA_ATTACK_STOP
                        && !(GetAnimAction() == ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED && (SInt32)panim->GetGroupAction(AGS_RIGHT_ARM) <= 3))
                    {
                        fBowTimer = 0.0f;
                        eattack = (ANIM_GROUP_ENUM)0x13;
                        fBowZoomTimer = *fArrowFOVTimeStart.GetFloatPtr();
                        eStep = STEP_START;
                    }
                }
                else if (panim->GetGroupAction(AGS_RIGHT_ARM) == AGA_ATTACK_SWITCH)
                {
                    switch (inextAttack)
                    {
                    case 1:
                        eattack = panim->FindNoteKey(AGS_RIGHT_ARM, "a:l", 0) != -1 ? (ANIM_GROUP_ENUM)0x14 : (ANIM_GROUP_ENUM)0x15;
                        eStep = STEP_START;
                        break;
                    case 2:
                        eattack = (ANIM_GROUP_ENUM)0x16;
                        eStep = STEP_START;
                        break;
                    }
                }
            }
        }
        else if (pCurrentProcess->IsCurrentWeaponBow())
        {
            if (!(GetAnimAction() == ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED && (SInt32)panim->GetGroupAction(AGS_RIGHT_ARM) <= 3))
            {
                eattack = (ANIM_GROUP_ENUM)0x13;
                eStep = STEP_START;
            }
        }
        else
        {
            switch (inextAttack)
            {
            case 1:
                eattack = (ANIM_GROUP_ENUM)((panim->FindNextNoteKey(AGS_LOWER_BODY, NiControllerSequence::pMorphTag, 0) != 'l') + 0x14);
                eStep = STEP_START;
                break;
            case 2:
                eattack = (ANIM_GROUP_ENUM)0x16;
                eStep = STEP_START;
                break;
            }
        }
    }
    else if (pcontrols->GetUserAction(UACTN_USE, TF_PRESSED) && !bReleaseTheArrow)
    {
        if (!pCurrentProcess->GetWeaponDrawn())
            SetWantWeaponDrawn(true);
        else if (pCurrentProcess->IsCurrentWeaponBow())
        {
            if ((GetAnimAction() != ANIM_ACTION_ATTACK_BOW && GetAnimAction() != ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED) || (SInt32)panim->GetGroupAction(AGS_RIGHT_ARM) > 3)
            {
                fBowTimer = 0.0f;
                eattack = (ANIM_GROUP_ENUM)0x13;
                fBowZoomTimer = *fArrowFOVTimeStart.GetFloatPtr();
            }
        }
        else if (TESAnimGroup::IsAttackAction(panim->GetGroup(AGS_RIGHT_ARM)))
        {
            if (!IsSneaking())
                inextAttack = 1;
        }
        else
            eattack = (ANIM_GROUP_ENUM)((panim->FindNextNoteKey(AGS_LOWER_BODY, NiControllerSequence::pMorphTag, 0) != 'l') + 0x14);
        fpowerTimer = 0.0f;
        buserDebounceBow = true;
        eStep = STEP_CHECK;
    }
    else if (!(!pcontrols->GetUserAction(UACTN_USE, TF_NORMAL) || !pCurrentProcess->GetWeaponDrawn() || bReleaseTheArrow))
    {
        if (pCurrentProcess->IsCurrentWeaponBow())
        {
            if ((GetAnimAction() != ANIM_ACTION_ATTACK_BOW && GetAnimAction() != ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED) || (SInt32)panim->GetGroupAction(AGS_RIGHT_ARM) > 3)
            {
                fBowTimer = 0.0f;
                eattack = (ANIM_GROUP_ENUM)0x13;
                fBowZoomTimer = *fArrowFOVTimeStart.GetFloatPtr();
            }
            else
            {
                fBowTimer = fBowTimer + appTimer.GetSeconds();
                fBowZoomTimer = appTimer.GetSeconds() + fBowZoomTimer;
            }
        }
        if (IsOverEncumbered())
            eStep = STEP_CHECK;
        else
        {
            if (!TESAnimGroup::IsPowerAttackAction(panim->GetGroup(AGS_RIGHT_ARM)) && inextAttack != 2 && !pCurrentProcess->IsCurrentWeaponBow()
                && !pCurrentProcess->IsCurrentWeaponStaff())
                fpowerTimer += appTimer.GetSeconds();
            float* pDelay = fPowerAttackDelay.GetFloatPtr();
            if (!(fpowerTimer > *pDelay))
                eStep = STEP_HANDLED;
            else if (IsSwimming() || (GetSkillLevel(ActorValue::ACROBATICS) <= 1 && IsJumping()))
                eStep = STEP_CHAIN;
            else
            {
                bool bChained = false;
                if (TESAnimGroup::IsAttackAction(panim->GetGroup(AGS_RIGHT_ARM)))
                {
                    NiControllerSequence* pseq = (NiControllerSequence*)panim->GetCurrentSequence(AGS_RIGHT_ARM);
                    float ftime = pseq->GetOffset() + panim->GetTime();
                    if (ftime > 0.0f)
                    {
                        inextAttack = 2;
                        bChained = true;
                    }
                }
                if (!bChained)
                    eattack = (ANIM_GROUP_ENUM)0x16;
                eStep = STEP_RESET_HOLD;
            }
        }
    }
    if (eStep == STEP_CHAIN)
    {
        inextAttack = 1;
        eStep = STEP_RESET_HOLD;
    }
    if (eStep == STEP_RESET_HOLD)
    {
        fpowerTimer = 0.0f;
        eStep = STEP_HANDLED;
    }
    if (eStep == STEP_HANDLED)
    {
        buserDebounceBow = true;
        eStep = STEP_CHECK;
    }
    if (eStep == STEP_CHECK)
    {
        if (eattack == 0xFF)
            eStep = STEP_TAIL;
        else
            eStep = STEP_START;
    }
    if (eStep == STEP_START)
    {
        if (GetAnimAction() == ANIM_ACTION_BLOCK)
            Actor::SetBlock(false);
        if (IsSneaking() && !pCurrentProcess->IsCurrentWeaponStaff() && !pCurrentProcess->IsCurrentWeaponBow() && !IsSwimming() && GetSkillLevel(ActorValue::ACROBATICS) > 1)
            eattack = (ANIM_GROUP_ENUM)0x16;
        bool bsayPowerAttack = false;
        if (eattack == 0x16)
        {
            if (!IsSneaking())
            {
                UInt16 smoveMode = pCurrentProcess->GetMoveMode();
                if (smoveMode & 1)
                    eattack = (ANIM_GROUP_ENUM)0x17;
                else if (smoveMode & 2)
                    eattack = (ANIM_GROUP_ENUM)0x18;
                else if (smoveMode & 4)
                    eattack = (ANIM_GROUP_ENUM)0x19;
                else if (smoveMode & 8)
                    eattack = (ANIM_GROUP_ENUM)0x1A;
            }
            if (Random() / 32767.0f <= fCombatSpeakPowerAttackChance.uValue.f)
                bsayPowerAttack = true;
        }
        bool bstarted = Actor::StartAttack(eattack);
        if (bstarted && bsayPowerAttack && !pCurrentProcess->IsCurrentWeaponStaff())
            CombatVocalization(this, 0xA, 0);
        inextAttack = 0;
        g_bAttackStarted = 1;
        g_uiAttackChargeTime = 0;
    }
    if ((pcontrols->GetUserAction((USERACTIONS)UACTN_USE, (TOGGLE_FLAGS)TF_NORMAL) || pcontrols->GetUserAction(UACTN_USE, TF_PRESSED)) && pCurrentProcess->GetWeaponDrawn() && !pCurrentProcess->IsCurrentWeaponStaff()
        && !bReleaseTheArrow)
    {
        if (TESAnimGroup::IsAttackAction(panim->GetGroup((ANIM_GROUP_SECTION)AGS_RIGHT_ARM)) && !TESAnimGroup::IsPowerAttackAction(panim->GetGroup(AGS_RIGHT_ARM))
            && !inextAttack)
        {
            NiControllerSequence* pseq = (NiControllerSequence*)panim->GetCurrentSequence(AGS_RIGHT_ARM);
            float ftime = pseq->GetOffset() + panim->GetTime();
            if (pCurrentProcess->IsCurrentWeaponBow())
            {
                if (panim->GetGroupAction(AGS_RIGHT_ARM) == AGA_ATTACK_SWITCH && g_bAttackStarted)
                {
                    panim->SkipUpdate(AGS_RIGHT_ARM);
                    panim1stPerson->SkipUpdate(AGS_RIGHT_ARM);
                }
            }
            else if ((ftime <= 0.0f || pseq->GetState() != 1) && !IsOverEncumbered())
            {
                panim->SkipUpdate(AGS_RIGHT_ARM);
                panim1stPerson->SkipUpdate(AGS_RIGHT_ARM);
            }
        }
    }
    else
    {
        g_bAttackStarted = 0;
        if (GetAnimAction() == ANIM_ACTION_NONE)
            bReleaseTheArrow = 0;
    }
    return buserDebounceBow;
}

// GLOBAL PC1.2.1 0x00B36BD8 XB1.2.1 ? PC1.2 0x00B36BD8 PC1.1 0x00AF5B6C PC1.0 0x00ADCD48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fChase3rdPersonVanityXYMult;
// GLOBAL PC1.2.1 0x00B36BE0 XB1.2.1 ? PC1.2 0x00B36BE0 PC1.1 0x00AF5A8C PC1.0 0x00ADCC98 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fChase3rdPersonXYMult;
// GLOBAL PC1.2.1 0x00B36BE8 XB1.2.1 ? PC1.2 0x00B36BE8 PC1.1 0x00AF5EBC PC1.0 0x00ADD0A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fChase3rdPersonZUnitsPerSecond;
// GLOBAL PC1.2.1 0x00B36B60 XB1.2.1 ? PC1.2 0x00B36B60 PC1.1 0x00AF5A94 PC1.0 0x00ADCC70 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeWheelMin;
// GLOBAL PC1.2.1 0x00B36B68 XB1.2.1 ? PC1.2 0x00B36B68 PC1.1 0x00AF5F44 PC1.0 0x00ADD0C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeWheelMax;
class bhkTransform;

// Moves the chase camera: the chased point eases after the player (snapping back when it lags too far, or at
// once when reset or in dialogue), the camera distance eases within its limits, and the player's body fades out
// as the camera comes close to it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065F080 XB1.2.1 0x82411F88 PC1.2 0x0065EB30 PC1.1 0x00648AD0 PC1.0 0x00648D60 XB1.0 ?.
void PlayerCharacter::UpdateChaseCamera(NiPoint3* apCameraPos, NiPoint3* apTargetPos, bool abSnapXY)
{
    NiPoint3 cameraLocation = *apCameraPos;
    if (!abSnapXY)
    {
        if (bSnapChaseCamera)
        {
            chaseCameraPos = cameraLocation;
            bSnapChaseCamera = false;
        }
        else
        {
            NiPoint3 chaseDelta = cameraLocation - chaseCameraPos;
            float fDeltaLength = chaseDelta.Length();
            if (bVanityMode)
            {
                if (bAutoVanityMode)
                {
#ifdef VIBLIVION
                    const float fCamDt = appTimer.GetSeconds();
                    const float fRefCamStep = 1.0f / 60.0f;
                    const float fGain60 = fChase3rdPersonVanityXYMult.uValue.f * fRefCamStep;
                    if (fCamDt > 0.0f && fRefCamStep - fCamDt > 1e-3f && fGain60 > 0.0f && fGain60 < 1.0f)
                        chaseDelta *= 1.0f - powf(1.0f - fGain60, fCamDt / fRefCamStep);
                    else
                        chaseDelta *= fCamDt * fChase3rdPersonVanityXYMult.uValue.f;
#else
                    chaseDelta *= appTimer.GetSeconds() * fChase3rdPersonVanityXYMult.uValue.f;
#endif
                }
                else
                {
                    chaseDelta = NiPoint3::ZERO;
                    chaseCameraPos = cameraLocation;
                }
            }
            else
            {
#ifdef VIBLIVION
                const float fCamDt = appTimer.GetSeconds();
                const float fRefCamStep = 1.0f / 60.0f;
                const float fGain60 = fChase3rdPersonXYMult.uValue.f * fRefCamStep;
                if (fCamDt > 0.0f && fRefCamStep - fCamDt > 1e-3f && fGain60 > 0.0f && fGain60 < 1.0f)
                    chaseDelta *= 1.0f - powf(1.0f - fGain60, fCamDt / fRefCamStep);
                else
                    chaseDelta *= fChase3rdPersonXYMult.uValue.f * fCamDt;
#else
                chaseDelta *= fChase3rdPersonXYMult.uValue.f * appTimer.GetSeconds();
#endif
            }
            // Never step past the chased point.
            if (chaseDelta.Length() >= fDeltaLength)
                chaseCameraPos = cameraLocation;
            else
                chaseCameraPos += chaseDelta;
            cameraLocation = chaseCameraPos;
        }
    }
    NiPoint3 dir = cameraLocation - *apTargetPos;
    float fhitDistance = dir.Unitize();
    if (pCameraCaster)
    {
        // Pull the camera in to the first thing between it and the player.
        NiPoint3 from = *apTargetPos;
        // Pick copies the hit with aligned SSE stores, so the buffer must be 16-byte aligned.
#ifdef VIBLIVION  // hkRootCdPoint holds two collidable pointers: 0x40 bytes on 64-bit
        __declspec(align(16)) UInt8 result[0x40];
#else
        __declspec(align(16)) UInt8 result[0x30];
#endif
        NiPoint3 to = cameraLocation;
        if (this->pCameraCaster->Pick(from, to, *(hkRootCdPoint*)result))
        {
            to -= from;
            fhitDistance = to.Length();
        }
    }
    float fZoom = fChase3rdPersonZUnitsPerSecond.uValue.f * appTimer.GetSeconds();
    if (fhitDistance <= fChaseDistance)
        fChaseDistance = fhitDistance;
    else if (fChaseDistance + fZoom > fhitDistance)
        fChaseDistance = fhitDistance;
    else
        fChaseDistance = fChaseDistance + fZoom;
    if (fChaseDistance < fVanityModeWheelMin.uValue.f)
        fChaseDistance = fVanityModeWheelMin.uValue.f;
    if (fChaseDistance > fVanityModeWheelMax.uValue.f)
        fChaseDistance = fVanityModeWheelMax.uValue.f;
    NiPoint3 toPos = *apTargetPos + dir * fChaseDistance;
    Creature*phorse = GetHorse();
    // Fade the player (and horse) out while the camera sits inside them.
    bool bFadeOut = false;
    if (!Tile::GetMenuByClass(Interface::eRaceSexMenu))
    {
        bhkCharacterController* pcharController = GetCharController();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float fDrop = GetHeight() - 124.0f;
#else
        float fDrop = GetHeight() - 124.0;
#endif
        if (phorse)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            fDrop += phorse->GetHeight() * 0.5f;
#else
            fDrop += phorse->GetHeight() * 0.5;
#endif
        if (this->pCameraCaster->KeepOutOfCharacter(pcharController, toPos, fCameraCasterSize.uValue.f, fDrop)
            || (phorse && this->pCameraCaster->KeepOutOfCharacter(phorse->GetCharController(), toPos, 3.0f, 0.0f)))
        {
            if (!bTemp3rdPerson)
                bFadeOut = true;
        }
    }
    if (bFadeOut)
    {
        if (fPlayerCameraAlpha > 0.0f)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            fPlayerCameraAlpha = fPlayerCameraAlpha - appTimer.GetSeconds() * 4.0f;
#else
            fPlayerCameraAlpha = fPlayerCameraAlpha - appTimer.GetSeconds() * 4.0;
#endif
            if (fPlayerCameraAlpha < 0.0f)
                fPlayerCameraAlpha = 0.0f;
            UpdateAlpha();
            if (phorse)
            {
                fHorseAlpha = fPlayerCameraAlpha;
                pHorseAlpha = phorse;
                phorse->UpdateAlpha();
            }
        }
    }
    else if (fPlayerCameraAlpha < 1.0f)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        fPlayerCameraAlpha = fPlayerCameraAlpha + appTimer.GetSeconds() * 4.0f;
#else
        fPlayerCameraAlpha = fPlayerCameraAlpha + appTimer.GetSeconds() * 4.0;
#endif
        if (fPlayerCameraAlpha > 1.0f)
            fPlayerCameraAlpha = 1.0f;
        UpdateAlpha();
        if (phorse)
        {
            fHorseAlpha = fPlayerCameraAlpha;
            pHorseAlpha = phorse;
            phorse->UpdateAlpha();
        }
    }
    // A horse the player dismounted fades back in on its own.
    if (!phorse && pHorseAlpha)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        fHorseAlpha = fHorseAlpha + appTimer.GetSeconds() * 4.0f;
#else
        fHorseAlpha = fHorseAlpha + appTimer.GetSeconds() * 4.0;
#endif
        if (fHorseAlpha > 1.0f)
            fHorseAlpha = 1.0f;
        pHorseAlpha->UpdateAlpha();
        if (fHorseAlpha == 1.0f)
            pHorseAlpha = 0;
    }
    *apCameraPos = *apTargetPos + dir * fChaseDistance;
}

// GLOBAL PC1.2.1 0x00B37D00 XB1.2.1 0x82A72CCC PC1.2 0x00B37D00 PC1.1 0x00AF6DB0 PC1.0 0x00ADE188 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassCharactergenClass;
// GLOBAL PC1.2.1 0x00B37C48 XB1.2.1 ? PC1.2 0x00B37C48 PC1.1 0x00AF6D30 PC1.0 0x00ADDEA8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassAcrobat;
// GLOBAL PC1.2.1 0x00B37C50 XB1.2.1 ? PC1.2 0x00B37C50 PC1.1 0x00AF6BAC PC1.0 0x00ADE1F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassAgent;
// GLOBAL PC1.2.1 0x00B37C58 XB1.2.1 ? PC1.2 0x00B37C58 PC1.1 0x00AF6DC8 PC1.0 0x00ADDE78 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassAssassin;
// GLOBAL PC1.2.1 0x00B37C60 XB1.2.1 ? PC1.2 0x00B37C60 PC1.1 0x00AF6A6C PC1.0 0x00ADD960 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassPilgrim;
// GLOBAL PC1.2.1 0x00B37C68 XB1.2.1 ? PC1.2 0x00B37C68 PC1.1 0x00AF6A3C PC1.0 0x00ADDBC8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassKnight;
// GLOBAL PC1.2.1 0x00B37C70 XB1.2.1 ? PC1.2 0x00B37C70 PC1.1 0x00AF6EB0 PC1.0 0x00ADDFF8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassHealer;
// GLOBAL PC1.2.1 0x00B37C78 XB1.2.1 ? PC1.2 0x00B37C78 PC1.1 0x00AF6F4C PC1.0 0x00ADDCC8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassMage;
// GLOBAL PC1.2.1 0x00B37C80 XB1.2.1 ? PC1.2 0x00B37C80 PC1.1 0x00AF6728 PC1.0 0x00ADD988 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassBard;
// GLOBAL PC1.2.1 0x00B37C98 XB1.2.1 ? PC1.2 0x00B37C98 PC1.1 0x00AF6DC0 PC1.0 0x00ADD950 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassWarrior;
// GLOBAL PC1.2.1 0x00B37CA0 XB1.2.1 ? PC1.2 0x00B37CA0 PC1.1 0x00AF6C80 PC1.0 0x00ADDDE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassBarbarian;
// GLOBAL PC1.2.1 0x00B37CA8 XB1.2.1 ? PC1.2 0x00B37CA8 PC1.1 0x00AF6780 PC1.0 0x00ADDAC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassCrusader;
// GLOBAL PC1.2.1 0x00B37CB0 XB1.2.1 ? PC1.2 0x00B37CB0 PC1.1 0x00AF66C0 PC1.0 0x00ADD980 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassScout;
// GLOBAL PC1.2.1 0x00B37CB8 XB1.2.1 ? PC1.2 0x00B37CB8 PC1.1 0x00AF68CC PC1.0 0x00ADE0F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassArcher;
// GLOBAL PC1.2.1 0x00B37CC0 XB1.2.1 ? PC1.2 0x00B37CC0 PC1.1 0x00AF69F4 PC1.0 0x00ADDB90 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassRogue;
// GLOBAL PC1.2.1 0x00B37CC8 XB1.2.1 ? PC1.2 0x00B37CC8 PC1.1 0x00AF6D18 PC1.0 0x00ADDA18 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassThief;
// GLOBAL PC1.2.1 0x00B37CD0 XB1.2.1 ? PC1.2 0x00B37CD0 PC1.1 0x00AF6DF8 PC1.0 0x00ADDDF8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassMonk;
// GLOBAL PC1.2.1 0x00B37CD8 XB1.2.1 ? PC1.2 0x00B37CD8 PC1.1 0x00AF6F3C PC1.0 0x00ADE090 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassSorcerer;
// GLOBAL PC1.2.1 0x00B37CE0 XB1.2.1 ? PC1.2 0x00B37CE0 PC1.1 0x00AF67F4 PC1.0 0x00ADDE80 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassBattlemage;
// GLOBAL PC1.2.1 0x00B37CE8 XB1.2.1 ? PC1.2 0x00B37CE8 PC1.1 0x00AF6DE0 PC1.0 0x00ADDF98 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassWitchhunter;
// GLOBAL PC1.2.1 0x00B37CF0 XB1.2.1 ? PC1.2 0x00B37CF0 PC1.1 0x00AF7004 PC1.0 0x00ADE138 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassSpellsword;
// GLOBAL PC1.2.1 0x00B37CF8 XB1.2.1 ? PC1.2 0x00B37CF8 PC1.1 0x00AF6760 PC1.0 0x00ADDE30 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassNightblade;

// Rounds to the nearest whole, halves up.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float RoundToNearest(float afValue)
{
    return (float)((SInt32)afValue + ((afValue - (SInt32)afValue) < 0.5f ? 0 : 1));
}

// Suggests a class from the skills used during character generation: the skill uses of each specialization are
// shared out of seven, and the class is picked from the combat, magic and stealth shares (Acrobat when none fits).
// Only done while the player still has the character generation class.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00662750 XB1.2.1 0x82420A58 PC1.2 0x00662200 PC1.1 0x00649F40 PC1.0 0x0064A1B0 XB1.0 ?.
TESClass* PlayerCharacter::CalculateClassCharGen()
{
    if (iClassCharactergenClass.uValue.u != GetClass()->GetFormID())
        return (TESClass*)pDefaultClass;
    float one = 0.0f;
    float two = 0.0f;
    float three = 0.0f;
    for (SInt32 i = 0; i < 0x15; i++)
    {
        TESSkill* pskill = pDataHandler->GetSkill((SInt8)i);
        float iusage = pchargenskilluses[i];
        if (!pskill || !(iusage > 0.0f))
            continue;
        switch (pskill->GetSpecialization())
        {
        case SPECIALIZATION_COMBAT:
            one += iusage;
            break;
        case SPECIALIZATION_MAGIC:
            two += iusage;
            break;
        case SPECIALIZATION_STEALTH:
            three += iusage;
            break;
        }
    }
    float total = one + two + three;
    SInt32 percentone = (SInt32)RoundToNearest(one / total * 7.0f);
    SInt32 percenttwo = (SInt32)RoundToNearest(two / total * 7.0f);
    SInt32 percentthree = (SInt32)RoundToNearest(three / total * 7.0f);
    if (percentone >= 7)
        pDefaultClass = pDataHandler->GetClass(iClassWarrior.uValue.u);
    else if (percenttwo >= 7)
        pDefaultClass = pDataHandler->GetClass(iClassMage.uValue.u);
    else if (percentthree >= 7)
        pDefaultClass = pDataHandler->GetClass(iClassThief.uValue.u);
    else
    {
        switch (percentone)
        {
        case 6:
            pDefaultClass = pDataHandler->GetClass(iClassBarbarian.uValue.u);
            break;

        case 5:
            if (percenttwo == 2)
                pDefaultClass = pDataHandler->GetClass(iClassCrusader.uValue.u);
            else
                pDefaultClass = pDataHandler->GetClass(iClassKnight.uValue.u);
            break;
        case 4:
            if (percentthree == 2)
                pDefaultClass = pDataHandler->GetClass(iClassScout.uValue.u);
            else
                pDefaultClass = pDataHandler->GetClass(iClassArcher.uValue.u);
            break;
        case 3:
            if (percenttwo == 2 && percentthree == 2)
                pDefaultClass = pDataHandler->GetClass(iClassRogue.uValue.u);
            break;        }
        switch (percenttwo)
        {
        case 6:
            pDefaultClass = pDataHandler->GetClass(iClassSorcerer.uValue.u);
            break;

        case 5:
            if (percentthree == 2)
                pDefaultClass = pDataHandler->GetClass(iClassHealer.uValue.u);
            else
                pDefaultClass = pDataHandler->GetClass(iClassBattlemage.uValue.u);
            break;
        case 4:
            if (percentthree == 2)
                pDefaultClass = pDataHandler->GetClass(iClassWitchhunter.uValue.u);
            else
                pDefaultClass = pDataHandler->GetClass(iClassSpellsword.uValue.u);
            break;
        case 3:
            if (percentone == 2 && percentthree == 2)
                pDefaultClass = pDataHandler->GetClass(iClassNightblade.uValue.u);
            break;        }
        switch (percentthree)
        {
        case 6:
            pDefaultClass = pDataHandler->GetClass(iClassAgent.uValue.u);
            break;

        case 5:
            if (percentone == 1)
                pDefaultClass = pDataHandler->GetClass(iClassAssassin.uValue.u);
            else
                pDefaultClass = pDataHandler->GetClass(iClassAcrobat.uValue.u);
            break;
        case 4:
            if (percentone == 2)
                pDefaultClass = pDataHandler->GetClass(iClassMonk.uValue.u);
            else
                pDefaultClass = pDataHandler->GetClass(iClassPilgrim.uValue.u);
            break;
        case 3:
            if (percentone <= 3 && percenttwo <= 3)
                pDefaultClass = pDataHandler->GetClass(iClassBard.uValue.u);
            break;        }
    }
    if (!pDefaultClass)
        pDefaultClass = pDataHandler->GetClass(iClassAcrobat.uValue.u);
    return (TESClass*)pDefaultClass;
}

// Forces the 0x2000 flag on every new per-pixel lighting property.
// Name src: inferred. Args src: OR PDB. GLOBAL PC1.2.1 0x00B45DA4 XB1.2.1 0x82A8A580 PC1.2 0x00BA1924 PC1.1 0x00B6BDAC PC1.0 0x00B5212C XB1.0 ?
extern bool g_bForceNonProjectiveShadows;
extern const char* animWeaponInfo[6];

// Clones the player's third person 3D for the inventory view, or releases the clone when asked to.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00668D00 XB1.2.1 0x82417EE8 PC1.2 0x006687B0 PC1.1 0x00655670 PC1.0 0x006558D0 XB1.0 ?.
NiNode* PlayerCharacter::CloneInventory3D(bool abFlag)
{
    if (abFlag)
    {
        if (!spInventoryPC)
        {
            bool bForceFlag = g_bForceNonProjectiveShadows;
            g_bForceNonProjectiveShadows = true;
            g_processManager.FinishGeometryDecalEffects();
            g_processManager.UpdateTempEffects(0.0f);
            bhkForceController::RemoveForce(Get3D());
            bhkForceController::RemoveForce(Character::Get3D());
            NiNode* proot = (NiNode*)Character::Get3D();
            NiPointer<NiTimeController> spmanager = proot->GetControllers();
            proot->RemoveAllControllers();
            BSCloningProcess cloneData(1.0f);
            NiObject* pobj = proot->Clone(cloneData);
            if (pobj)
            {
                NiNode* pclonednode = pobj->IsNode();
                if (pclonednode)
                    BSShaderManager::GetShadowSceneNode(1)->FindAndCullLight(pclonednode, false);
            }
            proot->SetControllers(spmanager);
            spInventoryPC = pobj ? pobj->IsNode() : 0;
            spInventoryPC->RemoveAllControllers();
            Animation::ClearControllersInterpolators(spInventoryPC);
            spInventoryPC->RemoveExtraData("MAL");
            spInventoryPC->RemoveProperty(NiProperty::ALPHA);
            spInventoryPC->UpdateProperties();
            NiBSLODNode::RecursiveSetMaterialAlpha(spInventoryPC, 1.0f);
            RecursiveReadyInventoryNode(spInventoryPC);
            spInventoryPC->m_kLocal.m_Translate = NiPoint3::ZERO;
            ((TESNPC*)GetObjectReference())->FixDisplayedHeadParts(this, spInventoryPC);
            AdjustArrowsInQuiver(0, (NiNode*)spInventoryPC->GetObjectByName(bipedBoneName[6]));
            NiMatrix3 rot = NiMatrix3::IDENTITY;
            spInventoryPC->m_kLocal.m_Rotate = MultipleMatrixByRace(rot, false);
            spInventoryPC->SetName("PlayerInventoryPC");
            NiPointer<BSFaceGenAnimationData> spanimdata = new BSFaceGenAnimationData;
            if (BSFaceGenNiNode* pfacenode = NiDynamicCast(BSFaceGenNiNode, spInventoryPC->GetObjectByName("BSFaceGenNiNodeBiped")))
            {
                float fVampirism = (float)GetActorValue(ActorValue::VAMPIRISM);
                float& rfVampirism = spanimdata->fVampirismEffectAmount;
                rfVampirism = fVampirism;
                pfacenode->SetAnimationData(spanimdata);
            }
            if (BSFaceGenNiNode* pSkinned = NiDynamicCast(BSFaceGenNiNode, spInventoryPC->GetObjectByName("BSFaceGenNiNodeSkinned")))
            {
                pSkinned->SetAnimationData(spanimdata);
                pSkinned->UpdateAllChildrenMorphData(true);
            }
            spanimdata = 0;
            if (!pCurrentProcess->GetWeaponDrawn() && pCurrentProcess->GetCurrentWeapon(true))
            {
                // Put the drawn weapon back on the weapon node, or the torch node for a torch.
                NiAVObject* pback = spInventoryPC->GetObjectByName(bipedObjectName[10]);
                NiAVObject* pside = spInventoryPC->GetObjectByName(bipedObjectName[11]);
                NiNode* pTarget;
                if (((TESObjectWEAP*)this->pCurrentProcess->GetCurrentWeapon(true)->GetItemChangeObject())->GetWeaponType() == WEAPON_MARKSMAN_BOW)
                    pTarget = (NiNode*)spInventoryPC->GetObjectByName(bipedObjectName[14]);
                else
                    pTarget = (NiNode*)spInventoryPC->GetObjectByName(bipedObjectName[9]);
                if (pTarget)
                {
                    NiAVObject* pweapon = 0;
                    if (pback)
                        pweapon = ((NiNode*)pback)->GetAt(0);
                    if (pside && !pweapon)
                        pweapon = ((NiNode*)pside)->GetAt(0);
                    if (pweapon)
                    {
                        pweapon->m_kLocal.m_Translate = NiPoint3::ZERO;
                        pweapon->m_kLocal.m_Rotate = NiMatrix3::IDENTITY;
                        pTarget->AttachChild(pweapon, true);
                    }
                }
            }
            if (NiAVObject* parrowObj = spInventoryPC->GetObjectByName("ArrowBone"))
            {
                if (NiNode* parrowBone = parrowObj->IsNode())
                {
                    for (SInt32 n = 0; n < parrowBone->GetArrayCount(); n++)
                        parrowBone->DetachChildAt(n);
                }
            }
            if (NiAVObject* parrowObj = spInventoryPC->GetObjectByName("magicNode"))
            {
                if (NiNode* parrowBone = parrowObj->IsNode())
                {
                    for (SInt32 n = 0; n < parrowBone->GetArrayCount(); n++)
                        parrowBone->DetachChildAt(n);
                }
            }
            BSShaderPPLightingProperty::SetRefractionRecurse(spInventoryPC, false, 0.0f, false, 0.0f);
            pInventoryAnimation = new Animation;
            TESForm* pBase = GetObjectReference();
            char defaultAnim[0x104];
            sprintf(defaultAnim, "%s", TESModel::GetModel(pBase));
            char* pslash = strrchr(defaultAnim, '\\');
            if (!pslash)
                return 0;
            strcpy(pslash, "\\Idle.KF");
            char searchName[0x104];
            sprintf(searchName, XENON_DATA_ROOT "Data\\%s\\%s", "Meshes", defaultAnim);
            BSSimpleList<const char*>* pkfFiles = pModelLoader->BuildFileList(searchName, TESModel::GetModel(pBase), 0);
            *pslash = 0;
            for (SInt32 n = 1; n < 6; n++)
            {
                sprintf(searchName, XENON_DATA_ROOT "Data\\%s\\%s\\%sIdle.KF", "Meshes", defaultAnim, animWeaponInfo[n]);
                if (FileFinder::pFinder->Exist(searchName, 0, 0, 0xFFFFFFFF))
                {
                    char* pPath = (char*)FormHeap_Allocate(MAX_PATH);
                    strcpy(pPath, TESModel::GetModel(pBase));
                    char* pfound = strrchr(pPath, '\\');
                    if (pfound)
                    {
                        sprintf(pfound + 1, "%sIdle.KF", animWeaponInfo[n]);
                        pkfFiles->Append(pPath);
                    }
                }
                sprintf(searchName, XENON_DATA_ROOT "Data\\%s\\%s\\%sTorchIdle.KF", "Meshes", defaultAnim, animWeaponInfo[n]);
                if (FileFinder::pFinder->Exist(searchName, 0, 0, 0xFFFFFFFF))
                {
                    char* pPath = (char*)FormHeap_Allocate(MAX_PATH);
                    strcpy(pPath, TESModel::GetModel(pBase));
                    char* pfound = strrchr(pPath, '\\');
                    if (pfound)
                    {
                        sprintf(pfound + 1, "%sTorchIdle.KF", animWeaponInfo[n]);
                        pkfFiles->Append(pPath);
                    }
                }
            }
            pInventoryAnimation->Init(pkfFiles, spInventoryPC, this);
            if (BSSimpleList<NiLight*>* lightPtr = (BSSimpleList<NiLight*>*)m_Extra.GetLight())
            {
                if (lightPtr->m_item)
                    BSShaderManager::GetShadowSceneNode(1)->AddLight(lightPtr->m_item, false);
            }
            g_bForceNonProjectiveShadows = bForceFlag;
            spInventoryPC->UpdateWorldBound();
            spInventoryPC->UpdateNodeBound();
            if (GetCurrentAIProcess())
                pCurrentProcess->RefreshMagicShaderEffects(this, true, false, false);
        }
    }
    else
    {
        if (spInventoryPC)
        {
            delete pInventoryAnimation;
            pInventoryAnimation = 0;
            spInventoryPC = 0;
            if (pInventoryWeaponEffect)
            {
                delete (NiRefObject*)pInventoryWeaponEffect;
                pInventoryWeaponEffect = 0;
            }
        }
    }
    return spInventoryPC;
}

// Whether dead actors can be grabbed.
// GLOBAL PC1.2.1 0x00B14EA0 XB1.2.1 ? PC1.2 0x00B14EA0 PC1.1 0x00AFDEEC PC1.0 0x00AE4794 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bAllowHavokGrabTheLiving;
// GLOBAL PC1.2.1 0x00B38050 XB1.2.1 ? PC1.2 0x00B38050 PC1.1 0x00AF7450 PC1.0 0x00ADE740 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTelekinesisSpringDamping;
// GLOBAL PC1.2.1 0x00B38058 XB1.2.1 ? PC1.2 0x00B38058 PC1.1 0x00AF761C PC1.0 0x00ADE6E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTelekinesisSpringElasticity;
// GLOBAL PC1.2.1 0x00B38060 XB1.2.1 ? PC1.2 0x00B38060 PC1.1 0x00AF7500 PC1.0 0x00ADE588 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTelekinesisObjectDamping;
// GLOBAL PC1.2.1 0x00B38068 XB1.2.1 ? PC1.2 0x00B38068 PC1.1 0x00AF7150 PC1.0 0x00ADE280 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTelekinesisMaxForce;
// GLOBAL PC1.2.1 0x00B38070 XB1.2.1 ? PC1.2 0x00B38070 PC1.1 0x00AF7358 PC1.0 0x00ADE498 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTelekinesisComplexSpringDamping;
// GLOBAL PC1.2.1 0x00B38078 XB1.2.1 ? PC1.2 0x00B38078 PC1.1 0x00AF720C PC1.0 0x00ADE410 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTelekinesisComplexSpringElasticity;
// GLOBAL PC1.2.1 0x00B38080 XB1.2.1 ? PC1.2 0x00B38080 PC1.1 0x00AF75EC PC1.0 0x00ADE2C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTelekinesisComplexObjectDamping;
// GLOBAL PC1.2.1 0x00B38088 XB1.2.1 ? PC1.2 0x00B38088 PC1.1 0x00AF71B8 PC1.0 0x00ADE288 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTelekinesisComplexMaxForce;

// Grabs a reference with a mouse spring. Living actors (unless allowed) and references without 3D are refused; a
// reference without a rigid body is only remembered for grab type 2. The spring is anchored at the body's position
// (offset up for ragdolls), or for a grab (type 1) at the crosshair pick or the point the eye ray hits; the grab
// distance becomes the distance to that point, at least the character's reach. Telekinesis (type 3) takes the
// spring constants from the settings, other grabs scale them by the mass ratio and the body's force multiplier.
// Fixed and keyframed bodies drop the spring instead.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066D120 XB1.2.1 0x824221C8 PC1.2 0x0066CBE0 PC1.1 0x00656FB0 PC1.0 0x00657210 XB1.0 ?.
void PlayerCharacter::CreateMouseSpring(TESObjectREFR* apObject, PlayerCharacter::GrabbingType aeGrabType, float afDistance)
{
    if (!bAllowHavokGrabTheLiving.uValue.b && apObject->IsActor() && !apObject->IsDead(false))
        return;
    if (!apObject || !apObject->GetParentCell())
        return;
    NiNode* pRoot = (NiNode*)apObject->Get3D();
    bhkWorldObject* pbody = FindHeaviestRigidBody(pRoot);
    if (pbody)
    {
    bool bcomplex = BSXFlags::GetFlags(pRoot, 8) || apObject->IsActor();
    pGrabbedObject = apObject;
    eGrabType = aeGrabType;
    fGrabDistance = afDistance;
    // The cinfo's +10 vector is the point in the body, +20 the mouse point in the world; +38 is the maximum
    // relative force and +3C the object damping.
    hkMouseSpringActionCinfo ci;
    float fmassTotal = 0.0f;
    hkVector4 hkvCenterOfMass;
    if (bcomplex)
        bhkRigidBody::CalculateTotalCenterOfMass(pRoot, &hkvCenterOfMass, &fmassTotal);
    else
    {
        bhkRigidBody* pfuzzyBody = (bhkRigidBody*)pbody;
        pfuzzyBody->GetCenterOfMassInWorld(hkvCenterOfMass);
        fmassTotal = pfuzzyBody->GetMass();
    }
    NiPoint3 point;
    NiPoint3 dir;
    GetEyeVector(point, dir);
    TESObjectCELL* pCell = apObject->GetParentCell();
    bhkWorld* pw;
    if (pCell->GetInterior())
        pw = (bhkWorld*)pCell->GetExtra()->GetBHKWorld();
    else
        pw = (bhkWorld*)TESObjectCELL::spExteriorWorld;
    hkRigidBody* prb;
    bool bHaveBody = false;
    if (this->eGrabType == PlayerCharacter::GRAB_NORMAL && pw)
    {
        if (Interface::IsActivatePickFuzzy() && ViewCaster::pFuzzyBody)
        {
            NiPoint3 pd = Interface::GetActivatePickLocation();
            if (!pSaveLoadGame->GetLoading())
                this->fGrabDistance = (pd - point).Length();
            ci.m_mousePositionInWorld.NI2HK(pd);
            prb = ViewCaster::pFuzzyBody ? ViewCaster::pFuzzyBody->Gethk() : 0;

            ci.m_body = prb;
            bHaveBody = true;
        }
        else
        {
        bhkPickData pd;
        CFilter fltr(L_ITEMPICKER);
        fltr.SetGroup(GetCollisionFilter().GetGroup());
        pd.m_filterInfo = fltr.iFilter;
        ((bhkVector4*)&pd)->NI2HKNS(point);
        NiPoint3 springLoc = dir * this->fGrabDistance;
        pd.SetLength(springLoc);
        if (pw->PickObject(pd) && (prb = pd.GethkRigidBody()) != 0)
        {
            ci.m_body = prb;
            this->fGrabDistance = pd.m_hitFraction * this->fGrabDistance;
            NiPoint3 mousePoint = point + dir * this->fGrabDistance;
            ci.m_mousePositionInWorld.NI2HK(mousePoint);
            bHaveBody = true;
        }
        }
    }
    if (!bHaveBody)
    {
    ci.m_mousePositionInWorld.FromHK(&hkvCenterOfMass);
    hkVector4 tmphk;
    if (bcomplex)
    {
        hkVector4 addition;
        NI2HKNS(addition, pRoot->GetWorldRotate() * NiPoint3::UNIT_Z);
        ci.m_mousePositionInWorld.ToHK(tmphk);
        tmphk.add4(addition);
        ci.m_mousePositionInWorld.FromHK(&tmphk);
    }
    if (!pSaveLoadGame->GetLoading())
    {
        NiPoint3 mousePoint;
        HK2NI(&mousePoint, &ci.m_mousePositionInWorld.ToHK(tmphk));
        this->fGrabDistance = (mousePoint - point).Length();
    }
    prb = (hkRigidBody*)pbody->phkObject;
    ci.m_body = prb;
    }
    prb = ci.m_body;
    if (!prb->getWorld() || prb->getMotionType() == hkMotion::MOTION_FIXED
        || prb->getMotionType() == hkMotion::MOTION_KEYFRAMED)
    {
        DestroyMouseSpring();
        return;
    }
    if (bhkCharacterController* pcon = GetCharController())
    {
        float fradius = HK2NI(pcon->GetRadius());
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        fradius = fradius + 5.0f;
#else
        fradius = fradius + 5.0;
#endif
        if (this->fGrabDistance < fradius)
            this->fGrabDistance = fradius;
    }
    if (this->eGrabType == PlayerCharacter::GRAB_TELEKINESIS)
    {
        if (bcomplex)
        {
            ci.m_springDamping = *fMagicTelekinesisComplexSpringDamping.GetFloatPtr();
            ci.m_springElasticity = *fMagicTelekinesisComplexSpringElasticity.GetFloatPtr();
            ci.m_objectDamping = *fMagicTelekinesisComplexObjectDamping.GetFloatPtr();
            ci.m_maxRelativeForce = *fMagicTelekinesisComplexMaxForce.GetFloatPtr();
        }
        else
        {
            ci.m_springDamping = *fMagicTelekinesisSpringDamping.GetFloatPtr();
            ci.m_springElasticity = *fMagicTelekinesisSpringElasticity.GetFloatPtr();
            ci.m_objectDamping = *fMagicTelekinesisObjectDamping.GetFloatPtr();
            ci.m_maxRelativeForce = *fMagicTelekinesisMaxForce.GetFloatPtr();
        }
    }
    else
    {
        float fscaleForce = 1.0f;
        float fscaleElasticity = 1.0f;
        if (((TESObjectREFR*)this->pGrabbedObject)->IsActor())
        {
            float fmassObject = prb->getRigidMotion()->getMass();
            if (fmassObject > 0.0f && fmassObject < fmassTotal)
                fscaleForce = 1.0f - fmassObject / fmassTotal;
            fscaleForce = TESHavokUtilities::GetMouseSpringForceMult(prb) * fscaleForce;
        }
        else if ((pbody->GetCollisionFilter().iFilter & 0x3F) == 0xE)
        {
            fscaleElasticity = 0.1f;
            fscaleForce = 0.5f;
        }
        ci.m_springDamping = 0.5f;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        ci.m_springElasticity = fscaleElasticity * 0.20000000298023224;
#else
        ci.m_springElasticity = fscaleElasticity * 0.2f;
#endif
        ci.m_objectDamping = 0.75f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        ci.m_maxRelativeForce = fscaleForce * 1000.0f;
#else
        ci.m_maxRelativeForce = fscaleForce * 1000.0;
#endif
    }
    hkVector4 kLocal;
    ci.m_mousePositionInWorld.ToHK(kLocal);
    kLocal.sub4(prb->getTransform().getTranslation());
    hkVector4 kInBody;
    ci.m_positionInRbLocal.ToHK(kInBody).setRotatedInverseDir(prb->getTransform().getRotation(), kLocal);
    ci.m_positionInRbLocal.FromHK(&kInBody);
    if (bhkWorld* pLockWorld = (bhkWorld*)((TESObjectREFR*)this->pGrabbedObject)->GetParentCell()->GetBHKWorld())
        pLockWorld->MarkForWrite();
    spGrabSpring = new bhkMouseSpringAction(&ci);
    spGrabSpring->Add((bhkWorld*)((TESObjectREFR*)this->pGrabbedObject)->GetParentCell()->GetBHKWorld());
    if (bhkWorld* pLockWorld = (bhkWorld*)((TESObjectREFR*)this->pGrabbedObject)->GetParentCell()->GetBHKWorld())
        pLockWorld->UnMarkForWrite();
    }
    else
    if (aeGrabType == PlayerCharacter::GRAB_INVENTORY_DROP)
    {
        this->pGrabbedObject = apObject;
        this->eGrabType = PlayerCharacter::GRAB_INVENTORY_DROP;
        this->fGrabDistance = afDistance;
    }
}

// Alpha of the player's third person body.

// Switches the player between first and third person: culls one root and shows the other (placing the third
// person body at the player's position and heading), moves the magic node effects to the shown skeleton, and
// refreshes the torch light, the lighting property and the process.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00664F70 XB1.2.1 0x82418D58 PC1.2 0x00664A20 PC1.1 0x00651860 PC1.0 0x00651AF0 XB1.0 ?.
void PlayerCharacter::Show1stPerson(bool abFirstPerson)
{
    if (!sp1stPerson3D || !Character::Get3D())
        return;
    if (abFirstPerson)
    {
        if (!sp1stPerson3D->GetAppCulled() || IsDead(false) || bTemp3rdPerson)
            return;
    }
    else if (!Character::Get3D()->GetAppCulled())
        return;
    Character::Get3D()->SetAppCulled(abFirstPerson);
    sp1stPerson3D->SetAppCulled(!abFirstPerson);
    if (abFirstPerson)
    {
        NiNode* pBody = (NiNode*)Character::Get3D();
        pBody->m_kLocal.m_Translate = GetLocationOnReference();
        NiMatrix3 rot;
        rot.MakeZRotation(GetHeading());
        pBody->m_kLocal.m_Rotate = MultipleMatrixByRace(rot, false);
        fPlayerCameraAlpha = 1.0f;
        UpdateAlpha();
        Animation* panim = TESObjectREFR::GetAnimation();
        if (panim)
            panim->UpdateMovement(this);
        else
            pBody->Update(0.0f, false);
    }
    if (GetShouldCheckMagicNode())
    {
        Animation* panimFrom = !abFirstPerson ? p1stPersonAnimation : TESObjectREFR::GetAnimation();
        Animation* panimTo = abFirstPerson ? p1stPersonAnimation : TESObjectREFR::GetAnimation();
        NiAVObject* pobj = panimFrom->GetControllerManager()->GetObjectPalette()->GetAVObject("magicNode");
        NiNode* pnodeFrom = pobj ? pobj->IsNode() : 0;
        pobj = panimTo->GetControllerManager()->GetObjectPalette()->GetAVObject("magicNode");
        NiNode* pnodeTo = pobj ? pobj->IsNode() : 0;
        if (pnodeFrom && pnodeTo)
        {
            for (UInt32 I = 0; I < pnodeFrom->GetArrayCount(); I++)
            {
                NiPointer<NiAVObject> pchild = pnodeFrom->DetachChildAt(I);
                if (pchild)
                    pnodeTo->AttachChild(pchild, true);
            }
        }
    }
    NiNode* p3dObj = (NiNode*)Get3D();
    if (abFirstPerson)
        p3dObj = (NiNode*)(!(p3dObj->GetArrayCount() > 0) ? 0 : p3dObj->m_kChildren.m_pBase[0].m_pObject);
    EnableTorchLight();
    InitLightingPropertyPtr(p3dObj);
    ((BaseProcess*)pCurrentProcess)->RefreshMagicShaderEffects(this, true, true, false);
}

// GLOBAL PC1.2.1 0x00B38BF0 XB1.2.1 0x82A73BBC PC1.2 0x00B38BF0 PC1.1 0x00AF8944 PC1.0 0x00ADF9C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sPlayerLeavingBorderRegion;

// Whether the character controller stands on support (flag 0x100).
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool PlayerBorderReturn_Supported(bhkCharacterController* apController)
{
    return ((apController->GetFlags() >> 8) & 1) ? true : false;
}

// Puts a node at a position and updates it.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void PlayerBorderReturn_Place(NiNode* apNode, const NiPoint3& arPos)
{
    apNode->SetTranslate(arPos);
    bhkNiCollisionObject::ResetSim(apNode, 1);
}

// Sends the player back from the border of the world to the last position inside it. With the message box the
// player is moved through the cell or world space change; otherwise the player (or the horse ridden) is placed
// back directly, keeping its height when the controller is not on the ground.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0066FF10 XB1.2.1 0x824141F8 PC1.2 0x0066F9D0 PC1.1 0x00659640 PC1.0 0x006598A0 XB1.0 ?.
void PlayerCharacter::ReturnToLastKnownGoodPosition(bool abPositionPlayer)
{
    if (!pLastKnownGoodLocation)
        return;
    if (abPositionPlayer)
    {
        Interface::CreateModalMessageMenu(sPlayerLeavingBorderRegion.uValue.str, 1, sOk.uValue.str, 0);
        if (!this->pLastKnownGoodLocation)
            return;
        UInt32 eType = this->pLastKnownGoodLocation->GetFormType();
        switch (eType)
        {
        case 0x30:
            PositionPlayer(LastKnownGoodPosition, data.Angle, (TESObjectCELL*)this->pLastKnownGoodLocation, 0);
            break;
        case 0x35:
            PositionPlayerExterior(this->LastKnownGoodPosition, data.Angle, (TESWorldSpace*)this->pLastKnownGoodLocation, 0);
            break;
        }
        return;
    }
    Actor* pMover = this;
    if (pHorseRider)
        pMover = this->pHorseRider;
    Interface::ShowText(sPlayerLeavingBorderRegion.uValue.str, 0, 1, 2.0f);
    bhkCharacterController* pController = pMover->GetCharController();
    if (pController && !PlayerBorderReturn_Supported(pController))
        this->LastKnownGoodPosition.z = pMover->GetData()->Location.z;
    pMover->SetLocationOnReference(this->LastKnownGoodPosition);
    if (pController)
        pController->SetPosition(this->LastKnownGoodPosition);
    TESObjectCELL* pCell = (TESObjectCELL*)this->pLastKnownGoodLocation;
    if (pCell)
    {
        UInt32 eCellType = pCell->GetFormType();
        switch (eCellType)
        {
        case CELL_ID:
            break;
        case WRLD_ID:
        {
            SInt32 iX = FastFloatToInt(this->LastKnownGoodPosition.x);
            SInt32 iY = FastFloatToInt(this->LastKnownGoodPosition.y);
            pCell = pDataHandler->GetCellFromCellCoord(iX >> 12, iY >> 12, (TESWorldSpace*)pCell, 0);
            break;
        }
        default:
            pCell = 0;
            break;
        }
        if (pCell)
        {
            pMover->SetParentCell(pCell);
            SetParentCell(pCell);
        }
    }
    NiNode* pThird = (NiNode*)Character::Get3D();
    NiNode* pFirst = (NiNode*)(NiAVObject*)sp1stPerson3D;
    pThird->m_kLocal.m_Translate = this->LastKnownGoodPosition;
    pFirst->m_kLocal.m_Translate = this->LastKnownGoodPosition;
    bhkNiCollisionObject::ResetSim(pThird, 1);
    bhkNiCollisionObject::ResetSim(pFirst, 1);
    pThird->Update(0.0f, false);
    pFirst->Update(0.0f, false);
    if (pHorseRider)
    {
        NiNode* pHorse = (NiNode*)pHorseRider->Get3D();
        PlayerBorderReturn_Place(pHorse, this->LastKnownGoodPosition);
        pHorse->Update(0.0f, false);
    }
}

// GLOBAL PC1.2.1 0x00B38B38 XB1.2.1 ? PC1.2 0x00B38B38 PC1.1 0x00AF80F8 PC1.0 0x00ADF7F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoFastTravelCombat;
// GLOBAL PC1.2.1 0x00B38B60 XB1.2.1 ? PC1.2 0x00B38B60 PC1.1 0x00AF7BF0 PC1.0 0x00ADEFD8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoFastTravelAlarm;
// GLOBAL PC1.2.1 0x00B38B48 XB1.2.1 ? PC1.2 0x00B38B48 PC1.1 0x00AF7E0C PC1.0 0x00ADEE80 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoFastTravelScriptBlock;
// GLOBAL PC1.2.1 0x00B38B58 XB1.2.1 ? PC1.2 0x00B38B58 PC1.1 0x00AF7EF8 PC1.0 0x00ADE940 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sFastTravelNoTravelHealthDamage;
// GLOBAL PC1.2.1 0x00B38B40 XB1.2.1 ? PC1.2 0x00B38B40 PC1.1 0x00AF7918 PC1.0 0x00ADEE08 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoFastTravelCell;

// Whether the player may fast travel: not in combat, not pursued by guards, not taking health damage, not blocked
// by script, not over-encumbered or paralyzed, with health and fatigue, and from a cell or world space that allows
// it. Shows the refusal message otherwise.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006640D0 XB1.2.1 0x8240DE20 PC1.2 0x00663B80 PC1.1 0x006508E0 PC1.0 0x00650B70 XB1.0 ?.
bool PlayerCharacter::CanFastTravel()
{
    char pstring[0x1F4];
    bool bretval = false;
    if (pPlayer->IsPlayerCharacterInCombat(false))
    {
        sprintf(pstring, sNoFastTravelCombat.uValue.str);
        Interface::ShowText(pstring, 0, 1, -1.0f);
        return false;
    }
    BSSimpleList<TESObjectREFR*>* preflist = g_processManager.IsActorTargetingREFinPackage(pPlayer, PTYPE_ALARM, 0);
    if (preflist && !preflist->IsEmpty())
    {
        sprintf(pstring, sNoFastTravelAlarm.uValue.str);
        Interface::ShowText(pstring, 0, 1, -1.0f);
        preflist->RemoveAll();
        delete preflist;
        return false;
    }
    BSSimpleList<ActiveEffect*>* plist = GetActiveEffectList();
    if (pCurrentProcess && plist)
    {
        for (BSSimpleList<ActiveEffect*>* pIter = plist; pIter; )
        {
            BSSimpleList<ActiveEffect*>* pnext = pIter->m_pkNext;
            if (!pnext && !pIter->m_item)
                break;
            ActiveEffect* peffect = pIter->m_item;
            if (peffect && peffect->IsCausingDamage())
            {
                sprintf(pstring, sFastTravelNoTravelHealthDamage.uValue.str);
                Interface::ShowText(pstring, 0, 1, -1.0f);
                return false;
            }
            pIter = pnext;
        }
    }
    if (!bCanFastTravel)
    {
        sprintf(pstring, sNoFastTravelScriptBlock.uValue.str);
        Interface::ShowText(pstring, 0, 1, -1.0f);
        return false;
    }
    if (pPlayer->IsOverEncumbered()
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
        || pPlayer->IsParalyzed()
#endif
        || pPlayer->GetActorValue(ActorValue::FATIGUE) < 1
        || pPlayer->GetActorValue(ActorValue::HEALTH) < 1)
        return false;
    if (GetParentCell())
        bretval = !GetParentCell()->CantTravelFrom();
    else
    {
        TESWorldSpace* pworld = GetWorldSpace();
        if (pworld)
            bretval = !pworld->CantTravelFrom();
    }
    if (!bretval)
    {
        sprintf(pstring, sNoFastTravelCell.uValue.str);
        Interface::ShowText(pstring, 0, 1, -1.0f);
    }
    return bretval;
}

// Whether the dialogue zoom is still easing in.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// GLOBAL PC1.2.1 0x00B3BCD1 XB1.2.1 ? PC1.2 0x00B3BCD1 PC1.1 0x00AFE388 PC1.0 0x00AE4C08 XB1.0 ?. Name src: inferred
bool g_bDialogueZoomEasing;
#else
// GLOBAL PC1.2.1 0x00B3BCD1 XB1.2.1 ? PC1.2 0x00B3BCD1 PC1.1 0x00AFE388 PC1.0 0x00AE4C08 XB1.0 ?. Name src: inferred
UInt32 g_bDialogueZoomEasing; // 1.0/1.1: a dword flag
#endif

// GLOBAL PC1.2.1 0x00B14F10 XB1.2.1 ? PC1.2 0x00B14F10 PC1.1 0x00AFE054 PC1.0 0x00AE48FC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDlgFocus;
// GLOBAL PC1.2.1 0x00B14F18 XB1.2.1 ? PC1.2 0x00B14F18 PC1.1 0x00AFE018 PC1.0 0x00AE48C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDlgLookDegStart;
// GLOBAL PC1.2.1 0x00B14F20 XB1.2.1 ? PC1.2 0x00B14F20 PC1.1 0x00AFDF5C PC1.0 0x00AE4804 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDlgLookDegStop;
// GLOBAL PC1.2.1 0x00B14F28 XB1.2.1 ? PC1.2 0x00B14F28 PC1.1 0x00AFDEE4 PC1.0 0x00AE478C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDlgLookAdj;
// GLOBAL PC1.2.1 0x00B14F30 XB1.2.1 ? PC1.2 0x00B14F30 PC1.1 0x00AFDF64 PC1.0 0x00AE480C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDlgLookMult;
// Whether the player is still turning its pitch towards the speaker.
// GLOBAL PC1.2.1 0x00B3BAC8 XB1.2.1 ? PC1.2 0x00B3BAC8 PC1.1 0x00AFDE74 PC1.0 0x00AE471C XB1.0 ?. Name src: inferred

// Zooms the camera onto a speaker in dialogue: leaves the forced first person view, and when the speaker is in the
// player's cell or world space aims the camera at the speaker's head, blends the field of view towards framing it
// by the zoom, and unless abNoTurn turns the player's pitch and heading towards the speaker in first person and
// updates both animations. When nothing was framed the field of view follows the distance to the speaker.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066C6F0 XB1.2.1 0x8241A0F0 PC1.2 0x0066C1B0 PC1.1 0x00656620 PC1.0 0x00656880 XB1.0 ?.
void PlayerCharacter::FocusOnActor(Actor* apActor, float afZoomPercent, bool abOnlyZoom)
{
    // GLOBAL PC1.2.1 0x00B3BCD0 XB1.2.1 ? PC1.2 0x00B3BCD0 PC1.1 0x00AFE384 PC1.0 0x00AE4C04 XB1.0 ?. Name src: inferred
    static bool g_bDialoguePitching;
    if (!apActor)
        return;
    if (afZoomPercent == 1.0f)
        fFOV = 75.0f;
    if (bVanityMode)
    {
        fautoVanityDelay = 0.0f;
        bAutoVanityMode = 0;
        bVanityMode = 0;
        Show1stPerson(!b3rdPerson);
    }
    TESForm* pSpeakerPlace;
    TESForm* pPlace;
    if (GetParentCell() && GetParentCell()->GetInterior())
    {
        pSpeakerPlace = apActor->GetParentCell();
        pPlace = GetParentCell();
    }
    else
    {
        pSpeakerPlace = (TESForm*)apActor->GetWorldSpace();
        pPlace = (TESForm*)GetWorldSpace();
    }
    if (pSpeakerPlace != pPlace)
        return;
    NiPoint3 src = p1stPersonCamera->GetWorldTranslate();
    bool bcalculated = false;
    if (apActor->Get3D())
    {
        NiNode* phead = (NiNode*)apActor->GetFaceNodeSkinned(0);
        if (phead)
        {
            NiPoint3 target;
            if (phead->GetAppCulled())
            {
                phead->SetAppCulled(false);
                phead->Update(0.0f, false);
                phead->UpdateWorldBound();
                phead->SetAppCulled(true);
            }
            if (g_bDialogueZoomEasing && afZoomPercent < 1.0f)
                g_bDialogueZoomEasing = false;
            target = phead->GetWorldBound().m_kCenter;
            target.z += fDlgLookAdj.uValue.f;
            src.x -= target.x;
            src.y -= target.y;
            src.z -= target.z;
            SceneGraph* pWorldRoot = Main::spWorldRoot;
            if (pWorldRoot->GetCamera())
            {
                bcalculated = true;
                if (!g_bDialogueZoomEasing)
                {
                    float fRadius = phead->GetWorldBound().m_fRadius;
                    float fdesiredFOV = (float)((float)atan((float)(fRadius
                        * fDlgFocus.GetFloat() / src.Length())) * 100.0f);
                    if (fdesiredFOV >= *SceneGraph::fDefaultFOV.GetFloatPtr())
                        fdesiredFOV = *SceneGraph::fDefaultFOV.GetFloatPtr();
                    float fBlend = afZoomPercent < 1.0f ? afZoomPercent : 1.0f;
                    float fscaledFOV = fdesiredFOV + (this->fFOV - fdesiredFOV) * (1.0f - fBlend);
                    pWorldRoot->SetCameraFOV(fscaledFOV, false);
                    BSShaderManager::SetFOV(fscaledFOV);
                    if (afZoomPercent >= 1.0f)
                        g_bDialogueZoomEasing = true;
                }
            }
        }
        else
        {
            NiPoint3 target = apActor->GetLocationOnReference();
            target.z = apActor->GetScale() * fEyeHeight + target.z;
            src.x -= target.x;
            src.y -= target.y;
            src.z -= target.z;
        }
        if (!abOnlyZoom)
        {
            float ftargetAngle = (float)asin(src.z / src.Length());
            float fangleDelta = ftargetAngle - GetAngleX();
            float fAbs = (float)fabs((double)fangleDelta);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            if (fAbs > fDlgLookDegStart.uValue.f * 0.01745329238474369)
#else
            if (fAbs > fDlgLookDegStart.uValue.f * 0.017453292f)
#endif
                g_bDialoguePitching = true;
            if (g_bDialoguePitching)
            {
                fangleDelta *= *fDlgLookMult.GetFloatPtr();
                ModLooking(fangleDelta);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                if (fAbs < *fDlgLookDegStop.GetFloatPtr() * 0.01745329238474369)
#else
                if (fAbs < *fDlgLookDegStop.GetFloatPtr() * 0.017453292f)
#endif
                    g_bDialoguePitching = false;
            }
            if (!GetSitSleepState())
                SetHeading((TESObjectREFR*)apActor);
            else
            {
                float fheadingTarget = PathHigh::GetZAngleFromVector(-src);
                fSitHeadingDelta = (float)(fheadingTarget - MobileObject::GetHeading());
            }
            g_fCameraHeading = GetHeading();
            fLooking = GetAngleX();
            SetFirstPerson(true);
            ClearMoveMode(0x3F);
            this->b3rdPerson = true;
            PickAnimations(1.0f, 1.0f);
            b3rdPerson = false;
            float fDelta = appTimer.GetSeconds();
            Animation* pAnim = TESObjectREFR::GetAnimation();
            pAnim->Update(this, fDelta, -1.0f);
            p1stPersonAnimation->Update(this, appTimer.GetSeconds(), -1.0f);
            Actor::Update(0.0f);
            UpdateRefLight();
        }
        if (bcalculated)
            return;
    }
    float fDistance = src.Length();
    SetFOV((float)(SInt32)((fDistance - 45.0f) / 100.0f * 25.0f + 15.0f));
}

// Finds where to drop an item in front of the player, at the drop distance along the view. A ray from the eye
// stops the spot short of walls (giving up when it would end inside the player), and a sphere of the item's size
// must fit there. Dropping several items fans out up to ten directions around the view; a single item steps the
// view angle on, so a run of single drops spreads out. When nothing fits, a multiple drop falls back to the
// player's position raised by half the item size.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066E0D0 XB1.2.1 0x82423370 PC1.2 0x0066DB90 PC1.1 0x0065B020 PC1.0 0x0065B270 XB1.0 ?.
bool PlayerCharacter::GetDropPoint(TESBoundObject* apObject, NiPoint3& aPoint, bool abAllowBackupPoint, bool abAdvanceExtraRotate)
{
    float fmodelDiameter = TESModel::GetModelBoundSize(apObject) * 2.0f;
    float fRadius = HK2NI(pPlayer->GetCharController()->GetRadius());
    float fpickLength = GetScale() * fPlayerDropDistance.uValue.f;
    NiPoint3 origin;
    NiPoint3 dir;
    GetEyeVector(origin, dir);
    NiMatrix3 extraRot;
    if (abAdvanceExtraRotate)
    {
        if (this->fDropAngleMod != 0.0f)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fStep = (float)(fmodelDiameter * 0.5f / fpickLength);
#else
            float fStep = (float)(fmodelDiameter * 0.5 / fpickLength);
#endif
            fStep = asin(fStep);
            this->fDropAngleMod = this->fDropAngleMod + fStep;
        }
        extraRot.MakeZRotation(this->fDropAngleMod);
        fLastDropAngleMod = this->fDropAngleMod;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float fStep = (float)(fmodelDiameter * 0.5f / fpickLength);
#else
        float fStep = (float)(fmodelDiameter * 0.5 / fpickLength);
#endif
        fStep = asin(fStep);
        float frotate = this->fDropAngleMod + fStep;
        this->fDropAngleMod = frotate;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (frotate > 6.2831854820251465f)
            this->fDropAngleMod = (float)(frotate - 6.2831854820251465f);
#else
        if (frotate > 6.2831854820251465)
            this->fDropAngleMod = (float)(frotate - 6.2831854820251465);
#endif
    }
    else
        extraRot.MakeZRotation(this->fLastDropAngleMod);
    bool bfoundPoint = false;
    SInt32 iTries = (UInt8)abAllowBackupPoint ? 10 : 0;
    for (SInt32 i = 0; !bfoundPoint && i <= iTries; i++)
    {
        NiPoint3 testDirection = extraRot * dir;
        if (i)
        {
            testDirection.z = 0.0f;
            testDirection.Unitize();
            NiMatrix3 backupTestRot;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            backupTestRot.MakeZRotation(6.2831854820251465f / (float)iTries * (float)(i - 1));
#else
            backupTestRot.MakeZRotation(6.2831854820251465 / (float)iTries * (float)(i - 1));
#endif
            testDirection = backupTestRot * testDirection;
        }
        bool bClear = false;
        bhkPickData pd;
        pd.m_filterInfo = CFilter(L_DROPPINGPICK, pPlayer->GetCollisionFilter().GetGroup(), P_OTHER).iFilter;
        pd.SetFrom(origin);
        pd.SetLength(testDirection * (fpickLength + fmodelDiameter));
        hkAllRayHitCollector pcollector;
        pd.SetAllCollector(&pcollector);
        TESObjectCELL* pPickCell = pPlayer->GetParentCell();
        bhkWorld* pPickWorld = pPickCell->GetInterior() ? (bhkWorld*)pPickCell->ExtraData.GetBHKWorld() : (bhkWorld*)TESObjectCELL::spExteriorWorld;
        if (pPickWorld->PickObject(pd))
        {
            // Stop half the item short of the hit; a spot that ends inside the player is no good.
            float fHitDist = pcollector.m_hits[0].m_hitFraction * (fpickLength + fmodelDiameter);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fScale = fHitDist - fmodelDiameter * 0.5f;
#else
            float fScale = fHitDist - fmodelDiameter * 0.5;
#endif
            testDirection *= fScale;
            aPoint = origin + testDirection;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fClear = NiPoint3(testDirection.x, testDirection.y, 0.0f).Length() - fmodelDiameter * 0.5f;
#else
            float fClear = NiPoint3(testDirection.x, testDirection.y, 0.0f).Length() - fmodelDiameter * 0.5;
#endif
            if (fClear - fRadius > 0.0)
                bClear = true;
        }
        else
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            testDirection *= fmodelDiameter * 0.5f + fpickLength;
#else
            testDirection *= fmodelDiameter * 0.5 + fpickLength;
#endif
            aPoint = origin + testDirection;
            bClear = true;
        }
        if (bClear)
        {
            // A sphere of the item's size must not touch anything at the spot.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            bhkSphereShape* pshape = new bhkSphereShape((float)(fmodelDiameter * 0.5f), true);
#else
            bhkSphereShape* pshape = new bhkSphereShape((float)(fmodelDiameter * 0.5), true);
#endif
            CFilter filter(L_DROPPINGPICK, pPlayer->GetCollisionFilter().GetGroup(), P_OTHER);
            hkSimpleShapePhantomCinfo info;
            info.m_collisionFilterInfo = filter.iFilter;
            info.m_shape = pshape ? static_cast<hkShape*>(pshape->phkObject) : 0;
            bhkVector4* pRotation = &info.m_transform.Rot.Col0;
            pRotation[0].fY = 0.0f; pRotation[0].fZ = 0.0f; pRotation[0].fW = 0.0f;
            pRotation[1].fX = 0.0f; pRotation[1].fZ = 0.0f; pRotation[1].fW = 0.0f;
            pRotation[2].fX = 0.0f; pRotation[2].fY = 0.0f; pRotation[2].fW = 0.0f;
            pRotation[0].fX = 1.0f;
            pRotation[1].fY = 1.0f;
            pRotation[2].fZ = 1.0f;
            info.m_transform.Trans.set(0.0f, 0.0f, 0.0f, 0.0f);
            hkVector4 location;
            location(0) = (float)(aPoint.x * 0.1428767293691635f);
            location(1) = (float)(aPoint.y * 0.1428767293691635f);
            location(2) = (float)(aPoint.z * 0.1428767293691635f);
            info.m_transform.Trans.FromHK(&location);
            bhkSimpleShapePhantom pphantom(&info);
            TESObjectCELL* pPhantomCell = GetParentCell();
            pphantom.Add((bhkWorld*)(pPhantomCell->GetInterior()
                ? (bhkWorld*)pPhantomCell->ExtraData.GetBHKWorld() : TESObjectCELL::spExteriorWorld));
            hkAllCdBodyPairCollector collector;
            collector.reset();
            hkShapePhantom* pHkPhantom = (hkShapePhantom*)pphantom.phkObject;
            if (pHkPhantom)
            {
                pphantom.MarkWrite();
                pHkPhantom->getPenetrations(collector);
                pphantom.MarkWrite();
            }
            pphantom.Remove();
            if (pshape)
                delete pshape;
            if (!collector.getHits().getSize())
                bfoundPoint = true;
        }
    }
    if (!bfoundPoint && (UInt8)abAllowBackupPoint)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float fHalf = (float)(fmodelDiameter * 0.5f);
#else
        float fHalf = (float)(fmodelDiameter * 0.5);
#endif
        float fLift = (64.0f < fHalf) ? 64.0f : fHalf;
        aPoint = data.Location;
        aPoint.z += fLift;
        return true;
    }
    return bfoundPoint;
}

// GLOBAL PC1.2.1 0x00B14EE8 XB1.2.1 ? PC1.2 0x00B14EE8 PC1.1 0x00AFDFA4 PC1.0 0x00AE484C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fMouseSensitivity;
// Name & locals src: OR PDB. GLOBAL PC1.2.1 0x00B14F38 XB1.2.1 ? PC1.2 0x00B14F38 PC1.1 0x00AFDF9C PC1.0 0x00AE4844 XB1.0 ?
extern SettingT<INISettingCollection> bInvertYValues;

// Moves the free camera: turns it with the mouse (inverted Y when set), moves it with the movement keys along its
// facing, and places the world camera there.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006643A0 XB1.2.1 0x82412508 PC1.2 0x00663E50 PC1.1 0x0064BE50 PC1.0 0x0064C0E0 XB1.0 ?.
void PlayerCharacter::UpdateUFOCamera()
{
    Controls* pControls = appMain->GetControls();
    SInt32 imouseX = pControls->GetMouseAxis(1);
    SInt32 imouseY = pControls->GetMouseAxis(2);
    if (bInvertYValues.uValue.b)
        imouseY = -imouseY;
    fUFOCameraHeading += imouseX * fMouseSensitivity.uValue.f;
    fUFOCameraPitch += imouseY * fMouseSensitivity.uValue.f;
    NiMatrix3 ufoheadingRot;
    ufoheadingRot.MakeZRotation(this->fUFOCameraHeading);
    NiMatrix3 ufopitchRot;
    ufopitchRot.MakeXRotation(this->fUFOCameraPitch);
    NiMatrix3 ufocameraRot = ufoheadingRot * ufopitchRot;
    NiPoint3 translation = NiPoint3::ZERO;
#ifdef VIBLIVION_OBSE
    float fstep = OBSEHooks::FlyCamSpeed();    // SetFlyCameraSpeedMult
#else
    float fstep = 10.0f;
#endif
    if (pControls->GetUserAction(UACTN_FORWARD, TF_NORMAL))
        translation.y += fstep;
    if (pControls->GetUserAction(UACTN_BACK, TF_NORMAL))
        translation.y -= fstep;
    if (pControls->GetUserAction(UACTN_SLDRIGHT, TF_NORMAL))
        translation.x += fstep;
    if (pControls->GetUserAction(UACTN_SLDLEFT, TF_NORMAL))
        translation.x -= fstep;
    translation = ufocameraRot * translation;
    UFOCameraPos += translation;
    SceneGraph* pWorldRoot = Main::spWorldRoot;
    pWorldRoot->GetAt(0)->m_kLocal.m_Translate = this->UFOCameraPos;
    pWorldRoot->GetAt(0)->m_kLocal.m_Rotate = ufocameraRot;
    pWorldRoot->GetAt(0)->Update(0.0f, false);
}

// GLOBAL PC1.2.1 0x00B37B58 XB1.2.1 ? PC1.2 0x00B37B58 PC1.1 0x00AF6770 PC1.0 0x00ADDEA0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fGrabPower;
// GLOBAL PC1.2.1 0x00B36C98 XB1.2.1 ? PC1.2 0x00B36C98 PC1.1 0x00AF5A20 PC1.0 0x00ADCB50 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fObjectWeightPickupDetectionMult;

class bhkCollisionObject;

// Updates grabbing with the grab key: drops the held body on release, moves it while held, and on a new press
// grabs the reference under the crosshair when the player is strong enough to lift it. Grabbing an owned item in
// an interior counts as a crime: theft for items, trespass otherwise.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00671170 XB1.2.1 0x82421D50 PC1.2 0x00670C30 PC1.1 0x0065B950 PC1.0 0x0065BBA0 XB1.0 ?.
void PlayerCharacter::HandlePhysicsGrab(float afTimeDelta)
{
    Controls* pcontrols = appMain->GetControls();
    bool bbuttonPressed = pcontrols->GetUserAction(UACTN_GRAB, TF_PRESSED) != 0;
    bool bbuttonHeld = pcontrols->GetUserAction(UACTN_GRAB, TF_NORMAL) != 0;
    if (bbuttonPressed)
        InterfaceManager::Instance(0, 1)->SetDragDroppingState(0);
    UInt32 uiMode = InterfaceManager::Instance(0, 1)->GetDragDroppingState();
    bool bClick = uiMode == 1;
    bool bDrag = uiMode == 2;
    if (uiMode == 1)
        InterfaceManager::Instance(0, 1)->SetDragDroppingState(2);
    if (!bbuttonPressed && !bbuttonHeld && !spGrabSpring && !bClick && !bDrag)
        return;
    if (spGrabSpring)
    {
        if (eGrabType != PlayerCharacter::GRAB_NORMAL)
            return;
        if (!bbuttonHeld && !bDrag)
            DestroyMouseSpring();
        else
            PlayerCharacter::UpdateMouseSpring(afTimeDelta);
        return;
    }
    if ((!bbuttonPressed && !bClick) || this->eGrabType)
        return;
    TESObjectREFR* pObject = Interface::GetActivateREFR();
    if (!pObject)
        return;
    NiAVObject* p3D = pObject->Get3D();
    if (!p3D)
        return;
    bhkCollisionObject* pCollision = FindFirstCollisionObject(p3D);
    if (!pCollision)
        return;
    bhkWorldObject* pBody = pCollision->spWorldObject;
    if (!pBody)
        return;
    hkRigidBody* pRigid = (hkRigidBody*)pBody->phkObject;
    if (!pRigid || !pRigid->getWorld())
        return;
    float fMass = pRigid->getMass();
    if (!(GetActorFloatValue(ActorValue::STRENGTH) * *fGrabPower.GetFloatPtr() >= fMass))
        return;
    CreateMouseSpring(pObject, PlayerCharacter::GRAB_NORMAL, 1000.0f);
    pObject->AddChange(CHANGE_REFR_HAVOK_MOVE);
    if (!spGrabSpring || !pObject->GetOwner() || pObject->IsAnOwner(pPlayer, true) || !pPlayer->GetParentCell()
        || !pPlayer->GetParentCell()->GetInterior())
        return;
    float fweight = TESWeightForm::GetFormWeight(pObject);
    float fDetection = *fObjectWeightPickupDetectionMult.GetFloatPtr() * fweight;
    ((BaseProcess*)pCurrentProcess)->SetDetectionModifier(fDetection);
    switch (pObject->GetObjectReference()->GetFormType())
    {
    case ACTI_ID:
    case CONT_ID:
    case DOOR_ID:
    case GRAS_ID:
    case TREE_ID:
    case FLOR_ID:
    case FURN_ID:
        TrespassAlarm(pPlayer, pObject->GetOwner(), -1);
        break;
    case LIGH_ID:
        // A light that can be carried is stolen; any other is trespass.
        if (((TESObjectLIGH*)pObject->GetObjectReference())->GetCanCarry())
            StealAlarm(pObject, pObject->GetObjectReference(), 1, 0, pObject->GetOwner());
        else
            TrespassAlarm(pPlayer, pObject->GetOwner(), -1);
        break;
    case APPA_ID:
    case ARMO_ID:
    case BOOK_ID:
    case CLOT_ID:
    case INGR_ID:
    case MISC_ID:
    case WEAP_ID:
    case AMMO_ID:
    case SLGM_ID:
    case KEYM_ID:
    case ALCH_ID:
    case SGST_ID:
        StealAlarm(pObject, pObject->GetObjectReference(), 1, 0, pObject->GetOwner());
        break;
    case STAT_ID:
    case NPC__ID:
    case CREA_ID:
    case LVLC_ID:
    case SBSP_ID:
        break;
    }
}

// Folder the level up data file is written to.
// GLOBAL PC1.2.1 0x00B14EB8 XB1.2.1 ? PC1.2 0x00B14EB8 PC1.1 0x00AFDF00 PC1.0 0x00AE47A0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> sTrackLevelUpPath;
// Name of the player's save.
// Seek origin for the end of a file.

// Appends a line about the player to the level up data file: the save name, the player's name, race, class and
// level, the major skills with their advances, the attributes, the encumbrance and gold.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x006684B0 XB1.2.1 0x82415B88 PC1.2 0x00667F60 PC1.1 0x00654F20 PC1.0 0x00655180 XB1.0 ?.
void PlayerCharacter::ExportProgressData()
{
    char acPath[0x104];
    sprintf(acPath, "%sLevelUpData_1.txt", sTrackLevelUpPath.uValue.str);
    BSFile* pFile = new BSFile(acPath, (BSFile::OpenMode)1, 0x2800, false);
    if (!pFile || !pFile->m_bGood)
        return;
    pFile->Seek(0, NiFile::ms_iSeekEnd);
    BSStringT<char> tempstring;
    TESForm* pBase = GetObjectReference();
    if (computerName[0])
        tempstring.SPrintF("%s\t", computerName);
    else
        tempstring.SPrintF("%s\t", "UNKNOWN");
    pFile->Write(tempstring);
    tempstring.SPrintF("%s\t", GetFullName());
    pFile->Write(tempstring);
    tempstring.SPrintF("%s\t", GetRace()->GetFullName());
    pFile->Write(tempstring);
    tempstring.SPrintF("%s\t", GetClass()->GetFullName());
    pFile->Write(tempstring);
    if (!GetBirthSign())
        tempstring.Set("\t", 0);
    else
        tempstring.SPrintF("%s\t", ((BirthSign*)GetBirthSign())->GetFullName());
    pFile->Write(tempstring);
    tempstring.SPrintF("%i\t", (UInt32)GetLevel());
    pFile->Write(tempstring);
    for (SInt32 i = 0; i < 7; i++)
    {
        tempstring.SPrintF("%s\t", ActorValue::GetActorValueName(GetClass()->GetMajorSkill(i)));
        pFile->Write(tempstring);
    }
    // Every skill with its experience toward the next advance.
    SInt32 uiSkill = 12;
    for (SInt32 i = 0; i < 21; i++, uiSkill++)
    {
        tempstring.SPrintF("%i\t", GetActorValue((ActorValue::Index)uiSkill));
        pFile->Write(tempstring);
        float fExp = GetSkillUsage((ActorValue::Index)uiSkill);
        tempstring.SPrintF("%.4f\t", (double)fExp);
        pFile->Write(tempstring);
    }
    // Attributes, health, fatigue and magicka, base then current.
    for (SInt32 uiAttribute = 0; uiAttribute < 8; uiAttribute++)
    {
        tempstring.SPrintF("%i\t", GetBaseActorValue((ActorValue::Index)uiAttribute));
        pFile->Write(tempstring);
        tempstring.SPrintF("%i\t", GetActorValue((ActorValue::Index)uiAttribute));
        pFile->Write(tempstring);
    }
    tempstring.SPrintF("%i\t", GetBaseActorValue(ActorValue::HEALTH));
    pFile->Write(tempstring);
    tempstring.SPrintF("%i\t", GetActorValue(ActorValue::HEALTH));
    pFile->Write(tempstring);
    tempstring.SPrintF("%i\t", GetBaseActorValue(ActorValue::FATIGUE));
    pFile->Write(tempstring);
    tempstring.SPrintF("%i\t", GetActorValue(ActorValue::FATIGUE));
    pFile->Write(tempstring);
    tempstring.SPrintF("%i\t", GetBaseActorValue(ActorValue::MAGICKA));
    pFile->Write(tempstring);
    tempstring.SPrintF("%i\t", GetActorValue(ActorValue::MAGICKA));
    pFile->Write(tempstring);
    float fCurrent;
    float fMax;
    GetInventoryEncumbrance(fCurrent, fMax);
    tempstring.SPrintF("%.2f\t%.2f\t", (double)fCurrent, (double)fMax);
    pFile->Write(tempstring);
    InventoryChanges* pChanges = InventoryChanges::GetInventoryChanges(this, HasContainer());
    if (pChanges)
        tempstring.SPrintF("%i\t", pChanges->GetInventoryValue(false, false));
    else
        tempstring.SPrintF("%i\t", 0);
    pFile->Write(tempstring);
    tempstring.SPrintF("%i\t", GetGoldCount());
    pFile->Write(tempstring);
    tempstring.SPrintF("%.2f\t", (double)GetArmorRating());
    pFile->Write(tempstring);
    // The base form's spells, quoted as one field.
    tempstring.Set("\"", 0);
    for (BSSimpleList<SpellItem*>* pNode = &((TESActorBase*)pBase)->spellList; pNode; pNode = pNode->m_pkNext)
    {
        SpellItem* pSpell = pNode->m_item;
        if (!pSpell)
            continue;
        char acSpell[MAX_PATH];
        sprintf(acSpell, "%s (%08X),", pSpell->TESFullName::GetFullName(), pSpell->GetFormID());
        tempstring.operator+=(acSpell);
    }
    tempstring.operator+=("\"\t");
    pFile->Write(tempstring);
    for (SInt32 i = 0; i < MSL_COUNT; i++)
    {
        tempstring.SPrintF("%i\t", pPlayer->GetMiscStat((MISC_STAT_LIST)i));
        pFile->Write(tempstring);
    }
    tempstring.SPrintF("\r\n");
    pFile->Write(tempstring);
    pFile->Close();
    delete pFile;
}

// GLOBAL PC1.2.1 0x00B382D0 XB1.2.1 ? PC1.2 0x00B382D0 PC1.1 0x00AF80E8 PC1.0 0x00ADE828 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sQuestCompleted;
// GLOBAL PC1.2.1 0x00B382C8 XB1.2.1 ? PC1.2 0x00B382C8 PC1.1 0x00AF7A74 PC1.0 0x00ADF468 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sQuestAdded;
// GLOBAL PC1.2.1 0x00B382D8 XB1.2.1 ? PC1.2 0x00B382D8 PC1.1 0x00AF7818 PC1.0 0x00ADF420 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sQuestUpdated;

// Name or icon text of a quest, empty when missing.

// Adds a stage entry to the player's quest log. Unless the game is loading, shows the new, updated or completed
// quest message with the quest icon and sound, makes a new quest (or a completed one's) the active quest, and
// opens the quest added menu with the entry's date and text when the journal is not open.
extern SettingT<GameSettingCollection> sSwitch;
extern SettingT<GameSettingCollection> sContinue;
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/BSUtilities.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include "Oblivion/AI/DefaultCombatStyle.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/SigilStoneMenu.h"
#include "Oblivion/Magic/MagicLight.h"
#include "Oblivion/Magic/ReanimateEffect.h"
#include "TESShared/CombatFormulas.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESObjectDOOR.h"
#include <xmmintrin.h>
#include "OblivionVersion.h"
#include "Oblivion/Interface/QuantityMenu.h"
#include "Oblivion/Interface/Menus/SleepWaitMenu.h"
#include "Havok/sdk/include/common/hkmath/linear/hkVector4.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif

// GLOBAL PC1.2.1 0x00B3BB18 XB1.2.1 ? PC1.2 0x00B3BB18 PC1.1 0x00AFDECC PC1.0 0x00AE4774 XB1.0 ?. Name src: OR PDB
bool PlayerCharacter::bTurnIn;

// GLOBAL PC1.2.1 0x00B3BB7C XB1.2.1 0x82AF3A08 PC1.2 0x00B3BB7C PC1.1 0x00AFE060 PC1.0 0x00AE4908 XB1.0 ?. Name src: inferred
float g_fSavedSitHeadingDelta;

// GLOBAL PC1.2.1 0x00B3BB06 XB1.2.1 0x82AF1640 PC1.2 0x00B3BB06 PC1.1 0x00AFDEB7 PC1.0 0x00AE475F XB1.0 ?. Name src: OR PDB
bool bGodMode;







extern bool bBipedAnimUpdateSkins;

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PlayerCharacter::SetAIControlledToPosition(bool abTF)
{
    bAiControlledToPos = abTF;
    if (GetUnderAIControl())
        SetAvoidanceDisabled(false);
    else
        SetAvoidanceDisabled(true);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PlayerCharacter::SetAIControlledFromPosition(bool abTF)
{
    bAiControlledFromPos = abTF;
    if (GetUnderAIControl())
        SetAvoidanceDisabled(false);
    else
        SetAvoidanceDisabled(true);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006697A0 XB1.2.1 0x82419640 PC1.2 0x00669250 PC1.1 0x00656090 PC1.0 0x006562F0 XB1.0 ?.
bool PlayerCharacter::AddQuestStageItem(TESQuestStageItem* apNewItem)
{
    if (!apNewItem)
        return false;
    char picon[0x104];
    char pfile[0x104];
    bool bQuestFound = false;
    BSSimpleList<TESQuestStageItem*>* pList = &listQuestLog;
    while (pList && pList->GetItem())
    {
        TESQuestStageItem* pItem = pList->GetItem();
        pList = pList->m_pkNext;
        if (pItem == apNewItem && !pItem->GetOwner()->GetAllowRepeatStages())
            return false;
        if (pItem->GetOwner() == apNewItem->GetOwner())
            bQuestFound = true;
    }
    listQuestLog.AddHead(apNewItem);
    if (!Script::GetProcessScripts())
        return true;
    if (Interface::IsMenuIDVisible(Interface::eDialogMenu, 0))
    {
        BSStringT<char> xtemp;
        BSStringT<char> cSoundName("");
        if (apNewItem->GetEndQuest())
        {
            xtemp.SPrintF("%s: %s", sQuestCompleted.String(), apNewItem->GetOwner()->GetFullName());
            cSoundName.Set("UIQuestUpdate", 0);
            SetActiveQuest(0);
        }
        else if (!bQuestFound)
        {
            xtemp.SPrintF("%s: %s", sQuestAdded.String(), apNewItem->GetOwner()->GetFullName());
            cSoundName.Set("UIQuestNew", 0);
            if (!pPlayer->GetActiveQuest())
                SetActiveQuest(apNewItem->GetOwner());
        }
        else
        {
            xtemp.SPrintF("%s: %s", sQuestUpdated.String(), apNewItem->GetOwner()->GetFullName());
            cSoundName.Set("UIQuestUpdate", 0);
        }
        sprintf(picon, "%s", apNewItem->GetOwner()->GetTextureName());
        pfile[0] = 0;
        if (picon[0])
            sprintf(pfile, "%s\\%s", "Icons", picon);
        Interface::ShowNotify(xtemp.m_data, 10.0f, pfile, cSoundName.m_data);
    }
    // A queued quest popup waits while another menu is up.
    if (Interface::IsMenuIDVisible(Interface::eDialogMenu, 0) && (Interface::IsTopMenuID(Interface::eNoMenu) || Interface::IsTopMenuID(Interface::eDialogMenu)))
        return true;
    if (apNewItem->GetEndQuest() || bQuestFound)
        InterfaceManager::PlayMenuSound(MENU_SOUND_QUEST_UPDATE);
    else
        InterfaceManager::PlayMenuSound(MENU_SOUND_QUEST_NEW);
    sprintf(pfile, "%s", apNewItem->GetOwner()->GetTextureName());
    picon[0] = 0;
    if (pfile[0])
        sprintf(picon, "%s\\%s", "Icons", pfile);
    bool bFlag = apNewItem->GetOwner()->GetCompleted();
    if (pPlayer->GetActiveQuest() && apNewItem->GetOwner() != pPlayer->GetActiveQuest() && !bFlag)
    {
        // Offer to switch the active quest.
        BSStringT<char> kID;
        kID.SPrintF("%u", apNewItem->GetOwner()->GetFormID());
        const char* pszText;
        if (bQuestFound)
            pszText = sQuestUpdated.String();
        else
            pszText = sQuestAdded.String();
        Interface::CreateGenericMenu("quest_added.xml", (void (*)())PlayerCharacter::QuestAddedResultFunction, true, apNewItem->GetOwner(), Interface::eSTRING, pszText, 2, apNewItem->GetOwner()->GetFullName(), 2,
            apNewItem->GetLogDate()->GetDateString().String(), 2, apNewItem->GetLogEntry(apNewItem->GetOwner()), 2, picon, 2, sContinue.String(), 0, 2, 2, sSwitch.String(), 3);
        return true;
    }
    if (!pPlayer->GetActiveQuest() && !bFlag)
    {
        // No active quest yet: this one becomes active when the popup closes.
        const char* pszText;
        if (bQuestFound)
            pszText = sQuestUpdated.String();
        else
            pszText = sQuestAdded.String();
        Interface::CreateGenericMenu("quest_added.xml", (void (*)())PlayerCharacter::QuestCompletedResultFunction, true, apNewItem->GetOwner(), Interface::eSTRING, pszText, 2, apNewItem->GetOwner()->GetFullName(), 2,
            apNewItem->GetLogDate()->GetDateString().String(), 2, apNewItem->GetLogEntry(apNewItem->GetOwner()), 2, picon, 2, sContinue.String(), 0, 1, 3);
        return true;
    }
    const char* pszText;
    if (bFlag)
        pszText = sQuestCompleted.String();
    else if (bQuestFound)
        pszText = sQuestUpdated.String();
    else
        pszText = sQuestAdded.String();
    Interface::CreateGenericMenu("quest_added.xml", 0, true, 0, Interface::eSTRING, pszText, 2, apNewItem->GetOwner()->GetFullName(), 2, apNewItem->GetLogDate()->GetDateString().String(), 2,
        apNewItem->GetLogEntry(apNewItem->GetOwner()), 2, picon, 2, sContinue.String(), 0, 1, 3);
    return true;
}

// GLOBAL PC1.2.1 0x00B02E24 XB1.2.1 ? PC1.2 0x00B02E24 PC1.1 0x00AEACF8 PC1.0 0x00AD53E8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;

// Prints a debug text line and moves down a line.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void PlayerSkillDebugText_Line(const char* apszText, SInt32& ariY, SInt32 aiLineHeight)
{
    Interface::Print(apszText, (float)iDebugTextLeftRightOffset.uValue.i, (float)ariY, 1, (UInt32)-1);
    ariY += aiLineHeight;
}

// Draws the player's skill debug page: each skill's base value, major flag, advances and usage against the uses
// needed, the major skill advances towards the next level, then the per-attribute and per-specialization advance
// counts.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00666BB0 XB1.2.1 ? PC1.2 0x00666660 PC1.1 0x0064F890 PC1.0 0x0064FB20 XB1.0 ?.
void PlayerCharacter::DisplayDebugText(SInt32 aiLineHeight, SInt32* apLeftY, SInt32* apRightY)
{
    SInt32 iY = *apLeftY;
    SInt32 iRightY = *apRightY;
    char acLine[0xC8];
    PlayerSkillDebugText_Line("PLAYER CHARACTER", iY, aiLineHeight);
    SInt32 iRY = iY;
    PlayerSkillDebugText_Line("Skill Usage", iY, aiLineHeight);
    for (SInt32 uiSkill = 0xC; uiSkill < 0x21; uiSkill++)
    {
        SInt32 iIndex = ActorValue::ToArrayIndex(ActorValue::SKILL, (ActorValue::Index)uiSkill);
        const char* pszMajor = pPlayer->GetClass() && pPlayer->GetClass()->IsMajorSkill((ActorValue::Index)uiSkill) ? "Major, " : "";
        sprintf(acLine, "%s (%s%d): advances: %d, usage %.2f/%.2f", ActorValue::GetActorValueName((ActorValue::Index)uiSkill), pszMajor,
            pPlayer->GetActorValue((ActorValue::Index)uiSkill), pPlayer->fSkillLevels[iIndex], (double)pPlayer->GetSkillUsage((ActorValue::Index)uiSkill),
            (double)pPlayer->GetSkillAdvancementUses((ActorValue::Index)uiSkill));
        PlayerSkillDebugText_Line(acLine, iY, aiLineHeight);
    }
    sprintf(acLine, "Major Skills Advanced: %d/%d", pPlayer->iSkillAdvanceCount, iLevelUpSkillCount.uValue.i);
    PlayerSkillDebugText_Line(acLine, iY, aiLineHeight);
    if (pPlayer->bReadyToLevelUp)
        PlayerSkillDebugText_Line("Ready to Level Up", iY, aiLineHeight);
    float fLeft = (float)iDebugTextLeftRightOffset.uValue.i;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fCenter = ((float)(0x500 - iDebugTextLeftRightOffset.uValue.i) - fLeft) * 0.5f + fLeft;
#else
    float fCenter = ((float)(0x500 - iDebugTextLeftRightOffset.uValue.i) - fLeft) * 0.5 + fLeft;
#endif
    Interface::Print("Attribute Skill Counts", fCenter, (float)iRY, 2, (UInt32)-1);
    iRY += aiLineHeight;
    // One block per stored level-up advancement, newest numbered highest.
    BSSimpleList<AttributeSkillCounts*>* pAdvance = pPlayer->pAttributeSkillCounts;
    SInt32 iAdvancements = pAdvance->ItemsInList();
    for (SInt32 i = 0; i < iAdvancements; i++)
    {
        AttributeSkillCounts* pCounts = pAdvance->m_item;
        pAdvance = pAdvance->m_pkNext;
        if (!pCounts)
            continue;
        sprintf(acLine, "Advancement #%d", iAdvancements - i);
        Interface::Print(acLine, fCenter, (float)iRY, 2, (UInt32)-1);
        iRY += aiLineHeight;
        for (SInt32 uiAttribute = 0; uiAttribute < 8; uiAttribute++)
        {
            sprintf(acLine, "%s: %d", ActorValue::GetActorValueName((ActorValue::Index)uiAttribute),
                pCounts->GetCount((ActorValue::Index)uiAttribute));
            Interface::Print(acLine, fCenter, (float)iRY, 2, (UInt32)-1);
            iRY += aiLineHeight;
        }
    }
    Interface::Print("Specialization Counts", (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iRightY, 3, (UInt32)-1);
    iRightY += aiLineHeight;
    sprintf(acLine, "Combat: %d", pPlayer->iSpecializationCount[0]);
    Interface::Print(acLine, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iRightY, 3, (UInt32)-1);
    iRightY += aiLineHeight;
    sprintf(acLine, "Magic: %d", pPlayer->iSpecializationCount[1]);
    Interface::Print(acLine, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iRightY, 3, (UInt32)-1);
    iRightY += aiLineHeight;
    sprintf(acLine, "Stealth: %d", pPlayer->iSpecializationCount[2]);
    Interface::Print(acLine, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iRightY, 3, (UInt32)-1);
    iRightY += aiLineHeight;
    *apLeftY = iY;
    *apRightY = iRightY;
}

// Cast/query record with a target point at +0x60.

// Moves the held object: drops it when the grab is gone, the player stands on it, it gets too far from the spring
// target or (when thrown with telekinesis) something else is in the way; else shortens the hold distance to the first
// thing hit along the view and puts the spring target at the hold distance along the player's view, kept out of the
// player's capsule.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066D930 XB1.2.1 0x82422B60 PC1.2 0x0066D3F0 PC1.1 0x0065A920 PC1.0 0x0065AB70 XB1.0 ?.
void PlayerCharacter::UpdateMouseSpring(float afTimeDelta)
{
    if (!pGrabbedObject || !spGrabSpring || !spGrabSpring->GetRigidBody())
    {
        DestroyMouseSpring();
        return;
    }
    bhkCharacterController* pcon = GetCharController();
    if (pcon)
    {
        bhkRigidBody* pSupport = pcon->pSupportBody;
        if (pSupport == spGrabSpring->GetRigidBody() && pcon->iSupportCount == 1)
        {
            DestroyMouseSpring();
            return;
        }
    }
    float fdistance = (float)(fGrabDistance + 0.0);
    NiPoint3 dir;
    NiPoint3 origin;
    GetEyeVector(origin, dir);
    bhkPickData pd;
    bhkRigidBody* pbhkbody = spGrabSpring->GetRigidBody();
    CFilter filter = pbhkbody->GetCollisionFilter();
    filter.SetGroup(pPlayer->GetCollisionFilter().GetGroup());
    pd.m_filterInfo = filter.iFilter;
    pd.SetFrom(origin);
    pd.SetLength(dir * fdistance);
    hkAllRayHitCollector pcollector;
    pd.SetAllCollector(&pcollector);
    TESObjectCELL* pCell = pPlayer->GetParentCell();
    bhkWorld* pWorld = pCell->GetInterior() ? (bhkWorld*)pCell->ExtraData.GetBHKWorld() : (bhkWorld*)TESObjectCELL::spExteriorWorld;
    if (pWorld->PickObject(pd))
    {
        // The nearest hit on anything but the held object.
        float fFraction = 1.0f;
        for (SInt32 i = 0; fFraction == 1.0f && i < pcollector.getHits().getSize(); i++)
        {
            const hkWorldRayCastOutput& rHit = pcollector.getHits()[i];
            float fhitFraction = rHit.m_hitFraction;
            NiAVObject* pObj = GetAVObjectForCollidable((hkCollidable*)rHit.m_rootCollidable);
            if (pObj)
            {
                TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(pObj);
                if (pref && pref != this->pGrabbedObject)
                    fFraction = fhitFraction;
            }
        }
        fdistance = NiMax(0.0f, fFraction * fdistance - 0.0f);
        if (eGrabType == PlayerCharacter::GRAB_TELEKINESIS)
            this->fGrabDistance = fdistance;
    }
    if (this->eGrabType == PlayerCharacter::GRAB_TELEKINESIS)
    {
        // Telekinesis: drop the object when a non-actor is between it and the eye.
        bhkPickData lostPick;
        lostPick.m_filterInfo = pbhkbody->GetCollisionFilter().iFilter;
        lostPick.SetFrom(origin);
        TESObjectREFR* ppickedRef = (TESObjectREFR*)this->pGrabbedObject;
        NiPoint3 boundCenter = ppickedRef->Get3D()->GetWorldBound().m_kCenter;
        lostPick.SetTo(boundCenter);
        if (pPlayer->GetParentCell())
        {
            pCell = pPlayer->GetParentCell();
            pWorld = pCell->GetInterior() ? (bhkWorld*)pCell->ExtraData.GetBHKWorld() : (bhkWorld*)TESObjectCELL::spExteriorWorld;
            if (pWorld->PickObject(lostPick))
            {
                TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(lostPick.GetNiAVObject());
                if (pref && this->pGrabbedObject != pref && !pref->IsActor())
                {
                    DestroyMouseSpring();
                    return;
                }
            }
        }
    }
    if (this->eGrabType != PlayerCharacter::GRAB_TELEKINESIS)
    {
        // Drop the object when it is too far from the spring target.
        hkVector4 springPoint;
        hkVector4 localPoint;
        spGrabSpring->GetMousePositionInWorld(springPoint);
        spGrabSpring->GetMousePositionInRBLocal(localPoint);
        hkTransform bodyTransform;
        pbhkbody->GetTransform(bodyTransform);
        hkVector4 connectionPoint;
        connectionPoint.setTransformedPos(bodyTransform, localPoint);
        connectionPoint.sub4(springPoint);
        float fGap = connectionPoint.length3();
        if (96.0f < (float)(fGap * 6.999040126800537f))
        {
            DestroyMouseSpring();
            return;
        }
    }
    NiPoint3 difference = dir * fdistance;
    NiPoint3 springPos = origin + difference;
    if (pcon)
    {
        // Keep the target out of the player's capsule horizontally.
        if (difference.z < 0.0f)
        {
            difference.z = 0.0f;
            float fFlat = difference.Unitize();
            float fradius = (float)(pcon->GetRadius() * 6.999040126800537f);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            fradius = (float)(fradius + 5.0f);
#else
            fradius = (float)(fradius + 5.0);
#endif
            if (fFlat < fradius)
                springPos += difference * (fradius - fFlat);
        }
    }
    spGrabSpring->SetMousePosition(springPos);
}

#ifdef VIBLIVION
static struct
{
    bool bPending;
    NiPoint3 kPos, kDir, kLocation;
    float fAngle;
    TESWorldSpace* pWorld;
    TESObjectCELL* pInterior;
    SInt32 iGridX, iGridY;
} s_kGrassHeld;
#endif

// Moves the player into a cell at a position and angle. It leaves the old cell (with the horse), then for an interior
// starts its music and loads it around the position; for an exterior it clears the loaded cells when the world space
// changes, starts the music, changes the world space and loads the cell grid around the position. It enters the new
// cell, orients the 3D and the camera root, moves the listener, the quest targets and the horse, settles the
// first-person player onto the ground, updates the trees and the time, and finishes a pending intro fade.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066EAF0 XB1.2.1 0x8240C600 PC1.2 0x0066E5B0 PC1.1 0x00657E20 PC1.0 0x00658080 XB1.0 ?.
void PlayerCharacter::PositionPlayer(NiPoint3 aPos, NiPoint3 aAngle, TESObjectCELL* apCell, bool abResetWeather)
{
#ifdef VIBLIVION
    s_kGrassHeld.bPending = false;  // the move updates grass for the new place
#endif
    TESWorldSpace* pcurrworld = GetWorldSpace();
    TESWorldSpace* ptargetworld = apCell->GetWorldSpace();
    GridDistantArray::UpdateCityFlag(pcurrworld, ptargetworld);
    bool bmovieSequencePlaying = MoviePlayer::GetPlayingSequence();
    bool bplayMusicAfterSequence = false;
    if (GetParentCell())
        GetParentCell()->RemoveReference(this);
    SetPosition(aPos);
    SetRotation(aAngle);
    Actor* phorse = GetHorse();
    AudioManager* paudio = appMain->GetAudioManager();
    TESObjectREFR::SetParentCell(apCell);
    if (phorse && phorse->GetParentCell())
        phorse->GetParentCell()->RemoveReference(phorse);
    if (apCell && apCell->GetInterior())
    {
        if (paudio && paudio->MediaOpen(apCell->GetMusicType(0), 0, 0))
        {
            if (!bmovieSequencePlaying)
            {
                paudio->MediaUnPause();
                paudio->MediaPlay();
            }
            else
                bplayMusicAfterSequence = true;
        }
        tes->LoadInterior(apCell, &aPos);
        BSTreeManager::ClearCanopyShadow();
    }
    else
    {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: the player is placed in the new world space's cell at the same coordinates.
        SInt32 iparamcellx = 0x7FFFFFFF;
        SInt32 iparamcelly = 0x7FFFFFFF;
        if (apCell)
        {
            iparamcellx = apCell->GetDataX();
            iparamcelly = apCell->GetDataY();
        }
#endif
        if (pcurrworld && pcurrworld != ptargetworld && !pSaveLoadGame->GetLoading())
        {
            if (apCell)
                tes->RemoveCellFromExteriorBuffer(apCell, false);
            tes->ClearAllCells(false, true);
            tes->CleanUpUnusedTextures(false);
        }
        if (apCell)
        {
            if (paudio)
            {
                if (paudio->MediaOpen(apCell->GetMusicType(&aPos), 0, 0) && !bmovieSequencePlaying)
                    paudio->MediaPlay();
                else
                    bplayMusicAfterSequence = true;
            }
            BSTreeManager::GetCanopyShadow();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: the world space looked up at the start is reused instead of asking the cell again.
            tes->SetWorldSpace(ptargetworld);
#else
            tes->SetWorldSpace(apCell->GetWorldSpace());
#endif
        }
        tes->LeaveInterior(&aPos);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        apCell = ptargetworld->GetCellFromCellCoord(iparamcellx, iparamcelly);
#endif
    }
    if (paudio)
    {
        paudio->PurgeMovingSounds();
        paudio->KillAllRegionSounds();
        if (pCurrentProcess->GetCurrentTorch(true))
            this->pCurrentProcess->StartTorchSound(this);
    }
    if ((UInt8)abResetWeather)
        Sky::GetInstance()->ResetWeather();
    // 1.2 change: the player 3D is queued at very low priority after the move instead of loaded before it.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (!Get3D() && !pSaveLoadGame->GetLoading())
        Load3D();
#endif
    TESObjectREFR::SetParentCell(0);
    apCell->AddReference(this);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (!Get3D() && !pSaveLoadGame->GetLoading())
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW);
#endif
    NiMatrix3 rot = NiMatrix3::IDENTITY;
    while (aAngle.z > 3.1415927f)
        aAngle.z -= 6.2831855f;
    while (aAngle.z < -3.1415927f)
        aAngle.z += 6.2831855f;
    NiMatrix3 looking;
    looking.MakeZRotation(aAngle.z);
    rot = rot * looking;
    if (aAngle.z >= 0.0f)
        looking.MakeXRotation(aAngle.x - aAngle.y);
    else
        looking.MakeXRotation(aAngle.y + aAngle.x);
    if (Get3D())
        Get3D()->SetRotate(looking);
    rot = looking * rot;
    ((NiNode*)Main::spWorldRoot->GetAt(0))->SetRotate(rot);
    ((NiNode*)Main::spWorldRoot->GetAt(0))->SetTranslate(aPos);
    ((NiNode*)Main::spWorldRoot->GetAt(0))->Update(0.0f, false);
    tes->GetRoot()->UpdateProperties();
    tes->GetRoot()->UpdateEffects();
    if (paudio)
    {
        paudio->SetListenerPosition(aPos.x, aPos.y, aPos.z);
        paudio->SetListenerOrientation(sin(GetHeading()), cos(GetHeading()), 0.0f);
    }
    CheckForQuestTargetUpdate(this);
    if (phorse)
    {
        phorse->SetLocationOnReference(aPos);
        TESObjectREFR::MoveRefToNewSpace(phorse, apCell, apCell->GetWorldSpace());
        phorse->MoveHavok(0);
    }
    if (BSShaderAccumulator* pAccumulator = BSShaderManager::GetAccumulator())
        pAccumulator->ClearAllBoundVolumes();
    if (sp1stPerson3D)
    {
        if (!pSaveLoadGame->GetLoading())
        {
            NiPoint3 lastPos = GetLocationOnReference();
            if (apCell && !apCell->GetInterior())
            {
                float fheight = 0.0f;
                if (apCell->GetLandHeight(lastPos, fheight))
                {
                    if (fheight + 32.0f > lastPos.z)
                    {
                        lastPos.z = fheight + 32.0f;
                        SetPosition(lastPos);
                    }
                }
            }
            SInt32 n = 0;
            do
            {
                NiPoint3 startpos = GetLocationOnReference();
                NiPoint3 delta = NiPoint3::ZERO;
                MobileObject::Move(0.16f, delta, 0);
                NiPoint3 currentPos = GetLocationOnReference();
                float fDrop = fabs(currentPos.z - startpos.z);
                if (fDrop < 0.1f)
                    break;
                n++;
            } while (n < 100);
            if (n == 100)
                SetPosition(lastPos);
        }
        b3rdPerson = !b3rdPerson;
        Actor::Update(0.0f);
        this->b3rdPerson = !this->b3rdPerson;
        Actor::Update(0.0f);
        UpdateCamera(0);
    }
    BSTreeManager::Update(Main::spWorldRoot->GetCamera(), false);
    tes->UpdateCellAnimations(appTimer.GetSeconds());
    if (bLoadingFromMainMenu)
    {
        pFaderManager->CreateFader(FADER_TO_BLACK, 0.3f);
        tes->ShowLoadingMenu(false, false, 0);
        Interface::CreateRaceSexMenu();
        this->bLoadingFromMainMenu = 0;
        pFaderManager->RemoveFader(FADER_TO_BLACK, false);
        paudio->MediaPause();
        paudio->Mute();
        MoviePlayer::Play(MoviePlayer::sOblivionIntro.uValue.str, true, true, false, false, true, false);
        paudio->MediaUnPause();
        paudio->UnMute();
        this->bLoadingFromMainMenu = 0;
    }
    if (bmovieSequencePlaying)
    {
        MoviePlayer::WaitForSequenceToEnd();
        if (bplayMusicAfterSequence)
            paudio->MediaUnPause();
    }
    ResetMagicCastSound();
    appMain->iMemoryPassesRun = 0;
    if (!tes->GetInterior() && tes->GetWaterSystem())
        ((TESWaterSystem*)tes->GetWaterSystem())->UpdateLastWaterHeight();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: the temporary particle cache is rebuilt after the move.
    tes->SetupTemporaryParticleCache();
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00663FF0 XB1.2.1 ? PC1.2 0x00663AA0 PC1.1 0x0064AF20 PC1.0 0x0064B1B0 XB1.0 ?.
void bhkPickData::SetLength(const NiPoint3& arLength)
{
    float dScale = 0.1428767293691635f;
    __m128 kTemp;
    float* pTemp = (float*)&kTemp;
    pTemp[0] = arLength.x * dScale;
    pTemp[1] = arLength.y * dScale;
    pTemp[2] = arLength.z * dScale;
    _mm_store_ps((float*)&hkLength, kTemp);
}

// GLOBAL PC1.2.1 0x00B36BD0 XB1.2.1 ? PC1.2 0x00B36BD0 PC1.1 0x00AF5E10 PC1.0 0x00ADCF88 XB1.0 ?. Name src: inferred
extern SettingT<GameSettingCollection> fFirstPersonCameraMult;

// Places the world camera for the player and updates what follows it. In first person it turns by the heading and
// pitch and the head look (none in dialogue), sits at the eye node blended toward the first-person eye by the
// animation weight and moves the first-person camera node along. In third person (or a detached view) it turns by
// the heading plus the free-look offsets, hangs at the camera distance behind the head, is pushed in by the chase
// camera, and is aimed at the head through a look-at camera. Then it moves the sound listener to the player,
// switches the underwater sounds with the player's depth, and updates the grass when the camera moved or turned
// enough (or when forced).
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0066B710 XB1.2.1 0x82412868 PC1.2 0x0066B1D0 PC1.1 0x00654350 PC1.0 0x006545D0 XB1.0 ?.
void PlayerCharacter::UpdateCamera(bool abForce)
{
    g_fCameraHeading = GetHeading();
    fLooking = GetAngleX();
    SceneGraph* pWorldRoot = Main::spWorldRoot;
    if (IsDead(false))
    {
#ifdef VIBLIVION
        const float fEyeDt = appTimer.GetSeconds();
        const float fRefEyeStep = 1.0f / 60.0f;
        if (fEyeDt > 0.0f && fRefEyeStep - fEyeDt > 1e-3f)
            fEyeHeight = powf(1.0f - fRefEyeStep * 0.25f, fEyeDt / fRefEyeStep) * fEyeHeight;
        else
            fEyeHeight = (1.0 - fEyeDt * 0.25) * fEyeHeight;
#elif OBLIVION_VERSION < OBLIVION_1_2_0214
        fEyeHeight = (1.0f - appTimer.GetSeconds() * 0.25f) * fEyeHeight;
#else
        fEyeHeight = (1.0 - appTimer.GetSeconds() * 0.25) * fEyeHeight;
#endif
    }
    NiMatrix3 cameraRot;
    NiMatrix3 rotMod;
    NiPoint3 currentPos;
    if (!b3rdPerson && !bVanityMode)
    {
        cameraRot.MakeZRotation(g_fCameraHeading);
        rotMod.MakeXRotation(fLooking);
        cameraRot = cameraRot * rotMod;
        bool binDialogue = IsInDialoguewithPlayer();
        float fLook = binDialogue ? 0.0f : p1stPersonCamera->GetRotate().GetEntry(1, 0);
        rotMod.MakeZRotation(-fLook * 3.1415927410125732 * 0.5);
        cameraRot = cameraRot * rotMod;
        fLook = binDialogue ? 0.0f : p1stPersonCamera->GetRotate().GetEntry(1, 1);
        rotMod.MakeXRotation(fLook * 3.1415927410125732 * 0.5);
        cameraRot = cameraRot * rotMod;
        if (p1stPersonCamera)
            currentPos = p1stPersonCamera->GetWorldTranslate();
        float fblendValue = ((MiddleHighProcess*)pCurrentProcess)->GetAnimation()->GetSmallestHavokBlendValue(pBiped->GetParentBone(BIPED_BONE_HEAD));
        if (fblendValue < 1.0f)
        {
            NiPoint3 posDelta = p3rdPersonCamera->GetWorldTranslate() - currentPos;
            posDelta *= fblendValue * fFirstPersonCameraMult.uValue.f;
            currentPos += posDelta;
            if (p1stPersonBip)
            {
                ((NiAVObject*)p1stPersonBip)->SetTranslate(((NiAVObject*)p1stPersonBip)->GetTranslate() + posDelta * sp1stPerson3D->m_kLocal.m_Rotate);
                ((NiAVObject*)p1stPersonBip)->Update(0.0f, true);
            }
        }
        if (pCameraCaster && pCameraCaster->GetWorld())
        {
            this->pCameraCaster->Remove();
            if (GetHorse())
            {
                pHorseAlpha = 0;
                fHorseAlpha = 1.0f;
                GetHorse()->UpdateAlpha();
            }
        }
    }
    else
    {
        NiPoint3 targetPos = Character::Get3D()->GetWorldTranslate();
        if (bVanityMode)
        {
            float fPitch;
            if (bAutoVanityMode)
            {
                if (autoVanityModePos.z < 0.0f)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    autoVanityModePos.z += 6.2831854820251465f;
                else if (autoVanityModePos.z > 6.2831854820251465f)
                    autoVanityModePos.z = autoVanityModePos.z - 6.2831854820251465f;
#else
                    autoVanityModePos.z += 6.2831854820251465;
                else if (autoVanityModePos.z > 6.2831854820251465)
                    autoVanityModePos.z = autoVanityModePos.z - 6.2831854820251465;
#endif
                cameraRot.MakeZRotation(GetHeading() + autoVanityModePos.z);
                fPitch = autoVanityModePos.x;
            }
            else
            {
                if (vanityModePos.z < 0.0f)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    vanityModePos.z += 6.2831854820251465f;
                else if (vanityModePos.z > 6.2831854820251465f)
                    vanityModePos.z = vanityModePos.z - 6.2831854820251465f;
                if (vanityModePos.x > 1.5707963705062866f)
#else
                    vanityModePos.z += 6.2831854820251465;
                else if (vanityModePos.z > 6.2831854820251465)
                    vanityModePos.z = vanityModePos.z - 6.2831854820251465;
                if (vanityModePos.x > 1.5707963705062866)
#endif
                    vanityModePos.x = 1.5707964f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                else if (vanityModePos.x < -1.5707963705062866f)
#else
                else if (vanityModePos.x < -1.5707963705062866)
#endif
                    vanityModePos.x = -1.5707964f;
                cameraRot.MakeZRotation(vanityModePos.z + g_fCameraHeading);
                fPitch = vanityModePos.x;
            }
            rotMod.MakeXRotation(fPitch);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            targetPos.z = GetScale() * 100.0f + targetPos.z;
#else
            targetPos.z = GetScale() * 100.0 + targetPos.z;
#endif
        }
        else
        {
            cameraRot.MakeZRotation(g_fCameraHeading);
            rotMod.MakeXRotation(fLooking);
            targetPos.z = GetScale() * fEyeHeight + targetPos.z;
        }
        cameraRot = cameraRot * rotMod;
        NiPoint3 kBack;
        kBack.x = 0.0f;
        kBack.y = -vanityModePos.y;
        kBack.z = 0.0f;
        NiPoint3 cameraPos;
        cameraPos = targetPos + cameraRot * kBack;
        Setup3rdPersonCameraCaster();
        UpdateChaseCamera(&cameraPos, &targetPos, false);
        currentPos = cameraPos;
        // Name src: EXE.
        // FUNCTION PC1.2.1 0x00A25850 XB1.2.1 ? PC1.2 0x00A25570 PC1.1 0x009F9E70 PC1.0 0x009E87F0 XB1.0 ?.
        // GLOBAL PC1.2.1 0x00B3BBA8 XB1.2.1 ? PC1.2 0x00B3BBA8 PC1.1 0x00AFE100 PC1.0 0x00AE4980 XB1.0 ? `PlayerCharacter::UpdateCamera'::`48'::s_kLookAt. Name src: inferred
        static NiCamera s_kLookAt;
        s_kLookAt.m_kLocal.m_Translate = currentPos;
        s_kLookAt.Update(0.0f, true);
        s_kLookAt.LookAtWorldPoint(targetPos, NiPoint3::UNIT_Z);
        // The look-at camera looks down x; the world camera looks down y.
        rotMod = s_kLookAt.m_kLocal.m_Rotate;
        cameraRot.SetEntry(0, 0, rotMod.GetEntry(0, 2));
        cameraRot.SetEntry(0, 1, rotMod.GetEntry(0, 0));
        cameraRot.SetEntry(0, 2, rotMod.GetEntry(0, 1));
        cameraRot.SetEntry(1, 0, rotMod.GetEntry(1, 2));
        cameraRot.SetEntry(1, 1, rotMod.GetEntry(1, 0));
        cameraRot.SetEntry(1, 2, rotMod.GetEntry(1, 1));
        cameraRot.SetEntry(2, 0, rotMod.GetEntry(2, 2));
        cameraRot.SetEntry(2, 1, rotMod.GetEntry(2, 0));
        cameraRot.SetEntry(2, 2, rotMod.GetEntry(2, 1));
    }
    pWorldRoot->GetAt(0)->m_kLocal.m_Translate = currentPos;
    pWorldRoot->GetAt(0)->m_kLocal.m_Rotate = cameraRot;
    pWorldRoot->GetAt(0)->Update(0.0f, false);
    AudioManager* paudio = appMain->GetAudioManager();
    if (paudio)
    {
        NiPoint3 playrLoc = data.Location;
        paudio->SetListenerPosition(playrLoc.x, playrLoc.y, playrLoc.z);
        paudio->SetListenerOrientation(sin(GetHeading()), cos(GetHeading()), 0.0f);
    }
    TESObjectCELL* pcell = GetParentCell();
    if (pcell)
    {
        pcell->UpdateHavokCamera(pWorldRoot->GetCamera());
        if (paudio)
        {
            if (!paudio->IsUnderwater() && IsPointDeepUnderwater(data.Location, pcell, 0.89f))
                paudio->SetUnderwaterSounds(true);
            else if (paudio->IsUnderwater() && !IsPointDeepUnderwater(data.Location, pcell, 0.89f))
                paudio->SetUnderwaterSounds(false);
        }
    }
    // GLOBAL PC1.2.1 0x00B3BB98 XB1.2.1 ? PC1.2 0x00B3BB98 PC1.1 0x00AFE07C PC1.0 0x00AE4924 XB1.0 ? `PlayerCharacter::UpdateCamera'::`2'::s_kGrassPos. Name src: inferred
    static NiPoint3 s_kGrassPos = NiPoint3::ZERO;
    // GLOBAL PC1.2.1 0x00B3BB8C XB1.2.1 ? PC1.2 0x00B3BB8C PC1.1 0x00AFE070 PC1.0 0x00AE4918 XB1.0 ? `PlayerCharacter::UpdateCamera'::`2'::s_kGrassDir. Name src: inferred
    static NiPoint3 s_kGrassDir = NiPoint3::ZERO;
    NiCamera* pworldcam = pWorldRoot->GetCamera();
    NiPoint3 kMoved;
    kMoved.x = currentPos.x - s_kGrassPos.x;
    kMoved.y = currentPos.y - s_kGrassPos.y;
    kMoved.z = 0.0f - s_kGrassPos.z;
    float fHalfFov = atan(pworldcam->GetViewFrustum().m_fRight);
    fHalfFov = fHalfFov / pworldcam->GetLODAdjust();
    NiPoint3 kcurDir;
    kcurDir = pworldcam->GetWorldDirection();
    kcurDir.Unitize();
    if (fabs(kMoved.Length()) > 64.0f || kcurDir * s_kGrassDir < (float)(1.0f - (fHalfFov - 0.6000000238418579)) || abForce)
    {
#ifdef VIBLIVION
        // Grass chunk drops wait for the render thread: hold until before Swap.
        if (RenderThreadBusyOnMain())
        {
            s_kGrassHeld.bPending = true;
            s_kGrassHeld.kPos = currentPos;
            s_kGrassHeld.kDir = kcurDir;
            s_kGrassHeld.fAngle = (float)(fHalfFov - 0.25);
            s_kGrassHeld.kLocation = GetLocationOnReference();
            s_kGrassHeld.pWorld = tes->GetWorldSpace();
            s_kGrassHeld.pInterior = tes->GetInterior();
            s_kGrassHeld.iGridX = tes->GetCurrentGridX();
            s_kGrassHeld.iGridY = tes->GetCurrentGridY();
        }
        else
        {
            s_kGrassHeld.bPending = false;
#endif
        TESTerrainLODManager::UpdateGrass(currentPos, kcurDir, fHalfFov - 0.25);
        TESTerrainLODManager::UpdateLODTerrain(GetLocationOnReference(), false);
#ifdef VIBLIVION
        }
#endif
        s_kGrassPos = NiPoint3(currentPos.x, currentPos.y, 0.0f);
        s_kGrassDir = kcurDir;
    }
}

#ifdef VIBLIVION
void GrassRunDeferredUpdate()
{
    if (!s_kGrassHeld.bPending)
        return;
    s_kGrassHeld.bPending = false;
    // Dropped after a door or teleport; a walked grid step keeps it.
    if (tes->GetWorldSpace() != s_kGrassHeld.pWorld || tes->GetInterior() != s_kGrassHeld.pInterior
        || abs(tes->GetCurrentGridX() - s_kGrassHeld.iGridX) > 1 || abs(tes->GetCurrentGridY() - s_kGrassHeld.iGridY) > 1)
        return;
    TESTerrainLODManager::UpdateGrass(s_kGrassHeld.kPos, s_kGrassHeld.kDir, s_kGrassHeld.fAngle);
    TESTerrainLODManager::UpdateLODTerrain(s_kGrassHeld.kLocation, false);
}
#endif

// FUNCTION PC1.2.1 0x0065DE30 XB1.2.1 0x82425758 PC1.2 0x0065D8E0 PC1.1 0x0064AEF0 PC1.0 0x0064B180 XB1.0 ?.
template class NiTArray<TESRegion * >;

// FUNCTION PC1.2.1 0x004BCC00 XB1.2.1 0x821F1CE0 PC1.2 0x004BC920 PC1.1 0x004B3A00 PC1.0 0x004B3B40 XB1.0 ?.
template class NiTArray<float >;

// Empties the list of potions in effect.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006623A0 XB1.2.1 ? PC1.2 0x00661E50 PC1.1 0x0064EBE0 PC1.0 0x0064EE70 XB1.0 ?.
void PlayerCharacter::CastEatDrinkItems()
{
    EatDrinkItems->RemoveAll();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065DC00 XB1.2.1 ? PC1.2 0x0065D6B0 PC1.1 0x0064A470 PC1.0 0x0064A6E0 XB1.0 ?.
void PlayerCharacter::ForceReload()
{
    LoadgameMenu::Create(1);
}

// INIT PC1.2.1 0x009FE4E0 XB1.2.1 ? PC1.2 0x009FE200 PC1.1 0x009D1580 PC1.0 0x009C13B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3BB20 XB1.2.1 ? PC1.2 0x00B3BB20 PC1.1 0x00AFDFD4 PC1.0 0x00AE487C XB1.0 ?. Name src: OR PDB
NiPoint3 vanityModePos = NiPoint3::ZERO;

// INIT PC1.2.1 0x009FE510 XB1.2.1 ? PC1.2 0x009FE230 PC1.1 0x009D15B0 PC1.0 0x009C13E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3BB2C XB1.2.1 ? PC1.2 0x00B3BB2C PC1.1 0x00AFE040 PC1.0 0x00AE48E8 XB1.0 ?. Name src: OR PDB
NiPoint3 autoVanityModePos = NiPoint3::ZERO;

// INIT PC1.2.1 0x009FE540 XB1.2.1 ? PC1.2 0x009FE260 PC1.1 0x009D15E0 PC1.0 0x009C1410 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3BB38 XB1.2.1 ? PC1.2 0x00B3BB38 PC1.1 0x00AFE024 PC1.0 0x00AE48CC XB1.0 ?. Name src: OR PDB
NiPoint3 chaseCameraPos = NiPoint3::ZERO;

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

// Helpers returning global values.
// Passes the global from Interface::GetGenericPointerResult to the player when the global from Interface::GetGenericButtonClicked is 2.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00665220 XB1.2.1 ? PC1.2 0x00664CD0 PC1.1 0x00651B00 PC1.0 0x00651D90 XB1.0 ?.
void PlayerCharacter::QuestAddedResultFunction()
{
    if (Interface::GetGenericButtonClicked() == 2)
    {
        TESQuest* pQuest = (TESQuest*)Interface::GetGenericPointerResult();
        if (pQuest)
            pPlayer->SetActiveQuest(pQuest);
    }
}

// Passes the global from Interface::GetGenericPointerResult to the player.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00665240 XB1.2.1 ? PC1.2 0x00664CF0 PC1.1 0x00651B20 PC1.0 0x00651DB0 XB1.0 ?.
void PlayerCharacter::QuestCompletedResultFunction()
{
    TESQuest* pQuest = (TESQuest*)Interface::GetGenericPointerResult();
    if (pQuest)
        pPlayer->SetActiveQuest(pQuest);
}

// The DirectInput device interface (IDirectInputDevice8A), declared to its Poll slot.
// Type location src: inferred.
// CLASS InputDevice8. Name src: DirectX SDK
class InputDevice8
{
public:
    virtual long __stdcall QueryInterface(void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall GetCapabilities(void* caps);
    virtual long __stdcall EnumObjects(void* callback, void* ref, UInt32 flags);
    virtual long __stdcall GetProperty(UInt32 guid, void* prop);
    virtual long __stdcall SetProperty(UInt32 guid, void* prop);
    virtual long __stdcall Acquire();
    virtual long __stdcall Unacquire();
    virtual long __stdcall GetDeviceState(UInt32 size, void* data);
    virtual long __stdcall GetDeviceData(UInt32 size, void* data, UInt32* count, UInt32 flags);
    virtual long __stdcall SetDataFormat(void* format);
    virtual long __stdcall SetEventNotification(void* event);
    virtual long __stdcall SetCooperativeLevel(void* hwnd, UInt32 flags);
    virtual long __stdcall GetObjectInfo(void* info, UInt32 obj, UInt32 how);
    virtual long __stdcall GetDeviceInfo(void* info);
    virtual long __stdcall RunControlPanel(void* hwnd, UInt32 flags);
    virtual long __stdcall Initialize(void* inst, UInt32 version, void* guid);
    virtual long __stdcall CreateEffect(void* guid, void* effect, void** out, void* outer);
    virtual long __stdcall EnumEffects(void* callback, void* ref, UInt32 type);
    virtual long __stdcall GetEffectInfo(void* info, void* guid);
    virtual long __stdcall GetForceFeedbackState(UInt32* out);
    virtual long __stdcall SendForceFeedbackCommand(UInt32 flags);
    virtual long __stdcall EnumCreatedEffectObjects(void* callback, void* ref, UInt32 flags);
    virtual long __stdcall Escape(void* escape);
    virtual long __stdcall Poll();
};

// GLOBAL PC1.2.1 0x00B02198 XB1.2.1 ? PC1.2 0x00B02198 PC1.1 0x00AC4038 PC1.0 0x00AAEAB8 XB1.0 ?. Name src: inferred
UInt8 g_aucKeyMapEnglish[0x100] = { 0, 27, 49, 50, 51, 52, 53, 54, 55, 56, 57, 48, 45, 61, 8, 9, 113, 119, 101, 114, 116, 121, 117, 105, 111, 112, 91, 93, 13, 0, 97, 115, 100, 102, 103, 104, 106, 107, 108, 59, 39, 96, 0, 92, 122, 120, 99, 118, 98, 110, 109, 44, 46, 47, 0, 42, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 45, 0, 0, 0, 43, 0, 0, 0, 0, 127, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 61, 0, 0, 0, 64, 58, 95, 0, 0, 0, 0, 0, 0, 0, 0, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 44, 0, 47, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
// GLOBAL PC1.2.1 0x00B02298 XB1.2.1 ? PC1.2 0x00B02298 PC1.1 0x00AC4138 PC1.0 0x00AAEBB8 XB1.0 ?. Name src: inferred
UInt8 g_aucKeyMapEnglishShift[0x100] = { 0, 27, 33, 64, 35, 36, 37, 94, 38, 42, 40, 41, 95, 43, 8, 9, 81, 87, 69, 82, 84, 89, 85, 73, 79, 80, 123, 125, 13, 0, 65, 83, 68, 70, 71, 72, 74, 75, 76, 58, 34, 126, 0, 124, 90, 88, 67, 86, 66, 78, 77, 60, 62, 63, 0, 42, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 45, 0, 0, 0, 43, 0, 0, 0, 0, 127, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 61, 0, 0, 0, 64, 58, 95, 0, 0, 0, 0, 0, 0, 0, 0, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 44, 0, 47, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
// GLOBAL PC1.2.1 0x00B02398 XB1.2.1 ? PC1.2 0x00B02398 PC1.1 0x00AC4238 PC1.0 0x00AAECB8 XB1.0 ?. Name src: inferred
UInt8 g_aucKeyMapGerman[0x100] = { 0, 27, 49, 50, 51, 52, 53, 54, 55, 56, 57, 48, 223, 180, 8, 9, 113, 119, 101, 114, 116, 122, 117, 105, 111, 112, 252, 43, 13, 0, 97, 115, 100, 102, 103, 104, 106, 107, 108, 246, 228, 96, 0, 35, 121, 120, 99, 118, 98, 110, 109, 44, 46, 45, 0, 42, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 45, 0, 0, 0, 43, 0, 0, 0, 0, 127, 0, 0, 60, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 61, 0, 0, 0, 64, 58, 95, 0, 0, 0, 0, 0, 0, 0, 0, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 44, 0, 47, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
// GLOBAL PC1.2.1 0x00B02498 XB1.2.1 ? PC1.2 0x00B02498 PC1.1 0x00AC4338 PC1.0 0x00AAEDB8 XB1.0 ?. Name src: inferred
UInt8 g_aucKeyMapGermanShift[0x100] = { 0, 27, 33, 34, 167, 36, 37, 38, 47, 40, 41, 61, 63, 96, 8, 9, 81, 87, 69, 82, 84, 90, 85, 73, 79, 80, 220, 42, 13, 0, 65, 83, 68, 70, 71, 72, 74, 75, 76, 214, 196, 176, 0, 39, 89, 88, 67, 86, 66, 78, 77, 59, 58, 95, 0, 42, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 45, 0, 0, 0, 43, 0, 0, 0, 0, 127, 0, 0, 62, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 61, 0, 0, 0, 64, 58, 95, 0, 0, 0, 0, 0, 0, 0, 0, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 44, 0, 47, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
// GLOBAL PC1.2.1 0x00B02598 XB1.2.1 ? PC1.2 0x00B02598 PC1.1 0x00AC4438 PC1.0 0x00AAEEB8 XB1.0 ?. Name src: inferred
UInt8 g_aucKeyMapFrench[0x100] = { 0, 27, 38, 233, 34, 39, 40, 45, 232, 95, 231, 224, 41, 61, 8, 9, 97, 122, 101, 114, 116, 121, 117, 105, 111, 112, 94, 36, 13, 0, 113, 115, 100, 102, 103, 104, 106, 107, 108, 109, 249, 249, 0, 42, 119, 120, 99, 118, 98, 110, 44, 59, 58, 33, 0, 42, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 45, 0, 0, 0, 43, 0, 0, 0, 0, 127, 0, 0, 60, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 61, 0, 0, 0, 64, 58, 95, 0, 0, 0, 0, 0, 0, 0, 0, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 44, 0, 47, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
// GLOBAL PC1.2.1 0x00B02698 XB1.2.1 ? PC1.2 0x00B02698 PC1.1 0x00AC4538 PC1.0 0x00AAEFB8 XB1.0 ?. Name src: inferred
UInt8 g_aucKeyMapFrenchShift[0x100] = { 0, 27, 49, 50, 51, 52, 53, 54, 55, 56, 57, 48, 176, 43, 8, 9, 65, 90, 69, 82, 84, 89, 85, 73, 79, 80, 168, 163, 13, 0, 81, 83, 68, 70, 71, 72, 74, 75, 76, 77, 37, 126, 0, 181, 87, 88, 67, 86, 66, 78, 63, 46, 47, 167, 0, 42, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 45, 0, 0, 0, 43, 0, 0, 0, 0, 127, 0, 0, 62, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 61, 0, 0, 0, 64, 58, 95, 0, 0, 0, 0, 0, 0, 0, 0, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 44, 0, 47, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
// GLOBAL PC1.2.1 0x00B02798 XB1.2.1 ? PC1.2 0x00B02798 PC1.1 0x00AC4638 PC1.0 0x00AAF0B8 XB1.0 ?. Name src: inferred
UInt8 g_aucKeyMapSpanish[0x100] = { 0, 27, 49, 50, 51, 52, 53, 54, 55, 56, 57, 48, 39, 161, 8, 9, 113, 119, 101, 114, 116, 121, 117, 105, 111, 112, 96, 43, 13, 0, 97, 115, 100, 102, 103, 104, 106, 107, 108, 241, 180, 186, 0, 231, 122, 120, 99, 118, 98, 110, 109, 44, 46, 45, 0, 42, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 45, 0, 0, 0, 43, 0, 0, 0, 0, 127, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 61, 0, 0, 0, 64, 58, 95, 0, 0, 0, 0, 0, 0, 0, 0, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 44, 0, 47, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
// GLOBAL PC1.2.1 0x00B02898 XB1.2.1 ? PC1.2 0x00B02898 PC1.1 0x00AC4738 PC1.0 0x00AAF1B8 XB1.0 ?. Name src: inferred
UInt8 g_aucKeyMapSpanishShift[0x100] = { 0, 27, 33, 34, 183, 36, 37, 38, 47, 40, 41, 61, 63, 191, 8, 9, 81, 87, 69, 82, 84, 89, 85, 73, 79, 80, 94, 42, 13, 0, 65, 83, 68, 70, 71, 72, 74, 75, 76, 209, 168, 170, 0, 199, 90, 88, 67, 86, 66, 78, 77, 59, 58, 95, 0, 42, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 45, 0, 0, 0, 43, 0, 0, 0, 0, 127, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 61, 0, 0, 0, 64, 58, 95, 0, 0, 0, 0, 0, 0, 0, 0, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 44, 0, 47, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
// GLOBAL PC1.2.1 0x00B02998 XB1.2.1 ? PC1.2 0x00B02998 PC1.1 0x00AC4838 PC1.0 0x00AAF2B8 XB1.0 ?. Name src: inferred
UInt8 g_aucKeyMapItalian[0x100] = { 0, 27, 49, 50, 51, 52, 53, 54, 55, 56, 57, 48, 39, 236, 8, 9, 113, 119, 101, 114, 116, 121, 117, 105, 111, 112, 232, 43, 13, 0, 97, 115, 100, 102, 103, 104, 106, 107, 108, 242, 224, 92, 0, 249, 122, 120, 99, 118, 98, 110, 109, 44, 46, 45, 0, 42, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 45, 0, 0, 0, 43, 0, 0, 0, 0, 127, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 61, 0, 0, 0, 64, 58, 95, 0, 0, 0, 0, 0, 0, 0, 0, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 44, 0, 47, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
// GLOBAL PC1.2.1 0x00B02A98 XB1.2.1 ? PC1.2 0x00B02A98 PC1.1 0x00AC4938 PC1.0 0x00AAF3B8 XB1.0 ?. Name src: inferred
UInt8 g_aucKeyMapItalianShift[0x100] = { 0, 27, 33, 34, 163, 36, 37, 38, 47, 40, 41, 61, 63, 94, 8, 9, 81, 87, 69, 82, 84, 89, 85, 73, 79, 80, 233, 42, 13, 0, 65, 83, 68, 70, 71, 72, 74, 75, 76, 231, 176, 124, 0, 167, 90, 88, 67, 86, 66, 78, 77, 59, 58, 95, 0, 42, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 45, 0, 0, 0, 43, 0, 0, 0, 0, 127, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 61, 0, 0, 0, 64, 58, 95, 0, 0, 0, 0, 0, 0, 0, 0, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 44, 0, 47, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

// The DirectInput interface, declared to its CreateDevice slot.
// Type location src: inferred.
// CLASS InputDirectInput8. Name src: DirectX SDK
class InputDirectInput8
{
public:
    virtual long __stdcall QueryInterface(void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall CreateDevice(const void* guid, InputDevice8** out, void* outer);
    virtual long __stdcall EnumDevices(UInt32 type, void* callback, void* ref, UInt32 flags);
};

// Declarations of code that stayed in its original file.
void SetThreadName(DWORD dwThreadID, const char* szThreadName);

// FUNCTION PC1.2.1 0x0065DD30 XB1.2.1 ? PC1.2 0x0065D7E0 PC1.1 - PC1.0 - XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (unsigned int -> UInt32).
// FUNCTION PC1.2.1 0x006A9060 XB1.2.1 0x825D72E0 PC1.2 0x008BCB00 PC1.1 0x0084CC20 PC1.0 0x00552C70 XB1.0 ?.
UInt32 NiTMapBase<NiTPointerAllocator<unsigned int>, const NiObject*, unsigned int>::KeyToHashIndex(const NiObject* key) const
{
    return (uintptr_t)key % m_uiHashSize;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
UInt32 PlayerCharacter::IsYielding()
{
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00671600 XB1.2.1 0x8241A8E0 PC1.2 0x006710C0 PC1.1 0x0065B930 PC1.0 0x0065BB80 XB1.0 ?.
void PlayerCharacter::HandleJailMessage()
{
    if (Interface::GetMessageMenuResult() == 1)
        pPlayer->GoToExteriorJailMarker();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
ActorValue::Index ShieldEffect::GetAdditionalActorValue()
{
    return eAdditionalActorValue;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void Sky::UpdateMoonPhase(bool abUpdate)
{
    if (abUpdate) uiFlags |= 0x20;
    else uiFlags &= ~0x20;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESRegion::SetCurrentWeather(TESWeather* a)
{
    pCurrentWeather = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::SetUseNumericIDArray(bool a)
{
    m_bUseNumericIDArray = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float TESSkill::GetActionValue(SKILL_ACTION aeAction)
{
    return data.fActionValue[aeAction];
}

// Starts the worn enchantment of equipped armor or clothing.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00662C10 XB1.2.1 ? PC1.2 0x006626C0 PC1.1 0x0064A410 PC1.0 0x0064A680 XB1.0 ?.
void PlayerCharacter::AddQueuedEnchantment(TESBoundObject* apObject, ExtraDataList* apExtra)
{
    if (apObject->GetFormType() != ARMO_ID && apObject->GetFormType() != CLOT_ID)
        return;
    TESEnchantableForm* penchantable = dynamic_cast<TESEnchantableForm*>(apObject);
    EnchantmentItem* penchantment = penchantable ? penchantable->GetFormEnchanting() : 0;
    if (penchantment)
    {
        MagicItem* pItem = penchantment;
        CastWornEnchantment(pItem, apObject, 0);
        StartSpell(pItem);
    }
}

// Runs ArrowProjectile::DeleteAttachedArrows on the equipped ammo while arrows are live.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00663920 XB1.2.1 0x824248D8 PC1.2 0x006633D0 PC1.1 0x0064ABC0 PC1.0 0x0064AE30 XB1.0 ?.
void PlayerCharacter::EnteringMenuMode()
{
    if (ArrowProjectile::GetArrowCount() > 0)
    {
        BaseProcess* pprocess = pCurrentProcess;
        if (pprocess && pprocess->GetCurrentAmmo(true))
        {
            ItemChange* pammo = pprocess->GetCurrentAmmo(true);
            TESBoundObject* pammoObject = pammo->pContainerObj;
            if (pammoObject)
                ArrowProjectile::DeleteAttachedArrows(pammoObject, 0x7FFFFFFF, this, 1, 1);
        }
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void PlayerCharacter::DoNothing()
{
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x006926E0 PC1.0 0x006924E0 XB1.0 ?.
