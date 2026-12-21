// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsdevices/xenon/xcontrols.cpp).
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks_Input.h"
#endif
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
#include "TESShared/GlobalFunc.h"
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
#include <shlobj.h>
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
#include "Port/Platform.h"
#include "TESShared/Settings/XINISetting.h"

#ifdef VIBLIVION_SDL
extern SettingT<INISettingCollection> bSwapJoystickLookAxes;
#endif
#if !defined(XENON) && !defined(VIBLIVION_SDL)
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#endif

#ifndef XENON  // DirectInput; the Xbox reads pads through XInput
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004046A0 XB1.2.1 - PC1.2 0x004046B0 PC1.1 0x00403A00 PC1.0 0x00403950 XB1.0 -.
void Controls::Poll()
{
#ifdef VIBLIVION_SDL
    if (port::InputPadsChanged() && Controls::bUseJoystick.uValue.b == 1)
    {
        EnableJoysticks(true);   // a controller was attached or removed
        BindUnboundXboxJoystick();
    }
    // The look-axis swap (Controls menu) is read only in the raw-joystick poll path, which
    // game controllers never reach.
    port::InputSetSwapJoystickLookAxes(bSwapJoystickLookAxes.uValue.b);
    for (SInt32 i = 0; i < joystickCount; ++i)
    {
        DIJOYSTATE* pState = joystickState[i];
        memcpy(&pState[1], &pState[0], sizeof(DIJOYSTATE));
        port::InputPollPad(i, *(port::PadState*)pState);
    }
    memcpy(keyboardState[1], keyboardState[0], sizeof(keyboardState[0]));
    port::InputPollKeyboard((UInt8*)keyboardState[0]);
    mouseState[1] = mouseState[0];
    memset(doubleClicked, 0, sizeof(doubleClicked));
    port::InputPollMouse(*(port::MouseState*)&mouseState[0]);
    SInt32 iRawClick = GetRawPadIndex();
    if (Interface::GetMenuMode() && iRawClick >= 0 && GetJoystickButton(iRawClick, 0, TF_NORMAL))
        mouseState[0].rgbButtons[0] |= 0x80;   // menu clicks only: the raw pad's Button 1 presses the left mouse button
    UpdateDoubleClicks();
    PollPads();
#else
    for (SInt32 i = 0; i < joystickCount; ++i)
    {
        DIJOYSTATE* pState = joystickState[i];
        memcpy(&pState[1], &pState[0], sizeof(DIJOYSTATE));
        long hr = pJoystickDevices[i]->Acquire();
        if (hr == DI_OK || hr == S_FALSE)
        {
            pJoystickDevices[i]->Poll();
            pJoystickDevices[i]->GetDeviceState(sizeof(DIJOYSTATE), pState);
        }
        else
            memset(pState, 0, sizeof(DIJOYSTATE));
    }
    if (IDirectInputDevice8A* pKeyboard = pKeyboardDevice)
    {
        memcpy(keyboardState[1], keyboardState[0], sizeof(keyboardState[0]));
        long hr = pKeyboard->Acquire();
        if (hr == DI_OK || hr == S_FALSE)
        {
            pKeyboardDevice->Poll();
            pKeyboardDevice->GetDeviceState(sizeof(keyboardState[0]), keyboardState[0]);
        }
        else
            memset(keyboardState[0], 0, sizeof(keyboardState[0]));
    }
    if (pMouseDevice)
    {
        mouseState[1] = mouseState[0];
        DIMOUSESTATE2* pCurrent = &mouseState[0];
        memset(doubleClicked, 0, sizeof(doubleClicked));
        long hr = pMouseDevice->Acquire();
        if (hr == DI_OK || hr == S_FALSE)
        {
            pMouseDevice->Poll();
            pMouseDevice->GetDeviceState(sizeof(DIMOUSESTATE2), pCurrent);
        }
        else
        {
            memset(pCurrent, 0, sizeof(DIMOUSESTATE2));
        }
        UpdateDoubleClicks();
    }
#endif
#ifdef VIBLIVION_OBSE
    OBSEHooks::InputPoll();  // OBSE's input hook: disabled, held and tapped keys, key events
#endif
}
#ifdef VIBLIVION_SDL
static_assert(sizeof(port::PadState) == sizeof(port::DIJoyState) && sizeof(port::MouseState) == sizeof(port::DIMouseState2),
    "port input states must match DirectInput's");
