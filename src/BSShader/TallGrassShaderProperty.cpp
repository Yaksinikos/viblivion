// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/tallgrassshaderproperty.cpp).
#include <assert.h>
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DGeometryGroupManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtility.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX92DBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9IBManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9LightManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9RenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9VBManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDynamicGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiUnsharedGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticles.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticlesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "SDK/DirectX9/D3D9Device.h"
#include <string.h>
#include "BSShader/TallGrassShaderProperty.h"
#include "TESShared/ModelLoader.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShared/BSStream.h"
#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <new>
#include "BSShared/BSTPersistentList.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "Types.h"
#include <windows.h>
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkRigidBody.h"
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <mbstring.h>
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/Interface/Menus/VideoMenu.h"
#include <stdexcept>
#include <string>
#include "TESShared/Animation.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESTerrainLODQuad.h"
#include <vector>
#include <xmmintrin.h>
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/GethitShader.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObjectTREE.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSWindModifier.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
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
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/ActorValue.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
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
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"

// INIT PC1.2.1 0x00A111B0 XB1.2.1 ? PC1.2 0x00A04780 PC1.1 0x009EE1D0 PC1.0 0x009DCB80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B43350 XB1.2.1 0x82A87948 PC1.2 0x00B9EE90 PC1.1 0x00B69248 PC1.0 0x00B4F5C8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(TallGrassShaderProperty, BSShaderLightingProperty);

template <> NiTPointerMap<unsigned long, TallGrassShaderProperty::CachedGrass*>::~NiTPointerMap();
template <> NiTStringTemplateMap<NiTPointerMap<const char*, NiPointer<TallGrassShaderProperty::CachedGeometry> >, NiPointer<TallGrassShaderProperty::CachedGeometry> >::~NiTStringTemplateMap();
// INIT PC1.2.1 0x00A111D0 XB1.2.1 ? PC1.2 0x00A047A0 PC1.1 0x009EE1F0 PC1.0 0x009DCBA0 XB1.0 ?.
// DEST PC1.2.1 0x00A27580 XB1.2.1 ? PC1.2 0x00A26C20 PC1.1 0x009FAFE0 PC1.0 0x009E9970 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B2CBC4 XB1.2.1 0x82A50A5C PC1.2 0x00B27A54 PC1.1 0x00B69250 PC1.0 0x00B4F5D0 XB1.0 ?. Name src: inferred
NiTPointerMap<unsigned long, TallGrassShaderProperty::CachedGrass*> g_kCachedGrassMap;

// INIT PC1.2.1 0x00A11220 XB1.2.1 ? PC1.2 0x00A047F0 PC1.1 0x009EE210 PC1.0 0x009DCBC0 XB1.0 ?.
// DEST PC1.2.1 0x00A27590 XB1.2.1 ? PC1.2 0x00A26C30 PC1.1 0x009FAFF0 PC1.0 0x009E9980 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B2CBD4 XB1.2.1 ? PC1.2 0x00B27A64 PC1.1 0x00B69234 PC1.0 0x00B4F5B4 XB1.0 ?. Name src: inferred
NiTStringPointerMap<NiPointer<TallGrassShaderProperty::CachedGeometry> > g_kCachedGrassGeometryMap;

// FUNCTION PC1.2.1 0x007C3700 XB1.2.1 ? PC1.2 0x007D2120 PC1.1 F0x008643F0 PC1.0 F0x008642C0 XB1.0 ?.
template <>
inline NiTPointerMap<unsigned long,TallGrassShaderProperty::CachedGrass *>::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x007C3770 XB1.2.1 ? PC1.2 0x007D2190 PC1.1 0x00861760 PC1.0 F0x00861650 XB1.0 ?.
template NiTPointerMap<char const *,NiPointer<TallGrassShaderProperty::CachedGeometry> >::~NiTPointerMap();

