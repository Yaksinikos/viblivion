// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FaceGen/BSFaceGenModel.cpp).
#include "BSHavok/bhkBlendController.h"
#ifdef VIBLIVION
#include "FpsUnlock.h"
#include "Port/Platform.h"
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
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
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
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/FaceGen/binaryFile.hpp"
#include "SDK/FaceGen/fffModes.hpp"
#include <stdexcept>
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
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenImage.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenMorphData.h"
#include "SDK/FaceGen/FanControls.hpp"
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
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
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
#include "TESShared/IOTaskObjectFromPath.h"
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
#ifdef VIBLIVION
#include "RenderThread.h"
#endif

bool fffReadTriFile(const std::string& arPath, FffTriFileDataS* apMesh);

// CLASS BSFaceGenModel::EGMData. Name src: OR PDB
struct BSFaceGenModel::EGMData
{
    // FUNCTION PC1.2.1 0x00558770 XB1.2.1 0x822ABCB8 PC1.2 0x00558CA0 PC1.1 0x0054C830 PC1.0 0x0054CDF0 XB1.0 ?.
    EGMData(const char* apPath);
    // FUNCTION PC1.2.1 0x005599B0 XB1.2.1 ? PC1.2 0x00559EE0 PC1.1 0x0054C8F0 PC1.0 0x0054CEB0 XB1.0 ?.
    ~EGMData();

    UInt32 lEGMBasisKey;  // Name src: OR PDB
    std::vector<FffModeGS, FaceGenAlloc<FffModeGS> > EGMBasis[2];  // Name src: OR PDB
};

// CLASS BSFaceGenModel::BSFaceGenModelMeshData. Name src: OR PDB
struct BSFaceGenModel::BSFaceGenModelMeshData
{
    BSFaceGenModelMeshData();
    // FUNCTION PC1.2.1 0x00559CE0 XB1.2.1 0x822ABDC0 PC1.2 0x0055A210 PC1.1 0x0054DBD0 PC1.0 0x0054E190 XB1.0 ?.
    ~BSFaceGenModelMeshData()
    {
        spModel = 0;
        spModelRoot = 0;
        spMorph = 0;
        spModelExtraData = 0;
        if (pAdditionalVertices)
            delete[] pAdditionalVertices;
        delete pEGMData;
    }

    BSStringT<char> EGMFilename;                          // 00. Name src: OR PDB
    EGMData* pEGMData;                              // 08, owned. Name src: OR PDB
    NiPointer<NiNode> spModelRoot;                  // 0C. Name src: OR PDB
    NiPointer<NiTriBasedGeom> spModel;              // 10. Name src: OR PDB
    NiPoint3* pAdditionalVertices;                  // 14, owned array. Name src: OR PDB
    UInt32 iAdditionalVerticesCount;                // 18. Name src: OR PDB
    NiPointer<BSFaceGenMorphData> spMorph;          // 1C. Name src: OR PDB
    NiPointer<BSFaceGenModelExtraData> spModelExtraData; // 20. Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00523D60 XB1.2.1 ? PC1.2 0x00523D40 PC1.1 0x005175B0 PC1.0 0x00517B60 XB1.0 ?.
NiSkinInstance* BSFaceGenModel::GetSkinInstance() const
{
    if (pMeshData && pMeshData->spModel)
        return ((NiGeometry*)(NiTriBasedGeom*)pMeshData->spModel)->GetSkinInstance();
    return 0;
}

// FUNCTION PC1.2.1 0x00556900 XB1.2.1 0x822AC820 PC1.2 0x00556D90 PC1.1 0x0054B650 PC1.0 0x0054BC20 XB1.0 ?.
BSFaceGenModel::BSFaceGenModelMeshData::BSFaceGenModelMeshData()
{
    pEGMData = 0;
    spModel = 0;
    spModelRoot = 0;
    spMorph = 0;
    spModelExtraData = 0;
    pAdditionalVertices = 0;
    iAdditionalVerticesCount = 0;
}

// CLASS BSFaceGenModel::EGTData. Name src: OR PDB
struct BSFaceGenModel::EGTData
{
    // FUNCTION PC1.2.1 0x00557BB0 XB1.2.1 0x82159110 PC1.2 0x005580E0 PC1.1 0x0054C920 PC1.0 0x0054CEE0 XB1.0 ?.
    EGTData(const char* apPath);
    // Allocates the data and loads it from a file.
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x00557C80 XB1.2.1 0x822ABD30 PC1.2 0x005581B0 PC1.1 0x0054CA40 PC1.0 0x0054D000 XB1.0 ?.
    static EGTData* Create(const char* apPath);
    // FUNCTION PC1.2.1 0x00559A70 XB1.2.1 ? PC1.2 0x00559FA0 PC1.1 0x0054C9E0 PC1.0 0x0054CFA0 XB1.0 ?.
    ~EGTData();

    UInt32 lEGTBasisKey;  // Name src: OR PDB
    std::vector<FffModeTexS> EGTBasis[2];  // Name src: OR PDB
};

// CLASS BSFaceGenModel::BSFaceGenModelTextureData. Name src: OR PDB
struct BSFaceGenModel::BSFaceGenModelTextureData
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSFaceGenModelTextureData() { pEGTData = 0; }
    ~BSFaceGenModelTextureData();

    BSStringT<char> EGTFilename;      // 00. Name src: OR PDB
    EGTData* pEGTData;          // 08, owned. Name src: OR PDB
};

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSFaceGenModel::EGMData::~EGMData()
{
    EGMBasis[0].clear();
    EGMBasis[1].clear();
}

bool fffReadEgmFile(const std::string& fname, UInt32& basisKey, std::vector<FffModeGS, FaceGenAlloc<FffModeGS> >& symm, std::vector<FffModeGS, FaceGenAlloc<FffModeGS> >& asym);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSFaceGenModel::EGMData::EGMData(const char* apEGMFilename)
{
    fffReadEgmFile(std::string(apEGMFilename), lEGMBasisKey, EGMBasis[0], EGMBasis[1]);
}

bool fffReadEgtFile(const std::string& fname, UInt32& basisKey, std::vector<FffModeTexS>& symm, std::vector<FffModeTexS>& asym);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSFaceGenModel::EGTData::EGTData(const char* apPath)
{
    fffReadEgtFile(std::string(apPath), lEGTBasisKey, EGTBasis[0], EGTBasis[1]);
}

// Vector code the EGM and EGT loaders instantiate.
// Name src: EXE.
// FUNCTION PC1.2.1 0x006EF4B0 XB1.2.1 0x826A1B28 PC1.2 0x0092DF60 PC1.1 0x00958A00 PC1.0 0x009587D0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006EF920 XB1.2.1 0x82599518 PC1.2 0x0094D5D0 PC1.1 0x00958E30 PC1.0 0x00958C00 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F0400 XB1.2.1 0x82597E78 PC1.2 0x0094E0B0 PC1.1 0x00957E30 PC1.0 0x00957BF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F08E0 XB1.2.1 0x825983C0 PC1.2 0x0094E590 PC1.1 0x009582E0 PC1.0 0x009580A0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006EF660 XB1.2.1 0x82599210 PC1.2 0x0094D310 PC1.1 0x00958B60 PC1.0 0x00958930 XB1.0 ?.
// FUNCTION PC1.2.1 0x006EF620 XB1.2.1 0x825991B0 PC1.2 0x0094D2D0 PC1.1 0x00958B30 PC1.0 0x00958900 XB1.0 ?.
// FUNCTION PC1.2.1 0x006EF590 XB1.2.1 ? PC1.2 0x0094D240 PC1.1 0x00958AA0 PC1.0 0x00958870 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F0160 XB1.2.1 0x82597AB0 PC1.2 0x0094DE10 PC1.1 0x00957B90 PC1.0 0x00957950 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F05C0 XB1.2.1 0x82598070 PC1.2 0x0094E270 PC1.1 0x00957FE0 PC1.0 0x00957DA0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F0580 XB1.2.1 0x82598018 PC1.2 0x0094E230 PC1.1 0x00957FB0 PC1.0 0x00957D70 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F04D0 XB1.2.1 0x82597FC0 PC1.2 0x0094E180 PC1.1 0x00957F00 PC1.0 0x00957CC0 XB1.0 ?.

#ifndef VIBLIVION
template std::vector<UInt8>::vector(size_type);
#endif
// FUNCTION PC1.2.1 0x006F3010 XB1.2.1 ? PC1.2 0x00950C60 PC1.1 0x0095AE50 PC1.0 0x0095ACC0 XB1.0 ?.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006F2CD0 XB1.2.1 0x8259C6C0 PC1.2 0x00950920 PC1.1 0x0095AB80 PC1.0 0x0095A9F0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSFaceGenModel::EGTData* BSFaceGenModel::EGTData::Create(const char* apEGTFilename)
{
    return new EGTData(apEGTFilename);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSFaceGenModel::EGTData::~EGTData()
{
    EGTBasis[0].clear();
    EGTBasis[1].clear();
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0054B1D0 PC1.0 0x0054B7A0 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0054B140 PC1.0 0x0054B710 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0054B1B0 PC1.0 0x0054B780 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0054DAC0 PC1.0 0x0054E080 XB1.0 ?.
// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0054DAE0 PC1.0 0x0054E0A0 XB1.0 ?.
template class IOTaskObjectFromPath<BSFaceGenModel::EGTData>;
#endif

// Takes a flag word as a lock when it is free; releases it when destroyed. Name src: OR PDB
class BSFaceGenModel::Protector
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Protector(UInt32* apLock) : pLock(apLock)
    {
        bLocked = InterlockedCompareExchange((volatile LONG*)apLock, 1, 0) == 0;
    }
    ~Protector();

private:
    UInt32* pLock;          // 00. Name src: OR PDB
    bool bLocked;           // 04. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    operator bool() const { return bLocked; }
};

// FUNCTION PC1.2.1 0x005564A0 XB1.2.1 ? PC1.2 0x00556960 PC1.1 0x0054B0C0 PC1.0 0x0054B6D0 XB1.0 ?.
BSFaceGenModel::BSFaceGenModel()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    uiMeshProtect = 0;
    uiTextureProtect = 0;
#endif
    pMeshData = 0;
    pTextureData = 0;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    iRaceID = 0;
#endif
}

