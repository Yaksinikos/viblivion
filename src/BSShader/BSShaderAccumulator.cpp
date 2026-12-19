// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/bsshaderaccumulator.cpp).
#include "BSHavok/bhkBlendController.h"
#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiMain/WorldSnap.h"
#include "RenderThread.h"
#endif
#ifdef VIBLIVION
#include "FpsUnlock.h"
#include <vector>
#endif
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
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/ParticleShaderProperty.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#ifdef VIBLIVION
#include "BSShader/GeometryDecalShaderProperty.h"
#endif
#include "BSShader/DebugShader.h"
#include "BSShader/Lighting30Shader.h"
#include "BSShader/MapShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "BSShared/BSWindModifier.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#endif
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX92DBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElementsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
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
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/BSFogProperty.h"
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
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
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
#include "BSShader/ShaderBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "BSShader/BlurShader.h"
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
#include "BSShader/CopyShader.h"
#include "BSShader/DistantLODShader.h"
#include "BSShader/GeometryDecalShader.h"
#include "BSShader/GethitShader.h"
#include "BSShader/HairShader.h"
#include "BSShader/HDRShader.h"
#include "BSShader/MenuBGShader.h"
#include "BSShader/ParallaxShader.h"
#include "BSShader/ParticleShader.h"
#include "BSShader/PrecipitationShader.h"
#include "BSShader/RefractionShader.h"
#include "BSShader/SkinShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStageGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBackToFrontAccumulator.h"

// INIT PC1.2.1 0x00A10D20 XB1.2.1 ? PC1.2 0x00A042F0 PC1.1 0x009EE160 PC1.0 0x009DCB10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42CEC XB1.2.1 0x82A873D8 PC1.2 0x00B9E824 PC1.1 0x00B691B8 PC1.0 0x00B4F538 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSShaderAccumulator, NiAlphaAccumulator);

// Element type and name unknown.
// INIT PC1.2.1 0x00A10D40 XB1.2.1 ? PC1.2 0x00A04310 PC1.1 0x009EE180 PC1.0 0x009DCB30 XB1.0 ?.
// DEST PC1.2.1 0x00A27080 XB1.2.1 ? PC1.2 0x00A26700 PC1.1 0x009FAF60 PC1.0 0x009E98F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42CF8 XB1.2.1 ? PC1.2 0x00B9E830 PC1.1 0x00B691C0 PC1.0 0x00B4F540 XB1.0 ?. Name src: inferred
NiPointer<NiRefObject> g_aspStencilViewElements[17];

// INIT PC1.2.1 0x00A10D70 XB1.2.1 ? PC1.2 0x00A04340 PC1.1 0x009EE1B0 PC1.0 0x009DCB60 XB1.0 ?.
// DEST PC1.2.1 0x00A270A0 XB1.2.1 ? PC1.2 0x00A26720 PC1.1 0x009FAF80 PC1.0 0x009E9910 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42CF4 XB1.2.1 ? PC1.2 0x00B9E82C PC1.1 0x00B69204 PC1.0 0x00B4F584 XB1.0 ?. Name src: inferred
NiPointer<NiRefObject> g_spPendingCapture;

// GLOBAL PC1.2.1 0x00B2BB7C XB1.2.1 ? PC1.2 0x00B26844 PC1.1 0x00AE765C PC1.0 0x00AD204C XB1.0 ?. Name src: inferred
bool g_bSortByModelData = true;
// GLOBAL PC1.2.1 0x00B42CBC XB1.2.1 ? PC1.2 0x00B9E7F4 PC1.1 0x00B6918C PC1.0 0x00B4F50C XB1.0 ?. Name src: inferred
UInt32 g_uiAccumBatchCount;
// GLOBAL PC1.2.1 0x00B42CB4 XB1.2.1 ? PC1.2 0x00B9E7EC PC1.1 0x00B69184 PC1.0 0x00B4F504 XB1.0 ?. Name src: inferred
UInt32 g_uiAccumTriangleCount;
// Orders queued passes by the key at +0xB4 of their geometry.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007AA390 XB1.2.1 ? PC1.2 0x007B8D80 PC1.1 0x00859940 PC1.0 0x00859800 XB1.0 ?.
int BSShaderAccumulator::ModelDataSort(const void* apLeft, const void* apRight)
{
    BSShaderProperty::RenderPass* pLeft = *(BSShaderProperty::RenderPass**)apLeft;
    BSShaderProperty::RenderPass* pRight = *(BSShaderProperty::RenderPass**)apRight;
    if (pRight->pGeometry->GetModelData() == pLeft->pGeometry->GetModelData())
        return 0;
    return pLeft->pGeometry->GetModelData() < pRight->pGeometry->GetModelData() ? -1 : 1;
}