// GLOBAL PC1.2.1 0x00B4334C XB1.2.1 ? PC1.2 0x00B9EE8C PC1.1 0x00B69230 PC1.0 0x00B4F5B0 XB1.0 ?. Name src: inferred
SInt32 g_iShaderVertexUsed;

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007C2910 XB1.2.1 0x826D4ED8 PC1.2 0x007D1300 PC1.1 0x00860F00 PC1.0 0x00860DD0 XB1.0 ?.
UInt32 TallGrassShaderProperty::GetClampNI()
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
// FUNCTION PC1.2.1 0x007C2930 XB1.2.1 0x826D4EF8 PC1.2 0x007D1320 PC1.1 0x00860F20 PC1.0 0x00860DF0 XB1.0 ?.
void TallGrassShaderProperty::SetClampNI(NiTexturingProperty::ClampMode aClampMode)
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
// FUNCTION PC1.2.1 0x007C2CE0 XB1.2.1 0x8270C948 PC1.2 F0x00800DA0 PC1.1 F0x00557BB0 PC1.0 F0x00558240 XB1.0 ?.
UInt32 TallGrassShaderProperty::GetClampD3D() { return TextureClampMode; }
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C2CF0 XB1.2.1 0x826D5188 PC1.2 0x007D1660 PC1.1 0x00861490 PC1.0 0x00861320 XB1.0 ?.
void TallGrassShaderProperty::SetClampD3D(UInt32 aClampMode) { TextureClampMode = aClampMode; }

// FUNCTION PC1.2.1 0x007C2AD0 XB1.2.1 ? PC1.2 0x007D1450 PC1.1 0x00861210 PC1.0 0x008610A0 XB1.0 ?.
template class NiTListBase<DFALL<long >, long >;

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00861230 PC1.0 F0x008610C0 XB1.0 ?.
GrassLoadTask::GrassLoadTask(const char* apName)
{
    if (!_strnicmp(apName, "Meshes\\", 7))
        strcpy(acPre12Path, apName);
    else
    {
        strcpy(acPre12Path, "Meshes\\");
        strcat(acPre12Path, apName);
    }
}

// Name src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00860EB0 PC1.0 F0x00860D90 XB1.0 ?.
void GrassLoadTask::Run()
{
    kStream.Load(acPre12Path);
}
#else
// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C2AF0 XB1.2.1 0x826D5420 PC1.2 0x007D1470 PC1.1 0x00861230 PC1.0 0x008610C0 XB1.0 -.
GrassLoadTask::GrassLoadTask(const char* apName)
    : QueuedFileEntry(IO_TASK_PRIORITY_HIGH)
{
    SetFileName(apName);
    LookupFileEntry(ARCHIVE_TYPE_INDEX_MESHES, true);
}

// Name src: EXE. Locals src: FNV PDB.
// FUNCTION PC1.2.1 0x007C2860 XB1.2.1 0x826D4E40 PC1.2 0x007D1260 PC1.1 0x00860EB0 PC1.0 0x00860D90 XB1.0 -.
void GrassLoadTask::Run()
{
    char pfileName[260];
    pModelLoader->StandardizeModelPath(GetFileName(), pfileName);
    kStream.Load(pfileName, 0);
}
#endif