// FUNCTION PC1.2.1 0x00559F50 XB1.2.1 0x822ABF68 PC1.2 0x0055A480 PC1.1 0x0054E440 PC1.0 0x0054EA00 XB1.0 ?.
BSFaceGenModel::~BSFaceGenModel()
{
    delete pMeshData;
    delete pTextureData;
}

// FUNCTION PC1.2.1 0x005563B0 XB1.2.1 ? PC1.2 0x00556850 PC1.1 - PC1.0 - XB1.0 ?.
BSFaceGenModel::Protector::~Protector()
{
    if (bLocked)
        InterlockedCompareExchange((volatile LONG*)pLock, 0, 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00559BA0 XB1.2.1 0x822ADF00 PC1.2 0x0055A0D0 PC1.1 0x0054DA60 PC1.0 0x0054E020 XB1.0 ?.
void BSFaceGenModel::UnloadEGMData()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    Protector kLock(&uiMeshProtect);
    if (kLock)
#endif
    {
        if (pMeshData && pMeshData->pEGMData)
        {
            delete pMeshData->pEGMData;
            pMeshData->pEGMData = 0;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00559C40 XB1.2.1 0x822AE1A0 PC1.2 0x0055A170 PC1.1 0x0054DA90 PC1.0 0x0054E050 XB1.0 ?.
void BSFaceGenModel::UnloadEGTData()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    Protector kLock(&uiTextureProtect);
    if (kLock)
#endif
    {
        if (pTextureData && pTextureData->pEGTData)
        {
            delete pTextureData->pEGTData;
            pTextureData->pEGTData = 0;
        }
    }
}

// FUNCTION PC1.2.1 0x00559E90 XB1.2.1 ? PC1.2 0x0055A3C0 PC1.1 0x0054DD80 PC1.0 0x0054E340 XB1.0 ?.
BSFaceGenModel::BSFaceGenModelTextureData::~BSFaceGenModelTextureData()
{
    delete pEGTData;
}

// FUNCTION PC1.2.1 0x00559FE0 XB1.2.1 0x822AC008 PC1.2 0x0055A510 PC1.1 0x0054E9F0 PC1.0 0x0054EFB0 XB1.0 ?.


// INIT PC1.2.1 0x009F8E30 XB1.2.1 ? PC1.2 0x009F8B50 PC1.1 0x009C4ED0 PC1.0 0x009B68B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39D88 XB1.2.1 0x82AF2D20 PC1.2 0x00B39D88 PC1.1 0x00AF93B8 PC1.0 0x00AE03B8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSFaceGenModelExtraData, NiExtraData);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00559B50 XB1.2.1 0x822AC0E0 PC1.2 0x0055A080 PC1.1 0x0054EA10 PC1.0 0x0054EFD0 XB1.0 ?.
bool BSFaceGenModel::LoadModel(const char* apEGMFilename, const char* apNIFFilename, const char* apTRIFilename, const char* apEGTFilename, bool abIsHair)
{
    if (!BSFaceGenManager::GetUseFaceGenHeads())
        return false;
    bool bLoaded = LoadModelMesh(apEGMFilename, apNIFFilename, apTRIFilename, abIsHair);
    bLoaded |= LoadModelTexture(apEGTFilename);
    return bLoaded;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00559870 XB1.2.1 0x822AC938 PC1.2 0x00559DA0 PC1.1 0x0054DDF0 PC1.0 0x0054E3B0 XB1.0 ?.
bool BSFaceGenModel::ApplyCoordinateToNewMesh(const FaceGenData* apCoord, NiPointer<NiTriBasedGeom>& aspReturnMesh)
{
    if (!apCoord)
        return false;
    if (!CreateNewMesh(aspReturnMesh))
        return false;
    if (!ApplyCoordinateToExistingMesh(apCoord, aspReturnMesh, 1.0f, 0))
    {
        aspReturnMesh = 0;
        return false;
    }
    return true;
}

// Clones the mesh of the model with its own copies of the geometry data and the skin partition, and attaches
// the base morph data.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00556A70 XB1.2.1 0x822ADC80 PC1.2 0x00556F00 PC1.1 0x0054B270 PC1.0 0x0054B840 XB1.0 ?.
bool BSFaceGenModel::CreateNewMesh(NiPointer<NiTriBasedGeom>& aspReturnMesh)
{
    NiPointer<NiGeometryData> spdata;
    NiPointer<NiSkinPartition> spskinPartition;
    aspReturnMesh = 0;
    if (!pMeshData || !pMeshData->spModel || !((NiGeometry*)(NiTriBasedGeom*)pMeshData->spModel)->GetModelData())
        return false;
    NiGeometry* pSource = (NiGeometry*)(NiTriBasedGeom*)pMeshData->spModel;
    aspReturnMesh = (NiTriBasedGeom*)pSource->Clone();
    spdata = (NiGeometryData*)(NiObject*)((NiGeometry*)(NiTriBasedGeom*)pMeshData->spModel)->GetModelData()->CreateDeepCopy();
    aspReturnMesh->SetModelData(spdata);
    NiSkinInstance* pskin = aspReturnMesh->GetSkinInstance();
    if (pskin && pskin->GetSkinPartition())
    {
        spskinPartition = (NiSkinPartition*)(NiObject*)pskin->GetSkinPartition()->CreateDeepCopy();
        pskin->SetSkinPartition(spskinPartition);
    }
    BSFaceGenBaseMorphExtraData* pmorphBase = new BSFaceGenBaseMorphExtraData(aspReturnMesh, (NiPoint3*)pMeshData->pAdditionalVertices, pMeshData->iAdditionalVerticesCount);
    if (pmorphBase)
        aspReturnMesh->AddExtraData(pmorphBase);
    if (pMeshData->spModelExtraData)
        aspReturnMesh->AddExtraData((NiExtraData*)(NiRefObject*)pMeshData->spModelExtraData);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00559190 XB1.2.1 0x822ADE28 PC1.2 0x005596C0 PC1.1 0x0054D9C0 PC1.0 0x0054DF80 XB1.0 ?.
bool BSFaceGenModel::LoadEGMData()
{
    if (!pMeshData)
        return false;
    if (!pMeshData->pEGMData)
    {
        if (!pMeshData->EGMFilename.Length())
            return false;
        pMeshData->pEGMData = new EGMData(pMeshData->EGMFilename.String());
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005564E0 XB1.2.1 0x822ADFD0 PC1.2 0x005569A0 PC1.1 0x0054B7B0 PC1.0 0x0054BD80 XB1.0 ?.
UInt32 BSFaceGenModel::GetEGMDataSize()
{
    UInt32 cnt2 = 0;
    if (pMeshData)
    {
        EGMData* pData = pMeshData->pEGMData;
        if (pData)
        {
            UInt32 size = sizeof(EGMData);
            for (UInt32 i = 0; i < 2; i++)
            {
                size += pMeshData->pEGMData->EGMBasis[i].size() * 0x10;
                for (UInt32 j = 0; j < pMeshData->pEGMData->EGMBasis[i].size(); j++)
                    size += pMeshData->pEGMData->EGMBasis[i][j].vertPos.size() * sizeof(FR2Vect3TC<short>);
            }
            cnt2 = size;
        }
    }
    return cnt2;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005565F0 XB1.2.1 ? PC1.2 0x00556AB0 PC1.1 0x0054B470 PC1.0 0x0054BA40 XB1.0 ?.
UInt32 BSFaceGenModel::GetEstimatedEGMDataSize()
{
    BSStringT<char>* pPath = (BSStringT<char>*)pMeshData;
    UInt32 size = 0;
    if (pPath && pPath->Length())
    {
        WIN32_FILE_ATTRIBUTE_DATA info1;
#ifdef VIBLIVION
        // The size follows the file the game would read, which may be the copy a mod folder supplies.
        const char* pName = port::ResolveReadPathTemp(pPath->m_data);
#else
        const char* pName = pPath->m_data;
#endif
        if (GetFileAttributesExA(pName, GetFileExInfoStandard, &info1))
            size = info1.nFileSizeLow;
    }
    return size;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00558520 XB1.2.1 0x822AE0F8 PC1.2 0x00558A50 PC1.1 0x0054E3F0 PC1.0 0x0054E9B0 XB1.0 ?.
bool BSFaceGenModel::LoadEGTData()
{
    if (!pTextureData)
        return false;
    if (!pTextureData->pEGTData)
    {
        if (!pTextureData->EGTFilename.Length())
            return false;
        const char* pString = pTextureData->EGTFilename.m_data;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1 load the data on the background queue thread
        pTextureData->pEGTData = IOTaskObjectFromPath<EGTData>::Execute(pString);
#else
        pTextureData->pEGTData = EGTData::Create(pString);
#endif
    }
    return true;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00556A00 XB1.2.1 ? PC1.2 0x00556E90 PC1.1 0x0054B740 PC1.0 0x0054BD10 XB1.0 ?.
bool BSFaceGenModel::LoadModelTexture(const char* apEGTFilename)
{
    if (pTextureData || !apEGTFilename)
        return true;
    pTextureData = new BSFaceGenModelTextureData;
    pTextureData->EGTFilename.Set(apEGTFilename, 0);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00556650 XB1.2.1 ? PC1.2 0x00556B10 PC1.1 0x0054B8A0 PC1.0 0x0054BE70 XB1.0 ?.
UInt32 BSFaceGenModel::GetEGTDataSize()
{
    UInt32 cnt2 = 0;
    if (pTextureData)
    {
        EGTData* pData = pTextureData->pEGTData;
        if (pData)
        {
            UInt32 size = sizeof(EGTData);
            for (UInt32 i = 0; i < 2; i++)
            {
                size += pTextureData->pEGTData->EGTBasis[i].size() * sizeof(FffModeTexS);
                for (UInt32 j = 0; j < pTextureData->pEGTData->EGTBasis[i].size(); j++)
                    size += pTextureData->pEGTData->EGTBasis[i][j].img[0].size() * 3;
            }
            cnt2 = size;
        }
    }
    return cnt2;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00556720 XB1.2.1 ? PC1.2 0x00556BE0 PC1.1 0x0054B4D0 PC1.0 0x0054BAA0 XB1.0 ?.
UInt32 BSFaceGenModel::GetEstimatedEGTDataSize()
{
    BSStringT<char>* pPath = &pTextureData->EGTFilename;
    UInt32 size = 0;
    if (pPath && pPath->Length())
    {
        WIN32_FILE_ATTRIBUTE_DATA info1;
#ifdef VIBLIVION
        // The size follows the file the game would read, which may be the copy a mod folder supplies.
        const char* pName = port::ResolveReadPathTemp(pPath->m_data);
#else
        const char* pName = pPath->m_data;
#endif
        if (GetFileAttributesExA(pName, GetFileExInfoStandard, &info1))
            size = info1.nFileSizeLow;
    }
    return size;
}

// No BSStringT<char> constructor spelling found that gives that.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// Type location src: inferred.
struct EmptyFaceGenPath : BSStringT<char> { EmptyFaceGenPath() { Free(); } };

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00551250 XB1.2.1 ? PC1.2 0x005515D0 PC1.1 0x00544C90 PC1.0 0x005452B0 XB1.0 ?.
const char* BSFaceGenModel::GetEGMFilename()
{
    return (pMeshData ? pMeshData->EGMFilename : (const BSStringT<char>&)EmptyFaceGenPath()).m_data;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005512A0 XB1.2.1 0x822ABB10 PC1.2 0x00551620 PC1.1 0x00544CE0 PC1.0 0x00545300 XB1.0 ?.
const char* BSFaceGenModel::GetEGTFilename()
{
    return (pTextureData ? pTextureData->EGTFilename : (const BSStringT<char>&)EmptyFaceGenPath()).m_data;
}

// Library instantiations used by the FaceGen model data.
// Name src: EXE.
// FUNCTION PC1.2.1 0x00559240 XB1.2.1 0x822AE420 PC1.2 0x00559770 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// FUNCTION PC1.2.1 0x00558570 XB1.2.1 0x822ABEC0 PC1.2 0x00558AA0 PC1.1 0x0054C770 PC1.0 0x0054CD30 XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 0x005598F0 XB1.2.1 0x822AE360 PC1.2 0x00559E20 PC1.1 0x0054C600 PC1.0 0x0054CBC0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00557430 XB1.2.1 0x822AE918 PC1.2 0x00557960 PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 0x005585B0 XB1.2.1 ? PC1.2 0x00558AE0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// FUNCTION PC1.2.1 0x00559300 XB1.2.1 ? PC1.2 0x00559830 PC1.1 0x0054C340 PC1.0 0x0054C900 XB1.0 ?.
#ifndef VIBLIVION
template class std::vector<FffModeGS,FaceGenAlloc<FffModeGS> >;
#endif
#if _MSC_VER >= 1400 && _MSC_VER < 1500  // VS2005 STL internals
// Name src: EXE.
// FUNCTION PC1.2.1 0x00557880 XB1.2.1 0x822AF3F8 PC1.2 0x00557DB0 PC1.1 - PC1.0 - XB1.0 ?.
#ifndef VIBLIVION
template FffModeGS* std::_Uninit_copy<FffModeGS*, FffModeGS*, FaceGenAlloc<FffModeGS> >(
    FffModeGS*, FffModeGS*, FffModeGS*, FaceGenAlloc<FffModeGS>&,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
#endif
#endif
// FUNCTION PC1.2.1 0x00557B30 XB1.2.1 ? PC1.2 0x00558060 PC1.1 0x0054C780 PC1.0 0x0054CD40 XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 0x00557740 XB1.2.1 ? PC1.2 0x00557C70 PC1.1 0x0054C4A0 PC1.0 0x0054CA60 XB1.0 ?.
// FUNCTION PC1.2.1 0x00558610 XB1.2.1 0x822AE778 PC1.2 0x00558B40 PC1.1 0x0054C300 PC1.0 0x0054C8C0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00559930 XB1.2.1 0x822AE3C0 PC1.2 0x00559E60 PC1.1 0x0054C650 PC1.0 0x0054CC10 XB1.0 ?.
// FUNCTION PC1.2.1 0x00558680 XB1.2.1 0x822AF1F8 PC1.2 0x00558BB0 PC1.1 0x0054C140 PC1.0 0x0054C700 XB1.0 ?.
// FUNCTION PC1.2.1 0x005592A0 XB1.2.1 0x822AE4C8 PC1.2 0x005597D0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// FUNCTION PC1.2.1 0x00556350 XB1.2.1 0x822AE820 PC1.2 0x005567C0 PC1.1 - PC1.0 - XB1.0 ?.
#ifndef VIBLIVION
template class std::vector<FffModeTexS,std::allocator<FffModeTexS> >;
#endif
// Name src: EXE.
// FUNCTION PC1.2.1 0x005575C0 XB1.2.1 0x8259BE58 PC1.2 0x00557AF0 PC1.1 0x0054BF20 PC1.0 0x0054C4E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00556E70 XB1.2.1 0x8259A408 PC1.2 0x00557320 PC1.1 F0x009557F0 PC1.0 F0x0094FBA0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00556CA0 XB1.2.1 ? PC1.2 0x00557130 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// FUNCTION PC1.2.1 0x00556CD0 XB1.2.1 ? PC1.2 0x0092A250 PC1.1 0x00939510 PC1.0 0x0054BFB0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00557200 XB1.2.1 0x8259B810 PC1.2 0x00557730 PC1.1 0x0054BBE0 PC1.0 0x0054C1B0 XB1.0 ?.
// FUNCTION PC1.2.1 F0x00790B90 XB1.2.1 ? PC1.2 F0x005573C0 PC1.1 F0x00949AF0 PC1.0 F0x009498B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00557340 XB1.2.1 0x822AF4B8 PC1.2 0x00557870 PC1.1 0x0054BCF0 PC1.0 0x0054C2C0 XB1.0 ?.
#ifndef VIBLIVION
template class std::vector<UInt8,FaceGenAlloc<UInt8> >;
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x00557800 XB1.2.1 ? PC1.2 0x00557D30 PC1.1 0x0054C1B0 PC1.0 0x0054C770 XB1.0 ?.
#ifndef VIBLIVION
template void std::_Construct<FffModeTexS, FffModeTexS>(FffModeTexS*, const FffModeTexS&);
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x00557470 XB1.2.1 0x822AEA98 PC1.2 0x005579A0 PC1.1 0x0054BDB0 PC1.0 0x0054C370 XB1.0 ?.
// FUNCTION PC1.2.1 0x0054F700 XB1.2.1 ? PC1.2 0x0054F840 PC1.1 0x00542DE0 PC1.0 0x005434B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00556780 XB1.2.1 ? PC1.2 0x00556C40 PC1.1 0x0054B530 PC1.0 0x0054BB00 XB1.0 ?.
// FUNCTION PC1.2.1 0x00556C70 XB1.2.1 ? PC1.2 0x00557100 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// FUNCTION PC1.2.1 0x00556E30 XB1.2.1 0x822AEEE8 PC1.2 0x005572E0 PC1.1 F0x009557F0 PC1.0 F0x0094FBA0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005571B0 XB1.2.1 ? PC1.2 0x005576E0 PC1.1 0x0054BB90 PC1.0 0x0054C160 XB1.0 ?.
// FUNCTION PC1.2.1 F0x00790B90 XB1.2.1 ? PC1.2 F0x005573C0 PC1.1 F0x00949AF0 PC1.0 F0x009498B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F0130 XB1.2.1 ? PC1.2 0x0094DDE0 PC1.1 0x0054B9C0 PC1.0 0x0054BF90 XB1.0 ?.
// FUNCTION PC1.2.1 0x00557970 XB1.2.1 ? PC1.2 0x00557EA0 PC1.1 0x0054C2C0 PC1.0 0x0054C880 XB1.0 ?.
// FUNCTION PC1.2.1 0x00556D00 XB1.2.1 ? PC1.2 0x00557160 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// FUNCTION PC1.2.1 0x005567D0 XB1.2.1 ? PC1.2 0x00556820 PC1.1 0x0054B5A0 PC1.0 0x0054BB40 XB1.0 ?.
// FUNCTION PC1.2.1 0x00557770 XB1.2.1 0x822AE9D0 PC1.2 0x00557CA0 PC1.1 0x0054C0B0 PC1.0 0x0054C670 XB1.0 ?.
// FUNCTION PC1.2.1 0x00557250 XB1.2.1 0x822AF330 PC1.2 0x00557780 PC1.1 0x0054BC30 PC1.0 0x0054C200 XB1.0 ?.
#ifndef VIBLIVION
template class std::vector<FR2Vect3TC<short>,FaceGenAlloc<FR2Vect3TC<short> > >;
#endif

// Frees the mesh data once nothing else holds its last object.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00559F10 XB1.2.1 ? PC1.2 0x0055A440 PC1.1 - PC1.0 - XB1.0 ?.
void BSFaceGenModel::UnloadMeshData()
{
    BSFaceGenModelMeshData* pData = pMeshData;
    if (pData && pData->spModelExtraData && pData->spModelExtraData->GetRefCount() == 1)
    {
        delete pData;
        pMeshData = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00550480 XB1.2.1 ? PC1.2 0x00550710 PC1.1 0x00542E70 PC1.0 0x005434F0 XB1.0 ?.
BSFaceGenMorphData* BSFaceGenModel::GetMorph() const
{
    return (BSFaceGenMorphData*)(pMeshData ? pMeshData->spMorph : NiPointer<BSFaceGenMorphData>(0));
}

// FUNCTION PC1.2.1 0x00556E10 XB1.2.1 0x822AEA38 PC1.2 0x005572C0 PC1.1 0x0054BA80 PC1.0 0x0054C080 XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 0x00556FC0 XB1.2.1 ? PC1.2 0x005574F0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifndef VIBLIVION
template void std::allocator<FffModeTexS>::destroy(FffModeTexS*);
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x00557950 XB1.2.1 ? PC1.2 0x00557E80 PC1.1 0x0054C470 PC1.0 0x0054CA30 XB1.0 ?.
#ifndef VIBLIVION
template void std::vector<FffModeGS, FaceGenAlloc<FffModeGS> >::_Destroy(FffModeGS*, FffModeGS*);
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F0040 XB1.2.1 ? PC1.2 0x0094DCF0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F0010 XB1.2.1 ? PC1.2 0x0094DCC0 PC1.1 0x00957B20 PC1.0 0x009578E0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F00C0 XB1.2.1 ? PC1.2 0x0094DD70 PC1.1 0x00957B60 PC1.0 0x00957920 XB1.0 ?.

// Name src: inferred.
// FUNCTION PC1.2.1 0x006F0100 XB1.2.1 ? PC1.2 0x0094DDB0 PC1.1 0x00957AE0 PC1.0 0x009578A0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x009BC680 XB1.2.1 ? PC1.2 0x009BC500 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x009C85A0 XB1.2.1 ? PC1.2 0x009D5F40 PC1.1 0x00997EB0 PC1.0 0x00997BD0 XB1.0 ?.

// Vector code the TRI loader instantiates.
// Name src: EXE.
// FUNCTION PC1.2.1 0x006F2FD0 XB1.2.1 ? PC1.2 0x00950C20 PC1.1 0x0095AE00 PC1.0 0x0095AC70 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F2B70 XB1.2.1 0x8259C478 PC1.2 0x009507C0 PC1.1 0x0095AA90 PC1.0 0x0095A900 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F2C20 XB1.2.1 0x8259C5A0 PC1.2 0x00950870 PC1.1 0x0095AB10 PC1.0 0x0095A980 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F3FC0 XB1.2.1 0x8259D8F0 PC1.2 0x00951C10 PC1.1 0x0095B9F0 PC1.0 0x0095B860 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F4A70 XB1.2.1 ? PC1.2 0x009526C0 PC1.1 0x0095C420 PC1.0 0x0095C290 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F4AE0 XB1.2.1 ? PC1.2 0x00952730 PC1.1 0x0095C480 PC1.0 0x0095C2F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F2AB0 XB1.2.1 0x8259C350 PC1.2 0x00950620 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// FUNCTION PC1.2.1 0x006F1110 XB1.2.1 ? PC1.2 0x0094ED70 PC1.1 0x0095A950 PC1.0 0x0095A7C0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F1160 XB1.2.1 ? PC1.2 0x0094EDA0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

void ReportFileError(int error, std::string fileName);

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F29D0 XB1.2.1 ? PC1.2 0x009506E0 PC1.1 0x0095A9E0 PC1.0 0x0095A850 XB1.0 ?.
#ifndef VIBLIVION
template void std::vector<FR2Vect3TC<float>, FaceGenAlloc<FR2Vect3TC<float> > >::resize(size_t, FR2Vect3TC<float>);
#endif

// Template code the resize instantiation emits.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F1940 XB1.2.1 0x8259A968 PC1.2 0x0094F7A0 PC1.1 0x00959A00 PC1.0 0x00959640 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F1470 XB1.2.1 ? PC1.2 0x0094F0F0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006EF560 XB1.2.1 0x82599130 PC1.2 0x0094D210 PC1.1 0x00958A70 PC1.0 0x00958840 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F0090 XB1.2.1 ? PC1.2 0x0094DD40 PC1.1 0x00957AB0 PC1.0 0x00957870 XB1.0 ?.

// Name src: inferred.
// FUNCTION PC1.2.1 0x006F1350 XB1.2.1 ? PC1.2 0x0094EF60 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Template code the FaceGen loaders instantiate, named by caller type.
// Name src: EXE.
// FUNCTION PC1.2.1 0x006F1300 XB1.2.1 ? PC1.2 0x0054DAA0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F13C0 XB1.2.1 ? PC1.2 0x0094F030 PC1.1 0x005415E0 PC1.0 0x00541CB0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F1400 XB1.2.1 ? PC1.2 0x0094F070 PC1.1 F0x009557C0 PC1.0 F0x009555B0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F24F0 XB1.2.1 0x8259BAE8 PC1.2 0x00950140 PC1.1 0x0095A790 PC1.0 0x0095A600 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F2580 XB1.2.1 ? PC1.2 0x009501D0 PC1.1 0x0095A860 PC1.0 0x0095A6D0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x009C8860 XB1.2.1 ? PC1.2 0x009D6230 PC1.1 0x00998001 PC1.0 0x00997D21 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x009C8880 XB1.2.1 ? PC1.2 0x009D4FA0 PC1.1 0x00997330 PC1.0 0x00997050 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F2DB0 XB1.2.1 0x8259CB38 PC1.2 0x00950A00 PC1.1 0x0095AC50 PC1.0 0x0095AAC0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F2E80 XB1.2.1 0x8259C788 PC1.2 0x00950AD0 PC1.1 0x0095AD60 PC1.0 0x0095ABD0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F2ED0 XB1.2.1 ? PC1.2 0x00950B20 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F2F80 XB1.2.1 0x8259C850 PC1.2 0x00950BD0 PC1.1 0x0095ADB0 PC1.0 0x0095AC20 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3170 XB1.2.1 0x8259CD88 PC1.2 0x00950DC0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F31D0 XB1.2.1 0x8259C9F0 PC1.2 0x00950E20 PC1.1 0x0095AFA0 PC1.0 0x0095AE10 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3210 XB1.2.1 0x8259CA50 PC1.2 0x00950E60 PC1.1 0x0095AFE0 PC1.0 0x0095AE50 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3250 XB1.2.1 ? PC1.2 0x00950EA0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F32B0 XB1.2.1 ? PC1.2 0x00950F00 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3310 XB1.2.1 ? PC1.2 0x00950F60 PC1.1 0x0095B020 PC1.0 0x0095AE90 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F33C0 XB1.2.1 ? PC1.2 0x00951010 PC1.1 0x0095B0F0 PC1.0 0x0095AF60 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F34D0 XB1.2.1 0x8259CFB0 PC1.2 0x00951120 PC1.1 0x0095AEE0 PC1.0 0x0095AD50 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3640 XB1.2.1 0x8259CE50 PC1.2 0x00951290 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3670 XB1.2.1 0x8259CEB8 PC1.2 0x009512C0 PC1.1 0x0095B7C0 PC1.0 0x0095B630 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3720 XB1.2.1 0x8259CF30 PC1.2 0x00951370 PC1.1 0x0095B880 PC1.0 0x0095B6F0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F37D0 XB1.2.1 ? PC1.2 0x00951420 PC1.1 0x0095BAD0 PC1.0 0x0095B940 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3830 XB1.2.1 0x8259D040 PC1.2 0x00951480 PC1.1 0x0095BB30 PC1.0 0x0095B9A0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F38A0 XB1.2.1 0x8259D0D0 PC1.2 0x009514F0 PC1.1 0x0095B1C0 PC1.0 0x0095B030 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3B50 XB1.2.1 0x8259D3A0 PC1.2 0x009517A0 PC1.1 0x0095B490 PC1.0 0x0095B300 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3E70 XB1.2.1 0x8259D6C0 PC1.2 0x00951AC0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3EA0 XB1.2.1 0x8259D728 PC1.2 0x00951AF0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F40E0 XB1.2.1 0x8259DA78 PC1.2 0x00951D30 PC1.1 0x0095BB90 PC1.0 0x0095BA00 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F4120 XB1.2.1 0x8259DAE0 PC1.2 0x00951D70 PC1.1 0x0095BBC0 PC1.0 0x0095BA30 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F4160 XB1.2.1 ? PC1.2 0x00951DB0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F4190 XB1.2.1 ? PC1.2 0x00951DE0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F41C0 XB1.2.1 0x8259DB50 PC1.2 0x00951E10 PC1.1 0x0095BBF0 PC1.0 0x0095BA60 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F44D0 XB1.2.1 0x8259DEB0 PC1.2 0x00952120 PC1.1 0x0095BF10 PC1.0 0x0095BD80 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F47F0 XB1.2.1 0x8259E230 PC1.2 0x00952440 PC1.1 0x0095C240 PC1.0 0x0095C0B0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F4930 XB1.2.1 0x8259E3C0 PC1.2 0x00952580 PC1.1 0x0095C330 PC1.0 0x0095C1A0 XB1.0 ?.

// Name src: inferred.
// FUNCTION PC1.2.1 0x006F1440 XB1.2.1 ? PC1.2 0x0054DAF0 PC1.1 0x005411E0 PC1.0 0x005418B0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F15D0 XB1.2.1 ? PC1.2 0x0094F220 PC1.1 F0x00959550 PC1.0 F0x009593C0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F2060 XB1.2.1 ? PC1.2 0x0094FCB0 PC1.1 0x00959570 PC1.0 0x00959D80 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F1E00 XB1.2.1 ? PC1.2 0x0094FA50 PC1.1 0x005411A0 PC1.0 0x00541870 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F1600 XB1.2.1 ? PC1.2 0x0094F250 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F11E0 XB1.2.1 ? PC1.2 0x0094EE20 PC1.1 0x00517580 PC1.0 0x0094FB70 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F12D0 XB1.2.1 ? PC1.2 0x0094EED0 PC1.1 F0x009594E0 PC1.0 F0x00955530 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F2E30 XB1.2.1 0x8259C728 PC1.2 0x00950A80 PC1.1 0x0095ACC0 PC1.0 0x0095AB30 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3530 XB1.2.1 0x8259CD20 PC1.2 0x00951180 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F28E0 XB1.2.1 0x8259C098 PC1.2 0x00950530 PC1.1 0x0095A6D0 PC1.0 0x0095A540 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3110 XB1.2.1 0x8259C988 PC1.2 0x00950D60 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F2F30 XB1.2.1 0x8259C7F0 PC1.2 0x00950B80 PC1.1 0x0095AD10 PC1.0 0x0095AB80 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F2970 XB1.2.1 0x8259C178 PC1.2 0x009505C0 PC1.1 0x0095A730 PC1.0 0x0095A5A0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F2610 XB1.2.1 0x8259BC08 PC1.2 0x00950260 PC1.1 0x0095A380 PC1.0 0x0095A1F0 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F2D30 XB1.2.1 0x8259CAB8 PC1.2 0x00950980 PC1.1 0x0095ABE0 PC1.0 0x0095AA50 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F22C0 XB1.2.1 0x826B2CB8 PC1.2 0x0094FF10 PC1.1 0x0095A150 PC1.0 0x00959FC0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x00557A10 XB1.2.1 ? PC1.2 0x00557F40 PC1.1 0x0054C4D0 PC1.0 0x0054CA90 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x00559980 XB1.2.1 ? PC1.2 0x00559EB0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Default face data.
// Set when a face part is morphed through its vertex buffer.
// GLOBAL PC1.2.1 0x00B39D84 XB1.2.1 ? PC1.2 0x00B39D84 PC1.1 0x00AF93B4 PC1.0 0x00AE03B4 XB1.0 ?. Name src: OR PDB
static bool biterator;

// Morphs the vertices of a face part by the face data, into its base morph vertices and/or vertex buffer.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00558840 XB1.2.1 0x822AC9C8 PC1.2 0x00558D70 PC1.1 0x0054CB70 PC1.0 0x0054D130 XB1.0 ?.
bool BSFaceGenModel::ApplyCoordinateToExistingMesh(const FaceGenData* apCoord, NiTriBasedGeom* apMesh, float afMult, NiPoint3* apBaseVerts)
{
    BSFaceGenBaseMorphExtraData* pextraBase = BSFaceGenManager::GetFaceGenBaseMorphExtraData(apMesh);
    if (!pMeshData)
        return false;
    if (!apCoord)
    {
        apCoord = BSFaceGenManager::GetFaceGenCoord();
        if (!apCoord)
            return false;
    }
    NiGeometryDataIteratorNiPoint3 iter(0, 0, 0, false);
    if (apMesh && apMesh->GetModelData() && apMesh->GetModelData()->LockPackedVertexData(true))
        apMesh->GetModelData()->GetVerticesIterator(iter);
    NiPoint3* pverts;
    UInt32 uimeshVertexCount;
    if (pextraBase && pextraBase->GetVertices())
    {
        pverts = pextraBase->GetVertices();
        uimeshVertexCount = pextraBase->GetVertexCount(false);
    }
    else
    {
        if (!iter.m_pvCurrentPosition)
            return false;
        uimeshVertexCount = apMesh->GetModelData()->GetVertexCount();
        pverts = 0;
        biterator = true;
    }
    if (!BSFaceGenManager::LoadEGMData(this))
    {
        if (!pMeshData->pEGMData)
        {
            if (!pMeshData->EGMFilename.GetLength())
                return false;
            pMeshData->pEGMData = new EGMData(pMeshData->EGMFilename.m_data);
        }
        if (!pMeshData->pEGMData)
            return false;
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    Protector prot(&uiMeshProtect);
    if (!prot)
        return false;
#endif
    UInt32 i;
    UInt32 uiEntries;
    for (i = 0; i < 2; i++)
    {
        uiEntries = pMeshData->pEGMData->EGMBasis[i].size();
        if ((*apCoord)[0][i].numRows() < uiEntries)
        {
            Warning("FaceGen - Tried to apply a coordinate that did not match the EGM basis.");
            return false;
        }
        for (UInt32 j = 0; j < uiEntries; j++)
        {
            if (pMeshData->pEGMData->EGMBasis[i][j].vertPos.size() < uimeshVertexCount)
            {
                Warning("FaceGen - EGM basis did not match the provided model data.");
                return false;
            }
        }
    }
    for (i = 0; i < 2; i++)
    {
        uiEntries = pMeshData->pEGMData->EGMBasis[i].size();
        for (UInt32 j = 0; j < uiEntries; j++)
        {
            float fcoeff = (*apCoord)[0][i][j][0] * afMult * pMeshData->pEGMData->EGMBasis[i][j].scale;
            if (fcoeff == 0.0f)
                continue;
            std::vector<FR2Vect3TC<short>, FaceGenAlloc<FR2Vect3TC<short> > >::const_iterator pDelta = pMeshData->pEGMData->EGMBasis[i][j].vertPos.begin();
            UInt32 uiModelCount = apMesh->GetModelData()->GetVertexCount();
            if (apBaseVerts)
            {
                if (pverts)
                {
                    UInt32 ivert = 0;
                    for (; ivert < uiModelCount; ivert++, pDelta++)
                    {
                        pverts[ivert].x = pDelta->x1 * fcoeff + apBaseVerts->x;
                        pverts[ivert].y = pDelta->x2 * fcoeff + apBaseVerts->y;
                        pverts[ivert].z = pDelta->x3 * fcoeff + apBaseVerts->z;
                        *(NiPoint3*)((char*)iter.m_pvCurrentPosition + iter.m_iStride * ivert) = pverts[ivert];
                    }
                    for (; ivert < uimeshVertexCount; ivert++, pDelta++)
                    {
                        pverts[ivert].x = pDelta->x1 * fcoeff + apBaseVerts->x;
                        pverts[ivert].y = pDelta->x2 * fcoeff + apBaseVerts->y;
                        pverts[ivert].z = pDelta->x3 * fcoeff + apBaseVerts->z;
                    }
                }
                else
                {
                    const NiPoint3* ptmpVert = apBaseVerts;
                    for (UInt32 ivert = 0; ivert < uimeshVertexCount; ivert++, pDelta++, ptmpVert++)
                    {
                        NiPoint3 v;
                        v.x = pDelta->x1 * fcoeff + ptmpVert->x;
                        v.y = pDelta->x2 * fcoeff + ptmpVert->y;
                        v.z = pDelta->x3 * fcoeff + ptmpVert->z;
                        *(NiPoint3*)((char*)iter.m_pvCurrentPosition + iter.m_iStride * ivert) = v;
                    }
                }
            }
            else if (pverts)
            {
                UInt32 ivert = 0;
                for (; ivert < uiModelCount; ivert++, pDelta++)
                {
                    pverts[ivert].x += pDelta->x1 * fcoeff;
                    pverts[ivert].y += pDelta->x2 * fcoeff;
                    pverts[ivert].z += pDelta->x3 * fcoeff;
                    *(NiPoint3*)((char*)iter.m_pvCurrentPosition + iter.m_iStride * ivert) = pverts[ivert];
                }
                for (; ivert < uimeshVertexCount; ivert++, pDelta++)
                {
                    pverts[ivert].x += pDelta->x1 * fcoeff;
                    pverts[ivert].y += pDelta->x2 * fcoeff;
                    pverts[ivert].z += pDelta->x3 * fcoeff;
                }
            }
            else
            {
                for (UInt32 ivert = 0; ivert < uimeshVertexCount; ivert++, pDelta++)
                {
                    NiPoint3 v = *(NiPoint3*)((char*)iter.m_pvCurrentPosition + iter.m_iStride * ivert);
                    v.x += pDelta->x1 * fcoeff;
                    v.y += pDelta->x2 * fcoeff;
                    v.z += pDelta->x3 * fcoeff;
                    *(NiPoint3*)((char*)iter.m_pvCurrentPosition + iter.m_iStride * ivert) = v;
                }
            }
        }
    }
    NiGeometryData* pData = apMesh->GetModelData();
    if (pData->GetVertices())
        pData->MarkAsChanged(NiGeometryData::VERTEX_MASK);
#ifdef VIBLIVION
    FaceGenHoldChanged(pData);
#endif
    apMesh->GetModelData()->UnlockPackedVertexData();
    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F1240 XB1.2.1 ? PC1.2 0x0094EE80 PC1.1 0x009593F0 PC1.0 0x00959210 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F1530 XB1.2.1 0x8259A530 PC1.2 0x0094F1B0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// FUNCTION PC1.2.1 0x006F1630 XB1.2.1 0x8259A648 PC1.2 0x0094F280 PC1.1 F0x009557F0 PC1.0 F0x0094FBA0 XB1.0 ?.
// Creates the mesh data of the model: loads the mesh of apMesh and takes its first geometry, then reads the
// morphs of the TRI file apTri into hair (abHair) or head morph data.

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00559330 XB1.2.1 0x822AC190 PC1.2 0x00559860 PC1.1 0x0054E4C0 PC1.0 0x0054EA80 XB1.0 ?.
bool BSFaceGenModel::LoadModelMesh(const char* apEGMFilename, const char* apNIFFilename, const char* apTRIFilename, bool abIsHair)
{
    if (pMeshData || !apEGMFilename)
        return true;
    pMeshData = new BSFaceGenModelMeshData;
    pMeshData->spModelExtraData = new BSFaceGenModelExtraData(this);
    pMeshData->EGMFilename.Set(apEGMFilename, 0);
    if (apNIFFilename)
    {
        BSStringT<char> strtemp;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: the mesh is read on this thread instead of the background loader.
        StreamHandle kStream;
        if (kStream.Load(apNIFFilename, 0))
        {
            BSStream& stream = *kStream.pStream;
#else
        BSStream stream;
        if (stream.Load(apNIFFilename, 0))
        {
#endif
            if (stream.GetObjectCount() == 1)
            {
                pMeshData->spModelRoot = (NiNode*)(NiObject*)stream.GetObjectAt(0);
                if (pMeshData->spModelRoot)
                {
                    UInt32 uiCount = pMeshData->spModelRoot->GetArrayCount();
                    for (UInt32 i = 0; i < uiCount; i++)
                    {
                        NiAVObject* pobjTemp = pMeshData->spModelRoot->GetAt(i);
                        pMeshData->spModel = pobjTemp ? pobjTemp->IsTriBasedGeom() : 0;
                        if (pMeshData->spModel)
                            break;
                    }
                    if (pMeshData->spModel)
                    {
                        pMeshData->spModel->RemoveProperty((UInt32)6);
                        pMeshData->spModel->RemoveAllControllers();
                        pMeshData->spModel->RemoveAllExtraData();
                        if (pMeshData->spModel->GetSkinInstance())
                            pMeshData->spModel->GetSkinInstance()->SetRootParent(pMeshData->spModel);
                        pMeshData->spModel->SetSelectiveUpdate(true);
                    }
                }
            }
            else
            {
                Warning("Bad object count in '%s' in BSFaceGenModel::LoadModelMesh.", apNIFFilename);
                return false;
            }
        }
        else
        {
            Warning("Failed to load '%s' in BSFaceGenModel::LoadModelMesh.", apNIFFilename);
            return false;
        }
    }
    if (apTRIFilename)
    {
        FffTriFileDataS* pmodelData = new FffTriFileDataS;
        bool bMatches = fffReadTriFile((const char*)apTRIFilename, pmodelData)
            && pMeshData->spModel->GetModelData()->GetVertexCount() == pmodelData->numModelVtx();
        if (bMatches)
        {
            if (abIsHair)
                pMeshData->spMorph = new BSFaceGenMorphDataHair(pmodelData);
            else
            {
                pMeshData->spMorph = new BSFaceGenMorphDataHead(pmodelData);
                UInt32 uiBase = pMeshData->spModel->GetModelData()->GetVertexCount();
                if (pmodelData->vtxList.size() > uiBase)
                {
                    pMeshData->iAdditionalVerticesCount = pmodelData->vtxList.size() - uiBase;
                    pMeshData->pAdditionalVertices = new NiPoint3[pMeshData->iAdditionalVerticesCount];
                    for (UInt32 i = 0; i < pMeshData->iAdditionalVerticesCount; i++)
                    {
                        pMeshData->pAdditionalVertices[i] = NiPoint3(pmodelData->vtxList[pmodelData->numModelVtx() + i].x1,
                            pmodelData->vtxList[pmodelData->numModelVtx() + i].x2, pmodelData->vtxList[pmodelData->numModelVtx() + i].x3);
                    }
                }
            }
        }
        delete pmodelData;
    }
    if (pMeshData && pMeshData->spModel)
    {
        NiGeometryData* pData = ((NiGeometry*)(NiTriBasedGeom*)pMeshData->spModel)->GetModelData();
#ifdef VIBLIVION
        // As VOLATILE (retail) a morphing head part is rebuilt into the per-frame buffer on every draw, moving or
        // not (~1 MB a frame in a fight). Every FaceGen vertex write marks the data changed, so as MUTABLE it keeps
        // its own buffer and is repacked only when the face moves.
        if (pMeshData->spMorph)
            pData->SetConsistency(FpsUnlock::bOptFaceMut ? NiGeometryData::MUTABLE : NiGeometryData::VOLATILE);
#else
        if (pMeshData->spMorph)
            pData->SetConsistency(NiGeometryData::VOLATILE);
#endif
        else
            pData->SetConsistency(NiGeometryData::MUTABLE);
    }
    return true;
}

// Declarations of code that stayed in its original file.

void fr2Assert(const char* file, int line);

// Applies the symmetric EGT texture morphs of the model to a face: sums each morph channel scaled by the
// texture coordinate of the face (at most auiMaxMorphs morphs, 30 by default) and stores the resulting delta
// texture in *apspOut; false when the EGT data is missing or does not match the coordinates.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00557E60 XB1.2.1 0x822AD3D0 PC1.2 0x00558390 PC1.1 0x0054DE60 PC1.0 0x0054E420 XB1.0 ?.
bool BSFaceGenModel::ApplyCoordinateTexturingToMesh(const FaceGenData* apCoord, NiPointer<NiTexture>& aspReturnBaseMod, UInt32 aiForceBasisSize)
{
    NiPointer<BSFaceGenImage> spimageOut;
    aspReturnBaseMod = BSFaceGenManager::GetDefaultBaseModulationTexture();
    if (!pTextureData)
        return false;
    if (!apCoord)
    {
        apCoord = BSFaceGenManager::GetFaceGenCoord();
        if (!apCoord)
            return false;
    }
    if (!BSFaceGenManager::LoadEGTData(this))
    {
        BSFaceGenModelTextureData* pString = pTextureData;
        if (!pString->pEGTData)
        {
            if (!pString->EGTFilename.GetLength())
                return false;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1 load the data on the background queue thread
            pTextureData->pEGTData = IOTaskObjectFromPath<EGTData>::Execute(pString->EGTFilename.m_data);
#else
            pTextureData->pEGTData = EGTData::Create(pString->EGTFilename.m_data);
#endif
        }
        if (!pTextureData->pEGTData)
            return false;
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    Protector kLock(&uiTextureProtect);
    if (!kLock)
        return false;
#endif
    if (!pTextureData->pEGTData)
        return false;
    UInt32 uiWidth = (pTextureData->pEGTData)->EGTBasis[0][0].width;
    UInt32 uiHeight = (pTextureData->pEGTData)->EGTBasis[0][0].height;
    if (!uiWidth || !uiHeight)
        return false;
    for (UInt32 i = 0; i < 2; i++)
    {
        if ((*apCoord)[1][i].nrows < pTextureData->pEGTData->EGTBasis[i].size())
        {
            Warning("FaceGen - Tried to apply a coordinate that did not match the EGT basis.");
            return false;
        }
    }
    BSFaceGenRGBA emtpyRGBA = { 0.0f, 0.0f, 0.0f, 0.0f };
    spimageOut = new BSFaceGenImage(0);
    spimageOut->SetWidth(uiWidth);
    spimageOut->SetHeight(uiHeight);
    std::vector<BSFaceGenRGBA, FaceGenAlloc<BSFaceGenRGBA> >* pPixels = spimageOut->GetUncompressedImage();
    UInt32 uiPixels = uiWidth * uiHeight;
    pPixels->assign(uiPixels, emtpyRGBA);
    SInt32* piSum = new SInt32[uiPixels * 3];
    memset(piSum, 0, uiPixels * 3 * sizeof(SInt32));
    UInt32 uiMorphs;
    if (aiForceBasisSize)
    {
        uiMorphs = aiForceBasisSize;
        if (uiMorphs > pTextureData->pEGTData->EGTBasis[0].size())
            uiMorphs = pTextureData->pEGTData->EGTBasis[0].size();
    }
    else
    {
        uiMorphs = pTextureData->pEGTData->EGTBasis[0].size();
        if (uiMorphs > 0x1E)
            uiMorphs = 0x1E;
    }
    for (UInt32 m = 0; m < uiMorphs; m++)
    {
        if (pTextureData->pEGTData->EGTBasis[0][m].width != uiWidth)
            fr2Assert("..\\TES Shared\\FaceGen\\BSFaceGenModel.cpp", 0x462);
        if (pTextureData->pEGTData->EGTBasis[0][m].height != uiHeight)
            fr2Assert("..\\TES Shared\\FaceGen\\BSFaceGenModel.cpp", 0x463);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        SInt32 iCoord = (SInt32)((*apCoord)[1][0][m][0] * 256.0f);
#else
        SInt32 iCoord = (SInt32)((*apCoord)[1][0][m][0] * 256.0);
#endif
        if (!iCoord)
            continue;
        UInt32 uiStride = (pTextureData->pEGTData)->EGTBasis[0][m].rowPad
            + (pTextureData->pEGTData)->EGTBasis[0][m].width;
        for (UInt32 c = 0; c < 3; c++)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            SInt32 iScale = (SInt32)(pTextureData->pEGTData->EGTBasis[0][m].scale * 256.0f) * iCoord;
#else
            SInt32 iScale = (SInt32)(pTextureData->pEGTData->EGTBasis[0][m].scale * 256.0) * iCoord;
#endif
            const UInt8* pucSrc = &pTextureData->pEGTData->EGTBasis[0][m].img[c][0];
            SInt32* piDst = piSum + c;
            for (UInt32 y = uiHeight; y; y--)
            {
                for (UInt32 x = 0; x < uiWidth; x++)
                    piDst[x * 3] += (SInt8)pucSrc[x] * iScale;
                pucSrc += uiStride;
                piDst += uiWidth * 3;
            }
        }
    }
    for (SInt32 c = 0; c < 3; c++)
    {
        float* pfDst = &(*pPixels->begin()).pColor[0] + c;
        SInt32* piSrc = piSum + c;
        for (UInt32 y = uiHeight; y; y--)
        {
            for (UInt32 x = 0; x < uiWidth; x++)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                pfDst[x * 4] = piSrc[x * 3] * (1.0 / 65536.0f);
#else
                pfDst[x * 4] = piSrc[x * 3] * (1.0 / 65536.0);
#endif
            pfDst += uiWidth * 4;
            piSrc += uiWidth * 3;
        }
    }
    delete[] piSum;
    aspReturnBaseMod = (NiTexture*)spimageOut->GetCompressedImage(-255.0f, 255.0f, 0.5f, NiPixelFormat::DXT5);
    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F2930 XB1.2.1 0x8259C118 PC1.2 0x00950580 PC1.1 0x0095A690 PC1.0 0x0095A500 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3470 XB1.2.1 0x8259CC90 PC1.2 0x009510C0 PC1.1 0x0095AE80 PC1.0 0x0095ACF0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3ED0 XB1.2.1 0x8259D798 PC1.2 0x00951B20 PC1.1 0x0095B940 PC1.0 0x0095B7B0 XB1.0 ?.

// The EGM basis insert path moves its modes with these copy-backward helpers.
#if _MSC_VER >= 1400 && _MSC_VER < 1500  // VS2005 STL internals
// Name src: EXE.
// FUNCTION PC1.2.1 0x00558650 XB1.2.1 ? PC1.2 0x00558B80 PC1.1 - PC1.0 - XB1.0 ?.
template FffModeGS* stdext::_Unchecked_move_backward<FffModeGS*, FffModeGS*>(FffModeGS*, FffModeGS*, FffModeGS*);
#endif
// Name src: EXE.
// FUNCTION PC1.2.1 0x005579B0 XB1.2.1 ? PC1.2 0x00557EE0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// FUNCTION PC1.2.1 0x005577C0 XB1.2.1 ? PC1.2 0x00557CF0 PC1.1 0x0054C100 PC1.0 0x0054C6C0 XB1.0 ?.

// Name src: OR PDB
// FUNCTION PC1.2.1 0x005586C0 XB1.2.1 ? PC1.2 0x00558BF0 PC1.1 0x0054C790 PC1.0 0x0054CD50 XB1.0 ?.
FffTriFileDataS::FffTriFileDataS()
{
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00557030 XB1.2.1 0x822AE558 PC1.2 0x00557560 PC1.1 - PC1.0 - XB1.0 ?.
#ifndef VIBLIVION
template void std::_Destroy_range<FffTriVtxLabelS, std::allocator<FffTriVtxLabelS> >(FffTriVtxLabelS*, FffTriVtxLabelS*, std::allocator<FffTriVtxLabelS>&, std::_Nonscalar_ptr_iterator_tag);
#endif
// Name src: EXE.
// FUNCTION PC1.2.1 0x00557080 XB1.2.1 0x822AE5D0 PC1.2 0x005575B0 PC1.1 - PC1.0 - XB1.0 ?.
#ifndef VIBLIVION
template void std::_Destroy_range<FffTriSurfLabelS, std::allocator<FffTriSurfLabelS> >(FffTriSurfLabelS*, FffTriSurfLabelS*, std::allocator<FffTriSurfLabelS>&, std::_Nonscalar_ptr_iterator_tag);
#endif
// Name src: EXE.
// FUNCTION PC1.2.1 0x005573D0 XB1.2.1 0x822AE648 PC1.2 0x00557900 PC1.1 - PC1.0 - XB1.0 ?.
#ifndef VIBLIVION
template void std::_Destroy_range<FffTriDiffMorphS, std::allocator<FffTriDiffMorphS> >(FffTriDiffMorphS*, FffTriDiffMorphS*, std::allocator<FffTriDiffMorphS>&, std::_Nonscalar_ptr_iterator_tag);
#endif
// Name src: EXE.
// FUNCTION PC1.2.1 0x005570D0 XB1.2.1 0x822AE6E0 PC1.2 0x00557600 PC1.1 - PC1.0 - XB1.0 ?.
#ifndef VIBLIVION
template void std::_Destroy_range<FffTriStatMorphS, std::allocator<FffTriStatMorphS> >(FffTriStatMorphS*, FffTriStatMorphS*, std::allocator<FffTriStatMorphS>&, std::_Nonscalar_ptr_iterator_tag);
#endif
// Name src: EXE.
// FUNCTION PC1.2.1 0x00557AB0 XB1.2.1 0x822B1C78 PC1.2 0x00557FE0 PC1.1 0x0054C220 PC1.0 0x0054C7E0 XB1.0 ?.
#ifndef VIBLIVION
template class std::vector<FffTriVtxLabelS>;
#endif
// Name src: EXE.
// FUNCTION PC1.2.1 0x00557AF0 XB1.2.1 0x822B1C08 PC1.2 0x00558020 PC1.1 0x0054C270 PC1.0 0x0054C830 XB1.0 ?.
#ifndef VIBLIVION
template class std::vector<FffTriSurfLabelS>;
#endif
// Name src: EXE.
// FUNCTION PC1.2.1 0x00557B70 XB1.2.1 0x822B1B98 PC1.2 0x005580A0 PC1.1 0x0054C560 PC1.0 0x0054CB20 XB1.0 ?.
#ifndef VIBLIVION
template class std::vector<FffTriDiffMorphS>;
#endif
// FUNCTION PC1.2.1 0x00557CF0 XB1.2.1 ? PC1.2 0x00558220 PC1.1 0x0054CAA0 PC1.0 0x0054D060 XB1.0 ?.
FffTriFileDataS::~FffTriFileDataS()
{
}

// FUNCTION PC1.2.1 0x006F23C0 XB1.2.1 0x8259B968 PC1.2 0x00950010 PC1.1 0x0095A220 PC1.0 0x0095A090 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F2460 XB1.2.1 0x8259BA18 PC1.2 0x009500B0 PC1.1 0x0095A2E0 PC1.0 0x0095A150 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F24A0 XB1.2.1 0x8259BA70 PC1.2 0x009500F0 PC1.1 0x0095A320 PC1.0 0x0095A190 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F2770 XB1.2.1 0x826ABC30 PC1.2 0x009503C0 PC1.1 0x0095A500 PC1.0 0x0095A370 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F28A0 XB1.2.1 0x8259C038 PC1.2 0x009504F0 PC1.1 0x0095A650 PC1.0 0x0095A4C0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3040 XB1.2.1 0x8259C8B8 PC1.2 0x00950C90 PC1.1 0x0095AF40 PC1.0 0x0095ADB0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3080 XB1.2.1 0x8259C920 PC1.2 0x00950CD0 PC1.1 0x0095AF70 PC1.0 0x0095ADE0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F30C0 XB1.2.1 0x8259CBC0 PC1.2 0x00950D10 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3590 XB1.2.1 ? PC1.2 0x009511E0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F35C0 XB1.2.1 0x8259CDF8 PC1.2 0x00951210 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F3610 XB1.2.1 ? PC1.2 0x00951260 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Defined in Oblivion/Interface/Menus/LoadingMenu.cpp, SpeedTree and MagicCaster.cpp.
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

// Name src: EXE.
// FUNCTION PC1.2.1 0x005563E0 XB1.2.1 0x822B1E58 PC1.2 0x005568A0 PC1.1 - PC1.0 - XB1.0 ?.
#ifndef VIBLIVION
template FffTriVtxLabelS* std::_Allocate<FffTriVtxLabelS>(size_t, FffTriVtxLabelS*);
#endif
// Name src: EXE.
// FUNCTION PC1.2.1 0x00556440 XB1.2.1 0x822B1ED8 PC1.2 0x00556900 PC1.1 - PC1.0 - XB1.0 ?.
#ifndef VIBLIVION
template FffTriSurfLabelS* std::_Allocate<FffTriSurfLabelS>(size_t, FffTriSurfLabelS*);
#endif
// Name src: EXE.
// FUNCTION PC1.2.1 F0x00790B90 XB1.2.1 ? PC1.2 F0x005573C0 PC1.1 F0x00949AF0 PC1.0 F0x009498B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00556FE0 XB1.2.1 ? PC1.2 0x00557510 PC1.1 0x0054BB40 PC1.0 0x0054C110 XB1.0 ?.
#ifndef VIBLIVION
template bool std::vector<FR2Vect3TC<float>, FaceGenAlloc<FR2Vect3TC<float> > >::_Buy(size_t);
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x0054F720 XB1.2.1 0x822AF2B8 PC1.2 0x0054F860 PC1.1 0x00542E00 PC1.0 0x005434D0 XB1.0 ?.
#ifndef VIBLIVION
template size_t std::vector<FffModeGS, FaceGenAlloc<FffModeGS> >::size() const;
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x006EEEE0 XB1.2.1 0x825974D0 PC1.2 0x0094CDC0 PC1.1 0x009577E0 PC1.0 0x009575A0 XB1.0 ?.
#ifndef VIBLIVION
template void std::vector<FanLinCtlS>::resize(size_t, FanLinCtlS);
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x006EEA10 XB1.2.1 0x82596F90 PC1.2 0x0094C8F0 PC1.1 0x00956A90 PC1.0 0x00956850 XB1.0 ?.
#ifndef VIBLIVION
template std::vector<FanLinCtlS>::iterator std::vector<FanLinCtlS>::erase(std::vector<FanLinCtlS>::iterator, std::vector<FanLinCtlS>::iterator);
#endif

// Helpers _Insert_n calls, written as placeholders in UnknownFunctions.cpp.
#if _MSC_VER >= 1400 && _MSC_VER < 1500  // VS2005 STL internals
// Name src: inferred.
// FUNCTION PC1.2.1 0x006EEA70 XB1.2.1 ? PC1.2 0x0094C950 PC1.1 - PC1.0 - XB1.0 ?.
template FanLinCtlS* stdext::_Unchecked_move_backward<FanLinCtlS*, FanLinCtlS*>(FanLinCtlS*, FanLinCtlS*, FanLinCtlS*);
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x006EEBC0 XB1.2.1 0x82597170 PC1.2 0x0094CAA0 PC1.1 0x009574B0 PC1.0 0x00957270 XB1.0 ?.
#ifndef VIBLIVION
template void std::vector<FanLinCtlS>::_Insert_n(std::vector<FanLinCtlS>::iterator, size_t, const FanLinCtlS&);
#endif

// FUNCTION PC1.2.1 0x006EF4A0 XB1.2.1 ? PC1.2 0x00552540 PC1.1 0x0054BDA0 PC1.0 0x009587C0 XB1.0 ?.
#ifndef VIBLIVION
template std::vector<FanLinCtlS>::vector();
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x006EEB50 XB1.2.1 0x82597108 PC1.2 0x0094CA30 PC1.1 0x00957480 PC1.0 0x00957240 XB1.0 ?.
// FUNCTION PC1.2.1 0x006EE1C0 XB1.2.1 ? PC1.2 0x0094C0A0 PC1.1 0x00956AF0 PC1.0 0x009568B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006EEAA0 XB1.2.1 0x82597088 PC1.2 0x0094C980 PC1.1 0x00957390 PC1.0 0x00957150 XB1.0 ?.
// FUNCTION PC1.2.1 0x006EDC90 XB1.2.1 0x82596290 PC1.2 0x0094BB70 PC1.1 0x00956680 PC1.0 0x00956440 XB1.0 ?.
// FUNCTION PC1.2.1 0x0054F740 XB1.2.1 0x822AAE90 PC1.2 0x0054FA00 PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 0x006EDBD0 XB1.2.1 0x82596230 PC1.2 0x0094BAB0 PC1.1 0x009565A0 PC1.0 0x00956360 XB1.0 ?.
#ifndef VIBLIVION
template class std::vector<FanLinCtlS>;
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x006EF2F0 XB1.2.1 0x82598D78 PC1.2 0x0092C330 PC1.1 0x0054B570 PC1.0 0x00958590 XB1.0 ?.
#ifndef VIBLIVION
template void std::vector<UInt8, FaceGenAlloc<UInt8> >::_Insert_n(std::vector<UInt8, FaceGenAlloc<UInt8> >::iterator, size_t, const UInt8&);
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F1670 XB1.2.1 ? PC1.2 0x0094F2C0 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F16F0 XB1.2.1 ? PC1.2 0x0094F340 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F1BF0 XB1.2.1 0x8259AD48 PC1.2 0x0094F590 PC1.1 0x009597D0 PC1.0 0x009598F0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F1800 XB1.2.1 0x8259A848 PC1.2 0x0094F450 PC1.1 0x00959620 PC1.0 0x00959490 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F18A0 XB1.2.1 ? PC1.2 0x0094F4F0 PC1.1 0x009596F0 PC1.0 0x00959560 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x00556300 XB1.2.1 ? PC1.2 0x00556770 PC1.1 - PC1.0 - XB1.0 ?.
#ifndef VIBLIVION
template size_t std::vector<FffModeTexS>::size() const;
#endif
// Name src: EXE.
// FUNCTION PC1.2.1 0x00556320 XB1.2.1 ? PC1.2 0x00556790 PC1.1 0x00401080 PC1.0 F0x006D1500 XB1.0 ?.
#ifndef VIBLIVION
template FffModeTexS& std::vector<FffModeTexS>::operator[](size_t);
#endif

// EH handlers of the vector copy constructors above.
// Name src: EXE.
// FUNCTION PC1.2.1 0x009BC600 XB1.2.1 ? PC1.2 0x009BC4B0 PC1.1 0x0097FE50 PC1.0 0x0097FCD0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x009C8840 XB1.2.1 ? PC1.2 0x009D6210 PC1.1 0x00997FD0 PC1.0 0x00997CF0 XB1.0 ?.

// Element destructors and the destroy helpers the TRI and EGM tables instantiate.
// FUNCTION PC1.2.1 0x00556D60 XB1.2.1 ? PC1.2 0x00557210 PC1.1 0x0054B960 PC1.0 0x0054BF30 XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 0x00556F10 XB1.2.1 ? PC1.2 0x00557440 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifndef VIBLIVION
template void std::allocator<FffTriVtxLabelS>::destroy(FffTriVtxLabelS*);
#endif
// FUNCTION PC1.2.1 0x00556D90 XB1.2.1 ? PC1.2 0x00557240 PC1.1 0x0054B990 PC1.0 0x0054BF60 XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 0x00556F40 XB1.2.1 ? PC1.2 0x00557470 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifndef VIBLIVION
template void std::allocator<FffTriSurfLabelS>::destroy(FffTriSurfLabelS*);
#endif
// FUNCTION PC1.2.1 0x00556DC0 XB1.2.1 ? PC1.2 0x00557270 PC1.1 0x0054BA30 PC1.0 0x0054C030 XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 0x00556F70 XB1.2.1 ? PC1.2 0x005574A0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifndef VIBLIVION
template void std::allocator<FffTriStatMorphS>::destroy(FffTriStatMorphS*);
#endif
// FUNCTION PC1.2.1 0x00556EC0 XB1.2.1 ? PC1.2 0x00557370 PC1.1 0x0054B9E0 PC1.0 0x0054BFE0 XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 0x00557130 XB1.2.1 ? PC1.2 0x00557660 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifndef VIBLIVION
template void std::allocator<FffTriDiffMorphS>::destroy(FffTriDiffMorphS*);
#endif
// Name src: EXE.
// FUNCTION PC1.2.1 0x00557180 XB1.2.1 ? PC1.2 0x005576B0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifndef VIBLIVION
template void std::allocator<FffModeGS>::destroy(FffModeGS*);
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x005576E0 XB1.2.1 ? PC1.2 0x00557C10 PC1.1 0x0054C050 PC1.0 0x0054C610 XB1.0 ?.
#ifndef VIBLIVION
template void std::vector<FffTriVtxLabelS>::_Destroy(FffTriVtxLabelS*, FffTriVtxLabelS*);
#endif
// Name src: EXE.
// FUNCTION PC1.2.1 0x00557700 XB1.2.1 ? PC1.2 0x00557C30 PC1.1 0x0054C080 PC1.0 0x0054C640 XB1.0 ?.
#ifndef VIBLIVION
template void std::vector<FffTriSurfLabelS>::_Destroy(FffTriSurfLabelS*, FffTriSurfLabelS*);
#endif
// Name src: EXE.
// FUNCTION PC1.2.1 0x00557720 XB1.2.1 0x822B1B28 PC1.2 0x00557C50 PC1.1 0x0054C440 PC1.0 0x0054CA00 XB1.0 ?.
#ifndef VIBLIVION
template void std::vector<FffTriStatMorphS>::_Destroy(FffTriStatMorphS*, FffTriStatMorphS*);
#endif
// Name src: EXE.
// FUNCTION PC1.2.1 0x00557930 XB1.2.1 ? PC1.2 0x00557E60 PC1.1 0x0054C410 PC1.0 0x0054C9D0 XB1.0 ?.
#ifndef VIBLIVION
template void std::vector<FffTriDiffMorphS>::_Destroy(FffTriDiffMorphS*, FffTriDiffMorphS*);
#endif

#if _MSC_VER >= 1400 && _MSC_VER < 1500  // VS2005 STL internals
// Name src: EXE.
// FUNCTION PC1.2.1 0x006EF2D0 XB1.2.1 ? PC1.2 0x00929E30 PC1.1 - PC1.0 - XB1.0 ?.
#ifndef VIBLIVION
template void std::_Fill<UInt8*, UInt8>(UInt8*, UInt8*, const UInt8&);
#endif
#endif

#if _MSC_VER >= 1400 && _MSC_VER < 1500  // VS2005 STL internals
// Name src: EXE.
// FUNCTION PC1.2.1 0x006EEB90 XB1.2.1 ? PC1.2 0x0094CA70 PC1.1 - PC1.0 - XB1.0 ?.
#ifndef VIBLIVION
template FanLinCtlS* std::vector<FanLinCtlS>::_Umove<FanLinCtlS*>(FanLinCtlS*, FanLinCtlS*, FanLinCtlS*);
#endif
#endif

// 1.0/1.1 unfolded template copies.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00956520 PC1.0 0x009562E0 XB1.0 ?.

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0054B260 PC1.0 0x0054B830 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 ? PC1.0 0x0054B7A0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0054DAC0 PC1.0 0x0054E080 XB1.0 ?.

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0054C760 PC1.0 0x0054CD20 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0054C400 PC1.0 0x0054C9C0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0054C3F0 PC1.0 0x0054C9B0 XB1.0 ?.
