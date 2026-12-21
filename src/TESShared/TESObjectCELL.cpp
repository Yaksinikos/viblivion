// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectCELL.cpp).
#include "BSShared/BSAssert.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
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
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/MapShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SpeedTreeBranchShader.h"
#ifdef VIBLIVION
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/SpeedTreeLeafShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/WorldSnap.h"
#include "RenderThread.h"
#endif
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustum.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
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
#include "Oblivion/Audio/ImpactMixer.h"
#include "TESShared/Havok/DecalCaster.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/DebugText.h"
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
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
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
#include "TESShared/ExtraDataCell.h"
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
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataGrass.h"
#include "TESShared/RegionSystem/TESRegionDataList.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionDataObjects.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionGrassObject.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionObject.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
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
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/TempEffects/BSTempEffectDecal.h"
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
#include "TESShared/TESFaction.h"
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
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRoad.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSubSpace.h"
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
#include <xmmintrin.h>
#include "TESShared/GlobalFunc.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "TESShared/TempEffects/BSTECreateTask.h"
float RandomFloat(float max);
// GLOBAL PC1.2.1 0x00B35C08 XB1.2.1 ? PC1.2 0x00B35C08 PC1.1 0x00AF3408 PC1.0 0x00ADB188 XB1.0 ?. Name src: OR PDB
DecalCaster* TESObjectCELL::pDecalCaster;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C9BE0 XB1.2.1 0x82204A88 PC1.2 0x004C9BF0 PC1.1 0x004C1160 PC1.0 0x004C1060 XB1.0 ?.
SInt32 TESObjectCELL::GetQuadForRef(TESObjectREFR* apRef)
{
    SInt32 iretval = 0;
    if (apRef && apRef->GetParentCell() && !apRef->GetParentCell()->GetInterior())
    {
        float x = fmod((double)apRef->GetLocationOnReference().x, 4096.0);
        if (abs((SInt32)x) > 0x800)
            iretval = 1;
        float y = fmod((double)apRef->GetLocationOnReference().y, 4096.0);
        if (abs((SInt32)y) > 0x800)
            iretval += 2;
    }
    return iretval;
}