// Name src: inferred.
// FUNCTION PC1.2.1 0x007C2BF0 XB1.2.1 ? PC1.2 0x007D1570 PC1.1 0x008613B0 PC1.0 0x00861240 XB1.0 ?.
NiPointer<NiObject> GrassLoadTask::GetLoadedObject()
{
    NiObject* pObject = 0;
    NiObject* pResult;
    if (kStream.GetObjectCount() != 0)
        pResult = kStream.GetObjectAt(0);
    else
        pResult = pObject;
    return pResult;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C28C0 XB1.2.1 ? PC1.2 0x007D12C0 PC1.1 - PC1.0 - XB1.0 -.
bool GrassLoadTask::GetDescription(char* apDescription)
{
    return QueuedFileEntry::GetDescription(apDescription, "grass load task");
}
#endif

// FUNCTION PC1.2.1 0x007C2B90 XB1.2.1 0x826D8B70 PC1.2 0x007D1510 PC1.1 0x00861340 PC1.0 0x008611D0 XB1.0 ?.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: EXE.
// FUNCTION PC1.2.1 0x007C2B90 XB1.2.1 0x826D8B70 PC1.2 0x007D1510 PC1.1 0x00861340 PC1.0 0x008611D0 XB1.0 ?.
GrassLoadTask::~GrassLoadTask()
{
}
#endif

// FUNCTION PC1.2.1 0x007C28E0 XB1.2.1 ? PC1.2 0x007D12E0 PC1.1 0x00860ED0 PC1.0 0x00860DB0 XB1.0 ?.
TallGrassShaderProperty::GrassParam::GrassParam()
{
    pcGeomFilename = 0;
    fPositionRange = 0.0f;
    fHeightRange = 0.0f;
    fColorRange = 0.0f;
    fWaveOffsetRange = 0.0f;
    fWavePeriod = 1.0f;
}

// FUNCTION PC1.2.1 0x007C3590 XB1.2.1 ? PC1.2 0x007D1FB0 PC1.1 0x008616E0 PC1.0 0x008615D0 XB1.0 ?.
TallGrassShaderProperty::CachedGeometry::CachedGeometry()
{
}

// FUNCTION PC1.2.1 0x007C3C10 XB1.2.1 ? PC1.2 0x007D2630 PC1.1 0x008634A0 PC1.0 0x00863370 XB1.0 ?.
TallGrassShaderProperty::CachedGrass::CachedGrass()
{
}

// FUNCTION PC1.2.1 0x007C3850 XB1.2.1 0x826D5AF8 PC1.2 0x007D2270 PC1.1 0x00861BF0 PC1.0 0x00861A80 XB1.0 ?.
TallGrassShaderProperty::CachedGrass::~CachedGrass()
{
    spCachedLowGeometry = 0;
    kTerrainChunkList.RemoveAll();
    NiTListIterator kPos = pLowGrassGroupList.GetHeadPos();
    while (kPos)
    {
        TallGrassGroup* pGroup = pLowGrassGroupList.GetNext(kPos);
        if (pGroup)
            delete pGroup;
    }
    pLowGrassGroupList.RemoveAll();
    spCachedLowGeometry = 0;
    kTerrainChunkList.RemoveAll();
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 - PC1.0 - XB1.0 -.
void GrassLoadTask::Finish()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 - PC1.0 - XB1.0 -.
UInt8 GrassLoadTask::GetFileIndex()
{
    return 1;
}
#endif

// Defined in BSShader/BSShaderProperty.cpp.
extern NiTPointerMap<unsigned long, TallGrassShaderProperty::CachedGrass*> g_kCachedGrassMap;
extern NiTStringPointerMap<NiPointer<TallGrassShaderProperty::CachedGeometry> > g_kCachedGrassGeometryMap;
// Whether grass models load on the IO thread.
// GLOBAL PC1.2.1 0x00B2CBC0 XB1.2.1 ? PC1.2 0x00B27A50 PC1.1 0x00AE7774 PC1.0 0x00AD2164 XB1.0 ?. Name src: FNV PDB
bool TallGrassShaderProperty::bUseBackgroundLoading = true;

// GLOBAL PC1.2.1 0x00B43344 XB1.2.1 0x82A87938 PC1.2 0x00B9EE84 PC1.1 0x00B69228 PC1.0 0x00B4F5A8 XB1.0 ?. Name src: OR PDB
bool TallGrassShaderProperty::bPointLighting;
// Queues the background load of a grass model for a cache entry.
// Finds or builds the batched grass geometry of a key block (model path, id): the model's first geometry repeated as
// many times as fit in 16-bit indices (at most 80, or 228 with the 3.0 shaders), with the instance index of every
// vertex, a copy of its alpha property and a second alpha property for the far pass. With background loading the
// model is queued first and null is returned until it is loaded.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C3C50 XB1.2.1 0x826D5FB8 PC1.2 0x007D2670 PC1.1 0x00862030 PC1.0 0x00861F00 XB1.0 ?.
TallGrassShaderProperty::CachedGeometry* TallGrassShaderProperty::GetCachedGeometry(const TallGrassShaderProperty::GrassParam* apGrassParam)
{
    if (!BSShaderManager::eShaderLevel)
        return 0;
    NiGeometry* pShape = 0;
    if (!apGrassParam->pcGeomFilename)
        return 0;
    NiPointer<TallGrassShaderProperty::CachedGeometry> pCachedGeom;
    TallGrassShaderProperty::CachedGeometry* pGeom;
    bool bisInMap = g_kCachedGrassGeometryMap.GetAt(apGrassParam->pcGeomFilename, pCachedGeom);
    if (!bisInMap)
    {
        pCachedGeom = new TallGrassShaderProperty::CachedGeometry;
        pGeom = pCachedGeom;
        pGeom->bQueued = true;
        pGeom->spGrassLoadTask = 0;
        g_kCachedGrassGeometryMap.SetAt(apGrassParam->pcGeomFilename, pCachedGeom);
        if (TallGrassShaderProperty::bUseBackgroundLoading)
        {
            pGeom->spGrassLoadTask = new GrassLoadTask(apGrassParam->pcGeomFilename);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            BackgroundTaskManager::Get()->AddTask(pGeom->spGrassLoadTask);
#else
            ((IOManager*)pIOManager)->AddTask(pGeom->spGrassLoadTask);
#endif
            return 0;
        }
    }
    else
        pGeom = pCachedGeom;
    if (pGeom->bQueued)
    {
        NiPointer<NiObject> spobj;
        pGeom = pCachedGeom;
        if (TallGrassShaderProperty::bUseBackgroundLoading && !pGeom->spGrassLoadTask)
        {
            pGeom->spGrassLoadTask = new GrassLoadTask(apGrassParam->pcGeomFilename);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            BackgroundTaskManager::Get()->AddTask(pGeom->spGrassLoadTask);
#else
            ((IOManager*)pIOManager)->AddTask(pGeom->spGrassLoadTask);
#endif
            return 0;
        }
        if (pGeom->spGrassLoadTask)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            if (pGeom->spGrassLoadTask->PollFinished())
                return 0;
            spobj = pGeom->spGrassLoadTask->GetLoadedObject();
            delete pGeom->spGrassLoadTask;
            pGeom->spGrassLoadTask = 0;
#else
            GrassLoadTask* pTask = (GrassLoadTask*)(BSTask<__int64>*)pGeom->spGrassLoadTask;
            if ((SInt32)pTask->GetState() < 4)
                return 0;
            spobj = pTask->GetLoadedObject();
            pGeom->spGrassLoadTask = 0;
#endif
        }
        else
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            char acPath[MAX_PATH];
            if (!_strnicmp(apGrassParam->pcGeomFilename, "Meshes\\", 7))
                strcpy(acPath, apGrassParam->pcGeomFilename);
            else
            {
                strcpy(acPath, "Meshes\\");
                strcat(acPath, apGrassParam->pcGeomFilename);
            }
            StreamHandle kStream;
            kStream.Load(acPath, 0);
            if (kStream.pStream->GetObjectCount())
                spobj = kStream.pStream->GetObjectAt(0);
#else
            char pfileName[MAX_PATH];
            pModelLoader->StandardizeModelPath(apGrassParam->pcGeomFilename, pfileName);
            BSStream stream;
            stream.Load(pfileName, 0);
            if (stream.GetObjectCount())
                spobj = stream.GetObjectAt(0);
#endif
        }
        if (!spobj)
            return 0;
        pGeom->bQueued = false;
        NiNode* pNode = NiDynamicCast(NiAVObject, (NiObject*)spobj)->IsNode();
        while (pNode)
        {
            for (UInt32 i = 0; i < pNode->GetArrayCount(); i++)
            {
                NiAVObject* pChild = pNode->GetAt(i);
                if (pChild)
                {
                    pShape = pChild->IsGeometry();
                    if (pShape)
                        break;
                }
            }
            if (pShape)
                break;
        }
        NiTriStrips* pStrips = NiDynamicCast(NiTriStrips, pShape);
        NiTriBasedGeomData* pData = (NiTriBasedGeomData*)(NiGeometryData*)pShape->GetModelData();
        UInt32 usCopies = BSShaderManager::eShaderLevel >= 2 ? 0xE4 : 0x50;
        UInt32 uiVerts = pData->GetVertexCount();
        bool bStrips;
        NiGeometryData* pNewData;
        UInt32 uiIndices;
        float* pfInstance;
        if (!pStrips)
        {
            NiTriShapeData* pShapeData = (NiTriShapeData*)pData;
            const NiPoint3* pkSrcVertex = pData->GetVertices();
            const UInt16* pusSrcTris = pShapeData->GetTriList();
            if ((UInt16)usCopies >= (UInt16)(0xFFFF / (SInt32)uiVerts))
                usCopies = (UInt16)(0xFFFF / (SInt32)uiVerts);
            bStrips = false;
            UInt32 uiTriLength = pShapeData->GetTriListLength();
            if ((UInt16)usCopies >= (UInt16)(0xFFFF / (SInt32)(UInt16)uiTriLength))
                usCopies = (UInt16)(0xFFFF / (SInt32)(UInt16)uiTriLength);
            UInt32 uiCopies = usCopies;
            UInt32 uiTotal = uiCopies * uiVerts;
            NiPoint3* pkVertex = new NiPoint3[uiTotal];
            NiPoint3* pkNormal = new NiPoint3[uiTotal];
            NiColorA* pkColor = new NiColorA[uiTotal];
            NiPoint2* pkUV = new NiPoint2[uiTotal];
            pfInstance = new float[uiTotal];
            UInt16* pusTris = new UInt16[uiCopies * uiTriLength];
            const NiPoint3* pkSrcNormal = pData->GetNormals();
            const NiColorA* pkSrcColor = pData->GetColors();
            const NiPoint2* pkSrcUV = pData->GetTextures();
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
                    pfInstance[k * uiVerts + v] = fInstance;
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
            NiTriStripsData* pStripsData = (NiTriStripsData*)pData;
            const NiPoint3* pkSrcVertex = pData->GetVertices();
            const UInt16* pusSrcStrip = pStripsData->GetStripLists();
            if ((UInt16)usCopies >= (UInt16)(0xFFFF / (SInt32)uiVerts))
                usCopies = (UInt16)(0xFFFF / (SInt32)uiVerts);
            bStrips = true;
            const UInt16* pusLengths = pStripsData->GetStripLengths();
            UInt32 uiPer = pusLengths[0] + (pusLengths[0] % 2 ? 3 : 2);
            if ((UInt16)usCopies >= (UInt16)(0xFFFF / (SInt32)uiPer))
                usCopies = (UInt16)(0xFFFF / (SInt32)uiPer);
            UInt32 uiCopies = usCopies;
            UInt32 uiTotal = uiCopies * uiVerts;
            NiPoint3* pkVertex = new NiPoint3[uiTotal];
            NiPoint3* pkNormal = new NiPoint3[uiTotal];
            NiColorA* pkColor = new NiColorA[uiTotal];
            NiPoint2* pkUV = new NiPoint2[uiTotal];
            pfInstance = new float[uiTotal];
            UInt16 usLength = pusLengths[0];
            UInt16* pusStrip = new UInt16[(uiCopies - 1) * (UInt16)(usLength + (usLength % 2 ? 3 : 2)) + usLength];
            const NiPoint3* pkSrcNormal = pData->GetNormals();
            const NiColorA* pkSrcColor = pData->GetColors();
            const NiPoint2* pkSrcUV = pData->GetTextures();
            UInt32 uiIndex = 0;
            for (SInt32 k = 0; k < (SInt32)uiCopies; k++)
            {
                memcpy(pkVertex + k * uiVerts, pkSrcVertex, uiVerts * sizeof(NiPoint3));
                memcpy(pkNormal + k * uiVerts, pkSrcNormal, uiVerts * sizeof(NiPoint3));
                memcpy(pkColor + k * uiVerts, pkSrcColor, uiVerts * sizeof(NiColorA));
                memcpy(pkUV + k * uiVerts, pkSrcUV, uiVerts * sizeof(NiPoint2));
                float fInstance = (float)k;
                for (SInt32 v = 0; v < (SInt32)uiVerts; v++)
                    pfInstance[k * uiVerts + v] = fInstance;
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
        NiTexturingProperty* pTexturing = (NiTexturingProperty*)pShape->GetProperty(NiProperty::TEXTURING);
        if (pTexturing)
        {
            NiTexturingProperty::Map* pMap = pTexturing->GetBaseMap();
            if (pMap && pMap->GetTexture())
                pbasetexture = pMap->GetTexture();
        }
        NiAlphaProperty* pAlpha = (NiAlphaProperty*)pShape->GetProperty(NiProperty::ALPHA);
        UInt8 ucRef = 0;
        if (pAlpha)
            ucRef = pAlpha->GetTestRef();
        else
            pAlpha = new NiAlphaProperty;
        pAlpha->SetTestRef(ucRef);
        pAlpha->SetAlphaBlending(true);
        pAlpha->SetAlphaTesting(true);
        pAlpha->SetTestMode(NiAlphaProperty::TEST_GREATER);
        NiAlphaProperty* pFarAlpha = new NiAlphaProperty;
        pFarAlpha->SetTestRef(ucRef);
        pFarAlpha->SetAlphaBlending(false);
        pFarAlpha->SetAlphaTesting(true);
        pFarAlpha->SetTestMode(NiAlphaProperty::TEST_GREATER);
        NiProperty* pStencil = pShape->GetProperty(NiProperty::STENCIL);
        NiBound kbound = pShape->GetModelData()->GetBound();
        pGeom = pCachedGeom;
        pGeom->bTristrip = bStrips;
        pGeom->spTriGeomData = pNewData;
        pGeom->pInstanceIndex = pfInstance;
        pGeom->iVertices = uiVerts;
        pGeom->spBaseTexture = (NiTexture*)pbasetexture;
        pGeom->spAlphaNoBlend = pFarAlpha;
        pGeom->spAlphaBlend = pAlpha;
        pGeom->spStencil = pStencil;
        pGeom->fBoundRadius = kbound.m_fRadius;
        pGeom->iMaxInstanceCount = usCopies;
        pGeom->usInstanceTriCount = (UInt16)uiIndices;
        pGeom->bBillboard = false;
        if (pNode && pNode->DynamicCast(&NiBillboardNode::ms_RTTI))
            pGeom->bBillboard = true;
        pModelLoader->ReleaseFile(apGrassParam->pcGeomFilename);
    }
    return pCachedGeom;
}

// GLOBAL PC1.2.1 0x00B43348 XB1.2.1 ? PC1.2 0x00B9EE88 PC1.1 0x00B6922C PC1.0 0x00B4F5AC XB1.0 ?. Name src: inferred
UInt32 g_uiGrassGeometryCount;
// Finds or creates a grass pool with free instances for the key block.

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C4B50 XB1.2.1 0x826D69F8 PC1.2 0x007D3570 PC1.1 0x00863770 PC1.0 0x00863640 XB1.0 ?.
UInt16 TallGrassShaderProperty::GetGrassGroup(const TallGrassShaderProperty::GrassParam* apGrassParam, UInt32 aiCellX, UInt32 aiCellY, TallGrassGroup** apGrassGroup, NiNode* apGrassNode)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GRASS_WATER);   // the render thread reads the grass groups this changes
#endif
    *apGrassGroup = 0;
    TallGrassShaderProperty::CachedGeometry* pGeometry = TallGrassShaderProperty::GetCachedGeometry(apGrassParam);
    if (!pGeometry)
        return 0;
    TallGrassShaderProperty::CachedGrass* pgrass = 0;
    if (!g_kCachedGrassMap.GetAt(apGrassParam->iGrassID, pgrass))
    {
        pgrass = new TallGrassShaderProperty::CachedGrass;
        pgrass->spCachedLowGeometry = pGeometry;
        pgrass->kGrassParam = *apGrassParam;
        g_kCachedGrassMap.SetAt(apGrassParam->iGrassID, pgrass);
    }
    NiTPointerList<TallGrassGroup*>& kGroups = pgrass->pLowGrassGroupList;
    NiTListIterator kIter = kGroups.GetHeadPos();
    while (!*apGrassGroup && kIter)
    {
        TallGrassGroup* pGroup = kGroups.GetNext(kIter);
        if (pGroup->iInstanceCount != pGroup->iMaxInstanceCount && aiCellX == pGroup->iCellCoord[0] && aiCellY == pGroup->iCellCoord[1])
        {
            *apGrassGroup = pGroup;
            break;
        }
    }
    if (!*apGrassGroup || !(UInt16)((*apGrassGroup)->iMaxInstanceCount - (*apGrassGroup)->iInstanceCount))
    {
        *apGrassGroup = new TallGrassGroup(pGeometry, aiCellX, aiCellY, false);
        g_uiGrassGeometryCount++;
        (*apGrassGroup)->SetGrassParam(apGrassParam);
        kGroups.AddTail(*apGrassGroup);
        apGrassNode->AttachChild((*apGrassGroup)->spGrassGeometry, true);
    }
    return (*apGrassGroup)->iMaxInstanceCount - (*apGrassGroup)->iInstanceCount;
}

