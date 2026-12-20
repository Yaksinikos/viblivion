// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESWorldSpace.cpp).
#include "BSShared/BSAssert.h"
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
#include "BSShader/BSShader.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSUtilities.h"
#include "BSShared/BSWindModifier.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#ifdef VIBLIVION
#include <mutex>
#endif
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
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
#include "TESShared/Package.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataGrass.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionGrassObject.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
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
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESChildCell.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESGrass.h"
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
#include "TESShared/TESRoad.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSubSpace.h"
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
#include "TESShared/TESTerrainLODManager.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "TESShared/GlobalFunc.h"

#ifdef VIBLIVION
// Guards pCellMap container operations only (leaf-level; never held across disk I/O or TESObjectCELL calls).
static std::mutex s_kCellMapMutex;
// Serializes LoadCell state (pLastLoadedWorld/Cell, loading flags, duplicate-coord creation) without blocking per-frame cell lookups.
static std::mutex s_kLoadCellMutex;

struct ScopedCellMapLock
{
    ScopedCellMapLock() { s_kCellMapMutex.lock(); }
    ~ScopedCellMapLock() { s_kCellMapMutex.unlock(); }
};

static void AppendCellMapValues(TESWorldSpaceCellMap* apCellMap, std::vector<TESObjectCELL*>& arCells)
{
    if (!apCellMap)
        return;
    void* it = apCellMap->GetFirstPos();
    while (it)
    {
        int ignore;
        TESObjectCELL* pCell = 0;
        apCellMap->GetNext(it, ignore, pCell);
        if (pCell)
            arCells.push_back(pCell);
    }
}
#endif

