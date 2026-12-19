// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/distantlodshaderproperty.cpp).
#include "BSShader/ImageSpaceManager.h"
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
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include <windows.h>
#include "BSShader/BSShader.h"
#include "BSShader/ShadowSceneNode.h"
#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <intrin.h>
#include <malloc.h>
#include "BSShared/BSTPersistentList.h"

// INIT PC1.2.1 0x00A10D90 XB1.2.1 ? PC1.2 0x00A04360 PC1.1 0x009EDF10 PC1.0 0x009DCA90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42D68 XB1.2.1 0x82A8A304 PC1.2 0x00B9E8A8 PC1.1 0x00B68CF0 PC1.0 0x00B4F4D8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(DistantLODShaderProperty, BSShaderLightingProperty);

template <> NiTPointerMap<unsigned int, DistantLODShaderProperty::CachedDistantLOD*>::~NiTPointerMap();
template <> NiTPointerMap<unsigned int, NiPointer<DistantLODShaderProperty::CachedGeometry> >::~NiTPointerMap();
// INIT PC1.2.1 0x00A10DB0 XB1.2.1 ? PC1.2 0x00A04380 PC1.1 0x009EDF30 PC1.0 0x009DCAB0 XB1.0 ?.
// DEST PC1.2.1 0x00A27100 XB1.2.1 ? PC1.2 0x00A267A0 PC1.1 0x009FAB60 PC1.0 0x009E98C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B2C33C XB1.2.1 ? PC1.2 0x00B271AC PC1.1 0x00B68D00 PC1.0 0x00B4F4E8 XB1.0 ?. Name src: inferred
NiTPointerMap<unsigned int, DistantLODShaderProperty::CachedDistantLOD*> g_kCachedDistantLODMap;

// INIT PC1.2.1 0x00A10E00 XB1.2.1 ? PC1.2 0x00A043D0 PC1.1 0x009EDF50 PC1.0 0x009DCAD0 XB1.0 ?.
// DEST PC1.2.1 0x00A27110 XB1.2.1 ? PC1.2 0x00A267B0 PC1.1 0x009FAB70 PC1.0 0x009E98D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B2C34C XB1.2.1 0x82A50AA8 PC1.2 0x00B271BC PC1.1 0x00B68CE0 PC1.0 0x00B4F4C8 XB1.0 ?. Name src: inferred
NiTPointerMap<unsigned int, NiPointer<DistantLODShaderProperty::CachedGeometry> > g_kCachedDistantLODGeometryMap;

// FUNCTION PC1.2.1 0x007B3860 XB1.2.1 ? PC1.2 0x007C22D0 PC1.1 0x0084D0A0 PC1.0 F0x008613D0 XB1.0 ?.
template <>
NiTPointerMap<unsigned int,DistantLODShaderProperty::CachedDistantLOD *>::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x007B38D0 XB1.2.1 ? PC1.2 0x007C2340 PC1.1 0x0084CF70 PC1.0 0x008584E0 XB1.0 ?.
template <>
NiTPointerMap<unsigned int,NiPointer<DistantLODShaderProperty::CachedGeometry> >::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x007B2770 XB1.2.1 ? PC1.2 0x007C11E0 PC1.1 0x0084D110 PC1.0 F0x004165C0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >,unsigned int,DistantLODShaderProperty::CachedDistantLOD *>;

// FUNCTION PC1.2.1 0x007B25C0 XB1.2.1 ? PC1.2 0x007C11A0 PC1.1 0x0084CF50 PC1.0 0x008563D0 XB1.0 ?.

// Gamebryo 2.0 SetAt: an existing item is cleared and set again.
template <>
// Name src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x007B2180 XB1.2.1 0x825D2E20 PC1.2 0x007C0D20 PC1.1 0x0084CC30 PC1.0 0x00856030 XB1.0 ?.
inline void NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned int, NiPointer<DistantLODShaderProperty::CachedGeometry> >::SetAt(unsigned int key, NiPointer<DistantLODShaderProperty::CachedGeometry> value)
{
    const UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<unsigned int, NiPointer<DistantLODShaderProperty::CachedGeometry> >* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            ClearValue(pkItem);
            SetValue(pkItem, key, value);
            return;
        }
        pkItem = pkItem->m_pkNext;
    }
    pkItem = NewItem();
    SetValue(pkItem, key, value);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    ++m_uiCount;
}

// FUNCTION PC1.2.1 0x007B27A0 XB1.2.1 ? PC1.2 0x007C1210 PC1.1 0x0084D150 PC1.0 F0x00416A20 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >,unsigned int,NiPointer<DistantLODShaderProperty::CachedGeometry> >;