// FUNCTION PC1.2.1 0x007C2C30 XB1.2.1 0x826D54E8 PC1.2 0x007D15B0 PC1.1 0x008613F0 PC1.0 0x00861280 XB1.0 ?.
TallGrassShaderProperty::TallGrassShaderProperty()
{
    spTerrainChunk = 0;
    pGroup = 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C3240 XB1.2.1 0x826D5598 PC1.2 0x007D1C60 PC1.1 0x00861D30 PC1.0 0x00861BC0 XB1.0 ?.
BSShaderProperty::RenderPassList* TallGrassShaderProperty::GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* asCount, bool abUpdateList)
{
    if (iLastRenderPassState != aiEnabledPasses)
    {
        ClearRenderPasses();
        UInt16 usLightCount = TallGrassShaderProperty::bPointLighting ? GetNumberofActiveNonShadowLights() : 0;
        if (BSShaderManager::eShaderLevel >= 2 && !BSShaderManager::bHDR)
        {
            if (usLightCount > 0)
            {
                ShadowSceneLight* pLight = GetFirstActiveNonShadowLight();
                RenderPass* pPass = new RenderPass(apGeom, BSSM_GRASSPT_NOALPHABLEND, 1, 1, pLight);
                pRenderPassList.AddHead(pPass);
            }
            else
            {
                RenderPass* pPass = new RenderPass(apGeom, BSSM_GRASS_NOALPHABLEND, 1, 0, 0);
                pRenderPassList.AddHead(pPass);
            }
        }
        else
        {
            if (usLightCount > 0)
            {
                ShadowSceneLight* pLight = GetFirstActiveNonShadowLight();
                RenderPass* pPass = new RenderPass(apGeom, BSSM_GRASSPT, 1, 1, pLight);
                pRenderPassList.AddHead(pPass);
            }
            else
            {
                RenderPass* pPass = new RenderPass(apGeom, BSSM_GRASS, 1, 0, 0);
                pRenderPassList.AddHead(pPass);
            }
        }
        if (BSShaderManager::GetShadows())
        {
            ShadowSceneLight* pLight = GetFirstActiveLight();
            if (pLight)
            do
            {
                if (pLight->bCastShadow)
                {
                    RenderPass* pShadow = new RenderPass(apGeom, BSSM_ZONLY, 0, 1, pLight);
                    pShadow->usPassEnum = BSSM_GRASS_SIMPLESHADOW;
                    pRenderPassList.AddHead(pShadow);
                }
                pLight = GetNextActiveLight();
            } while (pLight);
        }
        iLastRenderPassState = ((UInt16)BSShaderManager::usRenderMode << 8) | aiEnabledPasses;
    }
    return &pRenderPassList;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C2DF0 XB1.2.1 ? PC1.2 0x007D1760 PC1.1 0x00861580 PC1.0 0x008614B0 XB1.0 ?.
void TallGrassShaderProperty::CopyMembers(TallGrassShaderProperty* pDest, NiCloningProcess& arCloneData)
{
    BSShaderLightingProperty::CopyMembers(pDest, arCloneData);
    pDest->spTerrainChunk = spTerrainChunk;
    pDest->spBaseTexture = spBaseTexture;
    pDest->TextureClampMode = TextureClampMode;
    pDest->uiPadAC = uiPadAC;
    pDest->pGroup = pGroup;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C34D0 XB1.2.1 0x826D5C18 PC1.2 0x007D1EF0 PC1.1 0x00861FC0 PC1.0 0x00861E50 XB1.0 ?.
NiObject* TallGrassShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    TallGrassShaderProperty* pClone = new TallGrassShaderProperty;
    CopyMembers(pClone, arCloneData);
    return pClone;
}

// FUNCTION PC1.2.1 0x007C2D00 XB1.2.1 0x826D5078 PC1.2 0x007D1670 PC1.1 0x008614A0 PC1.0 0x008613D0 XB1.0 ?.
TallGrassShaderProperty::~TallGrassShaderProperty()
{
    spTerrainChunk = 0;
    pGroup = 0;
}

// Whether an entry of the cache lists the given value.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C2EC0 XB1.2.1 0x826D5190 PC1.2 0x007D1830 PC1.1 0x00861650 PC1.0 0x00861580 XB1.0 ?.
bool TallGrassShaderProperty::ContainsChunk(UInt32 aiGrassID, long alTerrainChunkSeed)
{
    TallGrassShaderProperty::CachedGrass* pgrass = 0;
    if (!g_kCachedGrassMap.GetAt(aiGrassID, pgrass))
        return false;
    NiTListIterator kPos = pgrass->kTerrainChunkList.GetHeadPos();
    while (kPos)
    {
        if (pgrass->kTerrainChunkList.GetNext(kPos) == alTerrainChunkSeed)
            return true;
    }
    return false;
}

// Name src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 0x007C4CE0 XB1.2.1 0x826D6C60 PC1.2 0x007D3700 PC1.1 0x008634E0 PC1.0 0x008633B0 XB1.0 ?.
void TallGrassShaderProperty::RemoveAllGrass()
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GRASS_WATER);   // the render thread reads the grass groups this changes
#endif
    NiTMapIterator kiter = g_kCachedGrassMap.GetFirstPos();
    TallGrassShaderProperty::CachedGrass* pcgrass = 0;
    unsigned long ikey = 0;
    if (g_kCachedGrassMap.GetCount() > 0 && kiter)
    {
        do
        {
            g_kCachedGrassMap.GetNext(kiter, ikey, pcgrass);
            if (pcgrass)
                delete pcgrass;
        } while (kiter);
    }
    g_kCachedGrassMap.RemoveAll();
    g_uiGrassGeometryCount = 0;
    g_iShaderVertexUsed = 0;
}

