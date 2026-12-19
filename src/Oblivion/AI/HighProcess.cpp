// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/HighProcess.cpp).
#include "BSShader/WaterShaderProperty.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#include "BSHavok/bhkBlendCollisionObject.h"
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
#include "BSShader/WaterShader.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/NiBSBoneLODController.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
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
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/Procedure.h"
#include "Oblivion/AI/SpectatorPackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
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
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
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
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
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
#include "TESShared/LipSynchAnim.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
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
#include "TESShared/TESSound.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESRace.h"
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
#include "TESShared/TESForm.h"

extern SettingT<GameSettingCollection> fActorTeleportFadeSeconds;
extern SettingT<GameSettingCollection> fPlayerTeleportFadeSeconds;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void HighProcess::ClearMoveDirection()
{
    sMoveMode &= 0xFFC0;
}


// GLOBAL PC1.2.1 0x00B36A50 XB1.2.1 0x82A71A1C PC1.2 0x00B36A50 PC1.1 0x00AF5F54 PC1.0 0x00ADCCB8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iCrimeAlarmRecDistance;

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FD6F0 XB1.2.1 ? PC1.2 0x009FD410 PC1.1 0x009D0720 PC1.0 0x009C06B0 XB1.0 ?.
// DEST PC1.2.1 0x00A25670 XB1.2.1 ? PC1.2 0x00A25390 PC1.1 0x009F9DB0 PC1.0 0x009E8730 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14CB4 XB1.2.1 ? PC1.2 0x00B14CB4 PC1.1 0x00AFDA8C PC1.0 0x00AE4360 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fHealthBarWidth("fHealthBarWidth:GamePlay", 4e+01f);
// INIT PC1.2.1 0x009FD750 XB1.2.1 ? PC1.2 0x009FD470 PC1.1 0x009D0740 PC1.0 0x009C06D0 XB1.0 ?.
// DEST PC1.2.1 0x00A256A0 XB1.2.1 ? PC1.2 0x00A253C0 PC1.1 0x009F9DC0 PC1.0 0x009E8740 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14CBC XB1.2.1 ? PC1.2 0x00B14CBC PC1.1 0x00AFDA48 PC1.0 0x00AE431C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fHealthBarHeight("fHealthBarHeight:GamePlay", 4.0f);
// INIT PC1.2.1 0x009FD7B0 XB1.2.1 ? PC1.2 0x009FD4D0 PC1.1 0x009D0760 PC1.0 0x009C06F0 XB1.0 ?.
// DEST PC1.2.1 0x00A256D0 XB1.2.1 ? PC1.2 0x00A253F0 PC1.1 0x009F9DD0 PC1.0 0x009E8750 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14CC4 XB1.2.1 ? PC1.2 0x00B14CC4 PC1.1 0x00AFDAA0 PC1.0 0x00AE4374 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fHealthBarSpeed("fHealthBarSpeed:GamePlay", 8e+01f);
// INIT PC1.2.1 0x009FD810 XB1.2.1 ? PC1.2 0x009FD530 PC1.1 0x009D0780 PC1.0 0x009C0710 XB1.0 ?.
// DEST PC1.2.1 0x00A25700 XB1.2.1 ? PC1.2 0x00A25420 PC1.1 0x009F9DE0 PC1.0 0x009E8760 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14CCC XB1.2.1 ? PC1.2 0x00B14CCC PC1.1 0x00AFDA94 PC1.0 0x00AE4368 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fHealthBarFadeOutSpeed("fHealthBarFadeOutSpeed:GamePlay", 1.0f);
// INIT PC1.2.1 0x009FD870 XB1.2.1 ? PC1.2 0x009FD590 PC1.1 0x009D07A0 PC1.0 0x009C0730 XB1.0 ?.
// DEST PC1.2.1 0x00A25730 XB1.2.1 ? PC1.2 0x00A25450 PC1.1 0x009F9DF0 PC1.0 0x009E8770 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14CD4 XB1.2.1 ? PC1.2 0x00B14CD4 PC1.1 0x00AFDA6C PC1.0 0x00AE4340 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fHealthBarEmittanceTime("fHealthBarEmittanceTime:GamePlay", 1.5f);
// INIT PC1.2.1 0x009FD8D0 XB1.2.1 ? PC1.2 0x009FD5F0 PC1.1 0x009D07C0 PC1.0 0x009C0750 XB1.0 ?.
// DEST PC1.2.1 0x00A25760 XB1.2.1 ? PC1.2 0x00A25480 PC1.1 0x009F9E00 PC1.0 0x009E8780 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14CDC XB1.2.1 ? PC1.2 0x00B14CDC PC1.1 0x00AFDAAC PC1.0 0x00AE4380 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fHealthBarEmittanceFadeTime("fHealthBarEmittanceFadeTime:GamePlay", 0.5f);

// GLOBAL PC1.2.1 0x00B36B38 XB1.2.1 0x82A71B04 PC1.2 0x00B36B38 PC1.1 0x00AF5AD4 PC1.0 0x00ADCFA8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIAwareofPlayerTimer;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006297A0 XB1.2.1 0x823E4B50 PC1.2 0x00629580 PC1.1 0x0061BE00 PC1.0 0x0061C0A0 XB1.0 ?.
bool HighProcess::GetDetectAlert()
{
    return bWeaponAlertDrawn;
}

// GLOBAL PC1.2.1 0x00B3B928 XB1.2.1 ? PC1.2 0x00B3B928 PC1.1 0x00AFDA34 PC1.0 0x00AE4308 XB1.0 ?. Name src: OR PDB
TESObjectREFR* plastRef;
extern SettingT<GameSettingCollection> fIdleChatterCommentTimer;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629940 XB1.2.1 0x823E49E0 PC1.2 0x00629720 PC1.1 0x0061BFA0 PC1.0 0x0061C230 XB1.0 ?.
float HighProcess::GetDetectionTimer()
{
    return fDetectionTimer;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629700 XB1.2.1 0x823E4870 PC1.2 0x006294E0 PC1.1 0x0061BD60 PC1.0 0x0061C000 XB1.0 ?.
void HighProcess::SetLastGreeted(TESObjectREFR* apRef)
{
    pGreetActor = apRef;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629760 XB1.2.1 0x823E49B8 PC1.2 0x00629540 PC1.1 0x0061BDC0 PC1.0 0x0061C060 XB1.0 ?.
float HighProcess::GetSoundDelay()
{
    return fSoundDelay;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x007790B0 XB1.2.1 ? PC1.2 F0x007BDA20 PC1.1 F0x0061B920 PC1.0 F0x0061BBA0 XB1.0 ?.
bool HighProcess::IsTargetActivated()
{
    return bActivatedPackTarget;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629650 XB1.2.1 0x823E4760 PC1.2 0x00629430 PC1.1 0x0061BCB0 PC1.0 0x0061BF50 XB1.0 ?.
SInt32 HighProcess::GetNumberGuardsArresting()
{
    return iNumberGuardsPersuing;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629960 XB1.2.1 0x823E4A00 PC1.2 0x00629740 PC1.1 0x0061BFC0 PC1.0 0x0061C250 XB1.0 ?.
bool HighProcess::GetTalkingtoPC()
{
    return bDialoguewithPlayer;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629970 XB1.2.1 0x823E49F8 PC1.2 0x00629750 PC1.1 0x0061BFD0 PC1.0 0x0061C260 XB1.0 ?.
void HighProcess::SetTalkingtoPC(bool abflag)
{
    bDialoguewithPlayer = abflag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006299D0 XB1.2.1 0x823E4700 PC1.2 0x006297B0 PC1.1 0x0061C030 PC1.0 0x0061C2C0 XB1.0 ?.
bool HighProcess::GetForceRotate()
{
    return bForceRotate;
}

// FUNCTION PC1.2.1 0x00628EE0 XB1.2.1 0x823C0388 PC1.2 0x00628CA0 PC1.1 0x0061B560 PC1.0 0x0061B7B0 XB1.0 ?.
HighProcess::HighProcess()
{
    bCompleteMovement = 1;
    pNode = 0;
    iHourPackageEvaluated = -1;
    plastRef = 0;
    memset(pArraylastFourObjects, 0, sizeof(pArraylastFourObjects));
    fDelayTimer = 0.0f;
    fDistanceMoved = 0.0f;
    sMoveMode = 0;
    fPackageEvalTimer = 0.0f;
    iLast = 0;
    fDetectionTimer = 0.0f;
    fDetectListTimer = 0.0f;
    iLastDetection = 0xFFFF;
    plastDetected = 0;
    pBoneLOD = 0;
    iLastBoneLOD = 0;
    sAnimAction = 0xFFFF;
    pAnimSeq = 0;
    pGreetActor = 0;
    bCheckDeadTalk = 0;
    memset(pSoundHandle, 0, sizeof(pSoundHandle));
    WeaponLastPos = NiPoint3::ZERO;
    fSoundDelay = 0.0f;
    bGreetingFlag = 0;
    fGreetingTimer = 0.0f;
    bHeadTrack = 1;
    bWeaponAlertDrawn = 0;
    pgreettopic = 0;
    fIdleTimer = (float)(Random() % 5000 * 0.0010000000474974513f + 10.0f);
    bDialoguewithPlayer = 0;
    bContinuingPackageforPC = 0;
    fAwarePlayerTimer = 0.0f;
    fDetectGreetTimer = 0.0f;
    fEvaluateAquireTimer = 0.0f;
    fHoldAttackTimer = 0.0f;
    fUseItemTimer = 0.0f;
    iArrowsFired = 0;
    pDetectedActorList = new BSSimpleList<DetectionState*>;
    fBreathTimer = 20.0f;
    fTalkTimer = 0.0f;
    fTurnTime = 0.0f;
    fVoiceTimer = 0.0f;
    cLastTurnDir = 0;
    eFadeState = BaseProcess::FADE_IN;
    fFadeAlpha = 0.0f;
    pTeleportFadeRef = 0;
    fInCombatNoDetectionTimer = 0.0f;
    bactivateAnim = 0;
    pHorsePoint = NiPoint3::ZERO;
    fScriptPackageEndTime = 0.0f;
    fIdleChatterTimer = fIdleChatterCommentTimer.uValue.f;
    pWadingWater = 0;
    fHealthBarAlphaValue = 0.0f;
    fActorHealthPercentage = 1.0f;
    fHealthBarEmittanceValue = 0.0f;
    spHealthBarNode = 0;
    iNumberGuardsPersuing = 0;
    bStop = 0;
    fReEquipArmorTimer = 0.0f;
    bUnequippedArmorToSwim = 0;
    fCurrentEncumbrance = -1.0f;
    iParalysis = -1;
    iHasHealingSpell = 0xFFFFFFFF;
    iHasHealingPotion = 0xFFFFFFFF;
    pLeveledSpellList = 0;
    cLastTurn = 0;
    bCurrentlyReanimating = 0;
    for (SInt32 i = 0; i < 5; i++)
    {
        HeadTrackingTargets[i] = 0;
        HeadTrackingTargetFlags[i] = false;
    }
    pLastTarget = 0;
    bForceRotate = 0;
    fDetectionModifer = 0.0f;
    fDetectionModifierTimer = 0.0f;
    bSayGoodByePlayer = 0;
    pLipSynicAnim = 0;
    bWaitingForLipFile = 0;
    pDialogTarget = 0;
    bSkippedUpdate = 0;
    bLipFileFailed = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629290 XB1.2.1 0x8287AF68 PC1.2 F0x008BA720 PC1.1 F0x0061B8F0 PC1.0 F0x006DFDA0 XB1.0 ?.
float HighProcess::GetEssentialDownTimer()
{
    return fEssentialDownTimer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00628210 XB1.2.1 0x823C0A98 PC1.2 0x00627FA0 PC1.1 0x00616D10 PC1.0 0x00616E90 XB1.0 ?.
BSAnimGroupSequence* HighProcess::GetAnimActionAnimSeq()
{
    return pAnimSeq;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628220 XB1.2.1 0x823C0AA0 PC1.2 0x00627FB0 PC1.1 0x00616D20 PC1.0 0x00616EA0 XB1.0 ?.
void HighProcess::SetAnimAction(ANIMATION_ACTION aeAction, BSAnimGroupSequence* apAnimSeq)
{
    sAnimAction = aeAction;
    pAnimSeq = apAnimSeq;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006285A0 XB1.2.1 0x823D9D70 PC1.2 0x00628330 PC1.1 0x00619E60 PC1.0 0x0061A050 XB1.0 ?.
UInt16 HighProcess::GetMoveMode()
{
    return sMoveMode;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00631C50 XB1.2.1 0x823DA7E0 PC1.2 0x00631B70 PC1.1 0x006263C0 PC1.0 0x006265F0 XB1.0 ?.
DetectionState* HighProcess::GetDetectionState(Actor* apActor)
{
    DetectionState* pState = 0;
    for (BSSimpleList<DetectionState*>* plist = pDetectedActorList; plist && plist->GetItem() && !pState; plist = plist->m_pkNext)
    {
        DetectionState* ptemp = plist->m_item;
        if (ptemp->pActor == apActor)
            pState = ptemp;
    }
    return pState;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00631C80 XB1.2.1 0x823DA828 PC1.2 0x00631BA0 PC1.1 0x006263F0 PC1.0 0x00626620 XB1.0 ?.
void HighProcess::RemoveDetectionActor(Actor* apActor)
{
    for (BSSimpleList<DetectionState*>* plist = pDetectedActorList; plist; plist = plist->m_pkNext)
    {
        if (!plist->GetItem())
            return;
        DetectionState* ptemp = plist->m_item;
        if (ptemp->pActor == apActor)
        {
            pDetectedActorList->Remove(ptemp);
            ::operator delete(ptemp);
            return;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00628600 XB1.2.1 0x823DAC78 PC1.2 0x00628390 PC1.1 0x00619F50 PC1.0 0x0061A140 XB1.0 ?.
void HighProcess::SetLastSeenLocation()
{
    if (pTarget)
        lastSeenPostion = pTarget->GetLocationOnReference();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628A80 XB1.2.1 0x823E3690 PC1.2 0x00628810 PC1.1 0x0061B0E0 PC1.0 0x0061B2D0 XB1.0 ?.
void HighProcess::SetActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, SInt32 aiValue)
{
    if (aiWhich == ActorValue::ENCUMBRANCE)
        fCurrentEncumbrance = (float)aiValue;
    else if (aiWhich == ActorValue::PARALYSIS)
        iParalysis = aiValue;
    LowProcess::SetActorValue(apActorBase, aiWhich, aiValue);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628C00 XB1.2.1 0x823E3910 PC1.2 0x00628990 PC1.1 0x0061B260 PC1.0 0x0061B450 XB1.0 ?.
void HighProcess::MagicModActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, float afValue)
{
    MiddleLowProcess::MagicModActorValue(apActorBase, aiWhich, afValue);
    switch (aiWhich)
    {
    case ActorValue::ENCUMBRANCE:
        fCurrentEncumbrance = -1.0f;
        break;
    case ActorValue::PARALYSIS:
        iParalysis = -1;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628CA0 XB1.2.1 0x823E3A00 PC1.2 0x00628A30 PC1.1 0x0061B300 PC1.0 0x0061B4F0 XB1.0 ?.
void HighProcess::GameModActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, float afValue)
{
    MiddleLowProcess::GameModActorValue(apActorBase, aiWhich, afValue);
    switch (aiWhich)
    {
    case ActorValue::ENCUMBRANCE:
        fCurrentEncumbrance = -1.0f;
        break;
    case ActorValue::PARALYSIS:
        iParalysis = -1;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628C50 XB1.2.1 0x823E3980 PC1.2 0x006289E0 PC1.1 0x0061B2B0 PC1.0 0x0061B4A0 XB1.0 ?.
void HighProcess::GameModActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, SInt32 aiValue)
{
    MiddleLowProcess::GameModActorValue(apActorBase, aiWhich, aiValue);
    switch (aiWhich)
    {
    case ActorValue::ENCUMBRANCE:
        fCurrentEncumbrance = -1.0f;
        break;
    case ActorValue::PARALYSIS:
        iParalysis = -1;
        break;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00631CC0 XB1.2.1 0x823DACD8 PC1.2 0x00631BE0 PC1.1 0x00619F80 PC1.0 0x0061A170 XB1.0 ?.
float HighProcess::GetEmotionsDispostion(Actor* apActor, TESObjectREFR* pRef)
{
    float fvalue = 50.0f;
    if (apActor->IsNpc() && !pRef)
    {
        if (pTarget && pTarget->IsActor() && !pTarget->GetDisabled())
            fvalue = (float)apActor->GetDisposition((Actor*)pTarget);
    }
    else if (pRef && pRef->IsActor())
        fvalue = (float)apActor->GetDisposition((Actor*)pRef);
    return fvalue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006286B0 XB1.2.1 ? PC1.2 0x00628440 PC1.1 0x0061A4F0 PC1.0 0x0061A6E0 XB1.0 ?.
void HighProcess::SkipFadeIn(Actor* apActor)
{
    if (eFadeState == 1 || eFadeState == 3)
    {
        fFadeAlpha = 1.0f;
        eFadeState = BaseProcess::FADE_NORMAL;
        apActor->UpdateAlpha();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00633790 XB1.2.1 0x823E2AC0 PC1.2 0x00633650 PC1.1 0x0062A3C0 PC1.0 0x0062A5F0 XB1.0 ?.
void HighProcess::ProcessSummonCreatureDefend(Actor* apActor)
{
    if (!pCommandingActor)
    {
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    if (!pCommandingActor->IsInCombat(1)
        && !(pCommandingActor == pPlayer && pPlayer->IsPlayerCharacterInCombat(false)))
    {
        if (pCommandingActor != pPlayer)
            ProcessAccompany(apActor);
        else
            ProcessFollow(apActor, 0, -1, 0);
        return;
    }
    if (pCommandingActor == pPlayer)
    {
        for (BSSimpleList<TESObjectREFR*>* plist = g_processManager.IsActorTargetingREFinPackage(pPlayer, PTYPE_COMBAT, 1);
             plist && plist->GetItem(); plist = plist->m_pkNext)
        {
            if (!plist->m_item->IsActor())
                continue;
            Actor* pactor = (Actor*)plist->m_item;
            if (pactor)
            {
                bool baggressor = true;
                if (SpectatorEventsRunning.IsActorBadGuy(pactor))
                    baggressor = false;
                EnterCombat(apActor, pactor, baggressor, 0, 0, baggressor, 0, 0, 0, 1);
            }
        }
    }
    else
    {
        CombatController* pcombat = pCommandingActor->GetCombatController();
        if (pcombat)
        {
            for (BSSimpleList<CombatTarget*>* plist = pcombat->pTargetList; plist && plist->GetItem(); plist = plist->m_pkNext)
                EnterCombat(apActor, plist->m_item->pTargetActor, 0, 0, 0, 0, 0, 0, 0, 1);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006296D0 XB1.2.1 0x823E49F0 PC1.2 0x006294B0 PC1.1 0x0061BD30 PC1.0 0x0061BFD0 XB1.0 ?.
DIALOGUE_EMOTION HighProcess::GetLastSpeakingEmotion() const
{
    return (DIALOGUE_EMOTION)eLastSpeakingEmotion;
}

// Builds and caches the spells the actor gets from its leveled spell lists.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00634270 XB1.2.1 0x823E3F60 PC1.2 0x00634130 PC1.1 0x0062A8A0 PC1.0 0x0062AAD0 XB1.0 ?.
BSSimpleList<SpellItem*>* HighProcess::GetLeveledSpells(Actor* apActor, bool abIncludeDiseases)
{
    if (!apActor || !apActor->GetActorBase(false))
        return 0;
    if (pLeveledSpellList)
        return this->pLeveledSpellList;
    BSSimpleList<TESLevSpell*>* pleveledSpells = apActor->GetActorBase(false)->GetLeveledSpellList();
    while (pleveledSpells && !pleveledSpells->IsEmpty())
    {
        TESLevSpell* pleveledSpell = pleveledSpells->GetItem();
        if (pleveledSpell)
        {
            BSSimpleList<SpellItem*>* pspellList = pleveledSpell->GetLeveledSpells(apActor);
            BSSimpleList<SpellItem*>* pspells = pspellList;
            while (pspells && !pspells->IsEmpty())
            {
                SpellItem* pspell = pspells->GetItem();
                if (pspell && pspell->GetSpellType() != MagicSystem::ABILITY)
                {
                    bool bAdd = true;
                    if (pspell->GetSpellType() == MagicSystem::DISEASE)
                        bAdd = abIncludeDiseases;
                    if (bAdd)
                    {
                        if (!this->pLeveledSpellList)
                            this->pLeveledSpellList = new BSSimpleList<SpellItem*>;
                        this->pLeveledSpellList->AddHead(pspell);
                    }
                }
                pspells = pspells->GetNext();
            }
            if (pspellList)
            {
                pspellList->RemoveAll();
                delete pspellList;
            }
        }
        pleveledSpells = pleveledSpells->GetNext();
    }
    return this->pLeveledSpellList;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628CF0 XB1.2.1 0x823E4128 PC1.2 0x00628A80 PC1.1 0x0061B370 PC1.0 0x0061B560 XB1.0 ?.
void HighProcess::SetHasHealingSpells(SInt32 aiHasHealingSpell)
{
    iHasHealingSpell = aiHasHealingSpell;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00628D00 XB1.2.1 0x823E4130 PC1.2 0x00628A90 PC1.1 0x0061B380 PC1.0 0x0061B570 XB1.0 ?.
SInt32 HighProcess::GetHasHealingSpells()
{
    return iHasHealingSpell;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628D10 XB1.2.1 0x823E4138 PC1.2 0x00628AA0 PC1.1 0x0061B390 PC1.0 0x0061B580 XB1.0 ?.
void HighProcess::SetHasHealingPotions(SInt32 aiHasHealingPotion)
{
    iHasHealingPotion = aiHasHealingPotion;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00628D20 XB1.2.1 0x823E4140 PC1.2 0x00628AB0 PC1.1 0x0061B3A0 PC1.0 0x0061B590 XB1.0 ?.
SInt32 HighProcess::GetHasHealingPotions()
{
    return iHasHealingPotion;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629580 XB1.2.1 0x823E4738 PC1.2 0x00629360 PC1.1 0x0061BBE0 PC1.0 0x0061BE80 XB1.0 ?.
BSBound* HighProcess::GetBSBound()
{
    return pBSBound;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00629590 XB1.2.1 0x823E4730 PC1.2 0x00629370 PC1.1 0x0061BBF0 PC1.0 0x0061BE90 XB1.0 ?.
void HighProcess::SetBSBound(BSBound* aiHasHealingPotion)
{
    pBSBound = aiHasHealingPotion;
}

// No head tracking target above the default slot.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00628D30 XB1.2.1 0x823E4340 PC1.2 0x00628AC0 PC1.1 0x0061B3B0 PC1.0 0x0061B5A0 XB1.0 ?.
bool HighProcess::CanSetDefaultHeadTrackTarget()
{
    for (SInt32 i = 4; i > 0; i--)
    {
        if (HeadTrackingTargetFlags[i])
            return false;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00628D50 XB1.2.1 0x823E4370 PC1.2 0x00628AE0 PC1.1 0x0061B3D0 PC1.0 0x0061B5C0 XB1.0 ?.
bool HighProcess::CanSetActionHeadTrackTarget()
{
    for (SInt32 i = 4; i >= 1; i--)
    {
        if (HeadTrackingTargetFlags[i])
            return false;
    }
    return true;
}

// Head tracking target of the highest slot in use.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00628D80 XB1.2.1 0x823E4418 PC1.2 0x00628B10 PC1.1 0x0061B400 PC1.0 0x0061B5F0 XB1.0 ?.
TESObjectREFR* HighProcess::GetCurrentHeadTrackTarget()
{
    for (SInt32 i = 4; i >= 0; i--)
    {
        if (HeadTrackingTargetFlags[i])
            return HeadTrackingTargets[i];
    }
    return 0;
}

// Highest head tracking slot in use.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00628DB0 XB1.2.1 0x823E4460 PC1.2 0x00628B40 PC1.1 0x0061B430 PC1.0 0x0061B620 XB1.0 ?.
BaseProcess::HEAD_TRACK_TYPE HighProcess::GetCurrentHeadTrackType()
{
    for (SInt32 i = 4; i >= 0; i--)
    {
        if (HeadTrackingTargetFlags[i])
            return (BaseProcess::HEAD_TRACK_TYPE)i;
    }
    return BaseProcess::HEAD_TRACK_TYPE_DEFAULT;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628E20 XB1.2.1 0x823E4570 PC1.2 0x00628BB0 PC1.1 0x0061B4A0 PC1.0 0x0061B690 XB1.0 ?.
void HighProcess::SetDetectionModifier(float afvalue)
{
    SetDetectionModifierTimer();
    fDetectionModifer = afvalue;
}

// GLOBAL PC1.2.1 0x00B36C00 XB1.2.1 ? PC1.2 0x00B36C00 PC1.1 0x00AF59A8 PC1.0 0x00ADCEB8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPCTurnAnimMinTime;
// GLOBAL PC1.2.1 0x00B36C08 XB1.2.1 ? PC1.2 0x00B36C08 PC1.1 0x00AF5EF8 PC1.0 0x00ADCCC8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fActorTurnAnimMinTime;

// Sets the movement flags, starting the turn timer when turning.
// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00631B50 XB1.2.1 0x823D9D78 PC1.2 0x00631A70 PC1.1 0x00619E70 PC1.0 0x0061A060 XB1.0 ?.
void HighProcess::SetMoveMode(UInt16 asMoveMode)
{
    if (asMoveMode & 0x30)
    {
        if (this == pPlayer->GetCurrentAIProcess())
            fTurnTime = fPCTurnAnimMinTime.uValue.f;
        else
            this->fTurnTime = fActorTurnAnimMinTime.uValue.f;
        cLastTurnDir = asMoveMode & 0x30;
    }
    sMoveMode = asMoveMode;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628DA0 XB1.2.1 0x823E4450 PC1.2 0x00628B30 PC1.1 0x0061B420 PC1.0 0x0061B610 XB1.0 ?.
TESObjectREFR* HighProcess::GetCurrentHeadTrackTarget(BaseProcess::HEAD_TRACK_TYPE aType)
{
    return HeadTrackingTargets[aType];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00628200 XB1.2.1 0x823C0A88 PC1.2 0x00627F90 PC1.1 0x00616D00 PC1.0 0x00616E80 XB1.0 ?.
ANIMATION_ACTION HighProcess::GetAnimAction()
{
    return (ANIMATION_ACTION)((SInt16)sAnimAction);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00634D80 XB1.2.1 0x823C0C28 PC1.2 0x00634C40 PC1.1 0x0061C360 PC1.0 0x0061C5F0 XB1.0 ?.
void HighProcess::ClearAquireList()
{
    BSSimpleList<ObjectstoAquire*>* list = &ObjectList;
    while (list->m_pkNext || list->m_item)
    {
        ObjectstoAquire* pobj = list->m_item;
        if (pobj)
            ::operator delete(pobj);
        list->Remove(pobj);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0062EBF0 XB1.2.1 0x823C9E30 PC1.2 0x0062EA50 PC1.1 0x00618F10 PC1.0 0x00619040 XB1.0 ?.
void HighProcess::ReduceDetectionTimer()
{
    fDetectionTimer -= appTimer.GetSeconds();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628460 XB1.2.1 0x823CD8C8 PC1.2 0x00628190 PC1.1 0x00619310 PC1.0 0x00619440 XB1.0 ?.
void HighProcess::ProcessPickPocket(Actor* apActor)
{
    SetMoveMode(0x400, 1);
    if (ProcessActivate(apActor, false))
        SetMoveMode(0x400, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00628460 XB1.2.1 ? PC1.2 F0x00628190 PC1.1 F0x00619310 PC1.0 F0x00619440 XB1.0 ?.
void HighProcess::ProcessSteal(Actor* apActor)
{
    SetMoveMode(0x400, 1);
    if (ProcessActivate(apActor, false))
        SetMoveMode(0x400, 0);
}

// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00631B90 XB1.2.1 0x823D9DC8 PC1.2 0x00631AB0 PC1.1 0x00619EB0 PC1.0 0x0061A0A0 XB1.0 ?.
void HighProcess::SetMoveMode(UInt16 asMoveMode, bool abActivate)
{
    if (abActivate)
    {
        if (asMoveMode & 0x30)
        {
            if (this == pPlayer->GetCurrentAIProcess())
                fTurnTime = fPCTurnAnimMinTime.uValue.f;
            else
                this->fTurnTime = fActorTurnAnimMinTime.uValue.f;
            cLastTurnDir = asMoveMode & 0x30;
        }
        sMoveMode |= asMoveMode;
    }
    else
        this->sMoveMode &= ~asMoveMode;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00630090 XB1.2.1 0x823CF468 PC1.2 0x0062FEF0 PC1.1 0x00622A30 PC1.0 0x00622C60 XB1.0 ?.
void HighProcess::AddTalkedtoActor(Actor* apActor)
{
    TempDetectList.AddHead(apActor);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006300E0 XB1.2.1 0x823D1C10 PC1.2 0x00630000 PC1.1 0x00619620 PC1.0 0x00619810 XB1.0 ?.
void HighProcess::ModDetectionModifierTimer()
{
    fDetectionModifierTimer -= appTimer.GetSeconds();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628BB0 XB1.2.1 0x823E3890 PC1.2 0x00628940 PC1.1 0x0061B210 PC1.0 0x0061B400 XB1.0 ?.
void HighProcess::MagicModActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, SInt32 aiValue)
{
    MiddleLowProcess::MagicModActorValue(apActorBase, aiWhich, aiValue);
    switch (aiWhich)
    {
    case ActorValue::ENCUMBRANCE:
        fCurrentEncumbrance = -1.0f;
        break;
    case ActorValue::PARALYSIS:
        iParalysis = -1;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006285B0 XB1.2.1 0x823DA8B0 PC1.2 0x00628340 PC1.1 0x00619F10 PC1.0 0x0061A100 XB1.0 ?.
bool HighProcess::GetLineSightonActor(Actor* apActor, Actor* apTarget)
{
    DetectionState* pstate = GetDetectionState(apTarget);
    bool result = false;
    if (pstate)
        result = pstate->bLineofSight;
    return result;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006285D0 XB1.2.1 0x823DA8F8 PC1.2 0x00628360 PC1.1 0x00619F30 PC1.0 0x0061A120 XB1.0 ?.
SInt32 HighProcess::GetDetectionActor(Actor* apActor)
{
    DetectionState* pstate = GetDetectionState(apActor);
    if (pstate)
        return pstate->iLevel;
    return 0x7FFFFFFF;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006334D0 XB1.2.1 0x823DFEA0 PC1.2 0x00633390 PC1.1 0x00629CF0 PC1.0 0x00629F20 XB1.0 ?.
inline void HighProcess::StopSoundHandle(ACTOR_SOUND_HANDLE aeType)
{
    if (pSoundHandle[aeType])
    {
        if (this->pSoundHandle[aeType]->IsPlaying())
            pSoundHandle[aeType]->Stop();
        pSoundHandle[aeType]->Release();
        TESGameSoundHandle* sound = pSoundHandle[aeType];
        if (sound)
        {
            delete sound;
        }
        pSoundHandle[aeType] = 0;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00633540 XB1.2.1 0x823DFF20 PC1.2 0x00633400 PC1.1 0x0061A630 PC1.0 0x0061A820 XB1.0 ?.
void HighProcess::StartTorchSound(Actor* apActor)
{
    if (pSoundHandle[1] && pSoundHandle[1]->IsValid())
        return;
    TESSound* psound = pDataHandler->GetSound("ITMTorchHeldLP");
    if (apActor && psound)
        this->pSoundHandle[1] = apActor->PlaySoundA(psound->GetFormID(), 1, 2, 1);
}

// Sets head-tracking target 0.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006343B0 XB1.2.1 0x823E4148 PC1.2 0x00634270 PC1.1 0x0062A9E0 PC1.0 0x0062AC10 XB1.0 ?.
void HighProcess::SetDefaultHeadTrackTarget(TESObjectREFR* pRef)
{
    HeadTrackingTargets[BaseProcess::HEAD_TRACK_TYPE_DEFAULT] = pRef;
    HeadTrackingTargetFlags[BaseProcess::HEAD_TRACK_TYPE_DEFAULT] = true;
    OnNewHeadTrackTarget();
}

// Sets head-tracking target 1.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00634400 XB1.2.1 0x823E4158 PC1.2 0x006342C0 PC1.1 0x0062AA20 PC1.0 0x0062AC50 XB1.0 ?.
void HighProcess::SetActionHeadTrackTarget(TESObjectREFR* pRef)
{
    HeadTrackingTargets[BaseProcess::HEAD_TRACK_TYPE_ACTION] = pRef;
    HeadTrackingTargetFlags[BaseProcess::HEAD_TRACK_TYPE_ACTION] = true;
    OnNewHeadTrackTarget();
}

// Sets head-tracking target 2.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00634450 XB1.2.1 0x823E4168 PC1.2 0x00634310 PC1.1 0x0062AA60 PC1.0 0x0062AC90 XB1.0 ?.
void HighProcess::SetScriptHeadTrackTarget(TESObjectREFR* pRef)
{
    HeadTrackingTargets[BaseProcess::HEAD_TRACK_TYPE_SCRIPT] = pRef;
    HeadTrackingTargetFlags[BaseProcess::HEAD_TRACK_TYPE_SCRIPT] = true;
    OnNewHeadTrackTarget();
}

// Sets head-tracking target 3.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006344A0 XB1.2.1 0x823E4178 PC1.2 0x00634360 PC1.1 0x0062AAA0 PC1.0 0x0062ACD0 XB1.0 ?.
void HighProcess::SetCombatHeadTrackTarget(TESObjectREFR* pRef)
{
    HeadTrackingTargets[BaseProcess::HEAD_TRACK_TYPE_COMBAT] = pRef;
    HeadTrackingTargetFlags[BaseProcess::HEAD_TRACK_TYPE_COMBAT] = true;
    OnNewHeadTrackTarget();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006344F0 XB1.2.1 0x823E4188 PC1.2 0x006343B0 PC1.1 0x0062AAE0 PC1.0 0x0062AD10 XB1.0 ?.
void HighProcess::SetHeadTrackTarget(BaseProcess::HEAD_TRACK_TYPE aType, TESObjectREFR* apRef)
{
    HeadTrackingTargets[aType] = apRef;
    HeadTrackingTargetFlags[aType] = true;
    OnNewHeadTrackTarget();
}

// Sets head-tracking target 4.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00634540 XB1.2.1 0x823E41A8 PC1.2 0x00634400 PC1.1 0x0062AB30 PC1.0 0x0062AD60 XB1.0 ?.
void HighProcess::SetDialogHeadTrackTarget(TESObjectREFR* pRef)
{
    HeadTrackingTargets[BaseProcess::HEAD_TRACK_TYPE_DIALOG] = pRef;
    HeadTrackingTargetFlags[BaseProcess::HEAD_TRACK_TYPE_DIALOG] = true;
    OnNewHeadTrackTarget();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00634590 XB1.2.1 0x823E41B8 PC1.2 0x00634450 PC1.1 0x0062AB70 PC1.0 0x0062ADA0 XB1.0 ?.
void HighProcess::ClearDefaultHeadTrackTarget()
{
    HeadTrackingTargets[BaseProcess::HEAD_TRACK_TYPE_DEFAULT] = 0;
    HeadTrackingTargetFlags[BaseProcess::HEAD_TRACK_TYPE_DEFAULT] = false;
    OnNewHeadTrackTarget();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006345E0 XB1.2.1 0x823E41C8 PC1.2 0x006344A0 PC1.1 0x0062ABB0 PC1.0 0x0062ADE0 XB1.0 ?.
void HighProcess::ClearActionHeadTrackTarget()
{
    HeadTrackingTargets[BaseProcess::HEAD_TRACK_TYPE_ACTION] = 0;
    HeadTrackingTargetFlags[BaseProcess::HEAD_TRACK_TYPE_ACTION] = false;
    OnNewHeadTrackTarget();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00634630 XB1.2.1 0x823E41D8 PC1.2 0x006344F0 PC1.1 0x0062ABF0 PC1.0 0x0062AE20 XB1.0 ?.
void HighProcess::ClearScriptHeadTrackTarget()
{
    HeadTrackingTargets[BaseProcess::HEAD_TRACK_TYPE_SCRIPT] = 0;
    HeadTrackingTargetFlags[BaseProcess::HEAD_TRACK_TYPE_SCRIPT] = false;
    OnNewHeadTrackTarget();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00634680 XB1.2.1 0x823E41E8 PC1.2 0x00634540 PC1.1 0x0062AC30 PC1.0 0x0062AE60 XB1.0 ?.
void HighProcess::ClearCombatHeadTrackTarget()
{
    HeadTrackingTargets[BaseProcess::HEAD_TRACK_TYPE_COMBAT] = 0;
    HeadTrackingTargetFlags[BaseProcess::HEAD_TRACK_TYPE_COMBAT] = false;
    OnNewHeadTrackTarget();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006346D0 XB1.2.1 0x823E41F8 PC1.2 0x00634590 PC1.1 0x0062AC70 PC1.0 0x0062AEA0 XB1.0 ?.
void HighProcess::ClearDialogHeadTrackTarget()
{
    HeadTrackingTargets[BaseProcess::HEAD_TRACK_TYPE_DIALOG] = 0;
    HeadTrackingTargetFlags[BaseProcess::HEAD_TRACK_TYPE_DIALOG] = false;
    OnNewHeadTrackTarget();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00634720 XB1.2.1 0x823E4208 PC1.2 0x006345E0 PC1.1 0x0062ACB0 PC1.0 0x0062AEE0 XB1.0 ?.
void HighProcess::ClearAllHeadTrackTargets()
{
    for (SInt32 i = 0; i < 5; i++)
    {
        HeadTrackingTargets[i] = 0;
        HeadTrackingTargetFlags[i] = false;
    }
    OnNewHeadTrackTarget();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00634780 XB1.2.1 0x823E42A0 PC1.2 0x00634640 PC1.1 0x0062AD10 PC1.0 0x0062AF40 XB1.0 ?.
void HighProcess::RemoveHeadTrackTarget(TESObjectREFR* apRef)
{
    for (SInt32 i = 0; i < 5; i++)
    {
        if (HeadTrackingTargets[i] == apRef)
        {
            HeadTrackingTargets[i] = 0;
            HeadTrackingTargetFlags[i] = false;
        }
    }
    OnNewHeadTrackTarget();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00628D70 XB1.2.1 0x823E43A0 PC1.2 0x00628B00 PC1.1 0x0061B3F0 PC1.0 0x0061B5E0 XB1.0 ?.
bool HighProcess::CanSetCombatHeadTrackTarget()
{
    return HeadTrackingTargetFlags[BaseProcess::HEAD_TRACK_TYPE_DIALOG] ? false : true;
}

extern bool bReleaseTheArrow;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628240 XB1.2.1 0x823C0B78 PC1.2 0x00627FD0 PC1.1 0x00616D40 PC1.0 0x00616EC0 XB1.0 ?.
bool HighProcess::CanForceGreet(Actor* apActor)
{
    switch ((SInt16)sAnimAction)
    {
    case -1:
    case 6:
        if (cSitSleepState == 0 || cSitSleepState == 4 || cSitSleepState == 9)
            return true;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        if (apActor == pPlayer)
            bReleaseTheArrow = true;
        break;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629B50 XB1.2.1 0x823C0C10 PC1.2 0x00629930 PC1.1 0x0061C340 PC1.0 0x0061C5D0 XB1.0 ?.
void HighProcess::SetCurrentMovementComplete(bool abValue)
{
    ClearMoveDirection();
    ClearMoveTurning();
    bCompleteMovement = abValue;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00631BE0 XB1.2.1 0x823DA740 PC1.2 0x00631B00 PC1.1 0x00626350 PC1.0 0x00626580 XB1.0 ?.
DetectionState* HighProcess::InsertIntoDetectionList(Actor* apActor, DETECTION_LEVEL aedetect, bool abLineSight, SInt32 aiLevel)
{
    DetectionState* pstate = GetDetectionState(apActor);
    if (!pstate)
    {
        pstate = new DetectionState;
        pDetectedActorList->AddHead(pstate);
    }
    pstate->eDetectionLevel = aedetect;
    pstate->pActor = apActor;
    pstate->bLineofSight = abLineSight;
    pstate->iLevel = aiLevel;
    return pstate;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006289F0 XB1.2.1 0x823E35D8 PC1.2 0x00628780 PC1.1 0x0061B050 PC1.0 0x0061B240 XB1.0 ?.
float HighProcess::GetActorFloatValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, Actor* apActor)
{
    if (aiWhich == ActorValue::ENCUMBRANCE)
    {
        if (fCurrentEncumbrance < 0.0f)
            this->fCurrentEncumbrance = MiddleLowProcess::GetActorFloatValue(apActorBase, ActorValue::ENCUMBRANCE, apActor);
        return this->fCurrentEncumbrance;
    }
    if (aiWhich == ActorValue::PARALYSIS)
    {
        if ((SInt32)iParalysis < 0)
            this->iParalysis = MiddleLowProcess::GetActorValue(apActorBase, aiWhich, apActor);
        return (float)(SInt32)this->iParalysis;
    }
    return MiddleLowProcess::GetActorFloatValue(apActorBase, aiWhich, apActor);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628AC0 XB1.2.1 0x823E3700 PC1.2 0x00628850 PC1.1 0x0061B120 PC1.0 0x0061B310 XB1.0 ?.
void HighProcess::SetActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, float afValue)
{
    if (aiWhich == ActorValue::ENCUMBRANCE)
        fCurrentEncumbrance = afValue;
    else if (aiWhich == ActorValue::PARALYSIS)
    {
        float floored = floor(afValue);
        iParalysis = (SInt32)floored;
    }
    LowProcess::SetActorValue(apActorBase, aiWhich, afValue);
}

// GLOBAL PC1.2.1 0x00B36CB0 XB1.2.1 0x82A71C7C PC1.2 0x00B36CB0 PC1.1 0x00AF5BE0 PC1.0 0x00ADCDD8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDetectionActionTimer;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00634D10 XB1.2.1 0x823C0AB0 PC1.2 0x00634BD0 PC1.1 0x0061C2D0 PC1.0 0x0061C560 XB1.0 ?.
bool HighProcess::CanAttack()
{
    switch (GetAnimAction())
    {
    case ANIM_ACTION_ATTACK:
    case ANIM_ACTION_ATTACK_BOW:
    case ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED:
    {
        Animation* panim = GetAnimation();
        if (panim)
        {
            BSAnimGroupSequence* pseq = (BSAnimGroupSequence*)panim->GetCurrentSequence(AGS_LEFT_ARM);
            if (pseq)
            {
                switch (pseq->GetAnimGroup()->GetType())
                {
                case ANIM_GROUP_CAST_SELF:
                case ANIM_GROUP_CAST_TOUCH:
                case ANIM_GROUP_CAST_TARGET:
                case ANIM_GROUP_CAST_SELF_ALT:
                case ANIM_GROUP_CAST_TOUCH_ALT:
                case ANIM_GROUP_CAST_TARGET_ALT:
                    return false;
                }
            }
        }
    }
    case ANIM_ACTION_NONE:
    case ANIM_ACTION_ATTACK_FOLLOW_THROUGH:
    case ANIM_ACTION_BLOCK:
        return true;
    }
    return false;
}

// Sets the movement flags, forwarding them to the horse when mounted.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629E20 XB1.2.1 0x823C10A8 PC1.2 0x00629C00 PC1.1 0x00617040 PC1.0 0x006171C0 XB1.0 ?.
void HighProcess::SetActorsAnimation(Actor* apActor, SInt32 emovemode)
{
    if (GetMovementStoped())
        return;
    if (emovemode == -1)
        emovemode = 0x101;
    TESPackage* ppack = GetPackageThatIsRunning();
    if (ppack)
    {
        bool b = (ppack->PackData.iPackFlags >> 13) & 1;
        if (b)
            emovemode = 0x201;
    }
    SInt16 scurrent = (GetMoveMode() & 0xC00) | emovemode;
    if (apActor->GetHorse() && GetSitSleepState() == SIT_SLEEP_IS_SITTING)
    {
        Actor* phorse = apActor->GetHorse();
        phorse->GetCurrentAIProcess()->SetMoveMode(scurrent);
    }
    else
        SetMoveMode(scurrent);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00628330 XB1.2.1 0x823C4808 PC1.2 0x006280C0 PC1.1 0x00617D70 PC1.0 0x00617EA0 XB1.0 ?.
void HighProcess::ProcessSurface(Actor* apActor)
{
    if (!apActor)
        return;
    if (!apActor->CheckBreathTimer())
    {
        NiPoint3 surfacepos = apActor->GetLocationOnReference();
        surfacepos.z = apActor->GetParentCell()->GetWaterHeight() + 500.0f;
        PathHigh* path = GetPathSystemHigh();
        if (!path)
        {
            CreatePathSystem();
            path = GetPathSystemHigh();
        }
        if (path)
            path->ForceOnePointPath(surfacepos);
        SetMoveMode(0x101, 1);
    }
    else
        AddToProcedureIndexRunning(apActor, 1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00629EE0 XB1.2.1 0x823C11B8 PC1.2 F0x0064F360 PC1.1 0x006170F0 PC1.0 F0x00638CE0 XB1.0 ?.
void HighProcess::EndMoveMessage(Actor* apActor)
{
    SetCurrentMovementComplete(1);
    ClearPathSystem(apActor);
    if (apActor)
    {
        Actor* phorse = apActor->GetHorse();
        if (phorse)
        {
            if (phorse->GetCurrentAIProcess())
                phorse->GetCurrentAIProcess()->EndMoveMessage(phorse);
        }
    }
}

// Plays the next idle once the special idle is done.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0062A010 XB1.2.1 0x823C13A8 PC1.2 0x00629D90 PC1.1 0x00617200 PC1.0 0x00617330 XB1.0 ?.
void HighProcess::SetupSpecialIdle(Actor* apActor)
{
    if (apActor->IsRestrained())
        return;
    if (apActor->IsParalyzed())
        return;
    if (apActor->IsUnConscious())
        return;
    if (apActor->IsKnockedOut())
        return;
    if (apActor->GetCurrentPackage() && apActor->GetCurrentPackage()->GetNoIdlesFlag())
        return;
    Animation* panim = apActor->GetAnimation();
    if (panim && panim->SpecialIdleDonePlaying())
    {
        TESIdleForm* pidle = pIdleManager->GetIdleToPlay(apActor, (TESObjectREFR*)GetTarget());
        if (pidle)
        {
            panim->SpecialIdleAuto(pidle, apActor, pidle->GetIdleAnimGroupSection(), AnimIdle::PLAY_TYPE_AUTO);
            bDoneOnce = 0;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0062EA30 XB1.2.1 0x823C9B70 PC1.2 0x0062E890 PC1.1 0x00618EB0 PC1.0 0x00618FE0 XB1.0 ?.
void HighProcess::CreatePathSystem()
{
    if (!pPathSystem)
    {
        pPathSystem = new PathHigh;
        pPathSystem->bTempPath = false;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628940 XB1.2.1 0x823E3508 PC1.2 0x006286D0 PC1.1 0x0061AFA0 PC1.0 0x0061B190 XB1.0 ?.
SInt32 HighProcess::GetActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, Actor* apActor)
{
    if (aiWhich == ActorValue::ENCUMBRANCE)
    {
        if (fCurrentEncumbrance < 0.0f)
            this->fCurrentEncumbrance = (float)MiddleLowProcess::GetActorValue(apActorBase, ActorValue::ENCUMBRANCE, apActor);
        float value = floor(this->fCurrentEncumbrance);
        return (SInt32)value;
    }
    if (aiWhich == ActorValue::PARALYSIS)
    {
        if (iParalysis < 0)
            this->iParalysis = MiddleLowProcess::GetActorValue(apActorBase, aiWhich, apActor);
        return this->iParalysis;
    }
    return MiddleLowProcess::GetActorValue(apActorBase, aiWhich, apActor);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628B20 XB1.2.1 ? PC1.2 0x006288B0 PC1.1 0x0061B180 PC1.0 0x0061B370 XB1.0 ?.
void HighProcess::CheckModCachedActorValue(Actor* apActor, ActorValue::Index aiWhich)
{
    switch (aiWhich)
    {
    case ActorValue::ENCUMBRANCE:
        fCurrentEncumbrance = -1.0f;
        break;
    case ActorValue::PARALYSIS:
        iParalysis = -1;
        break;
    case ActorValue::STRENGTH:
    case ActorValue::LUCK:
    case ActorValue::HEAVYARMOR:
    case ActorValue::LIGHTARMOR:
        apActor->ResetArmorRating();
        break;
    }
}

// Shared with the SInt32 overload.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00633EF0 XB1.2.1 0x823E3A70 PC1.2 0x00633DB0 PC1.1 0x0061B350 PC1.0 0x0061B540 XB1.0 ?.
void HighProcess::ScriptModActorValue(Actor* apActor, ActorValue::Index aiWhich, float afValue)
{
    CheckModCachedActorValue(apActor, aiWhich);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00633EF0 XB1.2.1 ? PC1.2 F0x00633DB0 PC1.1 F0x0061B350 PC1.0 F0x0061B540 XB1.0 ?.
void HighProcess::ScriptModActorValue(Actor* apActor, ActorValue::Index aiWhich, SInt32 aiValue)
{
    CheckModCachedActorValue(apActor, aiWhich);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00628DD0 XB1.2.1 0x823E4490 PC1.2 0x00628B60 PC1.1 0x0061B450 PC1.0 0x0061B640 XB1.0 ?.
const char* HighProcess::GetCurrentHeadTrackTypeString()
{
    switch (GetCurrentHeadTrackType())
    {
    case BaseProcess::HEAD_TRACK_TYPE_DEFAULT:
        return "DEFAULT";
    case BaseProcess::HEAD_TRACK_TYPE_ACTION:
        return "ACTION";
    case BaseProcess::HEAD_TRACK_TYPE_SCRIPT:
        return "SCRIPT";
    case BaseProcess::HEAD_TRACK_TYPE_COMBAT:
        return "COMBAT";
    case BaseProcess::HEAD_TRACK_TYPE_DIALOG:
        return "DIALOG";
    default:
        return "NONE";
    }
}

// GLOBAL PC1.2.1 0x00B3B94C XB1.2.1 ? PC1.2 0x00B3B94C PC1.1 0x00AFDABC PC1.0 0x00AE4390 XB1.0 ?. Name src: OR PDB
BSSimpleList<TESObjectREFR*> TempRefList;
// GLOBAL PC1.2.1 0x00B378A8 XB1.2.1 ? PC1.2 0x00B378A8 PC1.1 0x00AF6908 PC1.0 0x00ADDA80 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDetectionTimerSetting;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00642880 XB1.2.1 0x823C9E50 PC1.2 0x00642740 PC1.1 0x0062F930 PC1.0 0x0062FB60 XB1.0 ?.
void HighProcess::EvaluateDetection(Actor* apActor, float fnumber)
{
    if (pFaderManager->GetFaderAlpha(FADER_TO_BLACK) > 0.0f)
        return;
    if (apActor->IsKnockedOut() || (apActor->GetLifeState() == ACTOR_LIFE_STATE_REANIMATE && apActor->GetGhost()))
        return;
    RunDetection(apActor);
    TempRefList.RemoveAll();
    fDetectionTimer = fDetectionTimerSetting.uValue.f + fnumber;
}

// GLOBAL PC1.2.1 0x00B368E8 XB1.2.1 0x82A718B4 PC1.2 0x00B368E8 PC1.1 0x00AF5E48 PC1.0 0x00ADCC18 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIAcquireObjectDistance;

// Finds an item near the actor to pick up.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00639EF0 XB1.2.1 0x823D1700 PC1.2 0x00639DB0 PC1.1 0x0062B770 PC1.0 0x0062B9A0 XB1.0 ?.
ItemChange* HighProcess::CreateWeaponAquireList(Actor* apActor, PACKAGE_OBJECT_TYPE aeType)
{
    ObjectList.RemoveAll();
    TESObjectCELL* pCell = apActor->GetParentCell();
    NiPoint3 pointB = apActor->GetLocationOnReference();
    eFormType = aeType;
    pObjecttoAquire = 0;
    pDataHandler->EnumReferencesCloseToPoint(pCell, pointB, fAIAcquireObjectDistance.uValue.f, apActor->GetLocationOnReference(), fAIAcquireObjectDistance.uValue.f, EvaluateReferenceforAquire, (intptr_t)apActor);
    eFormType = POTYPE_NONE;
    pObjecttoAquire = 0;
    EvaluateOrderAquireList(apActor);
    if (!ObjectList.IsEmpty())
    {
        ObjectstoAquire* pitem = (ObjectstoAquire*)ObjectList.m_item;
        ItemChange* pchange = new ItemChange(pitem->pObject, 1);
        pchange->pExtraObjectList->AddHead(pitem->pExtra);
        return pchange;
    }
    return 0;
}

// GLOBAL PC1.2.1 0x00B36C88 XB1.2.1 ? PC1.2 0x00B36C88 PC1.1 0x00AF5B5C PC1.0 0x00ADCD40 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fReEquipArmorTime;

// GLOBAL PC1.2.1 0x00B374C8 XB1.2.1 ? PC1.2 0x00B374C8 PC1.1 0x00AF68F8 PC1.0 0x00ADD8D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iPerkHeavyArmorSinkSum;

// Whether more heavy armor has to come off before swimming.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool HasHeavyArmorToShed(SInt32 aiSum, int aiSlot)
{
    return aiSum >= iPerkHeavyArmorSinkSum.uValue.i && aiSlot < 7;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00633DF0 XB1.2.1 0x823E3388 PC1.2 0x00633CB0 PC1.1 0x0061AEA0 PC1.0 0x0061B090 XB1.0 ?.
void HighProcess::ProcessUnequipArmor(Actor* apActor)
{
    if (apActor->GetSkillLevel(ActorValue::HEAVYARMOR) < 0)
    {
        UInt32 auiSlots[7];
        auiSlots[0] = 13;
        auiSlots[1] = 1;
        auiSlots[2] = 0;
        auiSlots[3] = 4;
        auiSlots[4] = 2;
        auiSlots[5] = 5;
        auiSlots[6] = 3;
        int i = 0;
        SInt32 iSum = apActor->GetWornArmorSum(ARMOR_WEIGHT_HEAVY);
        while (HasHeavyArmorToShed(iSum, i))
        {
            ItemChange* item = apActor->GetArmorBeingWorn((BIPED_OBJECT)auiSlots[i]);
            if (item)
            {
                TESObjectARMO* armor = 0;
                if (item->GetContainerObject() && item->GetContainerObject()->GetFormType() == ARMO_ID)
                    armor = (TESObjectARMO*)item->GetContainerObject();
                if (armor->GetArmorWeight() == 1)
                    apActor->UnEquipObject(armor, 1, 0, 0, 0, 0);
                delete item;
            }
            iSum = apActor->GetWornArmorSum(ARMOR_WEIGHT_HEAVY);
            i++;
        }
        bUnequippedArmorToSwim = 1;
        fReEquipArmorTimer = fReEquipArmorTime.uValue.f;
    }
    AddToProcedureIndexRunning(apActor, 1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006282B0 XB1.2.1 0x823C1500 PC1.2 0x00628040 PC1.1 0x006172C0 PC1.0 0x006173F0 XB1.0 ?.
void HighProcess::FreeUpSpecialIdle(Actor* apActor)
{
    if (!GetSitSleepState() || GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
    {
        Animation* panim = apActor->GetAnimation();
        if (panim)
            panim->SpecialIdleFree(1, 0);
        BSFaceGenAnimationData* panimdata = apActor->GetFaceAnimationData();
        if (panimdata)
            panimdata->ResetAnimCurrentMorphs(0.75f, 1, 1, 1, 1);
    }
}

// Returns true when the actor is talking or a sound is playing.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00631D70 XB1.2.1 0x823DAE18 PC1.2 0x00631C90 PC1.1 0x0061A020 PC1.0 0x0061A210 XB1.0 ?.
bool HighProcess::IsTalking(Actor* apActor)
{
    bool blocalFlag = false;
    if (apActor && apActor->IsinDialogue())
    {
        DialoguePackage* pbasepack = (DialoguePackage*)GetPackageThatIsRunning();
        if (pbasepack && pbasepack->GetPackType() == 0x12 && pbasepack->pTalkingActor == apActor)
            blocalFlag = true;
    }
    else if (pSoundHandle[0])
        blocalFlag = true;
    return blocalFlag;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00632370 XB1.2.1 0x823DDC68 PC1.2 0x00632230 PC1.1 0x00628440 PC1.0 0x00628670 XB1.0 ?.
UInt16 HighProcess::GetSaveSize(UInt32 aiFlags, MobileObject* pmob)
{
    UInt16 isize = MiddleHighProcess::GetSaveSize(aiFlags, pmob);
    UInt16 base = isize;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize += 6;
    isize += 0x36;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x32)
        isize += 4;
    isize += 0x2D;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x3F)
        isize += 5;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x42)
        isize += 5;
    isize += 0xE;
    isize += pDetectedActorList->ItemsInList() * 0xD;
    if (aiFlags & CHANGE_REFR_ANIMATION)
        isize += 1;
    isize += GetCharControllerSaveSize(pmob) + 2;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5A)
        isize += 0x1E;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5D)
        isize += 8;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6A)
        isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
        isize += 0x18;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    LOG_SAVE_SIZE(isize - base, 0x2AEE, ".\\AI\\HighProcess.cpp");
#else
    LOG_SAVE_SIZE(isize - base, 0x2AAF, ".\\AI\\HighProcess.cpp"); // the line in the 1.0/1.1 file
#endif
    return isize;
}

// Starts combat unless the actors own each other.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00633CB0 XB1.2.1 0x823E3180 PC1.2 0x00633B70 PC1.1 0x0061AD70 PC1.0 0x0061AF60 XB1.0 ?.
bool HighProcess::EnterCombat(Actor* apActor, Actor* apTarget, bool absendalarm, bool abfleeing, bool abForceFlee, bool abIsAggressor, char acTeam, bool bforcecombat, bool bIgnoreDefensivePackage, bool abCastSpell)
{
    Actor* actor = (Actor*)apActor;
    Actor* target = (Actor*)apTarget;
    if (!target)
        return false;
    TESPackage* ppack = GetPackageThatIsRunning();
    if (ppack && ppack->GetPackType() == 0x1D)
    {
        TESTopic* pTopic = TESTopic::GetTopic(DT_DETECTION, 1);
        SetActionHeadTrackTarget(pPlayer);
        actor->SetDialogueItemTarget(pPlayer);
        ProcessGreet(actor, pTopic, 0, 0, 1);
    }
    if (actor->IsHorse() && actor->GetRider())
        return false;
    if (bUnequippedArmorToSwim)
    {
        ProcessRemoveWorn(actor, 0, 0);
        this->bUnequippedArmorToSwim = 0;
        fReEquipArmorTimer = fReEquipArmorTime.uValue.f;
    }
    if (!actor->GetCurrentAIProcess()->GetCommandingActor() && actor->GetOwner() && actor->IsAnOwner(target, 1))
        return false;
    if (target->GetOwner() && target->IsAnOwner(actor, 1))
        return false;
    return MiddleHighProcess::EnterCombat(apActor, apTarget, absendalarm, abfleeing, abForceFlee, abIsAggressor, acTeam, bforcecombat, bIgnoreDefensivePackage, abCastSpell);
}

// Collects the actors near a reference.
// GLOBAL PC1.2.1 0x00B3B944 XB1.2.1 0x82AF3394 PC1.2 0x00B3B944 PC1.1 0x00AFDAD0 PC1.0 0x00AE43A4 XB1.0 ?. Name src: OR PDB
BSSimpleList<TESObjectREFR*> DoorRefListCrime;
// Takes over the state of the process being replaced.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006299F0 XB1.2.1 0x823C0890 PC1.2 0x006297D0 PC1.1 0x0061C160 PC1.0 0x0061C3F0 XB1.0 ?.
void HighProcess::HighCopy(HighProcess* apProcess)
{
    this->pArraylastFourObjects[0] = apProcess->pArraylastFourObjects[0];
    pArraylastFourObjects[1] = apProcess->pArraylastFourObjects[1];
    pArraylastFourObjects[2] = apProcess->pArraylastFourObjects[2];
    pArraylastFourObjects[3] = apProcess->pArraylastFourObjects[3];
    this->fPackageEvalTimer = apProcess->fPackageEvalTimer;
    this->fUseItemTimer = apProcess->fUseItemTimer;
    this->fHoldAttackTimer = apProcess->fHoldAttackTimer;
    this->bactivateAnim = apProcess->bactivateAnim;
    BSSimpleList<DetectionState*>* plist = apProcess->pDetectedActorList;
    while (plist && plist->m_item)
    {
        pDetectedActorList->AddTail(plist->m_item);
        plist = plist->m_pkNext;
    }
    this->pBoneLOD = apProcess->pBoneLOD;
    this->iLastBoneLOD = apProcess->iLastBoneLOD;
    fCurrentEncumbrance = apProcess->fCurrentEncumbrance;
    iParalysis = apProcess->iParalysis;
    this->iHasHealingSpell = apProcess->iHasHealingSpell;
    this->iHasHealingPotion = apProcess->iHasHealingPotion;
    bCurrentlyReanimating = apProcess->bCurrentlyReanimating;
    pLipSynicAnim = apProcess->pLipSynicAnim;
    bWaitingForLipFile = apProcess->bWaitingForLipFile;
    this->pDialogTarget = apProcess->pDialogTarget;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629B70 XB1.2.1 0x823C0CA0 PC1.2 0x00629950 PC1.1 0x00616DA0 PC1.0 0x00616F20 XB1.0 ?.
bool HighProcess::CheckforNewPackage(Actor* apActor, bool abFlag)
{
    if (GetSitSleepState() != SIT_SLEEP_NORMAL && GetSitSleepState() != SIT_SLEEP_IS_SITTING && GetSitSleepState() != SIT_SLEEP_IS_SLEEPING)
        return false;
    if (pRunOncePackage)
    {
        if (!abFlag)
            return false;
        if (this->pRunOncePackage && this->pRunOncePackage->GetPackType() != 0x15)
            SetRunOncePackage(0);
    }
    TESPackage* prev = apActor->GetCurrentPackage();
    float fhour = appCalendar.GetHour();
    bool bRedress = false;
    bool bnewPackage = false;
    if (prev)
    {
        if (prev->GetPackType() == 4)
            bRedress = true;
        else
        {
            if (prev->GetForceUnequipArmor())
                bRedress = true;
            else if (prev->GetForceUnequipWeapon())
                bRedress = true;
        }
    }
    if (abFlag || !pCurrentPackage || fPackageEvalTimer <= 0.0f || iHourPackageEvaluated != (SInt32)fhour)
    {
        bnewPackage = LowProcess::CheckforNewPackage(apActor, abFlag);
        iHourPackageEvaluated = (SInt32)fhour;
        this->fPackageEvalTimer = 20.0f;
    }
    this->fPackageEvalTimer -= appTimer.GetSeconds();
    if (bnewPackage)
    {
        bactivateAnim = 0;
        SetContinuingPackage(0);
        if (this->pRunOncePackage && this->pRunOncePackage->GetPackType() != 0x15)
            SetRunOncePackage(0);
        SetCurrentActionComplete(0);
        SetTargetActivated(0);
        FreeUpSpecialIdle(apActor);
        fHoldAttackTimer = 0.0f;
        fScriptPackageEndTime = 0.0f;
        fUseItemTimer = 0.0f;
        fEvaluateAquireTimer = 0.0f;
        iArrowsFired = 0;
        bStop = 0;
        pTarget = 0;
        bWeaponAlertDrawn = 0;
        ClearAquireList();
        if (!apActor->GetHorse() && apActor->GetSitSleepState())
            apActor->InitiateGetUpPackage();
        if (bRedress)
        {
            TESNPC* pnpc = 0;
            TESCreature* pcreature = 0;
            switch (apActor->GetObjectReference()->GetFormType())
            {
            case NPC__ID:
                pnpc = (TESNPC*)apActor->GetObjectReference();
                break;
            case CREA_ID:
                pcreature = (TESCreature*)apActor->GetObjectReference();
                break;
            }
            bool abwearweapon = true;
            bool abweararmor = true;
            TESPackage* newPackage = this->pCurrentPackage;
            if (newPackage)
            {
                if (newPackage->GetForceUnequipArmor())
                    abweararmor = false;
                if (newPackage->GetForceUnequipWeapon())
                    abwearweapon = false;
            }
            if (pnpc)
                pnpc->InitDefaultWorn(apActor, abweararmor, abwearweapon, false, true);
            else if (pcreature)
                pcreature->InitDefaultWorn(apActor, abweararmor, abwearweapon, 1);
        }
    }
    return bnewPackage;
}

// Casts the package spell at the package location.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0062B420 XB1.2.1 0x823C3150 PC1.2 0x0062B1A0 PC1.1 0x00617930 PC1.0 0x00617A60 XB1.0 ?.
void HighProcess::ProcessCast(Actor* apActor)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    MagicItem* pSpell = 0;
    if (pPack->GetPackageTarget())
        pSpell = dynamic_cast<MagicItem*>(pPack->GetPackageTarget()->GetTargObject());
    TESObjectREFR* pref = 0;
    if (!pSpell)
    {
        if (pCurrentPackageSpell)
        {
            pSpell = (MagicItem*)pCurrentPackageSpell;
            pCurrentPackageSpell = 0;
            PackageTarget temptarget;
            temptarget.SetTargObject(static_cast<MagicItemForm*>(pSpell));
            pPack->SetPackageTarget(&temptarget);
        }
        else
        {
            AddToProcedureIndexRunning(apActor, 1);
            return;
        }
    }
    if (pGenericLocation)
        pref = (TESObjectREFR*)pGenericLocation;
    else if (pPack->GetPackageLocation())
        pref = pPack->GetPackageLocation()->GetLocReference();
    if (apActor->GetAnimAction() == ANIM_ACTION_NONE && (pPack->GetPackType() == 0x1C || pSpell->GetEffectItem(0)->data.iRange == MagicSystem::SELF))
    {
        apActor->MagicCaster::CastSpell(pSpell, static_cast<MagicTarget*>(apActor), 0);
        apActor->RestoreMagicka(0.5f, true);
        if (pPack->GetPackType() == 0x1C)
            AddToProcedureIndexRunning(apActor, 1);
    }
    else if (apActor->GetAnimAction() == ANIM_ACTION_NONE)
    {
        if (pref && pref->IsActor() && pref != apActor)
            static_cast<Actor*>(pref)->GetCurrentAIProcess()->SetRunOncePackage(0);
        AddToProcedureIndexRunning(apActor, 1);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062E890 XB1.2.1 0x823C9858 PC1.2 0x0062E6F0 PC1.1 0x0061F760 PC1.0 0x0061F990 XB1.0 ?.
bool HighProcess::FindDoorsToSendYellAlarm(TESObjectREFR* apRef, intptr_t aiFilterData)
{
    if (apRef && !apRef->GetDelete() && !apRef->GetTemporary() && apRef->GetObjectReference()->GetFormType() == DOOR_ID && apRef->GetTeleport())
        DoorRefListCrime.AddHead(apRef);
    return false;
}

// Moves the nearby actors to their process level.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062E8E0 XB1.2.1 0x823C98E8 PC1.2 0x0062E740 PC1.1 0x0061F7B0 PC1.0 0x0061F9E0 XB1.0 ?.
void HighProcess::GuardCallforHelp(Actor* apActor, Actor* apCriminal)
{
    pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), (float)iCrimeAlarmRecDistance.uValue.i, apActor->GetLocationOnReference(), (float)iCrimeAlarmRecDistance.uValue.i, HighProcess::FindDoorsToSendYellAlarm, (intptr_t)apActor);
    BSSimpleList<TESObjectREFR*>* ptemplist = g_processManager.SendResistArresttoGuards(apCriminal, &DoorRefListCrime);
    BSSimpleList<TESObjectREFR*>* pListRef = ptemplist;
    if (ptemplist)
    {
        for (; ptemplist && ptemplist->GetItem();)
        {
            Actor* pSendactor = 0;
            if (ptemplist->m_item->IsActor())
                pSendactor = (Actor*)ptemplist->m_item;
            ptemplist = ptemplist->m_pkNext;
            if (pSendactor && pSendactor->GetCurrentProccesType())
            {
                BaseProcess* process = pSendactor->GetCurrentAIProcess();
                process->SetLastTimeProcessed(appCalendar.GetHour() - 1.0f);
                g_processManager.RemoveReference(pSendactor, pSendactor->GetCurrentProccesType());
                g_processManager.AddReference(pSendactor, pSendactor->GetCurrentProccesType(), 0, 0, 0);
            }
        }
        pListRef->RemoveAll();
        delete pListRef;
    }
    DoorRefListCrime.RemoveAll();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0063CDC0 XB1.2.1 0x823DA948 PC1.2 0x0063CC80 PC1.1 0x00626430 PC1.0 0x00626660 XB1.0 ?.
void HighProcess::Update3dModel(Actor* apActor)
{
    if (!bUpdate3dModel)
        return;
    if (!apActor->Get3D())
        return;
    BSShaderManager::GetShadowSceneNode(0)->RemoveObject(apActor->Get3D());
    bool bresetUpdate = false;
    if (apActor->GetActorValue(ActorValue::VAMPIRISM) && !bBipedAnimUpdateSkins)
    {
        bBipedAnimUpdateSkins = true;
        bresetUpdate = true;
    }
    apActor->ReplaceModel();
    if (bresetUpdate)
        bBipedAnimUpdateSkins = false;
    BSShaderManager::GetShadowSceneNode(0)->AddObject(apActor->Get3D());
    TESNPC* pnpc = 0;
    if (apActor->IsNPC())
        pnpc = (TESNPC*)apActor->GetObjectReference();
    BSFaceGenAnimationData* panimdata = apActor->GetFaceAnimationData();
    if (panimdata)
        panimdata->SetDead(apActor->IsDead(false), 1);
    if (pnpc)
        pnpc->FixNPCNormals(apActor);
    RefreshMagicShaderEffects(apActor, 1, 1, 0);
    if (BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2 && apActor->IsRefractive())
        apActor->SetRefraction(true, apActor->GetExtra()->GetRefractionPropertyExtra()->fRefractionPower);
    else
        apActor->UpdateAlpha();
    if (apActor == pPlayer && Interface::GetInventoryMenuVisible())
    {
        pPlayer->RecloneInventory3D();
    }
    else
    {
        NiNode* pobj = (NiNode*)apActor->Get3D();
        if (apActor == pPlayer && !pPlayer->Is3rdPerson())
            pobj = (NiNode*)pobj->GetAt(0);
        apActor->InitLightingPropertyPtr(pobj);
        if (apActor != pPlayer)
        {
            SetReferenceIDOnScenegraph((NiNode*)apActor->Get3D(), apActor->GetFormID());
        }
    }
    bUpdate3dModel = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
static inline void ResolveForm(T*& form)
{
    form = dynamic_cast<T*>(TESForm::GetFormByNumericID((UInt32)form));
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void ResolveRef(TESObjectREFR*& ref)
{
    UInt32 id = (UInt32)(uintptr_t)ref;
    ref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(id));
}

// Makes the actor greet or follow the player.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00631EC0 XB1.2.1 0x823DB010 PC1.2 0x00631DE0 PC1.1 0x006266F0 PC1.0 0x00626920 XB1.0 ?.
void HighProcess::CreateFollownoEscort(Actor* apActor, bool abflag)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (pPack && !(pPack->GetPCContinue() && pPack->GetServicesEnabled()))
    {
        SInt8 type = pPack->GetPackType();
        if (type == 5)
        {
            UInt32 index = pPack->ePROCEDURE_TYPE;
            if (Procedure_Action[index][GetProcedureIndexPackingRunning()] != 1)
                return;
        }
        else if (type == 6 || type == 0)
        {
            UInt32 index = pPack->ePROCEDURE_TYPE;
            if (Procedure_Action[index][GetProcedureIndexPackingRunning()] != 0x2C)
                return;
        }
        else
            return;
    }
    if (!apActor->GetHorse() && apActor->GetSitSleepState())
        apActor->InitiateGetUpPackage();
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_FOLLOW);
    ppack->SetMustReachLocation(true);
    ppack->SetMustComplete(true);
    PackageTarget* pnew = new PackageTarget;
    ppack->SetPackageTarget(pnew);
    delete pnew;
    ppack->GetPackageTarget()->SetTargType(PTT_REFERENCE);
    ppack->GetPackageTarget()->SetTargReference(pPlayer);
    if (abflag)
        ppack->GetPackageTarget()->SetTargValue(3000);
    else
        ppack->GetPackageTarget()->SetTargValue(80);
    ppack->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_FOLLOW_WITHOUT_ESCORT;
    apActor->PutCreatedPackage(ppack, 1, 1);
    SetActionHeadTrackTarget(pPlayer);
    if (abflag)
        ModAwarePlayerTimer(fAIAwareofPlayerTimer.uValue.f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00632C30 XB1.2.1 0x823DF3B0 PC1.2 0x00632AF0 PC1.1 0x006296E0 PC1.0 0x00629910 XB1.0 ?.
void HighProcess::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags, MobileObject* pmob)
{
    MiddleHighProcess::InitLoadGame(aiFlags, aiOldFlags, pmob);
    ResolveRef(pGreetActor);
    ResolveRef(plastDetected);
    TESObjectREFR* resolved2C4 = dynamic_cast<TESObjectREFR*>(
        TESForm::GetFormByNumericID((UInt32)(uintptr_t)pTeleportFadeRef));
    BSSimpleList<DetectionState*>* plastList = 0;
    BSSimpleList<DetectionState*>* plist = pDetectedActorList;
    pTeleportFadeRef = (TESObjectREFR*)resolved2C4;
    for (; plist; )
    {
        if (plist->IsEmpty())
            break;
        DetectionState* pdectectionState = plist->m_item;
        Actor* iactorID = pdectectionState->pActor;
        if (iactorID)
            pdectectionState->pActor = dynamic_cast<Actor*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)iactorID));
        if (!pdectectionState->pActor)
        {
            if (!plastList)
            {
                plist->RemoveHead();
                delete pdectectionState;
            }
            else
            {
                plastList->Remove(pdectectionState);
                plist = plastList->m_pkNext;
                delete pdectectionState;
            }
        }
        else
        {
            plastList = plist;
            plist = plist->m_pkNext;
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5A)
    {
        for (SInt32 i = 0; i < 5; i++)
        {
            UInt32 itargetID = (UInt32)(uintptr_t)HeadTrackingTargets[i];
            if (itargetID)
                HeadTrackingTargets[i] = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(itargetID));
        }
        UInt32 ilastTargetID = (UInt32)(uintptr_t)pLastTarget;
        if (ilastTargetID)
            this->pLastTarget = (TESObjectREFR*)dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(ilastTargetID));
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6A)
    {
        UInt32 idialogTargetID = (UInt32)(uintptr_t)this->pDialogTarget;
        if (idialogTargetID)
            this->pDialogTarget = (Actor*)dynamic_cast<Actor*>(TESForm::GetFormByNumericID(idialogTargetID));
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00632E40 XB1.2.1 0x823DF6E8 PC1.2 0x00632D00 PC1.1 0x006298F0 PC1.0 0x00629B20 XB1.0 ?.
void HighProcess::Revert(UInt32 aiFlags, MobileObject* pmob)
{
    Actor* pactor = 0;
    if (pmob && pmob->IsActor())
        pactor = (Actor*)pmob;
    MiddleHighProcess::Revert(aiFlags, pmob);
    if (pSaveLoadGame->GetRevertBefore())
    {
        fCurrentEncumbrance = -1.0f;
        iParalysis = -1;
        fDelayTimer = 0.0f;
        iHasHealingSpell = -1;
        fSoundDelay = 0.0f;
        iHasHealingPotion = -1;
        fGreetingTimer = 0.0f;
        iHourPackageEvaluated = -1;
        fAwarePlayerTimer = 0.0f;
        bDialoguewithPlayer = 0;
        fDetectGreetTimer = 0.0f;
        bCheckDeadTalk = 0;
        fEvaluateAquireTimer = 0.0f;
        bGreetingFlag = 0;
        fHoldAttackTimer = 0.0f;
        bHeadTrack = 1;
        fUseItemTimer = 0.0f;
        bWeaponAlertDrawn = 0;
        fBreathTimer = 20.0f;
        pgreettopic = 0;
        bContinuingPackageforPC = 0;
        fTalkTimer = 0.0f;
        iArrowsFired = 0;
        fTurnTime = 0.0f;
        cLastTurnDir = 0;
        fVoiceTimer = 0.0f;
        bactivateAnim = 0;
        fInCombatNoDetectionTimer = 0.0f;
        iNumberGuardsPersuing = 0;
        fScriptPackageEndTime = 0.0f;
        bStop = 0;
        fHealthBarAlphaValue = 0.0f;
        bUnequippedArmorToSwim = 0;
        fActorHealthPercentage = 1.0f;
        cLastTurn = 0;
        fHealthBarEmittanceValue = 0.0f;
        bCurrentlyReanimating = 0;
        fReEquipArmorTimer = 0.0f;
        bWaitingForLipFile = 0;
        pLipSynicAnim = 0;
        bLipFileFailed = 0;
        pHorsePoint = NiPoint3::ZERO;
        for (SInt32 i = 0; i < 5; i++)
        {
            HeadTrackingTargets[i] = 0;
            HeadTrackingTargetFlags[i] = false;
        }
        fDetectionModifer = 0.0f;
        fDetectionModifierTimer = 0.0f;
        pLastTarget = 0;
        bForceRotate = 0;
        BSSimpleList<SpellItem*>* list = pLeveledSpellList;
        if (list)
        {
            list->RemoveAll();
            this->pLeveledSpellList = 0;
        }
        pArraylastFourObjects[0] = 0;
        pArraylastFourObjects[1] = 0;
        pArraylastFourObjects[2] = 0;
        pArraylastFourObjects[3] = 0;
        if (pactor)
            FreeUpSpecialIdle(pactor);
    }
    if (pSaveLoadGame->GetRevertAfter())
        bCompleteMovement = 0;
}

// GLOBAL PC1.2.1 0x00B36B20 XB1.2.1 ? PC1.2 0x00B36B20 PC1.1 0x00AF5F5C PC1.0 0x00ADCDA8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIInteriorSpectatorDistance;
// GLOBAL PC1.2.1 0x00B36B18 XB1.2.1 ? PC1.2 0x00B36B18 PC1.1 0x00AF5C54 PC1.0 0x00ADD088 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIInteriorSpectatorDetection;
// GLOBAL PC1.2.1 0x00B36B10 XB1.2.1 ? PC1.2 0x00B36B10 PC1.1 0x00AF5DA0 PC1.0 0x00ADCF48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIExteriorSpectatorDistance;
// GLOBAL PC1.2.1 0x00B36B08 XB1.2.1 ? PC1.2 0x00B36B08 PC1.1 0x00AF5CB8 PC1.0 0x00ADCFE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIExteriorSpectatorDetection;

// Runs the spectator package procedure.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062A350 XB1.2.1 0x823C1C28 PC1.2 0x0062A0D0 PC1.1 0x00617330 PC1.0 0x00617460 XB1.0 ?.
void HighProcess::ProcessObserveCombat(Actor* apActor)
{
    SpectatorPackage* pbasepack = (SpectatorPackage*)GetPackageThatIsRunning();
    if (!pbasepack || pbasepack->GetPackType() != 0x13)
        return;
    SInt32 imove = 0x201;
    NiPoint3 loc = pbasepack->GetEventCenter();
    float fdistancepoint = apActor->GetDistanceFromPoint(loc);
    TESObjectCELL* pcell = apActor->GetParentCell();
    bool blocalFlag = false;
    if (!pbasepack->pSpecEvent || !pbasepack->pSpecEvent->IsEventStillActive())
    {
        SpectatorEventsRunning.RemoveEvent(pbasepack->pSpecEvent);
        apActor->EndInterruptPackage();
        return;
    }
    float watchDistance;
    float detection;
    NiPoint3 newpoint;
    if (pcell && pcell->GetInterior())
    {
        watchDistance = *fAIInteriorSpectatorDistance.GetFloatPtr();
        detection = *fAIInteriorSpectatorDetection.GetFloatPtr();
        if (fdistancepoint < watchDistance)
            blocalFlag = true;
    }
    else
    {
        watchDistance = fAIExteriorSpectatorDistance.uValue.f;
        detection = fAIExteriorSpectatorDetection.uValue.f;
        if (fdistancepoint < detection)
            blocalFlag = true;
    }
    if (bCompleteMovement)
    {
        if (blocalFlag)
        {
            NiPoint3 localNewpoint = pbasepack->GetMoveAwayPoint(apActor, DidPathingFail());
            if (!pcell->GetInterior())
                pcell = pDataHandler->GetCellFromWorldCoord(loc.x, loc.y, apActor->GetWorldSpace(), 0);
            if (!SetupPathFinding(apActor, localNewpoint, pcell, apActor->GetWorldSpace()))
                return;
            pbasepack->LookAtCombatant(apActor, false);
            pbasepack->MakeCombatComment(apActor, false);
        }
    }
    if (!this->bCompleteMovement)
    {
        newpoint = pbasepack->GetDestinationPoint(apActor);
        apActor->GetDistanceFromPoint(newpoint);
        if (fdistancepoint <= watchDistance * 0.3f && GetMoveMode() == 0x201)
            imove = 0x101;
        else if (GetMoveMode() == 0x101)
            imove = 0x101;
        else if (apActor->IsNPC() && pcell && !pcell->GetInterior()
            && (GetMoveMode() == 0x102 || !apActor->IsMoving()) && !DidPathingFail())
            apActor->GetDistanceFromPoint(loc);
        SetActorsAnimation(apActor, imove);
        MoveActorTowardsGoal(apActor, newpoint, pcell, apActor->GetWorldSpace(), -1.0f);
    }
    else if (apActor->IsNPC())
    {
        pbasepack->LookAtCombatant(apActor, true);
        pbasepack->MakeCombatComment(apActor, true);
    }
    if (fdistancepoint >= detection * 2.0f)
        apActor->EndInterruptPackage();
}

// GLOBAL PC1.2.1 0x00B3B92C XB1.2.1 ? PC1.2 0x00B3B92C PC1.1 0x00AFDA38 PC1.0 0x00AE430C XB1.0 ?. Name src: inferred
UInt8 g_bGreetingDone;
// GLOBAL PC1.2.1 0x00B1490C XB1.2.1 ? PC1.2 0x00B1490C PC1.1 0x00AFD3E4 PC1.0 0x00AE3DE4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bBackgroundLoadLipFiles;
// GLOBAL PC1.2.1 0x00B36CC0 XB1.2.1 0x82A71C8C PC1.2 0x00B36CC0 PC1.1 0x00AF5DC0 PC1.0 0x00ADCFF0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCheckDeadBodyTimer;

// Runs the greet procedure on the target.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062A660 XB1.2.1 0x823C2028 PC1.2 0x0062A3E0 PC1.1 0x0061C780 PC1.0 0x0061CA10 XB1.0 ?.
void HighProcess::ProcessGreetDead(Actor* apActor)
{
    if (pPlayer->IsSleepingorResting())
    {
        apActor->EndInterruptPackage();
        return;
    }
    if (!pTarget)
        SetTargetForPackage(apActor);
    Actor* pact = (Actor*)pTarget;
    Actor* ptalkactor = pact;
    DialogueItem* pVoice = 0;
    if (!ptalkactor)
    {
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (!(apActor->GetDistanceFromReference(ptalkactor, 0) > 400.0f))
#else
    if (!(apActor->GetDistanceFromReference(ptalkactor, 0) > 400.0))
#endif
    {
        if (apActor->IsNPC() && ptalkactor->pMyKiller != apActor && ptalkactor->IsNPC())
        {
            if (!GetCurrentActionComplete())
            {
                TESTopic* pTopic = TESTopic::GetTopic(DT_MISCELLANEOUS, 3);
                if (pTopic)
                {
                    StopSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
                    pVoice = pTopic->CreateDialogueItem(apActor, pTarget, 0, 0);
                    SetActionHeadTrackTarget(pTarget);
                    if (pVoice)
                    {
                        pVoice->FirstResponse();
                        DialogueResponse* pResponse = pVoice->GetCurrentResponse();
                        if (pResponse)
                        {
                            bool flag = bBackgroundLoadLipFiles.uValue.b;
                            fSoundDelay = apActor->SpeakSoundFunction(pResponse->GetVoice().String(), pSoundHandle[0], pResponse->GetEmotion(), pResponse->GetEmotionValue(), pResponse->GetText().Length(), 0, 0, flag, 1);
                            SetupSpecialIdle(apActor);
                        }
                    }
                    pgreettopic = pVoice;
                    bGreetingFlag = 1;
                    SetCurrentActionComplete(1);
                }
            }
            else
            {
                if (this->fSoundDelay > 0.0f)
                    this->fSoundDelay -= appTimer.fDelta;
                else
                    g_bGreetingDone = 1;
                if (this->pgreettopic)
                {
                    this->pgreettopic->RunResult();
                    delete this->pgreettopic;
                    this->pgreettopic = 0;
                }
            }
            if (g_bGreetingDone)
            {
                this->pgreettopic = 0;
                this->bGreetingFlag = 0;
            }
        }
        else if (!GetCurrentActionComplete())
        {
            SetupSpecialIdle(apActor);
            SetCurrentActionComplete(1);
        }
        Animation* panim = apActor->GetAnimation();
        if (!panim || !panim->SpecialIdleDonePlaying())
            return;
        if (ptalkactor->GetCurrentAIProcess())
            ptalkactor->GetCurrentAIProcess()->SetGreetingFlag(0);
        ptalkactor->fCheckMyDeadBodyTimer = *fCheckDeadBodyTimer.GetFloatPtr();
        ClearActionHeadTrackTarget();
        if (ObjectList.GetItem())
        {
            if (GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE) && GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE)->IsPlaying())
                return;
            ObjectstoAquire* pobj = ObjectList.GetItem();
            TESObjectREFR* ref = pobj->pRef;
            ObjectList.RemoveHead();
            delete pobj;
            SetCurrentActionComplete(0);
            AddToProcedureIndexRunning(apActor, -1);
            pTarget = ref;
            TESPackage* ppack = GetPackageThatIsRunning();
            ppack->GetPackageLocation()->SetLocReference(pTarget);
            DeadDetectList.AddHead(ref);
        }
        else
            AddToProcedureIndexRunning(apActor, 1);
    }
    else
        AddToProcedureIndexRunning(apActor, 1);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0049E750 XB1.2.1 0x821CB1C8 PC1.2 0x0049E5D0 PC1.1 0x00496D10 PC1.0 0x00496E10 XB1.0 ?.
NiAVObject* TESWaterSystem::CreateWadingWaterQuad(void* apSource, float afScale)
{
    NiTriShape* pShape = CreateQuadShape(CreateQuadData(afScale, afScale, 0x400, 1, 1, 1));
    NiPoint3 kZero( 0.0f, 0.0f, 0.0f );
    if (pPlayer)
        pShape->SetTranslate(pPlayer->GetData()->Location);
    else
        pShape->SetTranslate(kZero);
    TESWaterSystem::spWaterRoot->AttachChild(pShape, true);
    pShape->UpdateEffects();
    BSShaderManager::PrepareObject(pShape, 0x11, 0, 1);
    return pShape;
}

// Sets up the render targets and geometry of a wake.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0049E7F0 XB1.2.1 ? PC1.2 0x0049E670 PC1.1 0x00496DC0 PC1.0 0x00496EC0 XB1.0 ?.
void TESWaterSystem::InitializeWadingWater(WadingWaterData* wake)
{
    if (TESWaterSystem::spWaterRoot && TESWaterSystem::bUseWaterDisplacements.uValue.b)
    {
        wake->spSimHeightMap = InitializeGreyTexture();
        wake->spSimNormalMap = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, 0x100, 6, 0, 0);
        NiAVObject* pNode = CreateWadingWaterQuad((NiNode*)TESWaterSystem::spWaterRoot, 1024.0f);
        wake->pWadingWaterGeometry = pNode;
        WaterShaderProperty* pProperty = (WaterShaderProperty*)pNode->GetProperty(NiProperty::SHADE);
        pProperty->bDisplacement = true;
        pProperty->pDisplacementNormalMap = wake->spSimNormalMap->GetTexture();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00634890 XB1.2.1 ? PC1.2 0x00634750 PC1.1 0x0062AD70 PC1.0 0x0062AFA0 XB1.0 ?.
void TESWaterSystem::AddWadingWater(WadingWaterData* wake)
{
    WadingWaterList.AddHead(wake);
}

// Frame time from the registered timer callback.
// Updates the water wake of the actor.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0063F700 XB1.2.1 0x823DFFD0 PC1.2 0x0063F5C0 PC1.1 0x0062D0C0 PC1.0 0x0062D2F0 XB1.0 ?.
void HighProcess::UpdateWadingWater(Actor* apActor)
{
    if (!TESWaterSystem::bUseWaterDisplacements.uValue.b)
        return;
    TESObjectCELL* interior = tes->GetInterior();
    if (interior && !interior->HasWater())
        return;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    double waterHeight = apActor->GetParentCell()->GetWaterHeight();
#else
    // 1.2 change: the water height was held in a float.
    float waterHeight = apActor->GetParentCell()->GetWaterHeight();
#endif
    if (waterHeight > apActor->GetLocationOnReference().z && !apActor->IsPointDeepUnderwater(apActor->GetData()->Location, apActor->GetParentCell(), 1.0f))
    {
        TESWaterSystem* list = tes->GetWaterSystem();
        if (list && !pWadingWater && !WaterShader::bUseLavaPass && !apActor->GetHorse() && !apActor->IsDead(0)
            && !(apActor->GetParentCell()->GetWaterHeight() != 0.0f && !tes->GetInterior())
            && (apActor == pPlayer || list->NumWadingWater() <= 8))
        {
#ifdef VIBLIVION
            RenderThreadTouch(RT_TOUCH_GRASS_WATER);   // the render thread walks the wake list and borrows from the target pool
#endif
            this->pWadingWater = new WadingWaterData;
            list->InitializeWadingWater(this->pWadingWater);
            this->pWadingWater->pActor = apActor;
            list->AddWadingWater(this->pWadingWater);
            list->UpdateWadingWaterGeometry(this->pWadingWater, 1);
        }
        if (this->pWadingWater)
            this->pWadingWater->fTimer = 0.0f;
        if (this->pWadingWater)
        {
            if (apActor->GetHorse() || apActor->IsDead(0)
                || (apActor->GetParentCell()->GetWaterHeight() != 0.0f && !tes->GetInterior()))
            {
                this->pWadingWater->bRemoveMe = true;
                this->pWadingWater = 0;
            }
        }
    }
    else if (this->pWadingWater)
    {
        if (this->pWadingWater->fTimer < 10.0f)
            this->pWadingWater->fTimer += BSShaderManager::GetTimer(1, 1);
        else
        {
            this->pWadingWater->bRemoveMe = true;
            this->pWadingWater = 0;
        }
        if (apActor->GetHorse())
        {
            this->pWadingWater->bRemoveMe = true;
            this->pWadingWater = 0;
        }
    }
}

// Runs the flee package procedure.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062B7A0 XB1.2.1 0x823C36C0 PC1.2 0x0062B520 PC1.1 0x00617B20 PC1.0 0x00617C50 XB1.0 ?.
void HighProcess::ProcessFleeNonCombat(Actor* apActor)
{
    TESPackage* ppackage = GetPackageThatIsRunning();
    FleePackage* pPack = 0;
    if (ppackage && ppackage->GetPackType() == 0x10)
    {
        pPack = (FleePackage*)ppackage;
        pPack->CheckForCombatStatusofList();
    }
    if (apActor->IsOverEncumbered())
    {
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    if (!pTarget)
        SetTargetForPackage(apActor);
    SetLocationForPackage(apActor);
    float fradius;
    if (ppackage->GetPackageTarget())
        fradius = ppackage->GetPackageTarget()->GetTargValue();
    else
        fradius = ppackage->GetLocationRadius();
    if (pTarget && apActor->GetDistanceFromReference(pTarget, 0) < fradius)
    {
        apActor->InitiateFlee(apActor, 1, 1, 0, 0);
        Actor* pact = 0;
        if (pTarget && pTarget->IsActor())
            pact = (Actor*)pTarget;
        if (pPack && pact)
            pPack->AddPursuingActor(pact);
        return;
    }
    if (!pTarget && !ppackage->IsActorAtLocation(apActor, 0, -1.0f))
    {
        TESObjectCELL* cell = ppackage->GetLocationCell(apActor);
        NiPoint3 FleePoint = ppackage->GetLocationCoord(apActor);
        if (bCompleteMovement)
        {
            SetupPathFinding(apActor, FleePoint, cell, apActor->GetWorldSpace());
            return;
        }
        Animation* panim = apActor->GetAnimation();
        if (panim && !panim->SpecialIdleDonePlaying())
            FreeUpSpecialIdle(apActor);
        SetActorsAnimation(apActor, 0x201);
        MoveActorTowardsGoal(apActor, FleePoint, cell, apActor->GetWorldSpace(), fradius);
        return;
    }
    if (!this->bCompleteMovement)
    {
        EndMoveMessage(apActor);
        Animation* panim = apActor->GetAnimation();
        if (panim && panim->SpecialIdleDonePlaying())
            SetupSpecialIdle(apActor);
        return;
    }
    if (pTarget && pTarget->IsActor() && !((Actor*)pTarget)->IsInCombat(1))
        AddToProcedureIndexRunning(apActor, 3);
}

// Picks the furniture or object to use, preferring an owned one.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062D750 XB1.2.1 0x823C7360 PC1.2 0x0062D4D0 PC1.1 0x0061E700 PC1.0 0x0061E990 XB1.0 ?.
void HighProcess::ProcessSleep(Actor* apActor)
{
    GetPackageThatIsRunning();
    if (!pCurrentFurniture)
        cCurrentFurnitureIndex = 0x7F;
    if (pTorch)
        apActor->UnEquipObject(pTorch->GetContainerObject(), 1, 0, 0, 0, 0);
    if (apActor->IsNpc() && !GetSitSleepState() && !this->pCurrentFurniture && RefListChairBed.IsEmpty())
        MiddleHighProcess::FindBedChairs(apActor, 0);
    if (GetSitSleepState() != SIT_SLEEP_IS_SLEEPING && apActor->IsNpc())
    {
        if (!pCurrentFurniture)
        {
            BSSimpleList<TESObjectREFR*>* plist = &RefListChairBed;
            if (this->RefListChairBed.ItemsInList())
            {
                this->pCurrentFurniture = (TESObjectREFR*)plist->m_item;
                while (this->pCurrentFurniture && !((TESObjectREFR*)this->pCurrentFurniture)->HasFreeMarker())
                {
                    plist->Remove((TESObjectREFR*)this->pCurrentFurniture);
                    this->pCurrentFurniture = (TESObjectREFR*)plist->m_item;
                }
                if (this->pCurrentFurniture && !((TESObjectREFR*)this->pCurrentFurniture)->GetOwner())
                {
                    SInt32 count = plist->CountItems();
                    SInt32 index = Random() % count;
                    if (index >= count)
                        index = count;
                    BSSimpleList<TESObjectREFR*>* node = plist;
                    if (index > 0)
                    {
                        do
                            node = node->m_pkNext;
                        while (--index);
                    }
                    this->pCurrentFurniture = (TESObjectREFR*)node->m_item;
                }
            }
        }
        if (this->pCurrentFurniture)
        {
            if (!pTarget)
                SetTarget((TESObjectREFR*)this->pCurrentFurniture);
            ProcessActivate(apActor, false);
        }
    }
    if (GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
    {
        SetCurrentActionComplete(1);
        this->RefListChairBed.RemoveAll();
    }
    else if (!this->pCurrentFurniture && this->RefListChairBed.IsEmpty() && apActor->IsNpc())
    {
        EndMoveMessage(apActor);
        fEvaluateAquireTimer = 20.0f;
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    if (DidPathingFail())
    {
        this->pCurrentFurniture = 0;
        (&FurnitureMarker)->SetHeading(0.0f);
        FurnitureMarker.cNumber = 0;
        FurnitureMarker.SetPosition(NiPoint3::ZERO);
        EndMoveMessage(apActor);
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    SetupSpecialIdle(apActor);
    if (apActor->GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
    {
        BSFaceGenAnimationData* panimData = apActor->GetFaceAnimationData();
        if (panimData && !panimData->GetDead())
            panimData->SetDead(1, 0);
    }
}

// Heading tolerance in degrees.
// GLOBAL PC1.2.1 0x00B36C18 XB1.2.1 ? PC1.2 0x00B36C18 PC1.1 0x00AF5DE0 PC1.0 0x00ADCF80 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iActorKeepTurnDegree;

// Updates a package that acts on the target.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00639C10 XB1.2.1 0x823D12D0 PC1.2 0x00639AD0 PC1.1 0x00623C70 PC1.0 0x00623EA0 XB1.0 ?.
void HighProcess::ProcessAmbushWait(Actor* apActor)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    bool b;
    if (pTarget && !(b = pTarget->GetDisabled(), b))
    {
        b = pTarget->GetDelete();
        if (b)
        {
            pPack->SetNeverRun(pTarget, 1);
            AddToProcedureIndexRunning(apActor, 2);
            return;
        }
        if (pTarget->IsDead(1) && !pAquireObject)
        {
            pPack->SetNeverRun(pTarget, 1);
            apActor->InitiateDeadReaction((Actor*)pTarget);
            return;
        }
    }
    else if (fEvaluateAquireTimer <= 0.0f)
    {
        SetTargetForPackage(apActor);
        if (!pTarget)
            this->fEvaluateAquireTimer = 10.0f;
    }
    else
        this->fEvaluateAquireTimer -= appTimer.GetSeconds();
    if (!pTarget)
    {
        AddToProcedureIndexRunning(apActor, 2);
        return;
    }
    SInt32 idistance = (SInt32)apActor->GetDistanceFromPoint(pPack->GetLocationCoord(apActor));
    if (idistance > 200.0f)
    {
        AddToProcedureIndexRunning(apActor, -1);
        return;
    }
    bool batRef = false;
    TESObjectREFR* pRef = 0;
    float fdistanceref = apActor->GetDistanceFromReference(pTarget, 0);
    SInt32 targetToLocation = (SInt32)pTarget->GetDistanceFromPoint(pPack->GetLocationCoord(apActor));
    if ((UInt32)targetToLocation <= pPack->GetLocationRadius() && fdistanceref != 3.402823466e+38F)
        batRef = true;
    if (pPack->GetPackageLocation())
        pRef = pPack->GetPackageLocation()->GetLocReference();
    if (!batRef)
    {
        if (pRef && pRef->GetObjectReference() == pXMarkerHeading)
        {
            float ftargetangle = pRef->GetData()->Angle.z;
            if (ftargetangle < 0.0f)
                ftargetangle = fmod(ftargetangle, 6.2831855f) + 6.2831854820251465f;
            else if (ftargetangle >= 6.2831854820251465f)
                ftargetangle = fmod(ftargetangle, 6.2831855f);
            float fignore = 0.0f;
            float fangledif = (float)fabs(PathHigh::GetActorAngleDelta(apActor, ftargetangle, fignore));
            float fdiff = fangledif;
            if (fdiff > (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369f))
                PathHigh::RotateActor(apActor, ftargetangle, 1);
            else
                apActor->ClearMoveMode(0x30);
        }
    }
    else if (pTarget != pPlayer || !pPlayer->btransporting)
    {
        if (!bCompleteMovement)
            EndMoveMessage(apActor);
        AddToProcedureIndexRunning(apActor, 1);
    }
}

// Heading tolerance in degrees.
// GLOBAL PC1.2.1 0x00B36C10 XB1.2.1 ? PC1.2 0x00B36C10 PC1.1 0x00AF5BA4 PC1.0 0x00ADCD88 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iActorTurnDegree;

// Runs the alarm package of a guard confronting the player.
extern SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer;
// Rates the owned objects the actor has noticed.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00635900 XB1.2.1 0x823C7840 PC1.2 0x006357C0 PC1.1 0x0062B010 PC1.0 0x0062B240 XB1.0 ?.
void HighProcess::EvaluateOrderAquireList(Actor* apActor)
{
    BSSimpleList<ObjectstoAquire*>* list = (BSSimpleList<ObjectstoAquire*>*)&TempObjectList;
    BSSimpleList<ObjectstoAquire*>* pRefItem = (BSSimpleList<ObjectstoAquire*>*)&TempObjectList;
    while (pRefItem)
    {
        ObjectstoAquire* pObject = pRefItem->m_item;
        if (!pObject)
            break;
        TESObjectREFR* pRef = pObject->pRef;
        TESBoundObject* pObj = pObject->pObject;
        bool keep = true;
        bool badd = true;
        if ((pRef->GetOwner() && !pRef->IsAnOwner(apActor, true)) || pRef->IsActor())
        {
            SInt32 ikillvalue = -1;
            Actor* pbuyactor = 0;
            if (pRef->IsNPC() && !pRef->IsDead(false))
                pbuyactor = (Actor*)pRef;
            else
            {
                TESForm* pownerform = pRef->GetOwner();
                if (pownerform && pownerform->GetFormType() == NPC__ID)
                    pbuyactor = g_processManager.GetActorRefInHigh((TESNPC*)pownerform);
            }
            bool bEvaluateTheft = true;
            if (!pbuyactor || pbuyactor->IsDead(false))
            {
                if (pRef->IsNPC())
                {
                    pObject->eType = AQUIRE_TYPE_NOOWNED_GROUND;
                    bEvaluateTheft = false;
                }
            }
            else if (pbuyactor->GetActorBase(false)->SellBuysItem(pObj)
                && apActor->GetGoldAmount() >= TESValueForm::GetFormValue(pObject->pObject))
            {
                if (!apActor->IsInCombat(true))
                {
                    pObject->eType = AQUIRE_TYPE_BUY_NPC;
                    pObject->iWantValue = (SInt32)apActor->GetDistanceFromReference(pRef);
                    bEvaluateTheft = false;
                }
                else
                    keep = false;
            }
            if (bEvaluateTheft)
            {
                SInt32 istealvalue = 0;
                if (!pRef->IsActor())
                    istealvalue = AiFormulas::WantstoStealFromGround((SInt32)apActor->GetLuckModifiedSkillValue(ActorValue::SNEAK), apActor->GetActorValue(ActorValue::RESPONSIBILITY));
                else if (!pRef->IsDead(false) && pRef->IsNPC())
                {
                    istealvalue = AiFormulas::WantstoPickPocket((SInt32)apActor->GetLuckModifiedSkillValue(ActorValue::SNEAK), apActor->GetActorValue(ActorValue::RESPONSIBILITY));
                    SInt32 icombatlevel = AiFormulas::WantsEngageCombat(apActor->GetDisposition((Actor*)pRef), 0, apActor->GetActorValue(ActorValue::AGGRESSION),
                                                                 apActor->GetDistanceFromReference(pRef), 0, 0, 0, 100);
                    apActor->GetActorValue(ActorValue::RESPONSIBILITY);
                    if (((Actor*)pRef)->GetActorBase(false)->IsInEvilFactionsOnly())
                        icombatlevel = 100;
                    ikillvalue = AiFormulas::WantstoKillForItem(icombatlevel, apActor->GetActorValue(ActorValue::RESPONSIBILITY));
                }
                if (istealvalue > 0 || ikillvalue > 0)
                {
                    if (!pRef->IsActor())
                    {
                        if (pObject->eType == 1)
                        {
                            pObject->eType = AQUIRE_TYPE_PICKPOCKET;
                            PACKAGE_OBJECT_TYPE eAcquiredItem = POTYPE_NONE;
                            if (!apActor->HasObjects((TESBoundObject*)pLockpick, (PACKAGE_OBJECT_TYPE)POTYPE_NONE, 1, 0, eAcquiredItem) && !apActor->HasObjects((TESBoundObject*)pSkeletonKey, POTYPE_NONE, 1, 0, eAcquiredItem) && pRef->GetLock())
                                keep = false;
                        }
                        else
                            pObject->eType = AQUIRE_TYPE_STEALGROUND;
                    }
                    else
                    {
                        if (ikillvalue > istealvalue)
                        {
                            if (!apActor->IsInCombat(true))
                                pObject->eType = AQUIRE_TYPE_KILL;
                            else
                                keep = false;
                        }
                        else
                        {
                            if (!apActor->IsInCombat(true))
                                pObject->eType = AQUIRE_TYPE_PICKPOCKET;
                            else
                                keep = false;
                        }
                    }
                    pObject->istealvalue = istealvalue;
                    pObject->ikillvalue = ikillvalue;
                    badd = keep;
                }
                else
                {
                    if (apActor->IsCreature() || !pRef->IsActor() || pRef->IsNPC() || pRef->GetOwner() == apActor->GetObjectReference())
                        badd = false;
                    else
                        pObject->eType = AQUIRE_TYPE_KILL;
                }
            }
        }
        else
            pObject->iWantValue = (SInt32)apActor->GetDistanceFromReference(pRef);
        if (badd)
        {
            pObject->pRef->SetTargeted(true);
            ((BSSimpleList<ObjectstoAquire*>*)&ObjectList)->AddTail(pObject);
        }
        else
            delete pObject;
        pRefItem = pRefItem->m_pkNext;
    }
    SortObjectListByType();
    SortObjectListByDistance();
    list->RemoveAll();
}

// Random point around a position.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062E790 XB1.2.1 0x823C95D0 PC1.2 0x0062E5F0 PC1.1 0x00618DD0 PC1.0 0x00618F00 XB1.0 ?.
NiPoint3 HighProcess::ComputeRandomPoint(NiPoint3 aStartPoint, float afMaxRadius, float afMinRadius)
{
    float fRandx = Random() - 16383.5f;
    float fRandy = Random() - 16383.5f;
    NiPoint3 result;
    result.x = fRandx;
    result.y = fRandy;
    result.z = 0.0f;
    result.Unitize();
    float fnumber = Random() / 32767.0f;
    float fRandomRadius = (afMaxRadius + afMinRadius) * fnumber;
    if (fRandomRadius < afMinRadius)
        fRandomRadius = afMinRadius;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: no named offset
    result = aStartPoint + fRandomRadius * result;
    return result;
#else
    NiPoint3 kOffset;
    kOffset = fRandomRadius * result;
    result = aStartPoint + kOffset;
    return result;
#endif
}

// Updates the actor's dialogue package.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062F4E0 XB1.2.1 0x823CE1C0 PC1.2 0x0062F340 PC1.1 0x00619350 PC1.0 0x00619480 XB1.0 ?.
void HighProcess::ProcessDialogue(Actor* apActor)
{
    DialoguePackage* pdpack = (DialoguePackage*)GetPackageThatIsRunning();
    Actor* ptargetcon = pdpack->GetTargetOfConversation();
    Actor* pconact = pdpack->GetActorStartedConversation();
    if (!ptargetcon || !pconact)
    {
        apActor->GetCurrentAIProcess()->pCurrentPackage = 0;
        apActor->GetCurrentAIProcess()->iCurrentProcedureIndex = 0;
        return;
    }
    if (!ptargetcon->GetSitSleepState() && ptargetcon != apActor)
    {
        NiPoint3* pos = (NiPoint3*)&ptargetcon->GetLocationOnReference();
        NiPoint3* otherPos = (NiPoint3*)&pconact->GetLocationOnReference();
        float dy = otherPos->y - pos->y;
        float dz = otherPos->z - pos->z;
        NiPoint3 movedir(otherPos->x - pos->x, dy, dz);
        float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
        float fignore = 0.0f;
        float fangledif = PathHigh::GetActorAngleDelta(pconact, ftargetangle, fignore);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float limit = (float)(iActorTurnDegree.uValue.i * 0.01745329238474369f);
#else
        float limit = (float)(iActorTurnDegree.uValue.i * 0.01745329238474369);
#endif
        if (pconact->IsTurning())
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            limit = (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369f);
#else
            limit = (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369);
#endif
        fangledif = (float)fabs(fangledif);
        if (fangledif > limit)
            PathHigh::RotateActor(ptargetcon, ftargetangle, 1);
        else
            ptargetcon->ClearMoveMode(0x30);
    }
    if (!pconact->GetSitSleepState() && pconact != ptargetcon)
    {
        NiPoint3* pos = (NiPoint3*)&pconact->GetLocationOnReference();
        NiPoint3* otherPos = (NiPoint3*)&ptargetcon->GetLocationOnReference();
        float dy = otherPos->y - pos->y;
        float dz = otherPos->z - pos->z;
        NiPoint3 movedir(otherPos->x - pos->x, dy, dz);
        float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
        float fignore = 0.0f;
        float fangledif = PathHigh::GetActorAngleDelta(ptargetcon, ftargetangle, fignore);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float limit = (float)(iActorTurnDegree.uValue.i * 0.01745329238474369f);
#else
        float limit = (float)(iActorTurnDegree.uValue.i * 0.01745329238474369);
#endif
        if (ptargetcon->IsTurning())
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            limit = (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369f);
#else
            limit = (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369);
#endif
        fangledif = (float)fabs(fangledif);
        if (fangledif > limit)
            PathHigh::RotateActor(pconact, ftargetangle, 1);
        else
            pconact->ClearMoveMode(0x30);
    }
    if (pdpack->flistentimer > 0.0f)
    {
        pdpack->flistentimer -= appTimer.GetSeconds();
        return;
    }
    if (GetCurrentActionComplete() && !(pdpack->phandle && ((TESGameSoundHandle*)pdpack->phandle)->IsPlaying()))
    {
        bool bother = false;
        TESPackage* starterPackage = pconact->GetCurrentPackage();
        if (ptargetcon->GetCurrentPackage() == starterPackage)
            bother = true;
        apActor->EndDialogue();
        ptargetcon->ClearMoveMode(0x30);
        if (bother)
        {
            Actor* ptem = ptargetcon;
            if (pconact != apActor)
                ptem = pconact;
            if (ptem->GetCurrentAIProcess() && !ptem->GetCurrentAIProcess()->GetProcessLevel())
            {
                HighProcess* ppro = (HighProcess*)ptem->GetCurrentAIProcess();
                if (ppro)
                    ppro->fPackageEvalTimer = 0.0f;
            }
        }
        this->fPackageEvalTimer = 0.0f;
        return;
    }
    if (pdpack->phandle && ((TESGameSoundHandle*)pdpack->phandle)->IsPlaying())
        return;
    pdpack->Speak(1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00630100 XB1.2.1 0x823D3F40 PC1.2 0x00630020 PC1.1 0x00623F30 PC1.0 0x00624160 XB1.0 ?.
void HighProcess::ProcessTakeBackItem(Actor* apActor)
{
    TESPackage* ppack = GetPackageThatIsRunning();
    if (GetSitSleepState())
        apActor->InitiateGetUpPackage();
    AlarmPackage* pPack = 0;
    if (ppack && ppack->GetPackType() == 0xF)
        pPack = (AlarmPackage*)ppack;
    SetTarget(pPlayer);
    if (!pPack->IsActorAtLocation(apActor, false, -1.0f))
    {
        if (apActor->GetDistanceFromReference(pPlayer, false) > 1000.0f)
            ProcessTravel(apActor, 0, 0, 0x201);
        else
            ProcessTravel(apActor, 0, 0, 0x101);
        return;
    }
    if (!GetCurrentActionComplete())
    {
        SetCurrentActionComplete(1);
        NiPoint3* pos = (NiPoint3*)&apActor->GetLocationOnReference();
        NiPoint3* playerPos = (NiPoint3*)&pPlayer->GetLocationOnReference();
        float dy = playerPos->y - pos->y;
        float dz = playerPos->z - pos->z;
        NiPoint3 movedir(playerPos->x - pos->x, dy, dz);
        float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
        float fignore = 0.0f;
        float fangledif = PathHigh::GetActorAngleDelta(apActor, ftargetangle, fignore);
        float limit = (float)(iActorTurnDegree.uValue.i * 0.01745329238474369f);
        if (apActor->IsTurning())
            limit = (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369f);
        fangledif = (float)fabs(fangledif);
        if (fangledif > limit)
            PathHigh::RotateActor(apActor, ftargetangle, 1);
        else
            apActor->ClearMoveMode(0x30);
        TESTopic* pTopic = TESTopic::GetTopic(DT_COMBAT, 3);
        apActor->SetDialogueItemTarget(pPlayer);
        apActor->GetCurrentAIProcess()->ProcessGreet(apActor, pTopic, 0, 0, 1);
        bactivateAnim = 1;
        FreeUpSpecialIdle(apActor);
        FindSpecialIdletoPlay(apActor, pPlayer->GetObjectReference(), pPlayer);
        SetActionHeadTrackTarget(pTarget);
        for (BSSimpleList<Crime*>* plist = pPack->GetCrimeList(); plist && plist->GetItem(); plist = plist->m_pkNext)
        {
            Crime* pcrime = plist->GetItem();
            if (!pcrime->GetCrimeType())
            {
                TESObjectREFR* pcont = apActor;
                if (apActor->GetExtra()->GetMerchantContainer())
                    pcont = apActor->GetExtra()->GetMerchantContainer();
                TESForm* pOwner = pcrime->GetOwnershipCrime();
                ExtraDataList* pList = pPlayer->GetExtra();
                pList->GetContainerChanges()->RemoveStolenItems(pPlayer, pcont, pOwner);
            }
        }
        return;
    }
    if (apActor->GetAnimation()->SpecialIdleDonePlaying())
    {
        TESPackage* pbasepack = apActor->GetExtra()->GetPackageExtra();
        if (pbasepack && pbasepack->GetPackType() == 4)
        {
            pTarget = pPlayer;
            ProcessFollow(apActor, 0, -1, 0);
            return;
        }
        AddToProcedureIndexRunning(apActor, 1);
    }
}

// Moves the actor towards the package target; ends the package once there.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00630D40 XB1.2.1 0x823D5138 PC1.2 0x00630C60 PC1.1 0x00619640 PC1.0 0x00619830 XB1.0 ?.
bool HighProcess::ProcessFollowOneHour(Actor* apActor, float afTimeDelta, bool abInterateIndex)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pPack)
        return false;
    if (pPack->GetWaiting())
    {
        if (pPlayer->IsPlayerFollower(apActor) || pPlayer->GetNumberOfFollowers() >= iNumberActorsAllowedToFollowPlayer.uValue.i)
            return false;
        pPack->SetWaiting(false);
    }
    if (!pTarget)
        SetTargetForPackage(apActor);
    if (!pTarget)
    {
        if (abInterateIndex)
            AddToProcedureIndexRunning(apActor, 1);
        return false;
    }
    if (pTarget->GetDelete() || pTarget->GetDisabled())
    {
        if (pTarget->GetDelete())
            pPack->SetNeverRun(pTarget, true);
        if (abInterateIndex)
            AddToProcedureIndexRunning(apActor, 1);
        return false;
    }
    if (pTarget->IsDead(true))
    {
        pPack->SetNeverRun(pTarget, true);
        apActor->InitiateDeadReaction((Actor*)pTarget);
        return false;
    }
    if (!pTarget || (pPack->GetPackageLocation() && pPack->GetPackageLocation()->GetLocType() < PLT_CURRLOC
        && pPack->IsActorAtLocation(apActor, false, -1.0f)))
    {
        if (abInterateIndex)
            AddToProcedureIndexRunning(apActor, 1);
        if (pPack->GetIsCreated())
        {
            delete pPack;
            pCurrentPackage = 0;
            apActor->RemoveChange(CHANGE_ACTOR_NONSAVED_PACKAGE | CHANGE_ACTOR_INTERRUPT_PACKAGE);
            CheckforNewPackage(apActor, false);
            if (!apActor->GetHorse() || this->pCurrentPackage->GetHorseFlag())
                return false;
            if (!apActor->GetHorse()->IsMountPointClear())
            {
                fTalkTimer = 0.0f;
                apActor->GetHorse()->InitiateClearMountPositionPackage();
            }
            apActor->InitiateDisMountHorsePackage();
            return false;
        }
    }
    if (pPack->GetIsCreated() && pCurrentPackage && pCurrentPackage->GetPCContinue() && pCurrentPackage->GetServicesEnabled()
        && apActor->GetParentCell() && apActor->GetParentCell()->IsActorCellOwner(apActor)
        && apActor->LineOfSight(0, pTarget, 1, 0, 0))
    {
        EndMoveMessage(apActor);
        return false;
    }
    SInt32 distance = (SInt32)pPack->GetRadiusofPackage(apActor, 2);
    if (!pTarget)
        return false;
    float fRadius = (float)distance;
    if (apActor->GetDistanceFromReference(pTarget, false) > fRadius && pTarget != pPlayer)
    {
        MoveActorTowardsGoalTimeDelta(apActor, pTarget->GetLocationOnReference(), pTarget->GetParentCell(), pTarget->GetWorldSpace(), afTimeDelta, fRadius);
    }
    return false;
}

// Combat position near the target.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628790 XB1.2.1 0x823E25A8 PC1.2 0x00628520 PC1.1 0x0061A680 PC1.0 0x0061A870 XB1.0 ?.
NiPoint3 ComputeMoveAwayPosition(Actor* apActor, float afradius, Actor* apTarget, bool abopposite)
{
    NiPoint3 result = NiPoint3::ZERO;
    if (!apTarget || !apActor)
        return result;
    NiPoint3 loc = apTarget->GetLocationOnReference();
    NiPoint3 actloc = apActor->GetLocationOnReference();
    float fdistance = afradius + 0.0;
    if (abopposite)
        result = loc - actloc;
    else
        result = actloc - loc;
    result.Unitize();
    result = actloc + result * fdistance;
    TESObjectCELL* pCell = apActor->GetParentCell();
    if (pCell && pCell->GetInterior())
        result = apActor->GetaPointOnThePathGrid(result, pCell, 0, 0, 0);
    return result;
}

// Moves the actor towards its combat target.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00633590 XB1.2.1 0x823E2788 PC1.2 0x00633450 PC1.1 0x0061A840 PC1.0 0x0061AA30 XB1.0 ?.
bool HighProcess::ProcessStandOff(Actor* apActor, float afradius, SInt32 emovemode)
{
    bool bsuccess = false;
    if (apActor && apActor->GetCombatController() && apActor->GetCombatTarget())
    {
        CombatController* pCombatPack = apActor->GetCombatController();
        if (apActor->GetDistanceFromReference(pCombatPack->GetTarget(), false) >= afradius)
            return true;
            NiPoint3 ppoint = pCombatPack->GetMoveAwayPosition();
            if (ppoint == NiPoint3::ZERO || DidPathingFail())
            {
                ppoint = ComputeMoveAwayPosition(apActor, afradius, pCombatPack->GetTarget(), DidPathingFail());
                pCombatPack->SetMoveAwayPosition(ppoint);
            }
            if (apActor->GetDistanceFromPoint(ppoint) <= 30.0f)
            {
                if (!bCompleteMovement)
                    EndMoveMessage(apActor);
                bsuccess = true;
                pCombatPack->SetMoveAwayPosition(NiPoint3::ZERO);
            }
            else
            {
                TESObjectCELL* pcell = apActor->GetParentCell();
                TESWorldSpace* pworld = apActor->GetWorldSpace();
                if (this->bCompleteMovement && !SetupPathFinding(apActor, ppoint, pcell, pworld))
                    return false;
                SetActorsAnimation(apActor, emovemode);
                MoveActorTowardsGoal(apActor, ppoint, pcell, pworld, -1.0f);
            }
    }
    return bsuccess;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00633910 XB1.2.1 0x823E2D08 PC1.2 0x006337D0 PC1.1 0x0061AA30 PC1.0 0x0061AC20 XB1.0 ?.
void HighProcess::ProcessClearMountPosition(Actor* apActor)
{
    NiPoint3 dir;
    if (fTalkTimer > 12.0f)
    {
        EndMoveMessage(apActor);
        apActor->InitiateDoNothingPackage();
        NiPoint3 point = apActor->GetaPointOnThePathGrid(apActor->GetLocationOnReference(), apActor->GetParentCell(), 1, 0, 0);
        apActor->SetPosition(point);
        return;
    }
    if (bCompleteMovement)
    {
        if (apActor->IsMountPointClear())
        {
            EndMoveMessage(apActor);
            apActor->InitiateDoNothingPackage();
            return;
        }
        NiPoint3 pointB;
        if (DidPathingFail())
        {
            NiPoint3 actloc = apActor->GetLocationOnReference();
            NiPoint3 offset;
            offset = dir * 1000.0f;
            NiPoint3 loc;
            loc.x = offset.x + actloc.x;
            loc.y = offset.y + actloc.y;
            loc.z = offset.z + actloc.z;
            pointB = loc;
        }
        else
        {
            pointB = HighProcess::ComputeRandomPoint(apActor->GetLocationOnReference(), 1000.0f, 1000.0f);
            pointB = apActor->GetaPointOnThePathGrid(pointB, apActor->GetParentCell(), 0, 1, 0);
            if (pointB == apActor->GetLocationOnReference())
                pointB = apActor->GetRandomPointOnThePathGrid(pointB);
        }
        pHorsePoint = pointB;
        if (SetupPathFinding(apActor, pointB, apActor->GetParentCell(), apActor->GetWorldSpace()))
        {
            SetActorsAnimation(apActor, 0x101);
            MoveActorTowardsGoal(apActor, pPathSystem->GetCurrentLowTargetCoord(), pPathSystem->GetCurrentLowTargetCell(), pPathSystem->GetCurrentLowTargetWorld(), 30.0f);
            this->fTalkTimer += appTimer.GetSeconds();
        }
    }
    else
    {
        if (apActor->IsMountPointClear())
        {
            EndMoveMessage(apActor);
            apActor->InitiateDoNothingPackage();
            return;
        }
        SetActorsAnimation(apActor, 0x101);
        MoveActorTowardsGoal(apActor, pPathSystem->GetCurrentLowTargetCoord(), pPathSystem->GetCurrentLowTargetCell(), pPathSystem->GetCurrentLowTargetWorld(), 30.0f);
        this->fTalkTimer += appTimer.GetSeconds();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00633F10 XB1.2.1 0x823E3A78 PC1.2 0x00633DD0 PC1.1 0x0062A540 PC1.0 0x0062A770 XB1.0 ?.
void HighProcess::UpdateFollowers(Actor* apActor, float afDelta)
{
    ExtraDataList* extraList = apActor->GetExtra();
    if (!extraList)
        return;
    ExtraFollower* pfollow = extraList->GetFollowerExtra();
    if (!pfollow)
        return;
    BSSimpleList<Actor*>* ptemp = new BSSimpleList<Actor*>;
    BSSimpleList<Actor*>* pTempList = new BSSimpleList<Actor*>;
    BSSimpleList<Actor*>* plist = pfollow->pActorlist;
    BSSimpleList<Actor*>* pHead = pTempList;
    ReferenceProcessList* pHighList = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH);
    BSSimpleList<MobileObject*>* pmoblist = pHighList->GetHead();
    float fnumber = 0.0f;
    for (; plist && plist->m_item; plist = plist->m_pkNext)
        pTempList->AddTail(plist->m_item);
    if (pTempList)
    {
        for (; pHead && pHead->m_item; pHead = pHead->m_pkNext)
        {
            Actor* ptarget = pHead->m_item;
            UInt32 ihighActorCount = pmoblist->CountItems();
            if (ptarget == (Actor*)pPlayer)
                continue;
            bool bremove = false;
            TESPackage* pactpack = apActor->GetPackageSetAsPcurrent();
            TESPackage* pactEdit = extraList->GetPackageExtra();
            if ((!pactpack || pactpack->IsInterruptPackage()) && pactEdit)
                pactpack = pactEdit;
            if (pactpack && pactpack->GetPackType() == 2)
                bremove = true;
            TESPackage* ptargpack = ptarget->GetPackageSetAsPcurrent();
            TESPackage* pEditorpack = ptarget->GetExtra()->GetPackageExtra();
            if (ptargpack && ptargpack->IsInterruptPackage() && pEditorpack)
                ptargpack = pEditorpack;
            if (!bremove && (!ptargpack || (ptargpack->GetPackType() != 1 && ptargpack->GetPackType() != 7)))
            {
                ptemp->AddHead(ptarget);
                continue;
            }
            PROCESS_TYPE etype = ptarget->GetCurrentProccesType();
            if (etype)
            {
                float time = afDelta;
                if (time <= 0.0f)
                    time = 3600.0f;
                if (etype == 3)
                {
                    BaseProcess* process = ptarget->GetCurrentAIProcess();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    process->SetLastTimeProcessed((float)(appCalendar.GetHour() - 1.0f));
#else
                    process->SetLastTimeProcessed((float)(appCalendar.GetHour() - 1.0));
#endif
                }
                ptarget->Process(time);
            }
            else
            {
                ptarget->Process(0.0f);
                if (ptarget->IsActor() && !ptarget->GetCurrentProccesType())
                {
                    if (ptarget->GetDetectionTimer() < 0.0f && !ptarget->IsUnConscious() && !ptarget->IsDead(false)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        && ptarget->GetDistanceFromReference(pPlayer, false) < 3600.0f)
#else
                        && ptarget->GetDistanceFromReference(pPlayer, false) < 3600.0)
#endif
                    {
                        ptarget->EvaluateDetection(fnumber);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        fnumber += (float)ihighActorCount * 0.25f * appTimer.GetSeconds();
#else
                        fnumber += (float)ihighActorCount * 0.25 * appTimer.GetSeconds();
#endif
                    }
                    else
                        ptarget->ReduceDetectionTimer();
                }
            }
        }
    }
    for (plist = ptemp; plist && plist->m_item; plist = plist->m_pkNext)
        extraList->RemoveFollower(plist->m_item);
    ptemp->RemoveAll();
    delete ptemp;
    pTempList->RemoveAll();
    delete pTempList;
    if (pfollow->pActorlist->IsEmpty())
        extraList->RemoveFollowerExtra();
}

// GLOBAL PC1.2.1 0x00B37EE8 XB1.2.1 ? PC1.2 0x00B37EE8 PC1.1 0x00AF75E4 PC1.0 0x00ADE6C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicProjectileBaseSpeed;

// Aims at the package target and casts the package spell.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0062B070 XB1.2.1 0x823C2D08 PC1.2 0x0062ADF0 PC1.1 0x00617610 PC1.0 0x00617740 XB1.0 ?.
void HighProcess::ProcessAim(Actor* apActor)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    TESObjectREFR* pHeadRef = GetGenericLocation();
    if (!pHeadRef)
    {
        if (!pPack->GetPackageLocation())
            return;
        pHeadRef = pPack->GetPackageLocation()->GetLocReference();
        if (!pHeadRef)
            return;
    }
    if (pHeadRef->GetObjectReference() == pXMarkerHeading)
        pHeadRef = pHeadRef->GetExtra()->GetXTarget();
    if (!pHeadRef)
        return;
    MagicItem* prangedMagic = (MagicItem*)GetCurrentSpell();
    EffectSetting* ptargetEffect;
    float afSpeed = ((prangedMagic && (ptargetEffect = prangedMagic->GetAVEffect((MagicSystem::Range)2)) != 0) ? ptargetEffect->GetProjectileSpeed() : 1.0f) * fMagicProjectileBaseSpeed.uValue.f;
    NiPoint3 projLocation = pHeadRef->GetLocationOnReference();
    NiPoint3 shooterLocation = apActor->GetLocationOnReference();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    shooterLocation.z = apActor->GetHeight() * 0.75f + shooterLocation.z;
#else
    shooterLocation.z = apActor->GetHeight() * 0.75 + shooterLocation.z;
#endif
    NiPoint3 movedir = projLocation - shooterLocation;
    float fprojectedHDistance = NiPoint3(movedir.x, movedir.y, 0.0f).Length();
    float fangleX = CombatController::FindAngleOfProjectile(fprojectedHDistance, movedir.z, afSpeed, 0.0f);
    CombatController::ComputeProjectileTime(fprojectedHDistance, fangleX, afSpeed);
    ((float*)&pHeadRef->GetLocationOnReference());
    float fangledif = -fangleX - apActor->GetAngleX();
    if (fangledif != 0.0f)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (fangledif <= -3.1415927410125732f)
            fangledif = 6.2831854820251465f - fangledif;
        else if (fangledif > 3.1415927410125732f)
            fangledif = fangledif + 6.2831854820251465f;
#else
        if (fangledif <= -3.1415927410125732)
            fangledif = 6.2831854820251465 - fangledif;
        else if (fangledif > 3.1415927410125732)
            fangledif = fangledif + 6.2831854820251465;
#endif
    }
    fangledif = apActor->GetAngleX() + fangledif;
    apActor->SetLooking(fangledif);
    if (apActor->GetCurrentAIProcess()->GetSitSleepState())
        return;
    float ftargetangle;
    float fdiff;
    {
        float fignore;
        ftargetangle = PathHigh::GetZAngleFromVector(pHeadRef->GetLocationOnReference() - apActor->GetLocationOnReference());
        fignore = 0.0f;
        fdiff = (float)fabs(PathHigh::GetActorAngleDelta(apActor, ftargetangle, fignore));
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (fdiff > (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369f))
#else
    if (fdiff > (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369))
#endif
    {
        PathHigh::RotateActor(apActor, ftargetangle, 1);
        return;
    }
    apActor->ClearMoveMode(0x30);
    AddToProcedureIndexRunning(apActor, 1);
    if (pHeadRef->IsActor() && pHeadRef != apActor)
        ((Actor*)pHeadRef)->InitiateDoNothingPackage();
    apActor->SetHeading(ftargetangle);
    MagicItem* pSpell = dynamic_cast<MagicItem*>(pPack->GetPackageTarget()->GetTargObject());
    MagicCaster* pCaster = apActor->GetMagicCaster();
    MagicTarget* pMagicTarget = pHeadRef->GetMagicTarget();
    pCaster->CastSpell(pSpell, pMagicTarget, 0);
    apActor->RestoreMagicka(500.0f, false);
}

// Steal distance.
// GLOBAL PC1.2.1 0x00B36B28 XB1.2.1 0x82A71AF4 PC1.2 0x00B36B28 PC1.1 0x00AF5A7C PC1.0 0x00ADD0B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDistanceRadiusMinLocation;

#ifdef VIBLIVION
// The buy entry's extra list, if it still belongs to the seller: the stack it came from can be sold, eaten or merged
// while the buyer walks over, and a freed list crashed the script action flag.
static ExtraDataList* Tes4LiveBuyExtra(ObjectstoAquire* apEntry)
{
    ExtraDataList* pExtra = apEntry->pExtra;
    TESObjectREFR* pRef = apEntry->pRef;
    if (!pExtra || !pRef)
        return 0;
    if (pExtra == pRef->GetExtra())
        return pExtra;
    InventoryChanges* pInventory = pRef->GetExtra()->GetContainerChanges();
    ItemChange* pItem = pInventory ? pInventory->GetObjectInList(apEntry->pObject, true, 0) : 0;
    for (BSSimpleList<ExtraDataList*>* p = pItem ? pItem->pExtraObjectList : 0; p; p = p->m_pkNext)
        if (p->m_item == pExtra)
            return pExtra;
    fprintf(stderr, "AI: buy target's extra list is gone (%08x), action flag skipped\n", pRef->GetFormID());
    return 0;
}
#endif

// Steal procedure.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062EC10 XB1.2.1 0x823CA058 PC1.2 0x0062EA70 PC1.1 0x00618F30 PC1.0 0x00619060 XB1.0 ?.
void HighProcess::ProcessBuyObject(Actor* apActor)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pTarget)
        SetTargetForPackage(apActor);
    if (!pTarget || pTarget->GetDelete() || pTarget->GetDisabled())
    {
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    if (!pAquireObject)
        return;
    float fvalue = (float)(TESValueForm::GetFormValue((TESForm*)pAquireObject->pObject) * (SInt32)pAquireObject->iamount);
    ObjectstoAquire* take = pAquireObject;
    if (!pTarget && (TESForm*)((ObjectstoAquire*)pAquireObject)->pObject == take->pRef->GetObjectReference())
    {
        SetTarget(((ObjectstoAquire*)pAquireObject)->pRef);
        return;
    }
    bool batRef = false;
    DoorTeleportData* pTel = pTarget->GetTeleport();
    if (pTel)
    {
        NiPoint3 dist = (pTarget->GetLinkedDoorTeleportPosition() - apActor->GetLocationOnReference());
        if (dist.Length() <= iAIDistanceRadiusMinLocation.uValue.i)
            batRef = true;
    }
    else
        batRef = pPack->IsActorAtRefTarget(apActor);
    if (batRef || DidPathingFail())
    {
        if (!bCompleteMovement)
            EndMoveMessage(apActor);
        if (DidPathingFail() && !batRef)
            pTarget = 0;
        else
        {
            Actor* pact = 0;
            if (!((ObjectstoAquire*)pAquireObject)->pRef->IsActor())
            {
                TESForm* pownerform = ((ObjectstoAquire*)pAquireObject)->pRef->GetOwner();
                TESNPC* npc;
                if (pownerform && pownerform->GetFormType() == NPC__ID && (npc = (TESNPC*)((ObjectstoAquire*)pAquireObject)->pRef->GetOwner()) != 0)
                    pact = g_processManager.GetActorRefInHigh(npc);
                ExtraDataList* pExtraList = ((ObjectstoAquire*)pAquireObject)->pRef->GetExtra();
                pExtraList->SetOwnership(apActor->GetObjectReference());
#ifdef VIBLIVION
                Script::SetActionFlag(pact, Tes4LiveBuyExtra((ObjectstoAquire*)pAquireObject), 0x4000);
#else
                Script::SetActionFlag(pact, ((ObjectstoAquire*)pAquireObject)->pExtra, 0x4000);
#endif
                ((ObjectstoAquire*)pAquireObject)->pRef->Activate(apActor, 0, ((ObjectstoAquire*)pAquireObject)->pObject, 1);
            }
            else
            {
                pact = (Actor*)pTarget;
#ifdef VIBLIVION
                Script::SetActionFlag(pact, Tes4LiveBuyExtra((ObjectstoAquire*)pAquireObject), 0x4000);
#else
                Script::SetActionFlag(pact, ((ObjectstoAquire*)pAquireObject)->pExtra, 0x4000);
#endif
                pact->RemoveItem(((ObjectstoAquire*)pAquireObject)->pObject, 0, 1, 0, 0, apActor, 0, 0, 1, 0);
            }
            if (pact && pact != apActor)
                apActor->PayGoldToActor(pact, (SInt32)fvalue);
        }
        if (pAquireObject)
            ::operator delete((void*)pAquireObject);
        pAquireObject = 0;
        this->bCompleteMovement = 0;
        return;
    }
    if (GetSitSleepState())
    {
        apActor->InitiateGetUpPackage();
        return;
    }
    if (this->bCompleteMovement)
    {
        if (!pTarget->GetTeleport())
        {
            if (!SetupPathFinding(apActor, pTarget->GetLocationOnReference(), pTarget->GetParentCell(), pTarget->GetWorldSpace()))
                return;
        }
        else if (!SetupPathFinding(apActor, pTarget->GetLinkedDoorTeleportPosition(), pTarget->GetParentCell(), pTarget->GetWorldSpace()))
            return;
        if (this->bCompleteMovement)
            return;
    }
    SetActorsAnimation(apActor, 0x101);
    MoveActorTowardsGoal(apActor, pTarget->GetLocationOnReference(), pTarget->GetParentCell(), pTarget->GetWorldSpace(), pPack->GetRadiusofPackage(apActor, 2));
}

// Whether the actor reached the package target. Inlined by the game.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool HighProcess_ReachedTarget(TESObjectREFR* target, Actor* actor, TESPackage* package)
{
    if (target->GetTeleport())
    {
        NiPoint3 offset = (target->GetLinkedDoorTeleportPosition() - actor->GetLocationOnReference());
        return !(iAIDistanceRadiusMinLocation.uValue.i < offset.Length());
    }
    return package->IsActorAtRefTarget(actor);
}

// Feed procedure.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006397D0 XB1.2.1 0x823D0D20 PC1.2 0x00639690 PC1.1 0x0062B3F0 PC1.0 0x0062B620 XB1.0 ?.
void HighProcess::ProcessVampireFeed(Actor* apActor)
{
    TESPackage* package = GetPackageThatIsRunning();
    if (!pTarget)
        SetTargetForPackage(apActor);
    Actor* target = 0;
    if (pTarget && pTarget->IsActor())
        target = (Actor*)pTarget;
    NiPoint3* point = &FurnitureMarker.Position;
    bool arrived = false;
    if ((SInt32)apActor->GetDistanceFromPoint(*point) <= 40.0f)
        arrived = true;
    else if (bCompleteMovement)
    {
        SetupPathFinding(apActor, *point, pTarget->GetParentCell(), pTarget->GetWorldSpace());
        return;
    }
    if (!this->bCompleteMovement && !arrived)
    {
        UInt32 flags = 0x101;
        if (apActor->GetForceRun() || ((UInt8)(package->PackData.iPackFlags >> 13) & 1) || apActor->IsInCombat(true)
            || this->pCurrentPackage->GetPackType() == 0xF || this->pCurrentPackage->GetPackType() == 0xC)
            flags = 0x201;
        SetActorsAnimation(apActor, flags);
        MoveActorTowardsGoal(apActor, *point, ((TESObjectREFR*)pCurrentFurniture)->GetParentCell(), ((TESObjectREFR*)pCurrentFurniture)->GetWorldSpace(), 20.0f);
        return;
    }
    ItemChange* torch = GetCurrentTorch(false);
    ItemChange* shield = GetCurrentShield(false);
    InventoryChanges* changes = apActor->GetExtra()->GetContainerChanges();
    ItemChange* wornShield = 0;
    ItemChange* wornTorch = 0;
    if (changes)
    {
        wornShield = changes->GetWornItem(BO_SHIELD, false);
        wornTorch = changes->GetWornItem(BO_TORCH, false);
    }
    if (!this->bCompleteMovement)
        EndMoveMessage(apActor);
    if (GetCurrentShield(true) && pShield->GetWorn(0))
    {
        shield->SetWorn(0, 0, 0);
        apActor->RemoveShield(0);
    }
    if (GetCurrentTorch(true) && pTorch->GetWorn(0))
    {
        torch->SetWorn(0, 0, 0);
        apActor->RemoveTorch();
    }
    if (GetWeaponDrawn())
        SetWantWeaponDrawn(0);
    if (GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
    {
        apActor->SetVampireFed(true);
        AddToProcedureIndexRunning(apActor, 1);
        target->GetCurrentAIProcess()->SetRunOncePackage(0);
        SetTargetActivated(1);
        target->AttackAlarm(apActor, true);
        if (pShield)
        {
            if (pShield->GetExtraDataList())
                pShield->GetExtraDataList()->AddHead(wornShield->GetExtraDataList()->m_item);
            apActor->AttachShield((TESObjectARMO*)shield->GetContainerObject());
            return;
        }
        if (shield || !torch || torch->GetWorn(0))
            return;
        if (wornTorch && torch->GetExtraDataList())
            torch->GetExtraDataList()->AddHead(wornTorch->GetExtraDataList()->m_item);
        apActor->AttachTorch((TESObjectLIGH*)torch->GetContainerObject());
        return;
    }
    if (SitOrSleep(apActor))
        return;
    apActor->SetVampireFed(true);
    target->AttackAlarm(apActor, true);
    AddToProcedureIndexRunning(apActor, 1);
    target->GetCurrentAIProcess()->SetRunOncePackage(0);
    if (pShield)
    {
        if (pShield->GetExtraDataList())
            pShield->GetExtraDataList()->AddHead(wornShield->GetExtraDataList()->m_item);
        apActor->AttachShield((TESObjectARMO*)shield->GetContainerObject());
        return;
    }
    if (shield || !torch || torch->GetWorn(0))
        return;
    if (wornTorch && torch->GetExtraDataList())
        torch->GetExtraDataList()->AddHead(wornTorch->GetExtraDataList()->m_item);
    apActor->AttachTorch((TESObjectLIGH*)torch->GetContainerObject());
}

// Activate procedure.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00631700 XB1.2.1 0x823D5DF0 PC1.2 0x00631620 PC1.1 0x006199E0 PC1.0 0x00619BD0 XB1.0 ?.
bool HighProcess::ProcessActivateOneHour(Actor* apActor, float afTimeDelta)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pPack)
        return false;
    if (!bCompleteMovement)
        EndMoveMessage(apActor);
    if (!pTarget)
        SetTargetForPackage(apActor);
    if (!pTarget)
        AddToProcedureIndexRunning(apActor, 1);
    else
    {
    if (pTarget->IsDead(true) && !pAquireObject)
    {
        pPack->SetNeverRun(pTarget, true);
        if (!((UInt8)(pPack->PackData.iPackFlags >> 12) & 1))
            apActor->InitiateDeadReaction((Actor*)pTarget);
        return false;
    }
    UInt32 uiFlags = pTarget->GetFormFlags();
    bool bDeleted = (uiFlags >> 5) & 1;
    if (bDeleted || ((UInt8)(uiFlags >> 11) & 1))
    {
        if (bDeleted)
            pPack->SetNeverRun(pTarget, true);
        AddToProcedureIndexRunning(apActor, 1);
    }
    else
    {
    if (pPack->GetPackType() == 9)
    {
        SInt32 iambushdistance = (SInt32)pTarget->GetDistanceFromPoint(pPack->GetLocationCoord(apActor));
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (iambushdistance > (float)pPack->GetLocationRadius() + 300.0f)
#else
        if (iambushdistance > (float)pPack->GetLocationRadius() + 300.0)
#endif
            AddToProcedureIndexRunning(apActor, -1);
    }
    bool batRef;
    DoorTeleportData* pTel = pTarget->GetTeleport();
    if (pTel)
    {
        NiPoint3 dist = (pTarget->GetLinkedDoorTeleportPosition() - apActor->GetLocationOnReference());
        batRef = dist.Length() <= iAIDistanceRadiusMinLocation.uValue.i;
    }
    else
        batRef = pPack->IsActorAtRefTarget(apActor);
    if (!batRef)
    {
        if (DidPathingFail())
            return false;
        if (GetSitSleepState())
            ProcessGetUpOneHour(apActor);
        NiPoint3 dest = pTarget->GetTeleport() ? pTarget->GetLinkedDoorTeleportPosition() : pTarget->GetLocationOnReference();
        MoveActorTowardsGoalTimeDelta(apActor, dest, pTarget->GetParentCell(), pTarget->GetWorldSpace(), afTimeDelta, pPack->GetRadiusofPackage(apActor, 2));
        if (apActor->GetCurrentProccesType())
            return false;
        if (pTarget->GetTeleport())
        {
            NiPoint3 dist = (pTarget->GetLinkedDoorTeleportPosition() - apActor->GetLocationOnReference());
            batRef = dist.Length() <= iAIDistanceRadiusMinLocation.uValue.i;
        }
        else
            batRef = pPack->IsActorAtRefTarget(apActor);
        if (!batRef)
            return false;
    }
    if (DidPathingFail() && ((UInt8)(pPack->PackData.iPackFlags >> 2) & 1))
        return false;
    if (!pTarget->IsActor())
    {
        SetTargetActivated(1);
        if (pAquireObject)
        {
        pTarget->Activate(apActor, 1, ((ObjectstoAquire*)pAquireObject)->pObject, ((ObjectstoAquire*)pAquireObject)->iamount);
        iNumberItemsActivate--;
        if (pAquireObject)
            ::operator delete((void*)pAquireObject);
        pAquireObject = 0;
        pTarget = 0;
        if ((SInt32)iNumberItemsActivate >= 1)
            return true;
        if (pPack->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_AQUIRE_GENERIC && !pPack->GetPackageSchedule()->GetDuration())
        {
            AddToProcedureIndexRunning(apActor, 2);
            return true;
        }
        AddToProcedureIndexRunning(apActor, 1);
        return true;
        }
        else
        {
            pTarget->Activate(apActor, 0, 0, 1);
            AddToProcedureIndexRunning(apActor, 1);
            return true;
        }
    }
    if (pTarget == pPlayer && pPlayer->IsSleepingorResting() && !pPlayer->btransporting)
    {
        pPlayer->SetSleeping(0, true);
        AddToProcedureIndexRunning(apActor, -2);
    }
    else if (!pAquireObject)
    {
        if (pTarget == pPlayer)
            return false;
        AddToProcedureIndexRunning(apActor, 2);
    }
    else
    {
    if (pTarget->IsDead(false) || (SInt32)((ObjectstoAquire*)pAquireObject)->istealvalue > 0)
    {
        pTarget->Activate(apActor, 1, ((ObjectstoAquire*)pAquireObject)->pObject, ((ObjectstoAquire*)pAquireObject)->iamount);
        iNumberItemsActivate--;
        if (pAquireObject)
            ::operator delete((void*)pAquireObject);
        pAquireObject = 0;
        pTarget = 0;
    }
    else if (((ObjectstoAquire*)pAquireObject)->ikillvalue > 0)
        EnterCombat(apActor, (Actor*)pTarget, 0, 0, 1, 0, 1, 0, 0, 1);
    if ((SInt32)iNumberItemsActivate > 0)
        return false;
    AddToProcedureIndexRunning(apActor, 2);
    }
    }
    }
    return false;
}


// Follow procedure.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00629F40 XB1.2.1 0x823C1260 PC1.2 0x00629CC0 PC1.1 0x00617140 PC1.0 0x00617270 XB1.0 ?.
SInt32 HighProcess::CalculateMoveMode(Actor* apActor, float afdistance, float afshortdist, float aflongdist, bool balarmcombat, bool abpuretravel)
{
    GetMoveMode();
    TESPackage* ppack = GetPackageThatIsRunning();
    if (apActor->IsRestrained() || apActor->IsUnConscious())
        return 0;
    if (apActor->GetForceRun() || (ppack && ppack->GetAlwaysRun()) || apActor->IsInCombat(true) || balarmcombat)
        return 0x201;
    if (abpuretravel)
        return 0x101;
    if (GetMoveMode() & 0x200)
    {
        if (!(afdistance < afshortdist))
            return 0x201;
        return 0x101;
    }
    return (afdistance > aflongdist) ? 0x201 : 0x101;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062C610 XB1.2.1 0x823C5A00 PC1.2 0x0062C390 PC1.1 0x00617E30 PC1.0 0x00617F60 XB1.0 ?.
void HighProcess::ProcessAccompany(Actor* apActor)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if ((UInt8)(pPack->PackData.iPackFlags >> 16) & 1)
        return;
    if (!pTarget || !pTarget->IsActor())
    {
        SetTargetForPackage(apActor);
        if (!pTarget || (!pTarget->IsActor() && !apActor->HasObjectId(pTarget->GetFormID())))
        {
            AddToProcedureIndexRunning(apActor, 1);
            if (!bCompleteMovement)
                EndMoveMessage(apActor);
            return;
        }
    }
    Actor* ptarg = (Actor*)pTarget;
    if (!ptarg || !ptarg->GetCurrentAIProcess())
        return;
    TESPackage* packtarg = ptarg->GetCurrentAIProcess()->GetPackageThatIsRunning();
    if (!packtarg)
        return;
    NiPoint3 dest = ptarg->GetCurrentAIProcess()->GetCurrentDestinationCoordinate(ptarg, true);
    TESObjectCELL* pTargetCell = ptarg->GetCurrentAIProcess()->GetCurrentDestinationCell(ptarg);
    TESWorldSpace* pTargetWorld = ptarg->GetCurrentAIProcess()->GetCurrentDestinationWorldSpace(ptarg);
    if (!((UInt8)(packtarg->PackData.iPackFlags >> 16) & 1)
        && Procedure_Action[packtarg->GetProcedureType()][ptarg->GetCurrentAIProcess()->GetProcedureIndexPackingRunning()] != 0x2C)
    {
        PathMiddleHigh* phighpath = 0;
        if (ptarg->GetCurrentAIProcess()->GetPathSystem() && ptarg->GetCurrentAIProcess()->GetPathSystem()->GetPathLevel() == PATH_HIGH)
            phighpath = (PathMiddleHigh*)ptarg->GetCurrentAIProcess()->GetPathSystem();
        float fwaitdistance = (float)pPack->GetPackageTarget()->GetTargValue();
        if (fwaitdistance <= 0.0f)
            fwaitdistance = 200.0f;
        NiPoint3 toGoal;
        if (phighpath)
            toGoal = (*((NiPoint3*)&apActor->GetLocationOnReference()) - phighpath->GetCurrentHighTargetCoord());
        else
            toGoal = (*((NiPoint3*)&apActor->GetLocationOnReference()) - ptarg->GetLocationOnReference());
        NiPoint3 TargetCoordinate;
        TargetCoordinate = (*((NiPoint3*)&apActor->GetLocationOnReference()) - ptarg->GetLocationOnReference());
        if (ptarg->IsDead(false) || (ptarg->GetDisabled()))
        {
            AddToProcedureIndexRunning(apActor, 1);
            if (!this->bCompleteMovement)
                EndMoveMessage(apActor);
            return;
        }
        if (ptarg->IsMoving() && toGoal.Length() < TargetCoordinate.Length() && fwaitdistance < TargetCoordinate.Length()
            && !this->bCompleteMovement)
        {
            EndMoveMessage(apActor);
            AddToProcedureIndexRunning(apActor, -1);
            return;
        }
        if (!this->bCompleteMovement)
        {
            float fcurrentdistance = apActor->GetDistanceFromReference(pTarget, false);
            SInt32 emove = CalculateMoveMode(apActor, fcurrentdistance, fwaitdistance, fwaitdistance * 2.0f, 0, 0);
            SetActorsAnimation(apActor, emove);
            MoveActorTowardsGoal(apActor, dest, pTargetCell, pTargetWorld, fwaitdistance);
            return;
        }
        SetupPathFinding(apActor, dest, pTargetCell, pTargetWorld);
        return;
    }
    else
    {
        if (apActor->GetCurrentAIProcess() && apActor->GetCurrentAIProcess()->GetSitSleepState())
            return;
        NiPoint3 movedir = (*((NiPoint3*)&ptarg->GetLocationOnReference()) - apActor->GetLocationOnReference());
        float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
        float fignore = 0.0f;
        float fdiff = PathHigh::GetActorAngleDelta(apActor, ftargetangle, fignore);
        float fangledif = iActorTurnDegree.uValue.i * 0.017453292f;
        if (apActor->IsTurning())
            fangledif = iActorKeepTurnDegree.uValue.i * 0.017453292f;
        fdiff = (float)fabs(fdiff);
        if (fdiff > fangledif)
            PathHigh::RotateActor(apActor, ftargetangle, 1);
        else
            apActor->ClearMoveMode(0x30);
    }
}

// GLOBAL PC1.2.1 0x00B368E8 XB1.2.1 0x82A718B4 PC1.2 0x00B368E8 PC1.1 0x00AF5E48 PC1.0 0x00ADCC18 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIAcquireObjectDistance;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062E3F0 XB1.2.1 0x823C8FF0 PC1.2 0x0062E250 PC1.1 0x0061F340 PC1.0 0x0061F570 XB1.0 ?.
void HighProcess::SetTargetForPackage(Actor* apActor)
{
    pTarget = 0;
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pPack || !pPack->GetPackageTarget())
        return;
    Actor* pLocationRef;
    if (pPack->GetPackType() != PTYPE_ESCORT && pPack->GetPackageLocation())
        pLocationRef = (Actor*)pPack->GetPackageLocation()->GetLocReference();
    else
        pLocationRef = apActor;
    SInt32 etype = (SInt8)pPack->GetPackType();
    if (etype > 0 && (etype <= 2 || etype == 7) && pPack->IsTargetAnActor())
        pPack->SetEscortTargetForPackage(apActor);
    else
    {
        PackageTarget* ptarget = pPack->GetPackageTarget();
        if (ptarget && !ptarget->GetTargType())
        {
            if (!ptarget->GetTargReference())
                return;
            if (ptarget->GetTargReference()->IsDead(true) && !pPack->GetIsCreated())
            {
                pPack->SetNeverRun(pTarget, true);
                apActor->InitiateDeadReaction((Actor*)pTarget);
                return;
            }
            SetTarget(ptarget->GetTargReference());
        }
        else if (ptarget)
        {
            if (ObjectList.IsEmpty())
            {
                TESObjectCELL* pCell = apActor->GetParentCell();
                NiPoint3 pointB = apActor->GetLocationOnReference();
                PackageTarget* ppackageTarget = pPack->GetPackageTarget();
                UInt32 targetType = ppackageTarget->GetTargType();
                if (targetType == 1)
                {
                    if (ppackageTarget->GetTargObject() && ppackageTarget->GetTargObject()->IsBoundObject())
                        pObjecttoAquire = (TESBoundObject*)ppackageTarget->GetTargObject();
                    eFormType = POTYPE_NONE;
                }
                else if (targetType == 2)
                {
                    pObjecttoAquire = 0;
                    eFormType = ppackageTarget->GetTargObjectType();
                    eUseItem = eFormType;
                }
                bool bSearch = true;
                if (!pObjecttoAquire)
                {
                    switch (eFormType)
                    {
                    case POTYPE_SPELL: case POTYPE_SPELL_RANGED: case POTYPE_SPELL_TOUCH: case POTYPE_SPELL_SELF: case POTYPE_SPELL_ALTERATION:
                    case POTYPE_SPELL_CONJURATION: case POTYPE_SPELL_DESTRUCTION: case POTYPE_SPELL_ILLUSION: case POTYPE_SPELL_MYSTICISM: case POTYPE_SPELL_RESTORATION:
                        apActor->FindASpellToUse((PACKAGE_OBJECT_TYPE)eFormType, MagicSystem::NO_EFFECT, 1);
                        this->eUseItem = eFormType;
                        bSearch = false;
                        break;
                    case POTYPE_NONE:
                    {
                        MagicItem* pSpell = dynamic_cast<MagicItem*>(pPack->GetPackageTarget()->GetTargObject());
                        if (pSpell)
                            pCurrentPackageSpell = (MagicItem*)pSpell;
                        bSearch = false;
                        break;
                    }
                    case POTYPE_WEAP: case POTYPE_COMBATWEAR: case POTYPE_WEAR: case POTYPE_WEAP_MELEE: case POTYPE_WEAP_RANGED:
                        if (apActor->IsInCombat(true))
                            break;
                        BuildMulitTargetObjectList(apActor, pLocationRef, (PACKAGE_OBJECT_TYPE)eFormType);
                        this->eUseItem = eFormType;
                        bSearch = false;
                        break;
                    }
                }
                if (bSearch)
                {
                    pDataHandler->EnumReferencesCloseToPoint(pCell, pointB, *(fAIAcquireObjectDistance.GetFloatPtr()), apActor->GetLocationOnReference(), *(fAIAcquireObjectDistance.GetFloatPtr()), EvaluateReferenceforAquire, (intptr_t)apActor);
                    eFormType = POTYPE_NONE;
                    pObjecttoAquire = 0;
                    EvaluateOrderAquireList(apActor);
                }
                if (pPack->GetPackageTarget())
                    iNumberItemsActivate = pPack->GetPackageTarget()->GetTargValue();
            }
            BSSimpleList<ObjectstoAquire*>* list = &ObjectList;
            if (!list->IsEmpty())
            {
                ObjectstoAquire* entry = (ObjectstoAquire*)list->m_item;
                pAquireObject = (ObjectstoAquire*)entry;
                if (entry->eType == 2)
                {
                    if (entry->pRef->IsActor())
                        SetTarget(((ObjectstoAquire*)pAquireObject)->pRef);
                    else
                    {
                        TESForm* pownerform = ((ObjectstoAquire*)pAquireObject)->pRef->GetOwner();
                        if (pownerform && pownerform->GetFormType() == NPC__ID)
                            SetTarget(g_processManager.GetActorRefInHigh((TESNPC*)pownerform));
                    }
                }
                else
                    SetTarget(entry->pRef);
                list->Remove((ObjectstoAquire*)pAquireObject);
            }
        }
    }
    if (pTarget)
        lastSeenPostion = pTarget->GetLocationOnReference();
    if (pTarget)
        pTarget->SetTargeted(true);
}

// Alerts the witnesses of a crime.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062F810 XB1.2.1 0x823CE650 PC1.2 0x0062F670 PC1.1 0x00622230 PC1.0 0x00622460 XB1.0 ?.
void HighProcess::CallforHelp(Actor* apActor, Actor* pCriminal, Crime* pcrime)
{
    TESNPC* pNpc = 0;
    if (apActor->GetObjectReference()->GetFormType() == NPC__ID)
        pNpc = (TESNPC*)apActor->GetObjectReference();
    TESObjectREFR* pcrimeRef = pcrime->GetCrimeTarget();
    Actor* pcrimeAct = 0;
    if (pcrimeRef && pcrimeRef->IsActor())
        pcrimeAct = (Actor*)pcrimeRef;
    if (apActor->GetInterior())
        TESObjectCELL::EnumReferencesCloseToPointFromInterior(apActor->GetParentCell(), apActor->GetLocationOnReference(), (float)iCrimeAlarmRecDistance.uValue.i, apActor->GetLocationOnReference(), (float)iCrimeAlarmRecDistance.uValue.i, HighProcess::FindDoorsToSendYellAlarm, (intptr_t)pcrime);
    else
        pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), (float)iCrimeAlarmRecDistance.uValue.i, apActor->GetLocationOnReference(), (float)iCrimeAlarmRecDistance.uValue.i, HighProcess::FindDoorsToSendYellAlarm, (intptr_t)pcrime);
    BSSimpleList<TESObjectREFR*>* pRefList = g_processManager.SendActorsYellAlarm(pcrime, &DoorRefListCrime);
    DoorRefListCrime.RemoveAll();
    BSSimpleList<TESObjectREFR*>* pListRef = pRefList;
    if (pRefList)
    {
    do
    {
        if (!pListRef->GetItem())
            break;
        Actor* pSendactor = 0;
        if (pListRef->m_item->IsActor())
            pSendactor = (Actor*)pListRef->m_item;
        pListRef = pListRef->m_pkNext;
        if (pSendactor && !pSendactor->IsAlarmed() && !pSendactor->IsSleeping() && !pSendactor->IsInCombat(true)
            && !(pSendactor->IsActoraGuard() && pcrime->bguardrespond))
        {
            if (!pSendactor->IsActoraGuard() || pNpc->IsInEvilFactionsOnly())
            {
                if (pSendactor->IsActoraGuard())
                    continue;
                if (AiFormulas::WantsEngageCombat(pSendactor->GetDisposition(pCriminal), pSendactor->GetDisposition(pcrimeAct), pSendactor->GetActorValue(ActorValue::AGGRESSION), pSendactor->GetDistanceFromReference(pCriminal, 0), 1, 0, 0, 100) <= 0)
                    continue;
            }
            {
                PathLow pathsystem;
                bool bpathbuild = false;
                if (!pSendactor->GetCurrentAIProcess()->GetProcessLevel() || pPlayer->BuildPathToReference(&pathsystem, pSendactor))
                    bpathbuild = true;
                if (pSendactor->GetCurrentAIProcess() && bpathbuild)
                {
                    pSendactor->InitiateAlarm(pcrime, 0, 1, 0);
                    if (pSendactor->GetCurrentProccesType())
                    {
                        BaseProcess* pProcess = pSendactor->GetCurrentAIProcess();
                        pProcess->SetLastTimeProcessed(appCalendar.GetHour() - 1.5f);
                        g_processManager.RemoveReference(pSendactor, pSendactor->GetCurrentProccesType());
                        g_processManager.AddReference(pSendactor, pSendactor->GetCurrentProccesType(), 0, 0, 0);
                    }
                }
                else
                {
                    TESActorBase* pactorbase = apActor->GetActorBase(true);
                    if (pactorbase->GetFactionList()->IsEmpty())
                        pactorbase = apActor->GetActorBase(false);
                    TESNPC* pnpc = dynamic_cast<TESNPC*>(pactorbase);
                    float fcrimegold = pcrime->GetCrimeGoldAmount();
                    fcrimegold = fcrimegold + pnpc->GetFactionCrimeGoldMod() * fcrimegold;
                    pcrime->GetCriminal()->ModCrimeGold(fcrimegold);
                    pcrime->bgoldadded = true;
                }
            }
        }
    } while (pListRef);
    pRefList->RemoveAll();
    }
    delete pRefList;
}

// Runs the alarm package procedure.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062FBD0 XB1.2.1 0x823CED20 PC1.2 0x0062FA30 PC1.1 0x006225A0 PC1.0 0x006227D0 XB1.0 ?.
void HighProcess::ProcessAlarm(Actor* apActor)
{
    AlarmPackage* ppack = (AlarmPackage*)this->pCurrentPackage;
    bool bstealing = false;
    Actor* pCriminal = (Actor*)ppack->GetPackageTarget()->GetTargReference();
    TESPackage* pextraPackage = apActor->GetExtra()->GetPackageExtra();
    if (pCriminal == pPlayer && pPlayer->GetControlsDisabled())
    {
        EndMoveMessage(apActor);
        return;
    }
    bool bcombatflag = false;
    if (GetSitSleepState() && (GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING))
    {
        if (apActor->GetHorse())
            apActor->InitiateDisMountHorsePackage();
        else
            apActor->InitiateGetUpPackage();
        return;
    }
    if (!apActor->GetClass()->IsGuard())
    {
    BSSimpleList<Crime*>* plist = ppack->GetCrimeList();
    bool bflee = true;
    for (; plist; plist = plist->m_pkNext)
    {
        Crime* pcrime = plist->m_item;
        if (!pcrime)
            break;
        TESObjectREFR* pcrimeRef = pcrime->GetCrimeTarget();
        Actor* pcrimeAct = 0;
        if (pcrimeRef && pcrimeRef->IsActor())
            pcrimeAct = (Actor*)pcrimeRef;
        if (!pcrime->GetGuardResponding())
            CallforHelp(apActor, pCriminal, pcrime);
        if (pcrime->GetGuardResponding())
            bflee = false;
        else
        {
            UInt32 type = pcrime->GetCrimeType();
            if ((type == 0 || type == 1) && pcrime->GetCriminal() == pPlayer)
            {
                TESForm* pownerform = pcrime->GetOwnershipCrime();
                TESFaction* pfaction = 0;
                if (pownerform && pownerform->GetFormType() == FACT_ID)
                    pfaction = (TESFaction*)pownerform;
                if (type == 1 || apActor->GetObjectReference() == pownerform
                    || (pfaction && (float)apActor->GetActorBase(false)->GetFactionRank(pfaction, apActor == pPlayer) > -1.0f))
                    bstealing = true;
            }
        }
        if (!bcombatflag)
        {
            if ((SInt32)pcrime->GetCrimeType() > TESPackage::CRIME_TYPE_TRESPASS)
            {
                if (pcrimeAct && AiFormulas::WantsEngageCombat(apActor->GetDisposition(pCriminal), apActor->GetDisposition(pcrimeAct), apActor->GetActorValue(ActorValue::AGGRESSION), apActor->GetDistanceFromReference(pCriminal, 0), 1, 0, 0, 100) > 0)
                    bcombatflag = true;
            }
            else if (AiFormulas::WantsEngageCombat(apActor->GetDisposition(pCriminal), 0, apActor->GetActorValue(ActorValue::AGGRESSION), apActor->GetDistanceFromReference(pCriminal, 0), 0, 0, 0, 100) > 0)
                bcombatflag = true;
        }
    }
    if (bcombatflag)
    {
        apActor->EndInterruptPackage();
        EnterCombat(apActor, pCriminal, 0, 0, 0, 0, 0, 0, 0, 1);
        return;
    }
    if (!(pextraPackage && ((UInt8)(pextraPackage->PackData.iPackFlags >> 12) & 1))
        && ((pCriminal == pPlayer && pPlayer->IsPlayerCharacterInCombat(false)) || pCriminal->IsInCombat(true))
        && pCriminal->GetDistanceFromReference(apActor, 0) <= *fAIExteriorSpectatorDetection.GetFloatPtr())
    {
        BSSimpleList<SpectatorEvent*>* peventlist = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, pCriminal);
        BSSimpleList<SpectatorEvent*>* phead = peventlist;
        while (peventlist)
        {
            SpectatorEvent* pevent = peventlist->m_item;
            if (!pevent)
                break;
            peventlist = peventlist->m_pkNext;
            if (pevent->GetActorCount() && !pevent->IsActorInEvent(apActor, 0))
            {
                apActor->InitiateSpectator(pevent);
                phead->RemoveAll();
                delete phead;
                return;
            }
        }
        phead->RemoveAll();
        delete phead;
    }
    else if (bflee)
    {
        if (bstealing)
        {
            AddToProcedureIndexRunning(apActor, 3);
            return;
        }
        if (pCriminal->IsTresPassing())
        {
            apActor->EndInterruptPackage();
            TrespassPackage* ptrespack = pCriminal->GetExtra()->GetTrespassPackage();
            if (ptrespack)
            {
                ptrespack->ModWarning(0);
                ptrespack->fwarningtimer = ptrespack->fwarningtimer + 0.0;
            }
            apActor->InitiateTresPassPackage(ptrespack);
        }
        else
            AddToProcedureIndexRunning(apActor, 2);
        return;
    }
    TESPackage* pPack = apActor->GetExtra()->GetPackageExtra();
    if (pCriminal == pPlayer || (pPack && pPack->GetPackType() == 4 && pPack->IsActorAtLocation(apActor, 0, -1.0f)))
    {
        if (pCriminal == pPlayer && pCriminal->IsTresPassing())
        {
            pTarget = pPlayer;
            ProcessFollow(apActor, 0, -1, 0);
        }
        else
            AddToProcedureIndexRunning(apActor, 4);
    }
    else
        AddToProcedureIndexRunning(apActor, 4);
    }
    else
        AddToProcedureIndexRunning(apActor, 1);
}
// GLOBAL PC1.2.1 0x00B36750 XB1.2.1 0x82A7171C PC1.2 0x00B36750 PC1.1 0x00AF5990 PC1.0 0x00ADCFE0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPickUpWeaponDelay;
#include "TESShared/BSTimer.h"
#include "TESShared/GlobalFunc.h"

// Runs a package that uses or acquires its target.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062EF80 XB1.2.1 0x823CD958 PC1.2 0x0062EDE0 PC1.1 0x00621CE0 PC1.0 0x00621F10 XB1.0 ?.
void HighProcess::ProcessAquire(Actor* apActor)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pPack)
        return;
    SInt32 ainumb = 1;
    if (apActor->IsInCombat(true) && fIdleChatterTimer < fPickUpWeaponDelay.uValue.f)
    {
        this->fIdleChatterTimer += appTimer.GetSeconds();
        return;
    }
    if (pPack->GetPackageTarget() && pPack->GetPackageTarget()->GetTargValue())
        ainumb = pPack->GetPackageTarget()->GetTargValue();
    PackageTarget* ptarg = pPack->GetPackageTarget();
    if (!CheckIfHasObject(apActor, ainumb))
    {
        if (!pTarget || pTarget->GetDelete() || pTarget->GetDisabled() || !pAquireObject)
            SetTargetForPackage(apActor);
        if (!pPack->GetPackType() && (ptarg->GetTargObjectType() == POTYPE_WEAP
            || (ptarg->GetTargObjectType() >= POTYPE_COMBATWEAR && ptarg->GetTargObjectType() <= POTYPE_WEAP_RANGED)))
        {
            ProcessActivate(apActor, true);
            if ((SInt32)iCurrentProcedureIndex <= 1)
                return;
            BSSimpleList<ObjectstoAquire*>* list = &ObjectList;
            if (!list->IsEmpty())
            {
                AddToProcedureIndexRunning(apActor, -1);
                pAquireObject = (ObjectstoAquire*)list->m_item;
                list->Remove((ObjectstoAquire*)pAquireObject);
                SetTarget(((ObjectstoAquire*)pAquireObject)->pRef);
                return;
            }
            AddToProcedureIndexRunning(apActor, 1);
            if (ptarg->GetTargObjectType() == POTYPE_COMBATWEAR || ptarg->GetTargObjectType() == POTYPE_WEAR)
            {
                bool abweararmor = true;
                bool abwearweapon = true;
                if (this->pCurrentPackage)
                {
                    if (this->pCurrentPackage->GetForceUnequipArmor())
                        abweararmor = false;
                    if (this->pCurrentPackage->GetForceUnequipWeapon())
                        abwearweapon = false;
                }
                if (apActor->IsNpc())
                {
                    TESNPC* pnpc = (TESNPC*)apActor->GetObjectReference();
                    if (pnpc)
                        pnpc->InitDefaultWorn(apActor, abweararmor, abwearweapon, false, true);
                }
                else if (apActor->IsCreature())
                {
                    TESCreature* pcrea = (TESCreature*)apActor->GetObjectReference();
                    if (pcrea)
                        pcrea->InitDefaultWorn(apActor, abweararmor, abwearweapon, 1);
                }
            }
            if (pWeapon && pWeapon->GetContainerObject() && pWeapon->GetContainerObject()->GetFormType() == WEAP_ID)
            {
                TESObjectWEAP* pweap = (TESObjectWEAP*)pWeapon->GetContainerObject();
                if ((UInt8)pweap->GetWeaponType() == WEAPON_MARKSMAN_BOW && !pAmmo)
                {
                    ItemChange* pammo = apActor->GetBestAmmo();
                    if (pammo)
                    {
                        TESForm* pAmmoForm = pammo->GetContainerObject();
                        apActor->EquipObject((TESBoundObject*)pAmmoForm, pammo->GetCount(), 0, 1, 0);
                    }
                }
            }
            return;
        }
        if (CheckIfHasObject(apActor, ainumb))
        {
            EndMoveMessage(apActor);
            if (pRunOncePackage)
                AddToProcedureIndexRunning(apActor, 1);
            else if (!pPack->IsActorAtLocation(apActor, false, -1.0f) && pPack->GetPackType() == 3)
                SetProcedureIndexRunning(0);
            else if (pPack->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_AQUIRE_GENERIC && !pPack->GetPackageSchedule()->GetDuration())
                AddToProcedureIndexRunning(apActor, 2);
            else
                AddToProcedureIndexRunning(apActor, 1);
            if (GetMoveMode() == 0x400)
                SetMoveMode(0x400, false);
            return;
        }
        if (!pTarget || pTarget->GetDelete() || pTarget->GetDisabled())
            SetTargetForPackage(apActor);
        if (pPack->GetPackType() == 8)
        {
            UInt32 eptype;
            if (pTarget)
                eptype = TESPackage::GetObjectTypeFromForm(pTarget->GetObjectReference());
            else
                eptype = pPack->GetPackageTarget()->GetTargObjectType();
            switch (eptype)
            {
            case 1: case 6: case 7: case 0xB: case 0xC: case 0xF: case 0x10: case 0x17: case 0x1A:
                eUseItem = (PACKAGE_OBJECT_TYPE)eptype;
                AddToProcedureIndexRunning(apActor, 1);
                return;
            case 9:
            {
                if (pTarget->GetObjectReference()->GetFormType() == LIGH_ID)
                {
                    TESObjectLIGH* plight = (TESObjectLIGH*)pTarget->GetObjectReference();
                    if (plight && !plight->GetCanCarry())
                        AddToProcedureIndexRunning(apActor, 1);
                }
                this->eUseItem = (PACKAGE_OBJECT_TYPE)eptype;
                return;
            }
            }
        }
        if (!pTarget)
        {
            AddToProcedureIndexRunning(apActor, 1);
            return;
        }
        if (pTarget->IsActor())
        {
            if (pAquireObject)
            {
                UInt32 entryType = ((ObjectstoAquire*)pAquireObject)->eType;
                if (entryType == 4)
                    ProcessPickPocket(apActor);
                else if (entryType == 5)
                    ProcessKill(apActor);
                else if (entryType == 2)
                    ProcessBuyObject(apActor);
                else
                    ProcessActivate(apActor, false);
            }
            else
                AddToProcedureIndexRunning(apActor, 1);
        }
        else if (pAquireObject)
        {
            if (((ObjectstoAquire*)pAquireObject)->eType == 3)
                ProcessSteal(apActor);
            else
                ProcessActivate(apActor, true);
        }
        else if (pPack->GetPackageTarget() && pPack->GetPackageTarget()->GetTargReference() == pTarget)
            ProcessActivate(apActor, true);
        else
            AddToProcedureIndexRunning(apActor, 1);
    }
    else if (this->pCurrentPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_AQUIRE_GENERIC)
        AddToProcedureIndexRunning(apActor, 2);
    else
        AddToProcedureIndexRunning(apActor, 1);
}
// Time an actor keeps looking at the one it talked to.
// GLOBAL PC1.2.1 0x00B36AE8 XB1.2.1 ? PC1.2 0x00B36AE8 PC1.1 0x00AF5B9C PC1.0 0x00ADCD70 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIGreetingTimer;
extern SettingT<GameSettingCollection> fAIMinGreetingDistance;

// Says a topic, or keeps the actor facing its listener.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062A9C0 XB1.2.1 0x823C24C0 PC1.2 0x0062A740 PC1.1 0x0061CAA0 PC1.0 0x0061CD30 XB1.0 ?.
void HighProcess::ProcessGreet(Actor* apActor, TESTopic* apGreetTopic, bool abForceSub, bool abStop, bool abQue)
{
    char buffer[0x104];
    bool blocalFlag = false;
    TESObjectREFR* ptarget = apActor->GetDialogueItemTarget();
    apActor->SetDialogueItemTarget(0);
    if (!ptarget)
        ptarget = (TESObjectREFR*)pDialogTarget;
    if (!apGreetTopic && !bWaitingForLipFile && !(abQue && pLipSynicAnim))
    {
        if (pgreettopic)
        {
            delete (DialogueItem*)this->pgreettopic;
            this->pgreettopic = 0;
        }
        if (fSoundDelay > 0.0f)
        {
            this->fSoundDelay -= appTimer.fDelta;
        }
        else
        {
            blocalFlag = true;
        }
        if (ptarget)
        {
            TESPackage* pPack = GetPackageThatIsRunning();
            if (pPack)
            {
                UInt32 uiProcedure = pPack->ePROCEDURE_TYPE;
                if (Procedure_Action[uiProcedure][GetProcedureIndexPackingRunning()] == 1)
                    apActor->EndMovement();
            }
            if (!pPathSystem && !GetSitSleepState() && (!pPack || (pPack->GetPackType() != 6 && pPack->GetPackType() != 8)) && !GetForceRotate())
            {
                SetActionHeadTrackTarget(ptarget);
                NiPoint3 movedir = (*((NiPoint3*)&ptarget->GetLocationOnReference()) - apActor->GetLocationOnReference());
                float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
                float fignore = 0.0f;
                float fdiff = PathHigh::GetActorAngleDelta(apActor, ftargetangle, fignore);
                float fangledif = iActorTurnDegree.uValue.i * 0.017453292f;
                if (apActor->IsTurning())
                    fangledif = iActorKeepTurnDegree.uValue.i * 0.017453292f;
                fdiff = (float)fabs(fdiff);
                if (fdiff > fangledif)
                    PathHigh::RotateActor(apActor, ftargetangle, 1);
                else
                    apActor->ClearMoveMode(0x30);
            }
        }
    }
    else
    {
        if (bWaitingForLipFile)
        {
            bStop = (UInt8)abStop;
            return;
        }
        if (abQue && !pLipSynicAnim)
        {
            DialogueItem* pVoice = apGreetTopic->CreateDialogueItem(apActor, ptarget, 0, 0);
            if (this->pgreettopic)
            {
                delete (DialogueItem*)this->pgreettopic;
                this->pgreettopic = 0;
            }
            this->pgreettopic = (DialogueItem*)pVoice;
            this->pDialogTarget = (Actor*)ptarget;
            if (!pVoice)
                return;
            if (ptarget && !ptarget->GetDisabled())
                ((Actor*)ptarget)->GetCurrentAIProcess()->SetLastGreeted(apActor);
            bGreetingFlag = 1;
            pVoice->FirstResponse();
            DialogueResponse* pResponse = pVoice->GetCurrentResponse();
            if (pResponse)
            {
                this->fSoundDelay = apActor->SpeakSoundFunction(pResponse->GetVoice().String(), pSoundHandle[0], pResponse->GetEmotion(),
                                             pResponse->GetEmotionValue(), pResponse->GetText().Length(), 1, 0, abQue, 1);
                this->bStop = (UInt8)abStop;
            }
            if (ptarget)
                fGreetingTimer = *fAIGreetingTimer.GetFloatPtr();
            return;
        }
        StopSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
        DialogueItem* pVoice;
        if (!abQue)
        {
            if (this->pgreettopic)
            {
                delete (DialogueItem*)this->pgreettopic;
                this->pgreettopic = 0;
            }
            pVoice = apGreetTopic->CreateDialogueItem(apActor, ptarget, 0, 0);
            this->pgreettopic = (DialogueItem*)pVoice;
        }
        else
            pVoice = (DialogueItem*)this->pgreettopic;
        if (this->pgreettopic)
            ((DialogueItem*)this->pgreettopic)->RunResult();
        if (!pVoice)
            return;
        if (ptarget && !ptarget->GetDisabled())
            ((Actor*)ptarget)->GetCurrentAIProcess()->SetLastGreeted(apActor);
        pVoice->FirstResponse();
        DialogueResponse* pResponse = pVoice->GetCurrentResponse();
        if (!pResponse)
            return;
        this->bStop = (UInt8)abStop;
        this->fSoundDelay = apActor->SpeakSoundFunction(pResponse->GetVoice().String(), this->pSoundHandle[0], pResponse->GetEmotion(),
                                     pResponse->GetEmotionValue(), pResponse->GetText().Length(), 1, 0, 0, 1);
        SetupSpecialIdle(apActor);
        if (this->fSoundDelay <= 0.0f)
            blocalFlag = true;
        else
        {
            if (this->bStop)
                EndMoveMessage(apActor);
            if (bGeneralSubtitles.uValue.b && pResponse->GetText().String()
                && (abForceSub || apActor->GetDistanceFromReference(pPlayer, false) <= *fAIMinGreetingDistance.GetFloatPtr() * 2.0f))
            {
                if (Interface::GetFullHelp())
                {
                    sprintf(buffer, "'%s' :%s", apActor->GetFullName(), pResponse->GetText().String());
                    Interface::ShowText(buffer, pSoundHandle[0], 0, -1.0f);
                }
                else
                    Interface::ShowText(pResponse->GetText().String(), pSoundHandle[0], 0, -1.0f);
            }
            this->bGreetingFlag = 1;
            if (ptarget)
                pPlayer->bGreetingPlayer = 1;
        }
        TESPackage* pPack = GetPackageThatIsRunning();
        if (pPack && Procedure_Action[pPack->GetProcedureType()][GetProcedureIndexPackingRunning()] == 1)
            apActor->EndMovement();
        if (!pPathSystem && !GetSitSleepState() && ptarget)
        {
            SetActionHeadTrackTarget(ptarget);
            SetForceRotate(1);
        }
        this->fSoundDelay -= appTimer.fDelta;
        if (ptarget)
            this->fGreetingTimer = fAIGreetingTimer.uValue.f;
    }
    if (!blocalFlag || bWaitingForLipFile)
        return;
    if (pSoundHandle[0] && pSoundHandle[0]->IsPlaying())
        return;
    if (this->pgreettopic)
        delete (DialogueItem*)this->pgreettopic;
    this->pgreettopic = 0;
    this->pDialogTarget = 0;
    StopSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
    this->bStop = 0;
    this->bGreetingFlag = 0;
    pPlayer->ResetPlayerGreetFlag();
    ClearActionHeadTrackTarget();
    TESObjectREFR* pHeadingTarget = apActor->GetHeadingTarget();
    if (pHeadingTarget && pHeadingTarget->IsActor() && ((Actor*)pHeadingTarget)->GetCurrentAIProcess())
        ((Actor*)pHeadingTarget)->GetCurrentAIProcess()->SetLastGreeted(0);
    apActor->ClearMoveMode(0x30);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006324F0 XB1.2.1 0x823DDE20 PC1.2 0x006323B0 PC1.1 0x00628580 PC1.0 0x006287B0 XB1.0 ?.
void HighProcess::SaveGame(UInt32 aiFlags, MobileObject* pmob)
{
    MiddleHighProcess::SaveGame(aiFlags, pmob);
    SAVE_BLOCK_BEGIN_LOG();
    pSaveLoadGame->SaveGameData(&bGreetingFlag, 1);
    pSaveLoadGame->SaveGameData(&bHeadTrack, 1);
    pSaveLoadGame->SaveGameData(&bContinuingPackageforPC, 1);
    pSaveLoadGame->SaveGameData(&bactivateAnim, 1);
    pSaveLoadGame->SaveGameData(&sMoveMode, 2);
    pSaveLoadGame->SaveGameData(&sAnimAction, 2);
    pSaveLoadGame->SaveGameData(&iLastDetection, 2);
    pSaveLoadGame->SaveGameData(&iLastBoneLOD, 4);
    pSaveLoadGame->SaveGameData(&fPackageEvalTimer, 4);
    pSaveLoadGame->SaveGameData(&fDetectionTimer, 4);
    pSaveLoadGame->SaveGameData(&fSoundDelay, 4);
    pSaveLoadGame->SaveGameData(&fGreetingTimer, 4);
    pSaveLoadGame->SaveGameData(&fIdleTimer, 4);
    pSaveLoadGame->SaveGameData(&fDetectGreetTimer, 4);
    pSaveLoadGame->SaveGameData(&fAwarePlayerTimer, 4);
    pSaveLoadGame->SaveGameData(&fDetectListTimer, 4);
    pSaveLoadGame->SaveGameData(&fUseItemTimer, 4);
    pSaveLoadGame->SaveGameData(&fHoldAttackTimer, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x32)
        pSaveLoadGame->SaveGameData(&fIdleChatterTimer, 4);
    pSaveLoadGame->SaveGameData(&iArrowsFired, 4);
    pSaveLoadGame->SaveGameData(&bWeaponAlertDrawn, 1);
    pSaveLoadGame->SaveGameData(&WeaponLastPos, 0xC);
    pSaveLoadGame->SaveGameData(&eLastSpeakingEmotion, 4);
    pSaveLoadGame->SaveGameData(&eFadeState, 4);
    pSaveLoadGame->SaveGameData(&fFadeAlpha, 4);
    pSaveLoadGame->SaveGameData(&fBreathTimer, 4);
    pSaveLoadGame->SaveGameData(&fTalkTimer, 4);
    pSaveLoadGame->SaveGameData(&fInCombatNoDetectionTimer, 4);
    pSaveLoadGame->SaveGameData(&fScriptPackageEndTime, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x3F)
    {
        pSaveLoadGame->SaveGameData(&bStop, 1);
        pSaveLoadGame->SaveGameData(&iNumberGuardsPersuing, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x42)
    {
        pSaveLoadGame->SaveGameData(&bUnequippedArmorToSwim, 1);
        pSaveLoadGame->SaveGameData(&fReEquipArmorTimer, 4);
    }
    UInt32 igreetActorID = 0;
    if (pGreetActor)
        igreetActorID = ((TESForm*)this->pGreetActor)->GetFormID();
    pSaveLoadGame->SaveNumericID(&igreetActorID, 4);
    UInt32 ilastDetectedID = 0;
    if (plastDetected)
        ilastDetectedID = ((TESForm*)this->plastDetected)->GetFormID();
    pSaveLoadGame->SaveNumericID(&ilastDetectedID, 4);
    UInt32 iteleportFadeRefID = 0;
    if (pTeleportFadeRef)
        iteleportFadeRefID = ((TESForm*)pTeleportFadeRef)->GetFormID();
    pSaveLoadGame->SaveNumericID(&iteleportFadeRefID, 4);
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    for (BSSimpleList<DetectionState*>* plist = pDetectedActorList; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        DetectionState* pdetectionState = plist->m_item;
        UInt32 iactorID = 0;
        if (pdetectionState->pActor)
            iactorID = pdetectionState->pActor->GetFormID();
        pSaveLoadGame->SaveNumericID(&iactorID, 4);
        pSaveLoadGame->SaveGameData(&pdetectionState->eDetectionLevel, 4);
        pSaveLoadGame->SaveGameData(&pdetectionState->bLineofSight, 1);
        pSaveLoadGame->SaveGameData(&pdetectionState->iLevel, 4);
        icount++;
    }
#ifdef XENON  // saves are little-endian
    *pcount = SwapSaveUInt16(icount);
#else
    *pcount = icount;
#endif
    if (aiFlags & CHANGE_REFR_ANIMATION)
    {
        char csequenceIndex = 0xFF;
        if (GetAnimation() && pAnimSeq)
        {
            for (UInt32 i = 0; i < 5; i++)
            {
                if (this->GetAnimation()->GetCurrentSequence((ANIM_GROUP_SECTION)i) == this->pAnimSeq)
                    csequenceIndex = (UInt8)i;
            }
        }
        pSaveLoadGame->SaveGameData(&csequenceIndex, 1);
    }
    UInt16 isize = GetCharControllerSaveSize(pmob);
    pSaveLoadGame->SaveGameData(&isize, 2);
    if ((UInt16)isize)
        SaveCharController((Actor*)pmob);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5A)
    {
        for (UInt32 i = 0; i < 5; i++)
        {
            UInt32 itargetID = 0;
            if (HeadTrackingTargets[i])
                itargetID = HeadTrackingTargets[i]->GetFormID();
            pSaveLoadGame->SaveNumericID(&itargetID, 4);
            pSaveLoadGame->SaveGameData(&HeadTrackingTargetFlags[i], 1);
        }
        UInt32 ilastTargetID = 0;
        if (pLastTarget)
            ilastTargetID = ((TESForm*)this->pLastTarget)->GetFormID();
        pSaveLoadGame->SaveNumericID(&ilastTargetID, 4);
        pSaveLoadGame->SaveGameData(&bForceRotate, 1);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5D)
    {
        pSaveLoadGame->SaveGameData(&fDetectionModifer, 4);
        pSaveLoadGame->SaveGameData(&fDetectionModifierTimer, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6A)
    {
        UInt32 idialogTargetID = 0;
        if (pDialogTarget)
            idialogTargetID = ((TESForm*)this->pDialogTarget)->GetFormID();
        pSaveLoadGame->SaveNumericID(&idialogTargetID, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
    {
        pSaveLoadGame->SaveGameData(&bCheckDeadTalk, 1);
        pSaveLoadGame->SaveGameData(&fDelayTimer, 4);
        pSaveLoadGame->SaveGameData(&fDistanceMoved, 4);
        pSaveLoadGame->SaveGameData(&fTurnTime, 4);
        pSaveLoadGame->SaveGameData(&cLastTurn, 1);
        pSaveLoadGame->SaveGameData(&cLastTurnDir, 1);
        pSaveLoadGame->SaveGameData(&fEvaluateAquireTimer, 4);
        pSaveLoadGame->SaveGameData(&fVoiceTimer, 4);
        pSaveLoadGame->SaveGameData(&cLastTurn, 1);
    }
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x2B9B, 0x2B5C, 0x2B5C), ".\\AI\\HighProcess.cpp");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0063ED20 XB1.2.1 0x823DE5A8 PC1.2 0x0063EBE0 PC1.1 0x00628CD0 PC1.0 0x00628F00 XB1.0 ?.
void HighProcess::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags, MobileObject* pmob)
{
    UInt32 blockSize = 0;
    MiddleHighProcess::LoadGame(aiFlags, aiCurrentFlags, pmob);
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0x2BA8, 0x2B69, 0x2B69), ".\\AI\\HighProcess.cpp");
    if (pSaveLoadGame->GetCurrentVersion() < 0x3E)
    {
        bool btemp;
        pSaveLoadGame->LoadGameData(&btemp, 1);
    }
    pSaveLoadGame->LoadGameData(&bGreetingFlag, 1);
    pSaveLoadGame->LoadGameData(&bHeadTrack, 1);
    if (pSaveLoadGame->GetCurrentVersion() < 0x71)
        pSaveLoadGame->LoadGameData(&bAlert, 1);
    if (pSaveLoadGame->GetCurrentVersion() < 0x19)
    {
        bool btemp;
        pSaveLoadGame->LoadGameData(&btemp, 1);
    }
    pSaveLoadGame->LoadGameData(&bContinuingPackageforPC, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x1B)
        pSaveLoadGame->LoadGameData(&bactivateAnim, 1);
    pSaveLoadGame->LoadGameData(&sMoveMode, 2);
    pSaveLoadGame->LoadGameData(&sAnimAction, 2);
    pSaveLoadGame->LoadGameData(&iLastDetection, 2);
    pSaveLoadGame->LoadGameData(&iLastBoneLOD, 4);
    pSaveLoadGame->LoadGameData(&fPackageEvalTimer, 4);
    pSaveLoadGame->LoadGameData(&fDetectionTimer, 4);
    pSaveLoadGame->LoadGameData(&fSoundDelay, 4);
    pSaveLoadGame->LoadGameData(&fGreetingTimer, 4);
    pSaveLoadGame->LoadGameData(&fIdleTimer, 4);
    pSaveLoadGame->LoadGameData(&fDetectGreetTimer, 4);
    pSaveLoadGame->LoadGameData(&fAwarePlayerTimer, 4);
    pSaveLoadGame->LoadGameData(&fDetectListTimer, 4);
    pSaveLoadGame->LoadGameData(&fUseItemTimer, 4);
    pSaveLoadGame->LoadGameData(&fHoldAttackTimer, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x32)
        pSaveLoadGame->LoadGameData(&fIdleChatterTimer, 4);
    pSaveLoadGame->LoadGameData(&iArrowsFired, 4);
    pSaveLoadGame->LoadGameData(&bWeaponAlertDrawn, 1);
    pSaveLoadGame->LoadGameData(&WeaponLastPos, 0xC);
    pSaveLoadGame->LoadGameData(&eLastSpeakingEmotion, 4);
    pSaveLoadGame->LoadGameData(&eFadeState, 4);
    pSaveLoadGame->LoadGameData(&fFadeAlpha, 4);
    pSaveLoadGame->LoadGameData(&fBreathTimer, 4);
    pSaveLoadGame->LoadGameData(&fTalkTimer, 4);
    pSaveLoadGame->LoadGameData(&fInCombatNoDetectionTimer, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x14)
        pSaveLoadGame->LoadGameData(&fScriptPackageEndTime, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x3F)
    {
        pSaveLoadGame->LoadGameData(&bStop, 1);
        pSaveLoadGame->LoadGameData(&iNumberGuardsPersuing, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x42)
    {
        pSaveLoadGame->LoadGameData(&bUnequippedArmorToSwim, 1);
        pSaveLoadGame->LoadGameData(&fReEquipArmorTimer, 4);
    }
    UInt32 igreetActorID;
    pSaveLoadGame->LoadNumericID(&igreetActorID, 4);
    pGreetActor = (TESObjectREFR*)igreetActorID;
    if (pSaveLoadGame->GetCurrentVersion() < 0x71)
    {
        UInt32 itrackObjectID;
        pSaveLoadGame->LoadNumericID(&itrackObjectID, 4);
    }
    UInt32 ilastDetectedID;
    pSaveLoadGame->LoadNumericID(&ilastDetectedID, 4);
    plastDetected = (TESObjectREFR*)ilastDetectedID;
    if (pSaveLoadGame->GetCurrentVersion() < 0x4F)
    {
        UInt32 iitemBeingUsedID;
        pSaveLoadGame->LoadNumericID(&iitemBeingUsedID, 4);
        pItemBeingUsed = dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(iitemBeingUsedID));
    }
    UInt32 iteleportFadeRefID;
    pSaveLoadGame->LoadNumericID(&iteleportFadeRefID, 4);
    pTeleportFadeRef = (TESObjectREFR*)iteleportFadeRefID;
    for (BSSimpleList<DetectionState*>* plist = pDetectedActorList; plist && plist->m_item; plist = plist->m_pkNext)
        delete plist->m_item;
    pDetectedActorList->RemoveAll();
    UInt16 icount = 0;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x4E)
        pSaveLoadGame->LoadGameData(&icount, 2);
    if (pSaveLoadGame->GetCurrentVersion() < 0x4E)
    {
        UInt8 ccount;
        pSaveLoadGame->LoadGameData(&ccount, 1);
        icount = ccount;
    }
    for (UInt32 i = 0; i < icount; ++i)
    {
        DetectionState* pdetectionState = new DetectionState;
        UInt32 iactorID;
        pSaveLoadGame->LoadNumericID(&iactorID, 4);
        pSaveLoadGame->LoadGameData(&pdetectionState->eDetectionLevel, 4);
        pSaveLoadGame->LoadGameData(&pdetectionState->bLineofSight, 1);
        pSaveLoadGame->LoadGameData(&pdetectionState->iLevel, 4);
        pdetectionState->pActor = (Actor*)iactorID;
        pDetectedActorList->AddHead(pdetectionState);
    }
    if (pmob == pPlayer)
    {
        for (BSSimpleList<DetectionState*>* plist = pDetectedActorList; plist && plist->m_item; plist = plist->m_pkNext)
            delete plist->m_item;
        pDetectedActorList->RemoveAll();
    }
    pAnimSeq = 0;
    if (aiFlags & CHANGE_REFR_ANIMATION)
    {
        char csequenceIndex;
        pSaveLoadGame->LoadGameData(&csequenceIndex, 1);
        if ((UInt8)csequenceIndex == 0xFF)
            this->pAnimSeq = 0;
        else
            this->pAnimSeq = (BSAnimGroupSequence*)(csequenceIndex + 5);
    }
    else if (pSaveLoadGame->GetCurrentVersion() < 0x1C && ((TESObjectREFR*)pmob)->IsActor())
        pSaveLoadGame->AdvanceBuffer(1);
    UInt16 isize;
    pSaveLoadGame->LoadGameData(&isize, 2);
    if (isize)
        pSaveLoadGame->QueueCharControllerLoad(pmob, isize);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5A)
    {
        for (UInt32 i = 0; i < 5; i++)
        {
            UInt32 itargetID;
            pSaveLoadGame->LoadNumericID(&itargetID, 4);
            pSaveLoadGame->LoadGameData(&HeadTrackingTargetFlags[i], 1);
            HeadTrackingTargets[i] = (TESObjectREFR*)itargetID;
        }
        UInt32 ilastTargetID;
        pSaveLoadGame->LoadNumericID(&ilastTargetID, 4);
        pLastTarget = (TESObjectREFR*)ilastTargetID;
        pSaveLoadGame->LoadGameData(&bForceRotate, 1);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5D)
    {
        pSaveLoadGame->LoadGameData(&fDetectionModifer, 4);
        pSaveLoadGame->LoadGameData(&fDetectionModifierTimer, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6A)
    {
        UInt32 idialogTargetID;
        pSaveLoadGame->LoadNumericID(&idialogTargetID, 4);
        pDialogTarget = (Actor*)idialogTargetID;
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
    {
        pSaveLoadGame->LoadGameData(&bCheckDeadTalk, 1);
        pSaveLoadGame->LoadGameData(&fDelayTimer, 4);
        pSaveLoadGame->LoadGameData(&fDistanceMoved, 4);
        pSaveLoadGame->LoadGameData(&fTurnTime, 4);
        pSaveLoadGame->LoadGameData(&cLastTurn, 1);
        pSaveLoadGame->LoadGameData(&cLastTurnDir, 1);
        pSaveLoadGame->LoadGameData(&fEvaluateAquireTimer, 4);
        pSaveLoadGame->LoadGameData(&fVoiceTimer, 4);
        pSaveLoadGame->LoadGameData(&cLastTurn, 1);
        if (pSaveLoadGame->GetCurrentVersion() < 0x7D)
        {
            UInt32 ilastDefaultTargetID;
            for (UInt32 i = 5; i; i--)
                pSaveLoadGame->LoadNumericID(&ilastDefaultTargetID, 4);
        }
    }
    if (pmob && ((TESObjectREFR*)pmob)->IsActor() && fFadeDelayTimer > 0.0f && eFadeState != CombatController::POST_YIELD && eFadeState != CombatController::YIELD)
    {
        eFadeState = (FADE_STATE)2;
        if (fFadeAlpha <= 0.0f)
            fFadeAlpha = 1.0f;
    }
    if (pSaveLoadGame->UseSaveGameBlocks())
    {
        LoadFormHeader* pheader = pSaveLoadGame->GetCurrentlyLoadingFormHeader();
        uintptr_t icurrentBufferPosition = (uintptr_t)pSaveLoadGame->GetBufferPointer();
        if (pheader)
        {
            TESForm* pform = TESForm::GetFormByNumericID(pheader->iFormID);
            if (icurrentBufferPosition > iblockSize + istartBufferPosition)
            {
                Warning("LoadGame Buffer overrun of %i bytes in file %s on line %i.  Currently loading form is %08X %s with version %i and flags %08X",
                             (int)(icurrentBufferPosition - iblockSize - istartBufferPosition), ".\\AI\\HighProcess.cpp", OBLIVION_SRC_LINE(0x2C9C, 0x2C5D, 0x2C5D), pheader->iFormID,
                             pform->GetFormEditorID(), pheader->cVersion, pheader->iFlags);
                return;
            }
            if (icurrentBufferPosition < iblockSize + istartBufferPosition)
            {
                Warning("LoadGame Buffer underrun of %i bytes in file %s on line %i.  Currently loading form is %08X %s with version %i and flags %08X",
                             (int)(iblockSize - icurrentBufferPosition + istartBufferPosition), ".\\AI\\HighProcess.cpp", OBLIVION_SRC_LINE(0x2C9C, 0x2C5D, 0x2C5D), pheader->iFormID,
                             pform->GetFormEditorID(), pheader->cVersion, pheader->iFlags);
                return;
            }
        }
        else
        {
            blockSize = iblockSize;
            if (icurrentBufferPosition > istartBufferPosition + blockSize)
            {
                Warning("LoadGame Buffer overrun of %i bytes in file %s on line %i.  Current version is %i",
                             (int)(icurrentBufferPosition - istartBufferPosition - blockSize), ".\\AI\\HighProcess.cpp", OBLIVION_SRC_LINE(0x2C9C, 0x2C5D, 0x2C5D), pSaveLoadGame->GetCurrentVersion());
                return;
            }
            if (icurrentBufferPosition < istartBufferPosition + blockSize)
            {
                Warning("LoadGame Buffer underrun of %i bytes in file %s on line %i.  Current version is %i",
                             (int)(istartBufferPosition - icurrentBufferPosition + blockSize), ".\\AI\\HighProcess.cpp", OBLIVION_SRC_LINE(0x2C9C, 0x2C5D, 0x2C5D), pSaveLoadGame->GetCurrentVersion());
                return;
            }
        }
    }
}

#ifdef VIBLIVION_SDL
extern SettingT<INISettingCollection> iJoystickMoveFrontBack;
extern SettingT<INISettingCollection> iJoystickMoveLeftRight;
extern SettingT<INISettingCollection> fJoystickMoveFBMult;
extern SettingT<INISettingCollection> fJoystickMoveLRMult;
extern SettingT<INISettingCollection> bAnalogMovement;

// Points the player's animation velocity (x right, y forward) along the move stick, keeping its speed, and turns
// the body so the playing walk or run cycle faces that way.
static void SteerPlayerByStick(Animation* apAnim, NiPoint3& arVelocity)
{
    if (!bAnalogMovement.uValue.b || pPlayer->GetHorse() || pPlayer->IsDying())
        return;
    Controls* pcontrols = appMain->GetControls();
    float x = pcontrols->GetJoystickAxis(0, iJoystickMoveLeftRight.uValue.u) * fJoystickMoveLRMult.uValue.f;
    float y = -pcontrols->GetJoystickAxis(0, iJoystickMoveFrontBack.uValue.u) * fJoystickMoveFBMult.uValue.f;
    float stick = sqrtf(x * x + y * y);
    float speed = sqrtf(arVelocity.x * arVelocity.x + arVelocity.y * arVelocity.y);
    if (stick == 0.0f || speed == 0.0f)
        return;
    arVelocity.x = speed * x / stick;
    arVelocity.y = speed * y / stick;
    if (!apAnim || !pPlayer->Is3rdPerson())
        return;
    float cycle;   // heading of the cycle's own direction, clockwise from forward
    switch (TESAnimGroup::GetType(apAnim->GetGroup(AGS_LOWER_BODY)))
    {
    case ANIM_GROUP_MOVE_FORWARD: case ANIM_GROUP_FAST_FORWARD: cycle = 0.0f; break;
    case ANIM_GROUP_MOVE_RIGHT: case ANIM_GROUP_FAST_RIGHT: cycle = NI_HALF_PI; break;
    case ANIM_GROUP_MOVE_BACK: case ANIM_GROUP_FAST_BACK: cycle = NI_PI; break;
    case ANIM_GROUP_MOVE_LEFT: case ANIM_GROUP_FAST_LEFT: cycle = -NI_HALF_PI; break;
    default: return;
    }
    float turn = atan2f(x, y) - cycle;
    if (turn > NI_PI)
        turn -= NI_TWO_PI;
    else if (turn < -NI_PI)
        turn += NI_TWO_PI;
    NiAVObject* proot = pPlayer->Get3D() ? pPlayer->GetActorBone(pPlayer->Get3D(), "Bip01") : 0;
    if (proot)
    {
        NiMatrix3 kRotate;
        kRotate.MakeZRotation(turn);
        proot->SetRotate(kRotate);
    }
}
#endif

// Ragdoll body found under a skeleton root. Names unknown.

// Moves the actor by its animation velocity.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0063C730 XB1.2.1 0x823D9E50 PC1.2 0x0063C5F0 PC1.1 0x00625D60 PC1.0 0x00625F90 XB1.0 ?.
void HighProcess::Move(MobileObject* apRef, NiPoint3 aSideVec)
{
    if (pSaveLoadGame->GetLoading())
        return;
    if (((UInt8)(pSaveLoadGame->m_iSaveLoadStates >> 13) & 1) && pFaderManager->GetFaderAlpha(FADER_TO_BLACK) > 0.0f)
        return;
    NiPoint3 velocity = NiPoint3::ZERO;
    float frameTime = appTimer.GetSeconds();
    Animation* anim;
    if (apRef == pPlayer)
    {
        anim = pPlayer->GetAnimation(false);
        if (!pPlayer->Is3rdPerson())
        {
            Animation* firstPerson = pPlayer->GetAnimation(true);
            if (!anim || firstPerson->GetGroup((ANIM_GROUP_SECTION)AGS_LOWER_BODY) == anim->GetGroup(AGS_LOWER_BODY))
                anim = firstPerson;
        }
    }
    else
        anim = apRef->GetAnimation();
    if ((apRef->IsKnockedOut() && GetKnockState() != KNOCK_STATE_GET_UP) || apRef->IsDead(false) || bCurrentlyReanimating)
    {
        bhkBlendCollisionObject::SetBipTransform(apRef->m_spData3D, velocity, !apRef->IsDead(false));
        bhkCharacterController* controller = GetCharController();
        if (controller)
            controller->iFlags |= 0x1000;
        NiMatrix3 rotation;
        NiPoint3 kAngle = apRef->GetData()->Angle;
        rotation.MakeZRotation(kAngle.z);
        velocity = velocity * rotation;
    }
    else
    {
        if (anim)
        {
            if ((UInt8)(apRef->GetFormFlags() >> 4) & 1)
                anim->GetDelta(&velocity, apRef, true, 0);
            else
                anim->GetDelta(&velocity, apRef, false, 1);
        }
        bhkCharacterController* controller = GetCharController();
        if (controller)
        {
            bhkCharacterListener* pListener = controller;
            if (pListener && pListener->StuckToSomeone())
                velocity = NiPoint3::ZERO;
        }
        UInt16 flags = sMoveMode;
        if ((flags & 3) && (flags & 0xC) && !apRef->IsDying())
        {
            SInt32 action = GetAnimAction();
            if ((action < 0xB || action > 0xC) && velocity.y != 0.0f)
            {
                float ratio = appTimer.GetSeconds() * aSideVec.x;
                ratio = (float)(ratio / velocity.y * 0.7853981852531433f);
                if (this->sMoveMode & 4)
                {
                    float x = velocity.x;
                    velocity.x = (float)(x - (float)fabs((float)cos((float)(1.5707963705062866f - ratio)) * velocity.y));
                }
                else if (this->sMoveMode & 8)
                    velocity.x = (float)fabs((float)cos((float)(1.5707963705062866f - ratio)) * velocity.y) + velocity.x;
                velocity.y = (float)cos(ratio) * velocity.y;
            }
        }
    }
    if ((UInt8)(apRef->GetFormFlags() >> 4) & 1)
    {
        NiPoint3 newPos;
        newPos.x = apRef->GetData()->Location.x + velocity.x;
        newPos.y = apRef->GetData()->Location.y + velocity.y;
        newPos.z = apRef->GetData()->Location.z + velocity.z;
        if (!tes->GetInterior() && apRef != pPlayer)
            tes->GetLandHeight(newPos, newPos.z);
        apRef->SetPosition(newPos);
        return;
    }
#ifdef VIBLIVION_SDL
    if (apRef == pPlayer && !apRef->IsKnockedOut() && !apRef->IsDead(false) && !bCurrentlyReanimating)
        SteerPlayerByStick(anim, velocity);
#endif
    apRef->Move(frameTime, velocity, GetMoveMode());
    TESObjectCELL* cell = apRef->GetParentCell();
    if (!cell)
        return;
    if (!cell->GetInterior())
    {
        float height = 0.0f;
        NiPoint3 newPos = apRef->GetLocationOnReference();
        if (!cell->GetLand()->GetLandHeight(newPos, height))
            return;
        if (!(32.0f < height - newPos.z))
            return;
        newPos.z = height + 32.0f;
        apRef->SetPosition(newPos);
        return;
    }
    else
    {
        // The quad node keeps its world bound at 20.
        NiNode* quad = cell->QuadNodeChild(0, TESObjectCELL::QNC_STATIC);
        if (!quad || !apRef->IsActor())
            return;
        NiPoint3* current = (NiPoint3*)&apRef->GetLocationOnReference();
        NiPoint3 start = *current;
        NiBound bound = quad->GetWorldBound();
        NiPoint3 diff = bound.m_kCenter - start;
        if (!(diff.Length() > bound.m_fRadius))
            return;
        {
            NiPoint3 newPos = ((Actor*)apRef)->GetaPointOnThePathGrid(*current, cell, 0, 0, 0);
            if (newPos == start)
            {
                if (((Actor*)apRef)->HasEditorLocation() && ((Actor*)apRef)->GetEditorLocationInteriorCell() == cell)
                    newPos = ((Actor*)apRef)->GetaPointOnThePathGrid(((Actor*)apRef)->Actor::GetStartingLocation(), cell, 0, 0, 0);
                if (newPos == start && pPlayer->GetParentCell() == cell)
                    newPos = ((Actor*)apRef)->GetaPointOnThePathGrid(pPlayer->GetLocationOnReference(), cell, 0, 0, 0);
            }
            apRef->SetPosition(newPos);
        }
    }
}

// Fade speed of the debug health bar.
// GLOBAL PC1.2.1 0x00B14CCC XB1.2.1 ? PC1.2 0x00B14CCC PC1.1 0x00AFDA94 PC1.0 0x00AE4368 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fHealthBarFadeOutSpeed;
// Width of the debug health bar.
// GLOBAL PC1.2.1 0x00B14CB4 XB1.2.1 ? PC1.2 0x00B14CB4 PC1.1 0x00AFDA8C PC1.0 0x00AE4360 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fHealthBarWidth;
// Height of the debug health bar.
// GLOBAL PC1.2.1 0x00B14CBC XB1.2.1 ? PC1.2 0x00B14CBC PC1.1 0x00AFDA48 PC1.0 0x00AE431C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fHealthBarHeight;
// Time the debug health bar glows after a change.
// GLOBAL PC1.2.1 0x00B14CDC XB1.2.1 ? PC1.2 0x00B14CDC PC1.1 0x00AFDAAC PC1.0 0x00AE4380 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fHealthBarEmittanceFadeTime;
// Speed the debug health bar shrinks at.
// GLOBAL PC1.2.1 0x00B14CC4 XB1.2.1 ? PC1.2 0x00B14CC4 PC1.1 0x00AFDAA0 PC1.0 0x00AE4374 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fHealthBarSpeed;
// GLOBAL PC1.2.1 0x00B14CD4 XB1.2.1 ? PC1.2 0x00B14CD4 PC1.1 0x00AFDA6C PC1.0 0x00AE4340 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fHealthBarEmittanceTime;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00640020 XB1.2.1 0x823E03C8 PC1.2 0x0063FEE0 PC1.1 0x0062EFF0 PC1.0 0x0062F220 XB1.0 ?.
void HighProcess::UpdateHealthBar(Actor* apActor)
{
    fActorHealthPercentage = (float)(apActor->GetHealth() / (SInt32)apActor->GetActorBase(false)->GetHealth());
    bool bshowHealthBar = apActor->GetShowHealthBar();
    if (!bshowHealthBar)
    {
        if (!spHealthBarNode)
            return;
        float fdelta = fHealthBarAlphaValue - appTimer.GetSeconds() / fHealthBarFadeOutSpeed.uValue.f;
        fHealthBarAlphaValue = fdelta;
        if (fdelta < 0.0f)
        {
            this->spHealthBarNode->GetParent()->DetachChild(this->spHealthBarNode);
            spHealthBarNode = 0;
            return;
        }
    }
    else
    {
        this->fHealthBarAlphaValue += appTimer.GetSeconds() / fHealthBarFadeOutSpeed.uValue.f;
        if (this->fHealthBarAlphaValue > 1.0f)
            this->fHealthBarAlphaValue = 1.0f;
        if (!spHealthBarNode)
        {
            if (!apActor->Get3D())
                return;
            spHealthBarNode = new NiBillboardNode();
            spHealthBarNode->m_kLocal.m_Rotate.MakeRotation(1.5707964f, 1.0f, 0.0f, 0.0f);
            float z = (float)(apActor->GetHeight() + 2.0);
            spHealthBarNode->SetTranslate(NiPoint3(0.0f, 0.0f, z));
            spHealthBarNode->SetName("HealthBar");
            ((NiNode*)apActor->Get3D())->AttachChild(spHealthBarNode, true);
            NiPoint3* pvertices = (NiPoint3*)operator new(sizeof(NiPoint3) * 4);
            NiPoint2* ptextures = (NiPoint2*)operator new(sizeof(NiPoint2) * 4);
            NiColorA* pcolors = new NiColorA[4];
            UInt16* pvertOrder = (UInt16*)operator new(sizeof(UInt16) * 6);
            float fwidth = (float)(fHealthBarWidth.uValue.f * 0.5);
            float fheight = (float)(fHealthBarHeight.uValue.f * 0.5);
            pvertices[0] = NiPoint3(-fwidth, fheight, 0.0f);
            pvertices[1] = NiPoint3(-fwidth, -fheight, 0.0f);
            pvertices[2] = NiPoint3(fwidth, fheight, 0.0f);
            pvertices[3] = NiPoint3(fwidth, -fheight, 0.0f);
            ptextures[0] = NiPoint2(1.0f, 1.0f);
            ptextures[1] = NiPoint2(1.0f, 0.0f);
            ptextures[2] = NiPoint2(0.0f, 1.0f);
            ptextures[3] = NiPoint2(0.0f, 0.0f);
            pvertOrder[0] = 0;
            pvertOrder[1] = 1;
            pvertOrder[2] = 2;
            pvertOrder[3] = 2;
            pvertOrder[4] = 1;
            pvertOrder[5] = 3;
            for (int i = 0; 4 > i; i++)
                pcolors[i] = NiColorA::WHITE;
            NiAlphaProperty* palphaProp = new NiAlphaProperty();
            palphaProp->SetAlphaBlending(true);
            spHealthBarNode->AttachProperty(palphaProp);
            NiTriShape* ptri = new NiTriShape(4, pvertices, 0, pcolors, ptextures, 1, NiGeometryData::NBT_METHOD_NONE, 2, pvertOrder);
            ptri->GetModelData()->SetKeepFlags(5);
            spHealthBarNode->AttachChild(ptri, true);
            BSStringT<char> textureFilename;
            textureFilename.SPrintF("Data\\Textures\\Menus\\Misc\\HealthBar3DBW.dds");
            ptri->SetName(textureFilename.m_data);
            NiSourceTexture* ptexture = NiSourceTexture::Create(textureFilename.m_data, NiSourceTexture::ms_kDefaultPrefs, true);
            NiTexturingProperty* ptextureProp = new NiTexturingProperty();
            ptextureProp->SetBaseTexture(ptexture);
            ptri->AttachProperty(ptextureProp);
            NiMaterialProperty* pmaterial = new NiMaterialProperty();
            pmaterial->m_emit = NiColor::WHITE;
            ++pmaterial->m_uiRevID;
            pmaterial->m_amb = NiColor::WHITE;
            ++pmaterial->m_uiRevID;
            pmaterial->m_diff = NiColor::WHITE;
            ++pmaterial->m_uiRevID;
            ptri->AttachProperty(pmaterial);
            spHealthBarNode->UpdateEffects();
            spHealthBarNode->UpdateProperties();
            spHealthBarNode->Update(0.0f, false);
        }
    }
    NiNode* proot = spHealthBarNode;
    float fchaseX = (float)((this->fActorHealthPercentage - 0.5) * 2 * (-fHealthBarWidth.uValue.f * 0.5));
    NiTriShape* ptri = (NiTriShape*)proot->GetAt(0);
    NiPoint3* pvertices = ptri->GetModelData()->GetVertices();
    NiColorA* pcolors = ptri->GetModelData()->GetColors();
    NiProperty* pproperty = ptri->GetProperty(NiProperty::MATERIAL);
    NiMaterialProperty* pmaterial = (NiMaterialProperty*)pproperty;
    NiColor emittanceColor = NiColor::WHITE;
    NiColorA chaseColor;
    chaseColor.b = 0.0f;
    chaseColor.a = this->fHealthBarAlphaValue;
    if (0.5f < this->fActorHealthPercentage)
    {
        chaseColor.g = 1.0f;
        chaseColor.r = (float)(1.0f - (this->fActorHealthPercentage - 0.5) * 2);
    }
    else
    {
        chaseColor.r = 1.0f;
        chaseColor.g = this->fActorHealthPercentage * 2;
    }
    if (pmaterial && fHealthBarEmittanceValue > 0.0f)
    {
        float femittanceMult = apActor->GetAlphaMult() * pmaterial->GetAlpha();
        float value = fHealthBarEmittanceValue - fHealthBarFadeOutSpeed.uValue.f * appTimer.GetSeconds();
        this->fHealthBarEmittanceValue = value;
        if (0.0f > value)
            femittanceMult = 0.0f;
        else if (fHealthBarEmittanceFadeTime.uValue.f > value)
            femittanceMult = value / fHealthBarEmittanceFadeTime.uValue.f * femittanceMult;
        emittanceColor.r = femittanceMult * chaseColor.r;
        emittanceColor.g = femittanceMult * chaseColor.g;
        emittanceColor.b = (float)(femittanceMult * 0.0);
        if (pmaterial->GetEmittance() != emittanceColor)
        {
            pmaterial->m_emit = emittanceColor;
            ++pmaterial->m_uiRevID;
        }
    }
    if (*pcolors != chaseColor)
    {
        for (int i = 0; i < 4; i++)
            pcolors[i] = chaseColor;
        ptri->GetModelData()->MarkAsChanged(4);
    }
    if (fchaseX != pvertices[0].x)
    {
        float diff = fchaseX - pvertices[0].x;
        float fanimDelta = fHealthBarSpeed.uValue.f * appTimer.GetSeconds();
        if (fanimDelta > (float)fabs(diff))
        {
            pvertices[0].x = fchaseX;
            pvertices[1].x = fchaseX;
        }
        else if (diff > 0.0f)
        {
            pvertices[0].x += fanimDelta;
            pvertices[1].x += fanimDelta;
        }
        else
        {
            pvertices[0].x -= fanimDelta;
            pvertices[1].x -= fanimDelta;
        }
        this->fHealthBarEmittanceValue = fHealthBarEmittanceTime.uValue.f;
        ptri->GetModelData()->MarkAsChanged(1);
    }
}

// Set while references near an actor are collected.
// GLOBAL PC1.2.1 0x00B3B934 XB1.2.1 ? PC1.2 0x00B3B934 PC1.1 0x00AFDA43 PC1.0 0x00AE4317 XB1.0 ?. Name src: OR PDB
bool bObjectOnlyflag;
// GLOBAL PC1.2.1 0x00B368E8 XB1.2.1 0x82A718B4 PC1.2 0x00B368E8 PC1.1 0x00AF5E48 PC1.0 0x00ADCC18 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIAcquireObjectDistance;
// GLOBAL PC1.2.1 0x00B368F0 XB1.2.1 ? PC1.2 0x00B368F0 PC1.1 0x00AF5D68 PC1.0 0x00ADCF10 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversation;
// GLOBAL PC1.2.1 0x00B368F8 XB1.2.1 ? PC1.2 0x00B368F8 PC1.1 0x00AF5C90 PC1.0 0x00ADCE78 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversationInterior;
// GLOBAL PC1.2.1 0x00B36AA8 XB1.2.1 ? PC1.2 0x00B36AA8 PC1.1 0x00AF5FBC PC1.0 0x00ADD068 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAItalktosameNPCtimer;
// Name & args src: OR PDB. GLOBAL PC1.2.1 0x00B36900 XB1.2.1 ? PC1.2 0x00B36900 PC1.1 0x00AF5B00 PC1.0 0x00ADCED8 XB1.0 ?
extern SettingT<GameSettingCollection> fAISocialchanceForConversation;
// GLOBAL PC1.2.1 0x00B36908 XB1.2.1 ? PC1.2 0x00B36908 PC1.1 0x00AF5A74 PC1.0 0x00ADCCD0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAISocialchanceForConversationInterior;
// GLOBAL PC1.2.1 0x00B36AB0 XB1.2.1 ? PC1.2 0x00B36AB0 PC1.1 0x00AF5E78 PC1.0 0x00ADD040 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAItalktoNPCtimer;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062DA10 XB1.2.1 0x823C8080 PC1.2 0x0062D870 PC1.1 0x0061EA10 PC1.0 0x0061EC40 XB1.0 ?.
void HighProcess::ProcessEat(Actor* apActor)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    UInt32 packageHome = (UInt32)(uintptr_t)pPack;
    if (!GetCurrentActionComplete() && apActor->IsNpc())
    {
        ItemChange* pfood = apActor->GetBestFoodItem();
        if (pfood)
        {
            if (!pPack->IsActorAtLocation(apActor, false, -1.0f) && !pCurrentFurniture)
            {
                SetProcedureIndexRunning(0);
                return;
            }
            if (!GetSitSleepState() && !this->pCurrentFurniture && RefListChairBed.IsEmpty())
                MiddleHighProcess::FindBedChairs(apActor, 1);
            if (!(GetSitSleepState() == SIT_SLEEP_IS_SITTING))
            {
                if (!pCurrentFurniture)
                {
                    BSSimpleList<TESObjectREFR*>* list = &this->RefListChairBed;
                    if (list->CountItems())
                    {
                        this->pCurrentFurniture = (TESObjectREFR*)list->m_item;
                        while (this->pCurrentFurniture && !((TESObjectREFR*)this->pCurrentFurniture)->HasFreeMarker())
                        {
                            list->Remove((TESObjectREFR*)this->pCurrentFurniture);
                            this->pCurrentFurniture = (TESObjectREFR*)list->m_item;
                        }
                        if (this->pCurrentFurniture && !((TESObjectREFR*)this->pCurrentFurniture)->GetOwner())
                        {
                            SInt32 count = list->CountItems();
                            SInt32 index = Random() % count;
                            if (index >= count)
                                index = count;
                            BSSimpleList<TESObjectREFR*>* node = list;
                            if (index > 0)
                            {
                                do
                                    node = node->m_pkNext;
                                while (--index);
                            }
                            this->pCurrentFurniture = (TESObjectREFR*)node->m_item;
                        }
                    }
                }
                SetTarget((TESObjectREFR*)this->pCurrentFurniture);
                Animation* panim = apActor->GetAnimation();
                if (this->pCurrentFurniture && (!panim || panim->SpecialIdleDonePlaying()))
                    ProcessActivate(apActor, false);
                if (!this->pCurrentFurniture && this->RefListChairBed.IsEmpty())
                {
                    ExtraDataList* pextra = 0;
                    if (pfood->pExtraObjectList)
                        pextra = pfood->pExtraObjectList->m_item;
                    pItemBeingUsed = (TESBoundObject*)pfood->GetContainerObject();
                    apActor->EquipObject(pfood->GetContainerObject(), 1, pextra, 1, 0);
                    SetCurrentActionComplete(1);
                    this->RefListChairBed.RemoveAll();
                    SetIdleTimer(0.0f);
                }
                if (DidPathingFail())
                {
                    this->pCurrentFurniture = 0;
                    (&FurnitureMarker)->SetHeading(0.0f);
                    FurnitureMarker.cNumber = 0;
                    FurnitureMarker.Position = NiPoint3::ZERO;
                    EndMoveMessage(apActor);
                    SetIdleTimer(0.0f);
                }
            }
            else
            {
                Animation* panim = apActor->GetAnimation();
                pItemBeingUsed = (TESBoundObject*)pfood->GetContainerObject();
                ExtraDataList* pextra = 0;
                if (pfood->pExtraObjectList)
                    pextra = pfood->pExtraObjectList->m_item;
                if (!panim || panim->SpecialIdleDonePlaying())
                    apActor->Eat(pfood->GetContainerObject(), pextra, 1);
                SetCurrentActionComplete(1);
                RefListChairBed.RemoveAll();
                SetIdleTimer(0.0f);
            }
            if (GetMoveMode() & 0x400)
                SetMoveMode(0x400, false);
            return;
        }
        if (pTarget)
        {
            ProcessAquire(apActor);
            return;
        }
        BSSimpleList<ObjectstoAquire*>* plist = &ObjectList;
        if (!plist->IsEmpty())
        {
            pAquireObject = (ObjectstoAquire*)plist->m_item;
            pAquireObject->iamount = 1;
            plist->Remove((ObjectstoAquire*)pAquireObject);
            TESObjectREFR* pitemref = pAquireObject->pRef;
            if (pAquireObject->eType == 2)
            {
                if (pitemref->IsActor())
                {
                    SetTarget(pAquireObject->pRef);
                    return;
                }
                TESForm* pownerform = pAquireObject->pRef->GetOwner();
                if (pownerform && pownerform->GetFormType() == NPC__ID)
                    SetTarget(g_processManager.GetActorRefInHigh((TESNPC*)pownerform));
                return;
            }
            SetTarget(pitemref);
            return;
        }
        TESObjectCELL* pCell = pPack->GetLocationCell(apActor);
        NiPoint3 pointB = apActor->GetLocationOnReference();
        if (!pCell)
            pCell = apActor->GetParentCell();
        bObjectOnlyflag = true;
        eFormType = POTYPE_FOOD;
        pObjecttoAquire = 0;
        float fdist;
        if (pCell->GetInterior())
            fdist = 3.402823466e+38F;
        else
            fdist = *fAIAcquireObjectDistance.GetFloatPtr();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pDataHandler->EnumReferencesCloseToPoint(pCell, pointB, (float)(fdist * 0.5f), pPack->GetLocationCoord(apActor), fdist,
#else
        pDataHandler->EnumReferencesCloseToPoint(pCell, pointB, (float)(fdist * 0.5), pPack->GetLocationCoord(apActor), fdist,
#endif
                                   EvaluateReferenceforAquire, (intptr_t)apActor);
        bObjectOnlyflag = false;
        eFormType = POTYPE_NONE;
        EvaluateOrderAquireList(apActor);
        if (plist->IsEmpty())
        {
            EndMoveMessage(apActor);
            fEvaluateAquireTimer = 20.0f;
            AddToProcedureIndexRunning(apActor, 1);
        }
        return;
    }
    TESObjectREFR* target = pPack->GetLocationReference(apActor);
    if (!apActor->IsNpc() && target && !target->GetDelete() && target->GetObjectReference()->GetFormType() == INGR_ID)
    {
        apActor->PickUpObject(target, 1, 0);
        pItemBeingUsed = target->GetObjectReference();
        apActor->Eat(target->GetObjectReference(), target->GetExtra(), 1);
        FreeUpSpecialIdle(apActor);
    }
    if (!apActor->GetAnimation() || !apActor->GetAnimation()->SpecialIdleDonePlaying())
        return;
    if (GetIdleTimer() <= 0.0f)
    {
        TESIdleManager::SetUsedItem(pItemBeingUsed);
        SetupSpecialIdle(apActor);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float ftime = (float)(Random() % 5000 * 0.001f + 1.0f);
#else
        float ftime = (float)(Random() % 5000 * 0.001f + 1.0);
#endif
        SetIdleTimer(ftime);
        TESIdleManager::SetUsedItem(0);
        return;
    }
    float idle = GetIdleTimer();
    SetIdleTimer(idle - appTimer.GetSeconds());
    bCheckDeadTalk = 0;
    for (BSSimpleList<DetectionState*>* node = pDetectedActorList; node; node = node->m_pkNext)
    {
        DetectionState* pstate = node->m_item;
        if (!pstate)
            return;
        Actor* ptalkactor = pstate->pActor;
        if (pstate->eDetectionLevel != DETECTION_SEEN)
            continue;
        if (ptalkactor->IsDead(false) || ptalkactor == apActor || ptalkactor == pPlayer || !ptalkactor->IsNPC())
            continue;
        float fdist = 200.0f;
        float fsocialdistance = *fAISocialRadiusToTriggerConversation.GetFloatPtr();
        if (apActor->GetParentCell()->GetInterior())
            fsocialdistance = *fAISocialRadiusToTriggerConversationInterior.GetFloatPtr();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (fsocialdistance < 200.0f)
#else
        if (fsocialdistance < 200.0)
#endif
            fdist = *fAISocialRadiusToTriggerConversation.GetFloatPtr();
        if (!(ptalkactor->GetDistanceFromReference(apActor, false) <= fdist))
            continue;
        if (!ptalkactor->ShouldTalkTo(apActor))
            continue;
        if (TempDetectList.IsEmpty())
            fDetectListTimer = *fAItalktosameNPCtimer.GetFloatPtr();
        else
            this->fDetectListTimer -= appTimer.GetSeconds();
        if (this->fDetectListTimer <= 0.0f)
            this->TempDetectList.RemoveAll();
        SInt32 rnone = Random();
        rnone %= 100;
        if (this->TempDetectList.IsInList(ptalkactor))
            continue;
        float threshold = *fAISocialchanceForConversation.GetFloatPtr();
        if (apActor->GetParentCell()->GetInterior())
            threshold = *fAISocialchanceForConversationInterior.GetFloatPtr();
        if ((float)rnone < threshold)
        {
            this->TempDetectList.AddHead(ptalkactor);
            ptalkactor->GetCurrentAIProcess()->AddTalkedtoActor(apActor);
            if (!ptalkactor->IsNpc() || ptalkactor->IsParalyzed() || ptalkactor->IsSleeping() || ptalkactor->GetLifeState() == ACTOR_LIFE_STATE_UNCONSCIOUS
                || !ptalkactor->ShouldTalkTo(apActor) || !ptalkactor->GetCurrentAIProcess() || ptalkactor->GetCurrentAIProcess()->GetGreetingFlag() || ptalkactor == pPlayer
                || ptalkactor->IsDead(false) || !ptalkactor->Get3D() || !ptalkactor->pCurrentProcess
                || (ptalkactor->pCurrentProcess->pCurrentPackage && ptalkactor->pCurrentProcess->pCurrentPackage->IsInterruptPackage()))
                return;
            bool bsuccess = apActor->InitiateDialogue(ptalkactor, false, 0);
            fDelayTimer = 0.0f;
            SetIdleTimer(0.0f);
            fTalkTimer = *fAItalktoNPCtimer.GetFloatPtr();
            if (bsuccess)
            {
                if (!ptalkactor->GetCurrentPackage() || !(ptalkactor->GetCurrentPackage()->PackData.iPackFlags & 0x1000 ? true : false))
                {
                    if (((LowProcess*)ptalkactor->GetCurrentAIProcess())->pCurrentPackage && !((LowProcess*)ptalkactor->GetCurrentAIProcess())->pCurrentPackage->GetIsCreated())
                    {
                        LowProcess* process = (LowProcess*)ptalkactor->GetCurrentAIProcess();
                        ptalkactor->GetExtra()->SetPackageExtra(process->pCurrentPackage, process->iCurrentProcedureIndex, process->GetTarget(),
                                                         process->GetCurrentActionComplete(), process->IsTargetActivated());
                    }
                    ptalkactor->PutCreatedPackage(apActor->GetCurrentPackage(), 0, 1);
                    ptalkactor->GetCurrentAIProcess()->AddToProcedureIndexRunning(apActor, 1);
                }
            }
            this->fDelayTimer = 0.0f;
            return;
        }
    }
}

// GLOBAL PC1.2.1 0x00B37028 XB1.2.1 ? PC1.2 0x00B37028 PC1.1 0x00AF6008 PC1.0 0x00ADD190 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFleeDistanceExterior;
// GLOBAL PC1.2.1 0x00B37030 XB1.2.1 ? PC1.2 0x00B37030 PC1.1 0x00AF620C PC1.0 0x00ADD394 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFleeDistanceInterior;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00634F60 XB1.2.1 0x823C3AD0 PC1.2 0x00634E20 PC1.1 0x0061D2A0 PC1.0 0x0061D530 XB1.0 ?.
void HighProcess::ProcessFlee(Actor* apActor)
{
    if (GetCurrentPackageSpell())
    {
        if (GetCurrentPackageSpell()->IsLoaded())
        {
            apActor->CastSpell((MagicItem*)GetCurrentPackageSpell(), apActor ? static_cast<MagicTarget*>(apActor) : 0, 0);
            GetCurrentPackageSpell()->Unload(0);
            SetCurrentPackageSpell(0);
        }
        else
        {
            if (!GetCurrentPackageSpell()->IsLoading())
                GetCurrentPackageSpell()->Preload(0);
            return;
        }
    }
    FleePackage* pPack = 0;
    TESPackage* pbasepack = GetPackageThatIsRunning();
    if (pbasepack && pbasepack->GetPackType() == 0x10)
    {
        pPack = (FleePackage*)pbasepack;
        pPack->CheckForCombatStatusofList();
    }
    TESObjectREFR* pref = 0;
    bool interior = false;
    if (!apActor->GetCombatController() || apActor->GetCombatController()->GetStrategy() != CombatController::SWIM_FLEE)
    {
        bool bDone = !pPack || pPack->IsFleeListEmpty()
            || (pPack->ShouldShutDown()
                && !AiFormulas::WantsEngageCombat(apActor->GetDisposition(pPlayer), 0, apActor->GetActorValue(ActorValue::AGGRESSION),
                                                  apActor->GetDistanceFromReference(pPlayer, false), 0, apActor->IsCreature(), 0, 100));
        if (bDone)
        {
            AddToProcedureIndexRunning(apActor, 1);
            return;
        }
    }
    if (apActor->IsOverEncumbered())
    {
        pPack->bFleeSucceeded = 0;
        pPack->ModFleeTimer(-pPack->GetFleeTimer());
        return;
    }
    if (pPack && pPack->GetPackageTarget() && pPack->GetPackageTarget()->GetTargReference())
        pref = pPack->GetPackageTarget()->GetTargReference();
    if (pPack->busehorse && apActor->GetSitSleepState() != SIT_SLEEP_IS_SITTING)
    {
        MountTheHorse(apActor);
        return;
    }
    TESForm* pDoor = pPack->GetTeleportDoor();
    TESObjectCELL* pcell = apActor->GetParentCell();
    TESWorldSpace* pworld = apActor->GetWorldSpace();
    float fFleetime = pPack->GetFleeTimer();
    Actor* pactor = pPack->GetClosesActor(apActor);
    if (!pactor && pref && pref->IsActor())
        pactor = (Actor*)pref;
    bool bknows = pPack->GetKnowsTarget();
    NiPoint3 point = pPack->GetFleePoint();
    bool expired = false;
    if (!pactor)
        return;
    {
        PathHigh* ppath;
        if (apActor->GetCurrentAIProcess() && (ppath = apActor->GetCurrentAIProcess()->GetPathSystemHigh()) != 0 && ppath->GetBadPath())
        {
            apActor->SetMovementComplete(1);
            pPack->pActorRunTo = 0;
            pPack->pTeleportDoor = 0;
            pPack->PickRandomFleePoint(apActor);
            ((PathHigh*)ppath)->SetBadPath(0);
            SetupPathFinding(apActor, pPack->GetFleePoint(), pcell, pworld);
            return;
        }
    }
    if (pcell)
    {
        float closestDistance = 3.402823466e+38F;
        if (pref && !pref->IsDead(false) && !((pref->GetFormFlags() >> 11) & 1))
            closestDistance = apActor->GetDistanceFromReference(pactor, false);
        float fradius;
        if (pcell->GetInterior())
        {
            fradius = *fFleeDistanceInterior.GetFloatPtr();
            interior = true;
        }
        else
            fradius = *fFleeDistanceExterior.GetFloatPtr();
        Actor* guard = (Actor*)pPack->pActorRunTo;
        if (guard && (guard->IsInCombat(true) || guard->IsDead(false) || ((guard->GetFormFlags() >> 11) & 1) || !guard->CanMove()))
        {
            guard = 0;
            pPack->pActorRunTo = 0;
        }
        pDoor = pPack->GetTeleportDoor();
        if ((closestDistance < fradius && !pDoor && !guard) || (!bknows && fFleetime == 0.0f && pPack->bevaluatepoint))
        {
            if (fEssentialDownTimer <= 0.0f)
            {
                fEssentialDownTimer = 20.0f;
                expired = true;
            }
            else
                fEssentialDownTimer -= appTimer.GetSeconds();
            if (!pPack->bevaluatepoint)
            {
                apActor->EndInterruptPackage();
                return;
            }
            if (apActor->GetCrimeGold() == 0.0f)
                pPack->FindGuardFriend(apActor);
            guard = (Actor*)pPack->pActorRunTo;
            if (guard == pPlayer)
                pPack->pActorRunTo = 0;
            else if (guard)
            {
                point = guard->GetLocationOnReference();
                pcell = guard->GetParentCell();
                pworld = guard->GetWorldSpace();
            }
            if (!guard || guard == pPlayer)
            {
                if (interior)
                    point = pPack->CalculateFleePointInterior(apActor, pactor, expired);
                else
                    point = pPack->CalculateFleePointExterior(apActor, pactor, expired);
            }
            if (bCompleteMovement && !SetupPathFinding(apActor, point, pcell, pworld))
                return;
            pDoor = pPack->GetTeleportDoor();
            pPack->bFleeSucceeded = 0;
            pPack->ModFleeTimer(-pPack->GetFleeTimer());
        }
        else if (!pPack->bevaluatepoint)
        {
            PackageLocation* plocation = pPack->GetPackageLocation();
            if (plocation->GetLocType() == PLT_CELL)
                pcell = plocation->GetLocCell();
            else if (!plocation->GetLocType())
            {
                TESObjectREFR* pRef = plocation->GetLocReference();
                point = pRef->GetLocationOnReference();
                pcell = pRef->GetParentCell();
                pworld = pRef->GetWorldSpace();
            }
        }
        else if (guard)
        {
            point = guard->GetLocationOnReference();
            pcell = guard->GetParentCell();
            pworld = guard->GetWorldSpace();
        }
        else if (pDoor)
        {
            if (((TESObjectREFR*)pDoor)->GetTeleport())
                point = ((DoorTeleportData*)((DoorTeleportData*)((TESObjectREFR*)pDoor)->GetTeleport())
                                     ->GetLinkedDoor()->GetTeleport())->GetTeleportPosition();
            else
                point = ((TESObjectREFR*)pDoor)->GetLocationOnReference();
        }
        else
            point = pPack->GetFleePoint();
    }
    if (this->bCompleteMovement)
    {
        Actor* guard = (Actor*)pPack->pActorRunTo;
        if (guard == pPlayer)
        {
            guard = 0;
            pPack->pActorRunTo = 0;
        }
        TESObjectREFR* pRef = (TESObjectREFR*)pPack->GetTeleportDoor();
        NiPoint3 finalPoint;
        TESWorldSpace* targetWorld;
        if (pRef)
        {
            float fDistance = 10000.0f;
            DoorTeleportData* pteleportData = (DoorTeleportData*)pRef->GetTeleport();
            if (pteleportData)
            {
                float fdistToTeleportMarker = (((DoorTeleportData*)pteleportData->GetLinkedDoor()->GetTeleport())->GetTeleportPosition()
                                                  - apActor->GetLocationOnReference()).Length();
                fDistance = fdistToTeleportMarker;
            }
            fDistance = apActor->GetDistanceFromReference(pRef, false) <= fDistance ? apActor->GetDistanceFromReference(pRef, false) : fDistance;
            if (160.0f > fDistance)
            {
                FreeUpSpecialIdle(apActor);
                pPack->pTeleportDoor = 0;
                pRef->Activate(apActor, 0, 0, 1);
                fEssentialDownTimer = 20.0f;
                return;
            }
            const NiPoint3* pos;
            if (pteleportData)
                pos = &((DoorTeleportData*)pteleportData->GetLinkedDoor()->GetTeleport())->GetTeleportPosition();
            else
                pos = (NiPoint3*)&pRef->GetLocationOnReference();
            finalPoint = *pos;
            pcell = pRef->GetParentCell();
            targetWorld = pRef->GetWorldSpace();
        }
        else if (guard && apActor->GetDistanceFromReference(guard, false) > 160.0f)
        {
            finalPoint = guard->GetLocationOnReference();
            pcell = guard->GetParentCell();
            targetWorld = guard->GetWorldSpace();
            if (apActor->GetParentCell() != pcell)
                apActor->GetWorldSpace();
        }
        else
        {
            Animation* panim = apActor->GetAnimation();
            if (panim && panim->SpecialIdleDonePlaying())
                SetupSpecialIdle(apActor);
            pPack->bFleeSucceeded = 1;
            pPack->ModFleeTimer(appTimer.GetSeconds());
            return;
        }
        if (!SetupPathFinding(apActor, finalPoint, pcell, targetWorld))
            pPack->pActorRunTo = 0;
        return;
    }
    Animation* panim = apActor->GetAnimation();
    if (panim && !panim->SpecialIdleDonePlaying())
        FreeUpSpecialIdle(apActor);
    SetActorsAnimation(apActor, 0x201);
    MoveActorTowardsGoal(apActor, point, pcell, pworld, pDoor ? 60.0f : 20.0f);
    if (pPathSystem && pPathSystem->GetPathingFailed())
        EndMoveMessage(apActor);
}

// GLOBAL PC1.2.1 0x00B36CC8 XB1.2.1 ? PC1.2 0x00B36CC8 PC1.1 0x00AF5C4C PC1.0 0x00ADCE38 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIIdleAnimationDistance;
// Seconds between idle animations for an energy level.
// GLOBAL PC1.2.1 0x00B36988 XB1.2.1 ? PC1.2 0x00B36988 PC1.1 0x00AF5E08 PC1.0 0x00ADCEF0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIEnergyLevelMult;
// GLOBAL PC1.2.1 0x00B36980 XB1.2.1 ? PC1.2 0x00B36980 PC1.1 0x00AF59D8 PC1.0 0x00ADCC78 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIEnergyLevelBase;
// GLOBAL PC1.2.1 0x00B36998 XB1.2.1 ? PC1.2 0x00B36998 PC1.1 0x00AF5E80 PC1.0 0x00ADD028 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIIdleWaitTime;
namespace AiFormulas { float ComputeTimeTillNextIdle(SInt32 aiEngergyLevel); }
// Counts down to the next idle animation.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00634DB0 XB1.2.1 0x823C1600 PC1.2 0x00634C70 PC1.1 0x0061C390 PC1.0 0x0061C620 XB1.0 ?.
void HighProcess::RandomlyPlaySpecialIdles(Actor* apActor)
{
    if (apActor->GetDistanceFromReference(pPlayer, false) > fAIIdleAnimationDistance.uValue.f)
        return;
    TESPackage* pPack = GetPackageThatIsRunning();

    Animation* panim = apActor->GetAnimation();
    if (!panim || !panim->SpecialIdleDonePlaying() || apActor->IsEating() || apActor->IsSleeping() || apActor->IsParalyzed())
        return;
    BSAnimGroupSequence* sequence = (BSAnimGroupSequence*)panim->GetCurrentSequence(AGS_LOWER_BODY);
    if (!sequence || !sequence->GetAnimGroup()->IsIdleAnim())
    {
        if (apActor == pPlayer || !pPack)
            return;
        SInt32 procIndex = pPack->ePROCEDURE_TYPE;
        if (procIndex == -1 || Procedure_Action[procIndex][GetProcedureIndexPackingRunning()] != 1)
            return;
    }

    float ftime = GetIdleTimer();
    if (ftime < 0.0f && AiFormulas::ComputeTimeTillNextIdle(apActor->GetActorBaseEnergyLevel()) != 0.0f)
    {
        SetupSpecialIdle(apActor);
        SetIdleTimer((float)(Random() % 5000 * 0.001f + AiFormulas::ComputeTimeTillNextIdle(apActor->GetActorBaseEnergyLevel())));
        return;
    }
    SetIdleTimer(ftime - appTimer.GetSeconds());
}

// GLOBAL PC1.2.1 0x00B36A88 XB1.2.1 ? PC1.2 0x00B36A88 PC1.1 0x00AF5D80 PC1.0 0x00ADCF20 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIMoveDistanceToRecalcFollowPath;
// GLOBAL PC1.2.1 0x00B36A90 XB1.2.1 ? PC1.2 0x00B36A90 PC1.1 0x00AF5C44 PC1.0 0x00ADCE60 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIPursueDistanceLineOfSight;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062CA80 XB1.2.1 0x823C6088 PC1.2 0x0062C800 PC1.1 0x00618240 PC1.0 0x00618370 XB1.0 ?.
void HighProcess::ProcessFollow(Actor* apActor, bool abflag, SInt32 aemovemode, bool abpursuit)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (pPack && (pPack->GetWaiting()))
        return;
    if (pPlayer->IsActorFollowingPlayer(apActor) && pPlayer->bOnElevator)
    {
        EndMoveMessage(apActor);
        return;
    }
    if (!pTarget)
    {
        if (apActor->IsInCombat(true) && apActor->GetCombatController())
            pTarget = apActor->GetCombatController()->GetTarget();
        else
            SetTargetForPackage(apActor);
        if (pTarget)
            lastSeenPostion = pTarget->GetLocationOnReference();
    }
    if (!pTarget)
    {
        if ((UInt8)abflag)
            AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    if (pTarget->GetDelete() || pTarget->GetDisabled())
    {
        if (pTarget->GetDelete())
            pPack->SetNeverRun(pTarget, true);
        if ((UInt8)abflag)
            AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    if (pTarget->IsDead(true))
    {
        pPack->SetNeverRun(pTarget, true);
        Actor* ptargactor = (Actor*)pTarget;
        apActor->InitiateDeadReaction(ptargactor);
        return;
    }
    Actor* ptargetActor = 0;
    if (pTarget->IsActor())
    {
        ptargetActor = (Actor*)pTarget;
        PathHigh* phighpath;
        if (ptargetActor && (phighpath = GetPathSystemHigh()) != 0 && phighpath->IsHighPathTargetOnly())
        {
            if (ptargetActor->IsSwimming())
            {
                if (!apActor->DoesSwim() || !apActor->IsAllowedToSwim())
                {
                    EndMoveMessage(apActor);
                    return;
                }
            }
            else if (apActor->SwimsOnly())
            {
                EndMoveMessage(apActor);
                return;
            }
        }
    }
    bool bcombatforce = false;
    if (pPack->GetIsCreated() && this->pCurrentPackage && this->pCurrentPackage->GetPCContinue() && this->pCurrentPackage->GetServicesEnabled()
        && apActor->GetParentCell() && apActor->GetParentCell()->IsActorCellOwner(apActor))
    {
        if (apActor->LineOfSight(0, pTarget, 1, 0, 0) || !GetDetectionState((Actor*)pTarget))
        {
            if (!bCompleteMovement)
                EndMoveMessage(apActor);
            NiPoint3 movedir = (*((NiPoint3*)&pPlayer->GetLocationOnReference()) - apActor->GetLocationOnReference());
            float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
            float fignore = 0.0f;
            float fangledif = PathHigh::GetActorAngleDelta(apActor, ftargetangle, fignore);
            float limit = (float)(iActorTurnDegree.uValue.i * 0.01745329238474369f);
            if (apActor->IsTurning())
                limit = (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369f);
            fangledif = (float)fabs(fangledif);
            if (fangledif > limit)
                PathHigh::RotateActor(apActor, ftargetangle, 1);
            else
                apActor->ClearMoveMode(0x30);
            return;
        }
        bcombatforce = true;
    }
    CombatController* pcombatController = apActor->GetCombatController();
    float fcurrentdistance = apActor->GetDistanceFromReference(pTarget, false);
    if (pPathSystem && !pPathSystem->IsLowPathTargetListEmpty() && apActor->GetWorldSpace() != pTarget->GetWorldSpace())
        fcurrentdistance = apActor->GetDistanceFromPoint(pPathSystem->GetCurrentLowTargetCoord());
    bool bmovingtarget = false;
    if (ptargetActor && ptargetActor != pPlayer && ptargetActor->IsMoving() && apActor->IsMoving())
        bmovingtarget = true;
    TESObjectREFR* ptarg = pTarget;
    SInt32 fdistance;
    if ((pPack->GetPackageTarget() && pPack->pPackTarg->GetTargType() && pTarget != pPlayer)
        || (fdistance = (SInt32)pPack->GetRadiusofPackage(apActor, 2)) < 1)
        fdistance = iAIDistanceRadiusMinLocation.uValue.i;
    if (pTarget && !(pPack->GetPackType() == 1 && pPack->GetPackageLocation() && pPack->pPackLoc->GetLocType() < PLT_CURRLOC
                     && pPack->IsActorAtLocation(apActor, false, -1.0f)))
    {
        float fdistancemoved = (this->lastSeenPostion - pTarget->GetLocationOnReference()).Length();
        NiPoint3 targetloc = pTarget->GetLocationOnReference();
        if (pcombatController)
        {
            float time = pcombatController->GetClampedCombatPosition();
            if (time > 0.0f)
            {
                NiPoint3 delta = pTarget->GetDeltaForAngle(time);
                delta.x = delta.x * 250.0f;
                delta.y = delta.y * 250.0f;
                delta.z = delta.z * 250.0f;
                targetloc = pTarget->GetLocationOnReference() + delta;
            }
        }
        bool closing = false;
        if (pcombatController && fcurrentdistance < *fAIMoveDistanceToRecalcFollowPath.GetFloatPtr())
        {
            PathHigh* phighpath = GetPathSystemHigh();
            if (!phighpath || phighpath->IsHighPathTargetListEmpty() || phighpath->IsHighPathTargetOnly())
            {
                if (pcombatController->IsTargetMovingAway() || !pcombatController->HasLineOfSight())
                {
                    closing = true;
                    fdistance = 0;
                }
            }
        }
        float frecalcDist = pPack->GetRadiusofPackage(apActor, 1) * 0.75f;
        if (*fAIMoveDistanceToRecalcFollowPath.GetFloatPtr() < frecalcDist)
            frecalcDist = *fAIMoveDistanceToRecalcFollowPath.GetFloatPtr();
        float flocationOffset = pcombatController ? 0.0f : frecalcDist;
        bool bbadpath = false;
        PathHigh* phighpath = GetPathSystemHigh();
        if (phighpath && phighpath->GetBadPath())
            bbadpath = true;
        bool bKeepPath = !bcombatforce && !closing && !(fdistancemoved > frecalcDist)
            && (PathHigh::IsActorAtPoint(apActor, pTarget->GetLocationOnReference(), (float)fdistance + flocationOffset, false)
                || !this->bCompleteMovement || bbadpath);
        if (!bKeepPath)
        {
            if (phighpath && bbadpath)
                phighpath->InitHighPathData();
            if ((UInt8)abpursuit)
            {
                if (fcurrentdistance > *fAIPursueDistanceLineOfSight.GetFloatPtr())
                {
                    if (!apActor->LineOfSight(0, pTarget, 1, 0, 0))
                    {
                        fPursueTimer = fPursueTimer + 1.0f;
                        if (this->fPursueTimer >= 30.0f)
                        {
                            if (apActor->IsInCombat(true))
                            {
                                if (pTarget && pTarget->IsActor() && pTarget)
                                    apActor->StopCombat((Actor*)pTarget);
                            }
                            else
                                AddToProcedureIndexRunning(apActor, 2);
                            this->fPursueTimer = 0.0f;
                            return;
                        }
                    }
                    else
                        this->fPursueTimer = 0.0f;
                }
                else
                    this->fPursueTimer = 0.0f;
            }
            if (apActor->IsInCombat(true) && pTarget != pPlayer
                && LengthCheck((NiPoint3*)&apActor->GetLocationOnReference(), pTarget->GetLocationOnReference(), 400.0f) < 0
                && apActor->LineOfSight(0, pTarget, 1, 0, 0))
            {
                if (!pPathSystem)
                    CreatePathSystem();
                PathHigh* ppathhigh = GetPathSystemHigh();
                if (ppathhigh)
                {
                    ppathhigh->ForceOnePointPath(pTarget->GetLocationOnReference());
                    this->bCompleteMovement = 0;
                }
            }
            else if (!SetupPathFinding(apActor, targetloc, pTarget->GetParentCell(), pTarget->GetWorldSpace()))
                return;
            lastSeenPostion = pTarget->GetLocationOnReference();
        }
        if (!this->bCompleteMovement)
        {
            if ((SInt32)aemovemode == -1)
            {
                bool bmustmove = false;
                if (pPack->GetPackType() == 15 || pPack->GetPackType() == 12)
                    bmustmove = true;
                SInt32 ipackdist = (SInt32)pPack->GetRadiusofPackage(apActor, 2);
                SetActorsAnimation(apActor, (pPack->GetIsCreated() && this->pCurrentPackage && this->pCurrentPackage->GetPCContinue()
                    && this->pCurrentPackage->GetServicesEnabled() && apActor->GetParentCell() && apActor->GetParentCell()->IsActorCellOwner(apActor))
                    ? 0x101 : CalculateMoveMode(apActor, fcurrentdistance, (float)ipackdist, (float)(ipackdist + ipackdist), bmustmove, 0));
            }
            else
                SetActorsAnimation(apActor, aemovemode);
            float stopRadius;
            if (bmovingtarget)
                stopRadius = 10.0f;
            else if (closing)
                stopRadius = (float)fdistance;
            else
                stopRadius = pPack->GetRadiusofPackage(apActor, 2);
            MoveActorTowardsGoal(apActor, targetloc, pTarget->GetParentCell(), pTarget->GetWorldSpace(), stopRadius);
        }
    }
    else if ((UInt8)abflag)
    {
        AddToProcedureIndexRunning(apActor, 1);
        if (pPack->GetIsCreated())
        {
            if (pRunOncePackage)
                this->pRunOncePackage = 0;
            else
                this->pCurrentPackage = 0;
            delete pPack;
            apActor->RemoveChange(CHANGE_ACTOR_NONSAVED_PACKAGE | CHANGE_ACTOR_INTERRUPT_PACKAGE);
            CheckforNewPackage(apActor, false);
            if (apActor->GetHorse() && !this->pCurrentPackage->GetHorseFlag())
            {
                if (!apActor->GetHorse()->IsMountPointClear())
                {
                    apActor->GetHorse()->InitiateClearMountPositionPackage();
                    fTalkTimer = 0.0f;
                }
                apActor->InitiateDisMountHorsePackage();
            }
            return;
        }
        if (!this->bCompleteMovement)
            EndMoveMessage(apActor);
    }
    fcurrentdistance = apActor->GetDistanceFromReference(ptarg, false);
    if (bmovingtarget)
    {
        fdistance -= 50;
        if (fdistance < 0)
            fdistance = 0;
    }
    if (!(fcurrentdistance <= (float)fdistance))
        return;
    if (pTarget == pPlayer && !apActor->LineOfSight(0, pTarget, 1, 0, 0))
        return;
    if (apActor->IsInCombat(true) && (!apActor->GetCombatController() || apActor->GetCombatController()->IsTargetMovingAway()))
        return;
    if (!this->bCompleteMovement)
    {
        HighProcess* pProcess = 0;
        if (apActor->GetCurrentAIProcess() && !apActor->GetCurrentAIProcess()->GetProcessLevel())
            pProcess = (HighProcess*)apActor->GetCurrentAIProcess();
        if (apActor->IsContinuingPackageforPC() && pProcess)
        {
            TESTopic* pTopic = TESTopic::GetTopic(DT_MISCELLANEOUS, 4);
            apActor->SetDialogueItemTarget(pPlayer);
            if (pTopic)
                pProcess->ProcessGreet(apActor, pTopic, 0, 0, 1);
            else if (GetGreetingFlag())
                pProcess->ProcessGreet(apActor, 0, 0, 0, 1);
        }
        apActor->EndMovement();
    }
    if (ptarg && bHeadTrack && !(apActor->GetCurrentAIProcess() && apActor->GetCurrentAIProcess()->GetSitSleepState()))
    {
        NiPoint3 movedir = (*((NiPoint3*)&ptarg->GetLocationOnReference()) - apActor->GetLocationOnReference());
        float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
        float fignore = 0.0f;
        float fangledif = PathHigh::GetActorAngleDelta(apActor, ftargetangle, fignore);
        float limit = (float)(iActorTurnDegree.uValue.i * 0.01745329238474369f);
        if (apActor->IsTurning())
            limit = (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369f);
        fangledif = (float)fabs(fangledif);
        if (fangledif > limit)
            PathHigh::RotateActor(apActor, ftargetangle, 1);
        else
            apActor->ClearMoveMode(0x30);
    }
}

// GLOBAL PC1.2.1 0x00B36A80 XB1.2.1 0x82A71A4C PC1.2 0x00B36A80 PC1.1 0x00AF5E68 PC1.0 0x00ADCCD8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer;
// GLOBAL PC1.2.1 0x00B15800 XB1.2.1 0x82A75108 PC1.2 0x00B15800 PC1.1 0x00AFE9AC PC1.0 0x00AE512C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bUseBackgroundPathing;

// Moves the actor next to a point within a radius.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00635D60 XB1.2.1 0x823C9768 PC1.2 0x00635C20 PC1.1 0x0061F6B0 PC1.0 0x0061F8E0 XB1.0 ?.
bool HighProcess::ComputeRandomPointOnPath(Actor* apActor, NiPoint3 aStartPoint, float afRadius, NiPoint3& aOutCoord)
{
    bool result = false;
    if (apActor)
    {
        NiPoint3 point = HighProcess::ComputeRandomPoint(aStartPoint, afRadius, 0.0f);
        aOutCoord = apActor->GetaPointOnThePathGrid(point, apActor->GetParentCell(), 1, 0, 0);
        if (aOutCoord != apActor->GetLocationOnReference())
            result = true;
    }
    return result;
}

// Runs the current package procedure.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool HighProcess::ProcessAquireOneHour(Actor* apActor, float afTimeDelta)
{
    if (GetSitSleepState() && !apActor->GetHorse())
        ProcessGetUpOneHour(apActor);
    LowProcess::ProcessAquire(apActor);
    return false;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0063BA30 XB1.2.1 0x823D6540 PC1.2 0x0063B8F0 PC1.1 0x00625140 PC1.0 0x00625370 XB1.0 ?.
void HighProcess::Update(MobileObject* apRef, float afTimeDelta)
{
    if (!apRef)
        return;
    bGreetingFlag = 0;
    fGreetingTimer = 0.0f;
    fTorchEvalTimer = -1.0f;
    appMain->GetAudioManager()->KillAllVoices();
    fDelayTimer = 0.0f;
    TESPackage* prunningPackage = GetPackageThatIsRunning();
    Actor* apActor = 0;
    if (apRef->IsActor())
        apActor = (Actor*)apRef;
    if (!apActor->IsDying())
        SetGreetingTimer(0.0f);
    else
    {
        apActor->DoDeathStuff();
        FinishDying(apActor);
    }
    pPlayer->ResetPlayerGreetFlag();
    bool bevalflag = true;
    bool ended = false;
    if (fScriptPackageEndTime != 0.0f)
    {
        float fhour = appCalendar.GetHour();
        fhour = fhour - fPackageStartTime;
        fhour = (float)fabs(fhour);
        fhour = fhour * 100.0f;
        if (fhour >= this->fScriptPackageEndTime)
        {
            fPackageEvalTimer = 0.0f;
            ended = true;
            AddToProcedureIndexRunning(apActor, 3);
            Script::SetActionFlag(prunningPackage, apActor->GetExtra(), 0x400);
            if (prunningPackage && prunningPackage->GetOncePerDay())
                apActor->GetExtra()->SetRunOnceExtraPackage(prunningPackage, appCalendar.GetDay());
        }
    }
    if (CheckforNewPackage(apActor, ended) && apActor->GetHorse() && !this->pCurrentPackage->GetHorseFlag())
    {
        if (!apActor->GetHorse()->IsMountPointClear())
        {
            apActor->GetHorse()->InitiateClearMountPositionPackage();
            fTalkTimer = 0.0f;
        }
        apActor->InitiateDisMountHorsePackage();
        return;
    }
    ResetTarget();
    prunningPackage = GetPackageThatIsRunning();
    if (prunningPackage && prunningPackage->ePROCEDURE_TYPE != PACKAGE_PROCEDURE_NONE)
    {
        do
        {
            prunningPackage = GetPackageThatIsRunning();
            if (!prunningPackage)
                break;
            SInt32 index = prunningPackage->ePROCEDURE_TYPE;
            switch (Procedure_Action[index][GetProcedureIndexPackingRunning()])
            {
            case 2:
                bevalflag = ProcessActivateOneHour(apActor, afTimeDelta);
                break;
            case 13:
            {
                if (!pTarget)
                    SetTargetForPackage(apActor);
                if (!pTarget)
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    continue;
                }
                if (prunningPackage->GetPackType() == 1)
                {
                    if (pPlayer->GetNumberOfFollowers() >= iNumberActorsAllowedToFollowPlayer.uValue.i)
                    {
                        bevalflag = false;
                        break;
                    }
                    AddToProcedureIndexRunning(apActor, 1);
                    continue;
                }
                if (pTarget->GetDelete() || pTarget->GetDisabled())
                {
                    if (pTarget->GetDelete())
                        prunningPackage->SetNeverRun(pTarget, true);
                    AddToProcedureIndexRunning(apActor, 1);
                    return;
                }
                if (pTarget->IsDead(true))
                {
                    prunningPackage->SetNeverRun(pTarget, true);
                    Actor* ptarget = (Actor*)pTarget;
                    apActor->InitiateDeadReaction(ptarget);
                    return;
                }
                float radius = (float)prunningPackage->GetLocationRadius();
                if (radius < 1.0f)
                    radius = 400.0f;
                if (!(apActor->GetDistanceFromReference(pTarget, false) <= radius))
                {
                    bevalflag = false;
                    break;
                }
                AddToProcedureIndexRunning(apActor, 1);
                break;
            }
            case 17:
                CreateFollowforEscort(apActor, prunningPackage, 1);
                AddToProcedureIndexRunning(apActor, 1);
                break;
            case 4:
                bevalflag = ProcessSleepOneHour(apActor, afTimeDelta);
                break;
            case 5:
                bevalflag = ProcessEatOneHour(apActor, afTimeDelta);
                break;
            case 6:
                if (GetSitSleepState() && !apActor->GetHorse())
                    ProcessGetUpOneHour(apActor);
                bevalflag = ProcessFollowOneHour(apActor, afTimeDelta, 1);
                break;
            case 7:
                if (GetSitSleepState() && !apActor->GetHorse())
                    ProcessGetUpOneHour(apActor);
                bevalflag = ProcessEscortOneHour(apActor, afTimeDelta);
                break;
            case 9:
                if (GetSitSleepState())
                    ProcessGetUpOneHour(apActor);
                bevalflag = ProcessCombatOneHour(apActor, afTimeDelta);
                break;
            case 22:
                ProcessGetUpOneHour(apActor);
                AddToProcedureIndexRunning(apActor, 1);
                break;
            case 0:
                if (prunningPackage->IsActorAtLocation(apActor, false, -1.0f))
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    PackageLocation* location = prunningPackage->pPackLoc;
                    if (location && location->GetLocType() == PLT_EDITORLOC && !DidPathingFail())
                    {
                        float ftargetangle = apActor->GetStartingAngle().z;
                        apActor->SetHeading(ftargetangle);
                    }
                    bevalflag = false;
                    break;
                }
                else
                {
                    TESObjectREFR* PackageLocationRef = 0;
                    if (prunningPackage->pPackLoc)
                        PackageLocationRef = prunningPackage->pPackLoc->GetLocReference();
                    if (pGenericLocation && !pRunOncePackage)
                        PackageLocationRef = (TESObjectREFR*)pGenericLocation;
                    if (GetSitSleepState() && !apActor->GetCurrentPackage()->IsActorAtLocation(apActor, false, -1.0f))
                        ProcessGetUpOneHour(apActor);
                    MoveActorTowardsGoalTimeDelta(apActor, prunningPackage->GetLocationCoord(apActor), prunningPackage->GetLocationCell(apActor), prunningPackage->GetLocationWorld(apActor), afTimeDelta,
                            prunningPackage->GetRadiusofPackage(apActor, 1));
                    if (!apActor->GetCurrentAIProcess()->GetProcessLevel() && prunningPackage->IsActorAtLocation(apActor, false, -1.0f))
                    {
                        if (!bLockedLocation)
                        {
                            if (prunningPackage->GetLockDoorsAtLocation())
                                pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f,
                                                           LowProcess::LockDoorsatLocation, (intptr_t)apActor);
                            bLockedLocation = 1;
                        }
                        if (prunningPackage->GetUnlockDoorsAtLocation())
                            pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f,
                                                       LowProcess::UnLockDoorsatLocation, (intptr_t)apActor);
                        AddToProcedureIndexRunning(apActor, 1);
                        if (((PackageLocationRef && PackageLocationRef->GetObjectReference() == pXMarkerHeading)
                            || (prunningPackage->pPackLoc && prunningPackage->pPackLoc->GetLocType() == PLT_EDITORLOC))
                            && !DidPathingFail())
                        {
                            float ftargetangle;
                            if (PackageLocationRef)
                                ftargetangle = PackageLocationRef->GetData()->Angle.z;
                            else
                                ftargetangle = apActor->GetStartingAngle().z;
                            apActor->SetHeading(ftargetangle);
                        }
                        else if (prunningPackage->GetLocationRadius())
                        {
                            NiPoint3* pos = (NiPoint3*)&prunningPackage->GetLocationCoord(apActor);
                            NiPoint3 nearcoord;
                            if (HighProcess::ComputeRandomPointOnPath(apActor, *pos, (float)prunningPackage->GetLocationRadius(), nearcoord))
                                apActor->SetPosition(nearcoord);
                        }
                    }
                }
                bevalflag = false;
                break;
            case 29:
                ProcessAccompanyOneHour(apActor, afTimeDelta);
                bevalflag = false;
                break;
            case 41:
                ProcessMovementBlockedWait(apActor);
                bevalflag = false;
                break;
            case 37:
                ProcessRemoveWorn(apActor, true, false);
                bevalflag = false;
                break;
            case 15:
                LowProcess::ProcessPursue(apActor, 0, 1, -1);
                bevalflag = false;
                break;
            case 3:
                if (GetSitSleepState() && !apActor->GetHorse())
                    ProcessGetUpOneHour(apActor);
                LowProcess::ProcessAquire(apActor);
                bevalflag = false;
                break;
            case 31:
                ProcessVampireFeed(apActor);
                bevalflag = false;
                break;
            case 32:
                ProcessAmbushWait(apActor);
                bevalflag = false;
                break;
            case 14:
                if (!pTarget)
                {
                    SetTargetForPackage(apActor);
                    if (!pTarget)
                    {
                        AddToProcedureIndexRunning(apActor, 1);
                        if (!bCompleteMovement)
                            EndMoveMessage(apActor);
                    }
                }
                ProcessActivateOneHour(apActor, afTimeDelta);
                bevalflag = false;
                break;
            case 1:
                ProcessWanderOneHour(apActor, afTimeDelta);
                bevalflag = false;
                break;
            case 8:
                if (GetSitSleepState() && !apActor->GetHorse())
                    ProcessGetUpOneHour(apActor);
                bevalflag = false;
                break;
            case 12:
            case 25:
            case 26:
            case 27:
            case 28:
            case 30:
            case 35:
            case 44:
                bevalflag = false;
                break;
            default:
                bevalflag = false;
                break;
            }
        } while (bevalflag);
    }
    if (!apActor->GetCurrentProccesType())
    {
        prunningPackage = GetPackageThatIsRunning();
        if (prunningPackage && Procedure_Action[prunningPackage->GetProcedureType()][GetProcedureIndexPackingRunning()] == 0x2C)
        {
            if (!this->pRunOncePackage)
                this->fScriptPackageEndTime = 0.0f;
            if (prunningPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_TRAVEL)
            {
                if (!prunningPackage->IsActorAtLocation(apActor, false, -1.0f))
                {
                    AddToProcedureIndexRunning(apActor, -1);
                    return;
                }
            }
            else if (prunningPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_AQUIRE || prunningPackage->GetPackType() == 3 || prunningPackage->GetPackType() == 4)
            {
                AddToProcedureIndexRunning(apActor, -1);
                return;
            }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2f addition
            else if (prunningPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_FOLLOW_WITHOUT_ESCORT && !prunningPackage->IsActorAtLocation(apActor, false, -1.0f))
            {
                AddToProcedureIndexRunning(apActor, -1);
                return;
            }
#endif
            EndMoveMessage(apActor);
            if (bContinuingPackageforPC)
            {
                AddToProcedureIndexRunning(apActor, -1);
                SetCurrentActionComplete(0);
                return;
            }
            Script::SetActionFlag(prunningPackage, apActor->GetExtra(), 0x400);
            if (prunningPackage->GetOncePerDay())
                apActor->GetExtra()->SetRunOnceExtraPackage(prunningPackage, appCalendar.GetDay());
            if (!prunningPackage->packSched.GetDuration())
            {
                pTarget = 0;
                if (this->pRunOncePackage && !ContinuingPackageforPC())
                {
                    if (this->pRunOncePackage)
                        delete this->pRunOncePackage;
                    this->pRunOncePackage = 0;
                }
                else if (pCurrentPackage->GetIsCreated())
                {
                    TESPackage* created = pCurrentPackage;
                    if (created->IsInterruptPackage())
                    {
                        apActor->RemoveChange(CHANGE_ACTOR_NONSAVED_PACKAGE | CHANGE_ACTOR_INTERRUPT_PACKAGE);
                        if (apActor->GetExtra()->GetPackageExtra())
                        {
                            apActor->GetCurrentAIProcess()->pCurrentPackage = apActor->GetExtra()->GetPackageExtra();
                            apActor->AddChangeFlagsForPackage(apActor->GetCurrentAIProcess()->pCurrentPackage);
                            apActor->GetCurrentAIProcess()->iCurrentProcedureIndex = apActor->GetExtra()->GetPackageExtraIndex();
                            apActor->GetCurrentAIProcess()->SetTarget(apActor->GetExtra()->GetPackageExtraTarget());
                            apActor->SetActionComplete(apActor->GetExtra()->GetPackageExtraComplete());
                            apActor->GetCurrentAIProcess()->SetTargetActivated(apActor->GetExtra()->GetPackageExtraActivate());
                            apActor->GetExtra()->RemovePackageExtra();
                        }
                        else
                        {
                            apActor->GetCurrentAIProcess()->pCurrentPackage = 0;
                            apActor->GetCurrentAIProcess()->iCurrentProcedureIndex = 0;
                            apActor->GetCurrentAIProcess()->SetTarget(0);
                            apActor->SetActionComplete(0);
                            apActor->GetCurrentAIProcess()->SetTargetActivated(0);
                            apActor->GetCurrentAIProcess()->CheckforNewPackage(apActor, false);
                        }
                    }
                    else
                        pCurrentPackage = 0;
                    if (created)
                        delete created;
                    if (!this->bCompleteMovement)
                        EndMoveMessage(apActor);
                }
                if (pCurrentPackage && (pCurrentPackage->GetOncePerDay() || pCurrentPackage->GetMustReachLocation() || pCurrentPackage->GetMustComplete()))
                    this->fPackageEvalTimer = 0.0f;
                if (pAquireObject)
                    operator delete((void*)pAquireObject);
                pAquireObject = 0;
                pItemBeingUsed = 0;
                while (!ObjectList.IsEmpty())
                {
                    ObjectstoAquire* pobj = ObjectList.m_item;
                    if (pobj)
                        operator delete(pobj);
                    ObjectList.Remove(pobj);
                }
                fDetectListTimer = 0.0f;
                pGenericLocation = 0;
                GenericLocationsList.RemoveAll();
            }
        }
    }
    if (bUseBackgroundPathing.uValue.b && pPathBuilder && pPathBuilder->ActorHasPathQueued(apActor))
        return;
    apRef->GetCurrentAIProcess()->ComputeLastTimeProcessed();
}

// GLOBAL PC1.2.1 0x00B36AA0 XB1.2.1 ? PC1.2 0x00B36AA0 PC1.1 0x00AF5C98 PC1.0 0x00ADD098 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIEscortWaitDistanceInterior;
// GLOBAL PC1.2.1 0x00B36A98 XB1.2.1 ? PC1.2 0x00B36A98 PC1.1 0x00AF5BE8 PC1.0 0x00ADCDD0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIEscortWaitDistanceExterior;

// Item queued for the give procedure.
// Type location src: inferred.
// CLASS HighProcessGiveEntry. Name src: inferred
struct HighProcessGiveEntry
{
    TESObjectREFR* target;          // 00. Name src: inferred
    TESForm* item;                  // 04. Name src: inferred
};

// Gives the package item to the target or places it at the location.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062BA20 XB1.2.1 0x823C4998 PC1.2 0x0062B7A0 PC1.1 0x0061DBB0 PC1.0 0x0061DE40 XB1.0 ?.
void HighProcess::ProcessEscort(Actor* apActor)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    ItemChange* pitem = apActor->GetItemBeingEscorted();
    if (!pitem)
    {
        if (!pTarget || (!pTarget->IsActor() && !apActor->HasObjectId(pTarget->GetFormID())))
        {
            SetTargetForPackage(apActor);
            bool bValid = pTarget && (pTarget->IsActor() || apActor->HasObjectId(pTarget->GetFormID()));
            if (!bValid)
            {
                AddToProcedureIndexRunning(apActor, 1);
                if (!bCompleteMovement)
                    EndMoveMessage(apActor);
                return;
            }
        }
        HighProcessGiveEntry* entry = (HighProcessGiveEntry*)pAquireObject;
        if (entry && entry->target == apActor)
            pitem = apActor->GetInventoryItem((TESBoundObject*)entry->item, 0);
    }
    bool bIsActor = false;
    if (pTarget && pTarget->IsActor() && pTarget != apActor)
    {
        TESPackage* prun = ((Actor*)pTarget)->GetCurrentAIProcess()->pCurrentPackage;
        bIsActor = true;
        if (pTarget != pPlayer && (!prun || (prun->GetPackType() != 1 && !prun->GetIsCreated())))
        {
            SetProcedureIndexRunning(0);
            if (pitem)
                delete pitem;
            return;
        }
    }
    NiPoint3 distance = apActor->GetLocationOnReference();
    if (bIsActor)
        distance = apActor->GetLocationOnReference() - pTarget->GetLocationOnReference();
    float fwaitdistance = 0.0f;
    Actor* ptarg = 0;
    NiPoint3 goalcoord;
    NiPoint3 actorOffset;
    if (bIsActor)
    {
        ptarg = (Actor*)pTarget;
        SInt32 emove = pPack->pPackTarg->GetTargValue();
        if (emove <= 0)
            emove = 200;
        if (pTarget == pPlayer)
            fwaitdistance = (float)emove;
        else if (apActor->GetParentCell()->GetInterior())
            fwaitdistance = fAIEscortWaitDistanceInterior.uValue.f;
        else
            fwaitdistance = (float)emove * fAIEscortWaitDistanceExterior.uValue.f;
        if (apActor->GetCurrentAIProcess()->GetPathSystem() && apActor->GetCurrentAIProcess()->GetPathSystem()->GetPathLevel() == PATH_HIGH)
        {
            PathLow* phighpath = (PathLow*)apActor->GetCurrentAIProcess()->GetPathSystem();
            if (phighpath)
            {
                TESObjectREFR* pgoalref = phighpath->GetFirstReference();
                if (pgoalref)
                    goalcoord = pgoalref->GetLocationOnReference();
                else
                    goalcoord = phighpath->GetCurrentLowTargetCoord();
                actorOffset = apActor->GetLocationOnReference() - goalcoord;
                goalcoord = ptarg->GetLocationOnReference() - goalcoord;
            }
        }
    }
    if (pPack->pPackLoc && pPack->IsActorAtLocation(apActor, false, -1.0f))
    {
        if (!bIsActor)
        {
            Animation* panim = apActor->GetAnimation();
            if (panim && !panim->SpecialIdleDonePlaying())
            {
                if (pitem)
                    delete pitem;
                return;
            }
            PackageLocation* ppackloc = pPack->pPackLoc;
            PackageTarget* ppacktarg = pPack->pPackTarg;
            if (pitem)
            {
                ExtraDataList* plist = 0;
                if (pitem->pExtraObjectList)
                    plist = pitem->pExtraObjectList->m_item;
                UInt32 id = 0;
                if (plist && plist->GetReferencePointer())
                    id = plist->GetReferencePointer()->GetFormID();
                TESObjectREFR* pref = pPack->pPackLoc->GetLocReference();
                if (!pref)
                    pref = (TESObjectREFR*)pGenericLocation;
                if (pref && pref->HasContainer())
                {
                    if (!bactivateAnim)
                    {
                        this->bactivateAnim = 1;
                        FindSpecialIdletoPlay(apActor, pref->GetObjectReference(), pref);
                        delete pitem;
                        return;
                    }
                    panim = apActor->GetAnimation();
                    if (panim && !panim->SpecialIdleDonePlaying())
                    {
                        delete pitem;
                        return;
                    }
                    apActor->PutItemInReference(pitem->GetContainerObject(), plist, pref, pPack->pPackTarg->GetTargValue(), id);
                }
                else
                {
                    if (pitem->pExtraObjectList)
                        plist = pitem->pExtraObjectList->m_item;
                    NiPoint3* ppoint = 0;
                    if (ppackloc)
                    {
                        TESObjectREFR* pcont = ppackloc->GetLocReference();
                        if (!pcont)
                            pcont = (TESObjectREFR*)pGenericLocation;
                        if (pcont && (pcont->GetObjectReference() == pXMarker || pcont->GetObjectReference() == pXMarkerHeading))
                        {
                            NiPoint3 point = pcont->GetLocationOnReference();
                            ppoint = new NiPoint3(point);
                        }
                    }
                    SInt32 inumber = 1;
                    if (!ppacktarg->GetTargReference())
                        inumber = pPack->pPackTarg->GetTargValue();
                    if (!this->bactivateAnim)
                    {
                        this->bactivateAnim = 1;
                        FindSpecialIdletoPlay(apActor, pitem->pContainerObj, 0);
                        delete pitem;
                        return;
                    }
                    panim = apActor->GetAnimation();
                    if (panim && !panim->SpecialIdleDonePlaying())
                    {
                        delete pitem;
                        return;
                    }
                    apActor->DropObject(pitem->pContainerObj, plist, inumber, ppoint, 0);
                }
                this->bactivateAnim = 0;
                delete pitem;
                if (ppacktarg->GetTargObjectType() == POTYPE_WEAP
                    || ((SInt32)ppacktarg->GetTargObjectType() >= POTYPE_COMBATWEAR && (SInt32)ppacktarg->GetTargObjectType() <= POTYPE_WEAP_RANGED))
                {
                    while (ObjectList.m_pkNext || ObjectList.m_item)
                    {
                        pAquireObject = (ObjectstoAquire*)ObjectList.m_item;
                        ObjectList.Remove((ObjectstoAquire*)pAquireObject);
                        SetTarget(((HighProcessGiveEntry*)pAquireObject)->target);
                        ItemChange* next = apActor->GetInventoryItem((TESBoundObject*)(((HighProcessGiveEntry*)pAquireObject)->item), 0);
                        if (pAquireObject)
                            operator delete((void*)pAquireObject);
                        pAquireObject = 0;
                        if (pref && pref->HasContainer())
                            apActor->PutItemInReference(next->GetContainerObject(), plist, pref, pPack->pPackTarg->GetTargValue(), id);
                        else
                        {
                            if (next->pExtraObjectList)
                                plist = next->pExtraObjectList->m_item;
                            NiPoint3* ppoint = 0;
                            if (ppackloc)
                            {
                                TESObjectREFR* pcont = ppackloc->GetLocReference();
                                if (!pcont)
                                    pcont = (TESObjectREFR*)pGenericLocation;
                                if (pcont && (pcont->GetObjectReference() == pXMarker || pcont->GetObjectReference() == pXMarkerHeading))
                                {
                                    NiPoint3 point = pcont->GetLocationOnReference();
                                    ppoint = new NiPoint3(point);
                                }
                            }
                            SInt32 inumber = 1;
                            if (!ppacktarg->GetTargReference())
                                inumber = pPack->pPackTarg->GetTargValue();
                            apActor->DropObject(next->pContainerObj, plist, inumber, ppoint, 0);
                        }
                        delete next;
                    }
                    bool abweararmor = true;
                    bool abwearweapon = true;
                    if (this->pCurrentPackage)
                    {
                        if (this->pCurrentPackage->GetForceUnequipArmor())
                            abweararmor = false;
                        if (this->pCurrentPackage->GetForceUnequipWeapon())
                            abwearweapon = false;
                    }
                    if (apActor->IsNpc())
                    {
                        TESNPC* pnpc = (TESNPC*)apActor->GetObjectReference();
                        if (pnpc)
                            pnpc->InitDefaultWorn(apActor, abweararmor, abwearweapon, 0, 1);
                    }
                    else if (apActor->IsCreature())
                    {
                        TESCreature* pcrea = (TESCreature*)apActor->GetObjectReference();
                        if (pcrea)
                            pcrea->InitDefaultWorn(apActor, abweararmor, abwearweapon, 1);
                    }
                }
                SetCurrentActionComplete(1);
            }
            AddToProcedureIndexRunning(apActor, 1);
            if (!this->bCompleteMovement)
                EndMoveMessage(apActor);
            return;
        }
        AddToProcedureIndexRunning(apActor, 1);
        Actor* pTargetActor = (Actor*)pTarget;
        if (pTargetActor->GetCurrentAIProcess()->GetPackageThatIsRunning())
        {
            pTargetActor->GetCurrentAIProcess()->AddToProcedureIndexRunning(apActor, 1);
            if (pTargetActor->GetCurrentAIProcess()->GetPackageThatIsRunning()->GetIsCreated())
            {
                delete pTargetActor->GetCurrentAIProcess()->GetPackageThatIsRunning();
                pTargetActor->GetCurrentAIProcess()->pCurrentPackage = 0;
                pTargetActor->RemoveChange(CHANGE_ACTOR_NONSAVED_PACKAGE | CHANGE_ACTOR_INTERRUPT_PACKAGE);
                if (pTargetActor->IsMoving())
                    pTargetActor->EndMovement();
                SetCurrentActionComplete(1);
                CheckforNewPackage(apActor, false);
                if (apActor->GetHorse() && !this->pCurrentPackage->GetHorseFlag())
                {
                    if (!apActor->GetHorse()->IsMountPointClear())
                    {
                        apActor->GetHorse()->InitiateClearMountPositionPackage();
                        fTalkTimer = 0.0f;
                    }
                    apActor->InitiateDisMountHorsePackage();
                }
                return;
            }
        }
        if (!this->bCompleteMovement)
            EndMoveMessage(apActor);
        return;
    }
    bool bReached = bIsActor
        && ((fwaitdistance < distance.Length() && actorOffset.Length() <= goalcoord.Length())
            || (ptarg != pPlayer && ptarg->GetCurrentPackage() && ptarg->GetCurrentPackage()->IsInterruptPackage()));
    if (!this->bCompleteMovement)
    {
        if (bReached)
        {
            SetCurrentMovementComplete(1);
            SetCurrentActionComplete(1);
            AddToProcedureIndexRunning(apActor, -1);
            return;
        }
        SInt32 ipackdist = (SInt32)pPack->GetRadiusofPackage(apActor, 1);
        SetActorsAnimation(apActor, CalculateMoveMode(apActor, 0.0f, (float)ipackdist, (float)(ipackdist + ipackdist), 0, 0));
        MoveActorTowardsGoal(apActor, pPack->GetLocationCoord(apActor), pPack->GetLocationCell(apActor), pPack->GetLocationWorld(apActor),
                pPack->GetRadiusofPackage(apActor, 1));
        return;
    }
    if (bIsActor && fwaitdistance < distance.Length())
        return;
    SetupPathFinding(apActor, pPack->GetLocationCoord(apActor), pPack->GetLocationCell(apActor), pPack->GetLocationWorld(apActor));
}

// Runs the travel procedure and uses the furniture at its end.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00635F10 XB1.2.1 0x823CA5B0 PC1.2 0x00635DD0 PC1.1 0x0061FAA0 PC1.0 0x0061FCD0 XB1.0 ?.
void HighProcess::ProcessTravel(Actor* apActor, bool abNewpackage, bool abInterateindex, SInt32 aemovemode)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    bool bIgnoreDistance = false;
    if (pPack->GetPackType() == 9)
    {
        bIgnoreDistance = true;
        SetActionHeadTrackTarget(pPack->pPackTarg->GetTargReference());
    }
    float fcurrentdistance = apActor->GetDistanceFromPoint(pPack->GetLocationCoord(apActor));
    TESObjectREFR* plocref = 0;
    if (pPack->pPackLoc)
        plocref = pPack->pPackLoc->GetLocReference();
    if (pGenericLocation && !pRunOncePackage)
        plocref = (TESObjectREFR*)pGenericLocation;
    bool batRef;
    if (!plocref)
        batRef = pPack->IsActorAtLocation(apActor, bIgnoreDistance, -1.0f);
    else
    {
        if (plocref->IsFurniture())
        {
            ((float*)&apActor->GetLocationOnReference());
            if (GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
            {
                if (pPack->GetMustReachLocation() && !pPack->pPackTarg)
                    fPackageEvalTimer = 0.0f;
                if ((UInt8)abInterateindex)
                    AddToProcedureIndexRunning(apActor, 1);
                EndMoveMessage(apActor);
                return;
            }
            if (bCompleteMovement && pCurrentFurniture && ((TESObjectREFR*)pCurrentFurniture)->GetMarkerUsed(0))
            {
                if ((UInt8)abInterateindex)
                    AddToProcedureIndexRunning(apActor, 1);
                EndMoveMessage(apActor);
                return;
            }
        }
        if (plocref == apActor->GetHorse() && plocref->IsDead(false))
        {
            Creature*phorse = apActor->GetHorse();
            phorse->SetHorse(0);
            phorse->GetCurrentAIProcess()->pCurrentPackage = 0;
            SetRunOncePackage(0);
            apActor->SetHorse(0);
            return;
        }
        if (plocref->IsFurniture() && !this->bCompleteMovement && !this->pCurrentFurniture && cCurrentFurnitureIndex != 0x7F)
        {
            this->bCompleteMovement = 1;
            this->cCurrentFurnitureIndex = 0x7F;
        }
        if (!plocref->IsFurniture() || !this->bCompleteMovement)
            batRef = pPack->IsActorAtLocation(apActor, bIgnoreDistance, -1.0f);
        else
        {
            if (!this->pCurrentFurniture)
                this->pCurrentFurniture = (TESObjectREFR*)plocref;
            TESObjectCELL* pActorCell;
            if (this->cCurrentFurnitureIndex == 0x7F && (pActorCell = apActor->GetParentCell()) == ((TESObjectREFR*)this->pCurrentFurniture)->GetParentCell())
            {
                NiPoint3 point = apActor->GetLocationOnReference();
                UInt32 inum = 0;
                FurnitureMark* furniture = &FurnitureMarker;
                if (((TESObjectREFR*)this->pCurrentFurniture)->GetClosestFreeMarker(point, 1, 1, *furniture, inum))
                {
                    if (apActor == pPlayer)
                    {
                        pPlayer->SetPosition(*(NiPoint3*)furniture);
                        pPlayer->SetHeading(FurnitureMarker.GetHeading());
                        pPlayer->SetMoveMode(0);
                        this->cCurrentFurnitureIndex = (UInt8)inum;
                        this->bCompleteMovement = 0;
                    }
                    else
                    {
                        if (!SetupPathFinding(apActor, *(NiPoint3*)furniture, ((TESObjectREFR*)this->pCurrentFurniture)->GetParentCell(),
                                              ((TESObjectREFR*)this->pCurrentFurniture)->GetWorldSpace()))
                            return;
                        this->cCurrentFurnitureIndex = (UInt8)inum;
                        if (pPathSystem)
                            fcurrentdistance = pPathSystem->CalcCurrentLowPathStepLength(apActor);
                    }
                }
                else if (((TESObjectREFR*)this->pCurrentFurniture)->GetDistanceFromReference(apActor, false) > 200.0)
                {
                    if (!SetupPathFinding(apActor, ((TESObjectREFR*)this->pCurrentFurniture)->GetLocationOnReference(), ((TESObjectREFR*)this->pCurrentFurniture)->GetParentCell(),
                                          ((TESObjectREFR*)this->pCurrentFurniture)->GetWorldSpace()))
                        return;
                    if ((UInt8)abInterateindex)
                        AddToProcedureIndexRunning(apActor, 1);
                    this->pCurrentFurniture = 0;
                    FurnitureMarker.SetHeading(0.0f);
                    FurnitureMarker.SetNumber(0);
                    FurnitureMarker.SetPosition(NiPoint3::ZERO);
                    this->cCurrentFurnitureIndex = 0x7F;
                    EndMoveMessage(apActor);
                    return;
                }
            }
            if (GetSitSleepState())
                batRef = true;
            else
            {
                if (!GetSitSleepState() && this->cCurrentFurnitureIndex != 0x7F && ((TESObjectREFR*)this->pCurrentFurniture)->GetMarkerUsed(this->cCurrentFurnitureIndex) && !this->bCompleteMovement)
                {
                    this->pCurrentFurniture = 0;
                    FurnitureMarker.SetHeading(0.0f);
                    FurnitureMarker.SetNumber(0);
                    FurnitureMarker.SetPosition(NiPoint3::ZERO);
                    this->cCurrentFurnitureIndex = 0x7F;
                    EndMoveMessage(apActor);
                    AddToProcedureIndexRunning(apActor, 1);
                    return;
                }
                batRef = pPack->IsActorAtLocation(apActor, bIgnoreDistance, -1.0f);
            }
        }
    }
    SInt32 fdistance = (SInt32)pPack->GetRadiusofPackage(apActor, 1);
    if (pPack->GetPackType() == 5 && pPack->GetLocationCell(apActor) && pPack->GetLocationCell(apActor)->GetInterior())
        fdistance = 20;
    if (pGenericLocation || bIgnoreDistance)
        fdistance = 10;
    if (!batRef && !DidPathingFail())
    {
        if ((UInt8)abNewpackage || (this->bCompleteMovement && !pPack->IsActorAtLocation(apActor, bIgnoreDistance, -1.0f) && !DidPathingFail()))
        {
            if (!apActor->GetHorse() && (GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING))
            {
                apActor->InitiateGetUpPackage();
                return;
            }
            if (plocref && plocref->IsFurniture())
            {
                NiPoint3 point = apActor->GetLocationOnReference();
                UInt32 inum = 0;
                if (((TESObjectREFR*)this->pCurrentFurniture)->GetClosestFreeMarker(point, 1, 1, FurnitureMarker, inum))
                {
                    if (!SetupPathFinding(apActor, FurnitureMarker.Position, pPack->GetLocationCell(apActor), pPack->GetLocationWorld(apActor)))
                        return;
                    this->pCurrentFurniture = (TESObjectREFR*)plocref;
                    this->cCurrentFurnitureIndex = (UInt8)inum;
                    if (pPathSystem)
                        pPathSystem->CalcCurrentLowPathStepLength(apActor);
                }
                else
                {
                    EndMoveMessage(apActor);
                    SetProcedureIndexRunning(Procedure::GetProcedureCount(pPack->ePROCEDURE_TYPE) - 1);
                    return;
                }
            }
            else if (plocref && plocref == apActor->GetHorse())
            {
                Creature* phorse = apActor->GetHorse();
                NiPoint3 entryPoint = phorse->GetEntryPoint();
                if (!SetupPathFinding(apActor, entryPoint, phorse->GetParentCell(), phorse->GetWorldSpace()))
                    return;
            }
            else if (!SetupPathFinding(apActor, pPack->GetLocationCoord(apActor), pPack->GetLocationCell(apActor), pPack->GetLocationWorld(apActor)))
                return;
        }
        if (DidPathingFail() && !pPack->GetMustReachLocation() && !pPack->GetMustComplete())
        {
            SetProcedureIndexRunning(Procedure::GetProcedureCount(pPack->ePROCEDURE_TYPE) - 1);
            return;
        }
        if (pPack->pPackLoc)
        {
            TESObjectREFR* pRef = pPack->pPackLoc->GetLocReference();
            if (pRef && pRef->IsActor())
            {
                if (pPack->GetPackType() == 0x16)
                {
                    if (((Actor*)pRef)->IsHorse() && apActor->GetDistanceFromReference(pRef, false) < 80.0f)
                    {
                        PathHigh* ppath = GetPathSystemHigh();
                        if (ppath && ppath->IsHighPathTargetOnly())
                        {
                            NiPoint3 entrypoint = ((Creature*)pRef)->GetEntryPoint();
                            if (apActor->GetDistanceFromPoint(entrypoint) > 80.0f)
                            {
                                apActor->SetPosition(entrypoint);
                                return;
                            }
                        }
                    }
                }
                else
                {
                    float moved = (lastSeenPostion - pRef->GetLocationOnReference()).Length();
                    if (*fAIMoveDistanceToRecalcFollowPath.GetFloatPtr() < moved || ((float)fdistance < fcurrentdistance && this->bCompleteMovement))
                    {
                        if (!SetupPathFinding(apActor, pRef->GetLocationOnReference(), pRef->GetParentCell(), pRef->GetWorldSpace()))
                            return;
                        this->lastSeenPostion = pRef->GetLocationOnReference();
                    }
                }
            }
        }
        if (GetSitSleepState() && !(apActor->GetHorse() && GetSitSleepState() == SIT_SLEEP_IS_SITTING))
        {
            if (plocref && plocref->IsFurniture())
                return;
            apActor->InitiateGetUpPackage();
            return;
        }
        UInt32 moveFlags;
        if (pPack->GetAlwaysRun())
            moveFlags = 0x201;
        else if (aemovemode == -1)
        {
            bool blocalFlag = false;
            if (this->pCurrentPackage && (this->pCurrentPackage->GetPackType() == 15 || this->pCurrentPackage->GetPackType() == 12))
                blocalFlag = true;
            moveFlags = HighProcess::CalculateMoveMode(apActor, fcurrentdistance, (float)fdistance, (float)(fdistance + fdistance), blocalFlag, 1);
        }
        else
            moveFlags = aemovemode;
        SetActorsAnimation(apActor, moveFlags);
        NiPoint3 destination = pPack->GetLocationCoord(apActor);
        if (plocref && plocref == apActor->GetHorse())
            destination = apActor->GetHorse()->GetEntryPoint();
        MoveActorTowardsGoal(apActor, destination, pPack->GetLocationCell(apActor), pPack->GetLocationWorld(apActor), (float)fdistance);
        return;
    }
    if (pPack->GetPackType() == 3 && plocref && plocref->IsFurniture() && batRef && !apActor->GetBestFoodItem())
    {
        AddToProcedureIndexRunning(apActor, 1);
        EndMoveMessage(apActor);
        return;
    }
    if (iArrowsFired)
    {
        ArrowProjectile::DeleteAttachedArrows(plocref, 1);
        iArrowsFired = 0;
    }
    if (plocref && plocref->IsFurniture() && pPack->GetPackType() != 5 && batRef)
    {
        if (!this->pCurrentFurniture)
            this->pCurrentFurniture = (TESObjectREFR*)plocref;
        TESObjectCELL* pActorCell = apActor->GetParentCell();
        if (pActorCell != ((TESObjectREFR*)this->pCurrentFurniture)->GetParentCell())
            return;
        if (GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
        {
            if (pPack->GetMustReachLocation() && !pPack->pPackTarg)
                this->fPackageEvalTimer = 0.0f;
            if ((UInt8)abInterateindex)
                AddToProcedureIndexRunning(apActor, 1);
            EndMoveMessage(apActor);
            return;
        }
        if (SitOrSleep(apActor))
            return;
        AddToProcedureIndexRunning(apActor, 1);
        pGenericLocation = 0;
        EndMoveMessage(apActor);
        return;
    }
    bool bfail = DidPathingFail();
    EndMoveMessage(apActor);
    if (!bfail && ((plocref && plocref->GetObjectReference() == pXMarkerHeading) || (pPack->pPackLoc && pPack->pPackLoc->GetLocType() == PLT_EDITORLOC))
        && !DidPathingFail() && !apActor->GetSitSleepState() && !GetForceRotate())
    {
        float ftargetangle;
        if (plocref)
            ftargetangle = plocref->GetData()->Angle.z;
        else
            ftargetangle = apActor->GetStartingAngle().z;
        if (ftargetangle < 0.0f)
            ftargetangle = (float)fmod((double)ftargetangle, 6.2831854820251465) + 6.2831854820251465;
        else if (ftargetangle >= 6.2831854820251465)
            ftargetangle = (float)fmod((double)ftargetangle, 6.2831854820251465);
        float fignore = 0.0f;
        float fangledif = PathHigh::GetActorAngleDelta(apActor, ftargetangle, fignore);
        float fdiff = (float)fabs(fangledif);
        float limit = (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369);
        if (limit < fdiff)
        {
            PathHigh::RotateActor(apActor, ftargetangle, 1);
            return;
        }
        apActor->ClearMoveMode(0x30);
    }
    if (!DidPathingFail() || !(pPack->GetMustReachLocation() || (pPack->GetMustComplete() && pPack->GetPackType() == 6)))
    {
        if ((UInt8)abInterateindex)
            AddToProcedureIndexRunning(apActor, 1);
    }
    if (pPack->GetMustReachLocation() && !pPack->GetOncePerDay() && !pPack->pPackTarg)
        this->fPackageEvalTimer = 0.0f;
    if (pPack->GetOncePerDay())
    {
        PackageSchedule* schedule = &pPack->packSched;
        if ((!schedule || !schedule->GetDuration()) && pPack->GetPackType() == 6)
            apActor->GetExtra()->SetRunOnceExtraPackage(pPack, appCalendar.GetDay());
    }
    if (!bLockedLocation)
    {
        if (pPack->GetLockDoorsAtLocation())
            pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f, LowProcess::LockDoorsatLocation, (intptr_t)apActor);
        bLockedLocation = 1;
    }
    if (pPack->GetUnlockDoorsAtLocation())
        pDataHandler->EnumReferencesCloseToPoint(apActor->GetParentCell(), apActor->GetLocationOnReference(), 5000.0f, apActor->GetLocationOnReference(), 5000.0f, LowProcess::UnLockDoorsatLocation, (intptr_t)apActor);
    if (bDoneClothesChange || !(pPack->GetForceUnequipArmor() || pPack->GetForceUnequipWeapon()))
        return;
    bDoneClothesChange = 1;
    if (pPack->GetForceUnequipArmor())
    {
        TESNPC* pnpc = 0;
        TESCreature* pcreature = 0;
        switch (apActor->GetObjectReference()->GetFormType())
        {
        case NPC__ID:
            pnpc = (TESNPC*)apActor->GetObjectReference();
            break;
        case CREA_ID:
            pcreature = (TESCreature*)apActor->GetObjectReference();
            break;
        }
        bool abweararmor = true;
        bool abwearweapon = true;
        if (this->pCurrentPackage)
        {
            if (this->pCurrentPackage->GetForceUnequipArmor())
                abweararmor = false;
            if (this->pCurrentPackage->GetForceUnequipWeapon())
                abwearweapon = false;
        }
        if (pnpc)
        {
            pnpc->InitDefaultWorn(apActor, abweararmor, abwearweapon, 0, 1);
            return;
        }
        if (pcreature)
            pcreature->InitDefaultWorn(apActor, abweararmor, abwearweapon, 1);
        return;
    }
    ItemChange* pweapon = GetCurrentWeapon(true);
    if (pweapon)
        apActor->UnEquipObject(pweapon->GetContainerObject(), 1, pweapon->pExtraObjectList->GetItem(), 0, 0, 0);
    ItemChange* pammo = GetCurrentAmmo(true);
    if (pammo)
        apActor->UnEquipObject(pammo->GetContainerObject(), pammo->GetCount(), pammo->pExtraObjectList->GetItem(), 0, 0, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00636FD0 XB1.2.1 0x823CBD58 PC1.2 0x00636E90 PC1.1 0x006209D0 PC1.0 0x00620C00 XB1.0 ?.
bool HighProcess::ProcessActivate(Actor* apActor, bool abInterateindex)
{
    if (pFaderManager->GetFaderAlpha(FADER_TO_BLACK) > 0.0f)
        return false;
    if (GetSitSleepState() != SIT_SLEEP_IS_SITTING && GetSitSleepState() != SIT_SLEEP_NORMAL)
        return false;
    TESPackage* pPack = GetPackageThatIsRunning();
    TESPackage* peditorpack = apActor->GetExtra()->GetPackageExtra();
    if (!pTarget || pTarget->GetDelete())
        SetTargetForPackage(apActor);
    if (!pTarget)
    {
        AddToProcedureIndexRunning(apActor, 1);
        return false;
    }
    if (pTarget->GetDeleted() || pTarget->GetDisabled())
    {
        if (pTarget->GetDeleted())
            pPack->SetNeverRun(pTarget, true);
        if (abInterateindex)
            AddToProcedureIndexRunning(apActor, 1);
        return false;
    }
    if (pTarget->IsDead(true) && !pAquireObject)
    {
        pPack->SetNeverRun(pTarget, true);
        if (pPack->GetSkipFalloutBehavior())
            return false;
        apActor->InitiateDeadReaction((Actor*)pTarget);
        return false;
    }
    if (pTarget == pPlayer && pPack->GetPackType() == 0x12 && GetTalkingtoPC() && pPlayer->GetDistanceFromReference(apActor, false) > 800.0
        && pPlayer->IsMoving())
    {
        float fpackdist = apActor->GetDistanceFromPoint(peditorpack->GetLocationCoord(apActor));
        if (peditorpack && fpackdist > 600.0f)
        {
            apActor->EndInterruptPackage();
            return false;
        }
    }
    TESObjectREFR* pref = pPack->GetLocationReference(apActor);
    if (((pref && pref->IsFurniture()) || apActor->GetSitSleepState() == SIT_SLEEP_IS_SITTING)
        && (pTarget->GetObjectReference() == pXMarkerHeading || pTarget->GetObjectReference() == pXMarker))
    {
        SetActionHeadTrackTarget(pref);
        return true;
    }
    if (pPack->GetPackType() == 9)
    {
        SInt32 iambushdistance = (SInt32)pTarget->GetDistanceFromPoint(pPack->GetLocationCoord(apActor));
        if ((float)iambushdistance > (float)pPack->GetLocationRadius() + 300.0f)
            AddToProcedureIndexRunning(apActor, -1);
    }
    Creature* phorse;
    if (pTarget && pTarget->IsHorse())
        phorse = (Creature*)pTarget;
    else
        phorse = 0;
    DoorTeleportData* pTel = pTarget->GetTeleport();
    bool batRef = false;
    if (pTarget->IsFurniture())
    {
        if (!pCurrentFurniture)
        {
            this->pCurrentFurniture = (TESObjectREFR*)pTarget;
            cCurrentFurnitureIndex = 0x7F;
        }
        if (GetSitSleepState() && !apActor->GetHorse())
            batRef = true;
        if (this->pCurrentFurniture && !GetSitSleepState() && pTarget->GetMarkerUsed(this->cCurrentFurnitureIndex) && !bCompleteMovement)
        {
            {
                pCurrentFurniture = 0;
                FurnitureMarker.SetHeading(0.0f);
                FurnitureMarker.SetNumber(0);
                FurnitureMarker.SetPosition(NiPoint3::ZERO);
                cCurrentFurnitureIndex = 0x7F;
                EndMoveMessage(apActor);
                pTarget = 0;
            }
            return false;
        }
        NiPoint3 point = apActor->GetLocationOnReference();
        UInt32 iindex = 0;
        if (this->cCurrentFurnitureIndex == 0x7F && apActor->GetParentCell() == ((TESObjectREFR*)this->pCurrentFurniture)->GetParentCell())
        {
            FurnitureMark* marker = &FurnitureMarker;
            if (pTarget->GetClosestFreeMarker(point, 1, 1, *marker, iindex))
            {
                this->pCurrentFurniture = (TESObjectREFR*)pTarget;
                if (!SetupPathFinding(apActor, *(NiPoint3*)marker, pTarget->GetParentCell(), pTarget->GetWorldSpace()))
                    return false;
                this->cCurrentFurnitureIndex = (UInt8)iindex;
                if (pPathSystem)
                    pPathSystem->CalcCurrentLowPathStepLength(apActor);
            }
            else
            {
                {
                    pCurrentFurniture = 0;
                    FurnitureMarker.SetHeading(0.0f);
                    FurnitureMarker.SetNumber(0);
                    FurnitureMarker.SetPosition(NiPoint3::ZERO);
                    cCurrentFurnitureIndex = 0x7F;
                    EndMoveMessage(apActor);
                    pTarget = 0;
                }
                if (abInterateindex)
                    AddToProcedureIndexRunning(apActor, 1);
                return false;
            }
        }
    }
    if (pPack->GetPackType() == 8 && abInterateindex)
        batRef = true;
    else if (pTel)
    {
        if (!((float)iAIDistanceRadiusMinLocation.uValue.i < (pTarget->GetLinkedDoorTeleportPosition() - apActor->GetLocationOnReference()).Length()))
            batRef = true;
    }
    else if (!batRef)
        batRef = pPack->IsActorAtRefTarget(apActor);
    bool bpathingfailed = DidPathingFail();
    if (!batRef && !bpathingfailed)
    {
        if (!apActor->GetHorse() && (GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING))
        {
            apActor->InitiateGetUpPackage();
            return true;
        }
        float fdistancemoved = (lastSeenPostion - pTarget->GetLocationOnReference()).Length();
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        if (this->bCompleteMovement
            || fdistancemoved > (*fAIMoveDistanceToRecalcFollowPath.GetFloatPtr() < pPack->GetRadiusofPackage(apActor, 1) * 0.75
                            ? *fAIMoveDistanceToRecalcFollowPath.GetFloatPtr()
                            : pPack->GetRadiusofPackage(apActor, 1) * 0.75))
        {
            if (pTarget->GetTeleport())
            {
                if (!SetupPathFinding(apActor, pTarget->GetLinkedDoorTeleportPosition(), pTarget->GetParentCell(), pTarget->GetWorldSpace()))
                    return false;
            }
            else if (pTarget->IsFurniture())
            {
                NiPoint3 point = apActor->GetLocationOnReference();
                FurnitureMark* marker = &FurnitureMarker;
                UInt32 iindex = 0;
                if (pTarget->GetClosestFreeMarker(point, 1, 1, *marker, iindex))
                {
                    if (!SetupPathFinding(apActor, *(NiPoint3*)marker, pTarget->GetParentCell(), pTarget->GetWorldSpace()))
                        return false;
                    this->cCurrentFurnitureIndex = (UInt8)iindex;
                    if (pPathSystem)
                        pPathSystem->CalcCurrentLowPathStepLength(apActor);
                }
                else
                {
                    {
                        pCurrentFurniture = 0;
                        FurnitureMarker.SetHeading(0.0f);
                        FurnitureMarker.SetNumber(0);
                        FurnitureMarker.SetPosition(NiPoint3::ZERO);
                        cCurrentFurnitureIndex = 0x7F;
                        EndMoveMessage(apActor);
                        pTarget = 0;
                    }
                    if (abInterateindex)
                        AddToProcedureIndexRunning(apActor, 1);
                    return false;
                }
            }
            else if (phorse)
            {
                if (!SetupPathFinding(apActor, phorse->GetEntryPoint(), pTarget->GetParentCell(), pTarget->GetWorldSpace()))
                    return false;
            }
            else if (!SetupPathFinding(apActor, pTarget->GetLocationOnReference(), pTarget->GetParentCell(), pTarget->GetWorldSpace()))
                return false;
            this->lastSeenPostion = pTarget->GetLocationOnReference();
        }
        if (this->bCompleteMovement)
            return false;
        UInt32 moveFlags = 0x101;
        if (apActor->GetForceRun() || (pPack->GetAlwaysRun()) || apActor->IsInCombat(true) || pPack->GetPackType() == 0xF
            || (this->pCurrentPackage && this->pCurrentPackage->GetPackType() == 0xC))
            moveFlags = 0x201;
        if (apActor->GetForceSneak())
            SetMoveMode(0x400, true);
        SetActorsAnimation(apActor, moveFlags);
        NiPoint3 entryPoint = pTarget->GetLocationOnReference();
        if (phorse)
            entryPoint = phorse->GetEntryPoint();
        MoveActorTowardsGoal(apActor, entryPoint, pTarget->GetParentCell(), pTarget->GetWorldSpace(), pPack->GetRadiusofPackage(apActor, 2));
        return false;
    }
    if (!this->bCompleteMovement)
        EndMoveMessage(apActor);
    if (pTarget->GetObjectReference() == pXMarkerHeading && !DidPathingFail())
    {
        float ftargetangle = pTarget->GetData()->Angle.z;
        if (ftargetangle < 0.0f)
            ftargetangle = (float)fmod((double)ftargetangle, 6.2831854820251465) + 6.2831854820251465;
        else if (ftargetangle >= 6.2831854820251465)
            ftargetangle = (float)fmod((double)ftargetangle, 6.2831854820251465);
        float fignore = 0.0f;
        float fangledif = PathHigh::GetActorAngleDelta(apActor, ftargetangle, fignore);
        float fdiff = (float)fabs(fangledif);
        float limit = (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369);
        if (fdiff > limit)
        {
            PathHigh::RotateActor(apActor, ftargetangle, 1);
            return true;
        }
        apActor->ClearMoveMode(0x30);
    }
    if (pTarget != apActor && pTarget->IsActor() && apActor->GetSitSleepState() != SIT_SLEEP_IS_SITTING)
    {
        if (!apActor->GetHorse() && GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
        {
            apActor->InitiateGetUpPackage();
            return true;
        }
        NiPoint3 movedir = (*((NiPoint3*)&pTarget->GetLocationOnReference()) - apActor->GetLocationOnReference());
        float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
        float fignore = 0.0f;
        float fdiff = PathHigh::GetActorAngleDelta(apActor, ftargetangle, fignore);
        float limit = (float)(iActorTurnDegree.uValue.i * 0.01745329238474369);
        if (apActor->IsTurning())
            limit = (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369);
        fdiff = (float)fabs(fdiff);
        if (fdiff > limit)
        {
            PathHigh::RotateActor(apActor, ftargetangle, 1);
            return true;
        }
        apActor->ClearMoveMode(0x30);
    }
    if (this->pCurrentPackage && this->pCurrentPackage->GetPackType() == 0x12 && DidPathingFail())
    {
        apActor->EndDialogue();
        return false;
    }
    if (abInterateindex)
    {
        if (apActor->IsNPC() && pTarget && pTarget == pPlayer)
        {
            Actor* pactor = (Actor*)pTarget;
            if (!bpathingfailed && !pactor->GetCurrentAIProcess()->CanForceGreet(pactor))
                return false;
        }
        if (!bpathingfailed)
        {
        if (pAquireObject)
        {
            Animation* panim = apActor->GetAnimation();
            if (!bactivateAnim)
            {
                this->bactivateAnim = 1;
                FreeUpSpecialIdle(apActor);
                SetActionHeadTrackTarget(pTarget);
                FindSpecialIdletoPlay(apActor, pTarget->GetObjectReference(), pTarget);
                return false;
            }
            if (panim && panim->SpecialIdleDonePlaying())
            {
                ObjectstoAquire* item = (ObjectstoAquire*)pAquireObject;
                item->pRef->Activate(apActor, 1, item->pObject, item->iamount);
                iNumberItemsActivate--;
                this->bactivateAnim = 0;
                ClearActionHeadTrackTarget();
            }
            if ((SInt32)iNumberItemsActivate <= 0 && !(panim && !panim->SpecialIdleDonePlaying()))
            {
                AddToProcedureIndexRunning(apActor, 1);
                SetTargetActivated(1);
                this->bactivateAnim = 0;
            }
        }
        else if (!pTarget->IsActor() && !pTarget->IsFurniture())
        {
            Animation* panim = apActor->GetAnimation();
            if (!this->bactivateAnim)
            {
                this->bactivateAnim = 1;
                FreeUpSpecialIdle(apActor);
                SetActionHeadTrackTarget(pTarget);
                FindSpecialIdletoPlay(apActor, pTarget->GetObjectReference(), pTarget);
                return false;
            }
            if (!panim || panim->SpecialIdleDonePlaying())
            {
                AddToProcedureIndexRunning(apActor, 1);
                ObjectstoAquire* item = (ObjectstoAquire*)pAquireObject;
                if (item)
                    pTarget->Activate(apActor, 1, item->pObject, item->iamount);
                else
                    pTarget->Activate(apActor, 1, 0, 1);
                SetTargetActivated(1);
                ClearActionHeadTrackTarget();
                this->bactivateAnim = 0;
            }
        }
        else if (pTarget->IsFurniture())
        {
            if (GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
            {
                AddToProcedureIndexRunning(apActor, 1);
                SetTargetActivated(1);
                return true;
            }
            if (!SitOrSleep(apActor))
            {
                AddToProcedureIndexRunning(apActor, 1);
                EndMoveMessage(apActor);
                return true;
            }
        }
        else
        {
            fDetectListTimer = appCalendar.GetHour();
            if (!apActor->IsNPC() && pTarget->IsNPC())
            {
                pTarget->Activate(apActor, 0, 0, 1);
                return true;
            }
            if (pTarget->GetSitSleepState() && pTarget->GetSitSleepState() != SIT_SLEEP_IS_SITTING && pTarget->GetSitSleepState() != SIT_SLEEP_IS_SLEEPING)
            {
                Actor* pact = (Actor*)pTarget;
                pact->GetCurrentAIProcess()->ProcessGetUpOneHour(pact);
                apActor->EndDialogue();
                return false;
            }
            if (pPack->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_NPC && pPack->GetOncePerDay())
            {
                PackageSchedule* schedule = &pPack->packSched;
                if (schedule && !schedule->GetDuration())
                {
                    AddToProcedureIndexRunning(apActor, 2);
                    apActor->GetExtra()->SetRunOnceExtraPackage(pPack, appCalendar.GetDay());
                }
            }
            if (!pPack->GetIsCreated() && pTarget->IsDead(true) && !pAquireObject)
                pPack->SetNeverRun(pTarget, true);
            pTarget->Activate(apActor, 1, 0, 1);
            return true;
        }
        }
        else
        {
            if (pPack->GetMustComplete())
            {
                SetupPathFinding(apActor, pTarget->GetLocationOnReference(), pTarget->GetParentCell(), pTarget->GetWorldSpace());
                return false;
            }
            if (pPack->GetPackType() == 2)
            {
                if (pTarget && pTarget->IsActor())
                {
                    Actor* ptarg = (Actor*)pTarget;
                    ptarg->GetCurrentAIProcess()->AddToProcedureIndexRunning(ptarg, 1);
                }
                return true;
            }
            if (!bpathingfailed)
            {
                Animation* panim = apActor->GetAnimation();
                if (!this->bactivateAnim)
                {
                    this->bactivateAnim = 1;
                    FreeUpSpecialIdle(apActor);
                    if (!phorse)
                        FindSpecialIdletoPlay(apActor, pTarget->GetObjectReference(), pTarget);
                    SetActionHeadTrackTarget(pTarget);
                    return false;
                }
                if (panim && !panim->SpecialIdleDonePlaying())
                    return true;
                if (!pAquireObject)
                    return true;
                ObjectstoAquire* item = (ObjectstoAquire*)pAquireObject;
                if (pTarget->Activate(apActor, 0, item->pObject, item->iamount))
                {
                    if (pAquireObject)
                    {
                        if ((SInt32)iNumberItemsActivate <= (SInt32)((ObjectstoAquire*)pAquireObject)->iamount)
                            AddToProcedureIndexRunning(apActor, 1);
                        if (pAquireObject)
                            ::operator delete((void*)pAquireObject);
                    }
                    else
                        iNumberItemsActivate--;
                    pAquireObject = 0;
                }
                pTarget = 0;
                this->bactivateAnim = 0;
                ClearActionHeadTrackTarget();
                if (pAquireObject)
                {
                    if ((SInt32)iNumberItemsActivate <= 0)
                        SetProcedureIndexRunning(Procedure::GetProcedureCount(pPack->ePROCEDURE_TYPE) - 1);
                    else if (pAquireObject)
                    {
                        pTarget = 0;
                        ::operator delete((void*)pAquireObject);
                        pAquireObject = 0;
                    }
                }
                return true;
            }
            this->bactivateAnim = 0;
            ClearActionHeadTrackTarget();
            if (pAquireObject)
            {
                if ((SInt32)iNumberItemsActivate <= 0)
                    SetProcedureIndexRunning(Procedure::GetProcedureCount(pPack->ePROCEDURE_TYPE) - 1);
                else if (pAquireObject)
                {
                    pTarget = 0;
                    ::operator delete((void*)pAquireObject);
                    pAquireObject = 0;
                }
            }
            if (!pTarget)
                return true;
            PathHigh* ppath = GetPathSystemHigh();
            if (ppath && ppath->GetBadPath())
                ppath->SetBadPath(false);
            SetupPathFinding(apActor, pTarget->GetLocationOnReference(), pTarget->GetParentCell(), pTarget->GetWorldSpace());
            return false;
        }
    }
    else if (!bpathingfailed)
    {
        if (pTarget->IsFurniture())
        {
            if (GetSitSleepState() == SIT_SLEEP_IS_SITTING || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
            {
                SetTargetActivated(1);
                return true;
            }
            if (!SitOrSleep(apActor))
            {
                AddToProcedureIndexRunning(apActor, 1);
                EndMoveMessage(apActor);
                return true;
            }
        }
        else if (pAquireObject)
        {
            Animation* panim = apActor->GetAnimation();
            if (!this->bactivateAnim)
            {
                this->bactivateAnim = 1;
                FreeUpSpecialIdle(apActor);
                if (!phorse)
                    FindSpecialIdletoPlay(apActor, pTarget->GetObjectReference(), pTarget);
                SetActionHeadTrackTarget(pTarget);
                return false;
            }
            if (!panim || panim->SpecialIdleDonePlaying())
            {
                ObjectstoAquire* item = (ObjectstoAquire*)pAquireObject;
                if (pTarget->Activate(apActor, 0, item->pObject, item->iamount))
                {
                    if (pAquireObject && (SInt32)iNumberItemsActivate <= (SInt32)((ObjectstoAquire*)pAquireObject)->iamount)
                        AddToProcedureIndexRunning(apActor, 1);
                    if (pAquireObject)
                        ::operator delete((void*)pAquireObject);
                    pAquireObject = 0;
                }
                pTarget = 0;
                this->bactivateAnim = 0;
                ClearActionHeadTrackTarget();
            }
        }
        else if (pPack->GetPackType() == 7)
        {
            AddToProcedureIndexRunning(apActor, 1);
            EndMoveMessage(apActor);
            return true;
        }
        else if (pTarget->IsNPC())
        {
            if (!pTarget->GetSitSleepState() || pTarget->GetSitSleepState() == SIT_SLEEP_IS_SITTING || pTarget->GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
                pTarget->Activate(apActor, 0, 0, 1);
        }
        else
        {
            Animation* panim = apActor->GetAnimation();
            if (!this->bactivateAnim)
            {
                this->bactivateAnim = 1;
                FreeUpSpecialIdle(apActor);
                if (!phorse)
                    FindSpecialIdletoPlay(apActor, pTarget->GetObjectReference(), pTarget);
                SetActionHeadTrackTarget(pTarget);
                return false;
            }
            if (panim && panim->SpecialIdleDonePlaying())
            {
                ClearActionHeadTrackTarget();
                pTarget->Activate(apActor, 0, 0, 1);
                this->bactivateAnim = 0;
            }
        }
    }
    else
    {
        if (pPack->GetMustComplete())
        {
            SetupPathFinding(apActor, pTarget->GetLocationOnReference(), pTarget->GetParentCell(), pTarget->GetWorldSpace());
            return false;
        }
        if (pPack->GetPackType() == 2 && pTarget && pTarget->IsActor() && pTarget)
            ((Actor*)pTarget)->GetCurrentAIProcess()->AddToProcedureIndexRunning((Actor*)pTarget, 1);
    }
    {
        Animation* panim = apActor->GetAnimation();
        if (panim && !panim->SpecialIdleDonePlaying())
            return false;
    }
    if (pAquireObject)
        ::operator delete((void*)pAquireObject);
    pAquireObject = 0;
    pTarget = 0;
    pSavedAquireObject = 0;
    return true;
}

// Timed escort step of the high process: gives the package item to the target or places it at the location, else
// keeps moving the actor toward the location. Always returns false.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00630400 XB1.2.1 0x823D43F8 PC1.2 0x00630320 PC1.1 0x006241F0 PC1.0 0x00624420 XB1.0 ?.
bool HighProcess::ProcessEscortOneHour(Actor* apActor, float afTimeDelta)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pPack)
        return false;
    ItemChange* pitem = apActor->GetItemBeingEscorted();
    if (!pitem)
    {
        if (!pTarget || (!pTarget->IsActor() && !apActor->HasObjectId(pTarget->GetFormID())))
        {
            SetTargetForPackage(apActor);
            bool bValid = pTarget && (pTarget->IsActor() || apActor->HasObjectId(pTarget->GetFormID()));
            if (!bValid)
            {
                AddToProcedureIndexRunning(apActor, 1);
                if (!bCompleteMovement)
                    EndMoveMessage(apActor);
                return false;
            }
        }
        HighProcessGiveEntry* entry = (HighProcessGiveEntry*)pAquireObject;
        if (entry && entry->target == apActor)
            pitem = apActor->GetInventoryItem((TESBoundObject*)entry->item, 0);
    }
    bool bIsActor = false;
    if (pTarget && pTarget->IsActor() && pTarget != apActor)
    {
        bIsActor = true;
        Actor* ptarg = 0;
        if (pTarget && pTarget->IsActor())
            ptarg = (Actor*)pTarget;
        TESPackage* prun = ptarg->GetCurrentAIProcess()->pCurrentPackage;
        if (pTarget != pPlayer && (!prun || (prun->GetPackType() != 1 && !prun->GetIsCreated())))
        {
            SetProcedureIndexRunning(0);
            return false;
        }
    }
    NiPoint3 distance = apActor->GetLocationOnReference();
    if (bIsActor)
        distance = apActor->GetLocationOnReference() - pTarget->GetLocationOnReference();
    float fwaitdistance = 0.0f;
    NiPoint3 targetOffset;
    NiPoint3 actorOffset;
    if (bIsActor)
    {
        TESObjectREFR* target = pTarget;
        SInt32 idistance = pPack->pPackTarg->GetTargValue();
        if (idistance <= 0)
            idistance = 200;
        if (pTarget == pPlayer)
            fwaitdistance = (float)idistance;
        else if (apActor->GetParentCell() && apActor->GetParentCell()->GetInterior())
            fwaitdistance = *fAIEscortWaitDistanceInterior.GetFloatPtr();
        else
            fwaitdistance = (float)idistance * fAIEscortWaitDistanceExterior.uValue.f;
        if (apActor->GetCurrentAIProcess()->GetPathSystem() && apActor->GetCurrentAIProcess()->GetPathSystem()->GetPathLevel() == PATH_HIGH)
        {
            PathLow* phighpath = (PathLow*)apActor->GetCurrentAIProcess()->GetPathSystem();
            if (phighpath)
            {
                TESObjectREFR* pgoalref = phighpath->GetFirstReference();
                NiPoint3 goalcoord;
                if (pgoalref)
                    goalcoord = pgoalref->GetLocationOnReference();
                else
                    goalcoord = phighpath->GetCurrentLowTargetCoord();
                actorOffset = apActor->GetLocationOnReference() - goalcoord;
                targetOffset = target->GetLocationOnReference() - goalcoord;
            }
        }
    }
    if (pPack->pPackLoc && pPack->IsActorAtLocation(apActor, false, -1.0f))
    {
        if (!bIsActor)
        {
            PackageLocation* ppackloc = pPack->pPackLoc;
            PackageTarget* ppacktarg = pPack->pPackTarg;
            if (pitem)
            {
                ExtraDataList* plist = 0;
                if (pitem->pExtraObjectList)
                    plist = pitem->pExtraObjectList->m_item;
                UInt32 id = 0;
                if (plist && plist->GetReferencePointer())
                    id = plist->GetReferencePointer()->GetFormID();
                TESObjectREFR* pref = pPack->pPackLoc->GetLocReference();
                if (!pref)
                    pref = (TESObjectREFR*)pGenericLocation;
                if (pref && pref->HasContainer())
                    apActor->PutItemInReference(pitem->pContainerObj, plist, pref, pPack->pPackTarg->GetTargValue(), id);
                else
                {
                    if (pitem->pExtraObjectList)
                        plist = pitem->pExtraObjectList->m_item;
                    NiPoint3* ppoint = 0;
                    if (ppackloc)
                    {
                        TESObjectREFR* pcont = ppackloc->GetLocReference();
                        if (!pcont)
                            pcont = (TESObjectREFR*)pGenericLocation;
                        if (pcont && (pcont->GetObjectReference() == pXMarker || pcont->GetObjectReference() == pXMarkerHeading))
                        {
                            NiPoint3 point = pcont->GetLocationOnReference();
                            ppoint = new NiPoint3(point);
                        }
                    }
                    SInt32 inumber = 1;
                    if (!ppacktarg->GetTargReference())
                        inumber = pPack->pPackTarg->GetTargValue();
                    apActor->DropObject(pitem->pContainerObj, plist, inumber, ppoint, 0);
                }
                bactivateAnim = 0;
                delete pitem;
                if (ppacktarg->GetTargObjectType() == POTYPE_WEAP
                    || ((SInt32)ppacktarg->GetTargObjectType() >= POTYPE_COMBATWEAR && (SInt32)ppacktarg->GetTargObjectType() <= POTYPE_WEAP_RANGED))
                {
                    while (ObjectList.m_pkNext || ObjectList.m_item)
                    {
                        pAquireObject = (ObjectstoAquire*)ObjectList.m_item;
                        ObjectList.Remove((ObjectstoAquire*)pAquireObject);
                        SetTarget(((HighProcessGiveEntry*)pAquireObject)->target);
                        ItemChange* next = apActor->GetInventoryItem((TESBoundObject*)(((HighProcessGiveEntry*)pAquireObject)->item), 0);
                        if (pAquireObject)
                            operator delete((void*)pAquireObject);
                        pAquireObject = 0;
                        if (pref && pref->HasContainer())
                            apActor->PutItemInReference(next->pContainerObj, plist, pref, pPack->pPackTarg->GetTargValue(), id);
                        else
                        {
                            if (next->pExtraObjectList)
                                plist = next->pExtraObjectList->m_item;
                            NiPoint3* ppoint = 0;
                            if (ppackloc)
                            {
                                TESObjectREFR* pcont = ppackloc->GetLocReference();
                                if (!pcont)
                                    pcont = (TESObjectREFR*)pGenericLocation;
                                if (pcont && (pcont->GetObjectReference() == pXMarker || pcont->GetObjectReference() == pXMarkerHeading))
                                {
                                    NiPoint3 point = pcont->GetLocationOnReference();
                                    ppoint = new NiPoint3(point);
                                }
                            }
                            SInt32 inumber = 1;
                            if (!ppacktarg->GetTargReference())
                                inumber = pPack->pPackTarg->GetTargValue();
                            apActor->DropObject(next->pContainerObj, plist, inumber, ppoint, 0);
                        }
                        delete next;
                    }
                    bool abweararmor = true;
                    bool abwearweapon = true;
                    if (this->pCurrentPackage)
                    {
                        if (this->pCurrentPackage->GetForceUnequipArmor())
                            abweararmor = false;
                        if (this->pCurrentPackage->GetForceUnequipWeapon())
                            abwearweapon = false;
                    }
                    if (apActor->IsNpc())
                    {
                        TESNPC* pnpc = (TESNPC*)apActor->GetObjectReference();
                        if (pnpc)
                            pnpc->InitDefaultWorn(apActor, abweararmor, abwearweapon, 0, 1);
                    }
                    else if (apActor->IsCreature())
                    {
                        TESCreature* pcrea = (TESCreature*)apActor->GetObjectReference();
                        if (pcrea)
                            pcrea->InitDefaultWorn(apActor, abweararmor, abwearweapon, 1);
                    }
                }
                SetCurrentActionComplete(1);
            }
            AddToProcedureIndexRunning(apActor, 1);
            if (!this->bCompleteMovement)
                EndMoveMessage(apActor);
            return false;
        }
        if (fwaitdistance >= distance.Length() && actorOffset.Length() <= targetOffset.Length())
        {
            AddToProcedureIndexRunning(apActor, 1);
            Actor* ptargetAsActor = (Actor*)pTarget;
            if (ptargetAsActor->GetCurrentAIProcess()->GetPackageThatIsRunning())
            {
                ptargetAsActor->GetCurrentAIProcess()->AddToProcedureIndexRunning(apActor, 1);
                if (ptargetAsActor->GetCurrentAIProcess()->GetPackageThatIsRunning()->GetIsCreated())
                {
                    delete ptargetAsActor->GetCurrentAIProcess()->GetPackageThatIsRunning();
                    ptargetAsActor->GetCurrentAIProcess()->pCurrentPackage = 0;
                    ptargetAsActor->RemoveChange(CHANGE_ACTOR_NONSAVED_PACKAGE | CHANGE_ACTOR_INTERRUPT_PACKAGE);
                    if (ptargetAsActor->IsMoving())
                        ptargetAsActor->EndMovement();
                    SetCurrentActionComplete(1);
                    CheckforNewPackage(apActor, false);
                    return false;
                }
            }
        }
        if (!this->bCompleteMovement)
            EndMoveMessage(apActor);
        return false;
    }
    SInt32 ipackdist = (SInt32)pCurrentPackage->GetRadiusofPackage(apActor, 2);
    if (pTarget && pTarget->IsActor() && (float)ipackdist > apActor->GetDistanceFromReference(pTarget, false))
        return false;
    MoveActorTowardsGoalTimeDelta(apActor, pCurrentPackage->GetLocationCoord(apActor), pCurrentPackage->GetLocationCell(apActor),
        pCurrentPackage->GetLocationWorld(apActor), afTimeDelta, (float)ipackdist);
    return false;
}

// Time into the sequence.
float GetDuration(BSAnimGroupSequence* apSequence);

// FUNCTION PC1.2.1 0x00634A30 XB1.2.1 0x823C06B0 PC1.2 0x006348F0 PC1.1 0x0062ADB0 PC1.0 0x0062AFE0 XB1.0 ?.
HighProcess::~HighProcess()
{
    BaseProcess* playerProcess = pPlayer->GetCurrentAIProcess();
    if (playerProcess == this && !pDataHandler->GetClearingData())
        Warning("Don't kill the PlayerCharacter HighProcess until we exit the game. The game will now crash.");
    if (spHealthBarNode)
    {
        if (this->spHealthBarNode->GetParent())
            spHealthBarNode->GetParent()->DetachChild(spHealthBarNode);
        spHealthBarNode = 0;
    }
    delete pLipSynicAnim;
    pLipSynicAnim = 0;
    pNode = 0;
    BSSimpleList<DetectionState*>* plist = pDetectedActorList;
    while (plist)
    {
        if (!plist->GetItem())
            break;
        delete plist->m_item;
        plist = plist->m_pkNext;
    }
    pDetectedActorList->RemoveAll();
    delete pDetectedActorList;
    BSSimpleList<TESObjectREFR*>* pTempList = &TempDetectList;
    if (!pTempList->IsEmpty())
        pTempList->RemoveAll();
    for (SInt32 i = 0; i < 2; i++)
    {
        StopSoundHandle((ACTOR_SOUND_HANDLE)i);
    }
    if (pWadingWater)
        this->pWadingWater->bRemoveMe = true;
    delete (DialogueItem*)pgreettopic;
    if (pLeveledSpellList)
    {
        this->pLeveledSpellList->RemoveAll();
        delete this->pLeveledSpellList;
        this->pLeveledSpellList = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006358E0 XB1.2.1 ? PC1.2 0x006357A0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void HighProcess::ProcessAccompanyOneHour(Actor* apActor, float fTimeDelta)
{
    ProcessFollowOneHour(apActor, fTimeDelta, 1);
}

// Settles the ragdoll of a dead actor.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0063CFB0 XB1.2.1 0x823DB2E8 PC1.2 0x0063CE70 PC1.1 0x006268A0 PC1.0 0x00626AD0 XB1.0 ?.
void HighProcess::FinishDying(Actor* apActor)
{
    bool bactive = bhkWorld::IsActive(apActor->m_spData3D, 1, false);
    if (bactive)
    {
        float ftime = GetLastTimeProcessed();
        float fcurrent = appCalendar.GetHour();
        float fdif;
        if (fcurrent < ftime)
            fdif = (ftime + 23.0f) - fcurrent;
        else
            fdif = fcurrent - ftime;
        bactive = fdif < appCalendar.GetTimeScale() * 0.0005000000237487257f;
    }
    if (GetAnimation())
    {
        Animation* panim = GetAnimation();
        BSAnimGroupSequence* pseq = (BSAnimGroupSequence*)panim->GetCurrentSequence(AGS_LOWER_BODY);
        if (pseq && pseq->GetAnimGroup()->GetType() == ANIM_GROUP_DEATH)
        {
            panim->Update(apActor, GetDuration(pseq), -1.0f);
            panim->UpdateMovement(apActor);
        }
    }
    if (!bactive)
    {
        apActor->DoDeathStuff();
        apActor->DetachHavok();
        apActor->SetHavokDeath(true);
        apActor->ClearInterpolators();
        apActor->GetExtra()->SetRagDollData(apActor);
    }
}

// Animation state check before the package runs.
// Type location src: inferred.
class ManagePackAnimation : public Animation
{
public:
};

// GLOBAL PC1.2.1 0x00B37A58 XB1.2.1 ? PC1.2 0x00B37A58 PC1.1 0x00AF6D20 PC1.0 0x00ADE168 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fTorchEvaluationTimer;
// GLOBAL PC1.2.1 0x00B36B40 XB1.2.1 ? PC1.2 0x00B36B40 PC1.1 0x00AF5D88 PC1.0 0x00ADCF28 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIConversationExploreTime;
// GLOBAL PC1.2.1 0x00B1399C XB1.2.1 ? PC1.2 0x00B1399C PC1.1 0x00AFAC54 PC1.0 0x00AE1704 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iConsoleTextXPos;
// GLOBAL PC1.2.1 0x00B139A4 XB1.2.1 ? PC1.2 0x00B139A4 PC1.1 0x00AFABD8 PC1.0 0x00AE1688 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iConsoleTextYPos;
extern SInt32 iConsoleLineSpacing;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline PROCEDURE MiddleHighProcess::GetCurrentProcedureType()
{
    return Procedure_Action[GetPackageThatIsRunning()->ePROCEDURE_TYPE][GetProcedureIndexPackingRunning()];
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0063A210 XB1.2.1 0x823D1C30 PC1.2 0x0063A0D0 PC1.1 0x0062BA80 PC1.0 0x0062BCB0 XB1.0 ?.
void HighProcess::Update(MobileObject* apRef)
{
    char string[300];
    if (!apRef || !apRef->Get3D() || ((apRef->GetFormFlags() & 32) ? true : false) || ((UInt8)(apRef->GetFormFlags() >> 11) & 1) || !apRef->GetParentCell()
        || apRef->GetParentCell()->cCellState != 6)
        return;
    if (apRef->IsActor() && eFadeState == 4)
        return;
    if (eFadeState == 3)
        return;
    if (!pAnimation || static_cast<ManagePackAnimation*>(pAnimation)->GetAnimsLoading())
        return;
    {
        Actor* apActor = 0;
        if (apRef->IsActor())
            apActor = (Actor*)apRef;
        fGreetingTimer = fGreetingTimer - appTimer.GetSeconds();
        UInt8 safePoint = bSkippedUpdate;
        this->bSkippedUpdate = 0;
        if (apActor)
        {
            if (safePoint)
                apActor->MoveToSafePoint();
            if (pBoneLOD && apActor->Get3D() && !apActor->GetHorse())
                EvaluateBoneLod(apActor);
            if (bCheckDeadTalk)
                CheckForDeadBodies(apActor);
            if (bDetectLifeDetected || DetectLifeEffect::bPlayerDetectingLife)
                bDetectLifeDetected = DetectLifeEffect::CheckActorDetected(apActor, bDetectLifeDetected);
            if (apActor->IsUnConscious())
            {
                apActor->PickAnimations(1.0f, 1.0f);
                apRef->GetCurrentAIProcess()->ComputeLastTimeProcessed();
                return;
            }
            if (!pSaveLoadGame->GetLoading() && apActor->IsInCombat(true) && !apActor->GetCombatController())
            {
                TESObjectREFR* PackageTargetRef = apActor->GetCurrentPackageTarget();
                bool continuing = false;
                if (apActor->IsFleeing(false))
                    continuing = true;
                apActor->EndInterruptPackage();
                EnterCombat(apActor, (Actor*)PackageTargetRef, continuing, continuing, 0, 0, 0, 0, 0, 1);
                return;
            }
            if (bSayGoodByePlayer && !Tile::GetMenuByClass(Interface::eDialogMenu))
            {
                SayGoodBye(apActor);
                this->bSayGoodByePlayer = 0;
                return;
            }
            if (apActor->IsPointDeepUnderwater(apActor->data.Location, apActor->GetParentCell(), 0.5f))
            {
                if (pTorch)
                    apActor->RemoveWornItem(pTorch->pContainerObj, 1, 0, 0, 0);
            }
            else if (!(this->fTorchEvalTimer <= 0.0f) && (apActor->GetParentCell()->GetInterior() || !(this->fTorchEvalTimer > *fTorchEvaluationTimer.GetFloatPtr())))
                this->fTorchEvalTimer = this->fTorchEvalTimer - appTimer.GetSeconds();
            else
                apActor->UseTorch();
            if (fDetectionModifierTimer > 0.0f)
                fDetectionModifierTimer = fDetectionModifierTimer - appTimer.GetSeconds();
            else
                fDetectionModifer = 0.0f;
            if (bUnequippedArmorToSwim)
            {
                fReEquipArmorTimer = fReEquipArmorTimer - appTimer.GetSeconds();
                if (!apActor->IsPointDeepUnderwater(apActor->data.Location, apActor->GetParentCell(), 0.5f))
                {
                    if (this->fReEquipArmorTimer <= 0.0f)
                    {
                        ProcessRemoveWorn(apActor, false, false);
                        this->bUnequippedArmorToSwim = 0;
                    }
                }
                else
                    this->fReEquipArmorTimer = *((Setting*)&fReEquipArmorTime.uValue.f)->GetFloatPtr();
            }
            if (apActor != pPlayer)
                apActor->Heal();
            bool changed = false;
            bool neverToRun = false;
            TESPackage* current = GetPackageThatIsRunning();
            if (apActor != pPlayer && apActor->GetHorse() && apActor->IsNPC() && current && current->GetPackType() == 0x16
                && !apActor->GetHorse()->IsAnOwner(apActor, true))
            {
                apActor->EndInterruptPackage();
                return;
            }
            if (fScriptPackageEndTime != 0.0f)
            {
                float fhour = appCalendar.GetHour();
                float elapsed = (float)fabs(fhour - fPackageStartTime);
                elapsed = (float)(elapsed * 100.0);
                if (elapsed >= this->fScriptPackageEndTime)
                {
                    fPackageEvalTimer = 0.0f;
                    changed = true;
                    AddToProcedureIndexRunning(apActor, 3);
                    Script::SetActionFlag(current, apActor->GetExtra(), 0x400);
                    if (current && current->GetOncePerDay())
                        apActor->GetExtra()->SetRunOnceExtraPackage(current, appCalendar.GetDay());
                }
            }
            if (pCurrentPackage)
                neverToRun = this->pCurrentPackage->IsNeverToRun();
            if (apActor != pPlayer && !pRunOncePackage && (!pCurrentPackage || !pCurrentPackage->IsInterruptPackage()))
                changed = CheckforNewPackage(apActor, neverToRun);
            if (changed || (!GetPackageThatIsRunning() && !bCompleteMovement))
            {
                ClearCurrentDataforProcess(apActor);
                current = GetPackageThatIsRunning();
                if (apActor->GetHorse() && pCurrentPackage && !((UInt8)(pCurrentPackage->PackData.iPackFlags >> 23) & 1))
                {
                    if (!apActor->GetHorse()->IsMountPointClear())
                    {
                        apActor->GetHorse()->InitiateClearMountPositionPackage();
                        fTalkTimer = 0.0f;
                    }
                    apActor->InitiateDisMountHorsePackage();
                    return;
                }
                PackageTarget* ptarg;
                if (current && (ptarg = current->pPackTarg) != 0 && ptarg->GetTargType())
                    iNumberItemsActivate = ptarg->GetTargValue();
            }
            if (!this->pRunOncePackage)
            {
                switch (GetSitSleepState())
                {
                case SIT_SLEEP_WANT_TO_STAND:
                case SIT_SLEEP_WANT_TO_WAKE:
                    if (apActor->GetHorse())
                        apActor->InitiateDisMountHorsePackage();
                    else
                        apActor->InitiateGetUpPackage();
                    break;
                case SIT_SLEEP_WANT_TO_SIT:
                case SIT_SLEEP_WAITING_FOR_SIT_ANIM:
                    if (apActor->GetHorse())
                        apActor->InitiateMountHorsePackage((Creature*)apActor->GetHorse());
                    break;
                }
            }
            current = GetPackageThatIsRunning();
            RandomlyPlaySpecialIdles(apActor);
            if (changed)
            {
                apActor->AlertAccompanyToPackageChange();
                SetLocationForPackage(apActor);
            }
            if (!GetRunOncePackage() && current && !current->IsInterruptPackage() && pCurrentPackage
                && Procedure_Action[pCurrentPackage->ePROCEDURE_TYPE][iCurrentProcedureIndex])
            {
                if (ContinuingPackageforPC()
                    || (((current->PackData.iPackFlags & 512) ? true : false) && ((current->PackData.iPackFlags & 1) ? true : false) && apActor->GetParentCell()
                        && apActor->GetParentCell()->IsActorCellOwner(apActor)))
                {
                    CreateFollownoEscort(apActor, false);
                    current = GetPackageThatIsRunning();
                }
            }
            if (fAwarePlayerTimer > 0.0f)
            {
                float remaining = this->fAwarePlayerTimer - appTimer.GetSeconds();
                this->fAwarePlayerTimer = remaining;
                if (remaining <= 0.0f && !apActor->IsFleeing(false))
                {
                    this->fAwarePlayerTimer = 0.0f;
                    EndMoveMessage(apActor);
                    SetRunOncePackage(0);
                    ClearActionHeadTrackTarget();
                    pTarget = 0;
                    current = GetPackageThatIsRunning();
                }
            }
            ResetTarget();
            if (apActor != pPlayer)
            {
                if ((GetAlert() || bWeaponAlertDrawn) && !GetWeaponDrawn())
                    apActor->SetWantWeaponDrawn(1);
                else if (!GetAlert() && !this->bWeaponAlertDrawn && GetWeaponDrawn() && !apActor->IsInCombat(true)
                    && (!pWeapon || GetSheathedWeaponBone(apActor->GetBiped())))
                    apActor->SetWantWeaponDrawn(0);
            }
            if (current && current->GetPackType() == 0x12 && pTarget
                && GetProcessLevel() != ((MobileObject*)pTarget)->GetCurrentProccesType())
            {
                apActor->EndDialogue();
                current = GetPackageThatIsRunning();
                ResetTarget();
            }
            if (apActor->GetHorse() && !apActor->GetSitSleepState() && current && current->GetPackType() != 0x16)
                apActor->PlaceActorOnHorse(apActor->GetHorse());
            if (!apActor->GetHorse() && !apActor->IsFeeding() && GetSitSleepState() && GetSitSleepState() != SIT_SLEEP_IS_SLEEPING && GetSitSleepState() != SIT_SLEEP_IS_SITTING)
            {
                if (current && Procedure_Action[current->GetProcedureType()][GetProcedureIndexPackingRunning()] == 0x16)
                {
                    if (!ProcessGetUp(apActor))
                        return;
                }
                else if (!SitOrSleep(apActor))
                {
                    if (pCurrentFurniture)
                        ProcessGetUpOneHour(apActor);
                    else
                        SetSitSleepState(apActor, SIT_SLEEP_NORMAL, 0, 0x7F);
                }
            }
            if (current && current->ePROCEDURE_TYPE != PACKAGE_PROCEDURE_NONE)
            {
                UInt32 uiProcedure;
                DebugText* pdText = DebugText::Instance(1);
                const char* pText = pdText->GetDebugText((float)iConsoleTextXPos.uValue.i,
                    (float)(iConsoleTextYPos.uValue.i - iConsoleLineSpacing), 1);
                if (current->pPackLoc && current->pPackLoc->IsLocationGeneric()
                    && (uiProcedure = current->ePROCEDURE_TYPE, Procedure_Action[uiProcedure][GetProcedureIndexPackingRunning()] != 0x2C))
                {
                    if (!pGenericLocation)
                    {
                        SetLocationForPackage(apActor);
                        SetProcedureIndexRunning(0);
                    }
                    else if (((TESObjectREFR*)pGenericLocation)->IsFurniture() && !apActor->GetSitSleepState())
                        SetProcedureIndexRunning(0);
                }
                if (apActor != pPlayer && (sMoveMode & 0xF) && (GetSitSleepState() == SIT_SLEEP_IS_SLEEPING || GetSitSleepState() == SIT_SLEEP_IS_SITTING))
                {
                    if (apActor->GetHorse())
                        apActor->GetOffHorseQuick();
                    else if (this->pCurrentFurniture)
                        apActor->GetOutofFurnitureQuick();
                    else
                        SetSitSleepState(apActor, SIT_SLEEP_NORMAL, 0, 0x7F);
                }
                uiProcedure = current->ePROCEDURE_TYPE;
                switch (Procedure_Action[uiProcedure][GetProcedureIndexPackingRunning()])
                {
                case 0:
                    ProcessTravel(apActor, changed, 1, -1);
                    break;
                case 40:
                    ProcessSummonCreatureDefend(apActor);
                    break;
                case 30:
                    ProcessUseItemAt(apActor);
                    break;
                case 33:
                    ProcessSurface(apActor);
                    break;
                case 37:
                    ProcessRemoveWorn(apActor, true, false);
                    break;
                case 39:
                    ProcessClearMountPosition(apActor);
                    break;
                case 41:
                    ProcessMovementBlockedWait(apActor);
                    break;
                case 2:
                    ProcessActivate(apActor, true);
                    break;
                case 35:
                    ProcessChooseSpell(apActor);
                    break;
                case 27:
                    ProcessAim(apActor);
                    break;
                case 28:
                    ProcessNotify(apActor);
                    break;
                case 26:
                    ProcessCast(apActor);
                    break;
                case 3:
                    ProcessAquire(apActor);
                    break;
                case 36:
                    ProcessFleeNonCombat(apActor);
                    break;
                case 38:
                    HighProcess::ProcessSearchforTarget(apActor);
                    break;
                case 29:
                    ProcessAccompany(apActor);
                    break;
                case 31:
                    ProcessVampireFeed(apActor);
                    break;
                case 32:
                    ProcessAmbushWait(apActor);
                    break;
                case 43:
                    ProcessTakeBackItem(apActor);
                    break;
                case 34:
                    if (!GetCurrentSpell())
                        AddToProcedureIndexRunning(apActor, 1);
                    break;
                case 13:
                {
                    if (!pTarget)
                        SetTargetForPackage(apActor);
                    TESObjectREFR* PackageTargetRef = pTarget;
                    if (!PackageTargetRef)
                    {
                        AddToProcedureIndexRunning(apActor, 1);
                        apActor->ClearMoveMode(0x30);
                        break;
                    }
                    if (current->GetPackType() == 0x12 && PackageTargetRef == pPlayer)
                    {
                        apActor->EndInterruptPackage();
                        apActor->ClearMoveMode(0x30);
                        break;
                    }
                    if (current->GetPackType() == 1)
                    {
                        if (pPlayer->GetNumberOfFollowers() >= iNumberActorsAllowedToFollowPlayer.uValue.i)
                        {
                            apActor->ClearMoveMode(0x30);
                            break;
                        }
                        AddToProcedureIndexRunning(apActor, 1);
                        apActor->ClearMoveMode(0x30);
                        break;
                    }
                    if (PackageTargetRef->GetDeleted() || PackageTargetRef->GetDisabled())
                    {
                        if (PackageTargetRef->GetDeleted())
                            current->SetNeverRun(PackageTargetRef, true);
                        AddToProcedureIndexRunning(apActor, 1);
                        apActor->ClearMoveMode(0x30);
                        break;
                    }
                    if (PackageTargetRef->IsDead(true))
                    {
                        current->SetNeverRun(pTarget, true);
                        apActor->InitiateDeadReaction((Actor*)pTarget);
                        return;
                    }
                    if (current->GetPackType() != 0x12 && !((UInt8)(current->PackData.iPackFlags >> 16) & 1))
                    {
                        if (apActor->GetCurrentPackage()->GetPackType() == 1)
                        {
                            float distance = (float)current->pPackTarg->GetTargValue();
                            if (apActor->GetDistanceFromReference(pTarget, false) > distance)
                                AddToProcedureIndexRunning(apActor, 1);
                        }
                        else if (current->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_NPC)
                        {
                            float fhour = appCalendar.GetHour();
                            if (fhour >= *fAIConversationExploreTime.GetFloatPtr() + this->fDetectListTimer)
                            {
                                this->fDetectListTimer = fhour;
                                AddToProcedureIndexRunning(apActor, -1);
                            }
                        }
                        else
                        {
                            if (apActor->GetCurrentPackage()->GetPackType() == 2 && pTarget && pTarget->IsActor()
                                && pTarget != pPlayer)
                            {
                                Actor* leader = (Actor*)pTarget;
                                TESPackage* leaderPackage = leader->GetCurrentPackage();
                                if (leaderPackage && leaderPackage->GetPackType() == 1)
                                    leader->pCurrentProcess->iCurrentProcedureIndex = 1;
                                else
                                    AddToProcedureIndexRunning(apActor, -2);
                            }
                            SInt32 value = current->pPackTarg->GetTargValue();
                            if (value <= 0)
                                value = 200;
                            float range;
                            if (pTarget == pPlayer)
                                range = (float)value;
                            else if (apActor->GetParentCell()->GetInterior())
                                range = *((Setting*)&fAIEscortWaitDistanceInterior.uValue.f)->GetFloatPtr();
                            else
                                range = value * *((Setting*)&fAIEscortWaitDistanceExterior.uValue.f)->GetFloatPtr();
                            if (pTarget->IsActor() && pTarget && !((Actor*)pTarget)->IsMoving() && pTarget != pPlayer)
                            {
                                if (apActor->GetDistanceFromReference(pTarget, false) <= range)
                                    AddToProcedureIndexRunning(apActor, 1);
                            }
                            else if (apActor->GetDistanceFromReference(pTarget, false) <= range * 0.5)
                                AddToProcedureIndexRunning(apActor, 1);
                        }
                    }
                    apActor->ClearMoveMode(0x30);
                    break;
                }
                case 12:
                    ProcessDialogue(apActor);
                    break;
                case 16:
                    ProcessGreet(apActor, 0, 0, 0, 1);
                    break;
                case 20:
                    ProcessGreetDead(apActor);
                    break;
                case 21:
                    ProcessWarning(apActor);
                    break;
                case 22:
                    ProcessGetUp(apActor);
                    break;
                case 24:
                    if (!DismountTheHorse(apActor))
                        AddToProcedureIndexRunning(apActor, 1);
                    break;
                case 23:
                    if (!MountTheHorse(apActor))
                        AddToProcedureIndexRunning(apActor, 1);
                    break;
                case 17:
                    if (!pTarget)
                    {
                        SetTargetForPackage(apActor);
                        if (!pTarget)
                        {
                            AddToProcedureIndexRunning(apActor, 1);
                            if (!this->bCompleteMovement)
                                EndMoveMessage(apActor);
                        }
                    }
                    if (pTarget && pTarget != pPlayer)
                        CreateFollowforEscort(apActor, current, 0);
                    AddToProcedureIndexRunning(apActor, 1);
                    break;
                case 14:
                    ProcessActivate(apActor, false);
                    break;
                case 1:
                    ProcessWander(apActor);
                    break;
                case 4:
                    ProcessSleep(apActor);
                    break;
                case 18:
                    ProcessObserveCombat(apActor);
                    break;
                case 5:
                    ProcessEat(apActor);
                    break;
                case 6:
                    ProcessFollow(apActor, 1, -1, 0);
                    break;
                case 7:
                    ProcessEscort(apActor);
                    break;
                case 8:
                    ProcessAlarm(apActor);
                    break;
                case 15:
                {
                    TESObjectREFR* PackageTargetRef = pTarget;
                    DetectionState* pdetect = GetDetectionState((Actor*)PackageTargetRef);
                    if (PackageTargetRef)
                    {
                        if (!pdetect)
                            InsertIntoDetectionArray((Actor*)PackageTargetRef, DETECTION_SEEN);
                        else
                            pdetect->eDetectionLevel = DETECTION_SEEN;
                    }
                    ProcessPursue(apActor, 0, 1, -1);
                    break;
                }
                case 10:
                    ProcessFlee(apActor);
                    break;
                case 42:
                    ProcessUnequipArmor(apActor);
                    break;
                case 44:
                {
                    if (!this->pRunOncePackage)
                        this->fScriptPackageEndTime = 0.0f;
                    UInt32 procedure = current->ePROCEDURE_TYPE;
                    if (procedure == 1 || procedure == 5 || procedure == 4)
                    {
                        AddToProcedureIndexRunning(apActor, -1);
                        return;
                    }
                    if (procedure == 0x1E && current->pPackTarg && !current->pPackTarg->GetTargValue())
                    {
                        AddToProcedureIndexRunning(apActor, -3);
                        return;
                    }
                    if (!current->ePROCEDURE_TYPE)
                    {
                        if (!current->IsActorAtLocation(apActor, false, -1.0f))
                        {
                            AddToProcedureIndexRunning(apActor, -1);
                            return;
                        }
                        TESObjectREFR* PackageLocationRef = 0;
                        if (current->pPackLoc)
                            PackageLocationRef = current->pPackLoc->GetLocReference();
                        if (pGenericLocation)
                            PackageLocationRef = (TESObjectREFR*)pGenericLocation;
                        if (((PackageLocationRef && PackageLocationRef->GetObjectReference() == pXMarkerHeading)
                                || (current->pPackLoc && current->pPackLoc->GetLocType() == PLT_EDITORLOC))
                            && !DidPathingFail() && !apActor->GetSitSleepState() && !GetForceRotate())
                        {
                            float ftargetangle;
                            if (PackageLocationRef)
                                ftargetangle = PackageLocationRef->GetData()->Angle.z;
                            else
                                ftargetangle = apActor->GetStartingAngle().z;
                            if (ftargetangle < 0.0f)
                                ftargetangle = fmod(ftargetangle, 6.2831855f) + 6.2831854820251465;
                            else if (ftargetangle >= 6.2831854820251465)
                                ftargetangle = fmod(ftargetangle, 6.2831855f);
                            float out = 0.0f;
                            float diff = (float)fabs(PathHigh::GetActorAngleDelta(apActor, ftargetangle, out));
                            if (diff > (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369))
                            {
                                PathHigh::RotateActor(apActor, ftargetangle, 1);
                                return;
                            }
                            apActor->ClearMoveMode(0x30);
                        }
                    }
                    else
                    {
                        if (current->GetPackType() == 3 || current->GetPackType() == 4)
                        {
                            AddToProcedureIndexRunning(apActor, -1);
                            return;
                        }
                        if (procedure == 7 && !current->IsActorAtLocation(apActor, false, -1.0f))
                        {
                            AddToProcedureIndexRunning(apActor, -1);
                            return;
                        }
                    }
                    EndMoveMessage(apActor);
                    if (bContinuingPackageforPC)
                    {
                        AddToProcedureIndexRunning(apActor, -1);
                        SetCurrentActionComplete(0);
                        return;
                    }
                    Script::SetActionFlag(current, apActor->GetExtra(), 0x400);
                    if (current->GetOncePerDay())
                        apActor->GetExtra()->SetRunOnceExtraPackage(current, appCalendar.GetDay());
                    if (current->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_AQUIRE_GENERIC)
                    {
                        if (GetCurrentActionComplete())
                            return;
                        AddToProcedureIndexRunning(apActor, -1);
                        return;
                    }
                    if (Interface::GetTargetREFR() == apActor)
                    {
                        sprintf(string, "%s is done with %s", apActor->GetFullName(), PackageTypeNames[pCurrentPackage->GetPackType()]);
                        if (!pText || _mbsicmp((unsigned char*)string, (unsigned char*)pText))
                            Interface::PrintLine(string);
                    }
                    if (current->packSched.GetDuration())
                        break;
                    pTarget = 0;
                    if (this->pRunOncePackage && !ContinuingPackageforPC())
                    {
                        if (this->pRunOncePackage)
                            delete this->pRunOncePackage;
                        this->pRunOncePackage = 0;
                    }
                    else if (pCurrentPackage->GetIsCreated())
                    {
                        TESPackage* old = pCurrentPackage;
                        if (old->IsInterruptPackage())
                        {
                            apActor->RemoveChange(0x30000);
                            if (apActor->GetExtra()->GetPackageExtra())
                            {
                                apActor->GetCurrentAIProcess()->pCurrentPackage = apActor->GetExtra()->GetPackageExtra();
                                apActor->AddChangeFlagsForPackage(apActor->pCurrentProcess->pCurrentPackage);
                                apActor->GetCurrentAIProcess()->iCurrentProcedureIndex = apActor->GetExtra()->GetPackageExtraIndex();
                                apActor->GetCurrentAIProcess()->SetTarget(apActor->GetExtra()->GetPackageExtraTarget());
                                apActor->SetActionComplete(apActor->GetExtra()->GetPackageExtraComplete());
                                apActor->GetCurrentAIProcess()->SetTargetActivated(apActor->GetExtra()->GetPackageExtraActivate());
                                apActor->GetExtra()->RemovePackageExtra();
                            }
                            else
                            {
                                apActor->pCurrentProcess->pCurrentPackage = 0;
                                apActor->pCurrentProcess->iCurrentProcedureIndex = 0;
                                apActor->pCurrentProcess->SetTarget(0);
                                apActor->SetActionComplete(0);
                                apActor->pCurrentProcess->SetTargetActivated(0);
                                apActor->pCurrentProcess->CheckforNewPackage(apActor, false);
                            }
                        }
                        else
                            pCurrentPackage = 0;
                        if (old)
                            delete old;
                        if (!this->bCompleteMovement)
                            EndMoveMessage(apActor);
                    }
                    if (pCurrentPackage
                        && (pCurrentPackage->GetOncePerDay() || ((pCurrentPackage->PackData.iPackFlags & 2) ? true : false)
                            || ((pCurrentPackage->PackData.iPackFlags & 4) ? true : false)))
                        this->fPackageEvalTimer = 0.0f;
                    if (pAquireObject)
                        operator delete((void*)pAquireObject);
                    pAquireObject = 0;
                    pItemBeingUsed = 0;
                    while (!ObjectList.IsEmpty())
                    {
                        ObjectstoAquire* pobj = ObjectList.m_item;
                        if (pobj)
                            operator delete(pobj);
                        ObjectList.Remove(pobj);
                    }
                    this->fDetectListTimer = 0.0f;
                    pGenericLocation = 0;
                    GenericLocationsList.RemoveAll();
                    break;
                }
                }
                if (GetSitSleepState() == SIT_SLEEP_IS_SITTING && apActor->GetHorse())
                    apActor->GetHorse()->Update(appTimer.GetSeconds());
            }
        }
        if (apActor->Get3D() && (apActor != pPlayer || pPlayer->b3rdPerson))
            apActor->PickAnimations(1.0f, 1.0f);
        if (bUseBackgroundPathing.uValue.b && pPathBuilder)
        {
            if (pPathBuilder->ActorHasPathQueued(apActor))
                return;
            pPathBuilder->RemovePathForActor(apActor);
        }
    }
    apRef->GetCurrentAIProcess()->ComputeLastTimeProcessed();
}

// Whether an anim group is an attack.
// GLOBAL PC1.2.1 0x00B36C60 XB1.2.1 ? PC1.2 0x00B36C60 PC1.1 0x00AF5C18 PC1.0 0x00ADCC50 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBowHoldTimer;

// Heading of a marker in [0, 2pi). Inlined.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float UseItem_MarkerHeading(TESObjectREFR* apMarker)
{
    float heading = apMarker->GetData()->Angle.z;
    if (heading < 0.0f)
        heading = fmod(heading, 6.2831855f) + 6.2831854820251465;
    else if (heading >= 6.2831854820251465)
        heading = fmod(heading, 6.2831855f);
    return heading;
}

// Whether the actor still has to turn towards a heading. Inlined.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool UseItem_MustTurn(Actor* apActor, float afHeading)
{
    float funused = 0.0f;
    float diff = (float)fabs(PathHigh::GetActorAngleDelta(apActor, afHeading, funused));
    return diff > (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369);
}

// Use-item-at procedure step.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0063D0C0 XB1.2.1 0x823DB710 PC1.2 0x0063CF80 PC1.1 0x006269A0 PC1.0 0x00626BD0 XB1.0 ?.
bool HighProcess::ProcessUseItemAt(Actor* apActor)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (apActor->GetDistanceFromReference(pPlayer, false) > fAIIdleAnimationDistance.uValue.f)
        return true;
    if (pItemBeingUsed)
    {
        UInt32 category = eUseItem;
        if (category != TESPackage::GetObjectTypeFromForm(pItemBeingUsed) && category)
        {
            FreeUpSpecialIdle(apActor);
            AddToProcedureIndexRunning(apActor, -2);
            return false;
        }
    }
    SInt32 irand = Random() % 100;
    TESObjectREFR* pHeadRef = 0;
    TESObjectREFR* locRef = 0;
    TESForm* pFormObject = 0;
    TESForm* weapon = 0;
    SInt32 icount = 0;
    PackageLocation* ploc = pPack->pPackLoc;
    TESActorBase* base = apActor->GetActorBase(false);
    InventoryChanges* pchangecont = InventoryChanges::GetInventoryChanges(apActor, base ? static_cast<TESContainer*>(base) : 0);
    PackageTarget* ptarg = pPack->pPackTarg;
    if (ploc && ploc->GetLocReference())
        locRef = ploc->GetLocReference();
    if (!pPack->IsActorAtLocation(apActor, false, -1.0f))
    {
        AddToProcedureIndexRunning(apActor, -1);
        return false;
    }
    if (apActor->GetAnimAction() == ANIM_ACTION_NONE && locRef && locRef->GetObjectReference() == pXMarkerHeading)
    {
        float ftargetangle = locRef->GetData()->Angle.z;
        if (ftargetangle < 0.0f)
            ftargetangle = fmod(ftargetangle, 6.2831855f) + 6.2831854820251465;
        else if (ftargetangle >= 6.2831854820251465)
            ftargetangle = fmod(ftargetangle, 6.2831855f);
        float funused = 0.0f;
        if ((float)fabs(PathHigh::GetActorAngleDelta(apActor, ftargetangle, funused)) > (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369))
        {
            PathHigh::RotateActor(apActor, ftargetangle, 1);
            SetActionHeadTrackTarget(0);
            return false;
        }
        apActor->ClearMoveMode(0x30);
        ClearActionHeadTrackTarget();
        apActor->SetLocationOnReference(locRef->GetLocationOnReference());
        apActor->SetHeading(locRef->GetData()->Angle.z);
        EndMoveMessage(apActor);
    }
    float* actorPos = ((float*)&apActor->GetLocationOnReference());
    float* playerPos = ((float*)&pPlayer->GetLocationOnReference());
    NiPoint3 movedir(playerPos[0] - actorPos[0], playerPos[1] - actorPos[1], playerPos[2] - actorPos[2]);
    bool binsideangle = false;
    {
        float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
        float fignore;
        float fdiff = (float)fabs(PathHigh::GetActorAngleDelta(apActor, ftargetangle, fignore));
        if (fdiff < 0.7853981633974483f)
            binsideangle = true;
    }
    if (ptarg)
    {
        if (ploc && ploc->GetLocReference())
            locRef = ploc->GetLocReference();
        TESObjectREFR* pRef;
        if (locRef && locRef->GetObjectReference() == pXMarkerHeading)
        {
            pHeadRef = locRef->GetExtra()->GetXTarget();
            pRef = pHeadRef;
        }
        else
        {
            pHeadRef = locRef;
            pRef = locRef;
        }
        icount = ptarg->GetTargValue();
        if (!ptarg->GetTargType())
        {
            SetTarget(ptarg->GetTargReference());
            pFormObject = pTarget->GetObjectReference();
            this->eUseItem = (PACKAGE_OBJECT_TYPE)(TESPackage::GetObjectTypeFromForm(pTarget->GetObjectReference()));
            pRef = pHeadRef;
        }
        else if (ptarg->GetTargType() == PTT_OBJECT)
        {
            pFormObject = ptarg->GetTargObject();
            this->eUseItem = (PACKAGE_OBJECT_TYPE)(TESPackage::GetObjectTypeFromForm(pFormObject));
        }
        else if (ptarg->GetTargType() == PTT_TYPE)
            this->eUseItem = ptarg->GetTargObjectType();
        if (!this->eUseItem)
        {
            if (!pRef)
                pRef = locRef;
            if (pRef)
            {
                SetTarget(pRef);
                pFormObject = pRef->GetObjectReference();
                this->eUseItem = (PACKAGE_OBJECT_TYPE)(TESPackage::GetObjectTypeFromForm(pRef->GetObjectReference()));
            }
            else if (pGenericLocation)
            {
                SetTarget((TESObjectREFR*)pGenericLocation);
                pFormObject = ((TESObjectREFR*)pGenericLocation)->GetObjectReference();
                this->eUseItem = (PACKAGE_OBJECT_TYPE)(TESPackage::GetObjectTypeFromForm(((TESObjectREFR*)pGenericLocation)->GetObjectReference()));
            }
            else
                this->eUseItem = POTYPE_NONE;
        }
    }
    else
        this->eUseItem = POTYPE_NONE;
    if (GetCurrentWeapon(true) && GetCurrentWeapon(true)->pContainerObj && GetCurrentWeapon(true)->pContainerObj->GetFormType() == WEAP_ID)
        weapon = GetCurrentWeapon(true)->pContainerObj;
    switch (this->eUseItem)
    {
    case POTYPE_ACTI:
        break;
    case POTYPE_ARMO:
    {
        TESForm* armor;
        PackageTarget* ppackageTarget = pPack->pPackTarg;
        if (ppackageTarget->GetTargType() == PTT_OBJECT)
            armor = ppackageTarget->GetTargObject();
        else if (!ppackageTarget->GetTargType())
            armor = ppackageTarget->GetTargReference()->GetObjectReference();
        else
            return false;
        TESBipedModelForm* pmodel = static_cast<TESBipedModelForm*>((TESObjectARMO*)armor);
        if (pmodel->FillsBipedSlot(BO_SHIELD, false) && !apActor->GetBlocked())
            apActor->SetBlock(1);
        return false;
    }
    case POTYPE_CLOT:
    case POTYPE_COMBATWEAR:
    {
        PackageTarget* ptarget = pPack->pPackTarg;
        if (!CheckIfHasObject(apActor, 1))
        {
            AddToProcedureIndexRunning(apActor, 2);
            FreeUpSpecialIdle(apActor);
            if (!bCompleteMovement)
                EndMoveMessage(apActor);
            return false;
        }
        TESForm* pobj;
        if (ptarget->GetTargType() == PTT_OBJECT)
            pobj = ptarget->GetTargObject();
        else if (!ptarget->GetTargType())
            pobj = ptarget->GetTargReference()->GetObjectReference();
        else
            break;
        if (!pobj)
            break;
        TESObjectARMO* pshield = dynamic_cast<TESObjectARMO*>(pobj);
        if (!pshield || !TESBipedModelForm::GetFormAsBipedModel(pshield)->FillsBipedSlot(BO_SHIELD, false))
            break;
        if (!apActor->GetCurrentAIProcess()->GetCurrentShield(true))
            apActor->EquipObject(pshield, 1, 0, 1, 0);
        apActor->SetAlert(true);
        if (icount > 0 && iArrowsFired >= icount && apActor->GetAnimAction() == ANIM_ACTION_NONE
            && apActor->GetAnimation()->SpecialIdleDonePlaying())
        {
            AddToProcedureIndexRunning(apActor, 2);
            FreeUpSpecialIdle(apActor);
            apActor->SetBlock(0);
            apActor->SetAlert(false);
            if (!this->bCompleteMovement)
                EndMoveMessage(apActor);
            return true;
        }
        if (locRef && locRef->GetObjectReference() == pXMarkerHeading)
        {
            float ftargetangle = locRef->GetData()->Angle.z;
        if (ftargetangle < 0.0f)
            ftargetangle = fmod(ftargetangle, 6.2831855f) + 6.2831854820251465;
        else if (ftargetangle >= 6.2831854820251465)
            ftargetangle = fmod(ftargetangle, 6.2831855f);
        float funused = 0.0f;
            if ((float)fabs(PathHigh::GetActorAngleDelta(apActor, ftargetangle, funused)) > (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369))
            {
                SetActionHeadTrackTarget(0);
                PathHigh::RotateActor(apActor, ftargetangle, 1);
                return false;
            }
            apActor->ClearMoveMode(0x30);
        }
        if (pHeadRef)
            SetActionHeadTrackTarget(pHeadRef);
        if (0.0f < fUseItemTimer || 0.0f == fUseItemTimer || !(0.0f > fHoldAttackTimer))
        {
            apActor->SetBlock(0);
            this->fUseItemTimer = 0.8f;
        }
        else
        {
            apActor->SetBlock(1);
            this->fHoldAttackTimer = 1.5f;
        }
        this->fHoldAttackTimer = this->fHoldAttackTimer - appTimer.GetSeconds();
        break;
    }
    case POTYPE_WEAP:
    case POTYPE_WEAP_NONE:
    case POTYPE_WEAP_MELEE:
    case POTYPE_WEAP_RANGED:
    {
        PackageTarget* ptarget = pPack->pPackTarg;
        if (!CheckIfHasObject(apActor, 1) && this->eUseItem != POTYPE_WEAP_NONE)
        {
            AddToProcedureIndexRunning(apActor, 2);
            FreeUpSpecialIdle(apActor);
            if (!this->bCompleteMovement)
                EndMoveMessage(apActor);
            return false;
        }
        if (weapon)
        {
            if (ptarget->GetTargType() == PTT_OBJECT)
            {
                if (weapon != ptarget->GetTargObject())
                    apActor->EquipObject((TESBoundObject*)ptarget->GetTargObject(), 1, 0, 1, 0);
            }
            else if (!ptarget->GetTargType())
            {
                if (weapon != ptarget->GetTargReference()->GetObjectReference())
                {
                    TESObjectREFR* weaponRef = ptarget->GetTargReference();
                    apActor->EquipObject(weaponRef->GetObjectReference(), 1, &ptarget->GetTargReference()->m_Extra, 1, 0);
                }
            }
        }
        if (icount > 0 && iArrowsFired >= icount && apActor->GetAnimAction() == ANIM_ACTION_NONE)
        {
            AddToProcedureIndexRunning(apActor, 2);
            FreeUpSpecialIdle(apActor);
            if (!this->bCompleteMovement)
                EndMoveMessage(apActor);
            return true;
        }
        if (this->fHoldAttackTimer <= 0.0f && apActor->GetAnimAction() == ANIM_ACTION_NONE && pHeadRef && !pHeadRef->IsActor() && irand > 0x46
            && iArrowsFired > 7)
        {
            SetWantWeaponDrawn(0);
            SetAlert(0);
            CreateTravelToTarget(apActor, pHeadRef);
            return false;
        }
        if (!pPack->IsActorAtLocation(apActor, false, -1.0f))
        {
            AddToProcedureIndexRunning(apActor, -1);
            return false;
        }
        if (GetCurrentWeapon(true))
        {
            weapon = 0;
            if (GetCurrentWeapon(true)->pContainerObj && GetCurrentWeapon(true)->pContainerObj->GetFormType() == WEAP_ID)
                weapon = GetCurrentWeapon(true)->pContainerObj;
        }
        if (this->eUseItem == POTYPE_WEAP_NONE)
        {
            if (weapon)
                apActor->UnEquipObject((TESBoundObject*)weapon, 1, 0, false, false, false);
        }
        else if (this->eUseItem == POTYPE_WEAP_RANGED)
        {
            ItemChange* pchange = 0;
            if (!weapon || (((TESObjectWEAP*)weapon)->GetWeaponType() != WEAPON_MARKSMAN_BOW && ((TESObjectWEAP*)weapon)->GetWeaponType() != WEAPON_STAFF))
            {
                SInt32 attackDelta = 0;
                TESForm* equip = 0;
                if (pTarget || pFormObject)
                {
                    pchange = pchangecont->GetObjectInList(pTarget ? pTarget->GetObjectReference() : (TESBoundObject*)pFormObject, true, 0);
                    if (pchange && pchange->pContainerObj)
                        equip = pchange->pContainerObj;
                }
                else
                    equip = pchangecont->GetObjectbyPackObjType(POTYPE_WEAP_RANGED, attackDelta);
                if (equip)
                {
                    apActor->EquipObject((TESBoundObject*)equip, 1, 0, 1, 0);
                    if (GetCurrentWeapon(true))
                    {
                        weapon = 0;
                        if (GetCurrentWeapon(true)->pContainerObj && GetCurrentWeapon(true)->pContainerObj->GetFormType() == WEAP_ID)
                            weapon = GetCurrentWeapon(true)->pContainerObj;
                    }
                }
                else
                    AddToProcedureIndexRunning(apActor, 2);
                if (pchange)
                    delete pchange;
                pchange = 0;
            }
            if (!pAmmo)
            {
                pchange = apActor->GetBestAmmo();
                if (pchange)
                    apActor->EquipObject(pchange->pContainerObj, pchange->GetCount(), 0, 1, 0);
            }
            if (!GetCurrentAmmo(true) || (weapon && ((TESObjectWEAP*)weapon)->GetWeaponType() != WEAPON_MARKSMAN_BOW))
            {
                AddToProcedureIndexRunning(apActor, 2);
                if (!this->bCompleteMovement)
                    EndMoveMessage(apActor);
                return true;
            }
            if (pchange)
                delete pchange;
        }
        else if (this->eUseItem == POTYPE_WEAP_MELEE)
        {
            if (!weapon || ((TESObjectWEAP*)weapon)->GetWeaponType() == WEAPON_MARKSMAN_BOW || ((TESObjectWEAP*)weapon)->GetWeaponType() == WEAPON_STAFF)
            {
                ItemChange* pchange = 0;
                SInt32 attackDelta = 0;
                TESForm* equip = 0;
                if (pTarget || pFormObject)
                {
                    pchange = pchangecont->GetObjectInList(pTarget ? pTarget->GetObjectReference() : (TESBoundObject*)pFormObject, true, 0);
                    if (pchange && pchange->pContainerObj)
                        equip = pchange->pContainerObj;
                }
                else
                    equip = pchangecont->GetObjectbyPackObjType(POTYPE_WEAP_MELEE, attackDelta);
                if (equip)
                    apActor->EquipObject((TESBoundObject*)equip, 1, 0, 1, 0);
                else
                    AddToProcedureIndexRunning(apActor, 2);
                if (pchange)
                {
                    apActor->EquipObject(pchange->pContainerObj, 1, 0, 1, 0);
                    delete pchange;
                }
            }
        }
        if (locRef && locRef->GetObjectReference() == pXMarkerHeading)
        {
            float ftargetangle = locRef->GetData()->Angle.z;
        if (ftargetangle < 0.0f)
            ftargetangle = fmod(ftargetangle, 6.2831855f) + 6.2831854820251465;
        else if (ftargetangle >= 6.2831854820251465)
            ftargetangle = fmod(ftargetangle, 6.2831855f);
        float funused = 0.0f;
            if ((float)fabs(PathHigh::GetActorAngleDelta(apActor, ftargetangle, funused)) > (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369))
            {
                PathHigh::RotateActor(apActor, ftargetangle, 1);
                SetActionHeadTrackTarget(0);
                return false;
            }
            apActor->ClearMoveMode(0x30);
            ClearActionHeadTrackTarget();
            apActor->SetLocationOnReference(locRef->GetLocationOnReference());
            apActor->SetHeading(locRef->GetData()->Angle.z);
            EndMoveMessage(apActor);
            pHeadRef = locRef->GetExtra()->GetXTarget();
        }
        if (!GetWeaponDrawn())
        {
            apActor->SetWantWeaponDrawn(1);
            bWeaponAlertDrawn = 1;
        }
        else if (!(this->fUseItemTimer > 0.0f) && (apActor->GetAnimAction() == ANIM_ACTION_NONE || apActor->GetAnimAction() == ANIM_ACTION_BLOCK)
            && !(!(apActor->GetDistanceFromReference(pHeadRef, false) <= pPlayer->GetDistanceFromReference(apActor, false)) && binsideangle))
        {
            SInt32 irandom = Random() % 100;
            UInt32 action = 0xFF;
            if (GetCurrentWeapon(true) && GetCurrentWeapon(true)->pContainerObj && GetCurrentWeapon(true)->pContainerObj->GetFormType() == WEAP_ID
                && GetCurrentWeapon(true)->pContainerObj && ((TESObjectWEAP*)GetCurrentWeapon(true)->pContainerObj)->GetWeaponType() == WEAPON_MARKSMAN_BOW)
            {
                apActor->StartAttack(ANIM_GROUP_ATTACK_BOW);
                this->fHoldAttackTimer = *fBowHoldTimer.GetFloatPtr();
                iArrowsFired++;
                this->fUseItemTimer = 0.5f;
                if (!pHeadRef)
                    return false;
                AimArrowAtTarget(apActor, pHeadRef);
            }
            else if (this->bCompleteMovement)
            {
                if (GetAnimAction() == ANIM_ACTION_NONE)
                {
                    if (pHeadRef && pHeadRef->IsActor())
                    {
                        if (!((Actor*)pHeadRef)->IsMoving())
                        {
                            if (irandom >= 0x1E
                                && (((Actor*)pHeadRef)->GetAnimAction() == ANIM_ACTION_ATTACK || ((Actor*)pHeadRef)->GetAnimAction() == ANIM_ACTION_ATTACK_FOLLOW_THROUGH))
                            {
                                apActor->SetBlock(1);
                                this->fUseItemTimer = 1.2f;
                                return false;
                            }
                            if (irandom <= 10)
                                action = 0x18;
                            else if (irandom <= 20)
                                action = 0x1A;
                            else if (irandom <= 30)
                                action = 0x16;
                            else if (irandom <= 40)
                                action = 0x19;
                            else
                                action = (irandom > 0x46) + 0x14;
                        }
                    }
                    else
                        if (irandom <= 10)
                            action = 0x18;
                        else if (irandom <= 20)
                            action = 0x1A;
                        else if (irandom <= 30)
                            action = 0x16;
                        else if (irandom <= 40)
                            action = 0x19;
                        else
                            action = (irandom > 0x46) + 0x14;
                    NiPoint3 attackDelta;
                    if (CombatController::GetPowerAttackDelta(apActor, (ANIM_GROUP_ENUM)action, attackDelta) && attackDelta.y != 0.0f)
                        action = 0x15;
                    if (apActor->IsSneaking() && !IsCurrentWeaponStaff() && !IsCurrentWeaponBow() && !apActor->IsSwimming())
                        action = 0x16;
                    if (!apActor->GetBlocked())
                        apActor->StartAttack((ANIM_GROUP_ENUM)action);
                    this->fUseItemTimer = 0.8f;
                }
                else if (apActor->GetBlocked())
                    apActor->SetBlock(0);
            }
        }
        else
        {
            if (!pPack->IsActorAtLocation(apActor, false, -1.0f) && apActor->GetAnimAction() == ANIM_ACTION_NONE
                && apActor->GetAnimation()->SpecialIdleDonePlaying())
                AddToProcedureIndexRunning(apActor, -1);
            if (!(this->fHoldAttackTimer > 0.0f))
                this->fUseItemTimer = this->fUseItemTimer - appTimer.GetSeconds();
            else
            {
                Animation* panim = apActor->GetAnimation();
                if (TESAnimGroup::IsAttackAction(panim->GetGroup((ANIM_GROUP_SECTION)AGS_RIGHT_ARM)) && !TESAnimGroup::IsPowerAttackAction(panim->GetGroup(AGS_RIGHT_ARM)))
                {
                    if ((this->fHoldAttackTimer > 0.0f
                            || (!(apActor->GetDistanceFromReference(pHeadRef, false) <= pPlayer->GetDistanceFromReference(apActor, false))
                                && binsideangle))
                        && panim->GetGroupAction(AGS_RIGHT_ARM) == AGA_ATTACK_SWITCH)
                        panim->SkipUpdate(AGS_RIGHT_ARM);
                }
                if (apActor->GetDistanceFromReference(pHeadRef, false) <= pPlayer->GetDistanceFromReference(apActor, false) || !binsideangle)
                    this->fHoldAttackTimer = this->fHoldAttackTimer - appTimer.GetSeconds();
            }
        }
        if (pHeadRef)
            SetActionHeadTrackTarget(pHeadRef);
        return false;
    }
    case POTYPE_AMMO:
    {
        if (icount > 0 && iArrowsFired >= icount && apActor->GetAnimAction() == ANIM_ACTION_NONE)
        {
            AddToProcedureIndexRunning(apActor, 2);
            FreeUpSpecialIdle(apActor);
            if (!this->bCompleteMovement)
                EndMoveMessage(apActor);
            return true;
        }
        if (this->fHoldAttackTimer <= 0.0f && apActor->GetAnimAction() == ANIM_ACTION_NONE && pHeadRef && !pHeadRef->IsActor() && irand > 0x46
            && iArrowsFired > 7)
        {
            SetWantWeaponDrawn(0);
            SetAlert(0);
            CreateTravelToTarget(apActor, pHeadRef);
            return false;
        }
        if (locRef && locRef->GetObjectReference() == pXMarkerHeading)
        {
            float ftargetangle = locRef->GetData()->Angle.z;
        if (ftargetangle < 0.0f)
            ftargetangle = fmod(ftargetangle, 6.2831855f) + 6.2831854820251465;
        else if (ftargetangle >= 6.2831854820251465)
            ftargetangle = fmod(ftargetangle, 6.2831855f);
        float funused = 0.0f;
            if ((float)fabs(PathHigh::GetActorAngleDelta(apActor, ftargetangle, funused)) > (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369))
            {
                SetActionHeadTrackTarget(0);
                PathHigh::RotateActor(apActor, ftargetangle, 1);
                return false;
            }
            ClearActionHeadTrackTarget();
            apActor->ClearMoveMode(0x30);
            apActor->SetLocationOnReference(locRef->GetLocationOnReference());
            apActor->SetHeading(locRef->GetData()->Angle.z);
            EndMoveMessage(apActor);
        }
        TESForm* bow = 0;
        ItemChange* pbow = 0;
        bool bHaveBow = false;
        if (GetCurrentWeapon(true)->pContainerObj && GetCurrentWeapon(true)->pContainerObj->GetFormType() == WEAP_ID)
        {
            bow = GetCurrentWeapon(true)->pContainerObj;
            bHaveBow = bow && ((TESObjectWEAP*)bow)->GetWeaponType() == WEAPON_MARKSMAN_BOW;
        }
        if (!bHaveBow)
        {
            pbow = apActor->GetBestWeapon(WEAPON_MARKSMAN_BOW);
            if (pbow)
                apActor->EquipObject(pbow->pContainerObj, 1, 0, 1, 0);
            if (!pAmmo)
            {
                pbow = apActor->GetBestAmmo();
                if (pbow)
                    apActor->EquipObject(pbow->pContainerObj, pbow->GetCount(), 0, 1, 0);
            }
            if (!GetCurrentAmmo(true) || (bow && ((TESObjectWEAP*)bow)->GetWeaponType() != WEAPON_MARKSMAN_BOW))
            {
                AddToProcedureIndexRunning(apActor, 2);
                if (!this->bCompleteMovement)
                    EndMoveMessage(apActor);
                return true;
            }
            if (pbow)
                delete pbow;
        }
        if (!GetWeaponDrawn())
        {
            apActor->SetWantWeaponDrawn(1);
            this->bWeaponAlertDrawn = 1;
            return false;
        }
        if (this->fUseItemTimer > 0.0f || apActor->GetAnimAction() != ANIM_ACTION_NONE
            || (!(apActor->GetDistanceFromReference(pHeadRef, false) <= pPlayer->GetDistanceFromReference(apActor, false)) && binsideangle))
        {
            this->fUseItemTimer = (float)(this->fUseItemTimer - 1.0);
            return false;
        }
        apActor->StartAttack(ANIM_GROUP_ATTACK_BOW);
        this->fHoldAttackTimer = *fBowHoldTimer.GetFloatPtr();
        iArrowsFired++;
        this->fUseItemTimer = 0.5f;
        if (pHeadRef)
            AimArrowAtTarget(apActor, pHeadRef);
        {
            ItemChange* held = apActor->GetCurrentAIProcess()->GetCurrentWeapon(true);
            if (!held || !held->pExtraObjectList)
                return false;
            held->pExtraObjectList->m_item->RemoveHealth();
        }
        return false;
    }
    case POTYPE_NPC:
    case POTYPE_CREA:
        return false;
    case POTYPE_SPELL:
    case POTYPE_SPELL_RANGED:
    case POTYPE_SPELL_TOUCH:
    case POTYPE_SPELL_SELF:
    case POTYPE_SPELL_ALTERATION:
    case POTYPE_SPELL_CONJURATION:
    case POTYPE_SPELL_DESTRUCTION:
    case POTYPE_SPELL_ILLUSION:
    case POTYPE_SPELL_MYSTICISM:
    case POTYPE_SPELL_RESTORATION:
    {
        if (icount > 0 && iArrowsFired >= icount && apActor->GetAnimAction() == ANIM_ACTION_NONE)
        {
            AddToProcedureIndexRunning(apActor, 2);
            FreeUpSpecialIdle(apActor);
            if (!this->bCompleteMovement)
                EndMoveMessage(apActor);
            return true;
        }
        if (this->fUseItemTimer <= 0.0f)
        {
            if (!pCurrentPackageSpell && pFormObject)
                pCurrentPackageSpell = (MagicItem*)dynamic_cast<MagicItem*>(pFormObject);
            if (pCurrentPackageSpell)
            {
                UInt32 range = pCurrentPackageSpell->GetCostliestEffect((MagicSystem::Range)3, false)->data.iRange;
                if (range == MagicSystem::TARGET)
                {
                    apActor->InitiateCastTargetSpellPackage(pCurrentPackageSpell, pHeadRef, 1);
                    iArrowsFired++;
                    pCurrentPackageSpell = 0;
                }
                else if (range == MagicSystem::TOUCH)
                {
                    apActor->InitiateCastTouchSpellPackage(pCurrentPackageSpell, pHeadRef);
                    iArrowsFired++;
                    pCurrentPackageSpell = 0;
                }
                else if (CanAttack() && !static_cast<MagicTarget*>(apActor)->IsSpellTarget(pCurrentPackageSpell))
                {
                    ProcessCast(apActor);
                    iArrowsFired++;
                }
                this->fUseItemTimer = 0.8f;
            }
            else
                apActor->FindASpellToUse((PACKAGE_OBJECT_TYPE)this->eUseItem, MagicSystem::NO_EFFECT, 1);
        }
        else
            this->fUseItemTimer = this->fUseItemTimer - appTimer.GetSeconds();
        if (pPack->GetOncePerDay() && !pPack->packSched.GetDuration() && apActor->GetAnimation()->SpecialIdleDonePlaying())
        {
            AddToProcedureIndexRunning(apActor, 2);
            return false;
        }
        return false;
    }
    default:
    {
        if (pFormObject)
            SetItemBeingUsed((TESBoundObject*)pFormObject);
        if (icount > 0 && iArrowsFired >= icount && apActor->GetAnimAction() == ANIM_ACTION_NONE
            && apActor->GetAnimation()->SpecialIdleDonePlaying())
        {
            if (pItemBeingUsed)
                apActor->EquipObject(pItemBeingUsed, 1, 0, 1, 0);
            AddToProcedureIndexRunning(apActor, 2);
            FreeUpSpecialIdle(apActor);
            if (!this->bCompleteMovement)
                EndMoveMessage(apActor);
            return true;
        }
        if (locRef && locRef->GetObjectReference() == pXMarkerHeading)
        {
            float ftargetangle = locRef->GetData()->Angle.z;
        if (ftargetangle < 0.0f)
            ftargetangle = fmod(ftargetangle, 6.2831855f) + 6.2831854820251465;
        else if (ftargetangle >= 6.2831854820251465)
            ftargetangle = fmod(ftargetangle, 6.2831855f);
        float funused = 0.0f;
            if ((float)fabs(PathHigh::GetActorAngleDelta(apActor, ftargetangle, funused)) > (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369))
            {
                PathHigh::RotateActor(apActor, ftargetangle, 1);
                SetActionHeadTrackTarget(0);
                return false;
            }
            apActor->ClearMoveMode(0x30);
            ClearActionHeadTrackTarget();
        }
        Animation* panim = apActor->GetAnimation();
        if (!pItemBeingUsed && this->eUseItem)
        {
            AddToProcedureIndexRunning(apActor, -2);
            return false;
        }
        if (panim && panim->SpecialIdleDonePlaying())
        {
            TESIdleManager::SetUsedItem(pItemBeingUsed);
            SetupSpecialIdle(apActor);
            SetIdleTimer((float)((Random() % 5000) * 0.001f + 5.0));
            TESIdleManager::SetUsedItem(0);
            iArrowsFired++;
        }
        if (panim->SpecialIdleDonePlaying())
        {
            if (pItemBeingUsed)
                apActor->EquipObject(pItemBeingUsed, 1, 0, 1, 0);
            if (pPack->GetOncePerDay() && !pPack->packSched.GetDuration() && panim->SpecialIdleDonePlaying())
                AddToProcedureIndexRunning(apActor, 2);
        }
        return false;
    }
    }
    if (icount > 0 && iArrowsFired >= icount && apActor->GetAnimAction() == ANIM_ACTION_NONE
        && apActor->GetAnimation()->SpecialIdleDonePlaying())
        {
            AddToProcedureIndexRunning(apActor, 2);
            FreeUpSpecialIdle(apActor);
            if (!this->bCompleteMovement)
                EndMoveMessage(apActor);
            return true;
        }
    if (locRef && locRef->GetObjectReference() == pXMarkerHeading)
    {
        float ftargetangle = locRef->GetData()->Angle.z;
        if (ftargetangle < 0.0f)
            ftargetangle = fmod(ftargetangle, 6.2831855f) + 6.2831854820251465;
        else if (ftargetangle >= 6.2831854820251465)
            ftargetangle = fmod(ftargetangle, 6.2831855f);
        float funused = 0.0f;
        if ((float)fabs(PathHigh::GetActorAngleDelta(apActor, ftargetangle, funused)) > (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369))
        {
            SetActionHeadTrackTarget(0);
            PathHigh::RotateActor(apActor, ftargetangle, 1);
            return false;
        }
        apActor->ClearMoveMode(0x30);
    }
    if (ProcessActivate(apActor, true))
        iArrowsFired++;
    if (pPack->GetOncePerDay() && !pPack->packSched.GetDuration() && apActor->GetAnimation()->SpecialIdleDonePlaying())
    {
        ClearActionHeadTrackTarget();
        AddToProcedureIndexRunning(apActor, 2);
    }
    return false;
}

// FUNCTION PC1.2.1 0x00470810 XB1.2.1 ? PC1.2 0x00470700 PC1.1 0x00469FE0 PC1.0 0x0046A070 XB1.0 ?.
template class NiTListBase<DFALL<BSAnimGroupSequence const *>,BSAnimGroupSequence const *>;

// FUNCTION PC1.2.1 0x00470A90 XB1.2.1 0x821A2348 PC1.2 0x00470980 PC1.1 0x0046A250 PC1.0 0x0046A2E0 XB1.0 ?.
template class NiTListBase<DFALL<BSAnimGroupSequence const * >, BSAnimGroupSequence const * >;

// FUNCTION PC1.2.1 0x00573850 XB1.2.1 ? PC1.2 0x005737B0 PC1.1 0x00566DD0 PC1.0 0x00566FB0 XB1.0 ?.
template class NiTListBase<DFALL<NiTriShape *>,NiTriShape *>;

// FUNCTION PC1.2.1 0x00573860 XB1.2.1 0x822D1B10 PC1.2 0x005737C0 PC1.1 0x00566E40 PC1.0 0x00567020 XB1.0 ?.
template class NiTListBase<DFALL<NiTriShape * >, NiTriShape * >;

// FUNCTION PC1.2.1 0x00573CA0 XB1.2.1 ? PC1.2 0x00573BC0 PC1.1 0x00567A60 PC1.0 0x00568610 XB1.0 ?.
template class NiTPointerListBase<DFALL<NiTriShape *>,NiTriShape *>;

template class NiTList<NiTriShape *>;

// FUNCTION PC1.2.1 0x00574F90 XB1.2.1 0x822D07A0 PC1.2 0x00574E90 PC1.1 0x00568460 PC1.0 0x00568660 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00628590 XB1.2.1 ? PC1.2 0x00628320 PC1.1 0x00619E50 PC1.0 0x0061A040 XB1.0 ?.
void HighProcess::ClearMoveTurning()
{
    sMoveMode &= 0xFCFF;
}

// GLOBAL PC1.2.1 0x00B36A70 XB1.2.1 0x82A71A3C PC1.2 0x00B36A70 PC1.1 0x00AF5D50 PC1.0 0x00ADCC30 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iNumberGuardsCrimeResponse;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00633130 XB1.2.1 0x823DF9E8 PC1.2 0x00632FF0 PC1.1 0x0061A3D0 PC1.0 0x0061A5C0 XB1.0 ?.
void HighProcess::FadeAndDelete(Actor* apActor)
{
    eFadeState = BaseProcess::FADE_OUT_DELETE;
    pTeleportFadeRef = 0;
    if (fFadeAlpha <= 0.0f)
        fFadeAlpha = 1.0f;
    bool bThirdPerson = true;
    if (apActor == pPlayer)
    {
        bThirdPerson = pPlayer->Is3rdPerson();
        if (!bThirdPerson)
            pPlayer->SetFirstPerson(false);
    }
    apActor->ClearMoveMode(0x3F);
    apActor->PickAnimations(1.0f, 1.0f);
    if (!bThirdPerson)
        pPlayer->SetFirstPerson(true);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00633460 XB1.2.1 ? PC1.2 0x00633320 PC1.1 0x0061A520 PC1.0 0x0061A710 XB1.0 ?.
void HighProcess::UpdateTurnTimer() {
    if (fTurnTime > 0.0f) {
        this->fTurnTime -= appTimer.GetSeconds();
        if (!GetSitSleepState())
            sMoveMode |= (SInt16)(SInt8)cLastTurnDir;
        if (fTurnTime <= 0.0f)
            SetMoveMode(0x30, false);
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x006347E0 XB1.2.1 0x823E45B8 PC1.2 0x006346A0 PC1.1 0x0061B4C0 PC1.0 0x0061B6B0 XB1.0 ?.
void HighProcess::SayGoodBye(Actor* apActor)
{
    TESTopic* ptopic = TESTopic::GetTopic(DT_CONVERSATION, 2);
    apActor->SetDialogueItemTarget(pPlayer);
    if (ptopic)
        apActor->GetCurrentAIProcess()->ProcessGreet(apActor, ptopic, 0, 1, 0);
    if (!apActor->GetSitSleepState())
    {
        if (!apActor->GetCurrentPackage() || apActor->GetCurrentPackage()->GetPackType() != 6)
            apActor->GetCurrentAIProcess()->CreateFollownoEscort(apActor, 1);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00633C50 XB1.2.1 0x823E30D8 PC1.2 0x00633B10 PC1.1 0x0061AD10 PC1.0 0x0061AF00 XB1.0 ?.
void HighProcess::AlertGuardsToCombatCrime(Actor* apCriminal)
{
    if (!apCriminal)
        return;
    if (apCriminal == pPlayer && pPlayer->bBeingChased)
        return;
    if ((SInt32)apCriminal->GetCurrentAIProcess()->GetNumberGuardsArresting() >= iNumberGuardsCrimeResponse.uValue.i)
        return;
    CombatController* pcombat = apCriminal->GetCombatController();
    if (!pcombat)
        return;
    Actor* ptarget = pcombat->GetTarget();
    if (ptarget)
        ptarget->AttackAlarm(apCriminal, true);
}

// GLOBAL PC1.2.1 0x00B367A0 XB1.2.1 ? PC1.2 0x00B367A0 PC1.1 0x00AF5B4C PC1.0 0x00ADCD28 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iBoneLODDistMult;

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00635E20 XB1.2.1 0x823C9F38 PC1.2 0x00635CE0 PC1.1 0x0061F9E0 PC1.0 0x0061FC10 XB1.0 ?.
void HighProcess::EvaluateBoneLod(MobileObject* apRef)
{
    NiAVObject* pChild;
    if (Main::GetWorldSceneGraph()->GetArrayCount() <= 0)
        pChild = 0;
    else
        pChild = Main::GetWorldSceneGraph()->GetAt(0);
    NiPoint3 delta = apRef->GetLocationOnReference() - pChild->GetTranslate();
    float fDist = NiAbs(delta.Length());
    float fFadeMult = NiBSLODNode::GetFadeOutMultActors();
    float fLODAdjust = ((NiCamera*)Main::GetWorldSceneGraph()->GetCamera())->GetLODAdjust();
    SInt32 iLOD = (SInt32)(fDist * 12.0f * fLODAdjust / (fFadeMult * iBoneLODDistMult.uValue.i));
    if (iLOD >= (SInt32)pBoneLOD->GetNumberOfBoneLODs())
        iLOD = -1;
    if (iLOD != iLastBoneLOD)
    {
        this->pBoneLOD->SetBoneLOD(iLOD);
        this->iLastBoneLOD = iLOD;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00631DC0 XB1.2.1 0x823DAEA8 PC1.2 0x00631CE0 PC1.1 0x00626600 PC1.0 0x00626830 XB1.0 ?.
void HighProcess::CreateTravelToTarget(Actor* apActor, TESObjectREFR* apTarget)
{
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_TRAVEL);
    ppack->SetMustReachLocation(false);
    ppack->SetMustComplete(false);
    PackageLocation* ploc = new PackageLocation;
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetLocReference(apTarget);
    ploc->SetRadius(0);
    ppack->SetPackageLocation(ploc);
    delete ploc;
    ppack->CalculateProcedureType();
    apActor->PutCreatedPackage(ppack, 1, 1);
}

// Search filter: picks a reference the actor may use.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0062EAA0 XB1.2.1 0x823C9C58 PC1.2 0x0062E900 PC1.1 0x0061F8C0 PC1.0 0x0061FAF0 XB1.0 ?.
bool HighProcess::EvaluateReferenceforWander(TESObjectREFR* apRef, intptr_t aiFilterData)
{
    if (!apRef || apRef->GetDelete() || apRef->GetTemporary() || apRef->GetDisabled())
        return false;
    if (!aiFilterData)
        return false;
    if (TempRefList.IsInList(apRef))
        return false;
    BaseProcess* pCurrentProcess = ((Actor*)aiFilterData)->GetCurrentAIProcess();
    TESPackage* pPack;
    if (pCurrentProcess->GetRunOncePackage())
        pPack = (TESPackage*)pCurrentProcess->GetRunOncePackage();
    else
        pPack = ((Actor*)aiFilterData)->GetCurrentAIProcess()->pCurrentPackage;
    if (pPack)
    {
        UInt32 uiProcedure = pPack->ePROCEDURE_TYPE;
        if (Procedure_Action[uiProcedure][pCurrentProcess->GetProcedureIndexPackingRunning()] == 1)
        {
            if (((Actor*)aiFilterData)->GetParentCell() && ((Actor*)aiFilterData)->GetParentCell()->GetInterior())
            {
                if (fabs(apRef->GetLocationOnReference().z - ((Actor*)aiFilterData)->GetLocationOnReference().z) > 80.0f)
                    return false;
            }
            if (apRef->IsActor())
                return false;
            if (apRef->GetObjectReference()->GetFormID() == 0x20)
            {
                plastRef = apRef;
                return true;
            }
        }
    }
    return false;
}

// GLOBAL PC1.2.1 0x00B36890 XB1.2.1 ? PC1.2 0x00B36890 PC1.1 0x00AF5B7C PC1.0 0x00ADCC68 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSearchPackageTimer;

// Picks the next wander destination of the actor: a reachable object near the package location, or a random path
// grid point inside the location radius.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00631050 XB1.2.1 0x823D5598 PC1.2 0x00630F70 PC1.1 0x00624AE0 PC1.0 0x00624D10 XB1.0 ?.
bool HighProcess::ProcessWanderOneHour(Actor* apActor, float afTimeDelta)
{
    if (!apActor->GetParentCell())
        return false;
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pPack)
        return false;
    if (pPack->ePROCEDURE_TYPE != PACKAGE_PROCEDURE_EXPLORE_WANDER)
        AddToProcedureIndexRunning(apActor, -1);
    if (apActor->GetParentCell()->GetInterior())
        return false;
    NiPoint3 pointB = apActor->GetLocationOnReference();
    TESObjectCELL* pCell = pDataHandler->GetCellFromWorldCoord(pointB.x, pointB.y, apActor->GetWorldSpace(), 0);
    pointB = HighProcess::ComputeRandomPoint(apActor->GetLocationOnReference(), (float)(pPack->GetLocationRadius() / 3 * 2), (float)(pPack->GetLocationRadius() >> 2));
    pointB = apActor->GetaPointOnThePathGrid(pointB, pCell, 1, 0, 0);
    if (!plastRef)
    {
        TempRefList.RemoveAll();
        SInt32 i;
        TESObjectREFR** pRecent;
        for (i = 0, pRecent = pArraylastFourObjects; i < 4; i++, pRecent++)
        {
            if (!*pRecent)
                break;
            TempRefList.AddHead(*pRecent);
        }
        pDataHandler->EnumReferencesCloseToPoint(pCell, pointB, (float)(pPack->GetLocationRadius() >> 1),
            pPack->GetLocationCoord(apActor), (float)pPack->GetLocationRadius(), HighProcess::EvaluateReferenceforWander, (intptr_t)apActor);
    }
    TESObjectREFR* pObject = plastRef;
    plastRef = 0;
    SInt32& riNext = iLast;
    if (pObject)
    {
        if (pArraylastFourObjects[3])
        {
            pArraylastFourObjects[riNext] = pObject;
            riNext++;
            if (riNext > 3)
                riNext = 0;
        }
        else
        {
            SInt32 i;
            TESObjectREFR** pSlot;
            for (i = 0, pSlot = this->pArraylastFourObjects; i < 4; i++, pSlot++)
            {
                if (!*pSlot)
                {
                    pArraylastFourObjects[i] = pObject;
                    break;
                }
            }
        }
        SInt32 idistance = (SInt32)TESModel::GetModelBoundSize(pObject->GetObjectReference());
        if (!idistance)
            idistance = iAIDistanceRadiusMinLocation.uValue.i;
        float fBound = (float)idistance;
        if (!(apActor->GetDistanceFromReference(pObject, false) > fBound))
            return false;
        if (GetSitSleepState())
            ProcessGetUpOneHour(apActor);
        MoveActorTowardsGoalTimeDelta(apActor, pObject->GetLocationOnReference(), pObject->GetParentCell(), pObject->GetWorldSpace(), afTimeDelta, fBound);
        if (Interface::GetTargetREFR() == apActor)
        {
            char string[300];
            float* pObjectPos = ((float*)&pObject->GetLocationOnReference());
            sprintf(string, "%s is wandering to object %s at x %.02f and y %.02f", apActor->GetFullName(),
                pObject->GetFullName(), (double)pObjectPos[0], (double)pObject->GetLocationOnReference().y);
            Interface::PrintLine(string);
        }
        return false;
    }
    NiPoint3 dist = pointB - pPack->GetLocationCoord(apActor);
    float fDistance = sqrt(dist.x * dist.x + dist.y * dist.y + dist.z * dist.z);
    while (fDistance > (float)pPack->GetLocationRadius())
    {
        pointB = HighProcess::ComputeRandomPoint(pPack->GetLocationCoord(apActor), (float)pPack->GetLocationRadius(), (float)(pPack->GetLocationRadius() >> 1));
        dist = pointB - pPack->GetLocationCoord(apActor);
        pCell = pDataHandler->GetCellFromWorldCoord(pointB.x, pointB.y, apActor->GetWorldSpace(), 0);
        fDistance = sqrt(dist.x * dist.x + dist.y * dist.y + dist.z * dist.z);
    }
    pointB = apActor->GetaPointOnThePathGrid(pointB, pCell, 1, 0, 0);
    if (pArraylastFourObjects[3])
    {
        for (SInt32 i = 0; i < 3; i++)
            pArraylastFourObjects[i] = pArraylastFourObjects[i + 1];
        pArraylastFourObjects[3] = 0;
    }
    if (GetSitSleepState())
        ProcessGetUpOneHour(apActor);
    MoveActorTowardsGoalTimeDelta(apActor, pointB, apActor->GetParentCell(), apActor->GetWorldSpace(), 100.0f, -1.0f);
    if (Interface::GetTargetREFR() == apActor)
    {
        char string[300];
        sprintf(string, "%s is wandering to point x %.02f and y %.02f", apActor->GetFullName(), (double)pointB.x, (double)pointB.y);
        Interface::PrintLine(string);
    }
    return false;
}

// GLOBAL PC1.2.1 0x00B36930 XB1.2.1 ? PC1.2 0x00B36930 PC1.1 0x00AF5BF0 PC1.0 0x00ADD0E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDistancetoPlayerforConversations;
namespace AiFormulas { float ComputeTimeTillNextWander(SInt32 aiEnergy, float afFatigue); }

// GLOBAL PC1.2.1 0x00B3B935 XB1.2.1 ? PC1.2 0x00B3B935 PC1.1 0x00AFDA44 PC1.0 0x00AE4318 XB1.0 ?. Name src: OR PDB
bool HighProcess::bWanderStarted;

// Runs the wander package: eats or sits for eat and sit packages, faces a heading marker inside a small location,
// starts conversations with nearby actors, and walks to an object or a random point near the package location.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006384B0 XB1.2.1 0x823CF470 PC1.2 0x00638370 PC1.1 0x00622A40 PC1.0 0x00622C70 XB1.0 ?.
void HighProcess::ProcessWander(Actor* apActor)
{
    if (bGreetingFlag)
    {
        EndMoveMessage(apActor);
        return;
    }
    bool bAtActor = false;
    TESPackage* pPack = GetPackageThatIsRunning();
    float forigradius = (float)pPack->GetLocationRadius();
    bool bIsWander = true;
    if (pPack->ePROCEDURE_TYPE != PACKAGE_PROCEDURE_EXPLORE_WANDER)
    {
        bIsWander = false;
        if (pPack->GetPackType() == 3)
        {
            ItemChange* pfood = apActor->GetBestFoodItem();
            if (!pPack->IsActorAtLocation(apActor, false, -1.0f))
            {
                AddToProcedureIndexRunning(apActor, -2);
                return;
            }
            if (pfood)
            {
                if (GetSitSleepState() == SIT_SLEEP_IS_SITTING)
                {
                    pItemBeingUsed = (TESBoundObject*)pfood->pContainerObj;
                    SetCurrentActionComplete(1);
                    AddToProcedureIndexRunning(apActor, -1);
                    return;
                }
                AddToProcedureIndexRunning(apActor, -1);
                return;
            }
        }
        else if (pPack->GetPackType() == 4)
        {
            if (!pPack->IsActorAtLocation(apActor, false, -1.0f))
            {
                AddToProcedureIndexRunning(apActor, -2);
                return;
            }
            if (GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
            {
                AddToProcedureIndexRunning(apActor, -1);
                return;
            }
        }
    }
    TESObjectREFR* pLocationRef = 0;
    NiPoint3 pPackPoint = pPack->GetLocationCoord(apActor);
    PackageLocation* ploc = pPack->pPackLoc;
    if (ploc)
    {
        pLocationRef = ploc->GetLocReference();
        if (!pLocationRef && ploc->GetLocType() == PLT_CELL)
        {
            bAtActor = true;
            pPackPoint = apActor->GetLocationOnReference();
        }
    }
    TESObjectREFR* pRef;
    if (pGenericLocation && !pRunOncePackage)
        pRef = (TESObjectREFR*)pGenericLocation;
    else
        pRef = pLocationRef;
    bool bSkipTimer = false;
    if (forigradius < 60.0)
    {
        if (bIsWander)
        {
            if (!pPack->IsActorAtLocation(apActor, false, -1.0f))
            {
                AddToProcedureIndexRunning(apActor, -1);
                return;
            }
            if (pRef && pRef->GetObjectReference() == pXMarkerHeading)
            {
                float ftargetangle = pRef->GetData()->Angle.z;
                if (ftargetangle < 0.0f)
                    ftargetangle = fmod(ftargetangle, 6.2831855f) + 6.2831854820251465;
                else if (ftargetangle >= 6.2831854820251465)
                    ftargetangle = fmod(ftargetangle, 6.2831855f);
                float fignore = 0.0f;
                float fangledif = (float)fabs(PathHigh::GetActorAngleDelta(apActor, ftargetangle, fignore));
                if (fangledif > (float)(iActorKeepTurnDegree.uValue.i * 0.01745329238474369))
                    PathHigh::RotateActor(apActor, ftargetangle, 1);
                else
                    apActor->ClearMoveMode(0x30);
            }
            return;
        }
    }
    else if (bIsWander)
        bSkipTimer = true;
    if (!bSkipTimer)
    {
        if (fEvaluateAquireTimer <= 0.0f && bCompleteMovement)
        {
            EndMoveMessage(apActor);
            AddToProcedureIndexRunning(apActor, -1);
            this->fEvaluateAquireTimer = 20.0f;
            return;
        }
        this->fEvaluateAquireTimer -= appTimer.GetSeconds();
    }
    if (this->bCompleteMovement && (GetSitSleepState() == SIT_SLEEP_IS_SITTING || !GetSitSleepState() || GetSitSleepState() == SIT_SLEEP_IS_SLEEPING))
    {
        if (pCurrentFurniture && GetSitSleepState() != SIT_SLEEP_IS_SITTING)
        {
            if (!GetSitSleepState() && apActor->GetDistanceFromPoint(FurnitureMarker.Position) > 60.0)
            {
                if (HighProcess::bWanderStarted)
                    return;
                HighProcess::bWanderStarted = 1;
                if (!SetupPathFinding(apActor, FurnitureMarker.Position, ((TESObjectREFR*)this->pCurrentFurniture)->GetParentCell(),
                        ((TESObjectREFR*)this->pCurrentFurniture)->GetWorldSpace()))
                    return;
            }
            else if (!SitOrSleep(apActor))
            {
                (&FurnitureMarker)->SetHeading(0.0f);
                FurnitureMarker.cNumber = 0;
                FurnitureMarker.Position = NiPoint3::ZERO;
                SetSitSleepState(apActor, SIT_SLEEP_NORMAL, 0, 0x7F);
            }
        }
        float fdisplayer = apActor->GetDistanceFromReference(pPlayer, false);
        if (apActor->IsNpc() && fdisplayer <= fDistancetoPlayerforConversations.uValue.f && fTalkTimer <= 0.0f
            && !pPack->GetSkipFalloutBehavior() && !GetGreetingFlag() && g_processManager.bRunDetection)
        {
            for (BSSimpleList<DetectionState*>* plist = pDetectedActorList; plist; plist = plist->m_pkNext)
            {
                DetectionState* pstate = plist->m_item;
                if (!pstate)
                    break;
                Actor* ptalkactor = pstate->pActor;
                if (pstate->eDetectionLevel != DETECTION_SEEN || !pstate->bLineofSight || ptalkactor == apActor || !ptalkactor->pCurrentProcess
                    || ptalkactor == pPlayer)
                    continue;
                if (!ptalkactor->IsNPC() || ptalkactor->pCurrentProcess->GetCommandingActor())
                    continue;
                float foriginaldistance = (float)pPack->GetLocationRadius();
                if (!bIsWander)
                    foriginaldistance = 600.0f;
                float fsocialdistance = *fAISocialRadiusToTriggerConversation.GetFloatPtr();
                if (apActor->GetParentCell()->GetInterior())
                    fsocialdistance = *fAISocialRadiusToTriggerConversationInterior.GetFloatPtr();
                if (fsocialdistance < foriginaldistance)
                    foriginaldistance = *fAISocialRadiusToTriggerConversation.GetFloatPtr();
                if (!(ptalkactor->GetDistanceFromPoint(pPackPoint) <= foriginaldistance))
                    continue;
                if (!ptalkactor->ShouldTalkTo(apActor) && !ptalkactor->IsDead(false))
                    continue;
                if (TempDetectList.IsEmpty())
                    fDetectListTimer = *fAItalktosameNPCtimer.GetFloatPtr();
                else
                    this->fDetectListTimer -= appTimer.GetSeconds();
                if (0.0f >= this->fDetectListTimer)
                    this->TempDetectList.RemoveAll();
                SInt32 rnone = Random() % 100;
                if (this->TempDetectList.IsInList(ptalkactor))
                    continue;
                float threshold = *fAISocialchanceForConversation.GetFloatPtr();
                if (apActor->GetParentCell()->GetInterior())
                    threshold = *fAISocialchanceForConversationInterior.GetFloatPtr();
                if (!((float)rnone < threshold))
                    continue;
                this->TempDetectList.AddHead(ptalkactor);
                ptalkactor->pCurrentProcess->AddTalkedtoActor(apActor);
                if (!ptalkactor->IsNpc() || ptalkactor->IsParalyzed() || ptalkactor->IsSleeping() || ptalkactor->GetLifeState() == ACTOR_LIFE_STATE_UNCONSCIOUS
                    || !ptalkactor->ShouldTalkTo(apActor) || !ptalkactor->pCurrentProcess || ptalkactor->pCurrentProcess->GetGreetingFlag() || ptalkactor == pPlayer
                    || ptalkactor->IsDead(false) || !ptalkactor->Get3D() || !ptalkactor->pCurrentProcess
                    || (((LowProcess*)ptalkactor->pCurrentProcess)->pCurrentPackage && ((LowProcess*)ptalkactor->pCurrentProcess)->pCurrentPackage->IsInterruptPackage()))
                    break;
                if (!apActor->InitiateDialogue(ptalkactor, false, 0))
                    break;
                fDelayTimer = 0.0f;
                this->fTalkTimer = *fAItalktoNPCtimer.GetFloatPtr();
                if (Interface::GetTargetREFR() == apActor)
                {
                    char string[300];
                    sprintf(string, "%s wants to talk to  %s ", apActor->GetFullName(), ptalkactor->GetFullName());
                    Interface::PrintLine(string);
                }
                if (ptalkactor->GetCurrentPackage() && ptalkactor->GetCurrentPackage()->GetSkipFalloutBehavior())
                {
                    if (!ptalkactor->IsDead(false))
                    {
                        apActor->pCurrentProcess->AddToProcedureIndexRunning(apActor, 3);
                        this->fDelayTimer = 0.0f;
                        return;
                    }
                }
                else
                {
                    LowProcess* process = (LowProcess*)ptalkactor->pCurrentProcess;
                    if (process->pCurrentPackage && !process->pCurrentPackage->GetIsCreated())
                        ptalkactor->GetExtra()->SetPackageExtra(process->pCurrentPackage, process->iCurrentProcedureIndex, process->GetTarget(),
                                                         process->GetCurrentActionComplete(), process->IsTargetActivated());
                    ptalkactor->PutCreatedPackage(apActor->GetCurrentPackage(), 0, 1);
                    ptalkactor->pCurrentProcess->AddToProcedureIndexRunning(apActor, 1);
                }
                this->fDelayTimer = 0.0f;
                return;
            }
        }
        else
            this->fTalkTimer -= appTimer.GetSeconds();
        if (this->fDelayTimer > 0.0f)
        {
            this->fDelayTimer -= appTimer.GetSeconds();
            return;
        }
        NiPoint3 pointB = apActor->GetLocationOnReference();
        TESObjectCELL* pCell = apActor->GetParentCell();
        if (!apActor->IsHorse())
        {
            if (!bIsWander || bAtActor)
                forigradius = 800.0f;
            NiPoint3 dist = pPackPoint - pointB;
            if (forigradius + 250.0 < dist.Unitize())
            {
                SetProcedureIndexRunning(0);
                return;
            }
            NiPoint3 kRandom;
            if (apActor->GetParentCell()->GetInterior())
            {
                pCell = apActor->GetParentCell();
                if (forigradius >= 500.0)
                    kRandom = HighProcess::ComputeRandomPoint(apActor->GetLocationOnReference(), (float)(forigradius / 3.0 * 2), (float)(forigradius * 0.25));
                else
                    kRandom = HighProcess::ComputeRandomPoint(apActor->GetLocationOnReference(), forigradius, forigradius);
                pointB = apActor->GetaPointOnThePathGrid(kRandom, pCell, 0, 1, 0);
            }
            else
            {
                pCell = pDataHandler->GetCellFromWorldCoord(pointB.x, pointB.y, apActor->GetWorldSpace(), 0);
                kRandom = HighProcess::ComputeRandomPoint(apActor->GetLocationOnReference(), (float)(forigradius / 3.0 * 2), (float)(forigradius * 0.25));
                pointB = apActor->GetaPointOnThePathGrid(kRandom, pCell, 1, 0, 0);
            }
            if (apActor->GetDistanceFromPoint(pointB) <= 20.0f)
                this->fDelayTimer = 0.0f;
        }
        if (!plastRef && apActor->IsNPC())
        {
            TempRefList.RemoveAll();
            TESObjectREFR** pRecent = pArraylastFourObjects;
            for (SInt32 i = 0; i < 4; i++, pRecent++)
            {
                if (!*pRecent)
                    break;
                TempRefList.AddHead(*pRecent);
            }
            pDataHandler->EnumReferencesCloseToPoint(pCell, pointB, 500.0f, pPackPoint, forigradius,
                HighProcess::EvaluateReferenceforWander, (intptr_t)apActor);
        }
        TESObjectREFR* pObject = plastRef;
        plastRef = 0;
        TESObjectREFR** pRecent = this->pArraylastFourObjects;
        SInt32& riNext = iLast;
        if (pObject)
        {
            if (!pObject->IsFurniture() || !GetSitSleepState())
            {
                if (pArraylastFourObjects[3])
                {
                    pArraylastFourObjects[riNext] = pObject;
                    riNext++;
                    if (riNext > 3)
                        riNext = 0;
                }
                else
                {
                    SInt32 i;
                    TESObjectREFR** pSlot = pRecent;
                    for (i = 0; i < 4; i++, pSlot++)
                    {
                        if (!*pSlot)
                            break;
                    }
                    if (i < 4)
                        pArraylastFourObjects[i] = pObject;
                }
            }
            if (!(apActor->GetDistanceFromReference(pObject, false) > 200.0) && !pObject->IsFurniture())
                return;
            if (HighProcess::bWanderStarted)
                return;
            HighProcess::bWanderStarted = 1;
            if (pObject->IsFurniture())
            {
                if (!GetSitSleepState())
                {
                    UInt32 inum = 0;
                    NiPoint3 loc;
                    bool bStarted;
                    if (pObject->GetClosestFreeSitMarker(loc, FurnitureMarker, inum))
                    {
                        cCurrentFurnitureIndex = (UInt8)inum;
                        this->pCurrentFurniture = (TESObjectREFR*)pObject;
                        bStarted = SetupPathFinding(apActor, FurnitureMarker.Position, pObject->GetParentCell(),
                            pObject->GetWorldSpace());
                    }
                    else
                        bStarted = SetupPathFinding(apActor, pObject->GetLocationOnReference(), pObject->GetParentCell(),
                            pObject->GetWorldSpace());
                    if (!bStarted)
                        return;
                }
            }
            else
            {
                if (GetSitSleepState())
                    apActor->InitiateGetUpPackage();
                if (!SetupPathFinding(apActor, pObject->GetLocationOnReference(), pObject->GetParentCell(),
                        pObject->GetWorldSpace()))
                    return;
            }
            this->fDelayTimer = AiFormulas::ComputeTimeTillNextWander(apActor->GetActorBaseEnergyLevel(), apActor->GetFatiguePercentage());
            if (Interface::GetTargetREFR() == apActor)
            {
                char string[300];
                float* pObjectPos = ((float*)&pObject->GetLocationOnReference());
                sprintf(string, "%s is wandering to object %s at x %.02f and y %.02f", apActor->GetFullName(),
                    pObject->GetFullName(), (double)pObjectPos[0], (double)pObject->GetLocationOnReference().y);
                Interface::PrintLine(string);
            }
            return;
        }
        if (!apActor->GetParentCell()->GetInterior())
        {
            if (HighProcess::bWanderStarted)
                return;
            HighProcess::bWanderStarted = 1;
            NiPoint3 dist = pointB - pPackPoint;
            if (dist.Length() > forigradius)
            {
                float fHalf = forigradius * 0.5;
                float fdistance;
                do
                {
                    pointB = HighProcess::ComputeRandomPoint(pPackPoint, forigradius, fHalf);
                    dist = pointB - pPackPoint;
                    fdistance = sqrt(dist.x * dist.x + dist.y * dist.y + dist.z * dist.z);
                } while (fdistance > forigradius);
                if (apActor->GetWorldSpace())
                    pointB = apActor->GetaPointOnThePathGrid(pointB, apActor->GetWorldSpace()->GetCellFromWorldCoord(pointB), 1,
                        0, 0);
            }
            if (pArraylastFourObjects[3])
            {
                this->pArraylastFourObjects[0] = pArraylastFourObjects[1];
                pArraylastFourObjects[1] = pArraylastFourObjects[2];
                pArraylastFourObjects[2] = pArraylastFourObjects[3];
                pArraylastFourObjects[3] = 0;
            }
            if (GetSitSleepState())
                apActor->InitiateGetUpPackage();
            if (!SetupPathFinding(apActor, pointB, apActor->GetParentCell(), apActor->GetWorldSpace()))
                return;
            this->fDelayTimer = apActor->GetDistanceFromPoint(pointB) < 50.0
                ? 0.0f : AiFormulas::ComputeTimeTillNextWander(apActor->GetActorBaseEnergyLevel(), apActor->GetFatiguePercentage());
            if (Interface::GetTargetREFR() == apActor)
            {
                char string[300];
                sprintf(string, "%s is wandering to point x %.02f and y %.02f", apActor->GetFullName(), (double)pointB.x,
                    (double)pointB.y);
                Interface::PrintLine(string);
            }
            return;
        }
        if (HighProcess::bWanderStarted)
            return;
        HighProcess::bWanderStarted = 1;
        if (GetSitSleepState())
            apActor->InitiateGetUpPackage();
        if (!SetupPathFinding(apActor, pointB, apActor->GetParentCell(), apActor->GetWorldSpace()))
            return;
        this->fDelayTimer = apActor->GetDistanceFromPoint(pointB) < 50.0
            ? 0.0f : AiFormulas::ComputeTimeTillNextWander(apActor->GetActorBaseEnergyLevel(), apActor->GetFatiguePercentage());
    }
    else if (!this->bCompleteMovement)
    {
        if (this->pCurrentFurniture && ((TESObjectREFR*)this->pCurrentFurniture)->GetMarkerUsed(this->cCurrentFurnitureIndex))
        {
            EndMoveMessage(apActor);
            this->fDelayTimer = 0.0f;
            this->pCurrentFurniture = 0;
            return;
        }
        SetActorsAnimation(apActor, 0x101);
        float fGoalRadius = this->pCurrentFurniture ? 10.0f : 60.0f;
        if (!pPathSystem)
            CreatePathSystem();
        if (!MoveActorTowardsGoal(apActor, pPathSystem->GetCurrentLowTargetCoord(), pPathSystem->GetCurrentLowTargetCell(),
                pPathSystem->GetCurrentLowTargetWorld(), fGoalRadius))
            EndMoveMessage(apActor);
    }
}

// Warns a trespassing target and counts down the warning.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0062A0E0 XB1.2.1 0x823C1918 PC1.2 0x00629E60 PC1.1 0x0061C520 PC1.0 0x0061C7B0 XB1.0 ?.
void HighProcess::ProcessWarning(Actor* apActor)
{
    TESPackage* pbasepack = GetPackageThatIsRunning();
    TrespassPackage* ppack = 0;
    if (pbasepack && pbasepack->GetPackType() == 0x11)
        ppack = (TrespassPackage*)pbasepack;
    bool finished = false;
    if (!ppack || !pTarget || !pTarget->IsActor() || !pTarget)
        return;
    if (!((Actor*)pTarget)->IsTresPassing())
    {
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    if ((SInt32)ppack->iwarninglevel < 1)
        apActor->IsActoraGuard();
    if (ppack->fwarningtimer <= 0.0f)
    {
        Script::pCrimeVictim = (TESForm*)pPlayer->GetParentCell()->GetOwner();
        TESTopic* topic = TESTopic::GetTopic(DT_COMBAT, 4);
        Script::pCrimeVictim = 0;
        if (!topic)
            return;
        StopSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
        DialogueItem* item = topic->CreateDialogueItem(apActor, pTarget, 0, 0);
        SetActionHeadTrackTarget(pTarget);
        if (item)
        {
            item->FirstResponse();
            DialogueResponse* response = item->GetCurrentResponse();
            if (response)
            {
                fSoundDelay = apActor->SpeakSoundFunction(response->GetVoice().String(), pSoundHandle[0], response->GetEmotion(),
                                             response->GetEmotionValue(), response->GetText().Length(), 1, 0, 0, 1);
                if (bGeneralSubtitles.uValue.b && response->GetText().m_data
                    && apActor->GetDistanceFromReference(pPlayer, false) <= *fAIMinGreetingDistance.GetFloatPtr() * 2.0f)
                    Interface::ShowText(response->GetText().m_data, this->pSoundHandle[0], 0, -1.0f);
                SetupSpecialIdle(apActor);
            }
        }
        pgreettopic = (DialogueItem*)item;
        bGreetingFlag = 1;
        ppack->ModWarningTimer(appTimer.GetSeconds());
        ppack->ModWarning(1);
        return;
    }
    if (this->fSoundDelay > 0.0f)
        this->fSoundDelay -= appTimer.fDelta;
    else
        finished = true;
    if (this->pgreettopic)
    {
        ((DialogueItem*)this->pgreettopic)->RunResult();
        delete (DialogueItem*)this->pgreettopic;
        this->pgreettopic = 0;
    }
    if (finished)
        AddToProcedureIndexRunning(apActor, -1);
}

// GLOBAL PC1.2.1 0x00B37040 XB1.2.1 ? PC1.2 0x00B37040 PC1.1 0x00AF60C4 PC1.0 0x00ADD24C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fArrowSpeedMult;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00634CB0 XB1.2.1 0x823C09D8 PC1.2 0x00634B70 PC1.1 0x0061C270 PC1.0 0x0061C500 XB1.0 ?.
void HighProcess::InitBoneLOD(Actor* apActor)
{
    pBoneLOD = 0;
    if (!apActor->m_spData3D)
        return;
    NiAVObject* proot = apActor->GetActorBone(apActor->m_spData3D, "Bip01");
    if (!proot)
        return;
    for (NiTimeController* ptimeController = proot->GetControllers(); ptimeController; ptimeController = ptimeController->GetNext())
    {
        if (ptimeController->IsExactKindOf(&NiBSBoneLODController::ms_RTTI))
        {
            this->pBoneLOD = (NiBSBoneLODController*)ptimeController;
            return;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0062B5C0 XB1.2.1 0x823C3340 PC1.2 0x0062B340 PC1.1 0x0061D0D0 PC1.0 0x0061D360 XB1.0 ?.
void HighProcess::ProcessSearchforTarget(Actor* apActor)
{
    bool bStop = false;
    if (!pTarget)
    {
        SetTargetForPackage(apActor);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.0/1.1 do not re-test the pact
        if (!pTarget)
            bStop = true;
#endif
    }
    if (!bStop)
    {
        apActor->SetAlert(true);
        fEvaluateAquireTimer += appTimer.GetSeconds();
        if ((GetCurrentActionComplete() && bCompleteMovement) || this->fEvaluateAquireTimer > fSearchPackageTimer.uValue.f)
            bStop = true;
    }
    if (bStop)
    {
        AddToProcedureIndexRunning(apActor, 1);
        apActor->SetAlert(false);
        SetCurrentActionComplete(0);
        this->fEvaluateAquireTimer = 0.0f;
        return;
    }
    Actor* pact = (Actor*)pTarget;
    if (fIdleChatterTimer <= 0.0f && pact->IsNPC())
    {
        TESTopic* pTopic = TESTopic::GetTopic(DT_DETECTION, 3);
        if (pTopic && &pTopic->m_listQuestInfo && !pTopic->m_listQuestInfo.IsEmpty())
        {
            apActor->SetDialogueItemTarget(pact);
            ProcessGreet(apActor, pTopic, 0, 0, 1);
        }
        this->fIdleChatterTimer = 1.5f;
    }
    else
    {
        this->fIdleChatterTimer -= appTimer.GetSeconds();
    }
    if (this->bCompleteMovement)
    {
        SetCurrentActionComplete(1);
        if (!SetupPathFinding(apActor, pTarget->GetLocationOnReference(), pTarget->GetParentCell(), pTarget->GetWorldSpace()))
            return;
        lastSeenPostion = pTarget->GetLocationOnReference();
    }
    SetActorsAnimation(apActor, 0x201);
    MoveActorTowardsGoal(apActor, this->lastSeenPostion, pTarget->GetParentCell(), pTarget->GetWorldSpace(), 150.0f);
}

// Queues up to three nearby dead actors for a dead reaction.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0063A020 XB1.2.1 0x823D18C8 PC1.2 0x00639EE0 PC1.1 0x0062B890 PC1.0 0x0062BAC0 XB1.0 ?.
void HighProcess::CheckForDeadBodies(Actor* apActor)
{
    if (pPlayer->GetInChargen())
        return;
    if (!apActor->CanCheckCorpses())
        return;
    TESPackage* pgreet = apActor->GetCurrentEditorPackage();
    TESPackage* ppack = GetPackageThatIsRunning();
    if (ppack && ppack->GetPackType() == 0x14)
        return;
    if (apActor->IsInCombat(true))
        return;
    if (apActor->IsFleeing(false))
        return;
    if (pgreet && (bool)((pgreet->PackData.iPackFlags >> 12) & 1))
        return;
    while (!ObjectList.IsEmpty())
    {
        ObjectstoAquire* pEntry = ObjectList.m_item;
        if (pEntry)
            ::operator delete(pEntry);
        ObjectList.Remove(pEntry);
    }
    SInt32 inumber = 0;
    BSSimpleList<DetectionState*>* plist = pDetectedActorList;
    while (plist)
    {
        if (!plist->GetItem() || inumber >= 3)
            break;
        DetectionState* pstate = plist->GetItem();
        Actor* ptalkactor = pstate->pActor;
        if (ptalkactor->IsDead(false) && !ptalkactor->IsDying() && ptalkactor->fCheckMyDeadBodyTimer < 0.0f
            && ptalkactor->GetDistanceFromReference(apActor, false) <= 550.0f && !bGreetingFlag
            && (float)pstate->iLevel > -10.0f && !DeadDetectList.IsInList(ptalkactor))
        {
            ObjectstoAquire* pobj = new ObjectstoAquire;
            pobj->pRef = ptalkactor;
            ObjectList.AddHead(pobj);
            inumber++;
        }
        plist = plist->m_pkNext;
    }
    if (ObjectList.GetItem())
    {
        ObjectstoAquire* pFirst = ObjectList.GetItem();
        TESObjectREFR* pRef = pFirst->pRef;
        ObjectList.RemoveHead();
        ::operator delete(pFirst);
        apActor->InitiateDeadReaction((Actor*)pRef);
        DeadDetectList.AddHead(pRef);
    }
    bCheckDeadTalk = 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x006284B0 XB1.2.1 ? PC1.2 0x00628240 PC1.1 0x00619920 PC1.0 0x00619B10 XB1.0 ?.
bool HighProcess::ProcessSleepOneHour(Actor* apActor, float afTimeDelta)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pPack)
        return false;
    EndMoveMessage(apActor);
    if (pPack->IsActorAtLocation(apActor, false, -1.0f))
    {
        SetCurrentActionComplete(1);
        return false;
    }
    SetProcedureIndexRunning(0);
    return false;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00628520 XB1.2.1 ? PC1.2 0x006282B0 PC1.1 0x00619980 PC1.0 0x00619B70 XB1.0 ?.
bool HighProcess::ProcessEatOneHour(Actor* apActor, float afTimeDelta)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (!pPack)
        return false;
    EndMoveMessage(apActor);
    if (pPack->IsActorAtLocation(apActor, false, -1.0f))
    {
        SetCurrentActionComplete(1);
        return false;
    }
    SetProcedureIndexRunning(0);
    return true;
}

// Aims an actor's ranged attack at a target.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00632090 XB1.2.1 0x823DB458 PC1.2 0x00631FB0 PC1.1 0x0061A070 PC1.0 0x0061A260 XB1.0 ?.
void HighProcess::AimArrowAtTarget(Actor* apActor, TESObjectREFR* pHeadRef)
{
    if (!GetCurrentAmmo(1))
        return;
    TESAmmo* pammo = 0;
    if (GetCurrentAmmo(1)->GetContainerObject() && GetCurrentAmmo(1)->GetContainerObject()->GetFormType() == AMMO_ID)
        pammo = (TESAmmo*)GetCurrentAmmo(1)->GetContainerObject();
    float afSpeed = (pammo ? pammo->data.fSpeed : 1.0f) * fArrowSpeedMult.uValue.f;
    float afGravity = ArrowProjectile::GetGravity(apActor);
    NiPoint3 delta;
    NiPoint3 projLocation = pHeadRef->GetLocationOnReference();
    NiPoint3 shooterLocation = apActor->GetLocationOnReference();
    shooterLocation.z = apActor->GetHeight() * 0.75f + shooterLocation.z;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON) // 1.0/1.1: point difference, planar length
    delta = projLocation - shooterLocation;
    float fprojectedHDistance = sqrtf(delta.x * delta.x + delta.y * delta.y);
#else
    delta.x = projLocation.x - shooterLocation.x;
    delta.y = projLocation.y - shooterLocation.y;
    delta.z = projLocation.z - shooterLocation.z;
    float zero = 0.0f;
    float fprojectedHDistance = sqrtf(delta.x * delta.x + delta.y * delta.y + zero * zero);
#endif
    float fangleX = CombatController::FindAngleOfProjectile(fprojectedHDistance, delta.z, afSpeed, afGravity);
    CombatController::ComputeProjectileTime(fprojectedHDistance, fangleX, afSpeed);
    ((float*)&pHeadRef->GetLocationOnReference());
    float fangleXdelta = -fangleX - apActor->GetAngleX();
    SInt32 iArchSkill = apActor->GetActorValue(ActorValue::MARKSMAN);
    if (iArchSkill < 5)
        iArchSkill = 5;
    else if (iArchSkill > 100)
        iArchSkill = 100;
    SInt32 irand = Random() % (105 - iArchSkill) / 10;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    fangleXdelta = irand * 0.017453292f + fangleXdelta;
#else
    fangleXdelta = irand * 0.01745329238474369 + fangleXdelta;
#endif
    if (fangleXdelta != 0.0f)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
        if (fangleXdelta <= -3.1415927f)
#else
        if (fangleXdelta <= -3.1415927410125732)
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
            fangleXdelta = 6.2831855f - fangleXdelta;
#else
            fangleXdelta = 6.2831854820251465 - fangleXdelta;
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
        else if (fangleXdelta > 3.1415927f)
#else
        else if (fangleXdelta > 3.1415927410125732)
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
            fangleXdelta = fangleXdelta + 6.2831855f;
#else
            fangleXdelta = fangleXdelta + 6.2831854820251465;
#endif
    }
    apActor->SetLooking(apActor->GetAngleX() + fangleXdelta);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00628630 XB1.2.1 0x823DF928 PC1.2 0x006283C0 PC1.1 0x0061A2B0 PC1.0 0x0061A4A0 XB1.0 ?.
void HighProcess::FadeIn(Actor* apActor, bool abTeleport)
{
    if (eFadeState == 6 || eFadeState == 5)
        return;
    if ((float)apActor->GetActorValue(ActorValue::INVISIBILITY) > 0.0f)
        return;
    eFadeState = (BaseProcess::FADE_STATE)(abTeleport ? 3 : 1);
    pTeleportFadeRef = 0;
    if (fFadeAlpha >= 1.0f)
        fFadeAlpha = 0.0f;
}

// FUNCTION PC1.2.1 0x00634860 XB1.2.1 ? PC1.2 0x00634720 PC1.1 0x0061B530 PC1.0 0x0061B780 XB1.0 ?.
WadingWaterData::WadingWaterData() throw()
{
    pActor = 0;
    pWadingWaterGeometry = 0;
    bRemoveMe = false;
    fTimer = 0.0f;
    fBlendRadius = 1.0f;
    fLastDisplaceOffset = NiPoint2::ZERO;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006331C0 XB1.2.1 0x823DFAE0 PC1.2 0x00633080 PC1.1 0x0061A460 PC1.0 0x0061A650 XB1.0 ?.
void HighProcess::FadeAndDisable(Actor* apActor)
{
    eFadeState = BaseProcess::FADE_OUT_DISABLE;
    pTeleportFadeRef = 0;
    if (fFadeAlpha <= 0.0f)
        fFadeAlpha = 1.0f;
    bool bThirdPerson = true;
    if (apActor == pPlayer)
    {
        bThirdPerson = pPlayer->Is3rdPerson();
        if (!bThirdPerson)
            pPlayer->SetFirstPerson(false);
    }
    apActor->ClearMoveMode(0x3F);
    apActor->PickAnimations(1.0f, 1.0f);
    if (!bThirdPerson)
        pPlayer->SetFirstPerson(true);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006286E0 XB1.2.1 0x823DFDC0 PC1.2 0x00628470 PC1.1 0x0061A590 PC1.0 0x0061A780 XB1.0 ?.
void HighProcess::FindSpecialIdletoPlay(Actor* apActor, TESBoundObject* apObject, TESObjectREFR* apRef)
{
    TESIdleManager::SetUsedItem(apObject);
    TESIdleManager::SetUsedItemActivate(true);
    SInt32 ilevel = 0;
    if (apRef)
    {
        float factz = apActor->GetLocationOnReference().z;
        if (factz + 60.0f < apRef->GetLocationOnReference().z || apRef->IsNPC())
            ilevel = 1;
    }
    TESIdleManager::SetUsedItemLevel(ilevel);
    SetupSpecialIdle(apActor);
    TESIdleManager::SetUsedItem(0);
    TESIdleManager::SetUsedItemActivate(false);
    TESIdleManager::SetUsedItemLevel(-1);
}

// GLOBAL PC1.2.1 0x00B36C48 XB1.2.1 ? PC1.2 0x00B36C48 PC1.1 0x00AF5AC4 PC1.0 0x00ADCC80 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDistanceExteriorReactCombat;
// GLOBAL PC1.2.1 0x00B36C50 XB1.2.1 ? PC1.2 0x00B36C50 PC1.1 0x00AF5F10 PC1.0 0x00ADCC00 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDistanceInteriorReactCombat;
// Spectator event of the last spectator that raised an alarm.
// GLOBAL PC1.2.1 0x00B3B930 XB1.2.1 ? PC1.2 0x00B3B930 PC1.1 0x00AFDA3C PC1.0 0x00AE4310 XB1.0 ?. Name src: OR PDB
SpectatorEvent* pSpecEvent;

// Lets a spectator of a fight react to it: for each combat target of the fighter that the spectator is not
// watching, the spectator may join the combat on either side, raise an alarm for a guard, or flag that it saw an
// assault; crimes are reported against the combatants. Always returns false.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0063F950 XB1.2.1 0x823E19F0 PC1.2 0x0063F810 PC1.1 0x00629D60 PC1.0 0x00629F90 XB1.0 ?.
bool HighProcess::ReactToCombatSituation(Actor* apActor, Actor* pactor, bool bcombat, bool& bspectatorstart)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    BSSimpleList<CombatTarget*>* plist;
    if (!pactor->GetCombatController())
        return false;
    if (pPack)
    {
        bool bNoSpectate = (pPack->PackData.iPackFlags >> 12) & 1;
        if (bNoSpectate)
            return false;
    }
    if (apActor->IsinSpectator())
        return false;
    if (apActor->IsAlarmed())
        return false;
    if (apActor->IsInCombat(false))
        return false;
    if (!(pactor->GetDistanceFromReference(apActor, 0) <= fAIExteriorSpectatorDetection.uValue.f))
        return false;
    BSSimpleList<SpectatorEvent*>* peventlist = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, pactor);
    SpectatorEvent* pevent = peventlist->m_item;
    if (pevent && pevent->GetActorCount() && !pevent->IsActorInEvent(apActor, 0))
    {
        SpectatorEventActor* pspecactor = pevent->IsActorInEvent(pactor, 0);
        if (pactor->GetCombatController())
        {
            for (plist = pactor->GetCombatController()->pTargetList; plist; plist = plist->m_pkNext)
            {
                if (!plist->m_item)
                    break;
                if (apActor->IsInCombat(true))
                    break;
                if (apActor->IsAlarmed())
                    break;
                Actor* pcombatact = plist->m_item->pTargetActor;
                SpectatorEventActor* pCombatSpect = pevent->IsActorInEvent(pcombatact, 0);
                SInt32 iTargetCombatLevel = apActor->GetDisposition(pcombatact);
                if (pcombatact && apActor->ShouldHelpInAFight(pcombatact))
                {
                    SInt32 iactordisp = apActor->GetDisposition(pactor);
                    SInt32 idispcombat = AiFormulas::WantsEngageCombat(iactordisp, iTargetCombatLevel,
                        apActor->GetActorValue(ActorValue::AGGRESSION), apActor->GetDistanceFromReference(pactor, 0), bcombat,
                        apActor->IsCreature(), 0, apActor->GetActorValue(ActorValue::RESPONSIBILITY));
                    DetectionState* pstate = GetDetectionState(pcombatact);
                    if (pstate && pstate->iLevel > 0 && idispcombat > 0)
                    {
                        EnterCombat(apActor, pactor, 0, 0, 0, 0, 0, 0, 0, 1);
                        break;
                    }
                }
                SInt32 iactordisp = 0;
                if (apActor->ShouldHelpInAFight(pactor))
                    iactordisp = apActor->GetDisposition(pactor);
                if (pcombatact && (!apActor->IsActoraGuard() || pcombatact->IsActoraGuard()))
                {
                    bool bcrime = false;
                    BSSimpleList<SpectatorEvent*>* peventtemp = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, pactor);
                    BSSimpleList<SpectatorEvent*>* pspectatorseventlist = peventtemp;
                    SpectatorEvent* pspectatorEvent = 0;
                    for (; peventtemp; peventtemp = peventtemp->m_pkNext)
                    {
                        if (!peventtemp->m_item)
                            break;
                        pspectatorEvent = peventtemp->m_item;
                        SpectatorEventActor* pact = pspectatorEvent->IsActorInEvent(pactor, 0);
                        if (pact && pact->bBadGuy)
                        {
                            bcrime = true;
                            break;
                        }
                    }
                    pspectatorseventlist->RemoveAll();
                    delete pspectatorseventlist;
                    SInt32 idispcombat = AiFormulas::WantsEngageCombat(iTargetCombatLevel, iactordisp,
                        apActor->GetActorValue(ActorValue::AGGRESSION), apActor->GetDistanceFromReference(pcombatact, 0), bcombat,
                        apActor->IsCreature(), bcrime, apActor->GetActorValue(ActorValue::RESPONSIBILITY));
                    DetectionState* pstate = GetDetectionState(pcombatact);
                    if (pstate && pstate->iLevel > 0 && idispcombat > 0)
                    {
                        EnterCombat(apActor, pcombatact, 0, 0, 0, bcrime, 0, 0, 0, 1);
                        break;
                    }
                    SInt32 idistance = *fDistanceExteriorReactCombat.GetFloatPtr();
                    if (pactor->GetParentCell() && pactor->GetParentCell()->GetInterior())
                        idistance = *fDistanceInteriorReactCombat.GetFloatPtr();
                    if (!pactor->IsCreature() && !pactor->IsPartofEvilFaction() && !apActor->IsInCombat(false)
                        && pactor->GetCombatController()
                        && pactor->GetCombatController()->IsActoraCombatTarget(apActor)
                        && apActor->GetDistanceFromReference(pactor, 0) <= idistance
                        && !apActor->IsFleeing(false) && !(UInt8)apActor->IsYielding())
                    {
                        AlertGuardsToCombatCrime(pcombatact);
                        break;
                    }
                    if (!apActor->IsAlarmed() && !apActor->IsInCombat(false))
                    {
                        if (apActor->GetDistanceFromReference(pcombatact, 0) <= idistance
                            || (pPack && pPack->GetPackType() == 4))
                        {
                            if (!GetAlert())
                            {
                                bspectatorstart = true;
                                pSpecEvent = pspectatorEvent;
                            }
                        }
                    }
                }
                else if (apActor->IsActoraGuard() && !pactor->IsPartofEvilFaction())
                {
                    if (pspecactor->bBadGuy)
                    {
                        AlertGuardsToCombatCrime(pactor);
                        break;
                    }
                    if (pCombatSpect && pCombatSpect->bBadGuy)
                    {
                        AlertGuardsToCombatCrime((Actor*)pCombatSpect->pActor);
                        break;
                    }
                }
            }
        }
        if (pactor->GetCombatController())
        {
            for (plist = pactor->GetCombatController()->pTargetList; plist; plist = plist->m_pkNext)
            {
                if (!plist->m_item)
                    break;
                Actor* pcombatact = plist->m_item->pTargetActor;
                pspecactor = pevent->IsActorInEvent(pcombatact, 0);
                TESActorBase* ptestactorbase = 0;
                if (!pspecactor)
                    continue;
                if (pspecactor->pActor)
                {
                    ptestactorbase = ((Actor*)pspecactor->pActor)->GetActorBase(true);
                    if (ptestactorbase->listFactions.IsEmpty())
                        ptestactorbase = ((Actor*)pspecactor->pActor)->GetActorBase(false);
                }
                if (((Actor*)pspecactor->pActor)->IsNpc() && ((Actor*)pspecactor->pActor)->IsInCombatantFaction()
                    && !ptestactorbase->IsInEvilFactionsOnly() && !pspecactor->bBadGuy)
                {
                    Crime* pcrime = g_processManager.GetCrimeinGlobalCrimeList(pactor, pcombatact, TESPackage::CRIME_TYPE_ATTACK);
                    if (pcrime)
                        apActor->InitiateAlarm(pcrime, 0, 1, 0);
                }
            }
        }
        if (pspecactor && ((Actor*)pspecactor->pActor)->GetCombatTarget() == pPlayer)
        {
            TESActorBase* ptestactorbase = ((Actor*)pspecactor->pActor)->GetActorBase(true);
            if (ptestactorbase->listFactions.IsEmpty())
                ptestactorbase = ((Actor*)pspecactor->pActor)->GetActorBase(false);
            if (!ptestactorbase->IsInEvilFactionsOnly())
            {
                Crime* pcrime = g_processManager.GetCrimeinGlobalCrimeList((Actor*)pspecactor->pActor, pactor, TESPackage::CRIME_TYPE_ATTACK);
                if (pcrime)
                    apActor->InitiateAlarm(pcrime, 0, 1, 0);
            }
        }
        if (apActor->IsSleeping())
        {
            apActor->InitiateGetUpPackage();
            apActor->pCurrentProcess->iCurrentProcedureIndex--;
        }
    }
    peventlist->RemoveAll();
    delete peventlist;
    return false;
}

// GLOBAL PC1.2.1 0x00B36778 XB1.2.1 ? PC1.2 0x00B36778 PC1.1 0x00AF5FA4 PC1.0 0x00ADD118 XB1.0 ?. Name src: EXE
extern SettingT<GameSettingCollection> gs_fSneakSeenMin;
// GLOBAL PC1.2.1 0x00B36770 XB1.2.1 ? PC1.2 0x00B36770 PC1.1 0x00AF5EE0 PC1.0 0x00ADCD78 XB1.0 ?. Name src: EXE
extern SettingT<GameSettingCollection> gs_fSneakNoticedMin;
// GLOBAL PC1.2.1 0x00B36788 XB1.2.1 ? PC1.2 0x00B36788 PC1.1 0x00AF5DE8 PC1.0 0x00ADCFA0 XB1.0 ?. Name src: EXE
extern SettingT<GameSettingCollection> gs_fSneakLostMin;
// GLOBAL PC1.2.1 0x00B36780 XB1.2.1 ? PC1.2 0x00B36780 PC1.1 0x00AF5F64 PC1.0 0x00ADD0F0 XB1.0 ?. Name src: EXE
extern SettingT<GameSettingCollection> gs_fSneakUnseenMin;
// GLOBAL PC1.2.1 0x00B36880 XB1.2.1 ? PC1.2 0x00B36880 PC1.1 0x00AF5EF0 PC1.0 0x00ADD080 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightAbleToDetectTimer;
// GLOBAL PC1.2.1 0x00B36A60 XB1.2.1 ? PC1.2 0x00B36A60 PC1.1 0x00AF5C38 PC1.0 0x00ADCE28 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iCrimeGoldAttackMin;

// Updates how well an actor detects another and reacts to a seen actor: the detection level is stored, a
// fighter that loses sight of its target long enough stops the fight, and a seen actor can be attacked, reported
// to a guard or watched as a fight.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00640900 XB1.2.1 0x823E0D08 PC1.2 0x006407C0 PC1.1 0x0062D320 PC1.0 0x0062D550 XB1.0 ?.
void HighProcess::DetectActor(TESObjectREFR* pref, Actor* apActor, bool& bspectatorstart)
{
    SInt32 iCombatLevel = 0;
    GetPackageThatIsRunning();
    if (!pref || pref->GetDisabled() || !pref->IsActor())
        return;
    Actor* ptargetact = (Actor*)pref;
    if (ptargetact != apActor)
    {
        bool bincombat;
        if (ptargetact == pPlayer)
            bincombat = pPlayer->IsPlayerCharacterInCombat(false);
        else
            bincombat = ptargetact->IsInCombat(false);
        bool blinesight;
        iCombatLevel = apActor->GetDetectionLevelAgainstActor(1, ptargetact, blinesight, bincombat, 0, 0);
        float fLevel = (float)iCombatLevel;
        DETECTION_LEVEL elevel = DETECTION_LOST;
        if (fLevel > gs_fSneakSeenMin.uValue.f)
            elevel = DETECTION_SEEN;
        DetectionState* pstate = GetDetectionState(apActor);
        if (!pstate)
            pstate = InsertIntoDetectionList(ptargetact, elevel, blinesight, iCombatLevel);
        if (pstate)
        {
            pstate->iLevel = iCombatLevel;
            pstate->eDetectionLevel = elevel;
            pstate->bLineofSight = blinesight;
            if (fLevel > *gs_fSneakSeenMin.GetFloatPtr())
                elevel = DETECTION_SEEN;
            else
            {
                switch (pstate->eDetectionLevel)
                {
                case DETECTION_LOST:
                    if (fLevel < *gs_fSneakSeenMin.GetFloatPtr() && fLevel > *gs_fSneakNoticedMin.GetFloatPtr())
                        elevel = DETECTION_NOTICED;
                    break;
                case DETECTION_UNSEEN:
                    if (fLevel > *gs_fSneakNoticedMin.GetFloatPtr())
                        elevel = DETECTION_NOTICED;
                    else if (fLevel < *gs_fSneakUnseenMin.GetFloatPtr())
                        elevel = DETECTION_LOST;
                    break;
                case DETECTION_NOTICED:
                    if (fLevel < *gs_fSneakLostMin.GetFloatPtr())
                        elevel = DETECTION_UNSEEN;
                    break;
                case DETECTION_SEEN:
                    elevel = DETECTION_UNSEEN;
                    break;
                }
            }
            pstate->eDetectionLevel = elevel;
        }
    }
    if (apActor->GetCombatController())
    {
        Actor* pcombattarget = apActor->GetCombatController()->GetTarget();
        if (!apActor->GetCombatController()->GetForceCombat() && pcombattarget == ptargetact)
        {
            if ((float)iCombatLevel <= *gs_fSneakSeenMin.GetFloatPtr())
            {
                float fTimer = fInCombatNoDetectionTimer + appTimer.GetSeconds();
                this->fInCombatNoDetectionTimer = fTimer;
                if (fTimer >= *fFightAbleToDetectTimer.GetFloatPtr())
                {
                    apActor->StopCombat(ptargetact);
                    this->fInCombatNoDetectionTimer = 0.0f;
                }
            }
            else
                this->fInCombatNoDetectionTimer = 0.0f;
        }
    }
    if (!((float)iCombatLevel > gs_fSneakSeenMin.uValue.f))
        return;
    if (ptargetact->IsDead(false) && !ptargetact->IsDying() && !ptargetact->pCurrentProcess->GetGreetingFlag() && !(ptargetact->fCheckMyDeadBodyTimer > 0.0f))
        bCheckDeadTalk = 1;
    if (ptargetact->IsDead(false))
        return;
    Actor* pNoTarget = 0;
    SInt32 idetection = 0;
    bool bisInCombat = false;
    if (ptargetact->GetCombatController())
        bisInCombat = true;
    bool bcrime = false;
    Actor* pCriminal = 0;
    if (bisInCombat)
    {
        if (!(ptargetact->IsInCombatantFaction() && pPlayer->IsInCombatantFaction()) && ptargetact->pCurrentProcess->GetIsAggressor()
            && apActor->IsActoraGuard() && ptargetact != pPlayer)
            EnterCombat(apActor, ptargetact, 0, 0, 0, 0, 0, 0, 0, 1);
        Actor* penemycombat = 0;
        if (!Main::GetSceneIsComplex())
        {
            idetection = ptargetact->GetCombatController()->GetHighestDispositionToTargets(apActor, penemycombat);
            if (penemycombat && !apActor->ShouldHelpInAFight(penemycombat))
                idetection = 0;
        }
        else if (ptargetact->GetActorBase(false)->IsInEvilFactionsOnly()
            && apActor->GetActorBase(false)->IsInEvilFactionsOnly())
            idetection = 0;
        else if (ptargetact->GetActorBase(false)->IsInEvilFactionsOnly()
            || apActor->GetActorBase(false)->IsInEvilFactionsOnly())
            idetection = 100;
        else
            idetection = 0;
        if (penemycombat)
        {
            BSSimpleList<SpectatorEvent*>* peventlist = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, penemycombat);
            for (BSSimpleList<SpectatorEvent*>* ptemp = peventlist; ptemp; ptemp = ptemp->m_pkNext)
            {
                if (!ptemp->m_item)
                    break;
                SpectatorEventActor* pact = ptemp->m_item->IsActorInEvent(penemycombat, 0);
                if (pact && pact->bBadGuy)
                {
                    bcrime = true;
                    pCriminal = (Actor*)pact->pActor;
                    break;
                }
            }
            peventlist->RemoveAll();
            delete peventlist;
        }
    }
    Actor* pOtherLeader;
    if (ptargetact->pCurrentProcess && ptargetact->pCurrentProcess->GetCommandingActor())
        pOtherLeader = ptargetact->pCurrentProcess->GetCommandingActor();
    else
        pOtherLeader = ptargetact;
    Actor* pactor = apActor;
    if (GetCommandingActor())
    {
        pactor = GetCommandingActor();
        if (pactor == pPlayer)
        {
            pactor = pOtherLeader;
            pOtherLeader = pPlayer;
        }
    }
    if (bcrime && pCriminal && pactor->IsActoraGuard() && pCriminal != pPlayer)
        EnterCombat(pactor, pCriminal, 0, 0, 0, 0, 0, 0, 0, 1);
    SInt32 idispcombat = AiFormulas::WantsEngageCombat(pactor->GetDisposition(pOtherLeader), idetection,
        pactor->GetActorValue(ActorValue::AGGRESSION), pactor->GetDistanceFromReference(pOtherLeader, 0), bisInCombat,
        pactor->IsCreature(), bcrime, pactor->GetActorValue(ActorValue::RESPONSIBILITY));
    if (pactor->GetGhost() || pOtherLeader->GetGhost() || pactor == pOtherLeader)
        idispcombat = 0;
    if (idispcombat <= 0)
    {
        SInt32 idistance = *fDistanceExteriorReactCombat.GetFloatPtr();
        if (ptargetact->GetParentCell() && ptargetact->GetParentCell()->GetInterior())
            idistance = *fDistanceInteriorReactCombat.GetFloatPtr();
        if (!apActor->IsInCombat(false) && ptargetact->GetCombatController()
            && ptargetact->GetCombatController()->IsActoraCombatTarget(apActor)
            && !(apActor->GetDistanceFromReference(ptargetact, 0) > idistance) && !ptargetact->IsFleeing(false)
            && !ptargetact->IsYielding())
            AlertGuardsToCombatCrime(ptargetact);
    }
    if (!(!apActor->IsCreature() && ptargetact->IsNPC() && ptargetact->GetRace()->GetPlayable()
        && !ptargetact->GetActorBase(false)->IsInEvilFactionsOnly()) && idispcombat > 0)
    {
        apActor->IsActoraGuard();
        bool abflag;
        if (apActor->GetActorBase(false)->IsInEvilFactionsOnly())
            abflag = true;
        else
            abflag = !SpectatorEventsRunning.IsActorBadGuy(ptargetact);
        EnterCombat(apActor, ptargetact, 0, 0, 0, abflag, 0, 0, 0, 1);
    }
    else if (apActor->IsActoraGuard() && ptargetact->IsNPC() && !ptargetact->IsInCombat(false) && !apActor->IsInCombat(false)
        && ptargetact->GetCrimeGold() >= iCrimeGoldAttackMin.uValue.i && !(ptargetact == pPlayer && pPlayer->GetisInJail()))
        apActor->InitiateAlarm(0, 0, 0, ptargetact);
    else if (!apActor->IsActoraGuard() && idispcombat > 0)
    {
        Actor* pcombattarget = ptargetact->GetCombatController() ? ptargetact->GetCombatController()->GetTarget() : pNoTarget;
        if (!(ptargetact->IsInCombatantFaction() && pcombattarget && pcombattarget->IsInCombatantFaction()))
        {
            apActor->IsActoraGuard();
            bool abflag;
            if (apActor->GetActorBase(false)->IsInEvilFactionsOnly())
                abflag = true;
            else if (ptargetact->GetActorBase(false)->IsInEvilFactionsOnly())
                abflag = false;
            else
                abflag = !SpectatorEventsRunning.IsActorBadGuy(ptargetact);
            if (EnterCombat(apActor, ptargetact, abflag, 0, 0, abflag, 0, 0, 0, 1))
                plastDetected = (TESObjectREFR*)ptargetact;
        }
    }
    ReactToCombatSituation(apActor, ptargetact, bisInCombat, bspectatorstart);
}

// GLOBAL PC1.2.1 0x00B36708 XB1.2.1 ? PC1.2 0x00B36708 PC1.1 0x00AF5BF8 PC1.0 0x00ADCD68 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSneakMaxDistance;
// GLOBAL PC1.2.1 0x00B36928 XB1.2.1 ? PC1.2 0x00B36928 PC1.1 0x00AF59C8 PC1.0 0x00ADCBE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDetectionCommentTimer;
// GLOBAL PC1.2.1 0x00B372F0 XB1.2.1 0x82A722BC PC1.2 0x00B372F0 PC1.1 0x00AF61C0 PC1.0 0x00ADD348 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAICombatMinDetection;
namespace AiFormulas { bool ComputeShouldSendAlarm(SInt32 aiDisposition, SInt32 aiValue); }

// Updates what an actor detects: the player's combatants and spectator events, the detection level of the
// player with the detection comments, the fight detect timer, attacking or reporting the player, trespassing,
// joining a fight the player is in as a spectator, and the detection of the other high process actors.
// Returns true when the actor started combat or a reaction.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006411E0 XB1.2.1 0x823D7AE0 PC1.2 0x006410A0 PC1.1 0x0062DB60 PC1.0 0x0062DD90 XB1.0 ?.
bool HighProcess::RunDetection(Actor* apActor)
{
    apActor->IsDead(false);
    if (!g_processManager.bRunDetection)
        return false;
    bCheckDeadTalk = 0;
    TESPackage* pPack = GetPackageThatIsRunning();
    bool bspectatorstart = false;
    TempRefList.RemoveAll();
    BSSimpleList<TESObjectREFR*>* pNode = pPlayer->pPlayerCombatList;
    SInt32 iWants = 0;
    bool bcombat = false;
    SInt32 idispcombat = 0;
    Actor* pWitness = 0;
    bool bcrime = false;
    Actor* pCombatant = 0;
    SInt32 idispostion = apActor->GetDisposition(pPlayer);
    Actor* pTarget = pPlayer;
    float fdistance = fSneakMaxDistance.uValue.f;
    bool bPlayerCriminal = false;
    pWitness = 0;
    bool bGuardCombatant = false;
    if (!Main::GetSceneIsComplex() && pNode)
    {
        for (;;)
        {
            if (pNode->IsEmpty())
                break;
            pCombatant = 0;
            if (pNode->m_item && pNode->m_item->IsActor())
                pCombatant = (Actor*)pNode->m_item;
            SInt32 idis = 0;
            bool bRemoved = false;
            if (pCombatant)
            {
                if (!pCombatant->IsInCombat(true))
                {
                    pPlayer->RemoveActorFromPlayercombatList(pCombatant);
                    pNode = pPlayer->pPlayerCombatList;
                    pCombatant = 0;
                    bRemoved = true;
                }
                else
                {
                    BaseProcess* pCombatantProcess = pCombatant->pCurrentProcess;
                    if (pCombatantProcess && !pCombatantProcess->GetProcessLevel() && apActor->ShouldHelpInAFight(pCombatant))
                        idis = apActor->GetDisposition(pCombatant);
                }
            }
            if (!bRemoved && idis > idispcombat)
            {
                idispcombat = idis;
                BSSimpleList<SpectatorEvent*>* peventlist = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, pCombatant);
                if (peventlist->IsEmpty())
                {
                    SpectatorEvent* pevent = new SpectatorEvent;
                    pevent->eEventType = PTYPE_COMBAT;
                    SpectatorEventsRunning.AddEvent(pevent);
                    bool bbadguy = false;
                    if (pCombatant->IsFleeing(false) || pCombatant->IsAlarmed())
                        bbadguy = true;
                    pevent->AddActorToEvent(pPlayer, bbadguy, -1);
                    pevent->AddActorToEvent(pCombatant, !bbadguy, -1);
                    bcrime = true;
                    bPlayerCriminal = bbadguy;
                    if (bbadguy)
                        pWitness = pCombatant;
                    peventlist->RemoveAll();
                    delete peventlist;
                    break;
                }
                SpectatorEvent* pevent = peventlist->m_item;
                if (pevent)
                {
                    SpectatorEventActor* pCombatantEntry = pevent->IsActorInEvent(pCombatant, 0);
                    SpectatorEventActor* pPlayerEntry = pevent->IsActorInEvent(pPlayer, 0);
                    if (pPlayerEntry && pPlayerEntry->bBadGuy)
                    {
                        bPlayerCriminal = true;
                        pWitness = pCombatant;
                    }
                    if (pCombatantEntry && pCombatantEntry->bBadGuy)
                    {
                        bcrime = true;
                        peventlist->RemoveAll();
                        delete peventlist;
                        break;
                    }
                }
                peventlist->RemoveAll();
                delete peventlist;
            }
            if (!bRemoved)
                bcombat = true;
            if (!pNode)
                break;
            pNode = pNode->m_pkNext;
            if (!pNode)
                break;
        }
        if (pCombatant && pCombatant->IsActoraGuard())
            bGuardCombatant = true;
    }
    SInt32 iTargetDisposition;
    if (!pTarget->IsDead(false))
    {
        Actor* pOther = pTarget;
        BaseProcess* pTargetProcess = pTarget->pCurrentProcess;
        if (pTargetProcess && pTargetProcess->GetCommandingActor())
            pOther = pTarget->pCurrentProcess->GetCommandingActor();
        Actor* pSelf = apActor;
        if (GetCommandingActor())
        {
            pSelf = GetCommandingActor();
            if (pSelf == pPlayer)
            {
                pSelf = pOther;
                pOther = pPlayer;
            }
        }
        iTargetDisposition = pSelf->GetDisposition(pOther);
        if (pSelf != pOther)
            iWants = AiFormulas::WantsEngageCombat(iTargetDisposition, idispcombat, pSelf->GetActorValue(ActorValue::AGGRESSION),
                pSelf->GetDistanceFromReference(pOther, 0), bcombat, pSelf->IsCreature(), bcrime,
                pSelf->GetActorValue(ActorValue::RESPONSIBILITY));
    }
    else
        iTargetDisposition = apActor->GetDisposition(pTarget);
    if (!apActor->GetParentCell() || !apActor->GetParentCell()->GetInterior())
        fdistance = fdistance + fdistance;
    if (apActor->GetDistanceFromReference(pPlayer, 0) <= fdistance)
    {
        SInt32 idetection;
        if (pTarget != apActor)
        {
            bool blinesight;
            idetection = apActor->GetDetectionLevelAgainstActor(1, pTarget, blinesight, bcombat, 0, 0);
            DetectionState* pstate = GetDetectionState(pTarget);
            if (!pstate)
                pstate = InsertIntoDetectionList(pTarget, DETECTION_LOST, blinesight, idetection);
            UInt32 eprevlevel = pstate->eDetectionLevel;
            DETECTION_LEVEL elevel = (DETECTION_LEVEL)eprevlevel;
            bool bLevelChanged = false;
            if (pPlayer->IsDead(false) && !pPlayer->IsDying() && !pPlayer->pCurrentProcess->GetGreetingFlag() && pPlayer->fCheckMyDeadBodyTimer <= 0.0f)
                this->bCheckDeadTalk = 1;
            float fLevel = (float)idetection;
            if (fLevel > gs_fSneakSeenMin.uValue.f)
                elevel = DETECTION_SEEN;
            else
            {
                switch (eprevlevel)
                {
                case 0:
                    if (fLevel < *gs_fSneakSeenMin.GetFloatPtr() && fLevel > *gs_fSneakNoticedMin.GetFloatPtr())
                        elevel = DETECTION_NOTICED;
                    break;
                case 1:
                    if (fLevel > *gs_fSneakNoticedMin.GetFloatPtr())
                        elevel = DETECTION_NOTICED;
                    else if (fLevel < *gs_fSneakUnseenMin.GetFloatPtr())
                        elevel = DETECTION_LOST;
                    break;
                case 2:
                    if (fLevel < *gs_fSneakLostMin.GetFloatPtr())
                        elevel = DETECTION_UNSEEN;
                    break;
                case 3:
                    elevel = DETECTION_UNSEEN;
                    break;
                }
            }
            pstate->eDetectionLevel = elevel;
            pstate->iLevel = idetection;
            pstate->bLineofSight = blinesight;
            if (elevel != eprevlevel)
                bLevelChanged = true;
            if (iWants > 0 || (pPlayer->IsTresPassing() && AiFormulas::ComputeShouldSendAlarm(idispostion, pTarget->GetActorValue(ActorValue::RESPONSIBILITY))))
            {
                if (!apActor->IsSleeping() && apActor->IsNpc() && (pTarget->pCurrentProcess->GetDetectionTimer() < 0.0f || bLevelChanged)
                    && !GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE))
                {
                    TESTopic* pTopic = 0;
                    switch (elevel)
                    {
                    case 0:
                        pTopic = TESTopic::GetTopic(DT_DETECTION, 3);
                        break;
                    case 1:
                        pTopic = TESTopic::GetTopic(DT_DETECTION, 2);
                        break;
                    case 2:
                        pTopic = TESTopic::GetTopic(DT_DETECTION, 0);
                        break;
                    case 3:
                        pTopic = TESTopic::GetTopic(DT_DETECTION, 1);
                        break;
                    }
                    if (!apActor->IsAlarmed() && !apActor->IsFleeing(false) && !apActor->IsInCombat(true)
                        && pTopic && !pTopic->m_listQuestInfo.IsEmpty())
                    {
                        ProcessGreet(apActor, pTopic, 0, 0, 1);
                        char string[300];
                        sprintf(string, "%s sees %s at %d ", apActor->GetFullName(), pTarget->GetFullName(),
                            elevel);
                        Interface::PrintLine(string);
                        pTarget->pCurrentProcess->SetDetectionTimer(*fDetectionCommentTimer.GetFloatPtr());
                    }
                }
                else
                    pTarget->ReduceDetectionTimer();
            }
        }
        Actor* pcombattarget = 0;
        if (apActor->GetCombatController())
        {
            pcombattarget = apActor->GetCombatController()->GetTarget();
            if (!apActor->GetCombatController()->GetForceCombat() && pcombattarget == pPlayer)
                {
                    if (apActor->GetCombatController()->IsTargetUndetectable())
                    {
                        float fTimer = fInCombatNoDetectionTimer + appTimer.GetSeconds();
                        fInCombatNoDetectionTimer = fTimer;
                        if (fTimer > *fFightAbleToDetectTimer.GetFloatPtr())
                        {
                            apActor->StopCombat(pcombattarget);
                            if (!apActor->IsInCombat(true))
                                apActor->InitiateSearchForAttacker(pcombattarget);
                        }
                    }
                    if (idetection <= iAICombatMinDetection.uValue.i)
                    {
                        float fTimer = fInCombatNoDetectionTimer + appTimer.GetSeconds();
                        fInCombatNoDetectionTimer = fTimer;
                        if (fTimer >= *fFightAbleToDetectTimer.GetFloatPtr())
                        {
                            apActor->StopCombat(pcombattarget);
                            if (!apActor->IsInCombat(true))
                                apActor->InitiateSearchForAttacker(pcombattarget);
                        }
                    }
                    else
                        fInCombatNoDetectionTimer = 0.0f;
                }
        }
        if ((float)idetection > gs_fSneakSeenMin.uValue.f)
        {
            if (!pTarget->IsDead(false))
            {
                if (iWants <= 0)
                {
                    SInt32 iRadius = *fDistanceExteriorReactCombat.GetFloatPtr();
                    if (pTarget->GetParentCell() && pTarget->GetParentCell()->GetInterior())
                        iRadius = *fDistanceInteriorReactCombat.GetFloatPtr();
                }
                if (apActor->IsActoraGuard() && !pTarget->GetCombatController() && !apActor->GetCombatController()
                    && (bPlayerCriminal || pTarget->GetCrimeGold() >= iCrimeGoldAttackMin.uValue.i)
                    && !(pTarget == pPlayer && pPlayer->GetisInJail()))
                {
                    if (pPlayer->GetCrimeGold() != 0.0f)
                        apActor->InitiateAlarm(0, 0, 0, pTarget);
                    else if (pWitness)
                        pWitness->AttackAlarm(pPlayer, 1);
                }
                else if ((apActor->IsActoraGuard() && pTarget == pPlayer && (pPlayer->bEscapedfromJail || pPlayer->bBeingChased))
                    || ((!apActor->IsActoraGuard() || bGuardCombatant) && iWants > 0))
                {
                    if (!(pTarget->IsInCombatantFaction() && pcombattarget && pcombattarget->IsInCombatantFaction()))
                    {
                        bool abflag = !apActor->IsActoraGuard();
                        if (apActor->GetActorBase(false)->IsInEvilFactionsOnly())
                            abflag = true;
                        else if (!apActor->IsActoraGuard())
                        {
                            BSSimpleList<SpectatorEvent*>* peventlist = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, pPlayer);
                            if (peventlist->IsEmpty())
                                abflag = true;
                            else
                                abflag = !SpectatorEventsRunning.IsActorBadGuy(pPlayer);
                            peventlist->RemoveAll();
                            delete peventlist;
                        }
                        if (EnterCombat(apActor, pTarget, abflag, 0, 0, abflag, 0, 0, 0, 1))
                            return true;
                        TESObjectREFR* pref = (TESObjectREFR*)pPlayer;
                        plastDetected = pref;
                    }
                }
            }
            if ((pTarget == pPlayer || pTarget->GetActorValue(ActorValue::SNEAK) != 100) && pTarget->IsTresPassing()
                && !apActor->IsProcessingTresPassAlarm())
            {
                TESForm* powner = (TESForm*)pTarget->GetParentCell()->GetOwner();
                bool bevil = false;
                if (powner)
                {
                    if (powner->GetFormType() == NPC__ID)
                    {
                        if (((TESActorBase*)powner)->IsInEvilFactionsOnly())
                            bevil = true;
                    }
                    else if (powner->GetFormType() == FACT_ID && ((TESFaction*)powner)->GetEvil())
                        bevil = true;
                }
                TESActorBase* ptestactorbase = apActor->GetActorBase(true);
                if (ptestactorbase->listFactions.IsEmpty())
                    ptestactorbase = apActor->GetActorBase(false);
                if ((!bevil || ptestactorbase->IsInEvilFactionsOnly())
                    && AiFormulas::ComputeShouldSendAlarm(iTargetDisposition, apActor->GetActorValue(ActorValue::RESPONSIBILITY)))
                {
                    TESObjectCELL* pcell = pTarget->GetParentCell();
                    TrespassPackage* ptrespack = pTarget->GetExtra()->GetTrespassPackage();
                    if (ptrespack)
                    {
                        if (ptrespack->pObjectOwned && ptrespack->pObjectOwned->GetFormType() == CELL_ID && pcell != (TESObjectCELL*)ptrespack->pObjectOwned)
                        {
                            pTarget->GetExtra()->RemoveTrespassPackage();
                            ptrespack = 0;
                        }
                    }
                    if (!ptrespack)
                    {
                        UInt32 uiPublic = 1;
                        if (pcell->GetOffLimits())
                            uiPublic = 0;
                        ptrespack = new TrespassPackage(pTarget, (TESForm*)pcell->GetOwner(), pcell, uiPublic);
                        pTarget->GetExtra()->SetTrespassPackageExtra(ptrespack);
                        pTarget->AddChange(CHANGE_ACTOR_EXTRA_TRESPASS_PACKAGE);
                    }
                    Crime* pcrime = g_processManager.GetCrimeinGlobalCrimeList(pTarget, 0, TESPackage::CRIME_TYPE_TRESPASS);
                    if ((!pcrime || pcrime->DoesActorCareAboutCrime(apActor->GetDisposition(pTarget), apActor))
                        && !apActor->IsTresPassing())
                    {
                        apActor->InitiateTresPassPackage(ptrespack);
                        return true;
                    }
                    if (!pTarget->IsTresPassing())
                    {
                        pTarget->GetExtra()->RemoveTrespassPackage();
                        pTarget->RemoveChange(CHANGE_ACTOR_EXTRA_TRESPASS_PACKAGE);
                    }
                    return true;
                }
            }
            BSSimpleList<TESObjectREFR*>* pHeadoflist = pPlayer->pPlayerCombatList;
            if (!(!pHeadoflist || (pPack && ((UInt8)(pPack->PackData.iPackFlags >> 12) & 1)) || apActor->IsinSpectator()
                || !apActor->IsNpc() || apActor->IsAlarmed() || apActor->IsInCombat(false)))
            {
                double dDistance = pTarget->GetDistanceFromReference(apActor, 0);
                if (*fAIExteriorSpectatorDetection.GetFloatPtr() >= dDistance)
                {
                    BSSimpleList<SpectatorEvent*>* peventlist = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, pTarget);
                    SpectatorEvent* pevent = peventlist->m_item;
                    if (pevent && !pTarget->IsinSpectator() && pevent->GetActorCount() && !pevent->IsActorInEvent(apActor, 0)
                        && !apActor->IsInDialoguewithPlayer())
                    {
                        pevent->IsActorInEvent(pTarget, 0);
                        BSSimpleList<TESObjectREFR*>* plist = pHeadoflist;
                        while (plist && plist->m_item)
                        {
                            Actor* pFighter = (Actor*)plist->m_item;
                            if (!apActor->IsActoraGuard() || pFighter->IsActoraGuard())
                            {
                                SInt32 iRadius = *fDistanceExteriorReactCombat.GetFloatPtr();
                                if (pTarget->GetParentCell() && pTarget->GetParentCell()->GetInterior())
                                    iRadius = *fDistanceInteriorReactCombat.GetFloatPtr();
                                if (!apActor->IsInCombat(false) && pTarget->GetCombatController()
                                    && pTarget->GetCombatController()->IsActoraCombatTarget(apActor)
                                    && iRadius >= apActor->GetDistanceFromReference(pTarget, 0)
                                    && !pTarget->IsFleeing(false) && !pTarget->IsYielding())
                                {
                                    AlertGuardsToCombatCrime(pTarget);
                                    for (; plist; plist = plist->m_pkNext)
                                    {
                                        if (!plist->m_item)
                                            break;
                                        SpectatorEventActor* pEntry = pevent->IsActorInEvent((Actor*)plist->m_item, 0);
                                        if (pEntry && ((Actor*)pEntry->pActor)->IsNpc() && pEntry->bBadGuy
                                            && !((Actor*)pEntry->pActor)->IsInCombatantFaction())
                                        {
                                            SInt32 iReact = *fDistanceExteriorReactCombat.GetFloatPtr();
                                            if (!apActor->IsAlarmed() && !apActor->IsInCombat(false)
                                                && iReact >= apActor->GetDistanceFromReference(pcombattarget, 0))
                                            {
                                                bspectatorstart = true;
                                                pSpecEvent = pevent;
                                            }
                                        }
                                    }
                                    break;
                                }
                                SInt32 iReact;
                                if (apActor->GetParentCell() && apActor->GetParentCell()->GetInterior())
                                    iReact = *fDistanceInteriorReactCombat.GetFloatPtr();
                                else
                                    iReact = *fDistanceExteriorReactCombat.GetFloatPtr();
                                if (!apActor->IsAlarmed() && !apActor->IsInCombat(false)
                                    && iReact >= apActor->GetDistanceFromReference(pPlayer, 0))
                                {
                                    bspectatorstart = true;
                                    pSpecEvent = pevent;
                                }
                            }
                            for (plist = pHeadoflist; plist; plist = plist->m_pkNext)
                            {
                                Actor* pMember = (Actor*)plist->m_item;
                                if (!pMember)
                                    break;
                                SpectatorEventActor* pEntry = pevent->IsActorInEvent(pMember, 0);
                                if (!pEntry || !((Actor*)pEntry->pActor)->IsNpc())
                                    continue;
                                if (apActor->IsActoraGuard() && pEntry->bBadGuy && !((Actor*)pEntry->pActor)->IsActoraGuard())
                                {
                                    if (!(pTarget->IsInCombatantFaction() && pMember && pMember->IsInCombatantFaction()))
                                        apActor->pCurrentProcess->EnterCombat(apActor, pEntry->pActor, 0, 0, 0, 0, 0, 0, 0, 1);
                                    return true;
                                }
                                if (apActor->IsActoraGuard() && ((Actor*)pEntry->pActor)->IsActoraGuard())
                                {
                                    if (!(pTarget->IsInCombatantFaction() && pMember && pMember->IsInCombatantFaction()))
                                        apActor->pCurrentProcess->EnterCombat(apActor, pTarget, 0, 0, 0, 0, 0, 0, 0, 1);
                                    return true;
                                }
                                SInt32 iReact = *fDistanceExteriorReactCombat.GetFloatPtr();
                                if (!apActor->IsAlarmed() && !apActor->IsInCombat(false)
                                    && iReact >= apActor->GetDistanceFromReference(pcombattarget, 0))
                                {
                                    bspectatorstart = true;
                                    pSpecEvent = pevent;
                                }
                            }
                        }
                    }
                    peventlist->RemoveAll();
                    delete peventlist;
                    if (bspectatorstart && pSpecEvent && !apActor->IsAlarmed() && !apActor->IsInCombat(false)
                        && !(pCurrentPackage && ((UInt8)(pCurrentPackage->PackData.iPackFlags >> 22) & 1)))
                        apActor->InitiateSpectator(pSpecEvent);
                }
            }
        }
    }
    else
    {
        DetectionState* pstate = GetDetectionState(pPlayer);
        if (!pstate)
            InsertIntoDetectionList(pPlayer, DETECTION_LOST, 0, iAICombatMinDetection.uValue.i);
        else
            pstate->iLevel = iAICombatMinDetection.uValue.i;
        SInt32 idetection = iAICombatMinDetection.uValue.i;
        if (apActor->GetCombatController())
        {
            Actor* pcombattarget = apActor->GetCombatController()->GetTarget();
            if (!(apActor->GetCombatController()->GetForceCombat() || pcombattarget != pPlayer))
            {
                {
                    if (apActor->GetCombatController()->IsTargetUndetectable())
                    {
                        float fTimer = fInCombatNoDetectionTimer + appTimer.GetSeconds();
                        fInCombatNoDetectionTimer = fTimer;
                        if (fTimer > *fFightAbleToDetectTimer.GetFloatPtr())
                        {
                            apActor->StopCombat(pcombattarget);
                            if (!apActor->IsInCombat(true))
                                apActor->InitiateSearchForAttacker(pcombattarget);
                        }
                    }
                    if (idetection <= iAICombatMinDetection.uValue.i)
                    {
                        float fTimer = fInCombatNoDetectionTimer + appTimer.GetSeconds();
                        fInCombatNoDetectionTimer = fTimer;
                        if (fTimer >= *fFightAbleToDetectTimer.GetFloatPtr())
                        {
                            apActor->StopCombat(pcombattarget);
                            if (!apActor->IsInCombat(true))
                                apActor->InitiateSearchForAttacker(pcombattarget);
                        }
                    }
                    else
                        fInCombatNoDetectionTimer = 0.0f;
                }
                if (iWants > 0 || (pPlayer->IsTresPassing() && AiFormulas::ComputeShouldSendAlarm(idispostion, pTarget->GetActorValue(ActorValue::RESPONSIBILITY))))
                {
                    if (!apActor->IsSleeping() && apActor->IsNpc() && apActor->GetCurrentAIProcess()->GetDetectionTimer() < 0.0f && !GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE))
                    {
                        TESTopic* pTopic = TESTopic::GetTopic(DT_DETECTION, 3);
                        if (!apActor->IsAlarmed() && !apActor->IsFleeing(false) && !apActor->IsInCombat(true)
                            && pTopic && !pTopic->m_listQuestInfo.IsEmpty())
                        {
                            SetActionHeadTrackTarget(pPlayer);
                            apActor->SetDialogueItemTarget(pPlayer);
                            ProcessGreet(apActor, pTopic, 0, 0, 1);
                            apActor->pCurrentProcess->SetDetectionTimer(*fDetectionCommentTimer.GetFloatPtr());
                        }
                    }
                    else
                        apActor->ReduceDetectionTimer();
                }
            }
        }
    }
    ReferenceProcessList* pRefItem = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH);
    BSSimpleList<MobileObject*>* pmoblist = pRefItem->GetHead();
    this->plastDetected = 0;
    float fMaxRange = fSneakMaxDistance.uValue.f;
    if (!apActor->GetParentCell() || !apActor->GetParentCell()->GetInterior())
        fMaxRange = fMaxRange + fMaxRange;
    for (; pmoblist; pmoblist = pmoblist->m_pkNext)
    {
        Actor* pOther = (Actor*)pmoblist->m_item;
        if (!pOther || this->plastDetected)
            break;
        if (apActor->GetDistanceFromReference(pOther, 0) <= fMaxRange)
            DetectActor(pOther, apActor, bspectatorstart);
        else if (pOther->IsActor())
        {
            DetectionState* pstate = GetDetectionState(pOther);
            if (!pstate)
                InsertIntoDetectionList(pOther, DETECTION_LOST, 0, iAICombatMinDetection.uValue.i);
            else
                pstate->iLevel = iAICombatMinDetection.uValue.i;
        }
    }
    if (bspectatorstart && pSpecEvent && !apActor->IsAlarmed() && !apActor->IsInCombat(false)
        && !(this->pCurrentPackage && ((UInt8)(this->pCurrentPackage->PackData.iPackFlags >> 22) & 1)))
        apActor->InitiateSpectator(pSpecEvent);
    return this->plastDetected != 0;
}

// FUNCTION PC1.2.1 0x00640000 XB1.2.1 0x823C0650 PC1.2 0x0063FEC0 PC1.1 0x0062DB40 PC1.0 0x0062DD70 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00633080 XB1.2.1 ? PC1.2 0x00632F40 PC1.1 0x0061A320 PC1.0 0x0061A510 XB1.0 ?.
void HighProcess::FadeOut(Actor* apActor, TESObjectREFR* apRef, bool abTeleport)
{
    if (eFadeState == 6 || eFadeState == 5)
        return;
    eFadeState = (BaseProcess::FADE_STATE)((abTeleport != 0) * 2 + 2);
    if (apRef)
        pTeleportFadeRef = (TESObjectREFR*)apRef;
    if (fFadeAlpha <= 0.0f)
        fFadeAlpha = 1.0f;
    if (!abTeleport)
        return;
    bool bThirdPerson = true;
    if (apActor == pPlayer)
    {
        bThirdPerson = pPlayer->Is3rdPerson();
        if (!bThirdPerson)
            pPlayer->SetFirstPerson(false);
    }
    apActor->ClearMoveMode(0x3F);
    apActor->PickAnimations(1.0f, 1.0f);
    if (!bThirdPerson)
        pPlayer->SetFirstPerson(true);
}

// GLOBAL PC1.2.1 0x00B36988 XB1.2.1 ? PC1.2 0x00B36988 PC1.1 0x00AF5E08 PC1.0 0x00ADCEF0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIEnergyLevelMult;
// GLOBAL PC1.2.1 0x00B36980 XB1.2.1 ? PC1.2 0x00B36980 PC1.1 0x00AF59D8 PC1.0 0x00ADCC78 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIEnergyLevelBase;
// GLOBAL PC1.2.1 0x00B36990 XB1.2.1 ? PC1.2 0x00B36990 PC1.1 0x00AF5E38 PC1.0 0x00ADCFF8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIMaxWanderTime;

// Half of the remaining energy after the fatigue factor.
namespace AiFormulas { float ComputeTimeTillNextWander(SInt32 aiEnergy, float afFatigue); }

// GLOBAL PC1.2.1 0x00B333C4 XB1.2.1 0x82AF112C PC1.2 0x00B333C4 PC1.1 0x00AEAAE4 PC1.0 0x00AD51D4 XB1.0 ?. Name src: OR PDB
extern PlayerCharacter* pPlayer;
// Declarations used by the reflection pass below (from WaterReflectionPass.cpp).
extern SettingT<INISettingCollection> uGridsToLoad;
// GLOBAL PC1.2.1 0x00B09AE5 XB1.2.1 ? PC1.2 0x00B09AE5 PC1.1 0x00ACAC43 PC1.0 0x00AB5643 XB1.0 ?. Name src: inferred
extern bool g_bWaterShadowFlag;
// Name & args src: OR PDB. GLOBAL PC1.2.1 0x00B333A0 XB1.2.1 0x82AF1108 PC1.2 0x00B333A0 PC1.1 0x00AEAAC0 PC1.0 0x00AD51B0 XB1.0 ?
extern TES* tes;
extern WaterShader* g_pkWaterShader;
bool SetLODTreeCulled(bool abEnable);
void SetWaterShadowFlag(bool abFlag, float afUnused);

// Advances the fade of the actor; true while a teleport or disable fade is running.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00633250 XB1.2.1 0x823DFBA8 PC1.2 0x00633110 PC1.1 0x00629B20 PC1.0 0x00629D50 XB1.0 ?.
bool HighProcess::FadeUpdate(Actor* apActor)
{
    if (!eFadeState)
    {
        if (fFadeAlpha >= 1.0f)
            return false;
        fFadeAlpha = 1.0f;
        apActor->UpdateAlpha();
        return false;
    }
    float ffadeDelta = apActor == pPlayer ? appTimer.GetSeconds() / fPlayerTeleportFadeSeconds.uValue.f : appTimer.GetSeconds() / fActorTeleportFadeSeconds.uValue.f;
    if (eFadeState == FADE_IN || eFadeState == FADE_TELEPORT_IN)
    {
        float fAlpha = (float)(ffadeDelta + fFadeAlpha);
        fFadeAlpha = fAlpha;
        if (fAlpha > 1.0f)
        {
            fFadeAlpha = 1.0f;
            eFadeState = BaseProcess::FADE_NORMAL;
        }
    }
    else if (eFadeState == FADE_OUT)
    {
        float fAlpha = fFadeAlpha - ffadeDelta;
        fFadeAlpha = fAlpha;
        if (fAlpha < 0.0f)
        {
            fFadeAlpha = 0.0f;
            pTeleportFadeRef = 0;
            eFadeState = BaseProcess::FADE_NORMAL;
        }
    }
    else if (eFadeState == FADE_TELEPORT_OUT)
    {
        float fAlpha = fFadeAlpha - ffadeDelta;
        fFadeAlpha = fAlpha;
        if (fAlpha < 0.0f)
        {
            fFadeAlpha = 0.0f;
            TESObjectREFR* ptempref = (TESObjectREFR*)pTeleportFadeRef;
            pTeleportFadeRef = 0;
            if (ptempref)
                ptempref->Activate(apActor, 0, 0, 1);
            if (apActor != pPlayer && apActor->GetDesiredProcessLevel())
            {
                eFadeState = BaseProcess::FADE_NORMAL;
                return true;
            }
            FadeIn(apActor, true);
        }
    }
    else if (eFadeState == FADE_OUT_DELETE)
    {
        float fAlpha = fFadeAlpha - ffadeDelta;
        fFadeAlpha = fAlpha;
        if (fAlpha < 0.0f)
        {
            fFadeAlpha = 0.0f;
            apActor->SetDelete(true);
        }
    }
    else if (eFadeState == FADE_OUT_DISABLE)
    {
        float fAlpha = fFadeAlpha - ffadeDelta;
        fFadeAlpha = fAlpha;
        if (fAlpha < 0.0f)
        {
            fFadeAlpha = 0.0f;
            apActor->Disable();
        }
    }
    apActor->UpdateAlpha();
    return DoesFadeProhibitAction();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
TESObjectREFR* FleePackage::GetTeleportDoor()
{
    return pTeleportDoor;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SceneGraph* Main::GetWorldSceneGraph()
{
    return spWorldRoot;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESPackage::GetNoIdlesFlag()
{
    return ((PackData.iPackFlags >> 24) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<TESLevSpell*>* TESSpellList::GetLeveledSpellList()
{
    return &leveledSpellList;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SInt32 TESWaterSystem::NumWadingWater()
{
    return WadingWaterList.GetSize();
}
