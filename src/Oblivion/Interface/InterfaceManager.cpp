// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/InterfaceManager.cpp).
#include "BSShared/BSAssert.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks_Input.h"
#endif
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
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
#include "BSShader/BSShader.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSFurnitureMarker.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderAttributeDesc.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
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
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkdynamics/entity/hkRigidBody.h>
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
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/GamepadUI.h"
#include "Oblivion/Interface/PadKeyboardMenu.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/AudioMenu.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Menus/ClassMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/ControlsMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Dialogue/MenuTopic.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/EnchantmentMenu.h"
#include "Oblivion/Interface/Menus/GameplayMenu.h"
#include "Oblivion/Interface/Menus/GenericMenu.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/HUDSubtitleMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Misc/XNotifyListener.h"
#include "Oblivion/Interface/Menus/LevelUpMenu.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#include "Oblivion/Interface/Menus/LoadMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/MagicPopupMenu.h"
#include "Oblivion/Interface/Menus/MainMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/MessageMenu.h"
#include "Oblivion/Interface/Menus/NegotiateMenu.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Menus/PersuasionMenu.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SaveMenu.h"
#include "Oblivion/Interface/Menus/SigilStoneMenu.h"
#include "Oblivion/Interface/Menus/SkillsMenu.h"
#include "Oblivion/Interface/Menus/SleepWaitMenu.h"
#include "Oblivion/Interface/Menus/SpellMakingMenu.h"
#include "Oblivion/Interface/Menus/SpellPurchaseMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Menus/VideoDisplayMenu.h"
#include "Oblivion/Interface/Menus/VideoMenu.h"
#include "Oblivion/Interface/PauseMenu.h"
#include "Oblivion/Interface/QuantityMenu.h"
#include "Oblivion/Interface/TextEditMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Interface/TileRect.h"
#include "Oblivion/Interface/TileText.h"
#include "TESShared/Havok/ViewCaster.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/MoviePlayer.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "TESShared/GlobalFunc.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdarg.h>
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSScissorTriShape.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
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
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSemaphore.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/Renderer.h"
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
#include "TESShared/TESDescription.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESFurniture.h"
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
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESObjectDOOR.h"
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
#include "TESShared/TESSound.h"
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
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkWorldObject.h"
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkvisualize/type/hkColor.h>
#include "TESShared/TESKey.h"
#include "BSShader/MenuBGShader.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool InterfaceManager::IsShiftDown()
{
    return bShiftDown;
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FB220 XB1.2.1 ? PC1.2 0x009FAF40 PC1.1 0x009C91A0 PC1.0 0x009B96B0 XB1.0 ?.
// DEST PC1.2.1 0x00A24550 XB1.2.1 ? PC1.2 0x00A24270 PC1.1 0x009F9680 PC1.0 0x009E8000 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13580 XB1.2.1 0x82A74C44 PC1.2 0x00B13580 PC1.1 0x00AFAB08 PC1.0 0x00AE15B8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fXenonMenuMouseXYMult("fXenonMenuMouseXYMult:Controls", 0.0003f);
// INIT PC1.2.1 0x009FB280 XB1.2.1 ? PC1.2 0x009FAFA0 PC1.1 0x009C91C0 PC1.0 0x009B96D0 XB1.0 ?.
// DEST PC1.2.1 0x00A24580 XB1.2.1 ? PC1.2 0x00A242A0 PC1.1 0x009F9690 PC1.0 0x009E8010 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13588 XB1.2.1 0x82A74C4C PC1.2 0x00B13588 PC1.1 0x00AFAAB0 PC1.0 0x00AE1560 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iXenonMenuStickDeadZone("iXenonMenuStickDeadZone:Controls", 15000);
// INIT PC1.2.1 0x009FB2E0 XB1.2.1 ? PC1.2 0x009FB000 PC1.1 0x009C91E0 PC1.0 0x009B96F0 XB1.0 ?.
// DEST PC1.2.1 0x00A245B0 XB1.2.1 ? PC1.2 0x00A242D0 PC1.1 0x009F96A0 PC1.0 0x009E8020 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13590 XB1.2.1 ? PC1.2 0x00B13590 PC1.1 0x00AFAAA8 PC1.0 0x00AE1558 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fXenonMenuStickSpeed("fXenonMenuStickSpeed:Controls", 3e+02f);
// INIT PC1.2.1 0x009FB340 XB1.2.1 ? PC1.2 0x009FB060 PC1.1 0x009C9200 PC1.0 0x009B9710 XB1.0 ?.
// DEST PC1.2.1 0x00A245E0 XB1.2.1 ? PC1.2 0x00A24300 PC1.1 0x009F96B0 PC1.0 0x009E8030 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13598 XB1.2.1 ? PC1.2 0x00B13598 PC1.1 0x00AFAA50 PC1.0 0x00AE1500 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fXenonMenuDpadRepeatSpeed("fXenonMenuDpadRepeatSpeed:Controls", 3e+02f);
// INIT PC1.2.1 0x009FB3A0 XB1.2.1 ? PC1.2 0x009FB0C0 PC1.1 0x009C9220 PC1.0 0x009B9730 XB1.0 ?.
// DEST PC1.2.1 0x00A24610 XB1.2.1 ? PC1.2 0x00A24330 PC1.1 0x009F96C0 PC1.0 0x009E8040 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B135A0 XB1.2.1 ? PC1.2 0x00B135A0 PC1.1 0x00AFAA98 PC1.0 0x00AE1548 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fActivatePickSphereRadius("fActivatePickSphereRadius:Interface", 16.0f);
// INIT PC1.2.1 0x009FB400 XB1.2.1 ? PC1.2 0x009FB120 PC1.1 0x009C9240 PC1.0 0x009B9750 XB1.0 ?.
// DEST PC1.2.1 0x00A24640 XB1.2.1 ? PC1.2 0x00A24360 PC1.1 0x009F96D0 PC1.0 0x009E8050 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B135A8 XB1.2.1 ? PC1.2 0x00B135A8 PC1.1 0x00AFAAB8 PC1.0 0x00AE1568 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bActivatePickUseGamebryoPick("bActivatePickUseGamebryoPick:Interface", false);
// INIT PC1.2.1 0x009FB460 XB1.2.1 ? PC1.2 0x009FB180 PC1.1 0x009C9260 PC1.0 0x009B9770 XB1.0 ?.
// DEST PC1.2.1 0x00A24670 XB1.2.1 ? PC1.2 0x00A24390 PC1.1 0x009F96E0 PC1.0 0x009E8060 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B135B0 XB1.2.1 ? PC1.2 0x00B135B0 PC1.1 0x00AFAA84 PC1.0 0x00AE1534 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fKeyRepeatTime("fKeyRepeatTime:Interface", 5e+02f);
// INIT PC1.2.1 0x009FB4C0 XB1.2.1 ? PC1.2 0x009FB1E0 PC1.1 0x009C9280 PC1.0 0x009B9790 XB1.0 ?.
// DEST PC1.2.1 0x00A246A0 XB1.2.1 ? PC1.2 0x00A243C0 PC1.1 0x009F96F0 PC1.0 0x009E8070 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B135B8 XB1.2.1 ? PC1.2 0x00B135B8 PC1.1 0x00AFAAE8 PC1.0 0x00AE1598 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fKeyRepeatInterval("fKeyRepeatInterval:Interface", 5e+01f);
// INIT PC1.2.1 0x009FB520 XB1.2.1 ? PC1.2 0x009FB240 PC1.1 0x009C92A0 PC1.0 0x009B97B0 XB1.0 ?.
// DEST PC1.2.1 0x00A246D0 XB1.2.1 ? PC1.2 0x00A243F0 PC1.1 0x009F9700 PC1.0 0x009E8080 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B135C0 XB1.2.1 ? PC1.2 0x00B135C0 PC1.1 0x00AFAAC0 PC1.0 0x00AE1570 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bAllowConsole("bAllowConsole:Interface", true);
// INIT PC1.2.1 0x009FB580 XB1.2.1 ? PC1.2 0x009FB2A0 PC1.1 0x009C92C0 PC1.0 0x009B97D0 XB1.0 ?.
// DEST PC1.2.1 0x00A24700 XB1.2.1 ? PC1.2 0x00A24420 PC1.1 0x009F9710 PC1.0 0x009E8090 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B135C8 XB1.2.1 ? PC1.2 0x00B135C8 PC1.1 0x00AFAA8C PC1.0 0x00AE153C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fMenuPlayerLightAmbientRed("fMenuPlayerLightAmbientRed:Interface", 0.25f);
// INIT PC1.2.1 0x009FB5E0 XB1.2.1 ? PC1.2 0x009FB300 PC1.1 0x009C92E0 PC1.0 0x009B97F0 XB1.0 ?.
// DEST PC1.2.1 0x00A24730 XB1.2.1 ? PC1.2 0x00A24450 PC1.1 0x009F9720 PC1.0 0x009E80A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B135D0 XB1.2.1 ? PC1.2 0x00B135D0 PC1.1 0x00AFAAA0 PC1.0 0x00AE1550 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fMenuPlayerLightAmbientGreen("fMenuPlayerLightAmbientGreen:Interface", 0.25f);
// INIT PC1.2.1 0x009FB640 XB1.2.1 ? PC1.2 0x009FB360 PC1.1 0x009C9300 PC1.0 0x009B9810 XB1.0 ?.
// DEST PC1.2.1 0x00A24760 XB1.2.1 ? PC1.2 0x00A24480 PC1.1 0x009F9730 PC1.0 0x009E80B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B135D8 XB1.2.1 ? PC1.2 0x00B135D8 PC1.1 0x00AFAAF8 PC1.0 0x00AE15A8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fMenuPlayerLightAmbientBlue("fMenuPlayerLightAmbientBlue:Interface", 0.25f);
// INIT PC1.2.1 0x009FB6A0 XB1.2.1 ? PC1.2 0x009FB3C0 PC1.1 0x009C9320 PC1.0 0x009B9830 XB1.0 ?.
// DEST PC1.2.1 0x00A24790 XB1.2.1 ? PC1.2 0x00A244B0 PC1.1 0x009F9740 PC1.0 0x009E80C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B135E0 XB1.2.1 ? PC1.2 0x00B135E0 PC1.1 0x00AFAA74 PC1.0 0x00AE1524 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fMenuPlayerLightDiffuseRed("fMenuPlayerLightDiffuseRed:Interface", 0.8f);
// INIT PC1.2.1 0x009FB700 XB1.2.1 ? PC1.2 0x009FB420 PC1.1 0x009C9340 PC1.0 0x009B9850 XB1.0 ?.
// DEST PC1.2.1 0x00A247C0 XB1.2.1 ? PC1.2 0x00A244E0 PC1.1 0x009F9750 PC1.0 0x009E80D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B135E8 XB1.2.1 ? PC1.2 0x00B135E8 PC1.1 0x00AFAAD0 PC1.0 0x00AE1580 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fMenuPlayerLightDiffuseGreen("fMenuPlayerLightDiffuseGreen:Interface", 0.8f);
// INIT PC1.2.1 0x009FB760 XB1.2.1 ? PC1.2 0x009FB480 PC1.1 0x009C9360 PC1.0 0x009B9870 XB1.0 ?.
// DEST PC1.2.1 0x00A247F0 XB1.2.1 ? PC1.2 0x00A24510 PC1.1 0x009F9760 PC1.0 0x009E80E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B135F0 XB1.2.1 ? PC1.2 0x00B135F0 PC1.1 0x00AFAA48 PC1.0 0x00AE14F8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fMenuPlayerLightDiffuseBlue("fMenuPlayerLightDiffuseBlue:Interface", 0.8f);
// INIT PC1.2.1 0x009FB7C0 XB1.2.1 ? PC1.2 0x009FB4E0 PC1.1 0x009C9380 PC1.0 0x009B9890 XB1.0 ?.
// DEST PC1.2.1 0x00A24820 XB1.2.1 ? PC1.2 0x00A24540 PC1.1 0x009F9770 PC1.0 0x009E80F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B135F8 XB1.2.1 ? PC1.2 0x00B135F8 PC1.1 0x00AFAB10 PC1.0 0x00AE15C0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iSafeZoneX("iSafeZoneX:Interface", 20);
// INIT PC1.2.1 0x009FB820 XB1.2.1 ? PC1.2 0x009FB540 PC1.1 0x009C93A0 PC1.0 0x009B98B0 XB1.0 ?.
// DEST PC1.2.1 0x00A24850 XB1.2.1 ? PC1.2 0x00A24570 PC1.1 0x009F9780 PC1.0 0x009E8100 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13600 XB1.2.1 ? PC1.2 0x00B13600 PC1.1 0x00AFAB00 PC1.0 0x00AE15B0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iSafeZoneY("iSafeZoneY:Interface", 20);
// INIT PC1.2.1 0x009FB880 XB1.2.1 ? PC1.2 0x009FB5A0 PC1.1 0x009C93C0 PC1.0 0x009B98D0 XB1.0 ?.
// DEST PC1.2.1 0x00A24880 XB1.2.1 ? PC1.2 0x00A245A0 PC1.1 0x009F9790 PC1.0 0x009E8110 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13608 XB1.2.1 ? PC1.2 0x00B13608 PC1.1 0x00AFAADC PC1.0 0x00AE158C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iSafeZoneXWide("iSafeZoneXWide:Interface", 20);
// INIT PC1.2.1 0x009FB8E0 XB1.2.1 ? PC1.2 0x009FB600 PC1.1 0x009C93E0 PC1.0 0x009B98F0 XB1.0 ?.
// DEST PC1.2.1 0x00A248B0 XB1.2.1 ? PC1.2 0x00A245D0 PC1.1 0x009F97A0 PC1.0 0x009E8120 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13610 XB1.2.1 ? PC1.2 0x00B13610 PC1.1 0x00AFAB28 PC1.0 0x00AE15D8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iSafeZoneYWide("iSafeZoneYWide:Interface", 20);
// INIT PC1.2.1 0x009FB940 XB1.2.1 ? PC1.2 0x009FB660 PC1.1 0x009C9400 PC1.0 0x009B9910 XB1.0 ?.
// DEST PC1.2.1 0x00A248E0 XB1.2.1 ? PC1.2 0x00A24600 PC1.1 0x009F97B0 PC1.0 0x009E8130 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13618 XB1.2.1 ? PC1.2 0x00B13618 PC1.1 0x00AFAAC8 PC1.0 0x00AE1578 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fXenonMenuStickSpeedMaxMod("fXenonMenuStickSpeedMaxMod:Controls", 5.0f);

extern SettingT<GameSettingCollection> fNoticeTextTimePerCharacter;

// Form by editor ID.
// GLOBAL PC1.2.1 0x00B38B10 XB1.2.1 ? PC1.2 0x00B38B10 PC1.1 0x00AF7A7C PC1.0 0x00ADF960 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sGetAllConfiscatedItems;

// Opens the loading menu.

// Whether a menu is open.

// Menu hide helpers.

// Set while the world map tiles are being preloaded.

// GLOBAL PC1.2.1 0x00B02E1C XB1.2.1 ? PC1.2 0x00B02E1C PC1.1 0x00AEAB54 PC1.0 0x00AD5244 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextTopBottomOffset;

// Saved message button.

// Whether the loading thread is still running.

extern SettingT<GameSettingCollection> fDefaultNoticeTextDisplayTime;

// GLOBAL PC1.2.1 0x00B42D54 XB1.2.1 0x82A87924 PC1.2 0x00B9E894 PC1.1 0x00B69214 PC1.0 0x00B4F594 XB1.0 ?. Name src: inferred
bool g_bMenuBGActive;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057CFE0 XB1.2.1 0x822DE770 PC1.2 0x0057CED0 PC1.1 0x005706D0 PC1.0 0x005708E0 XB1.0 ?.
SInt32 InterfaceManager::PopFromEnterStack(SInt32 aiID, bool abForceRemoval)
{
    SInt32 iMaxMenu = 1001;
    while (true)
    {
        if (!iEnterStack[0])
            return -1;
        if (!abForceRemoval)
        {
            bool bfound = false;
            SInt32 i;
            for (i = 0; i < 10; i++)
            {
                if (bfound && iEnterStack[i] > iMaxMenu)
                    break;
                if (iEnterStack[i] == aiID)
                    bfound = true;
            }
            if (bfound)
            {
            }
            else
                return -1;
            if (i < 10 && aiID != 3)
                return -2;
        }
        SInt32 i = 0;
        SInt32* pDst = iEnterStack;
        SInt32* pSrc = iEnterStack;
        for (; i < 10; i++, pDst++, pSrc++)
        {
            if (*pDst == aiID)
                pSrc++;
            if (!(*pDst = *pSrc))
                break;
        }
        if (iEnterStack[0] != 3 || iEnterStack[1])
        {
            if (i > 0)
            {
                if (i == 1 && (iEnterStack[0] == 0x3F3 || iEnterStack[0] == iMaxMenu))
                    g_bMenuBGActive = true;
                return iEnterStack[i - 1];
            }
            if (aiID == 1)
                Interface::HideMenus();
            cMenuMode = 4;
            bool bActive = aiID != 0x3F3 && aiID != iMaxMenu;
            g_bMenuBGActive = bActive;
            return 0;
        }
        if (MenuConsole::Instance(false))
            MenuConsole::Instance(true)->ToggleVisible();
        abForceRemoval = false;
        aiID = 3;
    }
    return -1;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057D240 XB1.2.1 0x822E0310 PC1.2 0x0057D130 PC1.1 0x00570CD0 PC1.0 0x00570EE0 XB1.0 ?.
bool InterfaceManager::TileIsAcceptingEvents(Tile* pTile)
{
    Tile* pTopTile = (Tile*)Tile::GetMenuByClass(GetEnterStackTop());
    if (pTopTile)
    {
        SInt32 iType = (SInt32)pTopTile->GetFloat(Tile::eStackingType);
        if (iType == 0x66 || iType == 0x1776)
        {
            if (pTile->GetMenu() != pTopTile->GetMenu())
                return false;
        }
    }
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057D640 XB1.2.1 0x822DE608 PC1.2 0x0057D570 PC1.1 0x00570560 PC1.0 0x00570770 XB1.0 ?.
SInt32 InterfaceManager::AddToEnterStack(SInt32 aiID)
{
    SInt32 a;
    if (aiID == 3)
    {
        SInt32 itemp1 = iEnterStack[0];
        iEnterStack[0] = 3;
        for (a = 1; a < 9; a++)
        {
            SInt32 itemp2 = iEnterStack[a];
            iEnterStack[a] = itemp1;
            itemp1 = itemp2;
            if (!itemp2)
                break;
        }
        if (a == 9)
            Warning("### Menu Stack Size is too small - a menu may have been lost");
        else if (a == 1)
        {
            cMenuMode = 3;
            g_bMenuBGActive = true;
        }
        return a;
    }
    for (a = 0; a < 10; a++)
    {
        if (!iEnterStack[a])
            break;
    }
    if (a >= 10)
        return -1;
    iEnterStack[a] = aiID;
    if (a == 0)
    {
        this->cMenuMode = 3;
        if (aiID != 0x3F3 && aiID != 0x3E9)
            g_bMenuBGActive = true;
    }
    else if (a == 1 && (iEnterStack[0] == 0x3F3 || iEnterStack[0] == 0x3E9))
        g_bMenuBGActive = true;
    return a;
}


// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline MenuManager::MenuManager()
{
    Menu::xMenuList.SetSize(0x33);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057DA90 XB1.2.1 0x822DFBD0 PC1.2 0x0057D9C0 PC1.1 0x00572280 PC1.0 0x00572450 XB1.0 ?.
Tile* InterfaceManager::ScanForMaxFocus(SInt32& aiMaxFocus, Tile* apTarget)
{
    SInt32 imax_focus = aiMaxFocus;
    Tile* pbest_match = 0;
    SInt32 imin_index = 0x7FFFFFFF;
    aiMaxFocus = 0x80000000;
    SInt32 ifocus = 0x80000000;
    if (!apTarget)
    {
        Menu* pmenu = MenuManager::Instance(true)->GetFrontmostMenu();
        if (!pmenu || ((apTarget = pmenu->GetMenuTile())->GetType() == 0x389 && apTarget->GetMenu()->xFadeState != Menu::FADE_SHOWN
                && apTarget->GetMenu()->xFadeState != Menu::FADING_IN))
            return 0;
    }
    if (apTarget->GetFloat(Tile::eVisible) == 1.0f)
        return 0;
    else
    {
        NiTListItem<Tile*>* elem = apTarget->xChildren.m_pkHead;
        while (elem)
        {
            Tile* pChild = apTarget->xChildren.GetNext(elem);
            ifocus = 0x80000000;
            Tile* ptile = ScanForMaxFocus(ifocus, pChild);
            if (ptile)
            {
                if (ifocus > imax_focus)
                {
                    imax_focus = ifocus;
                    pbest_match = ptile;
                }
                else if (ifocus == imax_focus)
                {
                    Tile::Value* pvalue = ptile->GetValue(Tile::eListIndex);
                    if (pvalue && (SInt32)pvalue->fValue < imin_index)
                    {
                        imin_index = (SInt32)pvalue->fValue;
                        pbest_match = ptile;
                    }
                }
            }
        }
        if (apTarget->GetFloat(Tile::eTarget) == 2.0f && apTarget->GetFloat(Tile::eVisible) != 1.0f)
        {
            Tile::Value* pFocus = apTarget->GetValue(Tile::eXDefault);
            if (pFocus)
            {
                ifocus = (SInt32)pFocus->fValue;
                if (ifocus > imax_focus)
                {
                    imax_focus = ifocus;
                    pbest_match = apTarget;
                }
                else if (ifocus == imax_focus)
                {
                    Tile::Value* pOrder = apTarget->GetValue(Tile::eListIndex);
                    if (pOrder && (SInt32)pOrder->fValue < imin_index)
                        pbest_match = apTarget;
                }
            }
        }
        aiMaxFocus = imax_focus;
        return pbest_match;
    }
}

#include "TESShared/BSTimer.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057DC30 XB1.2.1 ? PC1.2 0x0057DB60 PC1.1 0x00570B60 PC1.0 0x00570D70 XB1.0 ?.
void InterfaceManager::SetRepeatingKey(SInt32 aiKey)
{
    uKeyDownTime = appTimer.GetTime();
    uKeyRepeatStartTime = 0;
    iRepeatingKey = aiKey;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0057F7A0 XB1.2.1 ? PC1.2 0x0057F6F0 PC1.1 0x00571E80 PC1.0 0x00572050 XB1.0 ?.
SInt32 InterfaceManager::GetChar(KEY_EVENT_TYPE aiEventType, SInt32 aikey)
{
    UInt32 uiResult = 0;
    if (aiEventType == KEY_EVENT_UP)
    {
        if (aikey == 0x2A || aikey == 0x36)
        {
            iModifierKeys &= 0xFFFB;
            bShiftDown = 0;
        }
        else if (aikey == 0x38 || aikey == 0xB8)
            this->iModifierKeys &= 0xFFFE;
        else if (aikey == 0x1D || aikey == 0x9D)
            this->iModifierKeys &= 0xFFFD;
        SetRepeatingKey(0);
    }
    else if (aiEventType == KEY_EVENT_DOWN)
    {
        Controls* pInput = appMain->GetControls();
        SInt32 iChar = pInput->TranslateKeystroke(aikey, bShiftDown);
        if (iChar == 0x1B)
            uiResult = 0;
        else if (iChar == 8)
        {
            uiResult = 0x80000000;
            SetRepeatingKey(uiResult);
        }
        else if (iChar == '|')
            uiResult = 0;
        else if (iChar == 0xD)
            uiResult = 0x80000008;
        else if (aikey == 0x2A || aikey == 0x36)
        {
            this->iModifierKeys |= 4;
            bShiftDown = true;
        }
        else if (aikey == 0x38 || aikey == 0xB8)
            this->iModifierKeys |= 1;
        else if (aikey == 0x1D || aikey == 0x9D)
            this->iModifierKeys |= 2;
        else if (aikey == 0xCB)
        {
            uiResult = 0x80000001;
            SetRepeatingKey(uiResult);
        }
        else if (aikey == 0xCD)
        {
            uiResult = 0x80000002;
            SetRepeatingKey(uiResult);
        }
        else if (aikey == 0xC8)
            uiResult = 0x80000003;
        else if (aikey == 0xD0)
            uiResult = 0x80000004;
        else if (aikey == 0xC7)
            uiResult = 0x80000005;
        else if (aikey == 0xCF)
            uiResult = 0x80000006;
        else if (aikey == 0xD1)
            uiResult = 0x8000000A;
        else if (aikey == 0xC9)
            uiResult = 0x80000009;
        else if (aikey == 0xD3)
        {
            uiResult = 0x80000007;
            SetRepeatingKey(uiResult);
        }
        else
            uiResult = iChar;
    }
    return uiResult;
}

// Values of the fKeyRepeatTime:Interface and fKeyRepeatInterval:Interface INI settings.
// GLOBAL PC1.2.1 0x00B135B0 XB1.2.1 ? PC1.2 0x00B135B0 PC1.1 0x00AFAA84 PC1.0 0x00AE1534 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fKeyRepeatTime;
// GLOBAL PC1.2.1 0x00B135B8 XB1.2.1 ? PC1.2 0x00B135B8 PC1.1 0x00AFAAE8 PC1.0 0x00AE1598 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fKeyRepeatInterval;

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0057DC60 XB1.2.1 ? PC1.2 0x0057DB90 PC1.1 0x00570B90 PC1.0 0x00570DA0 XB1.0 ?.
SInt32 InterfaceManager::GetRepeatingKey(float afSpeedMod)
{
    UInt32 uiNow = appTimer.GetTime();
    if (!(fKeyRepeatTime.uValue.f < 0.0f))
    {
        if ((iRepeatingKey == 0x80000001 && !appMain->GetControls()->GetKeyboardButton(0xCB, 0))
            || (this->iRepeatingKey == 0x80000002 && !appMain->GetControls()->GetKeyboardButton(0xCD, 0))
            || (this->iRepeatingKey == 0x80000003 && !appMain->GetControls()->GetKeyboardButton(0xC8, 0))
            || (this->iRepeatingKey == 0x80000004 && !appMain->GetControls()->GetKeyboardButton(0xD0, 0)))
        {
            this->iRepeatingKey = 0;
            return 0;
        }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (!uKeyRepeatStartTime)
        {
            if ((float)(uiNow - uKeyDownTime) < fKeyRepeatTime.uValue.f)
                return 0;
        }
        else if ((float)(uiNow - this->uKeyRepeatStartTime) < fKeyRepeatInterval.uValue.f / afSpeedMod)
            return 0;
        this->uKeyRepeatStartTime = uiNow;
        return this->iRepeatingKey;
#else
        if (!(!uKeyRepeatStartTime ? (float)(uiNow - uKeyDownTime) < fKeyRepeatTime.uValue.f
                     : (float)(uiNow - this->uKeyRepeatStartTime) < fKeyRepeatInterval.uValue.f / afSpeedMod))
        {
            this->uKeyRepeatStartTime = uiNow;
            return this->iRepeatingKey;
        }
#endif
    }
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057E150 XB1.2.1 0x822E0B78 PC1.2 0x0057E080 PC1.1 0x00570DC0 PC1.0 0x00570FD0 XB1.0 ?.
void InterfaceManager::PreLoadMenus()
{
    if (pPlayer && bFirstChanceLoad && !pDataHandler->GetSaveLoad())
    {
        Tile::bLoadHiddensAnyway = true;
        char cmode = cMenuMode;
        LoadingMenu::ChaseBarUpdate(0);
        Tile* pmenutile = Interface::CreateStatsMenu();
        LoadingMenu::ChaseBarUpdate(0);
        if (pmenutile)
            pmenutile->Set(Tile::eVisible, 1.0f);
        pmenutile = Interface::CreateInventoryMenu();
        LoadingMenu::ChaseBarUpdate(0);
        if (pmenutile)
            pmenutile->Set(Tile::eVisible, 1.0f);
        pmenutile = Interface::CreateMagicMenu();
        LoadingMenu::ChaseBarUpdate(0);
        if (pmenutile)
            pmenutile->Set(Tile::eVisible, 1.0f);
        pmenutile = Interface::CreateMapMenu();
        LoadingMenu::ChaseBarUpdate(0);
        if (pmenutile)
            pmenutile->Set(Tile::eVisible, 1.0f);
        QuickKeysMenu::Create();
        LoadingMenu::ChaseBarUpdate(0);
        Tile::bLoadHiddensAnyway = false;
        this->cMenuMode = cmode;
        this->bFirstChanceLoad = 0;
        LoadingMenu::ChaseBarUpdate(0);
    }
}

#define FADE_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define FADE_MAX(a, b) (((a) > (b)) ? (a) : (b))

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057EA20 XB1.2.1 0x822DD398 PC1.2 0x0057E970 PC1.1 0x00571610 PC1.0 0x005717E0 XB1.0 ?.
void InterfaceManager::RecursiveFade(NiAVObject* apObject, float afAmount, float afLastAlpha)
{
    if (!apObject)
        return;
    NiNode* pnode = apObject->IsNode();
    NiMaterialProperty* pmaterial = (NiMaterialProperty*)apObject->GetProperty(NiProperty::MATERIAL);
    Tile* ptile = Tile::GetTileFromNode(pnode);
    if (!ptile && pnode)
        ptile = Tile::GetTileFromNode(pnode->GetParent());
    float ilast_alpha = afLastAlpha;
    if (ptile)
    {
        if (ptile->GetFloat(Tile::eDisableFade) == 2.0f)
        {
            if (fabs(afAmount) < 1.0f)
                ptile->Set(Tile::eVisible, 1.0f);
            else
                ptile->Set(Tile::eVisible, 2.0f);
            return;
        }
        ilast_alpha = ptile->GetFloat(Tile::eAlpha) / 255.0f;
    }
    NiTriShape* ptri = (NiTriShape*)NiObject::DynamicCast(&NiTriShape::ms_RTTI, apObject);
    NiColorA* pcolors;
    if (ptri && (pcolors = ptri->GetModelData()->GetColors()) != 0)
    {
        SInt32 a = ptri->GetModelData()->GetVertexCount();
        for (SInt32 i = 0; i < a; i++)
        {
            if (fabs(afAmount) < 0.0001f)
                pcolors[i].a = 0.0f;
            else
                pcolors[i].a = FADE_MAX(0.0f, FADE_MIN(ilast_alpha * afAmount, ilast_alpha));
        }
        ptri->GetModelData()->MarkAsChanged(4);
    }
    else if (pmaterial)
    {
        if (fabs(afAmount) < 0.0001f)
            pmaterial->SetAlpha(0.0f);
        else
            pmaterial->SetAlpha(FADE_MAX(0.0f, FADE_MIN(ilast_alpha * afAmount, ilast_alpha)));
    }
    if (pnode)
    {
        if (ptile && ptile->GetFloat(Tile::eID) == 9000.0f)
            return;
        for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
        {
            NiAVObject* pChild = pnode->GetAt(i);
            RecursiveFade(pChild, afAmount, ilast_alpha);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057ECB0 XB1.2.1 0x822DDC80 PC1.2 0x0057EC00 PC1.1 0x00571880 PC1.0 0x00571A50 XB1.0 ?.
void InterfaceManager::ReturnPlayerModel()
{
    pPlayer3D->DetachChild(pPlayer->spInventoryPC);
    this->pPlayer3D->SetAppCulled(true);
    pPlayer->CloneInventory3D(false);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057CF60 XB1.2.1 ? PC1.2 0x0057CE50 PC1.1 0x00570650 PC1.0 0x00570860 XB1.0 ?.
SInt32 InterfaceManager::GetEnterStackTop()
{
    SInt32 a;
    for (a = 0; a < 10; a++)
    {
        if (!iEnterStack[a])
            break;
    }
    if (a >= 10)
        return iEnterStack[9];
    if (a == 0)
        return 0;
    return iEnterStack[a - 1];
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057CFA0 XB1.2.1 ? PC1.2 0x0057CE90 PC1.1 0x00570690 PC1.0 0x005708A0 XB1.0 ?.
SInt32 InterfaceManager::GetEnterStack(SInt32 aiIndex)
{
    return iEnterStack[aiIndex];
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057CFB0 XB1.2.1 ? PC1.2 0x0057CEA0 PC1.1 0x005706A0 PC1.0 0x005708B0 XB1.0 ?.
bool InterfaceManager::IsMenuInStack(UInt32 aiMenuID)
{
    for (UInt32 i = 0; i < 10; i++)
    {
        if (GetEnterStack(i) == aiMenuID)
            return true;
    }
    return false;
}

InterfaceManager* InterfaceManager::pInstance;

#ifdef VIBLIVION
Tile* InterfaceManager::spPickedTile = 0;
SettingT<INISettingCollection> iUIScale("iUIScale:Display", 100);

// The retail canvas: 960 units tall (1280 wide when the screen is taller than wide).
static void BaseCanvas(float& afWidth, float& afHeight)
{
    float fW = (float)Renderer::GetScreenWidth(), fH = (float)Renderer::GetScreenHeight();
    afWidth = fW > fH ? fW / fH * 960.0f : 1280.0f;
    afHeight = fH > fW ? fH / fW * 1280.0f : 960.0f;
}

float InterfaceManager::QUIScale()
{
    return (iUIScale.uValue.i < 75 ? 75 : iUIScale.uValue.i > 150 ? 150 : iUIScale.uValue.i) / 100.0f;
}

float InterfaceManager::QMenuFit(Tile* apTile)
{
    if (QUIScale() <= 1.0f)
        return 1.0f;
    InterfaceManager* pManager = InterfaceManager::Instance(false, false);
    Tile* pRoot = pManager ? pManager->GetMenusRoot() : 0;
    Tile* pMenu = apTile;
    while (pMenu && pMenu->GetParent() != pRoot)
        pMenu = pMenu->GetParent();
    if (!pRoot || !pMenu)
        return 1.0f;
    // The menu's extent: its own size, else its children's.
    float fW = pMenu->GetFloat(Tile::eWidth), fH = pMenu->GetFloat(Tile::eHeight);
    if (fW <= 0.0f || fH <= 0.0f)
    {
        for (NiTListItem<Tile*>* pItem = pMenu->xChildren.m_pkHead; pItem; pItem = pItem->m_pkNext)
        {
            Tile* pChild = pItem->m_element;
            float fRight = pChild->GetFloat(Tile::eX) + pChild->GetFloat(Tile::eWidth);
            float fBottom = pChild->GetFloat(Tile::eY) + pChild->GetFloat(Tile::eHeight);
            fW = fRight > fW ? fRight : fW;
            fH = fBottom > fH ? fBottom : fH;
        }
    }
    float fCanvasW = GetScreenWidth(), fCanvasH = GetScreenHeight();
    // Screen-sized layouts (the HUD, full-screen menus) anchor to the canvas edges and take the whole scale.
    if (fW <= 0.0f || fH <= 0.0f || fabsf(fW - fCanvasW) < 2.0f || fabsf(fH - fCanvasH) < 2.0f)
        return 1.0f;
    float fFit = (fCanvasW - 2.0f * GetScreenSafeX()) / fW;
    float fFitH = (fCanvasH - 2.0f * GetScreenSafeY()) / fH;
    fFit = fFitH < fFit ? fFitH : fFit;
    return fFit < 1.0f ? (fFit > 0.25f ? fFit : 0.25f) : 1.0f;
}

void InterfaceManager::ApplyUIScale()
{
    // The menu camera sees the base canvas at fOneToOneDistance; the roots scale it up to the smaller canvas.
    float fW, fH;
    BaseCanvas(fW, fH);
    fOneToOneDistance = (float)cos(0.65449846f) * (float)(fW * 0.5f / sin((double)0.65449846f));
    float fScale = QUIScale();
    // Menus fit themselves again (Tile::UpdateTile scales a menu that would not fit the new canvas).
    if (pMenusRoot)
        for (NiTListItem<Tile*>* pItem = pMenusRoot->xChildren.m_pkHead; pItem; pItem = pItem->m_pkNext)
        {
            pItem->m_element->SetNeedsUpdate(pItem->m_element->GetNeedsUpdate() | 1);
            pItem->m_element->UpdateClipwindows();
        }
    NiNode* apRoots[2] = {pInterfaceRoot, pCursorRoot};
    for (NiNode* pRoot : apRoots)
    {
        if (!pRoot)
            continue;
        pRoot->SetTranslate(NiPoint3(0.0f, fOneToOneDistance, 0.0f));
        pRoot->SetScale(fScale);
        pRoot->Update(0.0f, false);
    }
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057D7F0 XB1.2.1 0x822DF688 PC1.2 0x0057D720 PC1.1 0x00570950 PC1.0 0x00570B60 XB1.0 ?.
float InterfaceManager::GetScreenHeight()
{
#ifdef VIBLIVION
    float fW, fH;
    BaseCanvas(fW, fH);
    return fH / QUIScale();
#else
    float width = GetRealScreenWidth();
    float height = GetRealScreenHeight();
    if (height > width)
        return height / width * 1280.0f;
    return 960.0f;
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057DA20 XB1.2.1 0x822DFA58 PC1.2 0x0057D950 PC1.1 0x00570AB0 PC1.0 0x00570CC0 XB1.0 ?.
void InterfaceManager::SetCursorTexture(char* acFilename, bool abTextureOnly)
{
    pCursor->Set(Tile::eFilename, acFilename);
    UInt32 flags = pCursor->GetNeedsUpdate();
    if (abTextureOnly)
        flags &= 0xFFFE;
    pCursor->SetNeedsUpdate(flags | 0x20);
    pCursor->UpdateTile();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057D7A0 XB1.2.1 0x822DF628 PC1.2 0x0057D6D0 PC1.1 0x00570910 PC1.0 0x00570B20 XB1.0 ?.
float InterfaceManager::GetScreenWidth()
{
#ifdef VIBLIVION
    float fW, fH;
    BaseCanvas(fW, fH);
    return fW / QUIScale();
#else
    float width = GetRealScreenWidth();
    float height = GetRealScreenHeight();
    if (width > height)
        return (float)(width / height * 960.0f);
    return 1280.0f;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057E2D0 XB1.2.1 ? PC1.2 0x0057E220 PC1.1 0x00570FD0 PC1.0 0x00571140 XB1.0 ?.
inline float InterfaceManager::GetScreenLeft()
{
    return -InterfaceManager::GetScreenWidth() * 0.5f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057E330 XB1.2.1 ? PC1.2 0x0057E280 PC1.1 0x00571010 PC1.0 0x00571180 XB1.0 ?.
inline float InterfaceManager::GetScreenRight()
{
    return InterfaceManager::GetScreenWidth() * 0.5f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057E390 XB1.2.1 ? PC1.2 0x0057E2E0 PC1.1 0x00571050 PC1.0 0x005711C0 XB1.0 ?.
inline float InterfaceManager::GetScreenBottom()
{
    return -InterfaceManager::GetScreenHeight() * 0.5f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057E3F0 XB1.2.1 ? PC1.2 0x0057E340 PC1.1 F0x00571050 PC1.0 F0x005711C0 XB1.0 ?.
inline float InterfaceManager::GetScreenTop()
{
    return InterfaceManager::GetScreenHeight() * 0.5f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057E7C0 XB1.2.1 0x822DCB80 PC1.2 0x0057E710 PC1.1 0x00571090 PC1.0 0x00571260 XB1.0 ?.
void InterfaceManager::UpdateCursor()
{
    Controls* pcontrols = appMain->GetControls();
    if ((pcontrols->controlFlags & 8) && !Renderer::QFullScreen())
        return;
    pCursor->GetModel()->SetAppCulled(false);
    pCursor->Set(Tile::eVisible, 2.0f);
    SInt32 imouseX = pcontrols->GetMouseAxis(1);
    SInt32 imouseY = pcontrols->GetMouseAxis(2);
#ifdef VIBLIVION
    {
        // Mouse counts cross the screen as at 1080p: retail moved one pixel a count, slow at higher resolutions.
        static float s_fRestX, s_fRestY;
        float fBoost = InterfaceManager::GetRealScreenHeight() / 1080.0f;
        if (fBoost > 1.0f)
        {
            s_fRestX += imouseX * fBoost;
            s_fRestY += imouseY * fBoost;
            imouseX = (SInt32)s_fRestX;
            imouseY = (SInt32)s_fRestY;
            s_fRestX -= imouseX;
            s_fRestY -= imouseY;
        }
    }
#endif
    Tile* pTile = pCursor;
    NiAVObject* pModel = pTile->GetModel();
    NiPoint3 xyz = pModel->GetLocalTransform().m_Translate;
    xyz.x = (InterfaceManager::GetScreenLeft() - 2.0f) >
                ((InterfaceManager::GetScreenRight() - 2.0f) <
                         (InterfaceManager::GetScreenWidth() / InterfaceManager::GetRealScreenWidth() * imouseX + xyz.x)
                     ? (InterfaceManager::GetScreenRight() - 2.0f)
                     : (InterfaceManager::GetScreenWidth() / InterfaceManager::GetRealScreenWidth() * imouseX + xyz.x))
            ? (InterfaceManager::GetScreenLeft() - 2.0f)
            : ((InterfaceManager::GetScreenRight() - 2.0f) <
                       (InterfaceManager::GetScreenWidth() / InterfaceManager::GetRealScreenWidth() * imouseX + xyz.x)
                   ? (InterfaceManager::GetScreenRight() - 2.0f)
                   : (InterfaceManager::GetScreenWidth() / InterfaceManager::GetRealScreenWidth() * imouseX + xyz.x));
    xyz.y = pTile->GetFloat(Tile::eDepth) * -0.008f;
    xyz.z = (InterfaceManager::GetScreenBottom() + 1.0f) >
                ((InterfaceManager::GetScreenTop() + 1.0f) <
                         (xyz.z - InterfaceManager::GetScreenHeight() / InterfaceManager::GetRealScreenHeight() * imouseY)
                     ? (InterfaceManager::GetScreenTop() + 1.0f)
                     : (xyz.z - InterfaceManager::GetScreenHeight() / InterfaceManager::GetRealScreenHeight() * imouseY))
            ? (InterfaceManager::GetScreenBottom() + 1.0f)
            : ((InterfaceManager::GetScreenTop() + 1.0f) <
                       (xyz.z - InterfaceManager::GetScreenHeight() / InterfaceManager::GetRealScreenHeight() * imouseY)
                   ? (InterfaceManager::GetScreenTop() + 1.0f)
                   : (xyz.z - InterfaceManager::GetScreenHeight() / InterfaceManager::GetRealScreenHeight() * imouseY));
    pCursor->GetModel()->SetTranslate(xyz);
    if (sCursorPos.x != xyz.x || sCursorPos.z != xyz.z)
    {
        *(NiPoint3*)&sCursorPos.x = xyz;
        bMouseInMotion = true;
        float fWidth = Renderer::GetScreenWidth();
        sRealCursorPos.x = fWidth / InterfaceManager::GetScreenWidth() * sCursorPos.x + fWidth * 0.5f;
        sRealCursorPos.y = pCursor->GetFloat(Tile::eDepth) * -0.008f;
        float fHeight = Renderer::GetScreenHeight();
        sRealCursorPos.z = fHeight * 0.5f - fHeight / InterfaceManager::GetScreenHeight() * sCursorPos.z;
    }
    pCursor->GetModel()->Update(0.0f, true);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057E270 XB1.2.1 0x822E0DA0 PC1.2 0x0057E1A0 PC1.1 0x00570F70 PC1.0 0x00571200 XB1.0 ?.
CFilter bhkCharacterController::GetCollisionFilter()
{
    return spShapePhantom ? spShapePhantom->GetCollisionFilter() : CFilter(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057DA60 XB1.2.1 0x822DFAD8 PC1.2 0x0057D990 PC1.1 0x00570AF0 PC1.0 0x00570D00 XB1.0 ?.
void InterfaceManager::ForceTextureRelease()
{
    SetDeviceThreadMode(3);
#if OBLIVION_VERSION < OBLIVION_1_1_425
    pMenusRoot->ForceTextureRelease(false);
#else
    pMenusRoot->ForceTextureRelease();
#endif
    SetDeviceThreadMode(2);
    tes->CleanUpUnusedTextures(true);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057CDE0 XB1.2.1 ? PC1.2 0x0057CCD0 PC1.1 0x005702F0 PC1.0 0x00570500 XB1.0 ?.
void InterfaceManager::SetStatsPageNumber(char acTab)
{
    cStatsPageNumber = acTab;
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eStatsMenu);
    if (ptile)
    {
        Menu* pmenu = ptile->GetMenu();
        if (pmenu)
            pmenu->DoClick(acTab, 0);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057CE20 XB1.2.1 ? PC1.2 0x0057CD10 PC1.1 0x00570330 PC1.0 0x00570540 XB1.0 ?.
void InterfaceManager::SetInventoryPageNumber(char acTab)
{
    cInventoryPageNumber = acTab;
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eInventoryMenu);
    if (ptile)
    {
        Menu* pmenu = ptile->GetMenu();
        if (pmenu)
            pmenu->DoClick(acTab, 0);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057CE60 XB1.2.1 ? PC1.2 0x0057CD50 PC1.1 0x00570370 PC1.0 0x00570580 XB1.0 ?.
void InterfaceManager::SetMagicPageNumber(char acTab)
{
    cMagicPageNumber = acTab;
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eMagicMenu);
    if (ptile)
    {
        Menu* pmenu = ptile->GetMenu();
        if (pmenu)
            pmenu->DoClick(acTab, 0);
    }
}

// Finishes the loading screen and shows the cursor and menus.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057D480 XB1.2.1 0x822D9B60 PC1.2 0x0057D3B0 PC1.1 0x00570250 PC1.0 0x00570460 XB1.0 ?.
void InterfaceManager::FinalInit()
{
    Interface::LoadingPercent(Interface::eLoadingInterface, 50.0f);
    Interface::LoadingPercent(Interface::eLoadingInterface, 5.0f);
    Tile* pTile = HUDMainMenu::Create();
    HUDMainMenu::SetMenuMode(true, true);
    if (pTile)
        pTile->Set(Tile::eVisible, 1.0f);
    Interface::LoadingPercent(Interface::eLoadingInterface, 100.0f);
    pCursor->GetModel()->m_uFlags |= 1;
    pCursor->Set(Tile::eVisible, 1.0f);
    pCursor->UpdateTile();
    cMenuMode = 1;
    pMenusRoot->Set(Tile::eUser0, 2.0f);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057CEA0 XB1.2.1 ? PC1.2 0x0057CD90 PC1.1 0x005703B0 PC1.0 0x005705C0 XB1.0 ?.
void InterfaceManager::SetMapPageNumber(char acTab)
{
    cMapPageNumber = acTab;
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eMapMenu);
    if (ptile)
    {
        Menu* pmenu = ptile->GetMenu();
        if (pmenu)
            pmenu->DoClick(acTab, 0);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057D530 XB1.2.1 ? PC1.2 0x0057D460 PC1.1 0x005703F0 PC1.0 0x00570600 XB1.0 ?.
void InterfaceManager::SetCurrentMainMenu(SInt32 aiMenu)
{
    if (!aiMenu)
        aiMenu = 0x3EB;
    pMenusRoot->Set(0x1771, aiMenu);
    if (aiMenu == 0x3EB)
        HUDMainMenu::SetBrackets(1);
    else if (aiMenu == 0x3EA)
        HUDMainMenu::SetBrackets(2);
    else if (aiMenu == 0x3FE)
        HUDMainMenu::SetBrackets(3);
    else if (aiMenu == 0x3FF)
        HUDMainMenu::SetBrackets(4);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057CEE0 XB1.2.1 0x822DE520 PC1.2 0x0057CDD0 PC1.1 0x005704F0 PC1.0 0x00570700 XB1.0 ?.
void InterfaceManager::EmergencyCloseAllMenusAndBreakStuff()
{
    for (SInt32 a = 9; a >= 0; a--)
    {
        if (iEnterStack[a])
        {
            Tile* ptile = (Tile*)Tile::GetMenuByClass(iEnterStack[a]);
            if (ptile)
            {
                Menu* pmenu = ptile->GetMenu();
                if (pmenu)
                    delete pmenu;
            }
            iEnterStack[a] = 0;
        }
    }
    MagicPopupMenu::Close();
    Interface::HideMenus();
    BreathMenu::Hide();
    DialogMenu::ClearTopicInfoPointer();
    cMenuMode = 4;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057CF50 XB1.2.1 ? PC1.2 0x0057CE40 PC1.1 0x00570550 PC1.0 0x00570760 XB1.0 ?.
void InterfaceManager::SetTargetREFR(TESObjectREFR* apRef)
{
    pPickRef = apRef;
}

// Loaded from the save after the menu pages.

// Menu page getters used by Interface::SaveGame; -1 when the menus are not set up.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline char SaveGetStatsTab()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        return InterfaceManager::Instance(false, true)->GetStatsPageNumber();
    return -1;
}
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline char SaveGetInventoryTab()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        return InterfaceManager::Instance(false, true)->GetInventoryPageNumber();
    return -1;
}
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline char SaveGetMagicTab()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        return InterfaceManager::Instance(false, true)->GetMagicPageNumber();
    return -1;
}
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline char SaveGetMapTab()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        return InterfaceManager::Instance(false, true)->GetMapPageNumber();
    return -1;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline SInt32 SaveGetCurrentMainMenu()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
    {
        return InterfaceManager::Instance(false, true)->GetCurrentMainMenu();
    }
    return -1;
}

// Control name tables (key, mouse button, joystick button settings).
// "Press" style prefix and the unbound control text.
// GLOBAL PC1.2.1 0x00B38F18 XB1.2.1 ? PC1.2 0x00B38F18 PC1.1 0x00AF7720 PC1.0 0x00ADE990 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sPCControlsTextPrefix;
// GLOBAL PC1.2.1 0x00B38F20 XB1.2.1 ? PC1.2 0x00B38F20 PC1.1 0x00AF8140 PC1.0 0x00ADF800 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sPCControlsTextNone;

class BSImageSpaceShader;
class BSRenderedTexture;
class ShadowSceneNode;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057D5B0 XB1.2.1 0x822DDBC0 PC1.2 0x0057D4E0 PC1.1 0x00570470 PC1.0 0x00570680 XB1.0 ?.
void InterfaceManager::StealPlayerModel()
{
    NiNode* pplayer_model = pPlayer->CloneInventory3D(true);
    pPlayer3D->AttachChild(pplayer_model, true);
    HUDMainMenu::GrabPlayer(0.0f, 0.0f);
    pplayer_model->SetAppCulled(false);
    this->pPlayer3D->SetAppCulled(false);
    this->pPlayer3D->UpdateEffects();
    this->pPlayer3D->UpdateProperties();
    ShadowSceneNode::UpdateQueuedObjectLightingList(pplayer_model, BSShaderManager::GetShadowSceneNode(1));
    pPlayer->PlayInventoryAnimations();
    this->pPlayer3D->Update(0.0f, false);
}

// Menu screen size set by UpdateScreenShape.
// GLOBAL PC1.2.1 0x00B135F8 XB1.2.1 ? PC1.2 0x00B135F8 PC1.1 0x00AFAB10 PC1.0 0x00AE15C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iSafeZoneX;
// GLOBAL PC1.2.1 0x00B13600 XB1.2.1 ? PC1.2 0x00B13600 PC1.1 0x00AFAB00 PC1.0 0x00AE15B0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iSafeZoneY;
// GLOBAL PC1.2.1 0x00B13608 XB1.2.1 ? PC1.2 0x00B13608 PC1.1 0x00AFAADC PC1.0 0x00AE158C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iSafeZoneXWide;
// GLOBAL PC1.2.1 0x00B13610 XB1.2.1 ? PC1.2 0x00B13610 PC1.1 0x00AFAB28 PC1.0 0x00AE15D8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iSafeZoneYWide;

// Whether the screen is wider than 4:3.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float InterfaceManager::IsWidescreen()
{
    return (double)Renderer::GetScreenHeight() / Renderer::GetScreenWidth() < 0.74;
}

// Menu safe zone width for the current aspect ratio (iSafeZoneX / iSafeZoneXWide).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057D330 XB1.2.1 0x822E1290 PC1.2 0x0057D260 PC1.1 0x00570160 PC1.0 0x00570360 XB1.0 ?.
float InterfaceManager::GetScreenSafeX()
{
    return (float)(IsWidescreen() ? iSafeZoneXWide.uValue.i : iSafeZoneX.uValue.i);
}

// Menu safe zone height for the current aspect ratio (iSafeZoneY / iSafeZoneYWide).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057D390 XB1.2.1 0x822E11C8 PC1.2 0x0057D2C0 PC1.1 0x005701C0 PC1.0 0x005703C0 XB1.0 ?.
float InterfaceManager::GetScreenSafeY()
{
    return (float)(IsWidescreen() ? iSafeZoneYWide.uValue.i : iSafeZoneY.uValue.i);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057D840 XB1.2.1 0x822DF6E8 PC1.2 0x0057D770 PC1.1 0x00572100 PC1.0 0x005722D0 XB1.0 ?.
void InterfaceManager::UpdateScreenShape(SInt32 isizex, SInt32 isizey)
{
    if (isizex > 0)
    {
        iSafeZoneX.uValue.i = isizex;
        iSafeZoneY.uValue.i = isizey;
        if (isizey <= 0)
            iSafeZoneY.uValue.i = isizex;
    }
    pMenusRoot->Set(Tile::eCropx, GetScreenSafeX());
    pMenusRoot->Set(Tile::eCropy, GetScreenSafeY());
#ifdef VIBLIVION
    // The canvas follows the screen's aspect and the UI scale; the menu camera and roots follow it.
    pMenusRoot->Set(Tile::eWidth, GetScreenWidth());
    pMenusRoot->Set(Tile::eHeight, GetScreenHeight());
    ApplyUIScale();
#else
    float fWidth = (float)Renderer::GetScreenWidth();
    float fHeight = (float)Renderer::GetScreenHeight();
    float fValue;
    if (fWidth > fHeight)
        fValue = fWidth / fHeight * 960.0f;
    else
        fValue = 1280.0f;
    pMenusRoot->Set(Tile::eWidth, fValue);
    float fWidth2 = (float)Renderer::GetScreenWidth();
    float fHeight2 = (float)Renderer::GetScreenHeight();
    float fValue2;
    if (fHeight2 > fWidth2)
        fValue2 = fHeight2 / fWidth2 * 1280.0f;
    else
        fValue2 = 960.0f;
    pMenusRoot->Set(Tile::eHeight, fValue2);
#endif
}

// GLOBAL PC1.2.1 0x00B3A6E4 XB1.2.1 ? PC1.2 0x00B3A6E4 PC1.1 0x00AFAA44 PC1.0 0x00AE14F4 XB1.0 ?. Name src: OR PDB
UInt32 iPickStage;

// FUNCTION PC1.2.1 0x005802B0 XB1.2.1 0x822D8A28 PC1.2 0x00580200 PC1.1 0x00573E80 PC1.0 0x00574040 XB1.0 ?.
InterfaceManager::InterfaceManager()
{
    pInterfaceRoot = 0;
    NiPoint3 kZero;
    kZero.x = 0.0f;
    kZero.y = 0.0f;
    kZero.z = 0.0f;
    fOneToOneDistance = 0.0f;
    pCursorRoot = 0;
    pPlayerRoot = 0;
    pPlayer3D = 0;
    pMenusRoot = 0;
    pDebugTextRoot = 0;
    pActivatePickLocation = kZero;
    bFuzzyActivatePick = false;
    pActivateRef = 0;
    pTelekinesisRef = 0;
    pPickRef = 0;
    pReticleRef = 0;
    pCrossHairRef = 0;
    pPlayerLight = 0;
    cMenuMode = 1;
    bLockMenuModeForFade = 0;
    cStatsPageNumber = 0xFF;
    cInventoryPageNumber = (char)0xFF;
    cMagicPageNumber = (char)0xFF;
    cMapPageNumber = (char)0xFF;
    iCharHit = 0;
    pMouseOverTarget = 0;
    pOverTileTarget = 0;
    pOverTileMenu = 0;
    pDragOverTileTarget = 0;
    pDragOverTileMenu = 0;
    spAlphaProp = 0;
    fMouseWheel = 0.0f;
    iPickDistance = 0x50;
    this->spAlphaProp = 0;
    fMouseHeldTime = 0.0f;
    pJailSpeaker = 0;
    pCursor = 0;
    bShiftDown = false;
    iModifierKeys = 0;
    iRepeatingKey = 0;
    uKeyDownTime = 0;
    iLastGamepadEvent = Interface::eButtonNone;
    pTargetReticle = 0;
    pSafeZone = 0;
    bFullHelp = 0;
    cLastMessageButtonClicked = -1;
    fpResult = 0;
    bTextureRelease = false;
    bMouseInMotion = true;
    iLastXDefault = 100;
    bFirstChanceLoad = 0;
    for (UInt32 i = 0; i < 10; i++)
        iEnterStack[i] = 0;
    float fWidth = (float)Renderer::GetScreenWidth();
    float fHeight = (float)Renderer::GetScreenHeight();
    float fScale;
    if (fWidth > fHeight)
        fScale = fWidth / fHeight * 960.0f;
    else
        fScale = 1280.0f;
    double dHalf = fScale * 0.5f;
    float fSin = (float)sin((double)0.65449846f);
    float fQuot = (float)(dHalf / fSin);
    this->fOneToOneDistance = (float)cos(0.65449846f) * fQuot;
    if (!this->spAlphaProp)
    {
        NiAlphaProperty* pAlpha = new NiAlphaProperty();
        this->spAlphaProp = pAlpha;
        ((NiAlphaProperty*)(NiProperty*)this->spAlphaProp)->SetAlphaBlending(true);
        ((NiAlphaProperty*)(NiProperty*)this->spAlphaProp)->SetNoSorter(false);
    }
    sp3DSceneGraph = CreateSceneGraph(Main::sp3DMenuRoot, "Menu3DRoot", true);
    spSceneGraph = CreateSceneGraph(Main::spMenuRoot, "MenuRoot", false);
    FontManager::Instance();
    MenuManager::Instance(true);
    Tile::ResetLoopDetector();
    pViewCaster = new ViewCaster();
    pTimers = new Timer();
    this->pTimers->pPrev = this->pTimers;
    this->pJailSpeaker = 0;
    pPayFineSpeaker = 0;
#ifdef VIBLIVION
    ApplyUIScale();
#endif
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057FD60 XB1.2.1 0x822DF5A8 PC1.2 0x0057FCB0 PC1.1 0x00573BC0 PC1.0 0x00573D90 XB1.0 ?.
void InterfaceManager::GetDefaultFocus()
{
    SInt32 imax_focus = 0x80000000;
    Tile* ptarget = ScanForMaxFocus(imax_focus, 0);
    if (ptarget)
    {
        SetCurrentFocusTarget(ptarget, 0xFDD, 0);
#ifdef VIBLIVION_SDL
        if (!PAD_UI() || !MapMenu::IsMapCursorActive() || !Interface::IsTopMenuID((Interface::enumMenus)1))   // the stick cursor stays up
        {
            pCursor->GetModel()->SetAppCulled(true);
            pCursor->Set(Tile::eVisible, 1.0f);
        }
#else
        pCursor->GetModel()->SetAppCulled(true);
        pCursor->Set(Tile::eVisible, 1.0f);
#endif
        bMouseInMotion = false;
    }
    else
        SetCurrentFocusTarget(0, 0xFDD, 0);
}

// GLOBAL PC1.2.1 0x00B135C8 XB1.2.1 ? PC1.2 0x00B135C8 PC1.1 0x00AFAA8C PC1.0 0x00AE153C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fMenuPlayerLightAmbientRed;
// GLOBAL PC1.2.1 0x00B135D0 XB1.2.1 ? PC1.2 0x00B135D0 PC1.1 0x00AFAAA0 PC1.0 0x00AE1550 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fMenuPlayerLightAmbientGreen;
// GLOBAL PC1.2.1 0x00B135D8 XB1.2.1 ? PC1.2 0x00B135D8 PC1.1 0x00AFAAF8 PC1.0 0x00AE15A8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fMenuPlayerLightAmbientBlue;
// GLOBAL PC1.2.1 0x00B135E0 XB1.2.1 ? PC1.2 0x00B135E0 PC1.1 0x00AFAA74 PC1.0 0x00AE1524 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fMenuPlayerLightDiffuseRed;
// GLOBAL PC1.2.1 0x00B135E8 XB1.2.1 ? PC1.2 0x00B135E8 PC1.1 0x00AFAAD0 PC1.0 0x00AE1580 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fMenuPlayerLightDiffuseGreen;
// GLOBAL PC1.2.1 0x00B135F0 XB1.2.1 ? PC1.2 0x00B135F0 PC1.1 0x00AFAA48 PC1.0 0x00AE14F8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fMenuPlayerLightDiffuseBlue;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057E510 XB1.2.1 0x822D98C0 PC1.2 0x0057E460 PC1.1 0x00572860 PC1.0 0x00572A30 XB1.0 ?.
void InterfaceManager::InitSecond()
{
    pPlayer3D = new NiNode(0);
    NiMatrix3 rot;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    rot.FromEulerAnglesXYZ(0.0f, 0.0f, 3.7524581f);
#else
    rot.FromEulerAnglesXYZ(0.0f, 0.0f, 3.7524579f);
#endif
    this->pPlayer3D->SetRotate(rot);
    ShadowSceneNode* pScene = new ShadowSceneNode();
    pShadowNode = pScene;
    pScene->cSceneGraphIndex = 1;
    BSShaderAccumulator::SetShadowSceneNode(1, pScene);
    NiAlphaProperty* palphaprop = new NiAlphaProperty();
    palphaprop->SetAlphaBlending(false);
    this->pShadowNode->AttachProperty(palphaprop);
    pPlayerLight = new NiDirectionalLight();
    this->pPlayerLight->SetName("PlayerSceneLight");
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    pPlayerLight->SetDiffuseColor(NiColor(fMenuPlayerLightDiffuseRed.uValue.f, fMenuPlayerLightDiffuseGreen.uValue.f, fMenuPlayerLightDiffuseBlue.uValue.f));
    pPlayerLight->SetAmbientColor(NiColor(fMenuPlayerLightAmbientRed.uValue.f, fMenuPlayerLightAmbientGreen.uValue.f, fMenuPlayerLightAmbientBlue.uValue.f));
#else
    {
        NiColor kColor(fMenuPlayerLightDiffuseRed.uValue.f, fMenuPlayerLightDiffuseGreen.uValue.f, fMenuPlayerLightDiffuseBlue.uValue.f);
        NiDirectionalLight* pLight = this->pPlayerLight;
        pLight->IncRevisionID();
        pLight->m_kDiff = kColor;
    }
    {
        NiColor kColor(fMenuPlayerLightAmbientRed.uValue.f, fMenuPlayerLightAmbientGreen.uValue.f, fMenuPlayerLightAmbientBlue.uValue.f);
        NiDirectionalLight* pLight = this->pPlayerLight;
        pLight->IncRevisionID();
        pLight->m_kAmb = kColor;
    }
#endif
    rot.FromEulerAnglesXYZ(-0.43633232f, -0.43633232f, -0.43633232f);
    this->pPlayerLight->SetRotate(rot);
    this->pShadowNode->AttachChild(this->pPlayerLight, true);
    this->pShadowNode->SetSunLight(this->pPlayerLight);
    ((NiNode*)sp3DSceneGraph.m_pObject)->AttachChild(this->pShadowNode, false);
    this->pShadowNode->AttachChild(this->pPlayer3D, false);
    {
        this->pPlayer3D->RemoveProperty(2);
    }
    this->pPlayer3D->SetAppCulled(true);
    cMenuMode = 1;
    FinalInit();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057D200 XB1.2.1 ? PC1.2 0x0057D0F0 PC1.1 0x00570B20 PC1.0 0x00570D30 XB1.0 ?.
void InterfaceManager::FreeTimerList()
{
    Timer* pNode = pTimers->pNext;
    while (pNode)
    {
        Timer* pDelete = pNode;
        pNode = pNode->pNext;
        delete pDelete;
    }
    delete this->pTimers;
    this->pTimers = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsNiNode(NiAVObject* apObject)
{
    for (const NiRTTI* pRTTI = apObject->GetRTTI(); pRTTI; pRTTI = pRTTI->GetBaseRTTI())
    {
        if (pRTTI == &NiNode::ms_RTTI)
            return true;
    }
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline NiNode* AsNiNode(NiAVObject* apObject)
{
    return IsNiNode(apObject) ? (NiNode*)apObject : 0;
}

// Picks the menu tile under the cursor in the 3D menu scene: casts a ray from the cursor, walks each picked object up to the tile
// that owns it, skips tiles clipped by their scissor rectangle, and returns the first one that accepts events (or its nearest
// ancestor with a target trait unless any tile is wanted).
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00581390 XB1.2.1 0x822DD6E8 PC1.2 0x005812E0 PC1.1 0x00572F80 PC1.0 0x00573150 XB1.0 ?.
Tile* InterfaceManager::PickMenus(bool abExactTargetOnly)
{
    ((NiAVObject*)pCursorRoot)->SetAppCulled(true);
    Tile* preturn = 0;
    NiPick activatePick;
    activatePick.SetFrontOnly(false);
    activatePick.SetObserveAppCullFlag(true);
    activatePick.m_spRoot = (NiAVObject*)(NiRefObject*)spSceneGraph;
    // Clamped with min/max macros, so the inner clamp is evaluated twice.
    float x = min(max(0.0f, sRealCursorPos.x), InterfaceManager::GetRealScreenWidth());
    float y = min(max(0.0f, sRealCursorPos.z), InterfaceManager::GetRealScreenHeight());
    NiPoint3 origin;
    NiPoint3 dir;
    ((SceneGraph*)(NiRefObject*)this->spSceneGraph)->GetCamera()->WindowPointToRay((SInt32)x, (SInt32)y, origin, dir);
    if (activatePick.PickObjects(origin, dir, false))
    {
        for (SInt32 a = 0; a < activatePick.GetResults().m_usSize; )
        {
            NiPick::Record* ppickRecord = activatePick.GetResults().m_pBase[a++];
            NiNode* pnode = 0;
            if (ppickRecord->GetAVObject())
                pnode = AsNiNode(ppickRecord->GetAVObject());
            if (!pnode)
            {
                NiNode* pParent = ppickRecord->GetAVObject()->GetParent();
                if (pParent)
                    pnode = AsNiNode(pParent);
            }
            Tile* ptile = 0;
            if (pnode)
            {
                ptile = Tile::GetTileFromNode(pnode);
                while (!ptile && pnode)
                {
                    pnode = pnode->GetParent();
                    ptile = Tile::GetTileFromNode(pnode);
                }
            }
            if (!ptile || !TileIsAcceptingEvents(ptile))
                continue;
            if (ptile->GetFloat(Tile::eClips) == 2.0f)
            {
                NiNode* pModel = ptile->GetModel();
                if (pModel)
                {
                    pModel->CompactChildArray();
                    if (pModel->GetArrayCount() && pModel->m_kChildren.m_pBase[0])
                    {
                        BSScissorTriShape* ptri = (BSScissorTriShape*)NiObject::DynamicCast(&BSScissorTriShape::ms_RTTI, pModel->GetAt(0));
                        if (ptri)
                        {
                            tagRECT rect = ptri->kRect;
                            if (rect.left || rect.right || rect.top || rect.bottom)
                            {
                                if ((float)rect.left > sRealCursorPos.x || !((float)rect.right > sRealCursorPos.x))
                                    continue;
                                if ((float)rect.top > sRealCursorPos.z || !((float)rect.bottom > sRealCursorPos.z))
                                    continue;
                            }
                        }
                    }
                }
            }
            if (ptile->GetFloat(Tile::eTarget) != 2.0f)
                continue;
            if (!abExactTargetOnly && !ptile->GetValue(Tile::eID))
            {
                for (Tile* pParent = ptile->GetParent(); pParent; pParent = pParent->GetParent())
                {
                    if (pParent->GetValue(Tile::eID))
                    {
                        ptile = pParent;
                        break;
                    }
                }
            }
            preturn = ptile;
            if (ptile->GetType() == 0x387)
                iCharHit = ppickRecord->GetTriangleIndex() >> 1;
            else
                this->iCharHit = 0xFFFF;
            break;
        }
    }
    ((NiAVObject*)this->pCursorRoot)->SetAppCulled(false);
    return preturn;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0057DE50 XB1.2.1 0x822E08B0 PC1.2 0x0057DD80 PC1.1 0x00572480 PC1.0 0x00572650 XB1.0 ?.
void InterfaceManager::PlayMenuSound(SInt32 arg)
{
    AudioManager* pAudio = appMain->GetAudioManager();
    if (!pAudio)
        return;
    TESGameSoundHandle* pSound;
    switch (arg)
    {
    case 12:
        pSound = pAudio->GetSoundHandleByEditorName("MenuEnd", 0x121, true);
        break;
    case 13:
        pSound = pAudio->GetSoundHandleByEditorName("MenuStart", 0x121, true);
        break;
    case 14:
        pSound = pAudio->GetSoundHandleByEditorName("UIMenuBracket", 0x121, true);
        break;
    case 6:
        pSound = pAudio->GetSoundHandleByEditorName("ITMBookPageTurn", 0x121, true);
        break;
    case 4:
        pSound = pAudio->GetSoundHandleByEditorName("UIMenuFocus", 0x121, true);
        break;
    case 11:
    case 20:
        pSound = pAudio->GetSoundHandleByEditorName("UIMessage", 0x121, true);
        break;
    case 3:
        pSound = pAudio->GetSoundHandleByEditorName("UIMenuPrevNext", 0x121, true);
        break;
    case 1:
        pSound = pAudio->GetSoundHandleByEditorName("UIMenuOK", 0x121, true);
        break;
    case 9:
        pSound = pAudio->GetSoundHandleByEditorName("UIQuestNew", 0x121, true);
        break;
    case 10:
        pSound = pAudio->GetSoundHandleByEditorName("UIQuestUpdate", 0x121, true);
        break;
    case 7:
        pSound = pAudio->GetSoundHandleByEditorName("UISpeechRollover", 0x121, true);
        break;
    case 8:
        pSound = pAudio->GetSoundHandleByEditorName("UISpeechRotate", 0x121, true);
        break;
    case 5:
        pSound = pAudio->GetSoundHandleByEditorName("UIMenuTabs", 0x121, true);
        break;
    case 15:
        pSound = pAudio->GetSoundHandleByEditorName("UIMessageFade", 0x121, true);
        break;
    case 16:
        pSound = pAudio->GetSoundHandleByEditorName("UIInventoryOpen", 0x121, true);
        break;
    case 17:
        pSound = pAudio->GetSoundHandleByEditorName("UIInventoryClose", 0x121, true);
        break;
    case 18:
        pSound = pAudio->GetSoundHandleByEditorName("UIPotionCreate", 0x121, true);
        break;
    case 19:
        pSound = pAudio->GetSoundHandleByEditorName("DRSLocked", 0x121, true);
        break;
    case 2:
    case 21:
        pSound = pAudio->GetSoundHandleByEditorName("UIMenuCancel", 0x121, true);
        break;
    case 22:
        pSound = pAudio->GetSoundHandleByEditorName("UIStatsSkillUp", 0x121, true);
        break;
    case 23:
        pSound = pAudio->GetSoundHandleByEditorName("SPLEquip", 0x121, true);
        break;
    case 24:
        pSound = pAudio->GetSoundHandleByEditorName("ITMWelkyndStoneUse", 0x121, true);
        break;
    case 25:
        pSound = pAudio->GetSoundHandleByEditorName("ITMScrollOpen", 0x121, true);
        break;
    case 26:
        pSound = pAudio->GetSoundHandleByEditorName("ITMScrollClose", 0x121, true);
        break;
    case 27:
        pSound = pAudio->GetSoundHandleByEditorName("ITMBookOpen", 0x121, true);
        break;
    case 28:
        pSound = pAudio->GetSoundHandleByEditorName("ITMBookClose", 0x121, true);
        break;
    case 29:
        pSound = pAudio->GetSoundHandleByEditorName("ITMTakeAll", 0x121, true);
        break;
    case 30:
        pSound = pAudio->GetSoundHandleByEditorName("ITMIngredientNothing", 0x121, true);
        break;
    case 31:
        pSound = pAudio->GetSoundHandleByEditorName("ITMIngredientDown", 0x121, true);
        break;
    case 32:
        pSound = pAudio->GetSoundHandleByEditorName("ITMSoulTrap", 0x121, true);
        break;
    case 33:
        pSound = pAudio->GetSoundHandleByEditorName("UIArmorWeaponRepairBreak", 0x121, true);
        break;
    case 34:
        pSound = pAudio->GetSoundHandleByEditorName("ITMBoundDisappear", 0x121, true);
        break;
    case 35:
        pSound = pAudio->GetSoundHandleByEditorName("ITMGoldUp", 0x121, true);
        break;
    case 36:
        pSound = pAudio->GetSoundHandleByEditorName("UIItemEnchant", 0x121, true);
        break;
    default:
        return;
    }
    if (pSound)
    {
        pSound->Play(false);
        delete pSound;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057F490 XB1.2.1 0x822DE9F0 PC1.2 0x0057F3E0 PC1.1 0x00571BF0 PC1.0 0x00571DC0 XB1.0 ?.
void InterfaceManager::SetCursorPos(float afX, float afY)
{
    static NiPoint3 xLastPos;
    sCursorPos = pCursor->GetModel()->GetTranslate();
    sCursorPos.x = afX * GetScreenWidth() - GetScreenWidth() * 0.5f;
    sCursorPos.z = -(afY * GetScreenHeight()) + GetScreenHeight() * 0.5f;
    pCursor->GetModel()->SetTranslate(sCursorPos);
    pCursor->GetModel()->Update(0.0f, true);
    NiPoint3 xnewpos;
    // Cursor position in screen pixels.
    xnewpos.x = (sCursorPos.x + 3.0f) * (GetRealScreenWidth() / GetScreenWidth()) + GetRealScreenWidth() * 0.5f;
    xnewpos.y = 0.0f;
    xnewpos.z = GetRealScreenHeight() * 0.5f - GetRealScreenHeight() / GetScreenHeight() * sCursorPos.z;
    if (xnewpos != xLastPos)
    {
    xLastPos = xnewpos;
    xnewpos.y = pCursor->GetFloat(Tile::eDepth) * -0.008f;
    sRealCursorPos = xnewpos;
    bMouseInMotion = true;
    if (cMenuMode == 2)
    {
        pCursor->GetModel()->m_uFlags &= 0xFFFE;
        pCursor->Set(Tile::eVisible, 2.0f);
    }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057D730 XB1.2.1 0x822DEE58 PC1.2 0x0057D660 PC1.1 0x005708A0 PC1.0 0x00570AB0 XB1.0 ?.
void InterfaceManager::ClearOverTileTarget(bool abDoLeave)
{
    if (abDoLeave && pOverTileMenu && pOverTileTarget)
    {
        pOverTileTarget->Set(Tile::eMouseOver, 0.0f);
        ((Menu*)pOverTileMenu)->DoLeave((SInt32)pOverTileTarget->GetFloat(Tile::eID), pOverTileTarget);
    }
    pOverTileTarget = 0;
    pOverTileMenu = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057D940 XB1.2.1 0x822DF7D0 PC1.2 0x0057D870 PC1.1 0x00570980 PC1.0 0x00570B90 XB1.0 ?.
void InterfaceManager::ToggleReticle(SInt32 abForceSetTo)
{
    if (!pPlayer)
        return;
    bool bshow = false;
    if (pTargetReticle)
    {
        Tile* ptile = (Tile*)this->pTargetReticle;
        ptile->Set(Tile::eVisible, 2.0f);
        Tile* pCrosshair = HUDReticle::GetCrosshairTile();
        if (pCrosshair)
            if (pCrosshair->GetFloat(Tile::eVisible) != 1.0f)
                bshow = true;
            else
                bshow = false;
    }
    if (!this->pTargetReticle || abForceSetTo != 2)
        bshow = abForceSetTo > 0;
    if (this->pTargetReticle && abForceSetTo == 3)
    {
        delete this->pTargetReticle;
        this->pTargetReticle = 0;
    }
    if (!this->pTargetReticle && bshow)
    {
        Tile::bLoadHiddensAnyway = true;
        Tile* pReticle = pMenusRoot->ReadFile(XENON_DATA_ROOT "Data\\Menus\\Main\\hud_reticle.xml");
        this->pTargetReticle = pReticle;
        HUDReticle::Create(pReticle);
        Tile::bLoadHiddensAnyway = false;
    }
    HUDReticle::ToggleReticle(abForceSetTo);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057FDC0 XB1.2.1 0x822DF938 PC1.2 0x0057FD10 PC1.1 0x005721E0 PC1.0 0x005723B0 XB1.0 ?.
void InterfaceManager::ToggleSafeZone(SInt32 abForceSetTo)
{
    if (pSafeZone && abForceSetTo == 2)
        pSafeZone->GetFloat(Tile::eVisible);
    else if (abForceSetTo == 3)
    {
        if (pSafeZone)
            delete pSafeZone;
        pSafeZone = 0;
    }
    if (!pSafeZone)
    {
        pSafeZone = pMenusRoot->ReadFile(XENON_DATA_ROOT "Data\\Menus\\Main\\safe_zone.xml");
        pSafeZone->Set(Tile::eVisible, 2.0f);
        RecursiveFade(pSafeZone->GetModel(), 1.0f, 0.0f);
    }
    else
    {
        delete pSafeZone;
        pSafeZone = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057D1A0 XB1.2.1 ? PC1.2 0x0057D090 PC1.1 0x00570A50 PC1.0 0x00570C60 XB1.0 ?.
void InterfaceManager::ClearReferencePointers(TESObjectREFR* apRef)
{
    if (pPickRef == apRef)
        this->pPickRef = 0;
    if (pReticleRef == (TESObjectREFR*)apRef)
        this->pReticleRef = 0;
    if (pCrossHairRef == (TESObjectREFR*)apRef)
        this->pCrossHairRef = 0;
    if (pActivateRef == (TESObjectREFR*)apRef)
        this->pActivateRef = 0;
    if (pTelekinesisRef == (TESObjectREFR*)apRef)
        this->pTelekinesisRef = 0;
    HUDInfoMenu::ClearLastObjectIfItIs(apRef);
}

void NiDrawScene(NiCamera* pkCamera, NiAVObject* pkScene, NiCullingProcess& kCuller, NiVisibleArray* pkVisibleSet);
void EndAndDisplayFrame();

// Signals the render semaphore of the parallel update manager. Inlined by the game.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void SignalMenuRenderSema()
{
    if (NiParallelUpdateTaskManager::Get())
    {
        NiParallelUpdateTaskManager::Get()->SignalRenderSema();
    }
}

// Renders the menu scene graph.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057F170 XB1.2.1 0x822DE168 PC1.2 0x0057F0C0 PC1.1 0x005718F0 PC1.0 0x00571AC0 XB1.0 ?.
void InterfaceManager::Click(BSRenderedTexture* ap3DTarget)
{
    BSRenderedTexture* pTarget = ap3DTarget;
    NiNode* pRoot = (NiNode*)(NiRefObject*)sp3DSceneGraph;
    NiCullingProcess* pculler = static_cast<SceneGraph*>(pRoot)->pCuller;
    NiD3DRenderer* pr = ((NiD3DRenderer*)NiRenderer::GetRenderer());
    BSCullingProcess bsCuller(pculler->GetVisibleSet());
    bool bStarted = false;
    NiPointer<NiAccumulator> spoldAccum = pr->GetAccumulator();
    BSShaderManager::GetAccumulator();
    BSShaderAccumulator::SetInterface(true);
    if (NiRenderer::GetRenderer()->GetFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME
        && NiRenderer::GetRenderer()->GetOffScreenFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME)
    {
        if (pTarget)
            BSRenderedTexture::StartOffscreen(6, pTarget->GetRenderTargetGroup());
        else
            BSRenderedTexture::Start(6, 0);
        bStarted = true;
    }
    else pr->ClearBuffer(0, 6);
    bool b3dVis;
    float fRadius = pRoot->GetWorldBound().m_fRadius;
    if (fRadius == 0.0f)
        b3dVis = false;
    else
    {
        b3dVis = true;
        if (NiParallelUpdateTaskManager::ms_pkManager)
        {
            if (NiParallelUpdateTaskManager::ms_pkManager->IsActive())
                NiParallelUpdateTaskManager::EndUpdate_AddSignalRenderSemaTask();
            NiParallelUpdateTaskManager::WaitRenderSema(0xFFFFFFFF);
        }
        NiDrawScene((NiCamera*)static_cast<SceneGraph*>(pRoot)->spCamera.m_pObject, (NiAVObject*)pRoot, *pculler, 0);
        SignalMenuRenderSema();
    }
    if (pTarget)
    {
        BSRenderedTexture::StopOffscreen();
        BSRenderedTexture::Start(7, 0);
        BSImageSpaceShader* pShader = (BSImageSpaceShader*)BSShaderManager::GetSDInfo(0xC)->spShader.m_pObject;
        BSShaderManager::RenderImageSpaceEffect(pShader, pr, pTarget, 0);
    }
    else if (b3dVis && pr->Check_RenderTargetGroupActive())
        pr->Do_ClearBuffer(0, 6);
    Tile* ploading;
    if (Menu::xMenuList.GetSize() > 6 && (ploading = Menu::xMenuList.GetAt(6)) != 0)
        ploading->UpdateChildren(0);
    else
        Tile::UpdateAll();
    if (bNeedToUpdate)
        pRoot->Update(0.0f, false);
    this->bNeedToUpdate = 0;
    NiNode* pScene = (NiNode*)(NiRefObject*)spSceneGraph;
    pr->SetCameraData((NiCamera*)static_cast<SceneGraph*>(pScene)->spCamera.m_pObject);
    if (MoviePlayer::GetPlayingBackground())
        MoviePlayer::Update(0, 1);
    if (NiParallelUpdateTaskManager::ms_pkManager)
    {
        if (NiParallelUpdateTaskManager::ms_pkManager->IsActive())
            NiParallelUpdateTaskManager::EndUpdate_AddSignalRenderSemaTask();
        NiParallelUpdateTaskManager::WaitRenderSema(3);
    }
    bsCuller.NiCullingProcess::Process((NiCamera*)static_cast<SceneGraph*>(pScene)->spCamera.m_pObject, pScene, 0);
    BSShaderAccumulator::SetInterface(false);
    SignalMenuRenderSema();
    if (bStarted)
        EndAndDisplayFrame();
}

// Sends the leave event of a tile to its menu. Inlined by the game.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057F9F0 XB1.2.1 0x822DEF30 PC1.2 0x0057F940 PC1.1 0x00573840 PC1.0 0x00573A10 XB1.0 ?.
void InterfaceManager::SetCurrentFocusTarget(Tile* apTarget, SInt32 aiType, SInt32 aiDir)
{
    if (apTarget && apTarget->GetFloat(Tile::eXList) == 109.0f)
    {
        SInt32 itype = 0;
        Tile* pscroll = apTarget->GetParent()->GetFirstRefCopy(Tile::eXScroll, itype);
        if (pscroll)
        {
            pscroll->Set(Tile::eUser5, -999999.0f);
            pscroll->Set(Tile::eUser5, apTarget->GetFloat(Tile::eXScroll));
            pscroll->Set(Tile::eUser5, 0.0f);
        }
    }
    if (pMouseOverTarget && pMouseOverTarget != apTarget && pMouseOverTarget->GetFloat(Tile::eXDefault) > 0.0f)
    {
        ++iLastXDefault;
        this->pMouseOverTarget->Set(Tile::eXDefault, (float)this->iLastXDefault);
    }
    if (apTarget)
    {
        if (pOverTileTarget)
        {
            pOverTileTarget->Set(Tile::eMouseOver, 0.0f);
            pOverTileTarget->GetMenu()->DoLeave((SInt32)pOverTileTarget->GetFloat(Tile::eID), pOverTileTarget);
        }
        pOverTileTarget = 0;
        pOverTileMenu = 0;
    }
    if (!apTarget)
    {
        if (this->pMouseOverTarget)
        {
            this->pMouseOverTarget->Set(Tile::eMouseOver, 0.0f);
            this->pMouseOverTarget->GetMenu()->DoLeave((SInt32)this->pMouseOverTarget->GetFloat(Tile::eID), this->pMouseOverTarget);
        }
        ClearOverTileTarget(false);
        this->pMouseOverTarget = 0;
    }
    else if (aiType == 0xFDD && this->pMouseOverTarget != apTarget)
    {
        if (this->pMouseOverTarget)
        {
            this->pMouseOverTarget->Set(Tile::eMouseOver, 0.0f);
            this->pMouseOverTarget->GetMenu()->DoLeave((SInt32)this->pMouseOverTarget->GetFloat(Tile::eID), this->pMouseOverTarget);
        }
        this->pMouseOverTarget = apTarget;
        if (apTarget->GetFloat(Tile::eXDefault) > 0.0f)
        {
            ++this->iLastXDefault;
            this->pMouseOverTarget->Set(0xFF0, this->iLastXDefault);
        }
        apTarget->Set(Tile::eMouseOver, 1.0f);
        this->pMouseOverTarget->GetMenu()->DoEnter((SInt32)this->pMouseOverTarget->GetFloat(Tile::eID), this->pMouseOverTarget);
    }
    else if (aiType == 0xFE1)
    {
        SInt32 iSound = (SInt32)apTarget->GetFloat(Tile::eClickSound);
        if (iSound)
            InterfaceManager::PlayMenuSound(iSound);
        apTarget->Set(Tile::eClickCountAfter, apTarget->GetFloat(Tile::eClickCountBefore) + 1.0f);
        apTarget->Set(Tile::eClicked, 1.0f);
        apTarget->Set(Tile::eClicked, 0.0f);
        apTarget->GetMenu()->DoClick((SInt32)apTarget->GetFloat(Tile::eID), apTarget);
        apTarget->UpdateChildren(0);
        if (this->pMouseOverTarget && (!this->pMouseOverTarget->IsVisible() || this->pMouseOverTarget->GetFloat(Tile::eTarget) != 2.0f))
        {
            this->pMouseOverTarget->Set(Tile::eMouseOver, 0.0f);
            this->pMouseOverTarget->GetMenu()->DoLeave((SInt32)this->pMouseOverTarget->GetFloat(Tile::eID), this->pMouseOverTarget);
            ClearOverTileTarget(false);
            this->pMouseOverTarget = 0;
        }
    }
}

// Creates a lit menu root node with its own ambient light. Inlined by the game.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057ED20 XB1.2.1 0x822DDD00 PC1.2 0x0057EC70 PC1.1 0x005733B0 PC1.0 0x00573580 XB1.0 ?.
SceneGraph* InterfaceManager::CreateSceneGraph(SceneGraph* apGraph, const char* apName, bool abIsBuffer)
{
    if (!apGraph)
        apGraph = new SceneGraph((char*)apName, false, 0);
    NiMatrix3 rot;
    rot.SetEntry(0, 0, 0.0f);
    rot.SetEntry(0, 1, 0.0f);
    rot.SetEntry(0, 2, 1.0f);
    rot.SetEntry(1, 0, 1.0f);
    rot.SetEntry(1, 1, 0.0f);
    rot.SetEntry(1, 2, 0.0f);
    rot.SetEntry(2, 0, 0.0f);
    rot.SetEntry(2, 1, 1.0f);
    rot.SetEntry(2, 2, 0.0f);
    apGraph->GetCamera()->SetRotate(rot);
    NiZBufferProperty* pzBuffer = new NiZBufferProperty;
    pzBuffer->SetZBufferTest(true);
    pzBuffer->SetZBufferWrite(false);
    apGraph->AttachProperty(pzBuffer);
    apGraph->AttachProperty(spAlphaProp);
    if (!abIsBuffer)
    {
        pFaderManager->AddRoot(apGraph, fOneToOneDistance, true);
        pInterfaceRoot = new NiNode;
#if OBLIVION_VERSION < OBLIVION_1_1_425
        BS_ASSERT_MSG(pInterfaceRoot, "", "C:\\Projects\\tes4\\Oblivion\\Interface\\InterfaceManager.cpp", 2913);
#else
        if (!pInterfaceRoot)
            BSShaderManagerAssert("", ".\\Interface\\InterfaceManager.cpp", 0xB6D);
#endif
        pInterfaceRoot->SetName("InterfaceManager: Main Root");
        apGraph->AttachChild(pInterfaceRoot, false);
        pInterfaceRoot->SetTranslate(NiPoint3(0.0f, this->fOneToOneDistance, 0.0f));
        NiDirectionalLight* plight = new NiDirectionalLight;
        plight->SetName("MainSceneLight");
        plight->SetAmbientColor(NiColor(1.0f, 1.0f, 1.0f));
        plight->AttachAffectedNode(pInterfaceRoot);
        pInterfaceRoot->AttachChild(plight, true);
        NiVertexColorProperty* pvertexColor = new NiVertexColorProperty;
        pvertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_AMB_DIFF);
        pvertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
        pInterfaceRoot->AttachProperty(pvertexColor);
        pCursorRoot = new NiNode;
#if OBLIVION_VERSION < OBLIVION_1_1_425
        BS_ASSERT_MSG(pCursorRoot, "", "C:\\Projects\\tes4\\Oblivion\\Interface\\InterfaceManager.cpp", 2931);
#else
        if (!pCursorRoot)
            BSShaderManagerAssert("", ".\\Interface\\InterfaceManager.cpp", 0xB7F);
#endif
        pCursorRoot->SetName("InterfaceManager: Cursor Root");
        apGraph->AttachChild(pCursorRoot, false);
        pCursorRoot->SetTranslate(NiPoint3(0.0f, this->fOneToOneDistance, 0.0f));
        plight = new NiDirectionalLight;
        plight->SetName("CursorSceneLight");
        plight->SetAmbientColor(NiColor(1.0f, 1.0f, 1.0f));
        plight->AttachAffectedNode(pCursorRoot);
        pCursorRoot->AttachChild(plight, true);
        pvertexColor = new NiVertexColorProperty;
        pvertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_AMB_DIFF);
        pvertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
        pCursorRoot->AttachProperty(pvertexColor);
        pFaderManager->AddRoot(apGraph, this->fOneToOneDistance, false);
    }
    else
        apGraph->SetCameraFOV(35.0f, false);
    return apGraph;
}

SInt32 HavokPrintf(UInt32 auiLevel, const char* apFormat, ...);

// The per-frame update below and the console key handler it calls.
// GLOBAL PC1.2.1 0x00B02E1C XB1.2.1 ? PC1.2 0x00B02E1C PC1.1 0x00AEAB54 PC1.0 0x00AD5244 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextTopBottomOffset;
// GLOBAL PC1.2.1 0x00B12DB4 XB1.2.1 ? PC1.2 0x00B12DB4 PC1.1 0x00AFA858 PC1.0 0x00AE1308 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextFont;
#include "TESShared/BSTimer.h"
// GLOBAL PC1.2.1 0x00B387A0 XB1.2.1 ? PC1.2 0x00B387A0 PC1.1 0x00AF885C PC1.0 0x00ADF8C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCantQuickSave;
// GLOBAL PC1.2.1 0x00B387A8 XB1.2.1 ? PC1.2 0x00B387A8 PC1.1 0x00AF83B8 PC1.0 0x00ADF430 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCantQuickLoad;
// GLOBAL PC1.2.1 0x00B03E1C XB1.2.1 ? PC1.2 0x00B03E1C PC1.1 0x00AC5A2C PC1.0 0x00AB0434 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection>* pLockLevelNames[6];

// One line of the console's reference description. Inlined by the game.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void InterfaceManager_DebugLine(const char* apText, SInt32 aiY)
{
    DebugText::Instance(true)->Print(apText, 640.0f, (float)aiY, 2, (UInt32)-1, -1.0f, 0);
}

// Reads the buffered key changes, dropping repeats, and returns the typed code of the last one. Inlined by the game.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline UInt32 InterfaceManager_ReadKeys(InterfaceManager* apThis, UInt32* apKey)
{
    SInt32 iState;
    while ((iState = appMain->GetControls()->GetBufferedKeyStateChange(apKey)) == 2)
    {
        apThis->uKeyDownTime = appTimer.GetTime();
        apThis->uKeyRepeatStartTime = 0;
        apThis->iRepeatingKey = 0;
        apThis->GetChar(KEY_EVENT_UP, *apKey);
    }
    return apThis->GetChar((KEY_EVENT_TYPE)iState, *apKey);
}

// Disabled focus value of a tile (no focus).
// GLOBAL PC1.2.1 0x00A690E0 XB1.2.1 ? PC1.2 0x00A69378 PC1.1 0x00A36478 PC1.0 0x00A256F0 XB1.0 ?. Name src: inferred
static const float kfNoFocus = -99.0f;

// Handles a menu key of the top menu: the arrows (1-4) move the focus along the tiles' xbox navigation traits,
// skipping tiles that cannot take focus and entering lists at their highest focus child; the other buttons press
// the tile their trait names, starting from the focused tile and walking up its parents. -2 presses the focused tile.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00580BA0 XB1.2.1 0x822DB4A0 PC1.2 0x00580AF0 PC1.1 0x00574680 PC1.0 0x00574840 XB1.0 ?.
void InterfaceManager::DoGamepadEvent(Interface::enumGamepadButtons aiButton)
{
    Controls* pcontrols = appMain->GetControls();
    Menu* pFrontMenu = MenuManager::Instance(true)->GetFrontmostMenu();
    Tile* pmenutile = pFrontMenu ? pFrontMenu->GetMenuTile() : 0;
    if (!pFrontMenu)
        return;
    if (pFrontMenu->DoGamepad(aiButton, 1.0f) || !pmenutile || !aiButton)
        return;
    SInt32 itype;
    UInt32 uiId;
    if (aiButton == Interface::eButtonDPadUp || aiButton == Interface::eButtonDPadDown || aiButton == Interface::eButtonDPadLeft || aiButton == Interface::eButtonDPadRight)
    {
        bMouseInMotion = false;
        itype = 0xFDD;
        uiId = 0;
        if (aiButton == Interface::eButtonDPadUp)
            uiId = 0xFF1;
        else if (aiButton == Interface::eButtonDPadDown)
            uiId = 0xFF2;
        else if (aiButton == Interface::eButtonDPadLeft)
            uiId = 0xFF3;
        else if (aiButton == Interface::eButtonDPadRight)
            uiId = 0xFF4;
        Tile* pTargetTile = pMouseOverTarget;
        if (!pTargetTile)
        {
            SInt32 imax_focus = 0x80000000;
            Tile* pFocus = ScanForMaxFocus(imax_focus, pTargetTile);
            SetCurrentFocusTarget(pFocus, 0xFDD, 0);
            if (pFocus)
                return;
            Tile* ptarget = pmenutile->GetFirstRefCopy(uiId, itype);
#ifdef VIBLIVION_SDL
            if (!ptarget && (pFocus = GamepadUI::SpatialNext(0, pmenutile, aiButton)) != 0)
            {
                SetCurrentFocusTarget(pFocus, 0xFDD, 0);   // a menu without focus traits: its first tile
                return;
            }
#endif
            if (!ptarget)
                return;
            SInt32 iid = (SInt32)ptarget->GetFloat(Tile::eClickSound);
            if (iid)
                InterfaceManager::PlayMenuSound(iid);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            ptarget->Set(Tile::eClickCountAfter, (float)(ptarget->GetFloat(Tile::eClickCountBefore) + 1.0f));
#else
            ptarget->Set(Tile::eClickCountAfter, (float)(ptarget->GetFloat(Tile::eClickCountBefore) + 1.0));
#endif
            ptarget->Set(Tile::eClicked, 1.0f);
            ptarget->Set(Tile::eClicked, 0.0f);
            pFrontMenu->DoClick((SInt32)ptarget->GetFloat(Tile::eID), ptarget);
            return;
        }
        Tile* pnext = pTargetTile->GetFirstRefCopy(uiId, itype);
#ifdef VIBLIVION_SDL
        if (!pnext)   // no trait that way: the nearest tile that way
        {
            Menu* pFocusMenu = pTargetTile->GetMenu();
            pnext = GamepadUI::SpatialNext(pTargetTile, pFocusMenu ? pFocusMenu->GetMenuTile() : pmenutile, aiButton);
            itype = 0xFDD;
        }
#endif
        BSSimpleList<Tile*> xlast;
        xlast.AddHead(pTargetTile);
        bool bFound = false;
        while (pnext)
        {
            if (xlast.IsInList(pnext) || (pnext->GetFloat(Tile::eVisible) != 1.0f && pnext->GetFloat(Tile::eTarget) == 2.0f && pnext->GetFloat(Tile::eXDefault) != kfNoFocus))
            {
                bFound = true;
                break;
            }
            xlast.AddHead(pnext);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            if (pnext->GetFloat(Tile::eXList) == 108.0f)
#else
            if (pnext->GetFloat(Tile::eXList) == 108.0)
#endif
            {
                // A list: enter it at the visible child with the highest focus value.
                SInt32 imax_count = 0;
                Tile* pBest = 0;
                for (NiTListItem<Tile*>* elem = pnext->xChildren.m_pkTail; elem; )
                {
                    Tile* pChild = elem->m_element;
                    elem = elem->m_pkPrev;
                    if (pChild->IsVisible() && pChild->GetValue(Tile::eXDefault))
                    {
                        SInt32 icount = (SInt32)pChild->GetFloat(Tile::eXDefault);
                        if (icount > imax_count)
                        {
                            imax_count = icount;
                            pBest = pChild;
                        }
                    }
                }
                if (pBest)
                {
                    pnext = pBest;
                    continue;
                }
            }
            pnext = pnext->GetFirstRefCopy(uiId, itype);
        }
        if (bFound && pnext && xlast.IsInList(pnext) && !(pnext->GetFloat(Tile::eVisible) != 1.0f && pnext->GetFloat(Tile::eTarget) == 2.0f && pnext->GetFloat(Tile::eXDefault) != kfNoFocus))
            pnext = 0;
        xlast.RemoveAll();
#ifdef VIBLIVION_SDL
        if (!pnext && itype == 0xFDD)   // the traits led to nothing focusable (a hidden &next): the nearest tile
        {
            Menu* pFocusMenu = pTargetTile->GetMenu();
            pnext = GamepadUI::SpatialNext(pTargetTile, pFocusMenu ? pFocusMenu->GetMenuTile() : pmenutile, aiButton);
        }
#endif
        if (pnext)
        {
            if (pnext != pTargetTile && itype == 0xFDD && appMain->GetAudioManager())
            {
                TESGameSoundHandle* pSound = appMain->GetAudioManager()->GetSoundHandleByEditorName("UIMenuFocus", 0x121, true);
                if (pSound)
                {
                    pSound->Play(false);
                    delete pSound;
                }
            }
            SetCurrentFocusTarget(pnext, itype, uiId);
        }
        else
            SetCurrentFocusTarget(pTargetTile, itype, uiId);
        return;
    }

    // Other buttons go to every visible menu first, from the front.
    for (NiTListItem<Tile*>* elem = pMenusRoot->xChildren.m_pkTail; elem; )
    {
        Tile* ptile = elem->m_element;
        elem = elem->m_pkPrev;
        Menu* pmenu;
        if (ptile && (pmenu = ptile->GetMenu()) != 0 && ptile->IsVisible()
            && pmenu->DoGamepad(aiButton, (float)pcontrols->CheckMenuButton(aiButton)))
        {
            pcontrols->ClearMenuButton(aiButton);
            return;
        }
    }
    if (aiButton == Interface::eButtonStart && !MenuManager::Instance(true)->IsMenuOpen(Interface::ePauseMenu)
        && !MenuManager::Instance(true)->IsMenuOpen(Interface::eMainMenu)
        && !MenuManager::Instance(true)->IsMenuOpen(Interface::eLoadingMenu) && !MessageMenu::PauseMenuDisabled())
        Interface::CreatePauseMenu();
    uiId = 0;
    if (aiButton == Interface::eButtonA)
        uiId = 0xFF7;
    else if (aiButton == Interface::eButtonB)
        uiId = 0xFF8;
    else if (aiButton == Interface::eButtonX)
        uiId = 0xFF9;
    else if (aiButton == Interface::eButtonY)
        uiId = 0xFFA;
    else if (aiButton == Interface::eButtonRT)
        uiId = 0xFFC;
    else if (aiButton == Interface::eButtonLT)
        uiId = 0xFFB;
    else if (aiButton == Interface::eButtonRB)
        uiId = 0xFFE;
    else if (aiButton == Interface::eButtonLB)
        uiId = 0xFFD;
    else if (aiButton == Interface::eButtonStart)
        uiId = 0x1001;
    Tile* pFocus = this->pMouseOverTarget;
    if (!pFocus && !(pFocus = pOverTileTarget))
        pFocus = pmenutile;
    while (pFocus && !pFocus->IsVisible())
    {
        pFocus = pFocus->GetParent();
        if (!pFocus)
            return;
    }
    if (!pFocus)
        return;
    Tile* ptarget = pFocus->GetFirstRefCopy(uiId, itype);
    for (Tile* pparent = pFocus; !ptarget && pparent; )
    {
        pparent = pparent->GetParent();
        if (pparent)
            ptarget = pparent->GetFirstRefCopy(uiId, itype);
    }
    if (aiButton == Interface::eButtonClick)
    {
        ptarget = pFocus;
        aiButton = Interface::eButtonA;
    }
    if (ptarget && ptarget->IsVisible() && ptarget->GetFloat(Tile::eTarget) == 2.0f && (itype == 0xFE1 || itype == 0xFDF))
    {
        if (itype == 0xFDF)
            iModifierKeys |= 4;
        SInt32 iid = (SInt32)ptarget->GetFloat(Tile::eClickSound);
        if (iid)
            InterfaceManager::PlayMenuSound(iid);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        ptarget->Set(Tile::eClickCountAfter, (float)(ptarget->GetFloat(Tile::eClickCountBefore) + 1.0f));
#else
        ptarget->Set(Tile::eClickCountAfter, (float)(ptarget->GetFloat(Tile::eClickCountBefore) + 1.0));
#endif
        ptarget->Set(Tile::eClicked, 1.0f);
        ptarget->Set(Tile::eClicked, 0.0f);
        ptarget->GetMenu()->DoClick((SInt32)ptarget->GetFloat(Tile::eID), pFocus);
        if (itype == 0xFDF)
            this->iModifierKeys &= 0xFFFB;
        pcontrols->ClearMenuButton(aiButton);
        pcontrols->ClearMenuButton(Interface::eButtonBack);
        return;
    }
    if (aiButton == Interface::eButtonA && pFocus->GetFloat(Tile::eTarget) == 2.0f)
    {
        SInt32 iid = (SInt32)pFocus->GetFloat(Tile::eClickSound);
        if (iid)
            InterfaceManager::PlayMenuSound(iid);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pFocus->Set(Tile::eClickCountAfter, (float)(pFocus->GetFloat(Tile::eClickCountBefore) + 1.0f));
#else
        pFocus->Set(Tile::eClickCountAfter, (float)(pFocus->GetFloat(Tile::eClickCountBefore) + 1.0));
#endif
        pFocus->Set(Tile::eClicked, 1.0f);
        pFocus->Set(Tile::eClicked, 0.0f);
        pFocus->GetMenu()->DoClick((SInt32)pFocus->GetFloat(Tile::eID), pFocus);
        pcontrols->ClearMenuButton(Interface::eButtonA);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057DE00 XB1.2.1 ? PC1.2 0x0057DD30 PC1.1 - PC1.0 - XB1.0 ?.
bool EditableTextField::StringIsOk(char* sString)
{
    float fX;
    float fY;
    FontManager* pManager = FontManager::Instance();
    pManager->pFont[iFontIdx]->GetStringDimensions(sString, fX, fY, -1, 2147483648.0f, false, 0);
    return (SInt32)fX <= iMaxPixelSize;
}

// FUNCTION PC1.2.1 0x0057FE70 XB1.2.1 ? PC1.2 0x0057FDC0 PC1.1 0x00574E50 PC1.0 0x00575010 XB1.0 ?.
EditableTextField::EditableTextField()
{
    bEditing = false;
    iCurPos = 0;
    bCursorOn = false;
    iMaxPixelSize = -1;
    uLastBlinkTime = 0;
    iFontIdx = 1;
}

// FUNCTION PC1.2.1 0x0057FEB0 XB1.2.1 0x822F5F18 PC1.2 0x0057FE00 PC1.1 0x00574E90 PC1.0 0x00575050 XB1.0 ?.
EditableTextField::~EditableTextField()
{
#ifdef VIBLIVION_SDL
    PadKeyboardMenu::FieldEditing(this, false);
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057D2F0 XB1.2.1 ? PC1.2 0x0057D1E0 PC1.1 0x00570D80 PC1.0 0x00570F90 XB1.0 ?.
bool EditableTextField::EditingText()
{
    return bEditing;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057FF20 XB1.2.1 0x822E0400 PC1.2 0x0057FE70 PC1.1 0x00574EF0 PC1.0 0x005750B0 XB1.0 ?.
void EditableTextField::SetText(const char* sDefaultText)
{
    sText.Set(sDefaultText, 0);
    sDisplayText.Set(sDefaultText, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057DD90 XB1.2.1 ? PC1.2 0x0057DCC0 PC1.1 0x00572430 PC1.0 0x00572600 XB1.0 ?.
void EditableTextField::SetEditing(bool bEditingText)
{
    if (!bEditing && bEditingText)
        iCurPos = sText.Length();
    bEditing = bEditingText;
#ifdef VIBLIVION_SDL
    PadKeyboardMenu::FieldEditing(this, bEditingText);   // the pad's on-screen keyboard types into it
#endif
}

#include "TESShared/BSTimer.h"
#include "Oblivion/Interface/Interface.h"
#include "TESShared/MenuGameSettings.h"

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057D2D0 XB1.2.1 ? PC1.2 0x0057D1C0 PC1.1 0x00570D60 PC1.0 0x00570F70 XB1.0 ?.
void EditableTextField::SetFont(SInt32 iFont)
{
    if (iFont >= 1 && iFont <= 3)
        iFontIdx = iFont - 1;
    else
        iFontIdx = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057FF50 XB1.2.1 0x822E0450 PC1.2 0x0057FEA0 PC1.1 0x00574F20 PC1.0 0x005750E0 XB1.0 ?.
void EditableTextField::HandleKey(SInt32 iKey)
{
    if (!bEditing)
        return;
    BSStringT<char>* pText = &sText;
    char sTemp[0x400];
    if (!pText->Length())
        sTemp[0] = 0;
    else
        strcpy(sTemp, pText->m_data);
    SInt32 iLength = sText.Length();
    switch (iKey)
    {
    case 0x80000000:
        if ((SInt32)iCurPos > 0)
        {
            SInt32 iCharIdx = iCurPos - 1;
            for (SInt32 i = iCharIdx; i < iLength; i++)
                sTemp[i] = sTemp[i + 1];
            iCurPos = iCharIdx;
            sTemp[iLength - 1] = 0;
            pText->Set(sTemp, 0);
        }
        break;
    case 0x80000007:
        if ((SInt32)iCurPos < iLength)
        {
            for (SInt32 i = iCurPos; i < iLength; i++)
                sTemp[i] = sTemp[i + 1];
            sTemp[iLength - 1] = 0;
            pText->Set(sTemp, 0);
        }
        break;
    case 0x80000001:
        if ((SInt32)iCurPos > 0)
            iCurPos--;
        break;
    case 0x80000006:
        iCurPos = iLength;
        break;
    case 0x80000002:
        if ((SInt32)iCurPos < iLength)
            iCurPos++;
        break;
    case 0x80000005:
        iCurPos = 0;
        break;
    case 0x80000008:
        bEditing = false;
        break;
    case 0x80000009:
    case 0x8000000A:
        break;
    default:
    {
        SInt32 i = iLength;
        for (; i > (SInt32)iCurPos; i--)
            sTemp[i] = sTemp[i - 1];
        sTemp[i] = (char)iKey;
        sTemp[iLength + 1] = 0;
        if (iMaxPixelSize == -1 || StringIsOk(sTemp))
        {
            iCurPos++;
            pText->Set(sTemp, 0);
        }
        break;
    }
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x00438DB0 XB1.2.1 0x82627998 PC1.2 F0x004BCE80 PC1.1 F0x0061B8B0 PC1.0 F0x0061BB20 XB1.0 ?.
const char* EditableTextField::GetEnteredText()
{
    return sText.m_data;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057DDE0 XB1.2.1 ? PC1.2 0x0057DD10 PC1.1 0x00570D90 PC1.0 0x00570FA0 XB1.0 ?.
void EditableTextField::BlinkCursor()
{
    UInt32 uCurTime = appTimer.GetTime();
    if (uCurTime - uLastBlinkTime > 500)
    {
        bCursorOn = !bCursorOn;
        uLastBlinkTime = uCurTime;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00580120 XB1.2.1 0x822E0710 PC1.2 0x00580070 PC1.1 0x00575110 PC1.0 0x005752D0 XB1.0 ?.
const char* EditableTextField::GetDisplayText()
{
    char sTemp[0x400];
    char sNewText[0x400];
    SInt32 iLength = sText.Length();
    if (!sText.Length())
        sNewText[0] = 0;
    else
        strcpy(sNewText, sText.m_data);
    SInt32 iOldCharIdx = 0;
    SInt32 iNewCharIdx = 0;
    for (; iOldCharIdx <= iLength; iOldCharIdx++, iNewCharIdx++)
    {
        if (bEditing && iOldCharIdx == iCurPos)
            sTemp[iNewCharIdx++] = bCursorOn ? '|' : 0x7F;
        sTemp[iNewCharIdx] = sNewText[iOldCharIdx];
    }
    sTemp[iNewCharIdx] = 0;
    sDisplayText.Set(sTemp, 0);
    if (!sDisplayText.Length())
        sDisplayText.Set(" ", 0);
    return sDisplayText.m_data;
}

// GLOBAL PC1.2.1 0x00B11908 XB1.2.1 ? PC1.2 0x00B11908 PC1.1 0x00AF5124 PC1.0 0x00ADC40C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bUseFuzzyPicking;
// GLOBAL PC1.2.1 0x00B11910 XB1.2.1 ? PC1.2 0x00B11910 PC1.1 0x00AF512C PC1.0 0x00ADC414 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iMaxViewCasterPicksFuzzy;
// GLOBAL PC1.2.1 0x00B11918 XB1.2.1 ? PC1.2 0x00B11918 PC1.1 0x00AF5104 PC1.0 0x00ADC3EC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iMaxViewCasterPicksHavok;
// GLOBAL PC1.2.1 0x00B11920 XB1.2.1 ? PC1.2 0x00B11920 PC1.1 0x00AF510C PC1.0 0x00ADC3F4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iMaxViewCasterPicksGamebryo;

NiAVObject* GetAVObjectForCollidable(hkCollidable* apCollidable);
void InitCustomPick2Collisions();
// Picks the meshes of a reference's 3D along a ray.
bool PickDistance(NiPick* apPick, NiPoint3* apOrigin, NiPoint3* apDir, float afDist, NiAVObject* apRoot, bool abClear);

extern SettingT<INISettingCollection> bPreventHavokAddClutter;
extern SettingT<INISettingCollection> bPreventHavokAddAll;

// Finds the reference under the crosshair, with the Havok sphere cast or a Gamebryo pick along the player's
// view, records it and the hit point, and updates the HUD info for it.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005806D0 XB1.2.1 0x822D9DC8 PC1.2 0x00580620 PC1.1 0x00572B00 PC1.0 0x00572CD0 XB1.0 ?.
void InterfaceManager::RefreshActivateREFR()
{
    Tile* pMenu = (Tile*)Tile::GetMenuByClass(Interface::eHUDInfoMenu);
    if (!pMenu)
        pMenu = HUDInfoMenu::Create();
    TESObjectREFR* pResult = 0;
    TESObjectREFR* pTarget = 0;
    NiPoint3 kPos;
    if (p1stPersonCamera)
        kPos = p1stPersonCamera->GetWorldTransform().m_Translate;
    else
    {
        kPos = pPlayer->GetLocationOnReference();
        float fEyeHeight = pPlayer->GetEyeHeight();
        kPos.z = fEyeHeight * pPlayer->GetScale() + kPos.z;
    }
    NiMatrix3 kRotate;
    kRotate.MakeZRotation(pPlayer->GetHeading());
    NiMatrix3 kPitch;
    kPitch.MakeXRotation(pPlayer->GetAngleX());
    kRotate = kRotate * kPitch;
    NiPoint3 kDir(kRotate.GetEntry(0, 1), kRotate.GetEntry(1, 1), kRotate.GetEntry(2, 1));
    float fDist = (float)iPickDistance;
    if (pPlayer->GetTelekinesisSelected())
        fDist = (float)pPlayer->GetActorValue(ActorValue::TELEKINESIS) + fDist;
    if (!pMenu)
        return;
    float fFound = 0.0f;
    TESObjectREFR* pRef = 0;
    iPickStage = 1;
    if (bActivatePickUseGamebryoPick.uValue.b || bPreventHavokAddClutter.uValue.b
        || bPreventHavokAddAll.uValue.b)
    {
        NiPick kPick;
        CFilter kFilter = pPlayer->GetCollisionFilter();
        if (tes->PickWorldDistance(&kPick, kPos, kDir, fDist, 0x1F))
        {
            for (UInt32 i = 0; i < kPick.GetResults().GetSize(); ++i)
            {
                pRef = TESObjectREFR::FindReferenceFor3D(kPick.GetResults().GetAt(i)->GetAVObject());
                if (pRef != pPlayer)
                {
                    fFound = kPick.GetResults().GetAt(i)->GetDistance();
                    break;
                }
                pRef = 0;
            }
        }
    }
    else
    {
        iPickStage = 2;
        bhkCharacterController* pController;
        if (!pViewCaster->IsInitialized() && pPlayer && (pController = pPlayer->GetCharController()) != 0)
        {
            CFilter kFilter = pController->GetCollisionFilter();
            this->pViewCaster->Init(*fActivatePickSphereRadius.GetFloatPtr(), kFilter.GetGroup());
        }
        iPickStage = 3;
        if (this->pViewCaster->IsInitialized())
        {
            iPickStage = 0x21;
            if (pPlayer->GetParentCell() && this->pViewCaster->GetWorld() != pPlayer->GetParentCell()->GetBHKWorld())
                this->pViewCaster->Add(pPlayer->GetParentCell()->GetBHKWorld());
            iPickStage = 0x22;
            UInt32 uiGroup = pPlayer->GetCollisionFilter().GetGroup();
            if (this->pViewCaster->GetShapeGroup() != uiGroup)
                this->pViewCaster->SetShapeGroup(uiGroup);
            iPickStage = 0x23;
            pRef = this->pViewCaster->FindActivateREFR(kPos, kDir, fDist, fFound, bFuzzyActivatePick);
        }
    }
    iPickStage = 4;
    if (pRef)
    {
        if (pRef->IsActor())
            HUDReticle::SetEnemyActor((Actor*)pRef);
        if (pPlayer->GetTelekinesisSelected())
        {
            pResult = pRef;
            if (fFound <= this->iPickDistance)
                pTarget = pRef;
        }
        else
            pTarget = pRef;
    }
    else
    {
        pTarget = 0;
        pResult = 0;
    }
    pTelekinesisRef = (TESObjectREFR*)pResult;
    pActivateRef = (TESObjectREFR*)pTarget;
    pActivatePickLocation = kPos + kDir * fFound;
    iPickStage = 5;
    if (HUDInfoMenu::SetInfoForRef(pRef, this->pActivateRef == 0, 0))
        Interface::SetCrosshairTargetType(pRef);
    else
        Interface::SetCrosshairTargetType(Interface::eNone);
}

// Menu safe-zone extents computed once at startup. Names unknown.

// GLOBAL PC1.2.1 0x00B1399C XB1.2.1 ? PC1.2 0x00B1399C PC1.1 0x00AFAC54 PC1.0 0x00AE1704 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iConsoleTextXPos;
// GLOBAL PC1.2.1 0x00B139A4 XB1.2.1 ? PC1.2 0x00B139A4 PC1.1 0x00AFABD8 PC1.0 0x00AE1688 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iConsoleTextYPos;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00582160 XB1.2.1 0x822D89A0 PC1.2 0x005820B0 PC1.1 0x00575230 PC1.0 0x005753F0 XB1.0 ?.
InterfaceManager* InterfaceManager::Instance(bool abCreate, bool abInitialLoad)
{
    if (abCreate && !pInstance)
    {
        pInstance = new InterfaceManager();
        pInstance->Init(abInitialLoad);
    }
    return pInstance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00583E30 XB1.2.1 ? PC1.2 0x00583D80 PC1.1 0x005776A0 PC1.0 0x00577860 XB1.0 ?.
void InterfaceManager::Free()
{
    if (pInstance)
    {
        delete pInstance;
        pInstance = 0;
    }
}

// ---- moved from InterfaceManager.cpp: exe layout puts these in this TU ----
// FUNCTION PC1.2.1 0x00581A50 XB1.2.1 ? PC1.2 0x005819A0 PC1.1 0x005752B0 PC1.0 0x00575470 XB1.0 ?.
InterfaceManager::~InterfaceManager()
{
    if (pTargetReticle)
    {
        delete this->pTargetReticle;
        this->pTargetReticle = 0;
    }
    MenuConsole::Release();
    DebugText::Free();
    FontManager::Free();
    spSceneGraph = 0;
    if (sp3DSceneGraph)
        this->sp3DSceneGraph = 0;
    bClosingAllSupportMenus = true;
    delete pStringRoot;
    delete pMenusRoot;
    bClosingAllSupportMenus = false;
    MenuManager::Free();
    delete pCursor;
    spAlphaProp = 0;
    pInstance = 0;
    Tile::FreeTraitList();
    delete pViewCaster;
    FreeTimerList();
    Menu::FreeXMLArchive();
    for (UInt32 n = 0; n < Tile::xTextTableUser.m_usSize; n++)
    {
        Tile::StringListElement* pstringElement = reinterpret_cast<Tile::StringListElement*>(Tile::xTextTableUser.m_pBase[n]);
        if (pstringElement)
            delete pstringElement;
    }
    Tile::xTextTableUser.RemoveAll();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00581CC0 XB1.2.1 0x822D92F8 PC1.2 0x00581C10 PC1.1 0x00574250 PC1.0 0x00574410 XB1.0 ?.
void InterfaceManager::Init(bool abInitialLoad)
{
    pMenusRoot = new TileRect;
    pMenusRoot->Init(0, "InterfaceManager: Menus Root", 0);
    GetMenusRoot()->SetName("MenuRoot");
    GetMenusRoot()->Set(Tile::eLocus, 2.0f);
    GetMenusRoot()->Set(0x1771, 1003.0f);
    pMenusRoot->Set(Tile::eAlpha, 0.0f);
#ifdef VIBLIVION
    pMenusRoot->Set(Tile::eWidth, GetScreenWidth());   // the UI scale's canvas
    pMenusRoot->Set(Tile::eHeight, GetScreenHeight());
#else
    float fWidth = (float)Renderer::GetScreenWidth();
    float fHeight = (float)Renderer::GetScreenHeight();
    float fValue;
    if (fWidth > fHeight)
        fValue = fWidth / fHeight * 960.0f;
    else
        fValue = 1280.0f;
    pMenusRoot->Set(Tile::eWidth, fValue);
    float fWidth2 = (float)Renderer::GetScreenWidth();
    float fHeight2 = (float)Renderer::GetScreenHeight();
    float fValue2;
    if (fHeight2 > fWidth2)
        fValue2 = fHeight2 / fWidth2 * 1280.0f;
    else
        fValue2 = 960.0f;
    pMenusRoot->Set(Tile::eHeight, fValue2);
#endif
    pMenusRoot->Set(Tile::eCropx, GetScreenSafeX());
    pMenusRoot->Set(Tile::eCropy, GetScreenSafeY());
#ifdef VIBLIVION_SDL
    GamepadUI::UpdateHints(pMenusRoot, true);   // before any menu file reads them
#endif
    Tile::UpdateAll();
#ifdef XENON
    Menu::LoadMasterXML();
#endif
    pStringRoot = pMenusRoot->ReadFile("Data\\Menus\\strings.xml");
    Menu::RemoveFromXMLArchive("Data\\Menus\\strings.xml", 0);
    this->pStringRoot->SetParent(0, 0);
    NiNode* pDebugRoot = new NiNode;
    pDebugTextRoot = (NiNode*)pDebugRoot;
    pDebugRoot->SetName("InterfaceManager: DebugText Root");
    SetDebugTextVisible(true);
    pInterfaceRoot->AttachChild((NiNode*)this->pDebugTextRoot, false);
    NiAVObject* pRoot = (NiAVObject*)(NiRefObject*)spSceneGraph;
    pRoot->UpdateProperties();
    pRoot->UpdateEffects();
    pRoot->Update(0.0f, true);
    NiPointer<BSFogProperty> spFog = new BSFogProperty;
    spFog->SetDistance(0.0f, 0.0f);
    ((NiAVObject*)(NiRefObject*)sp3DSceneGraph)->AttachProperty(spFog);
    bDebugTextVisible = false;
    TileImage* pcursor = new TileImage;
    pcursor->Init(0, "Cursor", 0);
    pcursor->Set(Tile::eDepth, 2000.0f);
    pcursor->Set(Tile::eWidth, 64.0f);
    pcursor->Set(Tile::eHeight, 64.0f);
    pcursor->Set(Tile::eFilename, "Menus\\Misc\\cursor.dds");
    pcursor->Set(Tile::eX, 0.0f);
    pcursor->Set(Tile::eY, 0.0f);
    pcursor->Set(Tile::eVisible, 1.0f);
    pcursor->Set(Tile::eAlpha, 255.0f);
    pcursor->Set(Tile::eRed, 255.0f);
    pcursor->Set(Tile::eGreen, 255.0f);
    pcursor->Set(Tile::eBlue, 255.0f);
    pcursor->UpdateTile();
    if (!pcursor->GetModel())
        HavokPrintf(1, "The Cursor could not be created. Check art resources. \n");
    ((NiNode*)pCursorRoot)->AttachChild(pcursor->GetModel(), true);
    NiPoint3 xyz(0.0f, -1.0f, 0.0f);
    pcursor->GetModel()->SetTranslate(xyz);
    pcursor->GetModel()->UpdateProperties();
    pcursor->GetModel()->UpdateEffects();
    pcursor->GetModel()->Update(0.0f, true);
    this->pCursor = pcursor;
    UpdateCursor();
    this->pCursor->GetModel()->m_uFlags |= 1;
    if (abInitialLoad)
        Interface::CreateLoadingMenu(0);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00583E60 XB1.2.1 0x822D9C30 PC1.2 0x00583DB0 PC1.1 0x00577100 PC1.0 0x005772C0 XB1.0 ?.
void InterfaceManager::PreIdleStuff()
{
    Controls* pcontrols = appMain->GetControls();
    UpdateAllTimers();
    if (cMenuMode == 3 && !bLockMenuModeForFade)
    {
        pcontrols->ClearKeystrokes();
#ifdef VIBLIVION_SDL
        // Clear newly-pressed gamepad edge bits so activating from gameplay (e.g. vampire Feed/Pickpocket)
        // does not immediately click the default button on the opened menu's first frame.
        for (SInt32 i = 0; i < Controls::NUM_BUTTONS; i++)
        {
            UInt32 uiState = pcontrols->GetPadButtonState(i);
            if (uiState & 0x18)
                pcontrols->SetButtonState(i, uiState & ~0x18);
        }
#endif
        this->cMenuMode = 5;
        pCursor->GetModel()->SetAppCulled(false);
        pCursor->Set(Tile::eVisible, 2.0f);
        pCursor->Set(Tile::eFilename, "Menus\\Misc\\cursor.dds");
        pCursor->UpdateTile();
        ToggleReticle(0);
        HUDInfoMenu::SetInfoForRef(0, false, 0);
        pMouseOverTarget = 0;
        MenuConsole* pmc = MenuConsole::Instance(false);
        if (pmc)
            pmc->OnEnterMenuMode();
        HUDMainMenu::SetMenuMode(true, false);
        Tile* phudinfo = (Tile*)Tile::GetMenuByClass(Interface::eHUDInfoMenu);
        if (phudinfo)
            phudinfo->GetMenu()->StartFadeOut();
    }
    else if (cMenuMode == 5)
        cMenuMode = 2;
}

#ifdef VIBLIVION
// Nulls Idle()'s local picked-tile pointers if Tile::Release() / Tile::~Tile() freed spPickedTile mid-callback.
static inline void ClearInvalidPickedTile(Tile*& arpPicked, Menu*& arpMenu)
{
    if (!InterfaceManager::spPickedTile)
    {
        arpPicked = 0;
        arpMenu = 0;
    }
}
#endif

// Per-frame update of the interface: switches the HUD's menu mode, updates the cursor, sends the mouse events
// (enter, leave, clicks, wheel) to the menus under the cursor, describes the clicked reference while the console
// is open, passes typed keys to the console and the top menu, handles the quick save, console, pause and hotkey
// menu keys, and runs every open menu's idle update.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005821F0 XB1.2.1 0x822DA388 PC1.2 0x00582140 PC1.1 0x005754F0 PC1.0 0x005756B0 XB1.0 ?.
void InterfaceManager::Idle()
{
    // GLOBAL PC1.2.1 0x00B3A6F8 XB1.2.1 ? PC1.2 0x00B3A6F8 PC1.1 0x00AFAB50 PC1.0 0x00AE1600 XB1.0 ?. Name src: inferred
    static SInt32 g_iDebugTextBottom;
    Controls* pcontrols = appMain->GetControls();
#if defined(XENON) || defined(VIBLIVION_SDL)  // releasing LB drops an item dragged out of the inventory
    if (InventoryMenu::bDragging && pcontrols->CheckMenuButton(Interface::eButtonLB) == Interface::eButtonIdleEvent)
    {
        InventoryMenu::bDragging = false;
        pPlayer->DestroyMouseSpring();
    }
#endif
#ifdef VIBLIVION_SDL
    GamepadUI::UpdateHints(pMenusRoot, false);   // the hints follow the device used last
#endif
    HUDMainMenu::SetMenuMode(IsInMenuMode(), false);
    HUDReticle::Idle();
    if (cMenuMode == 1)
    {
        if (!Tile::GetMenuByClass(Interface::eHUDMainMenu))
            HUDMainMenu::Create();
        if (!Tile::GetMenuByClass(Interface::eHUDInfoMenu))
            HUDInfoMenu::Create();
        if (pJailSpeaker)
        {
            this->pJailSpeaker = 0;
            pPlayer->GoToJail(true);
        }
        if (pPayFineSpeaker)
        {
            this->pPayFineSpeaker = 0;
            pPlayer->PayFine(true);
        }
        if (Interface::bIsDroppingInInventory)
        {
            pCursor->Set(Tile::eFilename, "Menus\\Misc\\cursor.dds");
            pCursor->UpdateTile();
            Interface::bIsDroppingInInventory = false;
        }
        if (Interface::bNeedLevelUpMenu)
        {
            LevelUpMenu::Create();
            Interface::bNeedLevelUpMenu = false;
        }
        pPlayer->CastEatDrinkItems();
        pPlayer->CastQueuedEnchantments();
    }
    if (this->cMenuMode == 2 || this->cMenuMode == 5)
    {
        BSStringT<char> xMessage;
#if defined(XENON) || defined(VIBLIVION_SDL)
        if (PAD_UI())
        {
#ifndef XENON
            // the pad has no cursor, but for the console and the map's stick cursor
            bool bConsole = Interface::IsConsoleVisible()
                || (MapMenu::IsMapCursorActive() && Interface::IsTopMenuID((Interface::enumMenus)1));
            pCursor->GetModel()->SetAppCulled(!bConsole);
            pCursor->Set(Tile::eVisible, bConsole ? 2.0f : 1.0f);
#endif
            if (!Interface::IsConsoleVisible())
                this->bMouseInMotion = false;
        }
#ifndef XENON
        else
        {
            pCursor->GetModel()->m_uFlags &= 0xFFFE;
            pCursor->Set(Tile::eVisible, 2.0f);
        }
#endif
#else
        pCursor->GetModel()->m_uFlags &= 0xFFFE;
        pCursor->Set(Tile::eVisible, 2.0f);
#endif
#ifdef VIBLIVION_SDL
        if (!PAD_UI())   // it shows the cursor
#endif
        UpdateCursor();
        if (!bMouseInMotion && (!pMouseOverTarget || !pMouseOverTarget->IsVisible() || pMouseOverTarget->GetFloat(Tile::eTarget) != 2.0f))
            GetDefaultFocus();
#if defined(XENON) || defined(VIBLIVION_SDL)  // the activate button clicks while the console is open; the triggers scroll
        SInt32 imouse_up = 0;
        SInt32 imouse_held = 0;
#ifndef XENON
        SInt32 imouse_down = 0;
        if (!PAD_UI())
        {
            imouse_down = pcontrols->GetMouseButton(0, 1);
            imouse_up = pcontrols->GetMouseButton(0, 2);
            imouse_held = pcontrols->GetMouseButton(0, 0);
            fMouseHeldTime = imouse_held ? fMouseHeldTime + appTimer.GetSeconds() : 0.0f;
            fMouseWheel = (float)pcontrols->GetMouseAxis(3);
        }
        else
#endif
        {
        if (MenuConsole::Instance(true)->IsVisible())
        {
#ifdef XENON
            pcontrols->GetUserAction(UACTN_ACTIVATE, (TOGGLE_FLAGS)1);
            imouse_up = pcontrols->GetUserAction(UACTN_ACTIVATE, (TOGGLE_FLAGS)3);
            imouse_held = pcontrols->GetUserAction(UACTN_ACTIVATE, (TOGGLE_FLAGS)2);
#else  // A, read as a mouse button
            SInt32 iA = pcontrols->CheckMenuButton(Interface::eButtonA);
            imouse_down = iA == Interface::eButtonDownEvent;
            imouse_up = iA == Interface::eButtonUpEvent;
            imouse_held = iA == Interface::eButtonDownEvent || iA == Interface::eButtonStillDownEvent;
#endif
            fMouseHeldTime = imouse_held ? fMouseHeldTime + appTimer.GetSeconds() : 0.0f;
        }
        fMouseWheel = (float)pcontrols->GetButtonValue(16);
        fMouseWheel -= (float)pcontrols->GetButtonValue(17);
        fMouseWheel *= fXenonMenuMouseXYMult.uValue.f;
        }
#else
        SInt32 imouse_down = pcontrols->GetMouseButton(0, 1);
        SInt32 imouse_up = pcontrols->GetMouseButton(0, 2);
        SInt32 imouse_held = pcontrols->GetMouseButton(0, 0);
        fMouseHeldTime = imouse_held ? fMouseHeldTime + appTimer.GetSeconds() : 0.0f;
        fMouseWheel = (float)pcontrols->GetMouseAxis(3);
#endif
        Tile*& rOverTile = pOverTileTarget;
        Menu*& rOverMenu = (Menu*&)pOverTileMenu;
        Tile*& rDownTile = pDragOverTileTarget;
        Menu*& rDownMenu = (Menu*&)pDragOverTileMenu;
#ifdef XENON  // the pad picks only with the console or the map cursor up
        if (Interface::IsConsoleVisible() || (MapMenu::IsMapCursorActive() && Interface::IsTopMenuID((Interface::enumMenus)1)))
#elif defined(VIBLIVION_SDL)  // the mouse picks while it moves; the pad with the map cursor up
        if (this->bMouseInMotion || (PAD_UI() && MapMenu::IsMapCursorActive() && Interface::IsTopMenuID((Interface::enumMenus)1)))
#else
        if (this->bMouseInMotion)
#endif
        {
            Tile* pover_target = PickMenus(false);
#ifdef VIBLIVION
            spPickedTile = pover_target;
#endif
            Menu* pmenu = 0;
            if (pover_target)
            {
                pmenu = pover_target->GetMenu();
#ifndef XENON
#ifdef VIBLIVION_SDL
                if (this->pMouseOverTarget && !PAD_UI())   // as on the 360 the map's stick cursor keeps its hover, else it drops every other frame
#else
                if (this->pMouseOverTarget)
#endif
                {
                    this->pMouseOverTarget->Set(Tile::eMouseOver, 0.0f);
                    this->pMouseOverTarget->GetMenu()->DoLeave((SInt32)this->pMouseOverTarget->GetFloat(Tile::eID), rOverTile);
                    this->pMouseOverTarget = 0;
#ifdef VIBLIVION
                    ClearInvalidPickedTile(pover_target, pmenu);
#endif
                }
#endif
            }
#ifdef XENON
            if (pover_target != rOverTile && imouse_held)
#else
            if (pover_target != rOverTile && imouse_down)
#endif
            {
                if (rDownMenu && rDownMenu->xFadeState == Menu::FADE_SHOWN)
                {
                    rDownMenu->DoDragLeave((SInt32)rDownTile->GetFloat(Tile::eID), rDownTile, rOverTile);
#ifdef VIBLIVION
                    ClearInvalidPickedTile(pover_target, pmenu);
#endif
                }
                rDownTile = pover_target;
                rDownMenu = pmenu;
                if (pmenu && pmenu->xFadeState == Menu::FADE_SHOWN)
                {
                    rDownMenu->DoDragEnter((SInt32)rDownTile->GetFloat(Tile::eID), rDownTile, rOverTile);
#ifdef VIBLIVION
                    ClearInvalidPickedTile(pover_target, pmenu);
#endif
                }
            }
            if (imouse_up)
            {
                if (rOverMenu && (!rDownTile || rDownTile == rOverTile) && rOverTile->GetValue(Tile::eID)
                    && rOverMenu->xFadeState == Menu::FADE_SHOWN)
                {
                    float fSound = rOverTile->GetFloat(Tile::eClickSound);
                    if (fSound != 0.0f)
                        InterfaceManager::PlayMenuSound((SInt32)fSound);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    rOverTile->Set(Tile::eClickCountAfter, (float)(rOverTile->GetFloat(Tile::eClickCountBefore) + 1.0f));
#else
                    rOverTile->Set(Tile::eClickCountAfter, (float)(rOverTile->GetFloat(Tile::eClickCountBefore) + 1.0));
#endif
                    rOverTile->Set(Tile::eClicked, 1.0f);
                    rOverTile->Set(Tile::eClicked, 0.0f);
                    rOverMenu->DoClick((SInt32)rOverTile->GetFloat(Tile::eID), rOverTile);
#ifdef VIBLIVION
                    if (!rOverTile || !spPickedTile)
#else
                    if (!rOverTile)
#endif
                    {
                        pover_target = 0;
                        pmenu = 0;
                    }
                }
                rDownTile = 0;
                rDownMenu = 0;
            }
            if (pover_target != rOverTile && !imouse_held)
            {
                if (rOverMenu && rOverMenu->xFadeState == Menu::FADE_SHOWN)
                {
                    rOverTile->Set(Tile::eMouseOver, 0.0f);
                    rOverMenu->DoLeave((SInt32)rOverTile->GetFloat(Tile::eID), rOverTile);
#ifdef VIBLIVION
                    ClearInvalidPickedTile(pover_target, pmenu);
#endif
                }
                if (pmenu && pmenu->xFadeState == Menu::FADE_SHOWN)
                {
                    rOverTile = pover_target;
                    rOverMenu = pmenu;
                }
                else
                {
                    rOverTile = 0;
                    rOverMenu = 0;
                }
                if (rOverMenu && rOverMenu->xFadeState == Menu::FADE_SHOWN)
                {
                    this->pMouseOverTarget = rOverTile;
                    rOverTile->Set(Tile::eMouseOver, 1.0f);
                    rOverMenu->DoEnter((SInt32)rOverTile->GetFloat(Tile::eID), rOverTile);
                }
                if (this->bMouseInMotion)
                    this->pMouseOverTarget = 0;
            }
#ifndef XENON  // the console reference pick is PC only
            if (this->bMouseInMotion && imouse_down)
            {
                if (rOverTile && rOverMenu && rOverMenu->xFadeState == Menu::FADE_SHOWN)
                    rOverMenu->DoDownClick((SInt32)rOverTile->GetFloat(Tile::eID), rOverTile);
                else if (MenuConsole::Instance(true)->IsVisible())
                {
                    // Describes the reference under the cursor while the console is open.
                    bool bclear_target = true;
                    NiPick activatePick;
                    activatePick.SetObserveAppCullFlag(true);
                    activatePick.SetTarget(tes->GetRoot());
                    NiPoint3 dir;
                    NiPoint3 origin;
                    NiCamera* pCamera = Main::spWorldRoot->GetCamera();
                    pCamera->WindowPointToRay((SInt32)sRealCursorPos.x, (SInt32)sRealCursorPos.z, origin, dir);
                    if (activatePick.PickObjects(origin, dir, false) && activatePick.GetResults().m_pBase[0])
                    {
                        TESObjectREFR* phitRef = TESObjectREFR::FindReferenceFor3D(activatePick.GetResults().m_pBase[0]->GetAVObject());
                        for (UInt32 ipickIndex = 1; !phitRef && ipickIndex < activatePick.GetResults().m_usSize; )
                        {
                            NiPick::Record* ppickRecord = activatePick.GetResults().m_pBase[ipickIndex++];
                            if (!ppickRecord)
                                break;
                            phitRef = TESObjectREFR::FindReferenceFor3D(ppickRecord->GetAVObject());
                        }
                        SInt32 iloc = iDebugTextTopBottomOffset.uValue.i+ 0x3C;
                        SInt32 ifontHeight = (SInt32)(FontManager::Instance()->pFont[iDebugTextFont.uValue.u - 1]
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                            ->GetBaseLine() + 3.0f);
#else
                            ->GetBaseLine() + 3.0);
#endif
                        if (phitRef && phitRef != pPickRef)
                        {
                            this->pPickRef = phitRef;
                            xMessage.SPrintF("\"%s\" (%08x)", phitRef->GetFullName(), phitRef->GetFormID());
                            ifontHeight = iDebugTextTopBottomOffset.uValue.i+ 0x14;
                            DebugText::Instance(true)->Print(xMessage.m_data, 640.0f, (float)(ifontHeight), 2, (UInt32)-1, -1.0f, 0);
                            if (bFullHelp)
                            {
                                ExtraDataList* pExtra = this->pPickRef->GetExtra();
                                if (pExtra->GetScript())
                                {
                                    TESForm* pScript = (TESForm*)pExtra->GetScript();
                                    xMessage.SPrintF("Script name '%s' (%08x)", pScript->GetFormEditorID(),
                                        ((TESForm*)pExtra->GetScript())->GetFormID());
                                    DebugText::Instance(true)->Print(xMessage.m_data, 640.0f, (float)(iloc), 2, (UInt32)-1, -1.0f, 0);
                                    iloc += ifontHeight;
                                }
                                if (this->pPickRef->GetOwner())
                                {
                                    TESForm* pOwner = this->pPickRef->GetOwner();
                                    xMessage.SPrintF("Owner name '%s' (%08x)", pOwner->GetFormEditorID(),
                                        this->pPickRef->GetOwner()->GetFormID());
                                    DebugText::Instance(true)->Print(xMessage.m_data, 640.0f, (float)(iloc), 2, (UInt32)-1, -1.0f, 0);
                                    iloc += ifontHeight;
                                }
                                if (pExtra->GetCount() != 1)
                                {
                                    xMessage.SPrintF("Count %d", (SInt32)pExtra->GetCount());
                                    DebugText::Instance(true)->Print(xMessage.m_data, 640.0f, (float)(iloc), 2, (UInt32)-1, -1.0f, 0);
                                    iloc += ifontHeight;
                                }
                                if (this->pPickRef->IsActor())
                                {
                                    Actor* pactor = dynamic_cast<Actor*>(this->pPickRef);
                                    if (pactor->GetRider())
                                    {
                                        Actor* pRider = pactor->GetRider();
                                        xMessage.SPrintF("Rider '%s' (%08x)", pRider->GetFormEditorID(),
                                        pactor->GetRider()->GetFormID());
                                        DebugText::Instance(true)->Print(xMessage.m_data, 640.0f, (float)(iloc), 2, (UInt32)-1, -1.0f, 0);
                                        iloc += ifontHeight;
                                    }
                                    if (pactor->GetHorse())
                                    {
                                        Actor* pHorse = pactor->GetHorse();
                                        xMessage.SPrintF("Horse '%s' (%08x)", pHorse->GetFormEditorID(),
                                        pactor->GetHorse()->GetFormID());
                                        DebugText::Instance(true)->Print(xMessage.m_data, 640.0f, (float)(iloc), 2, (UInt32)-1, -1.0f, 0);
                                        iloc += ifontHeight;
                                    }
                                    else if (pactor->GetSitSleepState())
                                    {
                                        BaseProcess* pProcess = pactor->GetCurrentAIProcess();
                                        if (!pProcess->GetCurrentFurniture())
                                            xMessage.SPrintF("Furniture 'UNKNOWN' (UNKNOWN) index %d", pProcess->GetCurrentFurnitureIndex());
                                        else
                                        {
                                            TESForm* pfurniture = (TESForm*)pProcess->GetCurrentFurniture();
                                            UInt32 uiID = ((TESForm*)pProcess->GetCurrentFurniture())->GetFormID();
                                            xMessage.SPrintF("Furniture '%s' (%08x) index %d", pfurniture->GetFormEditorID(),
                                                uiID, pProcess->GetCurrentFurnitureIndex());
                                        }
                                        DebugText::Instance(true)->Print(xMessage.m_data, 640.0f, (float)(iloc), 2, (UInt32)-1, -1.0f, 0);
                                        iloc += ifontHeight;
                                    }
                                }
                                if (this->pPickRef->IsFurniture())
                                {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                                    xMessage.SPrintF("Orentation %d deg", (SInt32)(this->pPickRef->GetData()->Angle.z * 57.2957763671875f));
#else
                                    xMessage.SPrintF("Orentation %d deg", (SInt32)(this->pPickRef->GetData()->Angle.z * 57.2957763671875));
#endif
                                    DebugText::Instance(true)->Print(xMessage.m_data, 640.0f, (float)(iloc), 2, (UInt32)-1, -1.0f, 0);
                                    iloc += ifontHeight;
                                    FurnitureMark furnitureMarker;
                                    furnitureMarker.sHeading = 0;
                                    furnitureMarker.cNumber = 0xFF;
                                    UInt32 uiIndex = 0;
                                    while (this->pPickRef->GetMarkerAtIndex(uiIndex, furnitureMarker))
                                    {
                                        TESFurniture* pfurniture = (TESFurniture*)this->pPickRef->GetObjectReference();
                                        if (pfurniture->GetMarkerEnabled(uiIndex))
                                        {
                                            NiPoint3 delta = pfurniture->GetMarkerTargetOffset(furnitureMarker.cNumber, pPlayer->GetScale());
                                            const char* pUsed = this->pPickRef->GetMarkerUsed(uiIndex) ? "USED" : "UNUSED";
                                            const char* pKind = TESFurniture::IsSitMarker((furnitureMarker.cNumber)) ? "Sit" : "Sleep";
                                            xMessage.SPrintF("%s Marker %d Delta %0.2f,%0.2f,%0.2f (%d deg) %s", pKind, (furnitureMarker.cNumber),
                                                (double)delta.x, (double)delta.y, (double)delta.z,
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                                                (SInt32)(pfurniture->GetMarkerHeadingOffset((furnitureMarker.cNumber)) * 57.2957763671875f), pUsed);
#else
                                                (SInt32)(pfurniture->GetMarkerHeadingOffset((furnitureMarker.cNumber)) * 57.2957763671875), pUsed);
#endif
                                        }
                                        else
                                            xMessage.SPrintF("Disabled %s Marker %d",
                                                TESFurniture::IsSitMarker((furnitureMarker.cNumber)) ? "Sit" : "Sleep", (furnitureMarker.cNumber));
                                        DebugText::Instance(true)->Print(xMessage.m_data, 640.0f, (float)(iloc), 2, (UInt32)-1, -1.0f, 0);
                                        iloc += ifontHeight;
                                        uiIndex++;
                                    }
                                }
                                if (this->pPickRef->GetLock())
                                {
                                    REFR_LOCK* plock = this->pPickRef->GetLock();
                                    const char* pState = plock->IsLocked() ? "Locked" : "Unlocked";
                                    Setting* pLevel = pLockLevelNames[plock->GetLockLevel()];
                                    xMessage.SPrintF("Lock '%s' %s.", pLevel ? pLevel->uValue.str : 0, pState);
                                    DebugText::Instance(true)->Print(xMessage.m_data, 640.0f, (float)(iloc), 2, (UInt32)-1, -1.0f, 0);
                                    iloc += ifontHeight;
                                    if (plock->pKey)
                                    {
                                        xMessage.SPrintF("Key '%s'.", plock->pKey->GetFullName());
                                        DebugText::Instance(true)->Print(xMessage.m_data, 640.0f, (float)(iloc), 2, (UInt32)-1, -1.0f, 0);
                                        iloc += ifontHeight;
                                    }
                                }
                                if (this->pPickRef->GetTeleport())
                                {
                                    DoorTeleportData* ptel = this->pPickRef->GetTeleport();
                                    TESObjectCELL* pcell = ptel->GetTeleportCell();
                                    TESObjectREFR* plinkedDoor = ptel->GetLinkedDoor();
                                    const char* pcellName = "Unknown";
                                    const char* pdoorName = "Unknown";
                                    if (pcell)
                                    {
                                        pcellName = pcell->GetFullName();
                                    }
                                    else if (plinkedDoor && plinkedDoor->GetExtra()->GetPersistentCell())
                                        pcellName = "Persistent";
                                    if (plinkedDoor && plinkedDoor->GetFullName())
                                        pdoorName = plinkedDoor->GetFullName();
                                    xMessage.SPrintF("Teleport Cell '%s' Door '%s'.", pcellName, pdoorName);
                                    DebugText::Instance(true)->Print(xMessage.m_data, 640.0f, (float)(iloc), 2, (UInt32)-1, -1.0f, 0);
                                    iloc += ifontHeight;
                                }
                                UInt32 iactionFlags = this->pPickRef->GetActionFlag();
                                if (iactionFlags)
                                {
                                    char message[0x100];
                                    strcpy(message, "Action Flags: ");
                                    if (iactionFlags & 1)
                                        strcat(message, "USE_DEFAULT");
                                    if (iactionFlags & 2)
                                        strcat(message, ", ACTIVATE");
                                    if (iactionFlags & 4)
                                        strcat(message, ", OPEN_DOOR");
                                    if (iactionFlags & 8)
                                        strcat(message, ", OPEN_BY_DEFAULT");
                                    xMessage.SPrintF(message);
                                    DebugText::Instance(true)->Print(xMessage.m_data, 640.0f, (float)(iloc), 2, (UInt32)-1, -1.0f, 0);
                                    iloc += ifontHeight;
                                }
                            }
                            bclear_target = false;
                        }
                        // Blank the lines left over from a longer description.
                        SInt32 iBottom = iloc;
                        while (iloc < g_iDebugTextBottom)
                        {
                            DebugText::Instance(true)->Print("", 640.0f, (float)(iloc), 2, (UInt32)-1, -1.0f, 0);
                            iloc += ifontHeight;
                        }
                        g_iDebugTextBottom = iBottom;
                    }
                    if (bclear_target)
                    {
                        this->pPickRef = 0;
                        DebugText::Instance(true)->Print("", 640.0f, (float)(iDebugTextTopBottomOffset.uValue.i+ 0x14), 2, (UInt32)-1, -1.0f, 0);
                    }
                }
            }
#endif
#ifdef VIBLIVION
            spPickedTile = 0;
#endif
        }
        if (imouse_held)
        {
            if (rOverMenu)
                rOverMenu->DoStillDown((SInt32)rOverTile->GetFloat(Tile::eID), rOverTile);
            if (rDownMenu && rOverTile)
                rDownMenu->DoStillDragOver((SInt32)rOverTile->GetFloat(Tile::eID), rOverTile);
        }
        else if (0.0f != fMouseWheel && rOverMenu)
            rOverMenu->DoWheelMove((SInt32)rOverTile->GetFloat(Tile::eID), rOverTile);
#ifdef XENON  // keys are read only for the console
        DoGamepadEvent((Interface::enumGamepadButtons)0);
        if (Interface::IsConsoleVisible())
        {
#elif defined(VIBLIVION_SDL)
        GamepadUI::Dispatch(this);   // the pad's presses; the keys still work alongside
        PadKeyboardMenu::Update();   // the on-screen keyboard over an edited field or the console
#endif

        UInt32 iraw_key = 0;
        SInt32 iState;
        while ((iState = appMain->GetControls()->GetBufferedKeyStateChange(&iraw_key)) == 2)
        {
            uKeyDownTime = appTimer.GetTime();
            uKeyRepeatStartTime = 0;
            iRepeatingKey = 0;
            GetChar(KEY_EVENT_UP, iraw_key);
        }
        UInt32 uiCode = GetChar((KEY_EVENT_TYPE)iState, iraw_key);
        if (!uiCode)
            uiCode = GetRepeatingKey(1.0f);
        MenuConsole* pmc = MenuConsole::Instance(false);
        if (uiCode)
        {
            bool bHandled = false;
            bool bNoKey = false;
            if (pmc)
            {
                do
                {
                    if (iraw_key == 0x29)
                        bHandled = false;
                    else
                    {
                        bHandled = pmc->Idle(uiCode);
                        if (bHandled)
                        {
                            uiCode = InterfaceManager_ReadKeys(this, &iraw_key);
                        }
                    }
                    if (!uiCode)
                    {
                        bNoKey = true;
                        break;
                    }
                }
                while (bHandled);
            }
            if (!bNoKey)
            {
                Menu* pover_menu = ((Tile*)Tile::GetMenuByClass(GetEnterStackTop()))->GetMenu();
#ifdef VIBLIVION_OBSE
                // OBSE text input: the menu under the input box takes no shortcut keys
                if (!pover_menu || !(OBSEHooks::MenuKeysDisabled(pover_menu) || pover_menu->DoKey(uiCode)))
#else
                if (!pover_menu || !pover_menu->DoKey(uiCode))
#endif
                {
                    SInt32 itype;
                    switch (uiCode)
                    {
                    case 0x80000001:
                        itype = (iModifierKeys & (1 << 2)) != 0 ? 0xD : 4;
                        break;
                    case 0x80000002:
                        itype = (this->iModifierKeys & (1 << 2)) != 0 ? 0xE : 3;
                        break;
                    case 0x80000003:
                        itype = 1;
                        break;
                    case 0x80000004:
                        itype = 2;
                        break;
                    case 0x80000008:
                        itype = this->bMouseInMotion ? 0 : -2;
                        break;
                    default:
                        itype = 0;
                        break;
                    }
                    if (itype)
                    {
                        DoGamepadEvent((Interface::enumGamepadButtons)itype);
#ifndef XENON
                        pcontrols->ClearKeystrokes();
#endif
                    }
                }
            }
        }
#ifdef XENON  // the Xbox numbers the actions and toggles differently
        }
        if (pcontrols->GetUserAction((USERACTIONS)0x25, (TOGGLE_FLAGS)2) && !Menu::GetMenuByClass(Interface::eMainMenu))
            Interface::ShowText(sCantQuickSave.uValue.str, 0, 1, 1.0f);
        if (pcontrols->GetUserAction((USERACTIONS)0x26, (TOGGLE_FLAGS)2) && !Menu::GetMenuByClass(Interface::eMainMenu))
            Interface::ShowText(sCantQuickLoad.uValue.str, 0, 1, 1.0f);
#else
        if (pcontrols->GetUserAction(UACTN_QUICKSAVE, TF_PRESSED) && !Menu::GetMenuByClass(Interface::eMainMenu))
            Interface::ShowText(sCantQuickSave.uValue.str, 0, 1, 1.0f);
        if (pcontrols->GetUserAction(UACTN_QUICKLOAD, TF_PRESSED) && !Menu::GetMenuByClass(Interface::eMainMenu))
            Interface::ShowText(sCantQuickLoad.uValue.str, 0, 1, 1.0f);
#endif
    }

#ifdef XENON
    // The pause button closes the load and save menus or toggles the pause menu.
    bool bCloseSave = false;
    if (pcontrols->GetUserAction((USERACTIONS)0x23, (TOGGLE_FLAGS)2) && !MenuManager::Instance(true)->IsMenuOpen(Interface::eMainMenu)
        && !MenuManager::Instance(true)->IsMenuOpen(Interface::eLoadingMenu))
    {
        if (MenuManager::Instance(true)->IsMenuOpen(Interface::eSaveMenu) || MenuManager::Instance(true)->IsMenuOpen(Interface::eLoadMenu))
            bCloseSave = true;
        else if (MenuManager::Instance(true)->IsMenuOpen(Interface::ePauseMenu))
            PauseMenu::Close();
        else if (MessageMenu::bAllowPauseMenu)
            Interface::CreatePauseMenu();
    }
    else if (pcontrols->GetUserAction((USERACTIONS)0x23, (TOGGLE_FLAGS)2)
        && (MenuManager::Instance(true)->IsMenuOpen(Interface::eSaveMenu) || MenuManager::Instance(true)->IsMenuOpen(Interface::eLoadMenu)))
        bCloseSave = true;
#else
    // The console key.
    if (pcontrols->GetUserAction(UACTN_SYSTEMWINDOW, TF_PRESSED) && Interface::GetMenuModeType() != Interface::eMainMenu)
    {
        MenuConsole* pmc = MenuConsole::Instance(true);
        pcontrols->ClearKeystrokes();
        if (pmc->ToggleVisible())
            AddToEnterStack(3);
        else
            PopFromEnterStack(3, false);
    }
    // The pause key closes the load and save menus or toggles the pause menu.
    bool bCloseSave = false;
    if (pcontrols->GetUserAction(UACTN_OPTIONSMENU, TF_PRESSED) && !MenuManager::Instance(true)->IsMenuOpen(Interface::eMainMenu)
        && !MenuManager::Instance(true)->IsMenuOpen(Interface::eLoadingMenu))
    {
        if (MenuManager::Instance(true)->IsMenuOpen(Interface::eSaveMenu) || MenuManager::Instance(true)->IsMenuOpen(Interface::eLoadMenu))
            bCloseSave = true;
        else if (MenuManager::Instance(true)->IsMenuOpen(Interface::ePauseMenu))
            PauseMenu::Close();
        else if (MessageMenu::bAllowPauseMenu)
            Interface::CreatePauseMenu();
    }
    else if (pcontrols->GetUserAction(UACTN_OPTIONSMENU, TF_PRESSED)
        && (MenuManager::Instance(true)->IsMenuOpen(Interface::eSaveMenu) || MenuManager::Instance(true)->IsMenuOpen(Interface::eLoadMenu)))
        bCloseSave = true;
#endif
    if (bCloseSave)
    {
        if (MenuManager::Instance(true)->IsMenuOpen(Interface::eSaveMenu))
        {
            Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eSaveMenu);
            Menu* pmenu = pTile->GetMenu();
            if (pmenu && pmenu->GetClass() == 0x40F)
                pmenu->DoClick(1, 0);
        }
        else if (MenuManager::Instance(true)->IsMenuOpen(Interface::eLoadMenu))
        {
            Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eLoadMenu);
            Menu* pmenu = pTile->GetMenu();
            if (pmenu && pmenu->GetClass() == 0x40E && ((LoadgameMenu*)pmenu)->CanExit())
                pmenu->DoClick(1, 0);
        }
    }
#ifdef XENON  // no hotkey menus on the pad; the menu button toggles menu mode
    if (!XNotifyListener::Instance()->XUIIsUp())
    {
        for (NiTListItem<Tile*>* pNode = pMenusRoot->xChildren.m_pkHead; pNode; )
        {
            Tile* ptile = pNode->m_element;
            pNode = pNode->m_pkNext;
            Menu* pmenu;
            if (ptile && (pmenu = ptile->GetMenu()) != 0)
                pmenu->DoIdle();
        }
    }
    if (pcontrols->GetUserAction(UACTN_MENUMODE, (TOGGLE_FLAGS)2) && !pPlayer->GetControlsDisabled() && !pPlayer->IsDead(false)
        && TileIsAcceptingEvents(0) && cMenuMode == 1 && !iEnterStack[0])
    {
        pPlayer->EnteringMenuMode();
        AddToEnterStack(1);
        Interface::ShowMenus();
    }
    else if (pcontrols->GetMenuControl(1, 0, UACTN_MENUMODE) && !pPlayer->GetControlsDisabled()
        && TileIsAcceptingEvents(0) && cMenuMode == 2 && PopFromEnterStack(1, false) >= 0)
    {
        InterfaceManager::PlayMenuSound(0x11);
        Interface::HideMenus();
    }
#else
    Tile* pinvTile = (Tile*)Tile::GetMenuByClass(Interface::eInventoryMenu);
    Tile* pmagicTile = (Tile*)Tile::GetMenuByClass(Interface::eMagicMenu);
    if ((!pinvTile || pinvTile->GetFloat(Tile::eVisible) == 1.0f) && pmagicTile)
        pmagicTile->GetFloat(Tile::eVisible);
    DebugText::Idle();
    for (NiTListItem<Tile*>* pNode = pMenusRoot->xChildren.m_pkHead; pNode; )
    {
        Tile* ptile = pNode->m_element;
        pNode = pNode->m_pkNext;
        Menu* pmenu;
        if (ptile && (pmenu = ptile->GetMenu()) != 0)
            pmenu->DoIdle();
    }

    // The hotkeys of the four main menus.
    SInt32 idiscrete = 0;
    if (pcontrols->IsOpenStatsMenuKeyPressed())
        idiscrete = 0x3EB;
    else if (pcontrols->IsOpenInventoryMenuKeyPressed())
        idiscrete = 0x3EA;
    else if (pcontrols->IsOpenMagicMenuKeyPressed())
        idiscrete = 0x3FE;
    else if (pcontrols->IsOpenMapKeyPressed())
        idiscrete = 0x3FF;
    SInt32 ilastmenu = GetCurrentMainMenu();
    if (idiscrete && (GetEnterStackTop() == 1 || cMenuMode == 1) && idiscrete != ilastmenu && !pPlayer->GetControlsDisabled()
        && !pPlayer->IsDead(false))
    {
        if (idiscrete == 0x3EB)
            HUDMainMenu::ClickBars();
        else if (idiscrete == 0x3EA)
            HUDMainMenu::ClickWeapon();
        else if (idiscrete == 0x3FE)
            HUDMainMenu::ClickSpell();
        else if (idiscrete == 0x3FF)
            HUDMainMenu::ClickCompass();
    }
    if ((pcontrols->GetUserAction(UACTN_MENUMODE, TF_PRESSED) || idiscrete) && !pPlayer->GetControlsDisabled() && !pPlayer->IsDead(false)
        && TileIsAcceptingEvents(0) && cMenuMode == 1 && !iEnterStack[0])
    {
        if (idiscrete)
            pMenusRoot->Set(0x1771, (float)idiscrete);
        pPlayer->EnteringMenuMode();
        AddToEnterStack(1);
        Interface::ShowMenus();
    }
    else if ((
#ifdef VIBLIVION_SDL
            (pcontrols->cControlMap[0][UACTN_MENUMODE] != 0xFF
                && pcontrols->GetMappedActionPerformed(DEVICE_KEYBOARD, pcontrols->cControlMap[0][UACTN_MENUMODE], TF_PRESSED))
            || (pcontrols->cControlMap[1][UACTN_MENUMODE] != 0xFF
                && pcontrols->GetMappedActionPerformed(DEVICE_MOUSE, pcontrols->cControlMap[1][UACTN_MENUMODE], TF_PRESSED))
            || (!Interface::IsConsoleVisible() && !GamepadUI::KeyboardOpen() && pcontrols->IsPadInUse()
                && (pcontrols->GetPadButtonState(11) & 0x18) == 0x18)
            || (pcontrols->cControlMap[DEVICE_JOYRAW][UACTN_MENUMODE] != 0xFF
                && pcontrols->GetMappedActionPerformed(DEVICE_JOYRAW, pcontrols->cControlMap[DEVICE_JOYRAW][UACTN_MENUMODE], TF_PRESSED))
#else
            pcontrols->GetUserAction(UACTN_MENUMODE, TF_PRESSED)
#endif
            || (idiscrete && idiscrete == ilastmenu)) && !pPlayer->GetControlsDisabled()
        && TileIsAcceptingEvents(0) && cMenuMode == 2 && PopFromEnterStack(1, false) >= 0)
    {
#ifdef VIBLIVION_SDL
        if (pcontrols->IsPadInUse())
            pcontrols->ClearMenuButton(Interface::eButtonB);
#endif
        if (appMain->GetAudioManager())
        {
            TESGameSoundHandle* pSound = appMain->GetAudioManager()->GetSoundHandleByEditorName("UIInventoryClose", 0x121, true);
            if (pSound)
            {
                pSound->Play(false);
                delete pSound;
            }
        }
        Interface::HideMenus();
    }
#endif
    if (IsInMenuMode() && pPlayer && pInstance->pPlayer3D && !(pInstance->pPlayer3D->m_uFlags & 1)
#ifdef XENON
        && !XNotifyListener::Instance()->XUIIsUp()
#endif
        )
        pPlayer->PlayInventoryAnimations();
    if (fpResult)
    {
        void (*pfnCallback)() = this->fpResult;
        this->fpResult = 0;
        pfnCallback();
    }
}

// Advances the fade of every menu and leaves menu mode once all are done.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00583F40 XB1.2.1 0x822DCF20 PC1.2 0x00583E90 PC1.1 0x005771E0 PC1.0 0x005773A0 XB1.0 ?.
void InterfaceManager::PostIdleStuff()
{
    Controls* pcontrols = appMain->GetControls();
    bLockMenuModeForFade = 0;
    NiTListItem<Tile*>* xelem = pMenusRoot->xChildren.m_pkHead;
    while (xelem)
    {
        Tile* pmenutile = pMenusRoot->xChildren.GetNext(xelem);
        Menu* pmenu;
        if (pmenutile && (pmenu = pmenutile->GetMenu()) != 0 && pmenu->GetMenuTile())
        {
            float ffadecounter = GetTimerPercent(pmenu);
            bool bexpired = fabs(ffadecounter) == 1.0f;
            Menu::FADE_STATE xstate = pmenu->xFadeState;
            SInt32 iTop = GetEnterStackTop();
            SInt32 iFirst = iEnterStack[0];
            SInt32 iSecond = iEnterStack[1];
            bool bBlend;
            if (xstate == 2)
            {
                if ((!iTop && !iFirst) || (iFirst && !iSecond && (iFirst == 0x3F3 || iFirst == 0x3E9)))
                    bBlend = true;
                else
                    bBlend = false;
                if (bexpired)
                {
                    pmenu->xFadeState = Menu::FADE_HIDDEN;
                    if (pmenu->GetMenuTile()->GetFloat(0x1772) == 2.0f)
                    {
                        if (pmenu->GetClass() == 0x3F1)
                        {
                            DialogMenu* pdialog = dynamic_cast<DialogMenu*>(pmenu);
                            if (pdialog && pdialog->GetSpeaker())
                            {
                                if (pdialog->bJailTime)
                                    pJailSpeaker = (Actor*)pdialog->GetSpeaker();
                                else if (pdialog->bPayfine)
                                    pPayFineSpeaker = (Actor*)pdialog->GetSpeaker();
                            }
                            MenuTopicManager::Destroy();
                        }
                        bool bis_generic = pmenu->GetClass() == 0x3F3;
                        if (pmenu->GetMenuTile())
                            delete pmenu->GetMenuTile();
                        if (bis_generic)
                            GenericMenu::CheckQueue();
                        break;
                    }
                    pmenu->GetMenuTile()->Set(Tile::eVisible, 1.0f);
                    RecursiveFade(pmenu->GetMenuTile()->GetModel(), 0.0f, 0.0f);
                    if (bBlend)
                    {
                        if (g_bMenuBGActive)
                            g_fMenuBGBlendValue = 0.0f;
                        g_bMenuBGActive = false;
                    }
                }
                else
                {
                    this->bLockMenuModeForFade = 1;
                    pmenu->GetMenuTile()->Set(Tile::eVisible, 2.0f);
                    RecursiveFade(pmenu->GetMenuTile()->GetModel(), 1.0f - ffadecounter, 0.0f);
                    if (bBlend && g_bMenuBGActive)
                        g_fMenuBGBlendValue = 1.0f - ffadecounter;
                }
            }
            else if (xstate == 8)
            {
                if ((iTop && iFirst == iTop && iTop != 0x3F3 && iTop != 0x3E9)
                    || (iSecond && iSecond == iTop && (iFirst == 0x3F3 || iFirst == 0x3E9)))
                    bBlend = true;
                else
                    bBlend = false;
                if (bexpired)
                {
                    pmenu->GetMenuTile()->Set(Tile::eVisible, 2.0f);
                    RecursiveFade(pmenu->GetMenuTile()->GetModel(), 1.0f, 0.0f);
                    pmenu->xFadeState = Menu::FADE_SHOWN;
                    if (bBlend)
                    {
                        if (g_bMenuBGActive)
                            g_fMenuBGBlendValue = 1.0f;
                        g_bMenuBGActive = false;
                    }
                }
                else
                {
                    this->bLockMenuModeForFade = 1;
                    pmenu->GetMenuTile()->Set(Tile::eVisible, 2.0f);
                    RecursiveFade(pmenu->GetMenuTile()->GetModel(), ffadecounter, 0.0f);
                    if (bBlend && g_bMenuBGActive)
                        g_fMenuBGBlendValue = ffadecounter;
                }
            }
        }
        if (!xelem)
            break;
    }
    if (cMenuMode == 4 && (!this->bLockMenuModeForFade || tes->bRunningCellTests || tes->CellTestRunning2()))
    {
        pcontrols->ClearKeystrokes();
        this->cMenuMode = 1;
        pCursor->GetModel()->SetAppCulled(true);
        pCursor->Set(Tile::eVisible, 1.0f);
        pCursor->UpdateTile();
        ToggleReticle(1);
        if (pPlayer && pPlayer->Get3D(false))
            HUDMainMenu::SetMenuMode(false, false);
        iModifierKeys = 0;
    }
    iPickStage = 0x63;
}

// Advances the trackers and frees the finished ones.
#define BSMAX(a, b) (((a) > (b)) ? (a) : (b))
#define BSMIN(a, b) (((a) < (b)) ? (a) : (b))
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00583C30 XB1.2.1 0x822DFEE8 PC1.2 0x00583B80 PC1.1 0x00576E70 PC1.0 0x00577030 XB1.0 ?.
void InterfaceManager::UpdateAllTimers()
{
    Timer* ptimer = pTimers->pNext;
    while (ptimer)
    {
        ptimer->fElapsed = ptimer->fElapsed + appTimer.GetSeconds();
        if (BSMAX(0.0f, BSMIN(1.0f, ptimer->fElapsed / ptimer->fEnd)) == 1.0f)
        {
            Timer* pnext = ptimer->pNext;
            ptimer->pPrev->pNext = pnext;
            if (pnext)
                pnext->pPrev = ptimer->pPrev;
            else
                InterfaceManager::Instance(false, true)->pTimers->pPrev = ptimer->pPrev;
            delete ptimer;
            ptimer = pnext;
        }
        else
            ptimer = ptimer->pNext;
    }
}
#undef BSMAX
#undef BSMIN

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00584300 XB1.2.1 0x822DFFE0 PC1.2 0x00584250 PC1.1 0x00577610 PC1.0 0x005777D0 XB1.0 ?.
void InterfaceManager::NewTimer(void* apIndex, float afSecs)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread reads and ends these timers as it updates the menus
#endif
    ClearTimer(apIndex);
    Timer* pnew = new Timer;
    pnew->pIndex = apIndex;
    pnew->fEnd = afSecs > 0.0f ? afSecs : 0.0f;
    pnew->pPrev = pInstance->pTimers->pPrev;
    pInstance->pTimers->pPrev->pNext = pnew;
    pInstance->pTimers->pPrev = pnew;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool MessageMenu::PauseMenuDisabled()
{
    return bAllowPauseMenu == false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool PlayerCharacter::GetTelekinesisSelected()
{
    return bTelekinesisSelected;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 ViewCaster::GetShapeGroup()
{
    return iGroup;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00583CF0 XB1.2.1 0x822E00D0 PC1.2 0x00583C40 PC1.1 0x00576F30 PC1.0 0x005770F0 XB1.0 ?.
void InterfaceManager::ClearTimer(void* apIndex)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread reads and ends these timers as it updates the menus
#endif
    Timer* ptimer;
    for (ptimer = Instance(false, true)->pTimers->pNext; ptimer; ptimer = ptimer->pNext)
    {
        if (ptimer->pIndex == apIndex)
            break;
    }
    if (!ptimer)
        return;
    Timer* pnext = ptimer->pNext;
    ptimer->pPrev->pNext = pnext;
    if (pnext)
        pnext->pPrev = ptimer->pPrev;
    if (!ptimer->pNext)
        Instance(false, true)->pTimers->pPrev = ptimer->pPrev;
    delete ptimer;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00583D50 XB1.2.1 0x822E0188 PC1.2 0x00583CA0 PC1.1 0x00576FA0 PC1.0 0x00577160 XB1.0 ?.
float InterfaceManager::GetTimerPercent(void* apIndex)
{
    Timer* ptimer;
    for (ptimer = Instance(false, true)->pTimers->pNext; ptimer; ptimer = ptimer->pNext)
    {
        if (apIndex == ptimer->pIndex)
            break;
    }
    if (ptimer)
    {
        if (ptimer->fEnd > 0.0f)
            return max(0.0f, min(1.0f, ptimer->fElapsed / ptimer->fEnd));
        return -1.0f;
    }
    return 1.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00583DD0 XB1.2.1 ? PC1.2 0x00583D20 PC1.1 0x00577040 PC1.0 0x00577200 XB1.0 ?.
void EditableTextField::SetMaxSize(SInt32 iSize)
{
    iMaxPixelSize = iSize - 5;
    if (iMaxPixelSize < 0)
        iMaxPixelSize = (SInt32)InterfaceManager::Instance(false, true)->GetScreenWidth();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00583DF0 XB1.2.1 0x822E0D08 PC1.2 0x00583D40 PC1.1 0x005770B0 PC1.0 0x00577270 XB1.0 ?.
void InterfaceManager::SetCursorAlpha(SInt32 iAlpha)
{
    InterfaceManager* pim = Instance(false, true);
    NiNode* pnode = pim->GetCursor()->GetModel();
    if (pnode)
    {
        NiNode* pmodel = (NiNode*)pnode->GetAt(0);
        if (pmodel)
        {
            NiMaterialProperty* pmaterial = (NiMaterialProperty*)pmodel->GetProperty(NiProperty::MATERIAL);
            if (pmaterial)
                pmaterial->SetAlpha((float)iAlpha);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void InterfaceManager::SetDebugTextVisible(bool abVisible)
{
    ((NiNode*)pDebugTextRoot)->SetAppCulled(!abVisible);
}
