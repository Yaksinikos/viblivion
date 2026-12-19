// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Renderer.cpp).
#include "BSHavok/bhkBlendController.h"
#ifdef VIBLIVION
#include "RenderThread.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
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
#include "Oblivion/Interface/Menus/MainMenu.h"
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
#include "Oblivion/Misc/MoviePlayer.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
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
#include "TESShared/BSTaskManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Sky/Atmosphere.h"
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
#include "BSShared/BSArchive.h"

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include <io.h>
#include "Oblivion/Interface/Menus/SleepWaitMenu.h"
#include <shlobj.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "TESShared/MessageHandler.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "BSShared/BSAssert.h"
#include "BSHavok/bhkAvoidBox.h"
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/DebugShader.h"
#include "BSShader/HDRShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SkyShaderProperty.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/NiBSBoneLODController.h"
#include "BSShared/BSStream.h"
#include "BSShared/NiObjectGarbage.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiActorManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX92DBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElementsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiStaticDataManager.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/Audio/AudioManager.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "Oblivion/Audio/SoundCollisionListener.h"
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Pathfinding/PathAvoider.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Profile/ProfileEntry.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/BSClearZNode.h"
#include "TESShared/BSTimer.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "TESShared/FileIO/BSSearchPath.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/Package.h"
#include "TESShared/SleepManager.h"
#include "TESShared/TESObject.h"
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
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESQuestStage.h"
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
#include "BSHavok/bhkUtilFunctions.h"
#include "BSShader/BSShader.h"
#include "TESShared/GlobalFunc.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SourceTextureData.h"
#include "BSShader/ShadowLightShader.h"

extern bool g_abPassTypeEnabled[13];

// Declarations of code that stayed in its original file.

#if !defined(XENON) && defined(_WIN32) // the Xbox XTL declares it
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
#endif

#include "TESShared/BSTimer.h"
#include "Oblivion/Misc/Main.h"
#include "FpsUnlock.h"
#include "Port/Platform.h"
#ifdef VIBLIVION
#include "RHI/RHI.h"
const char* NiDX9RendererCreateError();   // NiDX9Renderer.cpp: why Create failed, or empty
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

class NiAVObject;
class TESObjectREFR;


// Builds a box of the given extents in a colour.

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Stores the background color and hands it to the renderer when one exists.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00498060 XB1.2.1 0x821C69A0 PC1.2 0x00497F20 PC1.1 0x004906E0 PC1.0 0x00490A40 XB1.0 ?.
bool Renderer::SetBackgroundColor(const NiColor& arColor)
{
    Renderer::BackgroundColor = arColor;
    if (((NiRenderer*)Renderer::spRenderer.m_pObject))
    {
        NiColorA kaColor;
        kaColor.r = Renderer::GetBackgroundColor().r;
        kaColor.g = Renderer::GetBackgroundColor().g;
        kaColor.b = Renderer::GetBackgroundColor().b;
        kaColor.a = 0.0f;
        ((NiRenderer*)Renderer::spRenderer.m_pObject)->SetBackgroundColor(kaColor);
        return true;
    }
    return false;
}

// GLOBAL PC1.2.1 0x00B34FA8 XB1.2.1 ? PC1.2 0x00B34FA8 PC1.1 0x00AF0200 PC1.0 0x00AD9160 XB1.0 ?. Name src: OR PDB
HWND__* Renderer::hRendererWnd;

// GLOBAL PC1.2.1 0x00B34FAC XB1.2.1 ? PC1.2 0x00B34FAC PC1.1 0x00AF04C0 PC1.0 0x00AD9414 XB1.0 ?. Name src: OR PDB
HWND__* Renderer::hParentWnd;

// GLOBAL PC1.2.1 0x00B34FB0 XB1.2.1 ? PC1.2 0x00B34FB0 PC1.1 0x00AF0208 PC1.0 0x00AD9168 XB1.0 ?. Name src: OR PDB
HINSTANCE__* Renderer::hInstance;

// GLOBAL PC1.2.1 0x00B34FB4 XB1.2.1 ? PC1.2 0x00B34FB4 PC1.1 0x00AF020C PC1.0 0x00AD916C XB1.0 ?. Name src: OR PDB
UInt32 Renderer::iRefreshRate;

// GLOBAL PC1.2.1 0x00B34FB8 XB1.2.1 ? PC1.2 0x00B34FB8 PC1.1 0x00AF0210 PC1.0 0x00AD9170 XB1.0 ?. Name src: OR PDB
NiDX9Renderer::DeviceDesc Renderer::eType;

// GLOBAL PC1.2.1 0x00B34FBC XB1.2.1 ? PC1.2 0x00B34FBC PC1.1 0x00AF0214 PC1.0 0x00AD9174 XB1.0 ?. Name src: OR PDB
NiDX9Renderer::SwapEffect Renderer::eSwapEffect;

// GLOBAL PC1.2.1 0x00B350CC XB1.2.1 ? PC1.2 0x00B350CC PC1.1 0x00AF032C PC1.0 0x00AD928C XB1.0 ?. Name src: OR PDB
SInt32 Renderer::iTargetWidth;

// GLOBAL PC1.2.1 0x00B350D0 XB1.2.1 ? PC1.2 0x00B350D0 PC1.1 0x00AF0330 PC1.0 0x00AD9290 XB1.0 ?. Name src: OR PDB
SInt32 Renderer::iTargetHeight;

// Applies a pending display size: resets the shader accumulator, stores the size in iSize W/H (flagging a 4:3
// aspect), tears the renderer state down, recreates the renderer in the new size and fits the window to it, then
// rebuilds the sorter, scene and interface.
#ifndef XENON // no Xbox counterpart: the output size is fixed
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00497E70 XB1.2.1 - PC1.2 0x00497D30 PC1.1 0x004904D0 PC1.0 0x00490830 XB1.0 -.
void Renderer::DoResize()
{
    if (!((NiRenderer*)Renderer::spRenderer.m_pObject) || !Renderer::iTargetWidth || !Renderer::iTargetHeight)
        return;
    BSShaderManager::GetAccumulator()->ClearAllQueries();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    double dAspect = (double)(SInt32)Renderer::iTargetHeight / (SInt32)Renderer::iTargetWidth;
#else
    // pre-1.2 the aspect is a float, compared against 0.75f
    float dAspect = (double)(SInt32)Renderer::iTargetHeight / (SInt32)Renderer::iTargetWidth;
#endif
    Renderer::iINIScreenWidth.uValue.u = Renderer::iTargetWidth;
    Renderer::iINIScreenHeight.uValue.u = Renderer::iTargetHeight;
    Renderer::bWidescreen = false;
    if (0.75f != dAspect)
        Renderer::bWidescreen = true;
    MoviePlayer::Stop();
    Interface::Free();
    Main::FreeMenuRootNode();
    Main::FreeMenuRootNode3D();
    ((NiDX9Renderer*)((NiRenderer*)Renderer::spRenderer.m_pObject))->SetSorter(0);
    bool success = ((NiDX9Renderer*)((NiRenderer*)Renderer::spRenderer.m_pObject))->Recreate(Renderer::iTargetWidth, Renderer::iTargetHeight) != 0;
#ifndef XENON // no window to resize on Xbox
    if (success)
    {
#ifdef VIBLIVION_SDL
        port::SetWindowClientRect(Renderer::iLocationX.uValue.i, Renderer::iLocationY.uValue.i,
            Renderer::iINIScreenWidth.uValue.u, Renderer::iINIScreenHeight.uValue.u);
#else
        HWND hParentWndRef = appMain->GetWindow();
        RECT rect;
        rect.left = 0;
        rect.top = 0;
        rect.right = Renderer::iINIScreenWidth.uValue.u;
        rect.bottom = Renderer::iINIScreenHeight.uValue.u;
        #ifdef VIBLIVION
        AdjustWindowRect(&rect, GetWindowLongA(hParentWndRef, GWL_STYLE), GetClassLongPtrA((HWND)Renderer::hRendererWnd, GCLP_MENUNAME) != 0);
#else
        AdjustWindowRect(&rect, GetWindowLongA(hParentWndRef, GWL_STYLE), GetClassLongA((HWND)Renderer::hRendererWnd, GCL_MENUNAME));
#endif
        int uiwidth = rect.right - rect.left;
        int uiheight = rect.bottom - rect.top;
        SetWindowPos(hParentWndRef, 0, Renderer::iLocationX.uValue.i, Renderer::iLocationY.uValue.i, uiwidth, uiheight,
            SWP_SHOWWINDOW);
#endif
    }
    else
#else
    if (!success)
#endif
        Renderer::SetErrorString("Failed to Recreate Gamebryo Render in desired dimensions.");
    BSShaderManager::Reinitialize();
    ((NiDX9Renderer*)((NiRenderer*)Renderer::spRenderer.m_pObject))->SetAccumulator(new NiAlphaAccumulator);
    Main::spWorldRoot->UpdateCameraFOV();
    Main::CreateMenuRootNode();
    Main::CreateMenuRootNode3D();
    Interface::Init(false);
    Interface::InitSecond();
    MainMenu::Create();
}
#endif

#ifdef VIBLIVION
extern SettingT<INISettingCollection> iMaxAnisotropy;   // Main.cpp

bool Renderer::bApplyDisplay;

// The display's own size, the size every fallback lands on.
static bool DesktopSize(UInt32& auiWidth, UInt32& auiHeight)
{
#ifdef VIBLIVION_SDL
    return port::GetDesktopSize(auiWidth, auiHeight);
#else
    auiWidth = (UInt32)GetSystemMetrics(SM_CXSCREEN);
    auiHeight = (UInt32)GetSystemMetrics(SM_CYSCREEN);
    return auiWidth && auiHeight;
#endif
}

// Anything outside this comes from a damaged or hand-edited ini.
static bool IsSaneSize(SInt32 aiWidth, SInt32 aiHeight)
{
    return aiWidth >= 640 && aiHeight >= 480 && aiWidth <= 16384 && aiHeight <= 16384;
}

// Native: the back buffer follows the window's drawable; off, fullscreen renders iSize scaled to fit.
SettingT<INISettingCollection> bNativeResolution("bNativeResolution:Display",
#ifdef __SWITCH__
    false);   // 720p / 1080p times Switch:iRenderScale (SwitchIni.cpp)
#else
    true);
#endif

static bool FollowsDrawable()
{
#if defined(VIBLIVION_SDL) && !defined(__SWITCH__)
    return bNativeResolution.uValue.b || !Renderer::QFullScreen();
#else
    return false;
#endif
}

#if defined(VIBLIVION_SDL) && !defined(__SWITCH__)
// The window state last applied, so Return only moves the window when the mode or size changed.
static bool s_bWindowFull, s_bWindowNative;
static UInt32 s_uiWindowW, s_uiWindowH;

// Windowed: native fills the usable area, a size is the client area in pixels (centred when leaving fullscreen).
static void PlaceWindow(SInt32 aiX, SInt32 aiY, UInt32 auiWidth, UInt32 auiHeight, bool abCentre)
{
    if (bNativeResolution.uValue.b)
        port::FillUsableArea();
    else
        port::SetWindowClientRect(aiX, aiY, auiWidth, auiHeight, abCentre);
}

static void RecordWindowState(bool abFull, UInt32 auiWidth, UInt32 auiHeight)
{
    s_bWindowFull = abFull;
    s_bWindowNative = bNativeResolution.uValue.b;
    s_uiWindowW = auiWidth;
    s_uiWindowH = auiHeight;
}
#endif

// The size the back buffer should have now: the drawable's when it follows the window, else the one passed in.
static void TargetSize(SInt32& aiWidth, SInt32& aiHeight)
{
#ifdef VIBLIVION_SDL
    UInt32 uiW, uiH;
    if (FollowsDrawable() && port::GetDrawableSize(uiW, uiH) && uiW >= 64 && uiH >= 64)
    {
        aiWidth = (SInt32)uiW;
        aiHeight = (SInt32)uiH;
    }
#endif
}

NiDX9Renderer::FramebufferMode Renderer::QSettingsFramebufferMode()
{
#ifdef __SWITCH__
    if (Renderer::iMultiSamples.uValue.i > 4)   // a saved 8x: the most the Switch offers (IsMultiSampleTypeSupported)
        Renderer::iMultiSamples.uValue.i = 4;
#endif
    SInt32 iMode = Renderer::iMultiSamples.uValue.i <= 1 ? 0 : Renderer::iMultiSamples.uValue.i;   // HDR keeps it too
    if (Renderer::bAllowScreenShot.uValue.b && !iMode)
        iMode = NiDX9Renderer::FBMODE_LOCKABLE;
    return (NiDX9Renderer::FramebufferMode)iMode;
}

// Startup: native fullscreen starts at the desktop size; an unusable iSize falls back to it.
void Renderer::ValidateStartupSize()
{
    // Fullscreen is borderless at the desktop mode and scales the back buffer, so any size works there.
    UInt32 uiW, uiH;
    if (bNativeResolution.uValue.b && Renderer::QFullScreen() && DesktopSize(uiW, uiH))
    {
        // The drawable is known once fullscreen; FollowDrawableSize corrects this guess.
        Renderer::iScreenWidth = (SInt32)uiW;
        Renderer::iScreenHeight = (SInt32)uiH;
        return;
    }
    bool bBad = !IsSaneSize(Renderer::iScreenWidth, Renderer::iScreenHeight);
    if (!bBad || !DesktopSize(uiW, uiH))
        return;
    rhi::Log("Display: iSize %dx%d unusable, using the desktop size %ux%u", Renderer::iScreenWidth, Renderer::iScreenHeight,
        uiW, uiH);
    Renderer::iScreenWidth = Renderer::iINIScreenWidth.uValue.i = (SInt32)uiW;
    Renderer::iScreenHeight = Renderer::iINIScreenHeight.uValue.i = (SInt32)uiH;
}