// Frees the unlocked auxiliary cache entries.
// Name src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 0x007C4D90 XB1.2.1 0x826D6D50 PC1.2 0x007D37B0 PC1.1 0x00863590 PC1.0 0x00863460 XB1.0 ?.
void TallGrassShaderProperty::ClearStaticMaps()
{
    TallGrassShaderProperty::RemoveAllGrass();
    NiTMapIterator kiter = g_kCachedGrassGeometryMap.GetFirstPos();
    NiPointer<TallGrassShaderProperty::CachedGeometry> pcache;
    const char* pckey = 0;
    if (g_kCachedGrassGeometryMap.GetCount() > 0)
    {
        while (kiter)
        {
            g_kCachedGrassGeometryMap.GetNext(kiter, pckey, pcache);
            if (pcache != 0 && !pcache->bQueued)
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
        g_kCachedGrassGeometryMap.RemoveAll();
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C3980 XB1.2.1 0x826D5C98 PC1.2 0x007D23A0 PC1.1 0x00863200 PC1.0 0x008630D0 XB1.0 ?.
void TallGrassShaderProperty::RemoveFromTerrainChunk(long alTerrainChunkSeed)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GRASS_WATER);   // the render thread reads the grass groups this changes
#endif
    NiTMapIterator pPos = g_kCachedGrassMap.GetFirstPos();
    TallGrassShaderProperty::CachedGrass* pEntry = 0;
    unsigned long uiKey;
    if (g_kCachedGrassMap.GetCount() <= 0 || !pPos)
        return;
    do
    {
        g_kCachedGrassMap.GetNext(pPos, uiKey, pEntry);
        if (pEntry)
        {
            NiTListIterator kSearch = pEntry->kTerrainChunkList.GetHeadPos();
            bool bFound = false;
            while (kSearch)
            {
                if (pEntry->kTerrainChunkList.GetNext(kSearch) == alTerrainChunkSeed)
                {
                    bFound = true;
                    break;
                }
            }
            if (bFound)
            {
                NiTListIterator kPools = pEntry->pLowGrassGroupList.GetHeadPos();
                while (kPools)
                {
                    NiTListIterator kCurrent = kPools;
                    TallGrassGroup* pGroup = pEntry->pLowGrassGroupList.GetNext(kPools);
                    if (pGroup && !pGroup->RemoveTerrainChunk(alTerrainChunkSeed))
                    {
                        pEntry->pLowGrassGroupList.RemovePos(kCurrent);
                        delete pGroup;
                        g_uiGrassGeometryCount--;
                    }
                }
            }
            NiTList<long>& kChunks = pEntry->kTerrainChunkList;
            NiTListIterator kId = kChunks.FindPos(alTerrainChunkSeed);
            if (kId)
                kChunks.RemovePos(kId);
        }
    }
    while (pPos);
}
