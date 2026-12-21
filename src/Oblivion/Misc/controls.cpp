// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Misc/controls.cpp).
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks_Input.h"
#endif
#include "BSHavok/bhkBlendController.h"
#include "Port/Platform.h"
#include "Oblivion/Interface/MenuShortcuts.h"
#ifdef VIBLIVION_SDL
#include "Oblivion/Interface/GamepadUI.h"
#endif
#if !defined(XENON) && !defined(VIBLIVION_SDL)
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#endif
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
#include "BSShader/DebugShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "TESShared/MenuGameSettings.h"
#include "BSShader/SkyShaderProperty.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include "BSShared/NiObjectGarbage.h"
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX92DBufferData.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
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
#include "Gamebryo2.0/CORELIBS/NiSystem/NiStaticDataManager.h"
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
#include <io.h>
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
#include "Oblivion/Audio/SoundCollisionListener.h"
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Misc/calendar.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Misc/MoviePlayer.h"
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
#include "Oblivion/Interface/Menus/MainMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SleepWaitMenu.h"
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
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathAvoider.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "TESShared/GlobalFunc.h"
#include "BSShader/MenuBGShader.h"
#include "BSShader/BSShader.h"
#include "BSShader/ShadowLightShader.h"
#ifndef XENON // no shell API in the XDK
#include <shlobj.h>
#endif
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/BirthSigns.h"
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
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/BSSearchPath.h"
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
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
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
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <malloc.h>
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include "TESShared/CombatFormulas.h"
#include "TESShared/TESDescription.h"
#include <xmmintrin.h>
#include "Oblivion/Interface/QuantityMenu.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"

// ---- settings this TU defines (initializer order) ----
// A global with an empty user-declared destructor: its atexit destructor is a bare ret.
// Owner unknown.

// Type location src: inferred.
// CLASS EmptyStaticObject. Name src: inferred
struct EmptyStaticObject
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~EmptyStaticObject() {}
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x009D8010 XB1.2.1 ? PC1.2 0x009D7D30 PC1.1 0x00999390 PC1.0 0x009985B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A16420 XB1.2.1 ? PC1.2 0x00A16140 PC1.1 0x009EEFE0 PC1.0 0x009DD990 XB1.0 ?.
EmptyStaticObject g_kEmptyStaticObject;

// INIT PC1.2.1 0x009D8020 XB1.2.1 ? PC1.2 0x009D7D40 PC1.1 0x00999500 PC1.0 0x00998720 XB1.0 ?.
// DEST PC1.2.1 0x00A16430 XB1.2.1 ? PC1.2 0x00A16150 PC1.1 0x009EEFF0 PC1.0 0x009DD9A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02C2C XB1.2.1 ? PC1.2 0x00B02C2C PC1.1 0x00AEA9F0 PC1.0 0x00AD50E0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Controls::bUseJoystick("bUse Joystick:Controls", true);
// INIT PC1.2.1 0x009D8080 XB1.2.1 ? PC1.2 0x009D7DA0 PC1.1 0x00999520 PC1.0 0x00998740 XB1.0 ?.
// DEST PC1.2.1 0x00A16460 XB1.2.1 ? PC1.2 0x00A16180 PC1.1 0x009EF000 PC1.0 0x009DD9B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02C34 XB1.2.1 ? PC1.2 0x00B02C34 PC1.1 0x00AEA9D8 PC1.0 0x00AD50C8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Controls::bBackgroundKeyboard("bBackground Keyboard:Controls", false);
// INIT PC1.2.1 0x009D80E0 XB1.2.1 ? PC1.2 0x009D7E00 PC1.1 0x00999540 PC1.0 0x00998760 XB1.0 ?.
// DEST PC1.2.1 0x00A16490 XB1.2.1 ? PC1.2 0x00A161B0 PC1.1 0x009EF010 PC1.0 0x009DD9C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02C3C XB1.2.1 ? PC1.2 0x00B02C3C PC1.1 0x00AEA9D0 PC1.0 0x00AD50C0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Controls::bBackgroundMouse("bBackground Mouse:Controls", false);
#ifdef VIBLIVION
// The console's key as a DirectInput code (41, the key left of 1); for layouts where that key is awkward.
SettingT<INISettingCollection> iConsoleKey("iConsoleKey:Controls", 0x29);
#endif
// INIT PC1.2.1 0x009D8140 XB1.2.1 ? PC1.2 0x009D7E60 PC1.1 0x00999560 PC1.0 0x00998780 XB1.0 ?.
// DEST PC1.2.1 0x00A164C0 XB1.2.1 ? PC1.2 0x00A161E0 PC1.1 0x009EF020 PC1.0 0x009DD9D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02C44 XB1.2.1 ? PC1.2 0x00B02C44 PC1.1 0x00AEA9C0 PC1.0 0x00AD50B0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Controls::iLanguage("iLanguage:Controls", 0);
// Controls INI format version: 1.7 in 1.0.228, 1.8 from 1.1.
#if OBLIVION_VERSION < OBLIVION_1_1_425
#define CONTROLS_INI_VERSION 1.7f
#else
#define CONTROLS_INI_VERSION 1.8f
#endif
SettingT<INISettingCollection> Controls::fControlVersion("fVersion:Controls", CONTROLS_INI_VERSION);

#include "TESShared/BSTimer.h"

#if !defined(XENON) && !defined(VIBLIVION_SDL)  // DirectInput; the Xbox reads pads through XInput
// Declarations of code that stayed in its original file.
BOOL __stdcall InitializeJoystickProperties(LPCDIDEVICEINSTANCEA apInstance, LPVOID apControls);
#endif