// Specializations defined below, declared before first use (clang).
template <> NiTPointerMap<int, TESObjectCELL*>::~NiTPointerMap();

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESWorldSpace::SetSmallWorld(bool abVal)
{
    if (abVal) cFlags |= 1; else cFlags &= ~1;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004EF1D0 XB1.2.1 ? PC1.2 0x004EF1B0 PC1.1 0x004E52A0 PC1.0 0x004E5570 XB1.0 ?.
SInt32 TESWorldSpace::GetKeyForCellCoord(SInt16 asX, SInt16 asY)
{
    int key = asX << 16;
    key |= (UInt16)asY;
    return key;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESWorldSpace::GetCellCoordForKey(UInt32 aiKey, SInt16& asOutX, SInt16& asOutY)
{
    asOutX = (SInt16)(aiKey >> 16);
    asOutY = (SInt16)aiKey;
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009E38E0 XB1.2.1 ? PC1.2 0x009E3600 PC1.1 0x009AE890 PC1.0 0x009A2D10 XB1.0 ?.
// DEST PC1.2.1 0x00A1C010 XB1.2.1 ? PC1.2 0x00A1BD30 PC1.1 0x009F2080 PC1.0 0x009E0A00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09DB0 XB1.2.1 0x82A7123C PC1.2 0x00B09DB0 PC1.1 0x00AF3D10 PC1.0 0x00ADB800 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bExternalLODDataFiles("bExternalLODDataFiles:General", true);

// INIT PC1.2.1 0x009E3960 XB1.2.1 0x829E52B0 PC1.2 0x009E3680 PC1.1 0x009AE8D0 PC1.0 0x009A2D50 XB1.0 ?.
// DEST PC1.2.1 0x00A1C040 XB1.2.1 0x82A19670 PC1.2 0x00A1BD60 PC1.1 0x009F2090 PC1.0 0x009E0A10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09DB8 XB1.2.1 ? PC1.2 0x00B09DB8 PC1.1 0x00AF3D2C PC1.0 0x00ADB808 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bCheckCellOffsetsOnInit("bCheckCellOffsetsOnInit:General", false);

template <> NiTPointerMap<TESObjectCELL*, bool>::~NiTPointerMap();

// FUNCTION PC1.2.1 0x004F1DE0 XB1.2.1 0x82231208 PC1.2 0x004F1E40 PC1.1 0x004E8300 PC1.0 0x004E8740 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F1A60 XB1.2.1 ? PC1.2 0x004F1AC0 PC1.1 0x004E54C0 PC1.0 0x004E57D0 XB1.0 ?.
const char* TESWorldSpace::GetWorldMapTextureName()
{
    if (GetParentWorld())
        return this->pParentWorld->GetTextureName();
    return GetTextureName();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F1E00 XB1.2.1 0x822313C8 PC1.2 0x004F1E60 PC1.1 0x004E7720 PC1.0 0x004E7B20 XB1.0 ?.
void TESWorldSpace::InitializeData()
{
    pParentWorld = 0;
    cFlags = 0;
    if (!IsDefaultForm())
        SetSmallWorld(true);
    ClearSharableData();
    TESForm::InitializeData();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004EEF70 XB1.2.1 0x822325C0 PC1.2 0x004EEF50 PC1.1 0x004E4DB0 PC1.0 0x004E5030 XB1.0 ?.
bool TESWorldSpace::SavesBefore(FORM* apGroupFORM)
{
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[GRUP_ID].iFormString)
    {
        switch (apGroupFORM->iFormID)
        {
        case 0:
            bretval = TESForm::SavesBefore(apGroupFORM);
            break;
        case 2:
        case 3:
            bretval = false;
            break;
        case 6:
            {
                TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(TESForm::GetFormByNumericID(apGroupFORM->flags));
                if (pcell)
                    bretval = SavesBefore(pcell);
            }
            break;
        case 1:
            {
                TESWorldSpace* pcell = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(apGroupFORM->flags));
                if (pcell)
                    bretval = SavesBefore(pcell);
            }
            break;
#if OBLIVION_VERSION < OBLIVION_1_1_425
        case 4:
        case 5:
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESWorldSpace.cpp", 810);
            break;
#endif
        case 7:
            bretval = true;
            break;
#if OBLIVION_VERSION < OBLIVION_1_1_425
        default:
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESWorldSpace.cpp", 827);
            break;
#endif
        }
    }
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF3B0 XB1.2.1 0x82231468 PC1.2 0x004EF410 PC1.1 0x004E5450 PC1.0 0x004E5760 XB1.0 ?.
const char* TESWorldSpace::GetFormEditorID()
{
    return cEditorID.c_str();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EF3C0 XB1.2.1 0x82231480 PC1.2 0x004EF420 PC1.1 0x004E6B00 PC1.0 0x004E6F00 XB1.0 ?.
bool TESWorldSpace::SetFormEditorID(const char* apEditorID)
{
    cEditorID.Set(apEditorID, 0);
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F13D0 XB1.2.1 0x82232968 PC1.2 0x004F1430 PC1.1 0x004E6E10 PC1.0 0x004E7210 XB1.0 ?.
void TESWorldSpace::Copy(TESForm* apCopy)
{
    TESWorldSpace* pCopy = dynamic_cast<TESWorldSpace*>(apCopy);
    if (!pCopy)
        return;
    CopyAllComponents(pCopy);
    cFlags = pCopy->cFlags;
    pParentWorld = pCopy->pParentWorld;
    pClimate = pCopy->GetClimate();
    pWorldWater = pCopy->GetWaterType();
    memcpy(&WorldMapData, pCopy->GetWorldMapData(), sizeof(WorldMapData));
    this->eMusicType = pCopy->eMusicType;
#ifdef VIBLIVION
    {
        ScopedCellMapLock kCellMapLock;
        pCellMap->RemoveAll();
        void* it = pCopy->pCellMap->GetFirstPos();
        while (it)
        {
            int key;
            TESObjectCELL* pCell = 0;
            pCopy->pCellMap->GetNext(it, key, pCell);
            this->pCellMap->SetAt(key, pCell);
        }
    }
#else
    pCellMap->RemoveAll();
    void* it = pCopy->pCellMap->GetFirstPos();
    while (it)
    {
        int key;
        TESObjectCELL* pCell = 0;
        pCopy->pCellMap->GetNext(it, key, pCell);
        this->pCellMap->SetAt(key, pCell);
    }
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EF740 XB1.2.1 0x822330A8 PC1.2 0x004EF7A0 PC1.1 0x004E5160 PC1.0 0x004E5420 XB1.0 ?.
bool TESWorldSpace::FindInFileFast(TESFile* apFile)
{
    if (apFile && apFile->GetMaster() && iFileOffset && apFile->SetOffset(iFileOffset)
        && apFile->GetTESForm() == formEnumString[WRLD_ID].cFormID && apFile->GetFormData()->iFormID == GetFormID())
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESWorldSpace::ClearSharableData()
{
    pClimate = 0;
    pWorldWater = 0;
    TextureName.Free();
    memset(&WorldMapData, 0, sizeof(WorldMapData));
    eMusicType = CMT_DEFAULT;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF7A0 XB1.2.1 0x82233750 PC1.2 0x004EF800 PC1.1 0x004E5460 PC1.0 0x004E5770 XB1.0 ?.
TESClimate* TESWorldSpace::GetClimate()
{
    if (GetParent())
        return GetParent()->GetClimate();
    return pClimate;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF1B0 XB1.2.1 ? PC1.2 0x004EF190 PC1.1 0x004E5280 PC1.0 0x004E5550 XB1.0 ?.
WORLD_MAP_DATA* TESWorldSpace::GetWorldMapData()
{
    if (pParentWorld)
        return this->pParentWorld->GetWorldMapData();
    return &WorldMapData;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EF270 XB1.2.1 ? PC1.2 0x004EF240 PC1.1 0x004E53D0 PC1.0 0x004E56A0 XB1.0 ?.
void TESWorldSpace::BuildTeleportDoorList(BSSimpleList<TESObjectREFR*>* apOutList)
{
    if (apOutList)
    {
        TESObjectCELL* pcell = pPersistentCell;
        if (pcell)
            pcell->BuildTeleportDoorList(apOutList);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F0D70 XB1.2.1 0x82235B40 PC1.2 0x004F0DE0 PC1.1 0x004E6890 PC1.0 0x004E6C90 XB1.0 ?.
bool TESWorldSpace::IsFormTypeChild(UInt8 aeType)
{
    if (aeType == 0x30)
        return true;
    if (aeType == 0x37)
        return true;
    if (aeType == 0x38)
        return true;
    return TESObjectCELL::IsFormTypeCellChild(aeType);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EF2B0 XB1.2.1 ? PC1.2 0x004EF280 PC1.1 0x004E5410 PC1.0 0x004E56E0 XB1.0 ?.
bool TESWorldSpace::IsFormTypeWorldChild(UInt8 aeType)
{
    if (aeType == 0x30)
        return true;
    if (aeType == 0x37)
        return true;
    if (aeType == 0x38)
        return true;
    return TESObjectCELL::IsFormTypeCellChild(aeType);
}



extern TESWaterForm* pDefaultWater;

// FUNCTION PC1.2.1 0x004F2A10 XB1.2.1 0x82231078 PC1.2 0x004F2A70 PC1.1 0x004E8120 PC1.0 0x004E8560 XB1.0 ?.
TESWorldSpace::TESWorldSpace() : FixedPersistentRefMap(37)
{
    SetFormType(WRLD_ID);
    TerrainLODManager.pWorldSpace = this;
    pCellMap = new TESWorldSpaceCellMap(37);
    pPersistentCell = 0;
    pRoad = 0;
    MinimumCoords.x = MinimumCoords.y = FLT_MAX;
    MaximumCoords.x = MaximumCoords.y = -FLT_MAX;
    OffsetMinCoords = OffsetMaxCoords = NiPoint2::ZERO;
    InitializeData();
    iDistantLODFlags = 7;
    pSubSpaceMap = 0;
    pCellFileOffsets = 0;
    iFileOffset = 0;
}

// FUNCTION PC1.2.1 0x004F0FB0 XB1.2.1 0x82231268 PC1.2 0x004F1010 PC1.1 0x004E75E0 PC1.0 0x004E79E0 XB1.0 ?.
TESWorldSpace::~TESWorldSpace()
{
    if (pLastFoundWorld == this)
        pLastFoundWorld = 0;
    ClearPersistentRefData();
    TESForm::ClearData();
    FreeSubSpaceList();
    ClearCellMap();
#ifdef VIBLIVION
    {
        ScopedCellMapLock kCellMapLock;
        if (pCellMap)
            delete this->pCellMap;
        pCellMap = 0;
    }
#else
    if (pCellMap)
        delete this->pCellMap;
    pCellMap = 0;
#endif
    if (pPersistentCell)
        delete this->pPersistentCell;
    pPersistentCell = 0;
    if (pRoad)
        delete pRoad;
    delete[] pCellFileOffsets;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESWorldSpace::AssignPersistentRefsToCells()
{
    if (pPersistentCell)
        this->pPersistentCell->AssignPersistentRefsToCellsInWorld(this);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004F1E70 XB1.2.1 0x822314B0 PC1.2 0x004F1ED0 PC1.1 0x004E7780 PC1.0 0x004E7B80 XB1.0 ?.
bool TESWorldSpace::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != WRLD_ID)
        return false;
    if (apFile->GetMaster())
    {
        UInt32 fileOffset = apFile->GetOffset();
        iFileOffset = fileOffset;
    }
    LoadForm(apFile);
    SetInitialized(0);
    for (CHUNK_ID chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case '9MAN':
            {
                NiPoint2 tmpCoords;
                apFile->GetChunkData(&tmpCoords, 8);
                MaximumCoords.x = (MaximumCoords.x > tmpCoords.x ? MaximumCoords.x : tmpCoords.x);
                this->MaximumCoords.y = (this->MaximumCoords.y > tmpCoords.y ? this->MaximumCoords.y : tmpCoords.y);
                if (apFile->GetMaster())
                    OffsetMaxCoords = tmpCoords;
            }
            break;
        case '2MAN':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                pWorldWater = (TESWaterForm*)(TESForm*)(uintptr_t)tempint;
            }
            break;
        case 'ATAD':
            LoadData(apFile, &cFlags, 1);
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'MANC':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                pClimate = (TESClimate*)(uintptr_t)tempint;
            }
            break;
        case 'MANS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                eMusicType = (CELL_MUSIC_TYPE)tempint;
            }
            break;
        case 'MANM':
            apFile->GetChunkData(&WorldMapData, 0x10);
            break;
        case 'MANW':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                pParentWorld = (TESWorldSpace*)(uintptr_t)tempint;
            }
            break;
        case '0MAN':
            {
                NiPoint2 tmpCoords;
                apFile->GetChunkData(&tmpCoords, 8);
                MinimumCoords.x = (MinimumCoords.x < tmpCoords.x ? MinimumCoords.x : tmpCoords.x);
                this->MinimumCoords.y = (this->MinimumCoords.y < tmpCoords.y ? this->MinimumCoords.y : tmpCoords.y);
                if (apFile->GetMaster())
                    OffsetMinCoords = tmpCoords;
            }
            break;
        case 'TSFO':
            {
                UInt32 size = apFile->GetChunkSize();
                if (size)
                {
                    BS_ASSERT_LINE(!(size & 3), "C:\\Projects\\tes4\\TES Shared\\TESWorldSpace.cpp", 233);
                    UInt32 ioffsetcount = size >> 2;
                    if (pCellFileOffsets)
                        delete[] this->pCellFileOffsets;
                    pCellFileOffsets = new UInt32[ioffsetcount];
                    apFile->GetChunkData(pCellFileOffsets, 0);
                }
            }
            break;

        case 'NOCI':
            TESTexture::LoadTextureChunk(this, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
#ifdef VIBLIVION
    {
        ScopedCellMapLock kCellMapLock;
        if (!pCellMap->GetCount() && !GetSmallWorld())
        {
            delete this->pCellMap;
            if (IsDefaultForm())
                pCellMap = new TESWorldSpaceCellMap(7001);
            else
                pCellMap = new TESWorldSpaceCellMap(701);
        }
    }
#else
    if (!pCellMap->GetCount() && !GetSmallWorld())
    {
        delete this->pCellMap;
        if (IsDefaultForm())
            pCellMap = new TESWorldSpaceCellMap(7001);
        else
            pCellMap = new TESWorldSpaceCellMap(701);
    }
#endif
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F1100 XB1.2.1 0x822319E8 PC1.2 0x004F1160 PC1.1 0x004E6B20 PC1.0 0x004E6F20 XB1.0 ?.
void TESWorldSpace::Save()
{
    StartForm();
    TESFullName::Save();
    UInt32 tempint = 0;
    if (GetParentWorld())
    {
        tempint = this->pParentWorld->GetFormID();
        AddChunk(WNAM_ID, &tempint, 4);
    }
    else
    {
        if (pClimate)
        {
            tempint = pClimate->GetFormID();
            AddChunk(CNAM_ID, &tempint, 4);
        }
        if (GetWaterType())
        {
            tempint = GetWaterType()->GetFormID();
            AddChunk(NAM2_ID, &tempint, 4);
        }
        TESTexture::Save(ICON_ID);
        AddChunk(MNAM_ID, &WorldMapData, sizeof(WorldMapData));
    }
    SaveData(&cFlags, 1);
    AddChunk(NAM0_ID, &MinimumCoords, sizeof(MinimumCoords));
    AddChunk(NAM9_ID, &MaximumCoords, sizeof(MaximumCoords));
    if (eMusicType)
        AddChunk(SNAM_ID, (UInt32)this->eMusicType);
    CloseForm();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F1240 XB1.2.1 0x82232720 PC1.2 0x004F12A0 PC1.1 0x004E6C60 PC1.0 0x004E7060 XB1.0 ?.
TESForm* TESWorldSpace::CreateDuplicateForm(bool abCreateEditorID, NiTPointerMap<TESForm*, TESForm*>* apCopyMap)
{
    TESWorldSpace* pdupworld = dynamic_cast<TESWorldSpace*>(TESForm::CreateDuplicateForm(abCreateEditorID, apCopyMap)); // 0x46C360
#ifdef VIBLIVION
    std::vector<TESObjectCELL*> kCells;
    {
        ScopedCellMapLock kCellMapLock;
        pdupworld->pCellMap->RemoveAll(); // 0x7C2A40
        AppendCellMapValues(this->pCellMap, kCells);
    }
    for (TESObjectCELL* pcell : kCells)
    {
        TESObjectCELL* pdupcell = dynamic_cast<TESObjectCELL*>(pcell->CreateDuplicateForm(false, apCopyMap));
        if (pdupcell)
        {
            pdupcell->SetAltered(true);
            pdupworld->AddCell(pdupcell);
        }
    }
#else
    pdupworld->pCellMap->RemoveAll(); // 0x7C2A40
    void* it = this->pCellMap->GetFirstPos();
    while (it)
    {
        int key;
        TESObjectCELL* pcell = 0;
        pCellMap->GetNext(it, key, pcell); // 0x452600
        if (pcell)
        {
            TESObjectCELL* pdupcell = dynamic_cast<TESObjectCELL*>(pcell->CreateDuplicateForm(false, apCopyMap));
            if (pdupcell)
            {
                pdupcell->SetAltered(true);
                pdupworld->AddCell(pdupcell);
            }
        }
    }
#endif
    TESObjectCELL* oldCell = pPersistentCell;
    if (oldCell)
    {
        TESObjectCELL* pdupcell = dynamic_cast<TESObjectCELL*>(oldCell->CreateDuplicateForm(false, apCopyMap));
        if (pdupcell)
        {
            pdupworld->pPersistentCell = pdupcell;
            pdupcell->SetAltered(true);
        }
    }
    pdupworld->AssignPersistentRefsToCells();
    TESRoad* proad = pRoad;
    if (proad)
    {
        TESRoad* pduproad = dynamic_cast<TESRoad*>(proad->CreateDuplicateForm(false, apCopyMap));
        if (pduproad)
        {
            if (pdupworld->pRoad)
                delete pdupworld->pRoad;
            pdupworld->pRoad = pduproad;
            pduproad->pParentWorld = pdupworld;
            pduproad->SetAltered(true);
        }
    }
    return pdupworld;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F1510 XB1.2.1 0x82232B00 PC1.2 0x004F1570 PC1.1 0x004E6F50 PC1.0 0x004E7350 XB1.0 ?.
bool TESWorldSpace::Compare(TESForm* apCompare)
{
    TESWorldSpace* pComp = dynamic_cast<TESWorldSpace*>(apCompare);
    if (!pComp)
        return true;
    else if (CompareAllComponents(pComp))
        return true;
    else
    {
        if (cFlags != pComp->cFlags)
            return true;
        if (pParentWorld != pComp->pParentWorld)
            return true;
        if (GetClimate() != pComp->GetClimate())
            return true;
        if (GetWaterType() != pComp->GetWaterType())
            return true;
        if (memcmp(&WorldMapData, &pComp->WorldMapData, sizeof(WorldMapData)))
            return true;
        bool differs = eMusicType != pComp->eMusicType;
        return differs;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EF3E0 XB1.2.1 0x822323E0 PC1.2 0x004EF440 PC1.1 0x004E4C90 PC1.0 0x004E4F10 XB1.0 ?.
bool TESWorldSpace::SavesBefore(TESForm* apForm)
{
    bool bretval = false;
    TESForm* world;
    switch (apForm->GetFormType())
    {
    case CELL_ID:
        {
            TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(apForm);
            world = pcell ? pcell->GetWorldSpace() : 0;
            if (world == this)
                bretval = true;
            else if (world)
                bretval = SavesBefore(world);
        }
        break;
    case WRLD_ID:
        if (GetFormID() < apForm->GetFormID())
            bretval = true;
        break;
    case TLOD_ID:
        {
            TESTerrainLODQuadRoot* pLOD = dynamic_cast<TESTerrainLODQuadRoot*>(apForm);
            world = pLOD ? (TESForm*)pLOD->GetWorldSpace() : 0;
            if (world == this)
                bretval = true;
            else if (world)
                bretval = SavesBefore(world);
        }
        break;
    case ROAD_ID:
        {
            TESRoad* proad = dynamic_cast<TESRoad*>(apForm);
            world = proad ? proad->GetWorldSpace() : 0;
            if (world == this)
                bretval = true;
            else if (world)
                bretval = SavesBefore(world);
        }
        break;
    case REFR_ID:
    case ACHR_ID:
    case ACRE_ID:
    case PGRD_ID:
    case LAND_ID:
        bretval = SavesBefore(dynamic_cast<TESChildCell*>(apForm)->GetSaveParentCell());
        break;
    default:
        bretval = TESForm::SavesBefore(apForm);
        break;
    }
    return bretval;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float Min(const float& a, float b)
{
    return a < b ? a : b;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float Max(const float& a, float b)
{
    return a > b ? a : b;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF7C0 XB1.2.1 0x82233780 PC1.2 0x004EF820 PC1.1 0x004E5480 PC1.0 0x004E5790 XB1.0 ?.
TESWaterForm* TESWorldSpace::GetWaterType()
{
    if (GetParentWorld())
        return GetParentWorld()->GetWaterType();
    return pWorldWater ? pWorldWater : pDefaultWater;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F2270 XB1.2.1 0x82233818 PC1.2 0x004F22D0 PC1.1 0x004E8970 PC1.0 0x004E8E30 XB1.0 ?.
bool TESWorldSpace::GetMapNameForLocation(BSStringT<char>& aMapName, NiPoint3 aWorldLoc)
// GLOBAL PC1.2.1 0x00B360C0 XB1.2.1 ? PC1.2 0x00B360C0 PC1.1 0x00AF3B9C PC1.0 0x00ADB70C XB1.0 ? `TESWorldSpace::GetMapNameForLocation'::`2'::lastMapName. Name src: OR PDB
// GLOBAL PC1.2.1 0x00B360B0 XB1.2.1 ? PC1.2 0x00B360B0 PC1.1 0x0000000C PC1.0 0x0000000C XB1.0 ? `TESWorldSpace::GetMapNameForLocation'::`2'::lastWorldLoc. Name src: OR PDB
// GLOBAL PC1.2.1 0x00B360BC XB1.2.1 ? PC1.2 0x00B360BC PC1.1 0x00AF3B98 PC1.0 0x00ADB708 XB1.0 ? `TESWorldSpace::GetMapNameForLocation'::`2'::plastWorldSpace. Name src: OR PDB
// GLOBAL PC1.2.1 0x00B360C8 XB1.2.1 ? PC1.2 0x00B360C8 PC1.1 0x00AF3BA4 PC1.0 0x00ADB714 XB1.0 ? `TESWorldSpace::GetMapNameForLocation'::`2'::$S1. Name src: inferred
{
    static BSStringT<char> lastMapName;
    static NiPoint3 lastWorldLoc;
    static TESWorldSpace* plastWorldSpace;
    if (!pDataHandler)
        return false;
    if (plastWorldSpace == this)
    {
        if (lastWorldLoc == aWorldLoc)
        {
            aMapName.Set(lastMapName.m_data, 0);
            return false;
        }
    }
    else
        lastMapName.Set("", 0);
    plastWorldSpace = this;
    static_cast<NiPoint3&>(lastWorldLoc) = aWorldLoc;
    aMapName.Set("", 0);
    TESObjectCELL* pcell = pDataHandler->GetCellFromWorldCoord(aWorldLoc.x, aWorldLoc.y, this, 0);
    if (pcell)
    {
        bool bNamed = false;
        if (pcell->GetRegionList(true))
        {
            TESRegionDataMap* pdata = pDataHandler->GetRegionDataManager()->IsRegionDataMap(
                pcell->GetRegionList(true)->GetDerivedData(REGION_DATA_MAP_ID, aWorldLoc, this));
            if (pdata)
            {
                pdata->GetMapName(aMapName);
                bNamed = true;
            }
        }
        if (!bNamed)
        {
            const char* name = pcell->GetFullName();
            aMapName.Set(name, 0);
        }
    }
    else
    {
        TESRegionList* regions = pDataHandler->GetRegionList();
        BSSimpleList<TESRegion*>* pcurrent = regions;
        TESRegionPoint regpt(aWorldLoc);
        SInt32 $TSS0 = -1;
        bool bFound = false;
        bool boverridden = false;
        while (pcurrent && pcurrent->m_item)
        {
            bFound = false;
            TESRegion* pregion = pcurrent->m_item;
            if (pregion->GetDelete() || pregion->GetWorldSpace() != this || !pregion->GetRegionPointLists() || (pregion->GetRegionPointLists()->IsEmpty()))
            {
                pcurrent = pcurrent->m_pkNext;
                continue;
            }
            TESRegionDataManager* pManager = pDataHandler->GetRegionDataManager();
            TESRegionDataMap* pdata = pManager->IsRegionDataMap(pregion->GetRegionDataList()->Find(REGION_DATA_MAP_ID));
            if (!pdata)
            {
                pcurrent = pcurrent->m_pkNext;
                continue;
            }
            for (BSSimpleList<TESRegionPointList*>* pcurrentRPL = pregion->GetRegionPointLists(); pcurrentRPL && pcurrentRPL->m_item; pcurrentRPL = pcurrentRPL->m_pkNext)
            {
                if (pcurrentRPL->m_item->IsInsideRegion(&regpt))
                {
                    bFound = true;
                    break;
                }
            }
            if (!bFound)
            {
                pcurrent = pcurrent->m_pkNext;
                continue;
            }
            if (pdata->GetOverride())
            {
                if (boverridden && pdata->GetPriority() <= $TSS0)
                {
                pcurrent = pcurrent->m_pkNext;
                continue;
                }
            }
            else
            {
                if (boverridden || pdata->GetPriority() <= $TSS0)
                {
                pcurrent = pcurrent->m_pkNext;
                continue;
                }
            }
            boverridden = pdata->GetOverride();
            $TSS0 = pdata->GetPriority();
            pdata->GetMapName(aMapName);
            pcurrent = pcurrent->m_pkNext;
        }
    }
    if (!aMapName.Length())
    {
        const char* name = TESFullName::GetFullName();
        aMapName.Set(name, 0);
    }
    if (!aMapName.Length())
        aMapName.Set(TESObjectCELL::sDefaultCellName.uValue.str, 0);
    if (!aMapName.CompareI(lastMapName.String()))
        return false;
    lastMapName.Set(aMapName.m_data, 0);
    return true;
}

#if OBLIVION_VERSION < OBLIVION_1_1_425
#endif
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EF800 XB1.2.1 0x82233CA0 PC1.2 0x004EF870 PC1.1 0x004E54E0 PC1.0 0x004E57F0 XB1.0 ?.
void TESWorldSpace::GetGrassForLocation(NiPoint2 aMinWorldLoc, NiPoint2 aMaxWorldLoc, TESGrassAreaParam* apGrassParams, UInt32 aiNumGrassParams)
{
    if (!pDataHandler || !aiNumGrassParams)
        return;
    float fxdelta = (aMaxWorldLoc.x - aMinWorldLoc.x) * 0.5f;
    float fydelta = (aMaxWorldLoc.y - aMinWorldLoc.y) * 0.5f;
    NiPoint3 center;
    center.x = (aMaxWorldLoc.x + aMinWorldLoc.x) * 0.5f;
    center.y = (aMaxWorldLoc.y + aMinWorldLoc.y) * 0.5f;
    center.z = 0.0f;
    TESObjectCELL* pcell = pDataHandler->GetCellFromWorldCoord((aMaxWorldLoc.x + aMinWorldLoc.x) * 0.5f, (aMaxWorldLoc.y + aMinWorldLoc.y) * 0.5f, this, 0);
    if (!pcell || !pcell->GetRegionList(true))
        return;
    NiPoint3 plocs[9];
    UInt32 i = 0;
    do
    {
        plocs[i].x = (i % 3) * fxdelta + aMinWorldLoc.x;
        plocs[i].y = (i / 3) * fydelta + aMinWorldLoc.y;
        plocs[i].z = 0.0f;
    } while (++i < 9);
    BS_ASSERT_LINE(IsNearlyEqual(plocs[8].x, aMaxWorldLoc.x, 0.001f) && IsNearlyEqual(plocs[8].y, aMaxWorldLoc.y, 0.001f), "C:\\Projects\\tes4\\TES Shared\\TESWorldSpace.cpp", 2076);
    TESRegionDataGrass* pdata = pDataHandler->GetRegionDataManager()->IsRegionDataGrass(
        pcell->GetRegionList(true)->GetDerivedData(REGION_DATA_GRASS_ID, center, this));
    if (!pdata)
        return;
    BSSimpleList<TESRegionGrassObject::GenGrass*>* pgenlist = new BSSimpleList<TESRegionGrassObject::GenGrass*>;
    BSSimpleList<TESRegionGrassObject*>* pcurrentObj;
    for (pcurrentObj = pdata->GetObjectList(); pcurrentObj; pcurrentObj = pcurrentObj->m_pkNext)
    {
        TESRegionGrassObject* pgrassObj = pcurrentObj->m_item;
        if (!pgrassObj)
            continue;
        TESGrass* pgrass = (TESGrass*)pgrassObj->GetObject();
        if (pgrassObj->GetParentTexture() && pgrass && pgrass->GetDensity()
            && pgrassObj->GetGenerateChance(center, this, false) != 0.0f)
        {
            TESRegionGrassObject::GenGrass* pgengrass = new TESRegionGrassObject::GenGrass;
            pgengrass->pForm = pgrassObj;
            pgengrass->fdensity = pgrass->GetDensity() / 100.0;
            pgenlist->AddHead(pgengrass);
        }
    }
    for (pcurrentObj = pdata->GetObjectList(); pcurrentObj; pcurrentObj = pcurrentObj->m_pkNext)
    {
        TESRegionGrassObject* pgrassObj = pcurrentObj->m_item;
        if (!pgrassObj)
            continue;
        TESGrass* pgrass = (TESGrass*)pgrassObj->GetObject();
        if (!pgrassObj->GetParentTexture() && pgrass && pgrass->GetDensity()
            && pgrassObj->GetGenerateChance(center, this, false) != 0.0f)
        {
            TESRegionGrassObject::GenGrass* pgengrass = new TESRegionGrassObject::GenGrass;
            pgengrass->pForm = pgrassObj;
            pgengrass->fdensity = pgrass->GetDensity() / 100.0;
            pgenlist->AddHead(pgengrass);
        }
    }
    if (pgenlist && (!pgenlist->IsEmpty()))
    {
        TESRegionGrassObject** pgrassArray = new TESRegionGrassObject*[aiNumGrassParams];
        memset(pgrassArray, 0, aiNumGrassParams * sizeof(*pgrassArray));
        BSSimpleList<TESRegionGrassObject::GenGrass*>* pcurrentGen = pgenlist;
        for (UInt32 i = 0; i < aiNumGrassParams; i++)
        {
            TESGrassAreaParam* sample = &apGrassParams[i];
            for (UInt32 k = 0; k < 9; k++)
                sample->pfDensity[k] = 0.0f;
            if (sample->kGrassParam.pcGeomFilename)
                delete sample->kGrassParam.pcGeomFilename;
            sample->kGrassParam.pcGeomFilename = 0;
            if (!pcurrentGen)
                continue;
            TESRegionGrassObject::GenGrass* pgengrass = pcurrentGen->m_item;
            while (!pgengrass)
            {
                pcurrentGen = pcurrentGen->m_pkNext;
                if (!pcurrentGen)
                    break;
                pgengrass = pcurrentGen->m_item;
            }
            if (!pgengrass)
                continue;
            TESRegionGrassObject* pgrassObj = pgengrass->pForm;
            BS_ASSERT_LINE(pgrassObj, "C:\\Projects\\tes4\\TES Shared\\TESWorldSpace.cpp", 2147);
            TESGrass* pgrass = (TESGrass*)pgrassObj->GetObject();
#if OBLIVION_VERSION < OBLIVION_1_1_425
            BS_ASSERT_LINE(pgrass && pgrass->GetModel(), "C:\\Projects\\tes4\\TES Shared\\TESWorldSpace.cpp", 2150);
#else
            if (pgrass)
                pgrass->GetModel();
#endif
            pgrassArray[i] = pgrassObj;
            if (sample->kGrassParam.pcGeomFilename)
                delete sample->kGrassParam.pcGeomFilename;
            sample->kGrassParam.pcGeomFilename = new char[MAX_PATH];
            sprintf(sample->kGrassParam.pcGeomFilename, "data/meshes/%s", pgrass->GetModel());
            sample->kGrassParam.iGrassID = pgrass->GetFormID();
            sample->kGrassParam.fPositionRange = pgrass->GetPositionRange();
            sample->kGrassParam.fHeightRange = pgrass->GetHeightRange();
            sample->kGrassParam.fColorRange = pgrass->GetColorRange();
            sample->kGrassParam.fWavePeriod = pgrass->GetWavePeriod();
            sample->kGrassParam.bVertexLighting = pgrass->GetVertexLighting();
            sample->kGrassParam.bUniformScaing = pgrass->GetUniformScaling();
            sample->kGrassParam.bFitToSlope = pgrass->GetFitToSlope();
            sample->kGrassParam.fWaveOffsetRange = TESGrass::fWaveOffsetRange.uValue.f;
            pcurrentGen = pcurrentGen->m_pkNext;
        }
        for (UInt32 k = 0; k < 9; k++)
        {
            for (UInt32 i = 0; i < aiNumGrassParams; i++)
            {
                if (pgrassArray[i] && apGrassParams[i].kGrassParam.iGrassID)
                {
                    BS_ASSERT_LINE(pgrassArray[i]->GetObject() && ((TESGrass*)pgrassArray[i]->GetObject())->GetFormID() == apGrassParams[i].kGrassParam.iGrassID, "C:\\Projects\\tes4\\TES Shared\\TESWorldSpace.cpp", 2176);
                    apGrassParams[i].pfDensity[k] = pgrassArray[i]->GetGenerateChance(plocs[k], this, true);
                }
            }
        }
        delete pgrassArray;
        pcurrentGen = pgenlist;
        while (pcurrentGen && pcurrentGen->m_item)
        {
            TESRegionGrassObject::GenGrass* pItem = pcurrentGen->m_item;
            pcurrentGen = pcurrentGen->m_pkNext;
            delete pItem;
        }
        pgenlist->RemoveAll();
    }
    delete pgenlist;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004EEEF0 XB1.2.1 0x82231B78 PC1.2 0x004EEED0 PC1.1 0x004E4C10 PC1.0 0x004E4E90 XB1.0 ?.
SInt32 TESWorldSpace::GetIndexForCellCoord(SInt32 aiX, SInt32 aiY)
{
    SInt32 iminX = (SInt32)OffsetMinCoords.x >> 12;
    SInt32 iminY = (SInt32)this->OffsetMinCoords.y >> 12;
    SInt32 imaxX = (SInt32)OffsetMaxCoords.x >> 12;
    if (aiX <= imaxX && aiX >= iminX)
    {
        SInt32 imaxY = (SInt32)this->OffsetMaxCoords.y >> 12;
        if (aiY <= imaxY && aiY >= iminY)
            return (imaxX - iminX + 1) * (aiY - iminY) - iminX + aiX;
    }
    return -1;
}

// Name src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 0x004F0030 XB1.2.1 0x822346A0 PC1.2 0x004F00A0 PC1.1 0x004E5C90 PC1.0 0x004E6050 XB1.0 ?.
void TESWorldSpace::ClearCellMap()
{
#ifdef VIBLIVION
    // Snapshot and clear pCellMap under CellMapLock, then delete cells outside the lock
    // so ~TESObjectCELL / ~TESForm never nests CellMapLock -> AllFormsLock.
    std::vector<TESObjectCELL*> kCells;
    {
        ScopedCellMapLock kCellMapLock;
        if (!((UInt8)(iFormFlags >> 14) & 1))
            AppendCellMapValues(this->pCellMap, kCells);
        pCellMap->RemoveAll();
    }
    for (TESObjectCELL* pCell : kCells)
        delete pCell;
#else
    if (!((UInt8)(iFormFlags >> 14) & 1))
    {
        void* it = pCellMap->GetFirstPos();
        while (it)
        {
            int ignore;
            TESObjectCELL* pCell = 0;
            this->pCellMap->GetNext(it, ignore, pCell);
            if (pCell)
                delete pCell;
        }
    }
    pCellMap->RemoveAll();
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F2C10 XB1.2.1 0x82231C20 PC1.2 0x004F2C70 PC1.1 0x004E8320 PC1.0 0x004E8760 XB1.0 ?.
void TESWorldSpace::InitItem()
{
    if (!GetInitialized())
    {
        UInt32 tempint;
        tempint = (UInt32)(uintptr_t)pClimate;
        if (tempint)
        {
            AddCompileIndex(tempint, GetFile(-1));
            TESClimate* pclim = dynamic_cast<TESClimate*>(TESForm::GetFormByNumericID(tempint));
            if (!pclim)
            {
                if (GetFormEditorIDLength())
                    Warning("Unable to find climate (%08X) on owner worldspace \"%s\".", tempint, GetFormEditorID());
                else
                    Warning("Unable to find climate (%08X) on owner worldspace (%08X).", tempint, GetFormID());
            }
            pClimate = pclim;
        }
        tempint = (UInt32)(uintptr_t)pWorldWater;
        if (tempint)
        {
            AddCompileIndex(tempint, GetFile(-1));
            TESWaterForm* pclim = dynamic_cast<TESWaterForm*>(TESForm::GetFormByNumericID(tempint));
            if (!pclim)
            {
                if (GetFormEditorIDLength())
                    Warning("Unable to find water type (%08X) on owner worldspace \"%s\".", tempint, GetFormEditorID());
                else
                    Warning("Unable to find water type (%08X) on owner worldspace (%08X).", tempint, GetFormID());
            }
            pWorldWater = pclim;
        }
        tempint = (UInt32)(uintptr_t)pParentWorld;
        if (tempint)
        {
            AddCompileIndex(tempint, GetFile(-1));
            TESWorldSpace* pclim = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(tempint));
            if (!pclim)
            {
                if (GetFormEditorIDLength())
                    Warning("Unable to find landscape world (%08X) on owner worldspace \"%s\".", tempint, GetFormEditorID());
                else
                    Warning("Unable to find landscape world (%08X) on owner worldspace (%08X).", tempint, GetFormID());
            }
            pParentWorld = pclim;
        }
        SetInitialized(1);
    }
#ifdef VIBLIVION
    std::vector<TESObjectCELL*> kCells;
    {
        ScopedCellMapLock kCellMapLock;
        AppendCellMapValues(this->pCellMap, kCells);
    }
    for (TESObjectCELL* pCell : kCells)
        pCell->InitItem();
#else
    void* it = pCellMap->GetFirstPos();
    while (it)
    {
        int key;
        TESObjectCELL* pCell = 0;
        this->pCellMap->GetNext(it, key, pCell);
        if (pCell)
            pCell->InitItem();
    }
#endif
    if (pPersistentCell)
        this->pPersistentCell->InitItem();
    if (!pCellFileOffsets)
    {
        TESFile* pmasterFile = GetFile(0);
        if (pmasterFile)
            pmasterFile = pmasterFile->GetThreadSafeFile();
        if (pmasterFile && pmasterFile->GetMaster() && pmasterFile->FindForm(this))
        {
            UInt32 iwidth = ((SInt32)MaximumCoords.x >> 12) - ((SInt32)MinimumCoords.x >> 12) + 1;
            UInt32 iheight = ((SInt32)this->MaximumCoords.y >> 12) - ((SInt32)this->MinimumCoords.y >> 12) + 1;
            if (iwidth < 1000 && iheight < 1000)
            {
                Warning("Offset collection for worldspace '%s' (%08X) is not optimal.", GetFormEditorID(), GetFormID());
                UInt32* ptempCellFileOffsets = new UInt32[iwidth * iheight];
                memset(ptempCellFileOffsets, 0, iwidth * iheight * 4);
                pmasterFile->NextForm(true);
                FORM* pFORM = pmasterFile->GetFormData();
                bool finished = false;
                {
                    while (pFORM && !finished)
                    {
                        if (pFORM->form == formEnumString[GRUP_ID].iFormString)
                        {
                            bool enter = true;
                            finished = true;
                            switch (pFORM->iFormID)
                            {
                            case 1: case 4: case 5:
                                enter = false;
                            case 6: case 8: case 9: case 10:
                                finished = false;
                                if (enter)
                                    pmasterFile->NextGroup();
                                else
                                    pmasterFile->NextForm(true);
                                break;
                            }
                        }
                        else if (pFORM->form == formEnumString[CELL_ID].iFormString)
                        {
                            EXTERIOR_DATA coorddata;
                            if (!(pFORM->flags & 0x400))
                            {
                                bool found = false;
                                for (UInt32 type = pmasterFile->GetTESChunk(); type && !found; type = pmasterFile->GetTESChunk())
                                {
                                    if (type == 'CLCX')
                                    {
                                        pmasterFile->GetChunkData(&coorddata, 8);
                                        found = true;
                                        pmasterFile->TESRewindChunk();
                                    }
                                    if (!pmasterFile->NextChunk())
                                        break;
                                }
                                SInt32 iindex = GetIndexForCellCoord(coorddata.iCellX, coorddata.iCellY);
                                if (iindex != -1)
                                {
                                    BS_ASSERT_LINE(iindex >= 0, "C:\\Projects\\tes4\\TES Shared\\TESWorldSpace.cpp", 627);
                                    BS_ASSERT_LINE(iindex < (SInt32)(iwidth * iheight), "C:\\Projects\\tes4\\TES Shared\\TESWorldSpace.cpp", 628);
                                    BS_ASSERT_LINE(!ptempCellFileOffsets[iindex], "C:\\Projects\\tes4\\TES Shared\\TESWorldSpace.cpp", 629);
                                    ptempCellFileOffsets[iindex] = pmasterFile->GetOffset() - (UInt32)iFileOffset;
                                }
                            }
                            pmasterFile->NextForm(true);
                        }
                        else if (pFORM->form == formEnumString[TLOD_ID].iFormString)
                            pmasterFile->NextForm(true);
                        else if (pFORM->form == formEnumString[ROAD_ID].iFormString)
                            pmasterFile->NextForm(true);
                        else
                            finished = true;
                    }
                }
                this->pCellFileOffsets = ptempCellFileOffsets;
            }
        }
    }
    else if (bCheckCellOffsetsOnInit.uValue.b)
    {
        SInt32 iminX = (SInt32)GetMinimumXCoord() >> 12;
        SInt32 iminY = (SInt32)GetMinimumYCoord() >> 12;
        SInt32 imaxX = (SInt32)GetMaximumXCoord() >> 12;
        SInt32 imaxY = (SInt32)GetMaximumYCoord() >> 12;
        TESFile* pmasterFile = GetFile(0);
        if (pmasterFile)
            pmasterFile = pmasterFile->GetThreadSafeFile();
        if (pmasterFile && pmasterFile->GetMaster())
        {
            for (SInt32 ix = iminX; ix <= imaxX; ix++)
            {
                for (SInt32 iy = iminY; iy <= imaxY; iy++)
                {
                    SInt32 iindex = GetIndexForCellCoord(ix, iy);
#if OBLIVION_VERSION < OBLIVION_1_1_425
                    if (iindex < 0)
                    {
                        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESWorldSpace.cpp", 677);
                        continue;
                    }
                    if (!pCellFileOffsets[iindex])
                        continue;
#else
                    if (iindex < 0 || !pCellFileOffsets[iindex])
                        continue;
#endif
                    UInt32 ioffset = this->iFileOffset + pCellFileOffsets[iindex];
                    pmasterFile->SetOffset(ioffset);
                    TESObjectCELL* pCell = new TESObjectCELL;
                    pCell->SetInterior(false);
                    pCell->CreateCellData();
                    if (!TESDataHandler::LoadForm(pCell, pmasterFile) || pCell->GetDataX() != ix || pCell->GetDataY() != iy)
                        Warning("Failed to find cell (%i, %i) in world '%s' (%08X).", ix, iy, GetFormEditorID(), GetFormID());
                    ReleaseCell(pCell);
                    if (pCell)
                        delete pCell;
                }
            }
        }
    }
    LoadWhichCellsHaveLODFromExternalFile();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF160 XB1.2.1 ? PC1.2 0x004EF140 PC1.1 0x004E5240 PC1.0 0x004E5510 XB1.0 ?.
bool TESWorldSpace::GetHasBorderRegion()
{
    return (cFlags & 8) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EF170 XB1.2.1 ? PC1.2 0x004EF150 PC1.1 0x004E5250 PC1.0 0x004E5520 XB1.0 ?.
void TESWorldSpace::SetHasBorderRegion(bool abVal)
{
    if (abVal)
        cFlags |= 8;
    else
        cFlags &= ~8;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF190 XB1.2.1 ? PC1.2 0x004EF170 PC1.1 0x004E5270 PC1.0 0x004E5540 XB1.0 ?.
bool TESWorldSpace::GetNoLODWater()
{
    return (cFlags & 0x10) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EFEF0 XB1.2.1 0x82234508 PC1.2 0x004EFF60 PC1.1 0x004E5B50 PC1.0 0x004E5F10 XB1.0 ?.
bool TESWorldSpace::AddCell(TESObjectCELL* apCell)
{
    if (!apCell || apCell->GetInterior())
        return false;
    if (apCell->TESForm::GetQuestObject())
    {
        if (pPersistentCell)
            return false;
        this->pPersistentCell = apCell;
    }
    else
    {
#ifdef VIBLIVION
        ScopedCellMapLock kCellMapLock;
#endif
        int key = GetKeyForCellCoord(apCell->GetDataX(), apCell->GetDataY());
        TESObjectCELL* ignore;
        if (pCellMap->GetAt(key, ignore))
        {
            TESForm* other = ignore;
            UInt32 otherID = other->GetFormID();
            Warning("Cell (%08X) %s already exists at coord (%i, %i ).", otherID,
                other->GetFormEditorID(), apCell->GetDataX(), apCell->GetDataY());
            return false;
        }
        this->pCellMap->SetAt(key, apCell);
    }
    apCell->SetWorldSpace(this);
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EFFC0 XB1.2.1 0x822345E8 PC1.2 0x004F0030 PC1.1 0x004E5C20 PC1.0 0x004E5FE0 XB1.0 ?.
void TESWorldSpace::ReleaseCell(TESObjectCELL* apCell)
{
    if (apCell && !apCell->GetInterior())
    {
#ifdef VIBLIVION
        ScopedCellMapLock kCellMapLock;
#endif
        int key = GetKeyForCellCoord(apCell->GetDataX(), apCell->GetDataY());
        TESObjectCELL* pmappedcell;
        if (pCellMap->GetAt(key, pmappedcell) && apCell == pmappedcell)
        {
            this->pCellMap->RemoveAt(key);
            apCell->SetWorldSpace(0);
        }
    }
}

// INIT PC1.2.1 0x009E3940 XB1.2.1 0x829E5278 PC1.2 0x009E3660 PC1.1 0x009AE8B0 PC1.0 0x009A2D30 XB1.0 ?.
// DEST PC1.2.1 0x00A1C000 XB1.2.1 0x82A19668 PC1.2 0x00A1BD20 PC1.1 0x009F2070 PC1.0 0x009E09F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36100 XB1.2.1 0x82AF2300 PC1.2 0x00B36100 PC1.1 0x00AF3C80 PC1.0 0x00ADB780 XB1.0 ?. Name src: OR PDB
BSCriticalSection TESWorldSpace::PersistentDataCritSection;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F02B0 XB1.2.1 0x82234AE0 PC1.2 0x004F0320 PC1.1 0x004E5EB0 PC1.0 0x004E6270 XB1.0 ?.
void TESWorldSpace::ClearPersistentRefData()
{
    TESWorldSpace::PersistentDataCritSection.Enter("na");
    MobilePersistentRefList.RemoveAll();
    {
        void* iter = FixedPersistentRefMap.GetFirstPos();
        while (iter)
        {
            UInt32 iignore;
            BSSimpleList<TESObjectREFR*>* val = 0;
            FixedPersistentRefMap.GetNext(iter, iignore, val);
            BSSimpleList<TESObjectREFR*>* preflist = val;
            if (preflist)
            {
                preflist->RemoveAll();
                delete preflist;
            }
        }
    }
    FixedPersistentRefMap.RemoveAll();
    TESWorldSpace::PersistentDataCritSection.Leave();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F04D0 XB1.2.1 0x82235050 PC1.2 0x004F0540 PC1.1 0x004E60B0 PC1.0 0x004E64B0 XB1.0 ?.
void TESWorldSpace::FreeSubSpaceList()
{
    if (!pSubSpaceMap)
        return;
    void* pos = pSubSpaceMap->GetFirstPos();
    while (pos)
    {
        UInt32 key;
        BSSimpleList<TESObjectREFR*>* val = 0;
        pSubSpaceMap->GetNext(pos, key, val);
        BSSimpleList<TESObjectREFR*>* list = val;
        if (list)
        {
            list->RemoveAll();
            delete list;
        }
    }
    pSubSpaceMap->RemoveAll();
    if (pSubSpaceMap)
        delete pSubSpaceMap;
    pSubSpaceMap = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F03D0 XB1.2.1 ? PC1.2 0x004F0440 PC1.1 0x004E5FB0 PC1.0 0x004E6370 XB1.0 ?.
void TESWorldSpace::RemovePersistentRef(TESObjectREFR* apRef)
{
    if (apRef)
    {
        TESObjectCELL* poldcell = pPersistentCell;
        if (poldcell)
            poldcell->RemoveReference(apRef);
    }
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EF520 XB1.2.1 0x82232C88 PC1.2 0x004EF580 PC1.1 0x004E4E70 PC1.0 0x004E5110 XB1.0 ?.
bool TESWorldSpace::FindCellInFile(TESFile* apFile, SInt32 aiX, SInt32 aiY)
{
    if (apFile && apFile->GetMaster())
    {
        if (pCellFileOffsets)
        {
            SInt32 iindex = GetIndexForCellCoord(aiX, aiY);
            if (iindex != -1 && pCellFileOffsets[iindex])
            {
                apFile->SetOffset(iFileOffset + pCellFileOffsets[iindex]);
                return true;
            }
            return false;
        }
    }
    bool bretval = false;
    UInt32 iblockkey = TESObjectCELL::CalcExtGroupBlockKey(aiX, aiY);
    UInt32 isubblockkey = TESObjectCELL::CalcExtGroupSubBlockKey(aiX, aiY);
    if (apFile && apFile->FindForm(this))
    {
        apFile->NextForm(true);
        FORM* pFORM = apFile->GetFormData();
        bool bquit = false;
        {
            while (pFORM && !bquit)
            {
                if (pFORM->form == formEnumString[GRUP_ID].iFormString)
                {
                    bool bskipgroup = true;
                    bquit = true;
                    switch (pFORM->iFormID)
                    {
                    case 1:
                        bskipgroup = false;
                    case 4:
                        if (iblockkey == pFORM->flags)
                            bskipgroup = false;
                    case 5:
                        if (isubblockkey == pFORM->flags)
                            bskipgroup = false;
                    case 6: case 8: case 9: case 10:
                        bquit = false;
                        if (bskipgroup)
                            apFile->NextGroup();
                        else
                            apFile->NextForm(true);
                        break;
                    }
                }
                else if (pFORM->form == formEnumString[CELL_ID].iFormString)
                {
                    EXTERIOR_DATA coorddata;
                    if (pFORM->flags & 0x400)
                        coorddata.iCellX = 0x7FFFFFFF;
                    else
                    {
                        bool bmoveon = false;
                        for (UInt32 chunk = apFile->GetTESChunk(); chunk && !bmoveon; chunk = apFile->GetTESChunk())
                        {
                            if (chunk == 'CLCX')
                            {
                                apFile->GetChunkData(&coorddata, 8);
                                bmoveon = true;
                            }
                            if (!apFile->NextChunk())
                                break;
                        }
                    }
                    if (coorddata.iCellX == aiX && coorddata.iCellY == aiY)
                    {
                        bretval = true;
                        bquit = true;
                        apFile->TESRewindChunk();
                    }
                    else
                        apFile->NextForm(true);
                }
                else if (pFORM->form == formEnumString[TLOD_ID].iFormString)
                    apFile->NextForm(true);
                else if (pFORM->form == formEnumString[ROAD_ID].iFormString)
                    apFile->NextForm(true);
                else
                    bquit = true;
            }
        }
    }
    return bretval;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004EF030 XB1.2.1 0x82232FB0 PC1.2 0x004EF010 PC1.1 0x004E50A0 PC1.0 0x004E5340 XB1.0 ?.
void TESWorldSpace::AdjustCellOffsets(SInt32 aiDelta)
{
    if (!pCellFileOffsets || !aiDelta)
        return;
    SInt32 iminY = (SInt32)OffsetMinCoords.y >> 12;
    SInt32 imaxX = (SInt32)OffsetMaxCoords.x >> 12;
    SInt32 imaxY = (SInt32)this->OffsetMaxCoords.y >> 12;
    SInt32 iminX = (SInt32)this->OffsetMinCoords.x >> 12;
    for (SInt32 ix = iminX; ix <= imaxX; ix++)
    {
        for (SInt32 iy = iminY; iy <= imaxY; iy++)
        {
            SInt32 iindex = GetIndexForCellCoord(ix, iy);
            if (iindex < 0)
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESWorldSpace.cpp", 1195);
            else if (this->pCellFileOffsets[iindex])
                pCellFileOffsets[iindex] += aiDelta;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF0F0 XB1.2.1 ? PC1.2 0x004EF0D0 PC1.1 0x004E51C0 PC1.0 0x004E5480 XB1.0 ?.
CELL_MUSIC_TYPE TESWorldSpace::GetMusicType()
{
    return eMusicType;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EF100 XB1.2.1 ? PC1.2 0x004EF0E0 PC1.1 0x004E51E0 PC1.0 0x004E54A0 XB1.0 ?.
void TESWorldSpace::SetRoad(TESRoad* apRoad)
{
    if (pRoad)
        delete pRoad;
    pRoad = apRoad;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF130 XB1.2.1 ? PC1.2 0x004EF110 PC1.1 0x004E5210 PC1.0 0x004E54D0 XB1.0 ?.
bool TESWorldSpace::GetSmallWorld()
{
    return (cFlags & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF140 XB1.2.1 ? PC1.2 0x004EF120 PC1.1 0x004E5220 PC1.0 0x004E54E0 XB1.0 ?.
bool TESWorldSpace::CantTravelFrom()
{
    return (cFlags & 2) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF150 XB1.2.1 ? PC1.2 0x004EF130 PC1.1 0x004E5230 PC1.0 0x004E5500 XB1.0 ?.
bool TESWorldSpace::GetOblivion()
{
    return (cFlags & 4) ? true : false;
}

// Packs a world position into a cell map key.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004EFE40 XB1.2.1 ? PC1.2 0x004EFEB0 PC1.1 0x004E52B0 PC1.0 0x004E5580 XB1.0 ?.
SInt32 TESWorldSpace::GetKeyForWorldCoord(const NiPoint3& aCoord)
{
    SInt32 icellx = FastFloatToInt(aCoord.x);
    SInt32 icelly = FastFloatToInt(aCoord.y);
    return GetKeyForCellCoord(icellx >> 12, icelly >> 12);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF1F0 XB1.2.1 0x82234BD0 PC1.2 0x004EF1C0 PC1.1 0x004E5350 PC1.0 0x004E5620 XB1.0 ?.
TESObjectCELL* TESWorldSpace::CreatePersistentCell()
{
    if (!pPersistentCell)
    {
        this->pPersistentCell = new TESObjectCELL;
        pPersistentCell->SetLoadingTempData(true);
        pPersistentCell->CreateCellData();
    }
    return pPersistentCell;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F1A80 XB1.2.1 0x82234428 PC1.2 0x004F1AE0 PC1.1 0x004E7430 PC1.0 0x004E7830 XB1.0 ?.
TESObjectCELL* TESWorldSpace::GetCellFromWorldCoord(const NiPoint3& aCoord)
{
    SInt32 icellx = FastFloatToInt(aCoord.x);
    SInt32 icelly = FastFloatToInt(aCoord.y);
    return GetCellFromCellCoord(icellx >> 12, icelly >> 12);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004EFE80 XB1.2.1 0x82234498 PC1.2 0x004EFEF0 PC1.1 0x004E5AD0 PC1.0 0x004E5E90 XB1.0 ?.
TESObjectCELL* TESWorldSpace::GetCellFromCellCoord(SInt32 aiX, SInt32 aiY)
{
    if (aiX > 0x7FFF || aiY > 0x7FFF || aiX < -0x8000 || aiY < -0x8000)
    {
        Warning("Trying to get exterior cell for invalid cell coordinate. Values must be between %i and %i.", -0x8000, 0x7FFF);
        return 0;
    }
    TESObjectCELL* pCell = 0;
#ifdef VIBLIVION
    ScopedCellMapLock kCellMapLock;
#endif
    if (pCellMap->GetAt(GetKeyForCellCoord(aiX, aiY), pCell))
        return pCell;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESWorldSpace::AddMapMarkersToList(BSSimpleList<TESObjectREFR*>* apList)
{
    if (apList && pPersistentCell)
        this->pPersistentCell->AddMapMarkersToList(apList);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F0120 XB1.2.1 0x82234868 PC1.2 0x004F0190 PC1.1 0x004E5D20 PC1.0 0x004E60E0 XB1.0 ?.
void TESWorldSpace::AddToPersistentRefData(TESObjectREFR* apRef)
{
    if (apRef && !apRef->GetTemporary())
    {
        TESWorldSpace::PersistentDataCritSection.Enter("na");
        if (!TESWorldSpace::IsFixedRef(apRef))
        {
            MobilePersistentRefList.AddHead(apRef);
        }
        else
        {
            UInt32 key = TESWorldSpace::GetKeyForWorldCoord(apRef->GetLocationOnReference());
            BSSimpleList<TESObjectREFR*>* preflist = 0;
            FixedPersistentRefMap.GetAt(key, preflist);
            if (!preflist)
            {
                preflist = new BSSimpleList<TESObjectREFR*>;
                FixedPersistentRefMap.SetAt(key, preflist);
            }
            preflist->AddHead(apRef);
        }
        TESWorldSpace::PersistentDataCritSection.Leave();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F01F0 XB1.2.1 0x82234998 PC1.2 0x004F0260 PC1.1 0x004E5DF0 PC1.0 0x004E61B0 XB1.0 ?.
void TESWorldSpace::RemoveFromPersistentRefData(TESObjectREFR* apRef)
{
    if (apRef && !apRef->GetTemporary())
    {
        TESWorldSpace::PersistentDataCritSection.Enter("na");
#ifdef VIBLIVION
        // A reference whose base form belongs to a mod that is no longer loaded reads as mobile here, even when it
        // was filed as fixed while that base form still existed, so the fixed map is searched too. The removal
        // that needs the search happens while the reference is still alive, as its previous cell hands it over:
        // a save load takes it out of the save parent it no longer shares, and an add takes it out of the cell it
        // came from before re-parenting it. The worldspace owns its map in both cases, and an entry left behind
        // hands the next cell that reads that grid a deleted pointer. Data teardown is the case this call does
        // not cover: that path skips it, and ClearPersistentRefData drops the whole map with the worldspace.
        // Searching costs nothing when the map does not hold the reference, which is the case for a reference that
        // was only ever mobile.
        bool bFixed = TESWorldSpace::IsFixedRef(apRef);
        bool bSearchFixedMap = bFixed || !apRef->GetObjectReference();
        if (!bFixed)
#else
        if (!TESWorldSpace::IsFixedRef(apRef))
#endif
        {
            MobilePersistentRefList.Remove(apRef);
        }
#ifdef VIBLIVION
        if (bSearchFixedMap)
#else
        else
#endif
        {
            UInt32 key = TESWorldSpace::GetKeyForWorldCoord(apRef->GetLocationOnReference());
            BSSimpleList<TESObjectREFR*>* preflist = 0;
            FixedPersistentRefMap.GetAt(key, preflist);
            BSSimpleList<TESObjectREFR*>* list = preflist;
#ifdef VIBLIVION
            // The map is keyed by the cell the reference was in when it was added. Script moves (MoveTo,
            // PositionCell, PositionWorld) set the new position before they take the reference out of its old
            // world, so the key computed here can be the new cell's. The old entry then stayed behind, and the old
            // cell claimed the reference again whenever it loaded: a reference parented in one worldspace but owned
            // by another one's persistent cell. Fall back to finding the entry wherever it is.
            if (!list || !list->IsInList(apRef))
            {
                void* it = FixedPersistentRefMap.GetFirstPos();
                while (it)
                {
                    UInt32 uiKey = 0;
                    BSSimpleList<TESObjectREFR*>* pkList = 0;
                    FixedPersistentRefMap.GetNext(it, uiKey, pkList);
                    if (pkList && pkList->IsInList(apRef))
                    {
                        key = uiKey;
                        list = pkList;
                        break;
                    }
                }
            }
#endif
            if (list)
            {
                list->Remove(apRef);
                if (list->IsEmpty())
                {
                    ::operator delete(list);
                    FixedPersistentRefMap.RemoveAt(key);
                }
            }
        }
        TESWorldSpace::PersistentDataCritSection.Leave();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F03A0 XB1.2.1 0x82234BD0 PC1.2 0x004F0410 PC1.1 0x004E5F80 PC1.0 0x004E6340 XB1.0 ?.
void TESWorldSpace::AddPersistentRef(TESObjectREFR* apRef)
{
    if (apRef)
    {
        if (!apRef->GetTemporary())
        {
            TESObjectCELL* cell = CreatePersistentCell();
            cell->AddReference(apRef);
        }
    }
}

// Whether references of the base form are kept in the persistent cell grid.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004F00C0 XB1.2.1 0x82234778 PC1.2 0x004F0130 PC1.1 0x004E52F0 PC1.0 0x004E55C0 XB1.0 ?.
bool TESWorldSpace::IsFixedRef(TESObjectREFR* apRef)
{
    bool result = false;
    if (apRef)
    {
#ifdef VIBLIVION
        // The base form of a reference comes from the mod that declares it. When that mod is missing, or is not
        // one of the files that were loaded, there is no form to read a type from: answer that it is not a fixed
        // reference, instead of faulting here. TESObjectCELL::AddReference refuses a reference with no base form,
        // so this only reports the state for one never filed, and the fixed-map search in
        // TESWorldSpace::RemoveFromPersistentRefData is what takes out a reference filed before the form was lost.
        // TESObjectREFR::Load named the reference when it lost the base form, and by the time a removal comes
        // through here the reference is on its way out, so repeating that would only bury the report.
        if (!apRef->GetObjectReference())
            return false;
#endif
        switch (apRef->GetObjectReference()->GetFormType())
        {
        case SOUN_ID:
        case ACTI_ID:
        case CONT_ID:
        case DOOR_ID:
        case STAT_ID:
        case TREE_ID:
        case FLOR_ID:
        case FURN_ID:
        case LVLC_ID:
        case SBSP_ID:
            result = true;
            break;
        }
    }
    return result;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F0620 XB1.2.1 0x822351E0 PC1.2 0x004F0690 PC1.1 0x004E6200 PC1.0 0x004E6600 XB1.0 ?.
BSSimpleList<TESObjectREFR*>* TESWorldSpace::BuildMapMarkerList()
{
    BSSimpleList<TESObjectREFR*>* pretlist;
    if (pParentWorld)
    {
        pretlist = this->pParentWorld->BuildMapMarkerList();
    }
    else
    {
        pretlist = new BSSimpleList<TESObjectREFR*>;
        AddMapMarkersToList(pretlist);
        for (BSSimpleList<TESWorldSpace*>* plist = pDataHandler->GetWorldSpaceList(); plist; plist = plist->m_pkNext)
        {
            TESWorldSpace* pworld = (TESWorldSpace*)plist->m_item;
            if (pworld && pworld->pParentWorld == this)
                pworld->AddMapMarkersToList(pretlist);
        }
    }
    return pretlist;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F06A0 XB1.2.1 0x82235348 PC1.2 0x004F0710 PC1.1 0x004E6280 PC1.0 0x004E6680 XB1.0 ?.
TESObjectCELL* TESWorldSpace::GetCellByEditorID(const char* apEditorID)
{
    TESObjectCELL* pFoundCell = 0;
    if (apEditorID)
    {
#ifdef VIBLIVION
        ScopedCellMapLock kCellMapLock;
#endif
        void* it = pCellMap->GetFirstPos();
        while (it && !pFoundCell)
        {
            TESObjectCELL* pCell = 0;
            int ignore;
            this->pCellMap->GetNext(it, ignore, pCell);
            if (pCell && !_stricmp(pCell->GetFormEditorID(), apEditorID))
                pFoundCell = pCell;
        }
    }
    return pFoundCell;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESWorldSpace::SetCellHasLODObjects(SInt16 asX, SInt16 asY, bool abHasLODObjects)
{
    UInt32 key = GetKeyForCellCoord(asX, asY);
    bool value;
    if (!CellsWithLODObjects.GetAt(key, value))
        CellsWithLODObjects.SetAt(key, abHasLODObjects);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F0DA0 XB1.2.1 ? PC1.2 0x004F0E10 PC1.1 0x004E68C0 PC1.0 0x004E6CC0 XB1.0 ?.
bool TESWorldSpace::GetCellHasLODObjects(SInt16 aiX, SInt16 aiY)
{
    if (bFoundLODObjectsFile)
    {
        bool value;
        return CellsWithLODObjects.GetAt((aiX << 16) | (UInt16)aiY, value);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F28B0 XB1.2.1 0x82235B88 PC1.2 0x004F2910 PC1.1 0x004E7FF0 PC1.0 0x004E8430 XB1.0 ?.
void TESWorldSpace::LoadWhichCellsHaveLODFromExternalFile()
{
    bFoundLODObjectsFile = false;
    BSStringT<char> filename;
    filename.SPrintF(XENON_DATA_ROOT "Data\\DistantLOD\\%s.cmp", GetFormEditorID());
    BSFile* pinfile = FileFinder::GetBSFile(filename.m_data, NiFile::READ_ONLY, 0x800);
    if (!pinfile)
        return;
    CellsWithLODObjects.RemoveAll();
    pinfile->Open(false, false);
    UInt32 inumrecords = pinfile->GetSize() / 4 - 1;
    if (pinfile->m_bGood)
    {
        for (UInt32 i = 0; i < inumrecords; i++)
        {
            UInt32 icellkey;
            pinfile->ReadF(&icellkey, 4);
            SInt16 sX, sY;
            GetCellCoordForKey(icellkey, sX, sY);
            SetCellHasLODObjects(sX, sY, true);
        }
        bFoundLODObjectsFile = true;
        pinfile->ReadF(&iDistantLODFlags, 4);
    }
    delete pinfile;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004D6760 XB1.2.1 0x822104B8 PC1.2 0x00446EC0 PC1.1 0x004C1C90 PC1.0 0x004CF5C0 XB1.0 ?.
template bool NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned int, bool>::GetAt(unsigned int, bool&) const;

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004F0E30 XB1.2.1 ? PC1.2 0x004F0EA0 PC1.1 F0x004E6900 PC1.0 F0x004E6D00 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,int,TESObjectCELL *>;

// FUNCTION PC1.2.1 0x004F0E50 XB1.2.1 0x82236098 PC1.2 0x004F0EC0 PC1.1 0x004E6AC0 PC1.0 0x004E6EC0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, int, TESObjectCELL * >;

// FUNCTION PC1.2.1 0x004EF380 XB1.2.1 0x82236100 PC1.2 0x004EF3E0 PC1.1 0x004E6A80 PC1.0 0x004E6E80 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, bool >;

// FUNCTION PC1.2.1 0x004EF350 XB1.2.1 0x82236168 PC1.2 0x004EF3B0 PC1.1 0x004E6A40 PC1.0 0x004E6E40 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, BSSimpleList<TESObjectREFR * > * >;

// FUNCTION PC1.2.1 0x004F1D70 XB1.2.1 ? PC1.2 0x004F1DD0 PC1.1 0x004E7570 PC1.0 0x004E7970 XB1.0 ?.
template <>
NiTPointerMap<int, TESObjectCELL *>::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x004F1D20 XB1.2.1 0x82235DA8 PC1.2 0x004F1D80 PC1.1 0x004E74C0 PC1.0 0x004E78C0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004F29F0 XB1.2.1 0x82235E38 PC1.2 0x004F2A50 PC1.1 0x004E7550 PC1.0 0x004E7950 XB1.0 ?.
template class NiTPointerMap<int, TESObjectCELL * >;

// FUNCTION PC1.2.1 0x004F0E80 XB1.2.1 0x82236290 PC1.2 0x004F0EF0 PC1.1 0x004E69B0 PC1.0 0x004E6DB0 XB1.0 ?.
template <>
NiTPointerMap<unsigned int, bool >::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x004F0F70 XB1.2.1 0x822361D0 PC1.2 0x004F0FD0 PC1.1 0x004E7530 PC1.0 0x004E7930 XB1.0 ?.
template class NiTPointerMap<unsigned int, bool >;

// FUNCTION PC1.2.1 0x004F0EF0 XB1.2.1 0x822362F8 PC1.2 0x004F0F60 PC1.1 0x004E6920 PC1.0 0x004E6D20 XB1.0 ?.
template <>
NiTPointerMap<unsigned int, BSSimpleList<TESObjectREFR * > * >::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x004F0F90 XB1.2.1 0x82236230 PC1.2 0x004F0FF0 PC1.1 0x004E7510 PC1.0 0x004E7910 XB1.0 ?.
// FUNCTION PC1.2.1 0x004F0DE0 XB1.2.1 ? PC1.2 0x004F0E50 PC1.1 0x004E7470 PC1.0 0x004E7870 XB1.0 ?.
template class NiTPointerMap<unsigned int, BSSimpleList<TESObjectREFR * > * >;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F1840 XB1.2.1 0x822333B8 PC1.2 0x004F18A0 PC1.1 0x004E7200 PC1.0 0x004E7600 XB1.0 ?.
void TESWorldSpace::UnLoadCell(TESObjectCELL* apCell)
{
    if (apCell && apCell->GetWorldSpace() == this)
    {
        TESFile* pFile = apCell->GetFile(-1);
        if (pFile && !pFile->GetMaster())
        {
            apCell->UnLoadAllTempData();
            return;
        }
        apCell->UnLoadAllTempData();
        pSaveLoadGame->UnloadForm(apCell);
        ReleaseCell(apCell);
        delete apCell;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F18B0 XB1.2.1 0x822334A0 PC1.2 0x004F1910 PC1.1 0x004E7270 PC1.0 0x004E7670 XB1.0 ?.
bool TESWorldSpace::FindLandDataInFile(SInt32 aiX, SInt32 aiY, TESFile*& apOutFile, UInt32& aiOutOffset)
{
    apOutFile = 0;
    aiOutOffset = 0;
    bool bretval = false;
    if (!GetParentWorld()) {
        SInt32 iCount = pSourceFiles.ItemsInList();
        if (iCount) {
            for (SInt32 i = iCount - 1; i >= 0; i--)
            {
                TESFile* pfile = GetFile(i)->GetThreadSafeFile();
                if (pfile && FindCellInFile(pfile, aiX, aiY) && TESObjectCELL::FindLandDataInFile(pfile))
                {
                    apOutFile = pfile;
                    aiOutOffset = pfile->GetOffset();
                    bretval = true;
                    break;
                }
            }
        }
    } else {
        bretval = GetParentWorld()->FindLandDataInFile(aiX, aiY, apOutFile, aiOutOffset);
    }
    return bretval;
}

// GLOBAL PC1.2.1 0x00B09B48 XB1.2.1 ? PC1.2 0x00B09B48 PC1.1 0x00AF397C PC1.0 0x00ADB5F4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bForceHideLODLand;
// Whether the LOD land is shown.

// GLOBAL PC1.2.1 0x00B09AF8 XB1.2.1 ? PC1.2 0x00B09AF8 PC1.1 0x00AF39B0 PC1.0 0x00ADB628 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fLODQuadMinLoadDistance;
// GLOBAL PC1.2.1 0x00B02D70 XB1.2.1 ? PC1.2 0x00B02D70 PC1.1 0x00AEAB18 PC1.0 0x00AD5208 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDisplayLODLandINI;

#define g_fShadowFogCenterX (g_kShadowLightFog.r)
#define g_fShadowFogCenterY (g_kShadowLightFog.g)
#define g_fShadowFogHalfWidth (g_kShadowLightFog.b)
#define g_fShadowFogHalfHeight (g_kShadowLightFog.a)

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B4520 XB1.2.1 ? PC1.2 0x007C3020 PC1.1 0x0084F020 PC1.0 0x0084CE10 XB1.0 ?.
void BSShaderManager::SetLoadedRange(tagRECT* apLoadedRect)
{
    SInt32 iHalfWidth = (apLoadedRect->right - apLoadedRect->left) / 2;
    SInt32 iHalfHeight = (apLoadedRect->top - apLoadedRect->bottom) / 2;
    g_fShadowFogCenterX = (float)(apLoadedRect->left + iHalfWidth);
    g_fShadowFogCenterY = (float)(apLoadedRect->bottom + iHalfHeight);
    g_fShadowFogHalfWidth = (float)iHalfWidth;
    g_fShadowFogHalfHeight = (float)iHalfHeight;
}

// Searches the cell and its neighbours in growing rings around a point.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F0750 XB1.2.1 0x822356F8 PC1.2 0x004F07C0 PC1.1 0x004E6330 PC1.0 0x004E6730 XB1.0 ?.
void TESWorldSpace::EnumReferencesCloseToPoint(const NiPoint3& aPoint1, float afRadius1, const NiPoint3& aPoint2,
    float afRadius2, bool (*apfnEnumFunc)(TESObjectREFR*, intptr_t), intptr_t aiEnumData)
{
    if (!apfnEnumFunc)
        return;
    SInt32 icellsPerLoop = 0;
    SInt32 x = (SInt32)aPoint1.x >> 12;
    SInt32 y = (SInt32)aPoint1.y >> 12;
    TESObjectCELL* pcell = GetCellFromCellCoord(x, y);
    if (pcell && !pcell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
        return;
    SInt32 iFound;
    do
    {
        x--;
        y--;
        icellsPerLoop += 2;
        iFound = 0;
        for (SInt32 i = 0; i < icellsPerLoop; x++, i++)
        {
            pcell = GetCellFromCellCoord(x, y);
            if (pcell && (afRadius1 == FLT_MAX || pcell->GetDistanceFromPoint(aPoint1) < afRadius1)
                && (afRadius2 == FLT_MAX || pcell->GetDistanceFromPoint(aPoint2) < afRadius2))
            {
                iFound++;
                if (!pcell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
                    return;
            }
        }
        for (SInt32 i = 0; i < icellsPerLoop; y++, i++)
        {
            pcell = GetCellFromCellCoord(x, y);
            if (pcell && (afRadius1 == FLT_MAX || pcell->GetDistanceFromPoint(aPoint1) < afRadius1)
                && (afRadius2 == FLT_MAX || pcell->GetDistanceFromPoint(aPoint2) < afRadius2))
            {
                iFound++;
                if (!pcell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
                    return;
            }
        }
        for (SInt32 i = 0; i < icellsPerLoop; x--, i++)
        {
            pcell = GetCellFromCellCoord(x, y);
            if (pcell && (afRadius1 == FLT_MAX || pcell->GetDistanceFromPoint(aPoint1) < afRadius1)
                && (afRadius2 == FLT_MAX || pcell->GetDistanceFromPoint(aPoint2) < afRadius2))
            {
                iFound++;
                if (!pcell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
                    return;
            }
        }
        for (SInt32 i = 0; i < icellsPerLoop; y--, i++)
        {
            pcell = GetCellFromCellCoord(x, y);
            if (pcell && (afRadius1 == FLT_MAX || pcell->GetDistanceFromPoint(aPoint1) < afRadius1)
                && (afRadius2 == FLT_MAX || pcell->GetDistanceFromPoint(aPoint2) < afRadius2))
            {
                iFound++;
                if (!pcell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
                    return;
            }
        }
    } while (iFound);
    if (pPersistentCell)
        this->pPersistentCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData);
}

// GLOBAL PC1.2.1 0x00B09B20 XB1.2.1 ? PC1.2 0x00B09B20 PC1.1 0x00AF39C8 PC1.0 0x00ADB640 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iMinGrassSize;
// GLOBAL PC1.2.1 0x00B09B28 XB1.2.1 ? PC1.2 0x00B09B28 PC1.1 0x00AF39A4 PC1.0 0x00ADB61C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fGrassWindMagnitudeMin;
// GLOBAL PC1.2.1 0x00B09B30 XB1.2.1 ? PC1.2 0x00B09B30 PC1.1 0x00AF39F8 PC1.0 0x00ADB670 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fGrassWindMagnitudeMax;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF290 XB1.2.1 ? PC1.2 0x004EF260 PC1.1 0x004E53F0 PC1.0 0x004E56C0 XB1.0 ?.
void TESWorldSpace::FillSubSpaceList()
{
    TESObjectCELL* pcell = pPersistentCell;
    if (pcell)
        pcell->AddSubSpacesToWorld(this);
}

// Root node of the grass.
// GLOBAL PC1.2.1 0x00B09B18 XB1.2.1 ? PC1.2 0x00B09B18 PC1.1 0x00AF396C PC1.0 0x00ADB5E4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fGrassEndDistance;

// Loaded land root flags of the distant grid.

// Grass state.
// GLOBAL PC1.2.1 0x00B09B00 XB1.2.1 ? PC1.2 0x00B09B00 PC1.1 0x00AF3960 PC1.0 0x00ADB5D8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDrawShaderGrass;
// GLOBAL PC1.2.1 0x00B09B08 XB1.2.1 ? PC1.2 0x00B09B08 PC1.1 0x00AF399C PC1.0 0x00ADB614 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bGrassPointLighting;
// GLOBAL PC1.2.1 0x00B09B10 XB1.2.1 ? PC1.2 0x00B09B10 PC1.1 0x00AF39B8 PC1.0 0x00ADB630 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fGrassStartFadeDistance;

// Fade distances of the grass.
// One block: the grass shader copies all four as a vertex constant register.
// GLOBAL PC1.2.1 0x00B43330 XB1.2.1 ? PC1.2 0x00B9EE70 PC1.1 0x00B69218 PC1.0 0x00B4F598 XB1.0 ?. Name src: inferred
float g_afTallGrassFogSource[4];
#define g_fTallGrassFogLowMinFade (g_afTallGrassFogSource[0])
#define g_fTallGrassFogLowMinRange (g_afTallGrassFogSource[1])
#define g_fTallGrassFogLowMax (g_afTallGrassFogSource[2])
#define g_fTallGrassFogLowMaxRange (g_afTallGrassFogSource[3])

// Sets the fade distances of the grass.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C2960 XB1.2.1 ? PC1.2 0x007D1350 PC1.1 0x00860F50 PC1.0 0x00860E20 XB1.0 ?.
void TallGrassShaderProperty::SetFadeParameters(float afLowMinFade, float afLowMin, float afLowMax, float afLowMaxFade)
{
    g_fTallGrassFogLowMinFade = afLowMinFade;
    g_fTallGrassFogLowMinRange = afLowMin - afLowMinFade;
    g_fTallGrassFogLowMax = afLowMax;
    g_fTallGrassFogLowMaxRange = afLowMaxFade - afLowMax;
}

// Drops the grass of a cell.

// Grass placement helpers of TESTerrainLODManager::UpdateGrassForCell.
extern SettingT<INISettingCollection> iGrassDensityEvalSize;

int RandomInt(int aiMax);
// GLOBAL PC1.2.1 0x00B09B20 XB1.2.1 ? PC1.2 0x00B09B20 PC1.1 0x00AF39C8 PC1.0 0x00ADB640 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iMinGrassSize;

// Bilinear sample of the 3x3 density grid of a grass entry.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float GrassDensity(const float* apData, float afX, float afY)
{
    SInt32 iCellX = FastFloatToInt(afX);
    SInt32 iCellY = FastFloatToInt(afY);
    afX = afX - iCellX;
    afY = afY - iCellY;
    SInt32 iIndex = iCellX + iCellY * 3;
    float fW00 = apData[iIndex];
    float fW10;
    float fW11;
    if (afX > 0.01)
    {
        fW10 = iCellX < 2 ? apData[iIndex + 1] : apData[iIndex];
        if (afY > 0.01)
        {
            if (iCellY < 2)
                fW11 = iCellX < 2 ? apData[iIndex + 4] : apData[iIndex + 3];
            else
                fW11 = iCellX < 2 ? apData[iIndex + 1] : apData[iIndex];
        }
        else
            fW11 = 0.0f;
    }
    else
        fW10 = fW11 = 0.0f;
    float fW01 = afY > 0.01 ? (iCellY < 2 ? apData[iIndex + 3] : apData[iIndex]) : 0.0f;
    return (fW10 * afX + fW00 * (1.0f - afX)) * (1.0f - afY) + ((1.0f - afX) * fW01 + afX * fW11) * afY;
}

// Whether a direction from a point is outside the view cone.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool GrassOutsideCone(float afX, float afY, const NiPoint2& arDir, float afCone)
{
    NiPoint2 kDir;
    kDir.x = afX;
    kDir.y = afY;
    kDir.Unitize();
    return !(afCone >= fabs(kDir.y * arDir.y + kDir.x * arDir.x));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F05A0 XB1.2.1 ? PC1.2 0x004F0610 PC1.1 0x004E6180 PC1.0 0x004E6580 XB1.0 ?.
BSSimpleList<TESObjectREFR*>* TESWorldSpace::GetSubSpaceList(const NiPoint3& apPos)
{
    BSSimpleList<TESObjectREFR*>* pList = 0;
    if (pSubSpaceMap)
    {
        pSubSpaceMap->GetAt(GetKeyForWorldCoord(apPos), pList);
    }
    return pList;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF7E0 XB1.2.1 0x822337B8 PC1.2 0x004EF840 PC1.1 0x004E54A0 PC1.0 0x004E57B0 XB1.0 ?.
TESTerrainLODManager* TESWorldSpace::GetTerrainLODManager()
{
    if (GetParentWorld())
        return GetParentWorld()->GetTerrainLODManager();
    return &TerrainLODManager;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F0600 XB1.2.1 0x82235150 PC1.2 0x004F0670 PC1.1 0x004E61E0 PC1.0 0x004E65E0 XB1.0 ?.
TESObjectREFR* TESWorldSpace::GetSubSpaceForPoint(const NiPoint3& aCoord)
{
    return TESSubSpace::GetSubSpaceForPoint(aCoord, GetSubSpaceList(*((NiPoint3*)&aCoord)));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF2A0 XB1.2.1 ? PC1.2 0x004EF270 PC1.1 0x004E5400 PC1.0 0x004E56D0 XB1.0 ?.
void TESWorldSpace::DrawSubSpaces()
{
    pPersistentCell->DrawSubSpaces();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F2630 XB1.2.1 0x82235438 PC1.2 0x004F2690 PC1.1 0x004E7D70 PC1.0 0x004E81B0 XB1.0 ?.
void TESWorldSpace::ResetWorld()
{
    if (!(cFlags & 4))
        return;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    bool bWasRunning = !BackgroundTaskManager::Get()->IsPaused();
    if (bWasRunning)
        BackgroundTaskManager::Get()->SetPaused(true);
#else
    pIOManager->Pause();
#endif
    pDataHandler->SetMasterFileLargeBuffer(0xFFFFFFFD);
    tes->ClearCellsForWorld(this);
    pSaveLoadGame->PurgeSavedDataForWorld(this);
    NiTPointerMap<TESObjectCELL*, bool> resetcells(0x25);
#ifdef VIBLIVION
    std::vector<TESObjectCELL*> kCells;
    {
        ScopedCellMapLock kCellMapLock;
        AppendCellMapValues(this->pCellMap, kCells);
    }
    for (TESObjectCELL* pcell : kCells)
        pcell->ResetCell(&resetcells);
#else
    void* it = pCellMap->GetFirstPos();
    while (it)
    {
        int key;
        TESObjectCELL* pcell = 0;        this->pCellMap->GetNext(it, key, pcell);
        if (pcell)
            pcell->ResetCell(&resetcells);
    }
#endif
    if (pPersistentCell)
        this->pPersistentCell->ResetCell(&resetcells);
    pDataHandler->SetMasterFileLargeBuffer(0xFFFFFFFF);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (bWasRunning)
        BackgroundTaskManager::Get()->SetPaused(false);
#else
    pIOManager->Resume();
#endif
    resetcells.RemoveAll();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F2770 XB1.2.1 0x822355E8 PC1.2 0x004F27D0 PC1.1 0x004E7EC0 PC1.0 0x004E8300 XB1.0 ?.
bool TESWorldSpace::RunOblivionPurge()
{
    bool bretval = false;
    NiTPointerMap<TESObjectCELL*, bool> resetcells;
    TESObjectCELL* pcell;
#ifdef VIBLIVION
    std::vector<TESObjectCELL*> kCells;
    {
        ScopedCellMapLock kCellMapLock;
        AppendCellMapValues(this->pCellMap, kCells);
    }
    for (TESObjectCELL* pcell : kCells)
    {
        if (pcell->RunOblivionPurge(&resetcells))
            bretval = true;
    }
#else
    void* it = pCellMap->GetFirstPos();
    while (it)
    {
        pcell = 0;
        int key;
        this->pCellMap->GetNext(it, key, pcell);
        if (pcell && pcell->RunOblivionPurge(&resetcells))
            bretval = true;
    }
#endif
    if (pPersistentCell && pPersistentCell->RunOblivionPurge(&resetcells))
        bretval = true;
    resetcells.RemoveAll();
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EF2D0 XB1.2.1 ? PC1.2 0x004EF2A0 PC1.1 0x004E5430 PC1.0 0x004E5700 XB1.0 ?.
bool TESWorldSpace::GetDistantLODFlag(DistantLODFlags aiFlag)
{
    return (iDistantLODFlags & aiFlag) != 0;
}

// Destroys the distant LOD loader.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BDD40 XB1.2.1 0x821F11E0 PC1.2 0x004BDA40 PC1.1 0x004B3970 PC1.0 0x004B3AB0 XB1.0 ?.
void DistantLODLoader::Release()
{
    if (pDistantLODLoader)
    {
        delete pDistantLODLoader;
        pDistantLODLoader = 0;
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004F03F0 XB1.2.1 0x82234C78 PC1.2 0x004F0460 PC1.1 0x004E5FD0 PC1.0 0x004E6390 XB1.0 ?.
void TESWorldSpace::AssignPersistentRefsToCell(TESObjectCELL* apCell)
{
    if (!apCell)
        return;
    TESWorldSpace::PersistentDataCritSection.Enter("na");
    SInt32 key = GetKeyForCellCoord(apCell->GetDataX(), apCell->GetDataY());
    BSSimpleList<TESObjectREFR*>* plist = 0;
    FixedPersistentRefMap.GetAt(key, plist);
    for (BSSimpleList<TESObjectREFR*>* pNode = plist; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->IsEmpty())
            break;
        TESObjectREFR* pRef = (TESObjectREFR*)pNode->m_item;
        BS_ASSERT_LINE(!pRef->GetParentCell() || pRef->GetParentCell() == apCell, "C:\\Projects\\tes4\\TES Shared\\TESWorldSpace.cpp", 2639);
        apCell->AddReference(pRef);
    }
    BSSimpleList<TESObjectREFR*>* pOther = &MobilePersistentRefList;
    if (pOther)
    {
        for (; pOther; pOther = pOther->m_pkNext)
        {
            if (pOther->IsEmpty())
                break;
            TESObjectREFR* pRef = (TESObjectREFR*)pOther->m_item;
            if (pRef->GetParentCell() != apCell && apCell->IsPointInCellExterior(*((NiPoint3*)&pRef->GetLocationOnReference())))
            {
                BS_ASSERT_LINE(!pRef->GetParentCell(), "C:\\Projects\\tes4\\TES Shared\\TESWorldSpace.cpp", 2656);
                apCell->AddReference(pRef);
            }
        }
    }
    TESWorldSpace::PersistentDataCritSection.Leave();
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00A1C070 XB1.2.1 ? PC1.2 0x00A1BD90 PC1.1 0x009F20A0 PC1.0 0x009E0A20 XB1.0 ?.

struct DISTANT_3D_DATA;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F1990 XB1.2.1 0x822335F0 PC1.2 0x004F19F0 PC1.1 0x004E7350 PC1.0 0x004E7750 XB1.0 ?.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F1990 XB1.2.1 0x822335F0 PC1.2 0x004F19F0 PC1.1 - PC1.0 - XB1.0 ?.
void TESWorldSpace::LoadDistant3DForCell(SInt32 aiX, SInt32 aiY, NiTPointerMap<TESBoundObject*, DISTANT_3D_DATA*>* apDataMap, GridDistant::LoadType aiWhatToLoad, BSFile* apFile)
#else
// 1.0/1.1 have no prefetched file: the external loader opens the cell's .lod file by world and cell.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004E7350 PC1.0 F0x004E7750 XB1.0 ?.
void TESWorldSpace::LoadDistant3DForCell(SInt32 aiX, SInt32 aiY, NiTPointerMap<TESBoundObject*, DISTANT_3D_DATA*>* apDataMap, GridDistant::LoadType aiWhatToLoad)
#endif
{
    TESWorldSpace* pWorld = this;
    if (!apDataMap)
        return;
    do
    {
        bool bsuccess = false;
        if (bExternalLODDataFiles.uValue.b)
            #if OBLIVION_VERSION >= OBLIVION_1_2_0214
            bsuccess = TESObjectCELL::LoadDistant3DFromExternalFile(apFile, apDataMap, aiWhatToLoad);
#else
            bsuccess = TESObjectCELL::LoadDistant3DFromExternalFile(pWorld, (SInt16)aiX, (SInt16)aiY, apDataMap, aiWhatToLoad);
#endif
        else
        {
            UInt32 uiCount = pWorld->GetFileList()->ItemsInList();
            for (UInt32 i = 0; i < uiCount; i++)
            {
                TESFile* pfile = pWorld->GetFile(i)->GetThreadSafeFile();
                if (pfile && pWorld->FindCellInFile(pfile, aiX, aiY) && TESObjectCELL::LoadDistant3DFromTESFile(pfile, pWorld, aiX, aiY, apDataMap))
                    bsuccess = true;
            }
        }
        if (bsuccess)
            return;
        if (!pWorld->GetParentWorld())
            return;
        pWorld = pWorld->GetParentWorld();
    } while (true);
}

// Loads the temporary data of an exterior cell from every file that has it, creating the cell when needed.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F1630 XB1.2.1 0x82233148 PC1.2 0x004F1690 PC1.1 0x004E7000 PC1.0 0x004E7400 XB1.0 ?.
TESObjectCELL* TESWorldSpace::LoadCell(SInt32 aiX, SInt32 aiY)
{
#ifdef VIBLIVION
    std::lock_guard<std::mutex> kLoadCellLock(s_kLoadCellMutex);
#endif
    bool bsuccess = true;
    TESObjectCELL* pretcell = GetCellFromCellCoord(aiX, aiY);
    pLastLoadedWorld = this;
    if (pretcell && pretcell->GetHasTempData())
        return pretcell;
    UInt32 uiFiles = pSourceFiles.ItemsInList();
    for (UInt32 i = 0; i < uiFiles; i++)
    {
        TESFile* pfile = GetFile(i)->GetThreadSafeFile();
        if (!pfile || !pfile->GetMaster() || !FindCellInFile(pfile, aiX, aiY))
            continue;
        if (!pretcell)
        {
            pretcell = new TESObjectCELL;
            pretcell->SetInterior(false);
            pretcell->CreateCellData();
            pretcell->SetDataCoord(aiX, aiY);
            AddCell(pretcell);
            UInt32 icellID = pSaveLoadGame->GetCreatedExteriorCellFormID(GetFormID(), aiX, aiY);
            if (icellID)
                pretcell->SetFormID(icellID, true);
            bsuccess = TESDataHandler::LoadForm(pretcell, pfile);
        }
        if (!pretcell->LoadTempDataFromFile(pfile))
            bsuccess = false;
    }
    if (pretcell)
    {
        pretcell->SetHasTempData(true);
        bool brestoreLoading = pSaveLoadGame->GetLoading();
        pSaveLoadGame->SetLoading(!brestoreLoading);
        pretcell->InitItem();
        pSaveLoadGame->SetLoading(brestoreLoading);
        AssignPersistentRefsToCell(pretcell);
    }
    if (!bsuccess)
        Warning("Failed to load temporary data for cell (%i, %i) in worldspace '%s' (%08X).", aiX, aiY, GetFormEditorID(), GetFormID());
    return pretcell;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004EF2F0 XB1.2.1 ? PC1.2 0x004EF370 PC1.1 0x004E6900 PC1.0 0x004E6D00 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF330 XB1.2.1 0x82224A68 PC1.2 0x004B6B00 PC1.1 0x00470F40 PC1.0 0x0064B160 XB1.0 ?.

template <>
NiTPointerMap<char const *,NiObject * (*)(void)>::~NiTPointerMap();

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004F0F60 XB1.2.1 0x8218C848 PC1.2 0x008A2AF0 PC1.1 0x0085B0D0 PC1.0 0x004F1FE0 XB1.0 ?.
NiTMapItem<NiObject*, NiObject*>* NiTPointerMap<NiObject*, NiObject*>::NewItem()
{
    return (NiTMapItem<NiObject*, NiObject*>*)m_kAllocator.Allocate();
}

class NiAVObject;
class TESObjectREFR;

// Builds a box of the given extents in a colour.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0051ED30 XB1.2.1 ? PC1.2 F0x004EEEC0 PC1.1 F0x004A6FE0 PC1.0 F0x004A7150 XB1.0 ?.
void TESWorldSpace::ClearData()
{
    TESForm::ClearData();
}

// Registers a speed tree reference in the world space map of every cell its radius touches.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F1AC0 XB1.2.1 ? PC1.2 0x004F1B20 PC1.1 0x004E7B30 PC1.0 0x004E7F70 XB1.0 ?.
void TESWorldSpace::AddSubSpace(TESObjectREFR* apRef)
{
    if (!apRef || !apRef->GetObjectReference() || apRef->GetObjectReference()->GetFormType() != SBSP_ID)
        return;
    if (!pSubSpaceMap)
        pSubSpaceMap = new NiTPointerMap<UInt32, BSSimpleList<TESObjectREFR*>*>(0x25);

    TESForm* pBase = apRef->GetObjectReference();
    TESSubSpace* pspace = (TESSubSpace*)pBase;
    float frad = apRef->GetScale() * pspace->GetRadius();
    SInt32 iminx = FastFloatToInt(apRef->GetLocationOnReference().x - frad) >> 12;
    SInt32 iminy = FastFloatToInt(apRef->GetLocationOnReference().y - frad) >> 12;
    SInt32 imaxx = FastFloatToInt(apRef->GetLocationOnReference().x + frad) >> 12;
    SInt32 imaxy = FastFloatToInt(apRef->GetLocationOnReference().y + frad) >> 12;
    for (SInt32 ix = iminx; ix <= imaxx; ix++) {
        for (SInt32 iy = iminy; iy <= imaxy; iy++) {
            BSSimpleList<TESObjectREFR*>* pspacelist = 0;
            pSubSpaceMap->GetAt(GetKeyForCellCoord(ix, iy), pspacelist);
            if (!pspacelist) {
                pspacelist = new BSSimpleList<TESObjectREFR*>;
                pSubSpaceMap->SetAt(GetKeyForCellCoord(ix, iy), pspacelist);
            }
            pspacelist->AddHead(apRef);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool TESWorldSpace::IsParentForm()
{
    return true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 F0x005F7A40 PC1.0 F0x005F7B30 XB1.0 ?.
CPP_INLINE TESWorldSpace* TESWorldSpace::GetParent()
{
    return pParentWorld;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EF1E0 XB1.2.1 ? PC1.2 F0x00643390 PC1.1 F0x00630A90 PC1.0 F0x00630CB0 XB1.0 ?.
TESObjectCELL* TESWorldSpace::GetPersistentCell()
{
    return pPersistentCell;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004CA790 XB1.2.1 ? PC1.2 F0x00899AF0 PC1.1 0x004E51D0 PC1.0 0x004E5490 XB1.0 ?.
TESRoad* TESWorldSpace::GetRoad()
{
    return pRoad;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0051ED30 XB1.2.1 ? PC1.2 0x004EEEC0 PC1.1 0x004A6FE0 PC1.0 0x004A7150 XB1.0 ?.
void TESGrass::ClearData()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004E6990 PC1.0 0x004E6D90 XB1.0 ?.

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004E6A20 PC1.0 0x004E6E20 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x004F0F60 XB1.2.1 ? PC1.2 F0x008A2AF0 PC1.1 F0x0085B0D0 PC1.0 F0x004F1FE0 XB1.0 ?.
NiTMapItem<const NiObject*, unsigned int>* NiTPointerMap<const NiObject*, unsigned int>::NewItem()
{
    return (NiTMapItem<const NiObject*, unsigned int>*)m_kAllocator.Allocate();
}
