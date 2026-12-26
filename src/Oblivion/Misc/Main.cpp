// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Misc/Main.cpp).
#include "BSShared/BSAssert.h"
#include "BSHavok/bhkAvoidBox.h"
#include "BSHavok/bhkBlendController.h"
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
#ifdef VIBLIVION
#include "BSHavok/bhkSerializable.h"
#endif
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/DebugShader.h"
#include "BSShader/HDRShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SkyShaderProperty.h"
#include "BSShader/SpeedTreeBranchShader.h"
#ifdef VIBLIVION
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/SpeedTreeLeafShaderProperty.h"
#endif
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/NiBSBoneLODController.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/NiObjectGarbage.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"

#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiActorManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX92DBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9VBManager.h"
#endif
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Oblivion/Misc/controls.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSShader/BSShader.h"
#include "TESShared/GlobalFunc.h"
#include "BSShader/MenuBGShader.h"
#include "BSShader/ShadowLightShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SourceTextureData.h"
#include "BSShader/TallGrassShaderProperty.h"
#ifdef XENON
#include "Gamebryo2.0/CORELIBS/NiXenonRenderer/NiXenonRenderer.h"
#include <xgraphics.h>
#endif
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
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
#include "Gamebryo2.0/CORELIBS/NiSystem/NiStaticDataManager.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <io.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Audio/AudioManager.h"
#include "Oblivion/Audio/ImpactMixer.h"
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
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/MoviePlayer.h"
#ifdef XENON
#include "Oblivion/Misc/XNotifyListener.h"
#endif
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathAvoider.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "Oblivion/Profile/ProfileEntry.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SpeedTree/LibSpline_Source/IdvSpline.h"
#ifndef XENON
#include <shlobj.h>
#endif
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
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
#include "FpsUnlock.h"
#include "Repro.h"
#ifdef __SWITCH__
#include "Port/Switch/SwitchPort.h"
#endif
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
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
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESScriptCompiler.h"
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
#include "BSShared/BSXFlags.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include <hkbase/memory/hkMemory.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkvisualize/type/hkColor.h>
#include <malloc.h>
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Menus/LevelUpMenu.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/NightEyeEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "TESShared/ActorValue.h"
#include "TESShared/DistantLODLoader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/TESQuest.h"
#include <time.h>
#include "xmmintrin.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "BSShared/BSFurnitureMarker.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/SigilStoneMenu.h"
#include "Oblivion/Magic/MagicLight.h"
#include "TESShared/CombatFormulas.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESForm.h"
#include "OblivionVersion.h"
#include "Oblivion/Interface/QuantityMenu.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkForceController.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/LoadMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/PauseMenu.h"
#include "Oblivion/Magic/ShieldEffect.h"
#include "Oblivion/Magic/SunDamageEffect.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTexture.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSShared/BSUtilities.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Oblivion/AI/DefaultCombatStyle.h"
#include "Oblivion/Magic/ReanimateEffect.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESObjectDOOR.h"
#include <stdarg.h>
#include "TESShared/TESAnimation.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESLeveledList.h"
#include "BSShader/BlurShader.h"

void SetThreadName(DWORD dwThreadID, const char* szThreadName);

// GLOBAL PC1.2.1 0x00B333AC XB1.2.1 ? PC1.2 0x00B333AC PC1.1 0x00AEAACC PC1.0 0x00AD51BC XB1.0 ?. Name src: OR PDB
NiNode* Main::pObjectLOD;
// GLOBAL PC1.2.1 0x00B333A8 XB1.2.1 ? PC1.2 0x00B333A8 PC1.1 0x00AEAAC8 PC1.0 0x00AD51B8 XB1.0 ?. Name src: OR PDB
NiNode* Main::pLandLOD;

// Inlined; no PC body.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void Main::FreeAudioManager()
{
    delete GetAudioManager(); pAudioManager = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00404C60 XB1.2.1 0x8211A598 PC1.2 0x00404C70 PC1.1 0x00404F20 PC1.0 0x00404F00 XB1.0 ?.
void Main::CleanUpMemory(bool abClearHeads)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (abClearHeads && !BSFaceGenManager::StillWork(0xFF))
#else
    if (abClearHeads)
#endif
        BSFaceGenManager::UnloadAllCachedEGMAndEGTData();
#ifdef XENON // the Xbox frees released objects right away
    NiObjectGarbage::ClearAll();
#endif
    pModelLoader->ClearUnusedModels();
    tes->CleanUpUnusedTextures(false);
}

#ifdef XENON
// Free physical memory at the last budget check.
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF388C PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
UInt32 g_uiAvailablePhysicalMemory;
// The music was paused by the memory budget and resumes once memory frees up.
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF3889 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
bool g_bMusicPausedForMemory;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A752B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern UInt32 g_uiFileCacheBufferSize;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A752A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Buffer count of a new audio stream. Name src: inferred
extern SInt32 g_iAudioStreamBufferCount;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1687 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Audio streams use the reduced buffers. Name src: inferred
extern bool g_bAudioStreamBuffersLimited;
extern BSCriticalSection g_kHeapLock;
extern BSCriticalSection g_kMemoryProblemLock;
extern UInt16 g_usCopyBlurLevel;
extern UInt16 g_usCopyBlurPasses;
extern SettingT<INISettingCollection> fMenuBGBlurRadius;
extern UInt8 g_bInMemoryProblem;

// Hands the D3D device off from the calling thread and pauses the IO threads for a scope, so the loading screen
// keeps rendering while memory is freed; takes the device back afterwards.
// Type location src: inferred.
class DeviceReleasePause
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8211A600 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    DeviceReleasePause()
    {
        bReleased = false;
        if (Renderer::QCurrentThreadOwnsRenderer())
            bReleased = SetDeviceThreadMode(2);
        pIOManager->Pause();
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    ~DeviceReleasePause()
    {
        pIOManager->Resume();
        if (bReleased)
            SetDeviceThreadMode(3);
    }
private:
    bool bReleased;     // 00. Name src: inferred
};

// Frees memory in passes before it runs out: below the reserve the passes shrink the sound caches, unload cells,
// LOD and textures and stop the music, a few per frame; with memory to spare the reserve block is allocated again
// and the caches and music come back.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211A6C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Main::UpdateMemoryBudget()
{
    bool bFirstPass = false;
    if (!iMemoryPassesRun)
        bFirstPass = true;
    MEMORYSTATUS kStatus;
    GlobalMemoryStatus(&kStatus);
    UInt32 uiAvail = kStatus.dwAvailPhys;
    g_uiAvailablePhysicalMemory = kStatus.dwAvailPhys;
    if (kStatus.dwAvailPhys >= 0xA00000 && !g_bInMemoryProblem)
        g_uiMemoryProblemResult = 0;
    bool bInMenu = Interface::GetMenuMode() || Interface::GetLoadingMenuVisible();
    SInt32 iSpare = kStatus.dwAvailPhys - (bInMenu ? 0x2300000 : 0x1900000);
    bool bLow = iSpare <= 0;
    bool bNearLow = iSpare < 0x500000;
    if (!bLow && !pReserveMemory)
    {
        g_kHeapLock.Enter("Main::UpdateMemoryBudget");
        pReserveMemory = XPhysicalAlloc(0x500000, MAXULONG_PTR, 0x1000, PAGE_READWRITE);
        if (pReserveMemory)
            memset(pReserveMemory, 0xF, 0x10);
        g_kHeapLock.Leave();
    }
    if (!bNearLow)
    {
        // Plenty of memory: bring the sound cache, the full XAudio cache and the music back.
        if (!TESGameSound::bSoundCacheEnabled)
            GetAudioManager()->ComposeMessage(ENABLE_SOUND_CACHE, 0, 1, 0, 0);
        if (TESGameSound::iXAudioMaxCacheSize.uValue.u != 0x400000)
        {
            TESGameSound::iXAudioMaxCacheSize.uValue.u = 0x400000;
            GetAudioManager()->ComposeMessage(CACHE_SIZE_CHANGED, 0, 0, 0, 0);
        }
        if (g_bMusicPausedForMemory)
        {
            g_iAudioStreamBufferCount = 2;
            AudioManager* pAudio = GetAudioManager();
            pAudio->iMediaFlags &= ~4;
            if (pAudio->pMediaHandle)
                pAudio->pMediaHandle->Play(false);
            GetAudioManager()->MediaPlay();
            g_bMusicPausedForMemory = false;
        }
        iMemoryPassesRun = 0;
        return;
    }
    if (!bLow)
        return;
    if (iMemoryPassesRun == 3 && uiAvail >= 0x1100000)
        return;
    if (iMemoryPassesRun == 9 && uiAvail >= 0xA00000)
        return;
    if (!bInMenu)
        tes->ShowLoadingMenu();
    DeviceReleasePause kPause;
    SetDeviceThreadMode(3);
    g_kMemoryProblemLock.Enter("Main::UpdateMemoryBudget");
    bool bDone = false;
    while (!bDone && iMemoryPassesRun <= 3 && ((bInMenu && uiAvail < 0x2300000) || uiAvail < 0x1900000))
    {
        bool bFreed = false;
        switch (iMemoryPassesRun)
        {
        case 0:
            if (!bInMenu)
                tes->ShowLoadingMenu();
            CleanUpMemory(true);
            bFreed = true;
            break;
        case 1:
            if (!bInMenu)
                tes->ShowLoadingMenu();
            TESGameSound::iXAudioMaxCacheSize.uValue.u = 0x100000;
            GetAudioManager()->ComposeMessage(CACHE_SIZE_CHANGED, 0, 0, 0, 0);
            bFreed = true;
            break;
        case 2:
            if (!Interface::GetMenuMode() || Interface::GetLoadingMenuVisible())
            {
                if (!bInMenu)
                    tes->ShowLoadingMenu();
                Interface::ForceTextureRelease();
            }
            bFreed = true;
            break;
        case 3:
            if (uiAvail >= 0x1100000)
                bDone = true;
            else
                iMemoryPassesRun++;
            break;
        }
        if (bFreed)
        {
            iMemoryPassesRun++;
            MEMORYSTATUS kStatus;
            GlobalMemoryStatus(&kStatus);
            uiAvail = kStatus.dwAvailPhys;
        }
    }
    while (!bDone && iMemoryPassesRun <= 9 && uiAvail < 0x1100000)
    {
        bool bFreed = false;
        switch (iMemoryPassesRun)
        {
        case 4:
            if (!bInMenu)
                tes->ShowLoadingMenu();
            TESGameSound::iXAudioMaxCacheSize.uValue.u = 0x80000;
            GetAudioManager()->ComposeMessage(CACHE_SIZE_CHANGED, 0, 0, 0, 0);
            bFreed = true;
            break;
        case 5:
            if (!bInMenu)
                tes->ShowLoadingMenu();
            tes->ClearAllCells(true, false);
            CleanUpMemory(true);
            bFreed = true;
            break;
        case 6:
            if (!bInMenu)
                tes->ShowLoadingMenu();
            tes->GetGridDistantArray()->UnloadAll();
            CleanUpMemory(true);
            bFreed = true;
            break;
        case 7:
            if (!bInMenu)
                tes->ShowLoadingMenu();
            GetAudioManager()->ComposeMessage(ENABLE_SOUND_CACHE, 0, 0, 0, 0);
            bFreed = true;
            break;
        case 8:
            if (!bInMenu)
                tes->ShowLoadingMenu();
            if (!g_bAudioStreamBuffersLimited || g_uiFileCacheBufferSize > 0x2000)
            {
                g_iAudioStreamBufferCount = 3;
                g_uiFileCacheBufferSize = 0x2000;
                g_bAudioStreamBuffersLimited = true;
                GetAudioManager()->MediaClose();
                bFreed = true;
            }
            else
                iMemoryPassesRun++;
            break;
        case 9:
            if (uiAvail >= 0xA00000)
                bDone = true;
            else
                iMemoryPassesRun++;
            break;
        }
        if (bFreed)
        {
            iMemoryPassesRun++;
            MEMORYSTATUS kStatus;
            GlobalMemoryStatus(&kStatus);
            uiAvail = kStatus.dwAvailPhys;
        }
    }
    if (!bDone && !bFirstPass)
    {
        iMemoryPassesRun = 0;
        bDone = true;
    }
    while (!bDone && iMemoryPassesRun <= 12 && uiAvail < 0xA00000)
    {
        bool bFreed = false;
        switch (iMemoryPassesRun)
        {
        case 10:
        {
            if (!bInMenu)
                tes->ShowLoadingMenu();
            g_iAudioStreamBufferCount = 0;
            AudioManager* pAudio = GetAudioManager();
            g_bAudioStreamBuffersLimited = true;
            if (pAudio->pMediaHandle && (pAudio->iMediaFlags & 2))
            {
                pAudio->pMediaHandle->Stop();
                pAudio->iMediaFlags &= ~2;
            }
            pAudio = GetAudioManager();
            if (pAudio->pMediaHandle)
            {
                pAudio->pMediaHandle->Pause();
                pAudio->iMediaFlags |= 4;
                g_bMusicPausedForMemory = true;
            }
            bFreed = true;
            break;
        }
        case 11:
            if (!bInMenu)
                tes->ShowLoadingMenu();
            if (pPlayer->pParentCell)
            {
                TESObjectREFR* pBag = pPlayer->pParentCell->GetLootBag();
                if (!pBag)
                    pPlayer->pParentCell->CreateLootBagAtRef(pPlayer);
                else
                    pPlayer->pParentCell->FillLootBag(pBag);
                CleanUpMemory(false);
            }
            bFreed = true;
            break;
        case 12:
            iMemoryPassesRun = 0;
            bDone = true;
            break;
        }
        if (bFreed)
        {
            iMemoryPassesRun++;
            MEMORYSTATUS kStatus;
            GlobalMemoryStatus(&kStatus);
            uiAvail = kStatus.dwAvailPhys;
        }
    }
    g_kMemoryProblemLock.Leave();
    SetDeviceThreadMode(2);
}
#endif











class NiAVObject;

#include "TESShared/BSTimer.h"
#include "TESShared/Settings/XSettingsFile.h"
#include "Oblivion/Misc/XFileCache.h"
#include "Oblivion/Misc/XGamerProfile.h"
#include "BSShader/SkyShader.h"
#include "Oblivion/Misc/Main.h"
#include "TESShared/TESTerrainLODManager.h"
#include "TESShared/MenuGameSettings.h"
#include "Port/Platform.h"
#ifdef VIBLIVION
#include "Port/PortLog.h"     // LoadPluginsByOrder reports the list it read
#endif
#if defined(_WIN32) && defined(VIBLIVION_SDL)
#include "RHI/RHI.h"
#endif
#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiMain/WorldSnap.h"
#include "AsyncFile.h"
#include "RenderThread.h"
// Exit steps to stderr and, on the Switch, to exittrace.txt (this run's only): over nxlink stderr is a socket that can
// close first.
void ExitTrace(const char* apText)
{
    fprintf(stderr, "exit: %s\n", apText);
    fflush(stderr);
#ifdef __SWITCH__
    port::nx::FlushLog();   // an exit step may hang
    static bool s_bStarted;
    if (FILE* f = fopen("exittrace.txt", s_bStarted ? "a" : "w"))
    {
        s_bStarted = true;
        fprintf(f, "%s\n", apText);
        fclose(f);
    }
#endif
}
#endif
#if defined(VIBLIVION) && defined(VIBLIVION_SDL)
namespace port { void AudioCloseForExit(); }
#endif

#ifdef VIBLIVION
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <thread>
// The render thread (RenderThread.h, Opt RenderThread): Swap runs on it. Main goes on to the next frame once the scene
// is culled (ShadowSceneNode::OnVisible calls RenderThreadRelease before drawing it) and waits before the interface
// update.
extern Main* appMain;
static double g_fRtT[6];  // RTTIME: swap, pre-release, touch wait, other wait, frames
static double RtNow() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
static double g_fRtSwapStart;
static int g_iRtWaitKind;
namespace
{
    std::mutex g_kRtMutex;
    std::condition_variable g_kRtCv;
    bool g_bRtJob, g_bRtReleased, g_bRtStarted, g_bRtStop;
    std::atomic<bool> g_bRtBusy;  // written under the mutex, read without it to skip the wait
    HANDLE g_hRtThread;
    std::thread::id g_kRtThreadId;
    void RenderThreadMain()
    {
        g_kRtThreadId = std::this_thread::get_id();
#ifdef __SWITCH__
        port::nx::ProfilerAddThread("render");
        port::nx::RaiseThreadPriority("render", 0x2D);   // under main (0x2C), over the loaders (0x3B)
#endif
        for (;;)
        {
            {
                std::unique_lock<std::mutex> kLock(g_kRtMutex);
                g_kRtCv.wait(kLock, [] { return g_bRtJob || g_bRtStop; });
                if (!g_bRtJob)
                    return;  // stopped: on the Switch the next program reuses this memory, so nothing may linger
                g_bRtJob = false;
            }
            g_fRtSwapStart = RtNow();
            appMain->Swap();
            g_fRtT[0] += RtNow() - g_fRtSwapStart;
            if (++g_fRtT[4] >= 300)
            {
                if (FpsUnlock::QShowStats())
                    fprintf(stderr, "RTT swap %.2f pre %.2f touchwait %.2f syncwait %.2f ms/frame\n", g_fRtT[0] / 300, g_fRtT[1] / 300, g_fRtT[2] / 300, g_fRtT[3] / 300);
                for (double& f : g_fRtT) f = 0;
            }
            {
                std::lock_guard<std::mutex> kLock(g_kRtMutex);
                g_bRtBusy = false;
                g_bRtReleased = true;
            }
            g_kRtCv.notify_all();
        }
    }
}
bool g_bRtSceneCull;
bool g_bParkDeletes;  // main's only: set and read on main
static std::atomic<std::thread::id> g_kRtMainId;  // set once, before the render thread starts; read from any thread
static std::vector<NiRefObject*> g_kRtParked;
// The first person geometry culled for the render thread, held until main's next wait: main may drop the last
// reference to an item while it is still to be lit and drawn.
static std::vector<NiRefObject*> g_kRtFirstPersonHeld;
// The first person root the render thread hid for the scene cull: shown again on release, before main goes on.
static NiAVObject* g_pRtFirstPersonRoot;
// The screenshot keys, read on main before the render thread's Swap: main polls the controls while it runs.
static bool g_bRtShotPressed;
static SInt32 g_iRtShotHeld;
static void RenderThreadWaitOnly();
bool ParkDelete(NiRefObject* apObject)
{
    if (std::this_thread::get_id() != g_kRtMainId.load(std::memory_order_relaxed) || !g_bParkDeletes)
        return false;
    if (!g_bRtBusy.load(std::memory_order_acquire) && g_kRtParked.empty())
        return false;   // the frame is done and nothing waits: free now (parked ones first keeps the release order)
    // Temp effects (hit shaders, decals, particles) reach their target ref and its sounds as they go: parked, the
    // ref can be freed first. Havok objects leave the physics world in their destructors: parked, they stay in it
    // for this frame's step (a character proxy after its actor has gone to low process). Collision objects hold
    // their Havok object, and a weapon's removes its node's current blend controller (a re-equip's, if parked).
    // All freed now as retail does, once the render thread is done with the scene.
    if (dynamic_cast<BSTempEffect*>(apObject) || dynamic_cast<bhkSerializable*>(apObject)
        || dynamic_cast<NiCollisionObject*>(apObject))
    {
        RenderThreadWaitOnly();
        return false;
    }
    g_kRtParked.push_back(apObject);
    return true;
}
// Held by a plain pointer: a static NiPointer would release it at exit, after the game heap is gone.
static NiCamera* g_pRtCamera;
// A copy of the scene camera, made while main waits, for the render thread's cull and draw.
NiCamera* RenderThreadCamera(NiCamera* apCamera)
{
    if (!g_pRtCamera)
    {
        g_pRtCamera = new NiCamera;
        g_pRtCamera->IncRefCount();
    }
    NiCamera* pCopy = g_pRtCamera;
    const NiTransform& kWorld = apCamera->GetWorldTransform();
    pCopy->SetRotate(kWorld.m_Rotate);
    pCopy->SetTranslate(kWorld.m_Translate);
    pCopy->SetScale(kWorld.m_fScale);
    pCopy->SetMinNearPlaneDist(apCamera->GetMinNearPlaneDist());  // before the frustum: SetViewFrustum clamps to them
    pCopy->SetMaxFarNearRatio(apCamera->GetMaxFarNearRatio());
    pCopy->SetViewFrustum(apCamera->GetViewFrustum());
    pCopy->SetViewPort(apCamera->GetViewPort());
    pCopy->SetLODAdjust(apCamera->GetLODAdjust());
    pCopy->Update(0.0f, false);
    return pCopy;
}

void RenderThreadRelease()
{
    g_fRtT[1] += RtNow() - g_fRtSwapStart;
    WorldSnap::uiSceneFrame = BSShaderManager::pRenderer->GetVBManager()->GetFrameID();
    WorldSnap::kSceneOrigin = NiRenderer::PosAdjust;
    WorldSnap::bFrozen = true;
    if (g_pRtFirstPersonRoot)  // its list is culled: main may hide or show it from here on
    {
        g_pRtFirstPersonRoot->SetAppCulled(false);
        g_pRtFirstPersonRoot = 0;
    }
    {
        std::lock_guard<std::mutex> kLock(g_kRtMutex);
        g_bRtReleased = true;
    }
    g_kRtCv.notify_all();
}
static bool RenderThreadBusy()
{
    std::lock_guard<std::mutex> kLock(g_kRtMutex);
    return g_bRtBusy;
}
// Watchdog: a main/render-thread deadlock otherwise just freezes the frame. Main records what it waits on; if neither
// thread finishes anything for 20 s while main waits on the render thread, it logs and crashes deliberately so
// Atmosphere (or the OS) writes a report with every thread's stack.
static std::atomic<unsigned> g_uiRtProgress{0};
// What main waits on: 0 none, 1 sync, 2 release, RT_WAIT_TOUCH + kind for a touch (RT_TOUCH_KINDS: a parked free).
enum { RT_WAIT_TOUCH = 10 };
static std::atomic<int> g_iRtMainWaitOn{0};
static std::atomic<bool> g_bRtWatchdogStop{false};
static HANDLE g_hRtWatchdog;
static DWORD WINAPI RtWatchdogMain(LPVOID)
{
#ifdef __SWITCH__
    port::nx::LogNeverWait();
#endif
    unsigned uiLast = g_uiRtProgress.load();
    int iStill = 0;
    for (;;)
    {
        for (int i = 0; i < 10; i++)   // a second, a tenth at a time: the exit joins it
        {
            if (g_bRtWatchdogStop.load())
                return 0;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        unsigned uiNow = g_uiRtProgress.load();
        int iWait = g_iRtMainWaitOn.load();
        if (uiNow != uiLast || !iWait || IsDebuggerPresent())   // stepping through the render thread is no hang
        {
            uiLast = uiNow;
            iStill = 0;
            continue;
        }
        if (++iStill == 20)
        {
            fprintf(stderr, "RT watchdog: no progress for 20 s, main waiting on %d, render busy %d; crashing for a report\n",
                iWait, (int)g_bRtBusy.load());
            fflush(stderr);
#ifdef __SWITCH__
            port::nx::FlushLog();
#endif
            std::this_thread::sleep_for(std::chrono::seconds(1));
            if (g_uiRtProgress.load() != uiNow || !g_iRtMainWaitOn.load())
            {
                fprintf(stderr, "RT watchdog: progress resumed\n");
                uiLast = g_uiRtProgress.load();
                iStill = 0;
                continue;
            }
            *(volatile int*)0 = 0xDEAD;
        }
    }
    return 0;
}
// A thread that can fail to start without taking the game down (std::thread aborts the process when it can't).
static void RtWatchdogStart()
{
    g_hRtWatchdog = CreateThread(0, 64u << 10, RtWatchdogMain, 0, 0, 0);
    fprintf(stderr, "RT: watchdog %s\n", g_hRtWatchdog ? "started" : "not started");
}
// Ends the watchdog (exit): on the Switch no thread may outlive the game.
static void RtWatchdogStop()
{
    g_bRtWatchdogStop = true;
    if (g_hRtWatchdog)
    {
        WaitForSingleObject(g_hRtWatchdog, INFINITE);
        CloseHandle(g_hRtWatchdog);
        g_hRtWatchdog = 0;
    }
}
static void RenderThreadSync()
{
    double fT0 = RtNow(); bool bWasBusy = g_bRtBusy.load(std::memory_order_acquire);
    bool bMain = std::this_thread::get_id() == g_kRtMainId.load(std::memory_order_relaxed);
    if (bMain && !g_iRtMainWaitOn.load())
        g_iRtMainWaitOn = 1;
    {
        std::unique_lock<std::mutex> kLock(g_kRtMutex);
        g_kRtCv.wait(kLock, [] { return !g_bRtBusy; });
    }
    if (bMain)
        g_iRtMainWaitOn = 0;
    if (bWasBusy && bMain) g_fRtT[g_iRtWaitKind ? 2 : 3] += RtNow() - fT0;
    if (bMain)   // occlusion volumes main updated while the render thread drew
        ApplyVolumeUpdates();
    if (bMain && !g_iRtWaitKind)   // effect icon times main held while the render thread drew the HUD; not in a touch,
                                   // which can be in the middle of a tile update
        HUDApplyIconPending();
    if (bMain)   // before the parked are freed: a held head's last reference may park it
        FaceGenApplyChanged();
    if (bMain && !g_kRtFirstPersonHeld.empty())  // before the parked are freed: a last reference may park more
    {
        for (size_t i = 0; i < g_kRtFirstPersonHeld.size(); i++)
            g_kRtFirstPersonHeld[i]->DecRefCount();
        g_kRtFirstPersonHeld.clear();
    }
    if (bMain && g_bParkDeletes)
    {
        g_bParkDeletes = false;
        for (size_t i = 0; i < g_kRtParked.size(); i++)  // freeing one can release more: they go straight away
            delete g_kRtParked[i];
        g_kRtParked.clear();
    }
}
// Waits for the render thread without freeing the parked: ParkDelete calls it in the middle of a release.
static void RenderThreadWaitOnly()
{
    static unsigned s_uiCount;
    if ((++s_uiCount & 255) == 0 && FpsUnlock::QShowStats())
        fprintf(stderr, "RT: unparked free waited %u times\n", s_uiCount);
    double fT0 = RtNow();
    g_iRtMainWaitOn = RT_WAIT_TOUCH + RT_TOUCH_KINDS;
    {
        std::unique_lock<std::mutex> kLock(g_kRtMutex);
        g_kRtCv.wait(kLock, [] { return !g_bRtBusy; });
    }
    g_iRtMainWaitOn = 0;
    g_fRtT[2] += RtNow() - fT0;
}
bool RenderThreadBusyOnMain()
{
    return g_bRtBusy.load(std::memory_order_acquire) && std::this_thread::get_id() == g_kRtMainId.load(std::memory_order_relaxed);
}
// Main is about to touch state the render thread uses: wait for it (counted, a line every 256).
void RenderThreadTouch(RenderThreadTouchKind aeKind)
{
    if (!g_bRtBusy.load(std::memory_order_acquire) || std::this_thread::get_id() != g_kRtMainId.load(std::memory_order_relaxed))
        return;
    static unsigned s_auiCount[RT_TOUCH_KINDS];
    if ((++s_auiCount[aeKind] & 255) == 0 && FpsUnlock::QShowStats())
        fprintf(stderr, "RT: touch %d waited %u times\n", (int)aeKind, s_auiCount[aeKind]);
    g_iRtWaitKind = 1;
    g_iRtMainWaitOn = RT_WAIT_TOUCH + aeKind;
    RenderThreadSync();
    g_iRtWaitKind = 0;
}
// Finishes the frame in flight and ends the thread (quit, and at exit).
static void RenderThreadStop()
{
    RtWatchdogStop();
    // An exit from the render thread's Swap (a fatal Error in an autosave): it can't wait for itself.
    if (!g_bRtStarted || g_bRtStop || std::this_thread::get_id() == g_kRtThreadId)
        return;
    {
        std::unique_lock<std::mutex> kLock(g_kRtMutex);
        g_kRtCv.wait(kLock, [] { return !g_bRtBusy; });
        g_bRtStop = true;
    }
    g_kRtCv.notify_all();
    WaitForSingleObject(g_hRtThread, INFINITE);
    CloseHandle(g_hRtThread);
    g_hRtThread = 0;
}
// Hands the frame's Swap to the render thread; false if there is none (it failed to start): Swap on main then.
static bool RenderThreadSwap()
{
    if (!g_bRtStarted)
    {
        static bool s_bFailed;
        if (s_bFailed)
            return false;
        g_kRtMainId.store(std::this_thread::get_id());
        // Swap's culling and drawing ran on main's stack: 8 MB
        g_hRtThread = CreateThread(0, 8u << 20, [](LPVOID) -> DWORD { RenderThreadMain(); return 0; }, 0,
            STACK_SIZE_PARAM_IS_A_RESERVATION, 0);
        int iErr = g_hRtThread ? 0 : (int)GetLastError();
        fprintf(stderr, "RT: render thread start %d\n", iErr);
        if (iErr)
        {
            s_bFailed = true;
            return false;
        }
        g_bRtStarted = true;
        RtWatchdogStart();
        atexit([] {  // parked objects are left to the exit: normal quits free them in the RenderThreadSync before
            g_bParkDeletes = false;
            g_kRtParked.clear();
            RenderThreadStop();
        });
    }
    std::unique_lock<std::mutex> kLock(g_kRtMutex);
    // the screenshot keys, sampled here as main polled them: the render thread's Swap reads these
    g_bRtShotPressed = appMain->GetControls()->GetUserAction(UACTN_SCREENSHOT, TF_PRESSED) != 0;
    g_iRtShotHeld = g_bRtShotPressed ? appMain->GetControls()->GetKeyboardButton(0x9D, 0) : 0;
    g_bRtBusy = true;
    g_bRtReleased = false;
    g_bRtJob = true;
    g_kRtCv.notify_all();
    g_iRtMainWaitOn = 2;
    g_kRtCv.wait(kLock, [] { return g_bRtReleased; });
    g_iRtMainWaitOn = 0;
    g_uiRtProgress++;
    g_bParkDeletes = g_bRtBusy;
    return true;
}
#endif

// Frame counter, incremented once per Main::OnIdle.
// GLOBAL PC1.2.1 0x00B02C54 XB1.2.1 ? PC1.2 0x00B02C54 PC1.1 0x00AC4ACC PC1.0 0x00AAF4D8 XB1.0 ?. Name src: OR PDB
UInt32 Main::iFrameCounter = 1;

#if OBLIVION_VERSION < OBLIVION_1_1_425
// 1.1 change: the out-of-line refraction test is gone (its only callers, the Lighting30 LOD passes, no longer test it).
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 0x00404880 XB1.0 ?.
bool BSShaderManager_IsRefractionEnabled()
{
    return BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2;
}
#endif

// Applies fog distances to the loaded cells; near-only skips cells further than one from the centre.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00405090 XB1.2.1 0x821131E0 PC1.2 0x00405050 PC1.1 0x004048D0 PC1.0 0x004048B0 XB1.0 ?.
void DetachLoadedCellTrees(bool abNearOnly, float afNear, float afFar)
{
    UInt32 uiCount = tes->GetExteriorBufferSize();
    if (tes->GetInterior())
        uiCount = 1;
    for (UInt32 i = 0; i < uiCount; i++)
    {
        TESObjectCELL* pCell = tes->GetInterior();
        if (!pCell)
        {
            pCell = tes->pExteriorBuffer[i];
            if (!pCell)
                continue;
        }
        if (abNearOnly)
        {
            SInt32 iX = pCell->GetDataX();
            SInt32 iY = pCell->GetDataY();
            if (abs(tes->GetCurrentGridX() - iX) < 2 && abs(tes->GetCurrentGridY() - iY) < 2)
                continue;
        }
        pCell->DetachTrees(afNear, afFar);
    }
    tes->CleanUpUnusedTextures(true);
}

// Reports a shader error together with the editor ID of the owning reference.

// Name src: inferred.
// FUNCTION PC1.2.1 0x00405150 XB1.2.1 ? PC1.2 0x00405110 PC1.1 0x00404980 PC1.0 0x00404960 XB1.0 ?.
void ShaderErrorWarning(const char* apMessage, NiAVObject* apObject)
{
    char acBuffer[0x100];
    if (apObject)
    {
        TESObjectREFR* pRef = TESObjectREFR::FindReferenceFor3D(apObject);
        if (pRef && pRef->GetFormEditorID())
        {
#if OBLIVION_VERSION < OBLIVION_1_1_425
            BS_ASSERT_MSG(strlen(pRef->GetFormEditorID()) + strlen(apMessage) + 5 < 0xFF, "Shader error string is too long.", "C:\\Projects\\tes4\\Oblivion\\Misc\\Main.cpp", 968);
#else
            if (strlen(pRef->GetFormEditorID()) + strlen(apMessage) + 5 >= 0xFF)
                BSShaderManagerAssert("Shader error string is too long.", ".\\Misc\\Main.cpp", 0x475);
#endif
            sprintf(acBuffer, "%s :: %s", pRef->GetFormEditorID(), apMessage);
            strcat(acBuffer, apMessage);
            Warning(acBuffer);
            return;
        }
    }
    Warning(apMessage);
}

#ifdef VIBLIVION
// g_pfnShaderLog is variadic; called through it, ShaderErrorWarning read its object from a stray register (arm64).
static void ShaderLogVarArgs(const char* apMessage, ...)
{
    ShaderErrorWarning(apMessage, 0);
}
#endif

// Time value used by animated shaders: zero while paused, game seconds or real ticks.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00404AB0 PC1.0 0x00404A90 XB1.0 ?.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
float ShaderTimer(bool abFrame)
{
    if (abFrame)
    {
        if (!Interface::GetMenuMode())
            return appTimer.GetSeconds();
        return 0.0f;
    }
    return appCalendar.GetHour() * 3600.0f;
}
#else
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00405290 XB1.2.1 0x821138B8 PC1.2 0x00405250 PC1.1 - PC1.0 - XB1.0 -.
float ShaderTimer(bool abFrame, bool abGameTime)
{
    if (abFrame)
    {
        if (!Interface::GetMenuMode())
            return appTimer.GetSeconds();
        return 0.0f;
    }
    if (abGameTime)
        return appCalendar.GetHour() * 60.0 * 60.0;
    return (float)appTimer.GetTime();
}
#endif

// Creates the renderer and quits with a message box when that fails.
#ifndef XENON // no Xbox counterpart (PC-only API)
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004052F0 XB1.2.1 - PC1.2 0x004052B0 PC1.1 0x00404C90 PC1.0 0x00404C70 XB1.0 -.
void Main::InitRenderer()
{
    char acBuffer[0x200];
    if (!Renderer::Init(hWnd, hInstance))
    {
        sprintf(acBuffer, "Failed to initialize renderer.\n%s", Renderer::QReason());
        MessageBoxA(0, acBuffer, "Oblivion", 0);
        ExitProcess(0);
    }
}
#endif // !XENON

// Moves the menu cursor to a window position while the game window is active.
#ifndef XENON // no Xbox counterpart (PC-only API)
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00405370 XB1.2.1 - PC1.2 0x00405330 PC1.1 0x00404D00 PC1.0 0x00404CE0 XB1.0 -.
bool Main::WmMouseMove(SInt32 aiX, SInt32 aiY)
{
#ifdef VIBLIVION_SDL
    if (port::IsWindowActive() && Interface::GetMenuMode() && pControls && (*(UInt32*)pControls & 8)
#else
    if (GetActiveWindow() == hWnd && Interface::GetMenuMode() && pControls && (*(UInt32*)pControls & 8)
#endif
        && !Renderer::QFullScreen())
    {
#ifdef VIBLIVION
        // Window points to the back buffer through the Retina scale and Present's fit; outside the image, ignored.
        float fX, fY;
        if (port::WindowToImage(aiX, aiY, (UInt32)Renderer::GetScreenWidth(), (UInt32)Renderer::GetScreenHeight(), fX, fY))
            Interface::SetCursorPos(fX, fY);
#else
        Interface::SetCursorPos((float)aiX / Renderer::GetScreenWidth(), (float)aiY / Renderer::GetScreenHeight());
#endif
        return true;
    }
    return false;
}
#endif // !XENON

// Whether the source texture's filename has a "\menus" directory component.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x004053E0 XB1.2.1 ? PC1.2 0x004053A0 PC1.1 0x00404D60 PC1.0 0x00404D40 XB1.0 ?.
bool MenuConsole::IsMenuTexture(NiSourceTexture* apTexture)
{
    bool bResult = false;
    if (apTexture && apTexture->GetFilename())
    {
        const char* pSlash = strchr(apTexture->GetFilename(), '\\');
        while (pSlash)
        {
            if (!_strnicmp(pSlash, "\\menus", 6))
            {
                bResult = true;
                break;
            }
            pSlash = strchr(pSlash + 1, '\\');
        }
    }
    return bResult;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Whether shadows are on (SM3 and the shadow pass enabled).
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004053E0 PC1.0 F0x004053F0 XB1.0 ?.
bool GetShadowPassEnabled()
{
    return BSShaderManager::GetShadows();
}

// Turns the shadow pass on or off.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00404750 PC1.0 0x004045F0 XB1.0 ?.
void SetShadowPassEnabled(bool abEnable)
{
    if (abEnable)
        BSShaderManager::iEnabledPasses |= 0x10;
    else
        BSShaderManager::iEnabledPasses &= ~0x10;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004040A0 XB1.2.1 ? PC1.2 0x004040B0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template bool SettingCollection<Setting>::Open(const char*, bool);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0040C180 XB1.2.1 0x8211B000 PC1.2 0x0040C150 PC1.1 0x00408450 PC1.0 0x00408580 XB1.0 ?.
template bool SettingCollection<Setting>::WriteSettingsToFile(const char*);

template NiDX9ResetNotifyFunc NiTArray<NiDX9ResetNotifyFunc>::RemoveAt(unsigned int);

template NiDX9LostDeviceNotifyFunc NiTArray<NiDX9LostDeviceNotifyFunc>::RemoveAt(unsigned int);

template void* NiTArray<void*>::RemoveAt(unsigned int);

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0040C220 XB1.2.1 ? PC1.2 0x0040C1F0 PC1.1 0x00406B70 PC1.0 0x00406CA0 XB1.0 ?.
bool NiDX9Renderer::RemoveResetNotificationFunc(RESETNOTIFYFUNC pfnNotify)
{
    unsigned int uiIndex = FindResetNotificationFunc(pfnNotify);
    if (uiIndex == UINT_MAX)
        return false;

    m_kResetNotifyFuncs.RemoveAt(uiIndex);
    m_kResetNotifyFuncData.RemoveAt(uiIndex);
    return true;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0040C2F0 XB1.2.1 ? PC1.2 0x0040C2C0 PC1.1 0x00406C40 PC1.0 0x00406D70 XB1.0 ?.
bool NiDX9Renderer::RemoveLostDeviceNotificationFunc(LOSTDEVICENOTIFYFUNC pfnNotify)
{
    unsigned int uiIndex = FindLostDeviceNotificationFunc(pfnNotify);
    if (uiIndex == UINT_MAX)
        return false;

    m_kLostDeviceNotifyFuncs.RemoveAt(uiIndex);
    m_kLostDeviceNotifyFuncData.RemoveAt(uiIndex);
    return true;
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x004010C0 XB1.2.1 0x82110160 PC1.2 0x004010C0 PC1.1 0x004010D0 PC1.0 0x00401560 XB1.0 ?.
NiActorManager::TimelineData::~TimelineData()
{
    m_spMatchObject = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401210 XB1.2.1 ? PC1.2 0x00401210 PC1.1 0x00401630 PC1.0 0x004014E0 XB1.0 ?.
UInt32 GetAvailablePhysicalMemory()
{
    MEMORYSTATUS status;
    GlobalMemoryStatus(&status);
    return status.dwAvailPhys;
}

// FUNCTION PC1.2.1 0x004027D0 XB1.2.1 ? PC1.2 0x004027E0 PC1.1 0x004010B0 PC1.0 0x00401540 XB1.0 ?.
template NiPointer<NiD3DPass>::~NiPointer();

// Globals the code reaches by their executable address.

// Name src: inferred.
// FUNCTION PC1.2.1 0x00403BE0 XB1.2.1 ? PC1.2 0x00403BF0 PC1.1 0x00402E90 PC1.0 0x00402DF0 XB1.0 ?.
SInt32* Setting::GetIntPtr()
{
    if (!this)
        Setting::stdef.i = 0;
    return this ? &uValue.i : &Setting::stdef.i;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: inferred.
// FUNCTION PC1.2.1 0x00403C00 XB1.2.1 ? PC1.2 0x00403C10 PC1.1 - PC1.0 - XB1.0 -.
float* Setting::GetFloatPtr()
{
    if (!this)
        Setting::stdef.f = 0.0f;
    return this ? (float*)this : &Setting::stdef.f;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00404DF0 XB1.2.1 ? PC1.2 0x00404E00 PC1.1 0x00404620 PC1.0 0x00404590 XB1.0 ?.
UInt8& Setting::UChar()
{
    if (!this)
        Setting::stdef.h = 0;
    return this ? *(UInt8*)this : Setting::stdef.h;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00404E10 XB1.2.1 ? PC1.2 0x00404E20 PC1.1 0x00404640 PC1.0 0x004045B0 XB1.0 ?.
Setting::operator bool()
{
    bool* p;
    if (this)
        p = (bool*)this;
    else
    {
        Setting::stdef.b = false;
        p = &Setting::stdef.b;
    }
    return *p;
}

// Value of a float setting, or 0 for a missing one.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00404E30 XB1.2.1 ? PC1.2 0x00404E40 PC1.1 0x00404660 PC1.0 0x004045D0 XB1.0 ?.
float Setting::GetFloat()
{
    float* p;
    if (this)
        p = &uValue.f;
    else
    {
        Setting::stdef.f = 0.0f;
        p = &Setting::stdef.f;
    }
    return *p;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00404DD0 XB1.2.1 ? PC1.2 0x00404DE0 PC1.1 0x004045A0 PC1.0 0x00404510 XB1.0 ?.
UInt32 IsParallelUpdateActive()
{
    if (NiParallelUpdateTaskManager::ms_pkManager)
    {
        UInt8 active = NiParallelUpdateTaskManager::ms_pkManager->IsActive();
        switch (active)
        {
        case 0:
            break;
        default:
            return 1;
        }
    }
    return 0;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // 1.0/1.1 read BSShaderManager::eShaderLevel directly
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00404F00 XB1.2.1 0x8211B9A8 PC1.2 0x00404F30 PC1.1 - PC1.0 - XB1.0 -.
SInt32 BSShaderManager::GetShaderLevel(UInt8 alternate)
{
    return alternate ? g_uiShaderModelAlternate : BSShaderManager::eShaderLevel;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00404FB0 XB1.2.1 ? PC1.2 0x00404FE0 PC1.1 0x00404820 PC1.0 0x004047A0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00405070 XB1.2.1 ? PC1.2 0x004711D0 PC1.1 0x00404F80 PC1.0 0x004924E0 XB1.0 ?.

// Name src: inferred.
// FUNCTION PC1.2.1 0x0040FD70 XB1.2.1 ? PC1.2 0x0040FD40 PC1.1 0x0040F0D0 PC1.0 0x0040F200 XB1.0 ?.
void* FormHeapAllocate(UInt32 size)
{
    return g_formHeap.AllocateMemory(size, 1);
}

// Whether N-patches are used.
// Required vertex and pixel shader versions. Names unknown.

// Name src: inferred.
// FUNCTION PC1.2.1 0x004979E0 XB1.2.1 ? PC1.2 0x004978A0 PC1.1 0x004901D0 PC1.0 0x00490530 XB1.0 ?.
UInt32 FrameBufferFormatToD3D(UInt32 index)
{
    switch (index)
    {
    case 0:
        return 0;
    case 1:
        return 20;
    case 2:
        return 21;
    case 3:
        return 22;
    case 4:
        return 23;
    case 5:
        return 24;
    case 6:
        return 25;
    case 7:
        return 26;
    case 8:
        return 27;
    case 9:
        return 28;
    case 10:
        return 29;
    case 11:
        return 30;
    case 12:
        return 111;
    case 13:
        return 112;
    case 14:
        return 113;
    case 15:
        return 114;
    case 16:
        return 115;
    case 17:
        return 116;
    default:
        return 0;
    }
}
void SelectShaderLevel(UInt32 auiPixelVersion, UInt32 auiVertexVersion, bool abForceLow, SInt32 aiExtended,
    const char* apcVendor, SInt32 aiMemory);

// The reference the debug text describes.
// The debug page shown.
// GLOBAL PC1.2.1 0x00B02E0C XB1.2.1 0x82A6FCB4 PC1.2 0x00B02E0C PC1.1 0x00AEAB80 PC1.0 0x00AD5270 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugText;
// Whether the debug text is suppressed.
// Whether the debug reference is the player.
// Whether the debug reference was picked.

void* Instance(UInt32 auiArg);
extern SettingT<INISettingCollection> iDebugTextFont;
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;

// The frame rate counter: the frames counted and the time accumulated since the last whole second.
// GLOBAL PC1.2.1 0x00B33400 XB1.2.1 ? PC1.2 0x00B33400 PC1.1 0x00AEAD24 PC1.0 0x00AD5414 XB1.0 ?. Name src: inferred
SInt16 g_sDebugFPS;
// GLOBAL PC1.2.1 0x00B33404 XB1.2.1 ? PC1.2 0x00B33404 PC1.1 0x00AEAD28 PC1.0 0x00AD5418 XB1.0 ?. Name src: inferred
float g_fDebugFPSTime;
// GLOBAL PC1.2.1 0x00B33408 XB1.2.1 ? PC1.2 0x00B33408 PC1.1 0x00AEAD2C PC1.0 0x00AD541C XB1.0 ?. Name src: inferred
UInt16 g_usDebugFrameCount;
// GLOBAL PC1.2.1 0x00B3340C XB1.2.1 ? PC1.2 0x00B3340C PC1.1 0x00AEAD30 PC1.0 0x00AD5420 XB1.0 ?. Name src: inferred
UInt32 g_uiDebugLastTime;
// GLOBAL PC1.2.1 0x00B33410 XB1.2.1 ? PC1.2 0x00B33410 PC1.1 0x00AEAD34 PC1.0 0x00AD5424 XB1.0 ?. Name src: inferred
UInt32 g_uiDebugTimerFrame;
// The lowest left and right lines drawn last frame; the rest are blanked.
// GLOBAL PC1.2.1 0x00B333F8 XB1.2.1 ? PC1.2 0x00B333F8 PC1.1 0x00AEAD1C PC1.0 0x00AD540C XB1.0 ?. Name src: inferred
SInt32 g_iDebugRightEnd;
// GLOBAL PC1.2.1 0x00B333FC XB1.2.1 ? PC1.2 0x00B333FC PC1.1 0x00AEAD20 PC1.0 0x00AD5410 XB1.0 ?. Name src: inferred
SInt32 g_iDebugLeftEnd;
// GLOBAL PC1.2.1 0x00B02E1C XB1.2.1 ? PC1.2 0x00B02E1C PC1.1 0x00AEAB54 PC1.0 0x00AD5244 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextTopBottomOffset;
// GLOBAL PC1.2.1 0x00B02E14 XB1.2.1 ? PC1.2 0x00B02E14 PC1.1 0x00AEAC90 PC1.0 0x00AD5380 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bShowMenuTextureUse;
// Names of the path high failure states.
// GLOBAL PC1.2.1 0x00B15808 XB1.2.1 ? PC1.2 0x00B15808 PC1.1 0x00AD5F20 PC1.0 0x00AC0930 XB1.0 ?. Name src: inferred
const char* g_apszPathFailStateNames[3] = { "NONE", "FAILING: Try Left", "FAILING: Try Right" };
// Names of the path avoider states.
// GLOBAL PC1.2.1 0x00B15728 XB1.2.1 ? PC1.2 0x00B15728 PC1.1 0x00AD5E58 PC1.0 0x00AC0868 XB1.0 ?. Name src: inferred
const char* g_apszAvoidStateNames[8] = { "NO AVOIDANCE", "Checking Obstacle", "Avoiding Obstacle", "Avoiding: Angling Left", "Avoiding: Angling Right", "Waiting", "Forcing New Path", "FAILED" };
// Names of the package procedures.
// GLOBAL PC1.2.1 0x00B15020 XB1.2.1 ? PC1.2 0x00B15020 PC1.1 0x00AD5754 PC1.0 0x00AC0164 XB1.0 ?. Name src: inferred
const char* g_apszProcedureNames[44] = { "PROCEDURE_TRAVEL", "PROCEDURE_WANDER", "PROCEDURE_ACTIVATE", "PROCEDURE_AQUIRE", "PROCEDURE_SLEEP", "PROCEDURE_EAT", "PROCEDURE_FOLLOW", "PROCEDURE_ESCORT", "PROCEDURE_ALARM", "PROCEDURE_COMBAT", "PROCEDURE_FLEE", "PROCEDURE_YIELD", "PROCEDURE_DIALOGUE", "PROCEDURE_WAIT", "PROCEDURE_TRAVEL_TARGET", "PROCEDURE_PURSUE", "PROCEDURE_GREET", "PROCEDURE_CREATE_FOLLOW", "PROCEDURE_OBSERVE_COMBAT", "PROCEDURE_OBSERVE_DIALOGUE", "PROCEDURE_GREET_DEAD", "PROCEDURE_WARN", "PROCEDURE_GET_UP", "PROCEDURE_MOUNT_HORSE", "PROCEDURE_DISMOUNT_HORSE", "PROCEDURE_DO_NOTHING", "PROCEDURE_CAST_SPELL", "PROCEDURE_AIM", "PROCEDURE_NOTIFY", "PROCEDURE_ACCOMPANY", "PROCEDURE_USE_ITEM_AT", "PROCEDURE_FEED", "PROCEDURE_AMBUSH_WAIT", "PROCEDURE_SURFACE", "PROCEDURE_WAIT_FOR_SPELL", "PROCEDURE_CHOOSE_CAST", "PROCEDURE_FLEE_NON_COMBAT", "PROCEDURE_REMOVE_WORN_ITEMS", "PROCEDURE_SEARCH", "PROCEDURE_CLEAR_MOUNT_POSITION", "PROCEDURE_SUMMON_CREATURE_DEFEND", "PROCEDURE_MOVEMENT_BLOCKED", "PROCEDURE_UNEQUIP_ARMOR", "PROCEDURE_DONE" };
// Names of the anim actions.
// GLOBAL PC1.2.1 0x00B14C80 XB1.2.1 ? PC1.2 0x00B14C80 PC1.1 0x00AD5578 PC1.0 0x00ABFF88 XB1.0 ?. Name src: inferred
const char* g_apszAnimActionNames[13] = { "Equip Weapon", "Unequip Weapon", "Attack", "Attack Follow Through", "Attack Bow", "Attack Bow Arrow Attached", "Block", "Recoil", "Stagger", "Dodge", "Lower Body Anim", "Special Idle", "Script Animation" };
// Names of the controller sequence states.
// GLOBAL PC1.2.1 0x00B02C58 XB1.2.1 ? PC1.2 0x00B02C58 PC1.1 0x00AC4AD0 PC1.0 0x00AAF4DC XB1.0 ?. Name src: inferred
const char* g_apszSequenceStateNames[7] = { "INACTIVE", "ANIMATING", "EASEIN", "EASEOUT", "TRANSSOURCE", "TRANSDEST", "MORPHSOURCE" };
// Names of the controller cycle types.
// GLOBAL PC1.2.1 0x00B02C74 XB1.2.1 ? PC1.2 0x00B02C74 PC1.1 0x00AC4AEC PC1.0 0x00AAF4F8 XB1.0 ?. Name src: inferred
const char* g_apszCycleTypeNames[3] = { "LOOP", "REVERSE", "CLAMP" };
extern const char* animGroupSectionNames[5];
extern const char* animMoveInfo[4];
// GLOBAL PC1.2.1 0x00B42D5C XB1.2.1 ? PC1.2 0x00B9E89C PC1.1 0x00B68CD4 PC1.0 0x00B4F4BC XB1.0 ?. Name src: inferred
extern UInt32 g_uiDistantLODGeometryCount;
extern SettingT<GameSettingCollection> fPathPointFailureTimeLimit;

// The last 60 frame profiles and their averaged tree, as AverageEntry.cpp declares it.
// Type location src: inferred.
struct ProfileAverager
{
    // Rebuilds the averaged tree from the stored frames.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x006B9520 XB1.2.1 ? PC1.2 0x006B8F00 PC1.1 0x006A0170 PC1.0 0x006A0150 XB1.0 ?.
    void BuildAverageTree();
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x006B9510 XB1.2.1 ? PC1.2 F0x006B8EF0 PC1.1 F0x006A0160 PC1.0 F0x006A0140 XB1.0 ?.
    ProfileEntry* GetMaxFrame();

    UInt32 pad00;                                       // 00. Name src: inferred
    NiPointer<AverageEntry> spRoot;                     // 04. Name src: inferred
    ProfileEntry* apFrames[60];                         // 08. Name src: inferred
    UInt32 padF8;                                       // F8. Name src: inferred
    ProfileEntry* pMaxFrame;                            // FC. Name src: inferred
};
// GLOBAL PC1.2.1 0x00B3C21C XB1.2.1 ? PC1.2 0x00B3C21C PC1.1 0x00B00544 PC1.0 0x00AE68E4 XB1.0 ?. Name src: inferred
ProfileAverager* g_pProfileAverager;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00404E90 XB1.2.1 ? PC1.2 0x00404EA0 PC1.1 0x004046C0 PC1.0 0x00404680 XB1.0 ?.

void GetAccumulatorStats(UInt32* apuiObjectCount, UInt32* apuiOccludedGeometry, UInt32* apuiTotalTriangles, UInt32* apuiBatchCount, UInt32* apuiAccumTriangles, UInt32* apuiPassBytes, UInt32* apuiOcclusionGeometry, UInt32* apuiOcclusionTriangles, UInt32* apuiWaitForQueryLoops,
    UInt32* apuiWaitForBoundVolumeQueryLoops, UInt32* apuiWaitForSunQueryFrames);

// Whether the console menu is open.

// Draws a line of debug text at the left or the right column and moves that column down a line.
#define DEBUGTEXT_LEFT(apText)                                                                                   \
    (Interface::Print(apText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1), iYLeft += iLine)
#define DEBUGTEXT_RIGHT(apText)                                                                                  \
    (Interface::Print(apText, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iYRight, 3, -1),  \
        iYRight += iLine)
// The value column of the counter pages.
#define DEBUGTEXT_VALUE(apText)                                                                                  \
    (Interface::Print(apText, (float)(iDebugTextLeftRightOffset.uValue.i + 0x1C2), (float)iYLeft, 1, -1),   \
        iYLeft += iLine)

// Appends the movement flag names of a process (expanded in place at both uses).
#define DEBUGTEXT_APPEND_MOVEMENT(apBuffer, auiFlags)                             \
    do                                                                            \
    {                                                                             \
        UInt32 uiMoveFlags = (auiFlags);                                          \
        if (uiMoveFlags & 0x100)                                                  \
            strcat(apBuffer, "Walk ");                                            \
        if (uiMoveFlags & 0x200)                                                  \
            strcat(apBuffer, "Run ");                                             \
        if (uiMoveFlags & 0x400)                                                  \
            strcat(apBuffer, "Sneak ");                                           \
        if (uiMoveFlags & 0x800)                                                  \
            strcat(apBuffer, "Swim ");                                            \
        if (uiMoveFlags & 0x1000)                                                 \
            strcat(apBuffer, "Jump ");                                            \
        if (uiMoveFlags & 0x2000)                                                 \
            strcat(apBuffer, "Fly ");                                             \
        if (uiMoveFlags & 0x4000)                                                 \
            strcat(apBuffer, "Fall ");                                            \
        if (uiMoveFlags & 0x8000)                                                 \
            strcat(apBuffer, "Slide ");                                           \
        if (uiMoveFlags & 0x10)                                                   \
            strcat(apBuffer, "TurnLeft ");                                        \
        if (uiMoveFlags & 0x20)                                                   \
            strcat(apBuffer, "TurnRight ");                                       \
        if (uiMoveFlags & 1)                                                      \
            strcat(apBuffer, "Forward ");                                         \
        if (uiMoveFlags & 2)                                                      \
            strcat(apBuffer, "Backward ");                                        \
        if (uiMoveFlags & 4)                                                      \
            strcat(apBuffer, "Left ");                                            \
        if (uiMoveFlags & 8)                                                      \
            strcat(apBuffer, "Right ");                                           \
    } while (0)

// Draws the debug text: follows the console's selected reference (else the player), cycles the debug page with the
// page keys, prints the frame rate and then the current page, and blanks the lines left over from last frame.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00407AE0 XB1.2.1 ? PC1.2 0x00407AB0 PC1.1 0x004088F0 PC1.0 0x00408A20 XB1.0 ?.
void Main::DisplayDebugText()
{
    // GLOBAL PC1.2.1 0x00B33415 XB1.2.1 ? PC1.2 0x00B33415 PC1.1 0x00AEAD39 PC1.0 0x00AD5429 XB1.0 ?. Name src: inferred
    static bool g_bDebugRefPicked;
    // GLOBAL PC1.2.1 0x00B33414 XB1.2.1 ? PC1.2 0x00B33414 PC1.1 0x00AEAD38 PC1.0 0x00AD5428 XB1.0 ?. Name src: inferred
    static bool g_bDebugRefIsPlayer;
#ifdef VIBLIVION
    if (!Interface::IsDebugTextVisible())
        FpsUnlock::DrawStats();
#endif
    if (g_processManager.bShowDetectionStats)
        return;
    if (!MenuConsole::Instance(true)->IsVisible() && Main::pDebugTextReference)
        g_bDebugRefPicked = false;
    else
    {
        TESObjectREFR* pRef = Interface::GetTargetREFR();
        if (pRef)
        {
            g_bDebugRefIsPlayer = pRef == (TESObjectREFR*)pPlayer;
            Main::pDebugTextReference = pRef;
        }
        else if (!g_bDebugRefPicked && Main::pDebugTextReference
            && (Main::pDebugTextReference != (TESObjectREFR*)pPlayer || g_bDebugRefIsPlayer))
            Interface::SetTargetREFR(Main::pDebugTextReference);
        else
            Main::pDebugTextReference = pPlayer;
        g_bDebugRefPicked = true;
    }
    if (!Interface::IsDebugTextVisible())
        return;
    if (pControls->GetKeyboardButton(0x46, 1))
    {
        DebugText::Instance(true)->DeleteAllDebugText();
        if (pControls->GetKeyboardButton(0x2A, 0) || pControls->GetKeyboardButton(0x36, 0))
            iDebugText.uValue.i--;
        else
            iDebugText.uValue.i++;
    }
    if (iDebugText.uValue.i < 0)
        iDebugText.uValue.i = 0x20;
    else if (iDebugText.uValue.i >= 0x21)
        iDebugText.uValue.i = 0;

    Actor* pActor = dynamic_cast<Actor*>(Main::pDebugTextReference);
    SInt32 iFontIndex = iDebugTextFont.uValue.i - 1;
    Font* pFont = FontManager::Instance()->pFont[iFontIndex];
    SInt32 iLine = (SInt32)(pFont->GetBaseLine() + 3.0);
    SInt32 iYRight = iDebugTextTopBottomOffset.uValue.i + iLine;
    SInt32 iYLeft = iYRight;

    UInt32 uiStart;
    if (g_uiDebugTimerFrame != appTimer.GetStartTime())
    {
        uiStart = appTimer.GetTime();
        g_uiDebugTimerFrame = appTimer.GetStartTime();
    }
    else
        uiStart = g_uiDebugLastTime;
    UInt32 uiNow = appTimer.GetTime();
    float fDelta = (float)(uiNow - uiStart) * (double)0.001f;
    g_usDebugFrameCount++;
    g_uiDebugLastTime = uiNow;
    g_fDebugFPSTime += fDelta;
    SInt16 sFPS;
    if (g_fDebugFPSTime >= 1.0f)
    {
        if ((iDebugText.uValue.i == 0x18 || iDebugText.uValue.i == 0x19) && !MenuConsole::Instance(true)->IsVisible())
            DebugText::Instance(true)->DeleteAllDebugText();
        double dAccum = g_fDebugFPSTime;
        sFPS = g_usDebugFrameCount;
        g_sDebugFPS = sFPS;
        g_fDebugFPSTime = dAccum - FloorValue(g_fDebugFPSTime);
        g_usDebugFrameCount = 0;
    }
    else
        sFPS = g_sDebugFPS;

    char acText[200];
    if (bhkWorld::iUpdateType != 0xA)
        sprintf(acText, "FPS %d (Type %d)", (SInt32)sFPS, bhkWorld::iUpdateType);
    else
        sprintf(acText, "FPS %d (%d)", (SInt32)sFPS, (SInt32)(1.0f / bhkWorld::fChaseDelta));
    DEBUGTEXT_RIGHT(acText);

    switch (iDebugText.uValue.i)
    {
    case 31:
    {
        TESObjectREFR* pRef = Main::pDebugTextReference;
        if (pRef && pRef->IsActor())
        {
            Actor* pPathActor = dynamic_cast<Actor*>(Main::pDebugTextReference);
            NiPoint3 kPos = pPathActor->GetLocationOnReference();
            DEBUGTEXT_RIGHT(pPathActor->GetFullName());
            TESObjectCELL* pCell = pPathActor->GetParentCell();
            TESWorldSpace* pWorld = pPathActor->GetWorldSpace();
            if (pCell && pCell->GetInterior())
            {
                _snprintf(acText, 200, "Actor Loc: Interior '%s'", pCell->GetFormEditorID());
                DEBUGTEXT_RIGHT(acText);
            }
            else if (pWorld)
            {
                SInt32 y = FastFloatToInt(kPos.y);
                SInt32 x = FastFloatToInt(kPos.x);
                const char* worldID = pWorld->GetFormEditorID();
                _snprintf(acText, 200, "Actor Loc: World '%s' (%i, %i)", worldID, x >> 12, y >> 12);
                DEBUGTEXT_RIGHT(acText);
            }
            else
            {
                _snprintf(acText, 200, "Actor Loc: UNKNOWN");
                DEBUGTEXT_RIGHT(acText);
            }
            _snprintf(acText, 200, "Actor Heading: %0.2f", pPathActor->GetHeading() * 57.2957763671875);
            DEBUGTEXT_RIGHT(acText);
            _snprintf(acText, 200, "Actor Pos: ( %.0f, %.0f, %.0f )", kPos.x, kPos.y, kPos.z);
            DEBUGTEXT_RIGHT(acText);
            iYRight += iLine;
            if (pPathActor->GetCurrentAIProcess())
            {
                PathLow* pPath = (PathLow*)pPathActor->GetCurrentAIProcess()->GetPathSystem();
                if (pPath)
                {
                    _snprintf(acText, 200, "------------------------");
                    DEBUGTEXT_RIGHT(acText);
                    if (pPath->GetPathingFailed())
                    {
                        _snprintf(acText, 200, "Overall Pathing Status: FAILED");
                        DEBUGTEXT_RIGHT(acText);
                    }
                    else
                    {
                        _snprintf(acText, 200, "Overall Pathing Status: Active");
                        DEBUGTEXT_RIGHT(acText);
                    }
                    if (!pPath->IsLowPathTargetListEmpty())
                    {
                        _snprintf(acText, 200, "------------------------");
                        DEBUGTEXT_RIGHT(acText);
                        TESForm* pSpace = pPath->GetFinalLowTargetSpace();
                        if (!pSpace)
                            pSpace = (TESForm*)pPathActor->GetSpace();
                        TESObjectCELL* pTargetCell = dynamic_cast<TESObjectCELL*>(pSpace);
                        TESWorldSpace* pTargetWorld = dynamic_cast<TESWorldSpace*>(pSpace);
                        if (pTargetCell)
                        {
                            _snprintf(acText, 200, "Final Target Loc: Interior '%s'", pTargetCell->GetFormEditorID());
                            DEBUGTEXT_RIGHT(acText);
                        }
                        else if (pTargetWorld)
                        {
                            _snprintf(acText, 200, "Final Target Loc: World '%s'", pTargetWorld->GetFormEditorID());
                            DEBUGTEXT_RIGHT(acText);
                        }
                        else
                        {
                            _snprintf(acText, 200, "Final Target Loc: UNKNOWN");
                            DEBUGTEXT_RIGHT(acText);
                        }
                        NiPoint3 kTarget = pPath->GetFinalLowTargetCoord();
                        _snprintf(acText, 200, "Final Target Pos: ( %.0f, %.0f, %.0f )", kTarget.x, kTarget.y, kTarget.z);
                        DEBUGTEXT_RIGHT(acText);
                        kTarget = pPath->GetCurrentLowTargetCoord();
                        _snprintf(acText, 200, "Current Low Target Pos: ( %.0f, %.0f, %.0f )", kTarget.x, kTarget.y,
                            kTarget.z);
                        DEBUGTEXT_RIGHT(acText);
                        PathMiddleHigh* pMiddle = dynamic_cast<PathMiddleHigh*>(pPath);
                        if (pMiddle)
                        {
                            _snprintf(acText, 200, "------------------------");
                            DEBUGTEXT_RIGHT(acText);
                            if (!pMiddle->IsHighPathTargetListEmpty())
                            {
                                kTarget = ((PathMiddleHigh*)pMiddle)->GetCurrentHighTargetCoord();
                                _snprintf(acText, 200, "Current High Target Pos: ( %.0f, %.0f, %.0f )", kTarget.x,
                                    kTarget.y, kTarget.z);
                                DEBUGTEXT_RIGHT(acText);
                                PathHigh* pHigh = dynamic_cast<PathHigh*>(pPath);
                                if (pHigh)
                                {
                                    _snprintf(acText, 200, "------------------------");
                                    DEBUGTEXT_RIGHT(acText);
                                    if (pHigh->IsHighPathTargetListEmpty())
                                        break;
                                    float fFailureTime = pHigh->GetFailureTime();
                                    _snprintf(acText, 200, "Failure Time: %.2f / %.2f", fFailureTime,
                                        *fPathPointFailureTimeLimit.GetFloatPtr());
                                    DEBUGTEXT_RIGHT(acText);
                                    if (pHigh->GetFailState() < FAIL_COUNT)
                                    {
                                        _snprintf(acText, 200, "Failure State: %s",
                                        g_apszPathFailStateNames[pHigh->GetFailState()]);
                                        DEBUGTEXT_RIGHT(acText);
                                    }
                                    else
                                    {
                                        _snprintf(acText, 200, "Failure State: FAILED");
                                        DEBUGTEXT_RIGHT(acText);
                                    }
                                    if (pHigh->GetTurning())
                                    {
                                        _snprintf(acText, 200, "High Pathing Status: Turning");
                                        DEBUGTEXT_RIGHT(acText);
                                    }
                                    else if (pHigh->GetAvoiding())
                                    {
                                        _snprintf(acText, 200, "High Pathing Status: Avoiding");
                                        DEBUGTEXT_RIGHT(acText);
                                    }
                                    else
                                    {
                                        _snprintf(acText, 200, "High Pathing Status: Pathing");
                                        DEBUGTEXT_RIGHT(acText);
                                    }
                                    PathAvoider* pAvoider = pHigh->GetAvoider();
                                    if (pAvoider)
                                    {
                                        _snprintf(acText, 200, "------------------------");
                                        DEBUGTEXT_RIGHT(acText);
                                        _snprintf(acText, 200, "Avoidance Status: %s",
                                        g_apszAvoidStateNames[pAvoider->GetAvoidState()]);
                                        DEBUGTEXT_RIGHT(acText);
                                        float fTime = pAvoider->GetWaitTime();
                                        _snprintf(acText, 200, "Avoidance Wait Time: %.2f", fTime);
                                        DEBUGTEXT_RIGHT(acText);
                                        fTime = pAvoider->GetAngleTime();
                                        _snprintf(acText, 200, "Avoidance Angling Time: %.2f", fTime);
                                        DEBUGTEXT_RIGHT(acText);
                                        fTime = pAvoider->GetAvoidTime();
                                        _snprintf(acText, 200, "Avoidance Avoid Time: %.2f", fTime);
                                        DEBUGTEXT_RIGHT(acText);
                                    }
                                    else
                                    {
                                        _snprintf(acText, 200, "NO AVOIDANCE");
                                        DEBUGTEXT_RIGHT(acText);
                                    }
                                }
                                else
                                {
                                    _snprintf(acText, 200, "MIDDLE HIGH PATH SYSTEM ONLY");
                                    DEBUGTEXT_RIGHT(acText);
                                }
                            }
                            else
                            {
                                _snprintf(acText, 200, "PATHING SYSTEM HAS NO HIGH PATH");
                                DEBUGTEXT_RIGHT(acText);
                            }
                        }
                        else
                        {
                            _snprintf(acText, 200, "LOW PATH SYSTEM ONLY");
                            DEBUGTEXT_RIGHT(acText);
                        }
                    }
                    else
                    {
                        _snprintf(acText, 200, "PATHING SYSTEM HAS NO LOW PATH");
                        DEBUGTEXT_RIGHT(acText);
                    }
                }
                else
                {
                    _snprintf(acText, 200, "NO PATHING SYSTEM");
                    DEBUGTEXT_RIGHT(acText);
                }
            }
            else
            {
                _snprintf(acText, 200, "NO BASE PROCESS");
                DEBUGTEXT_RIGHT(acText);
            }
        }
        else
        {
            _snprintf(acText, 200, "NO PATHING DATA FOR REF");
            DEBUGTEXT_RIGHT(acText);
        }
        break;
    }
    case 0:
    {
        const char* apszDays[7] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };
        sprintf(acText, "Day of the Week %s", apszDays[appCalendar.GetDayOfTheWeek()]);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Date %d/%d/%d", appCalendar.GetMonth(), (SInt32)appCalendar.GetDay(), appCalendar.GetYear());
        DEBUGTEXT_LEFT(acText);
        float fHour = appCalendar.GetHour();
        SInt8 cHour = (SInt8)(SInt32)fHour;
        double dMinutes = (fHour - cHour) * 60.0;
        SInt8 cMinute = (SInt8)(SInt32)dMinutes;
        sprintf(acText, "Time %d:%02d:%02d", (SInt32)cHour, (SInt32)cMinute, (SInt32)(SInt8)(SInt32)((dMinutes - cMinute) * 60.0));
        DEBUGTEXT_LEFT(acText);
        float fSeconds = (float)(appTimer.GetTime() / 1000.0);
        SInt8 cHours = (SInt8)(SInt32)(fSeconds / 3600.0);
        float fMinutes = fmod((double)(float)(fSeconds / 60.0), 60.0);
        SInt8 cMinutes = (SInt8)(SInt32)fMinutes;
        float fSecs = fmod((double)fSeconds, 60.0);
        SInt8 cSecs = (SInt8)(SInt32)fSecs;
        sprintf(acText, "GamePlay %d:%02d:%02d.%02d (%0.2f)", (SInt32)cHours, (SInt32)cMinutes, (SInt32)cSecs,
            (SInt32)((fSeconds - (SInt32)fSeconds) * 100.0), appTimer.GetSeconds());
        DEBUGTEXT_LEFT(acText);
        if (pPlayer)
        {
            NiPoint3 kPos = pPlayer->GetLocationOnReference();
            TESObjectCELL* pCell = tes->GetInterior();
            TESWorldSpace* pWorld = 0;
            if (!pCell)
            {
                pWorld = tes->GetWorldSpace();
                pCell = pDataHandler->GetCellFromWorldCoord(kPos.x, kPos.y, pWorld, 0);
            }
            if (pCell)
            {
                if (pCell->GetInterior())
                    sprintf(acText, "PC Cell %s", tes->GetInterior()->GetFormEditorID());
                else
                    sprintf(acText, "PC Cell %s: %d %d ", pCell->GetFormEditorID(), pCell->GetDataX(), pCell->GetDataY());
                DEBUGTEXT_LEFT(acText);
                BSStringT<char> kName;
                if (pWorld)
                    pWorld->GetMapNameForLocation(kName, kPos);
                else
                {
                    const char* pcName = pCell->cFullName.m_data;
                    if (!pcName)
                        pcName = "";
                    kName.Set(pcName, 0);
                }
                sprintf(acText, "Map Name: %s ", kName.GetLength() ? kName.m_data : "UNKNOWN");
                DEBUGTEXT_LEFT(acText);
            }
        }
        TESObjectREFR* pRef = Main::pDebugTextReference;
        if (!pRef)
            break;
        NiPoint3 kRefPos = pRef->GetLocationOnReference();
        DEBUGTEXT_RIGHT(pRef->GetFullName());
        if (pRef->IsActor())
        {
            sprintf(acText, "Heading %0.2f", ((MobileObject*)pRef)->GetHeading() * 57.2957763671875);
            DEBUGTEXT_RIGHT(acText);
        }
        sprintf(acText, "Pos: %.0f %.0f %.0f", kRefPos.x, kRefPos.y, kRefPos.z);
        DEBUGTEXT_RIGHT(acText);
        if (pRef->Get3D())
        {
            NiNode* pBip = (NiNode*)NiObject::DynamicCast(&NiNode::ms_RTTI,
                (NiObject*)BSUtilities::GetObjectByName(pRef->Get3D(), "Bip01"));
            if (pBip)
            {
                NiPoint3 kBip = pBip->GetWorldTranslate();
                sprintf(acText, "%s Pos: %.0f %.0f %.0f", pBip->GetName(), kBip.x, kBip.y, kBip.z);
                DEBUGTEXT_RIGHT(acText);
            }
        }
        NiAVObject* pCamera = Main::spWorldRoot->GetFirstChildOutOfLine();
        if (pCamera)
        {
            NiPoint3 kCamera = pCamera->GetWorldTranslate();
            sprintf(acText, "%s: %.0f %.0f %.0f", pCamera->GetName(), kCamera.x, kCamera.y, kCamera.z);
            DEBUGTEXT_RIGHT(acText);
        }
        if (pRef->GetParentCell())
        {
            TESObjectCELL* pRefCell = pRef->GetParentCell();
            sprintf(acText, "Cell %s: %d %d", pRefCell->GetFormEditorID(), pRef->GetParentCell()->GetDataX(),
                pRef->GetParentCell()->GetDataY());
            DEBUGTEXT_RIGHT(acText);
        }
        if (!pActor || (pActor->GetFormFlags() >> 11) & 1 || (pActor->GetFormFlags() >> 5) & 1)
            break;
        sprintf(acText, "Level %d", pActor->GetCurrentProccesType());
        DEBUGTEXT_RIGHT(acText);
        if (pActor->GetCurrentPackage())
        {
            if (pActor->GetCurrentPackage()->GetFormEditorIDLength())
                sprintf(acText, "Package %s (%s)", pActor->GetCurrentPackageType(),
                    pActor->GetCurrentPackage()->GetFormEditorID());
            else
                sprintf(acText, "Package %s", pActor->GetCurrentPackageType());
        }
        else
            sprintf(acText, "Package NONE");
        DEBUGTEXT_RIGHT(acText);
        UInt32 uiProcedure = pActor->GetCurrentAIProcess()->GetProcedureIndexPackingRunning();
        if (pActor->GetCurrentPackage() && pActor->GetCurrentPackage()->ePROCEDURE_TYPE != PACKAGE_PROCEDURE_NONE)
            sprintf(acText, "Procedure Current Pack %s",
                g_apszProcedureNames[Procedure_Action[pActor->GetCurrentPackage()->ePROCEDURE_TYPE][uiProcedure]]);
        else
            sprintf(acText, "Procedure Current Pack %s", "None");
        DEBUGTEXT_RIGHT(acText);
        TESPackage* pEditor = pActor->GetPackageSetAsPcurrent();
        if (pEditor && !pEditor->GetIsCreated() && pEditor->GetFormEditorIDLength())
            sprintf(acText, "Current Editor Package %s", pEditor->GetFormEditorID());
        else if (pActor->GetExtra()->GetPackageExtra())
        {
            pEditor = pActor->GetExtra()->GetPackageExtra();
            if (pEditor->GetFormEditorID())
                sprintf(acText, "Current Editor Package %s", pEditor->GetFormEditorID());
        }
        else
            sprintf(acText, "Current Editor Package NONE");
        DEBUGTEXT_RIGHT(acText);
        if (pEditor && pEditor->ePROCEDURE_TYPE != PACKAGE_PROCEDURE_NONE)
            sprintf(acText, "Procedure Editor Pack %s",
        g_apszProcedureNames[Procedure_Action[pEditor->ePROCEDURE_TYPE][pActor->GetCurrentAIProcess()->iCurrentProcedureIndex]]);
        else
            sprintf(acText, "Procedure Editor Pack  %s", "None");
        DEBUGTEXT_RIGHT(acText);
        sprintf(acText, "Actor Health %.02f", pActor->GetActorFloatValue(ActorValue::HEALTH));
        DEBUGTEXT_RIGHT(acText);
        if (pActor->GetHeadingTarget())
        {
            BaseProcess* pProcess = pActor->GetCurrentAIProcess();
            UInt32 uiTarget = pActor->GetHeadingTarget()->GetFormID();
            sprintf(acText, "Heading Target: %s (%08X), (%s)", pActor->GetHeadingTarget()->GetFullName(), uiTarget,
                pProcess->GetCurrentHeadTrackTypeString());
        }
        else
            sprintf(acText, "Heading Target: (none) (%s)", pActor->GetCurrentAIProcess()->GetCurrentHeadTrackTypeString());
        DEBUGTEXT_RIGHT(acText);
        BaseProcess* pStopProcess = pActor->GetCurrentAIProcess();
        if (pStopProcess && pStopProcess->GetMovementStoped())
        {
            sprintf(acText, " Movement is stopped");
            DEBUGTEXT_RIGHT(acText);
        }
        break;
    }
    case 1:
    {
        TESObjectREFR* pRef = Main::pDebugTextReference;
        if (pRef && pRef->GetAnimation())
        {
            DEBUGTEXT_LEFT(Main::pDebugTextReference->GetFullName());
            if (pActor && !pActor->GetCurrentAIProcess()->GetProcessLevel())
            {
                acText[0] = 0;
                DEBUGTEXT_APPEND_MOVEMENT(acText, pActor->GetCurrentAIProcess()->GetMoveMode());
                if (pActor->GetHorse())
                {
                    strcat(acText, " Horse '");
                    strcat(acText, pActor->GetHorse()->GetFullName());
                    strcat(acText, "' ");
                    DEBUGTEXT_APPEND_MOVEMENT(acText, pActor->GetHorse()->GetCurrentAIProcess()->GetMoveMode());
                }
                if (pActor->GetAnimAction() != ANIM_ACTION_NONE)
                {
                    strcat(acText, " ACTION-> ");
                    strcat(acText, g_apszAnimActionNames[pActor->GetAnimAction()]);
                }
                const char* apszStates[11] = { "OnGround", "Jumping", "InAir", "Climbing", "Flying", "Swimming",
                    "Projectile", "UserState2", "UserState3", "UserState4", "UserState5" };
                bhkCharacterController* pController = pActor->GetCharController();
                if (pController)
                {
                    strcat(acText, " HK_STATE-> ");
                    strcat(acText, apszStates[pController->getState()]);
                }
                DEBUGTEXT_LEFT(acText[0] ? acText : "");
                HighProcess* pHigh = (HighProcess*)pActor->GetCurrentAIProcess();
                if (pHigh->GetBoneLOD())
                    sprintf(acText, "BoneLOD %d of %d", pHigh->GetLastBoneLODIndex(), pHigh->GetBoneLOD()->GetNumberOfBoneLODs());
                else
                    sprintf(acText, "BoneLOD NONE");
                DEBUGTEXT_LEFT(acText);
            }
            SInt32 iPasses = 1;
            if (Main::pDebugTextReference == (TESObjectREFR*)pPlayer && !pPlayer->spInventoryPC)
                iPasses = 2;
            do
            {
                Animation* pAnim;
                if (Main::pDebugTextReference == (TESObjectREFR*)pPlayer)
                {
                    if (pPlayer->spInventoryPC)
                    {
                        strcpy(acText, "Inventory PC");
                        pAnim = pPlayer->GetInventoryAnimation();
                    }
                    else
                    {
                        sprintf(acText, "%s Person", iPasses == 2 ? "1st" : "3rd");
                        pAnim = pPlayer->GetAnimation(iPasses == 2);
                    }
                    DEBUGTEXT_LEFT(acText);
                }
                else
                    pAnim = Main::pDebugTextReference->GetAnimation();
                for (UInt32 i = 0; i < 5; i++)
                {
                    BSAnimGroupSequence* pSequence = (BSAnimGroupSequence*)pAnim->GetCurrentSequence((ANIM_GROUP_SECTION)i);
                    if (pSequence)
                    {
                        UInt16 usGroup = pAnim->GetGroup((ANIM_GROUP_SECTION)i);
                        sprintf(acText, "%s -> %s/%s/%s, Count: %d", animGroupSectionNames[i],
                            animMoveInfo[TESAnimGroup::GetMove(usGroup)],
                            animWeaponInfo[TESAnimGroup::GetWeapon(usGroup)],
                            animGroupInfo[TESAnimGroup::GetType(usGroup)].pName, pSequence->GetArraySize());
                        DEBUGTEXT_LEFT(acText);
                    }
                }
                NiPoint3 kDelta = NiPoint3::ZERO;
                SInt32 iSpeed = 0;
                if (pActor)
                {
                    float fSpeed;
                    if ((UInt32)(TESAnimGroup::GetType(pAnim->GetGroup(AGS_LOWER_BODY)) - 7) <= 3)
                    {
                        if (pActor->GetCurrentAIProcess()->GetMoveMode() & 0x800)
                            fSpeed = pActor->GetSwimRunSpeed();
                        else if (pActor->GetCurrentAIProcess()->GetMoveMode() & 0x2000)
                            fSpeed = pActor->GetFlySpeed();
                        else
                            fSpeed = pActor->GetRunSpeed();
                    }
                    else if (pActor->GetCurrentAIProcess()->GetMoveMode() & 0x800)
                        fSpeed = pActor->GetSwimWalkSpeed();
                    else if (pActor->GetCurrentAIProcess()->GetMoveMode() & 0x2000)
                        fSpeed = pActor->GetFlySpeed();
                    else
                        fSpeed = pActor->GetWalkSpeed();
                    iSpeed = (SInt32)fSpeed;
                }
                UInt16 usGroup = pAnim->GetGroup(AGS_LOWER_BODY);
                pAnim->GetDelta(&kDelta, (Actor*)Main::pDebugTextReference, false, false);
                float fMove = pAnim->GetMoveSpeed();
                float fAttack = pAnim->GetAttackSpeed();
                float fTime = pAnim->GetTime();
                sprintf(acText, "time %.2f move %.1f attack %.1f speed %d/%d delta %.1f", fTime, fMove, fAttack,
                    (SInt32)pAnim->GetGroupSpeed(usGroup), iSpeed, kDelta.Length());
                DEBUGTEXT_LEFT(acText);
                for (BSAnimGroupSequence* pSequence = pAnim->GetFirstActiveSequence(); pSequence;
                     pSequence = pAnim->GetNextActiveSequence(pSequence))
                {
                    NiControllerSequence::InterpArrayItem* pItem =
                        pSequence->m_pkInterpArray;
                    NiBlendInterpolator* pBlend = pItem->m_pkBlendInterp;
                    float fEase = -1.0f;
                    if (pBlend && pItem->m_ucBlendIdx < pBlend->GetArraySize())
                        fEase = pBlend->GetEaseSpinner(pItem->m_ucBlendIdx);
                    float fAnimTime = pAnim->GetTime();
                    const char* pcState = g_apszSequenceStateNames[pSequence->GetState()];
                    const char* pcName = pSequence->GetName();
                    const char* pcCycle = g_apszCycleTypeNames[pSequence->GetCycleType()];
                    if (pSequence->GetScaledTime(fAnimTime) == -NI_INFINITY)
                        sprintf(acText, "'%s' time -INF/%.2f state %s/%s ease %.2f", pcName, GetDuration(pSequence),
                            pcState, pcCycle, fEase);
                    else
                    {
                        fAnimTime = pAnim->GetTime();
                        sprintf(acText, "'%s' time %.2f/%.2f state %s/%s ease %.2f", pcName,
                            pSequence->GetScaledTime(fAnimTime), GetDuration(pSequence), pcState, pcCycle, fEase);
                    }
                    DEBUGTEXT_LEFT(acText);
                }
            } while (--iPasses);
        }
        if (pActor || !Main::pDebugTextReference)
            break;
        TESObjectREFR* pControlled = Main::pDebugTextReference;
        for (SInt32 iRoot = 0; iRoot < 2; iRoot++)
        {
            NiControllerManager* pManager;
            if (!iRoot)
            {
                if (!(NiNode*)pControlled->Get3D() || !((NiNode*)pControlled->Get3D())->GetAt(0)
                    || !((NiNode*)pControlled->Get3D())->GetAt(0)->GetControllers())
                    continue;
                pManager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI,
                    ((NiNode*)pControlled->Get3D())->GetAt(0)->GetControllers());
            }
            else
            {
                NiNode* pRoot = (NiNode*)pControlled->Get3D();
                pManager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI,
                    pRoot ? (NiTimeController*)pRoot->GetControllers() : 0);
            }
            if (!pManager)
                continue;
            for (UInt32 i = 0; i < pManager->m_kSequenceArray.GetSize(); i++)
            {
                BSAnimGroupSequence* pSequence = (BSAnimGroupSequence*)(NiControllerSequence*)
                    pManager->m_kSequenceArray.GetAt(i);
                if (!pSequence || !pSequence->GetState())
                    continue;
                if (pSequence->GetScaledTime(fCellAppTime) == -NI_INFINITY)
                    sprintf(acText, "'%s' time -INF/%.2f state %s/%s", pSequence->GetName(),
                        pSequence->GetEndKeyTime() - pSequence->GetBeginKeyTime(),
                        g_apszSequenceStateNames[pSequence->GetState()], g_apszCycleTypeNames[pSequence->GetCycleType()]);
                else
                    sprintf(acText, "'%s' time %.2f/%.2f state %s/%s", pSequence->GetName(),
                        pSequence->GetScaledTime(fCellAppTime), pSequence->GetEndKeyTime() - pSequence->GetBeginKeyTime(),
                        g_apszSequenceStateNames[pSequence->GetState()], g_apszCycleTypeNames[pSequence->GetCycleType()]);
                DEBUGTEXT_LEFT(acText);
            }
            DEBUGTEXT_LEFT("");
        }
        break;
    }
    case 30:
        if (pPathBuilder)
            pPathBuilder->DisplayBackgroundBuildDebugText(iLine, &iYLeft, &iYRight);
        break;
    case 4:
        if (pExteriorCellLoader)
            pExteriorCellLoader->DisplayBackgroundExteriorLoadDebugText(iLine, &iYLeft, &iYRight);
        break;
    case 2:
        pModelLoader->DisplayBackgroundLoadDebugText(iLine, &iYLeft, &iYRight, false);
        break;
    case 3:
        pModelLoader->DisplayBackgroundLoadDebugText(iLine, &iYLeft, &iYRight, true);
        break;
    case 5:
        Script::DisplayDebugText(iLine, &iYLeft, &iYRight);
        Script::ClearAllProfilerTimers();
        if ((MenuConsole::Instance(true)->IsVisible() > 0))
            return;
        break;
    case 6:
        CombatController::DisplayDebugText(Main::pDebugTextReference, iLine, &iYLeft, &iYRight);
        break;
    case 8:
        MagicSystem::DisplayDebugText(Main::pDebugTextReference, iLine, &iYLeft, &iYRight);
        break;
    case 9:
        PrintActorInfo((Actor*)Main::pDebugTextReference, iLine, &iYLeft, &iYRight);
        break;
    case 10:
        PlayerCharacter::DisplayDebugText(iLine, &iYLeft, &iYRight);
        break;
    case 7:
        TESCombatStyle::DisplayDebugText(Main::pDebugTextReference, iLine, &iYLeft, &iYRight);
        break;
    case 11:
        AudioManager::DisplayDebugText(pAudioManager, iLine, &iYLeft, &iYRight);
        break;
    case 29:
        TESSaveLoadGame::DisplayDebugText(Main::pDebugTextReference, iLine, &iYLeft, &iYRight);
        break;
    case 13:
    {
        UInt32 uiGeometry, uiGeometryPasses, uiTris, uiPasses, uiTriPasses, uiQueueMem, uiOcclusionGeometry;
        UInt32 uiOcclusionTris, uiOcclusionLoops, uiBoundLoops, uiSunWaitFrames;
        GetAccumulatorStats(&uiGeometry, &uiGeometryPasses, &uiTris, &uiPasses, &uiTriPasses, &uiQueueMem,
            &uiOcclusionGeometry, &uiOcclusionTris, &uiOcclusionLoops, &uiBoundLoops, &uiSunWaitFrames);
        BSShaderAccumulator* pAccumulator = BSShaderManager::GetAccumulator();
        UInt32 uiRenderedMem = g_uiDepthStencilMemory + g_renderedTextureMemory;
        UInt32 uiSourceMem = g_sourceTextureMemory;
        sprintf(acText, "Geometry %d (%d)", uiGeometry, uiGeometryPasses);
        DEBUGTEXT_LEFT(acText);
        float fRatio = uiGeometry ? (float)uiTris / (float)uiGeometry : 0.0f;
        sprintf(acText, "Tri %d  : %.2f", uiTris, fRatio);
        DEBUGTEXT_LEFT(acText);
        fRatio = uiGeometry ? (float)uiPasses / (float)uiGeometry : 0.0f;
        sprintf(acText, "Pass %d  : %.2f", uiPasses, fRatio);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "TriPasses %d", uiTriPasses);
        DEBUGTEXT_LEFT(acText);
        float fQueue = (float)uiQueueMem * 0.0009765625;
        sprintf(acText, "QueueMem %.2f kb", fQueue);
        DEBUGTEXT_LEFT(acText);
        float fRendered = (float)uiRenderedMem * 9.5367431640625e-07;
        float fSource = (float)uiSourceMem * 9.5367431640625e-07;
        sprintf(acText, "TextureMem S %.2f + R %.2f = T %.2f Mb", fSource, fRendered, fSource + fRendered);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Occlusion Geom: %d , %d tri , %d wait loops", uiOcclusionGeometry, uiOcclusionTris,
            uiOcclusionLoops);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Sun Occlusion Wait Frames: %d", uiSunWaitFrames);
        DEBUGTEXT_LEFT(acText);
        if (pAccumulator)
        {
            sprintf(acText, "Sun Occlusion Pixels: %d", pAccumulator->uiSunPixelCount);
            DEBUGTEXT_LEFT(acText);
        }
        sprintf(acText, "Bound Volume Occlusion Wait Loops: %d", uiBoundLoops);
        DEBUGTEXT_LEFT(acText);
        if (pAccumulator && Main::pDebugTextReference && Main::pDebugTextReference->IsActor() && Main::pDebugTextReference != (TESObjectREFR*)pPlayer)
        {
            sprintf(acText, "Bound Volume Occlusion Pixels: %d", pAccumulator->GetBoundVolumePixelCount(Main::pDebugTextReference->GetFormID()));
            DEBUGTEXT_LEFT(acText);
        }
        UInt16 usLights = (UInt16)BSShaderManager::GetShadowSceneNode(0)->lLightList.m_uiCount;
        sprintf(acText, "Active Lights: %d / %d", (UInt16)BSShaderManager::GetShadowSceneNode(0)->GetActiveLightCount(),
            usLights);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Grass : %i g, %i i", g_uiGrassGeometryCount, g_iShaderVertexUsed);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "DistantLOD : %i g, %i i", g_uiDistantLODGeometryCount, g_iDistantLODVertexUsed);
        DEBUGTEXT_LEFT(acText);
        break;
    }
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    {
        SInt32 iPage = iDebugText.uValue.i - 14;
        sprintf(acText, "SOURCE TEXTURES: PAGE %d", iPage + 1);
        DEBUGTEXT_LEFT(acText);
        if (g_usDebugFrameCount || (MenuConsole::Instance(true)->IsVisible() > 0))
            break;
        NiTexture* apTextures[200];
        memset(apTextures, 0, sizeof(apTextures));
        for (NiTexture* pTexture = NiTexture::GetListHead(); pTexture; pTexture = pTexture->GetListNext())
        {
            if (!NiRTTI::IsObjectOfRTTIType(&NiSourceTexture::ms_RTTI, pTexture))
                continue;
            NiTexture::RendererData* pData = pTexture->GetRendererData();
            if (!pData || (!bShowMenuTextureUse.uValue.b && MenuConsole::IsMenuTexture((NiSourceTexture*)pTexture)))
                continue;
            SInt32 iSlot = -1;
            for (SInt32 i = 0; i < 200; i++)
            {
                NiTexture* pOther = apTextures[i];
                if (!pOther)
                {
                    iSlot = i;
                    break;
                }
                if (pOther->m_pkRendererData
                    && ((NiDX9SourceTextureData*)pOther->GetRendererData())->m_uiMemorySize < ((NiDX9SourceTextureData*)pData)->m_uiMemorySize)
                {
                    iSlot = i;
                    break;
                }
            }
            if (iSlot == -1)
                continue;
            for (SInt32 i = 199; i > iSlot; i--)
                apTextures[i] = apTextures[i - 1];
            apTextures[iSlot] = pTexture;
        }
        for (SInt32 i = iPage * 20; i < iPage * 20 + 20; i++)
        {
            NiSourceTexture* pTexture = (NiSourceTexture*)apTextures[i];
            if (!pTexture)
                continue;
            const char* pcName = pTexture->GetFilename();
            NiTexture::RendererData* pData = pTexture->GetRendererData();
            if (pcName)
            {
                SInt32 iLength = strlen(pcName);
                if (iLength > 25)
                    pcName += iLength - 25;
            }
            sprintf(acText, "%d: %s, %dx%d, %dkb", i + 1, pcName, pTexture->GetWidth(), pTexture->GetHeight(),
                ((NiDX9SourceTextureData*)pData)->m_uiMemorySize >> 10);
            DEBUGTEXT_LEFT(acText);
        }
        break;
    }
    case 24:
    {
        ProfileAverager* pProfiler = g_pProfileAverager;
        if (!pProfiler)
        {
            sprintf(acText, "PROFILER NOT ENABLED");
            DEBUGTEXT_LEFT(acText);
            break;
        }
        sprintf(acText, "PROFILER(AVE/%d FRAMES)", 60);
        DEBUGTEXT_LEFT(acText);
        if (g_usDebugFrameCount || (MenuConsole::Instance(true)->IsVisible() > 0))
            break;
        pProfiler->BuildAverageTree();
        AverageEntry* pRoot = pProfiler->spRoot;
        if (pRoot)
            pRoot->Print(iYLeft, iLine, pRoot->GetTime(), "");
        break;
    }
    case 25:
    {
        ProfileAverager* pProfiler = g_pProfileAverager;
        if (!pProfiler)
        {
            sprintf(acText, "PROFILER(MAX) NOT ENABLED");
            DEBUGTEXT_LEFT(acText);
            break;
        }
        sprintf(acText, "PROFILER(MAX/%d FRAMES)", 300);
        DEBUGTEXT_LEFT(acText);
        if (g_usDebugFrameCount || (MenuConsole::Instance(true)->IsVisible() > 0))
            break;
        ProfileEntry* pFrame = pProfiler->GetMaxFrame();
        NiPointer<AverageEntry> spRoot = new AverageEntry("Root", 0);
        AverageEntry* pRoot = spRoot;
        pRoot->Accumulate(pFrame);
        pRoot->SortChildren();
        pRoot->CreateOtherEntry();
        pRoot->Print(iYLeft, iLine, pRoot->GetTime() ? pRoot->GetTime() : 1, "");
        break;
    }
    case 26:
    {
        sprintf(acText, "HEAP STATS");
        DEBUGTEXT_LEFT(acText);
        if (g_usDebugFrameCount || (MenuConsole::Instance(true)->IsVisible() > 0))
            break;
        MemoryHeap::Stats kStats;
        g_formHeap.GetStats(&kStats, true);
        UInt32 uiHeapKB = kStats.uiHeapSize >> 10;
        if (!uiHeapKB)
            uiHeapKB = 1;
        sprintf(acText, "Mem heap size: %d kb", uiHeapKB);
        DEBUGTEXT_LEFT(acText);
        SInt32 iBlocksKB = (SInt32)kStats.uiCurrentSize / 1024;
        UInt32 uiBlocksKB = iBlocksKB;
        if (!uiBlocksKB)
            uiBlocksKB = 1;
        sprintf(acText, "Mem used for blocks: %d kb, %d%%", uiBlocksKB, (UInt32)(iBlocksKB * 100) / uiHeapKB);
        DEBUGTEXT_LEFT(acText);
        SInt32 iKB = (SInt32)kStats.uiMaxCurrentSize / 1024;
        sprintf(acText, "High mem allocated: %d kb, %d%%", iKB, (UInt32)(iKB * 100) / uiHeapKB);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Used blocks: %d", kStats.uiBlockCount);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Free blocks: %d", kStats.uiFreeCount);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Max free blocks: %d", kStats.uiMaxFreeCount);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Blocks over heap: %d", kStats.iAllocCount);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Mem over heap: %d kb", kStats.iAllocatedSize / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "High mem over heap: %d kb", kStats.iPeakSize / 1024);
        DEBUGTEXT_LEFT(acText);
        iKB = (SInt32)kStats.uiFreeBytes / 1024;
        sprintf(acText, "Free blocks mem: %d kb, %d%%", iKB, (UInt32)(iKB * 100) / uiBlocksKB);
        DEBUGTEXT_LEFT(acText);
        iKB = (SInt32)kStats.uiUsedBytes / 1024;
        sprintf(acText, "Used block mem: %d kb, %d%%", iKB, (UInt32)(iKB * 100) / uiBlocksKB);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Largest free block size: %d kb", kStats.iLargestFree / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Largest used block size: %d kb", kStats.iLargestUsed / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Class overhead: %d kb", (SInt32)kStats.uiHeaderBytes / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Free list overhead: %d kb", (SInt32)kStats.uiFreeListBytes / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Mem debug overhead: %d kb", (SInt32)kStats.uiReserved3C / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Mem used (System): %d kb", (SInt32)kStats.uiUsedPhys / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Mem total (System): %d kb", (SInt32)kStats.uiTotalPhys / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "High mem used (System): %d kb", (SInt32)kStats.uiPeakUsedPhys / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Mem used by pools: %d kb", (SInt32)kStats.uiPoolBytes / 1024);
        DEBUGTEXT_LEFT(acText);
        break;
    }
    case 27:
        sprintf(acText, "MEMCONTEXT");
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "NOT ENABLED");
        DEBUGTEXT_LEFT(acText);
        break;
    case 28:
        sprintf(acText, "SYSTEM MEMCONTEXT");
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "NOT ENABLED");
        DEBUGTEXT_LEFT(acText);
        break;
    case 32:
    {
        sprintf(acText, "MEM INFO");
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Game not compiled with MEM_DEBUG.");
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1);
        iYLeft = iLine * 10;
        UInt32 uiCount = tes->GetExteriorBufferSize();
        SInt32 iUsed = 0;
        for (UInt32 i = 0; i < uiCount; i++)
        {
            if (tes->pExteriorBuffer[i])
                iUsed++;
        }
        sprintf(acText, "Exterior Cell Buffer");
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1);
        sprintf(acText, "%i", iUsed);
        DEBUGTEXT_VALUE(acText);
        uiCount = TES_GetInteriorCellBufferSize();
        iUsed = 0;
        for (UInt32 i = 0; i < uiCount; i++)
        {
            if (tes->pInteriorBuffer[i])
                iUsed++;
        }
        sprintf(acText, "Interior Cell Buffer");
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1);
        sprintf(acText, "%i", iUsed);
        DEBUGTEXT_VALUE(acText);
        iYLeft += iLine;
        SInt32 iNonActors = 0;
        SInt32 iHigh = 0;
        SInt32 iCombat = 0;
        for (BSSimpleList<MobileObject*>* pNode = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); pNode; pNode = pNode->m_pkNext)
        {
            Actor* pMobile = (Actor*)pNode->m_item;
            if (!pMobile)
                continue;
            if (!pMobile->IsActor())
                iNonActors++;
            else
            {
                iHigh++;
                if (pMobile->IsInCombat(true))
                    iCombat++;
            }
        }
        sprintf(acText, "High Actors");
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1);
        sprintf(acText, "%i", iHigh);
        DEBUGTEXT_VALUE(acText);
        ReferenceProcessList* pMiddleHigh = g_processManager.GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH);
        sprintf(acText, "Middle High Actors");
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1);
        SInt32 iMiddleHigh = (pMiddleHigh->GetHead())->ItemsInList();
        sprintf(acText, "%i", iMiddleHigh);
        DEBUGTEXT_VALUE(acText);
        sprintf(acText, "Combat Actors");
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1);
        sprintf(acText, "%i", iCombat);
        DEBUGTEXT_VALUE(acText);
        sprintf(acText, "Non-Actor Mobile Objects");
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1);
        sprintf(acText, "%i", iNonActors);
        DEBUGTEXT_VALUE(acText);
        break;
    }
    default:
        break;
    }

    SInt32 iLeftEnd = iYLeft;
    SInt32 iRightEnd = iYRight;
    for (; iYLeft < g_iDebugLeftEnd; iYLeft += iLine)
        Interface::Print("", (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1);
    g_iDebugLeftEnd = iLeftEnd;
    for (; iYRight < g_iDebugRightEnd; iYRight += iLine)
        Interface::Print("", (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iYRight, 3, -1);
    g_iDebugRightEnd = iRightEnd;
}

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

// The frame time.
// GLOBAL PC1.2.1 0x00B3BD00 XB1.2.1 0x82AF34FC PC1.2 0x00B3BD00 PC1.1 0x00AFE438 PC1.0 0x00AE4C60 XB1.0 ?. Name src: inferred
extern ProcessLists g_processManager;
extern SettingT<INISettingCollection> fLODFadeOutObjectMultComplex;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiCamera* Main::WorldRootCamera()
{
    return spWorldRoot->GetCamera();
}

#ifdef VIBLIVION
// With the render thread idle, before Swap (RenderThread.h).
static void RunHeldFrameWork()
{
    if (g_bIOPostProcessDeferred)
        ((IOManager*)pIOManager)->UpdateQueue();  // clears the flag
    GrassRunDeferredUpdate();
}
#endif

#ifdef XENON
// Exit to the dashboard: requested, and launched once the confirmation finishes. Names unknown.
// GLOBAL PC1.2.1 - XB1.2.1 0x82AF12BB PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bExitToDashboard;
// GLOBAL PC1.2.1 - XB1.2.1 0x82AF12BA PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bLaunchDashboard;
// Status of the dashboard confirmation (ERROR_IO_PENDING while it is up).
// GLOBAL PC1.2.1 - XB1.2.1 0x82AF0444 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern UInt32 g_uiDashboardRequestStatus;
// Cleared before each pad poll.
// GLOBAL PC1.2.1 - XB1.2.1 0x82A85C50 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern UInt32 g_auiPadFrameState[2];
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0040D800 XB1.2.1 0x82117278 PC1.2 0x0040D7D0 PC1.1 0x0040D390 PC1.0 0x0040D4C0 XB1.0 ?.
void Main::OnIdle()
{
    // GLOBAL PC1.2.1 0x00B3341C XB1.2.1 ? PC1.2 0x00B3341C PC1.1 0x00AEAD3A PC1.0 0x00AD542A XB1.0 ?. Name src: inferred
    static bool g_bForceBoneScale;
    bhkWorld::SetPickCountOverride(Interface::GetMenuMode());
    if (Interface::GetMenuMode())
    {
        if (g_bForceBoneScale)
        {
            ReferenceProcessList* phighList = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH);
            for (BSSimpleList<MobileObject*>* pmobList = phighList->GetHead(); pmobList;
                 pmobList = pmobList->m_pkNext)
            {
                if (pmobList->IsEmpty())
                    break;
                Actor* pActor = (Actor*)pmobList->m_item;
                if (!pActor->GetCurrentProccesType() && pActor->Get3D())
                    ((MiddleHighProcess*)pActor->GetCurrentAIProcess())->ForceBoneScale();
            }
            ((MiddleHighProcess*)pPlayer->GetCurrentAIProcess())->ForceBoneScale();
        }
        g_bForceBoneScale = false;
    }
    else
        g_bForceBoneScale = true;
#ifdef XENON
    // A pending exit to the dashboard only draws blank frames until the confirmation finishes.
    if (g_bExitToDashboard)
    {
        Main::bMenuBGHasMenus = true;
        if (g_uiDashboardRequestStatus != ERROR_IO_PENDING)
        {
            if (g_bLaunchDashboard)
                XLaunchNewImage(XLAUNCH_KEYWORD_DASH, 0);
            g_bExitToDashboard = false;
            g_bLaunchDashboard = false;
        }
        if (g_bLaunchDashboard)
        {
            BSRenderedTexture::Start(7, 0);
            EndAndDisplayFrame();
            return;
        }
    }
    // The file cache reads ahead only while menus that allow it are up.
    if (Interface::GetMenuMode() && Interface::AllowFileCaching() && !XNotifyListener::Instance()->XUIIsUp())
    {
        if (pXFileCache->eState == XFileCache::ePaused)
            pXFileCache->eState = XFileCache::eRunning;
    }
    else if (pXFileCache->eState == XFileCache::eRunning)
        pXFileCache->eState = XFileCache::ePaused;
    UpdateMemoryBudget();
#else
    SleepManager::RunSleep();
#endif
    Main::iFrameCounter++;
#ifdef XENON // the game clock stops while system UI is up
    if (!XNotifyListener::Instance()->XUIIsUp())
#endif
    {
#ifdef VIBLIVION
        FpsUnlock::LimitFrame();
        appTimer.UpdateHiRes();
        bhkWorld::SetDeltaTime(appTimer.fDelta, Main::bSceneIsComplex);
        FpsUnlock::FrameStats(appTimer.fDelta, bhkWorld::QSteps());
        FpsUnlock::HarnessTick();
        FpsUnlock::ProfMark(0);  // frame start
#else
        appTimer.Update(GetTickCount());
        bhkWorld::SetDeltaTime(appTimer.fDelta, Main::bSceneIsComplex);
#endif
        Repro::Update();
    }
#ifdef VIBLIVION_OBSE
    OBSEHooks::OnFrame();  // OBSE's main loop hook
#endif
#ifdef XENON  // pad polling takes the frame time
    g_auiPadFrameState[0] = 0;
    g_auiPadFrameState[1] = 0;
    pControls->Poll(appTimer.fDelta, false, true);
#else
    pControls->Poll();
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    pModelLoader->PumpQueue();
#else
    // 1.2 change: the IO manager's post-process queue replaces the model loader pump.
#ifdef VIBLIVION
    g_bIOFrameStart = true;
#endif
    ((IOManager*)pIOManager)->UpdateQueue();
#ifdef VIBLIVION
    g_bIOFrameStart = false;
#endif
#endif
#ifdef VIBLIVION
    FpsUnlock::ProfMark(1);  // io: IOManager post-process queue
#endif

    if (Main::bSceneIsComplex)
    {
        NiBSLODNode::fLODFadeOutObjectMult = fLODFadeOutObjectMultComplex.uValue.f;
        NiBSLODNode::fLODFadeOutItemMult = fLODFadeOutItemMultComplex.uValue.f;
        NiBSLODNode::fLODFadeOutActorMult = fLODFadeOutActorMultComplex.uValue.f;
    }
    else if (tes->GetWorldSpace()
        && tes->GetWorldSpace()->GetParentWorld())
    {
        NiBSLODNode::fLODFadeOutObjectMult = fLODFadeOutObjectMultCity.uValue.f;
        NiBSLODNode::fLODFadeOutItemMult = fLODFadeOutItemMultCity.uValue.f;
        NiBSLODNode::fLODFadeOutActorMult = fLODFadeOutActorMultCity.uValue.f;
    }
    else if (pPlayer && pPlayer->GetParentCell() && pPlayer->GetParentCell()->GetInterior())
    {
        NiBSLODNode::fLODFadeOutObjectMult = fLODFadeOutObjectMultInterior.uValue.f;
        NiBSLODNode::fLODFadeOutItemMult = fLODFadeOutItemMultInterior.uValue.f;
        NiBSLODNode::fLODFadeOutActorMult = fLODFadeOutActorMultInterior.uValue.f;
    }
    else
    {
        NiBSLODNode::fLODFadeOutObjectMult = 1.0f;
        NiBSLODNode::fLODFadeOutItemMult = 1.0f;
        NiBSLODNode::fLODFadeOutActorMult = 1.0f;
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (BSFaceGenManager::GetUseMultiThreading())
    {
        BSFaceGenManager::GetInstance()->ProcessCurrentQueue(); // static called through the instance: GetInstance() still runs
    }
#endif
    SetDeviceThreadMode(3);
    NiCamera* pCamera = Main::WorldRootCamera();
    BSTextureManager* pFactory = BSShaderManager::pTextureManager;
#ifdef VIBLIVION
    // The render thread borrows and returns pool targets until it finishes: the pool is trimmed after the wait.
    if (Interface::GetMenuMode())
        RenderThreadSync();
    bool bRtPoolPending = RenderThreadBusy();
    if (!bRtPoolPending)
#endif
    pFactory->Update(pCamera, Interface::GetMenuMode());

#ifdef XENON
    // While system UI is up the menus are drawn into the background; afterwards it is redrawn without them.
    if (Interface::GetMenuMode() && InterfaceManager::Instance(false, true)->GetMenuMode() != 4
        && (XNotifyListener::Instance()->XUIIsUp()
            || (!Interface::InDialog() && !Interface::IsMenuIDVisible(Interface::eGenericMenu, 0)
                && !Interface::IsMenuIDVisible(Interface::eMessageMenu, 0) && !Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0)))
        && !Interface::IsMenuIDVisible(Interface::eMainMenu, 0) && !Interface::IsConsoleVisible()
        && !Main::bMenuBGReady && Main::bStaticMenuBG)
    {
        RenderMenuBackground();
        if (XNotifyListener::Instance()->XUIIsUp() && Main::spMenuBGTexture)
            RenderMenusIntoBackground();
    }
    else if (XNotifyListener::Instance()->XUIIsUp() && Main::bMenuBGReady && !Main::bMenuBGHasMenus)
    {
        if (Main::spMenuBGTexture)
            RenderMenusIntoBackground();
    }
    else if (Main::bMenuBGReady
        && (!Interface::GetMenuMode() || Interface::IsMenuIDVisible(Interface::eMainMenu, 0) || Interface::InDialog()
            || Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0) || Interface::IsMenuIDVisible(Interface::eMainMenu, 0)
            || Interface::IsConsoleVisible())
        && !pFaderManager->IsFaderActive(FADER_TO_BLACK) && !XNotifyListener::Instance()->XUIIsUp())
    {
        if (Main::spMenuBGTexture)
        {
            BSShaderManager::pTextureManager->ReturnRenderedTexture(Main::spMenuBGTexture);
            Main::spMenuBGTexture = 0;
            if (g_bMenuBGActive)
                g_fMenuBGBlendValue = 0.0f;
            g_bMenuBGActive = false;
        }
        Main::bMenuBGReady = false;
        Main::bMenuBGHasMenus = false;
    }
    else if (Main::bMenuBGReady && !XNotifyListener::Instance()->XUIIsUp() && Main::bMenuBGHasMenus)
    {
        RenderMenuBackground();
        Main::bMenuBGHasMenus = false;
    }
#else
    bool bBackground;
    if (Interface::GetMenuMode() && InterfaceManager::Instance(false, true)->GetMenuMode() != 4 && !Interface::InDialog()
        && !Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0) && !Interface::IsMenuIDVisible(Interface::eMainMenu, 0)
        && !Interface::IsMenuIDVisible(Interface::eGenericMenu, 0) && !Interface::IsMenuIDVisible(Interface::eMessageMenu, 0) && !Interface::IsConsoleVisible())
    {
        if (!Main::bMenuBGReady)
        {
            if (Main::bStaticMenuBG)
                RenderMenuBackground();
            bBackground = false;
        }
        else
            bBackground = true;
    }
    else
        bBackground = Main::bMenuBGReady;
    if (bBackground
        && (!Interface::GetMenuMode() || Interface::IsMenuIDVisible(Interface::eMainMenu, 0) || Interface::InDialog()
            || Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0) || Interface::IsMenuIDVisible(Interface::eMainMenu, 0)
            || Interface::IsConsoleVisible())
        && !pFaderManager->IsFaderActive(FADER_TO_BLACK))
    {
        if (Main::spMenuBGTexture)
        {
            BSShaderManager::pTextureManager->ReturnRenderedTexture(Main::spMenuBGTexture);
            Main::spMenuBGTexture = 0;
            if (g_bMenuBGActive)
                g_fMenuBGBlendValue = 0.0f;
            g_bMenuBGActive = false;
        }
        Main::bMenuBGReady = false;
    }
#endif
#ifdef VIBLIVION
    FpsUnlock::ProfMark(2);  // pre: LOD mults, FaceGen queue, menu background
    FpsUnlock::AiMark(0);
#endif
    SetDeviceThreadMode(2);
    pFaderManager->UpdateFaders(true);
    if (NiParallelUpdateTaskManager::ms_pkManager)
        NiParallelUpdateTaskManager::BeginUpdate_WaitRenderSema();

    if (!Interface::GetMenuMode())
    {
        if ((tes->bRunningCellTests || tes->CellTestRunning2()) && !tes->CellTestRunning2())
            tes->TestAllCells(0, 0);
        Main::spWorldRoot->SetViewDistanceBasedOnFrameRate();
        appCalendar.Update(appTimer.fDelta);
        tes->RunAnimations();
    }
#ifdef VIBLIVION
    FpsUnlock::AiMark(1);
#endif
    pAudioManager->UpdateAudio(Interface::GetMenuMode(), 0);
#ifdef VIBLIVION
    FpsUnlock::AiMark(2);
#endif
    bhkAvoidBox::bNoAvoidance = false;
    PathHigh::bAllPointsReachable = false;
    Actor::bAllPointsVisible = false;
    Main::bSceneIsComplex = false;
    Script::ClearCachedValues();
    tes->RunScripts();
#ifdef VIBLIVION
    FpsUnlock::AiMark(3);
#endif
    iAiStage = 0;
    g_processManager.ChangeProcessLevelTempList();
    iAiStage = 50;
    if (!Interface::GetMenuMode() || pFaderManager->IsFaderVisible(FADER_TO_BLACK))
    {
        Main::iNumberLOSPicks = 0;
        iAiStage = 100;
        g_processManager.UpdateProcessLists();
        iAiStage = 200;
        g_processManager.ChangeProcessLevelTempList();
        iAiStage = 300;
        g_processManager.UpdateFollowerTempList();
        iAiStage = 400;
    }
#ifdef VIBLIVION
    FpsUnlock::AiMark(4);
#endif

    if (Interface::GetMenuMode())
        pPlayer->ForceBowHold();
    else
    {
        if (pPlayer->Get3D())
            pPlayer->Update(appTimer.fDelta);
        TESObjectCELL* pcurrentcell = pPlayer->GetParentCell();
        NiPoint3 point = pPlayer->GetData()->Location;
        if (pcurrentcell && !pcurrentcell->GetInterior() && !pcurrentcell->IsPointInCellExterior(point))
        {
            TESObjectCELL* pnewcell = pDataHandler->GetCellFromWorldCoord(point.x, point.y, pcurrentcell->GetWorldSpace(), 1);
            if (pnewcell)
            {
                if (!pnewcell->GetLoaded() && !pnewcell->GetAttached())
                    tes->UpdateCurrentGridCell(&point, true);
                pnewcell->AddReference(pPlayer);
                BSShaderAccumulator* pAccumulator = BSShaderManager::GetAccumulator();
                if (pAccumulator)
                    pAccumulator->ClearAllBoundVolumes();
            }
        }
    }
#ifdef VIBLIVION
    FpsUnlock::AiMark(5);
    FpsUnlock::ProfMark(3);  // ai: faders, calendar, scripts, process lists
#endif
    pCamera = Main::WorldRootCamera();
    BSTreeManager::Update(pCamera, Interface::GetMenuMode());
#ifdef VIBLIVION
    FpsUnlock::ProfMark(4);  // trees: BSTreeManager::Update
#endif
    if (!Interface::GetMenuMode() && !pPlayer->GetLoadingFromMainMenu())
    {
        tes->UpdateCurrentGridCell(&pPlayer->GetData()->Location, true);
        TESWorldSpace* pWorld;
        if ((tes->bRunningCellTests || tes->CellTestRunning2()) && !tes->GetInterior()
            && (pWorld = tes->GetWorldSpace(), pPlayer->GetWorldSpace() != pWorld))
        {
            NiPoint3* pRot = &pPlayer->GetData()->Angle;
            NiPoint3* pPos = (NiPoint3*)&pPlayer->GetLocationOnReference();
            pPlayer->PositionPlayer(*pPos, *pRot, tes->GetWorldSpace()->GetCellFromWorldCoord(pPlayer->GetLocationOnReference()), 0);
        }
    }
#ifdef VIBLIVION
    FpsUnlock::ProfMark(5);  // grid: UpdateCurrentGridCell (cell attach)
#endif
    if (!Interface::GetMenuMode() || Interface::InDialog() || pFaderManager->IsFaderVisible(FADER_TO_BLACK))
    {
        g_processManager.UpdateTempEffects(appTimer.fDelta);
        float fDelta = Interface::GetMenuMode() ? 0.0f : fAnimationMult.uValue.f * appTimer.fDelta;
        tes->UpdateCellAnimations(fDelta);
    }
    if (!Interface::GetMenuMode())
        Main::pMagicProjectile->Update(appTimer.fDelta, true);
    if (NiParallelUpdateTaskManager::ms_pkManager && NiParallelUpdateTaskManager::ms_pkManager->IsActive())
        NiParallelUpdateTaskManager::EndUpdate_AddSignalRenderSemaTask();
    if (Interface::GetTopMenuID() == 0x3F4 && SleepWaitMenu::UpdateSleeping())
        RenderMenuBackground();
#ifdef XENON // no debug text; the system notifications and the profile are serviced here
    XNotifyListener::Instance()->Update();
    XGamerProfile::Instance()->Update();
#else
#ifdef VIBLIVION
    if (bRtPoolPending)
    {
        RenderThreadSync();
        pFactory->Update(Main::WorldRootCamera(), Interface::GetMenuMode());
    }
#endif
    DisplayDebugText();
#endif
#ifdef VIBLIVION
    FpsUnlock::ProfMark(6);  // anim: temp effects, UpdateCellAnimations (Havok, scene), projectiles
#endif
    Interface::PreIdleStuff();
    Interface::Idle();
    Interface::PostIdleStuff();
    DebugText::DrawFrameCounter();
    if (g_bShowLoadingAfterWait)
    {
        g_bShowLoadingAfterWait = false;
        tes->ShowLoadingMenu(true, true, 0);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pModelLoader->LoadQueuedPriority(0xFF, false);
#else
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW);
#endif
        pFaderManager->CreateFader(FADER_TO_BLACK, fFadeToBlackFadeSeconds.uValue.f);
    }
#ifdef VIBLIVION
    FpsUnlock::ProfMark(7);  // ui: debug text, Interface idle, loading-after-wait
    RenderThreadSync();
    RunHeldFrameWork();
    // A door's autosave runs from Swap's fade-in: on main, so the save sees no frame in flight and the watchdog
    // doesn't take a slow one for a hang.
    if (!FpsUnlock::bOptRenderThread || Interface::GetMenuMode() || Interface::GetLoadingMenuVisible()
        || (pSaveLoadGame && pSaveLoadGame->GetAutosaveWhenFadedIn()) || !RenderThreadSwap())
#endif
    Swap();
#ifdef VIBLIVION
    FpsUnlock::ProfMark(8);  // render: Swap (world render + present)
#endif
#ifdef VIBLIVION
    if (Renderer::bDoResize || Renderer::bApplyDisplay)
        RenderThreadSync();
#endif
    if (Renderer::bDoResize)
    {
#ifndef XENON // the Xbox output size is fixed
        Renderer::DoResize();
#endif
        Renderer::bDoResize = false;
    }
#ifdef VIBLIVION
    // Video menu changes, between frames as DoResize.
    if (Renderer::bApplyDisplay)
    {
        Renderer::bApplyDisplay = false;
        Main::ApplyVideoSettings(false);
    }
    else
        Renderer::FollowDrawableSize();
#ifdef __SWITCH__
    // Docked or undocked: the other graphics profile, once the video menu and any loading screen are gone.
    static bool s_bDockPending, s_bDockPendingDocked;
    bool bDocked;
    if (port::nx::TakeDockChange(bDocked))
    {
        s_bDockPending = true;
        s_bDockPendingDocked = bDocked;
    }
    if (s_bDockPending && !Tile::GetMenuByClass(Interface::eVideoMenu) && !Interface::GetLoadingMenuVisible())
    {
        s_bDockPending = false;
#ifdef VIBLIVION
        RenderThreadSync();
#endif
        Main::SwapSwitchProfile(s_bDockPendingDocked);
    }
#endif
#endif
}

// Main::InitTES: startup of the sky, TES, the plugins, the player, the scripts and the sound system.
extern SettingT<INISettingCollection> sTestFile2;
extern SettingT<INISettingCollection> sTestFile3;
extern SettingT<INISettingCollection> sTestFile4;
extern SettingT<INISettingCollection> sTestFile5;
extern SettingT<INISettingCollection> sTestFile6;
extern SettingT<INISettingCollection> sTestFile7;
extern SettingT<INISettingCollection> sTestFile8;
extern SettingT<INISettingCollection> sTestFile9;
extern SettingT<INISettingCollection> sTestFile10;
extern SettingT<INISettingCollection> iFPSClamp;

// The sky.
// GLOBAL PC1.2.1 0x00B333B0 XB1.2.1 ? PC1.2 0x00B333B0 PC1.1 0x00AEAAD0 PC1.0 0x00AD51C0 XB1.0 ?. Name src: OR PDB
Sky* Main::pSky;

// GLOBAL PC1.2.1 0x00B333B4 XB1.2.1 ? PC1.2 0x00B333B4 PC1.1 0x00AEAAD4 PC1.0 0x00AD51C4 XB1.0 ?. Name src: OR PDB
TESObjectREFR* Main::pDebugTextReference;

// GLOBAL PC1.2.1 0x00B333B8 XB1.2.1 0x82AF1121 PC1.2 0x00B333B8 PC1.1 0x00AEAADA PC1.0 0x00AD51CA XB1.0 ?. Name src: OR PDB
bool Main::bSceneIsComplex;

// GLOBAL PC1.2.1 0x00B333BC XB1.2.1 ? PC1.2 0x00B333BC PC1.1 0x00AEAADC PC1.0 0x00AD51CC XB1.0 ?. Name src: OR PDB
SInt32 Main::iNumberLOSPicks;

// GLOBAL PC1.2.1 0x00B333C0 XB1.2.1 ? PC1.2 0x00B333C0 PC1.1 0x00AEAAE0 PC1.0 0x00AD51D0 XB1.0 ?. Name src: OR PDB
SInt32 Main::iNumberActorsDetection;

// GLOBAL PC1.2.1 0x00B333C4 XB1.2.1 0x82AF112C PC1.2 0x00B333C4 PC1.1 0x00AEAAE4 PC1.0 0x00AD51D4 XB1.0 ?. Name src: OR PDB
PlayerCharacter* pPlayer;
// The roots the sky, the land and the objects hang from. Names unknown.
// The plugin list file name, "plugins.txt".
// GLOBAL PC1.2.1 0x00B02C88 XB1.2.1 ? PC1.2 0x00B02C88 PC1.1 0x00AC4B00 PC1.0 0x00AAF50C XB1.0 ?. Name src: OR PDB
const char* pAppPluginSourceName = ".\\Plugins.txt";
// GLOBAL PC1.2.1 0x00B33E94 XB1.2.1 ? PC1.2 0x00B33E94 PC1.1 0x00AEEABC PC1.0 0x00AD7EDC XB1.0 ?. Name src: inferred
float g_fCaptureFrameTime;
extern SettingT<INISettingCollection> sTestFile1;

void (SendInitFlowMessage)(const char* format, ...);
void (Error)(const char* format, ...);

// Sets the sky pass of the sky shader property of a sky object.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static void SetSkyPass(NiAVObject* apObject, UInt32 auiPass)
{
    if (!apObject)
        return;
    SkyShaderProperty* pProperty = (SkyShaderProperty*)NiObject::DynamicCast(&SkyShaderProperty::ms_RTTI,
        apObject->GetProperty(NiProperty::SHADE));
    if (pProperty)
        pProperty->soType = auiPass;
}

// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline const char* TestFileName(Setting* setting)
{
    return setting ? setting->String() : 0;
}

#ifdef VIBLIVION
// The plugins listed by a Loadorder.ini next to Oblivion.ini, in the order it lists them: an [ESM] section for the
// masters and an [ESP] section for the plugins, one file name per line. Plugins.txt only ever switches plugins on,
// so the order of its lines was never used; here the order is applied to the file list as well. Returns false when
// there is no such file or it names no plugin (empty page), so the game keeps the original behaviour. Once a
// Loadorder.ini names a plugin it is accepted and Plugins.txt is never used, even if none of its names resolve.
// Name src: inferred.
static bool LoadPluginsByOrder()
{
    char acFile[0x104];
    if (!port::UserFilePath("Loadorder.ini", acFile, sizeof(acFile)))
        return false;

    // Both sections in one list, [ESM] masters ahead of the [ESP] plugins, because that is the order the file gives.
    char acNames[0x4000];
    UInt32 uiUsed = 0;
    acNames[0] = 0;
    UInt32 uiCount = 0;
    UInt32 uiNamed = 0;
    for (SInt32 iPass = 0; iPass < 2; iPass++)
    {
        char acList[0x4000];
        if (!port::ReadUserList(iPass ? "ESP" : "ESM", 0, acList, sizeof(acList), acFile))
            continue;
        for (char* pName = acList; *pName; pName += strlen(pName) + 1)
        {
            uiNamed++;
            TESFile* pPlugin = pDataHandler->GetListFile(pName);
            if (!pPlugin)
            {
                PortLog("loadorder: no file \"%s\"\n", pName);
                char acFolder[260];
                if (port::FindModFileOutsideLayers(pName, acFolder, sizeof(acFolder)))
                {
                    if (acFolder[0])
                        PortLog("loadorder: \"%s\" is in mod \"%s\" but that mod is not switched on\n", pName, acFolder);
                    else
                        PortLog("loadorder: \"%s\" lies loose in the mods root, put it in a mod folder and switch that mod on\n", pName);
                }
                continue;
            }
            pPlugin->SetChecked(true);
            // CompileFiles takes 0xFF files at most, so the same room is enough here.
            UInt32 uiLen = strlen(pName) + 1;
            if (uiCount >= 0x100 || uiUsed + uiLen + 1 > sizeof(acNames))
                break;
            memcpy(acNames + uiUsed, pName, uiLen);
            uiUsed += uiLen;
            acNames[uiUsed] = 0;
            uiCount++;
        }
    }
    // An empty/missing-content page is ignored so Plugins.txt stays in charge (same rule as Archive.cpp).
    if (!uiNamed)
        return false;
    if (!uiCount)
    {
        PortLog("loadorder: \"%s\" names no plugin that exists on disk, Plugins.txt not used\n", acFile);
        return true;
    }

    PortLog("loadorder: %d plugin(s) from \"%s\"\n", (int)uiCount, acFile);
    pDataHandler->SetLoadOrder(acNames, uiUsed + 1);
    return true;
}
#endif // VIBLIVION

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00406360 XB1.2.1 0x82116108 PC1.2 0x00406330 PC1.1 0x00405C40 PC1.0 0x00405D70 XB1.0 ?.
void Main::InitTES(NiNode* pScene)
{
#ifdef __SWITCH__
    // CPU boost while the plugins load: it drops the GPU to its minimum, so only for loading.
    struct Boost
    {
        Boost() { port::nx::SetCpuBoost(true); }
        ~Boost() { port::nx::SetCpuBoost(false); }
    } kBoost;
#endif
    SendInitFlowMessage("Initializing Sky...");
    Main::pSky = Sky::GetInstance();
    Main::pSky->Initialize(Main::spSkyRoot, (BSFogProperty*)Main::spFog);
    Main::spWeatherRoot->AttachChild(Main::pSky->GetSun()->GetSunGlareNode(), false);
    NiNode* pObjects = Main::pObjectLOD;
    ((NiDynamicEffect*)Main::pSky->GetLight())->AttachAffectedNode(pObjects);
    BSShaderManager::GetShadowSceneNode(0)->SetSunLight((NiDirectionalLight*)Main::pSky->GetLight());
    Main::spSkyRoot->UpdateProperties();
    Main::spSkyRoot->UpdateEffects();
    Main::spSkyRoot->Update(0.0f, true);
    Main::spWeatherRoot->UpdateProperties();
    Main::spWeatherRoot->UpdateEffects();
    Main::spWeatherRoot->Update(0.0f, true);
    BSShaderManager::PrepareObject(Main::spSkyRoot, 10, 0, 1);
    BSShaderManager::PrepareObject(Main::spWeatherRoot, 10, 0, 1);

    SetSkyPass((NiAVObject*)Main::pSky->GetAtmosphere()->GetAthmosphereGeo(), 2);
    SetSkyPass((NiAVObject*)Main::pSky->GetAtmosphere()->GetSkyQuadGeo(), 4);
    SetSkyPass(Main::pSky->GetSun()->spSunBase, 0);
    SetSkyPass(Main::pSky->GetSun()->GetSunGlareGeo(), 1);
    for (TESWeather::CloudLayer l = TESWeather::UPPER; l < TESWeather::NUM_LAYERS; ++l)
    {
        NiAVObject* pLayer = Main::pSky->GetClouds()->GetCloudsGeo(l);
        if (!pLayer)
            continue;
        NiProperty* pProperty = pLayer->GetProperty(NiProperty::SHADE);
        if (!pProperty)
            continue;
        SkyShaderProperty* pSky = pProperty->IsKindOf(&SkyShaderProperty::ms_RTTI) ? (SkyShaderProperty*)pProperty : 0;
        if (pSky)
        {
            pSky->soType = 3;
            pSky->usCloudLayer = (UInt16)l;
        }
    }

    NiNode* pLands = Main::pLandLOD;
    if (pLands)
    {
        ((NiDynamicEffect*)Main::pSky->GetLight())->AttachAffectedNode(pLands);
        NiAVObject* pchild = pLands->GetAt(0);
        pLands = pchild ? pchild->IsNode() : 0;
    }
    SendInitFlowMessage("Initializing TES...");
    tes = new TES("Data\\", pObjects, pLands, Main::pSky);
    tes->InitializeWater();
    SendInitFlowMessage("Initializing TreeManager...");
    BSTreeManager::Create(false);
    SendInitFlowMessage("Initializing Menus...");
    pScene->UpdateProperties();
    pScene->UpdateEffects();
    pScene->Update(0.0f, true);

    bool bFilesChecked = false;
    Setting* pTestFiles[10];
    pTestFiles[0] = &sTestFile1;
    pTestFiles[1] = &sTestFile2;
    pTestFiles[2] = &sTestFile3;
    pTestFiles[3] = &sTestFile4;
    pTestFiles[4] = &sTestFile5;
    pTestFiles[5] = &sTestFile6;
    pTestFiles[6] = &sTestFile7;
    pTestFiles[7] = &sTestFile8;
    pTestFiles[8] = &sTestFile9;
    pTestFiles[9] = &sTestFile10;
    for (SInt32 l = 0; l < 10; l++)
    {
        Setting* pSetting = pTestFiles[l];
        if (!TestFileName(pSetting) || !strlen(TestFileName(pSetting)))
            continue;
        TESFile* pFile = pDataHandler->GetListFile((char*)TestFileName(pSetting));
        if (pFile)
        {
            pFile->SetChecked(true);
            bFilesChecked = true;
        }
    }
#ifdef XENON
    FILE* pPluginFile = fopen("Plugins.txt", "r"); // the Xbox list sits in the game root
    if (!(pPluginFile ? LoadPluginsFromFile(pPluginFile) : false) && !bFilesChecked)
#else
#ifdef VIBLIVION
    // A Loadorder.ini takes the place of Plugins.txt, and of its order, which the game ignores.
    if (!LoadPluginsByOrder() && !LoadPluginsFromFile(BSUtilities::pLocalAppDataPath, pAppPluginSourceName)
        && !bFilesChecked)
#else
    if (!LoadPluginsFromFile(BSUtilities::pLocalAppDataPath, pAppPluginSourceName) && !bFilesChecked)
#endif
#endif
    {
        TESFile* pFile = pDataHandler->GetListFile("Oblivion.esm");
        if (pFile)
            pFile->SetChecked(true);
    }
    pPlayer = new PlayerCharacter;
    pPlayer->SetFormID(0x14, true);

    SendInitFlowMessage("Loading Files...");
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: single flag
    pDataHandler->CompileFiles(false);
#else
    pDataHandler->CompileFiles(false, false);
#endif
    tes->PreloadTemporaryParticleEffects();

    SendInitFlowMessage("Initializing Player...");
    TESNPC* pNPC = dynamic_cast<TESNPC*>(TESForm::GetFormByNumericID(7));
    pPlayer->SetObjectReference(pNPC);
    NiPoint3 kPos;
    kPos.x = 2048.0f;
    kPos.y = 2048.0f;
    kPos.z = 0.0f;
    pPlayer->SetPosition(kPos);
    pPlayer->SetAngleOnReference(NiPoint3::ZERO);
    pPlayer->InitItem();
    if (!pPlayer->GetActorValue(ActorValue::FATIGUE))
        Error("ERROR: Fatigue value is 0 on the Player. Fix '%s' with the editor.",
            pNPC->GetFile(0)->GetFilename());
    if (!pPlayer->GetActorValue(ActorValue::HEALTH))
        Error("ERROR: Health value is 0 on the Player. Fix '%s' with the editor.",
            pNPC->GetFile(0)->GetFilename());

    SendInitFlowMessage("Initializing Scripts...");
    pDataHandler->FixAllScriptIDs();
    SendInitFlowMessage("Initializing Sound System...");
    ImpactMixer::Initialize(0);
    UInt32 ivalue = iFPSClamp.uValue.u;
    if (ivalue - 1 <= 0xC6)
#ifdef VIBLIVION
        // Retail's g_fCaptureFrameTime is BSTimer::fClamp (appTimer + 4); the decomp made it a separate global.
        appTimer.SetClampMs(1000.0f / ivalue);
#elif OBLIVION_VERSION < OBLIVION_1_2_0214
        g_fCaptureFrameTime = ivalue ? (float)(1000.0f / ivalue) : 0.0f;
#else
        g_fCaptureFrameTime = ivalue ? (float)(1000.0 / ivalue) : 0.0f;
#endif
}

// Renders the world into a fresh texture, narrowing the camera port to the part of the texture the screen covers,
// and shows the texture on the map geometry.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0040D160 XB1.2.1 0x82119970 PC1.2 0x0040D130 PC1.1 0x00408090 PC1.0 0x004081C0 XB1.0 ?.
void Main::RenderMenuBackground()
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);  // main draws the world itself here: the render thread must be done with the renderer
#endif
    if (!pPlayer->GetParentCell() || !pPlayer->Get3D())
        return;
#ifdef VIBLIVION
    RunHeldFrameWork();  // a menu keeps this capture, so attach loads first
#endif
    SetDeviceThreadMode(3);
    if (Main::spMenuBGTexture)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(Main::spMenuBGTexture);
    Main::spMenuBGTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(NiRenderer::GetRenderer(), BSTextureManager::TEX_MAIN_MENUBG);
#define TEXTURE() ((NiTexture*)(NiRenderedTexture*)((BSRenderedTexture*)(BSRenderedTexture*)Main::spMenuBGTexture)->m_spRenderedTexture)
    NiRenderTargetGroup* pRTG;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    if ((pRTG = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup(), pRTG->GetWidth(0) != (TEXTURE() ? TEXTURE()->GetWidth() : 0))
        || (pRTG = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup(),
            pRTG->GetHeight(0) != (TEXTURE() ? TEXTURE()->GetHeight() : 0)))
    {
#define WIDTH_RATIO() ((pRTG = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup()), (float)pRTG->GetWidth(0) / (float)(TEXTURE() ? TEXTURE()->GetWidth() : 0))
#define HEIGHT_RATIO() ((pRTG = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup()), (float)pRTG->GetHeight(0) / (float)(TEXTURE() ? TEXTURE()->GetHeight() : 0))
        float fX = (WIDTH_RATIO() < 1.0f) ? WIDTH_RATIO() : 1.0f;
        float fY = (HEIGHT_RATIO() < 1.0f) ? HEIGHT_RATIO() : 1.0f;
#undef WIDTH_RATIO
#undef HEIGHT_RATIO
        Main::WorldRootCamera()->SetViewPort(NiRect<float>(0.0f, fX, fY, 0.0f));
    }
#undef TEXTURE
    DrawWorld(Main::spMenuBGTexture);
#ifdef XENON  // the Xbox blurs the background in place
    if (BSShaderManager::bImageSpaceEffects && BSShaderManager::eShaderLevel >= 2)
    {
        BSShaderManager::SDInfo* pEntry = BSShaderManager::GetSDInfo(0xC);
        if (pEntry)
        {
            g_usCopyBlurPasses = 1;
            g_usCopyBlurLevel = (UInt16)fMenuBGBlurRadius.uValue.f;
            BSShaderManager::RenderImageSpaceEffect((BSImageSpaceShader*)(NiD3DShader*)pEntry->spShader,
                (NiD3DRenderer*)NiRenderer::GetRenderer(), Main::spMenuBGTexture, Main::spMenuBGTexture);
            g_usCopyBlurLevel = 0;
            g_usCopyBlurPasses = 0;
            ((NiXenonRenderer*)NiRenderer::GetRenderer())->RetireRenderFence();
        }
    }
#endif
    Main::bMenuBGReady = true;
    if (!BSShaderManager::bImageSpaceEffects)
    {
        NiTexturingProperty* ptexprop =
            ((NiGeometry*)(NiScreenElements*)Main::spMenuBGGeometry)->GetPropertyState()->GetTexturing();
        ptexprop->SetBaseTexture(((BSRenderedTexture*)(BSRenderedTexture*)Main::spMenuBGTexture)->GetTexture());
    }
    Main::WorldRootCamera()->SetViewPort(NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f));
    SetDeviceThreadMode(2);
}

#ifdef XENON
// Draws the open menus over the menu background into a fresh texture, which becomes the new menu background (the
// system UI shows over it). Dialogue, race and main menu use the plain copy shader instead of the blur.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82119F70 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Main::RenderMenusIntoBackground()
{
    NiPointer<BSRenderedTexture> spTarget =
        BSShaderManager::pTextureManager->BorrowRenderedTexture(NiRenderer::GetRenderer(), BSTextureManager::TEX_MAIN_IMAGESPACE);
#define TEXTURE() ((NiTexture*)(NiRenderedTexture*)((BSRenderedTexture*)(BSRenderedTexture*)Main::spMenuBGTexture)->m_spRenderedTexture)
    NiRenderTargetGroup* pRTG;
    if ((pRTG = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup(), pRTG->GetWidth(0) != (TEXTURE() ? TEXTURE()->GetWidth() : 0))
        || (pRTG = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup(),
            pRTG->GetHeight(0) != (TEXTURE() ? TEXTURE()->GetHeight() : 0)))
    {
#define WIDTH_RATIO() ((pRTG = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup()), (float)pRTG->GetWidth(0) / (float)(TEXTURE() ? TEXTURE()->GetWidth() : 0))
#define HEIGHT_RATIO() ((pRTG = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup()), (float)pRTG->GetHeight(0) / (float)(TEXTURE() ? TEXTURE()->GetHeight() : 0))
        float fX = (WIDTH_RATIO() < 1.0f) ? WIDTH_RATIO() : 1.0f;
        float fY = (HEIGHT_RATIO() < 1.0f) ? HEIGHT_RATIO() : 1.0f;
#undef WIDTH_RATIO
#undef HEIGHT_RATIO
        Main::WorldRootCamera()->SetViewPort(NiRect<float>(0.0f, fX, fY, 0.0f));
    }
#undef TEXTURE
    NiPointer<NiAccumulator> spOld = NiRenderer::GetRenderer()->GetAccumulator();
    NiRenderer::GetRenderer()->SetAccumulator(BSShaderManager::GetAccumulator());
    BSRenderedTexture::StartOffscreen(7, spTarget->GetRenderTargetGroup());
    BSShaderManager::SDInfo* pEntry;
    if (Interface::InDialog() || Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0)
        || Interface::IsMenuIDVisible(Interface::eMainMenu, 0))
        pEntry = BSShaderManager::GetSDInfo(0xC);
    else
        pEntry = BSShaderManager::GetSDInfo(0x19);
    if (pEntry)
        BSShaderManager::RenderImageSpaceEffect((BSImageSpaceShader*)(NiD3DShader*)pEntry->spShader, (NiD3DRenderer*)NiRenderer::GetRenderer(),
            Main::spMenuBGTexture, spTarget);
    Interface::Click(0);
    NiRenderer::GetRenderer()->SetAccumulator(spOld);
    BSRenderedTexture::StopOffscreen();
    Main::bMenuBGHasMenus = true;
    Main::WorldRootCamera()->SetViewPort(NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f));
    BSShaderManager::pTextureManager->ReturnRenderedTexture(Main::spMenuBGTexture);
    Main::spMenuBGTexture = spTarget;
}
#endif

extern SettingT<GameSettingCollection> sLoadingArea;

// World render pass. The names below are provisional; the function is the
// body that draws the world scene graph (and, when requested, the menu scene
// graphs) through the shader accumulator once per frame.

class NiRefObject;
class NiAVObject;

// Global state touched by the pass.
// GLOBAL PC1.2.1 0x00B33395 XB1.2.1 ? PC1.2 0x00B33395 PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
static bool g_bRenderingWorld;
// GLOBAL PC1.2.1 0x00B42CD8 XB1.2.1 0x82A873C4 PC1.2 0x00B9E810 PC1.1 0x00B691A4 PC1.0 0x00B4F524 XB1.0 ?. Name src: inferred
bool g_bPendingFirstFrame;
// GLOBAL PC1.2.1 0x00B02D38 XB1.2.1 ? PC1.2 0x00B02D38 PC1.1 0x00AEAC00 PC1.0 0x00AD52F0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bEnableBoundingVolumeOcclusion;
// GLOBAL PC1.2.1 0x00B02D30 XB1.2.1 ? PC1.2 0x00B02D30 PC1.1 0x00AEAB88 PC1.0 0x00AD5278 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDisplayBoundingVolumes;

// GLOBAL PC1.2.1 0x00B42CF4 XB1.2.1 ? PC1.2 0x00B9E82C PC1.1 0x00B69204 PC1.0 0x00B4F584 XB1.0 ?. Name src: inferred
extern NiPointer<NiRefObject> g_spPendingCapture;
// GLOBAL PC1.2.1 0x00B3339C XB1.2.1 ? PC1.2 0x00B3339C PC1.1 0x00AEAABC PC1.0 0x00AD51AC XB1.0 ?. Name src: inferred
void* g_pkCaptureTarget;

// GLOBAL PC1.2.1 0x00B333A0 XB1.2.1 0x82AF1108 PC1.2 0x00B333A0 PC1.1 0x00AEAAC0 PC1.0 0x00AD51B0 XB1.0 ?. Name src: OR PDB
TES* tes;

// GLOBAL PC1.2.1 0x00B333A4 XB1.2.1 ? PC1.2 0x00B333A4 PC1.1 0x00AEAAC4 PC1.0 0x00AD51B4 XB1.0 ?. Name src: OR PDB
NiNode* Main::pMagicProjectile;

// Provisional helpers; bodies live elsewhere in the executable.
void NiDrawScene(NiCamera* pkCamera, NiAVObject* pkScene, NiCullingProcess& kCuller, NiVisibleArray* pkVisibleSet);

class ShadowSceneNode;

// Copies the back buffer into a rendered texture.
#define MainRenderPass_CopyBackBuffer(apRenderer, apTexture)                                                                       \
    do                                                                                                                             \
    {                                                                                                                              \
        NiDX92DBufferData* pSource = (NiDX92DBufferData*)(apRenderer)->GetDefaultRenderTargetGroup()->GetBufferRendererData(0);    \
        NiDX92DBufferData* pDest = (NiDX92DBufferData*)(apTexture)->GetTexture()->GetBuffer()->GetRendererData();                  \
        ((NiD3DRenderer*)NiRenderer::GetRenderer())->m_pkD3DDevice9->StretchRect(pSource->GetSurface(), 0, pDest->GetSurface(), 0, \
            D3DTEXF_NONE);                                                                                                         \
    } while (0)

// Size of a rendered texture target, 0 without a texture.
#define MAINRENDER_TARGET_WIDTH(apTarget) ((apTarget)->m_spRenderedTexture ? (apTarget)->m_spRenderedTexture->GetWidth() : 0)
#define MAINRENDER_TARGET_HEIGHT(apTarget) ((apTarget)->m_spRenderedTexture ? (apTarget)->m_spRenderedTexture->GetHeight() : 0)

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0040C830 XB1.2.1 0x821184B8 PC1.2 0x0040C800 PC1.1 0x004077A0 PC1.0 0x004078D0 XB1.0 ?.
void Main::DrawWorld(BSRenderedTexture* apDestination)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);  // draws on main (menu backgrounds, captures) wait for the render thread; on it, no-op
    if (std::this_thread::get_id() != g_kRtThreadId)
    {
        WorldSnap::Clear();  // else this draw reuses the render thread's frozen snapshot of last frame's transforms
        SpeedTreeShader::PublishWindMatrices();
        SpeedTreeLeafShader::PublishWindTimers();
        STLSPData::PublishAllLeafMaps();
    }
#endif
    // Refraction and reflection of the water the camera sees.
    TESObjectCELL* pInterior = tes->GetInterior();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    g_bRenderingWorld = true;
#endif
    if (rhi::g_pActiveDevice)
        rhi::g_pActiveDevice->BeginEvent("water");  // RHI profiler/debug-label passes
    if (!pInterior || pInterior->HasWater())
    {
        if (pInterior)
            tes->GetInteriorWater()->Update(Main::WorldRootCamera(), 0, false);
        else
        {
            TESWater* pWater = tes->GetGridCell(uGridsToLoad.uValue.u >> 1, uGridsToLoad.uValue.u >> 1)->pWater;
            pWater->Update(Main::WorldRootCamera(), 0, false);
        }
        ShadowSceneNode* pShadowScene = BSShaderManager::GetShadowSceneNode(0);
        UInt8 ucSaved = pShadowScene->bDisableLightUpdate;
        pShadowScene->bDisableLightUpdate = 1;
        TESWaterSystem* pWaterSystem = tes->GetWaterSystem();
        pWaterSystem->UpdateWaterSystem(Main::WorldRootCamera(), pShadowScene);
        pShadowScene->bDisableLightUpdate = ucSaved;
    }
    if (NiParallelUpdateTaskManager::ms_pkManager)
    {
        if (NiParallelUpdateTaskManager::ms_pkManager->IsActive())
            NiParallelUpdateTaskManager::EndUpdate_AddSignalRenderSemaTask();
        NiParallelUpdateTaskManager::WaitRenderSema(3);
    }
    if (rhi::g_pActiveDevice)
    {
        rhi::g_pActiveDevice->EndEvent();
        rhi::g_pActiveDevice->BeginEvent("offscreen");
    }
    Main::DrawWorld_UpdateOffscreenBuffers(this);
    if (rhi::g_pActiveDevice)
    {
        rhi::g_pActiveDevice->EndEvent();
        rhi::g_pActiveDevice->BeginEvent("scene");
    }

    SceneGraph* pScene = Main::spWorldRoot;
    NiCullingProcess* pCuller = pScene->pCuller;
    NiD3DRenderer* pRenderer = ((NiD3DRenderer*)NiRenderer::GetRenderer());
    NiAVObject* pPlayer3D = pPlayer->Get3D(true);
    bool bPlayerHidden = pPlayer3D->GetAppCulled();
    if (!bPlayerHidden)
        pPlayer3D->SetAppCulled(true);
    // The sky and the first person light follow the first child of the scene.
    NiAVObject* pFirst = Main::spWorldRoot->GetCameraRoot();
    Main::spSkyRoot->SetTranslate(pFirst->GetTranslate());
    Main::spSkyRoot->Update(0.0f, false);
    pFirst = Main::spWorldRoot->GetCameraRoot();
    Main::spWeatherRoot->SetTranslate(pFirst->GetTranslate());
    Main::spWeatherRoot->Update(0.0f, false);

#ifndef XENON
#ifdef VIBLIVION
    // A scaled scene keeps multisampling: it draws into the top-left corner of the multisampled back buffer, the
    // scaled target's size, and that corner is resolved into the target.
    bool bHighDetail = Renderer::eMode >= 2;
    bool bScaledCorner = bHighDetail && BSShaderManager::bImageSpaceEffects && FpsUnlock::QSceneScaled();
    RECT kSceneCorner = {0, 0, 0, 0};
#else
    bool bHighDetail = Renderer::eMode >= 2;
#endif
#endif
    BSRenderedTexture* pTarget = 0;
    if (BSShaderManager::bImageSpaceEffects)
    {
        pTarget = BSShaderManager::pTextureManager->BorrowRenderedTexture(pRenderer, BSTextureManager::TEX_MAIN_IMAGESPACE);
#ifndef XENON
        if (bHighDetail)
        {
#ifdef VIBLIVION
            if (bScaledCorner)
            {
                float fW = (float)pRenderer->GetBackbufferWidth(), fH = (float)pRenderer->GetBackbufferHeight();
                kSceneCorner.right = (LONG)MAINRENDER_TARGET_WIDTH(pTarget);
                kSceneCorner.bottom = (LONG)MAINRENDER_TARGET_HEIGHT(pTarget);
                // A quarter pixel over, so the viewport's truncation lands on the target's size.
                Main::WorldRootCamera()->SetViewPort(NiRect<float>(0.0f, ((float)kSceneCorner.right + 0.25f) / fW, 1.0f,
                    1.0f - ((float)kSceneCorner.bottom + 0.25f) / fH));
            }
#endif
            BSRenderedTexture::StartOffscreen(7, pRenderer->GetDefaultRenderTargetGroup());
        }
        else
#endif
        {
#ifdef VIBLIVION
            // A scaled target is drawn whole; only a larger power-of-two target takes the back buffer's corner.
            UInt32 uiSceneW = pRenderer->GetBackbufferWidth(), uiSceneH = pRenderer->GetBackbufferHeight();
            FpsUnlock::SceneTargetSize(uiSceneW, uiSceneH);
            if (uiSceneW != MAINRENDER_TARGET_WIDTH(pTarget) || uiSceneH != MAINRENDER_TARGET_HEIGHT(pTarget))
#else
            if (pRenderer->GetBackbufferWidth() != MAINRENDER_TARGET_WIDTH(pTarget)
                || pRenderer->GetBackbufferHeight() != MAINRENDER_TARGET_HEIGHT(pTarget))
#endif
            {
                float fRight = min((float)pRenderer->GetBackbufferWidth() * 1.05 / MAINRENDER_TARGET_WIDTH(pTarget), 1.0);
                float fTop = min((float)pRenderer->GetBackbufferHeight() * 1.05 / MAINRENDER_TARGET_HEIGHT(pTarget), 1.0);
                Main::WorldRootCamera()->SetViewPort(NiRect<float>(0.0f, fRight, fTop, 0.0f));
            }
            BSRenderedTexture::StartOffscreen(7, pTarget->GetRenderTargetGroup());
        }
    }
    else if (apDestination)
    {
#ifndef XENON
        if (bHighDetail)
            BSRenderedTexture::StartOffscreen(7, pRenderer->GetDefaultRenderTargetGroup());
        else
#endif
            BSRenderedTexture::StartOffscreen(7, apDestination->GetRenderTargetGroup());
    }
    else
        BSRenderedTexture::Start(7, 0);

    if (g_bPendingFirstFrame)
    {
        g_bPendingFirstFrame = false;
        g_bAccumCapturePending = true;
    }
    g_bHDRCapture = bEnableBoundingVolumeOcclusion.uValue.b;
    g_bHDRCaptureActive = true;
    g_bHDRMode = bDisplayBoundingVolumes.uValue.b;
#ifdef XENON
    pRenderer->AddRenderFence();
#endif
    Sun* pSun = 0;
    if (tes->GetSky() && tes->GetSky()->GetSun() && (tes->GetSky()->GetMode() == 3 || tes->GetSky()->GetMode() == 2))
    {
        pSun = tes->GetSky()->GetSun();
        pSun->StartSunOcclusion();
    }
#ifdef VIBLIVION
    g_bRtSceneCull = !apDestination && g_kRtThreadId == std::this_thread::get_id();
    // The render thread culls and draws with its own copy of the camera: main moves the real one next frame while
    // the passes are still being drawn.
    NiCamera* pSceneCamera = g_bRtSceneCull ? RenderThreadCamera(pScene->GetCamera()) : pScene->GetCamera();
    // The first person player is culled now too, into its own list, with its transforms and skinning: after the
    // scene is culled main goes on and may move it, or swap what it holds.
    static NiVisibleArray* s_pFirstPerson;
    bool bRtFirstPerson = g_bRtSceneCull && !bPlayerHidden && !BSShaderAccumulator::bRequestRenderPassesScenegraph;
    if (bRtFirstPerson)
    {
        if (!s_pFirstPerson)
        {
            s_pFirstPerson = new NiVisibleArray();
            s_pFirstPerson->SetGrowBy(64);
        }
        s_pFirstPerson->RemoveAll();
        pRenderer->SetCameraData(pSceneCamera);  // the skinning matrices are made relative to the camera
        pPlayer3D->SetAppCulled(false);
        pCuller->Process(pSceneCamera, pPlayer3D, s_pFirstPerson);
        pPlayer3D->SetAppCulled(true);
        g_pRtFirstPersonRoot = pPlayer3D;  // shown again when main is released, not after it
        for (UInt32 i = 0; i < s_pFirstPerson->GetCount(); i++)
        {
            SnapGeometry(&s_pFirstPerson->GetAt(i));
            s_pFirstPerson->GetAt(i).IncRefCount();  // dropped at main's next wait
            g_kRtFirstPersonHeld.push_back(&s_pFirstPerson->GetAt(i));
        }
    }
    NiDrawScene(pSceneCamera, (NiAVObject*)pScene, *pCuller, 0);
#else
    NiDrawScene(pScene->GetCamera(), (NiAVObject*)pScene, *pCuller, 0);
#endif
#ifdef VIBLIVION
    if (g_bRtSceneCull)  // the scene had nothing to draw: main goes on here
    {
        g_bRtSceneCull = false;
        RenderThreadRelease();
    }
#endif
    if (pSun)
        pSun->CalculateSunGlare(1);
    g_bHDRCapture = false;
    g_bHDRCaptureActive = false;

    // The first person player is drawn last with its own shadow pass.
    bool bShadowPass = BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2;
    if (bShadowPass)
    {
#ifdef VIBLIVION
        if (BSShaderManager::GetAccumulator()->RenderNormals(pSceneCamera, pTarget->GetRenderTargetGroup()))
#else
        if (BSShaderManager::GetAccumulator()->RenderNormals(Main::spWorldRoot->GetCamera(), pTarget->GetRenderTargetGroup()))
#endif
        {
            if (!bPlayerHidden)
            {
                BSShaderManager::GetAccumulator();
                if (!BSShaderAccumulator::bRequestRenderPassesScenegraph)
                {
#ifdef XENON
                    // The Xbox runs image space shader 0xC over the normals instead of starting the player pass target.
                    BSImageSpaceShader* pShader = (BSImageSpaceShader*)BSShaderManager::GetSDInfo(0xC)->spShader.m_pObject;
                    BSRenderedTexture::StartOffscreen(7, pTarget->GetRenderTargetGroup());
                    BSShaderManager::RenderImageSpaceEffect(pShader, pRenderer, pTarget, pTarget);
#else
                    if (bHighDetail)
                        BSRenderedTexture::StartOffscreen(0, pRenderer->GetDefaultRenderTargetGroup());
                    else
                        BSRenderedTexture::StartOffscreen(0, pTarget->GetRenderTargetGroup());
#endif
                }
            }
        }
    }
    if (!bPlayerHidden)
    {
        BSShaderManager::GetAccumulator();
        if (!BSShaderAccumulator::bRequestRenderPassesScenegraph)
        {
#ifdef VIBLIVION
            NiCamera* pPlayerCamera = pSceneCamera;
            if (!bRtFirstPerson)  // the render thread's was shown on release: main may have hidden it since
                pPlayer3D->SetAppCulled(false);
            if (bRtFirstPerson)
            {
                for (UInt32 i = 0; i < s_pFirstPerson->GetCount(); i++)
                    if (s_pFirstPerson->GetAt(i).IsTriBasedGeom())
                        ShadowSceneNode::UpdateQueuedObjectLighting(&s_pFirstPerson->GetAt(i), 0);
            }
            else
                BSShaderManager::GetShadowSceneNode(0)->UpdateQueuedObjectLightingList(pPlayer3D, 0);
#else
            NiCamera* pPlayerCamera = Main::spWorldRoot->GetCamera();
            pPlayer3D->SetAppCulled(false);
            BSShaderManager::GetShadowSceneNode(0)->UpdateQueuedObjectLightingList(pPlayer3D, 0);
#endif
            BSShaderAccumulator* pAccumulator = BSShaderManager::GetAccumulator();
            NiPointer<NiAccumulator> spOld = pRenderer->GetAccumulator();
            pRenderer->ClearBuffer(0, 4);
            pRenderer->SetAccumulator(pAccumulator);
            pAccumulator->StartAccumulating(pPlayerCamera);
            pAccumulator->b1stPerson = true;
#ifdef VIBLIVION
            if (bRtFirstPerson)
            {
                // what NiDrawScene does with the list culled before main went on
                pRenderer->SetCameraData(pSceneCamera);
                pAccumulator->StartAccumulating(pSceneCamera);
                for (UInt32 i = 0; i < s_pFirstPerson->GetCount(); i++)
                    if (!pAccumulator->RegisterObject(&s_pFirstPerson->GetAt(i)))
                        s_pFirstPerson->GetAt(i).RenderImmediate(pRenderer);
                pAccumulator->FinishAccumulating();
            }
            else
                NiDrawScene(pScene->GetCamera(), (NiAVObject*)pPlayer3D, *pCuller, 0);
#else
            NiDrawScene(pScene->GetCamera(), (NiAVObject*)pPlayer3D, *pCuller, 0);
#endif
            if (pSun)
                pSun->CalculateSunGlare(2);
            pAccumulator->bDrawOnFinish = true;
            pAccumulator->FinishAccumulating();
            pAccumulator->b1stPerson = false;
            pRenderer->SetAccumulator(spOld);
            if (bShadowPass)
#ifdef VIBLIVION
                BSShaderManager::GetAccumulator()->RenderNormals(pSceneCamera, pTarget->GetRenderTargetGroup());
#else
                BSShaderManager::GetAccumulator()->RenderNormals(Main::spWorldRoot->GetCamera(), pTarget->GetRenderTargetGroup());
#endif
        }
    }
    if (pSun)
        pSun->StopSunOcclusion();
    if (rhi::g_pActiveDevice)
    {
        rhi::g_pActiveDevice->EndEvent();
        rhi::g_pActiveDevice->BeginEvent("post");
    }

    // Resolve the frame into the back buffer.
    if (BSShaderManager::bImageSpaceEffects)
    {
        if (((NiD3DRenderer*)NiRenderer::GetRenderer())->GetFrameState() || ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetOffScreenFrameState())
            BSRenderedTexture::StopOffscreen();
#ifndef XENON
#ifdef VIBLIVION
        if (bScaledCorner)
        {
            NiDX92DBufferData* pSource = (NiDX92DBufferData*)pRenderer->GetDefaultRenderTargetGroup()->GetBufferRendererData(0);
            NiDX92DBufferData* pDest = (NiDX92DBufferData*)pTarget->GetTexture()->GetBuffer()->GetRendererData();
            pRenderer->m_pkD3DDevice9->StretchRect(pSource->GetSurface(), &kSceneCorner, pDest->GetSurface(), 0, D3DTEXF_NONE);
        }
        else
#endif
        if (bHighDetail)
            MainRenderPass_CopyBackBuffer(((NiD3DRenderer*)NiRenderer::GetRenderer()), pTarget);
#endif
        BSShaderManager::RenderImageSpaceEffects(pRenderer, pTarget, apDestination);
        Main::WorldRootCamera()->SetViewPort(NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f));
    }
    else if (apDestination)
    {
        BSRenderedTexture::StopOffscreen();
#ifndef XENON
        if (bHighDetail)
            MainRenderPass_CopyBackBuffer(((NiD3DRenderer*)NiRenderer::GetRenderer()), apDestination);
#endif
    }
    if (rhi::g_pActiveDevice)
        rhi::g_pActiveDevice->EndEvent();
    if (pTarget)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(pTarget);
    if (NiParallelUpdateTaskManager::ms_pkManager)
        NiParallelUpdateTaskManager::ms_pkManager->m_kRenderSema.Signal();

#ifndef XENON
    // A requested scene graph debug window replaces the previous one.
    if (g_spPendingCapture)
    {
        if (g_pkCaptureTarget)
            delete (NiTreeCtrl*)g_pkCaptureTarget;
        g_pkCaptureTarget = new NiTreeCtrl(GetInstance(), (UInt32)(uintptr_t)GetWindow(),
            (NiAVObject*)(NiRefObject*)g_spPendingCapture, "Render Passes", 0x80000000, 0x80000000, 800, 600);
        g_spPendingCapture = 0;
    }
#endif
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    g_bRenderingWorld = false;
#endif
}

// Provisional types and helpers for the frame end. Bodies live elsewhere in the executable.
// Type location src: inferred.
struct MainRendererState
{
    UInt8 m_aucPad000[0x200];  // Name src: inferred
    SInt32 m_eFrameState;               // 200. Name src: Gamebryo 2.3.0.1
    SInt32 m_eOffScreenFrameState;               // 204. Name src: Gamebryo 2.3.0.1
    UInt8 m_aucPad208[4];  // Name src: inferred
    UInt8 m_bRenderTargetGroupActive;               // 20C. Name src: Gamebryo 2.3.0.1
};

// GLOBAL PC1.2.1 0x00B02D48 XB1.2.1 ? PC1.2 0x00B02D48 PC1.1 0x00AEAC6C PC1.0 0x00AD535C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iCameraPathFPS;
// GLOBAL PC1.2.1 0x00B02D50 XB1.2.1 ? PC1.2 0x00B02D50 PC1.1 0x00AEAC24 PC1.0 0x00AD5314 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> sCameraPathDir;
// GLOBAL PC1.2.1 0x00B02D58 XB1.2.1 ? PC1.2 0x00B02D58 PC1.1 0x00AEAC60 PC1.0 0x00AD5350 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iCameraPathTake;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0040D4D0 XB1.2.1 0x82118058 PC1.2 0x0040D4A0 PC1.1 0x004085D0 PC1.0 0x00408700 XB1.0 ?.
void Main::Swap()
{
    // GLOBAL PC1.2.1 0x00B333C8 XB1.2.1 ? PC1.2 0x00B333C8 PC1.1 0x00AEAC60 PC1.0 0x00AD5350 XB1.0 ?. Name src: inferred
    static UInt32 g_uiCaptureCounter;
    // GLOBAL PC1.2.1 0x00B333B9 XB1.2.1 ? PC1.2 0x00B333B9 PC1.1 0x00AEAAE8 PC1.0 0x00AD51D8 XB1.0 ?. Name src: inferred
    static bool g_bCaptureActive;
    // GLOBAL PC1.2.1 0x00B33418 XB1.2.1 ? PC1.2 0x00B33418 PC1.1 0x00AEAD18 PC1.0 0x00AD5408 XB1.0 ?. Name src: inferred
    static SInt32 g_iFadeFrame;
    char acBuffer[MAX_PATH];
#ifdef VIBLIVION
    if (g_bRtStarted && std::this_thread::get_id() != g_kRtThreadId)
        RenderThreadSync();
    WorldSnap::bOn = FpsUnlock::bOptRenderThread;
    WorldSnap::Clear();
    SpeedTreeShader::PublishWindMatrices();  // main waits or is drawing: the frame's trees get one wind
    SpeedTreeLeafShader::PublishWindTimers();
    STLSPData::PublishAllLeafMaps();
#endif
    SetDeviceThreadMode(3);
    ResetAccumulatorStats();
    NiD3DRenderer* pr = ((NiD3DRenderer*)NiRenderer::GetRenderer());
    // Target the Xbox borrows to draw the menus over the image-space background; PC leaves it null.
    BSRenderedTexture* pMenuTarget = 0;
    if (Renderer::bGammaDirty)
        Renderer::UpdateGamma();
    if (pFaderManager->IsFaderVisible(FADER_TO_BLACK))
    {
#ifdef VIBLIVION
        // A load that starts in the black frames after frame 1 (a script teleporting right after the last load
        // finished) opens a new loading screen, but CreateFader keeps the fader that is already fully black, so frame 1
        // never comes round again to close it, and frame 10 takes the fader away from in front of it: the loading screen
        // then stays up for good. Give that load its own frame 1 and its own black frames.
        if (g_iFadeFrame >= 1 && Tile::GetMenuByClass(Interface::eLoadingMenu))
            g_iFadeFrame = 0;
#endif
        switch (++g_iFadeFrame)
        {
        case 1:
            tes->ShowLoadingMenu(false, 0, 0);
            g_processManager.SkipHighListFadeIn();
            break;
        case 10:
            pFaderManager->RemoveFader(FADER_TO_BLACK, false);
            pSaveLoadGame->SetFadingInFromSaveGame(false);
            if (pSaveLoadGame->GetAutosaveWhenFadedIn())
            {
                pSaveLoadGame->SetAutosaveWhenFadedIn(false);
                pSaveLoadGame->Autosave();
            }
            if (Main::spMenuBGTexture)
            {
                BSShaderManager::pTextureManager->ReturnRenderedTexture(Main::spMenuBGTexture);
                Main::spMenuBGTexture = 0;
                if (g_bMenuBGActive)
                    g_fMenuBGBlendValue = 0.0f;
                g_bMenuBGActive = false;
            }
            Main::bMenuBGReady = false;
#ifdef XENON
            Main::bMenuBGHasMenus = false;
#endif
            break;
        }
    }
    else
        g_iFadeFrame = 0;
    if (!Main::bMenuBGReady && Interface::GetMenuModeType() != Interface::eMainMenu && pPlayer->Get3D() && !pFaderManager->IsFadingIn(FADER_TO_BLACK))
    {
        if (!tes->GetInterior())
        {
            GridCellArray* pGridCells = tes->GetGridCellA();
            if (pGridCells && GridCellArray::GetRecreateCanopyShadowMaskTexture())
                pGridCells->RecreateCanopyShadowMaskTexture();
        }
        DrawWorld(0);
    }
    else
#ifdef XENON
    {
        if (!MoviePlayer::GetPlayingSequence())
            ((NiXenonRenderer*)pr)->AddRenderFence();
#endif
    if (Main::spMenuBGTexture)
    {
        if (BSShaderManager::bImageSpaceEffects)
        {
            BSShaderManager::SDInfo* pEntry;
            if (
#ifdef XENON
                Main::bMenuBGHasMenus || Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0) ||
#endif
                pFaderManager->IsFaderActive(FADER_TO_BLACK))
                pEntry = BSShaderManager::GetSDInfo(0xC);
            else
            {
#ifdef XENON
                pMenuTarget = BSShaderManager::pTextureManager->BorrowRenderedTexture(pr, BSTextureManager::TEX_MAIN_IMAGESPACE);
#endif
                pEntry = BSShaderManager::GetSDInfo(0x19);
            }
            if (pEntry)
                BSShaderManager::RenderImageSpaceEffect((BSImageSpaceShader*)(NiD3DShader*)pEntry->spShader, pr, Main::spMenuBGTexture, pMenuTarget);
        }
        else
        {
            BSRenderedTexture::Start(7, 0);
            MainRendererState* pState = (MainRendererState*)pr;
            if ((pState->m_eFrameState == 1 || pState->m_eOffScreenFrameState == 1) && pState->m_bRenderTargetGroupActive == 1)
                pr->Do_SetScreenSpaceCameraData(0);
            ((NiScreenElements*)Main::spMenuBGGeometry)->Draw(pr);
        }
    }
#ifdef XENON
    }
#endif
    RenderDebugShader();
#ifdef XENON // menus already drawn into the background are not drawn again
    if (!Main::bMenuBGHasMenus)
#endif
        Interface::Click(pMenuTarget);
#ifdef XENON // no screenshot key; the frame's fence and garbage are retired instead
    if (!MoviePlayer::GetPlayingSequence())
    {
        ((NiXenonRenderer*)pr)->RetireRenderFence();
        NiObjectGarbage::Update();
    }
#else
#ifdef VIBLIVION_SDL
    if (const char* pShot = FpsUnlock::QHarnessShot())
        ScreenShot::TakeScreenShot(pShot);
#endif
#ifdef VIBLIVION
    // on the render thread the keys main read before handing it the frame: main is polling them again
    bool bRtKeys = std::this_thread::get_id() == g_kRtThreadId;
    if (bRtKeys ? g_bRtShotPressed : pControls->GetUserAction(UACTN_SCREENSHOT, TF_PRESSED) != 0)
    {
        SInt32 iHeld = bRtKeys ? g_iRtShotHeld : pControls->GetKeyboardButton(0x9D, 0);
#else
    if (pControls->GetUserAction(UACTN_SCREENSHOT, TF_PRESSED))
    {
        SInt32 iHeld = pControls->GetKeyboardButton(0x9D, 0);
#endif
        if (!iHeld && !g_bCaptureActive)
        {
            ScreenShot::TakeScreenShot(0);
        }
        else
        {
            g_bCaptureActive = !g_bCaptureActive;
            if (g_bCaptureActive)
            {
                g_uiCaptureCounter = 0;
                iCameraPathTake.uValue.u++;
                sprintf(acBuffer, "%s%03d", sCameraPathDir.uValue.str, iCameraPathTake.uValue.u);
                CreateDirectoryA(acBuffer, 0);
                g_fCaptureFrameTime = iCameraPathFPS.uValue.u ? 1000.0f / (float)iCameraPathFPS.uValue.u : 0.0f;
            }
            else
                g_fCaptureFrameTime = 0.0f;
        }
    }
#endif
    if (!MoviePlayer::GetPlayingSequence() && ((MainRendererState*)pr)->m_eFrameState)
        EndAndDisplayFrame();
    if (pMenuTarget)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(pMenuTarget);
    Main::spWorldRoot->SetCameraScene();
    SetDeviceThreadMode(2);
}


// Renders the world into a texture and copies it out as 24-bit pixels.
#ifndef XENON // the Xbox body untiles the render target through XG instead of GetRenderTargetData
// Name src: inferred.
// FUNCTION PC1.2.1 0x00411B70 XB1.2.1 - PC1.2 0x00411B40 PC1.1 0x00411480 PC1.0 0x004115E0 XB1.0 -.
NiPixelData* TakeSaveGameScreenShot(UInt32* apHeight, UInt32* apWidth)
{
    NiD3DRenderer* pRenderer = Renderer::GetNIRenderer();
    rhi::Device* pDevice = pRenderer->GetD3DDevice();
    NiPixelFormat kFormat(*pRenderer->GetDefaultBackBuffer()->GetPixelFormat());
    NiTexture::FormatPrefs kPrefs;
    kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;
    kPrefs.m_eAlphaFmt = NiTexture::FormatPrefs::NONE;
    NiPointer<BSRenderedTexture> spTarget = BSRenderedTexture::Create(*apWidth, *apHeight, kPrefs, 1, 0);
    if (!spTarget)
    {
        Warning("ScreenShot: Unable to create render texture.");
        return 0;
    }
    float fRatio = (float)Renderer::GetScreenHeight() / Renderer::GetScreenWidth();
    SInt32 uiWidth = (SInt32)((SInt32)*apWidth * fRatio);
    pPlayer->UpdateCamera(0);
    NiRect<float> kPort;
    kPort.m_left = 0.0f;
    kPort.m_right = 1.0f;
    kPort.m_top = 1.0f;
    kPort.m_bottom = 1.0f - fRatio;
    (Main::WorldRootCamera())->SetViewPort(kPort);
    appMain->DrawWorld(spTarget);
    kPort.m_left = 0.0f;
    kPort.m_right = 1.0f;
    kPort.m_top = 1.0f;
    kPort.m_bottom = 0.0f;
    (Main::WorldRootCamera())->SetViewPort(kPort);
    rhi::Texture* pTexture = (rhi::Texture*)((NiDX9TextureData*)spTarget->GetTexture()->GetRendererData())->GetAsRenderedTexture()->GetD3DTexture();
    D3DSURFACE_DESC kDesc;
    pTexture->GetLevelDesc(0, &kDesc);
    rhi::Surface* pTargetSurface;
    pTexture->GetSurfaceLevel(0, &pTargetSurface);
    rhi::Surface* pSurface;
    if (pDevice->CreateOffscreenPlainSurface(*apWidth, *apHeight, kDesc.Format, D3DPOOL_SYSTEMMEM, &pSurface, 0))
    {
        Warning("ScreenShot: Unable to create image surface.");
        return 0;
    }
    pDevice->GetRenderTargetData(pTargetSurface, pSurface);
    pTargetSurface->Release();
    D3DLOCKED_RECT kRect;
    pSurface->LockRect(&kRect, 0, D3DLOCK_NOSYSLOCK);
    *apWidth = uiWidth;
    NiPixelData* pData = new NiPixelData(*apHeight, *apWidth, NiPixelFormat::RGB24, 1, 1);
    UInt8* pDst = pData->GetPixels();
    UInt8* pBits = (UInt8*)kRect.pBits;
    for (SInt32 i = 0; i < (SInt32)(*apHeight * *apWidth * 4); i += 4)
    {
        *pDst++ = pBits[i + 2];
        *pDst++ = pBits[i + 1];
        *pDst++ = pBits[i];
    }
    pSurface->UnlockRect();
    pSurface->Release();
    spTarget = 0;
    return pData;
}
#else
// Clears the renderer's cached texture stages and pixel shader.
void ClearTextureStages();

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211E2C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiPixelData* TakeSaveGameScreenShot(UInt32* apHeight, UInt32* apWidth)
{
    NiXenonRenderer* pRenderer = (NiXenonRenderer*)((NiRenderer*)Renderer::spRenderer.m_pObject);
    pRenderer->LockCriticalSection();
    NiPixelFormat kFormat(*pRenderer->GetDefaultBackBuffer()->GetPixelFormat());
    NiTexture::FormatPrefs kPrefs;
    kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;
    kPrefs.m_eAlphaFmt = NiTexture::FormatPrefs::NONE;
    NiPointer<BSRenderedTexture> spTarget = BSRenderedTexture::Create(*apWidth, *apHeight, kPrefs, 1, 0);
    if (!spTarget)
        return 0;
    float fRatio = (float)Renderer::GetScreenHeight() / Renderer::GetScreenWidth();
    SInt32 uiWidth = (SInt32)((SInt32)*apWidth * fRatio);
    pPlayer->UpdateCamera(0);
    NiRect<float> kPort;
    kPort.m_left = 0.0f;
    kPort.m_right = 1.0f;
    kPort.m_top = 1.0f;
    kPort.m_bottom = 1.0f - fRatio;
    (Main::WorldRootCamera())->SetViewPort(kPort);
    appMain->DrawWorld(spTarget);
    pRenderer->RetireRenderFence();
    kPort.m_left = 0.0f;
    kPort.m_right = 1.0f;
    kPort.m_top = 1.0f;
    kPort.m_bottom = 0.0f;
    (Main::WorldRootCamera())->SetViewPort(kPort);
    D3DTexture* pTexture = (D3DTexture*)((NiXenonTextureData*)spTarget->GetTexture()->GetRendererData())->GetAsRenderedTexture()->GetD3DTexture();
    D3DSURFACE_DESC kDesc;
    pTexture->GetLevelDesc(0, &kDesc);
    D3DTexture* pTarget = ((NiXenon2DBufferData*)spTarget->GetTexture()->GetBuffer()->GetRendererData())->m_pkTexture;
    D3DTexture* pImage;
    pRenderer->GetD3DDevice()->CreateTexture(*apHeight, *apWidth, 1, 0, (D3DFORMAT)0x28280086, D3DPOOL_SYSTEMMEM, &pImage, 0);
    D3DSurface* pTargetSurface;
    pTarget->GetSurfaceLevel(0, &pTargetSurface);
    D3DSurface* pSurface;
    pImage->GetSurfaceLevel(0, &pSurface);
    XGTEXTURE_DESC kTargetDesc;
    XGGetSurfaceDesc(pTargetSurface, &kTargetDesc);
    XGTEXTURE_DESC kImageDesc;
    XGGetSurfaceDesc(pSurface, &kImageDesc);
    D3DLOCKED_RECT kTargetRect;
    pTargetSurface->LockRect(&kTargetRect, 0, 0);
    D3DLOCKED_RECT kImageRect;
    pSurface->LockRect(&kImageRect, 0, 0);
    XGUntileSurface(kImageRect.pBits, kImageDesc.RowPitch, 0, kTargetRect.pBits, *apHeight, *apWidth, 0, kTargetDesc.BytesPerBlock);
    pTargetSurface->UnlockRect();
    pSurface->UnlockRect();
    pTargetSurface->Release();
    D3DLOCKED_RECT kRect;
    pSurface->LockRect(&kRect, 0, 0);
    *apWidth = uiWidth;
    NiPixelData* pData = new NiPixelData(*apHeight, *apWidth, NiPixelFormat::RGB24, 1, 1);
    UInt8* pDst = pData->GetPixels();
    UInt8* pBits = (UInt8*)kRect.pBits;
    for (SInt32 i = 0; i < (SInt32)(*apHeight * *apWidth * 4); i += 4)
    {
        *pDst++ = pBits[i + 2];
        *pDst++ = pBits[i + 1];
        *pDst++ = pBits[i];
    }
    pSurface->UnlockRect();
    pSurface->Release();
    pImage->Release();
    ClearTextureStages();
    spTarget = 0;
    pRenderer->UnlockCriticalSection();
    return pData;
}
#endif // !XENON

// Renderer of the render target group stack (BSShader.cpp).
// Pops every stacked render target group (BSRenderedTexture.cpp).

// The main and render windows.
// The window the device renders to: the main window in full screen, else a child of it.
// Renderer creation parameters.
// GLOBAL PC1.2.1 0x00B02C80 XB1.2.1 ? PC1.2 0x00B02C80 PC1.1 0x00AC4AF8 PC1.0 0x00AAF504 XB1.0 ?. Name src: OR PDB
const char* pAppClassName = "Oblivion";
// Multisample type used by the renderer.
// The created renderer.
// Folder the renderer info file is written to.
// Renderer capability flags written to RendererInfo.txt.

// Creates the Gamebryo renderer for the main window: creates the render window, the DX9 renderer with the display
// settings, checks the adapter and its caps, detects multi-GPU setups, and writes the capabilities to
// RendererInfo.txt. Only the outline of the caps and settings tables is recovered.
// GLOBAL PC1.2.1 0x00B42154 XB1.2.1 ? PC1.2 0x00BA3554 PC1.1 0x00B007B0 PC1.0 0x00AE6AF8 XB1.0 ?. Name src: inferred
extern rhi::Instance* g_pkD3D9;
// GLOBAL PC1.2.1 0x00B42E98 XB1.2.1 ? PC1.2 0x00B9E9D8 PC1.1 0x00B68E34 PC1.0 0x00B4F17C XB1.0 ?. Name src: inferred
extern bool g_abPassTypeEnabled[13];

// GLOBAL PC1.2.1 0x00B06A2C XB1.2.1 0x82A704CC PC1.2 0x00B06A2C PC1.1 0x00AEF1F0 PC1.0 0x00AD84C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> uGridsToLoad;
// GLOBAL PC1.2.1 0x00B2C67E XB1.2.1 ? PC1.2 0x00B2750E PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bLODLandPass;
// GLOBAL PC1.2.1 0x00B2C684 XB1.2.1 ? PC1.2 0x00B27514 PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern int g_iLoadedGridSize;
// Light, shadow, specular, environment map and eye environment map LOD distances (start, end).

// Main::InitSceneGraph: creates the world scene graph with its shadow scene node, the sky, weather and LOD
// roots, the shader system settings, and the static menu background.
extern SettingT<INISettingCollection> fLODLandVerticalBias;

// GLOBAL PC1.2.1 0x00B42D64 XB1.2.1 ? PC1.2 0x00B9E8A4 PC1.1 0x00B68CDC PC1.0 0x00B4F4C4 XB1.0 ?. Name src: inferred
extern NiNode* g_pkLODTreeParent;
// Whether the menus show a static background.
// GLOBAL PC1.2.1 0x00B33396 XB1.2.1 ? PC1.2 0x00B33396 PC1.1 0x00AEAAD8 PC1.0 0x00AD51C8 XB1.0 ?. Name src: OR PDB
bool Main::bStaticMenuBG;

// GLOBAL PC1.2.1 0x00B33397 XB1.2.1 ? PC1.2 0x00B33397 PC1.1 0x00AEAAD9 PC1.0 0x00AD51C9 XB1.0 ?. Name src: OR PDB
bool Main::bMenuBGReady;
#ifdef XENON
// GLOBAL PC1.2.1 - XB1.2.1 0x82AF1122 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
bool Main::bMenuBGHasMenus;
#endif

// GLOBAL PC1.2.1 0x00B33398 XB1.2.1 0x82AF1104 PC1.2 0x00B33398 PC1.1 0x00AEAAB8 PC1.0 0x00AD51A8 XB1.0 ?. Name src: OR PDB
Main* appMain;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSShaderManager::SetRenderer(NiD3DRenderer* apRenderer)
{
    pRenderer = apRenderer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00406950 XB1.2.1 0x821167D0 PC1.2 0x00406920 PC1.1 0x00406D10 PC1.0 0x00406E40 XB1.0 ?.
void Main::InitSceneGraph()
{
    Main::spWorldRoot = new SceneGraph("World", false, 0);
    ShadowSceneNode* pshadowSceneNode = new ShadowSceneNode;
    BSShaderManager::SetRenderer((NiD3DRenderer*)(NiRefObject*)(*(NiPointer<NiRefObject>*)&Renderer::spRenderer));
    const char* pDir = "data\\shaders\\";
    strcpy(g_acShaderDirectory, pDir);
    BSShaderManager::Initialize();
    pshadowSceneNode->cSceneGraphIndex = 0;
    BSShaderAccumulator::SetShadowSceneNode(0, pshadowSceneNode);
    BSShaderAccumulator::SetShadowSceneNode(0, pshadowSceneNode);
    g_bSeparateAmbientLight = false;
    g_bSeparateSpecularColor = false;
    UInt32 ilightingPasses = (Renderer::bDoAmbientPass.uValue.b == 1) | (Renderer::bDoDiffusePass.uValue.b == 1 ? 2 : 0) | (Renderer::bDoTexturePass.uValue.b == 1 ? 4 : 0) | (Renderer::bDoSpecularPass.uValue.b == 1 ? 8 : 0);
    ilightingPasses |= 0x10;
    ilightingPasses |= (Renderer::QDoCanopyShadowPass() && BSShaderManager::eShaderLevel >= 2 ? 0x20 : 0);
    BSShaderManager::iEnabledPasses = ilightingPasses;
    UInt32 uiMask = Renderer::QDoActorShadows() ? 8 : 0;
    uiMask |= Renderer::QDoStaticAndArchShadows() ? 2 : 0;
    BSShaderManager::uiObjectTypeShadowMask = uiMask;
    BSShaderManager::pTextureManager->PrecreateTextures(BSShaderManager::pRenderer);
    LoadBoundingSpehereTestGeometry();
    BSShaderManager::pObjectTypeCallback = TESObjectREFR::GetLightingObjectType;
    g_fShadowLightFogScale = 0.0f;
    Main::spWorldRoot->AttachChild(pshadowSceneNode, false);

    NiVertexColorProperty* pvertexColor = new NiVertexColorProperty;
    pvertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_AMB_DIFF);
    pvertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    pshadowSceneNode->AttachProperty(pvertexColor);
    NiZBufferProperty* pzBuffer = new NiZBufferProperty;
    pzBuffer->SetZBufferTest(true);
    pzBuffer->SetZBufferWrite(true);
    pshadowSceneNode->AttachProperty(pzBuffer);
    Main::spWireframe = new NiWireframeProperty;
    Main::spWireframe->SetWireframe(false);
    pshadowSceneNode->AttachProperty(Main::spWireframe);
    Main::spFog = new BSFogProperty;
    Main::spFog->SetFog(true);
    ((BSFogProperty*)Main::spFog)->SetDepth(1.0f);
    pshadowSceneNode->AttachProperty(Main::spFog);

    Main::spSkyRoot = new NiNode(0);
    Main::spSkyRoot->SetName("Sky");
    pshadowSceneNode->AttachChild(Main::spSkyRoot, false);
    Main::spWeatherRoot = new NiNode(0);
    Main::spWeatherRoot->SetName("Weather");
    Main::spWeatherRoot->AttachProperty(pzBuffer);
    Main::spWeatherRoot->AttachProperty(Main::spWireframe);
    Main::spWeatherRoot->AttachProperty(pvertexColor);
    pshadowSceneNode->AttachChild(Main::spWeatherRoot, false);
    Main::CreateMenuRootNode();
    Main::CreateMenuRootNode3D();

    Main::pLandLOD = new BSClearZNode;
    Main::pLandLOD->SetName("LODRoot");
    pshadowSceneNode->AttachChild(Main::pLandLOD, false);
    NiNode* plodnode = new NiNode(0);
    plodnode->SetName("LandLOD");
    Main::pLandLOD->AttachChild(plodnode, false);
    NiPoint3 kBias;
    kBias.x = 0.0f;
    kBias.y = 0.0f;
    kBias.z = fLODLandVerticalBias.uValue.f;
    plodnode->SetTranslate(kBias);
    plodnode = new NiNode(0);
    plodnode->SetName("DistantRefLOD");
    Main::pLandLOD->AttachChild(plodnode, false);
    NiNode* plodtreenode = new NiNode(0);
    plodtreenode->SetName("LOD Trees");
    plodnode->AttachChild(plodtreenode, false);
    g_pkLODTreeParent = plodtreenode;
    // the globals are set before the node is named and attached
    Main::pObjectLOD = new NiNode(0);
    Main::pObjectLOD->SetName("ObjectLODRoot");
    pshadowSceneNode->AttachChild(Main::pObjectLOD, false);
    Main::pMagicProjectile = new NiNode(0);
    Main::pMagicProjectile->SetName("MagicProjectileRoot");
    pshadowSceneNode->AttachChild(Main::pMagicProjectile, false);

    NiAVObject* pFirst = Main::spWorldRoot->GetCameraRoot();
    NiPoint3 kPos;
    kPos.x = 0.0f;
    kPos.y = 0.0f;
    kPos.z = 128.0f;
    pFirst->SetTranslate(kPos);
    Main::spWorldRoot->UpdateProperties();
    Main::spWorldRoot->UpdateEffects();
    Main::spWorldRoot->Update(0.0f, true);

    Main::bStaticMenuBG = Renderer::bStaticMenuBG.uValue.b;
    if (Main::spMenuBGGeometry || BSShaderManager::bImageSpaceEffects)
        return;
    Main::spMenuBGGeometry = new NiScreenElements(new NiScreenElementsData(false, false, 1, 1, 1, 4, 1, 2, 1));
    Main::spMenuBGGeometry->Insert(4);
    Main::spMenuBGGeometry->SetRectangle(0, 0.0f, 0.0f, 1.0f, 1.0f);
    Main::spMenuBGGeometry->UpdateBound();
    Main::spMenuBGGeometry->SetTextures(0, 0, 0.0f, 0.0f, 1.0f, 1.0f);
    NiVertexColorProperty* pvcprop = new NiVertexColorProperty;
    pvcprop->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    pvcprop->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    Main::spMenuBGGeometry->AttachProperty(pvcprop);
    NiMaterialProperty* pmatprop = new NiMaterialProperty;
    pmatprop->SetEmittance(NiColor::WHITE);
    Main::spMenuBGGeometry->AttachProperty(pmatprop);
    NiZBufferProperty* pzprop = new NiZBufferProperty;
    pzprop->SetZBufferTest(false);
    pzprop->SetZBufferWrite(false);
    Main::spMenuBGGeometry->AttachProperty(pzprop);
    NiTexturingProperty* ptexprop = new NiTexturingProperty;
    ptexprop->SetBaseTexture((NiTexture*)(BSRenderedTexture*)Main::spMenuBGTexture->GetTexture());
    ptexprop->SetBaseFilterMode(NiTexturingProperty::FILTER_NEAREST);
    ptexprop->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
    Main::spMenuBGGeometry->AttachProperty(ptexprop);
    Main::spMenuBGGeometry->UpdateProperties();
    Main::spMenuBGGeometry->Update(0.0f, true);
}

// Whether the shadows were turned off for the frame.
// GLOBAL PC1.2.1 0x00B06530 XB1.2.1 0x82A70264 PC1.2 0x00B06530 PC1.1 0x00AEE620 PC1.0 0x00AD7BD8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fAnimationMult;
// GLOBAL PC1.2.1 0x00B3BD00 XB1.2.1 0x82AF34FC PC1.2 0x00B3BD00 PC1.1 0x00AFE438 PC1.0 0x00AE4C60 XB1.0 ?. Name src: inferred
extern ProcessLists g_processManager;

// The world root, seen through its culling camera.

// Whether an actor casts a shadow this frame: not refractive and not invisible.
// Updates the shadows of the frame: turns the shadow scene on or off with the menu state, picks the actors that
// cast shadows (the player first) up to the interior or exterior count, then updates the shadow lights with the
// player's first person geometry and the sky hidden, and advances the sky.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x004073D0 XB1.2.1 0x82118DB0 PC1.2 0x004073A0 PC1.1 0x00406220 PC1.0 0x00406350 XB1.0 ?.
void __fastcall Main::DrawWorld_UpdateOffscreenBuffers(void* pass)
{
    // GLOBAL PC1.2.1 0x00B333F6 XB1.2.1 ? PC1.2 0x00B333F6 PC1.1 0x00B68EEC PC1.0 0x00B4F234 XB1.0 ?. Name src: inferred
    static bool g_bShadowPassDisabled;
    UInt32 uiFlags = 0;
    bool bMenu = Main::GetSceneIsComplex();
    bool bShadows = BSShaderManager::GetShadows();
    if (bShadows && bMenu)
    {
        BSShaderManager::iEnabledPasses &= ~0x10;
        g_bShadowPassDisabled = bShadows;
        BSShaderManager::GetShadowSceneNode(0)->ReleaseAllShadowMaps();
        BSShaderManager::pTextureManager->SetFrustumShadowTextureCount(NiRenderer::GetRenderer(), 0);
    }
    else if (g_bShadowPassDisabled && !bMenu)
    {
        BSShaderManager::iEnabledPasses |= 0x10;
        g_bShadowPassDisabled = bMenu;
        BSShaderManager::pTextureManager->SetFrustumShadowTextureCount(NiRenderer::GetRenderer(), tes->GetInterior()
            ? Renderer::iActorShadowCountInt.uValue.u : Renderer::iActorShadowCountExt.uValue.u);
    }
    BSShaderManager::GetAccumulator();
    if (!BSShaderAccumulator::bRequestRenderPassesScenegraph && BSShaderManager::GetShadows())
    {
        BSSimpleList<TESObjectREFR*>* pActors = g_processManager.GetActorsCloseToPlayer();
        ShadowSceneNode* pScene = BSShaderManager::GetShadowSceneNode(0);
        pScene->DisableAllShadowLights();
        SInt32 iMax = tes->GetInterior() ? Renderer::iActorShadowCountInt.uValue.i
            : Renderer::iActorShadowCountExt.uValue.i;
        BSShaderManager::pTextureManager->SetFrustumShadowTextureCount(NiRenderer::GetRenderer(), iMax);
        if (!iMax)
        {
            pScene->RemoveAllShadowLights();
        }
        else
        {
            ShadowSceneLight* pPlayerLight = 0;
            SInt32 iCount = 0;
            if ((pPlayer->Is3rdPerson() || GetVanityMode())
                && !(pPlayer->GetHorse() && (pPlayer->GetSitSleepState() == SIT_SLEEP_IS_SITTING || pPlayer->GetSitSleepState() == SIT_SLEEP_WAITING_FOR_SIT_ANIM
                    || pPlayer->GetSitSleepState() == SIT_SLEEP_WANT_TO_STAND))
                && !pPlayer->IsRefractive() && (float)pPlayer->GetActorValue(ActorValue::INVISIBILITY) == 0.0f)
            {
                pPlayerLight = pScene->AddShadowLight(pPlayer->Get3D(false));
                iCount = 1;
            }
            BSSimpleList<TESObjectREFR*>* pIter = pActors;
            do
            {
                Actor* pActor = (Actor*)pIter->m_item;
                if (!pActor || iCount >= iMax)
                    break;
                if (pActor->Get3D() && pActor->HasShadow() && !(pActor->GetHorse() && pActor->GetSitSleepState() == SIT_SLEEP_IS_SITTING)
                    && !pActor->IsRefractive() && (float)pActor->GetActorValue(ActorValue::INVISIBILITY) == 0.0f)
                {
                    pScene->AddShadowLight(pActor->Get3D());
                    iCount++;
                }
                pIter = pIter->m_pkNext;
            } while (pIter);
            pScene->SortShadowLights(pPlayerLight);
            NiAVObject* pFirstPerson = pPlayer->Get3D(true);
            if (pFirstPerson)
            {
                NiCullingProcess* pCuller = Main::spWorldRoot->pCuller;
                pCuller->SetCamera(Main::WorldRootCamera());
                bool bActorsCulled = TESObjectCELL::IsNodeCulled(TESObjectCELL::CCN_ACTOR);
                tes->ShowCellNode(TESObjectCELL::CCN_ACTOR, false, 1);
                bool bWaterCulled = TESObjectCELL::IsNodeCulled(TESObjectCELL::CCN_WATER);
                tes->ShowCellNode(TESObjectCELL::CCN_WATER, false, 1);
                NiAVObject* pSky = tes->GetSky()->GetRoot();
                bool bSkyCulled = pSky->GetAppCulled();
                pSky->SetAppCulled(true);
                bool bFirstCulled = pFirstPerson->GetAppCulled();
                pFirstPerson->SetAppCulled(true);
                NiNode* pGrass = TESTerrainLODManager::GetGrassNode();
                BSFadeNode::bFadeEnabled = false;
                bool bGrassCulled = false;
                if (pGrass)
                {
                    bGrassCulled = pGrass->GetAppCulled();
                    if (!Renderer::bShadowsOnGrass.uValue.b)
                        pGrass->SetAppCulled(true);
                }
                ShadowSceneLight* pLight = pScene->GetFirstShadowLight();
                SInt32 iLights = 0;
                while (pLight)
                {
                    NiLight* pkLight = pLight->GetLight();
                    if (pkLight)
                    {
                        bool bActive = (!(pLight->fShadowFadeElapsed >= BSShaderManager::fShadowFadeTime) || !(pLight->fShadowLODDimmerElapsed <= 0.1)) && (((NiLight*)pLight->GetLight())->m_uFlags & 1);
                        if (bActive)
                        {
                            if (((NiAVObject*)(NiRefObject*)pLight->spShadowScene)->m_uFlags & 1)
                                pLight->SetFadeTarget(0.0f, true);
                            else
                            {
                                if (iLights < iMax)
                                    ((NiLight*)pLight->GetLight())->m_uFlags &= ~1;
                                pLight->SetFadeTarget(0.0f, false);
                            }
                        }
                        if (iLights < iMax && !(((NiLight*)pLight->GetLight())->m_uFlags & 1)
                            && !(((NiAVObject*)(NiRefObject*)pLight->spShadowScene)->m_uFlags & 1))
                        {
                            NiBound kBound = ((NiAVObject*)(NiRefObject*)pLight->spShadowScene)->GetWorldBound();
                            pLight->ComputeWeightedShadowLight(0, kBound.m_kCenter);
                            pLight->TestFrustumCull(*pCuller);
                            if (pLight->usFrustumCull != 0xFF && pLight->fShadowLODDimmerTarget >= 0.05)
                            {
                                iLights++;
                                pLight->InsertUnusedFence();
                                pLight->AddObject((NiAVObject*)(SceneGraph*)Main::spWorldRoot);
                                if (Renderer::bActorSelfShadowing.uValue.b)
                                    pLight->AddObject((NiAVObject*)(NiRefObject*)pLight->spShadowScene);
                                ((ShadowSceneLight*)pLight)->RemoveUnusedGeom();
                            }
                            else
                                ((NiLight*)pLight->GetLight())->m_uFlags |= 1;
                        }
                        else
                            ((NiLight*)pLight->GetLight())->m_uFlags |= 1;
                    }
                    pLight = pScene->GetNextShadowLight();
                }
                if (!bActorsCulled)
                    tes->ShowCellNode(TESObjectCELL::CCN_ACTOR, true, 1);
                if (!bWaterCulled)
                    tes->ShowCellNode(TESObjectCELL::CCN_WATER, true, 1);
                pSky = tes->GetSky()->GetRoot();
                pSky->SetAppCulled(bSkyCulled);
                if (pGrass)
                    pGrass->SetAppCulled(bGrassCulled);
                BSFadeNode::bFadeEnabled = true;
                SetDeviceThreadMode(3);
                pScene->UpdateDynamicShadows(*(NiCullingProcess*)pCuller);
                SetDeviceThreadMode(2);
                pFirstPerson->SetAppCulled(bFirstCulled);
            }
        }
    }
    if (BSShaderManager::bDynamicWindowReflections && (!Interface::GetMenuMode() || Interface::InDialog() || pFaderManager->IsFaderVisible(FADER_TO_BLACK)
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
            || Sky::GetInstance()->bQueuedFullWindowUpdate
#endif
            ))
        Sky::GetInstance()->UpdateInterior(fAnimationMult.uValue.f * appTimer.GetSeconds());
}

class MessageHandler;

// GLOBAL PC1.2.1 0x00B39A60 XB1.2.1 ? PC1.2 0x00B39A60 PC1.1 0x00AF8960 PC1.0 0x00ADFAD8 XB1.0 ?. Name src: inferred
extern Setting* g_apTargetTypeNames[20];

// Releases a held reference and clears it.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void MainShutdown_Release(void*& arpObject)
{
    NiRefObject* pObject = (NiRefObject*)arpObject;
    if (pObject)
    {
        if (!InterlockedDecrement((LONG*)&pObject->m_uiRefCount) && pObject)
            delete pObject;
        arpObject = 0;
    }
}

// Shuts the game down: closes the archives, saves and frees the input, frees the scene roots and deletes the
// generated settings.
// FUNCTION PC1.2.1 0x0040C350 XB1.2.1 0x82115C28 PC1.2 0x0040C320 PC1.1 0x0040D070 PC1.0 0x0040D1A0 XB1.0 ?.
Main::~Main()
{
    ArchiveManager::CloseAll();
#ifndef XENON // the Xbox keeps no control bindings in the INI
    ((Controls*)pControls)->SaveControls();
#endif
    Main::pLandLOD = 0;
    Main::pObjectLOD = 0;
    Main::pMagicProjectile = 0;
    Controls* pOldControls = (Controls*)pControls;
    if (pOldControls)
        delete pOldControls;
    pControls = 0;
    // 1.2 change: the audio manager is no longer freed here.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    AudioManager* pOldAudioManager = pAudioManager;
    if (pOldAudioManager)
        delete pOldAudioManager;
    pAudioManager = 0;
#endif
#ifndef XENON // no scene graph debug window on the Xbox
    delete (NiTreeCtrl*)g_pkCaptureTarget;
#endif
    Main::spWorldRoot = 0;
    Main::spSkyRoot = 0;
    Main::spWeatherRoot = 0;
    Main::spWireframe = 0;
    Main::spFog = 0;
    Main::spMenuBGTexture = 0;
    Main::spMenuBGGeometry = 0;
    if (MessageHandler::pHandler && !MessageHandler::pHandler->bStatic)
        delete MessageHandler::pHandler;
    for (UInt32 i = 0; i < 3; i++)
    {
        SettingT<GameSettingCollection>* pSetting = (SettingT<GameSettingCollection>*)psDevice[i];
        if (pSetting)
            delete pSetting;
    }
    for (UInt32 i = 0; i < 0xEE; i++)
        delete (SettingT<GameSettingCollection>*)psKeyboard[i];
    for (UInt32 i = 0; i < 9; i++)
        delete (SettingT<GameSettingCollection>*)psMouse[i];
    for (UInt32 i = 0; i < 8; i++)
        delete (SettingT<GameSettingCollection>*)psJoystick[i];
    for (UInt32 i = 0; i < 29; i++)
        delete (SettingT<GameSettingCollection>*)psUserActions[i];
    for (UInt32 i = 0; i < 6; i++)
        delete (SettingT<GameSettingCollection>*)psWeaponTypes[i];
    for (UInt32 i = 0; i < 20; i++)
        delete (SettingT<GameSettingCollection>*)g_apTargetTypeNames[i];
    for (UInt32 i = 0; i < 31; i++)
        delete (SettingT<GameSettingCollection>*)psXboxGamepadText[i];
    for (UInt32 i = 0; i < 6; i++)
        delete (SettingT<GameSettingCollection>*)pfEnchantEffectLimits[i];
}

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

// The INI file name, "Oblivion.ini".
// GLOBAL PC1.2.1 0x00B02C84 XB1.2.1 ? PC1.2 0x00B02C84 PC1.1 0x00AC4AFC PC1.0 0x00AAF508 XB1.0 ?. Name src: OR PDB
const char* pAppININame = "Oblivion.ini";
// Whether the game disc was found.
// GLOBAL PC1.2.1 0x00B33394 XB1.2.1 ? PC1.2 0x00B33394 PC1.1 0x00AEAA80 PC1.0 0x00AD5170 XB1.0 ?. Name src: inferred
char g_cCDDrive;
// GLOBAL PC1.2.1 0x00B02020 XB1.2.1 ? PC1.2 0x00B02020 PC1.1 0x00AC3EC0 PC1.0 0x00AAE940 XB1.0 ?. Name src: inferred
extern MemoryHeap g_formHeap;
// The registry and INI setting collections. Declared as raw storage: the collections are abstract in our headers.
// GLOBAL PC1.2.1 0x00B3BD00 XB1.2.1 0x82AF34FC PC1.2 0x00B3BD00 PC1.1 0x00AFE438 PC1.0 0x00AE4C60 XB1.0 ?. Name src: inferred
extern ProcessLists g_processManager;
// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);
// The per-thread flags block.

// INI settings.
extern SettingT<INISettingCollection> sStartingCell;

const char* GetWarningFileName();
void FormHeap_Free(void* apMemory);
void (SendInitFlowMessage)(const char* format, ...);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
float ShaderTimer(bool abFrame);
#else
float ShaderTimer(bool abFrame, bool abGameTime);
#endif
void DestroyTreeManager();
// Lost-device notification of the renderer and frame hook; nothing to do. Folded with every return-true
// function.
// Name src: inferred.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool BSShader_vfunc_26_True(bool abArg)
{
    return true;
}

// Whether the cursor is shown over the window frame.
// GLOBAL PC1.2.1 0x00B02F99 XB1.2.1 ? PC1.2 0x00B02F99 PC1.1 0x00AEAD10 PC1.0 0x00AD5400 XB1.0 ?. Name src: inferred
bool g_bCursorShown;
// Set when the window loses activation.
// GLOBAL PC1.2.1 0x00B333F5 XB1.2.1 ? PC1.2 0x00B333F5 PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
bool g_bWindowDeactivated;

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void Main::SetActive(bool abValue)
{
    Controls*& rpControls = pControls;
    if (rpControls)
    {
#ifdef XENON // the pads keep no keystroke buffer to clear
        rpControls->Poll(0.0f, false, true);
#else
        rpControls->ClearKeystrokes();
        rpControls->Poll();
#endif
    }
#ifdef VIBLIVION
    // Harness always-active runs keep playing unfocused; pausing the timer there froze loading fades mid-way.
    if (!FpsUnlock::QAlwaysActive())
#endif
    {
        if (abValue)
            appTimer.Enable();
        else
            appTimer.Disable();
    }
    bGameActive = abValue;
}

// The main window's message handler: quits on WM_DESTROY, pauses the input and timer while inactive, shows the
// cursor over the frame only, and passes the mouse to the game.
#ifndef XENON // no Xbox counterpart (PC-only API)
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004060F0 XB1.2.1 - PC1.2 0x004060C0 PC1.1 0x004059D0 PC1.0 0x00405B00 XB1.0 -.
LRESULT CALLBACK WinProc(HWND ahWnd, UINT aiMsg, WPARAM awParam, LPARAM alParam)
{
    switch (aiMsg)
    {
    case WM_ACTIVATE:
        switch (LOWORD(awParam))
        {
        case WA_ACTIVE:
        case WA_CLICKACTIVE:
            if (!HIWORD(awParam) && appMain)
            {
                appMain->SetActive(true);
            }
            break;
        case WA_INACTIVE:
            if (appMain && !spcameraPath)
            {
                appMain->SetActive(false);
            }
            break;
        }
        return 0;
    case WM_WINDOWPOSCHANGED:
        if (Renderer::GetNIRenderer())
        {
            WINDOWPOS* pPos = (WINDOWPOS*)alParam;
            Renderer::Reposition(pPos->x, pPos->y);
        }
        break;
    case WM_DESTROY:
        if (appMain)
        {
            appMain->bQuitGame = 1;
        }
        break;
    case WM_ERASEBKGND:
        if (Renderer::hRendererWnd == ahWnd)
            return 1;
        break;
    case WM_NCHITTEST:
    {
        LRESULT iHit = DefWindowProcA(ahWnd, WM_NCHITTEST, awParam, alParam);
        if (appMain && appMain->GetControls())
        {
            if (iHit != HTCLIENT)
            {
                if (!g_bCursorShown)
                {
                    ShowCursor(TRUE);
                    g_bCursorShown = true;
                    return iHit;
                }
            }
            else
            {
                if (g_bCursorShown)
                {
                    while (ShowCursor(FALSE) > 0)
                        ;
                    g_bCursorShown = false;
                }
            }
        }
        return iHit;
    }
    case WM_MOUSEMOVE:
        if (appMain->WmMouseMove(LOWORD(alParam), HIWORD(alParam)))
            return 0;
        break;
    case WM_NCACTIVATE:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
        if (!awParam)
            g_bWindowDeactivated = true;
#endif
        break;
    case WM_SYSKEYUP:
        return 0;
    }
    return DefWindowProcA(ahWnd, aiMsg, awParam, alParam);
}
#endif // !XENON

#ifdef VIBLIVION_SDL
// WinProc's cases as SDL window events. Cursor hiding and WM_ERASEBKGND are SDL's.
struct PortMainEvents
{
    static void Activate(bool abActive)
    {
        if (!appMain)
            return;
        if (abActive)
            appMain->SetActive(true);
        else
        {
            g_bWindowDeactivated = true;
            if (!spcameraPath)
                appMain->SetActive(false);
        }
    }

    static void Moved(SInt32 aiX, SInt32 aiY)
    {
        if (Renderer::GetNIRenderer())
            Renderer::Reposition(aiX, aiY);
    }

    static void Quit()
    {
        if (appMain)
            appMain->bQuitGame = 1;
    }

    static bool MouseMove(SInt32 aiX, SInt32 aiY)
    {
        return appMain && appMain->WmMouseMove(aiX, aiY);
    }
};
#endif

// GLOBAL PC1.2.1 0x00B07D28 XB1.2.1 ? PC1.2 0x00B07D28 PC1.1 0x00AF1A08 PC1.0 0x00AD9ED8 XB1.0 ?. Name src: inferred
extern RegSettingCollection g_kRegSettingCollection;
// Releases the root of a 3D model when its last reference goes.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void ReleaseModelRoot(NiAVObject* apObject)
{
    if (!apObject)
        return;
    NiNode* pNode = apObject->IsNode();
    if (pNode && pNode->GetParent())
        NiPointer<NiAVObject> spDetached = pNode->GetParent()->DetachChild(apObject);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSSearchPath::InitCallback()
{
    NiStream::ms_pfnCreateSearchPath = (NiStream::CreateSearchPathFunction)GetBSSearchPath;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void FileFinder::Close()
{
    delete FileFinder::pFinder;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void FileFinder::AddPath(const char* apPath)
{
    if (FileFinder::pFinder)
        FileFinder::pFinder->_AddPath(apPath);
}
// Deletes the log files of the previous run.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void MessageHandler::Open()
{
    DeleteFileA(GetWarningFileName());
    DeleteFileA(GetProgramFlowFileName());
    DeleteFileA(GetProgrammerOutputFileName());
}

#ifndef XENON // the Xbox body has no window, INI path or disc checks and starts its own storage, launch data and threads
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0040DF80 XB1.2.1 - PC1.2 0x0040DF50 PC1.1 0x0040DB20 PC1.0 0x0040DC50 XB1.0 -.
int WINAPI WinMain(HINSTANCE hInInstance, HINSTANCE hPrevInstance, LPSTR pCmdLine, int nCmdShow)
{
#ifdef VIBLIVION
    FpsUnlock::Init();
#endif
#ifdef VIBLIVION_OBSE
    OBSEHooks::Init();
#endif
    char acIniPath[0x104];
    char acPath[0x104];
    sprintf(acIniPath, ".\\%s", pAppININame);
    if (GetPrivateProfileInt("General", "bUseMyGamesDirectory", 1, acIniPath))
    {
        acIniPath[0] = 0;
        SHGetFolderPathA(0, CSIDL_LOCAL_APPDATA, 0, 0, acPath);
        strcat(acPath, "\\Oblivion\\");
        CreateDirectoryA(acPath, 0);
        strcpy(BSUtilities::pLocalAppDataPath, acPath);
        SHGetFolderPathA(0, CSIDL_PERSONAL, 0, 0, acPath);
        strcat(acPath, "\\My Games\\");
        CreateDirectoryA(acPath, 0);
        strcat(acPath, "Oblivion\\");
        CreateDirectoryA(acPath, 0);
        strcpy(BSUtilities::pPersonalPath, acPath);
    }
    else
    {
        strcpy(BSUtilities::pLocalAppDataPath, ".\\");
        strcpy(BSUtilities::pPersonalPath, ".\\");
    }
    strcpy(acIniPath, BSUtilities::pPersonalPath);
    strcat(acIniPath, pAppININame);
    MessageHandler::Open();
    if (_access(acIniPath, 0) == -1)
    {
        strcpy(acPath, "Oblivion_default.ini");
        CopyFileA(acPath, acIniPath, TRUE);
    }

    // The disc checks. Without it the source is the unpatched compile the matcher compares against.
#ifdef GOG
    FindGameDisc();
    if (false)
#else
    if (!FindGameDisc())
#endif
    {
        char acValue[0x400];
        GetPrivateProfileString("CopyProtectionStrings", "sCopyProtectionTitle",
            sCopyProtectionTitle.uValue.str, acValue, 0x400, acIniPath);
        (Setting&)sCopyProtectionTitle = acValue;
        GetPrivateProfileString("CopyProtectionStrings", "sCopyProtectionMessage",
            sCopyProtectionMessage.uValue.str, acValue, 0x400, acIniPath);
        (Setting&)sCopyProtectionMessage = acValue;
        MessageBoxA(0, sCopyProtectionMessage.uValue.str,
            sCopyProtectionTitle.uValue.str, MB_ICONERROR | MB_TOPMOST);
        return 0;
    }
#ifdef GOG
    while (false)
#else
    while (!g_cCDDrive)
#endif
    {
        char acValue[0x400];
        GetPrivateProfileString("CopyProtectionStrings", "sCopyProtectionTitle2",
            sCopyProtectionTitle2.uValue.str, acValue, 0x400, acIniPath);
        (Setting&)sCopyProtectionTitle2 = acValue;
        GetPrivateProfileString("CopyProtectionStrings", "sCopyProtectionMessage2",
            sCopyProtectionMessage2.uValue.str, acValue, 0x400, acIniPath);
        (Setting&)sCopyProtectionMessage2 = acValue;
        if (MessageBoxA(0, sCopyProtectionMessage2.uValue.str,
                sCopyProtectionTitle2.uValue.str,
                MB_RETRYCANCEL | MB_ICONWARNING | MB_TOPMOST) == IDCANCEL)
            return 0;
        FindGameDisc();
    }

    HWND hRunning = FindWindowA(pAppClassName, 0);
#ifdef VIBLIVION
    // harness runs in separate folders, side by side; TES4_ALLOW_MULTI is the old name
    if (GetEnvironmentVariableA("VIBLIVION_ALLOW_MULTI", 0, 0) || GetEnvironmentVariableA("TES4_ALLOW_MULTI", 0, 0))
        hRunning = 0;
#endif
    if (hRunning)
    {
        SetForegroundWindow(hRunning);
        return 0;
    }
    DontRunFromTheNetwork(pAppClassName);
    // Pools of the form heap: block size, pool size and name.
    g_formHeap.CreatePool(8, 0xC00000, "Default Pool 8");
    g_formHeap.CreatePool(12, 0x800000, "Default Pool 12");
    g_formHeap.CreatePool(16, 0x400000, "Default Pool 16");
    g_formHeap.CreatePool(20, 0x400000, "Default Pool 20");
    g_formHeap.CreatePool(24, 0x800000, "Default Pool 24");
    g_formHeap.CreatePool(28, 0x400000, "Default Pool 28");
    g_formHeap.CreatePool(32, 0x800000, "Default Pool 32");
    g_formHeap.CreatePool(36, 0x400000, "Default Pool 36");
    g_formHeap.CreatePool(40, 0x400000, "Default Pool 40");
    g_formHeap.CreatePool(44, 0x400000, "Default Pool 44");
    g_formHeap.CreatePool(56, 0x2000000, "Default Pool 56");
    g_formHeap.CreatePool(68, 0x400000, "Default Pool 68");
    g_formHeap.CreatePool(72, 0x800000, "Default Pool 72");
    g_formHeap.CreatePool(96, 0x800000, "Default Pool 96");
    g_formHeap.CreatePool(100, 0x800000, "Default Pool 100");
    g_formHeap.CreatePool(48, 0x200000, "Default Pool 48");
    g_formHeap.CreatePool(52, 0x400000, "Default Pool 52");
    g_formHeap.CreatePool(64, 0x400000, "Default Pool 64");
    g_formHeap.CreatePool(80, 0x400000, "Default Pool 80");
    g_formHeap.CreatePool(92, 0x400000, "Default Pool 92");
    g_formHeap.CreatePool(108, 0x400000, "Default Pool 108");
    g_formHeap.CreatePool(120, 0x400000, "Default Pool 120");
    g_formHeap.CreatePool(200, 0x800000, "Default Pool 200");
    g_formHeap.CreatePool(0xD8, 0x400000, "NiGeometry Pool");
    g_formHeap.CreatePool(0xF4, 0x400000, "NiNode Pool");
    g_formHeap.CreatePool(0x100, 0x800000, "Default Pool 256");
    g_formHeap.CreatePool(0x108, 0x400000, "BSFadeNode Pool");
    g_memoryHeapCallback = (MemoryHeapCallback)HandleOutOfMemory;
    NiStaticDataManager::Init();
    NiSourceTexture::ms_bDestroyAppData = true;
    BSStream::InitLoaders();
    BSSearchPath::InitCallback();
    new SoundCollisionListener;
    new FileFinder;
    FileFinder::AddPath("Data");
    spTexturePalette = new BSTexturePalette(0x3F1);
    NiTexturePalette::k_pGlobalPalette = spTexturePalette;
    g_kRegSettingCollection.ReadSettingsFromFile("Software\\Bethesda Softworks\\Oblivion");
    SettingT<INISettingCollection>::stCollection.ReadSettingsFromFile(acIniPath);
#ifdef VIBLIVION
    // The [Mods] section's mod folders layer over Data; set them up before the archives open and plugins are listed.
    port::SetModList(acIniPath);
#endif
    ReadBlendSettings();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    FileFinder::CreateFileLoader();
#endif
    ArchiveManager::OpenMasterArchives();

#ifdef VIBLIVION_SDL
    port::WindowCallbacks kCallbacks = { PortMainEvents::Activate, PortMainEvents::Moved, PortMainEvents::Quit,
        PortMainEvents::MouseMove };
    HWND hWnd = (HWND)port::CreateMainWindow(pAppClassName, hInInstance, kCallbacks);
#else
    WNDCLASSA kClass;
    kClass.style = CS_HREDRAW | CS_VREDRAW;
    kClass.lpfnWndProc = WinProc;
    kClass.cbClsExtra = 0;
    kClass.cbWndExtra = 0;
    kClass.hInstance = hInInstance;
    kClass.hIcon = LoadIconA(hInInstance, MAKEINTRESOURCEA(0x65));
    kClass.hCursor = 0;
    kClass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    kClass.lpszMenuName = 0;
    kClass.lpszClassName = pAppClassName;
    RegisterClassA(&kClass);
    RECT kRect;
    kRect.left = 0;
    kRect.top = 0;
    kRect.right = 320;
    kRect.bottom = 240;
    AdjustWindowRect(&kRect, WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, FALSE);
    HWND hWnd = CreateWindowExA(0, pAppClassName, pAppClassName,
        WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, 0, 0, kRect.right - kRect.left,
        kRect.bottom - kRect.top, 0, 0, hInInstance, 0);
#endif
    appMain = new Main(hWnd, hInInstance);
    pFaderManager = new FaderManager;

    SendInitFlowMessage("Initializing Renderer...");
    appMain->InitRenderer();
    NiTexture::bLoadDirectToRenderer = true;
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->AddLostDeviceNotificationFunc(
        (NiDX9Renderer::LOSTDEVICENOTIFYFUNC)BSShader_vfunc_26_True, 0);
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->AddResetNotificationFunc((NiDX9Renderer::RESETNOTIFYFUNC)Main::ResetDeviceCallback, 0);
    BSFaceGenManager::InitializeSystem();

    SendInitFlowMessage("Initializing Shader System...");
#ifdef VIBLIVION
    g_pfnShaderLog = ShaderLogVarArgs;
#else
    g_pfnShaderLog = (void (*)(const char*, ...))ShaderErrorWarning;
#endif
    BSShaderManager::bImageSpaceEffects = Renderer::QDoImageSpaceEffects();
    g_pTexturePalette = spTexturePalette;
    BSShaderManager::pTimerFunction = ShaderTimer;
    BSShaderManager::SetGethitShaderParam(Renderer::fIniGetHitShader_HitTexOffset.uValue.f, Renderer::fIniGetHitShader_BlockedTexOffset.uValue.f,
        Renderer::fIniGetHitShader_BlurAmount.uValue.f);
    BSShaderManager::fLocalTreeMipMapLODBias = fLocalTreeMipMapLODBiasINI.uValue.f;
    BSShaderManager::fLODTreeMipMapLODBias = fLODTreeMipMapLODBiasINI.uValue.f;
    g_bShaderCacheFallback = bUseHardDriveCache.uValue.b;
    BSShaderManager::bDisplayLODLand = bDisplayLODLandINI.uValue.b;
    g_bUseLocalMapShader = Renderer::bUseLocalMapShader.uValue.b;
    if (BSShaderManager::bHDR)
    {
        g_fSpeedTreeSpecMult = Renderer::fIniSISpecularMultHDR.uValue.f;
        g_fSIEmitMult = Renderer::fIniSIEmmisiveMultHDR.uValue.f;
        BlurShader::iBlendType = (BlurShader::eBlendType)Renderer::iIniBlendTypeHDR.uValue.u;
        HDRShader::iBlurPasses = Renderer::iIniBlurPassesHDR.uValue.i;
        HDRShader::fBlurRadius = Renderer::fIniBlurRadiusHDR.uValue.f;
        HDRShader::iBlurPassesInterior = Renderer::iIniBlurPassesHDRInterior.uValue.i;
        HDRShader::fBlurRadiusInterior = Renderer::fIniBlurRadiusHDRInterior.uValue.f;
        HDRShader::fBrightClamp = Renderer::fBrightClamp.uValue.f;
        HDRShader::fBrightClampInterior = Renderer::fBrightClampInterior.uValue.f;
        HDRShader::fBrightScale = Renderer::fBrightScale.uValue.f;
        HDRShader::fBrightScaleInterior = Renderer::fBrightScaleInterior.uValue.f;
        HDRShader::fEyeAdaptSpeed = Renderer::fEyeAdaptSpeed.uValue.f;
        HDRShader::fEyeAdaptSpeedInterior = Renderer::fEyeAdaptSpeedInterior.uValue.f;
        HDRShader::fEmissiveHDRMult = Renderer::fEmissiveHDRMult.uValue.f;
        HDRShader::fEmissiveHDRMultInterior = Renderer::fEmissiveHDRMultInterior.uValue.f;
        HDRShader::fUpperLUMClamp = Renderer::fUpperLUMClamp.uValue.f;
        HDRShader::fUpperLUMClampInterior = Renderer::fUpperLUMClampInterior.uValue.f;
        HDRShader::fTargetLUM = Renderer::fTargetLUM.uValue.f;
        HDRShader::fTargetLUMInterior = Renderer::fTargetLUMInterior.uValue.f;
        SkyShader::fSunBrightness = Renderer::fIniSunBrightnessHDR.uValue.f;
        SkyShader::fSkyBrightness = Renderer::fIniSkyBrightnessHDR.uValue.f;
    }
    else
    {
        BSShaderManager::SetImageSpaceGlowParam(Renderer::iIniBlendType.uValue.u, Renderer::iIniBlurPasses.uValue.u,
            Renderer::fIniBlurRadius.uValue.f, Renderer::fIniAlphaAddInterior.uValue.f,
            Renderer::fIniAlphaAddExterior.uValue.f, Renderer::iIniBlurTexSize.uValue.u);
        SkyShader::fSunBrightness = Renderer::fIniSunBrightness.uValue.f;
        SkyShader::fSkyBrightness = Renderer::fIniSkyBrightness.uValue.f;
        g_fSpeedTreeSpecMult = Renderer::fIniSISpecularMult.uValue.f;
        g_fSIEmitMult = Renderer::fIniSIEmmisiveMult.uValue.f;
    }
#ifdef VIBLIVION
    Main::ApplyBloomOverHDR();
#endif

    appMain->InitSceneGraph();
    appMain->SetActive(true);
    InitBinkSound();
    MoviePlayer::StartSequence(MoviePlayer::sIntroSequence.uValue.str, false, -1);
    BSFaceGenManager::SetCamera((NiCamera*)Main::WorldRootCamera());
    BSTreeManager::pWorldCamera = (NiCamera*)Main::WorldRootCamera();
    AStarWorld::Initialize();
    PathBuilder::Initialize();
    Interface::Init(true);
    appMain->InitTES(Main::spWorldRoot);
    BSTreeManager::Create(false);

    NiPoint3 kPos;
    kPos.x = 2048.0f;
    kPos.y = 2048.0f;
    kPos.z = 128.0f;
    tes->SetWorldSpace((TESWorldSpace*)pDataHandler->GetWorldSpaceList()->m_item);
    pPlayer->Preload1stPersonAnimsFileList();
    ArchiveManager::CleanupArchiveStringsAfterStartup();
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
    pSaveLoadGame->m_bAllowChanges = 1;
#else
    TLS_BYTE(0x185) = 1;
#endif

    SendInitFlowMessage("Initializing Actor Locations...");
    g_processManager.InitPackageLocations();
    pDataHandler->UpdateAutoCalcNPCs();

    SendInitFlowMessage("Loading initial area...");
    bool bCell = strlen(sStartingCell.uValue.str) != 0;
    if (bCell || (strlen(sStartingCellX.uValue.str)
            && strlen(sStartingCellY.uValue.str)))
    {
        TESObjectCELL* pCell = 0;
        if (bCell)
        {
            pCell = pDataHandler->GetCellByEditorID(sStartingCell.uValue.str);
            if (!pCell)
            {
                SInt32 iX = 0;
                SInt32 iY = 0;
                TESWorldSpace* pWorld = pDataHandler->GetExtCellDataFromFileByEditorID(sStartingCell.uValue.str, iX, iY);
                if (pWorld)
                {
                    tes->SetWorldSpace(pWorld);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    kPos.x = (float)(iX << 12) + 2048.0f;
                    kPos.y = (float)(iY << 12) + 2048.0f;
#else
                    kPos.x = (float)(iX << 12) + 2048.0;
                    kPos.y = (float)(iY << 12) + 2048.0;
#endif
                    kPos.z = 0.0f;
                    tes->LeaveInterior(&kPos);
                    pCell = pDataHandler->GetCellFromCellCoord(iX, iY, pWorld, 0);
                }
            }
        }
        else
        {
            SInt32 iX = atol(sStartingCellX.uValue.str);
            SInt32 iY = atol(sStartingCellY.uValue.str);
            BSSimpleList<TESWorldSpace*>* pNode = pDataHandler->GetWorldSpaceList();
            TESWorldSpace* pWorld = pNode->m_item;
            while (pNode)
            {
                if (!pNode->m_pkNext && !pNode->m_item)
                    break;
                TESWorldSpace* pItem = (TESWorldSpace*)pNode->m_item;
                if (!_stricmp(pItem->GetFormEditorID(), sStartingWorld.uValue.str))
                {
                    pWorld = pItem;
                    break;
                }
                pNode = pNode->m_pkNext;
            }
            if (pWorld)
            {
                pCell = pWorld->LoadCell(iX, iY);
                if (!pCell)
                    pCell = pDataHandler->GetCellFromCellCoord(iX, iY, pWorld, 1);
            }
        }
        if (pCell)
        {
            if (pCell->GetInterior())
                tes->LoadInterior(pCell, &kPos);
            else
            {
                tes->SetWorldSpace(pCell->GetWorldSpace());
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                kPos.x = (float)(pCell->GetDataX() << 12) + 2048.0f;
                kPos.y = (float)(pCell->GetDataY() << 12) + 2048.0f;
#else
                kPos.x = (float)(pCell->GetDataX() << 12) + 2048.0;
                kPos.y = (float)(pCell->GetDataY() << 12) + 2048.0;
#endif
                kPos.z = 0.0f;
            }
        }
        else if (sStartingCell.uValue.str && *sStartingCell.uValue.str)
            Warning("Could not find starting cell '%s'.", sStartingCell.uValue.str);
        else if (sStartingCellX.uValue.str && sStartingCellY.uValue.str
            && *sStartingCellX.uValue.str && *sStartingCellY.uValue.str)
        {
            if (sStartingWorld.uValue.str && *sStartingWorld.uValue.str)
                Warning("Could not find starting cell (%s, %s) in worldspace '%s'.",
                    sStartingCellX.uValue.str, sStartingCellY.uValue.str,
                    sStartingWorld.uValue.str);
            else
                Warning("Could not find starting cell (%s, %s) in default Tamriel worldspace",
                    sStartingCellX.uValue.str, sStartingCellY.uValue.str);
        }
        else
            Warning("Could not find starting cell for INI data.");
        pDataHandler->SetMasterFileLargeBuffer((UInt32)-1);
        tes->InitGridCells(&kPos, true);
        tes->GetGridCellA()->AttachAllLand3D();
    }

    SendInitFlowMessage("Placing player...");
    TESObjectCELL* pStartCell = tes->GetInterior();
    NiPoint3 kRot;
    kRot.x = NiPoint3::ZERO.x;
    kRot.y = NiPoint3::ZERO.y;
    kRot.z = NiPoint3::ZERO.z;
    if (!pStartCell)
    {
        UInt32 uiCenter = uGridsToLoad.uValue.u >> 1;
        pStartCell = tes->GetGridCell(uiCenter, uiCenter)->pCell;
    }
    if (pStartCell)
        pStartCell->GetCOCPlacementInfo(kPos, kRot);
    pPlayer->SetHeading(kRot.z);
    pPlayer->SetPosition(kPos);
    if (pStartCell)
    {
        pStartCell->AddReference(pPlayer);
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW);
        pPlayer->Get3D(false)->UpdateProperties();
        BSShaderManager::GetShadowSceneNode(0)->AddShadowLight(pPlayer->Get3D(false));
    }
    pPlayer->InitScript();
    NiAVObject* pChild = Main::spWorldRoot->GetCameraRoot();
    pChild->SetTranslate(kPos);
    pChild = Main::spWorldRoot->GetCameraRoot();
    pChild->m_kLocal.m_Rotate = pPlayer->GetOrientation();
    pChild = Main::spWorldRoot->GetCameraRoot();
    pChild->Update(0.0f, true);
    Interface::InitSecond();
    for (BSSimpleList<SpellItem*>* pSpell = pPlayer->GetActorBase(false)->GetSpellList(); pSpell;
         pSpell = pSpell->m_pkNext)
    {
        if (!pSpell->m_pkNext && !pSpell->m_item)
            break;
        SpellItem* pItem = pSpell->m_item;
        if (((MagicItem*)pItem)->GetAssociatedSkill() == ActorValue::RESTORATION)
        {
            pPlayer->SetSelectedScroll(0);
            pPlayer->SetSelectedSpell(pItem ? (MagicItem*)pItem : 0);
            break;
        }
    }
    pPlayer->SaveInitialState();
    appMain->bOnIdle = 1;
    ArchiveManager::SetStartupFinished();
    if (!pPlayer->GetParentCell())
    {
        pDataHandler->SetMasterFileLargeBuffer((UInt32)-1);
        tes->ShowLoadingMenu(false, false, 0);
        MainMenu::Create();
        MoviePlayer::WaitForSequenceToEnd();
        BSRenderedTexture::Start(7, 0);
        EndAndDisplayFrame();
        BSShader_vfunc_26_True(false);
        MainMenu::PlayMainMenuMusic();
        MoviePlayer::Play(MoviePlayer::sMainMenuMovieIntro.uValue.str, true, true, false, false, false, false);
        MainMenu::StartTitleFade();
        MoviePlayer::bSuspendRendererForMovieLoad = false;
        BSShader_vfunc_26_True(true);
    }
    else
        MoviePlayer::WaitForSequenceToEnd();

    SendInitFlowMessage("Begin Idle loop...");
#ifndef VIBLIVION_SDL
    MSG kMsg;
    memset(&kMsg, 0, sizeof(kMsg));
    HWND hMainWnd = (HWND)appMain->GetWindow();
#endif
    for (;;)
    {
#ifdef VIBLIVION_SDL
        port::PumpEvents();
        if (appMain->bQuitGame)
        {
#ifdef VIBLIVION
            RenderThreadSync();
            RenderThreadStop();
#endif
            break;
        }
        if (!port::IsWindowActive() && !tes->bRunningCellTests && !tes->bRunningCellTests2
#else
        while (PeekMessageA(&kMsg, 0, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&kMsg);
            DispatchMessageA(&kMsg);
        }
        if (GetActiveWindow() != hMainWnd && !tes->bRunningCellTests && !tes->bRunningCellTests2
#endif
            && !spcameraPath
#ifdef VIBLIVION
            && !FpsUnlock::QAlwaysActive()
#endif
            )
            Sleep(50);
        else if (((NiD3DRenderer*)NiRenderer::GetRenderer())->GetD3DDevice()->TestCooperativeLevel() < 0)
        {
            NiD3DRenderer* pRenderer = ((NiD3DRenderer*)NiRenderer::GetRenderer());
            if (pRenderer->GetOffScreenFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME && pRenderer->GetFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME && pRenderer->Do_BeginFrame())
                pRenderer->m_eOffScreenFrameState = NiRenderer::FRAMESTATE_INSIDE_FRAME;
            pRenderer = ((NiD3DRenderer*)NiRenderer::GetRenderer());
            if (pRenderer->GetOffScreenFrameState() == NiRenderer::FRAMESTATE_INSIDE_FRAME && pRenderer->GetFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME && pRenderer->Do_EndFrame())
                pRenderer->m_eOffScreenFrameState = NiRenderer::FRAMESTATE_OUTSIDE_FRAME;
            if (((NiD3DRenderer*)NiRenderer::GetRenderer())->GetD3DDevice()->TestCooperativeLevel() >= 0
                && tes->pWaterSystem && TESWaterSystem::GetWaterEnabled() && !pSaveLoadGame->GetLoading())
                ((TESWaterSystem*)tes->GetWaterSystem())->UpdateWaterDepth();
            Sleep(50);
        }
        else
            appMain->OnIdle();
#ifdef VIBLIVION
        if (appMain->bQuitGame || appMain->bResetGame)
            RenderThreadSync();
        if (appMain->bQuitGame)
            RenderThreadStop();
#endif

        if (appMain->bQuitGame)
            break;
        if (!appMain->bResetGame)
            continue;

        // Back to the main menu: unload the world and restore the player's starting state.
        Repro::OnWorldReplaced();
        appMain->GetAudioManager()->MediaClose();
        if (pPlayer->GetParentCell())
            pPlayer->GetParentCell()->RemoveReference(pPlayer);
        ReleaseModelRoot(pPlayer->Get3D(true));
        ReleaseModelRoot(pPlayer->Get3D(false));
        tes->ClearAllCells(false, false);
        tes->iCurrentGridX = 0x7FFFFFFF;
        tes->iCurrentGridY = 0x7FFFFFFF;
        UInt32 uiFlags = pSaveLoadGame->GetChangeFlags(pPlayer, 0);
        pSaveLoadGame->SetLoading(true);
        pSaveLoadGame->RevertCurrentChanges(false);
        pPlayer->Set3D(0);
        ((TESNPC*)pPlayer->GetObjectReference())->ClearHead();
        pPlayer->ClearProcessItems();
        if (pPlayer->pCurrentProcess)
            pPlayer->pCurrentProcess->SetLightingShaderProperty(0);
        pPlayer->RestoreInitialState(uiFlags);
        pSaveLoadGame->CleanupMaps();
        pSaveLoadGame->PerformDeferredDeletions();
        pSaveLoadGame->SetLoading(false);
        pSaveLoadGame->PerformDeferredInitActorPackages();
        g_processManager.InitPackageLocations();
        pDataHandler->UpdateAutoCalcNPCs();
        Interface::CloseAllSupportMenus(false);
        MainMenu::PlayMainMenuMusic();
        MainMenu::Create();
        appMain->SetGame();
    }

    // Shutdown.
#if defined(VIBLIVION) && defined(__SWITCH__)
    ExitTrace("shutdown start");
#endif
    Repro::Shutdown();   // a running repro script's settings must not reach the INI written below
    appMain->bOnIdle = 0;
    if (NiParallelUpdateTaskManager::ms_pkManager)
        NiParallelUpdateTaskManager::Shutdown();
    pModelLoader->CancelAllFiles();
    MoviePlayer::Shutdown();
    AStarWorld::Release();
    PathBuilder::Release();
    PathHigh::ClearCachedStraightPaths();
    PathHigh::ClearCachedStandPoints();
#ifdef VIBLIVION
    // The fader roots live in the menu scene graph freed below; a menu still open at quit removes its fader later.
    if (pFaderManager)
        pFaderManager->ReleaseFaders();
#endif
    Main::FreeMenuRootNode();
    Main::FreeMenuRootNode3D();
    SpectatorEventsRunning.RemoveAllSpectatorEvents();
    Interface::Free();
    QuickKeysMenu::FreeQuickKeys();
    if (tes->GetSky())
        tes->GetSky()->DeleteInstance();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    appMain->GetAudioManager()->KillAllOfType((UInt32)-1);
    NiObjectGarbage::ClearAll();
#endif
    delete tes;
    appMain->FreeAudioManager();
#if defined(VIBLIVION) && defined(VIBLIVION_SDL)
    // whatever still holds the sound device: its SDL thread must not outlive the game (Switch: fatal after exit)
    ExitTrace("audio manager freed");
    port::AudioCloseForExit();
    ExitTrace("audio device closed");
#endif
    BSFaceGenManager::DestroySystem();
    DestroyTreeManager();
    EffectSettingCollection::DeleteInstance();
    ActiveEffect::FreeActiveEffects();
    delete pFaderManager;
    if (appMain)
    {
        delete appMain;
    }
    appMain = 0;
    ((SettingCollection<Setting>*)&SettingT<INISettingCollection>::stCollection)->WriteSettingsToFile(SettingT<INISettingCollection>::stCollection.pSettingFile);
    WriteBlendSettings();
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->RemoveResetNotificationFunc((NiDX9Renderer::RESETNOTIFYFUNC)Main::ResetDeviceCallback);
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->RemoveLostDeviceNotificationFunc(
        (NiDX9Renderer::LOSTDEVICENOTIFYFUNC)BSShader_vfunc_26_True);
    Renderer::Kill(true);
    FileFinder::Close();
    spTexturePalette = 0;
    NiStaticDataManager::Shutdown();
#if defined(_WIN32) && defined(VIBLIVION)
    AsyncShutdown();   // MainPosix does this after WinMain returns
#endif
#if defined(_WIN32) && defined(VIBLIVION_SDL)
    rhi::ShutdownForExit();
    port::ShutdownPlatform();
#endif
    return 0;
}
#else
// Xbox secondary heap: a MemoryHeap with its own lock that can chain a smaller child heap.
// Type location src: inferred.
class SecondaryMemoryHeap : public MemoryHeap
{
public:
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    inline void* operator new(size_t aSize) { return g_formHeap.Allocate(aSize, true); }
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    inline void operator delete(void* apMem) { g_formHeap.Free(apMem); }

    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821123C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    SecondaryMemoryHeap(UInt32 auiSize, UInt32 auiChildSize, UInt32 auiPools);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82112480 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    ~SecondaryMemoryHeap();
    // Allocates auiSize bytes plus an auiAlignment header whose last word holds the header size.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82112768 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void* AllocateAligned(UInt32 auiAlignment, UInt32 auiSize);
    // Allocates a page-aligned block, giving the slack before and after the page back to the heap.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821127E0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void* AllocatePage(UInt32 auiAlignment, UInt32 auiSize);
    // XMemAlloc for physical memory: small-pool requests go to the child heap.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82112538 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void* XAllocate(UInt32 auiSize, DWORD adwAttributes);
    // XMemSize for physical memory.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821126D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    SIZE_T XSize(void* apMem, DWORD adwAttributes);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool Contains(void* apMem) { return (uintptr_t)apMem >= pMemHeap && (uintptr_t)apMem < pMemHeap + uiHeapSize; }

    UInt32 uiFlags;            // 170 bit 0 set, pool count in bits 2-3. Name src: inferred
    UInt32 uiPools;            // 174. Name src: inferred
    BSCriticalSection kLock;   // 180. Name src: inferred
    SecondaryMemoryHeap* pChild;      // 200 optional smaller heap. Name src: inferred
};
// NiFile read error callback (BSDiscErrorThread.cpp).
void BSDiscReadErrorFunction();
// MoviePlayer.cpp. Name src: RAD Bink SDK
// MoviePlayer.cpp. Name src: RAD Bink SDK
// Xbox-only globals WinMain reads or writes, defined in other units.
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A6FC28 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Forces the utility drive to be formatted. Name src: inferred
extern bool g_bFormatUtilityDrive;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A6FBD8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bStartupDisableA;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A6FBE0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bStartupDisableB;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A6FBE8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Enables the parallel scene graph update. Name src: inferred
extern bool g_bUseParallelUpdate;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A86064 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bStartupOptionA;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A86451 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bStartupOptionB;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1529 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bParallelUpdateEnabled;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF159B PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bInitialLoadPending;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A71B84 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred. Path whose folder holds the idle animations
extern const char* g_pIdleAnimsBasePath;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF10FC PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Secondary heap. Name src: inferred
SecondaryMemoryHeap* g_pSecondaryHeap;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821123C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SecondaryMemoryHeap::SecondaryMemoryHeap(UInt32 auiSize, UInt32 auiChildSize, UInt32 auiPools)
{
    uiPools = auiPools;
    uiFlags = 0;
    uiFlags = (uiFlags & ~0x0F000000) | 0x4000;
    uiFlags = (uiFlags & ~0x30000000) | ((uiPools << 28) & 0x30000000) | 0x80000000;
    InitHeap(auiSize, true);
    pChild = 0;
    if (auiChildSize)
        pChild = new SecondaryMemoryHeap(auiChildSize, 0, 2);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82112480 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SecondaryMemoryHeap::~SecondaryMemoryHeap()
{
    if (pChild)
        delete pChild;
    DeleteHeap();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82112768 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void* SecondaryMemoryHeap::AllocateAligned(UInt32 auiAlignment, UInt32 auiSize)
{
    char* pMem;
    if (((uiFlags >> 28) & 3) == uiPools)
        pMem = (char*)Allocate(auiAlignment + auiSize, true);
    else
        pMem = (char*)AllocateOverflow(auiAlignment + auiSize, 0, true);
    pMem += auiAlignment;
    ((UInt16*)pMem)[-1] = (UInt16)auiAlignment;
    return pMem;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821127E0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void* SecondaryMemoryHeap::AllocatePage(UInt32 auiAlignment, UInt32 auiSize)
{
    char* pMem = (char*)AllocateAligned(auiAlignment, auiSize);
    char* pBlockMem = pMem - ((UInt16*)pMem)[-1];
    if (!Contains(pBlockMem))
        return pMem;
    UInt32 uiBefore = pMem - pBlockMem;
    UInt32 uiAfter = auiAlignment - uiBefore;
    Block* pBlock = (Block*)(pBlockMem - BLOCK_HEADER_SIZE);
    Block* pPage = 0;
    Block* pRest = 0;
    // Split the slack before the page off as its own block.
    if (uiBefore > 0x13)
    {
        pPage = (Block*)(pMem - 0xC);
        *pPage = *pBlock;
        ((UInt16*)pMem)[-1] = 4;
        iNumBlocks++;
        pPage->pPrevious = pBlock;
        pPage->size = auiSize + 4;
        pBlock->size = uiBefore - 0xC;
    }
    // Split the slack after the page off too, or leave it on the page.
    if (uiAfter < 0x10)
    {
        if (pPage)
            pPage->size += uiAfter;
        else
            pBlock->size += uiAfter;
    }
    else
    {
        pRest = (Block*)(pMem + auiSize);
        *pRest = *pBlock;
        iNumBlocks++;
        pRest->size = uiAfter - BLOCK_HEADER_SIZE;
        if (pPage)
            pRest->pPrevious = pPage;
        else
        {
            pRest->pPrevious = pBlock;
            pBlock->size = uiBefore + auiSize;
        }
    }
    Block* pLast = pRest ? pRest : pPage;
    if (!pLast)
        return pMem;
    if (pBlock == pBlockTail)
        pBlockTail = pLast;
    else
        pLast->Next()->pPrevious = pLast;
    if (pRest)
        Free(pRest->GetMem(0));
    if (pPage && pBlockMem)
        Free(pBlockMem);
    return pMem;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82112538 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void* SecondaryMemoryHeap::XAllocate(UInt32 auiSize, DWORD adwAttributes)
{
    g_kHeapLock.Enter("na");
    uiFlags = adwAttributes;
    if ((adwAttributes & 0x30000000) == 0x20000000 && uiPools != 2)
    {
        void* pMem = pChild->XAllocate(auiSize, adwAttributes);
        g_kHeapLock.Leave();
        return pMem;
    }
    void* pMem;
    switch ((adwAttributes >> 24) & 0xF)
    {
    case XALLOC_ALIGNMENT_DEFAULT:
    case XALLOC_PHYSICAL_ALIGNMENT_4K:
        pMem = AllocatePage(0x1000, auiSize);
        break;
    case XALLOC_PHYSICAL_ALIGNMENT_4:
        pMem = AllocateAligned(4, auiSize);
        break;
    case XALLOC_PHYSICAL_ALIGNMENT_8:
        pMem = AllocateAligned(8, auiSize);
        break;
    case XALLOC_PHYSICAL_ALIGNMENT_16:
        pMem = AllocateAligned(0x10, auiSize);
        break;
    case XALLOC_PHYSICAL_ALIGNMENT_32:
        pMem = AllocateAligned(0x20, auiSize);
        break;
    case XALLOC_PHYSICAL_ALIGNMENT_64:
        pMem = AllocateAligned(0x40, auiSize);
        break;
    case XALLOC_PHYSICAL_ALIGNMENT_128:
        pMem = AllocateAligned(0x80, auiSize);
        break;
    }
    if (adwAttributes & 0x40000000)
        memset(pMem, 0, auiSize);
    if (adwAttributes & 0x2000)
        XSetAttributesOnHeapAlloc(pMem, adwAttributes);
    g_kHeapLock.Leave();
    return pMem;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821126D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SIZE_T SecondaryMemoryHeap::XSize(void* apMem, DWORD adwAttributes)
{
    g_kHeapLock.Enter("na");
    uiFlags = adwAttributes;
    SIZE_T uiSize;
    if (!Contains(apMem) || (uiSize = ((UInt32*)apMem)[-1] & 0x0FFFFFFF) == 0)
        uiSize = XMemSizeDefault(apMem, adwAttributes);
    g_kHeapLock.Leave();
    return uiSize;
}

// Allocates from the form heap with an alignment header whose last byte holds the header size.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82111B08 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static void* AllocateFormAligned(UInt8 aucAlignment, UInt32 auiSize)
{
    char* pMem = (char*)g_formHeap.Allocate(aucAlignment + auiSize, true);
    UInt8 ucOffset = aucAlignment - ((aucAlignment - 1) & (uintptr_t)pMem);
    pMem[ucOffset - 1] = ucOffset;
    return pMem + ucOffset;
}

// XPhysicalAlloc that frees memory and retries until it succeeds.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82111AA8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
LPVOID XPhysicalAllocRetry(SIZE_T dwSize, ULONG_PTR ulPhysicalAddress, ULONG_PTR ulAlignment, DWORD flProtect)
{
    LPVOID pMem = XPhysicalAlloc(dwSize, ulPhysicalAddress, ulAlignment, flProtect);
    if (!pMem)
    {
        bool bProblem = MemoryHeap::MemoryProblem(dwSize);
        pMem = XPhysicalAllocRetry(dwSize, ulPhysicalAddress, ulAlignment, flProtect);
        MemoryHeap::EndMemoryProblem(bProblem);
    }
    return pMem;
}

extern bool g_bDeviceAcquired;

// False when the loading thread holds the render device and this thread does not own it.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82111B60 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool CanUseRenderDevice()
{
    if (g_bDeviceAcquired)
    {
        DWORD uiOwner = ((NiXenonRenderer*)(NiRenderer*)Renderer::GetNIRenderer())->GetD3DDevice()->QueryThreadOwnership();
        if (GetCurrentThreadId() != uiOwner)
            return false;
    }
    return true;
}

// The game's XMemAlloc: physical memory from the secondary heap, the rest from the form heap.
// Name src: XDK.
// FUNCTION PC1.2.1 - XB1.2.1 0x821118B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
LPVOID WINAPI XMemAlloc(SIZE_T dwSize, DWORD dwAllocAttributes)
{
    g_kHeapLock.Enter("na");
    if (dwAllocAttributes & 0x80000000)
    {
        void* pMem = g_pSecondaryHeap->XAllocate(dwSize, dwAllocAttributes);
        g_kHeapLock.Leave();
        return pMem;
    }
    void* pMem = 0;
    switch ((dwAllocAttributes >> 24) & 0xF)
    {
    case XALLOC_ALIGNMENT_DEFAULT:
    case XALLOC_ALIGNMENT_16:
        pMem = AllocateFormAligned(0x10, dwSize);
        break;
    case XALLOC_ALIGNMENT_4:
        pMem = AllocateFormAligned(4, dwSize);
        break;
    case XALLOC_ALIGNMENT_8:
        pMem = AllocateFormAligned(8, dwSize);
        break;
    }
    if (dwAllocAttributes & 0x40000000)
        memset(pMem, 0, dwSize);
    if (dwAllocAttributes & 0x2000)
        XSetAttributesOnHeapAlloc(pMem, dwAllocAttributes);
    g_kHeapLock.Leave();
    return pMem;
}

// The game's XMemFree.
// Name src: XDK.
// FUNCTION PC1.2.1 - XB1.2.1 0x821119B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
VOID WINAPI XMemFree(PVOID pAddress, DWORD dwAllocAttributes)
{
    g_kHeapLock.Enter("na");
    SecondaryMemoryHeap* pHeap = g_pSecondaryHeap;
    if (!(dwAllocAttributes & 0x80000000))
    {
        UInt32 uiAlignment = (dwAllocAttributes >> 24) & 0xF;
        if ((uiAlignment < 3 || uiAlignment == 4) && pAddress)
            g_formHeap.Free((char*)pAddress - ((UInt8*)pAddress)[-1]);
    }
    else if (pAddress)
    {
        g_kHeapLock.Enter("na");
        pHeap->uiFlags = dwAllocAttributes;
        char* pBlock = (char*)pAddress - ((UInt16*)pAddress)[-1];
        if ((dwAllocAttributes & 0x30000000) == 0x20000000 && pHeap->uiPools != 2)
            pHeap->pChild->Free(pBlock);
        else
            pHeap->Free(pBlock);
        g_kHeapLock.Leave();
    }
    g_kHeapLock.Leave();
}

// The game's XMemSize.
// Name src: XDK.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SIZE_T WINAPI XMemSize(PVOID pAddress, DWORD dwAllocAttributes)
{
    return g_pSecondaryHeap->XSize(pAddress, dwAllocAttributes);
}
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1123 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Set when the video mode runs at 50 Hz. Name src: inferred
bool g_bPALVideoMode;

// Moves the storage state object from one state to the next.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static inline void SetFileCacheState(SInt32 aiFrom1, SInt32 aiFrom2, SInt32 aiTo)
{
    SInt32 iState = pXFileCache->eState;
    if (iState == aiFrom1 || iState == aiFrom2)
        pXFileCache->eState = aiTo;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821139A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
int WINAPI WinMain(HINSTANCE hInInstance, HINSTANCE hPrevInstance, LPSTR pCmdLine, int nCmdShow)
{
    SYSTEMTIME kTime;
    GetLocalTime(&kTime);
    SeedRandom(kTime.wMilliseconds);
    XSetFileCacheSize(0x20000);
    // Pools of the form heap: block size, pool size and name.
    g_formHeap.CreatePool(8, 0xC00000, "Default Pool 8");
    g_formHeap.CreatePool(12, 0x800000, "Default Pool 12");
    g_formHeap.CreatePool(16, 0x400000, "Default Pool 16");
    g_formHeap.CreatePool(20, 0x400000, "Default Pool 20");
    g_formHeap.CreatePool(24, 0x800000, "Default Pool 24");
    g_formHeap.CreatePool(28, 0x400000, "Default Pool 28");
    g_formHeap.CreatePool(32, 0x800000, "Default Pool 32");
    g_formHeap.CreatePool(36, 0x400000, "Default Pool 36");
    g_formHeap.CreatePool(40, 0x400000, "Default Pool 40");
    g_formHeap.CreatePool(44, 0x400000, "Default Pool 44");
    g_formHeap.CreatePool(56, 0x2000000, "Default Pool 56");
    g_formHeap.CreatePool(68, 0x400000, "Default Pool 68");
    g_formHeap.CreatePool(72, 0x800000, "Default Pool 72");
    g_formHeap.CreatePool(96, 0x800000, "Default Pool 96");
    g_formHeap.CreatePool(100, 0x800000, "Default Pool 100");
    g_formHeap.CreatePool(48, 0x200000, "Default Pool 48");
    g_formHeap.CreatePool(52, 0x400000, "Default Pool 52");
    g_formHeap.CreatePool(64, 0x400000, "Default Pool 64");
    g_formHeap.CreatePool(80, 0x400000, "Default Pool 80");
    g_formHeap.CreatePool(92, 0x400000, "Default Pool 92");
    g_formHeap.CreatePool(108, 0x400000, "Default Pool 108");
    g_formHeap.CreatePool(120, 0x400000, "Default Pool 120");
    g_formHeap.CreatePool(200, 0x800000, "Default Pool 200");
    g_formHeap.CreatePool(0xD8, 0x400000, "NiGeometry Pool");
    g_formHeap.CreatePool(0xF4, 0x400000, "NiNode Pool");
    g_formHeap.CreatePool(0x100, 0x800000, "Default Pool 256");
    g_formHeap.CreatePool(0x108, 0x400000, "BSFadeNode Pool");
    g_formHeap.pfnCallback = (void*)HandleOutOfMemory;
    g_pSecondaryHeap = new SecondaryMemoryHeap(0x3700000, 0x69000, 3);
    g_pSecondaryHeap->pfnCallback = (void*)HandleOutOfMemory;
    MemoryHeap* pChild = g_pSecondaryHeap->pChild;
    if (pChild)
        pChild->pfnCallback = (void*)HandleOutOfMemory;
    NiStaticDataManager::Init();
    NiSourceTexture::ms_bDestroyAppData = true;
    NiFile::SetFileReadErrorFunc(BSDiscReadErrorFunction);
    BSStream::InitLoaders();
    BSSearchPath::InitCallback();
    new SoundCollisionListener;
    new FileFinder;
    FileFinder::AddPath("D:\\Data");
    spTexturePalette = new BSTexturePalette(0x3F1);
    NiTexturePalette::k_pGlobalPalette = spTexturePalette;
    AllIniFiles.LoadIniFiles();
    g_kRegSettingCollection.ReadSettingsFromFile("Software\\Bethesda Softworks\\Oblivion");
    SettingT<INISettingCollection>::stCollection.ReadSettingsFromFile(pAppININame);
    ReadBlendSettings();
    g_uiFileCacheBufferSize = 0x800000;
    XINPUT_STATE kInput;
    XInputGetState(0, &kInput);
    bool bMounted = false;
    bool bFormatUtility = kInput.Gamepad.wButtons || g_bFormatUtilityDrive;
    if (!bFormatUtility && !XMountUtilityDrive(FALSE, 0x2000, 0xFF000))
        bMounted = true;
    if (bFormatUtility && !XMountUtilityDrive(TRUE, 0x2000, 0xFF000))
        bMounted = true;
    pXFileCache = new XFileCache(bMounted);
    pXFileCache->StartThread();
    ArchiveManager::OpenMasterArchives();
    char acPatchPath[0x104];
    if (FileFinder::pFinder && FileFinder::pFinder->Exist("update:\\OblivionPatchTextures.bsa", acPatchPath, 1, (UInt32)-1))
        ArchiveManager::OpenArchive("update:\\OblivionPatchTextures.bsa", 0, 1);
    XNotifyListener::Instance();
    XGamerProfile::Init();

    appMain = new Main(0, 0);
    DWORD uiLaunchSize = 0;
    if (!XGetLaunchDataSize(&uiLaunchSize))
    {
        void* pLaunchData = FormHeap_Allocate(uiLaunchSize);
        if (!XGetLaunchData(pLaunchData, uiLaunchSize))
            appMain->pLaunchData = pLaunchData;
    }
    pFaderManager = new FaderManager;

    Renderer::Init((HWND)appMain->uiUnkXenon10[0], (HINSTANCE)appMain->uiUnkXenon10[1]);
    NiTexture::bLoadDirectToRenderer = true;
    BSFaceGenManager::InitializeSystem();

    g_pfnShaderLog = 0;
    BSShaderManager::pTimerFunction = ShaderTimer;
    BSShaderManager::bImageSpaceEffects = Renderer::QDoImageSpaceEffects();
    g_pTexturePalette = spTexturePalette;
    BSShaderManager::SetGethitShaderParam(Renderer::fIniGetHitShader_HitTexOffset.uValue.f, Renderer::fIniGetHitShader_BlockedTexOffset.uValue.f,
        Renderer::fIniGetHitShader_BlurAmount.uValue.f);
    BSShaderManager::fLocalTreeMipMapLODBias = fLocalTreeMipMapLODBiasINI.uValue.f;
    g_bShaderCacheFallback = bUseHardDriveCache.uValue.b;
    BSShaderManager::fLODTreeMipMapLODBias = fLODTreeMipMapLODBiasINI.uValue.f;
    BSShaderManager::bDisplayLODLand = bDisplayLODLandINI.uValue.b;
    g_bUseLocalMapShader = Renderer::bUseLocalMapShader.uValue.b;
    if (BSShaderManager::bHDR)
    {
        BlurShader::iBlendType = (BlurShader::eBlendType)Renderer::iIniBlendTypeHDR.uValue.u;
        g_fSpeedTreeSpecMult = Renderer::fIniSISpecularMultHDR.uValue.f;
        HDRShader::iBlurPasses = Renderer::iIniBlurPassesHDR.uValue.i;
        g_fSIEmitMult = Renderer::fIniSIEmmisiveMultHDR.uValue.f;
        HDRShader::iBlurPassesInterior = Renderer::iIniBlurPassesHDRInterior.uValue.i;
        HDRShader::fBlurRadius = Renderer::fIniBlurRadiusHDR.uValue.f;
        HDRShader::fBlurRadiusInterior = Renderer::fIniBlurRadiusHDRInterior.uValue.f;
        HDRShader::fBrightClamp = Renderer::fBrightClamp.uValue.f;
        HDRShader::fBrightClampInterior = Renderer::fBrightClampInterior.uValue.f;
        HDRShader::fBrightScale = Renderer::fBrightScale.uValue.f;
        HDRShader::fBrightScaleInterior = Renderer::fBrightScaleInterior.uValue.f;
        HDRShader::fEyeAdaptSpeed = Renderer::fEyeAdaptSpeed.uValue.f;
        HDRShader::fEyeAdaptSpeedInterior = Renderer::fEyeAdaptSpeedInterior.uValue.f;
        HDRShader::fEmissiveHDRMult = Renderer::fEmissiveHDRMult.uValue.f;
        HDRShader::fEmissiveHDRMultInterior = Renderer::fEmissiveHDRMultInterior.uValue.f;
        HDRShader::fUpperLUMClamp = Renderer::fUpperLUMClamp.uValue.f;
        HDRShader::fUpperLUMClampInterior = Renderer::fUpperLUMClampInterior.uValue.f;
        HDRShader::fTargetLUM = Renderer::fTargetLUM.uValue.f;
        HDRShader::fTargetLUMInterior = Renderer::fTargetLUMInterior.uValue.f;
        SkyShader::fSunBrightness = Renderer::fIniSunBrightnessHDR.uValue.f;
        SkyShader::fSkyBrightness = Renderer::fIniSkyBrightnessHDR.uValue.f;
    }
    else
    {
        BSShaderManager::SetImageSpaceGlowParam(Renderer::iIniBlendType.uValue.u, Renderer::iIniBlurPasses.uValue.u,
            Renderer::fIniBlurRadius.uValue.f, Renderer::fIniAlphaAddInterior.uValue.f,
            Renderer::fIniAlphaAddExterior.uValue.f, Renderer::iIniBlurTexSize.uValue.u);
        SkyShader::fSunBrightness = Renderer::fIniSunBrightness.uValue.f;
        SkyShader::fSkyBrightness = Renderer::fIniSkyBrightness.uValue.f;
        g_fSpeedTreeSpecMult = Renderer::fIniSISpecularMult.uValue.f;
        g_fSIEmitMult = Renderer::fIniSIEmmisiveMult.uValue.f;
    }
#ifdef VIBLIVION
    Main::ApplyBloomOverHDR();
#endif

    appMain->InitSceneGraph();
    appMain->SetActive(true);
    InitBinkSound();
    NiXenonRenderer* pRenderer = (NiXenonRenderer*)((NiRenderer*)Renderer::spRenderer.m_pObject);
    Create_Bink_shaders(pRenderer->m_pkD3DDevice9);
    XVIDEO_MODE kMode;
    memset(&kMode, 0, sizeof(kMode));
    XGetVideoMode(&kMode);
    if (kMode.RefreshRate == 50.0f)
        g_bPALVideoMode = true;
    MoviePlayer::StartSequence(MoviePlayer::sIntroSequence.uValue.str, false, -1);
    BSFaceGenManager::SetCamera((NiCamera*)Main::WorldRootCamera());
    BSTreeManager::pWorldCamera = (NiCamera*)Main::WorldRootCamera();
    bool bParallelUpdate = false;
    if (g_bStartupDisableA)
        g_bStartupOptionA = false;
    if (g_bUseParallelUpdate)
    {
        g_bParallelUpdateEnabled = true;
        bParallelUpdate = true;
    }
    if (g_bStartupDisableB)
        g_bStartupOptionB = false;
    if (bParallelUpdate)
        NiParallelUpdateTaskManager::Initialize(0x7FFFFFFF);
    if (bParallelUpdate)
    {
        NiProcessorAffinity kAffinity;
        kAffinity.m_eIdealProcessor = 16;
        kAffinity.m_uiAffinityMask = 16;
        NiParallelUpdateTaskManager::ms_pkManager->SetAffinity(kAffinity);
    }
    AStarWorld::Initialize();
    PathBuilder::Initialize();
    Interface::Init(true);
    SetFileCacheState(1, 2, 3);
    appMain->InitTES(Main::spWorldRoot);
    SetFileCacheState(2, 3, 1);
    BSTreeManager::Create(false);

    NiPoint3 kPos;
    kPos.x = 2048.0f;
    kPos.y = 2048.0f;
    kPos.z = 128.0f;
    tes->SetWorldSpace((TESWorldSpace*)pDataHandler->GetWorldSpaceList()->m_item);
    char acIdlePath[0x104];
    strcpy(acIdlePath, g_pIdleAnimsBasePath);
    char* pSlash = strrchr(acIdlePath, '\\');
    if (pSlash)
        strcpy(pSlash + 1, "IdleAnims");
    pIdleManager->AddRootIdleArray(acIdlePath);
    ArchiveManager::CleanupArchiveStringsAfterStartup();
    TLS_BYTE(0x185) = 1;

    g_processManager.InitPackageLocations();
    pDataHandler->UpdateAutoCalcNPCs();

    if (strlen(sStartingCell.uValue.str) || (strlen(sStartingCellX.uValue.str)
            && strlen(sStartingCellY.uValue.str)))
    {
        TESObjectCELL* pCell = 0;
        if (strlen(sStartingCell.uValue.str))
        {
            pCell = pDataHandler->GetCellByEditorID(sStartingCell.uValue.str);
            if (!pCell)
            {
                SInt32 iX = 0;
                SInt32 iY = 0;
                TESWorldSpace* pWorld = pDataHandler->GetExtCellDataFromFileByEditorID(sStartingCell.uValue.str, iX, iY);
                if (pWorld)
                {
                    tes->SetWorldSpace(pWorld);
                    kPos.x = (float)(iX << 12) + 2048.0f;
                    kPos.y = (float)(iY << 12) + 2048.0f;
                    kPos.z = 0.0f;
                    tes->LeaveInterior(&kPos);
                    pCell = pDataHandler->GetCellFromCellCoord(iX, iY, pWorld, 0);
                }
            }
        }
        else if (strlen(sStartingCellX.uValue.str) && strlen(sStartingCellY.uValue.str))
        {
            SInt32 iX = atol(sStartingCellX.uValue.str);
            SInt32 iY = atol(sStartingCellY.uValue.str);
            BSSimpleList<TESWorldSpace*>* pNode = pDataHandler->GetWorldSpaceList();
            TESWorldSpace* pWorld = pNode->m_item;
            while (pNode)
            {
                if (!pNode->m_pkNext && !pNode->m_item)
                    break;
                TESWorldSpace* pItem = (TESWorldSpace*)pNode->m_item;
                if (!_stricmp(pItem->GetFormEditorID(), sStartingWorld.uValue.str))
                {
                    pWorld = pItem;
                    break;
                }
                pNode = pNode->m_pkNext;
            }
            if (pWorld)
            {
                pCell = pWorld->LoadCell(iX, iY);
                if (!pCell)
                    pCell = pDataHandler->GetCellFromCellCoord(iX, iY, pWorld, 1);
            }
        }
        if (pCell)
        {
            if (pCell->GetInterior())
                tes->LoadInterior(pCell, &kPos);
            else
            {
                tes->SetWorldSpace(pCell->GetWorldSpace());
                kPos.x = (float)(pCell->GetDataX() << 12) + 2048.0f;
                kPos.y = (float)(pCell->GetDataY() << 12) + 2048.0f;
                kPos.z = 0.0f;
            }
        }
        pDataHandler->SetMasterFileLargeBuffer((UInt32)-1);
        tes->InitGridCells(&kPos, true);
        tes->GetGridCellA()->AttachAllLand3D();
    }

    TESObjectCELL* pStartCell = tes->GetInterior();
    NiPoint3 kRot;
    kRot.x = NiPoint3::ZERO.x;
    kRot.y = NiPoint3::ZERO.y;
    kRot.z = NiPoint3::ZERO.z;
    if (!pStartCell)
    {
        UInt32 uiCenter = uGridsToLoad.uValue.u >> 1;
        pStartCell = tes->GetGridCell(uiCenter, uiCenter)->pCell;
    }
    if (pStartCell)
        pStartCell->GetCOCPlacementInfo(kPos, kRot);
    pPlayer->SetHeading(kRot.z);
    pPlayer->SetPosition(kPos);
    if (pStartCell)
    {
        pStartCell->AddReference(pPlayer);
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW);
        pPlayer->Get3D(false)->UpdateProperties();
        BSShaderManager::GetShadowSceneNode(0)->AddShadowLight(pPlayer->Get3D(false));
    }
    pPlayer->InitScript();
    NiAVObject* pCameraRoot = Main::spWorldRoot->GetCameraRoot();
    pCameraRoot->SetTranslate(kPos);
    pCameraRoot = Main::spWorldRoot->GetCameraRoot();
    pCameraRoot->m_kLocal.m_Rotate = pPlayer->GetOrientation();
    pCameraRoot = Main::spWorldRoot->GetCameraRoot();
    pCameraRoot->Update(0.0f, true);
    Interface::InitSecond();
    for (BSSimpleList<SpellItem*>* pSpell = pPlayer->GetActorBase(false)->GetSpellList(); pSpell;
         pSpell = pSpell->m_pkNext)
    {
        if (!pSpell->m_pkNext && !pSpell->m_item)
            break;
        SpellItem* pItem = pSpell->m_item;
        if (((MagicItem*)pItem)->GetAssociatedSkill() == ActorValue::RESTORATION)
        {
            pPlayer->SetSelectedScroll(0);
            pPlayer->SetSelectedSpell(pItem ? (MagicItem*)pItem : 0);
            break;
        }
    }
    pPlayer->SaveInitialState();
    ArchiveManager::SetStartupFinished();
    appMain->bOnIdle = 1;
    SetFileCacheState(1, 2, 3);
    if (!pPlayer->GetParentCell())
    {
        pDataHandler->SetMasterFileLargeBuffer((UInt32)-1);
        tes->ShowLoadingMenu(false, false, 0);
        MainMenu::Create();
        TESGameSound::PreloadSound(XENON_DATA_ROOT "data\\sound\\fx\\ui\\menu\\focus\\ui_menu_focus_01.xma");
        TESGameSound::PreloadSound(XENON_DATA_ROOT "data\\sound\\fx\\ui\\menu\\focus\\ui_menu_focus_02.xma");
        TESGameSound::PreloadSound(XENON_DATA_ROOT "data\\sound\\fx\\ui\\menu\\focus\\ui_menu_focus_03.xma");
        TESGameSound::PreloadSound(XENON_DATA_ROOT "data\\sound\\fx\\ui\\menu\\ui_menu_ok.xma");
        TESGameSound::PreloadSound(XENON_DATA_ROOT "data\\sound\\fx\\ui\\menu\\ui_menu_bracket.xma");
        TESGameSound::PreloadSound(XENON_DATA_ROOT "data\\sound\\fx\\ui\\ui_message.xma");
        TESGameSound::PreloadSound(XENON_DATA_ROOT "data\\Music\\Explore\\atmosphere_01.xma");
        SetFileCacheState(2, 3, 1);
        MoviePlayer::WaitForSequenceToEnd();
        BSRenderedTexture::Start(7, 0);
        EndAndDisplayFrame();
        BSShader_vfunc_26_True(false);
        SetFileCacheState(1, 2, 3);
        MainMenu::PlayMainMenuMusic();
        AudioManager* pAudio = appMain->GetAudioManager();
        if (pAudio && pAudio->pMediaHandle && pAudio->pMediaHandle->IsValid())
        {
            for (UInt32 i = 0; pAudio->pMediaHandle && pAudio->pMediaHandle->IsValid()
                    && !pAudio->pMediaHandle->IsPlaying() && i < 2000; i++)
            {
                pAudio->UpdateAudio(Interface::GetMenuMode(), false);
                Sleep(1);
            }
        }
        MoviePlayer::bSuspendRendererForMovieLoad = true;
        bool bOpened = MoviePlayer::Open(MoviePlayer::sMainMenuMovieIntro.uValue.str, true, true, true);
        SetFileCacheState(2, 3, 1);
        MoviePlayer::Play(MoviePlayer::sMainMenuMovieIntro.uValue.str, true, true, false, true, false, bOpened);
        MainMenu::StartTitleFade();
        MoviePlayer::bSuspendRendererForMovieLoad = false;
        BSShader_vfunc_26_True(true);
    }
    else
    {
        MoviePlayer::WaitForSequenceToEnd();
        SetFileCacheState(2, 3, 1);
        if (pXFileCache->eState == 1)
            pXFileCache->eState = 2;
    }

    while (!appMain->bQuitGame)
    {
        appMain->OnIdle();
#ifdef VIBLIVION
        if (appMain->bQuitGame || appMain->bResetGame)
            RenderThreadSync();
        if (appMain->bQuitGame)
            RenderThreadStop();
#endif
        if (!appMain->bResetGame)
            continue;

        // Back to the main menu: unload the world and restore the player's starting state.
        Interface::LoadingPercent(Interface::eLoadingCellModels, 5.0f);
        appMain->GetAudioManager()->MediaClose();
        appMain->GetAudioManager()->KillAllOfType((UInt32)-1);
        Interface::LoadingPercent(Interface::eLoadingCellModels, 10.0f);
        if (pPlayer->GetParentCell())
            pPlayer->GetParentCell()->RemoveReference(pPlayer);
        Interface::LoadingPercent(Interface::eLoadingCellModels, 15.0f);
        ReleaseModelRoot(pPlayer->Get3D(true));
        Interface::LoadingPercent(Interface::eLoadingCellModels, 20.0f);
        ReleaseModelRoot(pPlayer->Get3D(false));
        Interface::LoadingPercent(Interface::eLoadingCellModels, 25.0f);
        tes->ClearAllCells(false, false);
        tes->iCurrentGridX = 0x7FFFFFFF;
        tes->iCurrentGridY = 0x7FFFFFFF;
        ((GridArray*)tes->pGridDistantA)->DetachAll();
        ((GridArray*)tes->pGridDistantA)->SetCenter(0x80000000, 0x80000000);
        pDataHandler->SetMasterFileLargeBuffer((UInt32)-3);
        UInt32 uiFlags = pSaveLoadGame->GetChangeFlags(pPlayer, 0);
        pSaveLoadGame->SetLoading(true);
        Interface::LoadingPercent(Interface::eLoadingCellGrid, 50.0f);
        pSaveLoadGame->RevertCurrentChanges(false);
        Interface::LoadingPercent(Interface::eLoadingCellGrid, 100.0f);
        pPlayer->Set3D(0);
        ((TESNPC*)pPlayer->GetObjectReference())->ClearHead();
        pPlayer->ClearProcessItems();
        if (pPlayer->pCurrentProcess)
            pPlayer->pCurrentProcess->SetLightingShaderProperty(0);
        Interface::LoadingPercent(Interface::eLoadingCellModels, 75.0f);
        pPlayer->RestoreInitialState(uiFlags);
        pSaveLoadGame->CleanupMaps();
        pSaveLoadGame->PerformDeferredDeletions();
        pSaveLoadGame->SetLoading(false);
        pSaveLoadGame->PerformDeferredInitActorPackages();
        g_processManager.InitPackageLocations();
        pDataHandler->UpdateAutoCalcNPCs();
        Interface::LoadingPercent(Interface::eLoadingCellModels, 85.0f);
        g_bInitialLoadPending = false;
        XNotifyListener::Instance()->uiDeviceID = (UInt32)-1;
        Interface::LoadingPercent(Interface::eLoadingCellModels, 90.0f);
        BSShaderManager::GetAccumulator()->ReleaseOcclusionQueries();
        pDataHandler->SetMasterFileLargeBuffer((UInt32)-1);
        Interface::LoadingPercent(Interface::eLoadingCellModels, 100.0f);
        tes->ShowLoadingMenu(false, false, 0);
        MainMenu::Create();
        appMain->SetGame();
        MainMenu::PlayMainMenuMusic();
    }

    // Shutdown.
#if defined(VIBLIVION) && defined(__SWITCH__)
    ExitTrace("shutdown start");
#endif
    Repro::Shutdown();   // a running repro script's settings must not reach the INI written below
    appMain->bOnIdle = 0;
    if (NiParallelUpdateTaskManager::ms_pkManager)
        NiParallelUpdateTaskManager::Shutdown();
    pModelLoader->CancelAllFiles();
    MoviePlayer::Shutdown();
    Free_Bink_shaders();
    AStarWorld::Release();
    PathBuilder::Release();
    PathHigh::ClearCachedStraightPaths();
    PathHigh::ClearCachedStandPoints();
    Main::FreeMenuRootNode();
    Main::FreeMenuRootNode3D();
    SpectatorEventsRunning.RemoveAllSpectatorEvents();
    Interface::Free();
    QuickKeysMenu::FreeQuickKeys();
    if (tes->GetSky())
        tes->GetSky()->DeleteInstance();
    appMain->GetAudioManager()->KillAllOfType((UInt32)-1);
    NiObjectGarbage::ClearAll();
    delete tes;
    appMain->FreeAudioManager();
#if defined(VIBLIVION) && defined(VIBLIVION_SDL)
    // whatever still holds the sound device: its SDL thread must not outlive the game (Switch: fatal after exit)
    ExitTrace("audio manager freed");
    port::AudioCloseForExit();
    ExitTrace("audio device closed");
#endif
    BSFaceGenManager::DestroySystem();
    DestroyTreeManager();
    EffectSettingCollection::DeleteInstance();
    ActiveEffect::FreeActiveEffects();
    delete pFaderManager;
    if (appMain)
    {
        delete appMain;
    }
    appMain = 0;
    if (pXFileCache)
        delete pXFileCache;
    pXFileCache = 0;
    ((SettingCollection<Setting>*)&SettingT<INISettingCollection>::stCollection)->WriteSettingsToFile(SettingT<INISettingCollection>::stCollection.pSettingFile);
    WriteBlendSettings();
    Renderer::Kill(true);
    FileFinder::Close();
    spTexturePalette = 0;
    NiStaticDataManager::Shutdown();
    if (g_pSecondaryHeap)
        delete g_pSecondaryHeap;
    return 0;
}
#endif // !XENON

// Name src: inferred.
// FUNCTION PC1.2.1 0x00404FD0 XB1.2.1 0x82126818 PC1.2 0x00405000 PC1.1 0x00404F60 PC1.0 0x00404F40 XB1.0 ?.
UInt32 BSStringT<char>::GetLength() const
{
    return Length();
}

#ifndef XENON // the Xbox build compiles these messages out
// Name src: inferred.
// FUNCTION PC1.2.1 0x00404EE0 XB1.2.1 - PC1.2 0x00404F10 PC1.1 0x00404730 PC1.0 0x00404740 XB1.0 ?.
void SendInitFlowMessage(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    MessageHandler::VSend(M_INITFLOW, format, args);
    va_end(args);
}
#endif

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

extern char g_kRaw_00B39C00[];
extern SettingT<INISettingCollection> bFileSkipModelChecks;
extern SettingT<INISettingCollection> bTreeTops;
extern SettingT<INISettingCollection> bSaveOnTravel;

extern void (Error)(const char* format, ...);

class NiAVObject;
class TESObjectREFR;

CRITICAL_SECTION* const g_pFaceGenCS = (CRITICAL_SECTION*)g_kRaw_00B39C00;

// Bounding box of a mobile object's avoidance phantom (PathAvoider.cpp).


void DoNothing();

void (Error)(const char* format, ...);

// Builds a box of the given extents in a colour.

#if OBLIVION_VERSION < OBLIVION_1_2_0214
static const float hkFactor = 0.142876729f;
#else
extern const double hkFactor;
#endif

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

#ifdef XENON
// Off the main thread a pass may need the D3D device or the scene graph: those passes map to ones that are
// safe there (the texture passes need to own the device, the detach passes jump to the last one).
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82113328 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static UInt32 GetThreadSafeMemoryPass(UInt32 auiPass)
{
    bool bOwnsDevice = Renderer::QCurrentThreadOwnsRenderer();
    switch (auiPass)
    {
    case 0:
        if (!bOwnsDevice)
            return 1;
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
    case 4:
        if (bOwnsDevice)
            break;
        return 6;
    case 5:
    case 6:
        return 6;
    case 7:
        return 7;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        return 16;
    }
    return auiPass;
}
#endif

// Out-of-memory handler: each pass frees more (textures, face models, interface textures, models, cells, spline
// caches, land LOD, distant objects by range, grass); returns the next pass, 0 once every pass failed.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00405D60 XB1.2.1 0x82113430 PC1.2 0x00405D30 PC1.1 0x004056D0 PC1.0 0x004056F0 XB1.0 ?.
UInt32 HandleOutOfMemory(void* apType, void* apSize, UInt32 auiPass, void* apReserved)
{
    bool ucSaved = MessageHandler::bDisableWarningMessageBox.uValue.b;
    MessageHandler::bDisableWarningMessageBox.uValue.b = 1;
    if (apType)
    {
        MessageHandler::bDisableWarningMessageBox.uValue.b = ucSaved;
        return 0;
    }
    DWORD uiThread = GetCurrentThreadId();
    // 1.2 change: the passes no longer log, and they were reordered and extended with the unshared geometry and
    // the first-problem passes.
#if OBLIVION_VERSION < OBLIVION_1_1_425
    if (!auiPass)
    {
        MEMORYSTATUS kStatus;
        GlobalMemoryStatus(&kStatus);
        MemoryHeap::Stats kStats;
        g_formHeap.GetStats(&kStats, true);
        MemoryWarning("%08X: MemoryProblem (%i bytes) Initial Pass:  Global Memory Free: %i  Heap Free: %i  Physical Heap Free: %i",
            uiThread, apSize, kStatus.dwAvailPhys, kStats.uiFreeBytes, -1);
        TESObjectCELL::ExteriorWorld()->StopBatchingRemovals(false);
    }
    switch (auiPass)
    {
    case 0:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Clean up unused textures", uiThread, 0);
        tes->CleanUpUnusedTextures(true);
        break;
    case 1:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Unload cached Facegen EGM and EGT data", uiThread, 1);
        if (!BSFaceGenManager::HasQueuedHeads())
        {
            BSFaceGenManager::UnloadAllCachedEGMAndEGTData();
            tes->CleanUpUnusedTextures(true);
        }
        break;
    case 2:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Clean up menu textures", uiThread, 2);
        Interface::ForceTextureRelease();
        break;
    case 3:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Unload unused models", uiThread, 3);
        pModelLoader->ClearUnusedModels();
        break;
    case 4:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Clear cell caches", uiThread, 4);
        tes->ClearAllCells(true, false);
        pModelLoader->ClearUnusedModels();
        tes->CleanUpUnusedTextures(true);
        CIdvBezierSpline::ClearCache();
        break;
    case 5:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Detach Distant Land", uiThread, 5);
        if (tes->GetWorldSpace() && tes->GetWorldSpace()->GetTerrainLODManager())
        {
            tes->GetWorldSpace()->GetTerrainLODManager();
            TESTerrainLODManager::SetLandLODEnabled(false);
            tes->GetWorldSpace()->GetTerrainLODManager();
            TESTerrainLODManager::UpdateLODTerrain(NiPoint3::ZERO, false);
            tes->CleanUpUnusedTextures(true);
        }
        break;
    case 6:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Downgrade Shaders", uiThread, 6);
        break;
    case 7:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Detach Small Trees Far", uiThread, 7);
        DetachLoadedCellTrees(true, -NI_INFINITY, 100.0f);
        break;
    case 8:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Detach Medium Trees Far", uiThread, 8);
        DetachLoadedCellTrees(true, 100.0f, 250.0f);
        break;
    case 9:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Detach Large Trees Far", uiThread, 9);
        DetachLoadedCellTrees(true, 250.0f, NI_INFINITY);
        break;
    case 10:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Clearing Grass", uiThread, 10);
        if (TESTerrainLODManager::pGrassNode && !TESTerrainLODManager::pGrassNode->GetAppCulled())
        {
            TESTerrainLODManager::pGrassNode->SetAppCulled(true);
            bUpdateShaderGrass = false;
            TallGrassShaderProperty::ClearStaticMaps();
            tes->CleanUpUnusedTextures(true);
        }
        break;
    case 11:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Detach Small Trees Close", uiThread, 11);
        DetachLoadedCellTrees(false, -NI_INFINITY, 100.0f);
        break;
    case 12:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Detach Medium Trees Close", uiThread, 12);
        DetachLoadedCellTrees(false, 100.0f, 250.0f);
        break;
    case 13:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Detach Large Trees Close", uiThread, 13);
        DetachLoadedCellTrees(false, 250.0f, NI_INFINITY);
        break;
    default:
        Error("%08X: Out of Memory Error - All passes failed.  The game will exit now.", uiThread);
        break;
    }
    MEMORYSTATUS kStatus;
    GlobalMemoryStatus(&kStatus);
    MemoryHeap::Stats kStats;
    g_formHeap.GetStats(&kStats, true);
    MemoryWarning("After MemoryProblem Pass %i:  Global Memory Free: %i  Heap Free: %i  Physical Heap Free: %i",
        auiPass, kStatus.dwAvailPhys, kStats.uiFreeBytes, -1);
    MessageHandler::bDisableWarningMessageBox.uValue.b = ucSaved;
    return auiPass + 1;
#else
    SInt32 iPass = auiPass;
#ifdef XENON
    if (uiThread != appMain->GetThread())
        iPass = GetThreadSafeMemoryPass(iPass);
#endif
    switch (iPass)
    {
    case 0:
        tes->CleanUpUnusedTextures(true);
        break;
    case 1:
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.2 change: the FaceGen data is unloaded even with head builds queued.
        if (BSFaceGenManager::HasQueuedHeads())
            break;
#endif
        BSFaceGenManager::UnloadAllCachedEGMAndEGTData();
        tes->CleanUpUnusedTextures(true);
        break;
#ifdef XENON // the Xbox turns the sound cache off first
    case 2:
        appMain->GetAudioManager()->ComposeMessage(ENABLE_SOUND_CACHE, 0, 0, 0, 0);
        Sleep(2);
        break;
#else
    case 2:
#endif
    case 3:
        if (!Interface::GetMenuMode() || Interface::GetLoadingMenuVisible())
            Interface::ForceTextureRelease();
        break;
    case 4:
        pModelLoader->ClearUnusedModels();
        break;
    case 5:
        tes->ClearAllCells(true, false);
        tes->GetGridDistantArray()->UnloadAll();
        pModelLoader->ClearUnusedModels();
        tes->CleanUpUnusedTextures(true);
        break;
    case 6:
#ifdef XENON
        NiObjectGarbage::ClearAll();
#endif
        CIdvBezierSpline::ClearCache();
        break;
    case 7:
#ifdef XENON // the Xbox shrinks the audio stream buffers instead
        if (!g_bAudioStreamBuffersLimited || g_uiFileCacheBufferSize > 0x2000)
        {
            g_iAudioStreamBufferCount = 3;
            g_uiFileCacheBufferSize = 0x2000;
            g_bAudioStreamBuffersLimited = true;
            appMain->GetAudioManager()->MediaClose();
        }
        Sleep(2);
        break;
#endif
    case 8:
        // 1.2 change: the passes that detach scene graph data are skipped while the world renders.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        if (g_bRenderingWorld)
            break;
#endif
        if (tes->GetWorldSpace() && tes->GetWorldSpace()->GetTerrainLODManager())
        {
            tes->GetWorldSpace()->GetTerrainLODManager();
            TESTerrainLODManager::SetLandLODEnabled(false);
            tes->GetWorldSpace()->GetTerrainLODManager();
            TESTerrainLODManager::UpdateLODTerrain(NiPoint3::ZERO, false);
            tes->CleanUpUnusedTextures(true);
        }
        break;
    case 9:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: skipped while the world renders.
        if (!g_bRenderingWorld)
#endif
            DetachLoadedCellTrees(true, -NI_INFINITY, 100.0f);
        break;
    case 10:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: skipped while the world renders.
        if (!g_bRenderingWorld)
#endif
            DetachLoadedCellTrees(true, 100.0f, 250.0f);
        break;
    case 11:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: skipped while the world renders.
        if (!g_bRenderingWorld)
#endif
            DetachLoadedCellTrees(true, 250.0f, NI_INFINITY);
        break;
    case 12:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: skipped while the world renders.
        if (g_bRenderingWorld)
            break;
#endif
        if (TESTerrainLODManager::pGrassNode && !TESTerrainLODManager::pGrassNode->GetAppCulled())
        {
            TESTerrainLODManager::pGrassNode->SetAppCulled(true);
            bUpdateShaderGrass = false;
            TallGrassShaderProperty::ClearStaticMaps();
            tes->CleanUpUnusedTextures(true);
        }
        break;
    case 13:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: skipped while the world renders.
        if (!g_bRenderingWorld)
#endif
            DetachLoadedCellTrees(false, -NI_INFINITY, 100.0f);
        break;
    case 14:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: skipped while the world renders.
        if (!g_bRenderingWorld)
#endif
            DetachLoadedCellTrees(false, 100.0f, 250.0f);
        break;
    case 15:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: skipped while the world renders.
        if (!g_bRenderingWorld)
#endif
            DetachLoadedCellTrees(false, 250.0f, NI_INFINITY);
        break;
    case 16:
        if (!g_bFirstMemoryProblem)
        {
            iPass = -1;
        }
#ifdef XENON // then the reserve block goes
        else if (appMain->pReserveMemory)
        {
            g_kHeapLock.Enter("HandleOutOfMemory");
            XPhysicalFree(appMain->pReserveMemory);
            appMain->pReserveMemory = 0;
            g_kHeapLock.Leave();
        }
#endif
        break;
    default:
#ifdef XENON // all passes failed: a repeated problem fails the allocation, the first one hangs
        if (!g_bFirstMemoryProblem)
        {
            iPass = -1;
            break;
        }
        for (;;)
        {
        }
#else
        Error("%08X: Out of Memory Error - All passes failed.  The game will exit now.", uiThread);
        break;
#endif
    }
    if (iPass != -1)
    {
        MEMORYSTATUS kStatus;
        GlobalMemoryStatus(&kStatus);
        MemoryHeap::Stats kStats;
        g_formHeap.GetStats(&kStats, true);
#ifdef XENON
        g_pSecondaryHeap->GetStats(&kStats, true);
        g_pSecondaryHeap->pChild->GetStats(&kStats, true);
#endif
    }
    MessageHandler::bDisableWarningMessageBox.uValue.b = ucSaved;
    return iPass + 1;
#endif
}

// Device lost/reset callback registered by the main loop: before the reset it
// releases the render resources (canopy shadow masks, the fade texture),
// afterwards it restarts the main menu movie and the water system.
#ifdef VIBLIVION
void Main::ApplyBloomOverHDR()
{
    // Bloom after the tone map; HDR keeps its blend type.
    if (BSShaderManager::bHDR && BSShaderManager::bBlurShader)
        BSShaderManager::SetImageSpaceGlowParam(Renderer::iIniBlendTypeHDR.uValue.u, Renderer::iIniBlurPasses.uValue.u,
            Renderer::fIniBlurRadius.uValue.f, Renderer::fIniAlphaAddInterior.uValue.f,
            Renderer::fIniAlphaAddExterior.uValue.f, Renderer::iIniBlurTexSize.uValue.u);
}

extern BSShaderManager::SDInfo* g_apShaderSDInfo[0x1C];
extern SettingT<INISettingCollection> bDisplayLODBuildings;
extern SettingT<INISettingCollection> bDisplayLODTrees;
extern SettingT<INISettingCollection> uGridDistantCount;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> iMinGrassSize;
extern SettingT<INISettingCollection> fGrassEndDistance;
extern SettingT<INISettingCollection> fGrassStartFadeDistance;
SettingT<INISettingCollection> iMaxAnisotropy("iMaxAnisotropy:Display", 0);

// What the running game was set up with, to tell which settings changed.
static bool s_bVideoSnapshot;
static bool s_bSnapLODBuildings, s_bSnapLODTrees;
static UInt32 s_uiSnapGridDistant;
static SInt32 s_iSnapMinGrass;
static float s_fSnapFOV;
static bool s_bSnapHDRSetting;
static uint64_t s_uiSavedIniHash;

// The ini settings' values, to tell whether there is anything to save.
static uint64_t IniSettingsHash()
{
    uint64_t uiHash = 1469598103934665603ull;
    INISettingCollection& kIni = SettingT<INISettingCollection>::stCollection;
    for (BSSimpleList<Setting*>* pNode = &kIni.SettingsA; pNode && pNode->m_item; pNode = pNode->m_pkNext)
    {
        Setting* pSetting = pNode->m_item;
        if (pSetting->DataType() == 6)   // a string
        {
            for (const char* p = pSetting->uValue.str; p && *p; ++p)
                uiHash = (uiHash ^ (UInt8)*p) * 1099511628211ull;
        }
        else
            uiHash = (uiHash ^ (uint64_t)pSetting->uValue.u) * 1099511628211ull;
    }
    return uiHash;
}

void Main::SnapshotVideoSettings()
{
    if (s_bVideoSnapshot)
        return;
    s_bVideoSnapshot = true;
    s_bSnapLODBuildings = bDisplayLODBuildings.uValue.b;
    s_bSnapLODTrees = bDisplayLODTrees.uValue.b;
    s_uiSnapGridDistant = uGridDistantCount.uValue.u;
    s_iSnapMinGrass = iMinGrassSize.uValue.i;
    s_fSnapFOV = SceneGraph::fDefaultFOV.uValue.f;
    s_bSnapHDRSetting = Renderer::GetHighDynamicRange();
    s_uiSavedIniHash = IniSettingsHash();
}

// The image-space settings as Renderer::Init and Main's start resolve them.
void Main::ApplyImageSpaceParams()
{
    if (BSShaderManager::bHDR)
    {
        g_fSpeedTreeSpecMult = Renderer::fIniSISpecularMultHDR.uValue.f;
        g_fSIEmitMult = Renderer::fIniSIEmmisiveMultHDR.uValue.f;
        BlurShader::iBlendType = (BlurShader::eBlendType)Renderer::iIniBlendTypeHDR.uValue.u;
        HDRShader::iBlurPasses = Renderer::iIniBlurPassesHDR.uValue.i;
        HDRShader::fBlurRadius = Renderer::fIniBlurRadiusHDR.uValue.f;
        HDRShader::iBlurPassesInterior = Renderer::iIniBlurPassesHDRInterior.uValue.i;
        HDRShader::fBlurRadiusInterior = Renderer::fIniBlurRadiusHDRInterior.uValue.f;
        HDRShader::fBrightClamp = Renderer::fBrightClamp.uValue.f;
        HDRShader::fBrightClampInterior = Renderer::fBrightClampInterior.uValue.f;
        HDRShader::fBrightScale = Renderer::fBrightScale.uValue.f;
        HDRShader::fBrightScaleInterior = Renderer::fBrightScaleInterior.uValue.f;
        HDRShader::fEyeAdaptSpeed = Renderer::fEyeAdaptSpeed.uValue.f;
        HDRShader::fEyeAdaptSpeedInterior = Renderer::fEyeAdaptSpeedInterior.uValue.f;
        HDRShader::fEmissiveHDRMult = Renderer::fEmissiveHDRMult.uValue.f;
        HDRShader::fEmissiveHDRMultInterior = Renderer::fEmissiveHDRMultInterior.uValue.f;
        HDRShader::fUpperLUMClamp = Renderer::fUpperLUMClamp.uValue.f;
        HDRShader::fUpperLUMClampInterior = Renderer::fUpperLUMClampInterior.uValue.f;
        HDRShader::fTargetLUM = Renderer::fTargetLUM.uValue.f;
        HDRShader::fTargetLUMInterior = Renderer::fTargetLUMInterior.uValue.f;
        SkyShader::fSunBrightness = Renderer::fIniSunBrightnessHDR.uValue.f;
        SkyShader::fSkyBrightness = Renderer::fIniSkyBrightnessHDR.uValue.f;
    }
    else
    {
        BSShaderManager::SetImageSpaceGlowParam(Renderer::iIniBlendType.uValue.u, Renderer::iIniBlurPasses.uValue.u,
            Renderer::fIniBlurRadius.uValue.f, Renderer::fIniAlphaAddInterior.uValue.f,
            Renderer::fIniAlphaAddExterior.uValue.f, Renderer::iIniBlurTexSize.uValue.u);
        SkyShader::fSunBrightness = Renderer::fIniSunBrightness.uValue.f;
        SkyShader::fSkyBrightness = Renderer::fIniSkyBrightness.uValue.f;
        g_fSpeedTreeSpecMult = Renderer::fIniSISpecularMult.uValue.f;
        g_fSIEmitMult = Renderer::fIniSIEmmisiveMult.uValue.f;
    }
    Main::ApplyBloomOverHDR();
    BSShaderManager::fSunlightDimmer = Renderer::GetHighDynamicRange() ? Renderer::GetSunlightDimmerHDR() : Renderer::fSunlightDimmer.uValue.f;
}

// HDR loads the other shader package; each shader reloads its programs from it.
static void ReloadShadersForHDR(bool abHDR)
{
    BSShaderManager::bHDR = abHDR;
    g_pkInitTable = new ShaderBuffer(ShaderBuffer::GetShaderBufferLevel());
    g_pkInitTable->Load(g_pkInitTable->pcFileName);
    if (!g_pkInitTable->pData)
    {
        delete g_pkInitTable;
        g_pkInitTable = 0;
    }
    for (int i = 1; i < 0x1C; i++)
    {
        BSShaderManager::SDInfo* pInfo = g_apShaderSDInfo[i];
        BSShader* pShader = pInfo ? (BSShader*)(NiD3DShader*)pInfo->spShader : 0;
        if (!pShader || (i == 8 && !abHDR))
            continue;   // HDRShader's programs exist only in the HDR packages; off, it leaves the image-space chain
        pShader->ReloadShaders();
    }
    if (abHDR)
        BSShaderManager::GetSDInfo(8);
    if (g_pkInitTable)
    {
        delete g_pkInitTable;
        g_pkInitTable = 0;
    }
    // The image-space chain picks HDR or bloom when it is made.
    if (g_pkShutdownCubeMapCameraData)
    {
        BSImageSpaceRenderer::Delete(g_pkShutdownCubeMapCameraData);
        g_pkShutdownCubeMapCameraData = new BSImageSpaceRenderer;
    }
}

// Re-reads every file texture at the current iTexMipMapSkip.
void Main::ReloadFileTextures()
{
    NiDX9Renderer* pRenderer = Renderer::spRenderer;
    if (!pRenderer)
        return;
    std::vector<NiPointer<NiTexture> > kTextures;
    NiTexture::ms_kTextureListCriticalSection.Lock();
    for (NiTexture* p = NiTexture::ms_pkHead; p; p = p->m_pkNext)
        if (p->GetRefCount())   // a texture at 0 is being destroyed on another thread
            kTextures.push_back(p);
    NiTexture::ms_kTextureListCriticalSection.Unlock();
    UInt32 uiReloaded = 0;
    for (NiTexture* p : kTextures)
    {
        NiSourceTexture* pSource = NiDynamicCast(NiSourceTexture, p);
        // Cube maps and textures built from pixel data (FaceGen, the map) have no file to read again.
        if (!pSource || NiIsKindOf(NiSourceCubeMap, pSource) || pSource->GetSourcePixelData() || !pSource->GetRendererData())
            continue;
        const char* pName = pSource->GetFilename();
        if (!pName || !*pName)
            continue;
        pRenderer->PurgeTexture(pSource);
        pRenderer->CreateSourceTextureRendererData(pSource);
        uiReloaded++;
    }
    rhi::Log("Display: %u textures reloaded at mip skip %d", uiReloaded, g_iTexMipMapSkip);
}

// Rebuilds and force-loads the distant grid, as SetLandLODEnableWithForceLoad does.
void Main::ReloadDistantLOD(bool abResize)
{
    GridDistantArray* pGrid = tes ? tes->GetGridDistantArray() : 0;
    if (!pGrid)
        return;
    if (abResize)
    {
        delete pGrid;   // cancels the pending distant loads (ClearItem)
        pGrid = new GridDistantArray;
        pGrid->Init();
        tes->pGridDistantA = pGrid;
    }
    else
        pGrid->DetachAll();
    bool bExterior = tes->GetWorldSpace() && pPlayer && pPlayer->GetParentCell() && !pPlayer->GetParentCell()->GetInterior();
    if (bExterior && TESTerrainLODManager::IsLandLODEnabled())
        TESTerrainLODManager::SetLandLODEnableWithForceLoad(true);
}

// The grass position buffers are sized for iMinGrassSize when the first LOD manager is made.
void Main::ApplyGrassDensity()
{
    SInt32 iMin = iMinGrassSize.uValue.i < 20 ? 20 : iMinGrassSize.uValue.i;
    iMinGrassSize.uValue.i = iMin;
    if (iMin < s_iSnapMinGrass)
    {
        SInt32 iCap = 0x800 / iMin;
        delete[] TESTerrainLODManager::pLowpositions;
        delete[] TESTerrainLODManager::pLowcolors;
        TESTerrainLODManager::pLowpositions = new NiPoint3[iCap * iCap];
        TESTerrainLODManager::pLowcolors = new float[iCap * iCap];
        s_iSnapMinGrass = iMin;   // the buffers now fit this size and anything sparser
    }
    TallGrassShaderProperty::RemoveAllGrass();   // remade around the camera by the per-frame grass update
}

#ifdef __SWITCH__
void Main::SwapSwitchProfile(bool abDocked)
{
    // Save first, so the outgoing profile keeps what was changed this session.
    INISettingCollection& kIni = SettingT<INISettingCollection>::stCollection;
    if (!Repro::bActive)
        ((SettingCollection<Setting>*)&kIni)->WriteSettingsToFile(kIni.pSettingFile);
    Main::SnapshotVideoSettings();
    if (!port::nx::SwapProfile(abDocked))
        return;
    for (unsigned long i = 0; i < port::nx::ProfileKeyCount(); i++)
    {
        // "Section:Key" in the ini, "Key:Section" as a setting name.
        const char* pKey = port::nx::ProfileKey(i);
        const char* pColon = pKey ? strchr(pKey, ':') : 0;
        if (!pColon)
            continue;
        char acName[128];
        snprintf(acName, sizeof(acName), "%s:%.*s", pColon + 1, (int)(pColon - pKey), pKey);
        Setting* pSetting = 0;
        if (kIni.Get(acName, pSetting) && pSetting)
            kIni.ReadSetting(*pSetting);
    }
    Main::ApplyVideoSettings(true);
}
#endif

void Main::ApplyVideoSettings(bool abFromIni)
{
    Main::SnapshotVideoSettings();
    if (abFromIni)
    {
        // What VideoMenu's Return hands to the engine itself.
        BSShaderManager::bDisplayLODLand = bDisplayLODLandINI.uValue.b;
        BSShaderManager::uiObjectTypeShadowMask = (Renderer::QDoActorShadows() ? 8 : 0) | (Renderer::QDoStaticAndArchShadows() ? 2 : 0);
        Renderer::SetSpecularStart(Renderer::fSpecularLODStartFade.uValue.f);
        SetShadowFilter(Renderer::iShadowFilter.uValue.i);
        tes->GetWaterSystem()->ToggleWaterResolution();
        BSShaderManager::bDynamicWindowReflections = Renderer::bDynamicWindowReflections.uValue.b;
        BSTreeManager::ResetTreeLODLimits();
    }
    // Image space first: the device's multisampling depends on HDR.
    bool bImageSpace = Renderer::QDoImageSpaceEffects() && BSShaderManager::eShaderLevel >= 2;
    bool bHDR = Renderer::GetHighDynamicRange() && bImageSpace && Renderer::bFloatBlend;
    bool bBlur = bImageSpace && Renderer::GetUseBlurShader();   // bloom runs after the HDR tone map when both are on
    BSShaderManager::bBlurShader = bBlur;
    // Only a changed setting swaps the shaders: startup may have resolved HDR differently (unsupported, say).
    if (Renderer::GetHighDynamicRange() != s_bSnapHDRSetting)
    {
        s_bSnapHDRSetting = Renderer::GetHighDynamicRange();
        if (bHDR != BSShaderManager::bHDR)
            ReloadShadersForHDR(bHDR);
    }
    ApplyImageSpaceParams();
    Renderer::ApplyDisplaySettings();
    rhi::SetAnisotropy(iMaxAnisotropy.uValue.i);
    if (Renderer::iTexMipMapSkip.uValue.i != g_iTexMipMapSkip)
    {
        g_iTexMipMapSkip = Renderer::iTexMipMapSkip.uValue.i;
        ReloadFileTextures();
    }
    UInt16 usShadow = (UInt16)Renderer::iShadowMapResolution.uValue.u;
    if (usShadow >= 128 && usShadow <= 4096 && usShadow != BSShaderManager::usShadowMapResolution && BSShaderManager::pTextureManager)
    {
        // Main::OnIdle refills the frustum shadow pool at the new size next frame.
        UInt16 usOld = BSShaderManager::usShadowMapResolution;
        BSShaderManager::pTextureManager->SetFrustumShadowTextureCount(NiRenderer::GetRenderer(), 0);
        BSShaderManager::usShadowMapResolution = usShadow;
        BSShaderManager::pTextureManager->ClearShadowDepthBuffer();
        BSShaderManager::pTextureManager->FreeUnusedSized(usOld, usOld);
    }
    if (iMinGrassSize.uValue.i != s_iSnapMinGrass || abFromIni)
        ApplyGrassDensity();
    bool bResize = uGridDistantCount.uValue.u != s_uiSnapGridDistant;
    if (bResize || bDisplayLODBuildings.uValue.b != s_bSnapLODBuildings || bDisplayLODTrees.uValue.b != s_bSnapLODTrees)
    {
        ReloadDistantLOD(bResize);
        s_uiSnapGridDistant = uGridDistantCount.uValue.u;
        s_bSnapLODBuildings = bDisplayLODBuildings.uValue.b;
        s_bSnapLODTrees = bDisplayLODTrees.uValue.b;
    }
    if (SceneGraph::fDefaultFOV.uValue.f != s_fSnapFOV && pPlayer)
    {
        s_fSnapFOV = SceneGraph::fDefaultFOV.uValue.f;
        pPlayer->SetFOV(s_fSnapFOV);
    }
    // Saved now when anything changed, not only at a clean quit.
    // Not while a repro script runs: its changes are undone when it ends.
    uint64_t uiHash = IniSettingsHash();
    if (uiHash != s_uiSavedIniHash && !Repro::bActive)
    {
        s_uiSavedIniHash = uiHash;
        INISettingCollection& kIni = SettingT<INISettingCollection>::stCollection;
        ((SettingCollection<Setting>*)&kIni)->WriteSettingsToFile(kIni.pSettingFile);
    }
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00405440 XB1.2.1 ? PC1.2 0x00405400 PC1.1 0x00406940 PC1.0 0x00406A70 XB1.0 ?.
bool Main::ResetDeviceCallback(bool abBeforeReset, void* apData)
{
	if (abBeforeReset)
	{
		if (MoviePlayer::GetPlayingSequence())
		{
			MoviePlayer::StopSequence();
			MoviePlayer::WaitForSequenceToEnd();
		}
		if (MoviePlayer::GetPlaying())
			MoviePlayer::Stop();
		BSShaderAccumulator* pPool = BSShaderManager::GetAccumulator();
		if (pPool)
			pPool->ClearAllQueries();

#ifdef VIBLIVION
		// Cell masks keep their locks across reset. Only the combined render target
		// needs to be redrawn when the exterior is next visible.
		GridCellArray::SetRecreateCanopyShadowMaskTexture(true);
#else
		SInt32 iSize = tes->GetGridCellA()->GetDimension();
		for (SInt32 x = 0; x < iSize; x++)
		{
			for (SInt32 y = 0; y < iSize; y++)
			{
				TESObjectCELL* pCell = tes->GetGridCell(x, y)->pCell;
				if (pCell)
				{
					NiRenderedTexture* pTexture;
					_D3DLOCKED_RECT* pRect;
					pCell->GetCanopyShadowMask(pTexture, pRect);
					if (pTexture && pRect && pRect->pBits)
						pRect->pBits = 0;
				}
			}
		}
#endif

		if (Main::spMenuBGTexture)
		{
			BSShaderManager::pTextureManager->ReturnRenderedTexture(Main::spMenuBGTexture);
			Main::spMenuBGTexture = 0;
			if (g_bMenuBGActive)
				g_fMenuBGBlendValue = 0.0f;
			g_bMenuBGActive = false;
		}
		Main::bMenuBGReady = false;
		return true;
	}

	if (!MoviePlayer::GetPlaying() &&
		Interface::IsMenuIDVisible(Interface::eMainMenu, 0))
		MoviePlayer::PlayBackground(MoviePlayer::sMainMenuMovie.uValue.str, true);
	if (BSShaderManager::bHDR)
		ReleaseHDRLumTexture();
	TESWaterSystem* pWater = (TESWaterSystem*)tes->GetWaterSystem();
	if (pWater && TESWaterSystem::GetWaterEnabled())
	{
		pWater->DisableWaterSystem(true);
		((TESWaterSystem*)tes->GetWaterSystem())->EnableWaterSystem();
	}
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
	if (BSShaderManager::GetShadowSceneNode(0))
		Sky::GetInstance()->bQueuedFullWindowUpdate = 1;
#endif
	return true;
}

// File name of Oblivion.ini.

// Name src: inferred.
// FUNCTION PC1.2.1 F0x006B9510 XB1.2.1 ? PC1.2 F0x006B8EF0 PC1.1 F0x006A0160 PC1.0 F0x006A0140 XB1.0 ?.
ProfileEntry* ProfileAverager::GetMaxFrame()
{
    return pMaxFrame;
}


// FUNCTION PC1.2.1 0x00404A00 XB1.2.1 0x82115B40 PC1.2 0x00404A10 PC1.1 0x00404BA0 PC1.0 0x00404B80 XB1.0 ?.
Main::Main(HWND__* ahWnd, HINSTANCE__* ahInstance)
{
    bQuitGame = 0;
    bResetGame = 0;
    bGameActive = 0;
    bOnIdle = 0;
    bReloadContent = 0;
    iMemoryPassesRun = 0;
    hWnd = ahWnd;
    hInstance = ahInstance;
    DWORD uiThreadID = GetCurrentThreadId();
    void** phThread = &hThreadHandle;
    iThreadID = uiThreadID;
    *phThread = 0;
    HANDLE hThread = GetCurrentThread();
    DuplicateHandle(0, hThread, 0, phThread, 0, 0, 0);
    SetThreadName(iThreadID, "Main");
    pControls = new Controls(ahInstance);
    pControls->LoadControls();
    pAudioManager = new AudioManager(hWnd);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00404B00 XB1.2.1 0x8211A4C0 PC1.2 0x00404B10 PC1.1 0x00404DC0 PC1.0 0x00404DA0 XB1.0 ?.
#ifdef XENON
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211A4C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool Main::LoadPluginsFromFile(FILE* pFile)
{
    char acLine[0x200];
    bool bFound = false;
#else
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00404B00 XB1.2.1 - PC1.2 0x00404B10 PC1.1 0x00404DC0 PC1.0 0x00404DA0 XB1.0 -.
bool Main::LoadPluginsFromFile(const char* pPath, const char* pFilename)
{
    char acPath[0x104];
    char acLine[0x200];
    bool bFound = false;
    strcpy(acPath, pPath);
    strcat(acPath, pFilename);
    FILE* pFile = fopen(acPath, "r");
    if (pFile)
#endif
    {
        while (fgets(acLine, 0x200, pFile))
        {
            UInt32 uiLen = strlen(acLine);
            if (acLine[0] != '#' && uiLen > 1)
            {
                if (acLine[uiLen - 1] == '\n')
                    acLine[uiLen - 1] = 0;
#ifdef VIBLIVION
                // Windows' text mode drops the CR of a CRLF file; other platforms keep it.
                if (uiLen > 1 && acLine[uiLen - 2] == '\r')
                    acLine[uiLen - 2] = 0;
#endif
                if (TESFile* pPlugin = pDataHandler->GetListFile(acLine))
                {
                    pPlugin->SetChecked(true);
                    bFound = true;
                }
            }
        }
        fclose(pFile);
    }
    return bFound;
}

// INIT PC1.2.1 0x009D8290 XB1.2.1 ? PC1.2 0x009D7FB0 PC1.1 0x00999790 PC1.0 0x009989B0 XB1.0 ?.
// DEST PC1.2.1 0x00A16700 XB1.2.1 ? PC1.2 0x00A16420 PC1.1 0x009EF220 PC1.0 0x009DDBD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02C90 XB1.2.1 ? PC1.2 0x00B02C90 PC1.1 0x00AEAB70 PC1.0 0x00AD5260 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile1("sTestFile1:General", "");

// INIT PC1.2.1 0x009D82F0 XB1.2.1 ? PC1.2 0x009D8010 PC1.1 0x009997B0 PC1.0 0x009989D0 XB1.0 ?.
// DEST PC1.2.1 0x00A16730 XB1.2.1 ? PC1.2 0x00A16450 PC1.1 0x009EF230 PC1.0 0x009DDBE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02C98 XB1.2.1 ? PC1.2 0x00B02C98 PC1.1 0x00AEAAFC PC1.0 0x00AD51EC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile2("sTestFile2:General", "");

// INIT PC1.2.1 0x009D8350 XB1.2.1 ? PC1.2 0x009D8070 PC1.1 0x009997D0 PC1.0 0x009989F0 XB1.0 ?.
// DEST PC1.2.1 0x00A16760 XB1.2.1 ? PC1.2 0x00A16480 PC1.1 0x009EF240 PC1.0 0x009DDBF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CA0 XB1.2.1 ? PC1.2 0x00B02CA0 PC1.1 0x00AEAC18 PC1.0 0x00AD5308 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile3("sTestFile3:General", "");

// INIT PC1.2.1 0x009D83B0 XB1.2.1 ? PC1.2 0x009D80D0 PC1.1 0x009997F0 PC1.0 0x00998A10 XB1.0 ?.
// DEST PC1.2.1 0x00A16790 XB1.2.1 ? PC1.2 0x00A164B0 PC1.1 0x009EF250 PC1.0 0x009DDC00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CA8 XB1.2.1 ? PC1.2 0x00B02CA8 PC1.1 0x00AEAB38 PC1.0 0x00AD5228 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile4("sTestFile4:General", "");

// INIT PC1.2.1 0x009D8410 XB1.2.1 ? PC1.2 0x009D8130 PC1.1 0x00999810 PC1.0 0x00998A30 XB1.0 ?.
// DEST PC1.2.1 0x00A167C0 XB1.2.1 ? PC1.2 0x00A164E0 PC1.1 0x009EF260 PC1.0 0x009DDC10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CB0 XB1.2.1 ? PC1.2 0x00B02CB0 PC1.1 0x00AEABA8 PC1.0 0x00AD5298 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile5("sTestFile5:General", "");

// INIT PC1.2.1 0x009D8470 XB1.2.1 ? PC1.2 0x009D8190 PC1.1 0x00999830 PC1.0 0x00998A50 XB1.0 ?.
// DEST PC1.2.1 0x00A167F0 XB1.2.1 ? PC1.2 0x00A16510 PC1.1 0x009EF270 PC1.0 0x009DDC20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CB8 XB1.2.1 ? PC1.2 0x00B02CB8 PC1.1 0x00AEACA0 PC1.0 0x00AD5390 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile6("sTestFile6:General", "");

// INIT PC1.2.1 0x009D84D0 XB1.2.1 ? PC1.2 0x009D81F0 PC1.1 0x00999850 PC1.0 0x00998A70 XB1.0 ?.
// DEST PC1.2.1 0x00A16820 XB1.2.1 ? PC1.2 0x00A16540 PC1.1 0x009EF280 PC1.0 0x009DDC30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CC0 XB1.2.1 ? PC1.2 0x00B02CC0 PC1.1 0x00AEAC4C PC1.0 0x00AD533C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile7("sTestFile7:General", "");

// INIT PC1.2.1 0x009D8530 XB1.2.1 ? PC1.2 0x009D8250 PC1.1 0x00999870 PC1.0 0x00998A90 XB1.0 ?.
// DEST PC1.2.1 0x00A16850 XB1.2.1 ? PC1.2 0x00A16570 PC1.1 0x009EF290 PC1.0 0x009DDC40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CC8 XB1.2.1 ? PC1.2 0x00B02CC8 PC1.1 0x00AEACC4 PC1.0 0x00AD53B4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile8("sTestFile8:General", "");

// INIT PC1.2.1 0x009D8590 XB1.2.1 ? PC1.2 0x009D82B0 PC1.1 0x00999890 PC1.0 0x00998AB0 XB1.0 ?.
// DEST PC1.2.1 0x00A16880 XB1.2.1 ? PC1.2 0x00A165A0 PC1.1 0x009EF2A0 PC1.0 0x009DDC50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CD0 XB1.2.1 ? PC1.2 0x00B02CD0 PC1.1 0x00AEABD0 PC1.0 0x00AD52C0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile9("sTestFile9:General", "");

// INIT PC1.2.1 0x009D85F0 XB1.2.1 ? PC1.2 0x009D8310 PC1.1 0x009998B0 PC1.0 0x00998AD0 XB1.0 ?.
// DEST PC1.2.1 0x00A168B0 XB1.2.1 ? PC1.2 0x00A165D0 PC1.1 0x009EF2B0 PC1.0 0x009DDC60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CD8 XB1.2.1 ? PC1.2 0x00B02CD8 PC1.1 0x00AEAC80 PC1.0 0x00AD5370 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile10("sTestFile10:General", "");

// INIT PC1.2.1 0x009D8650 XB1.2.1 ? PC1.2 0x009D8370 PC1.1 0x009998D0 PC1.0 0x00998AF0 XB1.0 ?.
// DEST PC1.2.1 0x00A168E0 XB1.2.1 ? PC1.2 0x00A16600 PC1.1 0x009EF2C0 PC1.0 0x009DDC70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CE0 XB1.2.1 ? PC1.2 0x00B02CE0 PC1.1 0x00AEAC2C PC1.0 0x00AD531C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sStartingCell("sStartingCell:General", "");

// INIT PC1.2.1 0x009D86B0 XB1.2.1 ? PC1.2 0x009D83D0 PC1.1 0x009998F0 PC1.0 0x00998B10 XB1.0 ?.
// DEST PC1.2.1 0x00A16910 XB1.2.1 ? PC1.2 0x00A16630 PC1.1 0x009EF2D0 PC1.0 0x009DDC80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CE8 XB1.2.1 ? PC1.2 0x00B02CE8 PC1.1 0x00AEAB24 PC1.0 0x00AD5214 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseMyGamesDirectory("bUseMyGamesDirectory:General", true);

// INIT PC1.2.1 0x009D8710 XB1.2.1 ? PC1.2 0x009D8430 PC1.1 0x00999910 PC1.0 0x00998B30 XB1.0 ?.
// DEST PC1.2.1 0x00A16940 XB1.2.1 ? PC1.2 0x00A16660 PC1.1 0x009EF2E0 PC1.0 0x009DDC90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CF0 XB1.2.1 ? PC1.2 0x00B02CF0 PC1.1 0x00AEABC4 PC1.0 0x00AD52B4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sStartingWorld("sStartingWorld:General", "");

// INIT PC1.2.1 0x009D8770 XB1.2.1 ? PC1.2 0x009D8490 PC1.1 0x00999930 PC1.0 0x00998B50 XB1.0 ?.
// DEST PC1.2.1 0x00A16970 XB1.2.1 ? PC1.2 0x00A16690 PC1.1 0x009EF2F0 PC1.0 0x009DDCA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CF8 XB1.2.1 ? PC1.2 0x00B02CF8 PC1.1 0x00AEABA0 PC1.0 0x00AD5290 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sStartingCellX("sStartingCellX:General", "");

// INIT PC1.2.1 0x009D87D0 XB1.2.1 ? PC1.2 0x009D84F0 PC1.1 0x00999950 PC1.0 0x00998B70 XB1.0 ?.
// DEST PC1.2.1 0x00A169A0 XB1.2.1 ? PC1.2 0x00A166C0 PC1.1 0x009EF300 PC1.0 0x009DDCB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D00 XB1.2.1 ? PC1.2 0x00B02D00 PC1.1 0x00AEAB68 PC1.0 0x00AD5258 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sStartingCellY("sStartingCellY:General", "");

// INIT PC1.2.1 0x009D8830 XB1.2.1 ? PC1.2 0x009D8550 PC1.1 0x00999970 PC1.0 0x00998B90 XB1.0 ?.
// DEST PC1.2.1 0x00A169D0 XB1.2.1 ? PC1.2 0x00A166F0 PC1.1 0x009EF310 PC1.0 0x009DDCC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D08 XB1.2.1 ? PC1.2 0x00B02D08 PC1.1 0x00AEAB60 PC1.0 0x00AD5250 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bRunVTuneTest("bRunVTuneTest:General", false);

// INIT PC1.2.1 0x009D8890 XB1.2.1 ? PC1.2 0x009D85B0 PC1.1 0x00999990 PC1.0 0x00998BB0 XB1.0 ?.
// DEST PC1.2.1 0x00A16A00 XB1.2.1 ? PC1.2 0x00A16720 PC1.1 0x009EF320 PC1.0 0x009DDCD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D10 XB1.2.1 ? PC1.2 0x00B02D10 PC1.1 0x00AEACD4 PC1.0 0x00AD53C4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iFPSClamp("iFPSClamp:General", 0);

// INIT PC1.2.1 0x009D88F0 XB1.2.1 ? PC1.2 0x009D8610 PC1.1 0x009999B0 PC1.0 0x00998BD0 XB1.0 ?.
// DEST PC1.2.1 0x00A16A30 XB1.2.1 ? PC1.2 0x00A16750 PC1.1 0x009EF330 PC1.0 0x009DDCE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D18 XB1.2.1 ? PC1.2 0x00B02D18 PC1.1 0x00AEABF8 PC1.0 0x00AD52E8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseThreadedParticleSystem("bUseThreadedParticleSystem:General", false);

// INIT PC1.2.1 0x009D8950 XB1.2.1 ? PC1.2 0x009D8670 PC1.1 0x009999D0 PC1.0 0x00998BF0 XB1.0 ?.
// DEST PC1.2.1 0x00A16A60 XB1.2.1 ? PC1.2 0x00A16780 PC1.1 0x009EF340 PC1.0 0x009DDCF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D20 XB1.2.1 ? PC1.2 0x00B02D20 PC1.1 0x00AEAC10 PC1.0 0x00AD5300 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseThreadedMorpher("bUseThreadedMorpher:General", false);

// INIT PC1.2.1 0x009D89B0 XB1.2.1 ? PC1.2 0x009D86D0 PC1.1 0x009999F0 PC1.0 0x00998C10 XB1.0 ?.
// DEST PC1.2.1 0x00A16A90 XB1.2.1 ? PC1.2 0x00A167B0 PC1.1 0x009EF350 PC1.0 0x009DDD00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D28 XB1.2.1 ? PC1.2 0x00B02D28 PC1.1 0x00AEACAC PC1.0 0x00AD539C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseThreadedTempEffects("bUseThreadedTempEffects:General", false);

// INIT PC1.2.1 0x009D8A10 XB1.2.1 ? PC1.2 0x009D8730 PC1.1 0x00999A10 PC1.0 0x00998C30 XB1.0 ?.
// DEST PC1.2.1 0x00A16AC0 XB1.2.1 ? PC1.2 0x00A167E0 PC1.1 0x009EF360 PC1.0 0x009DDD10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D30 XB1.2.1 ? PC1.2 0x00B02D30 PC1.1 0x00AEAB88 PC1.0 0x00AD5278 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDisplayBoundingVolumes("bDisplayBoundingVolumes:General", false);

// INIT PC1.2.1 0x009D8A70 XB1.2.1 ? PC1.2 0x009D8790 PC1.1 0x00999A30 PC1.0 0x00998C50 XB1.0 ?.
// DEST PC1.2.1 0x00A16AF0 XB1.2.1 ? PC1.2 0x00A16810 PC1.1 0x009EF370 PC1.0 0x009DDD20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D38 XB1.2.1 ? PC1.2 0x00B02D38 PC1.1 0x00AEAC00 PC1.0 0x00AD52F0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bEnableBoundingVolumeOcclusion("bEnableBoundingVolumeOcclusion:General", false);

// INIT PC1.2.1 0x009D8AD0 XB1.2.1 ? PC1.2 0x009D87F0 PC1.1 0x00999A50 PC1.0 0x00998C70 XB1.0 ?.
// DEST PC1.2.1 0x00A16B20 XB1.2.1 ? PC1.2 0x00A16840 PC1.1 0x009EF380 PC1.0 0x009DDD30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D40 XB1.2.1 ? PC1.2 0x00B02D40 PC1.1 0x00AEACBC PC1.0 0x00AD53AC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sCameraPathNif("sNif:CameraPath", "Test\\CameraPath.nif");

// INIT PC1.2.1 0x009D8B30 XB1.2.1 ? PC1.2 0x009D8850 PC1.1 0x00999A70 PC1.0 0x00998C90 XB1.0 ?.
// DEST PC1.2.1 0x00A16B50 XB1.2.1 ? PC1.2 0x00A16870 PC1.1 0x009EF390 PC1.0 0x009DDD40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D48 XB1.2.1 ? PC1.2 0x00B02D48 PC1.1 0x00AEAC6C PC1.0 0x00AD535C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iCameraPathFPS("iFPS:CameraPath", 60);

// INIT PC1.2.1 0x009D8B90 XB1.2.1 ? PC1.2 0x009D88B0 PC1.1 0x00999A90 PC1.0 0x00998CB0 XB1.0 ?.
// DEST PC1.2.1 0x00A16B80 XB1.2.1 ? PC1.2 0x00A168A0 PC1.1 0x009EF3A0 PC1.0 0x009DDD50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D50 XB1.2.1 ? PC1.2 0x00B02D50 PC1.1 0x00AEAC24 PC1.0 0x00AD5314 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sCameraPathDir("sDirectoryName:CameraPath", "TestCameraPath");

// INIT PC1.2.1 0x009D8BF0 XB1.2.1 ? PC1.2 0x009D8910 PC1.1 0x00999AB0 PC1.0 0x00998CD0 XB1.0 ?.
// DEST PC1.2.1 0x00A16BB0 XB1.2.1 ? PC1.2 0x00A168D0 PC1.1 0x009EF3B0 PC1.0 0x009DDD60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D58 XB1.2.1 ? PC1.2 0x00B02D58 PC1.1 0x00AEAC60 PC1.0 0x00AD5350 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iCameraPathTake("iTake:CameraPath", 0);

// INIT PC1.2.1 0x009D8C50 XB1.2.1 ? PC1.2 0x009D8970 PC1.1 0x00999AD0 PC1.0 0x00998CF0 XB1.0 ?.
// DEST PC1.2.1 0x00A16BE0 XB1.2.1 ? PC1.2 0x00A16900 PC1.1 0x009EF3C0 PC1.0 0x009DDD70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D60 XB1.2.1 ? PC1.2 0x00B02D60 PC1.1 0x00AEAB94 PC1.0 0x00AD5284 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseHardDriveCache("bUseHardDriveCache:General", false);

// INIT PC1.2.1 0x009D8CB0 XB1.2.1 ? PC1.2 0x009D89D0 PC1.1 0x00999AF0 PC1.0 0x00998D10 XB1.0 ?.
// DEST PC1.2.1 0x00A16C10 XB1.2.1 ? PC1.2 0x00A16930 PC1.1 0x009EF3D0 PC1.0 0x009DDD80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D68 XB1.2.1 ? PC1.2 0x00B02D68 PC1.1 0x00AEAD04 PC1.0 0x00AD53F4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODLandVerticalBias("fLODLandVerticalBias:LOD", 0.0f);

// INIT PC1.2.1 0x009D8D10 XB1.2.1 ? PC1.2 0x009D8A30 PC1.1 0x00999B10 PC1.0 0x00998D30 XB1.0 ?.
// DEST PC1.2.1 0x00A16C40 XB1.2.1 ? PC1.2 0x00A16960 PC1.1 0x009EF3E0 PC1.0 0x009DDD90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D70 XB1.2.1 ? PC1.2 0x00B02D70 PC1.1 0x00AEAB18 PC1.0 0x00AD5208 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDisplayLODLandINI("bDisplayLODLand:LOD", true);

// INIT PC1.2.1 0x009D8D70 XB1.2.1 ? PC1.2 0x009D8A90 PC1.1 0x00999B30 PC1.0 0x00998D50 XB1.0 ?.
// DEST PC1.2.1 0x00A16C70 XB1.2.1 ? PC1.2 0x00A16990 PC1.1 0x009EF3F0 PC1.0 0x009DDDA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D78 XB1.2.1 ? PC1.2 0x00B02D78 PC1.1 0x00AEACB4 PC1.0 0x00AD53A4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLocalTreeMipMapLODBiasINI("fLocalTreeMipMapLODBias:SpeedTree", -0.25f);

// INIT PC1.2.1 0x009D8DD0 XB1.2.1 ? PC1.2 0x009D8AF0 PC1.1 0x00999B50 PC1.0 0x00998D70 XB1.0 ?.
// DEST PC1.2.1 0x00A16CA0 XB1.2.1 ? PC1.2 0x00A169C0 PC1.1 0x009EF400 PC1.0 0x009DDDB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D80 XB1.2.1 ? PC1.2 0x00B02D80 PC1.1 0x00AEAC74 PC1.0 0x00AD5364 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODTreeMipMapLODBiasINI("fLODTreeMipMapLODBias:SpeedTree", -0.75f);

// INIT PC1.2.1 0x009D8E30 XB1.2.1 ? PC1.2 0x009D8B50 PC1.1 0x00999B70 PC1.0 0x00998D90 XB1.0 ?.
// DEST PC1.2.1 0x00A16CD0 XB1.2.1 ? PC1.2 0x00A169F0 PC1.1 0x009EF410 PC1.0 0x009DDDC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D88 XB1.2.1 0x82A6FC50 PC1.2 0x00B02D88 PC1.1 0x00AEAC98 PC1.0 0x00AD5388 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fMenuBGBlurRadius("fMenuBGBlurRadius:Interface", 2.0f);

// INIT PC1.2.1 0x009D8E90 XB1.2.1 ? PC1.2 0x009D8BB0 PC1.1 0x00999B90 PC1.0 0x00998DB0 XB1.0 ?.
// DEST PC1.2.1 0x00A16D00 XB1.2.1 ? PC1.2 0x00A16A20 PC1.1 0x009EF420 PC1.0 0x009DDDD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D90 XB1.2.1 ? PC1.2 0x00B02D90 PC1.1 0x00AEABB8 PC1.0 0x00AD52A8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutObjectMultComplex("fLODFadeOutObjectMultComplex:LOD", 1.0f);

// INIT PC1.2.1 0x009D8EF0 XB1.2.1 ? PC1.2 0x009D8C10 PC1.1 0x00999BB0 PC1.0 0x00998DD0 XB1.0 ?.
// DEST PC1.2.1 0x00A16D30 XB1.2.1 ? PC1.2 0x00A16A50 PC1.1 0x009EF430 PC1.0 0x009DDDE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D98 XB1.2.1 ? PC1.2 0x00B02D98 PC1.1 0x00AEACDC PC1.0 0x00AD53CC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutItemMultComplex("fLODFadeOutItemMultComplex:LOD", 1.0f);

// INIT PC1.2.1 0x009D8F50 XB1.2.1 ? PC1.2 0x009D8C70 PC1.1 0x00999BD0 PC1.0 0x00998DF0 XB1.0 ?.
// DEST PC1.2.1 0x00A16D60 XB1.2.1 ? PC1.2 0x00A16A80 PC1.1 0x009EF440 PC1.0 0x009DDDF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DA0 XB1.2.1 ? PC1.2 0x00B02DA0 PC1.1 0x00AEAC3C PC1.0 0x00AD532C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutActorMultComplex("fLODFadeOutActorMultComplex:LOD", 1.0f);

// INIT PC1.2.1 0x009D8FB0 XB1.2.1 ? PC1.2 0x009D8CD0 PC1.1 0x00999BF0 PC1.0 0x00998E10 XB1.0 ?.
// DEST PC1.2.1 0x00A16D90 XB1.2.1 ? PC1.2 0x00A16AB0 PC1.1 0x009EF450 PC1.0 0x009DDE00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DA8 XB1.2.1 ? PC1.2 0x00B02DA8 PC1.1 0x00AEAB10 PC1.0 0x00AD5200 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutObjectMultCity("fLODFadeOutObjectMultCity:LOD", 1.0f);

// INIT PC1.2.1 0x009D9010 XB1.2.1 ? PC1.2 0x009D8D30 PC1.1 0x00999C10 PC1.0 0x00998E30 XB1.0 ?.
// DEST PC1.2.1 0x00A16DC0 XB1.2.1 ? PC1.2 0x00A16AE0 PC1.1 0x009EF460 PC1.0 0x009DDE10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DB0 XB1.2.1 ? PC1.2 0x00B02DB0 PC1.1 0x00AEAC34 PC1.0 0x00AD5324 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutItemMultCity("fLODFadeOutItemMultCity:LOD", 1.0f);

// INIT PC1.2.1 0x009D9070 XB1.2.1 ? PC1.2 0x009D8D90 PC1.1 0x00999C30 PC1.0 0x00998E50 XB1.0 ?.
// DEST PC1.2.1 0x00A16DF0 XB1.2.1 ? PC1.2 0x00A16B10 PC1.1 0x009EF470 PC1.0 0x009DDE20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DB8 XB1.2.1 ? PC1.2 0x00B02DB8 PC1.1 0x00AEAC44 PC1.0 0x00AD5334 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutActorMultCity("fLODFadeOutActorMultCity:LOD", 1.0f);

// INIT PC1.2.1 0x009D90D0 XB1.2.1 ? PC1.2 0x009D8DF0 PC1.1 0x00999C50 PC1.0 0x00998E70 XB1.0 ?.
// DEST PC1.2.1 0x00A16E20 XB1.2.1 ? PC1.2 0x00A16B40 PC1.1 0x009EF480 PC1.0 0x009DDE30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DC0 XB1.2.1 ? PC1.2 0x00B02DC0 PC1.1 0x00AEAB08 PC1.0 0x00AD51F8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutObjectMultInterior("fLODFadeOutObjectMultInterior:LOD", 1.0f);

// INIT PC1.2.1 0x009D9130 XB1.2.1 ? PC1.2 0x009D8E50 PC1.1 0x00999C70 PC1.0 0x00998E90 XB1.0 ?.
// DEST PC1.2.1 0x00A16E50 XB1.2.1 ? PC1.2 0x00A16B70 PC1.1 0x009EF490 PC1.0 0x009DDE40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DC8 XB1.2.1 ? PC1.2 0x00B02DC8 PC1.1 0x00AEAC88 PC1.0 0x00AD5378 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutItemMultInterior("fLODFadeOutItemMultInterior:LOD", 1.0f);

// INIT PC1.2.1 0x009D9190 XB1.2.1 ? PC1.2 0x009D8EB0 PC1.1 0x00999C90 PC1.0 0x00998EB0 XB1.0 ?.
// DEST PC1.2.1 0x00A16E80 XB1.2.1 ? PC1.2 0x00A16BA0 PC1.1 0x009EF4A0 PC1.0 0x009DDE50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DD0 XB1.2.1 ? PC1.2 0x00B02DD0 PC1.1 0x00AEAAF0 PC1.0 0x00AD51E0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutActorMultInterior("fLODFadeOutActorMultInterior:LOD", 1.0f);

// INIT PC1.2.1 0x009D91F0 XB1.2.1 ? PC1.2 0x009D8F10 PC1.1 0x00999CB0 PC1.0 0x00998ED0 XB1.0 ?.
// DEST PC1.2.1 0x00A16EB0 XB1.2.1 ? PC1.2 0x00A16BD0 PC1.1 0x009EF4B0 PC1.0 0x009DDE60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DD8 XB1.2.1 ? PC1.2 0x00B02DD8 PC1.1 0x00AEAC08 PC1.0 0x00AD52F8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sCopyProtectionTitle("sCopyProtectionTitle:CopyProtectionStrings", "CD-ROM Drive Not Found");

// INIT PC1.2.1 0x009D9250 XB1.2.1 ? PC1.2 0x009D8F70 PC1.1 0x00999CD0 PC1.0 0x00998EF0 XB1.0 ?.
// DEST PC1.2.1 0x00A16EE0 XB1.2.1 ? PC1.2 0x00A16C00 PC1.1 0x009EF4C0 PC1.0 0x009DDE70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DE0 XB1.2.1 ? PC1.2 0x00B02DE0 PC1.1 0x00AEACF0 PC1.0 0x00AD53E0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sCopyProtectionMessage("sCopyProtectionMessage:CopyProtectionStrings", "Unable to find a CD-ROM/DVD drive on this computer.");

// INIT PC1.2.1 0x009D92B0 XB1.2.1 ? PC1.2 0x009D8FD0 PC1.1 0x00999CF0 PC1.0 0x00998F10 XB1.0 ?.
// DEST PC1.2.1 0x00A16F10 XB1.2.1 ? PC1.2 0x00A16C30 PC1.1 0x009EF4D0 PC1.0 0x009DDE80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DE8 XB1.2.1 ? PC1.2 0x00B02DE8 PC1.1 0x00AEABE4 PC1.0 0x00AD52D4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sCopyProtectionTitle2("sCopyProtectionTitle2:CopyProtectionStrings", "Oblivion Disc Not Found");

// INIT PC1.2.1 0x009D9310 XB1.2.1 ? PC1.2 0x009D9030 PC1.1 0x00999D10 PC1.0 0x00998F30 XB1.0 ?.
// DEST PC1.2.1 0x00A16F40 XB1.2.1 ? PC1.2 0x00A16C60 PC1.1 0x009EF4E0 PC1.0 0x009DDE90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DF0 XB1.2.1 ? PC1.2 0x00B02DF0 PC1.1 0x00AEACCC PC1.0 0x00AD53BC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sCopyProtectionMessage2("sCopyProtectionMessage2:CopyProtectionStrings", "Insert the Oblivion Disc.");

// INIT PC1.2.1 0x009D9370 XB1.2.1 ? PC1.2 0x009D9090 PC1.1 0x00999D30 PC1.0 0x00998F50 XB1.0 ?.
// DEST PC1.2.1 0x00A16F70 XB1.2.1 ? PC1.2 0x00A16C90 PC1.1 0x009EF4F0 PC1.0 0x009DDEA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DF8 XB1.2.1 ? PC1.2 0x00B02DF8 PC1.1 0x00AEAB78 PC1.0 0x00AD5268 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseBackgroundFileLoader("bUseBackgroundFileLoader:BackgroundLoad", false);

// INIT PC1.2.1 0x009D93E0 XB1.2.1 ? PC1.2 0x009D9100 PC1.1 0x00999D90 PC1.0 0x00998FB0 XB1.0 ?.
// DEST PC1.2.1 0x00A16FA0 XB1.2.1 ? PC1.2 0x00A16CC0 PC1.1 0x009EF500 PC1.0 0x009DDEB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02E0C XB1.2.1 0x82A6FCB4 PC1.2 0x00B02E0C PC1.1 0x00AEAB80 PC1.0 0x00AD5270 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iDebugText("iDebugText:Display", 2);

// INIT PC1.2.1 0x009D9440 XB1.2.1 ? PC1.2 0x009D9160 PC1.1 0x00999DB0 PC1.0 0x00998FD0 XB1.0 ?.
// DEST PC1.2.1 0x00A16FD0 XB1.2.1 ? PC1.2 0x00A16CF0 PC1.1 0x009EF510 PC1.0 0x009DDEC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02E14 XB1.2.1 ? PC1.2 0x00B02E14 PC1.1 0x00AEAC90 PC1.0 0x00AD5380 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bShowMenuTextureUse("bShowMenuTextureUse:Display", true);

// INIT PC1.2.1 0x009D94A0 XB1.2.1 ? PC1.2 0x009D91C0 PC1.1 0x00999DD0 PC1.0 0x00998FF0 XB1.0 ?.
// DEST PC1.2.1 0x00A17000 XB1.2.1 ? PC1.2 0x00A16D20 PC1.1 0x009EF520 PC1.0 0x009DDED0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02E1C XB1.2.1 ? PC1.2 0x00B02E1C PC1.1 0x00AEAB54 PC1.0 0x00AD5244 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iDebugTextTopBottomOffset("iDebugTextTopBottomOffset:Display", 10);

// INIT PC1.2.1 0x009D9500 XB1.2.1 ? PC1.2 0x009D9220 PC1.1 0x00999DF0 PC1.0 0x00999010 XB1.0 ?.
// DEST PC1.2.1 0x00A17030 XB1.2.1 ? PC1.2 0x00A16D50 PC1.1 0x009EF530 PC1.0 0x009DDEE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02E24 XB1.2.1 ? PC1.2 0x00B02E24 PC1.1 0x00AEACF8 PC1.0 0x00AD53E8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iDebugTextLeftRightOffset("iDebugTextLeftRightOffset:Display", 10);

// INIT PC1.2.1 0x009D8200 XB1.2.1 ? PC1.2 0x009D7F20 PC1.1 0x00999700 PC1.0 0x00998920 XB1.0 ?.
// DEST PC1.2.1 0x00A16520 XB1.2.1 ? PC1.2 0x00A16240 PC1.1 0x009EF040 PC1.0 0x009DD9F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333CC XB1.2.1 0x82AF18F0 PC1.2 0x00B333CC PC1.1 0x00AEABEC PC1.0 0x00AD52DC XB1.0 ?. Name src: OR PDB
NiPointer<SceneGraph> Main::spWorldRoot;

// INIT PC1.2.1 0x009D8210 XB1.2.1 ? PC1.2 0x009D7F30 PC1.1 0x00999710 PC1.0 0x00998930 XB1.0 ?.
// DEST PC1.2.1 0x00A16550 XB1.2.1 ? PC1.2 0x00A16270 PC1.1 0x009EF070 PC1.0 0x009DDA20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333D0 XB1.2.1 ? PC1.2 0x00B333D0 PC1.1 0x00AEACE8 PC1.0 0x00AD53D4 XB1.0 ?. Name src: OR PDB
NiPointer<SceneGraph> Main::spMenuRoot;

// INIT PC1.2.1 0x009D8220 XB1.2.1 ? PC1.2 0x009D7F40 PC1.1 0x00999720 PC1.0 0x00998940 XB1.0 ?.
// DEST PC1.2.1 0x00A16580 XB1.2.1 ? PC1.2 0x00A162A0 PC1.1 0x009EF0A0 PC1.0 0x009DDA50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333D4 XB1.2.1 ? PC1.2 0x00B333D4 PC1.1 0x00AEABB0 PC1.0 0x00AD52A0 XB1.0 ?. Name src: OR PDB
NiPointer<SceneGraph> Main::sp3DMenuRoot;

// INIT PC1.2.1 0x009D8230 XB1.2.1 ? PC1.2 0x009D7F50 PC1.1 0x00999730 PC1.0 0x00998950 XB1.0 ?.
// DEST PC1.2.1 0x00A165B0 XB1.2.1 ? PC1.2 0x00A162D0 PC1.1 0x009EF0D0 PC1.0 0x009DDA80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333D8 XB1.2.1 ? PC1.2 0x00B333D8 PC1.1 0x00AEABC0 PC1.0 0x00AD52B0 XB1.0 ?. Name src: OR PDB
NiPointer<NiNode> Main::spSkyRoot;

// INIT PC1.2.1 0x009D8240 XB1.2.1 ? PC1.2 0x009D7F60 PC1.1 0x00999740 PC1.0 0x00998960 XB1.0 ?.
// DEST PC1.2.1 0x00A165E0 XB1.2.1 ? PC1.2 0x00A16300 PC1.1 0x009EF100 PC1.0 0x009DDAB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333DC XB1.2.1 ? PC1.2 0x00B333DC PC1.1 0x00AEAAF8 PC1.0 0x00AD51E8 XB1.0 ?. Name src: OR PDB
NiPointer<NiNode> Main::spWeatherRoot;

// INIT PC1.2.1 0x009D8250 XB1.2.1 ? PC1.2 0x009D7F70 PC1.1 0x00999750 PC1.0 0x00998970 XB1.0 ?.
// DEST PC1.2.1 0x00A16610 XB1.2.1 ? PC1.2 0x00A16330 PC1.1 0x009EF130 PC1.0 0x009DDAE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333E0 XB1.2.1 ? PC1.2 0x00B333E0 PC1.1 0x00AEABB4 PC1.0 0x00AD52A4 XB1.0 ?. Name src: OR PDB
NiPointer<NiWireframeProperty> Main::spWireframe;

// INIT PC1.2.1 0x009D8260 XB1.2.1 ? PC1.2 0x009D7F80 PC1.1 0x00999760 PC1.0 0x00998980 XB1.0 ?.
// DEST PC1.2.1 0x00A16640 XB1.2.1 ? PC1.2 0x00A16360 PC1.1 0x009EF160 PC1.0 0x009DDB10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333E4 XB1.2.1 ? PC1.2 0x00B333E4 PC1.1 0x00AEAB2C PC1.0 0x00AD521C XB1.0 ?. Name src: OR PDB
NiPointer<BSFogProperty> Main::spFog;

// INIT PC1.2.1 0x009D8270 XB1.2.1 ? PC1.2 0x009D7F90 PC1.1 0x00999770 PC1.0 0x00998990 XB1.0 ?.
// DEST PC1.2.1 0x00A16670 XB1.2.1 ? PC1.2 0x00A16390 PC1.1 0x009EF190 PC1.0 0x009DDB40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333E8 XB1.2.1 ? PC1.2 0x00B333E8 PC1.1 0x00AEABF4 PC1.0 0x00AD52E4 XB1.0 ?. Name src: OR PDB
NiPointer<BSRenderedTexture> Main::spMenuBGTexture;

// INIT PC1.2.1 0x009D8280 XB1.2.1 ? PC1.2 0x009D7FA0 PC1.1 0x00999780 PC1.0 0x009989A0 XB1.0 ?.
// DEST PC1.2.1 0x00A166A0 XB1.2.1 ? PC1.2 0x00A163C0 PC1.1 0x009EF1C0 PC1.0 0x009DDB70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333EC XB1.2.1 ? PC1.2 0x00B333EC PC1.1 0x00AEAB04 PC1.0 0x00AD51F4 XB1.0 ?. Name src: OR PDB
NiPointer<NiScreenElements> Main::spMenuBGGeometry;

// INIT PC1.2.1 0x009D93D0 XB1.2.1 ? PC1.2 0x009D90F0 PC1.1 0x00999D50 PC1.0 0x00998F70 XB1.0 ?.
// DEST PC1.2.1 0x00A166D0 XB1.2.1 ? PC1.2 0x00A163F0 PC1.1 0x009EF1F0 PC1.0 0x009DDBA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333F0 XB1.2.1 ? PC1.2 0x00B333F0 PC1.1 0x00AEAC5C PC1.0 0x00AD534C XB1.0 ?. Name src: OR PDB
NiPointer<NiNode> spcameraPath;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00405B00 XB1.2.1 ? PC1.2 0x00405AD0 PC1.1 0x00405480 PC1.0 0x00405410 XB1.0 ?.
void Main::FreeMenuRootNode()
{
    Main::spMenuRoot = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00405B40 XB1.2.1 ? PC1.2 0x00405B10 PC1.1 0x004054C0 PC1.0 0x00405450 XB1.0 ?.
void Main::FreeMenuRootNode3D()
{
    Main::sp3DMenuRoot = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00405B80 XB1.2.1 ? PC1.2 0x00405B50 PC1.1 0x00405500 PC1.0 0x00405490 XB1.0 ?.
void Main::CreateMenuRootNode()
{
    Main::spMenuRoot = new SceneGraph("Menu", true, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00405C30 XB1.2.1 ? PC1.2 0x00405C00 PC1.1 0x004055A0 PC1.0 0x00405530 XB1.0 ?.
void Main::CreateMenuRootNode3D()
{
    Main::sp3DMenuRoot = new SceneGraph("3DMenu", false, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool GridCellArray::GetRecreateCanopyShadowMaskTexture()
{
    return bRecreateCanopyShadowMaskTexture;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SInt32 HighProcess::GetLastBoneLODIndex()
{
    return iLastBoneLOD;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool PlayerCharacter::GetLoadingFromMainMenu()
{
    return bLoadingFromMainMenu;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiTriShape* Sun::GetSunGlareGeo() const
{
    return spSunGlare;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESSaveLoadGame::GetAutosaveWhenFadedIn()
{
    return ((m_iSaveLoadStates >> 15) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::SetFadingInFromSaveGame(bool abSet)
{
    if (abSet) m_iSaveLoadStates |= 0x2000;
    else m_iSaveLoadStates &= ~0x2000;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 ? PC1.0 0x00404880 XB1.0 ?.
