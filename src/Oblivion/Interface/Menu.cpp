// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menu.cpp).
#include "BSHavok/bhkBlendController.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#include "OblivionVersion.h"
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
#include "BSShared/BSArchive.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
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
#include "Oblivion/Interface/Menus/MagicPopupMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileImage.h"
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
#include "TESShared/InventoryChanges.h"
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
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESScriptCompiler.h"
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

template <>
NiTPointerMap<char const *, XMLStorage * >::~NiTPointerMap();
template <>
NiTStringTemplateMap<NiTPointerMap<char const *,XMLStorage *>, XMLStorage * >::~NiTStringTemplateMap();
class XMLStorage;

// FUNCTION PC1.2.1 0x00584640 XB1.2.1 ? PC1.2 0x00584620 PC1.1 0x00577AE0 PC1.0 0x00577CA0 XB1.0 ?.
Menu::Menu()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON) // 1.0/1.1 and Xbox rely on the list ctor alone
    xTemplates.m_item = 0;
    this->xTemplates.m_pkNext = 0;
#endif
    pMenu = 0;
    pLastTile = 0;
    iIsModal = 0;
    xFadeState = Menu::FADE_HIDDEN;
    bForceFadeOut = 1;
    iMenuThickness = 0;
}

// FUNCTION PC1.2.1 0x00585330 XB1.2.1 0x822E1568 PC1.2 0x00585300 PC1.1 0x00578780 PC1.0 0x00578930 XB1.0 ?.
Menu::~Menu()
{
    if (iIsModal)
        InterfaceManager::Instance(false, true)->PopFromEnterStack(this->iIsModal, 1);
    SetMenuByClass(iClass, 0);
    if (pMenu)
    {
        static_cast<TileMenu*>(this->pMenu)->SetMenu(0);
        delete pMenu;
    }
    pMenu = 0;
    if (bForceFadeOut)
    {
        BSSimpleList<Tile::TileTemplate*>* plist = &xTemplates;
        while (plist)
        {
            Tile::TileTemplate* ptemp = plist->m_item;
            if (ptemp)
                delete ptemp;
            plist = plist->m_pkNext;
        }
    }
    xTemplates.RemoveAll();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005853F0 XB1.2.1 0x822E1508 PC1.2 0x005853C0 PC1.1 0x005788B0 PC1.0 0x00578A60 XB1.0 ?.
// FUNCTION PC1.2.1 0x00725DA0 XB1.2.1 ? PC1.2 0x00584650 PC1.1 0x005FCAB0 PC1.0 0x00577CD0 XB1.0 ?.
bool Menu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00584960 XB1.2.1 ? PC1.2 0x00584950 PC1.1 0x00577F90 PC1.0 0x00578160 XB1.0 ?.
void Menu::AddTemplate(Tile::TileTemplate* apTemplate)
{
    if (apTemplate)
        xTemplates.AddHead(apTemplate);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00584980 XB1.2.1 0x822E29B0 PC1.2 0x00584970 PC1.1 0x00577FB0 PC1.0 0x00578180 XB1.0 ?.
float Menu::GetMaxDepth()
{
    float fmaxdepth = 0.0f;
    float fdepth;
    Tile* proot = InterfaceManager::Instance(false, true)->GetMenusRoot();
    void* xelem = proot->xChildren.GetHeadPos();
    while (xelem)
    {
        Tile* tile = proot->xChildren.GetNext(xelem);
        if (tile && tile->GetMenu() && tile->GetMenu()->GetClass() != 0x400 && tile->GetMenu()->GetClass() != 0x3ED && tile->GetMenu()->GetClass() != 0x3F2)
        {
            SInt32 offset = tile->GetMenu()->iMenuThickness;
            fdepth = tile->GetFloat(Tile::eDepth) + offset;
            fmaxdepth = max(fmaxdepth, fdepth);
        }
    }
    fdepth = (float)(SInt32)fmaxdepth;
    float z = ((10.0f > fdepth) ? 10.0f : fdepth) + 100.0f;
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    if (pim->GetCursor())
    {
        pim->GetCursor()->Set(Tile::eDepth, z);
        Tile* ptile = pim->GetCursor();
        NiPoint3 xyz = ptile->GetModel()->GetTranslate();
        xyz.y = z * -0.00800000037997961f;
        ptile->GetModel()->SetTranslate(xyz);
    }
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eHUDSubtitleMenu);
    if (tile)
        tile->Set(Tile::eDepth, z - 10.0f);
    return fmaxdepth + 2.0f;
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x005852A0 XB1.2.1 0x822E3488 PC1.2 F0x00584D20 PC1.1 0x00578890 PC1.0 F0x00578A40 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 F0x005852A0 XB1.2.1 ? PC1.2 F0x00584D60 PC1.1 F0x00578850 PC1.0 F0x00578A00 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 F0x00584D90 XB1.2.1 ? PC1.2 F0x00584D60 PC1.1 F0x00578890 PC1.0 F0x00578A40 XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00578640 PC1.0 0x005787F0 XB1.0 ? NiTStringTemplateMap<NiTPointerMap<char const *,XMLStorage *>,XMLStorage *>::NiTStringTemplateMap.
// Name src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00578830 PC1.0 0x005789E0 XB1.0 ? NiTStringPointerMap<XMLStorage *>::NiTStringPointerMap.
// Name src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x005786A0 PC1.0 0x00578850 XB1.0 ? NiTStringTemplateMap<NiTPointerMap<char const *,Tile::BuildStorage *>,Tile::BuildStorage *>::NiTStringTemplateMap.
// Name src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00578870 PC1.0 0x00578A20 XB1.0 ? NiTStringPointerMap<Tile::BuildStorage *>::NiTStringPointerMap.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00584820 XB1.2.1 0x822E2470 PC1.2 0x00584810 PC1.1 0x005778E0 PC1.0 0x00577AA0 XB1.0 ?.
void Menu::CancelFadeOut()
{
    if (xFadeState == Menu::FADING_OUT)
    {
        pMenu->Set(Tile::eVisible, 2.0f);
        NiNode* pNode = this->pMenu->GetModel();
        InterfaceManager::Instance(false, true)->RecursiveFade(pNode, 1.0f, 0.0f);
        this->xFadeState = Menu::FADE_SHOWN;
        InterfaceManager::ClearTimer(this);
    }
}

// Cache of loaded menu XML keyed by file name.
// INIT PC1.2.1 0x009FB9A0 XB1.2.1 ? PC1.2 0x009FB6C0 PC1.1 0x009C9580 PC1.0 0x009B9A90 XB1.0 ?.
// DEST PC1.2.1 0x00A24930 XB1.2.1 ? PC1.2 0x00A24650 PC1.1 0x009F97E0 PC1.0 0x009E8160 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13948 XB1.2.1 0x82A74CEC PC1.2 0x00B13948 PC1.1 0x00AFABA0 PC1.0 0x00AE1650 XB1.0 ?. Name src: OR PDB
NiTStringPointerMap<XMLStorage*> Menu::XMLHash;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00585220 XB1.2.1 0x822E19D0 PC1.2 0x00585210 PC1.1 0x00578550 PC1.0 0x00578700 XB1.0 ?.
XMLStorage* Menu::GetXML(const char* apFilename, bool abAdd)
{
    const char* pName = StripFileName(apFilename);
    XMLStorage* foundXML = 0;
    Menu::XMLHash.GetAt(pName, foundXML);
    if (foundXML)
        return foundXML;
    foundXML = CompressAndStoreXML(apFilename, 0);
    if (abAdd)
        Menu::XMLHash.SetAt(pName, foundXML);
    return foundXML;
}

// Cache of the template storages keyed by file name.
// Out of line in TileMenu.cpp.
template <> NiTStringTemplateMap<NiTPointerMap<const char*, Tile::BuildStorage*>, Tile::BuildStorage*>::~NiTStringTemplateMap();
// INIT PC1.2.1 0x009FBA00 XB1.2.1 ? PC1.2 0x009FB720 PC1.1 0x009C95A0 PC1.0 0x009B9AB0 XB1.0 ?.
// DEST PC1.2.1 0x00A24940 XB1.2.1 ? PC1.2 0x00A24660 PC1.1 0x009F97F0 PC1.0 0x009E8170 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1395C XB1.2.1 0x82A74D00 PC1.2 0x00B1395C PC1.1 0x00AFAB7C PC1.0 0x00AE162C XB1.0 ?. Name src: OR PDB
NiTStringPointerMap<Tile::BuildStorage*> Menu::XMLParsedHash;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline SInt32 MenuSortCompareNames(const char* apA, const char* apB)
{
    return _mbsicmp((const unsigned char*)apA, (const unsigned char*)apB);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00584500 XB1.2.1 0x822E1378 PC1.2 0x005844E0 PC1.1 0x005776D0 PC1.0 0x00577890 XB1.0 ?.
SInt32 MenuSort::Compare(ItemChange* apItem1, ItemChange* apItem2)
{
    SInt32 iret = 0;
    float fdiff;
    switch (GetCol())
    {
    case 0:
        iret = MenuSortCompareNames(apItem1->GetFullName(), apItem2->GetFullName());
        break;
    case 1:
        fdiff = apItem1->GetValueforMenuCol1(0, 0, 0) - apItem2->GetValueforMenuCol1(0, 0, 0);
        if (fdiff < 0.0f)
            iret = -1;
        else if (fdiff > 0.0f)
            iret = 1;
        break;
    case 2:
        fdiff = apItem1->GetValueforMenuCol2(0, 0, 0) - apItem2->GetValueforMenuCol2(0, 0, 0);
        if (fdiff < 0.0f)
            iret = -1;
        else if (fdiff > 0.0f)
            iret = 1;
        break;
    case 3:
        fdiff = apItem1->GetValueforMenuCol3(0, 0, 0) - apItem2->GetValueforMenuCol3(0, 0, 0);
        if (fdiff < 0.0f)
            iret = -1;
        else if (fdiff > 0.0f)
            iret = 1;
        break;
    case 4:
        fdiff = apItem1->GetValueforMenuCol4(true, 0, 0, 0) - apItem2->GetValueforMenuCol4(true, 0, 0, 0);
        if (fdiff < 0.0f)
            iret = -1;
        else if (fdiff > 0.0f)
            iret = 1;
        break;
    }
    if (ucData & 0x80)
        iret = -iret;
    return iret;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00584DB0 XB1.2.1 0x822E1698 PC1.2 0x00584D80 PC1.1 0x00577B10 PC1.0 0x00577CE0 XB1.0 ?.
void Menu::FreeXMLArchive()
{
    NiTMapIterator pos = Menu::XMLHash.GetFirstPos();
    while (pos)
    {
        const char* ptempkey;
        XMLStorage* pStorage;
        Menu::XMLHash.GetNext(pos, ptempkey, pStorage);
        if (pStorage)
            delete pStorage;
    }
    Menu::XMLHash.RemoveAll();
    pos = Menu::XMLParsedHash.GetFirstPos();
    while (pos)
    {
        const char* ptempkey;
        Tile::BuildStorage* ptempval;
        Menu::XMLParsedHash.GetNext(pos, ptempkey, ptempval);
        if (ptempval)
            delete ptempval;
    }
    Menu::XMLParsedHash.RemoveAll();
}

#ifdef XENON
// Header of the packed master XML file. Type location src: inferred.
// Type location src: inferred.
struct XMLMasterHeader
{
    UInt32 uiVersion;   // 0. Name src: inferred
    UInt32 uiCount;     // 4, number of files. Name src: inferred
    UInt32 uiDataSize;  // 8, bytes of file entries after the header. Name src: inferred
};

// One file of the packed master XML file; its data follows. Type location src: inferred.
// Type location src: inferred.
struct XMLMasterEntry
{
    char acName[0x80];  // 00. Name src: inferred
    UInt32 uiSize;      // 80. Name src: inferred
    char acData[1];     // 84. Name src: inferred
};

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x822E1DB8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool Menu::LoadMasterXML()
{
    bool bresult = false;
    BSFile* pfile = FileFinder::GetBSFile(XENON_DATA_ROOT "Data\\final_master_xml.dat", NiFile::READ_ONLY, 0, 0xFFFF);
    if (!pfile)
        return false;
    XMLMasterHeader kHeader;
    if (pfile->NiBinaryStream::Read(&kHeader, sizeof(kHeader)) == sizeof(kHeader) && kHeader.uiVersion == 100)
    {
        char* pdata = (char*)g_formHeap.AllocateMemory(kHeader.uiDataSize, 1);
        if (pfile->NiBinaryStream::Read(pdata, kHeader.uiDataSize) != kHeader.uiDataSize)
        {
            g_formHeap.FreeIfNotNull(pdata);
            delete pfile;
            return false;
        }
        bresult = true;
        XMLMasterEntry* pentry = (XMLMasterEntry*)pdata;
        for (UInt32 i = 0; i < kHeader.uiCount; i++)
        {
            const char* pname = pentry->acName;
            if (!strcmp(pname, "container_menu.xml") || !strcmp(pname, "dialog_menu.xml")
                || !strcmp(pname, "pause_menu.xml") || !strcmp(pname, "magic_popup_menu.xml")
                || !strcmp(pname, "lockpick_menu.xml") || !strcmp(pname, "message_menu.xml")
                || !strcmp(pname, "quest_added.xml") || !strcmp(pname, "loading_menu.xml")
                || !strcmp(pname, "breath_meter_menu.xml") || !strcmp(pname, "hud_info_menu.xml")
                || !strcmp(pname, "hud_subtitle_menu.xml") || !strcmp(pname, "stats_menu.xml")
                || !strcmp(pname, "inventory_menu.xml") || !strcmp(pname, "magic_menu.xml")
                || !strcmp(pname, "map_menu.xml"))
                Menu::XMLParsedHash.SetAt(pname, Tile::ParseFile(pname, pentry->acData, pentry->uiSize));
            pentry = (XMLMasterEntry*)(pentry->acData + pentry->uiSize);
        }
        g_formHeap.FreeIfNotNull(pdata);
    }
    delete pfile;
    return bresult;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00584670 XB1.2.1 0x822E1A30 PC1.2 0x00584660 PC1.1 0x00577C50 PC1.0 0x00577E20 XB1.0 ?.
bool Menu::RemoveFromXMLArchive(const char* apFilename, Menu* apMenu)
{
    const char* pName = StripFileName(apFilename);
    XMLStorage* ptempval = 0;
    Menu::XMLHash.GetAt(pName, ptempval);
    if (ptempval)
        delete ptempval;
    Menu::XMLHash.RemoveAt(pName);
    Tile::BuildStorage* ptempval2 = 0;
    Menu::XMLParsedHash.GetAt(pName, ptempval2);
    if (ptempval2)
    {
        if (apMenu && ptempval2->bDeleteTemplates)
        {
            ptempval2->bDeleteTemplates = false;
            apMenu->bForceFadeOut = true;
        }
        delete ptempval2;
    }
    return Menu::XMLParsedHash.RemoveAt(pName);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00584F10 XB1.2.1 0x822E1AF0 PC1.2 0x00584EE0 PC1.1 0x00577D20 PC1.0 0x00577EF0 XB1.0 ?.
XMLStorage* Menu::CompressAndStoreXML(const char* apFilename, const char* apFileData)
{
    bool bdeletefiledata = false;
    const char* pfileData;
    UInt32 ifileSize;
    if (!apFileData)
    {
        BSFile* pfile = FileFinder::GetBSFile(apFilename, NiFile::READ_ONLY, 0x2800, 4);
        if (!pfile || !pfile->m_bGood)
        {
            if (pfile)
                delete pfile;
            char acBuffer[MAX_PATH];
            sprintf(acBuffer, "XML : error opening XML file : %s", apFilename);
            OutputDebugStringA(acBuffer);
            return 0;
        }
        ifileSize = pfile->GetSize();
        pfileData = new char[ifileSize];
        bdeletefiledata = true;
        {
            unsigned int uiSize = 1;
            pfile->BinaryRead((char*)pfileData, ifileSize, &uiSize, 1);
        }
        delete pfile;
    }
    else
    {
        pfileData = apFileData;
        ifileSize = strlen(apFileData);
    }
    char* pbuf = new char[ifileSize];
    UInt32 ipos = 0;
    char c1 = 0;
    char c2 = 0;
    UInt32 ilinelen = 0;
    bool bnewline_now = false;
    bool bnewline = false;
    bool bcomment = false;
    char c3 = 0;
    for (UInt32 a = 0; a < ifileSize && pfileData[a]; a++)
    {
        char c = pfileData[a];
        if (c == '\t' || c == '\n' || c == '\r')
            continue;
        if (bcomment)
        {
            if (c2 == '-' && c1 == c2 && c == '>')
                bcomment = false;
            c3 = c2;
            c2 = c1;
            c1 = c;
            continue;
        }
        if (c == ' ')
        {
            if (c1 == c || c1 == '>')
                continue;
        }
        else if (c1 == ' ' && (c == '<' || c == '>'))
        {
            ipos--;
        }
        else if (c2 == ' ' && c1 == '/' && c == '>')
        {
            ipos--;
            pbuf[ipos - 1] = c1;
        }
        else if (c3 == '<' && c2 == '!' && c1 == '-' && c == c1)
        {
            c1 = 0;
            c2 = 0;
            c3 = 0;
            ipos -= 3;
            bcomment = true;
            continue;
        }
        if (ilinelen > 100000)
        {
            if (bnewline_now && pfileData[a] == '>')
                bnewline = true;
            else if (c1 == '<' && pfileData[a] == '/')
                bnewline_now = true;
        }
        pbuf[ipos] = pfileData[a];
        ipos++;
        ilinelen++;
        c3 = c2;
        c2 = c1;
        c1 = pfileData[a];
        if (bnewline)
        {
            pbuf[ipos] = '\n';
            bnewline_now = false;
            bnewline = false;
            ipos++;
            ilinelen = 0;
        }
    }
    pbuf[ipos] = 0;
    if (bdeletefiledata)
        delete (char*)pfileData;
    return new XMLStorage(ipos, pbuf);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00584740 XB1.2.1 0x822E22C0 PC1.2 0x00584730 PC1.1 0x00577800 PC1.0 0x005779C0 XB1.0 ?.
void Menu::StartFadeOut()
{
    if (pMenu->GetFloat(Tile::eVisible) != 2.0f)
        return;
    float ffade = this->pMenu->GetFloat(Tile::eMenuFade);
    if (ffade == 0.0f)
        ffade = pMenu->GetFloat(Tile::eExploreFade);
    InterfaceManager::NewTimer(this, ffade);
    xFadeState = Menu::FADING_OUT;
    if (iIsModal && pMenu->GetFloat(0x1772) == 2.0f)
    {
        InterfaceManager::Instance(false, true)->PopFromEnterStack(this->iIsModal, 0);
        InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(0, 0xFDD, 0);
    }
    InterfaceManager::Instance(0, 1)->UpdateAllTimers();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00584390 XB1.2.1 0x822E2520 PC1.2 0x005842E0 PC1.1 0x00577930 PC1.0 0x00577AF0 XB1.0 ?.
void Menu::StartFadeIn()
{
    float ffade = pMenu ? pMenu->GetFloat(Tile::eMenuFade) : 0.25f;
    if (ffade == 0.0f)
        ffade = pMenu->GetFloat(Tile::eExploreFade);
    InterfaceManager::NewTimer(this, ffade);
    xFadeState = Menu::FADING_IN;
    InterfaceManager::Instance(0, 1)->UpdateAllTimers();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00585190 XB1.2.1 0x822E2608 PC1.2 0x00585160 PC1.1 0x005785D0 PC1.0 0x00578780 XB1.0 ?.
void Menu::PrepForVisibility(bool abStayHidden)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    pMenu->UpdateChildren(false);
    pim->RecursiveFade(this->pMenu->GetModel(), 0.0f, 0.0f);
    pMenu->Set(Tile::eVisible, 1.0f);
    if (!abStayHidden)
        StartFadeIn();
    pim->SetCurrentFocusTarget(0, 0xFDD, 0);
    Menu::GetMaxDepth();
}

// GLOBAL PC1.2.1 0x00B38DA0 XB1.2.1 ? PC1.2 0x00B38DA0 PC1.1 0x00AF7CC0 PC1.0 0x00ADE8F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOnButtonText;
// GLOBAL PC1.2.1 0x00B38DA8 XB1.2.1 ? PC1.2 0x00B38DA8 PC1.1 0x00AF81B0 PC1.0 0x00ADEE78 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOffButtonText;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059B640 XB1.2.1 0x82303D60 PC1.2 0x0059B560 PC1.1 0x0058E0E0 PC1.0 0x0058E2E0 XB1.0 ?.
void Menu::SetOnOffText(Tile* tile, bool abChecked)
{
    if (tile)
        tile->Set(Tile::eString, abChecked ? sOnButtonText.uValue.str : sOffButtonText.uValue.str);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00584880 XB1.2.1 0x822E26A8 PC1.2 0x00584870 PC1.1 0x005779A0 PC1.0 0x00577B60 XB1.0 ?.
void Menu::SetMenuTile(TileMenu* apMenu)
{
    pMenu = apMenu;
    if (!apMenu)
        return;
    if (apMenu->GetFloat(Tile::eStackingType) == 102.0f || apMenu->GetFloat(Tile::eStackingType) == 6006.0f
        || apMenu->GetFloat(Tile::eStackingType) == 103.0f || apMenu->GetFloat(Tile::eStackingType) == 6007.0f)
    {
        iIsModal = GetClass();
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        pim->AddToEnterStack(GetClass());
        if ((Menu*)pim->pOverTileMenu != this)
        {
            if (pim->pOverTileTarget)
                pim->pOverTileTarget->Set(Tile::eMouseOver, 0.0f);
            pim->pOverTileTarget = 0;
            pim->pOverTileMenu = 0;
        }
    }
}

// Template storage being built from a menu file.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00585410 XB1.2.1 0x822E2888 PC1.2 0x005853E0 PC1.1 0x005788D0 PC1.0 0x00578A80 XB1.0 ?.
Tile* Menu::RenderTemplate(Tile* apParent, const char* axName, Tile* apLast)
{
    Tile* preturn_val = 0;
    if (apLast)
        pLastTile = apLast;
    Tile::TileTemplate* ptemplate = 0;
    for (BSSimpleList<Tile::TileTemplate*>* plist = &xTemplates; plist; plist = plist->m_pkNext)
    {
        ptemplate = plist->m_item;
        if (ptemplate && !ptemplate->xName.CompareI(axName))
            break;
    }
    if (ptemplate)
    {
#ifdef VIBLIVION
        RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread updates the tree this joins
#endif
        Tile::BuildStorage* pbuild = Tile::pBuild;
        Tile::pBuild = new Tile::BuildStorage;
        Tile::pBuild->SetTemplate(ptemplate);
        preturn_val = apParent->BuildAndNameTree(ptemplate);
        preturn_val->ConnectTraitsToTree(ptemplate);
        Tile::pBuild->pTemplate = 0;
        delete Tile::pBuild;
        Tile::pBuild = pbuild;
    }
    return preturn_val;
}



// Statically initialized interface globals; only their atexit destructors are code.
// The types used elsewhere for these addresses are stand-ins.

// Name src: EXE.
// FUNCTION PC1.2.1 0x009FBA60 XB1.2.1 ? PC1.2 0x009FB780 PC1.1 0x009C95C0 PC1.0 0x009B9AD0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A24910 XB1.2.1 ? PC1.2 0x00A24630 PC1.1 0x009F97C0 PC1.0 0x009E8140 XB1.0 ?.
NiTArray<Tile*> Menu::xMenuList;


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TileMenu::SetMenu(Menu* a)
{
    pMenu = a;
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00578420 PC1.0 0x00578640 XB1.0 ?.

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00578540 PC1.0 0x005786F0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00578530 PC1.0 0x005786E0 XB1.0 ?.

// FUNCTION PC1.2.1 0x005844D0 XB1.2.1 0x825A9C00 PC1.2 0x005844B0 PC1.1 0x00577AB0 PC1.0 0x00577C70 XB1.0 ?.
template class NiTArray<Tile * >;

// FUNCTION PC1.2.1 0x00584450 XB1.2.1 0x822E3708 PC1.2 0x00584430 PC1.1 0x00577A90 PC1.0 0x00577C50 XB1.0 ?.
// FUNCTION PC1.2.1 0x00584400 XB1.2.1 ? PC1.2 0x005843E0 PC1.1 0x00577A80 PC1.0 0x00577C40 XB1.0 ?.
template class NiTListBase<DFALL<Tile::TileTemplateItem *>,Tile::TileTemplateItem *>;

// FUNCTION PC1.2.1 0x005844A0 XB1.2.1 0x822E3288 PC1.2 0x00584480 PC1.1 0x00578440 PC1.0 0x00578660 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 0x00584430 XB1.2.1 0x822E34E8 PC1.2 0x00584410 PC1.1 0x00578280 PC1.0 0x004342C0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >,char const *,Tile::BuildStorage *>;

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x00584410 XB1.2.1 0x822E3420 PC1.2 0x005843F0 PC1.1 0x00578140 PC1.0 0x005784A0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,char const *,XMLStorage *>;

// FUNCTION PC1.2.1 0x00584470 XB1.2.1 0x822E32F8 PC1.2 0x00584450 PC1.1 0x005783C0 PC1.0 0x005785E0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, char const *, XMLStorage * >;