#endif
#endif
#if defined(XENON) || defined(VIBLIVION_SDL)
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool Controls::SetCurrentController(SInt32 aiPad)
{
    if (IsPadActive(aiPad))
    {
        uiActivePad = aiPad;
        settingAControl = false;
        bPadActive = true;
        return true;
    }
    return false;
}
#endif
#if defined(XENON) || defined(VIBLIVION_SDL)
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211F1A0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Controls::Poll(float afTime, bool abDoSwapsOnDisconnect, bool abClearOnSwap)
{
    XInputManager::Poll((UInt32)(afTime * 1000.0f));
    bPadActive = IsPadActive(uiActivePad);
    if (bPadActive)
        UpdateMouse(afTime);
}
#endif
#ifdef VIBLIVION_SDL
#include "Oblivion/Interface/GamepadUI.h"
#include "Oblivion/Misc/Main.h"

bool Controls::PadUI()
{
    Controls* pControls = appMain ? appMain->GetControls() : 0;
    return pControls && pControls->bPadActive;
}

// The menus follow the device used last; a connected pad has them from the start.
static bool s_bPadUsedLast = true;

// Polls the pads after the DirectInput devices. A pad press or stick push hands the menus to the pad (the pressing
// pad becomes the active one); a key press, click, wheel or mouse move hands them back.
void Controls::PollPads()
{
    UInt32 uiNow = GetTickCount();
    UInt32 uiDelta = uiLastPollTime ? uiNow - uiLastPollTime : 0;
    if (uiDelta > 250)
        uiDelta = 250;
    uiLastPollTime = uiNow;
    Poll(uiDelta / 1000.0f, false, false);
    bool bPadUsed = false;
    for (SInt32 i = 0; i < 4; i++)
    {
        if (kPads[i].bActive && kPads[i].auiButtonMask[1])
        {
            if (!bPadUsed && (SInt32)uiActivePad != i)
                SetCurrentController(i);
            bPadUsed = true;
        }
    }
    bPadConnected = IsPadActive(uiActivePad);
    if (!bPadConnected)   // the active pad went away: take any other
    {
        for (SInt32 i = 0; i < 4 && !bPadConnected; i++)
        {
            if (IsPadActive(i))
            {
                uiActivePad = i;
                bPadConnected = true;
            }
        }
    }
    bool bKeysUsed = abs(mouseState[0].lX) + abs(mouseState[0].lY) > 3 || mouseState[0].lZ;
    for (SInt32 i = 0; i < 8 && !bKeysUsed; i++)
        bKeysUsed = (mouseState[0].rgbButtons[i] & 0x80) && !(mouseState[1].rgbButtons[i] & 0x80);
    for (SInt32 i = 0; i < 256 && !bKeysUsed; i++)
        bKeysUsed = (keyboardState[0][i] & 0x80) && !(keyboardState[1][i] & 0x80);
    if (bPadUsed)
        s_bPadUsedLast = true;
    else if (bKeysUsed)
        s_bPadUsedLast = false;
    bPadActive = bPadConnected && s_bPadUsedLast;
}

SInt32 Controls::GetActionPadButton(USERACTIONS aeAction)
{
    return GamepadUI::PadButton(cControlMap[2][aeAction]);
}

// The PC keeps its mouse; the pad never moves the cursor here.
void Controls::UpdateMouse(float afTime)
{
}

// GetUserAction's menu path on the Xbox: the action's pad buttons with the menu toggles.
SInt32 Controls::GetMenuControl(SInt32 aiToggle, SInt32 aiUnk, USERACTIONS aeAction)
{
    return GetPadAction(aeAction, (TOGGLE_FLAGS)aiToggle);
}

// Strongest analog value of the action's pad buttons.
SInt32 Controls::GetUserActionValue(USERACTIONS aeAction)
{
    SInt32 iValue = 0;
    for (SInt32 i = 0; i < 2; i++)
    {
        SInt32 iButton = cPadControlMap[aeAction][i];
        if (bPadActive && iButton < XInputManager::NUM_BUTTONS && abs(GetButtonValue(iButton)) > abs(iValue))
            iValue = GetButtonValue(iButton);
    }
    return iValue;
}
#endif

#ifndef XENON  // DirectInput; the Xbox reads pads through XInput
// FUNCTION PC1.2.1 0x004043A0 XB1.2.1 - PC1.2 0x004043B0 PC1.1 0x00403FD0 PC1.0 0x00403F20 XB1.0 -.
Controls::~Controls()
{
    if (controlFlags & 1)
        EnableJoysticks(false);
#ifndef VIBLIVION_SDL // no DirectInput objects
    if (pKeyboardDevice)
    {
        pKeyboardDevice->Unacquire();
        pKeyboardDevice->Release();
    }
    if (pMouseDevice)
    {
        pMouseDevice->Unacquire();
        pMouseDevice->Release();
    }
    pDirectInput->Release();
#endif
}
#endif