// FUNCTION PC1.2.1 0x007B25E0 XB1.2.1 ? PC1.2 0x007C11C0 PC1.1 0x0084CFE0 PC1.0 0x00856340 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x007B26C0 XB1.2.1 ? PC1.2 0x007D1AF0 PC1.1 0x00690AA0 PC1.0 0x008564A0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007B3BA0 XB1.2.1 ? PC1.2 0x007C2610 PC1.1 0x008587D0 PC1.0 0x00861A60 XB1.0 ?.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0084E4B0 PC1.0 0x00857950 XB1.0 ?.
template class NiTPointerMap<unsigned int,DistantLODShaderProperty::CachedDistantLOD *>;

// FUNCTION PC1.2.1 0x007B3BC0 XB1.2.1 ? PC1.2 0x007C2630 PC1.1 0x0084D190 PC1.0 0x00859A50 XB1.0 ?.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0084E500 PC1.0 0x008579A0 XB1.0 ?.
template class NiTPointerMap<unsigned int,NiPointer<DistantLODShaderProperty::CachedGeometry> >;
#include <stdarg.h>
#include <string.h>
#include "TESShared/ModelLoader.h"
#include "Types.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWorldObject.h"
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <mbstring.h>
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/Interface/Menus/VideoMenu.h"
#include "Oblivion/Interface/Tile.h"
#include <stdexcept>
#include <string>
#include "TESShared/Animation.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSTexturePalette.h"
#include <vector>
#include <xmmintrin.h>
#include "BSShader/GethitShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "BSShader/TallGrassShaderProperty.h"
#include "TESShared/TESForm.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSWindModifier.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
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
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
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
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/ActorValue.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESScriptCompiler.h"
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
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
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
#ifdef VIBLIVION
#include "RenderThread.h"
#include <unordered_map>
#include <vector>
// Cell key -> cached entries with instances there; RemoveCachedTerrainChunk used to scan every entry per cell.
static std::unordered_map<UInt32, std::vector<DistantLODShaderProperty::CachedDistantLOD*> > g_kDistantLODByCell;
#endif

// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);


// ---- settings this TU defines (initializer order) ----
// INIT PC1.2.1 0x00A10E50 XB1.2.1 ? PC1.2 0x00A04420 PC1.1 0x009EDF70 PC1.0 0x009DCAF0 XB1.0 ?.
// DEST PC1.2.1 0x00A27120 XB1.2.1 ? PC1.2 0x00A267C0 PC1.1 0x009FAB80 PC1.0 0x009E98E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B2C35C XB1.2.1 ? PC1.2 0x00B271CC PC1.1 0x00B68CF8 PC1.0 0x00B4F4E0 XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> ini_iDistantLODGroupWidth_DistantLOD("iDistantLODGroupWidth:DistantLOD", 8);

// FUNCTION PC1.2.1 0x007B3B70 XB1.2.1 ? PC1.2 0x007C25E0 PC1.1 0x0084E6C0 PC1.0 0x00857B60 XB1.0 ?.
DistantLODShaderProperty::CachedDistantLOD::CachedDistantLOD()
{
}

// FUNCTION PC1.2.1 0x007B22C0 XB1.2.1 0x826EB108 PC1.2 0x007C0E60 PC1.1 0x0084CD90 PC1.0 0x00856190 XB1.0 ?.
DistantLODShaderProperty::DistantLODShaderProperty()
{
    pGroup = 0;
}