// GLOBAL PC1.2.1 0x00B02198 XB1.2.1 ? PC1.2 0x00B02198 PC1.1 0x00AC4038 PC1.0 0x00AAEAB8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapEnglish[0x100];
// GLOBAL PC1.2.1 0x00B02298 XB1.2.1 ? PC1.2 0x00B02298 PC1.1 0x00AC4138 PC1.0 0x00AAEBB8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapEnglishShift[0x100];
// GLOBAL PC1.2.1 0x00B02398 XB1.2.1 ? PC1.2 0x00B02398 PC1.1 0x00AC4238 PC1.0 0x00AAECB8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapGerman[0x100];
// GLOBAL PC1.2.1 0x00B02498 XB1.2.1 ? PC1.2 0x00B02498 PC1.1 0x00AC4338 PC1.0 0x00AAEDB8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapGermanShift[0x100];
// GLOBAL PC1.2.1 0x00B02598 XB1.2.1 ? PC1.2 0x00B02598 PC1.1 0x00AC4438 PC1.0 0x00AAEEB8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapFrench[0x100];
// GLOBAL PC1.2.1 0x00B02698 XB1.2.1 ? PC1.2 0x00B02698 PC1.1 0x00AC4538 PC1.0 0x00AAEFB8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapFrenchShift[0x100];
// GLOBAL PC1.2.1 0x00B02798 XB1.2.1 ? PC1.2 0x00B02798 PC1.1 0x00AC4638 PC1.0 0x00AAF0B8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapSpanish[0x100];
// GLOBAL PC1.2.1 0x00B02898 XB1.2.1 ? PC1.2 0x00B02898 PC1.1 0x00AC4738 PC1.0 0x00AAF1B8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapSpanishShift[0x100];
// GLOBAL PC1.2.1 0x00B02998 XB1.2.1 ? PC1.2 0x00B02998 PC1.1 0x00AC4838 PC1.0 0x00AAF2B8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapItalian[0x100];
// GLOBAL PC1.2.1 0x00B02A98 XB1.2.1 ? PC1.2 0x00B02A98 PC1.1 0x00AC4938 PC1.0 0x00AAF3B8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapItalianShift[0x100];

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00403190 XB1.2.1 ? PC1.2 0x004031A0 PC1.1 0x00403200 PC1.0 0x00403160 XB1.0 ?.
SInt32 Controls::GetMouseAxis(SInt32 axisFlag)
{
    switch (axisFlag)
    {
    case 1:
        return mouseState[0].lX;
    case 2:
        return mouseState[0].lY;
    case 3:
        return mouseState[0].lZ;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00403380 XB1.2.1 ? PC1.2 0x00403390 PC1.1 0x004033E0 PC1.0 0x00403340 XB1.0 ?.
void Controls::ForceUserAction(USERACTIONS aeAction)
{
    if (aeAction >= 14)
        return;
    SInt32 iDevice = 0;
    if (cControlMap[iDevice][aeAction] == 0xFF)
        iDevice++;
    if (cControlMap[iDevice][aeAction] == 0xFF)
        iDevice++;
    UInt8* pBinding = &cControlMap[iDevice][aeAction];
    if (*pBinding == 0xFF)
        return;
    switch (iDevice)
    {
    case 0:
        keyboardState[0][cControlMap[iDevice][aeAction]] |= 0x80;
        break;
    case 1:
        mouseState[0].rgbButtons[cControlMap[iDevice][aeAction]] |= 0x80;
        break;
    case 0xFF:
        break;
    default:
        if (*pBinding < 0x20)
            joystickState[0][0].rgbButtons[cControlMap[iDevice][aeAction]] |= 0x80;
        else
        {
            SInt32 hatValue = (cControlMap[iDevice][aeAction] - 0x20) * 4500;
            if (joystickState[0][0].rgdwPOV[0] != -1)
            {
                SInt32 hatDelta = joystickState[0][0].rgdwPOV[0] - hatValue;
                SInt32 iAbs = abs(hatDelta);
                if (iAbs == 9000)
                    hatValue += (SInt32)(hatDelta * 0.5f);
                else if (iAbs == 27000)
                    hatValue = 31500;
            }
            joystickState[0][0].rgdwPOV[0] = hatValue;
        }
        break;
    }
}

static UInt8 ConsoleKey()
{
#ifdef VIBLIVION
    return (UInt8)iConsoleKey.uValue.u;
#else
    return 0x29;
#endif
}

// Escape, console, screenshot and the fixed number and function keys.
static bool ReservedControlKey(UInt8 key)
{
    return (key >= 1 && key <= 9) || key == ConsoleKey() ||
        key == 0xB7 || (key >= 0x3B && key <= 0x3E);
}

namespace MenuShortcuts
{
    // DirectInput scan codes and SDL joystick button indices, as in the Controls menu.
    enum { Ctrl = 0x1D, Shift = 0x2A, Alt = 0x38, LB = 4, RB = 5, LS = 8, RS = 9, Unbound = 0xFF };
#ifdef VIBLIVION_SDL
    enum { kShortcutDevices = DEVICE_JOYRAW + 1 };   // the raw joystick column carries shortcut binds too
#else
    enum { kShortcutDevices = DEVICE_COUNT };
#endif
    struct Shortcut
    {
        const char* iniKey;
        const char* label;
        const UInt8 defaults[kShortcutDevices];
        UInt8 buttons[kShortcutDevices];
    };
#ifdef VIBLIVION_SDL
    // The raw slot starts unbound: a plain joystick shortcuts only what the user binds.
    static Shortcut actions[Count] = {
        { "MenuTransferOne", "Trade / Move One", { Ctrl, Unbound, LB, Unbound }, { Ctrl, Unbound, LB, Unbound } },
        { "MenuTransferAll", "Trade / Move All", { Shift, Unbound, RB, Unbound }, { Shift, Unbound, RB, Unbound } },
        { "MenuDropOne", "Drop One", { Ctrl, Unbound, LS, Unbound }, { Ctrl, Unbound, LS, Unbound } },
        { "MenuDropAll", "Drop All", { Alt, Unbound, RB, Unbound }, { Alt, Unbound, RB, Unbound } }
    };
#else
    static Shortcut actions[Count] = {
        { "MenuTransferOne", "Trade / Move One", { Ctrl, Unbound, LB }, { Ctrl, Unbound, LB } },
        { "MenuTransferAll", "Trade / Move All", { Shift, Unbound, RB }, { Shift, Unbound, RB } },
        { "MenuDropOne", "Drop One", { Ctrl, Unbound, LS }, { Ctrl, Unbound, LS } },
        { "MenuDropAll", "Drop All", { Alt, Unbound, RB }, { Alt, Unbound, RB } }
    };
#endif

    static void Reset(SInt32 scheme)
    {
        for (int i = 0; i < Count; ++i)
            for (int d = 0; d < kShortcutDevices; ++d)
                if (scheme == DEVICE_COUNT || scheme == d)
                    actions[i].buttons[d] = actions[i].defaults[d];
    }

    const char* Label(Action action) { return (unsigned)action < Count ? actions[action].label : ""; }
    UInt8 Get(Action action, DEVICE device)
    {
        if ((unsigned)action >= Count || (unsigned)device >= kShortcutDevices)
            return Unbound;
        return actions[action].buttons[device];
    }

    static UInt8 OtherSide(UInt8 key)
    {
        switch (key)
        {
        case Ctrl: return 0x9D;
        case Shift: return 0x36;
        case Alt: return 0xB8;
        default: return Unbound;
        }
    }

    const char* ModifierName(UInt8 key)
    {
        switch (key)
        {
        case Ctrl: return "Ctrl";
        case Shift: return "Shift";
        case Alt: return "Alt";
        default: return 0;
        }
    }

    static UInt8 CanonicalKey(UInt8 key)
    {
        if (key == OtherSide(Ctrl)) return Ctrl;
        if (key == OtherSide(Shift)) return Shift;
        if (key == OtherSide(Alt)) return Alt;
        return key;
    }

    static UInt8 ControlButton(Controls* controls, USERACTIONS action, DEVICE device)
    {
        const UInt8 key = controls->GetControl(action, device);
        return device == DEVICE_KEYBOARD ? CanonicalKey(key) : key;
    }

    // The menu consumes these inputs before a modified click can arrive.
    static bool Conflicts(Controls* controls, Action action, DEVICE device, UInt8 button)
    {
        if ((unsigned)device >= DEVICE_JOYSTICK || button == Unbound)
            return false;
        return button == ControlButton(controls, UACTN_MENUMODE, device) ||
            (action < DropOne && button == ControlButton(controls, UACTN_ACTIVATE, device)) ||
            (device == DEVICE_KEYBOARD && button == CanonicalKey(ConsoleKey()));
    }

    // Gameplay binds can swap two keys. Check the resulting map, including
    // defaults left in place when a legacy INI omits the shortcut entries.
    static void ClearConflicts(Controls* controls, DEVICE device)
    {
        for (int i = 0; i < Count; ++i)
            if (Conflicts(controls, (Action)i, device, actions[i].buttons[device]))
                actions[i].buttons[device] = Unbound;
    }

    bool Set(Controls* controls, Action action, DEVICE device, UInt8 button)
    {
        if (!controls || (unsigned)action >= Count || (unsigned)device >= kShortcutDevices)
            return false;
        const bool drop = action == DropOne || action == DropAll;
        if (button != Unbound)
        {
            if (device == DEVICE_KEYBOARD)
            {
                button = CanonicalKey(button);
                // Shift already initiates a drop. Keep navigation, hotkeys and the console available.
                if ((drop && button == Shift) || ReservedControlKey(button) || !button || button == 0x0F || button == 0x1C ||
                    button == 0x9C || button == 0xC8 || button == 0xCB || button == 0xCD || button == 0xD0)
                    return false;
            }
            if (Conflicts(controls, action, device, button))
                return false;
            if (device == DEVICE_MOUSE && (button == 0 || button >= 8))
                return false;
            // The triggers switch views. Inventory also uses LB to grab the focused item.
            if (device == DEVICE_JOYSTICK && button != LS && button != RS && button != RB && (drop || button != LB))
                return false;
#ifdef VIBLIVION_SDL
            if (device == DEVICE_JOYRAW && button >= 0x20)   // hats stay navigation; shortcuts poll buttons
                return false;
#endif

            // Swap conflicts only within the same pair of menu actions.
            UInt8& other = actions[action ^ 1].buttons[device];
            if (other == button)
                other = actions[action].buttons[device];
        }
        actions[action].buttons[device] = button;
        return true;
    }

    static bool KeyHeld(Controls* controls, UInt8 key)
    {
        // Ctrl, Shift and Alt count once pressed in the menu, as retail's Shift-click: Run or Sneak held from play does not
        const SInt32 bit = key == Ctrl ? 2 : key == Shift ? 4 : key == Alt ? 1 : 0;
        if (bit)
            return (InterfaceManager::Instance(false, true)->iModifierKeys & bit) != 0;
        return key != Unbound && controls->GetKeyboardButton(key, TF_NORMAL);
    }

    static bool Held(Controls* controls, Action action)
    {
        const UInt8* buttons = actions[action].buttons;
#ifdef VIBLIVION_SDL
        const UInt8 ucRaw = buttons[DEVICE_JOYRAW];
        const SInt32 iRaw = ucRaw != Unbound && ucRaw < 0x20 ? controls->GetRawPadIndex() : -1;
        const bool bRaw = iRaw >= 0 && controls->GetJoystickButton(iRaw, ucRaw, TF_NORMAL) != 0;
        if (controls->IsPadInUse())
        {
            // Menu input is polled even with bUse Joystick=0.
            const UInt8 button = buttons[DEVICE_JOYSTICK];
            return (button != Unbound && (controls->GetPadButtonState(GamepadUI::PadButton(button)) & 1)) || bRaw;
        }
        if (bRaw)
            return true;
#endif
        return KeyHeld(controls, buttons[DEVICE_KEYBOARD]) ||
            (buttons[DEVICE_MOUSE] != Unbound && controls->GetMouseButton(buttons[DEVICE_MOUSE], TF_NORMAL));
    }

    SInt32 TransferCount(Controls* controls, SInt32 stack)
    {
        return Held(controls, TransferOne) ? 1 : Held(controls, TransferAll) ? stack : -1;
    }

    SInt32 DropCount(Controls* controls, SInt32 stack)
    {
        return Held(controls, DropOne) ? 1 : Held(controls, DropAll) ? stack : -1;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00403960 XB1.2.1 ? PC1.2 0x00403970 PC1.1 0x004036D0 PC1.0 0x00403630 XB1.0 ?.
void Controls::ResetControlMap(SInt32 scheme)
{
#ifdef VIBLIVION
    MenuShortcuts::Reset(scheme);
#endif
    for (SInt32 i = 0; i < 0x1D; ++i)
    {
        if (scheme >= 0)
        {
            if (!(scheme <= 2))
            {
                if (scheme == 3)
                {
                    cControlMap[0][i] = 0xFF;
                    cControlMap[1][i] = 0xFF;
                    cControlMap[2][i] = 0xFF;
#ifdef VIBLIVION_SDL
                    cControlMap[DEVICE_JOYRAW][i] = 0xFF;
#endif
                }
            }
            else
                cControlMap[scheme][i] = 0xFF;
        }
    }
    if (scheme == 0 || scheme == 3)
    {
        cControlMap[0][0] = 17;
        cControlMap[0][1] = 31;
        cControlMap[0][2] = 30;
        cControlMap[0][3] = 32;
        cControlMap[0][5] = 57;
        cControlMap[0][6] = 56;
        cControlMap[0][7] = 46;
        cControlMap[0][8] = 33;
        cControlMap[0][9] = 29;
        cControlMap[0][10] = 42;
        cControlMap[0][11] = 58;
        cControlMap[0][12] = 16;
        cControlMap[0][13] = 18;
        cControlMap[0][14] = 19;
        cControlMap[0][16] = 20;
        cControlMap[0][15] = 15;
        cControlMap[0][17] = 59;
        cControlMap[0][18] = 2;
        cControlMap[0][19] = 3;
        cControlMap[0][20] = 4;
        cControlMap[0][21] = 5;
        cControlMap[0][22] = 6;
        cControlMap[0][23] = 7;
        cControlMap[0][24] = 8;
        cControlMap[0][25] = 9;
        cControlMap[0][26] = 63;
        cControlMap[0][27] = 67;
        cControlMap[0][28] = 44;
#ifdef VIBLIVION
        MenuShortcuts::ClearConflicts(this, DEVICE_KEYBOARD);
#endif
    }
    if (scheme == 1 || scheme == 3)
    {
        cControlMap[1][4] = 0;
        cControlMap[1][6] = 1;
        cControlMap[1][14] = 2;
    }
#ifdef VIBLIVION_SDL  // controlFlags no longer leads the object (the XInputManager base does)
    if ((scheme == 2 || scheme == 3) && (controlFlags & 1))
#else
    if ((scheme == 2 || scheme == 3) && (*(UInt8*)this & 1))
#endif
    {
#ifdef VIBLIVION_SDL
        if (scheme == 3)
            SetRawJoystickDefaults();   // reset-all cleared the raw row: fill it with the fresh layout
        // The controller row only ever gets the Xbox layout: retail's raw list would double-map a
        // plain joystick that binds in its own column now. Reset always restores it, as main did
        // for its single pad row - the column is display-only until a Game Controller attaches.
        SetXboxJoystickDefaults();
        return;
#else
        cControlMap[2][9] = 0;
        cControlMap[2][13] = 1;
        cControlMap[2][8] = 2;
        cControlMap[2][5] = 3;
        cControlMap[2][15] = 4;
        cControlMap[2][14] = 5;
        cControlMap[2][7] = 6;
        cControlMap[2][28] = 7;
        cControlMap[2][6] = 8;
        cControlMap[2][4] = 9;
        cControlMap[2][16] = 10;
        cControlMap[2][29] = 11;   // retail writes one byte past the 0x1D actions; the SDL map has the raw row there
        cControlMap[2][18] = 32;
        cControlMap[2][19] = 33;
        cControlMap[2][20] = 34;
        cControlMap[2][21] = 35;
        cControlMap[2][22] = 36;
        cControlMap[2][23] = 37;
        cControlMap[2][24] = 38;
        cControlMap[2][25] = 39;
#endif
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00403B50 XB1.2.1 ? PC1.2 0x00403B60 PC1.1 0x004038C0 PC1.0 0x00403820 XB1.0 ?.
void Controls::ClearControlButton(UInt32 scheme, UInt32 button)
{
    UInt8* pControls;
    for (SInt32 i = 0; i < 0x1D; ++i)
    {
        pControls = cControlMap[scheme];
        if (pControls[i] == button)
            pControls[i] = 0xFF;
    }
}

#if defined(XENON) || defined(VIBLIVION_SDL)
UInt8 Controls::cPadControlMap[40][2] = {
    {0x13, 0x1E}, {0x14, 0x1E}, {0x17, 0x1E}, {0x16, 0x1E}, {0x11, 0x1E}, {0x0A, 0x1E}, {0x10, 0x1E}, {0x0E, 0x1E},
    {0x0C, 0x1E}, {0x08, 0x1E}, {0x1E, 0x1E}, {0x1E, 0x1E}, {0x1E, 0x1E}, {0x0D, 0x1E}, {0x09, 0x1E}, {0x0B, 0x1E},
    {0x07, 0x1E}, {0x11, 0x1E}, {0x10, 0x1E}, {0x1E, 0x1E}, {0x01, 0x1E}, {0x04, 0x1E}, {0x02, 0x1E}, {0x05, 0x1E},
    {0x1E, 0x1E}, {0x1E, 0x1E}, {0x1E, 0x1E}, {0x1E, 0x1E}, {0x0F, 0x1E}, {0x1E, 0x1E}, {0x1E, 0x1E}, {0x19, 0x1E},
    {0x1A, 0x1E}, {0x1D, 0x1E}, {0x1C, 0x1E}, {0x06, 0x1E}, {0x1E, 0x1E}, {0x1E, 0x1E}, {0x1E, 0x1E}, {0x1E, 0x1E},
};

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821201C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool Controls::IsMappableAction(SInt32 aiAction)
{
    return aiAction == UACTN_MENUMODE || aiAction == UACTN_ACTIVATE || aiAction == UACTN_USE || aiAction == UACTN_RDYITEM
        || aiAction == UACTN_CROUCH || aiAction == UACTN_JUMP || aiAction == UACTN_TOGGLEPOV || aiAction == UACTN_RESTMENU
        || aiAction == UACTN_BLOCK || aiAction == UACTN_CAST || aiAction == UACTN_GRAB;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82120230 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool Controls::IsMappableButton(SInt32 aiButton)
{
    return aiButton == 8 || aiButton == 9 || aiButton == 10 || aiButton == 11 || aiButton == 12 || aiButton == 13
        || aiButton == 14 || aiButton == 15 || aiButton == 16 || aiButton == 17 || aiButton == 7;
}

// Binds a pad button to an action, giving the action that held the button the old one.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82120298 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool Controls::SetControl(USERACTIONS aeAction, SInt32 aiButton)
{
    if (!IsMappableAction(aeAction) || !IsMappableButton(aiButton))
        return false;
    SInt32 iOld = cPadControlMap[aeAction][0];
    if (!IsMappableButton(iOld))
        return false;
    SInt32 i;
    for (i = 0; i < 40; ++i)
    {
        if (cPadControlMap[i][0] == aiButton && IsMappableAction(i))
            break;
    }
    if (i == 40)
        return false;
    cPadControlMap[i][0] = (UInt8)iOld;
    cPadControlMap[aeAction][0] = (UInt8)aiButton;
    return true;
}
#endif

#if defined(XENON) || defined(VIBLIVION_SDL)
// GLOBAL PC1.2.1 - XB1.2.1 0x82A6FD74 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> fAnalogMaxRunZonePercent("fAnalogMaxRunZonePercent:Controls", 0.95f);
// GLOBAL PC1.2.1 - XB1.2.1 0x82A6FD7C PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> fAnalogRunZonePercent("fAnalogRunZonePercent:Controls", 0.8f);
// GLOBAL PC1.2.1 - XB1.2.1 0x82A6FD84 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> fMinAnalogWalkSpeed("fMinAnalogWalkSpeed:Controls", 0.1f);
// GLOBAL PC1.2.1 - XB1.2.1 0x82A6FD8C PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> fMaxAnalogWalkSpeed("fMaxAnalogWalkSpeed:Controls", 1.8f);
// GLOBAL PC1.2.1 - XB1.2.1 0x82A6FD94 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> fMinAnalogRunSpeed("fMinAnalogRunSpeed:Controls", 0.7f);
// GLOBAL PC1.2.1 - XB1.2.1 0x82A6FD9C PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> fMaxAnalogRunSpeed("fMaxAnalogRunSpeed:Controls", 1.0f);
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00403520 XB1.2.1 0x8211FA58 PC1.2 0x00403530 PC1.1 0x00403570 PC1.0 0x004034D0 XB1.0 ?.
#if defined(XENON) || defined(VIBLIVION_SDL)
#ifdef XENON
SInt32 Controls::GetUserAction(USERACTIONS aeAction, TOGGLE_FLAGS aeToggleFlags)
#else
SInt32 Controls::GetPadUserAction(USERACTIONS aeAction, TOGGLE_FLAGS aeToggleFlags)
#endif
{
    // menus read the menu control map; in game each action picks the pad toggle it reacts to
    if (Interface::GetMenuMode())
    {
        if ((UInt32)aeAction <= UACTN_MENUMODE)
            return GetMenuControl(aeToggleFlags, 0, aeAction);
        return 0;
    }
    SInt32 iToggle = 1;
    switch (aeAction)
    {
    case UACTN_FORWARD:
    case UACTN_BACK:
    case UACTN_SLDLEFT:
    case UACTN_SLDRIGHT:
        if (aeToggleFlags == 2)
            iToggle = 2;
        break;
    case UACTN_USE:
        if (aeToggleFlags == 1)
            iToggle = 1;
        else if (aeToggleFlags == 3)
            iToggle = 2;
        else
            iToggle = 0x10;
        break;
    case UACTN_BLOCK:
        if (aeToggleFlags != 2 && aeToggleFlags != 1)
            iToggle = 2;
        break;
    case UACTN_CROUCH:
        if (bSneakLatched)
            iToggle = 0x11;
        else if (aeToggleFlags == 3)
            iToggle = 2;
        else
            iToggle = 0x21;
        break;
    case UACTN_RUN:
    {
        // The stick deflection sets the walk or run speed; past the run zone it counts as running.
        SInt32 iX = abs(GetUserActionValue(UACTN_SLDRIGHT) - GetUserActionValue(UACTN_SLDLEFT)) - XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE;
        if (iX < 0)
            iX = 0;
        float fX = iX * (1.0f / (32767 - XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE));
        SInt32 iY = abs(GetUserActionValue(UACTN_FORWARD) - GetUserActionValue(UACTN_BACK)) - XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE;
        if (iY < 0)
            iY = 0;
        float fY = iY * (1.0f / (32767 - XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE));
        float fMag = sqrtf(fY * fY + fX * fX);
        if (fMag > 1.0f)
            fMag = 1.0f;
        if (fMag >= fAnalogMaxRunZonePercent.uValue.f)
        {
            fAnalogSpeed = 1.0f;
            return 1;
        }
        if (fMag >= fAnalogRunZonePercent.uValue.f)
        {
            fAnalogSpeed = (fMag - fAnalogRunZonePercent.uValue.f) / (fAnalogMaxRunZonePercent.uValue.f - fAnalogRunZonePercent.uValue.f)
                * (fMaxAnalogRunSpeed.uValue.f - fMinAnalogRunSpeed.uValue.f) + fMinAnalogRunSpeed.uValue.f;
            return 1;
        }
        fAnalogSpeed = (fMaxAnalogWalkSpeed.uValue.f - fMinAnalogWalkSpeed.uValue.f) * (fMag / fAnalogRunZonePercent.uValue.f)
            + fMinAnalogWalkSpeed.uValue.f;
        break;
    }
    case UACTN_TOGGLEPOV:
        if (aeToggleFlags == 2)
            iToggle = 0x10;
        else if (aeToggleFlags == 1)
            iToggle = 1;
        else if (aeToggleFlags == 3)
            iToggle = 2;
        else
            iToggle = 0x10;
        break;
    case UACTN_RESTMENU:
        if (ClearFlag(1))
            return 1;
        iToggle = 0x10;
        break;
    case UACTN_GRAB:
        if (aeToggleFlags == 2)
            iToggle = 0x10;
        break;
    case UACTN_ACTIVATE:
    case UACTN_CAST:
    case UACTN_RDYITEM:
    case UACTN_JUMP:
    case UACTN_MENUMODE:
    case (USERACTIONS)35:
        iToggle = 0x10;
        break;
    case (USERACTIONS)36:
        return ClearFlag(4);
    default:
        return 0;
    }
    SInt32 iResult = GetPadAction(aeAction, (TOGGLE_FLAGS)iToggle);
    if (aeAction == UACTN_CROUCH)
    {
        if (bSneakLatched)
        {
            if (!iResult)
                return 1;
            bSneakLatched = false;
        }
        else if (iResult & 0x20)
            bSneakLatched = true;
    }
    return iResult;
}
#endif

#ifndef XENON
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00403520 XB1.2.1 0x8211FA58 PC1.2 0x00403530 PC1.1 0x00403570 PC1.0 0x004034D0 XB1.0 ?.
SInt32 Controls::GetUserAction(USERACTIONS aeAction, TOGGLE_FLAGS aeToggleFlags)
{
    if (aeAction < 0x1D)
    {
        SInt32 iretVal = 0;
#ifdef VIBLIVION_SDL
        for (SInt32 n = 0; n <= DEVICE_JOYRAW; n++)   // the raw column reads its pad, not the controller's
#else
        for (SInt32 n = 0; n < 3; n++)
#endif
        {
            if (cControlMap[n][aeAction] != 0xFF)
                iretVal += GetMappedActionPerformed((DEVICE)n, cControlMap[n][aeAction], aeToggleFlags);
        }
        return iretVal;
    }
    switch (aeAction)
    {
    case UACTN_OPTIONSMENU:
#ifdef VIBLIVION_SDL
        if (aeToggleFlags == TF_PRESSED && (GetPadButtonState(6) & 0x10) && !GamepadUI::KeyboardOpen())   // Start, the 360 pause button
            return 1;
#endif
        return GetKeyboardButton(0x01, 1);
    case UACTN_SYSTEMWINDOW:
#ifdef VIBLIVION_SDL  // both sticks clicked in: the console
        if (aeToggleFlags == TF_PRESSED && (GetPadButtonState(8) & 1) && (GetPadButtonState(9) & 1)
            && ((GetPadButtonState(8) | GetPadButtonState(9)) & 0x10))
            return 1;
#endif
        return GetKeyboardButton(ConsoleKey(), 1);
    case UACTN_SCREENSHOT:
        return GetKeyboardButton(0xB7, 1);
    default:
        return 0;
    }
}
#endif

#if defined(XENON) || defined(VIBLIVION_SDL) // pad buttons through the fixed map; a held trigger counts as released once it eases off
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211FE50 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SInt32 Controls::GetPadAction(USERACTIONS aeAction, TOGGLE_FLAGS aeToggleFlags)
{
    static UInt32 uiTriggerPeak0;
    static UInt32 uiTriggerPeak1;
    UInt32 uiResult = 0;
    SInt32 iButton = cPadControlMap[aeAction][0];
    if (bPadActive && iButton < XInputManager::NUM_BUTTONS)
    {
        if (aeAction == 4 && (UInt32)aeToggleFlags == TF_RELEASED)
        {
            UInt32 uiValue = GetButtonValue(iButton);
            if ((float)uiValue < (float)uiTriggerPeak0 * 0.7f)
            {
                uiTriggerPeak0 = 0;
                return 1;
            }
            if (uiValue > uiTriggerPeak0)
                uiTriggerPeak0 = uiValue;
        }
        uiResult = GetButtonState(iButton);
        if (((UInt32)aeToggleFlags & 0x10) && (uiResult & aeToggleFlags))
            SetButtonState(iButton, uiResult ^ aeToggleFlags);
    }
    iButton = cPadControlMap[aeAction][1];
    if (bPadActive && iButton < XInputManager::NUM_BUTTONS)
    {
        if (aeAction == 4 && (UInt32)aeToggleFlags == TF_RELEASED)
        {
            uiResult = GetButtonValue(iButton);
            if ((float)uiResult < (float)uiTriggerPeak1 * 0.7f)
            {
                uiTriggerPeak1 = 0;
                return 1;
            }
            if (uiResult > uiTriggerPeak1)
                uiTriggerPeak1 = uiResult;
        }
        uiResult |= GetButtonState(iButton);
        if (((UInt32)aeToggleFlags & 0x10) && (uiResult & aeToggleFlags))
            SetButtonState(iButton, uiResult ^ aeToggleFlags);
    }
    if (aeAction == 8 && (uiResult & 2) && ClearFlag(0x20))
        return 0;
    return uiResult & aeToggleFlags;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00403B80 XB1.2.1 ? PC1.2 0x00403B90 PC1.1 0x004039B0 PC1.0 0x00403910 XB1.0 ?.
void Controls::SetActionMapping(USERACTIONS aeAction, DEVICE aeDevice, UInt8 acKeyOrButton)
{
    if (aeDevice == DEVICE_KEYBOARD && (acKeyOrButton == 0xB7 || acKeyOrButton == 1))
        return;
    if (aeDevice == DEVICE_KEYBOARD && acKeyOrButton == ConsoleKey())
        return;
    ClearControlButton(aeDevice, acKeyOrButton);
    cControlMap[aeDevice][aeAction] = acKeyOrButton;
#ifdef VIBLIVION
    MenuShortcuts::ClearConflicts(this, aeDevice);
#endif
}

#ifdef XENON
// Reads one chatpad keystroke: 1 for a press, 2 for a release, 0 when nothing is buffered. The tilde press opens the console.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211F230 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SInt32 Controls::GetBufferedKeyStateChange(UInt32* pKey)
{
    XINPUT_KEYSTROKE kKeystroke;
    if (XInputGetKeystroke(0, XINPUT_FLAG_ANYUSER | XINPUT_FLAG_KEYBOARD, &kKeystroke))
        return 0;
    SInt32 iState;
    if (kKeystroke.Flags & XINPUT_KEYSTROKE_KEYDOWN)
    {
        iState = 1;
        if (kKeystroke.VirtualKey == VK_OEM_3)
            bConsoleKey = 1;
    }
    else
        iState = kKeystroke.Flags & XINPUT_KEYSTROKE_KEYUP;
    *pKey = kKeystroke.VirtualKey;
    return iState;
}
#endif

#ifndef XENON  // DirectInput; the Xbox reads pads through XInput
// 1 for a key press, 2 for a release, 0 when nothing is buffered.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00403C90 XB1.2.1 - PC1.2 0x00403CA0 PC1.1 0x004030B0 PC1.0 0x00403010 XB1.0 -.
SInt32 Controls::GetBufferedKeyStateChange(UInt32* pKey)
{
#ifdef VIBLIVION_SDL
    bool bDown;
    if (!port::InputNextKey(*pKey, bDown))
        return 0;
    return bDown ? 1 : 2;
#else
    if (!pKeyboardDevice)
        return 0;
#ifdef VIBLIVION_OBSE
    if (SInt32 iFake = OBSEHooks::InputFakeBufferedKey(pKey))  // MenuTapKey and friends
        return iFake;
#endif
    DIDEVICEOBJECTDATA kData;
    DWORD uiCount = 1;
    if (pKeyboardDevice->GetDeviceData(sizeof(kData), &kData, &uiCount, 0) || !uiCount)
        return 0;
    *pKey = kData.dwOfs;
    return (kData.dwData & 0x80) ? 1 : 2;
#endif
}
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004031E0 XB1.2.1 ? PC1.2 0x004031F0 PC1.1 0x00403240 PC1.0 0x004031A0 XB1.0 ?.
SInt32 Controls::GetMouseButton(SInt32 buttonNumber, SInt32 toggleFlags)
{
    SInt32 returnFlag = 0;
    if (buttonNumber != 8 && buttonNumber != 9)
    {
        if (buttonNumber == 0)
        {
            if (mouseButtonsSwapped)
                buttonNumber = 1;
        }
        else if (buttonNumber == 1)
        {
            if (mouseButtonsSwapped)
                buttonNumber = 0;
        }
        switch (toggleFlags)
        {
        case 0:
            if (mouseState[0].rgbButtons[buttonNumber] & 0x80)
                returnFlag = 1;
            break;
        case 1:
            if (mouseState[1].rgbButtons[buttonNumber] & 0x80)
                break;
            if (mouseState[0].rgbButtons[buttonNumber] & 0x80)
                returnFlag = 1;
            break;
        case 2:
            if (mouseState[0].rgbButtons[buttonNumber] & 0x80)
                break;
            if (mouseState[1].rgbButtons[buttonNumber] & 0x80)
                returnFlag = 1;
            break;
        case 3:
        {
            if ((mouseState[1].rgbButtons[buttonNumber] ^ mouseState[0].rgbButtons[buttonNumber]) & 0x80)
                returnFlag = 1;
            break;
        }
        case 4:
            if (buttonNumber >= 0 && buttonNumber <= 7 && doubleClicked[buttonNumber])
                returnFlag = 1;
            break;
        }
        return returnFlag;
    }
    if (buttonNumber == 8)
    {
        if (mouseState[0].lZ > 0)
            return 1;
    }
    else if (mouseState[0].lZ < 0)
        return 1;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00403490 XB1.2.1 ? PC1.2 0x004034A0 PC1.1 0x004034F0 PC1.0 0x00403450 XB1.0 ?.
SInt32 Controls::GetMappedActionPerformed(DEVICE aeDevice, UInt8 key, TOGGLE_FLAGS aeToggleFlags)
{
#ifdef VIBLIVION
    if (key == 0xFF)
        return 0;
#endif
#ifdef VIBLIVION_SDL
    if (aeDevice == DEVICE_JOYRAW)
    {
        const SInt32 iRaw = GetRawPadIndex();
        if (iRaw < 0)
            return 0;
        UInt8 ucRawKey = (UInt8)key;
        if (ucRawKey < 0x20)
            return GetJoystickButton(iRaw, ucRawKey, aeToggleFlags);
        return GetJoystickHat(iRaw, 0) == ucRawKey;
    }
#endif
    switch (aeDevice)
    {
    case DEVICE_KEYBOARD:
        return GetKeyboardButton((UInt8)key, aeToggleFlags);
    case DEVICE_MOUSE:
        return GetMouseButton((UInt8)key, aeToggleFlags);
    case DEVICE_NONE:
        return 0;
    }
#ifdef VIBLIVION_SDL
    const SInt32 iJoystick = aeDevice == DEVICE_JOYSTICK ? GetControllerPadIndex() : aeDevice - 2;
#else
    SInt32 iJoystick = aeDevice - 2;
#endif
    if (iJoystick < 0 || iJoystick >= joystickCount)
        return 0;
    UInt8 ucKey = (UInt8)key;
    if (ucKey < 0x20)
        return GetJoystickButton(iJoystick, ucKey, aeToggleFlags);
    return GetJoystickHat(iJoystick, 0) == ucKey;
}

#ifdef VIBLIVION_SDL
// The raw column drives the first pad SDL has not recognized as a Game Controller; -1 when there is none.
SInt32 Controls::GetRawPadIndex()
{
    for (SInt32 i = 0; i < joystickCount; ++i)
        if (!port::InputPadIsController(i))
            return i;
    return -1;
}

// The controller-column rows read the first recognized game controller only: a raw stick binds in
// its own column, so the two rows never fire for the same pad.
SInt32 Controls::GetControllerPadIndex()
{
    for (SInt32 i = 0; i < joystickCount; ++i)
        if (port::InputPadIsController(i))
            return i;
    return -1;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004032D0 XB1.2.1 ? PC1.2 0x004032E0 PC1.1 0x00403350 PC1.0 0x004032B0 XB1.0 ?.
SInt32 Controls::GetKeyboardButton(SInt32 buttonNumber, SInt32 toggleFlags)
{
    SInt32 returnFlag = 0;
    switch (toggleFlags)
    {
    case 0:
        if (keyboardState[0][buttonNumber] & 0x80)
            returnFlag = 1;
        break;
    case 1:
        if (!(keyboardState[1][buttonNumber] & 0x80) && (keyboardState[0][buttonNumber] & 0x80))
            returnFlag = 1;
        break;
    case 2:
        if (!(keyboardState[0][buttonNumber] & 0x80) && (keyboardState[1][buttonNumber] & 0x80))
            returnFlag = 1;
        break;
    case 3:
    {
        char cDiff = keyboardState[1][buttonNumber] ^ keyboardState[0][buttonNumber];
        if (cDiff & 0x80)
            returnFlag = 1;
        break;
    }
    }
    return returnFlag;
}

#if !defined(XENON) && !defined(VIBLIVION_SDL)  // DirectInput; the Xbox reads pads through XInput
// Name src: inferred.
// FUNCTION PC1.2.1 0x004035D0 XB1.2.1 - PC1.2 0x004035E0 PC1.1 0x00403620 PC1.0 0x00403580 XB1.0 -.
BOOL __stdcall EnumJoystickObjectsCallback(LPCDIDEVICEOBJECTINSTANCEA apObject, LPVOID apFlags)
{
    UInt32* puiFlags = (UInt32*)apFlags;
    if (!memcmp(&apObject->guidType, &GUID_XAxis, sizeof(GUID)))
        puiFlags[0] |= 1;
    if (!memcmp(&apObject->guidType, &GUID_YAxis, sizeof(GUID)))
        puiFlags[0] |= 2;
    if (!memcmp(&apObject->guidType, &GUID_ZAxis, sizeof(GUID)))
        puiFlags[0] |= 4;
    if (!memcmp(&apObject->guidType, &GUID_RxAxis, sizeof(GUID)))
        puiFlags[0] |= 8;
    if (!memcmp(&apObject->guidType, &GUID_RyAxis, sizeof(GUID)))
        puiFlags[0] |= 0x10;
    if (!memcmp(&apObject->guidType, &GUID_RzAxis, sizeof(GUID)))
        puiFlags[0] |= 0x20;
    if ((UInt8)apObject->dwType & 0xC)
        puiFlags[1] |= 1 << (apObject->dwType >> 8);
    return 1;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00403C30 XB1.2.1 ? PC1.2 0x00403C40 PC1.1 0x00402EB0 PC1.0 0x00402E10 XB1.0 ?.
void Controls::UpdateDoubleClicks()
{
    SInt32 i = 0;
    UInt32* pLastClick = lastClickedTime;
    for (; i <= 7; ++i, ++pLastClick)
    {
        if ((mouseState[0].rgbButtons[i] & 0x80) && !(mouseState[1].rgbButtons[i] & 0x80))
        {
            UInt32 uiNow = appTimer.GetTime();
            if (uiNow - *pLastClick <= doubleClickTime)
            {
                doubleClicked[i] = true;
                *pLastClick = 0;
            }
            else
                *pLastClick = uiNow;
        }
    }
}

// Character typed by a scancode, or -1.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00403CF0 XB1.2.1 ? PC1.2 0x00403D00 PC1.1 0x00403110 PC1.0 0x00403070 XB1.0 ?.
SInt32 Controls::TranslateKeystroke(SInt32 keystrokeValue, SInt32 shiftToggle)
{
    if (keystrokeValue >= 0 && keystrokeValue <= 0xFF)
    {
        UInt8 c;
        switch (Controls::iLanguage.uValue.u)
        {
        case 3:
            if (shiftToggle)
                c = g_aucKeyMapSpanishShift[keystrokeValue];
            else
                c = g_aucKeyMapSpanish[keystrokeValue];
            break;
        case 4:
            if (shiftToggle)
                c = g_aucKeyMapItalianShift[keystrokeValue];
            else
                c = g_aucKeyMapItalian[keystrokeValue];
            break;
        case 2:
            if (shiftToggle)
                c = g_aucKeyMapFrenchShift[keystrokeValue];
            else
                c = g_aucKeyMapFrench[keystrokeValue];
            break;
        case 1:
            if (shiftToggle)
                c = g_aucKeyMapGermanShift[keystrokeValue];
            else
                c = g_aucKeyMapGerman[keystrokeValue];
            break;
        default:
            if (shiftToggle)
                c = g_aucKeyMapEnglishShift[keystrokeValue];
            else
                c = g_aucKeyMapEnglish[keystrokeValue];
            break;
        }
        return c;
    }
    return -1;
}

#ifndef XENON  // DirectInput; the Xbox reads pads through XInput
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00404010 XB1.2.1 - PC1.2 0x00404020 PC1.1 0x00403D10 PC1.0 0x00403C60 XB1.0 -.
void Controls::EnableJoysticks(bool abEnable)
{
#ifdef VIBLIVION_SDL
    if (abEnable)
    {
        controlFlags |= 1;
        port::PadCaps akCaps[8];
        joystickCount = port::InputOpenPads(akCaps, 8);
        for (SInt32 i = 0; i < joystickCount; ++i)
        {
            memset(&joystickCaps[i], 0, sizeof(DIDEVCAPS));
            joystickCaps[i].dwSize = sizeof(DIDEVCAPS);
            joystickCaps[i].dwAxes = akCaps[i].uiAxes;
            joystickCaps[i].dwButtons = akCaps[i].uiButtons;
            joystickCaps[i].dwPOVs = akCaps[i].uiPOVs;
            joystickFlags[i][0] = akCaps[i].uiAxisFlags;
            joystickFlags[i][1] = akCaps[i].uiButtonFlags;
            SetJoystickDeadzone(i, 0.1f);
        }
        if (joystickCount == 0)
            controlFlags &= ~1;
        return;
    }
    port::InputClosePads();
    controlFlags &= ~1;
    joystickCount = 0;
    memset(joystickState, 0, sizeof(joystickState));
#else
    if (abEnable)
    {
        IDirectInput8A* pInput = pDirectInput;
        controlFlags |= 1;
        pInput->EnumDevices(DI8DEVCLASS_ALL, InitializeJoystickProperties, this, DIEDFL_ATTACHEDONLY);
        if (joystickCount == 0)
            controlFlags &= ~1;
        return;
    }
    for (SInt32 i = 0; i < joystickCount; ++i)
    {
        pJoystickDevices[i]->Unacquire();
        pJoystickDevices[i]->Release();
    }
    controlFlags &= ~1;
    joystickCount = 0;
    memset(joystickState, 0, sizeof(joystickState));
#endif
}
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00403F50 XB1.2.1 ? PC1.2 0x00403F60 PC1.1 0x004038F0 PC1.0 0x00403850 XB1.0 ?.
bool Controls::SetControl(USERACTIONS aeAction, DEVICE aeDevice, UInt8 ucControlValue)
{
    // Escape, the console key and the hotkeys stay bound on the keyboard.
#ifdef VIBLIVION
    if (aeDevice == DEVICE_KEYBOARD && ReservedControlKey(ucControlValue))
#else
    if (aeDevice == DEVICE_KEYBOARD && (ucControlValue == 1 || ucControlValue == 0x29 || ucControlValue == 0xB7 || ucControlValue == 2 || ucControlValue == 3 || ucControlValue == 4
        || ucControlValue == 5 || ucControlValue == 6 || ucControlValue == 7 || ucControlValue == 8 || ucControlValue == 9 || ucControlValue == 0x3B
        || ucControlValue == 0x3C || ucControlValue == 0x3D || ucControlValue == 0x3E))
#endif
        return false;
    for (SInt32 eAction = 0; eAction < 0x1D; eAction++)
    {
        if (cControlMap[aeDevice][eAction] == ucControlValue)
        {
            cControlMap[aeDevice][eAction] = cControlMap[aeDevice][aeAction];
            break;
        }
    }
    cControlMap[aeDevice][aeAction] = ucControlValue;
#ifdef VIBLIVION
    MenuShortcuts::ClearConflicts(this, aeDevice);
#endif
    return true;
}

#if !defined(XENON) && !defined(VIBLIVION_SDL)  // DirectInput; the Xbox reads pads through XInput
// DirectInput EnumDevices callback: opens each joystick or gamepad, up to eight.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00403DD0 XB1.2.1 - PC1.2 0x00403DE0 PC1.1 0x00403B80 PC1.0 0x00403AD0 XB1.0 -.
BOOL __stdcall InitializeJoystickProperties(LPCDIDEVICEINSTANCEA apInstance, LPVOID apControls)
{
    Controls* apInput = (Controls*)apControls;
    UInt8 ucType = (UInt8)apInstance->dwDevType;
    if (ucType != DI8DEVTYPE_JOYSTICK && ucType != DI8DEVTYPE_GAMEPAD)
        return DIENUM_CONTINUE;
    memcpy(&apInput->joystickInfo[apInput->GetJoystickCount()], apInstance, sizeof(DIDEVICEINSTANCEA));
    IDirectInputDevice8A* pCreated;
    apInput->pDirectInput->CreateDevice(apInstance->guidInstance, &pCreated, 0);
    IDirectInputDevice8A* pDevice = pCreated;
    pDevice->SetCooperativeLevel(GetActiveWindow(), DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
    pDevice->SetDataFormat(&c_dfDIJoystick);
    memset(&apInput->joystickCaps[apInput->GetJoystickCount()], 0, sizeof(DIDEVCAPS));
    apInput->joystickCaps[apInput->GetJoystickCount()].dwSize = sizeof(DIDEVCAPS);
    pDevice->GetCapabilities((LPDIDEVCAPS)&apInput->joystickCaps[apInput->GetJoystickCount()]);
    apInput->joystickFlags[apInput->GetJoystickCount()][0] = 0;
    apInput->joystickFlags[apInput->GetJoystickCount()][1] = 0;
    pDevice->EnumObjects(EnumJoystickObjectsCallback, apInput->joystickFlags[apInput->GetJoystickCount()], 0);
    apInput->pJoystickDevices[apInput->GetJoystickCount()] = pDevice;
    IDirectInputDevice8A* pJoystick = apInput->pJoystickDevices[apInput->GetJoystickCount()];
    DIPROPRANGE kRange;
    kRange.diph.dwSize = sizeof(kRange);
    kRange.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    kRange.diph.dwHow = DIPH_DEVICE;
    kRange.diph.dwObj = 0;
    kRange.lMin = -100;
    kRange.lMax = 100;
    pJoystick->SetProperty(DIPROP_RANGE, &kRange.diph);
    apInput->SetJoystickDeadzone(apInput->GetJoystickCount(), 0.1f);
    return ++apInput->joystickCount != 8;
}
#endif

class NiAVObject;

// GLOBAL PC1.2.1 0x00B02E0C XB1.2.1 0x82A6FCB4 PC1.2 0x00B02E0C PC1.1 0x00AEAB80 PC1.0 0x00AD5270 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugText;

// Main::OnIdle: one frame of the main loop. It updates the timer, the input, the IO queue, the
// LOD fade ranges, the menus and their background, the faders, time and animations, the audio, the actors, the
// player's cell, the trees and the world, then draws the frame.
extern SettingT<INISettingCollection> fLODFadeOutItemMultComplex;
extern SettingT<INISettingCollection> fLODFadeOutActorMultComplex;
extern SettingT<INISettingCollection> fLODFadeOutObjectMultCity;
extern SettingT<INISettingCollection> fLODFadeOutItemMultCity;
extern SettingT<INISettingCollection> fLODFadeOutActorMultCity;
extern SettingT<INISettingCollection> fLODFadeOutObjectMultInterior;
extern SettingT<INISettingCollection> fLODFadeOutItemMultInterior;
extern SettingT<INISettingCollection> fLODFadeOutActorMultInterior;
extern SettingT<INISettingCollection> fAnimationMult;
extern SettingT<GameSettingCollection> fFadeToBlackFadeSeconds;

extern SettingT<INISettingCollection> fLODFadeOutObjectMultComplex;

extern SettingT<INISettingCollection> sTestFile1;

void (SendInitFlowMessage)(const char* format, ...);
void (Error)(const char* format, ...);

class NiRefObject;
class NiAVObject;

extern bool g_bPendingFirstFrame;
// GLOBAL PC1.2.1 0x00B02D38 XB1.2.1 ? PC1.2 0x00B02D38 PC1.1 0x00AEAC00 PC1.0 0x00AD52F0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bEnableBoundingVolumeOcclusion;
// GLOBAL PC1.2.1 0x00B02D30 XB1.2.1 ? PC1.2 0x00B02D30 PC1.1 0x00AEAB88 PC1.0 0x00AD5278 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDisplayBoundingVolumes;

extern NiPointer<NiRefObject> g_spPendingCapture;

// Provisional helpers; bodies live elsewhere in the executable.

// GLOBAL PC1.2.1 0x00B02D48 XB1.2.1 ? PC1.2 0x00B02D48 PC1.1 0x00AEAC6C PC1.0 0x00AD535C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iCameraPathFPS;
// GLOBAL PC1.2.1 0x00B02D50 XB1.2.1 ? PC1.2 0x00B02D50 PC1.1 0x00AEAC24 PC1.0 0x00AD5314 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> sCameraPathDir;
// GLOBAL PC1.2.1 0x00B02D58 XB1.2.1 ? PC1.2 0x00B02D58 PC1.1 0x00AEAC60 PC1.0 0x00AD5350 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iCameraPathTake;

extern SettingT<INISettingCollection> uGridsToLoad;

extern NiNode* g_pkLODTreeParent;

extern UInt32 g_uiShadowSceneFlags;
extern SettingT<INISettingCollection> fAnimationMult;

class MessageHandler;

// GLOBAL PC1.2.1 0x00B39A60 XB1.2.1 ? PC1.2 0x00B39A60 PC1.1 0x00AF8960 PC1.0 0x00ADFAD8 XB1.0 ?. Name src: inferred
extern Setting* g_apTargetTypeNames[20];

// WinMain: the game's entry point. It sets up the save and INI paths, the memory pools, the window and the
// game systems, runs the message and frame loop, and shuts the game down.
extern SettingT<INISettingCollection> sStartingWorld;
extern SettingT<INISettingCollection> sStartingCellX;
extern SettingT<INISettingCollection> sStartingCellY;
extern SettingT<INISettingCollection> bUseHardDriveCache;
extern SettingT<INISettingCollection> bDisplayLODLandINI;
extern SettingT<INISettingCollection> fLocalTreeMipMapLODBiasINI;
extern SettingT<INISettingCollection> fLODTreeMipMapLODBiasINI;
extern SettingT<INISettingCollection> sCopyProtectionTitle;
extern SettingT<INISettingCollection> sCopyProtectionMessage;
extern SettingT<INISettingCollection> sCopyProtectionTitle2;
extern SettingT<INISettingCollection> sCopyProtectionMessage2;
extern SettingT<INISettingCollection> uGridsToLoad;

// GLOBAL PC1.2.1 0x00B33394 XB1.2.1 ? PC1.2 0x00B33394 PC1.1 0x00AEAA80 PC1.0 0x00AD5170 XB1.0 ?. Name src: inferred
extern char g_cCDDrive;
// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);

// GLOBAL PC1.2.1 0x00B02BB8 XB1.2.1 ? PC1.2 0x00B02BB8 PC1.1 0x00AC4A58 PC1.0 0x00ADFA60 XB1.0 ?. Name src: OR PDB
const char* userActionKeys[0x1D] = { "Forward", "Back", "SlideLeft", "SlideRight", "Use", "Activate", "Block", "Cast", "Ready Item", "Crouch/Sneak", "Run", "Always Run", "Auto Move", "Jump", "Toggle POV", "Menu Mode", "Rest", "Quick Menu", "Quick1", "Quick2", "Quick3", "Quick4", "Quick5", "Quick6", "Quick7", "Quick8", "QuickSave", "QuickLoad", "Grab" };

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

extern void (Error)(const char* format, ...);

class NiAVObject;
class TESObjectREFR;


void (Error)(const char* format, ...);

// Builds a box of the given extents in a colour.

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004031D0 XB1.2.1 ? PC1.2 0x004031E0 PC1.1 0x00403230 PC1.0 0x00403190 XB1.0 ?.
SInt32 Controls::GetMouseButtonCount()
{
    return mouseCaps.dwButtons;
}

#ifndef XENON  // DirectInput; the Xbox reads pads through XInput
// Flushes the buffered input of the device.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00403160 XB1.2.1 - PC1.2 0x00403170 PC1.1 0x00403080 PC1.0 0x00402FE0 XB1.0 -.
void Controls::ClearKeystrokes()
{
#ifdef VIBLIVION_SDL
    port::InputClearKeys();
#else
    if (pKeyboardDevice)
    {
        DWORD uiCount = INFINITE;
        this->pKeyboardDevice->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), 0, &uiCount, 0);
    }
#endif
}
#endif

// Unpacks a value from GetControlValue into the keyboard, mouse and joystick bindings.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void Controls::LoadControl(USERACTIONS action, UInt32 controlValue)
{
    cControlMap[0][action] = controlValue >> 16;
    cControlMap[1][action] = controlValue >> 8;
    cControlMap[2][action] = controlValue;
#ifdef VIBLIVION_SDL
    // The raw column packs offset by one, so a zero top byte means unbound and stays the
    // pre-split legacy value; a raw button byte B is written as B+1.
    const UInt8 ucPackedRaw = (UInt8)(controlValue >> 24);
    cControlMap[DEVICE_JOYRAW][action] = ucPackedRaw ? ucPackedRaw - 1 : 0xFF;
#endif
}

// Keyboard, mouse and joystick bindings of a control packed into one value.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline SInt32 Controls::GetControlValue(USERACTIONS action)
{
#ifdef VIBLIVION_SDL
    const UInt8 ucRaw = GetControl(action, DEVICE_JOYRAW);
    return (SInt32)(((UInt32)(ucRaw == 0xFF ? 0 : ucRaw + 1) << 24) | ((UInt32)GetControl(action, DEVICE_KEYBOARD) << 16)
        | ((UInt32)GetControl(action, DEVICE_MOUSE) << 8) | (UInt32)GetControl(action, DEVICE_JOYSTICK));
#else
    return (GetControl(action, DEVICE_KEYBOARD) << 16) | (GetControl(action, DEVICE_MOUSE) << 8) | GetControl(action, DEVICE_JOYSTICK);
#endif
}

#ifndef XENON  // DirectInput; the Xbox reads pads through XInput
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00404540 XB1.2.1 - PC1.2 0x00404550 PC1.1 0x00404150 PC1.0 0x004040A0 XB1.0 -.
void Controls::LoadControls()
{
    char piniPath[0x104];
    char message[0x40];
    char* pstop;
    strcpy(piniPath, BSUtilities::pPersonalPath);
    strcat(piniPath, pAppININame);
    INISettingCollection* pCollection = &SettingT<INISettingCollection>::stCollection;
    strcpy(pCollection->pSettingFile, piniPath);
    if (pCollection->Open(false))
    {
        pCollection->ReadSetting(Controls::fControlVersion);
        if (Controls::fControlVersion.uValue.f == CONTROLS_INI_VERSION)
        {
            for (SInt32 control = 0; control < 0x1D; ++control)
            {
#if OBLIVION_VERSION < OBLIVION_1_1_425
                if (GetPrivateProfileString("Controls", psUserActions[control] ? *psUserActions[control] : 0, 0, message, 0x40, piniPath))
#else
                if (GetPrivateProfileString("Controls", userActionKeys[control], 0, message, 0x40, piniPath))
#endif
                {
                    LoadControl((USERACTIONS)control, strtol(message, &pstop, 16));
                }
            }
#ifdef VIBLIVION
            MenuShortcuts::ClearConflicts(this, DEVICE_KEYBOARD);
            MenuShortcuts::ClearConflicts(this, DEVICE_MOUSE);
            for (int i = 0; i < MenuShortcuts::Count; ++i)
            {
                if (!GetPrivateProfileString("Controls", MenuShortcuts::actions[i].iniKey, 0, message, sizeof(message), piniPath))
                    continue;
                UInt32 value = strtoul(message, &pstop, 16);
#ifdef VIBLIVION_SDL
                // Same layout as the action rows: the raw button rides the top byte, offset by one;
                // files written before the split carry 00 there and leave the raw slot unbound.
                if (pstop != message && !*pstop)
                {
                    for (int d = 0; d < DEVICE_COUNT; ++d)
                        MenuShortcuts::Set(this, (MenuShortcuts::Action)i, (DEVICE)d, (UInt8)(value >> (16 - d * 8)));
                    if (value > 0xFFFFFF)
                        MenuShortcuts::Set(this, (MenuShortcuts::Action)i, DEVICE_JOYRAW, (UInt8)((UInt8)(value >> 24) - 1));
                }
#else
                if (pstop != message && !*pstop && value <= 0xFFFFFF)
                    for (int d = 0; d < DEVICE_COUNT; ++d)
                        MenuShortcuts::Set(this, (MenuShortcuts::Action)i, (DEVICE)d, (UInt8)(value >> (16 - d * 8)));
#endif
            }
#endif
        }
        pCollection->Close();
    }
#ifdef VIBLIVION_SDL
    BindUnboundXboxJoystick();
#endif
}
#endif

#ifdef VIBLIVION_SDL
// The Xbox 360 game's pad layout (its default cPadControlMap) on this joystick's buttons (Port/SDL/InputSDL.cpp):
// Pad: A activate, B menus, X ready, Y jump, triggers attack/block, bumpers cast/grab. Switch as Skyrim's port: A and B
// by label, X and Y by position (Y ready, X jump).
void Controls::SetXboxJoystickDefaults()
{
    enum { A, B, X, Y, LB, RB, BACK, START, LS, RS, LT, RT };
    for (SInt32 i = 0; i < 0x1D; ++i)
        cControlMap[2][i] = 0xFF;
    cControlMap[2][UACTN_USE] = RT;
    cControlMap[2][UACTN_ACTIVATE] = A;
    cControlMap[2][UACTN_BLOCK] = LT;
    cControlMap[2][UACTN_CAST] = RB;
#ifdef __SWITCH__
    cControlMap[2][UACTN_RDYITEM] = Y;
    cControlMap[2][UACTN_JUMP] = X;
#else
    cControlMap[2][UACTN_RDYITEM] = X;
    cControlMap[2][UACTN_JUMP] = Y;
#endif
    cControlMap[2][UACTN_MENUMODE] = B;
    cControlMap[2][UACTN_CROUCH] = LS;
    cControlMap[2][UACTN_TOGGLEPOV] = RS;
    cControlMap[2][UACTN_RESTMENU] = BACK;
    cControlMap[2][UACTN_GRAB] = LB;
    for (SInt32 i = 0; i < 8; ++i)
        cControlMap[2][UACTN_QUICK1 + i] = (UInt8)(HAT_UP + i);
}

extern SettingT<INISettingCollection> fJoystickLookUDMult;
extern SettingT<INISettingCollection> fJoystickLookLRMult;
extern SettingT<INISettingCollection> fJoystickMoveFBMult;
extern SettingT<INISettingCollection> fJoystickMoveLRMult;
extern SettingT<INISettingCollection> fJoystickLookSensitivity;
extern SettingT<INISettingCollection> bSwapJoystickLookAxes;

// An Xbox-layout pad with nothing bound (the shipped INI binds no joystick buttons) gets the 360 layout.
#ifdef __SWITCH__
// The pad layout an ini was bound with; an older one is replaced by SetXboxJoystickDefaults.
SettingT<INISettingCollection> iSwitchPadLayout("iSwitchPadLayout:Controls", 0);
#endif

void Controls::BindUnboundXboxJoystick()
{
    if (!(controlFlags & 1))
        return;
    // Shipped look multipliers turn a full stick into under one mouse count, which truncates to no turning.
    // Raw joysticks get the same floor: they never reach the controller-only defaults below.
    if (fJoystickLookLRMult.uValue.f < 0.05f)
        fJoystickLookLRMult.uValue.f = 0.25f;
    if (fJoystickLookUDMult.uValue.f < 0.05f)
        fJoystickLookUDMult.uValue.f = 0.15f;
    // Capped under 98: a full stick presses Run, which walks under Always Run.
    if (fJoystickMoveFBMult.uValue.f >= 0.98f)
        fJoystickMoveFBMult.uValue.f = 0.97f;
    if (fJoystickMoveLRMult.uValue.f >= 0.98f)
        fJoystickMoveLRMult.uValue.f = 0.97f;
    // Inis from before the split keep a raw pad's binds in the controller row, which main read from
    // joystick 0: a raw pad with no controller attached takes them over instead of the fresh layout.
    if (GetControllerPadIndex() < 0 && GetRawPadIndex() >= 0)
    {
        SInt32 i = 0;
        while (i < 0x1D && cControlMap[DEVICE_JOYRAW][i] == 0xFF)
            ++i;
        if (i == 0x1D)
            memcpy(cControlMap[DEVICE_JOYRAW], cControlMap[DEVICE_JOYSTICK], 0x1D);
    }
    SetRawJoystickDefaults();   // a raw pad with nothing bound gets its own column filled
    if (GetControllerPadIndex() < 0)   // the controller may sit behind a raw pad at index 0
        return;
#ifdef __SWITCH__
    if (iSwitchPadLayout.uValue.i < 3)   // 3: Skyrim's Switch layout (1: B jump, X menus; 2: X ready, Y jump)
    {
        iSwitchPadLayout.uValue.i = 3;
        SetXboxJoystickDefaults();
    }
#endif
    for (SInt32 i = 0; i < 0x1D; ++i)
    {
        if (cControlMap[2][i] != 0xFF)
            return;
    }
    SetXboxJoystickDefaults();
}

// Generic pads number their buttons in the Xbox order far more often than not, so the raw column
// starts from the same layout. Buttons and hats the pad does not report stay unbound, and a row
// that was ever bound (an ini written by this build) keeps exactly what it saved.
void Controls::SetRawJoystickDefaults()
{
    SInt32 iRaw = GetRawPadIndex();
    if (iRaw < 0)
        return;
    for (SInt32 i = 0; i < 0x1D; ++i)
    {
        if (cControlMap[DEVICE_JOYRAW][i] != 0xFF)
            return;
    }
    // Generic DirectInput order (what an unnamed pad reports): A, B, X, Y, LB, RB, LT, RT, Back,
    // Start, L3, R3. The recognised-controller table below uses SDL's Xbox numbering instead.
    enum { A, B, X, Y, LB, RB, LT, RT, BACK, START, LS, RS };
    struct { SInt32 eAction; UInt8 ucButton; } kaMap[] =
    {
        { UACTN_ACTIVATE, A }, { UACTN_MENUMODE, B }, { UACTN_RDYITEM, X }, { UACTN_JUMP, Y },
        { UACTN_GRAB, LB }, { UACTN_CAST, RB }, { UACTN_BLOCK, LT }, { UACTN_USE, RT },
        { UACTN_RESTMENU, BACK }, { UACTN_CROUCH, LS }, { UACTN_TOGGLEPOV, RS },
    };   // Start stays unbound: it opens the exit menu hardwired
    const SInt32 iButtons = GetButtonCount(iRaw);
    for (UInt32 i = 0; i < sizeof(kaMap) / sizeof(kaMap[0]); ++i)
    {
        if (kaMap[i].ucButton < iButtons)
            cControlMap[DEVICE_JOYRAW][kaMap[i].eAction] = kaMap[i].ucButton;
    }
    if (GetHatCount(iRaw) > 0)
    {
        for (SInt32 i = 0; i < 8; ++i)
            cControlMap[DEVICE_JOYRAW][UACTN_QUICK1 + i] = (UInt8)(HAT_UP + i);
    }
}
#endif

#ifndef XENON  // DirectInput; the Xbox reads pads through XInput
// Writes the control bindings to the INI file.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00404400 XB1.2.1 - PC1.2 0x00404410 PC1.1 0x00404020 PC1.0 0x00403F70 XB1.0 -.
void Controls::SaveControls()
{
    char piniPath[0x104];
    char message[0x40];
    strcpy(piniPath, BSUtilities::pPersonalPath);
    strcat(piniPath, pAppININame);
    INISettingCollection* pCollection = &SettingT<INISettingCollection>::stCollection;
    strcpy(pCollection->pSettingFile, piniPath);
    if (pCollection->Open(true))
    {
        Controls::fControlVersion.uValue.f = CONTROLS_INI_VERSION;
        pCollection->WriteSetting(Controls::fControlVersion);
#ifdef VIBLIVION_SDL
        pCollection->WriteSetting(fJoystickLookSensitivity);   // the Controls menu's stick look slider
        pCollection->WriteSetting(bSwapJoystickLookAxes);      // and the menu's raw-joystick look-axis swap
#endif
        for (SInt32 i = 0; i < 0x1D; ++i)
        {
#ifdef VIBLIVION_SDL
            sprintf(message, "%08X", (UInt32)GetControlValue((USERACTIONS)i));   // top byte: the raw column
#else
            sprintf(message, "%08X", GetControlValue((USERACTIONS)i));
#endif
#if OBLIVION_VERSION < OBLIVION_1_1_425
            WritePrivateProfileString("Controls", psUserActions[i] ? *psUserActions[i] : 0, message, piniPath);
#else
            WritePrivateProfileString("Controls", userActionKeys[i], message, piniPath);
#endif
        }
#ifdef VIBLIVION
        for (int i = 0; i < MenuShortcuts::Count; ++i)
        {
            const UInt8* buttons = MenuShortcuts::actions[i].buttons;
#ifdef VIBLIVION_SDL
            const UInt8 ucRaw = buttons[DEVICE_JOYRAW];
            sprintf(message, "%08X", ((UInt32)(ucRaw == 0xFF ? 0 : ucRaw + 1) << 24) | (buttons[0] << 16) | (buttons[1] << 8) | buttons[2]);
#else
            sprintf(message, "%08X", (buttons[0] << 16) | (buttons[1] << 8) | buttons[2]);
#endif
            WritePrivateProfileString("Controls", MenuShortcuts::actions[i].iniKey, message, piniPath);
        }
#endif
        pCollection->Close();
    }
}
#endif

#ifdef XENON
// The Xbox reads pads through the XInputManager base; the instance handle is unused.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211F0D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
Controls::Controls(HINSTANCE hInstance)
{
    Init();
    settingAControl = true;
    bLeftStickMovement = true;
    uiActivePad = 0;
    fSensitivity = 0.65f;
    bSneakLatched = false;
    bPadActive = false;
    bConsoleKey = 0;
    for (SInt32 i = 0; i < 4; i++)
    {
        akStick[i] = NiPoint2::ZERO;
        afStickScale[i] = 1.0f;
    }
    if (fSensitivity < 0.0f)
        fSensitivity = 0.0f;
    if (fSensitivity > 100.0f)
        fSensitivity = 100.0f;
    usFlags = 0;
}
#endif

#ifndef XENON  // DirectInput; the Xbox reads pads through XInput
// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00404150 XB1.2.1 - PC1.2 0x00404160 PC1.1 0x00403DB0 PC1.0 0x00403D00 XB1.0 -.
Controls::Controls(HINSTANCE hInstance)
{
#ifdef VIBLIVION_SDL
    // No DirectInput devices: the device pointers stay null and controlFlags says what exists.
    joystickCount = 0;
    controlFlags = 0;
    pDirectInput = 0;
    memset(pJoystickDevices, 0, sizeof(pJoystickDevices));
    pKeyboardDevice = 0;
    pMouseDevice = 0;
    if (Controls::bBackgroundMouse.uValue.b == 1)
        controlFlags |= 8;
    port::InputInit(!(controlFlags & 8));
    if (Controls::bUseJoystick.uValue.b == 1)
        EnableJoysticks(true);
    controlFlags |= 4 | 2;
    mouseButtonsSwapped = FALSE;   // SDL reports buttons after the system swap
    doubleClickTime = port::InputDoubleClickMs();
    for (SInt32 i = 0; i < 8; i++)
        lastClickedTime[i] = 0;
    memset(&mouseCaps, 0, sizeof(DIDEVCAPS));
    mouseCaps.dwSize = sizeof(DIDEVCAPS);
    mouseCaps.dwAxes = 3;
    mouseCaps.dwButtons = 5;
#else
    joystickCount = 0;
    controlFlags = 0;
    DirectInput8Create(hInstance, DIRECTINPUT_VERSION, IID_IDirectInput8A, (void**)&pDirectInput, 0);
    if (Controls::bUseJoystick.uValue.b == 1)
        EnableJoysticks(true);
    pKeyboardDevice = 0;
    IDirectInputDevice8A* pCreated;
    if (pDirectInput->CreateDevice(GUID_SysKeyboard, &pCreated, 0) == DI_OK)
    {
        controlFlags |= 4;
        pKeyboardDevice = pCreated;
        if (Controls::bBackgroundKeyboard.uValue.b == 1)
            pKeyboardDevice->SetCooperativeLevel(GetActiveWindow(), DISCL_NONEXCLUSIVE | DISCL_FOREGROUND | DISCL_NOWINKEY);
        else
            pKeyboardDevice->SetCooperativeLevel(GetActiveWindow(), DISCL_EXCLUSIVE | DISCL_FOREGROUND | DISCL_NOWINKEY);
        pKeyboardDevice->SetDataFormat(&c_dfDIKeyboard);
        DIPROPDWORD kBuffer;
        kBuffer.diph.dwSize = sizeof(kBuffer);
        kBuffer.diph.dwHeaderSize = sizeof(DIPROPHEADER);
        kBuffer.diph.dwHow = DIPH_DEVICE;
        kBuffer.diph.dwObj = 0;
        kBuffer.dwData = 0x20;
        pKeyboardDevice->SetProperty(DIPROP_BUFFERSIZE, &kBuffer.diph);
    }
    pMouseDevice = 0;
    BOOL bSwapped = SwapMouseButton(FALSE);
    mouseButtonsSwapped = bSwapped;
    SwapMouseButton(bSwapped);
    doubleClickTime = GetDoubleClickTime();
    for (SInt32 i = 0; i < 8; i++)
        lastClickedTime[i] = 0;
    DIDEVCAPS* pMouseCaps = &mouseCaps;
    memset(pMouseCaps, 0, sizeof(DIDEVCAPS));
    pMouseCaps->dwSize = sizeof(DIDEVCAPS);
    if (Controls::bBackgroundMouse.uValue.b == 1)
        controlFlags |= 8;
    if (pDirectInput->CreateDevice(GUID_SysMouse, &pCreated, 0) == DI_OK)
    {
        controlFlags |= 2;
        pMouseDevice = pCreated;
        pCreated->GetCapabilities((LPDIDEVCAPS)pMouseCaps);
        if (controlFlags & 8)
            pMouseDevice->SetCooperativeLevel(GetActiveWindow(), DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
        else
            pMouseDevice->SetCooperativeLevel(GetActiveWindow(), DISCL_EXCLUSIVE | DISCL_FOREGROUND);
        pMouseDevice->SetDataFormat(&c_dfDIMouse2);
    }
#endif
    memset(joystickState, 0, sizeof(joystickState));
    memset(keyboardState, 0, sizeof(keyboardState));
    memset(mouseState, 0, sizeof(mouseState));
    settingAControl = false;
    updated = false;
    ResetControlMap(3);
#ifdef VIBLIVION_OBSE
    OBSEHooks::InputInit(keyboardState, (_DIMOUSESTATE2*)mouseState, cControlMap, mouseButtonsSwapped != 0);   // same layout
#endif
#ifdef VIBLIVION_SDL  // as the XENON constructor; the pads drive the menus once used
    bLeftStickMovement = true;
    uiActivePad = 0;
    fSensitivity = 0.65f;
    fAnalogSpeed = 1.0f;
    bSneakLatched = false;
    bPadActive = false;
    bPadConnected = false;
    bConsoleKey = 0;
    for (SInt32 i = 0; i < 4; i++)
    {
        akStick[i] = NiPoint2::ZERO;
        afStickScale[i] = 1.0f;
    }
    usFlags = 0;
    uiLastPollTime = 0;
#endif
}
#endif

// Current tick count.
#include "TESShared/BSTimer.h"
#include "Oblivion/Misc/Main.h"
#include "BSShared/BSUtilities.h"
#include "TESShared/TESTerrainLODManager.h"

// Folder of the game's INI files.
// The INI settings. Declared as raw storage: INISettingCollection is abstract in our headers.
// Version of the INI file's control section.

#if !defined(XENON) && !defined(VIBLIVION_SDL)  // DirectInput; the Xbox reads pads through XInput
static const GUID kGUID_Key = {0x55728220, 0xD33C, 0x11CF, {0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};
static const GUID kGUID_XAxis = {0xA36D02E0, 0xC9F3, 0x11CF, {0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};
static const GUID kGUID_YAxis = {0xA36D02E1, 0xC9F3, 0x11CF, {0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};
static const GUID kGUID_ZAxis = {0xA36D02E2, 0xC9F3, 0x11CF, {0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};
// Optional button object i at byte i.
#define DI_KEY(i) {&kGUID_Key, (i), 0x8000000C | ((i) << 8), 0}
#define DI_KEY4(i) DI_KEY(i), DI_KEY((i) + 1), DI_KEY((i) + 2), DI_KEY((i) + 3)
#define DI_KEY16(i) DI_KEY4(i), DI_KEY4((i) + 4), DI_KEY4((i) + 8), DI_KEY4((i) + 12)
#define DI_KEY64(i) DI_KEY16(i), DI_KEY16((i) + 16), DI_KEY16((i) + 32), DI_KEY16((i) + 48)
static const DIOBJECTDATAFORMAT kKeyboardObjects[256] = {DI_KEY64(0), DI_KEY64(64), DI_KEY64(128), DI_KEY64(192)};
#undef DI_KEY64
#undef DI_KEY16
#undef DI_KEY4
#undef DI_KEY
static const DIOBJECTDATAFORMAT kMouse2Objects[11] = {
    {&kGUID_XAxis, 0x0, 0x00FFFF03, 0},
    {&kGUID_YAxis, 0x4, 0x00FFFF03, 0},
    {&kGUID_ZAxis, 0x8, 0x80FFFF03, 0},
    {0, 0xC, 0x00FFFF0C, 0},
    {0, 0xD, 0x00FFFF0C, 0},
    {0, 0xE, 0x80FFFF0C, 0},
    {0, 0xF, 0x80FFFF0C, 0},
    {0, 0x10, 0x80FFFF0C, 0},
    {0, 0x11, 0x80FFFF0C, 0},
    {0, 0x12, 0x80FFFF0C, 0},
    {0, 0x13, 0x80FFFF0C, 0},
};
#endif

// INI key of each control ("Forward", "Back", ...).

// Keyboard layout of the scancode tables.
// Characters of each scancode, unshifted and shifted, per keyboard layout.
// GLOBAL PC1.2.1 0x00B02198 XB1.2.1 ? PC1.2 0x00B02198 PC1.1 0x00AC4038 PC1.0 0x00AAEAB8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapEnglish[0x100];

// GLOBAL PC1.2.1 0x00B02298 XB1.2.1 ? PC1.2 0x00B02298 PC1.1 0x00AC4138 PC1.0 0x00AAEBB8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapEnglishShift[0x100];

// GLOBAL PC1.2.1 0x00B02398 XB1.2.1 ? PC1.2 0x00B02398 PC1.1 0x00AC4238 PC1.0 0x00AAECB8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapGerman[0x100];

// GLOBAL PC1.2.1 0x00B02498 XB1.2.1 ? PC1.2 0x00B02498 PC1.1 0x00AC4338 PC1.0 0x00AAEDB8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapGermanShift[0x100];

// GLOBAL PC1.2.1 0x00B02598 XB1.2.1 ? PC1.2 0x00B02598 PC1.1 0x00AC4438 PC1.0 0x00AAEEB8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapFrench[0x100];

// GLOBAL PC1.2.1 0x00B02698 XB1.2.1 ? PC1.2 0x00B02698 PC1.1 0x00AC4538 PC1.0 0x00AAEFB8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapFrenchShift[0x100];

// GLOBAL PC1.2.1 0x00B02798 XB1.2.1 ? PC1.2 0x00B02798 PC1.1 0x00AC4638 PC1.0 0x00AAF0B8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapSpanish[0x100];

// GLOBAL PC1.2.1 0x00B02898 XB1.2.1 ? PC1.2 0x00B02898 PC1.1 0x00AC4738 PC1.0 0x00AAF1B8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapSpanishShift[0x100];

// GLOBAL PC1.2.1 0x00B02998 XB1.2.1 ? PC1.2 0x00B02998 PC1.1 0x00AC4838 PC1.0 0x00AAF2B8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapItalian[0x100];

// GLOBAL PC1.2.1 0x00B02A98 XB1.2.1 ? PC1.2 0x00B02A98 PC1.1 0x00AC4938 PC1.0 0x00AAF3B8 XB1.0 ?. Name src: inferred
extern UInt8 g_aucKeyMapItalianShift[0x100];

#if !defined(XENON) && !defined(VIBLIVION_SDL)  // DirectInput; the Xbox reads pads through XInput
// Joystick data format.

// Keyboard data format (c_dfDIKeyboard).
// GLOBAL PC1.2.1 0x00A78E5C XB1.2.1 ? PC1.2 0x00A793AC PC1.1 0x00A466AC PC1.0 0x00A35AFC XB1.0 ?. Name src: DirectX SDK
extern "C" const DIDATAFORMAT c_dfDIKeyboard = {sizeof(DIDATAFORMAT), sizeof(DIOBJECTDATAFORMAT), 2, 256, 256, (LPDIOBJECTDATAFORMAT)kKeyboardObjects};

// Mouse data format (c_dfDIMouse2).
// GLOBAL PC1.2.1 0x00A78A4C XB1.2.1 ? PC1.2 0x00A78F9C PC1.1 0x00A4629C PC1.0 0x00A356EC XB1.0 ?. Name src: DirectX SDK
extern "C" const DIDATAFORMAT c_dfDIMouse2 = {sizeof(DIDATAFORMAT), sizeof(DIOBJECTDATAFORMAT), 2, 20, 11, (LPDIOBJECTDATAFORMAT)kMouse2Objects};
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00402F50 XB1.2.1 ? PC1.2 0x00402F60 PC1.1 0x00402F10 PC1.0 0x00402E70 XB1.0 ?.
SInt32 Controls::GetJoystickAxis(SInt32 joystickNumber, SInt32 axisFlag)
{
    DIJOYSTATE* newState = &joystickState[joystickNumber][0];
    switch (axisFlag)
    {
    case 1:
        return newState->lX;
    case 2:
        return newState->lY;
    case 3:
        return newState->lZ;
    case 4:
        return newState->lRx;
    case 5:
        return newState->lRy;
    case 6:
        return newState->lRz;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00402FC0 XB1.2.1 ? PC1.2 0x00402FD0 PC1.1 0x00402F70 PC1.0 0x00402ED0 XB1.0 ?.
SInt32 Controls::GetJoystickButton(SInt32 joystickNumber, SInt32 buttonNumber, SInt32 toggleFlags)
{
    BYTE* newState = joystickState[joystickNumber][0].rgbButtons;
    BYTE* oldState = joystickState[joystickNumber][1].rgbButtons;
    SInt32 returnFlag = 0;
    switch (toggleFlags)
    {
    case 0:
        if (newState[buttonNumber] & 0x80)
            returnFlag = 1;
        break;
    case 1:
        if (!(oldState[buttonNumber] & 0x80) && (newState[buttonNumber] & 0x80))
            returnFlag = 1;
        break;
    case 2:
        if (!(newState[buttonNumber] & 0x80) && (oldState[buttonNumber] & 0x80))
            returnFlag = 1;
        break;
    case 3:
    {
        char cDiff = oldState[buttonNumber] ^ newState[buttonNumber];
        if (cDiff & 0x80)
            returnFlag = 1;
        break;
    }
    }
    return returnFlag;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00403070 XB1.2.1 ? PC1.2 0x00403080 PC1.1 0x00403000 PC1.0 0x00402F60 XB1.0 ?.
HAT_POSITION Controls::GetJoystickHat(SInt32 joystickNumber, SInt32 hatNumber)
{
    SInt32 hatValue = joystickState[joystickNumber][0].rgdwPOV[hatNumber];
    if ((UInt16)hatValue == 0xFFFF)
        return HAT_NONE;
    return (HAT_POSITION)(hatValue / 4500 + 0x20);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004030B0 XB1.2.1 ? PC1.2 0x004030C0 PC1.1 0x00403040 PC1.0 0x00402FA0 XB1.0 ?.
SInt32 Controls::GetButtonCount(SInt32 joystickNumber)
{
    return joystickCaps[joystickNumber].dwButtons;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004030D0 XB1.2.1 ? PC1.2 0x004030E0 PC1.1 0x00403060 PC1.0 0x00402FC0 XB1.0 ?.
SInt32 Controls::GetHatCount(SInt32 joystickNumber)
{
    return joystickCaps[joystickNumber].dwPOVs;
}

#ifndef XENON // DirectInput joystick setup is PC only
// Name src: inferred.
// FUNCTION PC1.2.1 0x004030F0 XB1.2.1 - PC1.2 0x00403100 PC1.1 - PC1.0 - XB1.0 -.
void Controls::SetJoystickDeadzone(UInt32 joystick, float afPercent)
{
#ifdef VIBLIVION_SDL
    port::InputSetPadDeadzone(joystick, afPercent);
#else
    IDirectInputDevice8A* pDevice = pJoystickDevices[joystick];
    DIPROPDWORD kProp;
    kProp.diph.dwHow = DIPH_DEVICE;
    kProp.diph.dwObj = 0;
    kProp.diph.dwSize = sizeof(kProp);
    kProp.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    kProp.dwData = (UInt32)(afPercent * 10000.0);
    pDevice->SetProperty(DIPROP_DEADZONE, &kProp.diph);
#endif
}
#endif

