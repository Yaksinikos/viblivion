// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESRace.cpp).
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
#include "BSShader/BSRenderedTexture.h"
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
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
#include <malloc.h>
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
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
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
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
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
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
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
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEyes.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHair.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

// GLOBAL PC1.2.1 0x00B3630C XB1.2.1 ? PC1.2 0x00B3630C PC1.1 0x00AF4884 PC1.0 0x00ADBE2C XB1.0 ?. Name src: OR PDB
bool TESRace::bStaticModelsFilled;

// GLOBAL PC1.2.1 0x00B10CA8 XB1.2.1 ? PC1.2 0x00B10CA8 PC1.1 0x00AD1C6C PC1.0 0x00ABC66C XB1.0 ?. Name src: OR PDB
const char* TESRace::ppHeadPartNames[9] = { "FaceGenFace", "FaceGenEars", "FaceGenEars", "FaceGenMouth", "FaceGenTeethLower", "FaceGenTeethUpper", "FaceGenTongue", "FaceGenEyeLeft", "FaceGenEyeRight" };

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifdef VIBLIVION_OBSE
void TESRace::SetVoiceRace(SEX aeSex, TESRace* apRace)   // out of line: OBSE calls it from other units
#else
inline void TESRace::SetVoiceRace(SEX aeSex, TESRace* apRace)
#endif
{
    pVoiceRace[aeSex] = apRace;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESRace::SetTailModel(SEX sex, const char* path)
{
    if ((UInt32)sex <= 1)
        pTailModels[sex].SetModel(path);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESRace::SetRacePartTextureFile(UInt32 auiSex, UInt32 auiPart, const char* path)
{
    if (auiSex <= 5 && auiPart <= 4)
        ppBodyTextureFiles[0][auiSex + auiPart].SetTextureName(path);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESRace::SetHeadPartTexture(UInt32 index, const char* path)
{
    if (index <= 8)
        pHeadTextureFiles[index].SetTextureName(path);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESRace::SetHeadPartModel(UInt32 index, const char* path)
{
    if (index <= 8)
        pHeadModelFiles[index].SetModel(path);
}


// Body part model index of a biped slot, -1 for the slots without one.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline RACE_BODY_PART TESRace::BodyPartToRaceBodyPart(BIPED_OBJECT aePart)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    SInt32 iIndex = aePart - 2;
    if (iIndex < 0 || iIndex >= 5)
        iIndex = -1;
    return (RACE_BODY_PART)iIndex;
#else
    UInt32 uiIndex = aePart - 2;
    if (uiIndex > 4)
        uiIndex = 0xFFFFFFFF;
    return (RACE_BODY_PART)uiIndex;
#endif
}


// ---- settings this TU defines (initializer order) ----
// INIT PC1.2.1 0x009E3ED0 XB1.2.1 0x829E5A10 PC1.2 0x009E3BF0 PC1.1 0x009B1470 PC1.0 0x009A4450 XB1.0 ?.
// DEST PC1.2.1 0x00A1C3B0 XB1.2.1 0x82A198A8 PC1.2 0x00A1C0D0 PC1.1 0x009F2380 PC1.0 0x009E0D00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B10D3C XB1.2.1 ? PC1.2 0x00B10D3C PC1.1 0x00AF489C PC1.0 0x00ADBE44 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESRace::bFaceGenTexturing("bFaceGenTexturing:General", true);

// GLOBAL PC1.2.1 0x00B36308 XB1.2.1 ? PC1.2 0x00B36308 PC1.1 0x00AF4880 PC1.0 0x00ADBE28 XB1.0 ?. Name src: FNV PDB
TESRace* pVampireRace;
// INIT PC1.2.1 0x009E3D00 XB1.2.1 0x829E5690 PC1.2 0x009E3A20 PC1.1 0x009B12B0 PC1.0 0x009A4290 XB1.0 ?.
// DEST PC1.2.1 0x00A1C2D0 XB1.2.1 0x82A197C8 PC1.2 0x00A1BFF0 PC1.1 0x009F22A0 PC1.0 0x009E0C20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36310 XB1.2.1 ? PC1.2 0x00B36310 PC1.1 0x00AF48D0 PC1.0 0x00ADBE78 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESRace::sRaceMaleUpperBodyModel("sRaceMaleUpperBodyModel", "Characters\\_Male\\UpperBody.NIF");
// INIT PC1.2.1 0x009E3D20 XB1.2.1 0x829E56D0 PC1.2 0x009E3A40 PC1.1 0x009B12D0 PC1.0 0x009A42B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C2E0 XB1.2.1 0x82A197D8 PC1.2 0x00A1C000 PC1.1 0x009F22B0 PC1.0 0x009E0C30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36318 XB1.2.1 ? PC1.2 0x00B36318 PC1.1 0x00AF4894 PC1.0 0x00ADBE3C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESRace::sRaceMaleLowerBodyModel("sRaceMaleLowerBodyModel", "Characters\\_Male\\LowerBody.NIF");
// INIT PC1.2.1 0x009E3D40 XB1.2.1 0x829E5710 PC1.2 0x009E3A60 PC1.1 0x009B12F0 PC1.0 0x009A42D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C2F0 XB1.2.1 0x82A197E8 PC1.2 0x00A1C010 PC1.1 0x009F22C0 PC1.0 0x009E0C40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36320 XB1.2.1 ? PC1.2 0x00B36320 PC1.1 0x00AF4A00 PC1.0 0x00ADBFA8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESRace::sRaceMaleHandModel("sRaceMaleHandModel", "Characters\\_Male\\Hand.NIF");
// INIT PC1.2.1 0x009E3D60 XB1.2.1 0x829E5750 PC1.2 0x009E3A80 PC1.1 0x009B1310 PC1.0 0x009A42F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C300 XB1.2.1 0x82A197F8 PC1.2 0x00A1C020 PC1.1 0x009F22D0 PC1.0 0x009E0C50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36328 XB1.2.1 ? PC1.2 0x00B36328 PC1.1 0x00AF48BC PC1.0 0x00ADBE64 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESRace::sRaceMaleFootModel("sRaceMaleFootModel", "Characters\\_Male\\Foot.NIF");
// INIT PC1.2.1 0x009E3D80 XB1.2.1 0x829E5790 PC1.2 0x009E3AA0 PC1.1 0x009B1330 PC1.0 0x009A4310 XB1.0 ?.
// DEST PC1.2.1 0x00A1C310 XB1.2.1 0x82A19808 PC1.2 0x00A1C030 PC1.1 0x009F22E0 PC1.0 0x009E0C60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36330 XB1.2.1 ? PC1.2 0x00B36330 PC1.1 0x00AF4A18 PC1.0 0x00ADBFC0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESRace::sRaceFemaleUpperBodyModel("sRaceFemaleUpperBodyModel", "Characters\\_Male\\FemaleUpperBody.NIF");
// INIT PC1.2.1 0x009E3DA0 XB1.2.1 0x829E57D0 PC1.2 0x009E3AC0 PC1.1 0x009B1350 PC1.0 0x009A4330 XB1.0 ?.
// DEST PC1.2.1 0x00A1C320 XB1.2.1 0x82A19818 PC1.2 0x00A1C040 PC1.1 0x009F22F0 PC1.0 0x009E0C70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36338 XB1.2.1 ? PC1.2 0x00B36338 PC1.1 0x00AF4A9C PC1.0 0x00ADC044 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESRace::sRaceFemaleLowerBodyModel("sRaceFemaleLowerBodyModel", "Characters\\_Male\\FemaleLowerBody.NIF");
// INIT PC1.2.1 0x009E3DC0 XB1.2.1 0x829E5810 PC1.2 0x009E3AE0 PC1.1 0x009B1370 PC1.0 0x009A4350 XB1.0 ?.
// DEST PC1.2.1 0x00A1C330 XB1.2.1 0x82A19828 PC1.2 0x00A1C050 PC1.1 0x009F2300 PC1.0 0x009E0C80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36340 XB1.2.1 ? PC1.2 0x00B36340 PC1.1 0x00AF4A10 PC1.0 0x00ADBFB8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESRace::sRaceFemaleHandModel("sRaceFemaleHandModel", "Characters\\_Male\\FemaleHand.NIF");
// INIT PC1.2.1 0x009E3DE0 XB1.2.1 0x829E5850 PC1.2 0x009E3B00 PC1.1 0x009B1390 PC1.0 0x009A4370 XB1.0 ?.
// DEST PC1.2.1 0x00A1C340 XB1.2.1 0x82A19838 PC1.2 0x00A1C060 PC1.1 0x009F2310 PC1.0 0x009E0C90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36348 XB1.2.1 ? PC1.2 0x00B36348 PC1.1 0x00AF4A64 PC1.0 0x00ADC00C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESRace::sRaceFemaleFootModel("sRaceFemaleFootModel", "Characters\\_Male\\FemaleFoot.NIF");
// INIT PC1.2.1 0x009E3E00 XB1.2.1 0x829E5890 PC1.2 0x009E3B20 PC1.1 0x009B13B0 PC1.0 0x009A4390 XB1.0 ?.
// DEST PC1.2.1 0x00A1C350 XB1.2.1 0x82A19848 PC1.2 0x00A1C070 PC1.1 0x009F2320 PC1.0 0x009E0CA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36350 XB1.2.1 ? PC1.2 0x00B36350 PC1.1 0x00AF4A08 PC1.0 0x00ADBFB0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESRace::sRaceLeftEyeModel("sRaceLeftEyeModel", "Characters\\Imperial\\EyeLeftHuman.NIF");
// INIT PC1.2.1 0x009E3E20 XB1.2.1 0x829E58D0 PC1.2 0x009E3B40 PC1.1 0x009B13D0 PC1.0 0x009A43B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C360 XB1.2.1 0x82A19858 PC1.2 0x00A1C080 PC1.1 0x009F2330 PC1.0 0x009E0CB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36358 XB1.2.1 ? PC1.2 0x00B36358 PC1.1 0x00AF48C8 PC1.0 0x00ADBE70 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESRace::sRaceRightEyeModel("sRaceRightEyeModel", "Characters\\Imperial\\EyeRightHuman.NIF");
// INIT PC1.2.1 0x009E3E40 XB1.2.1 0x829E5910 PC1.2 0x009E3B60 PC1.1 0x009B13F0 PC1.0 0x009A43D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C370 XB1.2.1 0x82A19868 PC1.2 0x00A1C090 PC1.1 0x009F2340 PC1.0 0x009E0CC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36360 XB1.2.1 ? PC1.2 0x00B36360 PC1.1 0x00AF4A90 PC1.0 0x00ADC038 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESRace::sRaceMaleUpperBodyTextureModel("sRaceMaleUpperBodyTextureModel", "Characters\\_Male\\UpperBodyHumanMale.egt");
// INIT PC1.2.1 0x009E3E60 XB1.2.1 0x829E5950 PC1.2 0x009E3B80 PC1.1 0x009B1410 PC1.0 0x009A43F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C380 XB1.2.1 0x82A19878 PC1.2 0x00A1C0A0 PC1.1 0x009F2350 PC1.0 0x009E0CD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36368 XB1.2.1 ? PC1.2 0x00B36368 PC1.1 0x00AF49CC PC1.0 0x00ADBF74 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESRace::sRaceFemaleUpperBodyTextureModel("sRaceFemaleUpperBodyTextureModel", "Characters\\_Male\\UpperBodyHumanFemale.egt");
// INIT PC1.2.1 0x009E3E80 XB1.2.1 0x829E5990 PC1.2 0x009E3BA0 PC1.1 0x009B1430 PC1.0 0x009A4410 XB1.0 ?.
// DEST PC1.2.1 0x00A1C390 XB1.2.1 0x82A19888 PC1.2 0x00A1C0B0 PC1.1 0x009F2360 PC1.0 0x009E0CE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36370 XB1.2.1 ? PC1.2 0x00B36370 PC1.1 0x00AF4A20 PC1.0 0x00ADBFC8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESRace::sRaceBodyTextureModel("sRaceBodyTextureModel", "Characters\\_Male\\Body.egt");
// INIT PC1.2.1 0x009E3EA0 XB1.2.1 0x829E59D0 PC1.2 0x009E3BC0 PC1.1 0x009B1450 PC1.0 0x009A4430 XB1.0 ?.
// DEST PC1.2.1 0x00A1C3A0 XB1.2.1 0x82A19898 PC1.2 0x00A1C0C0 PC1.1 0x009F2370 PC1.0 0x009E0CF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36378 XB1.2.1 ? PC1.2 0x00B36378 PC1.1 0x00AF48A4 PC1.0 0x00ADBE4C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESRace::fRaceGeneticVariation("fRaceGeneticVariation", 0.5f);

// Default model and texture paths of the face parts and body parts.
// GLOBAL PC1.2.1 0x00B10CCC XB1.2.1 ? PC1.2 0x00B10CCC PC1.1 0x00AD1C90 PC1.0 0x00ABC690 XB1.0 ?. Name src: OR PDB
const char* TESRace::ppHeadModelFileDefaults[9] = {
    "Characters\\Imperial\\HeadHuman.nif",
    "Characters\\Imperial\\EarsHuman.nif",
    "Characters\\Imperial\\EarsHuman.nif",
    "Characters\\Imperial\\MouthHuman.nif",
    "Characters\\Imperial\\TeethLowerHuman.nif",
    "Characters\\Imperial\\TeethUpperHuman.nif",
    "Characters\\Imperial\\TongueHuman.nif",
    "Characters\\Imperial\\EyeLeftHuman.nif",
    "Characters\\Imperial\\EyeRightHuman.nif"
};
// GLOBAL PC1.2.1 0x00B10CF0 XB1.2.1 ? PC1.2 0x00B10CF0 PC1.1 0x00AD1CB4 PC1.0 0x00ABC6B4 XB1.0 ?. Name src: OR PDB
const char* TESRace::ppHeadTextureFileDefaults[9] = {
    "Characters\\Imperial\\HeadHuman.dds",
    "Characters\\Imperial\\EarsHuman.dds",
    "Characters\\Imperial\\EarsHuman.dds",
    "Characters\\Imperial\\MouthHuman.dds",
    "Characters\\Imperial\\TeethLowerHuman.dds",
    "Characters\\Imperial\\TeethUpperHuman.dds",
    "Characters\\Imperial\\TongueHuman.dds",
    0, 0
};
// GLOBAL PC1.2.1 0x00B10D14 XB1.2.1 ? PC1.2 0x00B10D14 PC1.1 0x00AD1CD8 PC1.0 0x00ABC6D8 XB1.0 ?. Name src: OR PDB
const char* TESRace::pppBodyTextureFileDefaults[2][5] = {
    { "Characters\\Imperial\\Male\\UpperBodyMale.dds", "Characters\\Imperial\\Male\\LegMale.dds", "Characters\\Imperial\\Male\\HandMale.dds", "Characters\\Imperial\\Male\\HandMale.dds", 0 },
    { "Characters\\Imperial\\Female\\UpperBodyFemale.dds", "Characters\\Imperial\\Female\\LegFemale.dds", "Characters\\Imperial\\Female\\HandFemale.dds", "Characters\\Imperial\\Female\\HandFemale.dds", 0 },
};

// Default face data and its reset. Names unknown.

// FUNCTION PC1.2.1 0x0052D0E0 XB1.2.1 0x8227DF48 PC1.2 0x0052CDF0 PC1.1 0x00521BA0 PC1.0 0x00522000 XB1.0 ?.

// FUNCTION PC1.2.1 0x0052D100 XB1.2.1 0x8227DC10 PC1.2 0x0052CE10 PC1.1 0x00521BC0 PC1.0 0x00522020 XB1.0 ?.
TESRace::TESRace()
{
    SetFormType(RACE_ID);
    InitializeData();
}

// FUNCTION PC1.2.1 0x0052CBE0 XB1.2.1 0x8227DFA8 PC1.2 0x0052C8F0 PC1.1 0x00521A40 PC1.0 0x00521EA0 XB1.0 ?.
TESRace::~TESRace()
{
    ClearData();
}

#ifdef VIBLIVION
// The editor ID of the race, kept so the voice lookup can use the shipped English folder names when FULL is
// localized. The base class has a no-op setter and an empty getter, so a race ignored its DIDE subrecord before.
const char* TESRace::GetFormEditorID()
{
    return cFormEditorID.c_str();
}

bool TESRace::SetFormEditorID(const char* apEditorID)
{
    cFormEditorID.Set(apEditorID, 0);
    return true;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052B5A0 XB1.2.1 0x82280140 PC1.2 0x0052B2B0 PC1.1 - PC1.0 - XB1.0 ?.
void TESRace::ClearHairList()
{
    while (HairList.m_pkNext)
    {
        BSSimpleList<TESHair*>* next = this->HairList.m_pkNext->m_pkNext;
        delete this->HairList.m_pkNext;
        this->HairList.m_pkNext = next;
    }
    this->HairList.m_item = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052B660 XB1.2.1 0x822801A0 PC1.2 0x0052B370 PC1.1 - PC1.0 - XB1.0 ?.
void TESRace::ClearEyeColorList()
{
    while (EyeList.m_pkNext)
    {
        BSSimpleList<TESEyes*>* next = this->EyeList.m_pkNext->m_pkNext;
        delete this->EyeList.m_pkNext;
        this->EyeList.m_pkNext = next;
    }
    this->EyeList.m_item = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052B990 XB1.2.1 0x8227E3E8 PC1.2 0x0052B6A0 PC1.1 0x00520900 PC1.0 0x00520D60 XB1.0 ?.
void TESRace::ClearData()
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    HairList.RemoveAll();
    EyeList.RemoveAll();
#else
    ClearHairList();
    ClearEyeColorList();
#endif
    for (UInt32 i = 0; i < 9; i++)
    {
        pHeadModelFiles[i].ClearDataComponent();
        pHeadTextureFiles[i].ClearDataComponent();
    }
    for (UInt32 sex = 0; sex < 2; sex++)
    {
        for (UInt32 j = 0; j < 5; j++)
            ppBodyTextureFiles[sex][j].ClearDataComponent();
        pTailModels[sex].ClearDataComponent();
    }
#ifdef VIBLIVION
    cFormEditorID.Set("", 0);
#endif
    TESForm::ClearData();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052BA30 XB1.2.1 0x8227F6A8 PC1.2 0x0052B740 PC1.1 0x005201D0 PC1.0 0x00520630 XB1.0 ?.
void TESRace::InitItem()
{
    if (GetInitialized())
        return;
    if (pVoiceRace[0])
    {
        UInt32 itempint = (UInt32)(uintptr_t)pVoiceRace[0];
        AddCompileIndex(itempint, GetFile(-1));
        pVoiceRace[0] = dynamic_cast<TESRace*>(TESForm::GetFormByNumericID(itempint));
        if (!pVoiceRace[0])
            Warning("Could not find male voice race (%08X) for race '%s' (%08X).",
                         itempint, GetFormEditorID(), GetFormID());
    }
    if (pVoiceRace[1])
    {
        UInt32 itempint = (UInt32)(uintptr_t)pVoiceRace[1];
        AddCompileIndex(itempint, GetFile(-1));
        pVoiceRace[1] = dynamic_cast<TESRace*>(TESForm::GetFormByNumericID(itempint));
        if (!pVoiceRace[1])
            Warning("Couldnot find female voice race (%08X) for race '%s' (%08X).",
                         itempint, GetFormEditorID(), GetFormID());
    }
    if (pDefaultHair[0])
    {
        UInt32 itempint = (UInt32)(uintptr_t)this->pDefaultHair[0];
        AddCompileIndex(itempint, GetFile(-1));
        pDefaultHair[0] = dynamic_cast<TESHair*>(TESForm::GetFormByNumericID(itempint));
        if (!pDefaultHair[0])
            Warning("Could not find male default hair (%08X) for race '%s' (%08X).",
                         itempint, GetFormEditorID(), GetFormID());
    }
    if (pDefaultHair[1])
    {
        UInt32 itempint = (UInt32)(uintptr_t)pDefaultHair[1];
        AddCompileIndex(itempint, GetFile(-1));
        pDefaultHair[1] = dynamic_cast<TESHair*>(TESForm::GetFormByNumericID(itempint));
        if (!pDefaultHair[1])
            Warning("Could not find female default hair (%08X) for race '%s' (%08X).",
                         itempint, GetFormEditorID(), GetFormID());
    }
    TESSpellList::InitItem(this);
    TESReactionForm::InitItem(this);
    if (!TESRace::bStaticModelsFilled)
        FillStaticModels();
    SetInitialized(1);
}

// Default male (0-3) and female (5-8) body part models.
// INIT PC1.2.1 0x009E3F30 XB1.2.1 0x829E5A50 PC1.2 0x009E3C50 PC1.1 0x009B1490 PC1.0 0x009A4470 XB1.0 ?.
// DEST PC1.2.1 0x00A1C260 XB1.2.1 0x82A198B8 PC1.2 0x00A1BF80 PC1.1 0x009F2230 PC1.0 0x009E0BB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36380 XB1.2.1 ? PC1.2 0x00B36380 PC1.1 0x00AF48D8 PC1.0 0x00ADBE80 XB1.0 ?. Name src: OR PDB
TESModel TESRace::ppPartModels[2][5];
// INIT PC1.2.1 0x009E3F60 XB1.2.1 0x829E5AD8 PC1.2 0x009E3C80 PC1.1 0x009B14C0 PC1.0 0x009A44A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C280 XB1.2.1 0x82A19950 PC1.2 0x00A1BFA0 PC1.1 0x009F2250 PC1.0 0x009E0BD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36470 XB1.2.1 ? PC1.2 0x00B36470 PC1.1 0x00AF4AA8 PC1.0 0x00ADC050 XB1.0 ?. Name src: OR PDB
TESModel TESRace::LeftEyeModel;
// INIT PC1.2.1 0x009E3F80 XB1.2.1 0x829E5B10 PC1.2 0x009E3CA0 PC1.1 0x009B14E0 PC1.0 0x009A44C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C290 XB1.2.1 0x82A19960 PC1.2 0x00A1BFB0 PC1.1 0x009F2260 PC1.0 0x009E0BE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36488 XB1.2.1 ? PC1.2 0x00B36488 PC1.1 0x00AF4A6C PC1.0 0x00ADC014 XB1.0 ?. Name src: OR PDB
TESModel TESRace::RightEyeModel;
// INIT PC1.2.1 0x009E3FA0 XB1.2.1 0x829E5B48 PC1.2 0x009E3CC0 PC1.1 0x009B1500 PC1.0 0x009A44E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C2A0 XB1.2.1 0x82A19970 PC1.2 0x00A1BFC0 PC1.1 0x009F2270 PC1.0 0x009E0BF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B364A0 XB1.2.1 ? PC1.2 0x00B364A0 PC1.1 0x00AF4A28 PC1.0 0x00ADBFD0 XB1.0 ?. Name src: OR PDB
TESModel TESRace::MaleUpperBodyTextureModel;
// INIT PC1.2.1 0x009E3FC0 XB1.2.1 0x829E5B80 PC1.2 0x009E3CE0 PC1.1 0x009B1520 PC1.0 0x009A4500 XB1.0 ?.
// DEST PC1.2.1 0x00A1C2B0 XB1.2.1 0x82A19980 PC1.2 0x00A1BFD0 PC1.1 0x009F2280 PC1.0 0x009E0C00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B364B8 XB1.2.1 ? PC1.2 0x00B364B8 PC1.1 0x00AF49D4 PC1.0 0x00ADBF7C XB1.0 ?. Name src: OR PDB
TESModel TESRace::FemaleUpperBodyTextureModel;
// INIT PC1.2.1 0x009E3FE0 XB1.2.1 0x829E5BB8 PC1.2 0x009E3D00 PC1.1 0x009B1540 PC1.0 0x009A4520 XB1.0 ?.
// DEST PC1.2.1 0x00A1C2C0 XB1.2.1 0x82A19990 PC1.2 0x00A1BFE0 PC1.1 0x009F2290 PC1.0 0x009E0C10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B364D0 XB1.2.1 ? PC1.2 0x00B364D0 PC1.1 0x00AF4A40 PC1.0 0x00ADBFE8 XB1.0 ?. Name src: OR PDB
TESModel TESRace::BodyTextureModel;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052B6A0 XB1.2.1 0x82281258 PC1.2 0x0052B3B0 PC1.1 0x00520030 PC1.0 0x00520490 XB1.0 ?.
void TESRace::FillStaticModels()
{
    TESRace::ppPartModels[0][0].SetModel(TESRace::sRaceMaleUpperBodyModel.uValue.str);
    TESRace::ppPartModels[0][1].SetModel(TESRace::sRaceMaleLowerBodyModel.uValue.str);
    TESRace::ppPartModels[0][2].SetModel(TESRace::sRaceMaleHandModel.uValue.str);
    TESRace::ppPartModels[0][3].SetModel(TESRace::sRaceMaleFootModel.uValue.str);
    TESRace::ppPartModels[1][0].SetModel(TESRace::sRaceFemaleUpperBodyModel.uValue.str);
    TESRace::ppPartModels[1][1].SetModel(TESRace::sRaceFemaleLowerBodyModel.uValue.str);
    TESRace::ppPartModels[1][2].SetModel(TESRace::sRaceFemaleHandModel.uValue.str);
    TESRace::ppPartModels[1][3].SetModel(TESRace::sRaceFemaleFootModel.uValue.str);
    TESRace::LeftEyeModel.SetModel(TESRace::sRaceLeftEyeModel.uValue.str);
    TESRace::RightEyeModel.SetModel(TESRace::sRaceRightEyeModel.uValue.str);
    TESRace::MaleUpperBodyTextureModel.SetModel(TESRace::sRaceMaleUpperBodyTextureModel.uValue.str);
    TESRace::FemaleUpperBodyTextureModel.SetModel(TESRace::sRaceFemaleUpperBodyTextureModel.uValue.str);
    TESRace::BodyTextureModel.SetModel(TESRace::sRaceBodyTextureModel.uValue.str);
    TESRace::bStaticModelsFilled = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052B840 XB1.2.1 0x8227E1F0 PC1.2 0x0052B550 PC1.1 0x005207B0 PC1.0 0x00520C10 XB1.0 ?.
void TESRace::InitializeData()
{
    memset(Data.eSkillBonus, 0, 0x24);
    for (UInt32 i = 0; i < 7; i++)
        Data.eSkillBonus[i].eSkill = 0xFF;
    Data.fHeight[1] = Data.fWeight[1] = Data.fHeight[0] = Data.fWeight[0] = 1.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 store order: voice races, hair, clamp values, hair colour.
    pVoiceRace[0] = 0;
    pVoiceRace[1] = 0;
    pDefaultHair[0] = 0;
    this->pDefaultHair[1] = 0;
    fClampFaceGeoValue = 0.0f;
    fClampFaceGeoValue2 = 0.0f;
    cDefaultHairColor = 0;
#else
    for (UInt32 i = 0; i < 2; i++)
    {
        pVoiceRace[i] = 0;
        (&fClampFaceGeoValue)[i] = 0.0f;
    }
    pDefaultHair[0] = 0;
    this->pDefaultHair[1] = 0;
    cDefaultHairColor = 0;
#endif
    BSFaceGenManager::CopyFaceGenCoord(BSFaceGenManager::GetFaceGenCoord(), (FaceGenData*)MeanFaceCoord);
    BSFaceGenManager::InitFaceGenCoord((FaceGenData*)MeanFaceCoord);
    sFaceCoordNum = 0;
    for (UInt32 i = 0; i < 9; i++)
    {
        TESModel* model = &pHeadModelFiles[i];
        model->InitializeDataComponent();
        model->SetModel(TESRace::ppHeadModelFileDefaults[i]);
        TESTexture* texture = &pHeadTextureFiles[i];
        texture->InitializeDataComponent();
        texture->SetTextureName(TESRace::ppHeadTextureFileDefaults[i]);
    }
    for (UInt32 sex = 0; sex < 2; sex++)
    {
        for (UInt32 j = 0; j < 5; j++)
        {
            ppBodyTextureFiles[sex][j].InitializeDataComponent();
            this->ppBodyTextureFiles[sex][j].SetTextureName(TESRace::pppBodyTextureFileDefaults[sex][j]);
        }
        TESModel* model = &pTailModels[sex];
        model->InitializeDataComponent();
    }
    TESForm::InitializeData();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052B470 XB1.2.1 ? PC1.2 0x0052B1A0 PC1.1 0x00520000 PC1.0 0x00520460 XB1.0 ?.
TESRace* TESRace::GetVoiceRace(SEX aeSex)
{
    TESRace* prace = pVoiceRace[aeSex];
    if (!prace)
        return this;
    return prace;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0052D800 XB1.2.1 0x8227E4B8 PC1.2 0x0052D510 PC1.1 0x005224E0 PC1.0 0x00522940 XB1.0 ?.
bool TESRace::Load(TESFile* apFile)
{
    SInt32 isex = 0;
    SInt32 ipart = 0;
    bool bfacepart = false;
    UInt32 tempint;
    if (apFile->GetTESForm() != RACE_ID)
        return false;
    LoadForm(apFile);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        UInt32 i = -1;
        SInt32 j = -1;
        switch (chunkid)
        {
        case '0MAN':
            bfacepart = true;
            break;
        case '1MAN':
            bfacepart = false;
            break;
        case 'ATAD':
            LoadData(apFile, Data.eSkillBonus, 0x24);
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'CSED':
            TESDescription::LoadDescriptionData(this, apFile);
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'MANC':
            apFile->GetChunkData(&cDefaultHairColor, 1);
            break;
        case 'MANX':
            {
                GROUP_REACTION* pdata = new GROUP_REACTION;
#ifdef VIBLIVION  // file layout: form ID, reaction
                {
                    UInt32 auiDisk[2] = { 0, 0 };
                    apFile->GetChunkData(auiDisk, 8);
                    pdata->pForm = (TESForm*)(uintptr_t)auiDisk[0];
                    pdata->iReaction = (SInt32)auiDisk[1];
                }
#else
                apFile->GetChunkData(pdata, 8);
#endif
                m_reactionList.Append(pdata);
            }
            break;
        case 'MANV':
            {
                UInt32 ichunksize = apFile->GetChunkSize();
                if (ichunksize == 4)
                {
                    SetVoiceRace(SEX_MALE, 0);
                    SetVoiceRace(SEX_FEMALE, 0);
                }
                else if (ichunksize == 8)
                {
#ifdef VIBLIVION  // two 4-byte form IDs
                    UInt32 auiDisk[2] = { 0, 0 };
                    apFile->GetChunkData(auiDisk, 8);
                    SetVoiceRace(SEX_MALE, (TESRace*)(uintptr_t)auiDisk[0]);
                    SetVoiceRace(SEX_FEMALE, (TESRace*)(uintptr_t)auiDisk[1]);
#else
                    TESRace* apRaces[2];
                    apFile->GetChunkData(apRaces, ichunksize);
                    SetVoiceRace(SEX_MALE, apRaces[0]);
                    SetVoiceRace(SEX_FEMALE, apRaces[1]);
#endif
                }
            }
            break;
        case 'MANP':
            apFile->GetChunkData(fClampFaceGeoValue);
            break;
        case 'MANU':
            apFile->GetChunkData(fClampFaceGeoValue2);
            break;
        case 'MAND':
            {
#ifdef VIBLIVION  // two 4-byte form IDs
                UInt32 auiDisk[2] = { 0, 0 };
                apFile->GetChunkData(auiDisk, 8);
                SetDefaultHair(SEX_MALE, (TESHair*)(uintptr_t)auiDisk[0]);
                SetDefaultHair(SEX_FEMALE, (TESHair*)(uintptr_t)auiDisk[1]);
#else
                TESHair* apRaces[2];
                apFile->GetChunkData(apRaces, 8);
                SetDefaultHair(SEX_MALE, apRaces[0]);
                SetDefaultHair(SEX_FEMALE, apRaces[1]);
#endif
            }
            break;
        case 'MANF':
            isex = 1;
            break;
        case 'MANM':
            isex = 0;
            break;
        case 'MANS':
            if (apFile->GetChunkSize() >= 2)
                apFile->GetChunkData(sFaceCoordNum);
            break;
        case 'MANH':
            {
                UInt32 ichunksize = apFile->GetChunkSize();
                if (ichunksize & 3)
                    break;
                UInt32 count = ichunksize >> 2;
                if (!count)
                    break;
                UInt32* ids = new UInt32[count];
                apFile->GetChunkData(ids, ichunksize);
                UInt32* id = ids;
                for (UInt32 k = 0; k < count; k++, id++)
                {
                    AddCompileIndex(*id, apFile);
                    TESHair* phair = dynamic_cast<TESHair*>(pDataHandler->LookupForm(*id));
                    if (phair)
                        AddHair(phair);
                    else
                        Warning("Could not find hair (%08X) for race '%s' (%08X).", *id, GetFormEditorID(),
                                     iFormID);
                }
                delete[] ids;
            }
            break;
        case 'MANE':
            {
                UInt32 ichunksize = apFile->GetChunkSize();
                if (ichunksize & 3)
                    break;
                UInt32 count = ichunksize >> 2;
                if (!count)
                    break;
                UInt32* ids = new UInt32[count];
                apFile->GetChunkData(ids, ichunksize);
                UInt32* id = ids;
                for (UInt32 k = 0; k < count; k++, id++)
                {
                    AddCompileIndex(*id, apFile);
                    TESEyes* peyes = dynamic_cast<TESEyes*>(pDataHandler->LookupForm(*id));
                    if (peyes)
                        AddEyeColor(peyes);
                    else
                        Warning("Could not find eyes (%08X) for race '%s' (%08X).", *id, GetFormEditorID(),
                                     this->iFormID);
                }
                delete[] ids;
            }
            break;
        case 'OLPS':
            {
                tempint = 0;
                apFile->GetChunkData(tempint);
                TESSpellList::AddSpell((TESForm*)(uintptr_t)tempint);
            }
            break;
        case 'RTTA':
            {
                UInt32* buffer = (UInt32*)_alloca(0x10);
                apFile->GetChunkData(buffer, 0x10);
                MaleAttributes.UpdateComponentValues(buffer);
                FemaleAttributes.UpdateComponentValues(buffer + 2);
            }
            break;
        case 'SGGF':
            if (i == -1)
            {
                i = 0;
                j = 0;
            }
        case 'AGGF':
            if (i == -1)
            {
                i = 0;
                j = 1;
            }
        case 'STGF':
            if (i == -1)
            {
                i = 1;
                j = 0;
            }
            {
                UInt32 ichunksize = apFile->GetChunkSize();
                UInt32 count = ichunksize / 4;
                MeanFaceCoord[i][j].resize(count, 1);
                float* pfloats = (float*)_alloca(ichunksize);
                memset(pfloats, 0, ichunksize);
                apFile->GetChunkData(pfloats, ichunksize);
                for (UInt32 k = 0; k < count; k++)
                    MeanFaceCoord[i][j][k][0] = pfloats[k];
            }
            break;
        case 'XDNI':
            apFile->GetChunkData(ipart);
            if (bfacepart)
            {
                pHeadModelFiles[ipart].InitializeDataComponent();
                pHeadTextureFiles[ipart].InitializeDataComponent();
            }
            break;
        default:
            {
                bool isTexture = TESTexture::IsTextureChunk((CHUNK_ID)chunkid);
                if (bfacepart)
                {
                    if (isTexture)
                        TESTexture::LoadTextureChunk(&this->pHeadTextureFiles[ipart], apFile);
                    else if (TESModel::IsModelChunk((CHUNK_ID)chunkid))
                        TESModel::LoadModelChunk(&this->pHeadModelFiles[ipart], apFile);
                }
                else
                {
                    if (isTexture)
                        TESTexture::LoadTextureChunk(&ppBodyTextureFiles[isex][ipart], apFile);
                    else if (TESModel::IsModelChunk((CHUNK_ID)chunkid))
                        TESModel::LoadModelChunk(&pTailModels[isex], apFile);
                }
            }
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0052B550 XB1.2.1 ? PC1.2 0x0052B260 PC1.1 0x00520410 PC1.0 0x00520870 XB1.0 ?.
void TESRace::AddHair(TESHair* apHair)
{
    if (!apHair)
        return;
    if (!GetRaceHair(apHair->GetFormID()))
        HairList.Append(apHair);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0052B610 XB1.2.1 ? PC1.2 0x0052B320 PC1.1 0x00520490 PC1.0 0x005208F0 XB1.0 ?.
void TESRace::AddEyeColor(TESEyes* apEyes)
{
    if (!apEyes)
        return;
    if (!GetRaceEyeColor(apEyes->GetFormID()))
        EyeList.Append(apEyes);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052BF20 XB1.2.1 0x8227EF48 PC1.2 0x0052BC30 PC1.1 0x005213D0 PC1.0 0x00521830 XB1.0 ?.
void TESRace::Save()
{
    StartForm();
    TESFullName::Save();
    TESDescription::Save();
    TESSpellList::Save();
    TESReactionForm::Save();
    SaveData(Data.eSkillBonus, 0x24);
    if (pVoiceRace[0] || pVoiceRace[1])
    {
        UInt32 ptempint[2];
        if (pVoiceRace[0])
            ptempint[0] = pVoiceRace[0]->GetFormID();
        else
            ptempint[0] = 0;
        if (pVoiceRace[1])
            ptempint[1] = pVoiceRace[1]->GetFormID();
        else
            ptempint[1] = 0;
        AddChunk(VNAM_ID, ptempint, sizeof(ptempint));
    }
    if (pDefaultHair[0] || pDefaultHair[1])
    {
        UInt32 ptempint[2];
        if (pDefaultHair[0])
            ptempint[0] = pDefaultHair[0]->GetFormID();
        else
            ptempint[0] = 0;
        if (pDefaultHair[1])
            ptempint[1] = pDefaultHair[1]->GetFormID();
        else
            ptempint[1] = 0;
        AddChunk(DNAM_ID, ptempint, sizeof(ptempint));
    }
    AddChunk(CNAM_ID, (const char*)&cDefaultHairColor, 1);
    AddChunk(PNAM_ID, fClampFaceGeoValue);
    AddChunk(UNAM_ID, fClampFaceGeoValue2);
    UInt8* pAttributes = (UInt8*)_alloca(0x10);
    MaleAttributes.FillComponentValues(pAttributes);
    FemaleAttributes.FillComponentValues(&pAttributes[8]);
    AddChunk(ATTR_ID, (const char*)pAttributes, 0x10);
    AddChunk(NAM0_ID);
    for (UInt32 i = 0; i < 9; i++)
    {
        AddChunk(INDX_ID, i);
        pHeadModelFiles[i].Save(MODL_ID, MODB_ID, MODT_ID);
        pHeadTextureFiles[i].Save(ICON_ID);
    }
    AddChunk(NAM1_ID);
    for (UInt32 isex = 0; isex < 2; isex++)
    {
        if (isex == 0)
            AddChunk(MNAM_ID);
        else if (isex == 1)
            AddChunk(FNAM_ID);
        pTailModels[isex].Save(MODL_ID, MODB_ID, MODT_ID);
        for (UInt32 ipart = 0; ipart < 5; ipart++)
        {
            AddChunk(INDX_ID, ipart);
            ppBodyTextureFiles[isex][ipart].Save(ICON_ID);
        }
    }
    {
        BSSimpleList<TESHair*>* plist = &HairList;
        UInt32 imemsize = plist->ItemsInList();
        UInt32* pfloats = new UInt32[imemsize];
        for (UInt32 i = 0; plist && plist->GetItem(); plist = plist->m_pkNext)
            pfloats[i++] = plist->m_item->GetFormID();
        AddChunk(HNAM_ID, pfloats, imemsize * sizeof(UInt32));
        delete[] pfloats;
    }
    {
        BSSimpleList<TESEyes*>* plist = &EyeList;
        UInt32 imemsize = plist->ItemsInList();
        UInt32* pfloats = new UInt32[imemsize];
        for (UInt32 i = 0; plist && plist->GetItem(); plist = plist->m_pkNext)
            pfloats[i++] = plist->m_item->GetFormID();
        AddChunk(ENAM_ID, pfloats, imemsize * sizeof(UInt32));
        delete[] pfloats;
    }
    {
        UInt32 imemsize = MeanFaceCoord[0][0].nrows;
        if (imemsize)
        {
            UInt32 isize = imemsize * sizeof(float);
            float* pfloats = (float*)g_formHeap.AllocateMemory(isize, 1);
            memset(pfloats, 0, isize);
            for (UInt32 i = 0; i < imemsize; i++)
                pfloats[i] = MeanFaceCoord[0][0][i][0];
            AddChunk((CHUNK_ID)'SGGF', pfloats, isize);
            g_formHeap.FreeIfNotNull(pfloats);
        }
    }
    {
        UInt32 imemsize = MeanFaceCoord[0][1].nrows;
        if (imemsize)
        {
            UInt32 isize = imemsize * sizeof(float);
            float* pfloats = (float*)g_formHeap.AllocateMemory(isize, 1);
            memset(pfloats, 0, isize);
            for (UInt32 i = 0; i < imemsize; i++)
                pfloats[i] = MeanFaceCoord[0][1][i][0];
            AddChunk((CHUNK_ID)'AGGF', pfloats, isize);
            g_formHeap.FreeIfNotNull(pfloats);
        }
    }
    {
        UInt32 imemsize = MeanFaceCoord[1][0].nrows;
        if (imemsize)
        {
            UInt32 isize = imemsize * sizeof(float);
            float* pfloats = (float*)g_formHeap.AllocateMemory(isize, 1);
            memset(pfloats, 0, isize);
            for (UInt32 i = 0; i < imemsize; i++)
                pfloats[i] = MeanFaceCoord[1][0][i][0];
            AddChunk((CHUNK_ID)'STGF', pfloats, isize);
            g_formHeap.FreeIfNotNull(pfloats);
        }
    }
    AddChunk(SNAM_ID, &sFaceCoordNum, 2);
    CloseForm();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052C460 XB1.2.1 0x8227F8B0 PC1.2 0x0052C170 PC1.1 0x00520CA0 PC1.0 0x00521100 XB1.0 ?.
void TESRace::Copy(TESForm* apCopy)
{
    TESRace* prace = dynamic_cast<TESRace*>(apCopy);
    if (!prace)
        return;
    CopyAllComponents(apCopy);
#ifdef VIBLIVION
    // Set unconditionally: the accessor reports an empty string when the source has no id, and setting an empty
    // string frees the target's buffer, so a target that already carried an id loses it when the source has none.
    // Testing the member only says whether it holds a buffer, which is not the same question.
    SetFormEditorID(prace->GetFormEditorID());
#endif
    pVoiceRace[0] = prace->GetVoiceRace(SEX_MALE);
    pVoiceRace[1] = prace->GetVoiceRace(SEX_FEMALE);
    pDefaultHair[0] = prace->pDefaultHair[0];
    this->pDefaultHair[1] = prace->pDefaultHair[1];
    this->cDefaultHairColor = prace->cDefaultHairColor;
    this->fClampFaceGeoValue = prace->GetClampFaceGeoValue();
    this->fClampFaceGeoValue2 = prace->GetClampFaceGeoValue2();
    this->MaleAttributes.CopyComponent(&prace->MaleAttributes);
    this->FemaleAttributes.CopyComponent(&prace->FemaleAttributes);
    for (UInt32 i = 0; i < 7; i++)
    {
        Data.eSkillBonus[i].eSkill = prace->Data.eSkillBonus[i].eSkill;
        Data.eSkillBonus[i].cBonus = prace->Data.eSkillBonus[i].cBonus;
    }
    Data.fHeight[0] = prace->GetHeight(SEX_MALE);
    Data.fWeight[0] = prace->GetWeight(SEX_MALE);
    Data.fHeight[1] = prace->GetHeight(SEX_FEMALE);
    Data.fWeight[1] = prace->GetWeight(SEX_FEMALE);
    Data.iFlags = prace->Data.iFlags;
    for (UInt32 i = 0; i < 9; i++)
    {
        SetHeadPartModel(i, prace->GetHeadPartModel((RACE_HEAD_PART)i)->GetModel());
        SetHeadPartTexture(i, prace->GetHeadPartTexture((RACE_HEAD_PART)i)->GetTextureName());
    }
    for (UInt32 sex = 0, row = 0; row < 10; sex++, row += 5)
    {
        for (UInt32 j = 0; j < 5; j++)
            SetRacePartTextureFile(row, j, prace->GetRacePartTextureFile(row, j));
        if (prace->GetTailModel((SEX)sex))
            SetTailModel((SEX)sex, prace->GetTailModel((SEX)sex)->GetModel());
        else
            SetTailModel((SEX)sex, 0);
    }
    {
        BSSimpleList<TESHair*>* phairlist = &prace->HairList;
        HairList.RemoveAll();
        for (; phairlist && phairlist->GetItem(); phairlist = phairlist->m_pkNext)
            HairList.AddTail(phairlist->m_item);
    }
    {
        BSSimpleList<TESEyes*>* phairlist = &prace->EyeList;
        EyeList.RemoveAll();
        for (; phairlist && phairlist->GetItem(); phairlist = phairlist->m_pkNext)
            EyeList.AddTail(phairlist->m_item);
    }
    BSFaceGenManager::CopyFaceGenCoord((FaceGenData*)prace->MeanFaceCoord, (FaceGenData*)MeanFaceCoord);
    sFaceCoordNum = prace->sFaceCoordNum;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052C870 XB1.2.1 0x8227FC68 PC1.2 0x0052C580 PC1.1 0x005209A0 PC1.0 0x00520E00 XB1.0 ?.
bool TESRace::Compare(TESForm* apCompare)
{
    TESRace* prace = dynamic_cast<TESRace*>(apCompare);
    if (!prace)
        return true;
    if (CompareAllComponents(prace))
    {
        return true;
    }
    else
    {
        if (memcmp(Data.eSkillBonus, prace->Data.eSkillBonus, 0x24))
            return true;
        {
            TESRace* mine = pVoiceRace[0];
            if (!mine)
                mine = this;
            TESRace* theirs = prace->pVoiceRace[0];
            if (!theirs)
                theirs = prace;
            if (mine != theirs)
                return true;
        }
        {
            TESRace* mine = pVoiceRace[1];
            if (!mine)
                mine = this;
            TESRace* theirs = prace->pVoiceRace[1];
            if (!theirs)
                theirs = prace;
            if (mine != theirs)
                return true;
        }
        if (pDefaultHair[0] != prace->pDefaultHair[0] || pDefaultHair[1] != prace->pDefaultHair[1] || this->cDefaultHairColor != prace->cDefaultHairColor)
            return true;
        if (GetClampFaceGeoValue() != prace->GetClampFaceGeoValue())
            return true;
        if (GetClampFaceGeoValue2() != prace->GetClampFaceGeoValue2())
            return true;
        if (this->MaleAttributes.CompareComponent(&prace->MaleAttributes))
            return true;
        if (this->FemaleAttributes.CompareComponent(&prace->FemaleAttributes))
            return true;
        for (UInt32 i = 0; i < 9; i++)
        {
            if (pHeadModelFiles[i].CompareComponent(prace->GetHeadPartModel((RACE_HEAD_PART)i)))
                return true;
            if (pHeadTextureFiles[i].CompareComponent(prace->GetHeadPartTexture((RACE_HEAD_PART)i)))
                return true;
        }
        for (UInt32 sex = 0; sex < 2; sex++)
        {
            for (UInt32 j = 0; j < 5; j++)
            {
                if (ppBodyTextureFiles[sex][j].CompareComponent(&prace->ppBodyTextureFiles[sex][j]))
                    return true;
            }
            if (pTailModels[sex].CompareComponent(&prace->pTailModels[sex]))
                return true;
        }
        if (this->HairList.CountItems() != prace->HairList.CountItems())
            return true;
        for (BSSimpleList<TESHair*>* potherList = &prace->HairList; potherList; potherList = potherList->m_pkNext)
        {
            if (!potherList->GetItem())
                break;
            if (!GetRaceHair(potherList->m_item->GetFormID()))
                return true;
        }
        if (this->EyeList.CountItems() != prace->EyeList.CountItems())
            return true;
        for (BSSimpleList<TESEyes*>* potherList = &prace->EyeList; potherList; potherList = potherList->m_pkNext)
        {
            if (!potherList->GetItem())
                break;
            if (!GetRaceEyeColor(potherList->m_item->GetFormID()))
                return true;
        }
        if (BSFaceGenManager::CompareFaceGenCoord((FaceGenData*)prace->MeanFaceCoord, (FaceGenData*)MeanFaceCoord))
        {
            sFaceCoordNum = Random();
            return true;
        }
        if (sFaceCoordNum != prace->sFaceCoordNum)
            return true;
        return false;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052BC50 XB1.2.1 0x82280200 PC1.2 0x0052B960 PC1.1 0x005204E0 PC1.0 0x00520940 XB1.0 ?.
TESModel* TESRace::GetHeadPartModel(RACE_HEAD_PART aePart)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (aePart >= 0 && aePart < RACE_HEAD_PART_COUNT)
#else
    if ((UInt32)aePart <= RHP_EYE_RIGHT)
#endif
    {
        if (aePart == RHP_EAR_MALE && !pHeadModelFiles[1].cModel.Length())
            return &this->pHeadModelFiles[2];
        if (aePart == RHP_EAR_FEMALE && !pHeadModelFiles[2].cModel.Length())
            return &pHeadModelFiles[1];
        return &pHeadModelFiles[aePart];
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052BD00 XB1.2.1 0x822802B8 PC1.2 0x0052BA10 PC1.1 0x00520590 PC1.0 0x005209F0 XB1.0 ?.
TESTexture* TESRace::GetHeadPartTexture(RACE_HEAD_PART aePart)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (aePart >= 0 && aePart < RACE_HEAD_PART_COUNT)
#else
    if ((UInt32)aePart <= RHP_EYE_RIGHT)
#endif
    {
        if (aePart == RHP_EAR_MALE && !pHeadTextureFiles[1].GetTextureNameLength())
            return &this->pHeadTextureFiles[2];
        if (aePart == RHP_EAR_FEMALE && !pHeadTextureFiles[2].GetTextureNameLength())
            return &pHeadTextureFiles[1];
        return &pHeadTextureFiles[aePart];
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052BDB0 XB1.2.1 0x82281018 PC1.2 0x0052BAC0 PC1.1 0x00520640 PC1.0 0x00520AA0 XB1.0 ?.
TESModel* TESRace::GetTailModel(SEX aeSex)
{
    if (aeSex != SEX_MALE && aeSex != SEX_FEMALE)
        return 0;
    if (pTailModels[aeSex].cModel.Length())
        return &this->pTailModels[aeSex];
    if (pTailModels[0].cModel.Length())
        return &pTailModels[0];
    if (pTailModels[1].cModel.Length())
        return &pTailModels[1];
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052BE80 XB1.2.1 ? PC1.2 0x0052BB90 PC1.1 0x00520700 PC1.0 0x00520B60 XB1.0 ?.
TESModel* TESRace::GetPartModel(SEX aeSex, BIPED_OBJECT aePart)
{
    if (aePart != BO_TAIL)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        SInt32 epart = BodyPartToRaceBodyPart(aePart);
        if (aeSex < 0 || aeSex >= 2 || epart < 0 || epart >= 5)
            return 0;
#else
        UInt32 epart = BodyPartToRaceBodyPart(aePart);
        if ((UInt32)aeSex > 1 || epart > 4)
            return 0;
#endif
        if (TESRace::ppPartModels[aeSex][epart].GetModelLength())
            return &TESRace::ppPartModels[aeSex][epart];
        // Fall back to the other sex's model. The two case tails are identical and get cross-jumped into one.
        switch (aeSex)
        {
        case SEX_FEMALE:
            if (TESRace::ppPartModels[0][epart].GetModelLength())
                return &TESRace::ppPartModels[0][epart];
            break;
        case SEX_MALE:
            if (TESRace::ppPartModels[1][epart].GetModelLength())
                return &TESRace::ppPartModels[1][epart];
            break;
        }
        return 0;
    }
    return GetTailModel(aeSex);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052B4C0 XB1.2.1 ? PC1.2 0x0052B1D0 PC1.1 0x0051FFA0 PC1.0 0x00520400 XB1.0 ?.
float TESRace::GetClampFaceGeoValue()
{
    float result;
    if (fClampFaceGeoValue > 0.0f)
        result = this->fClampFaceGeoValue;
    else
        result = 5.0f;
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052B4F0 XB1.2.1 ? PC1.2 0x0052B200 PC1.1 0x0051FFD0 PC1.0 0x00520430 XB1.0 ?.
float TESRace::GetClampFaceGeoValue2()
{
    float result;
    if (fClampFaceGeoValue2 > 0.0f)
        result = this->fClampFaceGeoValue2;
    else
        result = 3.0f;
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052B520 XB1.2.1 ? PC1.2 0x0052B230 PC1.1 0x005203E0 PC1.0 0x00520840 XB1.0 ?.
TESHair* TESRace::GetRaceHair(UInt32 aiFormID)
{
    for (BSSimpleList<TESHair*>* node = &HairList; node; node = node->m_pkNext)
    {
        if (!node->m_item)
            return 0;
        if (node->m_item->GetFormID() == aiFormID)
            return static_cast<TESHair*>(node->m_item);
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052B5E0 XB1.2.1 ? PC1.2 0x0052B2F0 PC1.1 0x00520460 PC1.0 0x005208C0 XB1.0 ?.
TESEyes* TESRace::GetRaceEyeColor(UInt32 aiFormID)
{
    for (BSSimpleList<TESEyes*>* node = &EyeList; node; node = node->m_pkNext)
    {
        if (!node->m_item)
            return 0;
        if (node->m_item->GetFormID() == aiFormID)
            return static_cast<TESEyes*>(node->m_item);
    }
    return 0;
}

// Face part names. Names unknown.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052B490 XB1.2.1 ? PC1.2 0x0052B1C0 PC1.1 0x00520020 PC1.0 0x00520480 XB1.0 ?.
TESHair* TESRace::GetDefaultHair(SEX aeSex)
{
    return pDefaultHair[aeSex];
}

// Loads the race skin texture of a body part for an NPC and, with FaceGen texturing on, the NPC's FaceGen
// tinted copy of it (cached in the texture palette under the NPC's form id).
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0052D2C0 XB1.2.1 0x82280860 PC1.2 0x0052CFD0 PC1.1 0x00521F50 PC1.0 0x005223B0 XB1.0 ?.
bool TESRace::GetBodyTexture(NiPointer<NiTexture>& aspOutBaseTexture, NiPointer<NiTexture>& aspOutModTexture, TESNPC* apNPC,
                           BIPED_OBJECT aePart)
{
    SInt32 iPart;
    if (aePart == 0xF)
        iPart = 4;
    else if (aePart - 2 >= 0 && aePart - 2 < 5)
        iPart = aePart - 2;
    else
        iPart = -1;
    NiPointer<NiRefObject> spUnused0;
    NiPointer<NiRefObject> spUnused1;
    NiPointer<NiRefObject> spUnused2;
    FaceGenData kCoords;
    BSStringT<char> kPath;
    BSStringT<char> kEGT;
    aspOutBaseTexture = 0;
    aspOutModTexture = BSFaceGenManager::GetDefaultBaseModulationTexture();
    if (iPart >= 0 && iPart <= 4)
    {
        SInt32 iSex = 0;
        if (apNPC)
            iSex = apNPC->GetSex();
        if (!ppBodyTextureFiles[iSex][iPart].GetTextureNameLength())
            return false;
        kPath.SPrintF("Textures\\%s", this->ppBodyTextureFiles[iSex][iPart].GetTextureName());
        const char* pPath = kPath.m_data;
        aspOutBaseTexture = (NiTexture*)(NiSourceTexture*)tes->CreateTextureImage(pPath, false, false);
        if (!aspOutBaseTexture)
            return false;
        if (TESRace::bFaceGenTexturing.uValue.b)
        {
            char acName[256];
            TESModel* pModel;
            const char* pFormat;
            if (aePart != 2)
            {
                pFormat = "%08XModBody";
                pModel = TESRace::GetBodyTextureModel();
            }
            else if (iSex == 1)
            {
                pFormat = "%08XModUpperBodyFemale";
                pModel = TESRace::GetFemaleUpperBodyTextureModel();
            }
            else
            {
                pFormat = "%08XModUpperBodyMale";
                pModel = TESRace::GetMaleUpperBodyTextureModel();
            }
            sprintf(acName, pFormat, apNPC->GetFormID());
            if (!pModel)
                return false;
            aspOutModTexture = spTexturePalette->GetTexture(acName, 0);
            if (!aspOutModTexture)
            {
                kPath.SPrintF("Meshes\\%s", pModel->GetModel());
                BSFaceGenModel* pHead = BSFaceGenManager::GetFaceGenModel(0, 0, 0,
                    BSFaceGenManager::GetAsEGTFile(kEGT, kPath.m_data), true, false);
                if (!pHead)
                    return false;
                apNPC->GetFaceCoord(kCoords);
                UInt32 uiArg = 0;
                if (Interface::GetMenuModeType() == Interface::eRaceSexMenu)
                    uiArg = aePart != 2 ? 5 : 10;
                pHead->ApplyCoordinateTexturingToMesh((FaceGenData*)&kCoords, aspOutModTexture, uiArg);
                if (!aspOutModTexture)
                    return false;
                spTexturePalette->SetTexture(acName, aspOutModTexture);
            }
        }
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052DED0 XB1.2.1 0x82280370 PC1.2 0x0052DBE0 PC1.1 0x00521D70 PC1.0 0x005221D0 XB1.0 ?.
bool TESRace::CreateHead(BSFaceGenNiNode*& apOutNodeBiped, BSFaceGenNiNode*& apOutNodeSkinned,
    TESNPC* apNPC, bool abPrepareObjects, bool abForceNoSkinning)
{
    apOutNodeBiped = 0;
    apOutNodeSkinned = 0;
    BSFaceGenAnimationData* panimData = new BSFaceGenAnimationData;
    apOutNodeBiped = new BSFaceGenNiNode;
    apOutNodeBiped->SetName("BSFaceGenNiNodeBiped");
    apOutNodeBiped->SetAnimationData(panimData);
    apOutNodeBiped->SetAnimationUpdate(1);
    apOutNodeBiped->SetApplyRotToParent(1);
    apOutNodeSkinned = new BSFaceGenNiNode;
    apOutNodeSkinned->SetName("BSFaceGenNiNodeSkinned");
    apOutNodeSkinned->SetAnimationData(panimData);
    apOutNodeSkinned->SetAnimationUpdate(0);
    apOutNodeSkinned->SetApplyRotToParent(0);
    FaceGenNpcData npcData;
    GetFaceGenData(apNPC, npcData);
    BSFaceGenManager::CreateFaceGenHead(apOutNodeBiped, apOutNodeSkinned, npcData, abForceNoSkinning);
    if (abPrepareObjects)
    {
        BSFaceGenManager::PrepareHeadForShaders(apOutNodeBiped, npcData);
        BSFaceGenManager::PrepareHeadForShaders(apOutNodeSkinned, npcData);
    }
    if (apNPC && apNPC->GetFormID() == 7)
    {
        BSFaceGenNiNode* pBiped = apOutNodeBiped;
        pBiped->SetIAmPlayerCharacter(true);
        BSFaceGenNiNode* pSkinned = apOutNodeSkinned;
        pSkinned->SetIAmPlayerCharacter(true);
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052CD50 XB1.2.1 0x82280550 PC1.2 0x0052CA60 PC1.1 0x00521040 PC1.0 0x005214A0 XB1.0 ?.
void TESRace::GetFaceGenData(TESNPC* apNPC, FaceGenNpcData& arNpcData)
{
    if (apNPC)
    {
        apNPC->GetFaceCoord(arNpcData.FaceCoord);
        arNpcData.pHair = apNPC->GetHair();
        float length = apNPC->GetHairLength();
        arNpcData.fHairLength = length;
        UInt32 ipart = apNPC->GetHairColor();
        arNpcData.iHairColor = ipart;
        TESEyes* peyeItem = apNPC->GetEyeColor();
        arNpcData.pEyes = peyeItem;
        arNpcData.eSex = apNPC->GetSex();
    }
    else
    {
        FaceGenData* data = &MeanFaceCoord;
        if (!data)
            data = BSFaceGenManager::GetFaceGenCoord();
        BSFaceGenManager::CopyFaceGenCoord(data, &arNpcData.FaceCoord);
    }
    for (UInt32 i = 0; i < 9; i++)
    {
        arNpcData.pModel.Add(GetHeadPartModel((RACE_HEAD_PART)i));
        arNpcData.pTexture.Add(GetHeadPartTexture((RACE_HEAD_PART)i));
        arNpcData.pHeadPartNodeName.Add(TESRace::GetHeadPartNodeName((RACE_HEAD_PART)i));
        if (apNPC && TESRace::bFaceGenTexturing.uValue.b)
            arNpcData.spTexBaseMod.Add(apNPC->GetHeadPartModTexture((RACE_HEAD_PART)i));
    }
    arNpcData.bFaceGenTexturing = TESRace::bFaceGenTexturing.uValue.b;
    arNpcData.eLod = BSFaceGenManager::GetForcedLod();
    arNpcData.pLeftEye = &pHeadModelFiles[7];
    arNpcData.pRightEye = &this->pHeadModelFiles[8];
    if (!arNpcData.pHair)
    {
        BSSimpleList<TESHair*>* phairsList = &HairList;
        if (phairsList && (!phairsList->IsEmpty()))
            arNpcData.pHair = (TESHair*)phairsList->m_item;
    }
    if (!arNpcData.pEyes)
    {
        BSSimpleList<TESEyes*>* phairsList = &EyeList;
        if (phairsList && (!phairsList->IsEmpty()))
        {
            arNpcData.pEyes = (TESEyes*)phairsList->m_item;
        }
        else
        {
            for (BSSimpleList<TESEyes*>* peyesList = pDataHandler->GetEyesList(); peyesList; peyesList = peyesList->m_pkNext)
            {
                TESEyes* peyeItem = (TESEyes*)peyesList->m_item;
                if (peyeItem && !_stricmp(peyeItem->GetTextureName(), "Characters\\Eyes\\EyeDefault.dds"))
                {
                    arNpcData.pEyes = peyeItem;
                    break;
                }
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D6B90 XB1.2.1 ? PC1.2 0x004D6BA0 PC1.1 0x004CD2D0 PC1.0 0x004CD490 XB1.0 ?.
float TESRace::GetHeight(SEX aeSex) const
{
    float result;
    if (aeSex >= SEX_MALE && aeSex < SEX_COUNT)
        result = Data.fHeight[aeSex];
    else
        result = 0.0f;
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D6BC0 XB1.2.1 ? PC1.2 0x004D6BD0 PC1.1 0x004CD2F0 PC1.0 0x004CD4B0 XB1.0 ?.
float TESRace::GetWeight(SEX aeSex) const
{
    float result;
    if (aeSex >= SEX_MALE && aeSex < SEX_COUNT)
        result = Data.fWeight[aeSex];
    else
        result = 0.0f;
    return result;
}

// FUNCTION PC1.2.1 0x00552ED0 XB1.2.1 0x822A5A48 PC1.2 0x00553340 PC1.1 0x00546AE0 PC1.0 0x005470F0 XB1.0 ?.
FanFgFileDataS::FanFgFileDataS()
{
}

// FUNCTION PC1.2.1 0x00552F40 XB1.2.1 0x822A5B30 PC1.2 0x005533B0 PC1.1 0x00546B40 PC1.0 0x00547150 XB1.0 ?.
FanFgFileDataS::~FanFgFileDataS()
{
}

template void BSSimpleList<void*>::RemoveAll();
template bool BSSimpleList<void*>::IsEmpty() const;
template UInt32 BSSimpleList<void*>::CountItems() const;

// Name src: inferred.
// FUNCTION PC1.2.1 0x0052B4A0 XB1.2.1 0x82283EC0 PC1.2 0x005A8C90 PC1.1 0x004AE750 PC1.0 0x004AE8E0 XB1.0 ?.
template <class T>
UInt32 BSSimpleList<T>::CountItems() const
{
    UInt32 count = 0;
    for (const BSSimpleList<T>* node = this; node; node = node->m_pkNext)
    {
        if (node->GetItem())
            count++;
    }
    return count;
}
template UInt32 BSSimpleList<void*>::CountItems() const;
#ifdef XENON
// The Xbox link keeps one copy per element type, so callers need each instance.
class Crime; class DialogueItem; class ExtraDataList; class MobileObject; class NiPoint3; class SpellItem; class TESForm;
class TESLevSpell; class TESObjectREFR; class TESRegionData; struct CombatTarget; struct FACTION_RANK;
template UInt32 BSSimpleList<Crime*>::CountItems() const;
template UInt32 BSSimpleList<DialogueItem*>::CountItems() const;
template UInt32 BSSimpleList<ExtraDataList*>::CountItems() const;
template UInt32 BSSimpleList<MobileObject*>::CountItems() const;
template UInt32 BSSimpleList<NiPoint3*>::CountItems() const;
template UInt32 BSSimpleList<SpellItem*>::CountItems() const;
template UInt32 BSSimpleList<TESForm*>::CountItems() const;
template UInt32 BSSimpleList<TESLevSpell*>::CountItems() const;
template UInt32 BSSimpleList<TESObjectREFR*>::CountItems() const;
template UInt32 BSSimpleList<TESRegionData*>::CountItems() const;
template UInt32 BSSimpleList<CombatTarget*>::CountItems() const;
template UInt32 BSSimpleList<FACTION_RANK*>::CountItems() const;
#include "Oblivion/Interface/Menus/HUDSubtitleMenu.h"
#include "TESShared/DiskLayout.h"
template UInt32 BSSimpleList<HUDSubtitleMenu::NoticeData*>::CountItems() const;
#endif

// GLOBAL PC1.2.1 0x00B39338 XB1.2.1 ? PC1.2 0x00B39338 PC1.1 0x00AF87D4 PC1.0 0x00ADEA88 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHairColor0;
// GLOBAL PC1.2.1 0x00B39340 XB1.2.1 ? PC1.2 0x00B39340 PC1.1 0x00AF855C PC1.0 0x00ADF600 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHairColor1;
// GLOBAL PC1.2.1 0x00B39348 XB1.2.1 ? PC1.2 0x00B39348 PC1.1 0x00AF87EC PC1.0 0x00ADF860 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHairColor2;
// GLOBAL PC1.2.1 0x00B39350 XB1.2.1 ? PC1.2 0x00B39350 PC1.1 0x00AF7740 PC1.0 0x00ADEA20 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHairColor3;
// GLOBAL PC1.2.1 0x00B39358 XB1.2.1 ? PC1.2 0x00B39358 PC1.1 0x00AF7AE4 PC1.0 0x00ADF3B8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHairColor4;
// GLOBAL PC1.2.1 0x00B39360 XB1.2.1 ? PC1.2 0x00B39360 PC1.1 0x00AF7C40 PC1.0 0x00ADF3D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHairColor5;
// GLOBAL PC1.2.1 0x00B39368 XB1.2.1 ? PC1.2 0x00B39368 PC1.1 0x00AF7E3C PC1.0 0x00ADF0C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHairColor6;
// GLOBAL PC1.2.1 0x00B39370 XB1.2.1 ? PC1.2 0x00B39370 PC1.1 0x00AF7CFC PC1.0 0x00ADEFE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHairColor7;
// GLOBAL PC1.2.1 0x00B39378 XB1.2.1 ? PC1.2 0x00B39378 PC1.1 0x00AF7EA0 PC1.0 0x00ADF090 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHairColor8;
// GLOBAL PC1.2.1 0x00B39380 XB1.2.1 ? PC1.2 0x00B39380 PC1.1 0x00AF881C PC1.0 0x00ADF890 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHairColor9;
// GLOBAL PC1.2.1 0x00B39388 XB1.2.1 ? PC1.2 0x00B39388 PC1.1 0x00AF7BF8 PC1.0 0x00ADEC48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHairColor10;
// GLOBAL PC1.2.1 0x00B39390 XB1.2.1 ? PC1.2 0x00B39390 PC1.1 0x00AF7AF4 PC1.0 0x00ADEBF8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHairColor11;
// GLOBAL PC1.2.1 0x00B39398 XB1.2.1 ? PC1.2 0x00B39398 PC1.1 0x00AF77A8 PC1.0 0x00ADEE18 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHairColor12;
// GLOBAL PC1.2.1 0x00B393A0 XB1.2.1 ? PC1.2 0x00B393A0 PC1.1 0x00AF7A24 PC1.0 0x00ADEB38 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHairColor13;
// GLOBAL PC1.2.1 0x00B393A8 XB1.2.1 ? PC1.2 0x00B393A8 PC1.1 0x00AF7E54 PC1.0 0x00ADECD0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHairColor14;
// GLOBAL PC1.2.1 0x00B393B0 XB1.2.1 ? PC1.2 0x00B393B0 PC1.1 0x00AF79DC PC1.0 0x00ADEF90 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHairColor15;

// Display name of one of the 16 hair colors.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052B780 XB1.2.1 ? PC1.2 0x0052B490 PC1.1 0x00520110 PC1.0 0x00520570 XB1.0 ?.
const char* TESRace::GetHairColorName(char aiIndex)
{
    switch (aiIndex) {
    case 0: return sHairColor0.uValue.str;
    case 1: return sHairColor1.uValue.str;
    case 2: return sHairColor2.uValue.str;
    case 3: return sHairColor3.uValue.str;
    case 4: return sHairColor4.uValue.str;
    case 5: return sHairColor5.uValue.str;
    case 6: return sHairColor6.uValue.str;
    case 7: return sHairColor7.uValue.str;
    case 8: return sHairColor8.uValue.str;
    case 9: return sHairColor9.uValue.str;
    case 10: return sHairColor10.uValue.str;
    case 11: return sHairColor11.uValue.str;
    case 12: return sHairColor12.uValue.str;
    case 13: return sHairColor13.uValue.str;
    case 14: return sHairColor14.uValue.str;
    case 15: return sHairColor15.uValue.str;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BS_FACEGEN_LOD BSFaceGenManager::GetForcedLod()
{
    return iForcedLod;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
TESModel* TESRace::GetBodyTextureModel()
{
    return bStaticModelsFilled ? &BodyTextureModel : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
TESModel* TESRace::GetFemaleUpperBodyTextureModel()
{
    return bStaticModelsFilled ? &FemaleUpperBodyTextureModel : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
TESModel* TESRace::GetMaleUpperBodyTextureModel()
{
    return bStaticModelsFilled ? &MaleUpperBodyTextureModel : 0;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00546AD0 PC1.0 0x005470E0 XB1.0 ?.