// Name src: OR PDB
// FUNCTION PC1.2.1 0x007B20B0 XB1.2.1 0x826EB088 PC1.2 0x007C0C40 PC1.1 F0x00937960 PC1.0 0x00855EF0 XB1.0 ?.
DistantLODShaderProperty::DistantLODParam::DistantLODParam()
{
    iBaseObjectID = 0;
    p3DData = 0;
    pcGeomFilename = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007B20C0 XB1.2.1 0x826EB0A8 PC1.2 0x007C0C60 PC1.1 0x0084CB50 PC1.0 0x00855F10 XB1.0 ?.
UInt32 DistantLODShaderProperty::GetClampNI()
{
    switch ((D3DTEXTUREADDRESS)TextureClampMode)
    {
    case D3DTADDRESS_WRAP:
        return 3;
    case D3DTADDRESS_CLAMP:
        return 0;
    }
    return 3;
}
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B20E0 XB1.2.1 0x826EB0C8 PC1.2 0x007C0C80 PC1.1 0x0084CB70 PC1.0 0x00855F30 XB1.0 ?.
void DistantLODShaderProperty::SetClampNI(NiTexturingProperty::ClampMode aClampMode)
{
    switch (aClampMode)
    {
    case 0:
        TextureClampMode = D3DTADDRESS_CLAMP;
        break;
    case 1:
    case 2:
    case 3:
        TextureClampMode = D3DTADDRESS_WRAP;
        break;
    }
}
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007B2310 XB1.2.1 0x8270C1D8 PC1.2 0x007C0EA0 PC1.1 F0x0061BF00 PC1.0 F0x00895B60 XB1.0 ?.
UInt32 DistantLODShaderProperty::GetClampD3D() { return TextureClampMode; }
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B2320 XB1.2.1 0x826EB160 PC1.2 0x007C0EB0 PC1.1 0x0084CDE0 PC1.0 0x008561E0 XB1.0 ?.
void DistantLODShaderProperty::SetClampD3D(UInt32 aClampMode) { TextureClampMode = aClampMode; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007B23C0 XB1.2.1 ? PC1.2 0x007C0F50 PC1.1 0x0084CEC0 PC1.0 0x00856270 XB1.0 ?.
void DistantLODShaderProperty::CopyMembers(DistantLODShaderProperty* pDest, NiCloningProcess& arCloneData)
{
    BSShaderLightingProperty::CopyMembers(pDest, arCloneData);
    pDest->spBaseTexture = spBaseTexture;
    pDest->TextureClampMode = TextureClampMode;
    pDest->uiPadA8 = uiPadA8;
    pDest->pGroup = pGroup;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B2940 XB1.2.1 0x826EB8D0 PC1.2 0x007C13B0 PC1.1 0x0084D400 PC1.0 0x008568A0 XB1.0 ?.
NiObject* DistantLODShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    DistantLODShaderProperty* pClone = new DistantLODShaderProperty;
    CopyMembers(pClone, arCloneData);
    return pClone;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B2800 XB1.2.1 0x826EB450 PC1.2 0x007C1270 PC1.1 0x0084D2C0 PC1.0 0x00856760 XB1.0 ?.
BSShaderProperty::RenderPassList* DistantLODShaderProperty::GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* asCount, bool abUpdateList)
{
    if (iLastRenderPassState != aiEnabledPasses)
    {
        ClearRenderPasses();
        if (BSShaderManager::eShaderLevel >= 2 && !BSShaderManager::bHDR)
        {
            RenderPass* pPass = new RenderPass(apGeom, BSSM_GRASS_NOALPHABLEND, 1, 0, 0);
            pRenderPassList.AddHead(pPass);
        }
        else
        {
            RenderPass* pPass = new RenderPass(apGeom, BSSM_GRASS, 1, 0, 0);
            pRenderPassList.AddHead(pPass);
        }
        iLastRenderPassState = ((UInt16)BSShaderManager::usRenderMode << 8) | aiEnabledPasses;
    }
    return &pRenderPassList;
}

// FUNCTION PC1.2.1 0x007B2330 XB1.2.1 0x826EB168 PC1.2 0x007C0EC0 PC1.1 0x0084CE40 PC1.0 0x008561F0 XB1.0 ?.
DistantLODShaderProperty::~DistantLODShaderProperty()
{
    pGroup = 0;
}

// GLOBAL PC1.2.1 0x00B42D64 XB1.2.1 ? PC1.2 0x00B9E8A4 PC1.1 0x00B68CDC PC1.0 0x00B4F4C4 XB1.0 ?. Name src: inferred
NiNode* g_pkLODTreeParent;

// Enables or disables the LOD tree parent node.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007B2130 XB1.2.1 ? PC1.2 0x007C0CD0 PC1.1 0x0084CBC0 PC1.0 0x00855F80 XB1.0 ?.
bool SetLODTreeCulled(bool abEnable)
{
    NiNode* pParent = g_pkLODTreeParent;
    if (!pParent)
    {
        BSShaderManagerAssert("Tried to enable/disable NULL LOD tree parent node.", ".\\DistantLODShaderProperty.cpp", 0x43C);
        pParent = g_pkLODTreeParent;
    }
    bool bOld = pParent->GetAppCulled();
    pParent->SetAppCulled(abEnable);
    return bOld;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007B2110 XB1.2.1 ? PC1.2 0x007C0CB0 PC1.1 0x0084CBA0 PC1.0 0x00855F60 XB1.0 ?.
UInt32 DistantLODShaderProperty::CalcCellChunk(SInt16 asX, SInt16 asY)
{
    return ((SInt32)asX & ~3) << 14 | (UInt16)(asY >> 2);
}

// GLOBAL PC1.2.1 0x00B2C35C XB1.2.1 ? PC1.2 0x00B271CC PC1.1 0x00B68CF8 PC1.0 0x00B4F4E0 XB1.0 ?. Name src: inferred
extern SettingT<INISettingCollection> ini_iDistantLODGroupWidth_DistantLOD;
// GLOBAL PC1.2.1 0x00B42D5C XB1.2.1 ? PC1.2 0x00B9E89C PC1.1 0x00B68CD4 PC1.0 0x00B4F4BC XB1.0 ?. Name src: inferred
UInt32 g_uiDistantLODGeometryCount;
// GLOBAL PC1.2.1 0x00B42D64 XB1.2.1 ? PC1.2 0x00B9E8A4 PC1.1 0x00B68CDC PC1.0 0x00B4F4C4 XB1.0 ?. Name src: inferred
extern NiNode* g_pkLODTreeParent;

// Deletes every cached distant LOD entry and clears the counters.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007B3DB0 XB1.2.1 0x826EC9B8 PC1.2 0x007C2820 PC1.1 0x0084E6F0 PC1.0 0x00857B90 XB1.0 ?.
void DistantLODShaderProperty::RemoveAllDistantLOD()
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GRASS_WATER);   // the render thread draws the groups this frees
#endif
    NiTMapIterator pPos = g_kCachedDistantLODMap.GetFirstPos();
    DistantLODShaderProperty::CachedDistantLOD* pEntry = 0;
    UInt32 uiKey;
    if (g_kCachedDistantLODMap.GetCount() > 0 && pPos)
    {
        do
        {
            g_kCachedDistantLODMap.GetNext(pPos, uiKey, pEntry);
            DistantLODShaderProperty::CachedDistantLOD* pDelete = pEntry;
            delete pDelete;
        } while (pPos);
    }
    g_kCachedDistantLODMap.RemoveAll();
#ifdef VIBLIVION
    g_kDistantLODByCell.clear();
#endif
    g_uiDistantLODGeometryCount = 0;
    g_iDistantLODVertexUsed = 0;
}

// Name src: inferred. Args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <>
inline UInt32 NiTPointerListBase<DFALL<UInt32>, UInt32>::Remove(const UInt32& element)
{
    NiTListIterator kPos = FindPos(element);
    return kPos ? RemovePos(kPos) : element;
}

// Drops the groups of every cached entry that no longer hold instances of the cell key,
// then forgets the key.

// Name src: inferred.
// FUNCTION PC1.2.1 0x007B3A40 XB1.2.1 0x826EB960 PC1.2 0x007C24B0 PC1.1 0x0084E590 PC1.0 0x00857A30 XB1.0 ?.
void RemoveCachedTerrainChunk(UInt32 auiKey)
{
#ifdef VIBLIVION
    // before the find too: the callers (GridDistantArray) go on to detach the cell's LOD node; per cell detach only
    RenderThreadTouch(RT_TOUCH_GRASS_WATER);   // the render thread draws the groups this frees
    std::unordered_map<UInt32, std::vector<DistantLODShaderProperty::CachedDistantLOD*> >::iterator it =
        g_kDistantLODByCell.find(auiKey);
    if (it == g_kDistantLODByCell.end())
        return;
    for (size_t e = 0; e < it->second.size(); ++e)
    {
        DistantLODShaderProperty::CachedDistantLOD* pEntry = it->second[e];
        NiTListIterator kIter = pEntry->kGroups.GetHeadPos();
        while (kIter)
        {
            NiTListIterator kCur = kIter;
            DistantLODGroup* pGroup = pEntry->kGroups.GetNext(kIter);
            if (pGroup && !pGroup->RemoveTerrainChunk(auiKey))
            {
                pEntry->kGroups.RemovePos(kCur);
                delete pGroup;
                g_uiDistantLODGeometryCount--;
            }
        }
    }
    g_kDistantLODByCell.erase(it);
    return;
#endif
    NiTMapIterator pPos = g_kCachedDistantLODMap.GetFirstPos();
    DistantLODShaderProperty::CachedDistantLOD* pEntry = 0;
    UInt32 uiKey;
    if (g_kCachedDistantLODMap.GetCount() > 0 && pPos)
    {
        do
        {
            g_kCachedDistantLODMap.GetNext(pPos, uiKey, pEntry);
            if (pEntry)
            {
                if (pEntry->kCellKeyList.FindPos(auiKey))
                {
                    NiTListIterator kIter = pEntry->kGroups.GetHeadPos();
                    while (kIter)
                    {
                        NiTListIterator kCur = kIter;
                        DistantLODGroup* pGroup = pEntry->kGroups.GetNext(kIter);
                        if (pGroup && !pGroup->RemoveTerrainChunk(auiKey))
                        {
                            pEntry->kGroups.RemovePos(kCur);
                            delete pGroup;
                            g_uiDistantLODGeometryCount--;
                        }
                    }
                }
                pEntry->kCellKeyList.Remove(auiKey);
            }
        } while (pPos);
    }
}

// Finds or creates a distant LOD group with free instances for the key and grid cell.

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B3BE0 XB1.2.1 0x826EC788 PC1.2 0x007C2650 PC1.1 0x0084E940 PC1.0 0x00857DE0 XB1.0 ?.
UInt16 DistantLODShaderProperty::GetDistantLODGroup(DistantLODShaderProperty::DistantLODParam* apDistantLODParam, UInt32 aiCellChunk, DistantLODGroup** apDistantLODGroup, NiAVObject* apDistantLODNode)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GRASS_WATER);   // the render thread draws the groups this changes
#endif
    SInt32 iGrid = ini_iDistantLODGroupWidth_DistantLOD.uValue.i;
    UInt32 uiCell;
    if (iGrid <= 1)
        uiCell = iGrid;
    else
    {
        SInt32 iHalf = iGrid / 2;
        UInt32 uiHigh = aiCellChunk >> 16;
        uiHigh += iHalf - (SInt16)uiHigh % iGrid;
        SInt32 iLow = (SInt16)aiCellChunk;
        UInt32 uiLow = (UInt16)(iHalf - iLow % iGrid + aiCellChunk);
        uiCell = ((SInt16)uiHigh << 16) | (UInt16)uiLow;
    }
    *apDistantLODGroup = 0;
    DistantLODShaderProperty::CachedGeometry* pDesc = DistantLODShaderProperty::GetCachedGeometry(apDistantLODParam);
    if (!pDesc)
        return 0;
    DistantLODShaderProperty::CachedDistantLOD* pFound = 0;
    if (!g_kCachedDistantLODMap.GetAt(apDistantLODParam->iBaseObjectID, pFound))
    {
        pFound = new DistantLODShaderProperty::CachedDistantLOD;
        pFound->spCachedGeometry = (NiRefObject*)pDesc;
        pFound->kKey = *apDistantLODParam;
        g_kCachedDistantLODMap.SetAt(apDistantLODParam->iBaseObjectID, pFound);
    }
    DistantLODShaderProperty::CachedDistantLOD* pEntry = pFound;
    NiTListIterator kIter = pEntry->kGroups.GetHeadPos();
    while (!*apDistantLODGroup && kIter)
    {
        DistantLODGroup* pGroup = pEntry->kGroups.GetNext(kIter);
        if (pGroup->usUsed != pGroup->m_usCount && pGroup->uiCellChunk == uiCell)
            *apDistantLODGroup = pGroup;
    }
    if (!*apDistantLODGroup || (*apDistantLODGroup)->m_usCount == (*apDistantLODGroup)->usUsed)
    {
        *apDistantLODGroup = new DistantLODGroup(pDesc, uiCell, false);
        g_uiDistantLODGeometryCount++;
        (*apDistantLODGroup)->SetDistantLODParam(apDistantLODParam);
        pEntry->kGroups.AddTail(*apDistantLODGroup);
        g_pkLODTreeParent->AttachChild((*apDistantLODGroup)->m_pShape, true);
    }
    return (*apDistantLODGroup)->m_usCount - (*apDistantLODGroup)->usUsed;
}