// GLOBAL PC1.2.1 0x00B35E34 XB1.2.1 ? PC1.2 0x00B35E34 PC1.1 0x00AF3684 PC1.0 0x00ADB404 XB1.0 ?. Name src: inferred
SInt32 g_iEnumCloseRefsDepth;
// GLOBAL PC1.2.1 0x00B35E24 XB1.2.1 ? PC1.2 0x00B35E24 PC1.1 0x00AF3674 PC1.0 0x00ADB3F4 XB1.0 ?. Name src: inferred
TESWorldSpace* g_pEnumCloseRefsWorld;
// GLOBAL PC1.2.1 0x00B097B4 XB1.2.1 ? PC1.2 0x00B097B4 PC1.1 0x00ACA938 PC1.0 0x00AB5338 XB1.0 ?. Name src: inferred
float g_fEnumCloseRefsDist = 3.402823466e+38f;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D5E30 XB1.2.1 0x822078D0 PC1.2 0x004D5EA0 PC1.1 0x004CB590 PC1.0 0x004CB6E0 XB1.0 ?.
bool TESObjectCELL::EnumReferencesCloseToPointFromInterior(TESObjectCELL* apStartInt, const NiPoint3& aPoint1, float afRadius1, const NiPoint3& aPoint2, float afRadius2,
                  bool (*apfnEnumFunc)(TESObjectREFR*, intptr_t), intptr_t aiEnumData)
{
    if (apStartInt)
        TESObjectCELL::CellRefObjectThreadLock.LockEnter(apStartInt);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A1BC20 XB1.2.1 ? PC1.2 0x00A1B940 PC1.1 0x009F1E10 PC1.0 0x009E0790 XB1.0 ?.
    // GLOBAL PC1.2.1 0x00B35E38 XB1.2.1 ? PC1.2 0x00B35E38 PC1.1 0x00AF3688 PC1.0 0x00ADB408 XB1.0 ? `TESObjectCELL::EnumReferencesCloseToPointFromInterior'::`4'::checkedcells. Name src: inferred
    static NiTList<TESObjectCELL*> checkedcells;
    // GLOBAL PC1.2.1 0x00B35E28 XB1.2.1 ? PC1.2 0x00B35E28 PC1.1 0x00AF3678 PC1.0 0x00ADB3F8 XB1.0 ? `TESObjectCELL::EnumReferencesCloseToPointFromInterior'::`4'::extcoord. Name src: inferred
    static NiPoint3 extcoord;
    bool bstopenum = false;
    if (!g_iEnumCloseRefsDepth)
    {
        extcoord = NiPoint3::ZERO;
        g_pEnumCloseRefsWorld = 0;
        g_fEnumCloseRefsDist = 3.402823466e+38F;
    }
    if (apStartInt && apfnEnumFunc)
    {
        g_iEnumCloseRefsDepth++;
        checkedcells.AddTail(apStartInt);
        NiTList<TESObjectREFR*> listTeleportDoors;
        BSSimpleList<TESObjectREFR*>* plist = &apStartInt->listReferences;
        while (plist && !bstopenum)
        {
            TESObjectREFR* pref = plist->m_item;
            plist = plist->m_pkNext;
            if (!pref)
                continue;
            if (afRadius1 != 3.402823466e+38F && LengthCheck(&pref->GetLocationOnReference(), aPoint1, afRadius1) >= 0)
                continue;
            if (afRadius2 != 3.402823466e+38F && !(afRadius1 == afRadius2 && aPoint1 == aPoint2)
                && LengthCheck(&pref->GetLocationOnReference(), aPoint2, afRadius2) >= 0)
                continue;
            if (apfnEnumFunc(pref, aiEnumData))
                bstopenum = true;
            if (pref->GetObjectReference()->GetFormType() != DOOR_ID || pref->GetObjectReference() == pJailMarker)
                continue;
            DoorTeleportData* ptel = pref->GetTeleport();
            if (!ptel)
                continue;
            TESWorldSpace* ptelworld = ptel->GetTeleportWorldSpace();
            TESObjectCELL* ptelint = ptel->GetTeleportCell();
            if (ptelint && !ptelint->GetInterior())
                ptelint = 0;
            if (ptelworld)
            {
                float fmindoordist = 3.402823466e+38F;
                if (afRadius1 != 3.402823466e+38F)
                {
                    float fdoordist = afRadius1 - pref->GetDistanceFromPoint(aPoint1);
                    if (fdoordist < 3.402823466e+38F)
                        fmindoordist = fdoordist;
                }
                if (afRadius2 != 3.402823466e+38F && afRadius2 != afRadius1)
                {
                    float fdoordist = afRadius2 - pref->GetDistanceFromPoint(aPoint2);
                    if (fdoordist < fmindoordist)
                        fmindoordist = fdoordist;
                }
                if (g_pEnumCloseRefsWorld && !(fmindoordist > g_fEnumCloseRefsDist))
                    continue;
                g_fEnumCloseRefsDist = fmindoordist;
                extcoord = ptel->GetTeleportPosition();
                g_pEnumCloseRefsWorld = ptelworld;
            }
            else if (ptelint)
            {
                if (!checkedcells.FindPos(ptelint))
                    listTeleportDoors.AddTail(pref);
            }
        }
        NiTListIterator it = listTeleportDoors.GetHeadPos();
        while (it && !bstopenum)
        {
            TESObjectREFR* pref = listTeleportDoors.GetNext(it);
            if (!pref)
                continue;
            float fmindoordist = 3.402823466e+38F;
            if (afRadius1 != 3.402823466e+38F)
            {
                float fdoordist = afRadius1 - pref->GetDistanceFromPoint(aPoint1);
                if (fdoordist < 3.402823466e+38F)
                    fmindoordist = fdoordist;
            }
            if (afRadius2 != 3.402823466e+38F && afRadius2 != afRadius1)
            {
                float fdoordist = afRadius2 - pref->GetDistanceFromPoint(aPoint2);
                if (fdoordist < fmindoordist)
                    fmindoordist = fdoordist;
            }
            DoorTeleportData* ptel = pref->GetTeleport();
            if (!TESObjectCELL::EnumReferencesCloseToPointFromInterior(ptel->GetTeleportCell(), ptel->GetTeleportPosition(), fmindoordist, aPoint2,
                              3.402823466e+38F, apfnEnumFunc, aiEnumData))
                bstopenum = true;
        }
        g_iEnumCloseRefsDepth--;
    }
    if (!g_iEnumCloseRefsDepth)
    {
        checkedcells.RemoveAll();
        if (!bstopenum && g_pEnumCloseRefsWorld)
        {
            g_pEnumCloseRefsWorld->EnumReferencesCloseToPoint(extcoord, g_fEnumCloseRefsDist, aPoint2, 3.402823466e+38F, apfnEnumFunc, aiEnumData);
            bstopenum = true;
        }
    }
    if (apStartInt)
        TESObjectCELL::CellRefObjectThreadLock.LockLeave(apStartInt);
    return !bstopenum;
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009E3220 XB1.2.1 ? PC1.2 0x009E2F40 PC1.1 0x009AD710 PC1.0 0x009A2530 XB1.0 ?.
// DEST PC1.2.1 0x00A1BBF0 XB1.2.1 ? PC1.2 0x00A1B910 PC1.1 0x009F1EA0 PC1.0 0x009E0820 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B097E0 XB1.2.1 ? PC1.2 0x00B097E0 PC1.1 0x00AF340C PC1.0 0x00ADB18C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDefaultCOCPlacement("bDefaultCOCPlacement:General", false);

// Globals the code reaches by their executable address.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CA6C0 XB1.2.1 0x82202968 PC1.2 0x004CA6F0 PC1.1 0x004C24F0 PC1.0 0x004C2400 XB1.0 ?.
bool TESObjectCELL::CantTravelFrom()
{
    bool bflag = false;
    if (cCellFlags & 4)
        bflag = true;
    UInt8 ucInterior = GetInterior();
    if (ucInterior)
        bflag = !bflag;
    if (bflag)
        return true;
    if (!ucInterior && pWorldSpace)
        return this->pWorldSpace->CantTravelFrom();
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CA980 XB1.2.1 ? PC1.2 0x004CA9A0 PC1.1 0x004C0CE0 PC1.0 0x004C0BE0 XB1.0 ?.
TESGlobal* TESObjectCELL::GetOwnershipGlobal()
{
    return ExtraData.GetGlobal();
}

// Updates the managed nodes of the loaded cells.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CCCE0 XB1.2.1 ? PC1.2 0x004CCD10 PC1.1 0x004C5510 PC1.0 0x004C55B0 XB1.0 ?.
void TESObjectCELL::UpdateExteriorWorld(float afTime)
{
    if (TESObjectCELL::ExteriorWorld())
        ((bhkWorld*)TESObjectCELL::ExteriorWorld())->Update();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CB040 XB1.2.1 ? PC1.2 0x004CB060 PC1.1 0x004C1280 PC1.0 0x004C1180 XB1.0 ?.
void TESObjectCELL::ProcessActors()
{
    CellRefLockEnter();
    g_processManager.ProcessActors(&listReferences);
    CellRefLockLeave();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CCC50 XB1.2.1 0x8220D430 PC1.2 0x004CCC80 PC1.1 0x004C5460 PC1.0 0x004C5500 XB1.0 ?.
void TESObjectCELL::RunAnimations()
{
    TESObjectCELL::CellRefObjectThreadLock.LockEnter(this);
    if (cCellState == 6)
    {
        for (BSSimpleList<TESObjectREFR*>* plist = &listReferences; plist; )
        {
            TESObjectREFR* pobj = plist->m_item;
            plist = plist->m_pkNext;
#ifdef VIBLIVION
            // look-ahead over the next five list items: node, then ref, then the ref's 3D chain (PrefetchAnimation)
            if (plist)
            {
                BSSimpleList<TESObjectREFR*>* p2 = plist->m_pkNext;
                BSSimpleList<TESObjectREFR*>* p3 = p2 ? p2->m_pkNext : 0;
                BSSimpleList<TESObjectREFR*>* p4 = p3 ? p3->m_pkNext : 0;
                if (p4)
                {
                    VIBLIVION_PREFETCH(p4->m_pkNext);
                    VIBLIVION_PREFETCH(p4->m_item);
                }
                if (p3 && p3->m_item)
                    p3->m_item->PrefetchAnimation(0);
                if (p2 && p2->m_item)
                    p2->m_item->PrefetchAnimation(1);
                if (plist->m_item)
                    plist->m_item->PrefetchAnimation(2);
            }
#endif
            if (pobj)
            {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                if (!pobj->IsActor() || ((Actor*)pobj)->bProcessMe)
#else
                if (!pobj->IsActor() || ((Actor*)pobj)->bProcessMe || pSaveLoadGame->GetLoading())
#endif
                    pobj->UpdateAnimation();
            }
        }
    }
    TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CCD00 XB1.2.1 0x8220DBD8 PC1.2 0x004CCD30 PC1.1 0x004C5560 PC1.0 0x004C5600 XB1.0 ?.
bool TESObjectCELL::IsFormCellChild(FORM* apFORM)
{
    bool bResult = false;
    if (apFORM)
    {
        if (apFORM->form == formEnumString[2].iFormString)
        {
            UInt32 uiGroupType = apFORM->iFormID;
            if (uiGroupType == 6 || (uiGroupType > 7 && uiGroupType <= 10))
                bResult = true;
        }
        else
        {
            bResult = IsFormTypeCellChild((UInt8)TESForm::GetFormTypeFromFormString(apFORM->form));
        }
    }
    return bResult;
}

extern SettingT<INISettingCollection> bUseMultiThreadedTrees;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CD090 XB1.2.1 0x8220FDF0 PC1.2 0x004CD0C0 PC1.1 0x004C6510 PC1.0 0x004C65B0 XB1.0 ?.
void TESObjectCELL::QueueReferences()
{
    CellRefLockEnter();
    for (BSSimpleList<TESObjectREFR*>* plist = &listReferences; plist; plist = plist->m_pkNext)
    {
        TESObjectREFR* pref = plist->m_item;
        if (!pref)
            continue;
#if OBLIVION_VERSION < OBLIVION_1_1_425
        if (!pref->Get3D() && !pref->GetDisabled() && !pref->GetDelete())
#else
        if (pref->Get3D() && !pref->HasTemp3D())
        {
            if (pref->GetDisabled() || pref->GetDelete())
                pref->Set3D(0);
        }
        else if (!pref->GetDisabled() && !pref->GetDelete())
#endif
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            if (!bUseMultiThreadedTrees.uValue.b && pref->GetObjectReference() && pref->GetObjectReference()->GetFormType() == TREE_ID)
                tes->AttachModel(pref, this, 0, 0);
            else
#endif
            pModelLoader->QueueReference(pref, tes->GetCellPriority(this, 0));
        }
    }
    CellRefLockLeave();
}

// GLOBAL PC1.2.1 0x00B35C04 XB1.2.1 0x82AF1428 PC1.2 0x00B35C04 PC1.1 0x00AF3404 PC1.0 0x00ADB184 XB1.0 ?. Name src: OR PDB
SInt32 TESObjectCELL::iDecalsThisFrame;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline NiAVObject* GetQuadNodeChild(NiNode* root, UInt32 arg, UInt32 type)
{
    UInt32 index = arg + 2;
    NiAVObject* pResult = 0;
    if (root)
    {
        NiNode* node = (NiNode*)root->GetAt(index);
        if (node)
            pResult = node->GetAt(type);
    }
    return pResult;
}

// FUNCTION PC1.2.1 0x004D55E0 XB1.2.1 0x822006C0 PC1.2 0x004D5650 PC1.1 0x004CCC50 PC1.0 0x004CCDE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004D3210 XB1.2.1 0x822005F8 PC1.2 0x004D3280 PC1.1 0x004CCBB0 PC1.0 0x004CCD40 XB1.0 ?.
TESObjectCELL::TESObjectCELL()
{
    cCellFlags = 0;
    cCellState = 0;
    lighting = 0;
    pCellLand = 0;
    pCellGrid = 0;
    SetFormType(CELL_ID);
    pWorldSpace = 0;
    cCellGameFlags = 0;
    SetInitialized(1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C97E0 XB1.2.1 ? PC1.2 0x004C97E0 PC1.1 0x004C0770 PC1.0 0x004C0670 XB1.0 ?.
void TESObjectCELL::SetCellFlags(char acVal)
{
    cCellFlags = acVal;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C9780 XB1.2.1 0x82200A80 PC1.2 0x004C9780 PC1.1 0x004C0710 PC1.0 0x004C0610 XB1.0 ?.
void TESObjectCELL::ClearData()
{
    ExtraData.RemoveNonPersistentCellData();
    delete lighting;
    lighting = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D3570 XB1.2.1 0x82200D48 PC1.2 0x004D35E0 PC1.1 0x004CA600 PC1.0 0x004CA760 XB1.0 ?.
bool TESObjectCELL::SaveEdit(TESFile* apFile)
{
    Save();
    apFile->AddFormA(this);
    FORM groupform;
    groupform.form = formEnumString[GRUP_ID].iFormString;
    groupform.iFormID = 6;
    groupform.flags = GetFormID();
    groupform.length = 0;
    groupform.iVersionControl = 0;
    apFile->StartGroup(&groupform);
    SaveReferences(apFile);
    return true;
}

// Public area (0x20) or hand changed (0x40).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C9880 XB1.2.1 ? PC1.2 0x004C9880 PC1.1 0x004C0830 PC1.0 0x004C0730 XB1.0 ?.
bool TESObjectCELL::GetPublicState()
{
    if (cCellFlags & 0x20)
        return true;
    return GetTempPublic();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CA6A0 XB1.2.1 ? PC1.2 0x004CA6D0 PC1.1 0x004C24C0 PC1.0 0x004C23D0 XB1.0 ?.
bool TESObjectCELL::GetCantWaitHere()
{
    bool bResult = true;
    if (GetInterior())
    {
        if (!(GetFormFlags() & 0x80000))
            bResult = false;
    }
    else if (pWorldSpace)
        // The flag test of the worldspace shares its code with TESObjectREFR::HasTemp3D.
        return ((TESObjectREFR*)this->pWorldSpace)->HasTemp3D();
    else
        bResult = false;
    return bResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CCBA0 XB1.2.1 ? PC1.2 0x004CCBD0 PC1.1 0x004C1750 PC1.0 0x004C1660 XB1.0 ?.
void TESObjectCELL::SetLoadingTempData(bool abVal)
{
    UInt32 uiFlags = GetFormFlags();
    if (abVal)
        this->SetFormFlags(uiFlags | 0x400);
    else
        this->SetFormFlags(uiFlags & ~0x400);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C9890 XB1.2.1 ? PC1.2 0x004C9890 PC1.1 0x004C0850 PC1.0 0x004C0750 XB1.0 ?.
bool TESObjectCELL::GetHideLand()
{
    if (!bInterior)
        return bHideLand;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CAFF0 XB1.2.1 ? PC1.2 0x004CB010 PC1.1 0x004C1140 PC1.0 0x004C1040 XB1.0 ?.
SInt32 TESObjectCELL::GetCanopyShadowMask(NiRenderedTexture*& apOutTex, _D3DLOCKED_RECT*& apOutRect)
{
    if (GetInterior())
        return 0;
    return ExtraData.GetCanopyShadowMask(apOutTex, apOutRect);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CB730 XB1.2.1 ? PC1.2 0x004CB750 PC1.1 0x004C3670 PC1.0 0x004C3660 XB1.0 ?.
UInt32 TESObjectCELL::GetLightCount()
{
    CellRefLockEnter();
    UInt32 unumLights = 0;
    for (BSSimpleList<TESObjectREFR*>* plist = &listReferences; plist; )
    {
        TESObjectREFR* pref = plist->m_item;
        plist = plist->m_pkNext;
        if (pref && pref->GetObjectReference()->GetFormType() == LIGH_ID)
            unumLights++;
    }
    CellRefLockLeave();
    return unumLights;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CBA80 XB1.2.1 0x822063B0 PC1.2 0x004CBAA0 PC1.1 0x004C3B40 PC1.0 0x004C3B30 XB1.0 ?.
TESObjectREFR* TESObjectCELL::GetFirstRefr(TESObject* apObject, bool abSkipDeleted)
{
    if (!apObject)
        return 0;
    TESObjectCELL::CellRefObjectThreadLock.LockEnter(this);
    for (BSSimpleList<TESObjectREFR*>* pList = &listReferences; pList; )
    {
        if (pList->IsEmpty())
            break;
        TESObjectREFR* pRef = pList->m_item;
        TESForm* base = pRef->GetObjectReference();
        pList = pList->m_pkNext;
        if (base && (!abSkipDeleted || !pRef->GetDelete()) && base == apObject)
        {
            TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
            return pRef;
        }
    }
    TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CB8C0 XB1.2.1 0x82205E30 PC1.2 0x004CB8E0 PC1.1 0x004C37F0 PC1.0 0x004C37E0 XB1.0 ?.
bool TESObjectCELL::RunScripts(bool bIgnore3D, bool bIgnoreActors)
{
    bool bquit = false;
    CellRefLockEnter();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    TESObjectCELL* poldparent = pPlayer->GetParentCell();
#endif
    BSSimpleList<TESObjectREFR*>* pList = &listReferences;
    if (pList)
    {
        do
        {
            TESObjectREFR* pref = pList->m_item;
            pList = pList->m_pkNext;
#ifdef VIBLIVION
            // look-ahead: node and reference two on, the next reference's 3D
            if (pList)
            {
                if (BSSimpleList<TESObjectREFR*>* p2 = pList->m_pkNext)
                {
                    VIBLIVION_PREFETCH(p2->m_pkNext);
                    VIBLIVION_PREFETCH(p2->m_item);
                }
                if (pList->m_item)
                    pList->m_item->PrefetchAnimation(0);
            }
#endif
            if (!pref)
                continue;
            if (!bIgnore3D && !pref->Get3D())
            {
                bool bFlag = pref->GetDisabled();
                if (!bFlag)
                    continue;
            }
            if (pref->IsActor() && bIgnoreActors)
                continue;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            if (pref->RunScript() && !bIgnore3D)
#else
            if ((pref->RunScript() && !bIgnore3D) || poldparent != pPlayer->GetParentCell())
#endif
            {
                bquit = true;
                break;
            }
        } while (pList);
    }
    CellRefLockLeave();
    return bquit;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CBB20 XB1.2.1 0x82206478 PC1.2 0x004CBB40 PC1.1 0x004C3BD0 PC1.0 0x004C3BC0 XB1.0 ?.
TESObjectREFR* TESObjectCELL::GetFirstRefrType(UInt8 aType, bool abSkipDeleted)
{
    TESObjectCELL::CellRefObjectThreadLock.LockEnter(this);
    for (BSSimpleList<TESObjectREFR*>* pList = &listReferences; pList; )
    {
        if (pList->IsEmpty())
            break;
        TESObjectREFR* pRef = pList->m_item;
        TESForm* pObj = pRef->GetObjectReference();
        pList = pList->m_pkNext;
        if (pObj && (!abSkipDeleted || !pRef->GetDelete()) && pObj->GetFormType() == aType)
        {
            TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
            return pRef;
        }
    }
    TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CBD30 XB1.2.1 0x82208188 PC1.2 0x004CBD50 PC1.1 0x004C40E0 PC1.0 0x004C4180 XB1.0 ?.
void TESObjectCELL::BuildTeleportDoorList(BSSimpleList<TESObjectREFR*>* apOutList)
{
    BSSimpleList<TESObjectREFR*>* plist = (BSSimpleList<TESObjectREFR*>*)apOutList;
    if (!plist)
        return;
    CellRefLockEnter();
    for (BSSimpleList<TESObjectREFR*>* node = &listReferences; node; node = node->m_pkNext)
    {
        TESObjectREFR* pref = node->m_item;
        if (!pref || pref->GetDisabled() || pref->GetDelete())
            continue;
        TESForm* pbase = pref->GetObjectReference();
        if (pbase->GetFormType() == DOOR_ID && pbase != pJailMarker && pref->GetTeleport())
            plist->AddHead(pref);
    }
    CellRefLockLeave();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CBDB0 XB1.2.1 0x82208248 PC1.2 0x004CBDD0 PC1.1 0x004C4160 PC1.0 0x004C4200 XB1.0 ?.
void TESObjectCELL::BuildLocalMapDoorList(BSSimpleList<TESObjectREFR*>* apOutList)
{
    if (!apOutList)
        return;
    CellRefLockEnter();
    for (BSSimpleList<TESObjectREFR*>* plist = &listReferences; plist; plist = plist->m_pkNext)
    {
        TESObjectREFR* pref = plist->m_item;
        if (pref && !pref->GetDisabled() && !pref->GetDelete())
        {
            TESForm* pbase = pref->GetObjectReference();
            if (pbase->GetFormType() == DOOR_ID && pbase != pJailMarker)
            {
                TESObjectDOOR* pdoor = (TESObjectDOOR*)pref->GetObjectReference();
                if (pref->GetTeleport() || pdoor->IsRandomDoor())
                    apOutList->AddHead(pref);
            }
        }
    }
    CellRefLockLeave();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CBA50 XB1.2.1 ? PC1.2 0x004CBA70 PC1.1 0x004C3B10 PC1.0 0x004C3B00 XB1.0 ?.
TESObjectREFR* TESObjectCELL::GetFirstRefr()
{
    CellRefLockEnter();
    TESObjectREFR* pRef = listReferences.m_item;
    CellRefLockLeave();
    return pRef;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C9D10 XB1.2.1 0x82208370 PC1.2 0x004C9D20 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 TESObjectCELL::GetTempDataOffset()
{
    UInt32 result = 0;
    if (GetInterior())
        result = iTempDataOffset;
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D4790 XB1.2.1 0x8220C1E8 PC1.2 0x004D4800 PC1.1 0x004CC7F0 PC1.0 0x004CC980 XB1.0 ?.
TESObjectREFR* TESObjectCELL::CreateLootBagAtRef(TESObjectREFR* apRef)
{
    bool bset = false;
    NiPoint3 pos;
    if (apRef && apRef->GetParentCell() == this)
    {
        pos = apRef->GetLocationOnReference();
        bset = true;
    }
    else if (pPlayer->GetParentCell() == this)
    {
        pos = pPlayer->GetLocationOnReference();
        bset = true;
    }
    else if (cCellState == 3)
    {
        TESPathGrid* pgrid = pCellGrid;
        if (pgrid && pgrid->GetPointCount())
        {
            TESPathGridPoint testpoint;
            testpoint.SetCoord(pPlayer->GetLocationOnReference());
            bool bignore;
            TESPathGridPoint* ppoint = pgrid->GetLowestCostPoint(&testpoint, pPlayer, 0, 0, &bignore);
            if (ppoint)
            {
                pos = ppoint->GetCoord();
                bset = true;
            }
        }
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.2 change: no bag is made without a placement point, nor kept when nothing was put in it.
    if (!bset)
        return 0;
#else
    if (!bset)
    {
        NiPoint3 rot;
        DetermineCOCPlacement(pos, rot);
    }
#endif
    TESObjectREFR* pbagref = new TESObjectREFR;
    pbagref->SetLocationOnReference(pos);
    pbagref->SetObjectReference((TESBoundObject*)pDefLootBag);
    pbagref->SetOwner(pPlayer->GetObjectReference());
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (FillLootBag(pbagref))
        AddReference(pbagref);
    else
    {
        delete pbagref;
        pbagref = 0;
    }
#else
    FillLootBag(pbagref);
    AddReference(pbagref);
#endif
    return pbagref;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C9F80 XB1.2.1 ? PC1.2 0x004C9F90 PC1.1 0x004C16B0 PC1.0 0x004C15C0 XB1.0 ?.
bool TESObjectCELL::GetHasTempData()
{
    return bHasTempData;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C9FC0 XB1.2.1 0x8220C700 PC1.2 0x004C9FD0 PC1.1 0x004C16F0 PC1.0 0x004C1600 XB1.0 ?.
bool TESObjectCELL::SetFormEditorID(const char* apEditorID)
{
    if (strlen(apEditorID))
        ExtraData.SetEditorID(apEditorID);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CA3D0 XB1.2.1 0x82200AD0 PC1.2 0x004CA400 PC1.1 0x004C1EF0 PC1.0 0x004C1D10 XB1.0 ?.
void TESObjectCELL::Save()
{
    StartForm();
    TESFullName::Save();
    AddChunk(DATA_ID, (const char*)&cCellFlags, 1);
    if (GetInterior())
    {
        if (!lighting)
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 327);
        else
            AddChunk(XCLL_ID, lighting, 0x28);
    }
    else
    {
        if (!coords)
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 334);
        else
            AddChunk(XCLC_ID, coords, 8);
    }
    ExtraData.Save();
    CloseForm();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D4970 XB1.2.1 0x8220C7F0 PC1.2 0x004D49E0 PC1.1 0x004C9080 PC1.0 0x004C91E0 XB1.0 ?.
void TESObjectCELL::UpdateManagedNodes(float afTime)
{
    TESObjectCELL::iDecalsThisFrame = 0;
    if ((cCellFlags & 1) && cCellState == 6)
    {
        bhkWorld* pw = (bhkWorld*)ExtraData.GetBHKWorld();
        if (pw)
            pw->Update();
    }
    for (SInt32 i = 0; i < 4; i++)
    {
        NiNode* pactivenode = QuadNodeChild(i, QNC_ACTIVE);
        if (pactivenode && !pactivenode->GetAppCulled())
            pactivenode->UpdateSelected(afTime);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CCD40 XB1.2.1 0x8220DC70 PC1.2 0x004CCD70 PC1.1 0x004C55B0 PC1.0 0x004C5650 XB1.0 ?.
bool TESObjectCELL::IsFormTypeChild(UInt8 aeType)
{
    switch (aeType)
    {
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x36:
        return true;
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CCD60 XB1.2.1 0x8220E718 PC1.2 0x004CCD90 PC1.1 0x004C1830 PC1.0 0x004C1740 XB1.0 ?.
void TESObjectCELL::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    if (aiFlags & CHANGE_CELL_OWNERSHIP)
    {
        TESForm* powner = ExtraData.GetOwner();
        if (powner)
        {
            this->ExtraData.SetOwnership(TESForm::GetFormByNumericID((UInt32)powner));
            AddChange(CHANGE_CELL_OWNERSHIP);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CCED0 XB1.2.1 0x8220E970 PC1.2 0x004CCF00 PC1.1 0x004C1960 PC1.0 0x004C1870 XB1.0 ?.
SeenData* TESObjectCELL::GetSeenData()
{
    return ExtraData.GetSeenData();
}

// Editor name of exterior cells without one.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D56A0 XB1.2.1 0x82201F10 PC1.2 0x004D5710 PC1.1 0x004CCC70 PC1.0 0x004CCE00 XB1.0 ?.
TESForm* TESObjectCELL::CreateDuplicateForm(bool abCreateEditorID, NiTPointerMap<TESForm*, TESForm*>* apCopyMap)
{
    TESObjectCELL* pdupcell = 0;
    if (GetInterior())
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 1196);
    else
    {
        pdupcell = dynamic_cast<TESObjectCELL*>(TESForm::CreateDuplicateForm(false, apCopyMap));
        TESObjectLAND* pland = pCellLand;
        if (pland)
        {
            TESObjectLAND* pdupland = dynamic_cast<TESObjectLAND*>(pland->CreateDuplicateForm(false, apCopyMap));
            if (pdupland)
            {
                pdupcell->SetLand(pdupland);
                pdupland->SetCell(pdupcell);
                pdupland->SetAltered(true);
            }
        }
        TESPathGrid* pgrid = pCellGrid;
        if (pgrid)
        {
            TESPathGrid* pdupgrid = dynamic_cast<TESPathGrid*>(pgrid->CreateDuplicateForm(false, apCopyMap));
            if (pdupgrid)
            {
                pdupcell->SetPathGrid(pdupgrid);
                pdupgrid->SetParentCell(pdupcell);
                pdupgrid->SetAltered(true);
            }
        }
        CellRefLockEnter();
        BSSimpleList<TESObjectREFR*> templist;
        BSSimpleList<TESObjectREFR*>* plist = &listReferences;
        while (plist && !plist->IsEmpty())
        {
            TESObjectREFR* pref = plist->m_item;
            if (!pref->GetTemporary() && (GetInterior() || GetPersistentCell() || !pref->GetRefPersists()))
            {
                templist.AddHead(pref);
            }
            plist = plist->m_pkNext;
        }
        CellRefLockLeave();
        BSSimpleList<TESObjectREFR*>* entry = &templist;
        do
        {
            if (entry->IsEmpty())
                break;
            TESObjectREFR* pdupref = dynamic_cast<TESObjectREFR*>(entry->m_item->CreateDuplicateForm(false, apCopyMap));
            if (pdupref)
            {
                bool flag = pdupcell->GetPersistentCell();
                pdupref->SetRefPersists(flag);
                pdupcell->AddReference(pdupref);
                pdupref->SetAltered(true);
            }
            entry = entry->m_pkNext;
        } while (entry);
        templist.RemoveAll();
    }
    return pdupcell;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CDFF0 XB1.2.1 0x82202220 PC1.2 0x004CE040 PC1.1 0x004C22B0 PC1.0 0x004C2150 XB1.0 ?.
void TESObjectCELL::Copy(TESForm* apCopy)
{
    TESObjectCELL* pCopy = dynamic_cast<TESObjectCELL*>(apCopy);
    if (!pCopy)
        return;
    CopyAllComponents(pCopy);
    ExtraData.CopyList(pCopy->GetExtra());
    delete lighting;
    lighting = 0;
    cCellFlags = pCopy->cCellFlags;
    CreateCellData();
    if (GetInterior())
    {
        INTERIOR_DATA* pdata = lighting;
        INTERIOR_DATA* pcopydata = pCopy->GetInteriorData();
        BS_ASSERT_LINE(pcopydata || !pdata, "C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 1387);
        if (pdata && pcopydata)
            *pdata = *pcopydata;
    }
    else
    {
        EXTERIOR_DATA* pdata = GetExteriorData();
        EXTERIOR_DATA* pcopydata = pCopy->GetExteriorData();
        BS_ASSERT_LINE(pcopydata || !pdata, "C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 1395);
        if (pdata && pcopydata)
            *pdata = *pcopydata;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CDEC0 XB1.2.1 0x82201D18 PC1.2 0x004CDF10 PC1.1 0x004C6E90 PC1.0 0x004C6EE0 XB1.0 ?.
bool TESObjectCELL::SavesBefore(FORM* apGroupFORM)
{
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString)
    {
        switch (apGroupFORM->iFormID)
        {
        case 0:
            bretval = TESForm::SavesBefore(apGroupFORM);
            break;
        case 2:
            if (GetInterior())
            {
                if (GetGroupBlockKey() < apGroupFORM->flags)
                    bretval = true;
            }
            break;
        case 3:
            if (GetInterior())
            {
                if (GetGroupSubBlockKey() < apGroupFORM->flags)
                    bretval = true;
            }
            break;
        case 6:
        case 8:
        case 9:
        case 10:
            {
                TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(TESForm::GetFormByNumericID(apGroupFORM->flags));
                if (pcell)
                    bretval = SavesBefore(pcell);
            }
            break;
        case 4:
            if (GetInterior())
                bretval = true;
            else if (GetFormFlags() & 0x400)
                bretval = true;
            else if (GetGroupBlockKey() < apGroupFORM->flags)
                bretval = true;
            break;
        case 5:
            if (GetInterior())
                bretval = true;
            else if (this->GetFormFlags() & 0x400)
                bretval = true;
            else if (GetGroupSubBlockKey() < apGroupFORM->flags)
                bretval = true;
            break;
        case 1:
            if (GetInterior())
                bretval = true;
            else
            {
                TESWorldSpace* world = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(apGroupFORM->flags));
                if (world)
                    bretval = SavesBefore(world);
            }
            break;
        case 7:
            bretval = true;
            break;
        default:
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 1179);
            break;
        }
    }
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CDC90 XB1.2.1 0x822019A0 PC1.2 0x004CDCE0 PC1.1 0x004C6C60 PC1.0 0x004C6CB0 XB1.0 ?.
bool TESObjectCELL::SavesBefore(TESForm* apForm)
{
    bool bretval = false;
    SInt32 type = apForm->GetFormType();
    switch (type)
    {
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x36:
        {
            TESChildCell* pcellchild = dynamic_cast<TESChildCell*>(apForm);
            if (pcellchild->GetSaveParentCell() == this)
                bretval = true;
            else
                bretval = SavesBefore(pcellchild->GetSaveParentCell());
        }
        break;
    case 0x35:
        if (GetInterior())
            bretval = true;
        else
            bretval = GetWorldSpace()->SavesBefore(apForm);
        break;
    case 0x37:
        {
            TESTerrainLODQuadRoot* pLOD = dynamic_cast<TESTerrainLODQuadRoot*>(apForm);
            if (GetInterior())
                bretval = true;
            else
            {
                TESForm* world = (TESForm*)pLOD->GetWorldSpace();
                TESWorldSpace* myWorld = GetWorldSpace();
                if (world == myWorld)
                    bretval = false;
                else
                    bretval = myWorld->SavesBefore(world);
            }
        }
        break;
    case 0x38:
        {
            TESRoad* proad = dynamic_cast<TESRoad*>(apForm);
            if (GetInterior())
                bretval = true;
            else
            {
                TESForm* world = proad->GetWorldSpace();
                TESWorldSpace* myWorld = GetWorldSpace();
                if (world != myWorld)
                    bretval = myWorld->SavesBefore(world);
                else
                    bretval = false;
            }
        }
        break;
    case 0x30:
        {
            TESObjectCELL* pothercell = dynamic_cast<TESObjectCELL*>(apForm);
            if (!pothercell)
                break;
            bool interior = GetInterior();
            if (interior && !pothercell->GetInterior())
            {
                bretval = true;
                break;
            }
            bool otherInterior = pothercell->GetInterior();
            if (interior != otherInterior)
                break;
            if (!interior)
            {
                TESWorldSpace* myWorld = pWorldSpace;
                TESWorldSpace* world = 0;
                if (!otherInterior)
                    world = pothercell->pWorldSpace;
                if (myWorld != world)
                {
                    bretval = myWorld->SavesBefore(world);
                    break;
                }
                if (GetPersistentCell() != pothercell->GetPersistentCell())
                {
                    bretval = GetPersistentCell();
                    break;
                }
            }
            if (GetGroupBlockKey() < pothercell->GetGroupBlockKey())
                bretval = true;
            else if (GetGroupBlockKey() != pothercell->GetGroupBlockKey())
                break;
            else if (GetGroupSubBlockKey() < pothercell->GetGroupSubBlockKey())
                bretval = true;
            else if (GetGroupSubBlockKey() != pothercell->GetGroupSubBlockKey())
                break;
            else if (GetFormID() < pothercell->GetFormID())
                bretval = true;
        }
        break;
    default:
        bretval = TESForm::SavesBefore(apForm);
        break;
    }
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CA430 XB1.2.1 0x82202350 PC1.2 0x004CA460 PC1.1 0x004C2360 PC1.0 0x004C2240 XB1.0 ?.
bool TESObjectCELL::Compare(TESForm* apCompare)
{
    TESObjectCELL* pComp = dynamic_cast<TESObjectCELL*>(apCompare);
    if (!pComp)
        return true;
    if (CompareAllComponents(pComp))
        return true;
    char otherFlags = pComp->cCellFlags;
    if (cCellFlags != otherFlags)
        return true;
    if (GetInterior())
    {
        INTERIOR_DATA* pdata = GetInteriorData();
        INTERIOR_DATA* pcompdata = pComp->GetInteriorData();
        BS_ASSERT_LINE(pcompdata || !pdata, "C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 1426);
        if (pdata && pcompdata && memcmp(pdata, pcompdata, sizeof(INTERIOR_DATA)))
        {
            return true;
        }
    }
    else
    {
        EXTERIOR_DATA* pdata = GetExteriorData();
        EXTERIOR_DATA* pcompdata = pComp->GetExteriorData();
        BS_ASSERT_LINE(pcompdata || !pdata, "C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 1434);
        if (pdata && pcompdata && memcmp(pdata, pcompdata, sizeof(EXTERIOR_DATA)))
            return true;
    }
    if (ExtraData.CompareList(&pComp->ExtraData))
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CE0A0 XB1.2.1 0x822024B8 PC1.2 0x004CE0F0 PC1.1 0x004C6FA0 PC1.0 0x004C7040 XB1.0 ?.
bool TESObjectCELL::BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString)
    {
        TESWorldSpace* world = 0;
        bool interior = GetInterior();
        if (!interior)
            world = pWorldSpace;
        switch (apGroupFORM->iFormID)
        {
        case 0:
            if (abAllowParentGroups)
            {
                if (interior)
                    bretval = TESForm::BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
                else
                    bretval = world->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            }
            break;
        case 1:
            if (!interior && world->FormIDMatchesWithoutIndex(apGroupFORM->flags))
            {
                if (abAllowParentGroups)
                    bretval = true;
                else if (GetFormFlags() & 0x400)
                    bretval = true;
            }
            break;
        case 2:
        case 4:
            if (!(this->GetFormFlags() & 0x400) && abAllowParentGroups)
            {
                if (apGroupFORM->flags == GetGroupBlockKey())
                    bretval = true;
            }
            break;
        case 3:
        case 5:
            if (!(this->GetFormFlags() & 0x400))
            {
                if (apGroupFORM->flags == GetGroupSubBlockKey())
                    bretval = true;
            }
            break;
        }
    }
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CE1A0 XB1.2.1 0x82202638 PC1.2 0x004CE1F0 PC1.1 0x004C70A0 PC1.0 0x004C7140 XB1.0 ?.
void TESObjectCELL::CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup)
{
    if (!apOutGroupFORM)
        return;
    FORM* parentGroup = &apParentGroup->GroupData;
    apOutGroupFORM->form = 0;
    if (!GetInterior())
    {
        if (!parentGroup)
#if OBLIVION_VERSION < OBLIVION_1_1_425
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 1541);
        else
#else
            return;
#endif
        switch (parentGroup->iFormID)
        {
        case 0:
            if (parentGroup->flags == formEnumString[53].iFormString)
            {
                apOutGroupFORM->form = formEnumString[2].iFormString;
                apOutGroupFORM->iFormID = 1;
                apOutGroupFORM->flags = GetWorldSpace()->GetFormID();
                apOutGroupFORM->length = 0;
                apOutGroupFORM->iVersionControl = 0;
            }
            else
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 1568);
            break;
        case 1:
            if (parentGroup->flags == GetWorldSpace()->GetFormID())
            {
            if (!GetPersistentCell())
            {
                apOutGroupFORM->form = formEnumString[2].iFormString;
                apOutGroupFORM->iFormID = 4;
                apOutGroupFORM->flags = GetGroupBlockKey();
                apOutGroupFORM->length = 0;
                apOutGroupFORM->iVersionControl = 0;
            }
            else
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 1595);
            }
            else
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 1601);
            break;
        case 4:
            if (parentGroup->flags == GetGroupBlockKey())
            {
            if (!GetPersistentCell())
            {
                apOutGroupFORM->form = formEnumString[2].iFormString;
                apOutGroupFORM->iFormID = 5;
                apOutGroupFORM->flags = GetGroupSubBlockKey();
                apOutGroupFORM->length = 0;
                apOutGroupFORM->iVersionControl = 0;
            }
            else
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 1629);
            }
            else
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 1635);
            break;
        }
    }
    else if (!parentGroup)
    {
        apOutGroupFORM->form = formEnumString[2].iFormString;
        apOutGroupFORM->iFormID = 0;
        apOutGroupFORM->flags = formEnumString[48].iFormString;
        apOutGroupFORM->length = 0;
        apOutGroupFORM->iVersionControl = 0;
    }
    else
    {
        switch (parentGroup->iFormID)
        {
        case 0:
            if (parentGroup->flags == formEnumString[48].iFormString)
            {
                apOutGroupFORM->form = formEnumString[2].iFormString;
                apOutGroupFORM->iFormID = 2;
                apOutGroupFORM->flags = GetGroupBlockKey();
                apOutGroupFORM->length = 0;
                apOutGroupFORM->iVersionControl = 0;
            }
            else
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 1687);
            break;
        case 2:
            if (parentGroup->flags == GetGroupBlockKey())
            {
                apOutGroupFORM->form = formEnumString[2].iFormString;
                apOutGroupFORM->iFormID = 3;
                apOutGroupFORM->flags = GetGroupSubBlockKey();
                apOutGroupFORM->length = 0;
                apOutGroupFORM->iVersionControl = 0;
            }
            else
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 1713);
            break;
        }
    }
    BS_ASSERT_LINE(apOutGroupFORM->form, "C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 1721);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C97F0 XB1.2.1 ? PC1.2 0x004C97F0 PC1.1 0x004C0780 PC1.0 0x004C0680 XB1.0 ?.
bool TESObjectCELL::GetInterior()
{
    return (cCellFlags & 1) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C9B10 XB1.2.1 0x82203530 PC1.2 0x004C9B20 PC1.1 0x004C1050 PC1.0 0x004C0F50 XB1.0 ?.
CPP_INLINE void TESObjectCELL::SetPathGrid(TESPathGrid* apGrid)
{
    if (pCellGrid != apGrid)
    {
        if (pCellGrid)
            delete pCellGrid;
        pCellGrid = apGrid;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C9CF0 XB1.2.1 ? PC1.2 0x004C9D00 PC1.1 0x004C1320 PC1.0 0x004C1220 XB1.0 ?.
TESWorldSpace* TESObjectCELL::GetWorldSpace()
{
    TESWorldSpace* result = 0;
    if (!GetInterior())
        result = pWorldSpace;
    return result;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D3460 XB1.2.1 0x82200B78 PC1.2 0x004D34D0 PC1.1 0x004CA4F0 PC1.0 0x004CA650 XB1.0 ?.
bool TESObjectCELL::Save(TESFile* apFile)
{
    if (GetDelete())
        return false;
    bool savecell = false;
    CellRefLockEnter();
    if (apFile->GetMaster() || GetAltered())
        savecell = true;
    else
    {
        for (BSSimpleList<TESObjectREFR*>* pList = &listReferences; pList; )
        {
            if (pList->IsEmpty())
                break;
            TESObjectREFR* pObject = pList->m_item;
            pList = pList->m_pkNext;
            TESFile* pobjectFile = pObject->GetFile(-1);
            if (pobjectFile == apFile || !pobjectFile || pObject->GetAltered())
            {
                savecell = true;
                break;
            }
        }
    }
    TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
    if (!savecell)
        return false;
    Save();
    apFile->AddFormA(this);
    FORM groupform;
    groupform.form = formEnumString[2].iFormString;
    groupform.iFormID = 6;
    groupform.flags = GetFormID();
    groupform.length = 0;
    groupform.iVersionControl = 0;
    apFile->StartGroup(&groupform);
    if (!apFile->GetMaster() || GetFile(0) == apFile)
        SaveReferences(apFile);
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CC5D0 XB1.2.1 0x8220A930 PC1.2 0x004CC5F0 PC1.1 0x004C1540 PC1.0 0x004C1440 XB1.0 ?.
bool TESObjectCELL::FindInFileFast(TESFile* apFile)
{
    if (apFile && apFile->GetMaster())
    {
        if (GetInterior())
        {
            if (GetInteriorOffset())
                apFile->SetOffset(GetInteriorOffset());
        }
        else if (pWorldSpace)
        {
            this->pWorldSpace->FindCellInFile(apFile, coords ? coords->iCellX : 0, coords ? coords->iCellY : 0);
        }
        // 0x30 = CELL record.
        if (apFile->GetTESForm() == CELL_ID && apFile->GetFormData()->iFormID == GetFormID())
            return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D1570 XB1.2.1 0x8220AF70 PC1.2 0x004D15C0 PC1.1 0x004C4DD0 PC1.0 0x004C4E70 XB1.0 ?.
void TESObjectCELL::UnLoadAllTempData()
{
    CellRefLockEnter();
    BSSimpleList<TESObjectREFR*>* plastlist = 0;
    BSSimpleList<TESObjectREFR*>* plist = &listReferences;
    if (plist)
    {
        do
        {
            if (plist->IsEmpty())
                break;
            TESObjectREFR* pref = plist->m_item;
            if (!pref->GetRefPersists() && (!pref->GetFile(-1) || pref->GetFile(-1)->GetMaster()))
            {
                if (plastlist)
                {
                    plastlist->Remove(pref);
                    plist = plastlist->m_pkNext;
                }
                else
                    plist->RemoveHead();
                pSaveLoadGame->UnloadForm(pref);
                pref->SetParentCell(0);
                if (pref != pPlayer)
                    delete pref;
            }
            else
            {
                plastlist = plist;
                plist = plist->m_pkNext;
            }
        } while (plist);
    }
    CellRefLockLeave();
    if (pCellGrid)
    {
        TESFile* pFile = pCellGrid->GetFile(-1);
        if ((!pFile || pFile->GetMaster()) && pCellGrid)
        {
            delete pCellGrid;
            pCellGrid = 0;
        }
    }
    TESObjectLAND* pland = GetLand();
    if (pland)
    {
        TESFile* pFile = pland->GetFile(-1);
        if ((!pFile || pFile->GetMaster()) && !GetInterior() && pCellLand)
        {
            delete pCellLand;
            pCellLand = 0;
        }
    }
    cCellFlags &= ~0x10;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CCBC0 XB1.2.1 0x8220C758 PC1.2 0x004CCBF0 PC1.1 0x004C1780 PC1.0 0x004C1690 XB1.0 ?.
const char* TESObjectCELL::GetFormEditorID()
{
    if (ExtraData.GetEditorID())
        return this->ExtraData.GetEditorID();
    const char* name = TESObjectCELL::sDefaultCellName.uValue.str;
    if (GetInterior())
        name = "";
    return name;
}

// Exterior cells also mark their worldspace.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CCBF0 XB1.2.1 0x8220C8E8 PC1.2 0x004CCC20 PC1.1 0x004C17B0 PC1.0 0x004C16C0 XB1.0 ?.
void TESObjectCELL::SetAltered(bool abAltered)
{
    TESForm::SetAltered(abAltered);
    if (!GetTemporary() && GetAltered() && !GetInterior() && !pDataHandler->GetSaveLoad())
    {
        TESWorldSpace* world = pWorldSpace;
        if (world)
            world->SetAltered(true);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D1EB0 XB1.2.1 0x8220DD70 PC1.2 0x004D1F00 PC1.1 0x004C55D0 PC1.0 0x004C5670 XB1.0 ?.
UInt16 TESObjectCELL::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = 0;
    if (aiFlags & CHANGE_CELL_DETACHTIME)
        isize = 4;
    isize += TESForm::GetSaveSize(aiFlags);
    UInt16 base = isize;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize += 6;
    if (aiFlags & CHANGE_CELL_FLAGS)
        isize += 1;
    if (aiFlags & CHANGE_CELL_SEENDATA)
        isize += ExtraData.GetSeenData()->GetSaveSize(0);
    if (aiFlags & CHANGE_CELL_FULLNAME)
    {
        isize += 1;
        isize += strlen(GetFullName());
    }
    if (aiFlags & CHANGE_CELL_OWNERSHIP)
        isize += 4;
    if (aiFlags & CHANGE_CELL_PATHGRID_MODIFIED)
        isize += pCellGrid->GetSaveSize();
    LOG_SAVE_SIZE(isize - base, OBLIVION_SRC_LINE(0x313A, 0x31A8, 0x317D), "..\\TES Shared\\TESObjectCELL.cpp");
    return isize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D2020 XB1.2.1 0x8220DF28 PC1.2 0x004D2070 PC1.1 0x004C56F0 PC1.0 0x004C5790 XB1.0 ?.
void TESObjectCELL::SaveGame(UInt32 aiFlags)
{
    if (aiFlags & CHANGE_CELL_DETACHTIME)
    {
        SInt32 idetachTime = ExtraData.GetDetachTime();
        SaveGameData(&idetachTime, 4);
    }
    TESForm::SaveGame(aiFlags);
    SAVE_BLOCK_BEGIN_LOG();
    if (aiFlags & CHANGE_CELL_FLAGS)
    {
        UInt8 ctempCellFlags = (cCellFlags & 0x60) | cCellGameFlags;
        SaveGameData(&ctempCellFlags, 1);
    }
    if (aiFlags & CHANGE_CELL_SEENDATA)
        this->ExtraData.GetSeenData()->SaveGame(0);
    if (aiFlags & CHANGE_CELL_FULLNAME)
    {
        const char* pfullname = GetFullName();
        UInt8 clength = strlen(pfullname);
        SaveGameData(&clength, 1);
        if (clength)
            SaveGameData((void*)pfullname, clength);
    }
    if (aiFlags & CHANGE_CELL_OWNERSHIP)
    {
        TESForm* powner = ExtraData.GetOwner();
        UInt32 iownerID = 0;
        if (powner)
            iownerID = powner->GetFormID();
        SaveNumericID(&iownerID, 4);
    }
    if (aiFlags & CHANGE_CELL_PATHGRID_MODIFIED)
        pCellGrid->SaveGame();
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x3174, 0x31E2, 0x31B7), "..\\TES Shared\\TESObjectCELL.cpp");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D2690 XB1.2.1 0x8220E5E0 PC1.2 0x004D26E0 PC1.1 0x004C5900 PC1.0 0x004C59A0 XB1.0 ?.
void TESObjectCELL::Revert(UInt32 aiFlags)
{
    TESForm::Revert(aiFlags);
    if (pSaveLoadGame->GetRevertBefore())
        cCellGameFlags = 0;
    if (aiFlags & CHANGE_CELL_SEENDATA)
    {
        ClearSeenData();
    }
    if (aiFlags & CHANGE_CELL_DETACHTIME)
    {
        pSaveLoadGame->GetLoading();
        ExtraData.SetDetachTime(0);
        RemoveChange(CHANGEFLAG_CELL_EXTERIOR_SHORT | CHANGEFLAG_CELL_EXTERIOR_CHAR | CHANGE_CELL_DETACHTIME);
    }
    if ((aiFlags & CHANGE_CELL_PATHGRID_MODIFIED) && pCellGrid)
        pCellGrid->Revert();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CA690 XB1.2.1 ? PC1.2 0x004CA6C0 PC1.1 0x004C0840 PC1.0 0x004C0740 XB1.0 ?.
bool TESObjectCELL::GetOffLimits()
{
    return (GetFormFlags() & kFormFlags_OffLimits) ? true : false;
}

// Base form of the references whose scale sets the cell's water height.
class TESObject;

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004CD600 XB1.2.1 0x82201140 PC1.2 0x004CD650 PC1.1 0x004C1F50 PC1.0 0x004C1DC0 XB1.0 ?.
bool TESObjectCELL::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != CELL_ID)
        return false;
    UInt32 iformoffset = 0;
    if (apFile->GetMaster())
        iformoffset = apFile->GetOffset();
    LoadForm(apFile);
    do
    {
        CHUNK_ID chunkid = apFile->GetTESChunk();
        switch (chunkid)
        {
        case 'ATAD':
            apFile->GetChunkData(&cCellFlags, 1);
            if ((SInt8)cCellFlags > 0xFF)
            {
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 595);
                UInt32 id = GetFormID();
                cCellFlags |= 1;
                Warning("File '%s' contains corrupt data for cell '%s' (%08X).", apFile->GetFilename(), GetFullName(), id);
            }
            else
            {
                if (!GetInterior())
                    cCellFlags |= 2;
                if (GetInterior() && (cCellFlags & 0x80))
                    SetWaterHeight(0.0f);
                if (!pDataHandler->GetSaveLoadGame())
                    cCellFlags &= ~0x40;
            }
            CreateCellData();
            if (GetInterior() && iformoffset)
                SetInteriorOffset(iformoffset);
            break;
        case 'CLCX':
            {
                EXTERIOR_DATA* pdata = GetExteriorData();
                if (!pdata)
                    BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 629);
                else
                    apFile->GetChunkData(pdata, 8);
            }
            break;
        case 'LLCX':
            {
                INTERIOR_DATA* cellLighting = GetInteriorData();
                if (!cellLighting)
                    BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 642);
                else
                    apFile->GetChunkData(cellLighting, 0x28);
            }
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'ESUX':
        case 'CRMX':
        case 'BLGX':
        case 'COLX':
        case 'DESX':
        case 'DGRX':
        case 'DOLX':
        case 'KRMX':
        case 'ICPX':
        case 'GHCX':
        case 'GRTX':
        case 'KNRX':
        case 'LDEX':
        case 'LETX':
        case 'PSEX':
        case 'MITX':
        case 'MCCX':
        case 'LOSX':
        case 'LSPX':
        case 'MCLX':
        case 'NSPX':
        case 'MLCX':
        case 'MTRX':
        case 'NWOX':
        case 'TMCX':
        case 'TCAX':
        case 'RLCX':
        case 'SRHX':
        case 'TLHX':
        case 'TNCX':
        case 'TWCX':
        case 'WLCX':
            ExtraData.Load(apFile, this);
            break;
        }
    } while (apFile->NextChunk());
    SetInitialized(0);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CD960 XB1.2.1 0x822016C8 PC1.2 0x004CD9B0 PC1.1 0x004C6940 PC1.0 0x004C6990 XB1.0 ?.
void TESObjectCELL::InitItem()
{
    BSSimpleList<TESObjectREFR*>* plastlist = 0;
    BSSimpleList<TESObjectREFR*>* plist = &listReferences;
    while (plist && (!plist->IsEmpty()))
    {
        TESObjectREFR* pref = plist->m_item;
        if (!(((pref->GetFormFlags() >> 3) & 1) ? true : false))
        {
            pref->InitItem();
            pSaveLoadGame->LoadForm(pref);
        }
        if (GetInterior() && pref->GetObjectReference() == (TESForm*)pNorthMarker)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            ExtraData.SetNorthRotation(pref->GetData()->Angle.z * -1.0f);
#else
            ExtraData.SetNorthRotation(pref->GetData()->Angle.z * -1.0);
#endif
        if (!(this->GetFormFlags() & 0x400) && pref->GetParentCell() != this)
            plist = plastlist ? plastlist->m_pkNext : &this->listReferences;
        else
        {
            plastlist = plist;
            plist = plist->m_pkNext;
        }
    }
    if (pSaveLoadGame->GetLoading())
    {
        pSaveLoadGame->LoadCell(this);
        if (!pSaveLoadGame->GetDeferInitForms() && pSaveLoadGame->GetInitArrayExists())
        {
            bool wasSet = pSaveLoadGame->GetLoadingTempRefs();
            pSaveLoadGame->SetLoadingTempRefs(true);
            pSaveLoadGame->InitForms(0, 0, 0);
            pSaveLoadGame->LoadQueuedData(0);
            pSaveLoadGame->SetLoadingTempRefs(wasSet);
        }
    }
    if (((this->GetFormFlags() >> 3) & 1) ? true : false)
        return;
    bool savedFlag = MessageHandler::QDisableWarningMessageBox();
    SInt32 iprevwarnings = MessageHandler::QWarningCount();
    MessageHandler::SetDisableWarningMessageBox(true);
    MessageHandler::SetWarningCount(0);
    this->ExtraData.InitItem(this);
    if (!GetInterior())
    {
        if (ExtraData.GetOwner())
        {
            TESWorldSpace* pWorld = GetWorldSpace();
            UInt32 worldID;
            const char* worldName;
            if (pWorld)
            {
                worldID = pWorld->GetFormID();
                worldName = pWorld->GetFormEditorID();
            }
            else
            {
                worldID = 0;
                worldName = "NONE";
            }
            SInt32 iY = GetDataY();
            SInt32 iX = GetDataX();
            UInt32 uiID = GetFormID();
            const char* pName = GetFormEditorID();
            Warning("Removing ownership data on exterior cell '%s' (%08X) at ( %i, %i ) in worldspace '%s' (%08X).",
                         pName, uiID, iX, iY, worldName, worldID);
            ExtraData.SetOwnership(0);
            ExtraData.SetRank(-1);
            ExtraData.SetGlobal(0);
        }
        if (!GetInterior())
            cFullName.Free();
    }
    SetInitialized(1);
    MessageHandler::SetDisableWarningMessageBox(savedFlag);
    SInt32 iwarnings = MessageHandler::QWarningCount();
    MessageHandler::SetWarningCount(iprevwarnings);
    if (!iwarnings)
        return;
    TESWorldSpace* world = GetWorldSpace();
    if (!GetInterior())
    {
        if (world)
            Warning("Errors were encountered during InitItem for exterior cell:\n\nCell '%s' (%08X) at (%i, %i) in world %s (%08X)\n\nCheck Warnings for details.",
                         GetFormEditorID(), GetFormID(), GetDataX(),
                         GetDataY(), world->GetFormEditorID(), world->GetFormID());
        else
            Warning("Errors were encountered during InitItem for exterior cell:\n\nCell '%s' (%08X) at (%i, %i) in UNKNOWN world\n\nCheck Warnings for details.",
                         GetFormEditorID(), GetFormID(), GetDataX(),
                         GetDataY());
    }
    else
        Warning("Errors were encountered during InitItem for interior cell:\n\nCell '%s' (%08X)\n\nCheck Warnings for details.",
                     GetFormEditorID(), GetFormID());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CA5F0 XB1.2.1 0x82202810 PC1.2 0x004CA620 PC1.1 0x004C2420 PC1.0 0x004C2330 XB1.0 ?.
UInt32 TESObjectCELL::GetGroupBlockKey()
{
    unsigned int iblockkey;
    if (!GetInterior())
    {
        SInt32 y = GetDataY();
        SInt32 x = GetDataX();
        iblockkey = TESWorldSpace::GetKeyForCellCoord(x >> 5, y >> 5);
    }
    else
    iblockkey = (GetFormID() & 0xFFFFFF) % 10;
    return iblockkey;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CA640 XB1.2.1 0x82202890 PC1.2 0x004CA670 PC1.1 0x004C2470 PC1.0 0x004C2380 XB1.0 ?.
UInt32 TESObjectCELL::GetGroupSubBlockKey()
{
    if (!GetInterior())
    {
        SInt32 y = GetDataY();
        SInt32 x = GetDataX();
        return TESWorldSpace::GetKeyForCellCoord(x >> 3, y >> 3);
    }
    return (GetFormID() & 0xFFFFFF) % 100 / 10;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C97A0 XB1.2.1 ? PC1.2 0x004C97A0 PC1.1 0x004C0730 PC1.0 0x004C0630 XB1.0 ?.
UInt32 TESObjectCELL::CalcExtGroupBlockKey(SInt32 aiX, SInt32 aiY)
{
    return TESWorldSpace::GetKeyForCellCoord(aiX >> 5, aiY >> 5);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C97C0 XB1.2.1 ? PC1.2 0x004C97C0 PC1.1 0x004C0750 PC1.0 0x004C0650 XB1.0 ?.
UInt32 TESObjectCELL::CalcExtGroupSubBlockKey(SInt32 aiX, SInt32 aiY)
{
    return TESWorldSpace::GetKeyForCellCoord(aiX >> 3, aiY >> 3);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C9800 XB1.2.1 ? PC1.2 0x004C9800 PC1.1 0x004C0790 PC1.0 0x004C0690 XB1.0 ?.
void TESObjectCELL::SetInterior(bool abVal)
{
    if (abVal)
        cCellFlags |= 1;
    else
        cCellFlags &= ~1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C98A0 XB1.2.1 0x82202A20 PC1.2 0x004C98A0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
EXTERIOR_DATA* TESObjectCELL::GetExteriorData()
{
    if (GetInterior())
        return 0;
    return coords;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C98B0 XB1.2.1 0x82202A40 PC1.2 0x004C98B0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
INTERIOR_DATA* TESObjectCELL::GetInteriorData()
{
    if (!GetInterior())
        return 0;
    return lighting;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C9820 XB1.2.1 ? PC1.2 0x004C9820 PC1.1 0x004C07B0 PC1.0 0x004C06B0 XB1.0 ?.
bool TESObjectCELL::GetFakeExterior()
{
    return ((SInt8)cCellFlags & 0x80) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C9830 XB1.2.1 ? PC1.2 0x004C9830 PC1.1 0x004C07C0 PC1.0 0x004C06C0 XB1.0 ?.
bool TESObjectCELL::GetPublic()
{
    return bPublic;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CA970 XB1.2.1 0x82202F88 PC1.2 0x004CA990 PC1.1 0x004C0CD0 PC1.0 0x004C0BD0 XB1.0 ?.
TESForm* TESObjectCELL::GetOwner()
{
    return ExtraData.GetOwner();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CA9B0 XB1.2.1 ? PC1.2 0x004CA9D0 PC1.1 0x004C0D10 PC1.0 0x004C0C10 XB1.0 ?.
UInt32 TESObjectCELL::GetDetachTime()
{
    return ExtraData.GetDetachTime();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CAF90 XB1.2.1 ? PC1.2 0x004CAFB0 PC1.1 0x004C2860 PC1.0 0x004C2770 XB1.0 ?.
TESClimate* TESObjectCELL::GetClimate()
{
    if (GetInterior())
    {
        if (!GetFakeExterior())
            return 0;
        return ExtraData.GetClimate();
    }
    return pWorldSpace->GetClimate();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CB6C0 XB1.2.1 0x82205998 PC1.2 0x004CB6E0 PC1.1 0x004C3600 PC1.0 0x004C35F0 XB1.0 ?.
void TESObjectCELL::UpdateLights()
{
    CellRefLockEnter();
    for (BSSimpleList<TESObjectREFR*>* plist = &listReferences; plist; )
    {
        TESObjectREFR* pref = plist->m_item;
        plist = plist->m_pkNext;
        if (pref && pref->GetObjectReference()->GetFormType() == LIGH_ID)
        {
            REFR_LIGHT* lightPtr = pref->GetExtra()->GetLight();
            if (lightPtr)
                ((TESObjectLIGH*)pref->GetObjectReference())->Update(lightPtr, 0);
        }
    }
    CellRefLockLeave();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C9D00 XB1.2.1 ? PC1.2 0x004C9D10 PC1.1 0x004C1330 PC1.0 0x004C1230 XB1.0 ?.
void TESObjectCELL::SetWorldSpace(TESWorldSpace* apWorld)
{
    if (!GetInterior())
        pWorldSpace = apWorld;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CC660 XB1.2.1 0x8220B1E0 PC1.2 0x004CC680 PC1.1 0x004C4F20 PC1.0 0x004C4FC0 XB1.0 ?.
void TESObjectCELL::ClearLeveledCreatures()
{
    CellRefLockEnter();
    BSSimpleList<TESObjectREFR*>* plastlist = 0;
    BSSimpleList<TESObjectREFR*>* plist = &listReferences;
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        TESObjectREFR* pref = plist->m_item;
        SInt32 iFormType = pref->GetObjectReference()->GetFormType();
        switch (iFormType)
        {
        case NPC__ID:
        case CREA_ID:
            if (pref->GetLeveledCreature())
            {
                pref->Set3D(0);
                pref->SetLeveledCreature(0);
                if (plastlist)
                {
                    plastlist->Remove(pref);
                    plist = plastlist->m_pkNext;
                }
                else
                {
                    BSSimpleList<TESObjectREFR*>* next = plist->m_pkNext;
                    if (next)
                    {
                        plist->m_pkNext = next->m_pkNext;
                        plist->m_item = next->m_item;
                        delete next;
                    }
                    else
                        plist->m_item = 0;
                }
                pref->SetParentCell(0);
                BSSimpleList<TESObjectREFR*>* pdroplist = pref->GetExtra()->GetDroppedItemList();
                while (pdroplist && !pdroplist->IsEmpty())
                {
                    pdroplist->m_item->GetExtra()->SetItemDropper(0);
                    pdroplist->m_item->MarkAsDeleted();
                    BSSimpleList<TESObjectREFR*>* next = pdroplist->m_pkNext;
                    if (next)
                    {
                        pdroplist->m_pkNext = next->m_pkNext;
                        pdroplist->m_item = next->m_item;
                        delete next;
                    }
                    else
                        pdroplist->m_item = 0;
                }
                delete pref;
                continue;
            }
            break;
        case LVLC_ID:
            if (pref->GetLeveledCreature())
            {
                pref->Set3D(0);
                pref->SetLeveledCreature(0);
            }
            break;
        }
        plastlist = plist;
        plist = plist->m_pkNext;
    }
    CellRefLockLeave();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D2230 XB1.2.1 0x8220E1D8 PC1.2 0x004D2280 PC1.1 0x004C9C20 PC1.0 0x004C9D80 XB1.0 ?.
void TESObjectCELL::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    UInt8 version = pSaveLoadGame->GetCurrentVersion();
    if (version >= 0x5A && (aiFlags & CHANGE_CELL_DETACHTIME))
    {
        SInt32 idetachTime;
        LoadGameData(&idetachTime, 4);
        GetExtra()->SetDetachTime(idetachTime);
    }
    TESForm::LoadGame(aiFlags, aiCurrentFlags);
    LOAD_BLOCK_BEGIN(OBLIVION_SRC_LINE(0x318B, 0x31F9, 0x31CE), "..\\TES Shared\\TESObjectCELL.cpp");
    if (aiFlags & CHANGE_CELL_FLAGS)
    {
        UInt8 ctempCellFlags;
        LoadGameData(&ctempCellFlags, 1);
        cCellFlags = (cCellFlags & ~0x60) | (ctempCellFlags & 0x60);
        cCellGameFlags = ctempCellFlags & 0x9F;
    }
    if (aiFlags & CHANGE_CELL_SEENDATA)
    {
        SeenData* pseen = GetSeenData();
        if (!pseen)
        {
            if (GetInterior())
                pseen = new IntSeenData(0, 0);
            else
                pseen = new SeenData;
            ExtraData.SetSeenData(pseen);
        }
        pseen->LoadGame(0xFFFF);
    }
    if (pSaveLoadGame->GetCurrentVersion() < 0x5A && (aiFlags & CHANGE_CELL_DETACHTIME))
    {
        SInt32 idetachTime;
        LoadGameData(&idetachTime, 4);
        ExtraData.SetDetachTime(idetachTime);
    }
    if (aiFlags & CHANGE_CELL_FULLNAME)
    {
        char pfullname[0x104];
        memset(pfullname, 0, sizeof(pfullname));
        UInt8 clength;
        LoadGameData(&clength, 1);
        if (clength)
            LoadGameData(pfullname, clength);
        SetFullName(pfullname);
    }
    if (aiFlags & CHANGE_CELL_OWNERSHIP)
    {
        UInt32 iownerID;
        LoadNumericID(&iownerID, 4);
        TESForm* pform = (TESForm*)(uintptr_t)iownerID;
        SetCellOwnership(pform);
    }
    if (aiFlags & CHANGE_CELL_PATHGRID_MODIFIED)
    {
        if (pCellGrid)
            pCellGrid->LoadGame();
        else
        {
            pCellGrid = new TESPathGrid;
            pCellGrid->LoadGame();
            delete pCellGrid;
            pCellGrid = 0;
        }
    }
    LOAD_BLOCK_END(OBLIVION_SRC_LINE(0x31D1, 0x323F, 0x3214), "..\\TES Shared\\TESObjectCELL.cpp");
}

extern TESForm* pDefLootBag;

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004CC980 XB1.2.1 0x8220C428 PC1.2 0x004CC9A0 PC1.1 0x004C5160 PC1.0 0x004C5200 XB1.0 ?.
// 1.2 change: reports whether anything was moved into the bag.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
bool
#else
void
#endif
TESObjectCELL::FillLootBag(TESObjectREFR* apBagRef)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    bool bMoved = false;
#endif
    if (apBagRef && apBagRef->GetObjectReference() == pDefLootBag)
    {
        TESObjectCELL::CellRefObjectThreadLock.LockEnter(this);
        for (BSSimpleList<TESObjectREFR*>* pNode = &listReferences; pNode; pNode = pNode->m_pkNext)
        {
            TESObjectREFR* pRef = pNode->m_item;
            if (!pRef)
                continue;
            bool bDeleted = (pRef->GetFormFlags() >> 5) & 1;
            if (bDeleted)
                continue;
            bool bDisabled = (pRef->GetFormFlags() >> 0xB) & 1;
            if (bDisabled)
                continue;
            UInt8 ucType = pRef->GetObjectReference()->GetFormType();
            bool bCanHold = false;
            if (ucType != 0x1A)
                bCanHold = TESContainer::ContainerCanHoldType(ucType);
            else if (((TESObjectLIGH*)pRef->GetObjectReference())->GetCanCarry())
                bCanHold = true;
            if (bCanHold)
            {
                apBagRef->AddReferenceItem(pRef, pRef->GetExtra()->GetCount(), 0, false);
                pRef->MarkAsPickedUp();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                bMoved = true;
#endif
            }
        }
        TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    return bMoved;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CA710 XB1.2.1 0x82202A60 PC1.2 0x004CA740 PC1.1 0x004C0860 PC1.0 0x004C0760 XB1.0 ?.
void TESObjectCELL::CreateCellData()
{
    if (lighting)
    {
        delete lighting;
        lighting = 0;
    }
    if (GetInterior())
        lighting = new INTERIOR_DATA;
    else
        coords = new EXTERIOR_DATA;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CC910 XB1.2.1 0x8220C158 PC1.2 0x004CC930 PC1.1 0x004C50F0 PC1.0 0x004C5190 XB1.0 ?.
TESObjectREFR* TESObjectCELL::GetLootBag()
{
    TESObjectREFR* plootbag = 0;
    CellRefLockEnter();
    for (BSSimpleList<TESObjectREFR*>* plist = &listReferences; plist; plist = plist->m_pkNext)
    {
        TESObjectREFR* pref = plist->m_item;
        if (pref && pref->GetObjectReference() == pDefLootBag)
        {
            plootbag = pref;
            break;
        }
    }
    CellRefLockLeave();
    return plootbag;
}

int RandomInt(int aiMax);

// Picks a door reference in a cell or world space that can randomly teleport to the activator.
// Doors without a teleport are collected and one is chosen at random; a door that already has
// one is returned through appFirstLinked.
// Name src: FNV PDB. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004CB070 XB1.2.1 0x82204FB8 PC1.2 0x004CB090 PC1.1 0x004C2FE0 PC1.0 0x004C2FD0 XB1.0 ?.
TESObjectREFR* TESObjectCELL::PickRandomTeleportDoorInSpace(TESForm* apDoorSpace, TESForm* apTargetSpace, TESObjectREFR** appOutBackUp)
{
    TESObjectREFR* pretdoor = 0;
    if (apDoorSpace && apTargetSpace && appOutBackUp && apDoorSpace != apTargetSpace)
    {
        UInt32 idoorcount = 0;
        BSSimpleList<TESObjectREFR*> doorlist;
        BSSimpleList<TESObjectREFR*>* preflist = 0;
        TESWorldSpace* pdoorworld = 0;
        TESObjectCELL* pdoorcell = dynamic_cast<TESObjectCELL*>(apDoorSpace);
        TESObjectCELL* plockcell = 0;
        if (pdoorcell)
        {
            preflist = pdoorcell->GetRefList();
            plockcell = pdoorcell;
        }
        else
        {
            pdoorworld = dynamic_cast<TESWorldSpace*>(apDoorSpace);
            if (pdoorworld && pdoorworld->GetPersistentCell())
            {
                preflist = pdoorworld->GetPersistentCell()->GetRefList();
                plockcell = pdoorworld->GetPersistentCell();
            }
        }
        TESObjectCELL::CellRefObjectThreadLock.LockEnter(plockcell);
        while (preflist && (!preflist->IsEmpty()))
        {
            TESObjectREFR* pref = preflist->m_item;
            if (pref->GetObjectReference()->GetFormType() == DOOR_ID
                && !((UInt8)(pref->GetFormFlags() >> 5) & 1)
                && !((UInt8)(pref->GetFormFlags() >> 11) & 1)
                && !((UInt8)(pref->GetFormFlags() >> 13) & 1))
            {
                TESObjectDOOR* pdoor = dynamic_cast<TESObjectDOOR*>(pref->GetObjectReference());
                if (pdoor && pdoor->IsRandomDoor() && pdoor->RandomlyTeleportsTo(apTargetSpace))
                {
                    if (!pref->GetTeleport())
                    {
                        doorlist.AddHead(pref);
                        idoorcount++;
                    }
                    else if (!*appOutBackUp)
                    {
                        if ((pdoorcell && pdoorcell->GetOblivion()) || (pdoorworld && pdoorworld->GetOblivion()))
                            *appOutBackUp = pref;
                    }
                }
            }
            preflist = preflist->m_pkNext;
        }
        TESObjectCELL::CellRefObjectThreadLock.LockLeave(plockcell);
        if (idoorcount > 0 && !doorlist.IsEmpty())
        {
            UInt32 iindex = RandomInt(idoorcount);
            UInt32 itry = 0;
            BSSimpleList<TESObjectREFR*>* pNode = &doorlist;
            for (;;)
            {
                if (!pNode->m_pkNext && !pNode->m_item)
                    break;
                if (itry == iindex)
                {
                    pretdoor = pNode->m_item;
                    break;
                }
                pNode = pNode->m_pkNext;
                itry++;
                if (!pNode)
                    break;
            }
            doorlist.RemoveAll();
        }
    }
    return pretdoor;
}

// Builds the cell scene root with four child nodes whose culled flags follow the debug-toggle bits.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CA7A0 XB1.2.1 0x82202D90 PC1.2 0x004CA7C0 PC1.1 0x004C0B00 PC1.0 0x004C0A00 XB1.0 ?.
NiNode* TESObjectCELL::CreateQuadNode()
{
    NiNode* pquad = new NiNode(0);
    NiNode* pnew = new NiNode(0);
    pnew->SetBit(TESObjectCELL::IsNodeCulled(TESObjectCELL::CCN_LAND), NiAVObject::APP_CULLED_MASK);
    pquad->AttachChild(pnew, false);
    pnew = new NiNode(0);
    pnew->SetBit(TESObjectCELL::IsNodeCulled(TESObjectCELL::CCN_WATER), NiAVObject::APP_CULLED_MASK);
    pquad->AttachChild(pnew, false);
    pnew->SetBit(true, NiAVObject::DISABLE_SORTING);
    pnew = new NiNode(0);
    pnew->SetBit(TESObjectCELL::IsNodeCulled(TESObjectCELL::CCN_STATIC), NiAVObject::APP_CULLED_MASK);
    pquad->AttachChild(pnew, false);
    pnew = new NiNode(0);
    pnew->SetBit(TESObjectCELL::IsNodeCulled(TESObjectCELL::CCN_ACTIVE), NiAVObject::APP_CULLED_MASK);
    pquad->AttachChild(pnew, false);
    return pquad;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CE3C0 XB1.2.1 0x822033C8 PC1.2 0x004CE410 PC1.1 0x004C2540 PC1.0 0x004C2450 XB1.0 ?.
TESObjectLAND* TESObjectCELL::GetLand()
{
    if (GetInterior() || (GetFormFlags() & 0x400))
        return 0;
    if (!pCellLand)
    {
        pCellLand = new TESObjectLAND;
        pCellLand->SetCell(this);
    }
    return pCellLand;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CC540 XB1.2.1 ? PC1.2 0x004CC560 PC1.1 0x004C14B0 PC1.0 0x004C13B0 XB1.0 ?.
bool TESObjectCELL::IsPointInCellExterior(const NiPoint3& aPt)
{
    if (GetInterior())
        return false;
    SInt32 iX = FastFloatToInt(aPt.x);
    SInt32 iY = FastFloatToInt(aPt.y);
    if ((iX >> 12) != GetDataX())
    {
        return false;
    }
    else
    {
        bool result = (iY >> 12) == GetDataY();
        return result;
    }
}

// Renderer state toggled while creating the mask texture. Names unknown.

// GLOBAL PC1.2.1 0x00B27534 XB1.2.1 ? PC1.2 0x00B2E1FC PC1.1 0x00AE65A4 PC1.0 0x00AD0F94 XB1.0 ?. Name src: inferred
UInt32 g_uiCellTextureFormatPrefs = 6;

// Folded no-op debug hook taking a level.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004CE460 XB1.2.1 0x82203B48 PC1.2 0x004CE4B0 PC1.1 0x004C28C0 PC1.0 0x004C27D0 XB1.0 ?.
SInt32 TESObjectCELL::CreateCanopyShadowMaskForCell(TESObjectCELL* apCell, NiRenderedTexture*& apOutTex, _D3DLOCKED_RECT*& apOutRect)
{
    apOutTex = 0;
    if (!apCell || apCell->GetInterior() || !Renderer::spRenderer.m_pObject)
        return 0;
    NiRenderedTexture::bStaticRenderedTexture = true;
    g_uiRenderedTextureD3DFormat = 0x32;
    g_ucRenderedTextureDefaultFormat = 0;
    apOutTex = NiRenderedTexture::Create(0x40, 0x40, NiRenderer::GetRenderer(), *(NiTexture::FormatPrefs*)&g_uiCellTextureFormatPrefs);
    NiRenderedTexture::bStaticRenderedTexture = false;
    g_ucRenderedTextureDefaultFormat = 1;
    apCell->ExtraData.SetCanopyShadowMask(1, apOutTex, apOutRect);
    SetDeviceThreadMode(3);
    rhi::Texture* d3dTexture = (rhi::Texture*)((NiDX9TextureData*)apOutTex->GetRendererData())->GetD3DTexture();
    d3dTexture->LockRect(0, apOutRect, 0, 0);
    memset(apOutRect->pBits, 0, apOutTex->GetHeight() * apOutRect->Pitch);
    SetDeviceThreadMode(2);
    return 1;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004CE540 XB1.2.1 0x82203D28 PC1.2 0x004CE590 PC1.1 0x004C29A0 PC1.0 0x004C28B0 XB1.0 ?.
void TESObjectCELL::PlaceCanopyShadowInAdjacentCell(SInt32 aiX, SInt32 aiY, _D3DLOCKED_RECT*& apRect, SInt32 aiIndex, SInt32 aiValue)
{
    NiRenderedTexture* ptex = 0;
    if (!apRect)
    {
        TESWorldSpace* pWorld = 0;
        if (!GetInterior())
            pWorld = pWorldSpace;
        TESObjectCELL* ptmpCell = pDataHandler->GetCellFromCellCoord(aiX, aiY, pWorld, 0);
        if (!ptmpCell)
            return;
        ptmpCell->ExtraData.GetCanopyShadowMask(ptex, apRect);
        if (!ptex)
            CreateCanopyShadowMaskForCell(ptmpCell, ptex, apRect);
        if (!apRect)
            return;
    }
    if (!apRect->pBits)
    {
        SetDeviceThreadMode(3);
        rhi::Texture* pD3DTexture = (rhi::Texture*)((NiDX9TextureData*)ptex->GetRendererData())->GetD3DTexture();
        pD3DTexture->LockRect(0, apRect, 0, 0);
        SetDeviceThreadMode(2);
    }
    UInt8* pBits = (UInt8*)apRect->pBits;
    if (pBits[aiIndex])
        pBits[aiIndex] = 0xFF;
    else
        pBits[aiIndex] = aiValue;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C9A80 XB1.2.1 0x82202B40 PC1.2 0x004C9A80 PC1.1 0x004C0AA0 PC1.0 0x004C09A0 XB1.0 ?.
SInt32 TESObjectCELL::GetDataX()
{
    EXTERIOR_DATA* pdata = GetExteriorData();
    if (pdata)
        return pdata->iCellX;
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C9AA0 XB1.2.1 0x82202B70 PC1.2 0x004C9AA0 PC1.1 0x004C0AC0 PC1.0 0x004C09C0 XB1.0 ?.
SInt32 TESObjectCELL::GetDataY()
{
    EXTERIOR_DATA* pdata = GetExteriorData();
    if (pdata)
        return pdata->iCellY;
    return 0;
}

// Darkens the canopy shadow mask in a disc around a position (a tree canopy), spilling into the masks of the
// eight neighbouring cells where the disc crosses the cell edge. The last argument is never read.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CE610 XB1.2.1 0x82203EE0 PC1.2 0x004CE660 PC1.1 0x004C2A70 PC1.0 0x004C2980 XB1.0 ?.
void TESObjectCELL::PlaceCanopyShadow(NiPoint3 aLocation, UInt32 aiRadius, float afFalloff)
{
    if (cCellFlags & 1)
        return;
    BSTreeManager::GetCanopyShadow();
    NiRenderedTexture* ptex = 0;
    _D3DLOCKED_RECT* pRect = 0;
    _D3DLOCKED_RECT* pRectN = 0;
    _D3DLOCKED_RECT* pRectS = 0;
    _D3DLOCKED_RECT* pRectE = 0;
    _D3DLOCKED_RECT* pRectW = 0;
    _D3DLOCKED_RECT* pRectNE = 0;
    _D3DLOCKED_RECT* pRectNW = 0;
    _D3DLOCKED_RECT* pRectSE = 0;
    _D3DLOCKED_RECT* pRectSW = 0;
    ExtraData.GetCanopyShadowMask(ptex, pRect);
    if (!aiRadius || aiRadius > 0x400)
        aiRadius = 300;
    if (!ptex)
        CreateCanopyShadowMaskForCell(this, ptex, pRect);
    if (!GetLand())
        return;
    COORD_DATA cdata;
    if (!GetLand()->GetCoordData(&cdata, aLocation, false))
        return;
    NiPoint2 treeLoc = cdata.Cellpoint;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    treeLoc.x *= 0.015625f;
    treeLoc.y *= 0.015625f;
#else
    treeLoc.x *= 0.015625;
    treeLoc.y *= 0.015625;
#endif
    aiRadius >>= 6;
    if (!ptex)
        return;
    if (!pRect->pBits)
    {
        SetDeviceThreadMode(3);
        rhi::Texture* pD3DTexture = (rhi::Texture*)((NiDX9TextureData*)ptex->GetRendererData())->GetD3DTexture();
        pD3DTexture->LockRect(0, pRect, 0, 0);
        SetDeviceThreadMode(2);
    }
    UInt8* pBits = (UInt8*)pRect->pBits;
    SInt32 iWidth = ptex->GetHeight();
#if OBLIVION_VERSION < OBLIVION_1_1_425
    SInt32 iSize = pRect->Pitch * iWidth;
#endif
    float fRadius = (float)aiRadius;
    for (SInt32 y = (SInt32)(treeLoc.y - fRadius); y < treeLoc.y + fRadius; y++)
    {
        for (SInt32 x = (SInt32)(treeLoc.x - fRadius); (float)x < treeLoc.x + fRadius; x++)
        {
            float fDistSqr = (treeLoc.x - x) * (treeLoc.x - x) + (treeLoc.y - y) * (treeLoc.y - y);
            float fDist = sqrt(fDistSqr);
            if (fDist > fRadius)
                continue;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            UInt8 ucValue = (UInt8)(SInt32)(255.0f - RandomFloat(55.0f) - fDist / fRadius * 60.0f);
#else
            UInt8 ucValue = (UInt8)(SInt32)(255.0 - RandomFloat(55.0f) - fDist / fRadius * 60.0);
#endif
            if (y < 0x40 && y >= 0 && (UInt32)x <= 0x3F)
            {
                UInt32 uiOffset = y * iWidth + x;
                if (pBits[uiOffset])
                    pBits[uiOffset] = 0xFF;
                else
                    pBits[uiOffset] = ucValue;
            }
            else if (y >= 0x40 && x < 0)
            {
                SInt32 iOffset = (y - 0x40) * iWidth + x + 0x40;
                BS_ASSERT_LINE(iOffset >= 0 && iOffset < iSize, "C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 3491);
                PlaceCanopyShadowInAdjacentCell(GetDataX() - 1, GetDataY() + 1, pRectNW, iOffset, ucValue);
            }
            else if (y >= 0x40 && x >= 0x40)
            {
                SInt32 iOffset = (y - 0x40) * iWidth + x - 0x40;
                BS_ASSERT_LINE(iOffset >= 0 && iOffset < iSize, "C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 3496);
                PlaceCanopyShadowInAdjacentCell(GetDataX() + 1, GetDataY() + 1, pRectNE, iOffset, ucValue);
            }
            else if (y < 0 && x < 0)
            {
                SInt32 iOffset = (y + 0x40) * iWidth + x + 0x40;
                BS_ASSERT_LINE(iOffset >= 0 && iOffset < iSize, "C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 3501);
                PlaceCanopyShadowInAdjacentCell(GetDataX() - 1, GetDataY() - 1, pRectSW, iOffset, ucValue);
            }
            else if (y < 0 && x >= 0x40)
            {
                SInt32 iOffset = (y + 0x40) * iWidth + x - 0x40;
                BS_ASSERT_LINE(iOffset >= 0 && iOffset < iSize, "C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 3507);
                PlaceCanopyShadowInAdjacentCell(GetDataX() + 1, GetDataY() - 1, pRectSE, iOffset, ucValue);
            }
            else if (y >= 0x40)
            {
                SInt32 iOffset = (y - 0x40) * iWidth + x;
                BS_ASSERT_LINE(iOffset >= 0 && iOffset < iSize, "C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 3513);
                PlaceCanopyShadowInAdjacentCell(GetDataX(), GetDataY() + 1, pRectN, iOffset, ucValue);
            }
            else if (y < 0)
            {
                SInt32 iOffset = (y + 0x40) * iWidth + x;
                BS_ASSERT_LINE(iOffset >= 0 && iOffset < iSize, "C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 3518);
                PlaceCanopyShadowInAdjacentCell(GetDataX(), GetDataY() - 1, pRectS, iOffset, ucValue);
            }
            else if (x >= 0x40)
            {
                SInt32 iOffset = y * iWidth + x - 0x40;
                BS_ASSERT_LINE(iOffset >= 0 && iOffset < iSize, "C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 3523);
                PlaceCanopyShadowInAdjacentCell(GetDataX() + 1, GetDataY(), pRectE, iOffset, ucValue);
            }
            else if (x < 0)
            {
                SInt32 iOffset = y * iWidth + x + 0x40;
                BS_ASSERT_LINE(iOffset >= 0 && iOffset < iSize, "C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 3529);
                PlaceCanopyShadowInAdjacentCell(GetDataX() - 1, GetDataY(), pRectW, iOffset, ucValue);
            }
        }
    }
}

// Whether the actor owns the cell, directly or by faction rank.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CAAC0 XB1.2.1 0x82203080 PC1.2 0x004CAAE0 PC1.1 0x004C0E00 PC1.0 0x004C0D00 XB1.0 ?.
bool TESObjectCELL::IsActorCellOwner(Actor* apActor)
{
    bool bflag = false;
    ExtraDataList* list = &ExtraData;
    TESForm* powner = list->GetOwner();
    if (powner)
    {
        if (!apActor->IsNPC())
            return bflag;
        TESNPC* pactnpc = dynamic_cast<TESNPC*>(powner);
        TESFaction* pfaction = dynamic_cast<TESFaction*>(powner);
        if (pactnpc)
        {
            if (pactnpc == apActor->GetObjectReference())
                bflag = true;
        }
        else if (pfaction)
        {
            SInt32 irank = list->GetRank();
            SInt32 iactrank;
            if (irank == -1)
                iactrank = 0;
            else
                iactrank = irank;
            TESNPC* pnpc = dynamic_cast<TESNPC*>(apActor->GetObjectReference());
            if (pnpc->GetFactionRank(pfaction, apActor == (Actor*)pPlayer) >= iactrank)
                bflag = true;
        }
    }
    return bflag;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C9AE0 XB1.2.1 0x822034C0 PC1.2 0x004C9AE0 PC1.1 0x004C1020 PC1.0 0x004C0F20 XB1.0 ?.
void TESObjectCELL::SetLand(TESObjectLAND* apLand)
{
    if (!GetInterior())
    {
        if (pCellLand != apLand)
        {
            if (pCellLand)
                delete pCellLand;
            pCellLand = apLand;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C9B40 XB1.2.1 0x82203590 PC1.2 0x004C9B50 PC1.1 0x004C1080 PC1.0 0x004C0F80 XB1.0 ?.
TESRegionList* TESObjectCELL::GetRegionList(bool abCreateIfNotFound)
{
    if (GetInterior())
        return 0;
    TESRegionList* plist = ExtraData.GetRegionList();
    if (!plist && abCreateIfNotFound)
    {
        plist = new TESRegionList(false);
        this->ExtraData.SetRegionList(plist);
    }
    return plist;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CACE0 XB1.2.1 0x82203640 PC1.2 0x004CAD00 PC1.1 0x004C1120 PC1.0 0x004C1020 XB1.0 ?.
float TESObjectCELL::GetWaterHeight()
{
    if (!HasWater())
        return -FLT_MAX;
    return ExtraData.GetWaterHeight();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CAFC0 XB1.2.1 0x82203AA8 PC1.2 0x004CAFE0 PC1.1 0x004C2890 PC1.0 0x004C27A0 XB1.0 ?.
TESWaterForm* TESObjectCELL::GetWaterType()
{
    TESWaterForm* pretwater = ExtraData.GetWaterType();
    if (pretwater)
        return (TESWaterForm*)pretwater;
    if (!GetInterior() && pWorldSpace)
    {
        pretwater = this->pWorldSpace->GetWaterType();
        if (pretwater)
            return (TESWaterForm*)pretwater;
    }
    return pDefaultWater;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D3A00 XB1.2.1 0x82205F40 PC1.2 0x004D3A70 PC1.1 0x004CAEF0 PC1.0 0x004CB040 XB1.0 ?.
void TESObjectCELL::AssignPersistentRefsToCellsInWorld(TESWorldSpace* apWorld)
{
    if (!apWorld || !(GetFormFlags() & kFormFlags_QuestItem))
        return;
    CellRefLockEnter();
    for (BSSimpleList<TESObjectREFR*>* plist = &listReferences; plist; plist = plist->m_pkNext)
    {
        TESObjectREFR* pref = plist->m_item;
        if (!pref)
            continue;
        SInt32 icellx = FastFloatToInt(pref->GetLocationOnReference().x) >> 12;
        SInt32 icelly = FastFloatToInt(pref->GetLocationOnReference().y) >> 12;
        TESObjectCELL* pparentcell = apWorld->GetCellFromCellCoord(icellx, icelly);
        if (pparentcell)
            pparentcell->AddReference(pref);
        else
        {
            UInt32 refRefID = pref->GetFormID();
            UInt32 cellRefID = this->GetFormID();
            Warning("Could not find cell (%i, %i) in world '%s' (%08X) to add reference '%s' (%08X) to.",
                icellx, icelly, GetFormEditorID(), cellRefID, pref->GetFormEditorID(), refRefID);
        }
    }
    CellRefLockLeave();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CECD0 XB1.2.1 0x822060E8 PC1.2 0x004CED20 PC1.1 0x004C3950 PC1.0 0x004C3940 XB1.0 ?.
void TESObjectCELL::RemoveReference(TESObjectREFR* apRef)
{
    if (!apRef)
        return;
    CellRefLockEnter();
    listReferences.Remove(apRef);
    CellRefLockLeave();
    if (GetFormFlags() & 0x400)
    {
        apRef->GetExtra()->SetPersistentCell(0);
        TESWorldSpace* pworld = GetWorldSpace();
        if (pworld)
            pworld->RemoveFromPersistentRefData(apRef);
    }
    else
    {
        apRef->SetParentCell(0);
        if (!apRef->GetTemporary() && !apRef->GetRefPersists() && !pDataHandler->GetClearingData())
            SetAltered(true);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C9FB0 XB1.2.1 ? PC1.2 0x004C9FC0 PC1.1 0x004C16E0 PC1.0 0x004C15F0 XB1.0 ?.
bool TESObjectCELL::GetLowestProcessMiddleLow()
{
    return ExtraData.GetExtraData(EXTRA_CELL_MID_LOW_PROCESS) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C9D30 XB1.2.1 ? PC1.2 0x004C9D40 PC1.1 0x004C1350 PC1.0 0x004C1250 XB1.0 ?.
void TESObjectCELL::SetInteriorOffset(UInt32 auiOffset)
{
    if (GetInterior() && lighting)
        lighting->iInteriorOffset = auiOffset;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D1E10 XB1.2.1 ? PC1.2 0x004D1E60 PC1.1 0x004C5530 PC1.0 0x004C55D0 XB1.0 ?.
bool TESObjectCELL::GetLandHeight(const NiPoint3& arPos, float& arHeight)
{
    bool result = false;
    TESObjectLAND* pland = GetLand();
    if (pland)
        result = pland->GetLandHeight(arPos, arHeight);
    else
        arHeight = 0.0f;
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CA010 XB1.2.1 ? PC1.2 0x004CA020 PC1.1 0x004C1810 PC1.0 0x004C1720 XB1.0 ?.
bool TESObjectCELL::IsFormTypeCellChild(UInt8 aeType)
{
    switch (aeType)
    {
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x36:
        return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESObjectCELL::ClearOptimizationDataForCell(TESObjectCELL* apCell)
{
    if (apCell == pLastCheckedPointCell)
        pLastCheckedPointCell = 0;
    if (tes && tes->GetLastTestCell() == apCell)
        tes->pLastTestCell = 0;
    if (TESWaterSystem::GetLastWaterCell() == apCell)
        TESWaterSystem::SetLastWaterCell(0);
}

// FUNCTION PC1.2.1 0x004D32C0 XB1.2.1 0x82200720 PC1.2 0x004D3330 PC1.1 0x004CA2D0 PC1.0 0x004CA430 XB1.0 ?.
TESObjectCELL::~TESObjectCELL()
{
    if (!GetTemporary())
    {
        ClearRefList();
        if (pCellLand)
        {
            delete pCellLand;
            pCellLand = 0;
        }
        if (pCellGrid)
        {
            delete pCellGrid;
            pCellGrid = 0;
        }
        TESRegionList* pRegionList = ExtraData.GetRegionList();
        if (pRegionList)
        {
            pRegionList->Clear();
            delete pRegionList;
        }
    }
    if (!pDataHandler->GetClearingData() && GetWorldSpace())
        GetWorldSpace()->ReleaseCell(this);
    ClearOptimizationDataForCell(this);
    this->ExtraData.RemoveNonPersistentCellData();
    void* light = lighting;
    delete light;
    lighting = 0;
    DecalCaster* obj = TESObjectCELL::pDecalCaster;
    if (TESObjectCELL::pDecalCaster)
    {
        TESObjectCELL::pDecalCaster->~DecalCaster();
        ourMemalignFree(obj);
    }
    TESObjectCELL::pDecalCaster = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CA9C0 XB1.2.1 ? PC1.2 0x004CA9E0 PC1.1 0x004C0D20 PC1.0 0x004C0C20 XB1.0 ?.
void TESObjectCELL::SetDetachTime(UInt32 aiTime)
{
    if (!pSaveLoadGame->GetLoading() || !aiTime)
        ExtraData.SetDetachTime(aiTime);
    if (aiTime)
        AddChange(CHANGE_CELL_DETACHTIME);
    else
        RemoveChange(CHANGEFLAG_CELL_EXTERIOR_SHORT | CHANGEFLAG_CELL_EXTERIOR_CHAR | CHANGE_CELL_DETACHTIME);
}

// GLOBAL PC1.2.1 0x00B09554 XB1.2.1 ? PC1.2 0x00B09554 PC1.1 0x00ACA79C PC1.0 0x00AB519C XB1.0 ?. Name src: inferred
CELL_MUSIC_TYPE etypeLast = CMT_COUNT;

// GLOBAL PC1.2.1 0x00B35E00 XB1.2.1 ? PC1.2 0x00B35E00 PC1.1 0x00AF3650 PC1.0 0x00ADB3D0 XB1.0 ?. Name src: inferred
TESObjectCELL* pcellLast;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C9860 XB1.2.1 ? PC1.2 0x004C9860 PC1.1 0x004C0800 PC1.0 0x004C0700 XB1.0 ?.
void TESObjectCELL::SetTempPublic(bool abVal)
{
    if (abVal)
        cCellFlags |= 0x40;
    else
        cCellFlags &= ~0x40;
    AddChange(CHANGE_CELL_FLAGS);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CA6F0 XB1.2.1 ? PC1.2 0x004CA720 PC1.1 0x004C2520 PC1.0 0x004C2430 XB1.0 ?.
bool TESObjectCELL::GetOblivion()
{
    if (GetInterior())
        return bHideLand;
    if (pWorldSpace)
        return this->pWorldSpace->GetOblivion();
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C9980 XB1.2.1 ? PC1.2 0x004C9980 PC1.1 0x004C09A0 PC1.0 0x004C08A0 XB1.0 ?.
UInt32 TESObjectCELL::GetDataDirectionalXY()
{
    INTERIOR_DATA* pdata = GetInteriorData();
    if (pdata)
        return pdata->iDirectionalXY;
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C99A0 XB1.2.1 ? PC1.2 0x004C99A0 PC1.1 0x004C09C0 PC1.0 0x004C08C0 XB1.0 ?.
UInt32 TESObjectCELL::GetDataDirectionalZ()
{
    INTERIOR_DATA* pdata = GetInteriorData();
    if (pdata)
        return pdata->iDirectionalZ;
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C9A60 XB1.2.1 ? PC1.2 0x004C9A60 PC1.1 0x004C0A80 PC1.0 0x004C0980 XB1.0 ?.
float TESObjectCELL::GetDataClipDist()
{
    INTERIOR_DATA* pdata = GetInteriorData();
    if (pdata)
        return pdata->fClipDist;
    return 0.0f;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C9AC0 XB1.2.1 ? PC1.2 0x004C9AC0 PC1.1 0x004C0AE0 PC1.0 0x004C09E0 XB1.0 ?.
void TESObjectCELL::SetDataCoord(SInt32 aiX, SInt32 aiY)
{
    EXTERIOR_DATA* pdata = GetExteriorData();
    if (pdata)
    {
        pdata->iCellX = aiX;
        pdata->iCellY = aiY;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CE320 XB1.2.1 ? PC1.2 0x004CE370 PC1.1 0x004C7220 PC1.0 0x004C7310 XB1.0 ?.
void TESObjectCELL::Clear3D()
{
    SetState((CELL_STATE)1);
    NiNode* p3D = spCell3D;
    if (p3D)
    {
        NiNode* pparent = p3D->GetParent();
        if (pparent)
            pparent->DetachChild(p3D);
        p3D->RemoveAllChildren();
        this->spCell3D = 0;
        ExtraData.SetBHKWorld(0);
    }
    SetState((CELL_STATE)0);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CA990 XB1.2.1 ? PC1.2 0x004CA9B0 PC1.1 0x004C0CF0 PC1.0 0x004C0BF0 XB1.0 ?.
SInt32 TESObjectCELL::GetOwnershipRank()
{
    SInt32 irank = ExtraData.GetRank();
    return irank != -1 ? irank : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CAD00 XB1.2.1 0x822036B8 PC1.2 0x004CAD20 PC1.1 0x004C25D0 PC1.0 0x004C24E0 XB1.0 ?.
CELL_MUSIC_TYPE TESObjectCELL::GetMusicType(NiPoint3* apLoc)
{
    CellRefLockEnter();
    static NiPoint3 lastloc = NiPoint3::ZERO;
// GLOBAL PC1.2.1 0x00B35E04 XB1.2.1 ? PC1.2 0x00B35E04 PC1.1 0x00AF3654 PC1.0 0x00ADB3D4 XB1.0 ? `TESObjectCELL::GetMusicType'::`2'::lastloc. Name src: OR PDB
// GLOBAL PC1.2.1 0x00B35E10 XB1.2.1 ? PC1.2 0x00B35E10 PC1.1 0x00AF3660 PC1.0 0x00ADB3E0 XB1.0 ? `TESObjectCELL::GetMusicType'::`2'::$S1. Name src: inferred
    UInt32 result = ExtraData.GetMusicType();
    TESRegionList* list = 0;
    if (!result && !GetInterior())
        list = GetRegionList(false);
    if (!list)
    {
        if (!result && !GetInterior() && GetWorldSpace())
            result = GetWorldSpace()->GetMusicType();
        CellRefLockLeave();
        return (CELL_MUSIC_TYPE)result;
    }
    bool bRegion = false;
    if (apLoc)
    {
        bool interior = GetInterior();
        SInt32 lxMin = (!interior && coords ? coords->iCellX : 0) << 12;
        SInt32 lxMax = lxMin + 0x1000;
        SInt32 lyMin = (!interior && coords ? coords->iCellY : 0) << 12;
        SInt32 lyMax = lyMin + 0x1000;
        if (apLoc->x >= (float)lxMin && apLoc->x <= (float)lxMax
            && apLoc->y >= (float)lyMin && apLoc->y <= (float)lyMax)
        {
            if (*apLoc == lastloc && etypeLast != CMT_COUNT)
            {
                CellRefLockLeave();
                return etypeLast;
            }
            TESRegionDataManager* manager = pDataHandler->GetRegionDataManager();
            TESWorldSpace* pWorld = 0;
            if (!interior)
                pWorld = pWorldSpace;
            TESRegionDataSound* pdataSound = manager->IsRegionDataSound(
                list->GetDerivedData(REGION_DATA_SOUND_ID, *apLoc, pWorld));
            if (pdataSound)
            {
                result = pdataSound->GetMusicType();
                etypeLast = (CELL_MUSIC_TYPE)result;
            }
            else
            {
                result = 0;
                etypeLast = CMT_DEFAULT;
            }
            lastloc = *apLoc;
            pcellLast = 0;
            bRegion = true;
        }
    }
    if (!bRegion)
    {
        if (pcellLast && pcellLast == this)
        {
            result = etypeLast;
        }
        else
        {
            TESRegionDataManager* manager = pDataHandler->GetRegionDataManager();
            TESRegionDataSound* pdataSound = manager->IsRegionDataSound(
                list->GetDerivedData(REGION_DATA_SOUND_ID, 0, GetWorldSpace()));
            result = pdataSound ? pdataSound->GetMusicType() : 0;
            etypeLast = (CELL_MUSIC_TYPE)result;
            pcellLast = this;
        }
    }
    if (!result && !GetInterior() && GetWorldSpace())
    {
        result = GetWorldSpace()->GetMusicType();
        etypeLast = (CELL_MUSIC_TYPE)result;
    }
    CellRefLockLeave();
    return (CELL_MUSIC_TYPE)result;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline NiAVObject* GetFirstChild(NiNode* node)
{
    return node->GetArrayCount() > 0 ? node->GetAt(0) : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiNode* TESObjectCELL::ActorNode()
{
    NiNode* cell3D = spCell3D;
    return cell3D ? (NiNode*)GetFirstChild(cell3D) : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CEAD0 XB1.2.1 0x82204C50 PC1.2 0x004CEB20 PC1.1 0x004C73C0 PC1.0 0x004C74B0 XB1.0 ?.
void TESObjectCELL::AttachReference3DToQuad(TESObjectREFR* apRef)
{
    if (!apRef || !apRef->m_spData3D)
        return;
    NiNode* pAttach;
    if (apRef->IsActor())
    {
        pAttach = ActorNode();
        if (((Actor*)apRef)->GetHorse() && apRef->GetSitSleepState())
            return;
        NiAVObject* p3d = (NiAVObject*)apRef->m_spData3D;
        NiNode* node = (NiNode*)p3d;
        if (node)
        {
            if (node->GetLocalTransform().m_Translate == NiPoint3::ZERO)
                node->SetTranslate(node->GetWorldTransform().m_Translate);
        }
    }
    else
    {
        TESObject* baseForm = (TESObject*)apRef->GetData()->pObjectReference;
        if (baseForm && baseForm->IsMarker())
        {
            pAttach = (NiNode*)ChildNode(TESObjectCELL::CNC_MARKER);
        }
        else
        {
            UInt32 arg = 0;
            if (!GetInterior())
                arg = TESObjectCELL::GetQuadForRef(apRef);
            NiExtraData* pextraData = apRef->Get3D()->GetExtraData(BSXFlags::pTag);
            BSXFlags* bsx = (BSXFlags*)pextraData;
            if ((bsx && bsx->QAnimated()) || (apRef->GetObjectReference() && apRef->GetObjectReference()->GetFormType() == TREE_ID))
                pAttach = (NiNode*)QuadNodeChild(arg, TESObjectCELL::QNC_ACTIVE);
            else
                pAttach = (NiNode*)QuadNodeChild(arg, TESObjectCELL::QNC_STATIC);
        }
    }
    if (!pAttach)
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 3882);
        return;
    }
    if (apRef == pPlayer)
    {
        pAttach->AttachChild(pPlayer->Get3D(false), true);
        pPlayer->Get3D(false)->UpdateProperties();
        pPlayer->Get3D(false)->UpdateEffects();
        pAttach->AttachChild(pPlayer->Get3D(true), true);
        pPlayer->Get3D(true)->UpdateProperties();
        pPlayer->Get3D(true)->UpdateEffects();
    }
    else
    {
        pAttach->AttachChild(apRef->m_spData3D, true);
        apRef->m_spData3D->UpdateProperties();
        apRef->m_spData3D->UpdateEffects();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CB520 XB1.2.1 0x82235298 PC1.2 0x004CB540 PC1.1 0x004C3470 PC1.0 0x004C3460 XB1.0 ?.
void TESObjectCELL::AddMapMarkersToList(BSSimpleList<TESObjectREFR*>* apMarkList)
{
    if (!apMarkList)
        return;
    CellRefLockEnter();
    for (BSSimpleList<TESObjectREFR*>* plist = &listReferences; plist; plist = plist->m_pkNext)
    {
        TESObjectREFR* pref = plist->m_item;
        if (pref && pref->GetObjectReference() == pMapMarker && pref->GetMapMarkerData())
            apMarkList->AddHead(pref);
    }
    CellRefLockLeave();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C9F90 XB1.2.1 ? PC1.2 0x004C9FA0 PC1.1 0x004C16C0 PC1.0 0x004C15D0 XB1.0 ?.
void TESObjectCELL::SetHasTempData(bool abVal)
{
    if (abVal)
        cCellFlags |= 0x10;
    else
        cCellFlags &= ~0x10;
}

// Shows or hides the display geometry of the references under the first child node.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D1E40 XB1.2.1 0x8220DCA0 PC1.2 0x004D1E90 PC1.1 0x004C9BB0 PC1.0 0x004C9D10 XB1.0 ?.
void TESObjectCELL::SetCollisionGeometryDisplay(bool abTF)
{
    NiNode* p3d = ActorNode();
    UInt32 i = p3d->GetArrayCount();
    while (i)
    {
        --i;
        MobileObject* pRef = (MobileObject*)TESObjectREFR::FindReferenceFor3D(p3d->GetAt(i));
        if (pRef)
            pRef->SetDisplayGeometry(abTF);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CCE00 XB1.2.1 ? PC1.2 0x004CCE30 PC1.1 0x004C1870 PC1.0 0x004C1780 XB1.0 ?.
float TESObjectCELL::GetNorthRotation()
{
    float rotation = 0.0f;
    if (GetInterior())
        rotation = ExtraData.GetNorthRotation();
    return rotation;
}

// FUNCTION PC1.2.1 0x004CA160 XB1.2.1 ? PC1.2 0x004CA170 PC1.1 0x004C1C20 PC1.0 0x004C1AE0 XB1.0 ?.
template class NiTListBase<DFALL<TESObjectCELL *>,TESObjectCELL *>;

// FUNCTION PC1.2.1 0x004CA1D0 XB1.2.1 0x82210600 PC1.2 0x004CA1E0 PC1.1 0x004C1D30 PC1.0 0x004C1B50 XB1.0 ?.
template class NiTListBase<DFALL<TESObjectCELL * >, TESObjectCELL * >;

// FUNCTION PC1.2.1 0x004CD1A0 XB1.2.1 ? PC1.2 0x004CD1D0 PC1.1 0x004C1C30 PC1.0 0x004C3FF0 XB1.0 ?.
template class NiTPointerListBase<DFALL<TESObjectCELL *>,TESObjectCELL *>;

// FUNCTION PC1.2.1 0x004CFAB0 XB1.2.1 0x82207EF8 PC1.2 0x004CFB00 PC1.1 0x004C7E40 PC1.0 0x004C7F10 XB1.0 ?.

// FUNCTION PC1.2.1 0x004CD200 XB1.2.1 0x82210430 PC1.2 0x004CD250 PC1.1 0x004C6600 PC1.0 0x004C6670 XB1.0 ?.
template class NiTPointerListBase<DFALL<TESObjectREFR *>,TESObjectREFR *>;

// FUNCTION PC1.2.1 0x004CFAA0 XB1.2.1 ? PC1.2 0x004CFAF0 PC1.1 F0x004C6600 PC1.0 F0x004C6670 XB1.0 ?.
template class NiTList<TESObjectREFR *>;

// FUNCTION PC1.2.1 0x004CFAD0 XB1.2.1 0x82207F68 PC1.2 0x004CFB20 PC1.1 0x004C7E60 PC1.0 0x004C7F30 XB1.0 ?.
// FUNCTION PC1.2.1 0x004C8D30 XB1.2.1 ? PC1.2 0x004C8D30 PC1.1 F0x00416300 PC1.0 F0x00416530 XB1.0 ?.
template class NiTMapBase<DFALL<unsigned int>,NiSourceTexture *,unsigned int>;

// FUNCTION PC1.2.1 0x004C8D50 XB1.2.1 0x822004C8 PC1.2 0x004C8D50 PC1.1 F0x00416390 PC1.0 F0x004165C0 XB1.0 ?.
template class NiTMapBase<DFALL<unsigned int >, NiSourceTexture *, unsigned int >;

// FUNCTION PC1.2.1 0x004C93B0 XB1.2.1 0x82200530 PC1.2 0x004C93B0 PC1.1 0x004C66F0 PC1.0 0x004B4CC0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004C9340 XB1.2.1 0x82200590 PC1.2 0x004C9340 PC1.1 0x008618F0 PC1.0 ? XB1.0 ?.
template class NiTMap<NiSourceTexture *, unsigned int >;

// Members specialized in ObjectThreadLock.cpp; declared so the instantiations below don't define the primary ones.
template <> void NiTMapBase<DFALL<ObjectThreadLock::LOCK_DATA>, void*, ObjectThreadLock::LOCK_DATA>::SetAt(void* key, ObjectThreadLock::LOCK_DATA value);
template <> NiTMapItem<void*, ObjectThreadLock::LOCK_DATA>* NiTMap<void*, ObjectThreadLock::LOCK_DATA>::NewItem();
template <> void NiTMap<void*, ObjectThreadLock::LOCK_DATA>::DeleteItem(NiTMapItem<void*, ObjectThreadLock::LOCK_DATA>* item);

// FUNCTION PC1.2.1 0x00496E50 XB1.2.1 ? PC1.2 0x00496D60 PC1.1 0x0048F7D0 PC1.0 0x0048FB50 XB1.0 ?.
template class NiTMapBase<DFALL<ObjectThreadLock::LOCK_DATA>,void *,ObjectThreadLock::LOCK_DATA>;

// FUNCTION PC1.2.1 0x00496E70 XB1.2.1 0x821C5518 PC1.2 0x00496D80 PC1.1 0x0048F880 PC1.0 0x0048FBE0 XB1.0 ?.
template class NiTMapBase<DFALL<ObjectThreadLock::LOCK_DATA >, void *, ObjectThreadLock::LOCK_DATA >;

// FUNCTION PC1.2.1 0x004970B0 XB1.2.1 0x821C5580 PC1.2 0x00496FA0 PC1.1 0x0048F920 PC1.0 0x0048FC80 XB1.0 ?.
// FUNCTION PC1.2.1 0x00497040 XB1.2.1 0x821C5640 PC1.2 0x00496F30 PC1.1 0x0048F7F0 PC1.0 0x0048FB70 XB1.0 ?.
template class NiTMap<void *, ObjectThreadLock::LOCK_DATA >;

// FUNCTION PC1.2.1 0x004CD140 XB1.2.1 ? PC1.2 0x004CD170 PC1.1 0x004C1BD0 PC1.0 0x004C3FA0 XB1.0 ?.
template class NiTPointerListBase<NiTPointerAllocator<unsigned int>,NiAVObject *>;

// FUNCTION PC1.2.1 0x004CF170 XB1.2.1 ? PC1.2 0x004CF1C0 PC1.1 F0x004C1BD0 PC1.0 F0x004C3FA0 XB1.0 ?.
template class NiTPointerList<NiAVObject *>;

// FUNCTION PC1.2.1 0x004CF180 XB1.2.1 0x82207000 PC1.2 0x004CF1D0 PC1.1 0x004C75A0 PC1.0 0x004C76A0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C9840 XB1.2.1 ? PC1.2 0x004C9840 PC1.1 0x004C07D0 PC1.0 0x004C06D0 XB1.0 ?.
void TESObjectCELL::SetPublic(bool abVal)
{
    if (abVal)
        cCellFlags |= 0x20;
    else
        cCellFlags &= ~0x20;
    AddChange(CHANGE_CELL_FLAGS);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CAA10 XB1.2.1 ? PC1.2 0x004CAA30 PC1.1 0x004C0D70 PC1.0 0x004C0C70 XB1.0 ?.
void TESObjectCELL::SetCellOwnership(TESForm* pform)
{
    ExtraData.SetOwnership(pform);
    AddChange(CHANGE_CELL_OWNERSHIP);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CB9E0 XB1.2.1 0x82206028 PC1.2 0x004CBA00 PC1.1 0x004C38E0 PC1.0 0x004C38D0 XB1.0 ?.
void TESObjectCELL::AddFurnitureToList(BSSimpleList<TESObjectREFR*>* apFurnList)
{
    if (!apFurnList)
        return;
    CellRefLockEnter();
    for (BSSimpleList<TESObjectREFR*>* plist = &listReferences; plist; plist = plist->m_pkNext)
    {
        TESObjectREFR* pobj = plist->m_item;
        if (pobj && pobj->IsFurniture() && !pobj->GetDelete() && !pobj->GetDisabled())
            apFurnList->AddHead(pobj);
    }
    CellRefLockLeave();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CC850 XB1.2.1 0x8220BE78 PC1.2 0x004CC870 PC1.1 0x004C15D0 PC1.0 0x004C14D0 XB1.0 ?.
bool TESObjectCELL::FindReferenceInFile(TESFile* apFile, UInt32 aiRefID)
{
    if (!apFile)
        return false;
    FORM* pFORM = apFile->GetFormData();
    if (pFORM->form != formEnumString[48].iFormString)
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 7984);
        return false;
    }
    if (!apFile->NextForm(true))
        return false;
    pFORM = apFile->GetFormData();
    if (pFORM->form != formEnumString[2].iFormString)
        return false;
    UInt32 imaxsize = pFORM->length - 0x14;
    if (!apFile->NextForm(true))
        return false;
    pFORM = apFile->GetFormData();
    aiRefID &= 0xFFFFFF;
    bool bfound = false;
    UInt32 icheckedsize = 0;
    while (!bfound && icheckedsize < imaxsize)
    {
        if (pFORM->form != formEnumString[2].iFormString)
        {
            if ((apFile->GetFormData()->iFormID & 0xFFFFFF) == aiRefID)
                bfound = true;
            else
            {
                icheckedsize += pFORM->length;
                icheckedsize += 0x14;
            }
        }
        else
            icheckedsize += 0x14;
        if (!bfound)
        {
            if (!apFile->NextForm(true))
                return false;
            pFORM = apFile->GetFormData();
        }
    }
    return bfound;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D6450 XB1.2.1 0x8220CAC0 PC1.2 0x004D64C0 PC1.1 0x004CCA60 PC1.0 0x004CCBF0 XB1.0 ?.
void TESObjectCELL::Detach()
{
    SInt32 cState = (SInt8)cCellState;
    if (cState != 6 && cState != 5)
        return;
    SetState(CS_DETACHING);
    pModelLoader->CancelReferencesForCell(this);
    tes->SetUpdateGridString();
    AttachLights(false);
    if (GetInterior())
        tes->AddToInteriorBuffer(this);
    else
        tes->MoveToEndOfExteriorBuffer(this);
    DetachHavok();
    NiNode* proot = Load3D();
    if (TESPathGrid::GetDrawGridsFlag() && pCellGrid)
        pCellGrid->HideGrid();
    proot->DetachAllEffects();
    tes->GetRoot()->DetachChild(proot);
    SetState(CS_LOADED);
#ifdef VIBLIVION
    // Demotion can delete a fading summon. During teardown its destructor leaves
    // it in the persistent cell's list, so let that cell delete it instead.
    if (!pDataHandler->GetClearingData())
        ChangeProcessLevel(true);
#else
    CellRefLockEnter();
    g_processManager.ChangeProcessLevel(&listReferences, true);
    CellRefLockLeave();
#endif
    SetDetachTime();
    AttachSounds(false);
    tes->SetUpdateGridString();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D4E30 XB1.2.1 0x8220D798 PC1.2 0x004D4EA0 PC1.1 0x004C9790 PC1.0 0x004C98F0 XB1.0 ?.
NiAVObject* TESObjectCELL::Pick(bhkPickData& arResult)
{
    bhkWorld* pw = GetInterior() ? (bhkWorld*)ExtraData.GetBHKWorld() : (bhkWorld*)spExteriorWorld;
    if (!pw || !pw->PickObject(arResult))
        return 0;
    hkRigidBody* pbody = arResult.GethkRigidBody();
    bhkWorldObject* pObject = pbody ? (bhkWorldObject*)pbody->getUserData() : 0;
    if (pObject)
    {
        hkCollidable* pCollidable = pObject->GetCollidable();
        if (CFilter(pCollidable ? pCollidable->getCollisionFilterInfo() : 0).GetLayer() == L_GROUND)
            return spCell3D;
    }
    return arResult.GetNiAVObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D6560 XB1.2.1 ? PC1.2 0x004D65D0 PC1.1 0x004CCF10 PC1.0 0x004CD0C0 XB1.0 ?.
bool TESObjectCELL::ToggleCollisionGeometry()
{
    bool btd = false;
    bhkWorld* pw = GetInterior() ? (bhkWorld*)ExtraData.GetBHKWorld() : spExteriorWorld;
    if (pw)
    {
        btd = !pw->bDebugDisplay;
        pw = GetInterior() ? (bhkWorld*)this->ExtraData.GetBHKWorld() : spExteriorWorld;
        NiNode* pNode = spCell3D;
        if (pw && pNode)
        {
            pw->SetDebugDisplay(pNode, btd);
            SetCollisionGeometryDisplay(btd);
        }
    }
    return btd;
}

// Whether the Havok visual debugger is on.

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D5600 XB1.2.1 ? PC1.2 0x004D5670 PC1.1 0x004CA450 PC1.0 0x004CA5B0 XB1.0 ?.
void TESObjectCELL::InitStatics()
{
    NiPoint3 center = NiPoint3::ZERO;
    TESObjectCELL::iNodeCullFlags = 0;
    spExteriorWorld = TESObjectCELL::CreateWorld(center);
    if (TESObjectCELL::fSeenDataUpdateRadius.uValue.f > 2048.0f)
        TESObjectCELL::fSeenDataUpdateRadius.uValue.f = 2048.0f;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C98C0 XB1.2.1 ? PC1.2 0x004C98C0 PC1.1 0x004C08E0 PC1.0 0x004C07E0 XB1.0 ?.
void TESObjectCELL::GetDataAmbientColor(NiColor& acolColor)
{
    UInt32 iColor = GetDataAmbient();
    acolColor.r = (UInt8)iColor / 255.0f;
    acolColor.g = (UInt8)((UInt16)iColor >> 8) / 255.0f;
    acolColor.b = (UInt8)(iColor >> 16) / 255.0f;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C9920 XB1.2.1 ? PC1.2 0x004C9920 PC1.1 0x004C0940 PC1.0 0x004C0840 XB1.0 ?.
void TESObjectCELL::GetDataDirectionalColor(NiColor& acolColor)
{
    UInt32 iColor = GetDataDirectional();
    acolColor.r = (UInt8)iColor / 255.0f;
    acolColor.g = (UInt8)((UInt16)iColor >> 8) / 255.0f;
    acolColor.b = (UInt8)(iColor >> 16) / 255.0f;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C99C0 XB1.2.1 ? PC1.2 0x004C99C0 PC1.1 0x004C09E0 PC1.0 0x004C08E0 XB1.0 ?.
void TESObjectCELL::GetDataFogColor(NiColor& acolColor)
{
    UInt32 iColor = GetDataFog();
    acolColor.r = (UInt8)iColor / 255.0f;
    acolColor.g = (UInt8)((UInt16)iColor >> 8) / 255.0f;
    acolColor.b = (UInt8)(iColor >> 16) / 255.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C9A20 XB1.2.1 ? PC1.2 0x004C9A20 PC1.1 0x004C0A40 PC1.0 0x004C0940 XB1.0 ?.
float TESObjectCELL::GetDataFogNearPlane()
{
    if (GetInterior() && lighting)
        return lighting->fFogNear;
    return 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C9A40 XB1.2.1 ? PC1.2 0x004C9A40 PC1.1 0x004C0A60 PC1.0 0x004C0960 XB1.0 ?.
float TESObjectCELL::GetDataFogFarPlane()
{
    if (GetInterior() && lighting)
        return lighting->fFogFar;
    return 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C9D50 XB1.2.1 ? PC1.2 0x004C9D60 PC1.1 - PC1.0 - XB1.0 ?.
float GetDistanceBetweenPoints(float afX1, float afY1, float afX2, float afY2)
{
    float fDX = afX1 - afX2;
    float fDY = afY1 - afY2;
    float fDX2 = fDX * fDX;
    float fDY2 = fDY * fDY;
    float fSum = fDX2 + fDY2;
    return sqrt(fSum);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D63A0 XB1.2.1 0x8220C978 PC1.2 0x004D6410 PC1.1 0x004CC9B0 PC1.0 0x004CCB40 XB1.0 ?.
void TESObjectCELL::AttachToWorld(NiNode* apRoot)
{
    NiNode* proot = Load3D();
    SetState((CELL_STATE)5);
    apRoot->AttachChild(proot, true);
    bhkWorld* pw = GetInterior() ? (bhkWorld*)ExtraData.GetBHKWorld() : spExteriorWorld;
    if (pw)
    {
        if (!GetInterior())
            SetupMopp();
        pw->bEnabled = !TES::QCollisionDisableFlag();
        pw->SetVisualDebugger(TESObjectCELL::bHavokDebug.uValue.b);
    }
    if (TESPathGrid::GetDrawGridsFlag())
    {
        TESPathGrid* pgrid = pCellGrid;
        if (pgrid)
            pgrid->ShowGrid();
    }
    AttachLights(true);
    AttachSounds(true);
    proot->UpdateProperties();
    proot->Update(0.0f, false);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D4D00 XB1.2.1 0x8220D328 PC1.2 0x004D4D70 PC1.1 0x004C93E0 PC1.0 0x004C9540 XB1.0 ?.
void TESObjectCELL::SetupMopp()
{
    bhkWorld* pw = GetInterior() ? (bhkWorld*)ExtraData.GetBHKWorld() : spExteriorWorld;
    SInt32 ix = GetDataX();
    SInt32 iy = GetDataY();
    CellMopp* pcm = GetCellMopp();
    if (pw && pcm)
    {
        NiTransform org;
        org.m_fScale = 1.0f;
        org.m_Rotate = NiMatrix3::IDENTITY;
        org.m_Translate.x = (float)(ix << 12) + 2048.0f;
        org.m_Translate.y = (float)(iy << 12) + 2048.0f;
        org.m_Translate.z = 0.0f;
        pcm->Make(pw, org.m_Translate, NiQuaternion::IDENTITY);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CCCC0 XB1.2.1 ? PC1.2 0x004CCCF0 PC1.1 0x004C54C0 PC1.0 0x004C5560 XB1.0 ?.
void TESObjectCELL::MoveExteriorWorld(NiPoint3& arCenter)
{
    ((bhkWorldM*)spExteriorWorld)->CheckForMove(arCenter);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D5370 XB1.2.1 0x8220EA18 PC1.2 0x004D53E0 PC1.1 0x004CA060 PC1.0 0x004CA1C0 XB1.0 ?.
void TESObjectCELL::UpdateSeenDataForPlayer()
{
    static NiPoint3 lastcoord(FLT_MAX, FLT_MAX, FLT_MAX);
    if (!pPlayer)
        return;
    NiPoint3 shiftcoord = pPlayer->GetData()->Location;
    SeenData::ShiftCoordToSeenPos(shiftcoord);
    if (!(shiftcoord != lastcoord))
        return;
    (NiPoint3&)lastcoord = shiftcoord;
    TESObjectCELL* pplayercell = pPlayer->GetParentCell();
    if (!pplayercell)
        return;
    if (!pplayercell->GetInterior())
    {
        TESObjectCELL* pcells[4];
        memset(pcells, 0, sizeof(pcells));
        pcells[0] = pplayercell;
        TESWorldSpace* world = pplayercell->GetWorldSpace();
        if (world)
        {
            SInt32 icellx = FastFloatToInt(shiftcoord.x) >> 12;
            SInt32 icelly = FastFloatToInt(shiftcoord.y) >> 12;
            NiPoint2 cellmin((float)(icellx << 12), (float)(icelly << 12));
            // 1.0/1.1 add a float 4096 (fadd dword), no double widening.
            NiPoint2 cellmax((float)(icellx << 12) + 4096.0f, (float)(icelly << 12) + 4096.0f);
            float minX = cellmin.x;
            float minY = cellmin.y;
            float maxX = cellmax.x;
            float maxY = cellmax.y;
            SInt32 ixshift = 0;
            SInt32 iyshift = 0;
            {
                const float& rfBorder = *TESObjectCELL::fSeenDataUpdateRadius.GetFloatPtr();
                if (shiftcoord.x - rfBorder <= minX)
                    ixshift = -1;
                else
                {
                    const float& rfBorder2 = *TESObjectCELL::fSeenDataUpdateRadius.GetFloatPtr();
                    if (rfBorder2 + shiftcoord.x >= maxX)
                        ixshift = 1;
                }
            }
            {
                const float& rfBorder = *TESObjectCELL::fSeenDataUpdateRadius.GetFloatPtr();
                if (shiftcoord.y - rfBorder <= minY)
                    iyshift = -1;
                else
                {
                    const float& rfBorder2 = *TESObjectCELL::fSeenDataUpdateRadius.GetFloatPtr();
                    if (rfBorder2 + shiftcoord.y >= maxY)
                        iyshift = 1;
                }
            }
            SInt32 iindex = 1;
            if (ixshift)
            {
                pcells[1] = world->GetCellFromCellCoord(icellx + ixshift, icelly);
                iindex = 2;
            }
            if (iyshift)
            {
                pcells[iindex] = world->GetCellFromCellCoord(icellx, icelly + iyshift);
                iindex++;
            }
            if (ixshift && iyshift)
                pcells[iindex] = world->GetCellFromCellCoord(icellx + ixshift, icelly + iyshift);
        }
        for (SInt32 i = 0; i < 4; i++)
        {
            if (!pcells[i])
                break;
            pcells[i]->UpdateSeenData(shiftcoord);
        }
    }
    else
    {
        pplayercell->UpdateSeenData(shiftcoord);
    }
}

// Marks the local map squares around a position seen. An interior marks its seen-data blocks: a 3x3 block grid
// when the map is rotated, else the block under the position and the neighbours within the update radius. An
// exterior marks its one seen data and drops it once the whole cell is seen.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D2720 XB1.2.1 0x8220ECE8 PC1.2 0x004D2770 PC1.1 0x004C5A00 PC1.0 0x004C5AA0 XB1.0 ?.
void TESObjectCELL::UpdateSeenData(const NiPoint3& aCoord)
{
    if (GetInterior())
    {
        NiPoint3 shiftcoord = aCoord;
        if (GetNorthRotation() != 0.0f)
        {
            AdjustCoordForNorthRotation(aCoord, shiftcoord, true);
            IntSeenData* pdata[9];
            memset(pdata, 0, sizeof(pdata));
            NiPoint3 pstart[9];
            memset(pstart, 0, sizeof(pstart));
            SInt32 isectionx = (FastFloatToInt(shiftcoord.x) - 0x800) >> 12;
            SInt32 isectiony = (FastFloatToInt(shiftcoord.y) - 0x800) >> 12;
            SInt32 iindex = 0;
            for (SInt32 i = -1; i <= 1; ++i)
            {
                for (SInt32 j = -1; j <= 1; ++j)
                {
                    pdata[iindex] = GetIntSeenSection(isectionx + i, isectiony + j, true);
                    pstart[iindex] = NiPoint3((float)(((isectionx + i) << 12) + 0x800), (float)(((isectiony + j) << 12) + 0x800), shiftcoord.z);
                    ++iindex;
                }
            }
            for (SInt32 k = 0; k < 9; ++k)
            {
                if (!pdata[k])
                    return;
                pdata[k]->UpdateSeenData(shiftcoord, pstart[k]);
            }
            return;
        }
        else
        {
            IntSeenData* pdata[4];
            memset(pdata, 0, sizeof(pdata));
            NiPoint3 pstart[4];
            memset(pstart, 0, sizeof(pstart));
            SInt32 isectionx = (FastFloatToInt(shiftcoord.x) - 0x800) >> 12;
            SInt32 isectiony = (FastFloatToInt(shiftcoord.y) - 0x800) >> 12;
            SInt32 iCount = 1;
            pdata[0] = GetIntSeenSection(isectionx, isectiony, true);
            float fX = (float)((isectionx << 12) + 0x800);
            float fY = (float)((isectiony << 12) + 0x800);
            pstart[0] = NiPoint3(fX, fY, shiftcoord.z);
            NiPoint2 kMin(fX, fY);
            NiPoint2 sectionmax((float)(((isectionx + 0x1000) << 12) + 0x800), (float)(((isectiony + 0x1000) << 12) + 0x800));
            SInt32 idx = 0;
            SInt32 idy = 0;
            if (shiftcoord.x - TESObjectCELL::fSeenDataUpdateRadius.uValue.f <= kMin.x)
                idx = -1;
            else if (TESObjectCELL::fSeenDataUpdateRadius.uValue.f + shiftcoord.x >= sectionmax.x)
                idx = 1;
            if (shiftcoord.y - TESObjectCELL::fSeenDataUpdateRadius.uValue.f <= kMin.y)
                idy = -1;
            else if (TESObjectCELL::fSeenDataUpdateRadius.uValue.f + shiftcoord.y >= sectionmax.y)
                idy = 1;
            if (idx)
            {
                pstart[1] = NiPoint3((float)(((isectionx + idx) << 12) + 0x800), kMin.y, shiftcoord.z);
                pdata[1] = GetIntSeenSection(isectionx + idx, isectiony, true);
                iCount = 2;
            }
            if (idy)
            {
                pstart[iCount] = NiPoint3(kMin.x, (float)(((isectiony + idy) << 12) + 0x800), shiftcoord.z);
                pdata[iCount] = GetIntSeenSection(isectionx, isectiony + idy, true);
                ++iCount;
            }
            if (idx && idy)
            {
                isectionx += idx;
                isectiony += idy;
                pstart[iCount] = NiPoint3((float)((isectionx << 12) + 0x800), (float)((isectiony << 12) + 0x800), shiftcoord.z);
                pdata[iCount] = GetIntSeenSection(isectionx, isectiony, true);
            }
            for (SInt32 k = 0; k < 4; ++k)
            {
                if (!pdata[k])
                    return;
                pdata[k]->UpdateSeenData(shiftcoord, pstart[k]);
            }
            return;
        }
    }
    if (GetFullySeen())
        return;
    SeenData* pData = this->ExtraData.GetSeenData();
    if (!pData)
    {
        pData = new SeenData;
        ExtraData.SetSeenData(pData);
        ForceChange(0x10000000);
    }
    EXTERIOR_DATA* pCoords = GetExteriorData();
    SInt32 isectiony = pCoords ? pCoords->iCellY : 0;
    pCoords = GetExteriorData();
    SInt32 isectionx = pCoords ? pCoords->iCellX : 0;
    NiPoint3 cellstart;
    cellstart.x = (float)(isectionx << 12);
    cellstart.y = (float)(isectiony << 12);
    cellstart.z = aCoord.z;
    if (pData->UpdateSeenData(aCoord, cellstart))
    {
        ClearSeenData();
        SetFullySeen(true);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CA030 XB1.2.1 ? PC1.2 0x004CA040 PC1.1 0x004C1AA0 PC1.0 0x004C19B0 XB1.0 ?.
UInt32 TESObjectCELL::GetRefListLocked()
{
    return TESObjectCELL::CellRefObjectThreadLock.GetLockedCount(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CAA30 XB1.2.1 0x82202FD0 PC1.2 0x004CAA50 PC1.1 0x004C0D90 PC1.0 0x004C0C90 XB1.0 ?.
void TESObjectCELL::SetDetachTime()
{
    UInt32 uiTime = appCalendar.GetDaysPassed() * 24;
    uiTime += (UInt32)appCalendar.GetHour();
    if (!pSaveLoadGame->GetLoading() || !uiTime)
        ExtraData.SetDetachTime(uiTime);
    if (uiTime)
        AddChange(CHANGE_CELL_DETACHTIME);
    else
        RemoveChange(CHANGEFLAG_CELL_EXTERIOR_SHORT | CHANGEFLAG_CELL_EXTERIOR_CHAR | CHANGE_CELL_DETACHTIME);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CB010 XB1.2.1 0x82204F60 PC1.2 0x004CB030 PC1.1 0x004C1250 PC1.0 0x004C1150 XB1.0 ?.
void TESObjectCELL::ChangeProcessLevel(bool abChangeLevel)
{
    CellRefLockEnter();
    g_processManager.ChangeProcessLevel(&listReferences, abChangeLevel);
    CellRefLockLeave();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D5BD0 XB1.2.1 0x82205A78 PC1.2 0x004D5C40 PC1.1 0x004CACC0 PC1.0 0x004CAE20 XB1.0 ?.
void TESObjectCELL::AttachModels(bool abSetupMopp)
{
    NiNode* pRoot = Load3D();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    RunScripts(false, false);
#endif
    HandleExpiredReferences();
    if (tes->IsBuffered(this))
    {
        if (pRoot)
            pRoot->Update(0.0f, false);
        UpdateReferences3DandProcess();
    }
    else
    {
        CellRefLockEnter();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        UInt8 epriority = tes->GetCellPriority(this, 0);
#else
        UInt32 epriority = tes->GetCellPriority(this, 0);
#endif
        BSSimpleList<TESObjectREFR*>* pList = &listReferences;
        if (pList)
        {
            while (pList)
            {
                TESObjectREFR* pRef = pList->m_item;
                pList = pList->m_pkNext;
                if (!pRef)
                    continue;
                if (!pSaveLoadGame->GetLoading())
                {
                    Script::InitActionList(pRef, pRef->GetExtra());
                    Script::SetActionFlag(pRef, pRef->GetExtra(), 0x1000);
                }
                bool bdisabled = pRef->GetDisabled();
                if (bdisabled || pRef->GetDelete())
                    continue;
                if (pRef->IsActor())
                {
                    if (!pSaveLoadGame->GetLoading() || pSaveLoadGame->GetPositioning())
                    {
                        MobileObject* pMobile = dynamic_cast<Actor*>(pRef);
                        if (pMobile)
                        {
                            pMobile->MovetoHigh();
                            g_processManager.RemoveActorFromTempChangeList(pMobile);
                        }
                    }
                }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                if (!bUseMultiThreadedTrees.uValue.b && pRef->GetObjectReference() && pRef->GetObjectReference()->GetFormType() == TREE_ID)
                {
                    if (BSTreeManager::bEnableTrees.uValue.b)
                    {
                        BSStringT<char> kMessage;
                        kMessage.SPrintF("Loading SpeedTree for '%s'.", TESModel::GetModel(pRef->GetObjectReference()));
                        tes->AttachModel(pRef, this, 0, 0);
                    }
                }
                else
                {
                    pModelLoader->QueueReference(pRef, (IO_TASK_PRIORITY)epriority);
#if OBLIVION_VERSION >= OBLIVION_1_1_425
                    if (pRef->Get3D())
                        AttachReference3DToQuad(pRef);
#endif
                }
#else
                pModelLoader->QueueReference(pRef, (IO_TASK_PRIORITY)epriority);
                if (pRef->Get3D())
                    AttachReference3DToQuad(pRef);
#endif
            }
        }
        CellRefLockLeave();
    }
    if (abSetupMopp)
        SetupMopp();
    SetState(CS_ATTACHED);
}

// Re-applies each loaded tree reference's model to its tree node.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CD000 XB1.2.1 0x8220FD20 PC1.2 0x004CD030 PC1.1 0x004C6490 PC1.0 0x004C6530 XB1.0 ?.
void TESObjectCELL::UpdateTrees()
{
    TESObjectCELL::CellRefObjectThreadLock.LockEnter(this);
    for (BSSimpleList<TESObjectREFR*>* pNode = &listReferences; pNode; pNode = pNode->m_pkNext)
    {
        TESObjectREFR* pRef = pNode->m_item;
        if (pRef && !pRef->HasTemp3D() && pRef->GetObjectReference()->GetFormType() == TREE_ID && pRef->Get3D())
        {
            BSTreeNode* pTree = (BSTreeNode*)pRef->Get3D();
            pTree->GetModel()->Update(pTree);
        }
    }
    TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CFF80 XB1.2.1 ? PC1.2 0x004CFFD0 PC1.1 0x004CBAC0 PC1.0 0x004CBC10 XB1.0 ?.
void TESObjectCELL::GetLocalMapTexturePath(BSStringT<char>& apPath)
{
    char acBuffer[MAX_PATH];
    TESFile* pfile = GetFile(0);
    if (pfile)
    {
        _snprintf(acBuffer, MAX_PATH, "%s%s", ".\\Data\\Textures\\Maps\\", pfile->GetFilename());
        acBuffer[strlen(acBuffer) - 4] = 0;
        strcat(acBuffer, "\\");
    }
    else
    {
        _snprintf(acBuffer, MAX_PATH, ".\\Data\\Textures\\Maps\\");
    }
    apPath.Set(acBuffer, 0);
}

// Builds the map texture path of one interior map tile.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D0100 XB1.2.1 ? PC1.2 0x004D0150 PC1.1 0x004CBC20 PC1.0 0x004CBD90 XB1.0 ?.
void TESObjectCELL::GetInteriorLocalMapTextureName(BSStringT<char>& apPath, SInt32 aiX, SInt32 aiY)
{
    BS_ASSERT_LINE(cCellFlags & 1, "C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 6332);
    if (GetInterior())
    {
        char acBuffer[MAX_PATH];
        GetLocalMapTexturePath(apPath);
        const char* pName = GetFormEditorID();
        _snprintf(acBuffer, MAX_PATH, "%s.%02i.%02i.dds", pName, aiX, aiY);
        apPath.operator+=(acBuffer);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D0040 XB1.2.1 ? PC1.2 0x004D0090 PC1.1 0x004CBB70 PC1.0 0x004CBCC0 XB1.0 ?.
void TESObjectCELL::GetExteriorLocalMapTextureName(BSStringT<char>& apPath)
{
    BS_ASSERT_LINE(!(cCellFlags & 1), "C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 6309);
    if (!GetInterior())
    {
        char acBuffer[MAX_PATH];
        GetLocalMapTexturePath(apPath);
        TESWorldSpace* pWorld = GetInterior() ? 0 : pWorldSpace;
        const char* pName = pWorld ? ((TESForm*)pWorld)->GetFormEditorID() : "NONE";
        EXTERIOR_DATA* pY = GetExteriorData();
        SInt32 iY = pY ? pY->iCellY : 0;
        EXTERIOR_DATA* pX = GetExteriorData();
        SInt32 iX = pX ? pX->iCellX : 0;
        _snprintf(acBuffer, MAX_PATH, "%s.%02i.%02i.dds", pName, iX, iY);
        apPath.operator+=(acBuffer);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CB980 XB1.2.1 ? PC1.2 0x004CB9A0 PC1.1 0x004C3880 PC1.0 0x004C3870 XB1.0 ?.
void TESObjectCELL::AddSubSpacesToWorld(TESWorldSpace* apWorld)
{
    if (apWorld)
    {
        TESObjectCELL::CellRefObjectThreadLock.LockEnter(this);
        for (BSSimpleList<TESObjectREFR*>* plist = &listReferences; plist; plist = plist->m_pkNext)
        {
            TESObjectREFR* pref = plist->m_item;
            if (pref && pref->GetObjectReference()->GetFormType() == SBSP_ID)
                apWorld->AddSubSpace(pref);
        }
        TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
    }
}

// Packs the cell grid coordinates of a position: floor(x) in the high half, floor(y) in the low half.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C2990 XB1.2.1 ? PC1.2 0x007D1380 PC1.1 0x00860F80 PC1.0 0x00860E50 XB1.0 ?.
long TallGrassShaderProperty::Hash_2DPosition(NiPoint3 akPos)
{
    float fX = (float)(SInt32)akPos.x;
    fX = (0.0f <= akPos.x - fX) ? fX : fX - 1.0f;
    SInt32 iX = (SInt32)fX;
    float fY = (float)(SInt32)akPos.y;
    fY = (akPos.y - fY >= 0.0f) ? fY : fY - 1.0f;
    return (iX << 16) | ((SInt32)fY & 0xFFFF);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CBBB0 XB1.2.1 0x82206A68 PC1.2 0x004CBBD0 PC1.1 0x004C12B0 PC1.0 0x004C11B0 XB1.0 ?.
TESObjectREFR* TESObjectCELL::GetSubSpaceForPoint(const NiPoint3& aCoord)
{
    CellRefLockEnter();
    TESObjectREFR* pref = TESSubSpace::GetSubSpaceForPoint(aCoord, &listReferences);
    CellRefLockLeave();
    return pref;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CBBF0 XB1.2.1 0x82263210 PC1.2 0x004CBC10 PC1.1 0x004C12F0 PC1.0 0x004C11F0 XB1.0 ?.
void TESObjectCELL::DrawSubSpaces()
{
    TESObjectCELL::CellRefObjectThreadLock.LockEnter(this);
    TESSubSpace::CreateTemp3DForRefList(&listReferences);
    TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C9D20 XB1.2.1 ? PC1.2 0x004C9D30 PC1.1 0x004C1340 PC1.0 0x004C1240 XB1.0 ?.
void TESObjectCELL::SetTempDataOffset(UInt32 aiOffset)
{
    if (GetInterior())
        iTempDataOffset = aiOffset;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D41A0 XB1.2.1 0x822090A0 PC1.2 0x004D4210 PC1.1 0x004CBCA0 PC1.0 0x004CBE30 XB1.0 ?.
NiPointer<NiTexture> TESObjectCELL::GetExteriorLocalMapTexture()
{
    NiPointer<NiTexture> sprettex;
    if (!GetInterior())
    {
        NiPointer<BSRenderedTexture> spRendered = TakeExteriorLocalMapPicture();
        sprettex = spRendered->GetTexture();
    }
    return sprettex;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D4250 XB1.2.1 0x82209120 PC1.2 0x004D42C0 PC1.1 0x004CBD80 PC1.0 0x004CBF10 XB1.0 ?.
NiPointer<NiTexture> TESObjectCELL::GetInteriorLocalMapTexture(SInt32 aiSectionX, SInt32 aiSectionY)
{
    NiPointer<NiTexture> sprettex;
    if (GetInterior())
    {
        NiPointer<BSRenderedTexture> sprt = TESObjectCELL::TakeInteriorLocalMapPicture(aiSectionX, aiSectionY);
        sprettex = sprt->GetTexture();
    }
    return sprettex;
}

// Detaches the Havok objects of the cell, or switches off the visual debugger of an interior world.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D4DC0 XB1.2.1 ? PC1.2 0x004D4E30 PC1.1 0x004C94B0 PC1.0 0x004C9610 XB1.0 ?.
void TESObjectCELL::DetachHavok()
{
    if (GetInterior())
    {
        bhkWorld* pWorld = (bhkWorld*)ExtraData.GetBHKWorld();
        if (pWorld)
        {
            pWorld->bEnabled = false;
            pWorld->SetVisualDebugger(false);
        }
    }
    else
    {
        CellMopp* pMopp = GetCellMopp();
        if (pMopp)
            pMopp->Remove();
        TESObjectCELL::CellRefObjectThreadLock.LockEnter(this);
        for (BSSimpleList<TESObjectREFR*>* node = &listReferences; node; )
        {
            TESObjectREFR* ref = node->m_item;
            node = node->m_pkNext;
            if (ref)
                ref->DetachHavok();
        }
        TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
    }
}

// Distance from a position to the bounds of the exterior cell.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004C9DA0 XB1.2.1 0x8220A380 PC1.2 0x004C9DB0 PC1.1 0x004C1370 PC1.0 0x004C1270 XB1.0 ?.
float TESObjectCELL::GetDistanceFromPoint(const NiPoint3& aPos)
{
    SInt32 iX = GetDataX();
    SInt32 iY = GetDataY();
    float fLowX = iX << 12;
    float fHiX = fLowX + 4096.0f;
    float fLowY = iY << 12;
    float fHiY = fLowY + 4096.0f;
    if (aPos.x < fLowX)
    {
        if (aPos.y > fHiY)
            return GetDistanceBetweenPoints(aPos.x, aPos.y, fLowX, fHiY);
        else if (aPos.y < fLowY)
            return GetDistanceBetweenPoints(aPos.x, aPos.y, fLowX, fLowY);
        else
            return fLowX - aPos.x;
    }
    else if (aPos.x > fHiX)
    {
        if (aPos.y > fHiY)
            return GetDistanceBetweenPoints(aPos.x, aPos.y, fHiX, fHiY);
        else if (aPos.y < fLowY)
            return GetDistanceBetweenPoints(aPos.x, aPos.y, fHiX, fLowY);
        else
            return fLowX - aPos.x;  // The game subtracts from the minimum here too.
    }
    else
    {
        if (aPos.y > fHiY)
            return aPos.y - fHiY;
        else if (aPos.y < fLowY)
            return fLowY - aPos.y;
        else
            return 0.0f;
    }
}

// Rotates a point by the interior cell's north marker rotation.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CCE20 XB1.2.1 0x8220E898 PC1.2 0x004CCE50 PC1.1 0x004C1890 PC1.0 0x004C17A0 XB1.0 ?.
void TESObjectCELL::AdjustCoordForNorthRotation(const NiPoint3& aStartCoord, NiPoint3& aOutCoord, bool abClockwise)
{
    float frot = (abClockwise ? -1.0f : 1.0f) * GetNorthRotation();
    if (frot != 0.0f)
    {
        NiMatrix3 rotmat = NiMatrix3::IDENTITY;
        rotmat.MakeZRotation(frot);
        aOutCoord = aStartCoord * rotmat;
    }
    else
    {
        aOutCoord = aStartCoord;
    }
}

class TESWaterListener;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CA390 XB1.2.1 ? PC1.2 0x004CA3C0 PC1.1 0x004C1EB0 PC1.0 0x004C1CD0 XB1.0 ?.
void TESObjectCELL::KillStatics()
{
    spExteriorWorld = 0;
    TESWaterListener::pExteriorListener = 0;
}

// Quadrant of the cell a position lies in.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004C9C80 XB1.2.1 0x82204B88 PC1.2 0x004C9C90 PC1.1 0x004C11F0 PC1.0 0x004C10F0 XB1.0 ?.
SInt32 TESObjectCELL::GetQuadForPoint(NiPoint3* apPoint)
{
    SInt32 iretval = 0;
    if (!GetInterior())
    {
        float fX = fmod((double)apPoint->x, 4096.0);
        if (abs((SInt32)fX) > 0x800)
            iretval = 1;
        float fY = fmod((double)apPoint->y, 4096.0);
        if (abs((SInt32)fY) > 0x800)
            iretval += 2;
    }
    return iretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CB790 XB1.2.1 ? PC1.2 0x004CB7B0 PC1.1 0x004C36C0 PC1.0 0x004C36B0 XB1.0 ?.
void TESObjectCELL::UpdateReferences3DandProcess()
{
    TESObjectCELL::CellRefObjectThreadLock.LockEnter(this);
    g_processManager.ChangeProcessLevel(&listReferences, false);
    TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
    TESObjectCELL::CellRefObjectThreadLock.LockEnter(this);
    for (BSSimpleList<TESObjectREFR*>* node = &this->listReferences; node; node = node->m_pkNext)
    {
        if (node->m_item)
            node->m_item->UpdateReference3D();
    }
    TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CB4D0 XB1.2.1 ? PC1.2 0x004CB4F0 PC1.1 0x004C3420 PC1.0 0x004C3410 XB1.0 ?.
void TESObjectCELL::ClearReference3D()
{
    TESObjectCELL::CellRefObjectThreadLock.LockEnter(this);
    BSSimpleList<TESObjectREFR*>* pList = &listReferences;
    while (pList)
    {
        TESObjectREFR* pRef = pList->m_item;
        pList = pList->m_pkNext;
        if (pRef && pRef != (TESObjectREFR*)pPlayer)
            pRef->Set3D(0);
    }
    TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004D5320 XB1.2.1 ? PC1.2 0x004D5390 PC1.1 0x004CCB60 PC1.0 0x004CCCF0 XB1.0 ?.
void TESObjectCELL::SetActorCollisionGeometry(bool abTF)
{
    bhkWorld* pWorld = GetInterior() ? (bhkWorld*)ExtraData.GetBHKWorld() : spExteriorWorld;
    NiNode* pNode = spCell3D;
    if (pWorld && pNode)
    {
        pWorld->SetDebugDisplay(pNode, abTF);
        SetCollisionGeometryDisplay(abTF);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CB670 XB1.2.1 0x82205930 PC1.2 0x004CB690 PC1.1 0x004C35B0 PC1.0 0x004C35A0 XB1.0 ?.
void TESObjectCELL::AttachLights(bool abAttach)
{
    CellRefLockEnter();
    for (BSSimpleList<TESObjectREFR*>* plist = &listReferences; plist; )
    {
        TESObjectREFR* pcurrentObj = plist->m_item;
        plist = plist->m_pkNext;
        if (pcurrentObj)
        {
            if (abAttach)
                pcurrentObj->AddLight(false);
            else
                pcurrentObj->RemoveLight(false);
        }
    }
    CellRefLockLeave();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CCDA0 XB1.2.1 0x8220E7A0 PC1.2 0x004CCDD0 PC1.1 0x004C59A0 PC1.0 0x004C5A40 XB1.0 ?.
void TESObjectCELL::ClearPersistentRef3D()
{
    CellRefLockEnter();
    for (BSSimpleList<TESObjectREFR*>* plist = &listReferences; plist; plist = plist->m_pkNext)
    {
        if (!plist->GetItem())
            break;
        TESObjectREFR* pref = plist->GetItem();
        if (pref != (TESObjectREFR*)pPlayer && pref->GetRefPersists())
            pref->Set3D(0);
    }
    CellRefLockLeave();
}

// GLOBAL PC1.2.1 0x00B097E0 XB1.2.1 ? PC1.2 0x00B097E0 PC1.1 0x00AF340C PC1.0 0x00ADB18C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDefaultCOCPlacement;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D5A90 XB1.2.1 0x822055E8 PC1.2 0x004D5B00 PC1.1 0x004CAB90 PC1.0 0x004CACF0 XB1.0 ?.
void TESObjectCELL::SaveGameTest()
{
    CellRefLockEnter();
    for (BSSimpleList<TESObjectREFR*>* plist = &listReferences; plist; plist = plist->m_pkNext)
    {
        TESObjectREFR* pref = plist->m_item;
        if (!pref || pref == (TESObjectREFR*)pPlayer)
            continue;
        Actor* pactor = dynamic_cast<Actor*>(pref);
        InventoryChanges* pinventory = pref->GetExtra()->GetContainerChanges();
        if (pinventory)
            pinventory->RemoveAllItems(pref, (TESObjectREFR*)pPlayer, 0, 0, 1);
        if (pactor)
        {
            if (!pactor->GetDisabled() && !pactor->GetDelete())
                pactor->ModifyDispositionTowardActor((Actor*)pPlayer, 10.0f);
            if (!pactor->GetEssential() && !pactor->GetDisabled() && !pactor->GetDelete() && !pactor->IsDead(false))
            {
                pactor->StartCombat((Actor*)pPlayer, false, 0, false, 0, true);
                pactor->Kill(0, 0.0f);
            }
        }
        if (pref->GetLock())
            pref->UnLock();
        UpdateSeenDataForPlayer();
    }
    CellRefLockLeave();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D5D70 XB1.2.1 0x82206538 PC1.2 0x004D5DE0 PC1.1 0x004CCE50 PC1.0 0x004CD000 XB1.0 ?.
void TESObjectCELL::GetCOCPlacementInfo(NiPoint3& aOutPos, NiPoint3& aOutRot)
{
    SInt32 y = GetDataY();
    SInt32 x = GetDataX();
    NiPoint3 kCenter;
    kCenter.x = (float)((x << 12) + 0x800);
    kCenter.y = (float)((y << 12) + 0x800);
    kCenter.z = 0.0f;
    aOutPos = kCenter;
    aOutRot = NiPoint3::ZERO;
    if (!bDefaultCOCPlacement.uValue.b || GetInterior())
    {
        LoadAllTempData();
        DetermineCOCPlacement(aOutPos, aOutRot);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CBE50 XB1.2.1 0x82208390 PC1.2 0x004CBE70 PC1.1 0x004C4200 PC1.0 0x004C42A0 XB1.0 ?.
void TESObjectCELL::ResetCell(NiTPointerMap<TESObjectCELL*, bool>* apResetCells)
{
    if (!apResetCells)
        return;
    apResetCells->SetAt(this, true);
    if (GetInterior())
    {
        if (cCellFlags & 8)
        {
        }
        else
            return;
    }
    else if (!pWorldSpace || !pWorldSpace->GetOblivion())
        return;
    if (GetInterior())
    {
        if (tes->IsCellLoaded(this, false))
            tes->RemoveCellFromInteriorBuffer(this);
        if (GetInterior())
            pSaveLoadGame->PurgeSavedDataForCell(this);
    }
    TESObjectCELL::CellRefObjectThreadLock.LockEnter(this);
    BSSimpleList<TESObjectCELL*> linkedcells;
    BSSimpleList<TESObjectREFR*> resetlist;
    BSSimpleList<TESObjectREFR*>* plist = &listReferences;
    while (plist && !plist->IsEmpty())
    {
        TESObjectREFR* pref = plist->m_item;
        if (pref->GetObjectReference()->GetFormType() == DOOR_ID)
        {
            DoorTeleportData* ptel = pref->GetTeleport();
            if (ptel)
            {
                TESObjectCELL* pcell = ptel->GetTeleportCell();
                if (pcell && pcell->GetInterior())
                    linkedcells.AddHead(pcell);
                TESObjectDOOR* pdoor = dynamic_cast<TESObjectDOOR*>(pref->GetObjectReference());
                if (pdoor && pdoor->IsRandomDoor())
                    TESObjectDOOR::BreakTeleportLink(pref);
            }
        }
        resetlist.AddHead(pref);
        plist = plist->m_pkNext;
    }
    TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
    while (!resetlist.IsEmpty())
    {
        TESObjectREFR* pHead = resetlist.m_item;
        pSaveLoadGame->ResetObject(pHead, 0xFFFFFFFF, 0);
        pHead->InitItem();
        pSaveLoadGame->InitObject(pHead, 0xFFFFFFFF, false);
        pSaveLoadGame->RemoveChanges(pHead, true);
        resetlist.RemoveHead();
    }
    BSSimpleList<TESObjectCELL*>* pdoor = &linkedcells;
    while (pdoor && !pdoor->IsEmpty())
    {
        TESObjectCELL* pcell = pdoor->m_item;
        bool ucVisited = false;
        if (!apResetCells->GetAt(pcell, ucVisited) || !ucVisited)
            pcell->ResetCell(apResetCells);
        pdoor = pdoor->m_pkNext;
    }
    linkedcells.RemoveAll();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CC070 XB1.2.1 0x82208710 PC1.2 0x004CC090 PC1.1 0x004C4410 PC1.0 0x004C44B0 XB1.0 ?.
bool TESObjectCELL::RunOblivionPurge(NiTPointerMap<TESObjectCELL*, bool>* apPurgedCells)
{
    bool bretval = false;
    if (apPurgedCells)
    {
        apPurgedCells->SetAt(this, true);
        CellRefLockEnter();
        BSSimpleList<TESObjectCELL*> linkedcells;
        BSSimpleList<TESObjectREFR*>* plastlist = 0;
        BSSimpleList<TESObjectREFR*>* plist = &listReferences;
        while (plist && !plist->IsEmpty())
        {
            TESObjectREFR* pref = plist->m_item;
            if (pref != (TESObjectREFR*)pPlayer)
            {
                if (pref->GetObjectReference()->GetFormType() == DOOR_ID)
                {
                    DoorTeleportData* ptel = pref->GetTeleport();
                    if (ptel)
                    {
                        TESObjectCELL* pcell = ptel->GetTeleportCell();
                        if (pcell && pcell->GetInterior())
                            linkedcells.AddHead(pcell);
                    }
                }
                if (pref->GetOblivionEntryGate())
                {
                    pref->ReturnToOblivionEntryPoint();
                    plist = plastlist ? plastlist->m_pkNext : &this->listReferences;
                    continue;
                }
            }
            else
            {
                bretval = true;
            }
            plastlist = plist;
            plist = plist->m_pkNext;
        }
        CellRefLockLeave();
        BSSimpleList<TESObjectCELL*>* pcelllist = &linkedcells;
        while (pcelllist && !pcelllist->IsEmpty())
        {
            TESObjectCELL* pcell = pcelllist->m_item;
            bool ucVisited = false;
            if (!apPurgedCells->GetAt(pcell, ucVisited) || !ucVisited)
            {
                if (pcell->RunOblivionPurge(apPurgedCells))
                    bretval = true;
            }
            pcelllist = pcelllist->m_pkNext;
        }
        linkedcells.RemoveAll();
    }
    return bretval;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004CB7F0 XB1.2.1 0x82205D18 PC1.2 0x004CB810 PC1.1 0x004C3720 PC1.0 0x004C3710 XB1.0 ?.
void TESObjectCELL::CalcRefCenterPoint(NiPoint3& aOutCenter)
{
    aOutCenter = NiPoint3::ZERO;
    TESObjectCELL::CellRefObjectThreadLock.LockEnter(this);
    SInt32 iCount = 0;
    for (BSSimpleList<TESObjectREFR*>* pNode = &listReferences; pNode; pNode = pNode->m_pkNext)
    {
        TESObjectREFR* pRef = pNode->GetItem();
        if (pRef)
        {
            aOutCenter = aOutCenter + pRef->GetLocationOnReference();
            iCount++;
        }
    }
    if (iCount > 0)
    {
        float fInverse = 1.0f / iCount;
        aOutCenter *= fInverse;
    }
    TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D4310 XB1.2.1 0x8220AA18 PC1.2 0x004D4380 PC1.1 0x004CC050 PC1.0 0x004CC1E0 XB1.0 ?.
bool TESObjectCELL::LoadAllTempData()
{
    if (cCellFlags & 0x10)
        return true;
    bool bretval = true;
    UInt32 uiCount = pSourceFiles.ItemsInList();
    for (UInt32 i = 0; i < uiCount; ++i)
    {
        TESFile* pfile = GetFile(i)->GetThreadSafeFile();
        if (pfile && pfile->GetMaster())
        {
            UInt32 ioffset = GetTempDataOffset();
            bool bFound;
            if (ioffset)
                bFound = pfile->SetOffset(ioffset);
            else
                bFound = pfile->FindForm(this);
            if (!bFound)
                bretval = false;
            else if (!LoadTempDataFromFile(pfile))
                bretval = false;
        }
    }
    cCellFlags |= 0x10;
    bool brestoreLoading = pSaveLoadGame->GetLoading();
    pSaveLoadGame->SetLoading(!brestoreLoading);
    InitItem();
    pSaveLoadGame->SetLoading(brestoreLoading);
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CCEE0 XB1.2.1 0x8220FB70 PC1.2 0x004CCF10 PC1.1 0x004C1970 PC1.0 0x004C1880 XB1.0 ?.
IntSeenData* TESObjectCELL::GetIntSeenSection(SInt32 aiSectionX, SInt32 aiSectionY, bool abCreate)
{
    IntSeenData* pdata = 0;
    if (GetInterior())
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pdata = dynamic_cast<IntSeenData*>(ExtraData.GetSeenData());
#else
        SeenData* pSeen = ExtraData.GetSeenData();
        pdata = dynamic_cast<IntSeenData*>(pSeen);
#endif
        IntSeenData* pprev = 0;
        while (pdata)
        {
            if ((SInt8)pdata->cSectionX == aiSectionX && (SInt8)pdata->cSectionY == aiSectionY)
                break;
            pprev = pdata;
            pdata = pdata->pNextSection;
        }
        if (!pdata && abCreate)
        {
            if (pprev)
            {
                pprev->pNextSection = new IntSeenData(aiSectionX, aiSectionY);
                pdata = pprev->pNextSection;
            }
            else
            {
                pdata = new IntSeenData(aiSectionX, aiSectionY);
                this->ExtraData.SetSeenData(pdata);
                ForceChange(0x10000000);
            }
        }
    }
    return pdata;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D1990 XB1.2.1 0x8220BF98 PC1.2 0x004D19E0 PC1.1 0x004C8F80 PC1.0 0x004C9090 XB1.0 ?.
bool TESObjectCELL::FindLandDataInFile(TESFile* apFile)
{
    if (!apFile)
        return false;
    FORM* pFORM = apFile->GetFormData();
#if OBLIVION_VERSION < OBLIVION_1_1_425
    if (pFORM->form != formEnumString[48].iFormString)
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 8061);
        return false;
    }
    if (!apFile->NextForm(true) || !IsFormCellChild(pFORM) || !apFile->NextForm(true) || !IsFormCellChild(pFORM))
        return false;
    if (pFORM->form != formEnumString[2].iFormString)
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 8093);
        return false;
    }
#else
    if (pFORM->form != formEnumString[48].iFormString)
        return false;
    if (!apFile->NextForm(true))
        return false;
    if (!IsFormCellChild(pFORM))
        return false;
    if (!apFile->NextForm(true))
        return false;
    if (!IsFormCellChild(pFORM))
        return false;
    if (pFORM->form != formEnumString[2].iFormString)
        return false;
#endif
    if (pFORM->iFormID == 8)
    {
        apFile->NextGroup();
        if (!IsFormCellChild(pFORM))
            return false;
    }
    if (pFORM->iFormID == 10)
    {
        apFile->NextGroup();
        if (!IsFormCellChild(pFORM))
            return false;
    }
    if (pFORM->iFormID != 9)
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 8131);
        return false;
    }
    apFile->NextForm(true);
    bool bretval = false;
    while (IsFormTypeCellChild(apFile->GetTESForm()))
    {
        if (apFile->GetTESForm() == LAND_ID)
        {
            bretval = true;
            break;
        }
        apFile->NextForm(true);
    }
    return bretval;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004D1BA0 XB1.2.1 0x8220D4F0 PC1.2 0x004D1BF0 PC1.1 0x004C9520 PC1.0 0x004C9680 XB1.0 ?.
bool TESObjectCELL::PickWorldDistance(NiPick* apPick, const NiPoint3& aOrigin, const NiPoint3& aDir, float afDistance, char acNodeFlags)
{
    bool bHit = false;
    if (apPick && acNodeFlags)
    {
        bool bFirst = acNodeFlags & 1;
        bool bSecond = ((UInt32)acNodeFlags >> 1) & 1;
        bool bGroup0 = ((UInt32)acNodeFlags >> 2) & 1;
        bool bGroup2 = ((UInt32)acNodeFlags >> 3) & 1;
        bool bGroup3 = ((UInt32)acNodeFlags >> 4) & 1;
        if (bFirst)
        {
            NiNode* pRoot = this->spCell3D;
            if (PickDistance(apPick, (NiPoint3*)&aOrigin, (NiPoint3*)&aDir, afDistance, (pRoot && pRoot->GetArrayCount() > 0) ? pRoot->m_kChildren.m_pBase[0].m_pObject : 0, false))
                bHit = true;
        }
        if (bSecond)
        {
            NiNode* pRoot = this->spCell3D;
            if (PickDistance(apPick, (NiPoint3*)&aOrigin, (NiPoint3*)&aDir, afDistance, (pRoot && pRoot->GetArrayCount() > 1) ? pRoot->m_kChildren.m_pBase[1].m_pObject : 0, false))
                bHit = true;
        }
        if (bGroup0 || bGroup2 || bGroup3)
        {
            for (UInt32 i = 0; i < 5; i++)
            {
                if (bGroup0)
                {
                    NiNode* pGroup = QuadNode(i);
                    if (PickDistance(apPick, (NiPoint3*)&aOrigin, (NiPoint3*)&aDir, afDistance, (pGroup && pGroup->GetArrayCount() > 0) ? pGroup->m_kChildren.m_pBase[0].m_pObject : 0, false))
                        bHit = true;
                }
                if (bGroup2)
                {
                    NiNode* pGroup = QuadNode(i);
                    if (PickDistance(apPick, (NiPoint3*)&aOrigin, (NiPoint3*)&aDir, afDistance, (pGroup && pGroup->GetArrayCount() > 2) ? pGroup->m_kChildren.m_pBase[2].m_pObject : 0, false))
                        bHit = true;
                }
                if (bGroup3)
                {
                    NiNode* pGroup = QuadNode(i);
                    if (PickDistance(apPick, (NiPoint3*)&aOrigin, (NiPoint3*)&aDir, afDistance, (pGroup && pGroup->GetArrayCount() > 3) ? pGroup->m_kChildren.m_pBase[3].m_pObject : 0, false))
                        bHit = true;
                }
            }
        }
    }
    return bHit;
}


// Exports the local map texture of an interior cell quadrant to Data\Textures\Maps.
#ifndef XENON
// PC only: the Xbox has no D3DFMT_R8G8B8 and writes no local map textures.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004D1230 XB1.2.1 - PC1.2 0x004D1280 PC1.1 0x004CBF50 PC1.0 0x004CC0E0 XB1.0 -.
void TESObjectCELL::WriteInteriorLocalMapTextureToFile(BSRenderedTexture* apTexture, SInt32 aiSectionX, SInt32 aiSectionY)
{
    if (!apTexture)
        return;
    rhi::Texture* pTexture = 0;
    rhi::Device* pDevice = BSShaderManager::pRenderer->GetD3DDevice();
    // RHI: was D3DXCreateTexture(.., D3DFMT_R8G8B8, ..), which D3DX turns into X8R8G8B8 (no device takes R8G8B8
    // textures, and SaveTextureToDDS writes 4 bytes per pixel).
    HRESULT hr = pDevice->CreateTexture(256, 256, 1, 0, D3DFMT_X8R8G8B8, D3DPOOL_SYSTEMMEM, &pTexture, 0);
    if (FAILED(hr) || !pTexture)
        return;
    BSStringT<char> kPath;
    GetLocalMapTexturePath(kPath);
    CreateDirectoryA(".\\Data\\Textures\\Maps\\", 0);
    CreateDirectoryA(kPath.m_data, 0);
    GetInteriorLocalMapTextureName(kPath, aiSectionX, aiSectionY);
    SaveTextureToDDS(apTexture->GetTexture(), 256, pTexture, kPath.m_data);
    pTexture->Release();
}
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CB590 XB1.2.1 0x822057F0 PC1.2 0x004CB5B0 PC1.1 0x004C34E0 PC1.0 0x004C34D0 XB1.0 ?.
void TESObjectCELL::AttachSounds(bool abAttach)
{
    CellRefLockEnter();
    if (!appMain->GetAudioManager())
        return;
    for (BSSimpleList<TESObjectREFR*>* plist = &listReferences; plist; )
    {
        TESObjectREFR* pcurrentObj = plist->m_item;
        plist = plist->m_pkNext;
        if (pcurrentObj && pcurrentObj->GetObjectReference() && !pcurrentObj->GetObjectReference()->GetDisabled())
        {
            if (pcurrentObj->GetObjectReference()->GetFormType() == SOUN_ID
                || pcurrentObj->GetObjectReference()->GetFormType() == LIGH_ID
                || pcurrentObj->GetObjectReference()->GetFormType() == ACTI_ID
                || (pcurrentObj->GetObjectReference()->GetFormType() == DOOR_ID && !GetDestroyed()))
                pcurrentObj->AttachSound(abAttach);
        }
    }
    CellRefLockLeave();
}

// Creates the cell's scene graph root with its child nodes, or returns the existing one.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D58B0 XB1.2.1 0x82202BA0 PC1.2 0x004D5920 PC1.1 0x004CA660 PC1.0 0x004CA7C0 XB1.0 ?.
NiNode* TESObjectCELL::Load3D()
{
    if (spCell3D.m_pObject)
        return this->spCell3D;
    SetState((CELL_STATE)2);
    NiNode* pnode = new NiNode(0);
    pnode->SetTranslate(NiPoint3::ZERO);
    pnode->SetRotate(NiMatrix3::IDENTITY);
    NiNode* pnew = new NiNode(0);
    pnew->SetBit(TESObjectCELL::IsNodeCulled(TESObjectCELL::CCN_ACTOR), NiAVObject::APP_CULLED_MASK);
    pnode->AttachChild(pnew, false);
    pnew = new NiNode(0);
    pnew->SetBit(TESObjectCELL::IsNodeCulled(TESObjectCELL::CCN_MARKER), NiAVObject::APP_CULLED_MASK);
    pnode->AttachChild(pnew, false);
    char acName[8];
    SInt32 iQuads = GetInterior() ? 1 : 4;
    for (UInt32 i = 0; i < iQuads; i++)
    {
        NiNode* pQuad = CreateQuadNode();
        pnode->AttachChild(pQuad, false);
    }
    pnode->Update(0.0f, false);
    this->spCell3D = pnode;
    TESObjectCELL::InitHavok();
    SetState((CELL_STATE)3);
    return pnode;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CABC0 XB1.2.1 0x822031F0 PC1.2 0x004CABE0 PC1.1 0x004C0F00 PC1.0 0x004C0E00 XB1.0 ?.
bool TESObjectCELL::CheckifTrespassing(Actor* apActor)
{
    bool bflag = false;
    if (((Actor*)apActor)->IsActoraGuard())
        return false;
    TESForm* powner = ExtraData.GetOwner();
    if (powner && !(cCellFlags & 0x20) && !GetTempPublic())
    {
        if (GetOwnershipGlobal() || !apActor->IsNPC())
            return false;
        TESNPC* pnpc = dynamic_cast<TESNPC*>(powner);
        TESFaction* pfaction = dynamic_cast<TESFaction*>(powner);
        if (pnpc)
        {
            if (pnpc != apActor->GetObjectReference())
                bflag = true;
        }
        else if (pfaction)
        {
            SInt32 irank = GetOwnershipRank();
            TESNPC* pactnpc = dynamic_cast<TESNPC*>(apActor->GetObjectReference());
            int iactrank = pactnpc->GetFactionRank(pfaction, apActor == pPlayer);
            if (iactrank < irank)
                bflag = true;
        }
    }
    return bflag;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D38F0 XB1.2.1 0x82204920 PC1.2 0x004D3960 PC1.1 0x004C72C0 PC1.0 0x004C73B0 XB1.0 ?.
void TESObjectCELL::AddReferenceSimple(TESObjectREFR* apRef)
{
    if (!apRef || !apRef->GetObjectReference())
        return;
    if (GetFormFlags() & 0x400)
    {
        CellRefLockEnter();
        listReferences.AddHead(apRef);
        CellRefLockLeave();
        apRef->GetExtra()->SetPersistentCell(this);
        if (!pDataHandler->GetSaveLoad())
            SetAltered(true);
        return;
    }
    TESObjectCELL* pOldParent = apRef->GetParentCell();
    if (pOldParent)
        pOldParent->RemoveReference(apRef);
    CellRefLockEnter();
    this->listReferences.AddHead(apRef);
    apRef->SetParentCell(this);
    CellRefLockLeave();
    if (!apRef->GetTemporary() && !apRef->GetRefPersists() && !pDataHandler->GetSaveLoad())
        SetAltered(true);
    apRef->AddLight(false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CED70 XB1.2.1 0x822061F0 PC1.2 0x004CEDC0 PC1.1 0x004C39F0 PC1.0 0x004C39E0 XB1.0 ?.
void TESObjectCELL::ClearRefList()
{
    CellRefLockEnter();
    BSSimpleList<TESObjectREFR*>* plist = &listReferences;
    for (BSSimpleList<TESObjectREFR*>* node = &this->listReferences; node; node = &this->listReferences)
    {
        if (node->IsEmpty())
            break;
        TESObjectREFR* pref = node->m_item;
        if (pref != pPlayer)
        {
            bool bpersistentremoved = false;
            if ((GetFormFlags() & 0x400) && pDataHandler && !pDataHandler->GetClearingData())
                bpersistentremoved = true;
            if (pref->GetRefPersists() && !GetInterior() && !bpersistentremoved)
            {
                if (this->GetFormFlags() & 0x400)
                {
                    if (pref)
                        delete pref;
                }
                else
                    pref->SetParentCell(0);
            }
            else
            {
                pref->SetParentCell(0);
                delete pref;
            }
            plist->RemoveHead();
        }
        else
        {
            plist->RemoveHead();
            pref->SetParentCell(0);
        }
    }
    CellRefLockLeave();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CBC20 XB1.2.1 0x82207FC8 PC1.2 0x004CBC40 PC1.1 0x004C3FA0 PC1.0 0x004C4040 XB1.0 ?.
bool TESObjectCELL::EnumReferencesCloseToPoint(const NiPoint3& aPoint1, float afRadius1, const NiPoint3& aPoint2, float afRadius2,
    bool (*apfnEnumFunc)(TESObjectREFR*, intptr_t), intptr_t aiEnumData)
{
    if (!apfnEnumFunc)
        return false;
    CellRefLockEnter();
    BSSimpleList<TESObjectREFR*>* pList = &listReferences;
    if (pList)
    {
        while (!pList->IsEmpty())
        {
            TESObjectREFR* pRef = pList->m_item;
            pList = pList->m_pkNext;
            if ((afRadius1 == 3.402823466e+38F || LengthCheck(&pRef->GetLocationOnReference(), aPoint1, afRadius1) < 0)
                && (afRadius2 == 3.402823466e+38F || (afRadius1 == afRadius2 && aPoint1 == aPoint2)
                    || LengthCheck(&pRef->GetLocationOnReference(), aPoint2, afRadius2) < 0)
                && apfnEnumFunc(pRef, aiEnumData))
            {
                CellRefLockLeave();
                return false;
            }
            if (!pList)
                break;
        }
    }
    CellRefLockLeave();
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CCA60 XB1.2.1 0x8220C570 PC1.2 0x004CCA80 PC1.1 0x004C5230 PC1.0 0x004C52D0 XB1.0 ?.
void TESObjectCELL::SetLowestProcessToMiddleLow(bool abFlag)
{
    ExtraProcessMiddleLow* pExtra = (ExtraProcessMiddleLow*)ExtraData.GetExtraData(EXTRA_CELL_MID_LOW_PROCESS);
    if (!pExtra)
    {
        if (!abFlag)
            return;
        pExtra = new ExtraProcessMiddleLow;
        this->ExtraData.AddExtra(pExtra);
        CellRefLockEnter();
        for (BSSimpleList<TESObjectREFR*>* apList = &listReferences; apList && apList->GetItem(); )
        {
            MobileObject* pRef = dynamic_cast<MobileObject*>(apList->m_item);
            apList = apList->m_pkNext;
            if (pRef && !pRef->GetDisabled() && pRef->GetCurrentAIProcess() && pRef->GetCurrentProccesType() == PROCESS_TYPE_LOW)
                pRef->MovetoMiddleLow();
        }
        CellRefLockLeave();
        if (!pExtra)
            return;
    }
    if (abFlag)
        pExtra->iRefCount++;
    else
        pExtra->iRefCount--;
    if (!pExtra->iRefCount)
        ExtraData.RemoveExtra(pExtra, true);
}


// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 F0x00521BE0 XB1.2.1 ? PC1.2 F0x00521E10 PC1.1 F0x004431B0 PC1.0 F0x004432E0 XB1.0 ?.
template <> inline void NiTArray<TESObjectREFR*>::Compact()
{
    if (m_usESize == m_usSize)
        return;

    if (m_usESize)
    {
        UInt16 i;
        UInt32 j;
        for (i = 0, j = 0; i < m_usSize; i++)
        {
            if (m_pBase[i])
            {
                if (m_pBase[(UInt16)j] != m_pBase[i])
                    m_pBase[(UInt16)j] = m_pBase[i];
                j++;
            }
        }
    }

    TESObjectREFR** pSaveBase = m_pBase;
    m_usMaxSize = m_usSize = m_usESize;
    if (m_usMaxSize > 0)
    {
        m_pBase = new TESObjectREFR*[m_usMaxSize];
        for (UInt16 i = 0; i < m_usSize; i++)
            m_pBase[i] = pSaveBase[i];
    }
    else
        m_pBase = 0;
    delete[] pSaveBase;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CD3B0 XB1.2.1 0x82200DE0 PC1.2 0x004CD400 PC1.1 0x004C6710 PC1.0 0x004C6760 XB1.0 ?.
void TESObjectCELL::SaveReferences(TESFile* apFile)
{
    NiTArray<TESObjectREFR*> saverefs;
    saverefs.SetSize(0x32);
    saverefs.m_usGrowBy = 0x32;
    TESObjectCELL::CellRefObjectThreadLock.LockEnter(this);
    for (BSSimpleList<TESObjectREFR*>* plist = &listReferences; plist; )
    {
        if (plist->IsEmpty())
            break;
        TESObjectREFR* pref = plist->m_item;
        plist = plist->m_pkNext;
        bool bSave = true;
        bool bDeleted = (pref->GetFormFlags() >> 14) & 1;
        if (bDeleted)
            bSave = false;
        bool bFromFile = (pref->GetFormFlags() >> 5) & 1;
        if (bFromFile)
        {
            TESFile* pfile = pref->GetFile(0);
            if (pfile && !pfile->GetMaster())
                bSave = false;
        }
        if (apFile != pref->GetFile(-1))
        {
            bool bChanged = (pref->GetFormFlags() >> 1) & 1;
            if (!bChanged)
                bSave = false;
        }
        if ((GetInterior() || !pref->GetRefPersists() || (this->GetFormFlags() & 0x400)) && bSave)
            saverefs.AddFirstEmpty(pref);
    }
    TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
    saverefs.Compact();
    SInt32 isize = saverefs.GetEffectiveSize();
    for (SInt32 m = 0; m < isize; m++)
    {
        TESObjectREFR* pCurrent = saverefs.m_pBase[m];
        for (SInt32 n = m + 1; n < isize; n++)
        {
            TESObjectREFR* pref2 = saverefs.m_pBase[n];
            if (pref2->SavesBefore(pCurrent))
            {
                saverefs.SetAt(m, pref2);
                saverefs.SetAt(n, pCurrent);
                pCurrent = pref2;
            }
        }
    }
    for (SInt32 m = 0; m < isize; m++)
    {
        TESObjectREFR* pref = saverefs.m_pBase[m];
        if (pref)
            pref->TESForm::Save(apFile);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D1340 XB1.2.1 0x8220ABD0 PC1.2 0x004D1390 PC1.1 0x004C8D50 PC1.0 0x004C8E20 XB1.0 ?.
bool TESObjectCELL::LoadTempDataFromFile(TESFile* apFile)
{
    if (!apFile)
        return false;
    if (!apFile->GetMaster())
        return true;
    FORM* pFORM = apFile->GetFormData();
    if (pFORM->form == formEnumString[48].iFormString)
    {
        if (apFile->GetFormData()->iFormID != iFormID)
        {
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 7400);
            return false;
        }
        apFile->NextForm(true);
        pFORM = apFile->GetFormData();
        if (!IsFormCellChild(pFORM))
            return true;
        if (pFORM->form != formEnumString[2].iFormString || pFORM->iFormID != 6)
        {
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 7419);
            return false;
        }
        apFile->NextForm(true);
        pFORM = apFile->GetFormData();
        if (pFORM->form != formEnumString[2].iFormString)
        {
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 7431);
            return false;
        }
        if (pFORM->iFormID == 8)
        {
            apFile->NextGroup();
            pFORM = apFile->GetFormData();
            if (!IsFormCellChild(pFORM))
                return true;
        }
    }
    if (pFORM->form != formEnumString[2].iFormString)
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 7455);
        return false;
    }
    UInt32 uiGroupType = pFORM->iFormID;
    if (uiGroupType != 9 && uiGroupType != 10)
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 7463);
        return false;
    }
    FORM* pCurrent = apFile->NextForm(true) ? apFile->GetFormData() : 0;
    pLastLoadedCell = this;
    pDataHandler->SetSaveLoad(1);
    if (pCurrent && pCurrent->form == formEnumString[2].iFormString && pCurrent->iFormID == 9)
        pCurrent = apFile->NextForm(true) ? apFile->GetFormData() : 0;
    TLS_BYTE(0x186) = 1;
    bool bretval = true;
    while (pCurrent)
    {
        UInt8 ucType = TESForm::GetFormTypeFromFormString(pCurrent->form);
        if (!IsFormTypeCellChild(ucType))
            break;
        UInt32 iid = apFile->GetFormData()->iFormID;
        TESForm* pcurrform = TESForm::GetFormByNumericID(iid);
        bool bmovedReference = pSaveLoadGame->HasReferenceMoved(this, dynamic_cast<TESObjectREFR*>(pcurrform), iid);
        if (!pcurrform && !bmovedReference && !pDataHandler->ConstructObject(apFile, false))
            bretval = false;
        pCurrent = apFile->NextForm(true) ? apFile->GetFormData() : 0;
        if (pCurrent && pCurrent->form == formEnumString[2].iFormString && pCurrent->iFormID == 9 && pCurrent->flags == this->GetFormID())
            pCurrent = apFile->NextForm(true) ? apFile->GetFormData() : 0;
    }
    TLS_BYTE(0x186) = 0;
    pLastLoadedCell = 0;
    pDataHandler->SetSaveLoad(0);
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D35D0 XB1.2.1 0x82204458 PC1.2 0x004D3640 PC1.1 0x004CA850 PC1.0 0x004CA9B0 XB1.0 ?.
void TESObjectCELL::AddReference(TESObjectREFR* apRef)
{
    if (!apRef || !apRef->GetObjectReference())
        return;
    if (GetFormFlags() & 0x400)
    {
        CellRefLockEnter();
        listReferences.AddHead(apRef);
        CellRefLockLeave();
        apRef->GetExtra()->SetPersistentCell(this);
        TESWorldSpace* pWorldSpace = GetWorldSpace();
        if (pWorldSpace)
            pWorldSpace->AddToPersistentRefData(apRef);
        if (!pDataHandler->GetSaveLoad())
            SetAltered(true);
        return;
    }
    TESObjectCELL* pOldParent = apRef->GetParentCell();
    if (pOldParent)
        pOldParent->RemoveReference(apRef);
    CellRefLockEnter();
    this->listReferences.AddHead(apRef);
    apRef->SetParentCell(this);
    CellRefLockLeave();
    if (!apRef->GetDisabled() && apRef->Get3D())
    {
        MobileObject* pMob = dynamic_cast<MobileObject*>(apRef);
        if (!pMob)
            apRef->InitHavok();
    }
    if (!apRef->GetTemporary() && !apRef->GetRefPersists() && !pDataHandler->GetSaveLoad())
        SetAltered(true);
    if (!pDataHandler->GetSaveLoad() && !apRef->GetTemporary() && !apRef->GetDisabled())
    {
    NiNode* p3D = (NiNode*)apRef->Get3D();
    if (tes->IsCellLoaded(this, false))
    {
        bool bload = false;
        if (p3D)
        {
            AttachReference3DToQuad(apRef);
            Animation* panim = apRef->GetAnimation();
            if (panim)
                panim->UpdateMovement(apRef);
            else
                p3D->Update(0.0f, false);
        }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        else if (apRef->GetObjectReference() && apRef->GetObjectReference()->GetFormType() == TREE_ID)
        {
            apRef->Load3D();
            AttachReference3DToQuad(apRef);
            if (apRef->Get3D())
                apRef->Get3D()->Update(0.0f, false);
        }
#endif
        else
        {
            Actor* pactor = dynamic_cast<Actor*>(apRef);
            if (!pactor || GetAttached() || cCellState == 5)
                bload = true;
            if ((!apRef->IsActor() || !pPlayer->IsSleepingorResting()) && bload)
            {
                if (apRef->IsActor() && (!pSaveLoadGame->GetLoading() || pSaveLoadGame->GetPositioning()))
                    static_cast<Actor*>(apRef)->MovetoHigh();
                pModelLoader->QueueReference(apRef, tes->GetCellPriority(this, 0));
                apRef->AddLight(false);
                return;
            }
        }
        if (apRef->IsActor())
            g_processManager.AddActorToTempChangeList((MobileObject*)apRef);
    }
    else
    {
        if (apRef->IsActor() && !pPlayer->IsSleepingorResting()
            && !pSaveLoadGame->GetTemporarilyMovingRef())
            apRef->Set3D(0);
    }
    }
    apRef->AddLight(false);
}

// Moves the items in a cell owned by a merchant into its container changes.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CB2B0 XB1.2.1 0x82205318 PC1.2 0x004CB2D0 PC1.1 0x004C3210 PC1.0 0x004C3200 XB1.0 ?.
void TESObjectCELL::FillBarterContainer(TESObjectREFR* apActor, InventoryChanges* apBarterContainer)
{
    if (!apBarterContainer || !apActor)
        return;
    TESObjectREFR* pmerchant = apActor->GetExtra()->GetMerchantContainer();
    CellRefLockEnter();
    for (BSSimpleList<TESObjectREFR*>* pRefList = &listReferences; pRefList; pRefList = pRefList->m_pkNext)
    {
        if (!pRefList->GetItem())
            break;
        TESObjectREFR* pref = pRefList->m_item;
        if (pref->GetDisabled() || pref->GetDelete())
            continue;
        if (!pref->IsAnOwner((Actor*)apActor, false) || pref == pmerchant)
            continue;
        switch (pref->GetObjectReference()->GetFormType())
        {
        case APPA_ID: case ARMO_ID: case BOOK_ID: case CLOT_ID:
        case INGR_ID: case LIGH_ID: case MISC_ID:
        case WEAP_ID: case AMMO_ID:
        case SLGM_ID: case KEYM_ID: case ALCH_ID:
        {
            ItemChange* pitem = new ItemChange(pref->GetObjectReference(), 0);
            if (!pitem->pExtraObjectList)
                pitem->pExtraObjectList = new BSSimpleList<ExtraDataList*>();
            ExtraDataList* pExtra = new ExtraDataList();
            pExtra->DuplicateExtraListForContainer(pref->GetExtra());
            pExtra->SetOriginalReferenceExtra(pref);
            pExtra->RemoveOwnership();
            pitem->pExtraObjectList->AddHead(pExtra);
            pitem->SetCountDelta(pref->GetExtra()->GetCount());
            apBarterContainer->AddChangeItem(pitem, true);
            break;
        }
        case CONT_ID:
        {
            InventoryChanges* pActorlist = pref->GetExtra()->GetContainerChanges();
            pActorlist->CreateCopyofList(apBarterContainer, pref, false);
        }

            break;
        }
    }
    CellRefLockLeave();
}

// Picks the position and rotation a cell is entered at: a heading marker, a marker,
// a door destination, a type 0x1C object or any reference, raised above the land.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CEE90 XB1.2.1 0x82206660 PC1.2 0x004CEEE0 PC1.1 0x004C3C60 PC1.0 0x004C3C50 XB1.0 ?.
void TESObjectCELL::DetermineCOCPlacement(NiPoint3& aOutPos, NiPoint3& aOutRot)
{
    TESObjectCELL::CellRefLockEnter();
    TESObjectREFR* pXref = 0;
    TESObjectREFR* pXHeadref = 0;
    TESObjectREFR* pSTATref = 0;
    TESObjectREFR* plastref = 0;
    bool bfoundteleport = false;
    for (BSSimpleList<TESObjectREFR*>* plist = &listReferences; plist && !plist->IsEmpty(); plist = plist->m_pkNext)
    {
        TESObjectREFR* ptestref = plist->m_item;
        if (ptestref->GetDelete())
            continue;
        if (!pXref && ptestref->GetObjectReference() == pXMarker
            && (GetInterior() || IsPointInCellExterior(*((NiPoint3*)&ptestref->GetLocationOnReference()))))
            pXref = ptestref;
        if (!pXHeadref && ptestref->GetObjectReference() == pXMarkerHeading
            && (GetInterior() || IsPointInCellExterior(*((NiPoint3*)&ptestref->GetLocationOnReference()))))
            pXHeadref = ptestref;
        if (!bfoundteleport)
        {
            DoorTeleportData* ptel = ptestref->GetTeleport();
            if (ptel && ptel->GetLinkedDoor())
            {
                ptel = ptel->GetLinkedDoor()->GetTeleport();
#if OBLIVION_VERSION < OBLIVION_1_1_425
                if (!ptel)
                    BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESObjectCELL.cpp", 5151);
                else
#else
                if (ptel)
#endif
                {
                    NiPoint3 telpos = ptel->GetTeleportPosition();
                    if (GetInterior() || IsPointInCellExterior(telpos))
                    {
                        aOutPos = telpos;
                        aOutRot = ptel->GetTeleportRotation();
                        bfoundteleport = true;
                    }
                }
            }
        }
        if (!pSTATref && ptestref->GetObjectReference()->GetFormType() == STAT_ID
            && (GetInterior() || IsPointInCellExterior(*((NiPoint3*)&ptestref->GetLocationOnReference()))))
            pSTATref = ptestref;
        if (GetInterior() || IsPointInCellExterior(*((NiPoint3*)&ptestref->GetLocationOnReference())))
            plastref = ptestref;
    }
    CellRefLockLeave();
    if (pXHeadref)
    {
        aOutPos = pXHeadref->GetLocationOnReference();
        aOutRot = pXHeadref->GetData()->Angle;
    }
    else if (pXref)
    {
        aOutPos = pXref->GetLocationOnReference();
        aOutRot = pXref->GetData()->Angle;
    }
    else if (!bfoundteleport)
    {
        if (pSTATref)
        {
            aOutPos = pSTATref->GetLocationOnReference();
            aOutRot = pSTATref->GetData()->Angle;
        }
        else if (plastref)
        {
            aOutPos = plastref->GetLocationOnReference();
            aOutRot = plastref->GetData()->Angle;
        }
    }
    if (GetInterior())
        return;
    TESObjectLAND* pland = GetLand();
    if (pland)
    {
        float flandheight = 0.0f;
        pland->GetLandHeight(aOutPos, flandheight);
        float fwaterheight = GetWaterHeight();
        if (flandheight < fwaterheight)
            flandheight = fwaterheight;
        if (flandheight > aOutPos.z)
            aOutPos.z = flandheight;
    }
}

// Respawns the references of a cell once its detach time has passed.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CFAF0 XB1.2.1 0x82208938 PC1.2 0x004CFB40 PC1.1 0x004C7E80 PC1.0 0x004C7F50 XB1.0 ?.
void TESObjectCELL::HandleExpiredReferences()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: nothing respawns while a save game is loading.
    if (pSaveLoadGame->GetSaveGameLoading())
        return;
#endif
    UInt32 idetachtime = ExtraData.GetDetachTime();
    if (!idetachtime)
        return;
    bool bforced = false;
    bool bRespawn = true;
    if (idetachtime == 0xFFFFFFFF)
        bforced = true;
    else
    {
        UInt32 itime = appCalendar.GetDaysPassed() * 24;
        itime += (UInt32)appCalendar.GetHour();
        if (itime - idetachtime <= TESObjectCELL::iHoursToRespawnCell.uValue.u)
            bRespawn = false;
    }
    if (bRespawn)
    {
        ClearLeveledCreatures();
        TESObjectCELL::CellRefObjectThreadLock.LockEnter(this);
        BSSimpleList<TESObjectREFR*>* plist = &listReferences;
        while (plist && !(plist->m_pkNext == 0 && plist->m_item == 0))
        {
            TESObjectREFR* pref = plist->m_item;
            if (bforced && pDataHandler->IsFormIDCreated(pref->GetFormID()))
            {
                if (!pref->GetQuestObject() && !pref->HasQuestObject())
                    pref->SetDelete(true);
                plist = plist->m_pkNext;
                continue;
            }
            Actor* pactor = dynamic_cast<Actor*>(pref);
            if (pactor)
            {
                if (pactor->GetRespawn())
                {
                    pactor->Resurrect(true, false, false);
                    BSSimpleList<TESObjectREFR*>* pdroplist = pactor->GetExtra()->GetDroppedItemList();
                    while (pdroplist && !pdroplist->IsEmpty())
                    {
                        TESObjectREFR* pdropref = pdroplist->m_item;
                        pdropref->GetExtra()->SetItemDropper(0);
                        if (!pdropref->GetQuestObject())
                            pdropref->MarkAsDeleted();
                        pdroplist->RemoveHead();
                    }
                    if (pdroplist)
                        pactor->GetExtra()->RemoveDroppedItemList();
                    NiPoint3 startpos = pactor->GetStartingLocation();
                    if (pactor->GetEditorLocationInteriorCell() == this
                        || (pactor->GetEditorLocationWorld() == GetWorldSpace() && IsPointInCellExterior(startpos)))
                    {
                        pactor->SetLocationOnReference(startpos);
                        pactor->SetAngleOnReference(pactor->GetStartingAngle());
                    }
                }
                else if (pactor->IsDead(false))
                {
                    if (!pactor->GetQuestObject() && !pactor->HasQuestObject())
                        pactor->MarkAsDeleted();
                    BSSimpleList<TESObjectREFR*>* pdroplist = pactor->GetExtra()->GetDroppedItemList();
                    while (pdroplist && !pdroplist->IsEmpty())
                    {
                        TESObjectREFR* pdropref = pdroplist->m_item;
                        pdropref->GetExtra()->SetItemDropper(0);
                        if (!pdropref->GetQuestObject())
                            pdropref->MarkAsDeleted();
                        pdroplist->RemoveHead();
                    }
                    if (pdroplist)
                        pactor->GetExtra()->RemoveDroppedItemList();
                }
            }
            else
            {
                switch (pref->GetObjectReference()->GetFormType())
                {
                case INGR_ID:
                    if (((UInt8)(pref->GetFormFlags() >> 5) & 1) && !pref->TESForm::GetQuestObject() && !pref->GetQuestObject())
                    {
                        IngredientItem* pingr = dynamic_cast<IngredientItem*>(pref->GetObjectReference());
                        if (pingr && pingr->IsFood())
                            pref->SetDelete(false);
                    }
                    break;
                case CONT_ID:
                    if (pref->GetRespawn())
                    {
                        pref->ResetInventory(false);
                        if (pref->GetExtra()->GetContainerChanges() && !pref->GetExtra()->GetContainerChanges()->IsEmpty())
                            pref->Lock();
                    }
                    break;
                case FLOR_ID:
                    pref->SetEmpty(false);
                    break;
                }
                UInt32 iflags = pSaveLoadGame->GetChangeFlags(pref, 0);
                if ((iflags & 8) && !(iflags & 6))
                {
                    pSaveLoadGame->RemoveChange(pref, 0x80000008);
                    pSaveLoadGame->ResetReferencePosition(pref, false);
                }
            }
            Script::InitActionList(pref, pref->GetExtra());
            Script::SetActionFlag(pref, pref->GetExtra(), 0x80000000);
            plist = plist->m_pkNext;
        }
        TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
    }
    pSaveLoadGame->GetLoading();
    ExtraData.SetDetachTime(0);
    RemoveChange(CHANGEFLAG_CELL_EXTERIOR_SHORT | CHANGEFLAG_CELL_EXTERIOR_CHAR | CHANGE_CELL_DETACHTIME);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D3B10 XB1.2.1 0x82206AC0 PC1.2 0x004D3B80 PC1.1 0x004CB000 PC1.0 0x004CB150 XB1.0 ?.
void TESObjectCELL::AddDecal(NiPoint3 apOrigin, NiPoint3 apDirection, const char* apTextureFile, TESObjectREFR* apObjRefr, SInt32 aiIndex, NiNode* apClone)
{
    float frotation = RandomFloat(6.2831854820251465f);
    float fSize = RandomFloat(4.0f);
    UInt8 ucSize = (UInt8)(SInt32)(float)floor(fSize);
    if (apObjRefr)
    {
        NiNode* p3D = (NiNode*)apObjRefr->Get3D();
        if (!p3D)
            return;
        NiNode* pnode = p3D->IsNode();
        if (!pnode)
            return;
        AddDecal(apOrigin, apDirection, apTextureFile, pnode, aiIndex, apClone, frotation, ucSize);
        return;
    }
    apDirection.Unitize();
    if (!pDecalCaster)
        pDecalCaster = new DecalCaster(32.0f, 0);
    pDecalCaster->SetCollision(L_BIPED, false);
    bhkWorld* pWorld;
    if (GetInterior())
        pWorld = ExtraData.GetBHKWorld();
    else
        pWorld = spExteriorWorld;
    pDecalCaster->Add(pWorld);
    UInt32 icount;
    {
        NiPoint3 pDestination = apDirection * 80.0f + apOrigin;
        icount = pDecalCaster->Pick(apOrigin, pDestination, 32.0f);
    }
    if (!icount)
    {
        NiPoint3 dir = -NiPoint3::UNIT_Z * 2.0f + apDirection;
        dir.Unitize();
        apDirection = dir;
        NiPoint3 pDestination = dir * 80.0f + apOrigin;
        icount = pDecalCaster->Pick(apOrigin, pDestination, 32.0f);
    }
    NiTPointerList<NiAVObject*> listavobj;
    for (SInt32 i = 0; i < (SInt32)icount; i++)
    {
        NiAVObject* pavobject = pDecalCaster->GetAVObject(i);
        if (!listavobj.FindPos(pavobject))
        {
            AddDecal(apOrigin, apDirection, apTextureFile, pavobject, aiIndex, apClone, frotation, ucSize);
            listavobj.AddTail(pavobject);
        }
    }
    listavobj.RemoveAll();
    NiAVObject* pland = tes->GetLandGeometry(apOrigin);
    if (pland)
    {
        AddDecal(apOrigin, apDirection, apTextureFile, pland, aiIndex, apClone, frotation, ucSize);
        NiAVObject* psecondaryland;
        {
            NiPoint3 pDest = apDirection * 128.0f + apOrigin;
            psecondaryland = tes->GetLandGeometry(pDest);
        }
        if (pland != psecondaryland)
            AddDecal(apOrigin, apDirection, apTextureFile, psecondaryland, aiIndex, apClone, frotation, ucSize);
    }
    pDecalCaster->Remove();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CC1A0 XB1.2.1 0x8220A4E0 PC1.2 0x004CC1C0 PC1.1 0x004C4A60 PC1.0 0x004C4B00 XB1.0 ?.
float TESObjectCELL::GetScaleBasedOnLocation(TESRegionPoint* apTest, REGION_DATA_ID aID, TESRegionObjectBase* apObjectBase)
{
    TESRegionList* pRegions = GetRegionList(true);
    BSSimpleList<TESRegion*>* pcurrent = pRegions;
    if (GetInterior() || !pcurrent)
        return 0.0f;
    SInt32 icurrentOverride = -1;
    float ftemp;
    float fcurrentScale = FLT_MAX;
    while (pcurrent && pcurrent->GetItem())
    {
        if (pcurrent->m_item->GetDelete())
        {
            pcurrent = pcurrent->m_pkNext;
            continue;
        }
        float fscaleRegion = 0.0f;
        TESRegionData* pdata = pcurrent->m_item->GetRegionDataList()->Find(aID);
        if (!pdata || !pdata->Validate())
        {
            pcurrent = pcurrent->m_pkNext;
            continue;
        }
        if (pdata->GetOverride())
        {
            if (pdata->GetPriority() <= icurrentOverride)
            {
                pcurrent = pcurrent->m_pkNext;
                continue;
            }
        }
        else if (icurrentOverride >= 0)
        {
            pcurrent = pcurrent->m_pkNext;
            continue;
        }
        BSSimpleList<TESRegionPointList*>* pcurrentRPL;
        for (pcurrentRPL = pcurrent->m_item->GetRegionPointLists(); pcurrentRPL; pcurrentRPL = pcurrentRPL->m_pkNext)
        {
            if (!pcurrentRPL->GetItem())
                break;
            TESRegionPointList* pList = pcurrentRPL->m_item;
            if (fscaleRegion > 0.0f)
                break;
            ftemp = pList->GetScaleBasedOnLocation(apTest, (float)pList->GetDistanceInsideAtMax());
            if (ftemp > 1.0f)
                ftemp = 1.0f;
            if (!(fscaleRegion > ftemp))
                fscaleRegion = ftemp;
        }
        if (fscaleRegion <= 0.0f)
        {
            pcurrent = pcurrent->m_pkNext;
            continue;
        }
        if (pdata->GetOverride())
        {
            fcurrentScale = FLT_MAX;
            icurrentOverride = pdata->GetPriority();
        }
        if (pdata->GetID() == REGION_DATA_OBJECTS_ID && apObjectBase && apObjectBase->GetObject() && !apObjectBase->GetID())
        {
            TESRegionDataObjects* pdataObjects = pDataHandler->GetRegionDataManager()->IsRegionDataObjects(pdata);
            if (!pdataObjects->GetObjectList()->IsInListTOL((TESRegionObject*)apObjectBase, true, false))
            {
                pcurrent = pcurrent->m_pkNext;
                continue;
            }
        }
        else if (pdata->GetID() == REGION_DATA_GRASS_ID && apObjectBase && apObjectBase->GetObject() && apObjectBase->GetID() == REGION_DATA_GENERAL_ID)
        {
            TESRegionDataGrass* pdataGrass = pDataHandler->GetRegionDataManager()->IsRegionDataGrass(pdata);
            SInt32 iParent = ((TESRegionGrassObject*)apObjectBase)->GetParentTexture() ? ((TESForm*)((TESRegionGrassObject*)apObjectBase)->GetParentTexture())->GetFormID() : -1;
            if (!pdataGrass->GetObjectList()->Find(apObjectBase->GetObject()->GetFormID(), iParent))
            {
                pcurrent = pcurrent->m_pkNext;
                continue;
            }
        }
        for (; pcurrentRPL; pcurrentRPL = pcurrentRPL->m_pkNext)
        {
            if (!pcurrentRPL->GetItem())
                break;
            TESRegionPointList* pList = pcurrentRPL->m_item;
            ftemp = pList->GetScaleBasedOnLocation(apTest, (float)pList->GetDistanceInsideAtMax());
            if (ftemp > 1.0f)
                ftemp = 1.0f;
            if (!(fscaleRegion > ftemp))
                fscaleRegion = ftemp;
        }
        fcurrentScale = (fcurrentScale < fscaleRegion) ? fcurrentScale : fscaleRegion;
        pcurrent = pcurrent->m_pkNext;
    }
    if (fcurrentScale < 0.0f)
        fcurrentScale = 0.0f;
    if (fcurrentScale > 1.0f)
        fcurrentScale = 0.0f;
    return fcurrentScale;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESObjectCELL::SendRefIDToResetInSave(TESObjectREFR* apRef)
{
    UInt32 uiFlags = pSaveLoadGame->GetChangeFlags(apRef, 0);
    if ((uiFlags & 8) && !(uiFlags & 6))
    {
        pSaveLoadGame->RemoveChange(apRef, 0x80000008);
        pSaveLoadGame->ResetReferencePosition(apRef, false);
    }
}

// Counts how many of the four fog of war squares at and after a point of the player's cell are seen, looking
// into the next blocks or cells past the last square. An exterior cell flagged fully seen counts as seen.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D2D00 XB1.2.1 0x8220F390 PC1.2 0x004D2D50 PC1.1 0x004C5FF0 PC1.0 0x004C6090 XB1.0 ?.
SInt32 TESObjectCELL::GetSeenValue(const NiPoint3& aCoord)
{
    SInt32 iretval = 0;
    TESObjectCELL* pcell = pPlayer->GetParentCell();
    if (pcell)
    {
        if (pcell->GetInterior())
        {
            SInt32 isectx = (FastFloatToInt(aCoord.x) - 0x800) >> 12;
            SInt32 isecty = (FastFloatToInt(aCoord.y) - 0x800) >> 12;
            SInt32 iposx = 0;
            SInt32 iposy = 0;
            SeenData::GetPosForCoord(aCoord, true, iposx, iposy);
            IntSeenData* pData = pcell->GetIntSeenSection(isectx, isecty, false);
            if (pData && pData->IsSeenBitTrue(iposx, iposy))
                iretval = 1;
            IntSeenData* pDataY = 0;
            bool bnorth = false;
            if (iposy == 15)
            {
                bnorth = true;
                pDataY = pcell->GetIntSeenSection(isectx, isecty + 1, false);
                if (pDataY && pDataY->IsSeenBitTrue(iposx, 0))
                    iretval++;
            }
            else if (pData && pData->IsSeenBitTrue(iposx, iposy + 1))
                iretval++;
            IntSeenData* pDataX = 0;
            bool beast = false;
            if (iposx == 15)
            {
                beast = true;
                pDataX = pcell->GetIntSeenSection(isectx + 1, isecty, false);
                if (pDataX && pDataX->IsSeenBitTrue(0, iposy))
                    iretval++;
            }
            else if (pData && pData->IsSeenBitTrue(iposx + 1, iposy))
                iretval++;
            if (bnorth)
            {
                if (beast)
                {
                    IntSeenData* pDataXY = pcell->GetIntSeenSection(isectx + 1, isecty + 1, false);
                    if (pDataXY && pDataXY->IsSeenBitTrue(0, 0))
                        iretval++;
                }
                else if (pDataY && pDataY->IsSeenBitTrue(iposx + 1, 0))
                    iretval++;
            }
            else if (beast)
            {
                if (pDataX && pDataX->IsSeenBitTrue(0, iposy + 1))
                    iretval++;
            }
            else if (pData && pData->IsSeenBitTrue(iposx + 1, iposy + 1))
                iretval++;
        }
        else
        {
            TESWorldSpace* pWorld = pcell->pWorldSpace;
            if (pWorld)
            {
                SInt32 isectx = FastFloatToInt(aCoord.x) >> 12;
                SInt32 isecty = FastFloatToInt(aCoord.y) >> 12;
                SInt32 iposx = 0;
                SInt32 iposy = 0;
                SeenData::GetPosForCoord(aCoord, false, iposx, iposy);
                TESObjectCELL* pcenterCell = pWorld->GetCellFromCellCoord(isectx, isecty);
                SeenData* pseen = pcenterCell ? pcenterCell->ExtraData.GetSeenData() : 0;
                if (pcenterCell && ((pseen && pseen->IsSeenBitTrue(iposx, iposy)) || pcenterCell->GetFullySeen()))
                    iretval = 1;
                SeenData* pnorthseen = 0;
                TESObjectCELL* pnorthCell = 0;
                bool bnorth = false;
                if (iposy == 15)
                {
                    bnorth = true;
                    pnorthCell = pWorld->GetCellFromCellCoord(isectx, isecty + 1);
                    pnorthseen = pnorthCell ? pnorthCell->ExtraData.GetSeenData() : 0;
                    if ((pnorthseen && pnorthseen->IsSeenBitTrue(iposx, 0)) || (pnorthCell && pnorthCell->GetFullySeen()))
                        iretval++;
                }
                else if ((pseen && pseen->IsSeenBitTrue(iposx, iposy + 1)) || (pcenterCell && pcenterCell->GetFullySeen()))
                    iretval++;
                SeenData* peastseen = 0;
                TESObjectCELL* peastCell = 0;
                bool beast = false;
                if (iposx == 15)
                {
                    beast = true;
                    peastCell = pWorld->GetCellFromCellCoord(isectx + 1, isecty);
                    peastseen = peastCell ? peastCell->ExtraData.GetSeenData() : 0;
                    if ((peastseen && peastseen->IsSeenBitTrue(0, iposy)) || (peastCell && peastCell->GetFullySeen()))
                        iretval++;
                }
                else if ((pseen && pseen->IsSeenBitTrue(iposx + 1, iposy)) || (pcenterCell && pcenterCell->GetFullySeen()))
                    iretval++;
                if (bnorth)
                {
                    if (beast)
                    {
                        TESObjectCELL* pCellXY = pWorld->GetCellFromCellCoord(isectx + 1, isecty + 1);
                        if (pCellXY)
                        {
                            SeenData* pnortheastseen = pCellXY->ExtraData.GetSeenData();
                            if ((pnortheastseen && pnortheastseen->IsSeenBitTrue(0, 0)) || pCellXY->GetFullySeen())
                                iretval++;
                        }
                    }
                    else if ((pnorthseen && pnorthseen->IsSeenBitTrue(iposx + 1, 0)) || (pnorthCell && pnorthCell->GetFullySeen()))
                        iretval++;
                }
                else if (beast)
                {
                    if ((peastseen && peastseen->IsSeenBitTrue(0, iposy + 1)) || (peastCell && peastCell->GetFullySeen()))
                        iretval++;
                }
                else if ((pseen && pseen->IsSeenBitTrue(iposx + 1, iposy + 1)) || (pcenterCell && pcenterCell->GetFullySeen()))
                    iretval++;
            }
        }
    }
    return iretval;
}

void NiDrawScene(NiCamera* pkCamera, NiAVObject* pkScene, NiCullingProcess& kCuller, NiVisibleArray* pkVisibleSet);
class ShadowSceneNode;

// Renders the scene from a map camera into a 256x256 target; with the HDR path also renders a second pass
// without trees and water and runs the map shader over both.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004D0190 XB1.2.1 0x822091A0 PC1.2 0x004D01E0 PC1.1 0x004C4540 PC1.0 0x004C45E0 XB1.0 ?.
NiPointer<BSRenderedTexture> TESObjectCELL::TakeLocalMapPicture(NiCamera* apCamera)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);
    WorldSnap::Clear();
    SpeedTreeShader::PublishWindMatrices();
    SpeedTreeLeafShader::PublishWindTimers();
    STLSPData::PublishAllLeafMaps();
#endif
    SetDeviceThreadMode(3);
    bool bHDR;
    if (g_bUseLocalMapShader && BSShaderManager::bImageSpaceEffects && BSShaderManager::eShaderLevel >= 2)
        bHDR = true;
    else
        bHDR = false;
    NiPointer<BSRenderedTexture> spTexture;
    NiPointer<BSRenderedTexture> spResult;
    NiPointer<BSRenderedTexture> spDepth;
    if (bHDR)
    {
        spTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, 0x100, 0, 0, 0);
        spDepth = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, 0x100, 0, 0, 0);
        spResult = BSShaderManager::pTextureManager->CreateRenderedTexture((NiD3DRenderer*)BSShaderManager::pRenderer, 0x100, 0, 0, 4);
    }
    else
    {
        spTexture = BSShaderManager::pTextureManager->CreateRenderedTexture((NiD3DRenderer*)BSShaderManager::pRenderer, 0x100, 0, 0, 0);
    }
    if (spTexture && (!bHDR || (spResult && spDepth)))
    {
        NiColorA oldColor(0.0f, 0.0f, 0.0f, 0.0f);
        BSShaderManager::pRenderer->GetBackgroundColor(oldColor);
        if (bHDR)
            BSShaderManager::pRenderer->SetBackgroundColor(NiColorA(0.9019f, 0.8314f, 0.72166f, 1.0f));
        else
            BSShaderManager::pRenderer->SetBackgroundColor(NiColorA(0.0f, 0.0f, 0.0f, 1.0f));
        ShadowSceneNode* pScene = BSShaderManager::GetShadowSceneNode(0);
        NiCullingProcess kCuller(0);
        UInt8 ucSaved = pScene->bDisableLightUpdate;
        pScene->bDisableLightUpdate = 1;
        BSShaderManager::GetAccumulator()->bRenderEffects = false;
        bool bPushed = false;
        if (!NiRenderer::GetRenderer()->GetFrameState() && !NiRenderer::GetRenderer()->GetOffScreenFrameState())
        {
            BSRenderedTexture::StartOffscreen(0, 0);
            bPushed = true;
        }
        PushRenderTargetGroup(spTexture->GetRenderTargetGroup(), 7);
        bool bOld = BSShaderManager::bLiteBrite;
        BSShaderManager::bLiteBrite = true;
        NiDrawScene(apCamera, (NiAVObject*)pScene, kCuller, 0);
        BSShaderManager::bLiteBrite = bOld;
        PopRenderTargetGroups();
        if (bHDR)
        {
            NiNode* pWater = TESWaterSystem::GetWaterRoot();
            bool bWater = false;
            if (pWater)
            {
                bWater = pWater->GetAppCulled();
                pWater->SetAppCulled(true);
            }
            bool bTrees = BSTreeManager::bEnableTrees.uValue.b && BSTreeManager::GetInstance(true)->bShowTrees;
            BSTreeManager::GetInstance(true)->bShowTrees = false;
            UInt16 usMode = (UInt16)BSShaderManager::usRenderMode;
            BSShaderManager::SetRenderMode(6);
            PushRenderTargetGroup(spDepth ? spDepth->GetRenderTargetGroup() : 0, 7);
            NiDrawScene(apCamera, (NiAVObject*)pScene, kCuller, 0);
            PopRenderTargetGroups();
            BSShaderManager::SetRenderMode(usMode);
            BSTreeManager::GetInstance(true)->bShowTrees = bTrees;
            if (pWater)
            {
                pWater->SetAppCulled(bWater);
            }
            BSShaderManager::SDInfo* pEntry = BSShaderManager::GetSDInfo(0x18);
            MapShader* pShader;
            if (pEntry && (pShader = (MapShader*)(NiD3DShader*)pEntry->spShader) != 0 && (UInt8)pShader->IsActive())
            {
                pShader->SetTexture(spTexture->GetTexture());
                BSShaderManager::RenderImageSpaceEffect(pShader, (NiD3DRenderer*)BSShaderManager::pRenderer, spDepth, (BSRenderedTexture*)spResult);
            }
        }
        if (bPushed)
            BSRenderedTexture::StopOffscreen();
        pScene->bDisableLightUpdate = ucSaved;
        BSShaderManager::GetAccumulator()->bRenderEffects = true;
        BSShaderManager::pRenderer->SetBackgroundColor(oldColor);
    }
    if (bHDR)
    {
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spTexture);
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spDepth);
        SetDeviceThreadMode(2);
        return spResult;
    }
    SetDeviceThreadMode(2);
    return spTexture;
}

// Renders the local map texture of an exterior cell: an orthographic camera looks down on the cell from above its
// highest land, with the trees at full detail and the first two cell nodes, the sky, the water and the bolts
// hidden.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D06C0 XB1.2.1 0x822097B0 PC1.2 0x004D0710 PC1.1 0x004C82D0 PC1.0 0x004C83A0 XB1.0 ?.
NiPointer<BSRenderedTexture> TESObjectCELL::TakeExteriorLocalMapPicture()
{
    if (cCellFlags & 1)
        return 0;
    ShadowSceneNode* pScene = BSShaderManager::GetShadowSceneNode(0);
    NiMatrix3 kRotate;
    NiPoint3 kPos = NiPoint3::ZERO;
    kRotate.FromEulerAnglesXYZ(-1.5707964f, -1.5707964f, 1.5707964f);
    NiFrustum kFrustum(false);
    kFrustum.m_fNear = 100.0f;
    kFrustum.m_bOrtho = true;
    NiPoint2 kRange;
    kRange = GetLand()->GetMinMaxLandHeight();
    float fMin = kRange.x;
    float fMax = kRange.y;
    EXTERIOR_DATA* pCoords = GetExteriorData();
    kPos.x = (float)(((pCoords ? pCoords->iCellX : 0) << 12) + 0x880);
    pCoords = GetExteriorData();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    kPos.y = (float)(((pCoords ? pCoords->iCellY : 0) << 12) + 0x880) - 32.0f;
    kPos.z = fMax + 20000.0f;
#else
    kPos.y = (float)(((pCoords ? pCoords->iCellY : 0) << 12) + 0x880) - 32.0;
    kPos.z = fMax + 20000.0;
#endif
    kFrustum.m_fLeft = -2176.0f;
    kFrustum.m_fRight = 2176.0f;
    kFrustum.m_fTop = 2176.0f;
    kFrustum.m_fBottom = -2176.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    kFrustum.m_fFar = kPos.z - fMin + 10.0f;
#else
    kFrustum.m_fFar = kPos.z - fMin + 10.0;
#endif
    NiCamera* pCamera = new NiCamera;
    NiPointer<NiCamera> spcamera = pCamera;
    NiPointer<NiNode> spNode = new NiNode(0);
    spNode->AttachChild(pCamera, true);
    spNode->SetTranslate(kPos);
    pScene->AttachChild(spNode, true);
    pCamera->SetRotate(kRotate);
    pCamera->SetViewFrustum(kFrustum);
    spNode->Update(0.0f, true);
    pCamera->Update(0.0f, true);
    BSTreeManager::GetInstance(true)->m_bForceFullLOD = true;
    BSTreeManager::Update(pCamera, true);
    UpdateTrees();
    NiNode* pRoot = Get3D();
    NiAVObject* pFirst = pRoot ? pRoot->GetAt(0) : 0;
    bool bFirstHidden = false;
    if (pFirst)
    {
        bFirstHidden = pFirst->GetAppCulled();
        pFirst->SetAppCulled(true);
    }
    pRoot = Get3D();
    NiAVObject* pSecond = pRoot ? pRoot->GetAt(1) : 0;
    bool bSecondHidden = false;
    if (pSecond)
    {
        bSecondHidden = pSecond->GetAppCulled();
        pSecond->SetAppCulled(true);
    }
    NiNode* pSkyRoot = Sky::GetInstance()->GetRoot();
    bool bSkyHidden = false;
    if (pSkyRoot)
    {
        bSkyHidden = pSkyRoot->GetAppCulled();
        pSkyRoot->SetAppCulled(true);
    }
    NiNode* pWater = Main::spWeatherRoot;
    bool bWaterHidden = false;
    if (pSkyRoot)
    {
        bWaterHidden = pWater->GetAppCulled();
        pWater->SetAppCulled(true);
    }
    NiNode* pBolts = TESTerrainLODManager::pGrassNode;
    bool bBoltsHidden = false;
    if (g_bUseLocalMapShader && BSShaderManager::bImageSpaceEffects && BSShaderManager::eShaderLevel >= 2)
    {
        if (pBolts)
        {
            bBoltsHidden = pBolts->GetAppCulled();
            pBolts->SetAppCulled(true);
        }
    }
    bool bFade = BSFadeNode::bFadeEnabled;
    BSFadeNode::bFadeEnabled = false;
    NiPointer<BSRenderedTexture> sptexture = TakeLocalMapPicture(pCamera);
    BSFadeNode::bFadeEnabled = bFade;
    if (g_bUseLocalMapShader && BSShaderManager::bImageSpaceEffects && BSShaderManager::eShaderLevel >= 2)
    {
        if (pBolts)
            pBolts->SetAppCulled(bBoltsHidden);
    }
    if (pWater)
        pWater->SetAppCulled(bWaterHidden);
    if (pSkyRoot)
        pSkyRoot->SetAppCulled(bSkyHidden);
    if (pFirst)
        pFirst->SetAppCulled(bFirstHidden);
    if (pSecond)
        pSecond->SetAppCulled(bSecondHidden);
    BSTreeManager::Update(Main::spWorldRoot->GetCamera(), true);
    BSTreeManager::GetInstance(true)->m_bForceFullLOD = false;
    UpdateTrees();
    pScene->DetachChild(spNode);
    spNode = 0;
    spcamera = 0;
    return sptexture;
}

// Renders the local map texture of one 4096-unit block of an interior cell: an orthographic camera looks down on
// the block from above the cell's bound, rotated to the cell's north marker, with the first two cell nodes, the
// water and the fade nodes hidden.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D0C20 XB1.2.1 0x82209E30 PC1.2 0x004D0C70 PC1.1 0x004C8850 PC1.0 0x004C8920 XB1.0 ?.
NiPointer<BSRenderedTexture> TESObjectCELL::TakeInteriorLocalMapPicture(SInt32 aiSectionX, SInt32 aiSectionY)
{
    if (!GetInterior() || !(NiNode*)spCell3D)
        return 0;
    NiNode*pscene = BSShaderManager::GetShadowSceneNode(0);
    NiPoint3 campos = NiPoint3::ZERO;
    float fHalfPi;
    float fNegHalfPi = -NI_PI * 0.5;
    fHalfPi = NI_PI * 0.5;
    NiMatrix3 camrot;
    camrot.FromEulerAnglesXYZ(fNegHalfPi, fNegHalfPi, fHalfPi);
    NiFrustum frustum(false);
    frustum.m_fNear = 100.0f;
    frustum.m_bOrtho = true;
    NiNode* pCellNode = this->spCell3D;
    NiBound cellbound = pCellNode->GetWorldBound();
    float fLow = cellbound.m_kCenter.z - cellbound.m_fRadius;
    campos.x = (float)((aiSectionX << 12) + 0x1080);
    campos.y = (float)((aiSectionY << 12) + 0x1080);
    float fHigh = cellbound.m_kCenter.z + cellbound.m_fRadius;
    campos.z = fHigh + 20000.0;
    AdjustCoordForNorthRotation(campos, campos, false);
    frustum.m_fLeft = -2176.0f;
    frustum.m_fRight = 2176.0f;
    frustum.m_fTop = 2176.0f;
    frustum.m_fBottom = -2176.0f;
    frustum.m_fFar = campos.z - fLow + 10.0;
    NiCamera* pCamera = new NiCamera;
    NiPointer<NiCamera> spcamera = pCamera;
    NiPointer<NiNode> spcameraNode = new NiNode(0);
    spcameraNode->AttachChild(pCamera, true);
    spcameraNode->SetTranslate(campos);
    pscene->AttachChild(spcameraNode, true);
    TESObjectREFR* pMarker = GetFirstRefr(pNorthMarker, true);
    if (pMarker)
    {
        float fnorthrotate = pMarker->GetData()->Angle.z;
        if (fnorthrotate != 0.0f)
        {
            NiMatrix3 rotmat = NiMatrix3::IDENTITY;
            rotmat.MakeZRotation(fnorthrotate);
            camrot = rotmat * camrot;
        }
    }
    pCamera->SetRotate(camrot);
    pCamera->SetViewFrustum(frustum);
    spcameraNode->Update(0.0f, true);
    pCamera->Update(0.0f, true);
    bool bactorculled = false;
    bool bmarkerculled = false;
    NiNode* pRoot = Get3D();
    NiNode* pmarkernode = pRoot ? (NiNode*)pRoot->GetAt(0) : 0;
    if (pmarkernode)
    {
        bmarkerculled = pmarkernode->GetAppCulled();
        pmarkernode->SetAppCulled(true);
    }
    pRoot = Get3D();
    NiNode* pactornode = pRoot ? (NiNode*)pRoot->GetAt(1) : 0;
    if (pactornode)
    {
        bactorculled = pactornode->GetAppCulled();
        pactornode->SetAppCulled(true);
    }
    NiNode* pwaternode = (NiNode*)TESWaterSystem::GetWaterRoot();
    bool bwaterculled = false;
    if (pwaternode)
    {
        bwaterculled = pwaternode->GetAppCulled();
        pwaternode->SetAppCulled(true);
    }
    bool bfadeenabled = BSFadeNode::bFadeEnabled;
    BSFadeNode::bFadeEnabled = false;
    NiPointer<BSRenderedTexture> sptexture = TakeLocalMapPicture(pCamera);
    BSFadeNode::bFadeEnabled = bfadeenabled;
    if (pwaternode)
        pwaternode->SetAppCulled(bwaterculled);
    if (pmarkernode)
        pmarkernode->SetAppCulled(bmarkerculled);
    if (pactornode)
        pactornode->SetAppCulled(bactorculled);
    pscene->DetachChild(spcameraNode);
    spcameraNode = 0;
    spcamera = 0;
    return sptexture;
}

// Declarations of code that stayed in its original file.
class bhkWorldListener;

#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "Oblivion/AI/LowProcess.h"
#include "TESShared/TESForm.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#include "SpeedTree/SpeedTreeRT.h"

// GLOBAL PC1.2.1 0x00B35C00 XB1.2.1 0x82AF1424 PC1.2 0x00B35C00 PC1.1 0x00AF3400 PC1.0 0x00ADB180 XB1.0 ?. Name src: OR PDB
SInt32 TESObjectCELL::iNodeCullFlags;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESObjectCELL::SetFullySeen(bool abSeen)
{
    if (abSeen)
        cCellGameFlags |= 1;
    else
        cCellGameFlags &= ~1;
    AddChange(CHANGE_CELL_FLAGS);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESObjectCELL::GetTempPublic()
{
    return ((SInt8)cCellFlags & 0x40) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 TESObjectCELL::GetDataFog()
{
    INTERIOR_DATA* pdata = GetInteriorData(); return pdata ? pdata->iFog : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 TESObjectCELL::GetDataDirectional()
{
    INTERIOR_DATA* pdata = GetInteriorData(); return pdata ? pdata->iDirectional : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 TESObjectCELL::GetDataAmbient()
{
    INTERIOR_DATA* pdata = GetInteriorData(); return pdata ? pdata->iAmbient : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8220E9B8 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESObjectCELL::ClearSeenData()
{
    ExtraData.SetSeenData(0);
    cCellGameFlags &= ~1;
    RemoveChange(CHANGEFLAG_CELL_EXTERIOR_SHORT | CHANGEFLAG_CELL_EXTERIOR_CHAR | CHANGE_CELL_SEENDATA);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESObjectCELL::CellRefLockLeave()
{
    CellRefObjectThreadLock.LockLeave(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESObjectCELL::CellRefLockEnter()
{
    CellRefObjectThreadLock.LockEnter(this);
}

// Runs a temp-effect task (BSTECreateTask.cpp).
class NiTask;

// Places a decal texture at a hit point on a geometry (projected, or built on the skinned mesh), and a second
// one through the first geometry found under the exit node; on a node the decal goes to every child. Hits
// counted down by apSkip are ignored.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004CF1A0 XB1.2.1 0x82207070 PC1.2 0x004CF1F0 PC1.1 0x004C75C0 PC1.0 0x004C76C0 XB1.0 ?.
bool TESObjectCELL::AddDecal(NiPoint3 apOrigin, NiPoint3 apDirection, const char* apTextureFile, NiAVObject* apAVObj, SInt32& aiIndex,
    NiNode* apClone, float afRotation, UInt8 acSubTex)
{
    if (TESObjectCELL::fDecalLifetime.uValue.f <= 0.0f || TESObjectCELL::iDecalsThisFrame > TESObjectCELL::iMaxDecalsPerFrame.uValue.i)
        return false;
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    // 1.1 change: only decals on tri-based geometry count toward the per-frame cap.
    if (apAVObj && apAVObj->IsTriBasedGeom())
        TESObjectCELL::iDecalsThisFrame++;
#else
    TESObjectCELL::iDecalsThisFrame++;
#endif
    NiPointer<NiSourceTexture> spdecaltexture;
    if (!apTextureFile)
        return false;
    char ptempString[260];
    strcpy(ptempString, "Textures");
    strcat(ptempString, "\\");
    strcat(ptempString, apTextureFile);
    spdecaltexture = tes->CreateTextureImage(ptempString, false, false);
    if (!spdecaltexture)
        return false;
    if (!apAVObj)
        return true;
    const char* pname = apAVObj->GetName();
    if (pname && (!strncmp(pname, "Decal", 5) || !strncmp(pname, "FaceGen", 6) || !strncmp(pname, "Bip01", 5)))
        return true;
    if (apAVObj->IsTriBasedGeom())
    {
        if (aiIndex <= 0)
        {
            BSShaderProperty* pShader = (BSShaderProperty*)apAVObj->GetProperty(NiProperty::SHADE);
            if (pShader && ((NiGeometry*)apAVObj)->GetShader() && (pShader = ((SInt32)pShader->GetShaderPropertyType() >= 1 && (SInt32)pShader->GetShaderPropertyType() <= 10 ? 1 : 0) ? pShader : 0) != 0)
            {
                DECAL_DATA* pData = new DECAL_DATA;
                pData->fTimer = 0.0f;
                pData->cSubTexture = 0;
                pData->iGeometryIndex = 0;
                pData->spShaderProp = (BSShaderLightingProperty*)pShader;
                pData->spDecalTexture = spdecaltexture;
                TESObjectREFR* pRef = TESObjectREFR::FindReferenceFor3D(apAVObj);
                pData->iDestFormID = pRef ? pRef->GetFormID() : 0;
                NiPointer<BSTempEffect> spEffect;
                if (((NiGeometry*)apAVObj)->GetSkinInstance())
                {
                    if (Renderer::bDecalsOnSkinnedGeometry.uValue.b == 1)
                    {
                        BSTempEffectGeometryDecal* pDecal = new BSTempEffectGeometryDecal(this, TESObjectCELL::fDecalLifetime.GetFloat(),
                            pData, (NiTriBasedGeom*)apAVObj, apOrigin, apDirection, 15.0f, afRotation);
                        spEffect = pDecal;
                        InitTempEffect(pDecal);
                    }
                }
                else
                    spEffect = new BSTempEffectDecal(this, TESObjectCELL::fDecalLifetime.GetFloat(), pData, (NiTriBasedGeom*)apAVObj, apOrigin, apDirection, 15.0f, afRotation);
                if (spEffect)
                    g_processManager.AddTempEffect(spEffect);
                if (apClone)
                {
                    NiAVObject* pExit = 0;
                    NiNode* pExitNode = (NiNode*)apClone;
                    for (SInt32 i = 0; i < pExitNode->GetArrayCount(); i++)
                    {
                        if (pExit)
                            break;
                        NiAVObject* child = pExitNode->GetAt(i);
                        if (!child)
                            continue;
                        if (child->IsTriBasedGeom())
                            pExit = child;
                        else if (child->IsNode())
                        {
                            NiNode* pChildNode = (NiNode*)child;
                            for (UInt32 j = 0; j < pChildNode->GetArrayCount() && !pExit; j++)
                            {
                                NiAVObject* pGrandChild = pChildNode->GetAt(j);
                                if (pGrandChild && pGrandChild->IsTriBasedGeom())
                                    pExit = pGrandChild;
                            }
                        }
                    }
                    BSShaderProperty* pExitShader = pExit ? (BSShaderProperty*)pExit->GetProperty(NiProperty::SHADE) : 0;
                    if (pExitShader && ((NiGeometry*)pExit)->GetShader() && (pExitShader = ((SInt32)pExitShader->GetShaderPropertyType() >= 1 && (SInt32)pExitShader->GetShaderPropertyType() <= 10 ? 1 : 0) ? pExitShader : 0) != 0)
                    {
                        DECAL_DATA* pExitData = new DECAL_DATA;
                        pExitData->cSubTexture = pData->cSubTexture;
                        pExitData->fTimer = pData->fTimer;
                        pExitData->iGeometryIndex = pData->iGeometryIndex;
                        pExitData->spShaderProp = (BSShaderLightingProperty*)pExitShader;
                        pExitData->spDecalTexture = pData->spDecalTexture;
                        pExitData->iDestFormID = pData->iDestFormID;
                        NiPointer<BSTempEffect> spExitEffect;
                        if (((NiGeometry*)apAVObj)->GetSkinInstance())
                        {
                            if (Renderer::bDecalsOnSkinnedGeometry.uValue.b == 1)
                            {
                                NiPoint3 dir;
                                dir.x = -apDirection.x;
                                dir.y = -apDirection.y;
                                dir.z = -apDirection.z;
                                BSTempEffectGeometryDecal* pDecal = new BSTempEffectGeometryDecal(this,
                                    TESObjectCELL::fDecalLifetime.GetFloat(), pExitData, (NiTriBasedGeom*)pExit, apOrigin, dir, 1.0f, afRotation);
                                spExitEffect = pDecal;
                                InitTempEffect(pDecal);
                            }
                        }
                        else
                        {
                            spExitEffect = new BSTempEffectDecal(this, TESObjectCELL::fDecalLifetime.GetFloat(), pExitData, (NiTriBasedGeom*)pExit, apOrigin,
                                apDirection, 1.0f, afRotation);
                            memcpy(&pExitData->pProjection, &pData->pProjection, 0x34);
                        }
                        if (spExitEffect)
                            g_processManager.AddTempEffect(spExitEffect);
                    }
                }
            }
        }
        else
        {
            aiIndex--;
            return true;
        }
        if (aiIndex < 0)
            return true;
        return false;
    }
    else
    {
        if (!apAVObj->IsNode())
            return true;
        NiNode* pnode = (NiNode*)apAVObj;
        for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
        {
            NiAVObject* child = pnode->GetArrayCount() <= i ? 0 : pnode->m_kChildren.m_pBase[i].m_pObject;
            if (child && !AddDecal(apOrigin, apDirection, apTextureFile, child, aiIndex, apClone, afRotation, acSubTex))
                return false;
        }
        return true;
    }
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004C9FF0 XB1.2.1 ? PC1.2 0x004CA000 PC1.1 0x004C1720 PC1.0 0x004C1630 XB1.0 ?.
bool TESObjectCELL::GetLoadingTempData()
{
    return (bool&)TLS_BYTE(0x186);
}

// Calls the heap's stub that returns false.
// Name src: inferred.
// FUNCTION PC1.2.1 0x004C9F60 XB1.2.1 ? PC1.2 0x004C9F70 PC1.1 0x004C1690 PC1.0 0x004C15A0 XB1.0 ?.
bool IsFormHeapMemoryLow()
{
    UInt8 ucResult = g_formHeap.IsMemoryLow(0);
    bool bResult = ucResult != 0;
    return bResult;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004D31D0 XB1.2.1 0x8220FF60 PC1.2 0x004D3220 PC1.1 0x004CA290 PC1.0 0x004CA3F0 XB1.0 ?.

__declspec(noreturn) void ThrowVectorLengthError();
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

extern char g_kRaw_00B39C00[];
extern SettingT<INISettingCollection> bFileSkipModelChecks;
extern SettingT<INISettingCollection> bTreeTops;
extern SettingT<INISettingCollection> bSaveOnTravel;

class NiAVObject;
class TESObjectREFR;

CRITICAL_SECTION* const g_pFaceGenCS = (CRITICAL_SECTION*)g_kRaw_00B39C00;

// Bounding box of a mobile object's avoidance phantom (PathAvoider.cpp).


// Builds a box of the given extents in a colour.

#if OBLIVION_VERSION < OBLIVION_1_2_0214
static const float hkFactor = 0.142876729f;
#else
extern const double hkFactor;
#endif

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

#ifndef XENON
// PC only: the Xbox has no D3DFMT_R8G8B8 and writes no local map textures.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D1130 XB1.2.1 - PC1.2 0x004D1180 PC1.1 0x004CBE60 PC1.0 0x004CBFF0 XB1.0 -.
void TESObjectCELL::WriteExteriorLocalMapTextureToFile(BSRenderedTexture* apTexture)
{
    if (!apTexture)
        return;
    rhi::Texture* pTexture = 0;
    rhi::Device* pDevice = BSShaderManager::pRenderer->GetD3DDevice();
    // RHI: was D3DXCreateTexture(.., D3DFMT_R8G8B8, ..), which D3DX turns into X8R8G8B8 (no device takes R8G8B8
    // textures, and SaveTextureToDDS writes 4 bytes per pixel).
    HRESULT hr = pDevice->CreateTexture(256, 256, 1, 0, D3DFMT_X8R8G8B8, D3DPOOL_SYSTEMMEM, &pTexture, 0);
    if (FAILED(hr) || !pTexture)
        return;
    BSStringT<char> kPath;
    GetLocalMapTexturePath(kPath);
    CreateDirectoryA(".\\Data\\Textures\\Maps\\", 0);
    CreateDirectoryA(kPath.m_data, 0);
    GetExteriorLocalMapTextureName(kPath);
    SaveTextureToDDS(apTexture->GetTexture(), 256, pTexture, kPath.m_data);
    pTexture->Release();
}
#endif

// Reads the distant 3D tables of a LOD file into the map: for each object, its three tables when the object kind
// matches (statics for kind 1, others for kind 2, all for kind 4), skipping the entries otherwise. Deletes the file and
// returns true when every entry was read.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D16D0 XB1.2.1 0x8220B450 PC1.2 0x004D1720 PC1.1 - PC1.0 - XB1.0 ?.
bool TESObjectCELL::LoadDistant3DFromExternalFile(BSFile* apFile, NiTPointerMap<TESBoundObject*, DISTANT_3D_DATA*>* apDataMap, GridDistant::LoadType aiWhatToLoad)
{
	bool bretval = false;
	if (apDataMap && apFile)
	{
		apFile->Open(false, false);
		bool bGood = apFile->m_bGood;
		if (bGood)
		{
			bool bfailed = false;
			UInt32 itotalcount = 0;
			if (apFile->NiBinaryStream::Read(&itotalcount, 4) != 4)
				bfailed = true;
			UInt32 iread = 0;
			{
				for (; !bfailed && iread < itotalcount; iread++)
				{
					UInt32 iformID = 0;
					TESBoundObject* pbaseobject = 0;
					if (apFile->NiBinaryStream::Read(&iformID, 4) != 4 || !iformID
						|| !(pbaseobject = dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(iformID))))
						bfailed = true;
					UInt32 icount = 0;
					if (apFile->NiBinaryStream::Read(&icount, 4) != 4)
						bfailed = true;
					bool bWanted;
					if ((pbaseobject ? pbaseobject->GetFormType() : NO_FORM) == TREE_ID)
						bWanted = aiWhatToLoad == GridDistant::LOAD_BOTH || aiWhatToLoad == GridDistant::LOAD_TREES;
					else
						bWanted = aiWhatToLoad == GridDistant::LOAD_BOTH || aiWhatToLoad == GridDistant::LOAD_OBJECTS;
					if (bWanted && pbaseobject)
					{
						if (icount)
						{
							DISTANT_3D_DATA* pdistantdata = new DISTANT_3D_DATA;
							pdistantdata->iCount = icount;
							pdistantdata->Locations.SetSize(icount * 3);
							pdistantdata->Rotations.SetSize(icount * 3);
							pdistantdata->Colors.SetSize(icount);
							apDataMap->SetAt(pbaseobject, pdistantdata);
							UInt32 uiSize0 = icount * 3 * 4;
							{
								UInt32 uiComponent = 1;
								if (apFile->BinaryRead(pdistantdata->Locations.m_pBase, uiSize0, &uiComponent, 1) != uiSize0)
									bfailed = true;
							}
							UInt32 uiSize1 = icount * 3 * 4;
							{
								UInt32 uiComponent = 1;
								if (apFile->BinaryRead(pdistantdata->Rotations.m_pBase, uiSize1, &uiComponent, 1) != uiSize1)
									bfailed = true;
							}
							UInt32 uiSize2 = icount * 4;
							{
								UInt32 uiComponent = 1;
								if (apFile->BinaryRead(pdistantdata->Colors.m_pBase, uiSize2, &uiComponent, 1) != uiSize2)
									bfailed = true;
							}
						}
					}
					else if (icount)
						apFile->Seek(icount * 28, NiFile::ms_iSeekCur);
				}
				if (!bfailed && itotalcount && iread == itotalcount)
					bretval = true;
			}
		}
		delete apFile;
	}
	return bretval;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.0/1.1: the loader resolves the LOD world, skips cells without LOD objects when only objects are wanted, and opens
// DistantLOD\<world>_<x>_<y>.lod itself before reading it.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004CC130 PC1.0 0x004CC2C0 XB1.0 ?.
bool TESObjectCELL::LoadDistant3DFromExternalFile(TESWorldSpace* apWorld, SInt16 asCellX, SInt16 asCellY, NiTPointerMap<TESBoundObject*, DISTANT_3D_DATA*>* apDataMap, GridDistant::LoadType aiWhatToLoad)
{
	if (!apWorld || !apDataMap)
		return false;
	if (apWorld->GetParent())
		apWorld = apWorld->GetParent();
	if (aiWhatToLoad == GridDistant::LOAD_OBJECTS && !apWorld->GetCellHasLODObjects(asCellX, asCellY))
		return false;
	BSStringT<char> fileName;
	fileName.SPrintF("DistantLOD\\%s_%i_%i.lod", apWorld->GetFormEditorID(), asCellX, asCellY);
	BSFile* pfile = FileFinder::GetBSFile(fileName.m_data, NiFile::READ_ONLY, 0x800, 1);
	if (!pfile)
		return false;
	return LoadDistant3DFromExternalFile(pfile, apDataMap, aiWhatToLoad);
}
#endif

// Adds the persistent references of the cell record at the file position to the distant 3D tables of their base
// objects: position snapped to the LOD terrain (whole units plus half the ground normal, clamped), rotation and
// scale. Always returns false.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004D43F0 XB1.2.1 0x8220B8B8 PC1.2 0x004D4460 PC1.1 0x004CC470 PC1.0 0x004CC600 XB1.0 ?.
bool TESObjectCELL::LoadDistant3DFromTESFile(TESFile* apFile, TESWorldSpace* apWorld, SInt16 asCellX, SInt16 asCellY,
    NiTPointerMap<TESBoundObject*, DISTANT_3D_DATA*>* apDataMap)
{
    if (!apDataMap || !apWorld || !apFile)
        return false;
    if (apFile->GetTESForm() != CELL_ID)
        return false;
    apFile->NextForm(true);
    if (apFile->m_currentform.form != formEnumString[2].iFormString || apFile->m_currentform.iFormID != 6)
        return false;
    apFile->NextForm(true);
    if (apFile->m_currentform.form != formEnumString[2].iFormString)
        return false;
    if (apFile->m_currentform.iFormID == 8)
        apFile->NextGroup();
    if (apFile->m_currentform.form != formEnumString[2].iFormString || apFile->m_currentform.iFormID != 10)
        return false;
    apFile->NextForm(true);
    if (apFile->GetTESForm() != REFR_ID)
        return false;
    do
    {
        DISTANT_3D_REF_DATA refdata;
        if (!(apFile->m_currentform.flags & 0x20) && TESObjectREFR::GetDistant3DDataFromFile(apFile, &refdata) && refdata.pBaseObj)
        {
            DISTANT_3D_DATA* pdistantdata = 0;
            if (!apDataMap->GetAt(refdata.pBaseObj, pdistantdata) || !pdistantdata)
            {
                pdistantdata = new DISTANT_3D_DATA;
                pdistantdata->Colors.SetGrowBy(0x1E);
                pdistantdata->Locations.SetGrowBy(0x5A);
                pdistantdata->Rotations.SetGrowBy(0x5A);
                pdistantdata->iCount = 0;
                apDataMap->SetAt(refdata.pBaseObj, pdistantdata);
            }
            float fheight = 0.0f;
            NiPoint3 landnormal = NiPoint3::ZERO;
            NiPoint3 posnorm = refdata.PosNorm;
            if (apWorld->GetTerrainLODManager()->GetLODCoordInfo(posnorm, fheight, landnormal))
            {
                posnorm.z = fheight;
                posnorm = NiPoint3(FastFloatToInt(posnorm.x), FastFloatToInt(posnorm.y), FastFloatToInt(posnorm.z));
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                landnormal.x = landnormal.x * 0.5f + 0.5f;
#else
                landnormal.x = landnormal.x * 0.5 + 0.5;
#endif
                if (landnormal.x >= 0.97f)
                    landnormal.x = 0.97f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                landnormal.y = landnormal.y * 0.5f + 0.5f;
#else
                landnormal.y = landnormal.y * 0.5 + 0.5;
#endif
                if (landnormal.y >= 0.97f)
                    landnormal.y = 0.97f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                landnormal.z = landnormal.z * 0.5f + 0.5f;
#else
                landnormal.z = landnormal.z * 0.5 + 0.5;
#endif
                if (landnormal.z >= 0.97f)
                    landnormal.z = 0.97f;
                refdata.PosNorm = posnorm + landnormal;
            }
            pdistantdata->Locations.Add(refdata.PosNorm.x);
            pdistantdata->Locations.Add(refdata.PosNorm.y);
            pdistantdata->Locations.Add(refdata.PosNorm.z);
            pdistantdata->Rotations.Add(refdata.Rotation.x);
            pdistantdata->Rotations.Add(refdata.Rotation.y);
            pdistantdata->Rotations.Add(refdata.Rotation.z);
            pdistantdata->Colors.Add(refdata.fScaleColor);
            pdistantdata->iCount++;
        }
        apFile->NextForm(true);
    } while (apFile->GetTESForm() == REFR_ID);
    return false;
}

// Unloads the 3D of the cell's tree references whose model value (+0x50) lies in [afNear, afFar), or whose tree
// node has no usable model.
// Name src: EXE.
// FUNCTION PC1.2.1 0x004D1A90 XB1.2.1 0x8220CDF0 PC1.2 0x004D1AE0 PC1.1 0x004C5360 PC1.0 0x004C5400 XB1.0 ?.
void TESObjectCELL::DetachTrees(float afMinSize, float afMaxSize)
{
    TESObjectCELL::CellRefObjectThreadLock.LockEnter(this);
    for (BSSimpleList<TESObjectREFR*>* node = &listReferences; node; node = node->m_pkNext)
    {
        TESObjectREFR* ref = node->m_item;
        if (!ref || !ref->GetObjectReference() || ref->GetObjectReference()->GetFormType() != TREE_ID)
            continue;
        NiNode* p3D = (NiNode*)ref->Get3D();
        BSTreeNode* pTree = p3D ? (BSTreeNode*)NiObject::DynamicCast(&BSTreeNode::ms_RTTI, p3D) : 0;
        if (pTree && pTree->GetModel() && pTree->GetModel()->pSpeedTree)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            // 1.0/1.1 ask the SpeedTree for the trunk length each time; 1.2 reads the cached model value.
            if (pTree->GetModel()->pSpeedTree->GetTrunkLength() < afMinSize)
                continue;
            if (pTree->GetModel()->pSpeedTree->GetTrunkLength() >= afMaxSize)
                continue;
#else
            if (pTree->GetModel()->fTrunkHeight < afMinSize)
                continue;
            if (pTree->GetModel()->fTrunkHeight >= afMaxSize)
                continue;
#endif
        }
        ref->Set3D(0);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        ref->SetHasTemp3D(false);
#endif
    }
    TESObjectCELL::CellRefObjectThreadLock.LockLeave(this);
}

// Creates the Havok world of an interior cell with its trap, water and arrow listeners, then the cell mopp.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D4A20 XB1.2.1 0x8220CF80 PC1.2 0x004D4A90 PC1.1 0x004C9120 PC1.0 0x004C9280 XB1.0 ?.
void TESObjectCELL::InitHavok()
{
    bhkWorld* pExisting = GetBHKWorld();
    if (GetInterior() && !pExisting)
    {
        bhkWorldCinfo hkwInfo;
        hkVector4 kGravity;
        kGravity.set(0.0f, 0.0f, -73.57500457763672f, 0.0f);
        hkwInfo.m_gravity = kGravity;
        hkwInfo.setBroadPhaseWorldSize(3000.0f);
        hkwInfo.m_collisionTolerance = 1.0f;
        bhkWorld::iNumThreads = TESObjectCELL::iNumHavokThreads.uValue.i;
        bhkWorld* pw = new bhkWorld(&hkwInfo);
        pw->MarkForWrite();
        pw->AddTrapListener(new TESTrapListener());
        if (HasWater())
        {
            pw->AddEntityListener((bhkEntityListener*)new TESWaterListener(GetWaterHeight()));
        }
        pw->AddEntityListener((bhkEntityListener*)new TESArrowTargetListener());
        NiPoint3 org;
        CalcRefCenterPoint(org);
        pw->SetOrigin(org);
        ((bhkWorld*)pw)->SetVisualDebugger(TESObjectCELL::bHavokDebug.uValue.b);
        bhkWorld::SetMaxStepTime(TESObjectCELL::fMaxTime.uValue.f);
        ExtraData.SetBHKWorld(pw);
        pw->UnMarkForWrite();
        pw->Update();
        ((bhkWorld*)pw)->bEnabled = !TES::QCollisionDisableFlag();
    }
    if (!GetCellMopp())
        ExtraData.SetCellMopp(new CellMopp());
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004CA210 XB1.2.1 ? PC1.2 0x004CA220 PC1.1 0x004C1D70 PC1.0 0x004C1B90 XB1.0 ?.
template void NiTArray<float>::SetAt(unsigned int index, const float& element);

// FUNCTION PC1.2.1 0x004CA1F0 XB1.2.1 0x82210658 PC1.2 0x004CA200 PC1.1 0x004C1D50 PC1.0 0x004C1B70 XB1.0 ?.
template class NiTListBase<DFALL<TESObjectREFR * >, TESObjectREFR * >;

// Name src: inferred.
// FUNCTION PC1.2.1 0x004CA340 XB1.2.1 ? PC1.2 0x004CA370 PC1.1 0x004C1E60 PC1.0 0x004C1C80 XB1.0 ?.
void MapShader::SetTexture(NiRefObject* apTexture)
{
    spMapTexture = apTexture;
}

// GLOBAL PC1.2.1 0x00A46B24 XB1.2.1 ? PC1.2 0x00A46C54 PC1.1 0x00A68AC0 PC1.0 0x00A57CC0 XB1.0 ?. Name src: inferred
float g_fHavokDebugCameraFOV = 75.0f;

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D4EB0 XB1.2.1 0x8220D868 PC1.2 0x004D4F20 PC1.1 0x004C9810 PC1.0 0x004C9970 XB1.0 ?.
void TESObjectCELL::UpdateHavokCamera(NiCamera* apCamera)
{
	if (!apCamera)
		return;
	bhkWorld* pw = GetInterior() ? (bhkWorld*)ExtraData.GetBHKWorld() : spExteriorWorld;
	if (!pw || !pw->pDebugger)
		return;
	hkVector4 from;
	from(0) = (float)(apCamera->GetWorldLocation().x * hkFactor);
	from(1) = (float)(apCamera->GetWorldLocation().y * hkFactor);
	from(2) = (float)(apCamera->GetWorldLocation().z * hkFactor);
	NiPoint3 kDirection = apCamera->GetWorldUpVector();
	hkVector4 to;
	to(0) = kDirection.x;
	to(1) = kDirection.y;
	to(2) = kDirection.z;
	NiPoint3 kUp = apCamera->GetWorldDirection();
	hkVector4 up;
	up(0) = kUp.x;
	up(1) = kUp.y;
	up(2) = kUp.z;
	up.add4(from);
	float fFar = (float)(apCamera->GetViewFrustum().m_fFar * hkFactor);
	float fNear = (float)(hkFactor * apCamera->GetViewFrustum().m_fNear);
	hkDebugDisplay::getInstance().updateCamera(from, up, to, fNear, fFar, g_fHavokDebugCameraFOV, "Player");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D5000 XB1.2.1 0x8220D970 PC1.2 0x004D5070 PC1.1 0x004C9920 PC1.0 0x004C9A80 XB1.0 ?.
bhkWorldM* TESObjectCELL::CreateWorld(NiPoint3& arCenter)
{
    bhkWorldCinfo hkwInfo;
    hkVector4 kGravity;
    kGravity.set(0.0f, 0.0f, -73.57500457763672f, 0.0f);
    hkwInfo.m_gravity = kGravity;
    hkwInfo.setBroadPhaseWorldSize(21068.03125f);
    NiPoint3 org = arCenter;
    org.z = 0.0f;
    hkwInfo.m_collisionTolerance = 1.0f;
    bhkWorld::iNumThreads = TESObjectCELL::iNumHavokThreads.uValue.i;
    bhkWorldM* pworld = new bhkWorldM(&hkwInfo);
    pworld->MarkForWrite();
    pworld->AddEntityListener((bhkEntityListener*)new TESWindListener());
    pworld->AddTrapListener(new TESTrapListener());
    pworld->AddEntityListener((bhkEntityListener*)TESWaterListener::GetExteriorListener());

    pworld->AddEntityListener((bhkEntityListener*)new TESArrowTargetListener());
    { hkVector4 v; v(0)=37454.27734375f; v(1)=37454.27734375f; v(2)=37454.27734375f; pworld->WorldTotalSize = v; }
    { hkVector4 v; v(0)=9070.9580078125f; v(1)=9070.9580078125f; v(2)=9070.9580078125f; pworld->BorderSize = v; }
    pworld->SetOrigin(org);
    pworld->UnMarkForWrite();
    pworld->Update();
    ((bhkWorld*)pworld)->bEnabled = !TES::QCollisionDisableFlag();
    ((bhkWorld*)pworld)->SetVisualDebugger(0);
    bhkWorld::SetMaxStepTime(TESObjectCELL::fMaxTime.uValue.f);
    return pworld;
}

// Registers a listener with the Havok world and records it in the wrapper's listener array.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004CD2D0 XB1.2.1 0x82210928 PC1.2 0x004CD320 PC1.1 0x004C6650 PC1.0 0x004C66C0 XB1.0 ?.
void bhkWorld::AddEntityListener(bhkEntityListener* apListener)
{
    if (this)
    {
        hkWorld* pHavokWorld = (hkWorld*)GethkWorld();
        if (pHavokWorld)
            pHavokWorld->addEntityListener(apListener);
    }
    pEntityListenerA.pushBack(apListener);
}

// Registers the trap listener with the Havok world as entity and phantom listener and keeps it.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004CD320 XB1.2.1 0x822109C8 PC1.2 0x004CD370 PC1.1 0x004C66A0 PC1.0 0x004C6710 XB1.0 ?.
void bhkWorld::AddTrapListener(bhkTrapListener* apListener)
{
    AddEntityListener(apListener);
    if (this)
    {
        hkWorld* pHavokWorld = (hkWorld*)GethkWorld();
        if (pHavokWorld)
            pHavokWorld->addPhantomListener(apListener);
    }
    pTrapListener = apListener;
}

// GLOBAL PC1.2.1 0x00A46B24 XB1.2.1 ? PC1.2 0x00A46C54 PC1.1 0x00A68AC0 PC1.0 0x00A57CC0 XB1.0 ?. Name src: inferred
extern float g_fHavokDebugCameraFOV;

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool TESObjectCELL::IsParentForm()
{
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004AF170 XB1.2.1 ? PC1.2 0x004C9B10 PC1.1 F0x004A7450 PC1.0 F0x004A75D0 XB1.0 ?.
TESPathGrid* TESObjectCELL::GetPathGrid()
{
    return pCellGrid;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CA790 XB1.2.1 ? PC1.2 F0x00899AF0 PC1.1 F0x004E51D0 PC1.0 F0x004E5490 XB1.0 ?.
NiNode* TESObjectCELL::Get3D()
{
    return spCell3D;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0060D860 XB1.2.1 0x82886AE0 PC1.2 0x0060D6A0 PC1.1 0x005FD430 PC1.0 0x005FD500 XB1.0 ?.
NiPointer<bhkCharacterController> BaseProcess::GetCharController()
{
    return 0;
}

// Game settings defined in this file.
// INIT PC1.2.1 0x009E2FA0 XB1.2.1 ? PC1.2 0x009E2CC0 PC1.1 0x009AD5E0 PC1.0 0x009A2400 XB1.0 ?.
// DEST PC1.2.1 0x00A1BAD0 XB1.2.1 ? PC1.2 0x00A1B7F0 PC1.1 0x009F1E20 PC1.0 0x009E07A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35C0C XB1.2.1 0x82A71184 PC1.2 0x00B35C0C PC1.1 0x00AF3610 PC1.0 0x00ADB390 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESObjectCELL::sDefaultCellName("sDefaultCellName", "Wilderness");

// INIT PC1.2.1 0x009E2FC0 XB1.2.1 ? PC1.2 0x009E2CE0 PC1.1 0x009AD600 PC1.0 0x009A2420 XB1.0 ?.
// DEST PC1.2.1 0x00A1BAE0 XB1.2.1 ? PC1.2 0x00A1B800 PC1.1 0x009F1E30 PC1.0 0x009E07B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35C14 XB1.2.1 0x82A7118C PC1.2 0x00B35C14 PC1.1 0x00AF3450 PC1.0 0x00ADB1D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESObjectCELL::fSeenDataUpdateRadius("fSeenDataUpdateRadius", 1024.0f);

// INIT PC1.2.1 0x009E2FF0 XB1.2.1 ? PC1.2 0x009E2D10 PC1.1 0x009AD620 PC1.0 0x009A2440 XB1.0 ?.
// DEST PC1.2.1 0x00A1BAF0 XB1.2.1 ? PC1.2 0x00A1B810 PC1.1 0x009F1E40 PC1.0 0x009E07C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35C1C XB1.2.1 ? PC1.2 0x00B35C1C PC1.1 0x00AF3630 PC1.0 0x00ADB3B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESObjectCELL::iHoursToRespawnCell("iHoursToRespawnCell", 72);

// INIT PC1.2.1 0x009E3010 XB1.2.1 ? PC1.2 0x009E2D30 PC1.1 0x009AD640 PC1.0 0x009A2460 XB1.0 ?.
// DEST PC1.2.1 0x00A1BB00 XB1.2.1 ? PC1.2 0x00A1B820 PC1.1 0x009F1E50 PC1.0 0x009E07D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B097B8 XB1.2.1 ? PC1.2 0x00B097B8 PC1.1 0x00AF3444 PC1.0 0x00ADB1C4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESObjectCELL::bHavokDebug("bHavokDebug:HAVOK", false);

// INIT PC1.2.1 0x009E3070 XB1.2.1 ? PC1.2 0x009E2D90 PC1.1 0x009AD660 PC1.0 0x009A2480 XB1.0 ?.
// DEST PC1.2.1 0x00A1BB30 XB1.2.1 ? PC1.2 0x00A1B850 PC1.1 0x009F1E60 PC1.0 0x009E07E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B097C0 XB1.2.1 ? PC1.2 0x00B097C0 PC1.1 0x00AF3624 PC1.0 0x00ADB3A4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESObjectCELL::fMaxTime("fMaxTime:HAVOK", 0.016666668f);

// INIT PC1.2.1 0x009E30D0 XB1.2.1 ? PC1.2 0x009E2DF0 PC1.1 0x009AD680 PC1.0 0x009A24A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1BB60 XB1.2.1 ? PC1.2 0x00A1B880 PC1.1 0x009F1E70 PC1.0 0x009E07F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B097C8 XB1.2.1 ? PC1.2 0x00B097C8 PC1.1 0x00AF3458 PC1.0 0x00ADB1D8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESObjectCELL::fDecalLifetime("fDecalLifetime:Display", 1e+01f);

// INIT PC1.2.1 0x009E3130 XB1.2.1 ? PC1.2 0x009E2E50 PC1.1 0x009AD6A0 PC1.0 0x009A24C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1BB90 XB1.2.1 ? PC1.2 0x00A1B8B0 PC1.1 0x009F1E80 PC1.0 0x009E0800 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B097D0 XB1.2.1 ? PC1.2 0x00B097D0 PC1.1 0x00AF3434 PC1.0 0x00ADB1B4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESObjectCELL::iMaxDecalsPerFrame("iMaxDecalsPerFrame:Display", 10);

// INIT PC1.2.1 0x009E3190 XB1.2.1 ? PC1.2 0x009E2EB0 PC1.1 0x009AD6C0 PC1.0 0x009A24E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1BBC0 XB1.2.1 ? PC1.2 0x00A1B8E0 PC1.1 0x009F1E90 PC1.0 0x009E0810 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B097D8 XB1.2.1 ? PC1.2 0x00B097D8 PC1.1 0x00AF3638 PC1.0 0x00ADB3B8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESObjectCELL::iNumHavokThreads("iNumHavokThreads:HAVOK", 1);

// INIT PC1.2.1 0x009E3200 XB1.2.1 ? PC1.2 0x009E2F20 PC1.1 0x009AD6F0 PC1.0 0x009A2510 XB1.0 ?.
// DEST PC1.2.1 0x00A1BA90 XB1.2.1 ? PC1.2 0x00A1B7B0 PC1.1 0x009F1DD0 PC1.0 0x009E0750 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35C80 XB1.2.1 0x82087050 PC1.2 0x00B35C80 PC1.1 0x00AF3480 PC1.0 0x00ADB200 XB1.0 ?. Name src: OR PDB
ObjectThreadLock TESObjectCELL::CellRefObjectThreadLock;

// INIT PC1.2.1 0x009E31F0 XB1.2.1 ? PC1.2 0x009E2F10 PC1.1 0x009AD6E0 PC1.0 0x009A2500 XB1.0 ?.
// DEST PC1.2.1 0x00A1BAA0 XB1.2.1 ? PC1.2 0x00A1B7C0 PC1.1 0x009F1DE0 PC1.0 0x009E0760 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35C24 XB1.2.1 ? PC1.2 0x00B35C24 PC1.1 0x00AF3414 PC1.0 0x00ADB194 XB1.0 ?. Name src: OR PDB
NiPointer<bhkWorldM> TESObjectCELL::spExteriorWorld;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSXFlags::QAnimated()
{
    return (m_iValue & ANIMATED) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESDataHandler::GetSaveLoadGame()
{
    return bSaveLoadGame ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESObjectCELL::GetFullySeen()
{
    return (cCellGameFlags & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESSaveLoadGame::GetDeferInitForms()
{
    return ((m_iSaveLoadStates >> 8) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
TESObjectCELL* TESWaterSystem::GetLastWaterCell()
{
    return pLastWaterCell;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESWaterSystem::SetLastWaterCell(TESObjectCELL* apCell)
{
    pLastWaterCell = apCell;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004CA040 XB1.2.1 ? PC1.2 0x004CA050 PC1.1 0x004C1AB0 PC1.0 0x004C19C0 XB1.0 ?.
template void NiTArray<float>::SetSize(unsigned int size);

// FUNCTION PC1.2.1 0x004CA180 XB1.2.1 0x825A9C00 PC1.2 0x004CA190 PC1.1 0x004C1CE0 PC1.0 0x004C1B00 XB1.0 ?.
template class NiTArray<TESObjectREFR * >;

// FUNCTION PC1.2.1 0x004CA170 XB1.2.1 ? PC1.2 0x004CA180 PC1.1 0x004C1C80 PC1.0 0x004C1AF0 XB1.0 ?.
template class NiTListBase<DFALL<TESObjectREFR *>,TESObjectREFR *>;

// FUNCTION PC1.2.1 0x004CA150 XB1.2.1 ? PC1.2 0x004CA160 PC1.1 0x004C1BC0 PC1.0 0x004C1AD0 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int>,NiAVObject *>;

// FUNCTION PC1.2.1 0x004CA1B0 XB1.2.1 0x822105A8 PC1.2 0x004CA1C0 PC1.1 0x004C1D10 PC1.0 0x004C1B30 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, NiAVObject * >;

// FUNCTION PC1.2.1 0x004CA130 XB1.2.1 ? PC1.2 0x004CA140 PC1.1 0x004C1BA0 PC1.0 0x004C1AB0 XB1.0 ?.