// GLOBAL PC1.2.1 0x00B42CE8 XB1.2.1 ? PC1.2 0x00B9E820 PC1.1 0x00B691B5 PC1.0 0x00B4F535 XB1.0 ?. Name src: OR PDB
bool BSShaderAccumulator::bWaterReflection;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x007AC9A0 XB1.2.1 0x826C3AB0 PC1.2 0x007BB340 PC1.1 0x00859C10 PC1.0 0x00859AF0 XB1.0 ?.
void BSShaderAccumulator::RenderPassList(UInt32 aiPassEnum, bool abAlphaPass)
{
    UInt16 usIndex = (UInt16)aiPassEnum;
    if (BSShaderAccumulator::bWaterReflection)
    {
        if (aiPassEnum == 0x49)
            aiPassEnum = 0x48;
        else if (aiPassEnum == 0x16F)
            aiPassEnum = 0x16E;
    }
    NiD3DShader* pDefault = BSShaderManager::GetSDInfo(1)->spShader;
    if (!(akPassLists[usIndex].Allocator.m_uiCount > 0))
        return;
    NiGeometry* pFirst = akPassLists[usIndex].pHead->tElement->pGeometry;
    NiD3DShader* pShader = (NiD3DShader*)(NiShader*)pFirst->GetShader();
    NiD3DShader* pSetupShader = 0;
    NiD3DShader* pSetupShader2 = 0;
    if (pShader)
    {
        if (pShader->GetShaderType() >= 1 && pShader->GetShaderType() <= 5)
        {
            pSetupShader = pShader;
            ShadowLightShader::EnableConstantsForPass(aiPassEnum, abAlphaPass);
            pShader->m_spVertexConstantMap->SortByEnabled();
            pShader->m_spPixelConstantMap->SortByEnabled();
            if (pShader != pDefault)
            {
                pDefault->m_spVertexConstantMap->SortByEnabled();
                pDefault->m_spPixelConstantMap->SortByEnabled();
            }
        }
        else if (pShader->GetShaderType() == 0x1B)
        {
            pSetupShader2 = pShader;
            Lighting30Shader::EnableConstantsForPass(aiPassEnum, abAlphaPass);
            pShader->m_spVertexConstantMap->SortByEnabled();
            pShader->m_spPixelConstantMap->SortByEnabled();
        }
    }
    if (g_bSortByModelData)
    {
        if (aiPassEnum == 0x48 || aiPassEnum == 0x49 || (aiPassEnum >= 0x168 && aiPassEnum <= 0x175))
        {
            akPassLists[usIndex].Sort(ModelDataSort);
            pBatchRenderer->RenderShadowLightPassList(&akPassLists[usIndex], aiPassEnum);
            return;
        }
        if (aiPassEnum == 0xC || aiPassEnum == 0xD || (aiPassEnum >= BSSM_GRASS && aiPassEnum <= BSSM_GRASS_SIMPLESHADOW))
        {
            akPassLists[usIndex].Sort(ModelDataSort);
            pBatchRenderer->RenderTallGrassPassList(&akPassLists[usIndex], aiPassEnum);
            return;
        }
        if (aiPassEnum == 0x54 || aiPassEnum == 0x5F || aiPassEnum == 0x6A || aiPassEnum == 0x75 || aiPassEnum == 0x82 || aiPassEnum == 0x90 || aiPassEnum == 0x9D
            || aiPassEnum == 0xAA || aiPassEnum == 0xB8 || aiPassEnum == 0xC5 || aiPassEnum == 0xD2 || aiPassEnum == 0xDF || aiPassEnum == 0xEE || aiPassEnum == 0xF5
            || aiPassEnum == 0xFC || aiPassEnum == 0x103 || aiPassEnum == 0x10B || aiPassEnum == 0x11B || aiPassEnum == 0x122 || aiPassEnum == 0x129
            || aiPassEnum == BSSM_FOG_Sb || aiPassEnum == 0x18 || aiPassEnum == 0x2F || aiPassEnum == 0x30 || aiPassEnum == 0x33 || aiPassEnum == 0xE7
            || aiPassEnum == 0x113 || aiPassEnum == 0x114)
        {
            akPassLists[usIndex].Sort(ModelDataSort);
            pBatchRenderer->RenderSpeedTreeBranchPassList(&akPassLists[usIndex], aiPassEnum);
            return;
        }
        if (aiPassEnum == 0xE)
        {
            akPassLists[usIndex].Sort(ModelDataSort);
            pBatchRenderer->RenderTransformPassList(&akPassLists[usIndex], 0xE);
            return;
        }
        if (aiPassEnum == BSSM_ADT_Sbb)
        {
            akPassLists[usIndex].Sort(ModelDataSort);
            pBatchRenderer->RenderAlphaTestPassList(&akPassLists[usIndex], BSSM_ADT_Sbb);
            return;
        }
    }
    // The first item is drawn before the shader setup, the rest after it.
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::ListItem* pPos = akPassLists[usIndex].pHead;
    BSShaderProperty::RenderPass* pPass = akPassLists[usIndex].GetNext(pPos);
    BSTPersistentList<NiTPointerAllocator<unsigned int >, NiGeometry * >::ListItem* pFound = 0;
    if (BSShaderManager::bOcclusionQuery)
    {
        BSTPersistentList<NiTPointerAllocator<unsigned int >, NiGeometry * >::ListItem* pFindPos = pVolumetricFogGeometry.pHead;
        while (pFindPos)
        {
            BSTPersistentList<NiTPointerAllocator<unsigned int >, NiGeometry * >::ListItem* pSavePos = pFindPos;
            if (pPass->pGeometry == pVolumetricFogGeometry.GetNext(pFindPos))
            {
                pFound = pSavePos;
                break;
            }
        }
    }
    if (!pFound)
    {
        if ((aiPassEnum >= 0x160 && aiPassEnum <= 0x162) || (aiPassEnum >= 0x156 && aiPassEnum <= 0x158))
            pRenderedGeometryCache.AddTail(pPass->pGeometry);
        else
        {
            if (b1stPerson && (pSetupShader || pSetupShader2))
                pRendered1stPersonGeometryCache.AddTail(pPass->pGeometry);
            DrawPass(pPass, aiPassEnum);
        }
        ++g_uiAccumBatchCount;
        g_uiAccumTriangleCount += ((NiTriBasedGeom*)pPass->pGeometry)->GetActiveTriangleCount();
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: each drawn pass leaves the list right away (no RemoveAll at the end).
    if (!BSShaderAccumulator::bFreezeGeometryBatch)
        akPassLists[usIndex].RemoveHead();
#endif
    if (pSetupShader)
        EnableConstantsForPassKey(aiPassEnum);
    else if (pSetupShader2)
        Lighting30Shader::DisableNonVolatileConstantsForPass(aiPassEnum);
    while (pPos)
    {
#ifdef VIBLIVION
        // look-ahead, one level of the pointer chain per item: node and pass four on, geometry three on, properties
        // and model data two on, buffer data one on, then its VB chips (IsVBChipValid, PackGeometryBuffer)
        BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::ListItem* p1 = pPos->pNext;
        BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::ListItem* p2 = p1 ? p1->pNext : 0;
        BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::ListItem* p3 = p2 ? p2->pNext : 0;
        if (p3)
        {
            VIBLIVION_PREFETCH(p3->pNext);
            VIBLIVION_PREFETCH(p3->tElement);
        }
        if (p2 && p2->tElement)
        {
            const char* pGeom = (const char*)p2->tElement->pGeometry;
            VIBLIVION_PREFETCH(pGeom);
            VIBLIVION_PREFETCH(pGeom + 64);
            VIBLIVION_PREFETCH(pGeom + 128);
            VIBLIVION_PREFETCH(pGeom + 192);
        }
        if (NiGeometry* pGeom = p1 && p1->tElement ? p1->tElement->pGeometry : 0)
        {
            pGeom->PrefetchPropertyList();
            VIBLIVION_PREFETCH(pGeom->GetPropertyStateP());
            VIBLIVION_PREFETCH(pGeom->GetModelData());
            if (NiGeometryData* pData = pGeom->GetModelData())
                VIBLIVION_PREFETCH(pData->GetRendererData());
        }
        if (NiGeometry* pGeom = pPos->tElement ? pPos->tElement->pGeometry : 0)
            if (NiGeometryData* pData = pGeom->GetModelData())
                if (const NiGeometryBufferData* pBuff = (const NiGeometryBufferData*)pData->GetRendererData())
                {
                    pBuff->PrefetchVBChips();
                    pBuff->PrefetchVBChip0();
                }
#endif
        pPass = akPassLists[usIndex].GetNext(pPos);
        BSTPersistentList<NiTPointerAllocator<unsigned int >, NiGeometry * >::ListItem* pFound = 0;
        if (BSShaderManager::bOcclusionQuery)
        {
            BSTPersistentList<NiTPointerAllocator<unsigned int >, NiGeometry * >::ListItem* pFindPos = pVolumetricFogGeometry.pHead;
            while (pFindPos)
            {
                BSTPersistentList<NiTPointerAllocator<unsigned int >, NiGeometry * >::ListItem* pSavePos = pFindPos;
                if (pPass->pGeometry == pVolumetricFogGeometry.GetNext(pFindPos))
                {
                    pFound = pSavePos;
                    break;
                }
            }
        }
        if (!pFound)
        {
            if ((aiPassEnum >= 0x160 && aiPassEnum <= 0x162) || (aiPassEnum >= 0x156 && aiPassEnum <= 0x158))
                pRenderedGeometryCache.AddTail(pPass->pGeometry);
            else
            {
                if (b1stPerson && (pSetupShader || pSetupShader2))
                    pRendered1stPersonGeometryCache.AddTail(pPass->pGeometry);
                DrawPass(pPass, aiPassEnum);
            }
            ++g_uiAccumBatchCount;
            g_uiAccumTriangleCount += ((NiTriBasedGeom*)pPass->pGeometry)->GetActiveTriangleCount();
        }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (!BSShaderAccumulator::bFreezeGeometryBatch)
            akPassLists[usIndex].RemoveHead();
#endif
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (!BSShaderAccumulator::bFreezeGeometryBatch)
    {
        akPassLists[usIndex].RemoveAll();
    }
#endif
}

namespace rhi { class Query; }
// Occlusion query entry. Name src: EXE
// Type location src: FNV PDB.
struct ReferenceVolume
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ReferenceVolume(const NiBound& arBound, UInt32 auiKey)
    {
        m_kBound.SetCenterAndRadius(arBound.GetCenter(), arBound.GetRadius());
        m_uiKey = auiKey;
        m_pQuery = 0;
        m_bVisible = false;
        m_bPending = false;
        bRunTest = true;
        m_uiPixelCount = 0;
    }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~ReferenceVolume()
    {
        if (m_pQuery)
        {
            m_pQuery->Release();
            m_pQuery = 0;
        }
    }

    NiBound m_kBound;            // 00. Name src: inferred
    UInt32 m_uiKey;              // 10. Name src: inferred
    rhi::Query* m_pQuery;   // 14. Name src: inferred
    bool m_bVisible;             // 18. Name src: inferred
    bool m_bPending;             // 19. Name src: inferred
    bool bRunTest;               // 1A. Name src: inferred
    UInt8 m_pad1B;  // Name src: inferred
    UInt32 m_uiPixelCount;       // 1C. Name src: inferred
};

// GLOBAL PC1.2.1 0x00B42CDE XB1.2.1 ? PC1.2 0x00B9E816 PC1.1 0x00B691AA PC1.0 0x00B4F52A XB1.0 ?. Name src: inferred
bool g_bHDRCapture;
// GLOBAL PC1.2.1 0x00B42CDF XB1.2.1 ? PC1.2 0x00B9E817 PC1.1 0x00B691AB PC1.0 0x00B4F52B XB1.0 ?. Name src: inferred
bool g_bHDRCaptureActive;
// GLOBAL PC1.2.1 0x00B42CAC XB1.2.1 ? PC1.2 0x00B9E7E4 PC1.1 0x00B6917C PC1.0 0x00B4F4FC XB1.0 ?. Name src: FNV PDB
UInt32 BSShaderAccumulator::lWaitForBoundVolumeQueryLoops;

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007AA3C0 XB1.2.1 0x826C2688 PC1.2 0x007B8DB0 PC1.1 0x00859970 PC1.0 0x00859830 XB1.0 ?.
bool BSShaderAccumulator::IsBoundVolumeOccluded(UInt32 auiReferenceID, bool abRunTest)
{
    if (auiReferenceID == uiLastOcclusionRef)
        return bLastOcclusionResult;

    ReferenceVolume* pEntry = 0;
    NiTListIterator pNode = ReferenceVolumeList.GetHeadPos();
    while (pNode)
    {
        ReferenceVolume* pElement = ReferenceVolumeList.GetNext(pNode);
        if (pElement && pElement->m_uiKey == auiReferenceID)
        {
            pEntry = pElement;
            break;
        }
    }
    if (!pEntry)
        return false;

    if (pEntry->m_bPending)
    {
        if (abRunTest)
        {
            if (g_bHDRCapture && pEntry->m_pQuery)
            {
                UInt32 ddata;
                long hr;
                do
                {
                    hr = pEntry->m_pQuery->GetData(&ddata, 4, 1);
                    BSShaderAccumulator::lWaitForBoundVolumeQueryLoops++;
                } while (hr == 1);
                if (hr == 0)
                {
                    pEntry->m_bVisible = ddata == 0;
                    pEntry->m_uiPixelCount = ddata;
                }
                else
                {
                    pEntry->m_pQuery->Release();
                    pEntry->m_pQuery = 0;
                    pEntry->m_uiPixelCount = 999999;
                    pEntry->m_bVisible = false;
                }
            }
            else if (g_bHDRCaptureActive)
            {
                pEntry->m_bVisible = false;
                pEntry->m_uiPixelCount = 999999;
            }
            pEntry->m_bPending = false;
        }
        if (pEntry->m_bPending)
            return pEntry->m_bVisible;
    }
    uiLastOcclusionRef = auiReferenceID;
    bLastOcclusionResult = pEntry->m_bVisible;
    return pEntry->m_bVisible;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007AA4A0 XB1.2.1 ? PC1.2 0x007B8E90 PC1.1 0x00859A50 PC1.0 0x00859910 XB1.0 ?.
UInt32 BSShaderAccumulator::GetBoundVolumePixelCount(UInt32 auiReferenceID)
{
    NiTListIterator pNode = ReferenceVolumeList.GetHeadPos();
    while (pNode)
    {
        ReferenceVolume* pElement = ReferenceVolumeList.GetNext(pNode);
        if (pElement && pElement->m_uiKey == auiReferenceID)
            return pElement->m_uiPixelCount;
    }
    return 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007ABBC0 XB1.2.1 0x826C4F98 PC1.2 0x007BA560 PC1.1 0x00859670 PC1.0 0x00859530 XB1.0 ?.
void BSShaderAccumulator::RenderImmediateGroup(ImmediateGeometryGroup* apGroup)
{
    if (!apGroup)
        return;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: the list has no free-item cache, each item is popped right after it is drawn.
    NiGeometry* pkGeom = apGroup->kImmediate.Allocator.m_uiCount ? apGroup->kImmediate.pHead->tElement : 0;
    while (pkGeom)
    {
        pkGeom->RenderImmediate(NiRenderer::GetRenderer());
        apGroup->kImmediate.RemoveHead();
        pkGeom = apGroup->kImmediate.Allocator.m_uiCount ? apGroup->kImmediate.pHead->tElement : 0;
    }
#else
    if (apGroup->kImmediate.Allocator.m_uiCount)
    {
        BSTPersistentList<NiTPointerAllocator<unsigned int >, NiGeometry * >::ListItem* pkNode = apGroup->kImmediate.pHead;
        while (pkNode)
            apGroup->kImmediate.GetNext(pkNode)->RenderImmediate(NiRenderer::GetRenderer());
        apGroup->kImmediate.RemoveAll();
    }
#endif
    RenderGroupPassList(&apGroup->kPasses, 0);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007ABAC0 XB1.2.1 0x826C4DE0 PC1.2 0x007BA460 PC1.1 0x00859580 PC1.0 0x00859440 XB1.0 ?.
void BSShaderAccumulator::RenderGroupPassList(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apList, bool abAlphaPass)
{
    if (!apList || !apList->Allocator.m_uiCount)
        return;
    apList->Sort(EnumDataSort);
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::ListItem* pkNode = apList->pHead;
    if (pkNode)
    {
        BSShaderProperty::RenderPass* pkPass = apList->GetNext(pkNode);
        while (pkPass)
        {
            NiD3DShader* pkShader = (NiD3DShader*)(NiShader*)pkPass->pGeometry->GetShader();
            UInt32 uiPass = pkPass->usPassEnum;
            if (pkShader)
            {
                if (pkShader->GetShaderType() >= 1 && pkShader->GetShaderType() <= 5)
                {
                    ShadowLightShader::EnableConstantsForPass(uiPass, abAlphaPass);
                    pkShader->m_spVertexConstantMap->SortByEnabled();
                    pkShader->m_spPixelConstantMap->SortByEnabled();
                }
                else if (pkShader->GetShaderType() == 0x1B)
                {
                    Lighting30Shader::EnableConstantsForPass(uiPass, abAlphaPass);
                    pkShader->m_spVertexConstantMap->SortByEnabled();
                    pkShader->m_spPixelConstantMap->SortByEnabled();
                }
            }
            while (pkPass && (UInt16)uiPass == pkPass->usPassEnum)
            {
                DrawPass(pkPass, uiPass);
                pkPass = pkNode ? apList->GetNext(pkNode) : 0;
            }
        }
    }
    apList->RemoveAll();
}

// The ReferenceVolumeList member: the ctor emits its vtable.
// FUNCTION PC1.2.1 0x007AA9D0 XB1.2.1 ? PC1.2 0x007B9370 PC1.1 0x008588A0 PC1.0 0x00859AB0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007AA4D0 XB1.2.1 0x826C27D0 PC1.2 0x007B8EC0 PC1.1 0x00859A80 PC1.0 0x00859940 XB1.0 ?.
void BSShaderAccumulator::ClearAllBoundVolumes()
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread's FinishAccumulating walks this list
    ApplyVolumeUpdates();   // a touch that found the frame done did not apply them, and they point at these volumes
#endif
    while (ReferenceVolumeList.GetSize())
    {
        delete ReferenceVolumeList.GetHead();
        ReferenceVolumeList.RemoveHead();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007AA380 XB1.2.1 0x826C2668 PC1.2 0x007B8D70 PC1.1 0x00859930 PC1.0 0x008597F0 XB1.0 ?.
bool BSShaderAccumulator::IsGroupingAlphas()
{
    return (SInt32)uiFadeDepth > 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007AB960 XB1.2.1 0x826C4C50 PC1.2 0x007BA300 PC1.1 0x0085AE40 PC1.0 0x0085AD20 XB1.0 ?.
void BSShaderAccumulator::StartGroupingAlphas(const NiBound& aBound)
{
    if (!uiFadeDepth && m_pkCamera)
    {
        BSFadeGroup* pkGroup = new BSFadeGroup;
        pkGroup->RemoveAll();
#if OBLIVION_VERSION < OBLIVION_1_2_0214  // 1.0/1.1 call the camera direction getter in each arm
        if (m_bSortByClosestPoint)
            pkGroup->fDepth = aBound.m_kCenter * m_pkCamera->GetWorldDirection() - aBound.m_fRadius;
        else
            pkGroup->fDepth = aBound.m_kCenter * m_pkCamera->GetWorldDirection();
#else
        const NiMatrix3& kRot = m_pkCamera->GetWorldTransform().m_Rotate;
        NiPoint3 kDir(kRot.GetEntry(0, 0), kRot.GetEntry(1, 0), kRot.GetEntry(2, 0));
        if (m_bSortByClosestPoint)
            pkGroup->fDepth = (float)(aBound.m_kCenter.y * kDir.y + aBound.m_kCenter.x * kDir.x + aBound.m_kCenter.z * kDir.z) - aBound.m_fRadius;
        else
            pkGroup->fDepth = aBound.m_kCenter.y * kDir.y + aBound.m_kCenter.x * kDir.x + aBound.m_kCenter.z * kDir.z;
#endif
        bool bInserted = false;
        NiTListItem<BSFadeGroup*>* kPos = kFadeGroups.GetHeadPos();
        while (!bInserted && kPos)
        {
            NiTListItem<BSFadeGroup*>* pkItem = (NiTListItem<BSFadeGroup*>*)kPos;
            if (pkItem->m_element->fDepth < pkGroup->fDepth)
            {
                kFadeGroups.InsertBefore(kPos, pkGroup);
                bInserted = true;
            }
            kPos = pkItem->m_pkNext;
        }
        if (!bInserted)
            kFadeGroups.AddTail(pkGroup);
        pkCurrentFadeGroup = pkGroup;
    }
    uiFadeDepth++;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007ABA90 XB1.2.1 ? PC1.2 0x007BA430 PC1.1 0x0085AF70 PC1.0 0x0085AE50 XB1.0 ?.
void BSShaderAccumulator::StopGroupingAlphas()
{
    SInt32 iCount = NiMax(0, (SInt32)uiFadeDepth - 1);
    uiFadeDepth = iCount;
    if (iCount <= 0)
        pkCurrentFadeGroup = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007ABC40 XB1.2.1 0x826C5038 PC1.2 0x007BA5E0 PC1.1 0x0085CB30 PC1.0 0x0085CA00 XB1.0 ?.
BSShaderAccumulator::ImmediateGeometryGroup* BSShaderAccumulator::GetCurrentGroup()
{
    if (!pkCurrentGroup)
    {
        ImmediateGeometryGroup* pkGroup = new ImmediateGeometryGroup;
        pkGroup->kImmediate.RemoveAll();
        pkGroup->kPasses.RemoveAll();
        m_kGroups.AddTail(pkGroup);
        pkCurrentGroup = pkGroup;
    }
    return pkCurrentGroup;
}

#ifdef VIBLIVION
// Volumes main updates while the render thread draws: applied at the next sync, so a query never reads a centre from
// one frame and a radius from the next, and main doesn't wait.
struct VolumeUpdate
{
    ReferenceVolume* pVolume;
    NiBound kBound;
    bool bRunTest;
};
static std::vector<VolumeUpdate> s_kVolumeUpdates;
void ApplyVolumeUpdates()   // main, render thread idle (RenderThreadSync)
{
    for (size_t i = 0; i < s_kVolumeUpdates.size(); i++)
    {
        VolumeUpdate& r = s_kVolumeUpdates[i];
        r.pVolume->m_kBound.m_kCenter = r.kBound.m_kCenter;
        r.pVolume->m_kBound.m_fRadius = r.kBound.m_fRadius;
        r.pVolume->bRunTest = r.bRunTest;
    }
    s_kVolumeUpdates.clear();
}
#endif

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007ABD00 XB1.2.1 ? PC1.2 0x007BA6A0 PC1.1 0x0085AFE0 PC1.0 0x0085AEC0 XB1.0 ?.
void BSShaderAccumulator::AddAndUpdateBoundVolume(UInt32 auiReferenceID, const NiBound& aBound, bool abRunTest)
{
    NiTListIterator pNode = ReferenceVolumeList.GetHeadPos();
    while (pNode)
    {
        ReferenceVolume* pElement = ReferenceVolumeList.GetNext(pNode);
        if (pElement && pElement->m_uiKey == auiReferenceID)
        {
#ifdef VIBLIVION
            if (RenderThreadBusyOnMain())
            {
                VolumeUpdate kUpdate = {pElement, aBound, abRunTest};
                s_kVolumeUpdates.push_back(kUpdate);
                return;
            }
#endif
            pElement->m_kBound.m_kCenter = aBound.m_kCenter;
            pElement->m_kBound.m_fRadius = aBound.m_fRadius;
            pElement->bRunTest = abRunTest;
            return;
        }
    }
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread's FinishAccumulating walks this list
#endif
    ReferenceVolume* pvolume = new ReferenceVolume(aBound, auiReferenceID);
    ReferenceVolumeList.AddHead(pvolume);
}

// GLOBAL PC1.2.1 0x00B42CC0 XB1.2.1 ? PC1.2 0x00B9E7F8 PC1.1 0x00B69190 PC1.0 0x00B4F510 XB1.0 ?. Name src: FNV PDB
UInt32 BSShaderAccumulator::lWaitForSunQueryFrames;

extern void ResetLightSlots();
class ShadowSceneLight;

// Name src: inferred.
// FUNCTION PC1.2.1 0x007A9820 XB1.2.1 0x826C2170 PC1.2 0x007B81E0 PC1.1 0x008581E0 PC1.0 0x00858110 XB1.0 ?.
void BSShaderAccumulator::DrawPass(void* apPass, UInt16 ausPass)
{
    UInt16 usPass = ausPass;
    NiRenderer* pRenderer = NiRenderer::GetRenderer();
    BSShaderProperty::RenderPass* pPass = (BSShaderProperty::RenderPass*)apPass;
    g_iShaderMode = usPass;
    BSShaderManager::pCurrentRenderPass = pPass;
    BSShaderLightingProperty* pProperty = (BSShaderLightingProperty*)pPass->pGeometry->GetProperty(NiProperty::SHADE);
    if (pProperty && (SInt32)pProperty->GetShaderPropertyType() >= 1 && (SInt32)pProperty->GetShaderPropertyType() <= 10)
    {
        float fValue = pProperty->fForcedDarkness;
        if ((usPass < BSSM_DEPTHMAP || usPass > BSSM_DEPTHMAP_SAt) && usPass != BSSM_3XDEPTHMAP && usPass != BSSM_3XDEPTHMAP_S)
            ResetLightSlots();
        for (UInt8 i = 0; i < pPass->ucMaxNumLights; i++)
            SetSceneLight(i, pPass->ppSceneLights[i], fValue);
    }
    pPass->pGeometry->RenderImmediate(pRenderer);
}

// Screen polygon covering the viewport at depth 0.1.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007A98E0 XB1.2.1 0x826C24F0 PC1.2 0x007B82A0 PC1.1 0x00858290 PC1.0 0x008581C0 XB1.0 ?.
NiScreenPolygon* BSShaderAccumulator::CreateShadowOverlay()
{
    NiPoint3 akVertex[4];
    akVertex[0].x = -1.0f;
    akVertex[0].y = -1.0f;
    akVertex[0].z = 0.1f;
    akVertex[1].x = 1.0f;
    akVertex[1].y = -1.0f;
    akVertex[1].z = 0.1f;
    akVertex[2].x = 1.0f;
    akVertex[2].y = 1.0f;
    akVertex[2].z = 0.1f;
    akVertex[3].x = -1.0f;
    akVertex[3].y = 1.0f;
    akVertex[3].z = 0.1f;
    return new NiScreenPolygon(4, akVertex, 0, 0);
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007A99F0 XB1.2.1 0x826C2590 PC1.2 0x007B83B0 PC1.1 0x008583B0 PC1.0 0x008582E0 XB1.0 ?.
void BSShaderAccumulator::EvaluateSunOcclusionResults(UInt32 aiTestNumber)
{
    if (aiTestNumber >= 3)
        return;
    if (!pSunTests[aiTestNumber].bActive)
        return;
    rhi::Query** ppQuery = &pSunTests[aiTestNumber].pQuery;
    if (!*ppQuery)
        return;
    DWORD ddata;
    HRESULT hr = (*ppQuery)->GetData(&ddata, sizeof(ddata), D3DGETDATA_FLUSH);
    if (hr == S_OK)
    {
        if (!ddata)
            pSunTests[aiTestNumber].fVisible = 1.0f;
        else
            pSunTests[aiTestNumber].fVisible = 0.0f;
        pSunTests[aiTestNumber].uiSamples = ddata;
        pSunTests[aiTestNumber].bActive = false;
    }
    else if (hr != S_FALSE)
    {
        (*ppQuery)->Release();
        *ppQuery = 0;
        pSunTests[aiTestNumber].bActive = false;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007AA280 XB1.2.1 0x826C2C08 PC1.2 0x007B8C70 PC1.1 0x00859830 PC1.0 0x008596F0 XB1.0 ?.
void BSShaderAccumulator::ResetSunOcclusion()
{
    UInt32 uiTotal = 0;
    float fMax = 0.0f;
    UInt32 uiMin = 0x7FFFFFFF;
    bool bIdle = true;
    for (SInt32 i = 0; i < 3; i++)
    {
        SunQuery& kQuery = pSunTests[i];
        if (kQuery.bActive)
        {
            EvaluateSunOcclusionResults(i);
            if (kQuery.bActive)
            {
                kQuery.uiFrames++;
                bWaitingForSunQueury = true;
                bIdle = false;
            }
        }
        if (kQuery.fVisible > 0.0f || kQuery.uiSamples > 0)
        {
            if (kQuery.uiSamples < uiMin)
                uiMin = kQuery.uiSamples;
            if (kQuery.fVisible > fMax)
                fMax = kQuery.fVisible;
        }
        uiTotal += kQuery.uiFrames;
    }
    if (!bIdle)
        return;
    fPercentSunOccludedStored = fMax;
    bWaitingForSunQueury = false;
    if (uiMin < 10)
        fPercentSunOccludedStored = 1.0f;
    uiSunPixelCount = uiMin;
    BSShaderAccumulator::lWaitForSunQueryFrames = uiTotal;
    for (SInt32 i = 0; i < 3; i++)
    {
        pSunTests[i].fVisible = 0.0f;
        pSunTests[i].uiSamples = 0;
    }
}

// Second dword of the shader state entry 1.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007A9CC0 XB1.2.1 ? PC1.2 0x007B86A0 PC1.1 0x00858770 PC1.0 0x008586A0 XB1.0 ?.
NiD3DShader* GetShadowLightShader()
{
    return BSShaderManager::GetSDInfo(1)->spShader;
}

// Adds a texture to the debug shader of shader state entry 9.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007A9CD0 XB1.2.1 ? PC1.2 0x007B86B0 PC1.1 0x008587F0 PC1.0 0x00858680 XB1.0 ?.
void SetDebugTextureToRender(NiTexture* apTexture)
{
    DebugShader* pShader = (DebugShader*)(NiD3DShader*)BSShaderManager::GetSDInfo(9)->spShader;
    pShader->SetTextureToRender(apTexture);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007A9C30 XB1.2.1 0x826C2920 PC1.2 0x007B8610 PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00858780 PC1.0 0x00858700 XB1.0 ?.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.0/1.1: no free-item cache
template <class TAllocator, class T>
void BSTPersistentList<TAllocator, T>::CleanUnusedNodes()
{
    ListItem* pkListItem = pNextFreeItem;
    while (pkListItem)
    {
        ListItem* pkCur = pkListItem;
        pkListItem = pkListItem->pNext;
        NiTPointerAllocator<unsigned int>::ms_kCriticalSection.Lock();
        pkCur->pPrev = 0;
        pkCur->pNext = (ListItem*)NiTPointerAllocator<unsigned int>::ms_pkFreeMem;
        NiTPointerAllocator<unsigned int>::ms_pkFreeMem = (NiTAbstractPoolAllocator<unsigned int>::AllocNode*)pkCur;
        NiTPointerAllocator<unsigned int>::ms_kCriticalSection.Unlock();
    }
    pNextFreeItem = 0;
    if (pTail)
        pTail->pNext = 0;
}
#endif

// Bottom-up merge sort of the nodes; the comparator gets pointers to the items.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007AA550 XB1.2.1 0x826C2E58 PC1.2 0x007B8F40 PC1.1 0x00858470 PC1.0 0x008583D0 XB1.0 ?.
template <class TAllocator, class T>
void BSTPersistentList<TAllocator, T>::Sort(int (*pfnCompare)(const void*, const void*))
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    CleanUnusedNodes();
#endif
    if (!pHead)
        return;
    UInt32 uiInSize = 1;
    ListItem* pkTail;
    UInt32 uiMerges;
    do
    {
        ListItem* pkP = pHead;
        pHead = 0;
        pkTail = 0;
        uiMerges = 0;
        while (pkP)
        {
            uiMerges++;
            ListItem* pkQ = pkP;
            SInt32 iPSize = 0;
            for (UInt32 i = 0; i < uiInSize; i++)
            {
                pkQ = pkQ->pNext;
                iPSize++;
                if (!pkQ)
                    break;
            }
            SInt32 iQSize = uiInSize;
            while (iPSize > 0 || (iQSize > 0 && pkQ))
            {
                ListItem* pkE;
                if (iPSize == 0)
                {
                    pkE = pkQ;
                    pkQ = pkQ->pNext;
                    iQSize--;
                }
                else if (iQSize == 0 || !pkQ)
                {
                    pkE = pkP;
                    pkP = pkP->pNext;
                    iPSize--;
                }
                else if (pfnCompare(&pkP->tElement, &pkQ->tElement) <= 0)
                {
                    pkE = pkP;
                    pkP = pkP->pNext;
                    iPSize--;
                }
                else
                {
                    pkE = pkQ;
                    pkQ = pkQ->pNext;
                    iQSize--;
                }
                if (pkTail)
                    pkTail->pNext = pkE;
                else
                    pHead = pkE;
                pkE->pPrev = pkTail;
                pkTail = pkE;
            }
            pkP = pkQ;
        }
        pkTail->pNext = 0;
        uiInSize *= 2;
    } while (uiMerges != 1);
    pTail = pkTail;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007ABDE0 XB1.2.1 0x826C2888 PC1.2 0x007BA780 PC1.1 - PC1.0 - XB1.0 ?.
template <class TAllocator, class T>
void BSTPersistentList<TAllocator, T>::AddTail(T const& tElement)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    ListItem* pkListItem = (ListItem*)Allocator.Allocate();
#else
    ListItem* pkListItem = pNextFreeItem;
    if (!pkListItem)
        pkListItem = (ListItem*)Allocator.Allocate();
    else
        pNextFreeItem = pkListItem->pNext;
#endif
    pkListItem->tElement = tElement;
    pkListItem->pNext = 0;
    pkListItem->pPrev = pTail;
    if (pTail)
        pTail->pNext = pkListItem;
    else
        pHead = pkListItem;
    Allocator.m_uiCount++;
    pTail = pkListItem;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.0/1.1 (Gamebryo pointer-list layout): links a new item in front of a position.
// Name src: Gamebryo 1.2.2.6 (NiTPointerListBase::InsertBefore).
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template <class TAllocator, class T>
typename BSTPersistentList<TAllocator, T>::ListItem* BSTPersistentList<TAllocator, T>::InsertBefore(ListItem* pkPos, T const& tElement)
{
    ListItem* pkListItem = (ListItem*)Allocator.Allocate();
    pkListItem->tElement = tElement;
    pkListItem->pNext = pkPos;
    pkListItem->pPrev = pkPos->pPrev;
    if (pkPos->pPrev)
        pkPos->pPrev->pNext = pkListItem;
    else
        pHead = pkListItem;
    pkPos->pPrev = pkListItem;
    Allocator.m_uiCount++;
    return pkListItem;
}
#endif

template class BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >;
template class BSTPersistentList<NiTPointerAllocator<unsigned int >, NiGeometry * >;

// Appends a non-null item to a list when both exist.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007AD1C0 XB1.2.1 ? PC1.2 0x007BBB60 PC1.1 0x0085AF90 PC1.0 0x0085AE70 XB1.0 ?.
void BSShaderAccumulator::AddPassToList(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apList, BSShaderProperty::RenderPass* apItem)
{
    if (apList && apItem)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.0/1.1: the list is kept sorted by pass enum.
        BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::ListItem* pkPos = apList->pHead;
        while (pkPos)
        {
            if (pkPos->tElement->usPassEnum >= apItem->usPassEnum)
            {
                apList->InsertBefore(pkPos, apItem);
                return;
            }
            pkPos = pkPos->pNext;
        }
#endif
        apList->AddTail(apItem);
    }
}

// Empties every pass list, fade group and render group of the accumulator.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007AB6F0 XB1.2.1 0x826C48E0 PC1.2 0x007BA090 PC1.1 0x0085AB50 PC1.0 0x0085AA30 XB1.0 ?.
void BSShaderAccumulator::ClearRenderPasses()
{
#if defined(XENON)
    for (UInt32 i = 0; i < 0x1A6; ++i)
#elif OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: 0x1A2 passes
    for (UInt32 i = 0; i < 0x1A2; ++i)
#else
    for (UInt32 i = 0; i < 0x1A3; ++i)
#endif
        akPassLists[i].RemoveAll();
    while (kMorphGroups.GetSize())
    {
        BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* pList = kMorphGroups.RemoveHead();
        if (pList)
        {
            pList->RemoveAll();
            pList->BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::~BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >();
            ::operator delete(pList);
        }
    }
    uiFadeDepth = 0;
    pkCurrentFadeGroup = 0;
    while (kFadeGroups.GetSize())
    {
        BSFadeGroup* pGroup = kFadeGroups.RemoveHead();
        if (pGroup)
        {
            pGroup->RemoveAll();
            pGroup->BSFadeGroup::~BSFadeGroup();
            ::operator delete(pGroup);
        }
    }
    pkCurrentGroup = 0;
    while (m_kGroups.GetSize())
    {
        BSShaderAccumulator::ImmediateGeometryGroup* pGroup = m_kGroups.RemoveHead();
        if (pGroup)
        {
            pGroup->kImmediate.RemoveAll();
            pGroup->kPasses.RemoveAll();
            pGroup->~ImmediateGeometryGroup();
            ::operator delete(pGroup);
        }
    }
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* pExtra = pUnsortedGroup;
    if (pExtra)
        pExtra->RemoveAll();
    kGrassPasses.RemoveAll();
    kAlphaTestPasses.RemoveAll();
    if (kShadowVolumeLists.GetSize())
    {
        BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* pBuffers = kShadowVolumeLists.GetHead()->pkRPList;
        if (pBuffers->Allocator.m_uiCount)
        {
            for (BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::ListItem* pNode = pBuffers->pHead; pNode; )
            {
                BSShaderProperty::RenderPass** ppData = &pNode->tElement;
                pNode = pNode->pNext;
                BSShaderProperty::RenderPass* pPass = *ppData;
                if (pPass)
                    delete pPass;
            }
            pBuffers->RemoveAll();
        }
    }
    kParticlePasses.RemoveAll();
    BSShaderAccumulator::bRequestRenderPassesScenegraph = false;
}

bool BSShaderAccumulator::bRenderingAlpha;

// Renders the sorted alpha geometry back to front, interleaved with the fade groups.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007AA860 XB1.2.1 ? PC1.2 F0x008D43B0 PC1.1 F0x004340B0 PC1.0 F0x006D28B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x007ACF40 XB1.2.1 0x826C61C8 PC1.2 0x007BB8E0 PC1.1 0x0085A3C0 PC1.0 0x0085A2A0 XB1.0 ?.
void BSShaderAccumulator::RenderAlphaGeometry()
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    m_iCurrItem = m_iNumItems;
    NiGeometry* pkItem = m_iCurrItem ? m_ppkItems[--m_iCurrItem] : 0;
    BSFadeGroup* pkFade = kFadeGroups.GetSize() ? kFadeGroups.GetHead() : 0;
    BSShaderAccumulator::bRenderingAlpha = true;
    while (pkItem)
    {
        while (pkFade && pkFade->fDepth > m_pfDepths[m_iCurrItem])
        {
            RenderGroupPassList(pkFade, 1);
            pkFade->BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::~BSTPersistentList();
            operator delete(pkFade);
            kFadeGroups.RemoveHead();
            pkFade = kFadeGroups.GetSize() ? kFadeGroups.GetHead() : 0;
        }
        NiShadeProperty* pkAlpha = (NiShadeProperty*)pkItem->GetProperty(NiProperty::SHADE);
        if (pkAlpha)
        {
            if (pkAlpha->GetShaderPropertyType() == -1)
            {
                if ((UInt16)BSShaderManager::usRenderMode != 6)
                    pkItem->RenderImmediate(pkRenderer);
                continue;
            }
            else
            {
                NiTListIterator kPos = kParticlePasses.GetHeadPos();
                while (kPos)
                {
                    NiTListIterator kNext = kPos;
                    BSShaderProperty::RenderPass* pkPass = kParticlePasses.GetNext(kNext);
                    if (pkPass && pkPass->pGeometry == pkItem)
                    {
                        NiD3DShader* pkShader = (NiD3DShader*)(NiShader*)pkPass->pGeometry->GetShader();
                        if (pkShader)
                        {
                            if (pkShader->GetShaderType() >= 1 && pkShader->GetShaderType() <= 5)
                            {
                                ShadowLightShader::EnableConstantsForPass(pkPass->usPassEnum, 1);
                                pkShader->m_spVertexConstantMap->SortByEnabled();
                                pkShader->m_spPixelConstantMap->SortByEnabled();
                            }
                            else if (pkShader->GetShaderType() == 0x1B)
                            {
                                Lighting30Shader::EnableConstantsForPass(pkPass->usPassEnum, 1);
                                pkShader->m_spVertexConstantMap->SortByEnabled();
                                pkShader->m_spPixelConstantMap->SortByEnabled();
                            }
                        }
                        DrawPass(pkPass, pkPass->usPassEnum);
                        kParticlePasses.RemovePos(kPos);
                        kNext = 0;
                    }
                    kPos = kNext;
                }
            }
        }
        else if (bRenderEffects)
            pkItem->RenderImmediate(pkRenderer);
        pkItem = m_iCurrItem ? m_ppkItems[--m_iCurrItem] : 0;
    }
    if (m_kItemsToSortAndRender)
    {
        while (m_kItemsToSortAndRender->GetSize())
            m_kItemsToSortAndRender->RemoveHead();
    }
    else
    {
        while (m_kItems.GetSize())
            m_kItems.RemoveHead();
    }
}

// Builds (or frees) the 17 full-screen stencil overlay quads.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007AB1D0 XB1.2.1 ? PC1.2 0x007B9B70 PC1.1 0x0085A630 PC1.0 0x0085A510 XB1.0 ?.
void BSShaderAccumulator::EnableOverdrawVisualization(UInt32 auiArg)
{
    if ((UInt8)auiArg)
    {
        NiPointer<NiVertexColorProperty> spVertexColor = new NiVertexColorProperty;
        spVertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
        spVertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
        NiPointer<NiZBufferProperty> spZBuffer = new NiZBufferProperty;
        spZBuffer->SetZBufferTest(false);
        spZBuffer->SetZBufferWrite(false);
        NiPointer<NiAlphaProperty> spAlpha = new NiAlphaProperty;
        spAlpha->SetAlphaBlending(false);
        for (SInt32 i = 0; i < 17; i++)
        {
            NiPointer<NiScreenElements> spElements = new NiScreenElements(
                new NiScreenElementsData(false, false, 1, 1, 1, 4, 1, 2, 1));
            ((NiScreenElementsData*)spElements->GetModelData())->Insert(4, 0, 0);
            ((NiScreenElementsData*)spElements->GetModelData())->SetRectangle(0, 0.0f, 0.0f, 1.0f, 1.0f);
            ((NiScreenElementsData*)spElements->GetModelData())->UpdateBound();
            ((NiScreenElementsData*)spElements->GetModelData())->SetTextures(0, 0, 0.0f, 0.0f, 1.0f, 1.0f);
            NiPointer<NiStencilProperty> spStencil = new NiStencilProperty;
            spStencil->SetStencilOn(true);
            if (i < 16)
                spStencil->SetStencilFunction(NiStencilProperty::TEST_EQUAL);
            else
                spStencil->SetStencilFunction(NiStencilProperty::TEST_LESSEQUAL);
            spStencil->SetStencilPassAction(NiStencilProperty::ACTION_KEEP);
            spStencil->SetStencilFailAction(NiStencilProperty::ACTION_KEEP);
            spStencil->SetStencilPassZFailAction(NiStencilProperty::ACTION_KEEP);
            UInt16 usRef = (UInt16)(i + 1);
            spStencil->SetStencilReference(usRef);
            NiPointer<NiMaterialProperty> spMaterial = new NiMaterialProperty;
            spMaterial->SetEmittance(NiColor(g_akBranchColorsA[i].r, g_akBranchColorsA[i].g, g_akBranchColorsA[i].b));
            spElements->AttachProperty(spStencil);
            spElements->AttachProperty(spMaterial);
            spElements->AttachProperty(spVertexColor);
            spElements->AttachProperty(spZBuffer);
            spElements->AttachProperty(spAlpha);
            spElements->UpdateProperties();
            spElements->Update(0.0f, true);
            g_aspStencilViewElements[i] = (NiRefObject*)(NiScreenElements*)spElements;
        }
    }
    else
    {
        for (SInt32 i = 0; i < 17; i++)
            g_aspStencilViewElements[i] = 0;
    }
}

// FUNCTION PC1.2.1 0x007AC2C0 XB1.2.1 0x826C3350 PC1.2 0x007BAC60 PC1.1 0x0085B570 PC1.0 0x0085B440 XB1.0 ?.
BSShaderAccumulator::~BSShaderAccumulator()
{
#if defined(XENON)
    for (UInt32 i = 0; i < 0x1A6; ++i)
#elif OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: 0x1A2 passes
    for (UInt32 i = 0; i < 0x1A2; ++i)
#else
    for (UInt32 i = 0; i < 0x1A3; ++i)
#endif
        akPassLists[i].RemoveAll();
    pRenderedGeometryCache.RemoveAll();
    pRendered1stPersonGeometryCache.RemoveAll();
    while (kMorphGroups.m_uiCount)
    {
        BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* pList = kMorphGroups.RemoveHead();
        if (pList)
        {
            pList->RemoveAll();
            pList->BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::~BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >();
            ::operator delete(pList);
        }
    }
    pkCurrentFadeGroup = 0;
    uiFadeDepth = 0;
    while (kFadeGroups.m_uiCount)
    {
        BSFadeGroup* pGroup = kFadeGroups.RemoveHead();
        if (pGroup)
        {
            pGroup->RemoveAll();
            pGroup->BSFadeGroup::~BSFadeGroup();
            ::operator delete(pGroup);
        }
    }
    while (kUnderWaterAlphaGeometry.m_uiCount)
        kUnderWaterAlphaGeometry.RemoveHead();
    while (kAboveWaterAlphaGeometry.m_uiCount)
        kAboveWaterAlphaGeometry.RemoveHead();
    pkCurrentGroup = 0;
    while (m_kGroups.m_uiCount)
    {
        BSShaderAccumulator::ImmediateGeometryGroup* pGroup = m_kGroups.RemoveHead();
        if (pGroup)
        {
            pGroup->kImmediate.RemoveAll();
            pGroup->kPasses.RemoveAll();
            pGroup->~ImmediateGeometryGroup();
            ::operator delete(pGroup);
        }
    }
    if (pUnsortedGroup)
    {
        pUnsortedGroup->RemoveAll();
        BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* pGroup = this->pUnsortedGroup;
        if (pGroup)
        {
            pGroup->BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::~BSTPersistentList();
            ::operator delete(pGroup);
        }
    }
    kGrassPasses.RemoveAll();
    kAlphaTestPasses.RemoveAll();
    kNoZTestPasses.RemoveAll();
    NiTPointerList<ShadowVolumeRPList*>& kListEntries = kShadowVolumeLists;
    for (NiTListIterator pPos = kListEntries.GetHeadPos(); pPos; )
    {
        ShadowVolumeRPList* pEntry = kListEntries.GetNext(pPos);
        if (pEntry)
        {
            if (pEntry->pkRPList)
            {
                pEntry->pkRPList->RemoveAll();
                delete pEntry->pkRPList;
            }
            ::operator delete(pEntry);
        }
    }
    kListEntries.RemoveAll();
    delete[] ppOcclusionQuery;
    while (ReferenceVolumeList.GetSize())
    {
        delete ReferenceVolumeList.GetHead();
        ReferenceVolumeList.RemoveHead();
    }
    spBoundTestGeometry = 0;
    for (UInt32 i = 0; i < 3; ++i)
    {
        if (pSunTests[i].pQuery)
        {
            ((IUnknown*)pSunTests[i].pQuery)->Release();
            pSunTests[i].pQuery = 0;
        }
    }
    if (pBatchRenderer)
    {
        delete pBatchRenderer;
        pBatchRenderer = 0;
    }
}

extern void* FormHeap_Allocate(size_t auiSize);

// FUNCTION PC1.2.1 0x007ABE30 XB1.2.1 0x826C2FA0 PC1.2 0x007BA7D0 PC1.1 0x0085B0E0 PC1.0 0x0085AFB0 XB1.0 ?.
BSShaderAccumulator::BSShaderAccumulator()
{
    m_bClearZEnabled = true;
    bDrawOnFinish = false;
    b1stPerson = false;
    bRenderEffects = true;
    BSShaderAccumulator::bRenderingAlpha = false;
#if defined(XENON)
    for (UInt32 i = 0; i < 0x1A6; ++i)
#elif OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: 0x1A2 passes
    for (UInt32 i = 0; i < 0x1A2; ++i)
#else
    for (UInt32 i = 0; i < 0x1A3; ++i)
#endif
        akPassLists[i].RemoveAll();
    kShadowVolumeLists.RemoveAll();
    ppOcclusionQuery = (rhi::Query**)FormHeap_Allocate(0x32 * sizeof(rhi::Query*));
    usQueryCount = 0;
    usQuerySize = 0x32;
    for (SInt32 i = 0; i < 0x32; ++i)
        ppOcclusionQuery[i] = 0;
    pVolumetricFogGeometry.RemoveAll();
    pRenderedGeometryCache.RemoveAll();
    pRendered1stPersonGeometryCache.RemoveAll();
    kMorphGroups.RemoveAll();
    pUnsortedGroup = 0;
    kGrassPasses.RemoveAll();
    kAlphaTestPasses.RemoveAll();
    kFadeGroups.RemoveAll();
    uiFadeDepth = 0;
    pkCurrentFadeGroup = 0;
    m_kGroups.RemoveAll();
    pkCurrentGroup = 0;
    fPercentSunOccludedStored = 1.0f;
    bWaitingForSunQueury = false;
    uiSunPixelCount = 0;
    for (UInt32 i = 0; i < 3; ++i)
    {
        pSunTests[i].pQuery = 0;
        pSunTests[i].bActive = false;
        pSunTests[i].fVisible = 0.0f;
        pSunTests[i].uiSamples = 0;
        pSunTests[i].uiFrames = 0;
    }
    uiLastOcclusionRef = 0;
    bLastOcclusionResult = false;
    pBatchRenderer = new BSBatchRenderer;
    bAccumulating = false;
}

// GLOBAL PC1.2.1 0x00B42CD0 XB1.2.1 ? PC1.2 0x00B9E808 PC1.1 0x00B691A0 PC1.0 0x00B4F520 XB1.0 ?. Name src: inferred
UInt32 g_uiAccumObjectCount;
// GLOBAL PC1.2.1 0x00B42CC4 XB1.2.1 ? PC1.2 0x00B9E7FC PC1.1 0x00B69194 PC1.0 0x00B4F514 XB1.0 ?. Name src: FNV PDB
UInt32 BSShaderAccumulator::lTotalTriangles;

// GLOBAL PC1.2.1 0x00B42CB0 XB1.2.1 ? PC1.2 0x00B9E7E8 PC1.1 0x00B69180 PC1.0 0x00B4F500 XB1.0 ?. Name src: inferred
UInt32 g_uiAccumPassBytes;
class ShadowSceneNode;

// GLOBAL PC1.2.1 0x00B42CE1 XB1.2.1 ? PC1.2 0x00B9E819 PC1.1 0x00B691AD PC1.0 0x00B4F52D XB1.0 ?. Name src: OR PDB
bool BSShaderAccumulator::bCellHasWater;

// GLOBAL PC1.2.1 0x00B42CE2 XB1.2.1 ? PC1.2 0x00B9E81A PC1.1 0x00B691AE PC1.0 0x00B4F52E XB1.0 ?. Name src: OR PDB
bool BSShaderAccumulator::bUnderWater;

#ifdef VIBLIVION
bool WorldSnap::bOn;
bool WorldSnap::bFrozen;
UInt32 WorldSnap::uiSceneFrame;
NiPoint3 WorldSnap::kSceneOrigin;
UInt32 WorldSnap::uiGen = 1;
UInt32 WorldSnap::uiFill;
bool WorldSnap::bWarnedFull;
WorldSnap::Entry WorldSnap::akTable[WorldSnap::kSize];

// Render thread: a geometry's world transform, bound and skinning matrices, taken before the next frame's update can
// move it; the lighting shaders' own CalculateBoneMatrices call (same arguments) finds the matrices made this frame.
// Each offscreen pass ends its own frame (StopOffscreen), so the skin stamp of a shadow or reflection pass is stale
// by the scene's registration and the scene's camera origin is used.
void SnapGeometry(NiGeometry* apGeometry)
{
    const NiTransform& kWorld = WorldSnap::Put(apGeometry, apGeometry->GetWorldTransform(),
        apGeometry->GetWorldBound());
    NiSkinInstance* pSkin = apGeometry->GetSkinInstance();
    if (!pSkin)
        return;
    // a default property state holds a plain NiShadeProperty, with no flags
    NiPropertyState* pState = apGeometry->GetPropertyState();
    NiProperty* pShade = pState ? pState->GetAt(NiPropertyState::SHADE) : 0;
    // decals have their own skin instance and no skinned flag, and skin at draw time too
    if (pShade && NiIsKindOf(BSShaderProperty, pShade)
        && (((BSShaderProperty*)pShade)->GetFlag(2) || NiIsKindOf(GeometryDecalShaderProperty, pShade)))
        BSShaderManager::pRenderer->CalculateBoneMatrices(pSkin, kWorld, false, 3, true);
}
#endif

// GLOBAL PC1.2.1 0x00B42CE3 XB1.2.1 ? PC1.2 0x00B9E81B PC1.1 0x00B691B4 PC1.0 0x00B4F534 XB1.0 ?. Name src: OR PDB
bool BSShaderAccumulator::bInterface;

// GLOBAL PC1.2.1 0x00B42CE4 XB1.2.1 ? PC1.2 0x00B9E81C PC1.1 0x00B691B0 PC1.0 0x00B4F530 XB1.0 ?. Name src: OR PDB
SInt32 BSShaderAccumulator::iCurrentWaterHeight;

// Queues a geometry and its shader passes by shader type, pass type, alpha and water side.
// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x006AA320 XB1.2.1 ? PC1.2 F0x004FB570 PC1.1 F0x00859B00 PC1.0 F0x00856300 XB1.0 ?.
// FUNCTION PC1.2.1 0x007AD270 XB1.2.1 0x826C51F0 PC1.2 0x007BBC10 PC1.1 0x0085CC50 PC1.0 0x0085CB20 XB1.0 ?.
bool BSShaderAccumulator::RegisterObject(NiGeometry* apGeometry)
{
#ifdef VIBLIVION
    if (WorldSnap::bOn)
        SnapGeometry(apGeometry);
#endif
    if (BSShaderAccumulator::bFreezeGeometryBatch && BSShaderAccumulator::bRequestRenderPassesScenegraph)
    {
        if (!NiIsKindOf(NiLines, apGeometry))
            return true;
    }
    if (!BSShaderAccumulator::bFreezeGeometryBatch && BSShaderAccumulator::bRequestRenderPassesScenegraph)
        ClearRenderPasses();
    if (!bAccumulating && !BSShaderAccumulator::bWaterReflection)
        bAccumulating = true;
    NiPropertyState* pState = ((NiGeometry*)apGeometry)->GetPropertyState();
    if (!pState)
    {
        GetCurrentGroup()->kImmediate.AddTail(apGeometry);
        return true;
    }
    BSShader* pshader = (BSShader*)apGeometry->GetShader();
    BSShaderProperty* pshp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
    bool bFallback = false;
    if (BSShaderAccumulator::bInterface)
    {
        if (!pshader)
        {
            NiTexturingProperty* pTexturing = pState->GetTexturing();
            if (!pTexturing)
                return true;
            NiTexturingProperty::Map* pMap = pTexturing->GetBaseMap();
            if (!pMap || (void*)pMap->GetTexture() == (void*)pshader)
                return true;
            bFallback = true;
        }
    }
    else if (!pshader)
        bFallback = true;
    UInt32 uiShaderType;
    SInt32 iKind;
    if (!bFallback && pshp)
    {
        uiShaderType = pshader->GetShaderType();
        iKind = pshp->GetShaderPropertyType();
        {
            UInt32 uiCount;
            if (uiShaderType == 0x16 && iKind == 0xB)
            {
                uiCount = 0;
                BSShaderProperty::RenderPassList* pList = pshp->GetRenderPasses(apGeometry, BSShaderManager::iEnabledPasses, &uiCount, 1);
                NiTListIterator pPos = pList->GetHeadPos();
                BSShaderProperty::RenderPass* pPass = pList->GetNext(pPos);
                while (pPass)
                {
                    if (BSShaderAccumulator::bWaterReflection)
                    {
                        if (pPass->usPassEnum == BSSM_SKYBASEPRE)
                            DrawPass(pPass, BSSM_SKYBASEPRE);
                    }
                    else
                        akPassLists[pPass->usPassEnum].AddTail(pPass);
                    if (!pPos)
                        break;
                    pPass = pList->GetNext(pPos);
                }
                ++g_uiAccumObjectCount;
                if (apGeometry->IsTriBasedGeom())
                    BSShaderAccumulator::lTotalTriangles += ((NiTriBasedGeomData*)apGeometry->GetModelData())->GetActiveTriangleCount();
                return true;
            }
            if (uiShaderType == 0x18 && iKind == 0xC)
            {
                uiCount = 0;
                BSShaderProperty::RenderPassList* pList = pshp->GetRenderPasses(apGeometry, BSShaderManager::iEnabledPasses, &uiCount, 1);
                NiTListIterator pPos = pList->GetHeadPos();
                BSShaderProperty::RenderPass* pPass = pList->GetNext(pPos);
                while (pPass)
                {
                    akPassLists[pPass->usPassEnum].AddTail(pPass);
                    if (!pPos)
                        break;
                    pPass = pList->GetNext(pPos);
                }
                ++g_uiAccumObjectCount;
                if (apGeometry->IsTriBasedGeom())
                    BSShaderAccumulator::lTotalTriangles += ((NiTriBasedGeomData*)apGeometry->GetModelData())->GetActiveTriangleCount();
                return true;
            }
            if (uiShaderType == 0x19 && iKind == 0xE)
            {
                if (!bRenderEffects)
                    return true;
                uiCount = 0;
                BSShaderProperty::RenderPassList* pList = pshp->GetRenderPasses(apGeometry, BSShaderManager::iEnabledPasses, &uiCount, 1);
                NiTListIterator pPos = pList->GetHeadPos();
                BSShaderProperty::RenderPass* pPass = pList->GetNext(pPos);
                while (pPass)
                {
                    if (((ParticleShaderProperty*)pshp)->eZTestFunction == D3DCMP_ALWAYS)
                        AddPassToList(&kNoZTestPasses, pPass);
                    else
                    {
                        kParticlePasses.AddTail(pPass);
                        if (BSShaderAccumulator::bInterface)
                            m_kItems.AddTail(pPass->pGeometry);
                        else if (((ParticleShaderProperty*)pshp)->eZTestFunction == D3DCMP_ALWAYS)
                        {
                            if (BSShaderAccumulator::bCellHasWater && BSShaderAccumulator::bUnderWater)
                                kUnderWaterAlphaGeometry.AddTail(pPass->pGeometry);
                            else
                                kAboveWaterAlphaGeometry.AddTail(pPass->pGeometry);
                        }
                        else if (BSShaderAccumulator::bCellHasWater && pPass->pGeometry->GetWorldBound().m_kCenter.z < (float)BSShaderAccumulator::iCurrentWaterHeight)
                            kUnderWaterAlphaGeometry.AddTail(pPass->pGeometry);
                        else
                            kAboveWaterAlphaGeometry.AddTail(pPass->pGeometry);
                    }
                    if (!pPos)
                        break;
                    pPass = pList->GetNext(pPos);
                }
                ++g_uiAccumObjectCount;
                if (apGeometry->IsTriBasedGeom())
                    BSShaderAccumulator::lTotalTriangles += ((NiTriBasedGeomData*)apGeometry->GetModelData())->GetActiveTriangleCount();
                return true;
            }
            if (uiShaderType == 0x1A && iKind == 0xD)
            {
                if (!bRenderEffects)
                    return true;
                uiCount = 0;
                BSShaderProperty::RenderPassList* pList = pshp->GetRenderPasses(apGeometry, BSShaderManager::iEnabledPasses, &uiCount, 1);
                NiTListIterator pPos = pList->GetHeadPos();
                BSShaderProperty::RenderPass* pPass = pList->GetNext(pPos);
                while (pPass)
                {
                    kParticlePasses.AddTail(pPass);
                    if (BSShaderAccumulator::bInterface)
                        m_kItems.AddTail(pPass->pGeometry);
                    else if (BSShaderAccumulator::bCellHasWater && pPass->pGeometry->GetWorldBound().m_kCenter.z < (float)BSShaderAccumulator::iCurrentWaterHeight)
                        kUnderWaterAlphaGeometry.AddTail(pPass->pGeometry);
                    else
                        kAboveWaterAlphaGeometry.AddTail(pPass->pGeometry);
                    if (!pPos)
                        break;
                    pPass = pList->GetNext(pPos);
                }
                ++g_uiAccumObjectCount;
                if (apGeometry->IsTriBasedGeom())
                    BSShaderAccumulator::lTotalTriangles += ((NiTriBasedGeomData*)apGeometry->GetModelData())->GetActiveTriangleCount();
                return true;
            }

            if ((SInt32)uiShaderType > -1 && iKind >= 1)
            {
#ifdef VIBLIVION
                // Port fix: not every property here is a BSShaderLightingProperty; retail over-reads uiReferenceID.
                if (NiIsKindOf(BSShaderLightingProperty, pshp) && static_cast<BSShaderLightingProperty*>(pshp)->uiReferenceID
                    && IsBoundVolumeOccluded(static_cast<BSShaderLightingProperty*>(pshp)->uiReferenceID, true))
#else
                if (static_cast<BSShaderLightingProperty*>(pshp)->uiReferenceID && IsBoundVolumeOccluded(static_cast<BSShaderLightingProperty*>(pshp)->uiReferenceID, true))
#endif
                    return true;
                NiAlphaProperty* pAlpha = pState->GetAlpha();
                if (!apGeometry->GetBit(NiAVObject::SELECTIVE_XFORMS_OVERRIDE_MASK) && (UInt16)BSShaderManager::usRenderMode != 5)
                {
                    if (!ShadowSceneNode::UpdateQueuedObjectLightingList(apGeometry, BSShaderManager::GetShadowSceneNode(pshp->ulFlags >> 28)))
                        return true;
                    apGeometry->m_uFlags |= NiAVObject::SELECTIVE_XFORMS_OVERRIDE_MASK;
                }
                bool bFaded = (SInt32)uiFadeDepth > 0;
                if (bFaded != pshp->GetFlag(0x200))
                {
                    pshp->SetFlag(0x200, bFaded);
                    pshp->ClearRenderPasses();
                }
                uiCount = 0;
                BSShaderProperty::RenderPassList* pList = pshp->GetRenderPasses(apGeometry, BSShaderManager::iEnabledPasses, &uiCount, 1);
                if (!pList)
                    return true;
                bool bMorphed = false;
                if (pList->GetSize() > 1)
                {
                    for (NiTimeController* pController = apGeometry->GetControllers(); pController; pController = pController->GetNext())
                    {
                        if (bMorphed)
                            break;
                        if (NiRTTI::IsObjectOfRTTIType(&NiGeomMorpherController::ms_RTTI, pController))
                        {
                            BSFadeGroup* pGroup = new BSFadeGroup;
                            pGroup->fDepth = 0.0f;
                            pGroup->RemoveAll();
                            kMorphGroups.AddHead(pGroup);
                            bMorphed = true;
                        }
                    }
                }
                if (!pList->GetSize())
                    return true;
                if (!(pshp->GetAlpha() > 0.0f))
                    return true;
                if (b1stPerson && m_bClearZEnabled)
                {
                    BSShaderProperty::RenderPassList* pDepthList = pshp->GetSIBlockRenderPasses();
                    if (pDepthList->GetSize())
                    {
                        BSShaderProperty::RenderPass* pPass = pDepthList->m_pkHead->m_element;
                        if (m_bClearZEnabled)
                            akPassLists[pPass->usPassEnum].AddTail(pPass);
                        else
                        {
                            NiD3DShader* pDefault = GetShadowLightShader();
                            ShadowLightShader::EnableConstantsForPass(pPass->usPassEnum, 0);
                            if (pDefault)
                            {
                                pDefault->m_spVertexConstantMap->SortByEnabled();
                                pDefault->m_spPixelConstantMap->SortByEnabled();
                            }
                            DrawPass(pPass, pPass->usPassEnum);
                        }
                    }
                }
                NiTListIterator pPos = pList->GetHeadPos();
                BSShaderProperty::RenderPass* pPass = pList->GetNext(pPos);
                while (pPass)
                {
                    UInt16 usPass = pPass->usPassEnum;
                    if (!(BSShaderAccumulator::bWaterReflection
                        && ((usPass >= 0x168 && usPass <= BSSM_2x_SIMPLESHADOW_Sb && usPass != BSSM_LANDAD_A && usPass != BSSM_LANDAD_AShp) || usPass == BSSM_ADT_Sbb)))
                    {
                        bool bQueue = true;
                        if (usPass == BSSM_FOG || usPass == BSSM_FOG_S || (usPass >= 0x34 && usPass <= 0x47 && pList->GetSize() == 1))
                        {
                            bool bFogQueued = false;
                            NiPropertyState* pPassState = ((NiGeometry*)pPass->pGeometry)->GetPropertyState();
                            BSFogProperty* pFog = (BSFogProperty*)pPassState->GetFog();
                            if (pFog)
                            {
                                float fNear = pFog->Start;
                                float fFar = pFog->End;
                                NiPoint3 kCamera = m_pkCamera->GetWorldTranslate();
                                NiBound kBound = pPass->pGeometry->GetWorldBound();
                                if ((kBound.m_kCenter - kCamera).Length() + kBound.m_fRadius > fNear)
                                {
                                    NiColor kColor = pFog->GetFogColor();
                                    BSShaderLightingProperty::pShaderLightConstants[26] = NiColorA(fFar, fFar - fNear, 0.0f, 0.0f);
                                    BSShaderLightingProperty::pShaderLightConstants[27] = NiColorA(kColor.r, kColor.g, kColor.b, 0.0f);
                                    bFogQueued = true;
                                }
                            }
                            if (!bFogQueued)
                            {
                                if (usPass == BSSM_FOG || usPass == BSSM_FOG_S)
                                    bQueue = false;
                                else
                                    switch (usPass)
                                    {
                                    case BSSM_AMBDIFFTEX_F: usPass = BSSM_AMBDIFFTEX; break;
                                    case BSSM_AMBDIFFTEX_FVc: usPass = BSSM_AMBDIFFTEX_Vc; break;
                                    case BSSM_AMBDIFFTEX_FG: usPass = BSSM_AMBDIFFTEX_G; break;
                                    case BSSM_AMBDIFFTEX_FGVc: usPass = BSSM_AMBDIFFTEX_GVc; break;
                                    case BSSM_AMBDIFFTEX_FA: usPass = BSSM_AMBDIFFTEX_A; break;
                                    case BSSM_AMBDIFFTEX_FAVc: usPass = BSSM_AMBDIFFTEX_AVc; break;
                                    case BSSM_AMBDIFFTEX_FFg: usPass = BSSM_AMBDIFFTEX_Fg; break;
                                    case BSSM_AMBDIFFTEX_FGA: usPass = BSSM_AMBDIFFTEX_GA; break;
                                    case BSSM_AMBDIFFTEX_FGAVc: usPass = BSSM_AMBDIFFTEX_GAVc; break;
                                    case BSSM_AMBDIFFTEX_FGFgA: usPass = BSSM_AMBDIFFTEX_FgA; break;
                                    case BSSM_AMBDIFFTEX_SF: usPass = BSSM_AMBDIFFTEX_S; break;
                                    case BSSM_AMBDIFFTEX_SFVc: usPass = BSSM_AMBDIFFTEX_SVc; break;
                                    case BSSM_AMBDIFFTEX_SFG: usPass = BSSM_AMBDIFFTEX_SG; break;
                                    case BSSM_AMBDIFFTEX_SFGVc: usPass = BSSM_AMBDIFFTEX_SGVc; break;
                                    case BSSM_AMBDIFFTEX_SFA: usPass = BSSM_AMBDIFFTEX_SA; break;
                                    case BSSM_AMBDIFFTEX_SFAVc: usPass = BSSM_AMBDIFFTEX_SAVc; break;
                                    case BSSM_AMBDIFFTEX_SFFg: usPass = BSSM_AMBDIFFTEX_SFg; break;
                                    case BSSM_AMBDIFFTEX_SFGA: usPass = BSSM_AMBDIFFTEX_SGA; break;
                                    case BSSM_AMBDIFFTEX_SFGAVc: usPass = BSSM_AMBDIFFTEX_SGAVc; break;
                                    case BSSM_AMBDIFFTEX_SFGFgA: usPass = BSSM_AMBDIFFTEX_SGFgA; break;
                                    }
                            }
                        }
                        if (bQueue)
                        {
                            bool bHandled = false;
                            bool bUnsorted = false;
                            if (pAlpha && pAlpha->GetAlphaBlending())
                            {
                                if (!m_bClearZEnabled)
                                    bUnsorted = true;
                                else if (((pshp->ulFlags & 0x100) || 1.0f > pshp->GetAlpha()) && (UInt16)BSShaderManager::usRenderMode != 5
                                    && !(usPass >= BSSM_3XRENDERNORMALS && usPass <= BSSM_3XRENDERNORMALS_CLEAR_S) && !(usPass >= BSSM_RENDERNORMALS && usPass <= BSSM_RENDERNORMALS_CLEAR_S))
                                {
                                    if ((SInt32)uiFadeDepth > 0 && pkCurrentFadeGroup && (pshp->ulFlags & 0x200))
                                        AddPassToList(pkCurrentFadeGroup, pPass);
                                    else
                                    {
                                        kParticlePasses.AddTail(pPass);
                                        if (BSShaderAccumulator::bInterface)
                                            m_kItems.AddTail(pPass->pGeometry);
                                        else if (BSShaderAccumulator::bCellHasWater && pPass->pGeometry->GetWorldBound().m_kCenter.z < (float)BSShaderAccumulator::iCurrentWaterHeight)
                                            kUnderWaterAlphaGeometry.AddTail(pPass->pGeometry);
                                        else
                                            kAboveWaterAlphaGeometry.AddTail(pPass->pGeometry);
                                    }
                                    bHandled = true;
                                }
                            }
                            if (!bHandled && !bUnsorted && m_bClearZEnabled)
                            {
                                NiTPointerList<BSFadeGroup*>* pMorphGroups = &kMorphGroups;
                                if (bMorphed && pMorphGroups->GetHead())
                                    AddPassToList(pMorphGroups->GetHead(), pPass);
                                else
                                    akPassLists[usPass].AddTail(pPass);
                                g_uiAccumPassBytes += 0x10;
                                bHandled = true;
                            }
                            if (!bHandled)
                            {
                                if ((UInt16)BSShaderManager::usRenderMode != 6)
                                {
                                    if (g_bSortByModelData && pPass->usPassEnum == BSSM_GRASS)
                                        kGrassPasses.AddTail(pPass);
                                    else if (g_bSortByModelData && pPass->usPassEnum == BSSM_ADT)
                                        kAlphaTestPasses.AddTail(pPass);
                                    else
                                    {
                                        BSFadeGroup*& rpUnsorted = pUnsortedGroup;
                                        if (!rpUnsorted)
                                        {
                                            rpUnsorted = new BSFadeGroup;
                                            rpUnsorted->fDepth = 0.0f;
                                            rpUnsorted->RemoveAll();
                                        }
                                        rpUnsorted->AddTail(pPass);
                                    }
                                }
                                g_uiAccumPassBytes += 0x10;
                            }
                        }
                    }
                    if (!pPos)
                        break;
                    pPass = pList->GetNext(pPos);
                }
                ++g_uiAccumObjectCount;
                if (apGeometry->IsTriBasedGeom())
                    BSShaderAccumulator::lTotalTriangles += ((NiTriBasedGeomData*)apGeometry->GetModelData())->GetActiveTriangleCount();
                return true;
            }
        }
    }
    if (m_bClearZEnabled)
    {
        NiAlphaProperty* pStateAlpha = pState->GetAlpha();
        if (pStateAlpha->GetAlphaBlending()
            && !(m_bObserveNoSortHint && pStateAlpha->GetNoSorter()))
        {
            if (!BSShaderAccumulator::bInterface)
            {
                if (BSShaderAccumulator::bCellHasWater && apGeometry->GetWorldBound().m_kCenter.z < (float)BSShaderAccumulator::iCurrentWaterHeight)
                    kUnderWaterAlphaGeometry.AddTail(apGeometry);
                else
                    kAboveWaterAlphaGeometry.AddTail(apGeometry);
            }
            else
                m_kItems.AddTail(apGeometry);
        }
        else if ((UInt16)BSShaderManager::usRenderMode != 6)
            GetCurrentGroup()->kImmediate.AddTail(apGeometry);
    }
    else
        apGeometry->RenderImmediate(NiRenderer::GetRenderer());
    return true;
}

// GLOBAL PC1.2.1 0x00B42CD9 XB1.2.1 ? PC1.2 0x00B9E811 PC1.1 0x00B691A5 PC1.0 0x00B4F525 XB1.0 ?. Name src: inferred
bool g_bAccumCapturePending;

// GLOBAL PC1.2.1 0x00B42CDA XB1.2.1 0x82A873C6 PC1.2 0x00B9E812 PC1.1 0x00B691A6 PC1.0 0x00B4F526 XB1.0 ?. Name src: OR PDB
bool BSShaderAccumulator::bFreezeGeometryBatch;

// GLOBAL PC1.2.1 0x00B42CCC XB1.2.1 ? PC1.2 0x00B9E804 PC1.1 0x00B6919C PC1.0 0x00B4F51C XB1.0 ?. Name src: FNV PDB
UInt32 BSShaderAccumulator::lOcclusionGeometry;
// GLOBAL PC1.2.1 0x00B42CC8 XB1.2.1 ? PC1.2 0x00B9E800 PC1.1 0x00B69198 PC1.0 0x00B4F518 XB1.0 ?. Name src: FNV PDB
UInt32 BSShaderAccumulator::lOcclusionTriangles;
// GLOBAL PC1.2.1 0x00B42CA8 XB1.2.1 ? PC1.2 0x00B9E7E0 PC1.1 0x00B69178 PC1.0 0x00B4F4F8 XB1.0 ?. Name src: FNV PDB
UInt32 BSShaderAccumulator::lWaitForQueryLoops;
// GLOBAL PC1.2.1 0x00B42CB8 XB1.2.1 ? PC1.2 0x00B9E7F0 PC1.1 0x00B69188 PC1.0 0x00B4F508 XB1.0 ?. Name src: FNV PDB
UInt32 BSShaderAccumulator::lOccludedGeometry;
// GLOBAL PC1.2.1 0x00B42CE0 XB1.2.1 ? PC1.2 0x00B9E818 PC1.1 0x00B691AC PC1.0 0x00B4F52C XB1.0 ?. Name src: inferred
bool g_bHDRMode;
// Picks which of the two geometry lists at 0x2244 / 0x2254 is sorted first.

typedef BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * > BSAccumPersistentList;

// Finishes the frame: renders the immediate groups, runs the occlusion queries of the alpha geometry (drawn as
// queries on a first frame and gathered into the occluded list on the next), renders every pass list in order with
// the sorted alpha geometry, fade groups and reference occlusion queries in between, then the map passes.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007AE070 XB1.2.1 0x826C6588 PC1.2 0x007BCA10 PC1.1 0x0085BF20 PC1.0 0x0085BDF0 XB1.0 ?.
void BSShaderAccumulator::FinishAccumulating()
{
    if (!bAccumulating || !m_pkCamera || !bDrawOnFinish)
        return;
#ifdef VIBLIVION
    struct SubmitScope
    {
        SubmitScope() { FpsUnlock::SubmitTime(true); }
        ~SubmitScope() { FpsUnlock::SubmitTime(false); }
    } kSubmitScope;
#endif
    bAccumulating = false;
    NiRenderer* pRenderer = NiRenderer::GetRenderer();
    BSShaderAccumulator::bRenderingAlpha = false;
    if ((UInt16)BSShaderManager::usRenderMode == 5)
    {
        for (int i = 6; i <= 9; ++i)
            RenderPassList(i, 0);
        for (int i = 0x154; i <= 0x155; ++i)
            RenderPassList(i, 0);
        ClearRenderPasses();
        return;
    }
    NiD3DShader* pDefaultShader = (NiD3DShader*)BSShaderManager::GetSDInfo(1)->spShader;
    NiTListIterator pPos = m_kGroups.GetHeadPos();
    while (pPos)
        RenderImmediateGroup(m_kGroups.GetNext(pPos));
    pRenderedGeometryCache.RemoveAll();
    pRendered1stPersonGeometryCache.RemoveAll();
    if (g_bAccumCapturePending && (UInt16)BSShaderManager::usRenderMode != 5)
    {
        g_spPendingCapture = CreateRenderPassTree();
        g_bAccumCapturePending = false;
    }

    // Occlusion items of the alpha geometry, kept for the gather below.
    NiGeometry** ppkSavedItems = m_ppkItems;
    SInt32 iSavedNumItems = m_iNumItems;
    SInt32 iSavedMaxItems = m_iMaxItems;
    float* pfSavedDepths = m_pfDepths;
    BSTPersistentList<NiTPointerAllocator<unsigned int >, NiGeometry * >* pkOccludedList = &pVolumetricFogGeometry;
    if (BSShaderManager::bOcclusionQuery && akPassLists[3].Allocator.m_uiCount > 0 && !BSShaderAccumulator::bRequestRenderPassesScenegraph && (UInt16)BSShaderManager::usRenderMode != 5)
    {
        UInt32 uiCount = akPassLists[3].Allocator.m_uiCount;
        usQueryCount = (UInt16)akPassLists[3].Allocator.m_uiCount;
        m_iNumItems = uiCount;
        m_iMaxItems = uiCount;
        m_ppkItems = new NiGeometry*[uiCount];
        m_pfDepths = new float[m_iMaxItems];
        BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::ListItem* pkNode = akPassLists[3].pHead;
        NiPoint3 kDir;
        kDir.x = m_pkCamera->GetWorldTransform().m_Rotate.GetEntry(0, 0);
        kDir.y = m_pkCamera->GetWorldTransform().m_Rotate.GetEntry(1, 0);
        kDir.z = m_pkCamera->GetWorldTransform().m_Rotate.GetEntry(2, 0);
        SInt32 i = 0;
        while (pkNode)
        {
            BSShaderProperty::RenderPass* pkPass = akPassLists[3].GetNext(pkNode);
            m_ppkItems[i] = pkPass->pGeometry;
#ifdef VIBLIVION
            const NiBound& kBound = SnapWorldBound(m_ppkItems[i]);
            m_pfDepths[i] = kBound.m_kCenter.Dot(kDir) - kBound.m_fRadius;
#else
            float fRadius = m_ppkItems[i]->GetWorldBound().m_fRadius;
            m_pfDepths[i] = m_ppkItems[i]->GetWorldBound().m_kCenter.Dot(kDir) - fRadius;
#endif
            i++;
        }
        m_iNumItems = i;
        m_iMaxItems = i;
        SortObjectsByDepth(0, i - 1);
        if (usQueryCount > usQuerySize)
        {
            rhi::Query** ppkOld = ppOcclusionQuery;
            ppOcclusionQuery = new rhi::Query*[usQueryCount];
            SInt32 j = 0;
            for (; j < usQuerySize; j++)
                ppOcclusionQuery[j] = ppkOld[j];
            for (j = usQuerySize; j < usQueryCount; j++)
                ppOcclusionQuery[j] = 0;
            delete ppkOld;
            usQuerySize = usQueryCount;
        }
        m_iCurrItem = 0;
        NiGeometry* pkItem = m_ppkItems[0];
        m_iCurrItem = 1;
        ShadowLightShader::EnableConstantsForPass(3, 0);
        pDefaultShader->m_spVertexConstantMap->SortByEnabled();
        pDefaultShader->m_spPixelConstantMap->SortByEnabled();
        rhi::Device* pDevice = ((NiD3DRenderer*)BSShaderManager::pRenderer)->m_pkD3DDevice9;
        BSShaderProperty::RenderPass* pkPass = new BSShaderProperty::RenderPass(0, 0, 1, 0, 0);
        pkPass->usPassEnum = 3;
        pkPass->ucMaxNumLights = 0;
        if (pkItem)
        {
            SInt32 j = 0;
            do
            {
                pkPass->pGeometry = pkItem;
                if (!ppOcclusionQuery[j])
                    pDevice->CreateQuery(D3DQUERYTYPE_OCCLUSION, &ppOcclusionQuery[j]);
                ppOcclusionQuery[j]->Issue(D3DISSUE_BEGIN);
                DrawPass(pkPass, 3);
                BSShaderAccumulator::lOcclusionGeometry++;
                BSShaderAccumulator::lOcclusionTriangles += ((NiTriBasedGeom*)pkPass->pGeometry)->GetActiveTriangleCount();
                ppOcclusionQuery[j]->Issue(D3DISSUE_END);
                j++;
                if (m_iCurrItem >= m_iNumItems)
                    break;
                pkItem = m_ppkItems[m_iCurrItem++];
            }
            while (pkItem);
        }
        delete pkPass;
        if (!BSShaderAccumulator::bFreezeGeometryBatch || (UInt16)BSShaderManager::usRenderMode)
            akPassLists[3].RemoveAll();
        NiGeometry** ppkItems = m_ppkItems;
        m_ppkItems = ppkSavedItems;
        ppkSavedItems = ppkItems;
        SInt32 iNumItems = m_iNumItems;
        m_iNumItems = iSavedNumItems;
        iSavedNumItems = iNumItems;
        SInt32 iMaxItems = m_iMaxItems;
        m_iMaxItems = iSavedMaxItems;
        iSavedMaxItems = iMaxItems;
        delete m_pfDepths;
        m_pfDepths = pfSavedDepths;
    }
    else if (!BSShaderAccumulator::bFreezeGeometryBatch)
    {
        akPassLists[3].RemoveAll();
        BSShaderAccumulator::lOcclusionGeometry = 0;
    }
    m_kItemsToSortAndRender = 0;
    Sort();

    // Gathers the query results: items that drew no pixels go to the occluded list.
    if (BSShaderManager::bOcclusionQuery && BSShaderAccumulator::lOcclusionGeometry > 0 && !BSShaderAccumulator::bRequestRenderPassesScenegraph && (UInt16)BSShaderManager::usRenderMode != 5)
    {
        NiGeometry** ppkItems = m_ppkItems;
        m_ppkItems = ppkSavedItems;
        SInt32 iNumItems = m_iNumItems;
        m_iNumItems = iSavedNumItems;
        SInt32 iMaxItems = m_iMaxItems;
        m_iMaxItems = iSavedMaxItems;
        for (SInt32 i = 0; i < usQueryCount; i++)
        {
            DWORD uiPixels;
            while (ppOcclusionQuery[i]->GetData(&uiPixels, sizeof(uiPixels), D3DGETDATA_FLUSH) == S_FALSE)
                BSShaderAccumulator::lWaitForQueryLoops++;
            if (!uiPixels)
            {
                pkOccludedList->AddTail(m_ppkItems[i]);
                BSShaderAccumulator::lOccludedGeometry++;
            }
        }
        if (ppOcclusionQuery && !BSShaderAccumulator::bFreezeGeometryBatch)
            usQueryCount = 0;
        if (m_iNumItems > 0)
            delete m_ppkItems;
        m_ppkItems = ppkItems;
        m_iNumItems = iNumItems;
        m_iMaxItems = iMaxItems;
    }
    if (BSShaderAccumulator::bFreezeGeometryBatch && !(UInt16)BSShaderManager::usRenderMode)
        BSShaderAccumulator::bRequestRenderPassesScenegraph = true;

    for (int i = 4; i < BSSM_WATER_LOD; ++i)
        RenderPassList(i, 0);
    if (pUnsortedGroup && pUnsortedGroup->Allocator.m_uiCount > 0)
        RenderGroupPassList(pUnsortedGroup, 0);
    if (kAlphaTestPasses.Allocator.m_uiCount > 0)
    {
        kAlphaTestPasses.Sort(ModelDataSort);
        pBatchRenderer->RenderAlphaTestPassList(&kAlphaTestPasses, 0x76);
    }
    if (kGrassPasses.Allocator.m_uiCount > 0)
    {
        kGrassPasses.Sort(ModelDataSort);
        pBatchRenderer->RenderDistantLODPassList(&kGrassPasses, BSSM_GRASS);
    }
    for (int i = BSSM_WATER_LOD; i < BSSM_WATER_WADING; ++i)
        RenderPassList(i, 0);
    BSFadeGroup* pkFade;
    pkFade = kMorphGroups.GetSize() ? kMorphGroups.GetHead() : 0;
    while (pkFade)
    {
        RenderGroupPassList(pkFade, 0);
        pkFade->BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::~BSTPersistentList();
        operator delete(pkFade);
        kMorphGroups.RemoveHead();
        pkFade = kMorphGroups.GetSize() ? kMorphGroups.GetHead() : 0;
    }
    if (!BSShaderAccumulator::bRequestRenderPassesScenegraph)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pkOccludedList->RemoveAll();
#else
        pkOccludedList->CleanUnusedNodes();
        pkOccludedList->pNextFreeItem = pkOccludedList->pHead;
        pkOccludedList->pHead = 0;
        pkOccludedList->pTail = 0;
        pkOccludedList->Allocator.m_uiCount = 0;
#endif
    }

    // Reference occlusion queries: each visible pending bound is drawn as a query with the bound geometry.
    NiGeometry* pkBoundGeometry = spBoundTestGeometry;
    if (ReferenceVolumeList.GetSize())
    {
        if (pkBoundGeometry && !BSShaderAccumulator::bRequestRenderPassesScenegraph && g_bHDRCapture)
        {
            NiTListIterator pkNode = ReferenceVolumeList.GetHeadPos();
            uiLastOcclusionRef = 0;
            bLastOcclusionResult = false;
            NiD3DShader* pkShader = (NiD3DShader*)(NiShader*)pkBoundGeometry->GetShader();
            if (pkShader)
            {
                UInt32 uiPass;
                if (pkShader->GetShaderType() >= 1 && pkShader->GetShaderType() <= 5)
                {
                    uiPass = g_bHDRMode ? 0x10 : 3;
                    ShadowLightShader::EnableConstantsForPass(uiPass, 0);
                    pkShader->m_spVertexConstantMap->SortByEnabled();
                    pkShader->m_spPixelConstantMap->SortByEnabled();
                }
                else if (pkShader->GetShaderType() == 0x1B)
                {
                    uiPass = g_bHDRMode ? BSSM_AMBIENT : BSSM_3XOCCLUSION;
                    Lighting30Shader::EnableConstantsForPass(uiPass, 0);
                    pkShader->m_spVertexConstantMap->SortByEnabled();
                    pkShader->m_spPixelConstantMap->SortByEnabled();
                }
                BSShaderProperty::RenderPass kPass(pkBoundGeometry, (UInt16)uiPass, 0, 0, 0);
#ifdef VIBLIVION
                WorldSnap::Live kLive;  // one box geometry, moved to each volume before its draw
#endif
                while (pkNode)
                {
                    ReferenceVolume* pkEntry = ReferenceVolumeList.GetNext(pkNode);
                    if (!pkEntry)
                        continue;
                    if (pkEntry->m_bPending || !pkEntry->bRunTest)
                    {
                        pkEntry->m_bVisible = false;
                        continue;
                    }
                    pkBoundGeometry->SetWorldTranslate(pkEntry->m_kBound.m_kCenter);
                    float fRadius = pkEntry->m_kBound.m_fRadius;
                    pkBoundGeometry->SetWorldScale(fRadius);
                    rhi::Query** ppkQuery = &pkEntry->m_pQuery;
                    if (!*ppkQuery)
                        ((NiD3DRenderer*)BSShaderManager::pRenderer)->m_pkD3DDevice9->CreateQuery(D3DQUERYTYPE_OCCLUSION, ppkQuery);
                    if (!*ppkQuery)
                        continue;
                    if (pkEntry->m_bPending)
                    {
                        DWORD uiPixels;
                        while ((*ppkQuery)->GetData(&uiPixels, sizeof(uiPixels), D3DGETDATA_FLUSH) == S_FALSE)
                            BSShaderAccumulator::lWaitForBoundVolumeQueryLoops++;
                        pkEntry->m_bVisible = uiPixels == 0;
                        pkEntry->m_uiPixelCount = uiPixels;
                        pkEntry->m_bPending = false;
                    }
                    HRESULT hr = (*ppkQuery)->Issue(D3DISSUE_BEGIN);
                    if (hr != S_OK)
                    {
                        (*ppkQuery)->Issue(D3DISSUE_END);
                        hr = (*ppkQuery)->Issue(D3DISSUE_BEGIN);
                    }
                    if (hr == S_OK)
                    {
                        DrawPass((BSShaderProperty::RenderPass*)&kPass, (UInt16)uiPass);
                        pkEntry->m_bPending = true;
                        (*ppkQuery)->Issue(D3DISSUE_END);
                    }
                    else
                    {
                        pkEntry->m_bPending = false;
                        pkEntry->m_bVisible = false;
                        (*ppkQuery)->Issue(D3DISSUE_END);
                    }
                }
            }
        }
        uiLastOcclusionRef = 0;
        bLastOcclusionResult = false;
    }

    // The sorted alpha geometry of both lists, then the late passes.
    RenderAlphaGeometry();
    m_kItemsToSortAndRender = BSShaderAccumulator::bUnderWater ? &kAboveWaterAlphaGeometry : &kUnderWaterAlphaGeometry;
    Sort();
    RenderAlphaGeometry();
    for (UInt32 i = BSSM_WATER_WADING; i <= BSSM_SELFILLUMALPHA_S; ++i)
    {
        RenderPassList(i, 1);
        if (i == BSSM_PRECIPITATION_RAIN)
        {
            if (BSShaderAccumulator::bUnderWater)
                m_kItemsToSortAndRender = &kUnderWaterAlphaGeometry;
            else
                m_kItemsToSortAndRender = &kAboveWaterAlphaGeometry;
            Sort();
            RenderAlphaGeometry();
            m_kItemsToSortAndRender = 0;
            pkFade = kFadeGroups.GetSize() ? kFadeGroups.GetHead() : 0;
            while (pkFade)
            {
                RenderGroupPassList(pkFade, 1);
                pkFade->BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::~BSTPersistentList();
                operator delete(pkFade);
                kFadeGroups.RemoveHead();
                pkFade = kFadeGroups.GetSize() ? kFadeGroups.GetHead() : 0;
            }
            kParticlePasses.RemoveAll();
        }
    }
    RenderGroupPassList(&kNoZTestPasses, 1);
    if ((UInt16)BSShaderManager::usRenderMode == 4 && pRenderer)
    {
        if ((pRenderer->m_eFrameState == 1 || pRenderer->m_eOffScreenFrameState == 1) && pRenderer->m_bRenderTargetGroupActive == 1)
            pRenderer->Do_SetScreenSpaceCameraData(0);
        for (NiPointer<NiRefObject>* pspPass = g_aspStencilViewElements; pspPass < g_aspStencilViewElements + 17; pspPass++)
            ((NiScreenElements*)(NiRefObject*)*pspPass)->Draw(pRenderer);
        if ((pRenderer->m_eFrameState == 1 || pRenderer->m_eOffScreenFrameState == 1) && pRenderer->m_bRenderTargetGroupActive == 1)
            pRenderer->Do_ClearBuffer(0, 2);
        pRenderer->SetCameraData(m_pkCamera);
    }
    NiAccumulator::FinishAccumulating();
}

// Renders the two queued shadow geometry lists into the shadow target with the depth buffer of apGroup.
// Returns whether the second list had geometry.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007AAA30 XB1.2.1 0x826C4090 PC1.2 0x007B93D0 PC1.1 0x00858960 PC1.0 0x00858820 XB1.0 ?.
bool BSShaderAccumulator::RenderNormals(NiCamera* apCamera, NiRenderTargetGroup* apCurRenderTarget)
{
    NiColorA oldColor(0.0f, 0.0f, 0.0f, 0.0f);
    const NiCamera* pOldCamera = m_pkCamera;
    m_pkCamera = apCamera;
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    bool bRestoreColor = false;
    bool bRendered = false;
    NiPointer<NiAccumulator> spOld = pRenderer->GetAccumulator();
    pRenderer->SetSorter(0);
    BSShaderProperty::RenderPass* pPass = new BSShaderProperty::RenderPass(0, 0, 1, 0, 0);
#ifdef VIBLIVION
    // Under MSAA + scaled scene, Main::DrawWorld sets m_pkCamera->GetViewPort() to the top-left [0..Ws, 0..Hs]
    // corner of the unscaled MSAA RTG. Since TEX_REFRACTION_NORMALS is already Ws x Hs, use full [0, 1] here
    // so SetCameraData does not shrink the viewport a second time.
    const NiRect<float> kNormVP = (Renderer::eMode >= 2 && BSShaderManager::bImageSpaceEffects && FpsUnlock::QSceneScaled())
        ? NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f)
        : *reinterpret_cast<const NiRect<float>*>(&m_pkCamera->GetViewPort());
#else
    const NiRect<float>& kNormVP = *reinterpret_cast<const NiRect<float>*>(&m_pkCamera->GetViewPort());
#endif
    BSRenderedTexture* pRefractionNormalBuffer = GetNormalsTexture(false);
    if (pRefractionNormalBuffer && pRendered1stPersonGeometryCache.Allocator.m_uiCount > 0)
    {
        NiRenderTargetGroup* pTargetGroup = pRefractionNormalBuffer->GetRenderTargetGroup();
        pTargetGroup->AttachDepthStencilBuffer(apCurRenderTarget->GetDepthStencilBuffer());
        pRenderer->GetBackgroundColor(oldColor);
        pRenderer->SetBackgroundColor(NiColorA(0.5f, 0.5f, 0.0f, 0.0f));
        bRestoreColor = true;
        BSRenderedTexture::StopOffscreen();
#ifndef XENON  // Xbox RenderNormals takes a pooled target instead
        if (Renderer::eMode >= 2)
        {
            NiDX92DBufferData* pSource = (NiDX92DBufferData*)NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup()
                ->GetDepthStencilBufferRendererData();
            NiDX92DBufferData* pDest = (NiDX92DBufferData*)apCurRenderTarget->GetDepthStencilBufferRendererData();
            ((NiD3DRenderer*)NiRenderer::GetRenderer())->m_pkD3DDevice9->StretchRect(pSource->GetSurface(), 0,
        pDest->GetSurface(), 0, D3DTEXF_NONE);
        }
#endif
        BSRenderedTexture::StartOffscreen(0, pRefractionNormalBuffer->GetRenderTargetGroup());
        pRenderer->SetCameraData(m_pkCamera->GetWorldLocation(), m_pkCamera->GetWorldDirection(), m_pkCamera->GetWorldUpVector(),
            m_pkCamera->GetWorldRightVector(), m_pkCamera->GetViewFrustum(), kNormVP);
        for (BSTPersistentList<NiTPointerAllocator<unsigned int >, NiGeometry * >::ListItem* pNode = pRendered1stPersonGeometryCache.pHead; pNode;)
        {
            NiGeometry* pGeom = (NiGeometry*)pNode->tElement;
            pNode = pNode->pNext;
            NiD3DShader* pShader = (NiD3DShader*)(NiShader*)pGeom->GetShader();
            if (!pShader)
                continue;
            UInt32 uiFlags = static_cast<BSShaderProperty*>(pGeom->GetProperty(NiProperty::SHADE))->ulFlags;
            UInt32 uiPass;
            if (pShader->GetShaderType() >= 1 && pShader->GetShaderType() <= 5)
            {
                uiPass = BSSM_RENDERNORMALS_CLEAR + ((uiFlags & 2) > 0 ? 1 : 0);
                ShadowLightShader::EnableConstantsForPass(uiPass, 0);
            }
            else if (pShader->GetShaderType() == 0x1B)
            {
                uiPass = BSSM_3XRENDERNORMALS_CLEAR + ((uiFlags & 2) > 0 ? 1 : 0);
                Lighting30Shader::EnableConstantsForPass(uiPass, 0);
            }
            else
                continue;
            pShader->m_spVertexConstantMap->SortByEnabled();
            pShader->m_spPixelConstantMap->SortByEnabled();
            pPass->usPassEnum = (UInt16)uiPass;
            BSShaderManager::pCurrentRenderPass = pPass;
            g_iShaderMode = uiPass;
            pGeom->RenderImmediate(NiRenderer::GetRenderer());
        }
        bRendered = true;
    }
    pRendered1stPersonGeometryCache.RemoveAll();
    UInt32 uiSecond = pRenderedGeometryCache.Allocator.m_uiCount;
    if (uiSecond > 0)
    {
        if (!bRendered)
        {
            bool bCreated = false;
            if (!pRefractionNormalBuffer)
            {
                pRefractionNormalBuffer = GetNormalsTexture(true);
                bCreated = true;
            }
            NiRenderTargetGroup* pTargetGroup = pRefractionNormalBuffer->GetRenderTargetGroup();
            pTargetGroup->AttachDepthStencilBuffer(apCurRenderTarget->GetDepthStencilBuffer());
            pRenderer->GetBackgroundColor(oldColor);
            pRenderer->SetBackgroundColor(NiColorA(0.5f, 0.5f, 0.0f, 0.0f));
            bRestoreColor = true;
            BSRenderedTexture::StopOffscreen();
#ifndef XENON  // Xbox RenderNormals takes a pooled target instead
            if (Renderer::eMode >= 2)
            {
                NiDX92DBufferData* pSource = (NiDX92DBufferData*)NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup()
                    ->GetDepthStencilBufferRendererData();
                NiDX92DBufferData* pDest = (NiDX92DBufferData*)apCurRenderTarget->GetDepthStencilBufferRendererData();
                ((NiD3DRenderer*)NiRenderer::GetRenderer())->m_pkD3DDevice9->StretchRect(pSource->GetSurface(), 0,
            pDest->GetSurface(), 0, D3DTEXF_NONE);
            }
#endif
            BSRenderedTexture::StartOffscreen(bCreated, pRefractionNormalBuffer->GetRenderTargetGroup());
            pRenderer->SetCameraData(m_pkCamera->GetWorldLocation(), m_pkCamera->GetWorldDirection(), m_pkCamera->GetWorldUpVector(),
                m_pkCamera->GetWorldRightVector(), m_pkCamera->GetViewFrustum(), kNormVP);
        }
        pPass->ucMaxNumLights = 0;
        for (BSTPersistentList<NiTPointerAllocator<unsigned int >, NiGeometry * >::ListItem* pNode = pRenderedGeometryCache.pHead; pNode;)
        {
            NiGeometry* pGeom = (NiGeometry*)pNode->tElement;
            pNode = pNode->pNext;
            NiD3DShader* pShader = (NiD3DShader*)(NiShader*)pGeom->GetShader();
            if (!pShader)
                continue;
            UInt32 uiFlags = static_cast<BSShaderProperty*>(pGeom->GetProperty(NiProperty::SHADE))->ulFlags;
            bool bTwoSided = (uiFlags & 2) > 0;
            bool bAlt = (uiFlags & 0x10000) != 0;
            UInt32 uiPass;
            if (pShader->GetShaderType() >= 1 && pShader->GetShaderType() <= 5)
            {
                uiPass = bAlt ? BSSM_RENDERNORMALS_FIRE : BSSM_RENDERNORMALS + (bTwoSided ? 1 : 0);
                ShadowLightShader::EnableConstantsForPass(uiPass, 0);
            }
            else if (pShader->GetShaderType() == 0x1B)
            {
                uiPass = bAlt ? BSSM_3XRENDERNORMALS_FIRE : BSSM_3XRENDERNORMALS + (bTwoSided ? 1 : 0);
                Lighting30Shader::EnableConstantsForPass(uiPass, 0);
            }
            else
                continue;
            pShader->m_spVertexConstantMap->SortByEnabled();
            pShader->m_spPixelConstantMap->SortByEnabled();
            pPass->usPassEnum = (UInt16)uiPass;
            BSShaderManager::pCurrentRenderPass = pPass;
            g_iShaderMode = uiPass;
            pGeom->RenderImmediate(NiRenderer::GetRenderer());
        }
        pRenderedGeometryCache.RemoveAll();
        if (BSShaderAccumulator::bShowRefractionDebugTexture)
            ((DebugShader*)(NiD3DShader*)BSShaderManager::GetSDInfo(9)->spShader)->SetTextureToRender(pRefractionNormalBuffer->GetTexture());
    }
    if (bRendered || uiSecond > 0)
        BSRenderedTexture::StopOffscreen();
    if (pRefractionNormalBuffer)
        pRefractionNormalBuffer->GetRenderTargetGroup()->AttachDepthStencilBuffer(0);
    if (pPass)
    {
        delete pPass;
    }
    pRenderer->SetSorter(spOld);
    if (bRestoreColor)
        pRenderer->SetBackgroundColor(oldColor);
    m_pkCamera = pOldCamera;
    return uiSecond > 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007AD1E0 XB1.2.1 0x826C5100 PC1.2 0x007BBB80 PC1.1 0x0085CBC0 PC1.0 0x0085CA90 XB1.0 ?.
void BSShaderAccumulator::RemoveBoundVolume(UInt32 auiReferenceID)
{
    NiTListIterator pNode = ReferenceVolumeList.GetHeadPos();
    while (pNode)
    {
        ReferenceVolume* pvolume = ReferenceVolumeList.GetNext(pNode);
        if (pvolume && pvolume->m_uiKey == auiReferenceID)
        {
#ifdef VIBLIVION
            RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread's FinishAccumulating walks this list
            ApplyVolumeUpdates();   // queued updates may point at this volume
#endif
            delete pvolume;
            ReferenceVolumeList.Remove(pvolume);
            return;
        }
    }
}

// Issues the occlusion query of slot auiIndex (creating it on first use) around a pass-3 draw of the geometry;
// clears the slot when the device cannot create the query.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007AA130 XB1.2.1 0x826C2A70 PC1.2 0x007B8B20 PC1.1 0x008596E0 PC1.0 0x008595A0 XB1.0 ?.
void BSShaderAccumulator::DoSunOcclusionQueury(NiGeometry* apSunGeometry, UInt32 aiTestNumber)
{
    if (bWaitingForSunQueury || aiTestNumber >= 3)
        return;
    if (pSunTests[aiTestNumber].bActive)
        return;
    if (!pSunTests[aiTestNumber].pQuery)
    {
        rhi::Device* pDevice = ((NiD3DRenderer*)BSShaderManager::pRenderer)->GetD3DDevice();
        pDevice->CreateQuery(D3DQUERYTYPE_OCCLUSION, &pSunTests[aiTestNumber].pQuery);
    }
    if (pSunTests[aiTestNumber].pQuery)
    {
        ShadowLightShader* pShader = (ShadowLightShader*)(NiD3DShader*)BSShaderManager::GetSDInfo(1)->spShader;
        ShadowLightShader::EnableConstantsForPass(3, 0);
        pShader->m_spVertexConstantMap->SortByEnabled();
        pShader->m_spPixelConstantMap->SortByEnabled();
        pSunTests[aiTestNumber].pQuery->Issue(D3DISSUE_BEGIN);
        BSShaderProperty::RenderPass krenderPass(apSunGeometry, 3, 1, 0, 0);
        DrawPass(&krenderPass, 3);
        pSunTests[aiTestNumber].pQuery->Issue(D3DISSUE_END);
        pSunTests[aiTestNumber].bActive = true;
        pSunTests[aiTestNumber].uiFrames = 0;
    }
    else
    {
        pSunTests[aiTestNumber].bActive = false;
        pSunTests[aiTestNumber].fVisible = 0.0f;
        pSunTests[aiTestNumber].uiFrames = 0;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007A99A0 XB1.2.1 ? PC1.2 0x007B8360 PC1.1 0x00858360 PC1.0 0x00858290 XB1.0 ?.
void ResetAccumulatorStats()
{
    g_uiAccumObjectCount = 0;
    BSShaderAccumulator::lOccludedGeometry = 0;
    BSShaderAccumulator::lTotalTriangles = 0;
    g_uiAccumBatchCount = 0;
    g_uiAccumTriangleCount = 0;
    g_uiAccumPassBytes = 0;
    if (!BSShaderAccumulator::bRequestRenderPassesScenegraph)
    {
        BSShaderAccumulator::lOcclusionGeometry = 0;
        BSShaderAccumulator::lOcclusionTriangles = 0;
        BSShaderAccumulator::lWaitForQueryLoops = 0;
        BSShaderAccumulator::lWaitForSunQueryFrames = 0;
        BSShaderAccumulator::lWaitForBoundVolumeQueryLoops = 0;
    }
}

void FormHeap_Free(void* apMem);

// Waits on and releases every occlusion query: the reference query pool, the three sun queries and the queries of
// the reference volumes, then frees the pool.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007A9CF0 XB1.2.1 ? PC1.2 0x007B86E0 PC1.1 0x00859180 PC1.0 0x00859040 XB1.0 ?.
void BSShaderAccumulator::ClearAllQueries()
{
    UInt32 ddata;
    for (int i = 0; i < usQuerySize; i++)
    {
        if (ppOcclusionQuery[i])
        {
            ppOcclusionQuery[i]->GetData(&ddata, 4, D3DGETDATA_FLUSH);
            ppOcclusionQuery[i]->Release();
            ppOcclusionQuery[i] = 0;
        }
    }
    for (int j = 0; j < 3; j++)
    {
        if (pSunTests[j].pQuery)
        {
            pSunTests[j].pQuery->GetData(&ddata, 4, D3DGETDATA_FLUSH);
            pSunTests[j].pQuery->Release();
            pSunTests[j].pQuery = 0;
            pSunTests[j].bActive = false;
        }
    }
    bWaitingForSunQueury = false;
    for (NiTListIterator pos = ReferenceVolumeList.GetHeadPos(); ReferenceVolumeList.GetSize(); )
    {
        ReferenceVolume* pVolume = ReferenceVolumeList.GetNext(pos);
        if (pVolume && pVolume->m_pQuery)
        {
            pVolume->m_pQuery->GetData(&ddata, 4, D3DGETDATA_FLUSH);
            pVolume->m_pQuery->Release();
            pVolume->m_pQuery = 0;
        }
    }
    usQueryCount = 0;
    usQuerySize = 0;
    delete ppOcclusionQuery;
    ppOcclusionQuery = 0;
}

// Builds a debug scene graph of the accumulated render passes: one node per non-empty pass list holding a node per
// geometry, then the occluded geometry.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007A9E10 XB1.2.1 0x826C2278 PC1.2 0x007B8800 PC1.1 0x00859280 PC1.0 0x00859140 XB1.0 ?.
NiNode* BSShaderAccumulator::CreateRenderPassTree()
{
    NiNode* pRoot = new NiNode(0);
    pRoot->SetName("RenderPasses");
#if defined(XENON)
    for (SInt32 i = 0; i < 0x1A6; i++)
#elif OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: 0x1A2 passes
    for (SInt32 i = 0; i < 0x1A2; i++)
#else
    for (SInt32 i = 0; i < 0x1A3; i++)
#endif
    {
        BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* pList = &akPassLists[i];
        if (pList->Allocator.m_uiCount <= 0)
            continue;
        NiNode* pPassNode = new NiNode(0);
        char acPassName[0x100];
        UInt32 uiCount = pList->Allocator.m_uiCount;
        sprintf(acPassName, "%i : %s", uiCount, BSShaderManager::GetPassName(i));
        pPassNode->SetName(acPassName);
        pRoot->AttachChild(pPassNode, true);
        for (BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::ListItem* pNode = pList->pHead; pNode; )
        {
            BSShaderProperty::RenderPass* pPass = pList->GetNext(pNode);
            NiNode* pGeomNode = new NiNode(0);
            char acName[0x100];
            NiGeometry* pGeometry = pPass->pGeometry;
            sprintf(acName, "%x : %s", (UInt32)(uintptr_t)pGeometry, (const char*)pGeometry->GetName());
            pGeomNode->SetName(acName);
            pPassNode->AttachChild(pGeomNode, true);
        }
    }
    NiNode* pOccluded = new NiNode(0);
    pOccluded->SetName("Occluded Geometry");
    pRoot->AttachChild(pOccluded, false);
    for (UInt32 j = 0; j < BSShaderAccumulator::lOccludedGeometry; j++)
    {
        for (BSTPersistentList<NiTPointerAllocator<unsigned int>, NiGeometry*>::ListItem* pNode = pVolumetricFogGeometry.pHead; pNode; )
        {
            NiGeometry* pGeometry = pVolumetricFogGeometry.GetNext(pNode);
            NiNode* pGeomNode = new NiNode(0);
            char acName[0x100];
            sprintf(acName, "%x : %s", (UInt32)(uintptr_t)pGeometry, (const char*)pGeometry->GetName());
            pGeomNode->SetName(acName);
            pOccluded->AttachChild(pGeomNode, true);
        }
    }
    pRoot->Update(0.0f, true);
    return pRoot;
}

// Sort callback: orders render passes by pass enum.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007A9A90 XB1.2.1 ? PC1.2 0x007B8450 PC1.1 - PC1.0 - XB1.0 ?.
int BSShaderAccumulator::EnumDataSort(const void* apA, const void* apB)
{
    BSShaderProperty::RenderPass* pA = *(BSShaderProperty::RenderPass* const*)apA;
    BSShaderProperty::RenderPass* pB = *(BSShaderProperty::RenderPass* const*)apB;
    if (pA->usPassEnum == pB->usPassEnum)
        return 0;
    return pA->usPassEnum < pB->usPassEnum ? -1 : 1;
}

// Out-of-line instance shared by the shader pass builders.
// Name src: Gamebryo 2.0.
// FUNCTION PC1.2.1 0x007AEC20 XB1.2.1 0x826C7560 PC1.2 0x007BD630 PC1.1 0x0085DAF0 PC1.0 0x0085D9C0 XB1.0 ?.

template NiPointer<NiD3DTextureStage>& NiPointer<NiD3DTextureStage>::operator=(NiD3DTextureStage*);

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x007A9800 XB1.2.1 ? PC1.2 0x007B81C0 PC1.1 0x008581C0 PC1.0 0x008580F0 XB1.0 ?.
void BSShaderAccumulator::StartAccumulating(const NiCamera* apCamera)
{
    if (!bAccumulating)
    {
        m_pkCamera = apCamera;
        bAccumulating = true;
    }
}

#ifdef XENON
// Flushes and releases every occlusion query of the accumulator.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x826C2030 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void BSShaderAccumulator::ReleaseOcclusionQueries()
{
    UInt32 uiData;
    for (SInt32 i = 0; i < usQuerySize; i++)
    {
        if (ppOcclusionQuery[i])
        {
            ppOcclusionQuery[i]->GetData(&uiData, 4, D3DGETDATA_FLUSH);
            ppOcclusionQuery[i]->Release();
            ppOcclusionQuery[i] = 0;
        }
    }
    for (SInt32 j = 0; j < 3; j++)
    {
        if (pSunTests[j].pQuery)
        {
            pSunTests[j].pQuery->GetData(&uiData, 4, D3DGETDATA_FLUSH);
            pSunTests[j].pQuery->Release();
            pSunTests[j].pQuery = 0;
            pSunTests[j].bActive = false;
        }
    }
    bWaitingForSunQueury = false;
    for (NiTListIterator pNode = ReferenceVolumeList.GetHeadPos(); !ReferenceVolumeList.IsEmpty(); )
    {
        ReferenceVolume* pElement = ReferenceVolumeList.GetNext(pNode);
        if (pElement && pElement->m_pQuery)
        {
            pElement->m_pQuery->GetData(&uiData, 4, D3DGETDATA_FLUSH);
            pElement->m_pQuery->Release();
            pElement->m_pQuery = 0;
        }
    }
    usQueryCount = 0;
    usQuerySize = 0;
    delete[] ppOcclusionQuery;
    ppOcclusionQuery = 0;
}
#endif