bool Renderer::ApplyDisplaySettings(bool abWindow)
{
    NiDX9Renderer* pRenderer = Renderer::spRenderer.m_pObject;
    if (!pRenderer)
        return false;
    if (!IsSaneSize(Renderer::iINIScreenWidth.uValue.i, Renderer::iINIScreenHeight.uValue.i))
    {
        Renderer::iINIScreenWidth.uValue.i = Renderer::iScreenWidth;
        Renderer::iINIScreenHeight.uValue.i = Renderer::iScreenHeight;
    }
    // The window first: the swapchain follows its drawable at the next Present.
#if defined(VIBLIVION_SDL) && !defined(__SWITCH__)
    bool bWindowChanged = Renderer::QFullScreen() != s_bWindowFull || bNativeResolution.uValue.b != s_bWindowNative
        || (!bNativeResolution.uValue.b && (Renderer::iINIScreenWidth.uValue.u != s_uiWindowW
                                             || Renderer::iINIScreenHeight.uValue.u != s_uiWindowH));
    if (abWindow && bWindowChanged)
    {
        if (Renderer::QFullScreen())
            port::SetWindowFullscreen(true);
        else
        {
            // Leaving fullscreen is immediate (no Space on macOS): the window is placed at once, centred.
            bool bWasFull = port::IsWindowFullscreen();
            PlaceWindow(Renderer::iLocationX.uValue.i, Renderer::iLocationY.uValue.i, Renderer::iINIScreenWidth.uValue.u,
                Renderer::iINIScreenHeight.uValue.u, bWasFull);
        }
        RecordWindowState(Renderer::QFullScreen(), Renderer::iINIScreenWidth.uValue.u, Renderer::iINIScreenHeight.uValue.u);
    }
#endif
    SInt32 iW = Renderer::iINIScreenWidth.uValue.i, iH = Renderer::iINIScreenHeight.uValue.i;
    TargetSize(iW, iH);
    rhi::SetVSync(Renderer::iPresentInterval.uValue.u ? 1 : 0);
    NiDX92DBufferData* pData = (NiDX92DBufferData*)pRenderer->GetDefaultRenderTargetGroup()->GetBuffer(0)->GetRendererData();
    NiDX9OnscreenBufferData* pOnscreen = pData ? NiDynamicCast(NiDX9OnscreenBufferData, pData) : 0;
    if (!pOnscreen)
        return false;
    D3DPRESENT_PARAMETERS& kParams = pOnscreen->m_kD3DPresentParams;
    // Device::Reset puts the window in fullscreen when !Windowed, so keep the flag aligned with the setting.
    kParams.Windowed = !Renderer::QFullScreen();
    NiDX9Renderer::FramebufferMode eNewMode = Renderer::QSettingsFramebufferMode();
    D3DMULTISAMPLE_TYPE eSamples = NiDX9Renderer::GetMultiSampleType(eNewMode);
    DWORD uiFlags = eNewMode == NiDX9Renderer::FBMODE_LOCKABLE ? D3DPRESENTFLAG_LOCKABLE_BACKBUFFER : 0;
    bool bOk = true;
    // HDR with anti-aliasing renders the world into a float back buffer (Renderer::Init).
    DWORD uiBackFormat = BSShaderManager::bHDR && eNewMode >= 2 ? D3DFMT_A16B16G16R16F : 0;
    DWORD uiOldBackFormat = rhi::GetBackBufferFormat();
    if (kParams.BackBufferWidth != (UINT)iW || kParams.BackBufferHeight != (UINT)iH || kParams.MultiSampleType != eSamples
        || kParams.Flags != uiFlags || uiBackFormat != uiOldBackFormat)
    {
        rhi::SetBackBufferFormat(uiBackFormat);
        // As a lost device; pool targets are borrowed by size, so new ones follow.
        BSShaderManager::GetAccumulator()->ClearAllQueries();
        D3DPRESENT_PARAMETERS kSaved = kParams;
        kParams.BackBufferWidth = (UINT)iW;
        kParams.BackBufferHeight = (UINT)iH;
        kParams.MultiSampleType = eSamples;
        kParams.MultiSampleQuality = 0;
        kParams.Flags = uiFlags;
        bOk = pRenderer->Recreate();
        if (bOk)
            Renderer::eMode = eNewMode;
        else
        {
            rhi::Log("Display: reset to %dx%d, mode %d failed; keeping %ux%u", iW, iH, (int)eNewMode,
                kSaved.BackBufferWidth, kSaved.BackBufferHeight);
            kParams = kSaved;
            rhi::SetBackBufferFormat(uiOldBackFormat);
            pRenderer->Recreate();
            if (!FollowsDrawable())
            {
                Renderer::iINIScreenWidth.uValue.i = (SInt32)kSaved.BackBufferWidth;
                Renderer::iINIScreenHeight.uValue.i = (SInt32)kSaved.BackBufferHeight;
            }
            Renderer::iMultiSamples.uValue.i = Renderer::eMode >= 2 && Renderer::eMode <= 16 ? (SInt32)Renderer::eMode : 0;
#ifdef VIBLIVION_SDL
            if (!Renderer::QFullScreen() && !FollowsDrawable())
                port::SetWindowClientRect(Renderer::iLocationX.uValue.i, Renderer::iLocationY.uValue.i,
                    kSaved.BackBufferWidth, kSaved.BackBufferHeight);
#endif
        }
    }
    Renderer::iScreenWidth = (SInt32)kParams.BackBufferWidth;
    Renderer::iScreenHeight = (SInt32)kParams.BackBufferHeight;
    Renderer::bWidescreen = 0.75f != (double)Renderer::iScreenHeight / Renderer::iScreenWidth;
    // Cameras and the menu root take their aspect from the screen size.
    if (Main::spWorldRoot)
        Main::spWorldRoot->UpdateCameraFOV();
    if (Main::spMenuRoot)
        Main::spMenuRoot->UpdateCameraFOV();
    if (Main::sp3DMenuRoot)
        Main::sp3DMenuRoot->UpdateCameraFOV();
    if (InterfaceManager* pInterface = InterfaceManager::Instance(false, false))
        pInterface->UpdateScreenShape(0, 0);
    return bOk;
}

void Renderer::HarnessWindowMode(bool abFullscreen)
{
    Renderer::bFullScreen.uValue.b = abFullscreen;
    Renderer::bApplyDisplay = true;
}

void Renderer::HarnessDescribeDisplay(char* apBuffer, UInt32 auiSize)
{
    UInt32 uiW = 0, uiH = 0;
#ifdef VIBLIVION_SDL
    port::GetDrawableSize(uiW, uiH);
#endif
    snprintf(apBuffer, auiSize, "display: full %d native %d back buffer %dx%d drawable %ux%u iSize %dx%d",
        (int)Renderer::QFullScreen(), (int)bNativeResolution.uValue.b, Renderer::iScreenWidth, Renderer::iScreenHeight, uiW, uiH,
        Renderer::iINIScreenWidth.uValue.i, Renderer::iINIScreenHeight.uValue.i);
}

void Renderer::FollowDrawableSize()
{
#if defined(VIBLIVION_SDL) && !defined(__SWITCH__)
    // Event driven: a size change is acted on once the window has had three frames without one (a drag, a fullscreen
    // animation or a Retina scale change settles first).
    static bool s_bCheck = true;
    static UInt32 s_uiQuietFrames;
    if (!Renderer::spRenderer.m_pObject)
        return;
    UInt32 uiEvents = port::TakeWindowEvents();
    if (uiEvents & port::WINDOW_SIZE_CHANGED)
    {
        s_bCheck = true;
        s_uiQuietFrames = 0;
    }
    bool bWindowFull = port::IsWindowFullscreen();
    if (bWindowFull != Renderer::QFullScreen() && !port::IsOwnResizeActive())
    {
        RenderThreadTouch(RT_TOUCH_GENERAL);
        Renderer::bFullScreen.uValue.b = bWindowFull;   // the macOS green button: the Window Mode row shows it
        RecordWindowState(bWindowFull, s_uiWindowW, s_uiWindowH);
    }
    if ((uiEvents & port::WINDOW_USER_RESIZED) && !Renderer::QFullScreen())
    {
        bNativeResolution.uValue.b = false;   // a window the user sized is a custom resolution
        s_bWindowNative = false;
    }
    if (!s_bCheck || ++s_uiQuietFrames < 3)
        return;
    s_bCheck = false;
    port::EndOwnResize();
    UInt32 uiW, uiH;
    if (!FollowsDrawable() || !port::GetDrawableSize(uiW, uiH) || uiW < 64 || uiH < 64
        || ((SInt32)uiW == Renderer::iScreenWidth && (SInt32)uiH == Renderer::iScreenHeight))
        return;
    RenderThreadTouch(RT_TOUCH_GENERAL);
    if (!bWindowFull && !bNativeResolution.uValue.b)
    {
        // A custom window's size is the one to restore next time; a native window's is the desktop's usable area,
        // which as iSize would be a resolution no display has (1920x1001).
        Renderer::iINIScreenWidth.uValue.u = s_uiWindowW = uiW;
        Renderer::iINIScreenHeight.uValue.u = s_uiWindowH = uiH;
    }
    Renderer::ApplyDisplaySettings(false);
#endif
}
#endif

#ifdef XENON
// Xbox only: the device is shared between the main thread and the loading screen thread. Names unknown.
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF13D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
bool g_bDeviceShared;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF13D9 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
bool g_bDeviceAcquired;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF38FC PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
SInt32 g_iDeviceLockCount;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1D80 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
CRITICAL_SECTION g_kDeviceLock;
extern SettingT<INISettingCollection> bSmoothLoadingFPS;

// Device sharing for the loading screen thread: 0 hands the device off, 1 takes it back, 3 locks it for this thread,
// 2 unlocks it. PC has a stub that returns true (#else below).
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821C6BC0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool SetDeviceThreadMode(UInt32 auiArg)
{
    if (!bSmoothLoadingFPS.uValue.b)
        return true;
    DWORD uiThread = GetCurrentThreadId();
    bool bResult = false;
    switch (auiArg)
    {
    case 0:
        if (!g_bDeviceShared)
        {
            if (((NiXenonRenderer*)(NiRenderer*)Renderer::GetNIRenderer())->GetD3DDevice()->QueryThreadOwnership() != uiThread)
                return false;
            ((NiXenonRenderer*)(NiRenderer*)Renderer::GetNIRenderer())->GetD3DDevice()->Suspend();
            g_bDeviceShared = true;
            bResult = true;
            g_bDeviceAcquired = false;
            while (g_iDeviceLockCount)
            {
                LeaveCriticalSection(&g_kDeviceLock);
                --g_iDeviceLockCount;
            }
        }
        break;
    case 1:
        if (g_bDeviceShared)
        {
            if (!g_bDeviceAcquired)
                ((NiXenonRenderer*)(NiRenderer*)Renderer::GetNIRenderer())->GetD3DDevice()->Resume();
            bResult = true;
            g_bDeviceShared = false;
            g_bDeviceAcquired = false;
        }
        break;
    case 2:
        if (g_bDeviceAcquired)
        {
            if (--g_iDeviceLockCount == 0)
            {
                ((NiXenonRenderer*)(NiRenderer*)Renderer::GetNIRenderer())->GetD3DDevice()->Suspend();
                g_bDeviceAcquired = false;
            }
            bResult = true;
            LeaveCriticalSection(&g_kDeviceLock);
        }
        break;
    case 3:
        if (g_bDeviceShared)
        {
            EnterCriticalSection(&g_kDeviceLock);
            if (!g_bDeviceAcquired)
                ((NiXenonRenderer*)(NiRenderer*)Renderer::GetNIRenderer())->GetD3DDevice()->Resume();
            g_bDeviceAcquired = true;
            bResult = true;
            ++g_iDeviceLockCount;
        }
        break;
    }
    return bResult;
}
#else
// Name src: inferred.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 - PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 -.
bool SetDeviceThreadMode(UInt32 auiMode)
{
    return true;
}
#endif

// Whether the calling thread owns the D3D device;
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool Renderer::QCurrentThreadOwnsRenderer()
{
#ifdef XENON  // Xbox: true only on the thread that owns the D3D device
    return ((NiXenonRenderer*)(NiRenderer*)Renderer::GetNIRenderer())->GetD3DDevice()->QueryThreadOwnership() == GetCurrentThreadId();
#else
    return true;
#endif
}

// ---- moved from VideoMenu.cpp: exe layout puts these renderer setting helpers in this TU ----
// GLOBAL PC1.2.1 0x00B42154 XB1.2.1 ? PC1.2 0x00BA3554 PC1.1 0x00B007B0 PC1.0 0x00AE6AF8 XB1.0 ?. Name src: Gamebryo 2.3.0.1
extern rhi::Instance* g_pkD3D9;
// Maps a Gamebryo pixel format to a D3DFORMAT.

// Name src: inferred.
// FUNCTION PC1.2.1 0x00497AB0 XB1.2.1 ? PC1.2 0x00497970 PC1.1 0x004902A0 PC1.0 0x00490600 XB1.0 ?.
void SetShadowFilter(SInt32 aiFilter)
{
    UInt32 uiMax = BSShaderManager::eShaderLevel < 5 ? 0 : 2;
    BSShaderManager::iShadowFilter = uiMax;
    if (uiMax >= (UInt32)aiFilter)
        BSShaderManager::iShadowFilter = aiFilter;
}

// GLOBAL PC1.2.1 0x00B06C2C XB1.2.1 ? PC1.2 0x00B06C2C PC1.1 0x00AC86E4 PC1.0 0x00AB30E4 XB1.0 ?. Name src: OR PDB
float Renderer::fCurGamma = 1.0f;

// GLOBAL PC1.2.1 0x00B06C30 XB1.2.1 ? PC1.2 0x00B06C30 PC1.1 0x00AC86E8 PC1.0 0x00AB30E8 XB1.0 ?. Name src: OR PDB
UInt32 Renderer::iFlags = 40;

// GLOBAL PC1.2.1 0x00B34FA4 XB1.2.1 ? PC1.2 0x00B34FA4 PC1.1 0x00AF01FC PC1.0 0x00AD915C XB1.0 ?. Name src: OR PDB
bool Renderer::bGammaDirty;

// Name src: inferred.
// FUNCTION PC1.2.1 0x00497AE0 XB1.2.1 ? PC1.2 0x004979A0 PC1.1 0x004902D0 PC1.0 0x00490630 XB1.0 ?.
void SetRendererGamma(float afValue)
{
    if (Renderer::fCurGamma != afValue && afValue > 0.0f)
    {
        Renderer::fCurGamma = afValue;
        Renderer::bGammaDirty = true;
    }
}

// GLOBAL PC1.2.1 0x00B34FC8 XB1.2.1 ? PC1.2 0x00B34FC8 PC1.1 0x00AF0220 PC1.0 0x00AD9180 XB1.0 ?. Name src: OR PDB
char Renderer::pErrorStringA[260];

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00497B20 XB1.2.1 ? PC1.2 0x004979E0 PC1.1 0x00490310 PC1.0 0x00490670 XB1.0 ?.
void Renderer::SetErrorString(char* apReason)
{
    Renderer::pErrorStringA[0] = 0;
    if (apReason)
        strcpy(Renderer::pErrorStringA, apReason);
}