template <> void NiTPointerListBase<DFALL<UInt32>, UInt32>::AddTail(const UInt32& element);

// Spreads tree instances over distant LOD groups with free room, then tags the cached entry
// with the cell key.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B4010 XB1.2.1 0x826ECD70 PC1.2 0x007C2A80 PC1.1 0x0084EB00 PC1.0 0x00857FA0 XB1.0 ?.
void DistantLODShaderProperty::AddDistantLOD(UInt32 aiCellChunk, UInt32 aiCellKey, NiNode* apDistantLODNode, DistantLODParam* apDistantLODParam,
    NiPoint3* apPositions, float* afColors, UInt16 aiNumPositions)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GRASS_WATER);   // the render thread draws the groups this changes
#endif
    g_iDistantLODVertexUsed += aiNumPositions;
    SInt32 i = 0;
    UInt32 uiIndex = 0;
    while (aiNumPositions > 0)
    {
        DistantLODGroup* plodgroup = 0;
        UInt16 usFree = DistantLODShaderProperty::GetDistantLODGroup(apDistantLODParam, aiCellChunk, &plodgroup, apDistantLODNode);
        if (!plodgroup)
            return;
        SInt32 iFree = usFree;
        for (; i < iFree && aiNumPositions > 0; i++, aiNumPositions--, uiIndex++)
        {
            float lodinstance[4];
            lodinstance[0] = apPositions[uiIndex].x;
            lodinstance[1] = apPositions[uiIndex].y;
            lodinstance[2] = apPositions[uiIndex].z;
            lodinstance[3] = afColors[uiIndex];
            plodgroup->Add((const UInt32*)lodinstance, aiCellKey);
        }
        plodgroup->UpdateGroupBound();
        i = 0;
    }
    apDistantLODNode->UpdateWorldBound();
    {
        DistantLODShaderProperty::CachedDistantLOD* pcachedlod = 0;
        g_kCachedDistantLODMap.GetAt(apDistantLODParam->iBaseObjectID, pcachedlod);
#ifdef VIBLIVION
        std::vector<DistantLODShaderProperty::CachedDistantLOD*>& kEntries = g_kDistantLODByCell[aiCellKey];
        size_t e = 0;
        while (e < kEntries.size() && kEntries[e] != pcachedlod)
            ++e;
        if (e == kEntries.size())
            kEntries.push_back(pcachedlod);
#else
        if (!pcachedlod->kCellKeyList.FindPos(aiCellKey))
            pcachedlod->kCellKeyList.AddTail(aiCellKey);
#endif
    }
}

// FUNCTION PC1.2.1 0x007B3940 XB1.2.1 0x826EB7C8 PC1.2 0x007C23B0 PC1.1 0x0084D1B0 PC1.0 0x00856650 XB1.0 ?.
DistantLODShaderProperty::CachedDistantLOD::~CachedDistantLOD()
{
    spCachedGeometry = 0;
    kCellKeyList.RemoveAll();
    NiTListIterator kPos = kGroups.GetHeadPos();
    while (kPos)
    {
        DistantLODGroup* pGroup = kGroups.GetNext(kPos);
        if (pGroup)
            delete pGroup;
    }
    kGroups.RemoveAll();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008CF6B0 XB1.2.1 ? PC1.2 F0x008D4DD0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
SInt32 DistantLODShaderProperty::GetShaderPropertyType()
{
    return 2;
}

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C2900 XB1.2.1 0x826EB0A0 PC1.2 0x007C0C50 PC1.1 0x00860EF0 PC1.0 0x00855F00 XB1.0 ?.
void DistantLODShaderProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    BSShaderLightingProperty::GetViewerStrings(apStrings);
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B2AA0 XB1.2.1 0x826EBAD8 PC1.2 0x007C1510 PC1.1 0x0084D540 PC1.0 0x008569E0 XB1.0 ?.
DistantLODShaderProperty::CachedGeometry* DistantLODShaderProperty::GetCachedGeometry(DistantLODShaderProperty::DistantLODParam* apDistantLODParam)
{
    if (!BSShaderManager::eShaderLevel)
        return 0;
    NiGeometry* plodgeom = 0;
    DistantLODShaderProperty::DistantLODParam* pKey = apDistantLODParam;
    BSStream stream;
    if (!pKey->iBaseObjectID)
        return 0;
    NiPointer<DistantLODShaderProperty::CachedGeometry> pCachedGeom;
    if (!g_kCachedDistantLODGeometryMap.GetAt(pKey->iBaseObjectID, pCachedGeom))
    {
        if (!pKey->p3DData && pKey->pcGeomFilename && stream.Load(pKey->pcGeomFilename, 0))
        {
            NiObject* pTop = stream.GetObjectAt(0);
            if (pTop)
                pKey->p3DData = pTop->IsNode();
        }
        if (pKey->p3DData)
        {
            NiNode* pNode = (NiNode*)pKey->p3DData;
            do
            {
                if (!pNode)
                    break;
                for (UInt32 i = 0; i < pNode->GetArrayCount(); i++)
                {
                    NiAVObject* pChild = pNode->GetAt(i);
                    if (pChild)
                    {
                        plodgeom = pChild->IsGeometry();
                        if (plodgeom)
                            break;
                    }
                }
            }
            while (!plodgeom);
            NiTriStrips* pStrips = NiDynamicCast(NiTriStrips, plodgeom);
            UInt32 usCopies = BSShaderManager::eShaderLevel >= 2 ? 0xE4 : 0x50;
            bool bstrips;
            NiGeometryData* pNewData;
            UInt32 uiVerts;
            UInt32 uiIndices;
            float* pinstance;
            if (!pStrips)
            {
                bstrips = false;
                NiDynamicCast(NiTriShape, plodgeom);
                NiTriShapeData* pShapeData = NiDynamicCast(NiTriShapeData, (NiGeometryData*)plodgeom->GetModelData());
                const NiPoint3* pkSrcVertex = pShapeData->GetVertices();
                uiVerts = pShapeData->GetVertexCount();
                const NiPoint3* pkSrcNormal = pShapeData->GetNormals();
                const NiColorA* pkSrcColor = pShapeData->GetColors();
                const NiPoint2* pkSrcUV = pShapeData->GetTextures();
                const UInt16* pusSrcTris = pShapeData->GetTriList();
                UInt32 uiTriLength = pShapeData->GetTriListLength();
                if ((UInt16)usCopies >= (UInt16)(0xFFFF / (SInt32)uiVerts))
                    usCopies = (UInt16)(0xFFFF / (SInt32)uiVerts);
                if ((UInt16)usCopies >= (UInt16)(0xFFFF / (SInt32)(UInt16)uiTriLength))
                    usCopies = (UInt16)(0xFFFF / (SInt32)(UInt16)uiTriLength);
                UInt32 uiCopies = (UInt16)usCopies;
                UInt32 uiTotal = uiCopies * uiVerts;
                NiPoint3* pkVertex = new NiPoint3[uiTotal];
                NiPoint3* pkNormal = new NiPoint3[uiTotal];
                NiColorA* pkColor = new NiColorA[uiTotal];
                NiPoint2* pkUV = new NiPoint2[uiTotal];
                pinstance = new float[uiTotal];
                UInt16* pusTris = new UInt16[uiCopies * uiTriLength];
                UInt32 uiIndex = 0;
                for (SInt32 k = 0; k < (SInt32)uiCopies; k++)
                {
                    float fInstance = (float)k;
                    for (SInt32 v = 0; v < (SInt32)uiVerts; v++)
                    {
                        pkVertex[k * uiVerts + v] = pkSrcVertex[v];
                        pkNormal[k * uiVerts + v] = pkSrcNormal[v];
                        pkColor[k * uiVerts + v] = pkSrcColor[v];
                        pkUV[k * uiVerts + v] = pkSrcUV[v];
                        pinstance[k * uiVerts + v] = fInstance;
                    }
                    for (SInt32 t = 0; t < (SInt32)uiTriLength; t++)
                        pusTris[uiIndex++] = (UInt16)(pusSrcTris[t] + k * uiVerts);
                }
                UInt16 usTriangles = (UInt16)((SInt32)uiTriLength / 3);
                uiIndices = usTriangles;
                pNewData = new NiTriShapeDynamicData((UInt16)(uiCopies * uiVerts), pkVertex, pkNormal, pkColor, pkUV, 1,
                    NiGeometryData::NBT_METHOD_NONE, (UInt16)(usTriangles * uiCopies), pusTris,
                    (UInt16)(uiCopies * uiVerts), 0);
            }
            else
            {
                bstrips = true;
                NiTriStripsData* pStripsData = NiDynamicCast(NiTriStripsData, (NiGeometryData*)plodgeom->GetModelData());
                const NiPoint3* pkSrcVertex = pStripsData->GetVertices();
                uiVerts = pStripsData->GetVertexCount();
                const NiPoint3* pkSrcNormal = pStripsData->GetNormals();
                const NiColorA* pkSrcColor = pStripsData->GetColors();
                const NiPoint2* pkSrcUV = pStripsData->GetTextures();
                const UInt16* pusLengths = pStripsData->GetStripLengths();
                const UInt16* pusSrcStrip = pStripsData->GetStripLists();
                if ((UInt16)usCopies >= (UInt16)(0xFFFF / (SInt32)uiVerts))
                    usCopies = (UInt16)(0xFFFF / (SInt32)uiVerts);
                UInt32 uiPer = pusLengths[0] + (pusLengths[0] % 2 ? 3 : 2);
                if ((UInt16)usCopies >= (UInt16)(0xFFFF / (SInt32)uiPer))
                    usCopies = (UInt16)(0xFFFF / (SInt32)uiPer);
                UInt32 uiCopies = usCopies;
                UInt32 uiTotal = uiCopies * uiVerts;
                NiPoint3* pkVertex = new NiPoint3[uiTotal];
                NiPoint3* pkNormal = new NiPoint3[uiTotal];
                NiColorA* pkColor = new NiColorA[uiTotal];
                NiPoint2* pkUV = new NiPoint2[uiTotal];
                pinstance = new float[uiTotal];
                UInt16 usLength = pusLengths[0];
                UInt16* pusStrip = new UInt16[(uiCopies - 1) * (UInt16)(usLength + (usLength % 2 ? 3 : 2)) + usLength];
                UInt32 uiIndex = 0;
                for (SInt32 k = 0; k < (SInt32)uiCopies; k++)
                {
                    memcpy(pkVertex + k * uiVerts, pkSrcVertex, uiVerts * sizeof(NiPoint3));
                    memcpy(pkNormal + k * uiVerts, pkSrcNormal, uiVerts * sizeof(NiPoint3));
                    memcpy(pkColor + k * uiVerts, pkSrcColor, uiVerts * sizeof(NiColorA));
                    memcpy(pkUV + k * uiVerts, pkSrcUV, uiVerts * sizeof(NiPoint2));
                    float fInstance = (float)k;
                    for (SInt32 v = 0; v < (SInt32)uiVerts; v++)
                        pinstance[k * uiVerts + v] = fInstance;
                    for (SInt32 t = 0; t < pusLengths[0]; t++)
                        pusStrip[uiIndex++] = (UInt16)(pusSrcStrip[t] + k * uiVerts);
                    if (k < (SInt32)uiCopies - 1)
                    {
                        // Degenerate triangles join the copies; an odd strip needs one more to keep the winding.
                        pusStrip[uiIndex++] = (UInt16)(pusSrcStrip[pusLengths[0] - 1] + k * uiVerts);
                        UInt16 usNext = (UInt16)((k + 1) * uiVerts);
                        pusStrip[uiIndex++] = (UInt16)(pusSrcStrip[0] + usNext);
                        if (pusLengths[0] % 2 == 1)
                            pusStrip[uiIndex++] = (UInt16)(pusSrcStrip[0] + usNext);
                    }
                }
                UInt16* pusStripLengths = new UInt16[1];
                pusStripLengths[0] = (UInt16)uiIndex;
                if (pusLengths[0] % 2 == 1)
                    uiIndices = (UInt16)(pusLengths[0] + 3);
                else
                    uiIndices = (UInt16)(pusLengths[0] + 2);
                pNewData = new NiTriStripsDynamicData((UInt16)(uiCopies * uiVerts), pkVertex, pkNormal, pkColor, pkUV, 1,
                    NiGeometryData::NBT_METHOD_NONE, (UInt16)(uiIndex - 2), 1, pusStripLengths, pusStrip,
                    (UInt16)(uiCopies * uiVerts), 0);
            }

            NiPointer<NiTexture> pbasetexture;
            NiTexturingProperty* pTexturing = (NiTexturingProperty*)plodgeom->GetProperty(NiProperty::TEXTURING);
            if (pTexturing)
            {
                NiTexturingProperty::Map* pMap = pTexturing->GetBaseMap();
                if (pMap && pMap->GetTexture())
                    pbasetexture = pMap->GetTexture();
            }
            plodgeom->RemoveProperty(NiProperty::ALPHA);
            NiAlphaProperty* pAlpha = new NiAlphaProperty;
            pAlpha->SetTestRef(0);
            pAlpha->SetAlphaBlending(true);
            pAlpha->SetAlphaTesting(true);
            pAlpha->SetTestMode(NiAlphaProperty::TEST_GREATER);
            NiAlphaProperty* pFarAlpha = new NiAlphaProperty;
            pFarAlpha->SetTestRef(0);
            pFarAlpha->SetAlphaBlending(false);
            pFarAlpha->SetAlphaTesting(true);
            pFarAlpha->SetTestMode(NiAlphaProperty::TEST_GREATER);
            NiProperty* pStencil = plodgeom->GetProperty(NiProperty::STENCIL);
            NiBound kbound = plodgeom->GetModelData()->GetBound();
            pCachedGeom = new DistantLODShaderProperty::CachedGeometry;
            DistantLODShaderProperty::CachedGeometry* pGeom = pCachedGeom;
            pGeom->bTristrip = bstrips;
            pGeom->spTriGeomData = pNewData;
            pGeom->pInstanceIndex = pinstance;
            pGeom->iVertices = uiVerts;
            pGeom->spBaseTexture = (NiTexture*)pbasetexture;
            pGeom->spAlphaNoBlend = pFarAlpha;
            pGeom->spAlphaBlend = pAlpha;
            pGeom->spStencil = pStencil;
            pGeom->fBoundRadius = kbound.m_fRadius;
            pGeom->iMaxInstanceCount = usCopies;
            pGeom->usInstanceTriCount = (UInt16)uiIndices;
            pGeom->bBillboard = false;
            NiObject* pRoot = pKey->p3DData;
            if (pRoot && (NiBillboardNode*)(pRoot->IsKindOf(&NiBillboardNode::ms_RTTI) ? pRoot : 0))
                pGeom->bBillboard = true;
            g_kCachedDistantLODGeometryMap.SetAt(pKey->iBaseObjectID, pGeom);
        }
    }
    if (!pCachedGeom)
    {
        char message[0xB0];
        sprintf(message, "DISTANT LOD ERROR : could not load DistantLOD nif %s", pKey->pcGeomFilename);
        if (g_pfnShaderLog)
            g_pfnShaderLog(message, 0);
    }
    return pCachedGeom;
}

// Releases every resource of the third cache map.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x007B3E60 XB1.2.1 0x826ECAA8 PC1.2 0x007C28D0 PC1.1 0x0084E7A0 PC1.0 0x00857C40 XB1.0 ?.
void DistantLODShaderProperty::ClearStaticMaps()
{
    DistantLODShaderProperty::RemoveAllDistantLOD();
    NiTMapIterator kiter = g_kCachedDistantLODGeometryMap.GetFirstPos();
    NiPointer<DistantLODShaderProperty::CachedGeometry> pcache;
    unsigned int iignore = 0;
    if (g_kCachedDistantLODGeometryMap.GetCount() > 0)
    {
        while (kiter)
        {
            g_kCachedDistantLODGeometryMap.GetNext(kiter, iignore, pcache);
            if (pcache != 0)
            {
                pcache->spTriGeomData = 0;
                delete pcache->pInstanceIndex;
                pcache->pInstanceIndex = 0;
                pcache->spBaseTexture = 0;
                pcache->spAlphaNoBlend = 0;
                pcache->spAlphaBlend = 0;
                pcache->spStencil = 0;
            }
        }
        g_kCachedDistantLODGeometryMap.RemoveAll();
    }
}

// Loads the model of a grass key and builds the batched shape description from its first geometry.
// Defined in BSShader/DistantLODShaderProperty.cpp.
// Whether a tree form already has loaded instances.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B2A00 XB1.2.1 0x826EB530 PC1.2 0x007C1470 PC1.1 0x0084D4B0 PC1.0 0x00856950 XB1.0 ?.
bool DistantLODShaderProperty::HasCachedGeometry(UInt32 aiFormID)
{
    bool found = false;
    if (aiFormID)
    {
        NiPointer<DistantLODShaderProperty::CachedGeometry> spEntry = 0;
        if (g_kCachedDistantLODGeometryMap.GetAt(aiFormID, spEntry) && spEntry)
            found = true;
    }
    return found;
}