// Releases the renderer, warning about remaining references.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00497B50 XB1.2.1 ? PC1.2 0x00497A10 PC1.1 0x00490440 PC1.0 0x004907A0 XB1.0 ?.
void Renderer::Kill(bool abFinalKill)
{
    BSShaderManager::Free(abFinalKill);
    if (abFinalKill && Renderer::spRenderer.m_pObject && Renderer::spRenderer.m_pObject->GetRefCount() != 1)
    {
        bool bsaveYesToAll = MessageHandler::QYesToAll();
        MessageHandler::SetYesToAll(false);
        UInt32 uiCount = Renderer::spRenderer.m_pObject->GetRefCount();
        if (uiCount == 2)
            Warning("There is 1 object with a smart pointer to the renderer we are trying to release.");
        else
            Warning("There are %d objects with smart pointers to the renderer we are trying to release.", uiCount - 1);
        MessageHandler::SetYesToAll(bsaveYesToAll);
    }
    if (Renderer::spRenderer.m_pObject)
    {
        Renderer::spRenderer.m_pObject->DecRefCount();
        Renderer::spRenderer.m_pObject = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00497BF0 XB1.2.1 ? PC1.2 0x00497AB0 PC1.1 0x004906C0 PC1.0 0x00490A20 XB1.0 ?.
void Renderer::Reposition(SInt32 aiX, SInt32 aiY)
{
    if (!Renderer::bFullScreen.uValue.b)
    {
        Renderer::iLocationX.uValue.i = aiX;
        Renderer::iLocationY.uValue.i = aiY;
    }
}

// Renderer option setters. Names unknown.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00497C10 XB1.2.1 ? PC1.2 0x00497AD0 PC1.1 0x00490750 PC1.0 0x00490AB0 XB1.0 ?.
void Renderer::SetNewResolution(SInt32 aiNewWidth, SInt32 aiNewHeight)
{
    Renderer::iINIScreenWidth.uValue.u = aiNewWidth;
    Renderer::iINIScreenHeight.uValue.u = aiNewHeight;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00497C30 XB1.2.1 0x821C6A48 PC1.2 0x00497AF0 PC1.1 0x00490770 PC1.0 0x00490AD0 XB1.0 ?.
void Renderer::UpdateGamma()
{
    D3DGAMMARAMP kGammaRamp;
    Renderer::bGammaDirty = false;
    Renderer::fGamma.uValue.f = Renderer::fCurGamma;
    for (UInt16 us = 0; us < 256; ++us)
    {
        kGammaRamp.red[us] = (UInt16)((float)pow((float)(us / 255.0f), Renderer::fCurGamma) * 65535.0f + 0.5f);
        kGammaRamp.green[us] = (UInt16)((float)pow((float)(us / 255.0f), Renderer::fCurGamma) * 65535.0f + 0.5f);
        kGammaRamp.blue[us] = (UInt16)((float)pow((float)(us / 255.0f), Renderer::fCurGamma) * 65535.0f + 0.5f);
    }
#ifdef XENON
    // A 10-bit linear back buffer takes no gamma ramp; Xbox D3D has no calibration.
    D3DFORMAT eFormat = (D3DFORMAT)NiDX9PixelFormat::DetermineD3DFormat(*NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup()->GetPixelFormat(0));
    if (eFormat != D3DFMT_LE_X2R10G10B10 && eFormat != D3DFMT_LE_A2R10G10B10)
        ((NiD3DRenderer*)Renderer::spRenderer.m_pObject)->GetD3DDevice()->SetGammaRamp(0, D3DSGR_IMMEDIATE, &kGammaRamp);
#else
    ((NiD3DRenderer*)Renderer::spRenderer.m_pObject)->GetD3DDevice()->SetGammaRamp(0, D3DSGR_CALIBRATE, &kGammaRamp);
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00497D20 XB1.2.1 ? PC1.2 0x00497BE0 PC1.1 0x00490830 PC1.0 0x00490B90 XB1.0 ?.
void Renderer::SetSpecularStart(float afValue)
{
    Renderer::fSpecularLODStartFade.uValue.f = afValue;
    BSShaderManager::fSpecularLODStartFade = afValue;
    Renderer::fSpecularLODEnd.uValue.f = afValue + 300.0f;
    BSShaderManager::fSpecularLODEnd = Renderer::fSpecularLODEnd.uValue.f;
}

// GLOBAL PC1.2.1 0x00B350D5 XB1.2.1 ? PC1.2 0x00B350D5 PC1.1 0x00AF0335 PC1.0 0x00AD9295 XB1.0 ?. Name src: OR PDB
bool Renderer::bSuspendedRestore;

// GLOBAL PC1.2.1 0x00B350D7 XB1.2.1 ? PC1.2 0x00B350D7 PC1.1 0x00AF0337 PC1.0 0x00AD9297 XB1.0 ?. Name src: OR PDB
bool Renderer::bWidescreen;

// GLOBAL PC1.2.1 0x00B06C34 XB1.2.1 ? PC1.2 0x00B06C34 PC1.1 0x00AC86EC PC1.0 0x00AB30EC XB1.0 ?. Name src: OR PDB
NiDX9Renderer::FrameBufferFormat Renderer::eFrameBufferFormat = NiDX9Renderer::FBFMT_X8R8G8B8;

// GLOBAL PC1.2.1 0x00B06C38 XB1.2.1 ? PC1.2 0x00B06C38 PC1.1 0x00AC86F0 PC1.0 0x00AB30F0 XB1.0 ?. Name src: OR PDB
NiDX9Renderer::DepthStencilFormat Renderer::eStencilFormat = NiDX9Renderer::DSFMT_D24S8;

// GLOBAL PC1.2.1 0x00B06C40 XB1.2.1 ? PC1.2 0x00B06C40 PC1.1 0x00AC86F8 PC1.0 0x00AB30F8 XB1.0 ?. Name src: OR PDB
UInt32 Renderer::iBackBufferCount = 1;

// Name src: inferred.
// FUNCTION PC1.2.1 0x00497D50 XB1.2.1 ? PC1.2 0x00497C10 PC1.1 0x00490860 PC1.0 0x00490BC0 XB1.0 ?.
bool IsMultiSampleTypeSupported(SInt32 aiSamples)
{
    NiDX9Renderer* pRenderer = Renderer::spRenderer.m_pObject;
#ifdef __SWITCH__
    if (aiSamples > 4)   // 8x costs the Switch's GPU too much; adaptive resolution then blurs to pay for it
        return false;
#endif
#ifdef VIBLIVION
    if (pRenderer)   // HDR multisamples too (a float back buffer, Renderer::Init)
#else
    if (pRenderer && !Renderer::bHighDynamicRange.uValue.b)
#endif
    {
        rhi::Instance* pD3D = g_pkD3D9;
        bool bWindowed = !Renderer::bFullScreen.uValue.b;
        D3DDEVTYPE eDeviceType = pRenderer->m_eDevType;
        if (pD3D->CheckDeviceMultiSampleType(Renderer::iAdapter.uValue.u, eDeviceType, (D3DFORMAT)FrameBufferFormatToD3D(Renderer::eFrameBufferFormat), bWindowed, (D3DMULTISAMPLE_TYPE)aiSamples, 0) >= 0)
            return true;
    }
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00497DC0 XB1.2.1 ? PC1.2 0x00497C80 PC1.1 0x004908D0 PC1.0 0x00490C30 XB1.0 ?.
void SetMultiSamples(SInt32 aiSamples)
{
    Renderer::iMultiSamples.uValue.i = aiSamples;
}

// GLOBAL PC1.2.1 0x00B06C4C XB1.2.1 ? PC1.2 0x00B06C4C PC1.1 0x00AC8704 PC1.0 0x00AB3104 XB1.0 ?. Name src: OR PDB
SInt32 Renderer::iScreenWidth = 640;

// GLOBAL PC1.2.1 0x00B06C50 XB1.2.1 ? PC1.2 0x00B06C50 PC1.1 0x00AC8708 PC1.0 0x00AB3108 XB1.0 ?. Name src: OR PDB
SInt32 Renderer::iScreenHeight = 480;

// GLOBAL PC1.2.1 0x00B34FA5 XB1.2.1 ? PC1.2 0x00B34FA5 PC1.1 0x00AF01FD PC1.0 0x00AD915D XB1.0 ?. Name src: OR PDB
bool Renderer::bGammaSupport;

// GLOBAL PC1.2.1 0x00B34FA6 XB1.2.1 ? PC1.2 0x00B34FA6 PC1.1 0x00AF021C PC1.0 0x00AD917C XB1.0 ?. Name src: OR PDB
bool Renderer::bNPatch;

// The frame counter.
// Whether the menu mode was on last frame.
// Set when the video mode changed.
// GLOBAL PC1.2.1 0x00B34FA7 XB1.2.1 ? PC1.2 0x00B34FA7 PC1.1 0x00AF0328 PC1.0 0x00AD9288 XB1.0 ?. Name src: OR PDB
bool Renderer::bDoResize;

// GLOBAL PC1.2.1 0x00B34FC0 XB1.2.1 ? PC1.2 0x00B34FC0 PC1.1 0x00AF0218 PC1.0 0x00AD9178 XB1.0 ?. Name src: OR PDB
NiDX9Renderer::FramebufferMode Renderer::eMode;

// GLOBAL PC1.2.1 0x00B34FC4 XB1.2.1 ? PC1.2 0x00B34FC4 PC1.1 0x00AF0324 PC1.0 0x00AD9284 XB1.0 ?. Name src: OR PDB
const NiDX9SystemDesc* Renderer::pSystemDesc;

// Looks up an adapter's description, creating the system description on first use.
// Name src: EXE. PC inlines it into both callers.
// FUNCTION PC1.2.1 - XB1.2.1 0x821C6920 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline const NiDX9AdapterDesc* Renderer::GetAdapterDesc(UInt32 auiAdapter)
{
    if (!Renderer::GetSystemDesc())
        Renderer::pSystemDesc = NiDX9Renderer::GetSystemDesc();
    return (Renderer::GetSystemDesc() && auiAdapter < Renderer::GetSystemDesc()->GetAdapterCount()) ? Renderer::GetSystemDesc()->GetAdapter(auiAdapter) : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00498340 XB1.2.1 0x821C5F48 PC1.2 0x00498200 PC1.1 0x00490B10 PC1.0 0x00490E70 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 0x821C5F48 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiDX9Renderer* Renderer::Init(HWND ahWnd, HINSTANCE ahInstance)
{
    Renderer::hParentWnd = ahWnd;
    Renderer::hInstance = ahInstance;
    Renderer::ePresentationInterval = (NiDX9Renderer::PresentationInterval)Renderer::iPresentInterval.uValue.u;
#ifdef XENON
    if (Renderer::bIgnoreResolutionCheck.uValue.b)
    {
        Renderer::iScreenWidth = Renderer::iINIScreenWidth.uValue.i;
        Renderer::iScreenHeight = Renderer::iINIScreenHeight.uValue.i;
    }
    else
    {
        // HD and widescreen outputs render 1024x600 with at most 2 samples, standard definition 640x480 with at most 4.
        XVIDEO_MODE kVideoMode;
        XGetVideoMode(&kVideoMode);
        if (kVideoMode.dwDisplayHeight >= 720)
        {
            Renderer::iScreenHeight = 600;
            Renderer::iScreenWidth = 1024;
            Renderer::iMultiSamples.uValue.i = Renderer::iMultiSamples.uValue.i > 2 ? 2 : Renderer::iMultiSamples.uValue.i;
        }
        else if (kVideoMode.fIsWideScreen)
        {
            Renderer::iScreenHeight = 600;
            Renderer::iScreenWidth = 1024;
            Renderer::iMultiSamples.uValue.i = Renderer::iMultiSamples.uValue.i > 2 ? 2 : Renderer::iMultiSamples.uValue.i;
        }
        else
        {
            Renderer::iScreenHeight = 480;
            Renderer::iScreenWidth = 640;
            Renderer::iMultiSamples.uValue.i = Renderer::iMultiSamples.uValue.i > 4 ? 4 : Renderer::iMultiSamples.uValue.i;
        }
    }
    switch (Renderer::iMultiSamples.uValue.i)
    {
    case 2:
    case 3:
        Renderer::eMode = (NiDX9Renderer::FramebufferMode)2;
        break;
    case 4:
        Renderer::eMode = (NiDX9Renderer::FramebufferMode)3;
        break;
    default:
        Renderer::eMode = (NiDX9Renderer::FramebufferMode)0;
        break;
    }
    NiDX9Renderer::FramebufferMode eSavedMode = Renderer::eMode;
    // Image space effects render through their own target, so the device is created without multisampling.
    if (Renderer::QDoImageSpaceEffects())
        Renderer::eMode = (NiDX9Renderer::FramebufferMode)0;
    if (Renderer::ValidateSettings(true))
        Renderer::spRenderer = NiDX9Renderer::Create(Renderer::iScreenWidth, Renderer::iScreenHeight, 0x28, 3, D3DFMT_D24S8,
            Renderer::ePresentationInterval, Renderer::eMode);
    Renderer::eMode = eSavedMode;
#else
    Renderer::iScreenWidth = Renderer::iINIScreenWidth.uValue.i;
    Renderer::iScreenHeight = Renderer::iINIScreenHeight.uValue.i;
#ifdef VIBLIVION
    Renderer::ValidateStartupSize();
    if (Renderer::ValidateSettings(false))   // no exclusive mode to match: any size renders
#else
    if (Renderer::ValidateSettings(true))
#endif
    {
        if (Renderer::QFullScreen())
        {
            Renderer::iFlags |= 4;
            Renderer::hRendererWnd = Renderer::hParentWnd;
        }
        else
        {
#ifdef VIBLIVION_SDL
            // One window: the retail child render window is not needed.
            Renderer::hRendererWnd = Renderer::hParentWnd;
            port::SetWindowClientRect(Renderer::iLocationX.uValue.i, Renderer::iLocationY.uValue.i, Renderer::iScreenWidth,
                Renderer::iScreenHeight);
            UInt32 uiNativeW, uiNativeH;
            if (bNativeResolution.uValue.b)
            {
                // Native windowed: the largest window the display holds, rendered at its pixels.
                port::FillUsableArea();
                if (port::GetDrawableSize(uiNativeW, uiNativeH) && uiNativeW >= 640 && uiNativeH >= 480)
                {
                    Renderer::iScreenWidth = (SInt32)uiNativeW;
                    Renderer::iScreenHeight = (SInt32)uiNativeH;
                }
            }
#else
            Renderer::hRendererWnd = CreateWindowExA(0, pAppClassName, 0, WS_CHILD | WS_VISIBLE, 0, 0, Renderer::iScreenWidth,
                Renderer::iScreenHeight, Renderer::hParentWnd, 0, Renderer::hInstance, 0);
            RECT rect;
            rect.left = 0;
            rect.top = 0;
            rect.right = Renderer::iScreenWidth;
            rect.bottom = Renderer::iScreenHeight;
            #ifdef VIBLIVION
            BOOL bMenu = GetClassLongPtrA(Renderer::hRendererWnd, GCLP_MENUNAME) != 0;
#else
            BOOL bMenu = (BOOL)GetClassLongA(Renderer::hRendererWnd, GCL_MENUNAME);
#endif
            AdjustWindowRect(&rect, GetWindowLongA(Renderer::hParentWnd, GWL_STYLE), bMenu);
            int iWidth = rect.right - rect.left;
            int iHeight = rect.bottom - rect.top;
            SetWindowPos(Renderer::hParentWnd, 0, Renderer::iLocationX.uValue.i, Renderer::iLocationY.uValue.i,
                iWidth, iHeight, SWP_SHOWWINDOW);
#endif
        }
#ifdef VIBLIVION
        // Retail dropped AA under HDR (no D3D9 float MSAA); here the back buffer becomes RGBA16F MSAA.
        Renderer::eMode = Renderer::QSettingsFramebufferMode();
        rhi::SetBackBufferFormat(Renderer::GetHighDynamicRange() && Renderer::eMode >= 2 ? D3DFMT_A16B16G16R16F : 0);
#else
        Renderer::eMode = (NiDX9Renderer::FramebufferMode)(Renderer::GetHighDynamicRange() ? 0 : (Renderer::iMultiSamples.uValue.i <= 1 ? 0 : Renderer::iMultiSamples.uValue.i));
#endif
        if (Renderer::bAllowScreenShot.uValue.b && !Renderer::eMode)
            Renderer::eMode = NiDX9Renderer::FBMODE_LOCKABLE;
#ifdef VIBLIVION
        // Retail never sets iRefreshRate (0 = driver default, often 60 Hz in fullscreen).
        Renderer::iRefreshRate = FpsUnlock::QRefreshRate(Renderer::iScreenWidth, Renderer::iScreenHeight);
        // Gamebryo presents a windowed device immediately (D3D9 windows were composited): iPresentInterval decides here.
        rhi::SetVSync(Renderer::iPresentInterval.uValue.u ? 1 : 0);
        rhi::SetAnisotropy(iMaxAnisotropy.uValue.i);
#endif
        Renderer::spRenderer = NiDX9Renderer::Create(Renderer::iScreenWidth, Renderer::iScreenHeight, Renderer::iFlags,
            Renderer::hRendererWnd, Renderer::hRendererWnd, Renderer::iAdapter.uValue.u, Renderer::eType,
            Renderer::eFrameBufferFormat, Renderer::eStencilFormat, Renderer::ePresentationInterval, Renderer::eSwapEffect, Renderer::eMode,
            Renderer::iBackBufferCount, Renderer::iRefreshRate);
#if defined(VIBLIVION_SDL) && !defined(__SWITCH__)
        RecordWindowState(Renderer::QFullScreen(), Renderer::iINIScreenWidth.uValue.u, Renderer::iINIScreenHeight.uValue.u);
#endif
    }
#endif
    if (((NiD3DRenderer*)Renderer::spRenderer.m_pObject))
    {
        ((NiD3DRenderer*)Renderer::spRenderer.m_pObject)->m_spLegacyDefaultShader->UseQuickDecals(false);
        ((NiD3DRenderer*)Renderer::spRenderer.m_pObject)->SetBackgroundColor(Renderer::GetBackgroundColor());
        ((NiD3DRenderer*)Renderer::spRenderer.m_pObject)->SetAccumulator(new NiAlphaAccumulator);
#ifndef XENON
        if (Renderer::bNPatch)
        {
            rhi::Device* pDevice = ((NiD3DRenderer*)Renderer::spRenderer.m_pObject)->m_pkD3DDevice9;
            if (pDevice)
                pDevice->SetNPatchMode((float)Renderer::GetNPatchSegments());
        }
#endif
    }
#ifdef VIBLIVION
    else if (*NiDX9RendererCreateError())
    {
        // Gamebryo's own reason (a mode, format or caps check failed before any device was asked for).
        rhi::Log("Renderer: %s", NiDX9RendererCreateError());
        SetAdapterMessage(NiDX9RendererCreateError());
    }
#endif
    else
        SetAdapterMessage("Unknown error creating the Gamebryo Renderer.");
#ifdef VIBLIVION
    // A failed RHI device takes its instance with it, where retail kept the D3D9 object: stop with the reason.
    if (!Renderer::spRenderer.m_pObject)
        return 0;
#endif
    NiImageConverter::SetImageConverter(new NiDevImageConverter);
    UInt32 uiAdapter = Renderer::iAdapter.uValue.u;
    NiSourceTexture::SetUsePreloading(true);
    NiTexture::SetMipmapByDefault(false);
    const NiDX9AdapterDesc* pAdapter = Renderer::GetAdapterDesc(uiAdapter);
    if (!pAdapter)
    {
        SetAdapterMessage("GetAdapterDesc() failed.");
        return 0;
    }
    const D3DCAPS9* pCaps = pAdapter->GetDeviceCaps(D3DDEVTYPE_HAL);
    if (!pCaps)
    {
        SetAdapterMessage("NiXAdapaterDesc::GetDeviceCaps() failed.");
        return 0;
    }
#ifdef VIBLIVION
    // Gamma runs in our shader pass rather than the OS desktop ramp, so it works in windowed mode too.
    Renderer::bGammaSupport = (pCaps->Caps2 >> 17) & 1;
#else
    if (Renderer::QFullScreen())
        Renderer::bGammaSupport = (pCaps->Caps2 >> 17) & 1;
    else
        Renderer::bGammaSupport = false;
#endif
    UInt16 usSlots = (UInt16)pCaps->PS20Caps.NumInstructionSlots;
    const char* pcDescription = pAdapter->m_kAdapterIdentifier.Description;
    const char* pcDriver = pAdapter->m_kAdapterIdentifier.Driver;
    BSShaderManager::bAllow20ShaderHair = Renderer::bIniAllow20HairShader.uValue.b;
#ifdef XENON
    // The Xenon GPU blends FP16 targets.
    Renderer::bFloatBlend = true;
#else
    Renderer::bFloatBlend = g_pkD3D9->CheckDeviceFormat(0, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8,
        D3DUSAGE_QUERY_POSTPIXELSHADER_BLENDING, D3DRTYPE_TEXTURE, D3DFMT_A16B16G16R16F) >= 0;
    BSShaderManager::bFPFiltering = g_pkD3D9->CheckDeviceFormat(0, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8,
        D3DUSAGE_QUERY_FILTER, D3DRTYPE_TEXTURE, D3DFMT_A16B16G16R16F) >= 0;
    BSShaderManager::bAnisoMinFiltering = (pCaps->TextureFilterCaps >> 10) & 1;
#endif
    bool bNonPow2 = (pCaps->TextureCaps & D3DPTEXTURECAPS_POW2) == 0
        || (pCaps->TextureCaps & D3DPTEXTURECAPS_NONPOW2CONDITIONAL);
    BSShaderManager::bHDR = Renderer::GetHighDynamicRange() && Renderer::QDoImageSpaceEffects() && Renderer::bFloatBlend;
#ifdef VIBLIVION
    BSShaderManager::bBlurShader = Renderer::QDoImageSpaceEffects() && Renderer::GetUseBlurShader();   // with HDR too
#else
    BSShaderManager::bBlurShader = !BSShaderManager::bHDR && Renderer::QDoImageSpaceEffects() && Renderer::GetUseBlurShader();
#endif
    g_bBlurP20Flag = bNonPow2 && !Renderer::bForcePow2Textures.uValue.b;
#ifndef XENON
    g_iTexMipMapSkip = Renderer::iTexMipMapSkip.uValue.i;
    g_iTexMipMapMinimum = Renderer::iTexMipMapMinimum.uValue.i;
#endif
    if (usSlots > 0x60 && pCaps->PS20Caps.NumTemps < 0x20)
        usSlots = 0x60;
    UInt32 uiSlots = usSlots;
    SelectShaderLevel(Renderer::GetPixelShaderVersion(), Renderer::GetVertexShaderVersion(), Renderer::bForce1XShaders.uValue.b, (SInt32)(uintptr_t)pcDescription, pcDriver,
        usSlots);
    if ((SInt32)BSShaderManager::eShaderLevel < 5)
        Renderer::bShadowsOnGrass.uValue.b = false;
    BSShaderManager::usShadowMapResolution = (UInt16)Renderer::iShadowMapResolution.uValue.u;
    bool bRefractionAllowed = true;
#ifndef XENON
    // Multi-GPU drivers turn the accumulation off; refraction needs a single GPU or an NVIDIA driver.
    if (!_strnicmp(pcDriver, "ati", 3))
    {
        HMODULE hModule = LoadLibraryA("ATIMGPUD.dll");
        if (hModule)
        {
            typedef int (__cdecl* QueryFn)();
            QueryFn pfnQuery = (QueryFn)GetProcAddress(hModule, "AtiQueryMgpuCount");
            if (pfnQuery && pfnQuery() > 0)
            {
                BSShaderManager::bSLIMode = true;
                BSShaderManager::bOcclusionQuery = false;
            }
            FreeLibrary(hModule);
        }
        if ((SInt32)Renderer::eMode >= 2)
            bRefractionAllowed = false;
    }
    else if (!_strnicmp(pcDriver, "nv", 2))
    {
        HMODULE hModule = LoadLibraryA("NVCPL.dll");
        if (hModule)
        {
            typedef BOOL (__cdecl* GetDataFn)(long, long*);
            GetDataFn pfnGet = (GetDataFn)GetProcAddress(hModule, "NvCplGetDataInt");
            if (pfnGet)
            {
                long lCount = 0;
                long lFlags = 0;
                pfnGet(8, &lCount);
                pfnGet(9, &lFlags);
                if (lCount > 0 && (lFlags & 0x10000000))
                {
                    BSShaderManager::bSLIMode = true;
                    BSShaderManager::bOcclusionQuery = false;
                }
            }
            FreeLibrary(hModule);
        }
    }
    else
        if ((SInt32)Renderer::eMode >= 2)
            bRefractionAllowed = false;
#endif
    BSShaderManager::bUseRefractionShader = bRefractionAllowed && Renderer::bUseRefractionShader.uValue.b;
#ifdef XENON
    Renderer::bWidescreen = (float)Renderer::iScreenHeight / (float)Renderer::iScreenWidth != 0.75f;
#else
    Renderer::bWidescreen = false;
    if ((double)Renderer::iScreenHeight / Renderer::iScreenWidth != 0.75)
        Renderer::bWidescreen = true;
    for (int i = 0; i < 13; i++)
    {
        D3DFORMAT eFormat;
        switch (i)
        {
        case 0:
            eFormat = D3DFMT_R5G6B5;
            break;
        case 1:
            eFormat = D3DFMT_X1R5G5B5;
            break;
        case 2:
            eFormat = D3DFMT_A1R5G5B5;
            break;
        case 3:
            eFormat = D3DFMT_A4R4G4B4;
            break;
        case 4:
            eFormat = D3DFMT_L16;
            break;
        case 5:
            eFormat = D3DFMT_R8G8B8;
            break;
        case 6:
            eFormat = D3DFMT_A8R8G8B8;
            break;
        case 7:
            eFormat = D3DFMT_X8R8G8B8;
            break;
        case 8:
            eFormat = D3DFMT_R32F;
            break;
        case 10:
            eFormat = D3DFMT_A16B16G16R16;
            break;
        case 9:
            eFormat = D3DFMT_A16B16G16R16F;
            break;
        case 11:
            eFormat = D3DFMT_A32B32G32R32F;
            break;
        case 12:
            eFormat = D3DFMT_L8;
            break;
        default:
            eFormat = D3DFMT_UNKNOWN;
            break;
        }
        g_abPassTypeEnabled[i] = g_pkD3D9->CheckDeviceFormat(0, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, 0,
            D3DRTYPE_TEXTURE, eFormat) >= 0;
    }
#endif
    Renderer::SetGamma(Renderer::GetGamma());
#ifndef XENON
    const char* pcRenderPath = BSShaderManager::GetShaderLevelString();
    char acPath[0x104];
    sprintf(acPath, "%sRendererInfo.txt", BSUtilities::pPersonalPath);
    FILE* pFile = fopen(acPath, "w");
    if (pFile)
    {
        fprintf(pFile, "Renderer Device Information:\n\t%s\n\t%s\n", pcDescription, pcDriver);
        fprintf(pFile, "\tRenderPath         \t\t: %s\n", pcRenderPath);
        fprintf(pFile, "\tPSversion          \t\t: %X\n", (UInt16)pCaps->PixelShaderVersion);
        fprintf(pFile, "\tVSversion          \t\t: %X\n", (UInt16)pCaps->VertexShaderVersion);
        fprintf(pFile, "\tVStarget           \t\t: %s\n", GetVertexShaderProfile());
        fprintf(pFile, "\tPStarget           \t\t: %s\n", GetPixelShaderProfile(0));
        fprintf(pFile, "\tPS2xtarget         \t\t: %s\n", GetPixelShaderProfile(1));
        fprintf(pFile, "\tmaxPS20inst        \t\t: %i\n", uiSlots);
        fprintf(pFile, "\t3.0 Shaders        \t\t: %s\n", BSShaderManager::b30Shaders ? "yes" : "no");
        fprintf(pFile, "\tImage space effects\t\t: %s\n", Renderer::QDoImageSpaceEffects() ? "yes" : "no");
        fprintf(pFile, "\tNonpowerof2textures\t\t: %s\n", bNonPow2 ? "yes" : "no");
        fprintf(pFile, "\tFP16ARGB blending  \t\t: %s\n", Renderer::bFloatBlend ? "yes" : "no");
        fprintf(pFile, "\tFP16ARGB filtering \t\t: %s\n", BSShaderManager::bFPFiltering ? "yes" : "no");
        fprintf(pFile, "\tHigh dynamic range \t\t: %s\n", BSShaderManager::bHDR ? "yes" : "no");
        fprintf(pFile, "\tBloom lighting     \t\t: %s\n", BSShaderManager::bBlurShader ? "yes" : "no");
        fprintf(pFile, "\tRefraction         \t\t: %s\n", BSShaderManager::bUseRefractionShader ? "yes" : "no");
        fprintf(pFile, "\t2.0 hair           \t\t: %s\n", BSShaderManager::bAllow20ShaderHair ? "yes" : "no");
        fprintf(pFile, "\tSLI mode           \t\t: %s\n", BSShaderManager::bSLIMode ? "yes" : "no");
        fprintf(pFile, "\tWater shader       \t\t: %s\n", TESWaterSystem::bUseWaterShader.uValue.b ? "yes" : "no");
        fprintf(pFile, "\tWater reflections  \t\t: %s\n", TESWaterSystem::bUseWaterReflections.uValue.b ? "yes" : "no");
        fprintf(pFile, "\tWater displacement \t\t: %s\n", TESWaterSystem::bUseWaterDisplacements.uValue.b ? "yes" : "no");
        fprintf(pFile, "\tWater high res     \t\t: %s\n", TESWaterSystem::bUseWaterHiRes.uValue.b ? "yes" : "no");
        fprintf(pFile, "\tMultisample Type   \t\t: %d\n", ((NiD3DRenderer*)Renderer::spRenderer.m_pObject)->GetPresentParams()->MultiSampleType);
        fprintf(pFile, "\tShader Package     \t\t: %d\n", ShaderBuffer::GetShaderBufferLevel());
        fclose(pFile);
    }
#endif
    BSShaderManager::fSunlightDimmer = Renderer::GetHighDynamicRange() ? Renderer::GetSunlightDimmerHDR() : Renderer::fSunlightDimmer.uValue.f;
    BSShaderManager::fTreeDimmer = Renderer::GetTreeDimmer();
    BSShaderManager::fGrassDimmer = Renderer::GetGrassDimmer();
    BSShaderManager::bCreateNewShaderPackage = Renderer::bCreateShaderPackage.uValue.b;
    BSShaderManager::bDynamicWindowReflections = Renderer::bDynamicWindowReflections.uValue.b;
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    BSShaderManager::iMaxLandTextures = Renderer::iMaxLandscapeTextures.uValue.u;
#endif
    BSShaderManager::fLightLODStartFade = Renderer::fLightLODStartFade.uValue.f;
    BSShaderManager::fLightLODEnd = Renderer::fLightLODEnd.uValue.f;
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    BSShaderManager::bLiteBrite = Renderer::bFullBrightLighting.uValue.b;
#endif
    BSShaderManager::fShadowLODStartFade = Renderer::fShadowLODStartFade.uValue.f;
    BSShaderManager::fShadowLODEnd = Renderer::fShadowLODEnd.uValue.f;
    BSShaderManager::fSpecularLODStartFade = Renderer::fSpecularLODStartFade.uValue.f;
    BSShaderManager::fSpecularLODEnd = Renderer::fSpecularLODEnd.uValue.f;
    BSShaderManager::fEnvMapLODStartFade = Renderer::fEnvMapLODStartFade.uValue.f;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    g_bLODLandPass = Renderer::bLandscapeBlend.uValue.b;
#endif
    BSShaderManager::fEnvMapLODEnd = Renderer::fEnvMapLODEnd.uValue.f;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    g_iLoadedGridSize = uGridsToLoad.uValue.i;
#endif
    BSShaderManager::fEyeEnvMapLODStartFade = Renderer::fEyeEnvMapLODStartFade.uValue.f;
    BSShaderManager::fEyeEnvMapLODEnd = Renderer::fEyeEnvMapLODEnd.uValue.f;
    BSShaderManager::fShadowFadeTime = Renderer::fShadowFadeTime.uValue.f;
#ifndef XENON
    UInt32 uiFilter = (SInt32)BSShaderManager::eShaderLevel < 5 ? 0 : 2;
    BSShaderManager::iShadowFilter = uiFilter;
    if (uiFilter >= Renderer::iShadowFilter.uValue.u)
        BSShaderManager::iShadowFilter = Renderer::iShadowFilter.uValue.u;
#endif
    return (NiDX9Renderer*)Renderer::spRenderer.m_pObject;
}

// ---- settings this TU defines (initializer order) ----
// INIT PC1.2.1 0x009DCAC0 XB1.2.1 ? PC1.2 0x009DC7E0 PC1.1 0x009A3F60 PC1.0 0x0099D3E0 XB1.0 ?.
// DEST PC1.2.1 0x00A18B10 XB1.2.1 ? PC1.2 0x00A18830 PC1.1 0x009F0430 PC1.0 0x009DEDD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06C54 XB1.2.1 ? PC1.2 0x00B06C54 PC1.1 0x00AF0550 PC1.0 0x00AD94A4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iAdapter("iAdapter:Display", 0);

// INIT PC1.2.1 0x009DCB20 XB1.2.1 ? PC1.2 0x009DC840 PC1.1 0x009A3F80 PC1.0 0x0099D400 XB1.0 ?.
// DEST PC1.2.1 0x00A18B40 XB1.2.1 ? PC1.2 0x00A18860 PC1.1 0x009F0440 PC1.0 0x009DEDE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06C5C XB1.2.1 ? PC1.2 0x00B06C5C PC1.1 0x00AF04B8 PC1.0 0x00AD940C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iINIScreenWidth("iSize W:Display", 640);

// INIT PC1.2.1 0x009DCB80 XB1.2.1 ? PC1.2 0x009DC8A0 PC1.1 0x009A3FA0 PC1.0 0x0099D420 XB1.0 ?.
// DEST PC1.2.1 0x00A18B70 XB1.2.1 ? PC1.2 0x00A18890 PC1.1 0x009F0450 PC1.0 0x009DEDF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06C64 XB1.2.1 ? PC1.2 0x00B06C64 PC1.1 0x00AF04B0 PC1.0 0x00AD9404 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iINIScreenHeight("iSize H:Display", 480);

// INIT PC1.2.1 0x009DCBE0 XB1.2.1 ? PC1.2 0x009DC900 PC1.1 0x009A3FC0 PC1.0 0x0099D440 XB1.0 ?.
// DEST PC1.2.1 0x00A18BA0 XB1.2.1 ? PC1.2 0x00A188C0 PC1.1 0x009F0460 PC1.0 0x009DEE00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06C6C XB1.2.1 ? PC1.2 0x00B06C6C PC1.1 0x00AF0440 PC1.0 0x00AD9398 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bIgnoreResolutionCheck("bIgnoreResolutionCheck:Display", false);

// INIT PC1.2.1 0x009DCC40 XB1.2.1 ? PC1.2 0x009DC960 PC1.1 0x009A3FE0 PC1.0 0x0099D460 XB1.0 ?.
// DEST PC1.2.1 0x00A18BD0 XB1.2.1 ? PC1.2 0x00A188F0 PC1.1 0x009F0470 PC1.0 0x009DEE10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06C74 XB1.2.1 ? PC1.2 0x00B06C74 PC1.1 0x00AF04D0 PC1.0 0x00AD9424 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bFullScreen("bFull Screen:Display", true);

// INIT PC1.2.1 0x009DCCA0 XB1.2.1 ? PC1.2 0x009DC9C0 PC1.1 0x009A4000 PC1.0 0x0099D480 XB1.0 ?.
// DEST PC1.2.1 0x00A18C00 XB1.2.1 ? PC1.2 0x00A18920 PC1.1 0x009F0480 PC1.0 0x009DEE20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06C7C XB1.2.1 ? PC1.2 0x00B06C7C PC1.1 0x00AF04C0 PC1.0 0x00AD9414 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iLocationX("iLocation X:Display", 0);

// INIT PC1.2.1 0x009DCD00 XB1.2.1 ? PC1.2 0x009DCA20 PC1.1 0x009A4020 PC1.0 0x0099D4A0 XB1.0 ?.
// DEST PC1.2.1 0x00A18C30 XB1.2.1 ? PC1.2 0x00A18950 PC1.1 0x009F0490 PC1.0 0x009DEE30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06C84 XB1.2.1 ? PC1.2 0x00B06C84 PC1.1 0x00AF0640 PC1.0 0x00AD9590 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iLocationY("iLocation Y:Display", 0);

// INIT PC1.2.1 0x009DCD60 XB1.2.1 ? PC1.2 0x009DCA80 PC1.1 0x009A4040 PC1.0 0x0099D4C0 XB1.0 ?.
// DEST PC1.2.1 0x00A18C60 XB1.2.1 ? PC1.2 0x00A18980 PC1.1 0x009F04A0 PC1.0 0x009DEE40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06C8C XB1.2.1 ? PC1.2 0x00B06C8C PC1.1 0x00AF0520 PC1.0 0x00AD9474 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iNPatchSegments("iNPatches:Display", 0);

// INIT PC1.2.1 0x009DCDC0 XB1.2.1 ? PC1.2 0x009DCAE0 PC1.1 0x009A4060 PC1.0 0x0099D4E0 XB1.0 ?.
// DEST PC1.2.1 0x00A18C90 XB1.2.1 ? PC1.2 0x00A189B0 PC1.1 0x009F04B0 PC1.0 0x009DEE50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06C94 XB1.2.1 ? PC1.2 0x00B06C94 PC1.1 0x00AF050C PC1.0 0x00AD9460 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iNPatchPositionOrder("iNPatchPOrder:Display", 0);

// INIT PC1.2.1 0x009DCE20 XB1.2.1 ? PC1.2 0x009DCB40 PC1.1 0x009A4080 PC1.0 0x0099D500 XB1.0 ?.
// DEST PC1.2.1 0x00A18CC0 XB1.2.1 ? PC1.2 0x00A189E0 PC1.1 0x009F04C0 PC1.0 0x009DEE60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06C9C XB1.2.1 ? PC1.2 0x00B06C9C PC1.1 0x00AF0450 PC1.0 0x00AD93A8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iNPatchNormalOrder("iNPatchNOrder:Display", 0);

// INIT PC1.2.1 0x009DCE80 XB1.2.1 ? PC1.2 0x009DCBA0 PC1.1 0x009A40A0 PC1.0 0x0099D520 XB1.0 ?.
// DEST PC1.2.1 0x00A18CF0 XB1.2.1 ? PC1.2 0x00A18A10 PC1.1 0x009F04D0 PC1.0 0x009DEE70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06CA4 XB1.2.1 ? PC1.2 0x00B06CA4 PC1.1 0x00AF03FC PC1.0 0x00AD9354 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bUseShaders("bUse Shaders:Display", true);

// INIT PC1.2.1 0x009DCEE0 XB1.2.1 ? PC1.2 0x009DCC00 PC1.1 0x009A40C0 PC1.0 0x0099D540 XB1.0 ?.
// DEST PC1.2.1 0x00A18D20 XB1.2.1 ? PC1.2 0x00A18A40 PC1.1 0x009F04E0 PC1.0 0x009DEE80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06CAC XB1.2.1 ? PC1.2 0x00B06CAC PC1.1 0x00AF05B8 PC1.0 0x00AD950C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bUseRefractionShader("bUseRefractionShader:Display", true);

// INIT PC1.2.1 0x009DCF40 XB1.2.1 ? PC1.2 0x009DCC60 PC1.1 0x009A40E0 PC1.0 0x0099D560 XB1.0 ?.
// DEST PC1.2.1 0x00A18D50 XB1.2.1 ? PC1.2 0x00A18A70 PC1.1 0x009F04F0 PC1.0 0x009DEE90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06CB4 XB1.2.1 ? PC1.2 0x00B06CB4 PC1.1 0x00AF068C PC1.0 0x00AD95DC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bDrawShadows("bDrawShadows:Display", false);

// INIT PC1.2.1 0x009DCFA0 XB1.2.1 ? PC1.2 0x009DCCC0 PC1.1 0x009A4100 PC1.0 0x0099D580 XB1.0 ?.
// DEST PC1.2.1 0x00A18D80 XB1.2.1 ? PC1.2 0x00A18AA0 PC1.1 0x009F0500 PC1.0 0x009DEEA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06CBC XB1.2.1 ? PC1.2 0x00B06CBC PC1.1 0x00AF04A8 PC1.0 0x00AD93FC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bDoCanopyShadowPass("bDoCanopyShadowPass:Display", true);

// INIT PC1.2.1 0x009DD000 XB1.2.1 ? PC1.2 0x009DCD20 PC1.1 0x009A4120 PC1.0 0x0099D5A0 XB1.0 ?.
// DEST PC1.2.1 0x00A18DB0 XB1.2.1 ? PC1.2 0x00A18AD0 PC1.1 0x009F0510 PC1.0 0x009DEEB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06CC4 XB1.2.1 ? PC1.2 0x00B06CC4 PC1.1 0x00AF0368 PC1.0 0x00AD92C0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bImageSpaceEffects("bDoImageSpaceEffects:Display", true);

// INIT PC1.2.1 0x009DD060 XB1.2.1 ? PC1.2 0x009DCD80 PC1.1 0x009A4140 PC1.0 0x0099D5C0 XB1.0 ?.
// DEST PC1.2.1 0x00A18DE0 XB1.2.1 ? PC1.2 0x00A18B00 PC1.1 0x009F0520 PC1.0 0x009DEEC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06CCC XB1.2.1 ? PC1.2 0x00B06CCC PC1.1 0x00AF0630 PC1.0 0x00AD9580 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bDoAmbientPass("bDoAmbientPass:Display", true);

// INIT PC1.2.1 0x009DD0C0 XB1.2.1 ? PC1.2 0x009DCDE0 PC1.1 0x009A4160 PC1.0 0x0099D5E0 XB1.0 ?.
// DEST PC1.2.1 0x00A18E10 XB1.2.1 ? PC1.2 0x00A18B30 PC1.1 0x009F0530 PC1.0 0x009DEED0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06CD4 XB1.2.1 ? PC1.2 0x00B06CD4 PC1.1 0x00AF0388 PC1.0 0x00AD92E0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bDoDiffusePass("bDoDiffusePass:Display", true);

// INIT PC1.2.1 0x009DD120 XB1.2.1 ? PC1.2 0x009DCE40 PC1.1 0x009A4180 PC1.0 0x0099D600 XB1.0 ?.
// DEST PC1.2.1 0x00A18E40 XB1.2.1 ? PC1.2 0x00A18B60 PC1.1 0x009F0540 PC1.0 0x009DEEE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06CDC XB1.2.1 ? PC1.2 0x00B06CDC PC1.1 0x00AF0514 PC1.0 0x00AD9468 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bDoSpecularPass("bDoSpecularPass:Display", true);

// INIT PC1.2.1 0x009DD180 XB1.2.1 ? PC1.2 0x009DCEA0 PC1.1 0x009A41A0 PC1.0 0x0099D620 XB1.0 ?.
// DEST PC1.2.1 0x00A18E70 XB1.2.1 ? PC1.2 0x00A18B90 PC1.1 0x009F0550 PC1.0 0x009DEEF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06CE4 XB1.2.1 ? PC1.2 0x00B06CE4 PC1.1 0x00AF0670 PC1.0 0x00AD95C0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bDoTexturePass("bDoTexturePass:Display", true);

// INIT PC1.2.1 0x009DD1E0 XB1.2.1 ? PC1.2 0x009DCF00 PC1.1 0x009A41C0 PC1.0 0x0099D640 XB1.0 ?.
// DEST PC1.2.1 0x00A18EA0 XB1.2.1 ? PC1.2 0x00A18BC0 PC1.1 0x009F0560 PC1.0 0x009DEF00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06CEC XB1.2.1 ? PC1.2 0x00B06CEC PC1.1 0x00AF04F0 PC1.0 0x00AD9444 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bDoActorShadows("bDoActorShadows:Display", true);

// INIT PC1.2.1 0x009DD240 XB1.2.1 ? PC1.2 0x009DCF60 PC1.1 0x009A41E0 PC1.0 0x0099D660 XB1.0 ?.
// DEST PC1.2.1 0x00A18ED0 XB1.2.1 ? PC1.2 0x00A18BF0 PC1.1 0x009F0570 PC1.0 0x009DEF10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06CF4 XB1.2.1 ? PC1.2 0x00B06CF4 PC1.1 0x00AF0448 PC1.0 0x00AD93A0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bDoStaticAndArchShadows("bDoStaticAndArchShadows:Display", false);

// INIT PC1.2.1 0x009DD2A0 XB1.2.1 ? PC1.2 0x009DCFC0 PC1.1 0x009A4200 PC1.0 0x0099D680 XB1.0 ?.
// DEST PC1.2.1 0x00A18F00 XB1.2.1 ? PC1.2 0x00A18C20 PC1.1 0x009F0580 PC1.0 0x009DEF20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06CFC XB1.2.1 ? PC1.2 0x00B06CFC PC1.1 0x00AF04F8 PC1.0 0x00AD944C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bForceMultiPass("bForceMultiPass:Display", true);

// INIT PC1.2.1 0x009DD300 XB1.2.1 ? PC1.2 0x009DD020 PC1.1 0x009A4220 PC1.0 0x0099D6A0 XB1.0 ?.
// DEST PC1.2.1 0x00A18F30 XB1.2.1 ? PC1.2 0x00A18C50 PC1.1 0x009F0590 PC1.0 0x009DEF30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D04 XB1.2.1 ? PC1.2 0x00B06D04 PC1.1 0x00AF03C0 PC1.0 0x00AD9318 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bDoTallGrassEffect("bDoTallGrassEffect:Display", true);

// INIT PC1.2.1 0x009DD360 XB1.2.1 ? PC1.2 0x009DD080 PC1.1 0x009A4240 PC1.0 0x0099D6C0 XB1.0 ?.
// DEST PC1.2.1 0x00A18F60 XB1.2.1 ? PC1.2 0x00A18C80 PC1.1 0x009F05A0 PC1.0 0x009DEF40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D0C XB1.2.1 ? PC1.2 0x00B06D0C PC1.1 0x00AF0570 PC1.0 0x00AD94C4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iMultiSamples("iMultiSample:Display", 0);

// INIT PC1.2.1 0x009DD3C0 XB1.2.1 ? PC1.2 0x009DD0E0 PC1.1 0x009A4260 PC1.0 0x0099D6E0 XB1.0 ?.
// DEST PC1.2.1 0x00A18F90 XB1.2.1 ? PC1.2 0x00A18CB0 PC1.1 0x009F05B0 PC1.0 0x009DEF50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D14 XB1.2.1 ? PC1.2 0x00B06D14 PC1.1 0x00AF04E0 PC1.0 0x00AD9434 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bAllowScreenShot("bAllowScreenShot:Display", false);

// INIT PC1.2.1 0x009DD420 XB1.2.1 ? PC1.2 0x009DD140 PC1.1 0x009A4280 PC1.0 0x0099D700 XB1.0 ?.
// DEST PC1.2.1 0x00A18FC0 XB1.2.1 ? PC1.2 0x00A18CE0 PC1.1 0x009F05C0 PC1.0 0x009DEF60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D1C XB1.2.1 ? PC1.2 0x00B06D1C PC1.1 0x00AF040C PC1.0 0x00AD9364 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bUseLocalMapShader("bLocalMapShader:Display", true);

// INIT PC1.2.1 0x009DD480 XB1.2.1 ? PC1.2 0x009DD1A0 PC1.1 0x009A42A0 PC1.0 0x0099D720 XB1.0 ?.
// DEST PC1.2.1 0x00A18FF0 XB1.2.1 ? PC1.2 0x00A18D10 PC1.1 0x009F05D0 PC1.0 0x009DEF70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D24 XB1.2.1 ? PC1.2 0x00B06D24 PC1.1 0x00AF05F8 PC1.0 0x00AD9548 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iTexMipMapSkip("iTexMipMapSkip:Display", 0);

// INIT PC1.2.1 0x009DD4E0 XB1.2.1 ? PC1.2 0x009DD200 PC1.1 0x009A42C0 PC1.0 0x0099D740 XB1.0 ?.
// DEST PC1.2.1 0x00A19020 XB1.2.1 ? PC1.2 0x00A18D40 PC1.1 0x009F05E0 PC1.0 0x009DEF80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D2C XB1.2.1 ? PC1.2 0x00B06D2C PC1.1 0x00AF05C0 PC1.0 0x00AD9514 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iTexMipMapMinimum("iTexMipMapMinimum:Display", 0);

// INIT PC1.2.1 0x009DD540 XB1.2.1 ? PC1.2 0x009DD260 PC1.1 0x009A42E0 PC1.0 0x0099D760 XB1.0 ?.
// DEST PC1.2.1 0x00A19050 XB1.2.1 ? PC1.2 0x00A18D70 PC1.1 0x009F05F0 PC1.0 0x009DEF90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D34 XB1.2.1 ? PC1.2 0x00B06D34 PC1.1 0x00AF0684 PC1.0 0x00AD95D4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bUseBlurShader("bUseBlurShader:BlurShader", true);

// INIT PC1.2.1 0x009DD5A0 XB1.2.1 ? PC1.2 0x009DD2C0 PC1.1 0x009A4300 PC1.0 0x0099D780 XB1.0 ?.
// DEST PC1.2.1 0x00A19080 XB1.2.1 ? PC1.2 0x00A18DA0 PC1.1 0x009F0600 PC1.0 0x009DEFA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D3C XB1.2.1 ? PC1.2 0x00B06D3C PC1.1 0x00AF0470 PC1.0 0x00AD93C8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iIniBlendType("iBlendType:BlurShader", 2);

// INIT PC1.2.1 0x009DD600 XB1.2.1 ? PC1.2 0x009DD320 PC1.1 0x009A4320 PC1.0 0x0099D7A0 XB1.0 ?.
// DEST PC1.2.1 0x00A190B0 XB1.2.1 ? PC1.2 0x00A18DD0 PC1.1 0x009F0610 PC1.0 0x009DEFB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D44 XB1.2.1 ? PC1.2 0x00B06D44 PC1.1 0x00AF04A0 PC1.0 0x00AD93F4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iIniBlurPasses("iNumBlurpasses:BlurShader", 1);

// INIT PC1.2.1 0x009DD660 XB1.2.1 ? PC1.2 0x009DD380 PC1.1 0x009A4340 PC1.0 0x0099D7C0 XB1.0 ?.
// DEST PC1.2.1 0x00A190E0 XB1.2.1 ? PC1.2 0x00A18E00 PC1.1 0x009F0620 PC1.0 0x009DEFC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D4C XB1.2.1 ? PC1.2 0x00B06D4C PC1.1 0x00AF0610 PC1.0 0x00AD9560 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fIniBlurRadius("fBlurRadius:BlurShader", 0.03f);

// INIT PC1.2.1 0x009DD6C0 XB1.2.1 ? PC1.2 0x009DD3E0 PC1.1 0x009A4360 PC1.0 0x0099D7E0 XB1.0 ?.
// DEST PC1.2.1 0x00A19110 XB1.2.1 ? PC1.2 0x00A18E30 PC1.1 0x009F0630 PC1.0 0x009DEFD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D54 XB1.2.1 ? PC1.2 0x00B06D54 PC1.1 0x00AF04D8 PC1.0 0x00AD942C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iIniBlurTexSize("iBlurTexSize:BlurShader", 256);

// INIT PC1.2.1 0x009DD720 XB1.2.1 ? PC1.2 0x009DD440 PC1.1 0x009A4380 PC1.0 0x0099D800 XB1.0 ?.
// DEST PC1.2.1 0x00A19140 XB1.2.1 ? PC1.2 0x00A18E60 PC1.1 0x009F0640 PC1.0 0x009DEFE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D5C XB1.2.1 ? PC1.2 0x00B06D5C PC1.1 0x00AF05D0 PC1.0 0x00AD9520 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fIniAlphaAddInterior("fAlphaAddInterior:BlurShader", 0.5f);

// INIT PC1.2.1 0x009DD780 XB1.2.1 ? PC1.2 0x009DD4A0 PC1.1 0x009A43A0 PC1.0 0x0099D820 XB1.0 ?.
// DEST PC1.2.1 0x00A19170 XB1.2.1 ? PC1.2 0x00A18E90 PC1.1 0x009F0650 PC1.0 0x009DEFF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D64 XB1.2.1 ? PC1.2 0x00B06D64 PC1.1 0x00AF03D8 PC1.0 0x00AD9330 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fIniAlphaAddExterior("fAlphaAddExterior:BlurShader", 0.2f);

// INIT PC1.2.1 0x009DD7E0 XB1.2.1 ? PC1.2 0x009DD500 PC1.1 0x009A43C0 PC1.0 0x0099D840 XB1.0 ?.
// DEST PC1.2.1 0x00A191A0 XB1.2.1 ? PC1.2 0x00A18EC0 PC1.1 0x009F0660 PC1.0 0x009DF000 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D6C XB1.2.1 ? PC1.2 0x00B06D6C PC1.1 0x00AF0490 PC1.0 0x00AD93E8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fIniSunBrightness("fSunBrightness:BlurShader", 0.0f);

// INIT PC1.2.1 0x009DD840 XB1.2.1 ? PC1.2 0x009DD560 PC1.1 0x009A43E0 PC1.0 0x0099D860 XB1.0 ?.
// DEST PC1.2.1 0x00A191D0 XB1.2.1 ? PC1.2 0x00A18EF0 PC1.1 0x009F0670 PC1.0 0x009DF010 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D74 XB1.2.1 ? PC1.2 0x00B06D74 PC1.1 0x00AF05A8 PC1.0 0x00AD94FC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fIniSkyBrightness("fSkyBrightness:BlurShader", 0.5f);

// INIT PC1.2.1 0x009DD8A0 XB1.2.1 ? PC1.2 0x009DD5C0 PC1.1 0x009A4400 PC1.0 0x0099D880 XB1.0 ?.
// DEST PC1.2.1 0x00A19200 XB1.2.1 ? PC1.2 0x00A18F20 PC1.1 0x009F0680 PC1.0 0x009DF020 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D7C XB1.2.1 ? PC1.2 0x00B06D7C PC1.1 0x00AF0404 PC1.0 0x00AD935C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fIniSISpecularMult("fSISpecularMult:BlurShader", 1.0f);

// INIT PC1.2.1 0x009DD900 XB1.2.1 ? PC1.2 0x009DD620 PC1.1 0x009A4420 PC1.0 0x0099D8A0 XB1.0 ?.
// DEST PC1.2.1 0x00A19230 XB1.2.1 ? PC1.2 0x00A18F50 PC1.1 0x009F0690 PC1.0 0x009DF030 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D84 XB1.2.1 ? PC1.2 0x00B06D84 PC1.1 0x00AF0694 PC1.0 0x00AD95E4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fIniSIEmmisiveMult("fSIEmmisiveMult:BlurShader", 1.0f);

// INIT PC1.2.1 0x009DD960 XB1.2.1 ? PC1.2 0x009DD680 PC1.1 0x009A4440 PC1.0 0x0099D8C0 XB1.0 ?.
// DEST PC1.2.1 0x00A19260 XB1.2.1 ? PC1.2 0x00A18F80 PC1.1 0x009F06A0 PC1.0 0x009DF040 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D8C XB1.2.1 ? PC1.2 0x00B06D8C PC1.1 0x00AF06B4 PC1.0 0x00AD9604 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fIniGetHitShader_HitTexOffset("fHitTexOffset:GethitShader", 0.005f);

// INIT PC1.2.1 0x009DD9C0 XB1.2.1 ? PC1.2 0x009DD6E0 PC1.1 0x009A4460 PC1.0 0x0099D8E0 XB1.0 ?.
// DEST PC1.2.1 0x00A19290 XB1.2.1 ? PC1.2 0x00A18FB0 PC1.1 0x009F06B0 PC1.0 0x009DF050 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D94 XB1.2.1 ? PC1.2 0x00B06D94 PC1.1 0x00AF03F4 PC1.0 0x00AD934C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fIniGetHitShader_BlockedTexOffset("fBlockedTexOffset:GethitShader", 0.001f);

// INIT PC1.2.1 0x009DDA20 XB1.2.1 ? PC1.2 0x009DD740 PC1.1 0x009A4480 PC1.0 0x0099D900 XB1.0 ?.
// DEST PC1.2.1 0x00A192C0 XB1.2.1 ? PC1.2 0x00A18FE0 PC1.1 0x009F06C0 PC1.0 0x009DF060 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06D9C XB1.2.1 ? PC1.2 0x00B06D9C PC1.1 0x00AF04C8 PC1.0 0x00AD941C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fIniGetHitShader_BlurAmount("fBlurAmmount:GethitShader", 0.5f);

// INIT PC1.2.1 0x009DDA80 XB1.2.1 ? PC1.2 0x009DD7A0 PC1.1 0x009A44A0 PC1.0 0x0099D920 XB1.0 ?.
// DEST PC1.2.1 0x00A192F0 XB1.2.1 ? PC1.2 0x00A19010 PC1.1 0x009F06D0 PC1.0 0x009DF070 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06DA4 XB1.2.1 ? PC1.2 0x00B06DA4 PC1.1 0x00AF06BC PC1.0 0x00AD960C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bIniAllow20HairShader("bAllow20HairShader:Display", true);

// INIT PC1.2.1 0x009DDAE0 XB1.2.1 ? PC1.2 0x009DD800 PC1.1 0x009A44C0 PC1.0 0x0099D940 XB1.0 ?.
// DEST PC1.2.1 0x00A19320 XB1.2.1 ? PC1.2 0x00A19040 PC1.1 0x009F06E0 PC1.0 0x009DF080 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06DAC XB1.2.1 ? PC1.2 0x00B06DAC PC1.1 0x00AF0528 PC1.0 0x00AD947C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bAllow30Shaders("bAllow30Shaders:Display", false);

// INIT PC1.2.1 0x009DDB40 XB1.2.1 ? PC1.2 0x009DD860 PC1.1 0x009A44E0 PC1.0 0x0099D960 XB1.0 ?.
// DEST PC1.2.1 0x00A19350 XB1.2.1 ? PC1.2 0x00A19070 PC1.1 0x009F06F0 PC1.0 0x009DF090 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06DB4 XB1.2.1 ? PC1.2 0x00B06DB4 PC1.1 0x00AF0414 PC1.0 0x00AD936C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bForce1XShaders("bForce1XShaders:Display", false);

// INIT PC1.2.1 0x009DDBA0 XB1.2.1 ? PC1.2 0x009DD8C0 PC1.1 0x009A4500 PC1.0 0x0099D980 XB1.0 ?.
// DEST PC1.2.1 0x00A19380 XB1.2.1 ? PC1.2 0x00A190A0 PC1.1 0x009F0700 PC1.0 0x009DF0A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06DBC XB1.2.1 ? PC1.2 0x00B06DBC PC1.1 0x00AF05D8 PC1.0 0x00AD9528 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bForcePow2Textures("bForcePow2Textures:Display", false);

// INIT PC1.2.1 0x009DDC00 XB1.2.1 ? PC1.2 0x009DD920 PC1.1 0x009A4520 PC1.0 0x0099D9A0 XB1.0 ?.
// DEST PC1.2.1 0x00A193B0 XB1.2.1 ? PC1.2 0x00A190D0 PC1.1 0x009F0710 PC1.0 0x009DF0B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06DC4 XB1.2.1 ? PC1.2 0x00B06DC4 PC1.1 0x00AF0540 PC1.0 0x00AD9494 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bStaticMenuBG("bStaticMenuBackground:Display", true);

// INIT PC1.2.1 0x009DDC60 XB1.2.1 ? PC1.2 0x009DD980 PC1.1 0x009A4540 PC1.0 0x0099D9C0 XB1.0 ?.
// DEST PC1.2.1 0x00A193E0 XB1.2.1 ? PC1.2 0x00A19100 PC1.1 0x009F0720 PC1.0 0x009DF0C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06DCC XB1.2.1 ? PC1.2 0x00B06DCC PC1.1 0x00AF065C PC1.0 0x00AD95AC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bReportBadTangentSpace("bReportBadTangentSpace:Display", false);

// INIT PC1.2.1 0x009DDCC0 XB1.2.1 ? PC1.2 0x009DD9E0 PC1.1 0x009A4560 PC1.0 0x0099D9E0 XB1.0 ?.
// DEST PC1.2.1 0x00A19410 XB1.2.1 ? PC1.2 0x00A19130 PC1.1 0x009F0730 PC1.0 0x009DF0D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06DD4 XB1.2.1 ? PC1.2 0x00B06DD4 PC1.1 0x00AF0620 PC1.0 0x00AD9570 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bEquippedTorchesCastShadows("bEquippedTorchesCastShadows:Display", false);

// INIT PC1.2.1 0x009DDD20 XB1.2.1 ? PC1.2 0x009DDA40 PC1.1 0x009A4580 PC1.0 0x0099DA00 XB1.0 ?.
// DEST PC1.2.1 0x00A19440 XB1.2.1 ? PC1.2 0x00A19160 PC1.1 0x009F0740 PC1.0 0x009DF0E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06DDC XB1.2.1 ? PC1.2 0x00B06DDC PC1.1 0x00AF0358 PC1.0 0x00AD92B0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fSunlightDimmer("fSunlightDimmer:BlurShader", 1.0f);

// INIT PC1.2.1 0x009DDD80 XB1.2.1 ? PC1.2 0x009DDAA0 PC1.1 0x009A45A0 PC1.0 0x0099DA20 XB1.0 ?.
// DEST PC1.2.1 0x00A19470 XB1.2.1 ? PC1.2 0x00A19190 PC1.1 0x009F0750 PC1.0 0x009DF0F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06DE4 XB1.2.1 ? PC1.2 0x00B06DE4 PC1.1 0x00AF0590 PC1.0 0x00AD94E4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bHighDynamicRange("bDoHighDynamicRange:BlurShaderHDR", true);

// INIT PC1.2.1 0x009DDDE0 XB1.2.1 ? PC1.2 0x009DDB00 PC1.1 0x009A45C0 PC1.0 0x0099DA40 XB1.0 ?.
// DEST PC1.2.1 0x00A194A0 XB1.2.1 ? PC1.2 0x00A191C0 PC1.1 0x009F0760 PC1.0 0x009DF100 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06DEC XB1.2.1 ? PC1.2 0x00B06DEC PC1.1 0x00AF0504 PC1.0 0x00AD9458 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iIniBlendTypeHDR("iBlendType:BlurShaderHDR", 2);

// INIT PC1.2.1 0x009DDE40 XB1.2.1 ? PC1.2 0x009DDB60 PC1.1 0x009A45E0 PC1.0 0x0099DA60 XB1.0 ?.
// DEST PC1.2.1 0x00A194D0 XB1.2.1 ? PC1.2 0x00A191F0 PC1.1 0x009F0770 PC1.0 0x009DF110 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06DF4 XB1.2.1 ? PC1.2 0x00B06DF4 PC1.1 0x00AF0548 PC1.0 0x00AD949C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iIniBlurPassesHDR("iNumBlurpasses:BlurShaderHDR", 2);

// INIT PC1.2.1 0x009DDEA0 XB1.2.1 ? PC1.2 0x009DDBC0 PC1.1 0x009A4600 PC1.0 0x0099DA80 XB1.0 ?.
// DEST PC1.2.1 0x00A19500 XB1.2.1 ? PC1.2 0x00A19220 PC1.1 0x009F0780 PC1.0 0x009DF120 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06DFC XB1.2.1 ? PC1.2 0x00B06DFC PC1.1 0x00AF06A4 PC1.0 0x00AD95F4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fIniBlurRadiusHDR("fBlurRadius:BlurShaderHDR", 4.0f);

// INIT PC1.2.1 0x009DDF00 XB1.2.1 ? PC1.2 0x009DDC20 PC1.1 0x009A4620 PC1.0 0x0099DAA0 XB1.0 ?.
// DEST PC1.2.1 0x00A19530 XB1.2.1 ? PC1.2 0x00A19250 PC1.1 0x009F0790 PC1.0 0x009DF130 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E04 XB1.2.1 ? PC1.2 0x00B06E04 PC1.1 0x00AF0458 PC1.0 0x00AD93B0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fBrightClamp("fBrightClamp:BlurShaderHDR", 0.35f);

// INIT PC1.2.1 0x009DDF60 XB1.2.1 ? PC1.2 0x009DDC80 PC1.1 0x009A4640 PC1.0 0x0099DAC0 XB1.0 ?.
// DEST PC1.2.1 0x00A19560 XB1.2.1 ? PC1.2 0x00A19280 PC1.1 0x009F07A0 PC1.0 0x009DF140 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E0C XB1.2.1 ? PC1.2 0x00B06E0C PC1.1 0x00AF0648 PC1.0 0x00AD9598 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fBrightScale("fBrightScale:BlurShaderHDR", 1.5f);

// INIT PC1.2.1 0x009DDFC0 XB1.2.1 ? PC1.2 0x009DDCE0 PC1.1 0x009A4660 PC1.0 0x0099DAE0 XB1.0 ?.
// DEST PC1.2.1 0x00A19590 XB1.2.1 ? PC1.2 0x00A192B0 PC1.1 0x009F07B0 PC1.0 0x009DF150 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E14 XB1.2.1 ? PC1.2 0x00B06E14 PC1.1 0x00AF06C4 PC1.0 0x00AD9614 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fIniSunBrightnessHDR("fSunBrightness:BlurShaderHDR", 0.0f);

// INIT PC1.2.1 0x009DE020 XB1.2.1 ? PC1.2 0x009DDD40 PC1.1 0x009A4680 PC1.0 0x0099DB00 XB1.0 ?.
// DEST PC1.2.1 0x00A195C0 XB1.2.1 ? PC1.2 0x00A192E0 PC1.1 0x009F07C0 PC1.0 0x009DF160 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E1C XB1.2.1 ? PC1.2 0x00B06E1C PC1.1 0x00AF05E8 PC1.0 0x00AD9538 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fIniSkyBrightnessHDR("fSkyBrightness:BlurShaderHDR", 0.5f);

// INIT PC1.2.1 0x009DE080 XB1.2.1 ? PC1.2 0x009DDDA0 PC1.1 0x009A46A0 PC1.0 0x0099DB20 XB1.0 ?.
// DEST PC1.2.1 0x00A195F0 XB1.2.1 ? PC1.2 0x00A19310 PC1.1 0x009F07D0 PC1.0 0x009DF170 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E24 XB1.2.1 ? PC1.2 0x00B06E24 PC1.1 0x00AF03E8 PC1.0 0x00AD9340 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fIniSISpecularMultHDR("fSISpecularMult:BlurShaderHDR", 1.0f);

// INIT PC1.2.1 0x009DE0E0 XB1.2.1 ? PC1.2 0x009DDE00 PC1.1 0x009A46C0 PC1.0 0x0099DB40 XB1.0 ?.
// DEST PC1.2.1 0x00A19620 XB1.2.1 ? PC1.2 0x00A19340 PC1.1 0x009F07E0 PC1.0 0x009DF180 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E2C XB1.2.1 ? PC1.2 0x00B06E2C PC1.1 0x00AF0678 PC1.0 0x00AD95C8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fIniSIEmmisiveMultHDR("fSIEmmisiveMult:BlurShaderHDR", 1.0f);

// INIT PC1.2.1 0x009DE140 XB1.2.1 ? PC1.2 0x009DDE60 PC1.1 0x009A46E0 PC1.0 0x0099DB60 XB1.0 ?.
// DEST PC1.2.1 0x00A19650 XB1.2.1 ? PC1.2 0x00A19370 PC1.1 0x009F07F0 PC1.0 0x009DF190 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E34 XB1.2.1 ? PC1.2 0x00B06E34 PC1.1 0x00AF0538 PC1.0 0x00AD948C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fSunlightDimmerHDR("fSunlightDimmer:BlurShaderHDR", 1.3f);

// INIT PC1.2.1 0x009DE1A0 XB1.2.1 ? PC1.2 0x009DDEC0 PC1.1 0x009A4700 PC1.0 0x0099DB80 XB1.0 ?.
// DEST PC1.2.1 0x00A19680 XB1.2.1 ? PC1.2 0x00A193A0 PC1.1 0x009F0800 PC1.0 0x009DF1A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E3C XB1.2.1 ? PC1.2 0x00B06E3C PC1.1 0x00AF0560 PC1.0 0x00AD94B4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fEyeAdaptSpeed("fEyeAdaptSpeed:BlurShaderHDR", 0.7f);

// INIT PC1.2.1 0x009DE200 XB1.2.1 ? PC1.2 0x009DDF20 PC1.1 0x009A4720 PC1.0 0x0099DBA0 XB1.0 ?.
// DEST PC1.2.1 0x00A196B0 XB1.2.1 ? PC1.2 0x00A193D0 PC1.1 0x009F0810 PC1.0 0x009DF1B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E44 XB1.2.1 ? PC1.2 0x00B06E44 PC1.1 0x00AF06AC PC1.0 0x00AD95FC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fEmissiveHDRMult("fEmissiveHDRMult:BlurShaderHDR", 1.0f);

// INIT PC1.2.1 0x009DE260 XB1.2.1 ? PC1.2 0x009DDF80 PC1.1 0x009A4740 PC1.0 0x0099DBC0 XB1.0 ?.
// DEST PC1.2.1 0x00A196E0 XB1.2.1 ? PC1.2 0x00A19400 PC1.1 0x009F0820 PC1.0 0x009DF1C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E4C XB1.2.1 ? PC1.2 0x00B06E4C PC1.1 0x00AF05B0 PC1.0 0x00AD9504 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fTreeDimmer("fTreeDimmer:BlurShaderHDR", 1.2f);

// INIT PC1.2.1 0x009DE2C0 XB1.2.1 ? PC1.2 0x009DDFE0 PC1.1 0x009A4760 PC1.0 0x0099DBE0 XB1.0 ?.
// DEST PC1.2.1 0x00A19710 XB1.2.1 ? PC1.2 0x00A19430 PC1.1 0x009F0830 PC1.0 0x009DF1D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E54 XB1.2.1 ? PC1.2 0x00B06E54 PC1.1 0x00AF0578 PC1.0 0x00AD94CC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fGrassDimmer("fGrassDimmer:BlurShaderHDR", 1.3f);

// INIT PC1.2.1 0x009DE320 XB1.2.1 ? PC1.2 0x009DE040 PC1.1 0x009A4780 PC1.0 0x0099DC00 XB1.0 ?.
// DEST PC1.2.1 0x00A19740 XB1.2.1 ? PC1.2 0x00A19460 PC1.1 0x009F0840 PC1.0 0x009DF1E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E5C XB1.2.1 ? PC1.2 0x00B06E5C PC1.1 0x00AF0618 PC1.0 0x00AD9568 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fUpperLUMClamp("fUpperLUMClamp:BlurShaderHDR", 1.0f);

// INIT PC1.2.1 0x009DE380 XB1.2.1 ? PC1.2 0x009DE0A0 PC1.1 0x009A47A0 PC1.0 0x0099DC20 XB1.0 ?.
// DEST PC1.2.1 0x00A19770 XB1.2.1 ? PC1.2 0x00A19490 PC1.1 0x009F0850 PC1.0 0x009DF1F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E64 XB1.2.1 ? PC1.2 0x00B06E64 PC1.1 0x00AF03D0 PC1.0 0x00AD9328 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fTargetLUM("fTargetLUM:BlurShaderHDR", 1.2f);

// INIT PC1.2.1 0x009DE3E0 XB1.2.1 ? PC1.2 0x009DE100 PC1.1 0x009A47C0 PC1.0 0x0099DC40 XB1.0 ?.
// DEST PC1.2.1 0x00A197A0 XB1.2.1 ? PC1.2 0x00A194C0 PC1.1 0x009F0860 PC1.0 0x009DF200 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E6C XB1.2.1 ? PC1.2 0x00B06E6C PC1.1 0x00AF04E8 PC1.0 0x00AD943C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iIniBlurPassesHDRInterior("iNumBlurpasses:BlurShaderHDRInterior", 1);

// INIT PC1.2.1 0x009DE440 XB1.2.1 ? PC1.2 0x009DE160 PC1.1 0x009A47E0 PC1.0 0x0099DC60 XB1.0 ?.
// DEST PC1.2.1 0x00A197D0 XB1.2.1 ? PC1.2 0x00A194F0 PC1.1 0x009F0870 PC1.0 0x009DF210 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E74 XB1.2.1 ? PC1.2 0x00B06E74 PC1.1 0x00AF05A0 PC1.0 0x00AD94F4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fIniBlurRadiusHDRInterior("fBlurRadius:BlurShaderHDRInterior", 7.0f);

// INIT PC1.2.1 0x009DE4A0 XB1.2.1 ? PC1.2 0x009DE1C0 PC1.1 0x009A4800 PC1.0 0x0099DC80 XB1.0 ?.
// DEST PC1.2.1 0x00A19800 XB1.2.1 ? PC1.2 0x00A19520 PC1.1 0x009F0880 PC1.0 0x009DF220 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E7C XB1.2.1 ? PC1.2 0x00B06E7C PC1.1 0x00AF0668 PC1.0 0x00AD95B4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fBrightClampInterior("fBrightClamp:BlurShaderHDRInterior", 0.225f);

// INIT PC1.2.1 0x009DE500 XB1.2.1 ? PC1.2 0x009DE220 PC1.1 0x009A4820 PC1.0 0x0099DCA0 XB1.0 ?.
// DEST PC1.2.1 0x00A19830 XB1.2.1 ? PC1.2 0x00A19550 PC1.1 0x009F0890 PC1.0 0x009DF230 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E84 XB1.2.1 ? PC1.2 0x00B06E84 PC1.1 0x00AF0568 PC1.0 0x00AD94BC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fBrightScaleInterior("fBrightScale:BlurShaderHDRInterior", 2.25f);

// INIT PC1.2.1 0x009DE560 XB1.2.1 ? PC1.2 0x009DE280 PC1.1 0x009A4840 PC1.0 0x0099DCC0 XB1.0 ?.
// DEST PC1.2.1 0x00A19860 XB1.2.1 ? PC1.2 0x00A19580 PC1.1 0x009F08A0 PC1.0 0x009DF240 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E8C XB1.2.1 ? PC1.2 0x00B06E8C PC1.1 0x00AF0478 PC1.0 0x00AD93D0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fEyeAdaptSpeedInterior("fEyeAdaptSpeed:BlurShaderHDRInterior", 0.5f);

// INIT PC1.2.1 0x009DE5C0 XB1.2.1 ? PC1.2 0x009DE2E0 PC1.1 0x009A4860 PC1.0 0x0099DCE0 XB1.0 ?.
// DEST PC1.2.1 0x00A19890 XB1.2.1 ? PC1.2 0x00A195B0 PC1.1 0x009F08B0 PC1.0 0x009DF250 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E94 XB1.2.1 ? PC1.2 0x00B06E94 PC1.1 0x00AF0654 PC1.0 0x00AD95A4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fEmissiveHDRMultInterior("fEmissiveHDRMult:BlurShaderHDRInterior", 1.0f);

// INIT PC1.2.1 0x009DE620 XB1.2.1 ? PC1.2 0x009DE340 PC1.1 0x009A4880 PC1.0 0x0099DD00 XB1.0 ?.
// DEST PC1.2.1 0x00A198C0 XB1.2.1 ? PC1.2 0x00A195E0 PC1.1 0x009F08C0 PC1.0 0x009DF260 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06E9C XB1.2.1 ? PC1.2 0x00B06E9C PC1.1 0x00AF0370 PC1.0 0x00AD92C8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fUpperLUMClampInterior("fUpperLUMClamp:BlurShaderHDRInterior", 1.0f);

// INIT PC1.2.1 0x009DE680 XB1.2.1 ? PC1.2 0x009DE3A0 PC1.1 0x009A48A0 PC1.0 0x0099DD20 XB1.0 ?.
// DEST PC1.2.1 0x00A198F0 XB1.2.1 ? PC1.2 0x00A19610 PC1.1 0x009F08D0 PC1.0 0x009DF270 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06EA4 XB1.2.1 ? PC1.2 0x00B06EA4 PC1.1 0x00AF0424 PC1.0 0x00AD937C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fTargetLUMInterior("fTargetLUM:BlurShaderHDRInterior", 1.0f);

// INIT PC1.2.1 0x009DE6E0 XB1.2.1 ? PC1.2 0x009DE400 PC1.1 0x009A48C0 PC1.0 0x0099DD40 XB1.0 ?.
// DEST PC1.2.1 0x00A19920 XB1.2.1 ? PC1.2 0x00A19640 PC1.1 0x009F08E0 PC1.0 0x009DF280 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06EAC XB1.2.1 ? PC1.2 0x00B06EAC PC1.1 0x00AF0558 PC1.0 0x00AD94AC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fLightLODStartFade("fLightLOD1:Display", 1e+03f);

// INIT PC1.2.1 0x009DE740 XB1.2.1 ? PC1.2 0x009DE460 PC1.1 0x009A48E0 PC1.0 0x0099DD60 XB1.0 ?.
// DEST PC1.2.1 0x00A19950 XB1.2.1 ? PC1.2 0x00A19670 PC1.1 0x009F08F0 PC1.0 0x009DF290 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06EB4 XB1.2.1 ? PC1.2 0x00B06EB4 PC1.1 0x00AF0488 PC1.0 0x00AD93E0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fLightLODEnd("fLightLOD2:Display", 1.5e+03f);

// INIT PC1.2.1 0x009DE7A0 XB1.2.1 ? PC1.2 0x009DE4C0 PC1.1 0x009A4900 PC1.0 0x0099DD80 XB1.0 ?.
// DEST PC1.2.1 0x00A19980 XB1.2.1 ? PC1.2 0x00A196A0 PC1.1 0x009F0900 PC1.0 0x009DF2A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06EBC XB1.2.1 ? PC1.2 0x00B06EBC PC1.1 0x00AF0480 PC1.0 0x00AD93D8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fShadowLODStartFade("fShadowLOD1:Display", 2e+02f);

// INIT PC1.2.1 0x009DE800 XB1.2.1 ? PC1.2 0x009DE520 PC1.1 0x009A4920 PC1.0 0x0099DDA0 XB1.0 ?.
// DEST PC1.2.1 0x00A199B0 XB1.2.1 ? PC1.2 0x00A196D0 PC1.1 0x009F0910 PC1.0 0x009DF2B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06EC4 XB1.2.1 ? PC1.2 0x00B06EC4 PC1.1 0x00AF0390 PC1.0 0x00AD92E8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fShadowLODEnd("fShadowLOD2:Display", 4e+02f);

// INIT PC1.2.1 0x009DE860 XB1.2.1 ? PC1.2 0x009DE580 PC1.1 0x009A4940 PC1.0 0x0099DDC0 XB1.0 ?.
// DEST PC1.2.1 0x00A199E0 XB1.2.1 ? PC1.2 0x00A19700 PC1.1 0x009F0920 PC1.0 0x009DF2C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06ECC XB1.2.1 ? PC1.2 0x00B06ECC PC1.1 0x00AF0380 PC1.0 0x00AD92D8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fSpecularLODStartFade("fSpecularLOD1:Display", 5e+02f);

// INIT PC1.2.1 0x009DE8C0 XB1.2.1 ? PC1.2 0x009DE5E0 PC1.1 0x009A4960 PC1.0 0x0099DDE0 XB1.0 ?.
// DEST PC1.2.1 0x00A19A10 XB1.2.1 ? PC1.2 0x00A19730 PC1.1 0x009F0930 PC1.0 0x009DF2D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06ED4 XB1.2.1 ? PC1.2 0x00B06ED4 PC1.1 0x00AF06CC PC1.0 0x00AD961C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fSpecularLODEnd("fSpecularLOD2:Display", 8e+02f);

// INIT PC1.2.1 0x009DE920 XB1.2.1 ? PC1.2 0x009DE640 PC1.1 0x009A4980 PC1.0 0x0099DE00 XB1.0 ?.
// DEST PC1.2.1 0x00A19A40 XB1.2.1 ? PC1.2 0x00A19760 PC1.1 0x009F0940 PC1.0 0x009DF2E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06EDC XB1.2.1 ? PC1.2 0x00B06EDC PC1.1 0x00AF0468 PC1.0 0x00AD93C0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fEnvMapLODStartFade("fEnvMapLOD1:Display", 5e+02f);

// INIT PC1.2.1 0x009DE980 XB1.2.1 ? PC1.2 0x009DE6A0 PC1.1 0x009A49A0 PC1.0 0x0099DE20 XB1.0 ?.
// DEST PC1.2.1 0x00A19A70 XB1.2.1 ? PC1.2 0x00A19790 PC1.1 0x009F0950 PC1.0 0x009DF2F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06EE4 XB1.2.1 ? PC1.2 0x00B06EE4 PC1.1 0x00AF0598 PC1.0 0x00AD94EC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fEnvMapLODEnd("fEnvMapLOD2:Display", 8e+02f);

// INIT PC1.2.1 0x009DE9E0 XB1.2.1 ? PC1.2 0x009DE700 PC1.1 0x009A49C0 PC1.0 0x0099DE40 XB1.0 ?.
// DEST PC1.2.1 0x00A19AA0 XB1.2.1 ? PC1.2 0x00A197C0 PC1.1 0x009F0960 PC1.0 0x009DF300 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06EEC XB1.2.1 ? PC1.2 0x00B06EEC PC1.1 0x00AF0338 PC1.0 0x00AD9298 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fEyeEnvMapLODStartFade("fEyeEnvMapLOD1:Display", 1.3e+02f);

// INIT PC1.2.1 0x009DEA40 XB1.2.1 ? PC1.2 0x009DE760 PC1.1 0x009A49E0 PC1.0 0x0099DE60 XB1.0 ?.
// DEST PC1.2.1 0x00A19AD0 XB1.2.1 ? PC1.2 0x00A197F0 PC1.1 0x009F0970 PC1.0 0x009DF310 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06EF4 XB1.2.1 ? PC1.2 0x00B06EF4 PC1.1 0x00AF03A4 PC1.0 0x00AD92FC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fEyeEnvMapLODEnd("fEyeEnvMapLOD2:Display", 1.9e+02f);

// INIT PC1.2.1 0x009DEAA0 XB1.2.1 ? PC1.2 0x009DE7C0 PC1.1 0x009A4A00 PC1.0 0x0099DE80 XB1.0 ?.
// DEST PC1.2.1 0x00A19B00 XB1.2.1 ? PC1.2 0x00A19820 PC1.1 0x009F0980 PC1.0 0x009DF320 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06EFC XB1.2.1 ? PC1.2 0x00B06EFC PC1.1 0x00AF05E0 PC1.0 0x00AD9530 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iActorShadowCountExt("iActorShadowCountExt:Display", 2);

// INIT PC1.2.1 0x009DEB00 XB1.2.1 ? PC1.2 0x009DE820 PC1.1 0x009A4A20 PC1.0 0x0099DEA0 XB1.0 ?.
// DEST PC1.2.1 0x00A19B30 XB1.2.1 ? PC1.2 0x00A19850 PC1.1 0x009F0990 PC1.0 0x009DF330 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F04 XB1.2.1 ? PC1.2 0x00B06F04 PC1.1 0x00AF0340 PC1.0 0x00AD92A0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iActorShadowCountInt("iActorShadowCountInt:Display", 4);

// INIT PC1.2.1 0x009DEB60 XB1.2.1 ? PC1.2 0x009DE880 PC1.1 0x009A4A40 PC1.0 0x0099DEC0 XB1.0 ?.
// DEST PC1.2.1 0x00A19B60 XB1.2.1 ? PC1.2 0x00A19880 PC1.1 0x009F09A0 PC1.0 0x009DF340 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F0C XB1.2.1 ? PC1.2 0x00B06F0C PC1.1 0x00AF0580 PC1.0 0x00AD94D4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bActorSelfShadowing("bActorSelfShadowing:Display", false);

// INIT PC1.2.1 0x009DEBC0 XB1.2.1 ? PC1.2 0x009DE8E0 PC1.1 0x009A4A60 PC1.0 0x0099DEE0 XB1.0 ?.
// DEST PC1.2.1 0x00A19B90 XB1.2.1 ? PC1.2 0x00A198B0 PC1.1 0x009F09B0 PC1.0 0x009DF350 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F14 XB1.2.1 ? PC1.2 0x00B06F14 PC1.1 0x00AF0360 PC1.0 0x00AD92B8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bShadowsOnGrass("bShadowsOnGrass:Display", false);

// INIT PC1.2.1 0x009DEC20 XB1.2.1 ? PC1.2 0x009DE940 PC1.1 0x009A4A80 PC1.0 0x0099DF00 XB1.0 ?.
// DEST PC1.2.1 0x00A19BC0 XB1.2.1 ? PC1.2 0x00A198E0 PC1.1 0x009F09C0 PC1.0 0x009DF360 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F1C XB1.2.1 ? PC1.2 0x00B06F1C PC1.1 0x00AF069C PC1.0 0x00AD95EC XB1.0 ?. Name src: OR PDB
#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.2 change: 1.0/1.1 default shadow map resolution is 1024.
SettingT<INISettingCollection> Renderer::iShadowMapResolution("iShadowMapResolution:Display", 1024);
#else
SettingT<INISettingCollection> Renderer::iShadowMapResolution("iShadowMapResolution:Display", 256);
#endif

// INIT PC1.2.1 0x009DEC80 XB1.2.1 ? PC1.2 0x009DE9A0 PC1.1 0x009A4AA0 PC1.0 0x0099DF20 XB1.0 ?.
// DEST PC1.2.1 0x00A19BF0 XB1.2.1 ? PC1.2 0x00A19910 PC1.1 0x009F09D0 PC1.0 0x009DF370 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F24 XB1.2.1 ? PC1.2 0x00B06F24 PC1.1 0x00AF0378 PC1.0 0x00AD92D0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bAllowPartialPrecision("bAllowPartialPrecision:Display", true);

// INIT PC1.2.1 0x009DECE0 XB1.2.1 ? PC1.2 0x009DEA00 PC1.1 0x009A4AC0 PC1.0 0x0099DF40 XB1.0 ?.
// DEST PC1.2.1 0x00A19C20 XB1.2.1 ? PC1.2 0x00A19940 PC1.1 0x009F09E0 PC1.0 0x009DF380 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F2C XB1.2.1 ? PC1.2 0x00B06F2C PC1.1 0x00AF0608 PC1.0 0x00AD9558 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iShadowFilter("iShadowFilter:Display", 0);

// INIT PC1.2.1 0x009DED40 XB1.2.1 ? PC1.2 0x009DEA60 PC1.1 0x009A4AE0 PC1.0 0x0099DF60 XB1.0 ?.
// DEST PC1.2.1 0x00A19C50 XB1.2.1 ? PC1.2 0x00A19970 PC1.1 0x009F09F0 PC1.0 0x009DF390 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F34 XB1.2.1 ? PC1.2 0x00B06F34 PC1.1 0x00AF041C PC1.0 0x00AD9374 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::uVideoDeviceIdentifierPart1("uVideoDeviceIdentifierPart1:Display", (SInt32)0x00000000);

// INIT PC1.2.1 0x009DEDA0 XB1.2.1 ? PC1.2 0x009DEAC0 PC1.1 0x009A4B00 PC1.0 0x0099DF80 XB1.0 ?.
// DEST PC1.2.1 0x00A19C80 XB1.2.1 ? PC1.2 0x00A199A0 PC1.1 0x009F0A00 PC1.0 0x009DF3A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F3C XB1.2.1 ? PC1.2 0x00B06F3C PC1.1 0x00AF0628 PC1.0 0x00AD9578 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::uVideoDeviceIdentifierPart2("uVideoDeviceIdentifierPart2:Display", (SInt32)0x00000000);

// INIT PC1.2.1 0x009DEE00 XB1.2.1 ? PC1.2 0x009DEB20 PC1.1 0x009A4B20 PC1.0 0x0099DFA0 XB1.0 ?.
// DEST PC1.2.1 0x00A19CB0 XB1.2.1 ? PC1.2 0x00A199D0 PC1.1 0x009F0A10 PC1.0 0x009DF3B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F44 XB1.2.1 ? PC1.2 0x00B06F44 PC1.1 0x00AF0438 PC1.0 0x00AD9390 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::uVideoDeviceIdentifierPart3("uVideoDeviceIdentifierPart3:Display", (SInt32)0x00000000);

// INIT PC1.2.1 0x009DEE60 XB1.2.1 ? PC1.2 0x009DEB80 PC1.1 0x009A4B40 PC1.0 0x0099DFC0 XB1.0 ?.
// DEST PC1.2.1 0x00A19CE0 XB1.2.1 ? PC1.2 0x00A19A00 PC1.1 0x009F0A20 PC1.0 0x009DF3C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F4C XB1.2.1 ? PC1.2 0x00B06F4C PC1.1 0x00AF05F0 PC1.0 0x00AD9540 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::uVideoDeviceIdentifierPart4("uVideoDeviceIdentifierPart4:Display", (SInt32)0x00000000);

// INIT PC1.2.1 0x009DEEC0 XB1.2.1 ? PC1.2 0x009DEBE0 PC1.1 0x009A4B60 PC1.0 0x0099DFE0 XB1.0 ?.
// DEST PC1.2.1 0x00A19D10 XB1.2.1 ? PC1.2 0x00A19A30 PC1.1 0x009F0A30 PC1.0 0x009DF3D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F54 XB1.2.1 ? PC1.2 0x00B06F54 PC1.1 0x00AF06DC PC1.0 0x00AD962C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iLastHDRSetting("iLastHDRSetting", -1);

// INIT PC1.2.1 0x009DEF20 XB1.2.1 ? PC1.2 0x009DEC40 PC1.1 0x009A4B80 PC1.0 0x0099E000 XB1.0 ?.
// DEST PC1.2.1 0x00A19D40 XB1.2.1 ? PC1.2 0x00A19A60 PC1.1 0x009F0A40 PC1.0 0x009DF3E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F5C XB1.2.1 ? PC1.2 0x00B06F5C PC1.1 0x00AF0600 PC1.0 0x00AD9550 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bDecalsOnSkinnedGeometry("bDecalsOnSkinnedGeometry:Display", true);

// INIT PC1.2.1 0x009DEF80 XB1.2.1 ? PC1.2 0x009DECA0 PC1.1 0x009A4BA0 PC1.0 0x0099E020 XB1.0 ?.
// DEST PC1.2.1 0x00A19D70 XB1.2.1 ? PC1.2 0x00A19A90 PC1.1 0x009F0A50 PC1.0 0x009DF3F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F64 XB1.2.1 ? PC1.2 0x00B06F64 PC1.1 0x00AF03AC PC1.0 0x00AD9304 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fGamma("fGamma:Display", 1.0f);

// INIT PC1.2.1 0x009DEFE0 XB1.2.1 ? PC1.2 0x009DED00 PC1.1 0x009A4BC0 PC1.0 0x0099E040 XB1.0 ?.
// DEST PC1.2.1 0x00A19DA0 XB1.2.1 ? PC1.2 0x00A19AC0 PC1.1 0x009F0A60 PC1.0 0x009DF400 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F6C XB1.2.1 ? PC1.2 0x00B06F6C PC1.1 0x00AF0350 PC1.0 0x00AD92A8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iPresentInterval("iPresentInterval:Display", 1);

// INIT PC1.2.1 0x009DF040 XB1.2.1 ? PC1.2 0x009DED60 PC1.1 0x009A4BE0 PC1.0 0x0099E060 XB1.0 ?.
// DEST PC1.2.1 0x00A19DD0 XB1.2.1 ? PC1.2 0x00A19AF0 PC1.1 0x009F0A70 PC1.0 0x009DF410 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F74 XB1.2.1 ? PC1.2 0x00B06F74 PC1.1 0x00AF0588 PC1.0 0x00AD94DC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bCreateShaderPackage("bCreateShaderPackage:General", false);

// INIT PC1.2.1 0x009DF0A0 XB1.2.1 ? PC1.2 0x009DEDC0 PC1.1 0x009A4C00 PC1.0 0x0099E080 XB1.0 ?.
// DEST PC1.2.1 0x00A19E00 XB1.2.1 ? PC1.2 0x00A19B20 PC1.1 0x009F0A80 PC1.0 0x009DF420 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F7C XB1.2.1 ? PC1.2 0x00B06F7C PC1.1 0x00AF0460 PC1.0 0x00AD93B8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::fShadowFadeTime("fShadowFadeTime:Display", 1.0f);

// INIT PC1.2.1 0x009DF100 XB1.2.1 ? PC1.2 0x009DEE20 PC1.1 0x009A4C20 PC1.0 0x0099E0A0 XB1.0 ?.
// DEST PC1.2.1 0x00A19E30 XB1.2.1 ? PC1.2 0x00A19B50 PC1.1 0x009F0A90 PC1.0 0x009DF430 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F84 XB1.2.1 ? PC1.2 0x00B06F84 PC1.1 0x00AF0430 PC1.0 0x00AD9388 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bDynamicWindowReflections("bDynamicWindowReflections:Display", true);

#if OBLIVION_VERSION >= OBLIVION_1_1_425
// INIT PC1.2.1 0x009DF160 XB1.2.1 ? PC1.2 0x009DEE80 PC1.1 0x009A4C40 PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A19E60 XB1.2.1 ? PC1.2 0x00A19B80 PC1.1 0x009F0AA0 PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F8C XB1.2.1 ? PC1.2 0x00B06F8C PC1.1 0x00AF05C8 PC1.0 - XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::iMaxLandscapeTextures("iMaxLandscapeTextures:Display", 0);
#endif

#if OBLIVION_VERSION >= OBLIVION_1_1_425
// INIT PC1.2.1 0x009DF1C0 XB1.2.1 ? PC1.2 0x009DEEE0 PC1.1 0x009A4C60 PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A19E90 XB1.2.1 ? PC1.2 0x00A19BB0 PC1.1 0x009F0AB0 PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F94 XB1.2.1 ? PC1.2 0x00B06F94 PC1.1 0x00AF0348 PC1.0 - XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bFullBrightLighting("bFullBrightLighting:Display", 0);
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// INIT PC1.2.1 0x009DF220 XB1.2.1 ? PC1.2 0x009DEF40 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A19EC0 XB1.2.1 ? PC1.2 0x00A19BE0 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06F9C XB1.2.1 ? PC1.2 0x00B06F9C PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> Renderer::bLandscapeBlend("bLandscapeBlend:Display", 1);
#endif

// GLOBAL PC1.2.1 0x00B34FA0 XB1.2.1 ? PC1.2 0x00B34FA0 PC1.1 0x00AF01F8 PC1.0 0x00AD9158 XB1.0 ?. Name src: OR PDB
NiDX9Renderer::PresentationInterval Renderer::ePresentationInterval;
#ifdef XENON
// Xbox only: the loading screen keeps rendering from its own thread, sharing the D3D device with the main thread.
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A708DC PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> bSmoothLoadingFPS("bSmoothLoadingFPS:Display", 1);
#endif

// INIT PC1.2.1 0x009DF280 XB1.2.1 ? PC1.2 0x009DEFA0 PC1.1 0x009A4C80 PC1.0 0x0099E0C0 XB1.0 ?.
// DEST PC1.2.1 0x00A19EF0 XB1.2.1 ? PC1.2 0x00A19C10 PC1.1 0x009F0400 PC1.0 0x009DEDA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B350D8 XB1.2.1 0x82AF1E00 PC1.2 0x00B350D8 PC1.1 0x00AF049C PC1.0 0x00AD951C XB1.0 ?. Name src: OR PDB
NiPointer<NiDX9Renderer> Renderer::spRenderer;

// Last background color passed to the renderer.
// INIT PC1.2.1 0x009DF290 XB1.2.1 ? PC1.2 0x009DEFB0 PC1.1 0x009A4C90 PC1.0 0x0099E0D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B350DC XB1.2.1 ? PC1.2 0x00B350DC PC1.1 0x00AF03B4 PC1.0 0x00AD930C XB1.0 ?. Name src: OR PDB
NiColor Renderer::BackgroundColor = NiColor::BLACK;

// GLOBAL PC1.2.1 0x00B06C44 XB1.2.1 ? PC1.2 0x00B06C44 PC1.1 0x0000001C PC1.0 0x0000001C XB1.0 ?. Name src: OR PDB
UInt32 Renderer::iPixelShaderVersion = 259;

// GLOBAL PC1.2.1 0x00B06C48 XB1.2.1 ? PC1.2 0x00B06C48 PC1.1 0x00AC8700 PC1.0 0x00AB3100 XB1.0 ?. Name src: OR PDB
UInt32 Renderer::iVertexShaderVersion = 257;

// Whether a display mode is usable: 32-bit in the frame buffer format, of the screen size when asked in full screen.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821C68C0 PC1.2 - PC1.1 0x00490340 PC1.0 0x004906A0 XB1.0 ?.
inline bool Renderer::IsModeUsable(const NiDX9AdapterDesc::ModeDesc* apMode, bool abCheckDims)
{
    return apMode && (!abCheckDims || !Renderer::QFullScreen()
            || (Renderer::GetScreenWidth() == (SInt32)apMode->m_uiWidth && Renderer::GetScreenHeight() == (SInt32)apMode->m_uiHeight))
        && apMode->m_uiBPP >= 0x20 && (UInt32)apMode->m_eD3DFormat == FrameBufferFormatToD3D(Renderer::eFrameBufferFormat);
}

// Checks that the selected adapter has a display mode for the settings (of the screen size when asked) and the
// device caps the shaders need, recording the shader versions. The reason of a failure goes to the message
// buffer.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x004980D0 XB1.2.1 0x821C6628 PC1.2 0x00497F90 PC1.1 0x004908E0 PC1.0 0x00490C40 XB1.0 ?.
bool Renderer::ValidateSettings(bool abCheckDims)
{
    bool bResult = false;
    if (!Renderer::GetSystemDesc())
        Renderer::pSystemDesc = NiDX9Renderer::GetSystemDesc();
    if (Renderer::GetSystemDesc())
    {
    const NiDX9AdapterDesc* pAdapter = Renderer::GetAdapterDesc(Renderer::iAdapter.uValue.u);
    if (pAdapter)
    {
#ifndef XENON // no windowed mode on Xbox
    if (!Renderer::QFullScreen())
    {
        bResult = pAdapter->CanDeviceRenderWindowed(D3DDEVTYPE_HAL);
        if (!bResult)
        {
            Renderer::SetErrorString("Windowed mode not supported on this Adapter.");
            return bResult;
        }
    }
#endif
    bool bFound = false;
    for (UInt32 i = pAdapter->m_kModeList.GetSize(); i;)
    {
        bFound = Renderer::IsModeUsable(pAdapter->m_kModeList.GetAt(--i), abCheckDims);
        if (bFound)
            break;
    }
    if (!bFound)
        Renderer::SetErrorString("Desired render mode not found on Adapter.");
    if (!bFound)
        return bFound;
    bResult = false;
    const D3DCAPS9* pCaps = pAdapter->GetDeviceCaps(D3DDEVTYPE_HAL);
    if (pCaps && Renderer::QUseShaders())
    {
        bResult = (pCaps->DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) != 0;
        if (bResult)
        {
            UInt32 uiVertex = pCaps->VertexShaderVersion & 0xFFFF;
            bResult = uiVertex >= Renderer::GetVertexShaderVersion() && (pCaps->PixelShaderVersion & 0xFFFF) >= Renderer::GetPixelShaderVersion();
            if (!bResult)
                Renderer::SetErrorString("Pixel and Vertex Shader versions incorrect.  Requires a Geforce4 4400 or Radeon 8500 or better.");
            else
            {
                Renderer::iVertexShaderVersion = uiVertex;
                Renderer::iPixelShaderVersion = pCaps->PixelShaderVersion & 0xFFFF;
            }
        }
        else
            Renderer::SetErrorString("Hardware T&L required but not supported by Adapter.");
        Renderer::bNPatch = (Renderer::GetNPatchSegments() > 1) & ((pCaps->DevCaps & D3DDEVCAPS_NPATCHES) != 0);
        return bResult;
    }
    Renderer::iVertexShaderVersion = 0;
    Renderer::iPixelShaderVersion = 0;
    SelectShaderLevel(0, 0, Renderer::bForce1XShaders.uValue.b, 0, 0, 0);
    if (!Renderer::QUseShaders())
        return true;
    }
    else
        SetAdapterMessage("Bad Adapter Number or Adapter not found.");
    }
    else
        SetAdapterMessage("No D3D Device description found.");
    return bResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool MessageHandler::QYesToAll()
{
    return bYesToAll;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void MessageHandler::SetYesToAll(bool a)
{
    bYesToAll = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SInt32 Renderer::GetNPatchSegments()
{
    return iNPatchSegments.uValue.i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 Renderer::GetPixelShaderVersion()
{
    return iPixelShaderVersion;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 Renderer::GetVertexShaderVersion()
{
    return iVertexShaderVersion;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool Renderer::QUseShaders()
{
    return bUseShaders.uValue.b;
}
