// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/sky/Precipitation.cpp).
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
#include "BSShader/BSShaderProperty.h"
#include "BSShader/PrecipitationShaderProperty.h"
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
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiMeshParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysBoxEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysCylinderEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysMeshEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysMeshUpdateModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysRotationModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysSphereEmitter.h"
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
#include "TESShared/RegionSystem/TESRegion.h"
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
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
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
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "BSShader/PrecipitationShader.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "TESShared/GlobalFunc.h"

// FUNCTION PC1.2.1 0x0053D520 XB1.2.1 ? PC1.2 0x0053D590 PC1.1 0x00531FA0 PC1.0 0x00532550 XB1.0 ?.
Precipitation::Precipitation()
{
    spCurrentPrecipRoot = 0;
    spLastPrecipRoot = 0;
    fBirthRate = 0.0f;
    pQueuedModel = 0;
    pParent = 0;
}

// FUNCTION PC1.2.1 0x0053D5D0 XB1.2.1 0x82291A20 PC1.2 0x0053D640 PC1.1 0x00532040 PC1.0 0x005325F0 XB1.0 ?.
Precipitation::~Precipitation()
{
    spCurrentPrecipRoot = 0;
    spLastPrecipRoot = 0;
    pQueuedModel = 0;
}

// FUNCTION PC1.2.1 0x0053D8D0 XB1.2.1 0x822919C0 PC1.2 0x0053D940 PC1.1 0x00532320 PC1.0 0x005328D0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0053D8F0 XB1.2.1 ? PC1.2 0x0053D960 PC1.1 0x00532120 PC1.0 0x005326D0 XB1.0 ?.
void Precipitation::Initialize()
{
    pParent = Main::WeatherRootNode();
    if (!pParent)
        Warning("Can't find Weather Root Node.  Precipitation has no parent on scene graph.");
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0053F420 XB1.2.1 0x82291AB0 PC1.2 0x0053F490 PC1.1 0x00533C40 PC1.0 0x00534250 XB1.0 ?.
void Precipitation::Load(const TESModel* apPrecipNIF)
{
    if (spLastPrecipRoot)
        return;
    if (apPrecipNIF && apPrecipNIF->cModel.Length())
    {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        pModelLoader->QueueModel(apPrecipNIF->GetModel(), IO_TASK_PRIORITY_CRITICAL, 0, NiBSLODNode::LOD_MULT_NONE, 0, false, 0);
#else
        // 1.2 change: the IO manager replaced the model precache queue.
        pModelLoader->PrecacheModel(apPrecipNIF->GetModel(), false, 0xA);
#endif
        pQueuedModel = apPrecipNIF;
    }
    else
        Load((const char*)0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0053D6C0 XB1.2.1 0x822925F0 PC1.2 0x0053D730 PC1.1 0x00532140 PC1.0 0x005326F0 XB1.0 ?.
void Precipitation::FlushAll()
{
    if (spLastPrecipRoot)
    {
        pParent->DetachChild(this->spLastPrecipRoot);
        spLastPrecipRoot = 0;
    }
    if (spCurrentPrecipRoot)
    {
        pParent->DetachChild(this->spCurrentPrecipRoot);
        spCurrentPrecipRoot = 0;
    }
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0053D930 XB1.2.1 0x82293950 PC1.2 0x0053D9A0 PC1.1 0x00532230 PC1.0 0x005327E0 XB1.0 ?.
NiAdditionalGeometryData::NiAdditionalGeometryData(UInt16 usVertexCount, UInt32 uiDataStreamCount, UInt32 uiD3DStream)
    : m_aDataBlocks(0, 1)
{
    m_uiRevID = 0;
    m_usVertexCount = usVertexCount;
    m_uiDataStreamCount = uiDataStreamCount;
    m_pkDataStreamEntries = new NiAGDDataStream[m_uiDataStreamCount];
    m_aDataBlocks.RemoveAll();
    m_uiD3DStream = uiD3DStream;
}

// Point helpers for the vertex setup below.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline NiPoint3 Precip_Point3(float afX, float afY, float afZ)
{
    NiPoint3 kPoint;
    kPoint.x = afX;
    kPoint.y = afY;
    kPoint.z = afZ;
    return kPoint;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline NiPoint2 Precip_Point2(float afX, float afY)
{
    NiPoint2 kPoint;
    kPoint.x = afX;
    kPoint.y = afY;
    return kPoint;
}

// Builds static precipitation geometry from a particle system: one quad (or one copy of the update mesh) per
// particle the emitter keeps alive, each tagged with a random start point inside the emitter volume (moved along
// its fall) in an additional data stream, drawn by a precipitation shader over the emitter's height range.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0053DA20 XB1.2.1 0x822926B8 PC1.2 0x0053DA90 PC1.1 0x00532340 PC1.0 0x005328F0 XB1.0 ?.
NiGeometry* Precipitation::CreateShaderGeometry(NiParticleSystem* apParticleSystem, const NiTransform& akWorldTransform, bool abSnow)
{
    float fBirthRate = 0.0f;
    NiPSysMeshUpdateModifier* pMeshUpdate = 0;
    NiPSysRotationModifier* pRotation = 0;
    NiAVObject* pSource = 0;
    NiTimeController* pController = apParticleSystem->GetControllers();
    while (pController && !pController->IsKindOf(&NiPSysEmitterCtlr::ms_RTTI))
        pController = pController->GetNext();
    if (!pController)
        return 0;
    NiPSysEmitter* pEmitter = NiDynamicCast(NiPSysEmitter, ((NiPSysEmitterCtlr*)pController)->GetModifierPointer());
    ((NiPSysEmitterCtlr*)pController)->GetBirthRateInterpolator()->Update(0.0f, 0, fBirthRate);
    fBirthRate = pEmitter->GetLifeSpan() * fBirthRate;
    UInt32 uiCount = (UInt16)fBirthRate;
    float fRotSpeed = 0.0f;
    NiTriShape* pShape;
#ifndef XENON
    UInt32 uiVertsPerParticle;
#endif
    UInt32 uiParticles;
    if (apParticleSystem->IsKindOf(&NiMeshParticleSystem::ms_RTTI))
    {
        UInt32 i = 0;
        NiPSysModifier* pModifier;
        while (pModifier = apParticleSystem->GetModifierAt(i++))
        {
            if (!pMeshUpdate && pModifier->IsKindOf(&NiPSysMeshUpdateModifier::ms_RTTI))
                pMeshUpdate = (NiPSysMeshUpdateModifier*)pModifier;
            if (!pRotation && pModifier->IsKindOf(&NiPSysRotationModifier::ms_RTTI))
                pRotation = (NiPSysRotationModifier*)pModifier;
        }
        if (pMeshUpdate)
        {
            BS_ASSERT_LINE(pMeshUpdate->m_kMeshes.GetSize() == 1, "C:\\Projects\\tes4\\tes shared\\sky\\Precipitation.cpp", 524);
            NiNode* pNode = NiDynamicCast(NiNode,
                pMeshUpdate->m_kMeshes.GetSize() ? (NiAVObject*)pMeshUpdate->m_kMeshes.GetAt(0) : 0);
            if (pNode)
            {
                BS_ASSERT_LINE(pNode->GetChildCount() == 1, "C:\\Projects\\tes4\\tes shared\\sky\\Precipitation.cpp", 528);
                pSource = NiDynamicCast(NiGeometry, pNode->GetAt(0));
            }
        }
        if (pRotation)
            fRotSpeed = pRotation->GetInitialRotSpeed();
        if (NiDynamicCast(NiTriStrips, pSource))
        {
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\tes shared\\sky\\Precipitation.cpp", 628);
            return 0;
        }
        NiTriShapeData* pData = NiDynamicCast(NiTriShapeData, (NiGeometryData*)((NiGeometry*)pSource)->GetModelData());
        NiPoint3* pSrcVerts = pData->GetVertices();
        UInt16 usSrcVerts = pData->GetVertexCount();
        UInt16 usTriListLength = (UInt16)pData->GetTriListLength();
        NiPoint2* pSrcUV = pData->GetTextures();
        UInt16* pSrcTris = pData->GetTriList();
#ifdef XENON // the Xbox draws one unindexed copy of the mesh per particle
        int iTriListLength = usTriListLength;
        UInt16 usMax = (UInt16)(0xFFFF / iTriListLength);
        if ((UInt16)uiCount >= usMax)
            uiCount = usMax;
        uiParticles = (UInt16)uiCount;
        NiPoint3* pVerts = new NiPoint3[iTriListLength];
        NiPoint2* pUV = new NiPoint2[iTriListLength];
        for (int j = 0; j < iTriListLength; j++)
        {
            pVerts[j] = pSrcVerts[pSrcTris[j]];
            pUV[j] = pSrcUV[pSrcTris[j]];
        }
        pShape = new NiTriShape(new NiTriShapeDynamicData(usTriListLength, pVerts, 0, 0, pUV, 1,
            NiGeometryData::NBT_METHOD_NONE, iTriListLength / 3 * (UInt16)uiParticles, 0, 0, 0));
#else
        int iVerts = usSrcVerts;
        uiVertsPerParticle = usSrcVerts;
        UInt16 usMax = (UInt16)(0xFFFF / iVerts);
        if ((UInt16)uiCount >= usMax)
            uiCount = usMax;
        int iParticles = (UInt16)uiCount;
        uiParticles = iParticles;
        NiPoint3* pVerts = new NiPoint3[iParticles * iVerts];
        NiPoint2* pUV = new NiPoint2[iParticles * iVerts];
        int iTriListLength = usTriListLength;
        UInt16* pTris = new UInt16[iParticles * iTriListLength];
        int iTri = 0;
        UInt16 usBase = 0;
        NiPoint3* pDestVerts = pVerts;
        NiPoint2* pDestUV = pUV;
        for (int iParticle = iParticles; iParticle > 0; iParticle--)
        {
            for (int j = 0; j < iVerts; j++)
            {
                pDestVerts[j] = pSrcVerts[j];
                pDestUV[j] = pSrcUV[j];
            }
            for (int j = 0; j < iTriListLength; j++)
                pTris[iTri++] = pSrcTris[j] + usBase;
            pDestUV += iVerts;
            pDestVerts += iVerts;
            usBase += iVerts;
        }
        pShape = new NiTriShape(new NiTriShapeDynamicData(iParticles * iVerts, pVerts, 0, 0, pUV, 1,
            NiGeometryData::NBT_METHOD_NONE, iTriListLength / 3 * iParticles, pTris, 0, 0));
#endif
    }
    else
    {
        UInt32 i = 0;
        for (;;)
        {
            NiPSysModifier* pModifier = apParticleSystem->GetModifierAt(i++);
            if (!pModifier)
                break;
            if (pModifier->IsKindOf(&NiPSysRotationModifier::ms_RTTI))
            {
                fRotSpeed = ((NiPSysRotationModifier*)pModifier)->GetInitialRotSpeed();
                break;
            }
        }
        pSource = apParticleSystem;
#ifdef XENON // one two-triangle quad drawn per particle
        if ((UInt16)uiCount >= 0xFFFF / 6)
            uiCount = 0xFFFF / 6;
        UInt16 uiQuads = (UInt16)uiCount;
        uiParticles = uiQuads;
        NiPoint3* pVerts = new NiPoint3[6];
        NiPoint2* pUV = new NiPoint2[6];
        float fRadius = pEmitter->GetInitialRadius();
        pVerts[0] = Precip_Point3(-1.0f, 0.0f, -1.0f) * fRadius;
        pVerts[1] = Precip_Point3(1.0f, 0.0f, -1.0f) * fRadius;
        pVerts[2] = Precip_Point3(1.0f, 0.0f, 1.0f) * fRadius;
        pVerts[3] = Precip_Point3(-1.0f, 0.0f, 1.0f) * fRadius;
        pVerts[4] = Precip_Point3(-1.0f, 0.0f, -1.0f) * fRadius;
        pVerts[5] = Precip_Point3(1.0f, 0.0f, 1.0f) * fRadius;
        pUV[0] = Precip_Point2(0.0f, 1.0f);
        pUV[1] = Precip_Point2(1.0f, 1.0f);
        pUV[2] = Precip_Point2(1.0f, 0.0f);
        pUV[3] = Precip_Point2(0.0f, 0.0f);
        pUV[4] = Precip_Point2(0.0f, 1.0f);
        pUV[5] = Precip_Point2(1.0f, 0.0f);
        pShape = new NiTriShape(new NiTriShapeDynamicData(6, pVerts, 0, 0, pUV, 1,
            NiGeometryData::NBT_METHOD_NONE, uiQuads * 2, 0, 0, 0));
#else
        uiVertsPerParticle = 4;
        if ((UInt16)uiCount >= 0x3FFF)
            uiCount = 0x3FFF;
        UInt16 uiQuads = (UInt16)uiCount;
        uiParticles = uiQuads;
        NiPoint3* pVerts = new NiPoint3[uiQuads * 4];
        NiPoint2* pUV = new NiPoint2[uiQuads * 4];
        UInt16* pTris = new UInt16[uiQuads * 2 * 3];
        for (UInt16 i = 0; i < uiQuads; i++)
        {
            float fRadius = pEmitter->GetInitialRadius();
            pVerts[i * 4 + 0] = Precip_Point3(-1.0f, 0.0f, -1.0f) * fRadius;
            pVerts[i * 4 + 1] = Precip_Point3(1.0f, 0.0f, -1.0f) * fRadius;
            pVerts[i * 4 + 2] = Precip_Point3(1.0f, 0.0f, 1.0f) * fRadius;
            pVerts[i * 4 + 3] = Precip_Point3(-1.0f, 0.0f, 1.0f) * fRadius;
            pUV[i * 4 + 0] = Precip_Point2(0.0f, 1.0f);
            pUV[i * 4 + 1] = Precip_Point2(1.0f, 1.0f);
            pUV[i * 4 + 2] = Precip_Point2(1.0f, 0.0f);
            pUV[i * 4 + 3] = Precip_Point2(0.0f, 0.0f);
            UInt16 usBase = (UInt16)(i * 4);
            pTris[i * 6 + 0] = usBase;
            pTris[i * 6 + 1] = usBase + 1;
            pTris[i * 6 + 2] = usBase + 2;
            pTris[i * 6 + 3] = usBase + 3;
            pTris[i * 6 + 4] = usBase;
            pTris[i * 6 + 5] = usBase + 2;
        }
        pShape = new NiTriShape(new NiTriShapeDynamicData(uiQuads * 4, pVerts, 0, 0, pUV, 1,
            NiGeometryData::NBT_METHOD_NONE, uiQuads * 2, pTris, 0, 0));
#endif
    }
    if (!pShape)
        return 0;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fSpeed = (float)(rand() / 32767.0f) - 0.5f;
#else
    float fSpeed = (float)(rand() / 32767.0) - 0.5;
#endif
    fSpeed = fSpeed * pEmitter->GetSpeedVar() + pEmitter->GetSpeed();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fDeclination = (float)(rand() * 2.0f / 32767.0f - 1.0f) * pEmitter->m_fDeclinationVar
#else
    float fDeclination = (float)(rand() * 2.0 / 32767.0 - 1.0) * pEmitter->m_fDeclinationVar
#endif
        + pEmitter->GetDeclination();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fPlanarAngle = (float)(rand() * 2.0f / 32767.0f - 1.0f) * pEmitter->m_fPlanarAngleVar
#else
    float fPlanarAngle = (float)(rand() * 2.0 / 32767.0 - 1.0) * pEmitter->m_fPlanarAngleVar
#endif
        + pEmitter->GetPlanarAngle();
    float fSinDeclination = (float)sin(fDeclination);
    float fCosDeclination = (float)cos(fDeclination);
    float fSinPlanar = (float)sin(fPlanarAngle);
    float fCosPlanar = (float)cos(fPlanarAngle);
    NiPoint3 kDirection;
    kDirection.x = fCosPlanar * fSinDeclination;
    kDirection.y = fSinDeclination * fSinPlanar;
    NiPoint3 kVelocity;
    kVelocity.x = kDirection.x * fSpeed;
    kVelocity.y = kDirection.y * fSpeed;
    kVelocity.z = fSpeed * fCosDeclination;
    NiPSysBoxEmitter* pBox = 0;
    NiPSysCylinderEmitter* pCylinder = 0;
    NiPSysSphereEmitter* pSphere = 0;
    NiPSysMeshEmitter* pMeshEmitter = 0;
    float fLifeSpan = pEmitter->GetLifeSpan();
    NiTransform kRelative;
    NiPoint3 kRelVelocity;
    NiPoint3 kMin;
    NiPoint3 kMax;
    if (pEmitter->IsKindOf(&NiPSysBoxEmitter::ms_RTTI))
    {
        pBox = NiDynamicCast(NiPSysBoxEmitter, pEmitter);
        NiTransform kEmitterWorld = pBox->GetEmitterObj()->GetWorldTransform();
        NiTransform kTargetWorld = pBox->GetSystemPointer()->GetWorldTransform();
        NiTransform kInverse;
        kTargetWorld.Invert(kInverse);
        kRelative = kInverse * kEmitterWorld;
        kRelVelocity = kRelative.m_Rotate * kVelocity;
        float fZ = kRelative.m_Translate.z;
        float fEndZ = fLifeSpan * kRelVelocity.z + fZ;
        float fMinZ = fZ > fEndZ ? fEndZ : fZ;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        kMin = Precip_Point3(-(pBox->GetEmitterWidth() * 0.5f), -(pBox->GetEmitterHeight() * 0.5f), fMinZ);
#else
        kMin = Precip_Point3(-(pBox->GetEmitterWidth() * 0.5), -(pBox->GetEmitterHeight() * 0.5), fMinZ);
#endif
        float fMaxZ = fZ > fEndZ ? fZ : fEndZ;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        kMax = Precip_Point3(pBox->GetEmitterWidth() * 0.5f, 0.5f * pBox->GetEmitterHeight(), fMaxZ);
#else
        kMax = Precip_Point3(pBox->GetEmitterWidth() * 0.5, 0.5 * pBox->GetEmitterHeight(), fMaxZ);
#endif
    }
    else
    {
        NiPSysVolumeEmitter* pVolume = 0;
        if (pEmitter->IsKindOf(&NiPSysSphereEmitter::ms_RTTI))
            pVolume = pSphere = NiDynamicCast(NiPSysSphereEmitter, pEmitter);
        else if (pEmitter->IsKindOf(&NiPSysCylinderEmitter::ms_RTTI))
            pVolume = pCylinder = NiDynamicCast(NiPSysCylinderEmitter, pEmitter);
        if (pVolume)
        {
            NiTransform kEmitterWorld = pVolume->GetEmitterObj()->GetWorldTransform();
            NiTransform kTargetWorld = pVolume->GetSystemPointer()->GetWorldTransform();
            NiTransform kInverse;
            kTargetWorld.Invert(kInverse);
            kRelative = kInverse * kEmitterWorld;
            kRelVelocity = kRelative.m_Rotate * kVelocity;
            float fZ = kRelative.m_Translate.z;
            float fEndZ = fLifeSpan * kRelVelocity.z + fZ;
            float fMinZ = fZ > fEndZ ? fEndZ : fZ;
            // The sphere and cylinder emitters keep their radius at the same offset.
            float fRadius = ((NiPSysSphereEmitter*)pVolume)->GetEmitterRadius();
            kMin = Precip_Point3(-fRadius, -fRadius, fMinZ);
            float fMaxZ = fZ > fEndZ ? fZ : fEndZ;
            kMax = Precip_Point3(fRadius, fRadius, fMaxZ);
        }
        else if (NiRTTI::IsObjectOfRTTIType(&NiPSysMeshEmitter::ms_RTTI, pEmitter))
        {
            pMeshEmitter = NiDynamicCast(NiPSysMeshEmitter, pEmitter);
            NiGeometry* prainGeom = pMeshEmitter->m_kGeomEmitterArray.GetEffectiveSize()
                ? (NiGeometry*)pMeshEmitter->m_kGeomEmitterArray.GetAt(0) : 0;
            NiTransform kGeometryWorld = prainGeom->GetWorldTransform();
            NiTransform kSystemWorld = apParticleSystem->GetWorldTransform();
            NiTransform kInverse;
            kSystemWorld.Invert(kInverse);
            kRelative = kInverse * kGeometryWorld;
            kRelVelocity = kRelative.m_Rotate * kVelocity;
            prainGeom = pMeshEmitter->m_kGeomEmitterArray.GetEffectiveSize()
                ? (NiGeometry*)pMeshEmitter->m_kGeomEmitterArray.GetAt(0) : 0;
            NiBound kModelBound = prainGeom->GetModelData()->GetBound();
            float fZ = kRelative.m_Translate.z;
            float fEndZ = fLifeSpan * kRelVelocity.z + fZ;
            float fMinZ = fZ > fEndZ ? fEndZ : fZ;
            kMin = Precip_Point3(kModelBound.m_kCenter.x - kModelBound.m_fRadius, kModelBound.m_kCenter.y - kModelBound.m_fRadius, fMinZ);
            float fMaxZ = fZ > fEndZ ? fZ : fEndZ;
            kMax = Precip_Point3(kModelBound.m_kCenter.x + kModelBound.m_fRadius, kModelBound.m_kCenter.y + kModelBound.m_fRadius, fMaxZ);
        }
        else
        {
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\tes shared\\sky\\Precipitation.cpp", 832);
            delete pShape;
            return 0;
        }
    }
#ifdef XENON // one position per particle, read per instance
    UInt32 uiVertices = uiParticles;
#else
    UInt32 uiVertices = uiParticles * uiVertsPerParticle;
#endif
    NiPoint3* pPositions = new NiPoint3[uiVertices];
    NiPoint3 kDrift = kRelVelocity * fLifeSpan;
    NiPoint3* pPosition = pPositions;
    for (UInt32 iParticle = uiParticles; iParticle > 0; iParticle--)
    {
        NiPoint3 kPos;
        if (pBox)
        {
            float fHeight = pBox->GetEmitterHeight();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fY = (float)(rand() / 32767.0f);
#else
            float fY = (float)(rand() / 32767.0);
#endif
            float fWidth = pBox->GetEmitterWidth();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fX = (float)(rand() / 32767.0f);
            NiPoint3 kLocal = Precip_Point3((fX - 0.5f) * fWidth, (fY - 0.5f) * fHeight, 0.0f);
#else
            float fX = (float)(rand() / 32767.0);
            NiPoint3 kLocal = Precip_Point3((fX - 0.5) * fWidth, (fY - 0.5) * fHeight, 0.0f);
#endif
            kPos = kRelative.m_Rotate * kLocal * kRelative.m_fScale + kRelative.m_Translate;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            kPos = kPos + kDrift * (float)(rand() / 32767.0f);
#else
            kPos = kPos + kDrift * (float)(rand() / 32767.0);
#endif
        }
        else if (pCylinder)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fRadius = (float)(rand() / 32767.0f) * pCylinder->GetEmitterRadius();
            float fAngle = (float)(rand() / 32767.0f) * NI_TWO_PI;
#else
            float fRadius = (float)(rand() / 32767.0) * pCylinder->GetEmitterRadius();
            float fAngle = (float)(rand() / 32767.0) * NI_TWO_PI;
#endif
            float fSin;
            float fCos;
            NiSinCos(fAngle, fSin, fCos);
            NiPoint3 kLocal = Precip_Point3(fCos * fRadius, fSin * fRadius,
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                ((float)(rand() / 32767.0f) - 0.5f) * pCylinder->GetEmitterHeight());
#else
                ((float)(rand() / 32767.0) - 0.5) * pCylinder->GetEmitterHeight());
#endif
            kPos = kRelative * kLocal;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            kPos = kPos + kDrift * (float)(rand() / 32767.0f);
#else
            kPos = kPos + kDrift * (float)(rand() / 32767.0);
#endif
        }
        else if (pSphere)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fRadius = (float)(rand() / 32767.0f) * pSphere->GetEmitterRadius();
            float fAngleA = (float)(rand() / 32767.0f) * NI_TWO_PI;
            float fAngleB = (float)(rand() / 32767.0f) * NI_TWO_PI;
#else
            float fRadius = (float)(rand() / 32767.0) * pSphere->GetEmitterRadius();
            float fAngleA = (float)(rand() / 32767.0) * NI_TWO_PI;
            float fAngleB = (float)(rand() / 32767.0) * NI_TWO_PI;
#endif
            float fSinA;
            float fCosA;
            NiSinCos(fAngleA, fSinA, fCosA);
            float fSinB;
            float fCosB;
            NiSinCos(fAngleB, fSinB, fCosB);
            kPos = kRelative * (Precip_Point3(fCosA * (fSinB * fRadius), fSinB * fRadius * fSinA, fRadius * fCosB));
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            kPos = kPos + kDrift * (float)(rand() / 32767.0f);
#else
            kPos = kPos + kDrift * (float)(rand() / 32767.0);
#endif
        }
        else
        {
            NiPoint3 kDirection2;
            pMeshEmitter->ComputeInitialPositionAndVelocity(kPos, kDirection2);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            kPos = kPos + kDrift * (float)(rand() / 32767.0f);
#else
            kPos = kPos + kDrift * (float)(rand() / 32767.0);
#endif
        }
#ifdef XENON
        *pPosition++ = kPos;
#else
        for (UInt32 i = 0; i < uiVertsPerParticle; i++)
            pPosition[i] = kPos;
        pPosition += uiVertsPerParticle;
#endif
    }
    NiAdditionalGeometryData* pAdditional = new NiAdditionalGeometryData((UInt16)uiVertices, 1, 1);
    pAdditional->SetDataBlockCount(1);
    pAdditional->SetDataBlock(0, (UInt8*)pPositions, uiVertices * sizeof(NiPoint3), true);
    delete[] pPositions;
    pAdditional->SetDataStream(0, 0, 0, 3, (UInt16)uiVertices, 0xC, 0xC);
    pShape->GetModelData()->SetAdditionalGeometryData(pAdditional);
    NiBound kModelBound = pShape->GetModelData()->GetBound();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    kModelBound.m_fRadius = (kMax.x - kMin.x) * 0.5f;
#else
    kModelBound.m_fRadius = (kMax.x - kMin.x) * 0.5;
#endif
    kModelBound.m_kCenter = Precip_Point3(0.0f, 0.0f, 0.0f);
    pShape->GetModelData()->SetBound(kModelBound);
    NiBillboardNode::FaceMode eBillboardMode = NiBillboardNode::ROTATE_ABOUT_UP;
    if (apParticleSystem->GetParent() && apParticleSystem->GetParent()->GetRTTI() == &NiBillboardNode::ms_RTTI)
        eBillboardMode = ((NiBillboardNode*)apParticleSystem->GetParent())->GetMode();
    pShape->AttachProperty(new PrecipitationShaderProperty(uiParticles, fRotSpeed, kRelVelocity,
        kMin, kMax, (PrecipitationShaderProperty::PrecipitationType)abSnow, eBillboardMode));
    if (pSource->GetProperty(NiProperty::TEXTURING))
        pShape->AttachProperty(pSource->GetProperty(NiProperty::TEXTURING));
    if (pSource->GetProperty(NiProperty::ALPHA))
        pShape->AttachProperty(pSource->GetProperty(NiProperty::ALPHA));
    if (BSShaderManager::PrepareObject(pShape, 0x1B, 0, 1))
        return pShape;
    delete pShape;
    return 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0053F1F0 XB1.2.1 0x82291B98 PC1.2 0x0053F260 PC1.1 0x00533A20 PC1.0 0x00534030 XB1.0 ?.
void Precipitation::Load(const char* apFilename)
{
    if (spCurrentPrecipRoot)
    {
        pParent->DetachChild(this->spCurrentPrecipRoot);
        spLastPrecipRoot = spCurrentPrecipRoot;
        this->spLastPrecipRoot->SetName("Last Precip Root");
        pParent->AttachChild(spLastPrecipRoot, true);
        spCurrentPrecipRoot = 0;
    }
    if (!apFilename || !*apFilename)
        return;
    NiNode* pModel = pModelLoader->LoadFile(apFilename, 0, NiBSLODNode::LOD_MULT_NONE, 1);
    if (!pModel)
        return;
    bool bSnow = !_stricmp(apFilename, "Sky\\Snow.NIF");
    pModel->UpdateDownwardPass(0.0f, false);
    spCurrentPrecipRoot = new NiNode(0);
    fBirthRate = 0.0f;
    for (UInt32 i = 0; i < pModel->m_kChildren.m_usESize; i++)
    {
        NiNode* pNode = NiDynamicCast(NiNode, pModel->GetAt(i));
        if (!pNode)
            continue;
        NiParticleSystem* pSystem = NiDynamicCast(NiParticleSystem, pNode->GetAt(0));
        if (!pSystem)
            continue;
        NiAVObject* pGeometry = CreateShaderGeometry(pSystem, pParent->GetWorldTransform(), bSnow);
        if (pGeometry)
            spCurrentPrecipRoot->AttachChild(pGeometry, true);
    }
    spCurrentPrecipRoot->SetName("Current Precip Root");
    pParent->AttachChild(spCurrentPrecipRoot, true);
    spCurrentPrecipRoot->UpdateProperties();
    spCurrentPrecipRoot->UpdateEffects();
}

// Scene node whose first child gives the water level of the sky.

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float Precipitation_Lerp(float afFrom, float afTo, UInt8 aucT)
{
    return afFrom + aucT * (1.0f / 255.0f) * (afTo - afFrom);
}

// Updates the precipitation of the sky: swaps the precipitation models with the weathers (at once while loading,
// through the queued model otherwise), fades the current precipitation in after the begin percent of the
// weather and the last one out before its end percent, and hides both under water or without a weather.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0053F4C0 XB1.2.1 0x82291E08 PC1.2 0x0053F530 PC1.1 0x00533CB0 PC1.0 0x005342C0 XB1.0 ?.
void Precipitation::Update(float afSecondsPassed)
{
    Sky* pSky = Sky::GetInstance();
    bool bHide = pSky->GetMode() == 1 || pSky->GetMode() == 0;
    TESWeather* pCurrent = pSky->GetCurrentWeather();
#if (OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)) // Xbox: pre-1.2 float path
    TESWeather* pTransition = pSky->GetLastWeather();
    float fPercent = pSky->GetCurrentWeatherPct();
#else
    float fPercent = pSky->GetCurrentWeatherPct();
    TESWeather* pTransition = pSky->GetLastWeather();
#endif
    float fBegin = pCurrent
        ? Precipitation_Lerp(0.0f, 0.999f, pCurrent->ucWeatherData[TESWeather::WD_BEGIN_PRECIP]) : 0.0f;
    float fEnd = pTransition
        ? Precipitation_Lerp(0.001f, 1.0f, pTransition->ucWeatherData[TESWeather::WD_END_PRECIP]) : 0.001f;
    if (pSaveLoadGame->GetLoading())
    {
        if (spLastPrecipRoot)
        {
            pParent->DetachChild(this->spLastPrecipRoot);
            spLastPrecipRoot = 0;
        }
        if (spCurrentPrecipRoot)
        {
            pParent->DetachChild(this->spCurrentPrecipRoot);
            spCurrentPrecipRoot = 0;
        }
        if (pSky->GetLastWeather())
            Load(pSky->GetLastWeather()->GetPrecipNIF()->GetModel());
        if (pSky->GetCurrentWeather())
            Load(pSky->GetCurrentWeather()->GetPrecipNIF()->GetModel());
    }
    else if (pQueuedModel)
    {
        TESModel* pModel = &pCurrent->precipNIF;
        if (pModel && ((TESModel*)this->pQueuedModel)->cModel.Length() == pModel->cModel.Length()
            && !_stricmp(((TESModel*)this->pQueuedModel)->GetModel(), pModel->GetModel()))
        {
            const char* pcPath = pModel->GetModel();
            if (pModelLoader->FindModel(pcPath))
            {
                this->pQueuedModel = 0;
                Load(pcPath);
                pModelLoader->ReleaseFile(pcPath);
            }
        }
        else
        {
            this->pQueuedModel = 0;
            Load(pModel);
        }
    }
    else if ((pSky->uiFlags & 3) > 0 && pCurrent)
        Load(pCurrent->GetPrecipNIF());
    if (fPercent >= 1.0f && spLastPrecipRoot)
    {
        pParent->DetachChild(spLastPrecipRoot);
        spLastPrecipRoot = 0;
    }
    fBirthRate = 0.0f;
#ifdef VIBLIVION
    static double s_dPrecipTimerRemainder = 0.0;
    static float s_fPrevPrecipTimer = 10.0f;
#endif
    if (spCurrentPrecipRoot || spLastPrecipRoot)
    {
#ifdef VIBLIVION
        if (g_fPrecipitationTimer != s_fPrevPrecipTimer)
            s_dPrecipTimerRemainder = 0.0;
        if (!_finite(g_fPrecipitationTimer) || g_fPrecipitationTimer < 10.0f)
        {
            g_fPrecipitationTimer = 10.0f;
            s_dPrecipTimerRemainder = 0.0;
        }
        if (_finite(afSecondsPassed) && afSecondsPassed > 0.0f)
        {
            double dExact = (double)g_fPrecipitationTimer + (s_dPrecipTimerRemainder + (double)afSecondsPassed);
            float fNext = (float)dExact;
            s_dPrecipTimerRemainder = dExact - (double)fNext;
            g_fPrecipitationTimer = fNext;
        }
        s_fPrevPrecipTimer = g_fPrecipitationTimer;
#else
        g_fPrecipitationTimer += afSecondsPassed;
#endif
        if (pPlayer && pPlayer->GetParentCell() && pPlayer->GetParentCell()->HasWater())
        {
#if (OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)) // Xbox: pre-1.2 float path
            if (pPlayer->GetParentCell()->GetWaterHeight() > Main::spWorldRoot->GetCameraRoot()->GetWorldTranslate().z)
#else
            double dLevel = Main::spWorldRoot->GetCameraRoot()->GetWorldTranslate().z;
            if (pPlayer->GetParentCell()->GetWaterHeight() > dLevel)
#endif
                bHide = true;
        }
        if (spCurrentPrecipRoot)
        {
            float fDensity = 0.0f;
            if (fPercent > fBegin)
#if (OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)) // Xbox: pre-1.2 float path
                fDensity = (fPercent - fBegin) / (1.0 - fBegin);
#else
                fDensity = (fPercent - fBegin) / (1.0f - fBegin);
#endif
            for (UInt32 i = 0; ; )
            {
                NiAVObject* pChild = spCurrentPrecipRoot->m_kChildren.m_usSize <= i ? 0 : spCurrentPrecipRoot->m_kChildren.m_pBase[i].m_pObject;
                i++;
                if (!pChild)
                    break;
                PrecipitationShaderProperty* pShader = (!pChild->GetProperty(NiProperty::SHADE) ? false
                    : ((BSShaderProperty*)pChild->GetProperty(NiProperty::SHADE))->GetShaderPropertyType() == 0xF)
                    ? (PrecipitationShaderProperty*)pChild->GetProperty(NiProperty::SHADE) : 0;
                if (!pShader)
                    continue;
                BS_ASSERT_LINE(NiIsKindOf(NiTriBasedGeom, pChild), "C:\\Projects\\tes4\\tes shared\\sky\\Precipitation.cpp", 320);
                BS_ASSERT_LINE(NiIsKindOf(NiTriBasedGeomData, ((NiGeometry*)pChild)->GetModelData()), "C:\\Projects\\tes4\\tes shared\\sky\\Precipitation.cpp", 322);
                NiTriBasedGeomData* pData = (NiTriBasedGeomData*)((NiGeometry*)pChild)->GetModelData();
                UInt16 usPerParticle = pData->GetTriangleCount() / pShader->iParticleCount;
                UInt16 usActive = (UInt16)(pShader->iParticleCount * fDensity);
                if ((UInt16)(usActive * usPerParticle) != pData->GetActiveTriangleCount())
                {
                    pData->SetActiveTriangleCount(usActive * usPerParticle);
                    if (usActive > 0)
                        pData->SetActiveVertexCount(pData->GetVertexCount());
                    else
                        pData->SetActiveVertexCount(0);
                }
                fBirthRate = pShader->iParticleCount * fDensity + fBirthRate;
            }
        }
        if (spLastPrecipRoot)
        {
            float fDensity = 0.0f;
            if (fPercent < fEnd)
                fDensity = 1.0f - fPercent / fEnd;
            for (UInt32 i = 0; ; )
            {
                NiAVObject* pChild = spLastPrecipRoot->m_kChildren.m_usSize <= i ? 0 : spLastPrecipRoot->m_kChildren.m_pBase[i].m_pObject;
                i++;
                if (!pChild)
                    break;
                PrecipitationShaderProperty* pShader = (!pChild->GetProperty(NiProperty::SHADE) ? false
                    : ((BSShaderProperty*)pChild->GetProperty(NiProperty::SHADE))->GetShaderPropertyType() == 0xF)
                    ? (PrecipitationShaderProperty*)pChild->GetProperty(NiProperty::SHADE) : 0;
                if (!pShader)
                    continue;
                BS_ASSERT_LINE(NiIsKindOf(NiTriBasedGeom, pChild), "C:\\Projects\\tes4\\tes shared\\sky\\Precipitation.cpp", 374);
                BS_ASSERT_LINE(NiIsKindOf(NiTriBasedGeomData, ((NiGeometry*)pChild)->GetModelData()), "C:\\Projects\\tes4\\tes shared\\sky\\Precipitation.cpp", 376);
                NiTriBasedGeomData* pData = (NiTriBasedGeomData*)((NiGeometry*)pChild)->GetModelData();
                UInt16 usPerParticle = pData->GetTriangleCount() / pShader->iParticleCount;
                UInt16 usActive = (UInt16)(pShader->iParticleCount * fDensity);
                if ((UInt16)(usActive * usPerParticle) != pData->GetActiveTriangleCount())
                {
                    pData->SetActiveTriangleCount(usActive * usPerParticle);
                    if (usActive > 0)
                        pData->SetActiveVertexCount(pData->GetVertexCount());
                    else
                        pData->SetActiveVertexCount(0);
                }
                fBirthRate = pShader->iParticleCount * fDensity + fBirthRate;
            }
        }
    }
#ifdef VIBLIVION
    else
    {
        g_fPrecipitationTimer = 10.0f;
        s_dPrecipTimerRemainder = 0.0;
        s_fPrevPrecipTimer = 10.0f;
    }
#endif
    if (spCurrentPrecipRoot)
    {
        if (bHide)
            spCurrentPrecipRoot->SetAppCulled(true);
        else
            spCurrentPrecipRoot->SetAppCulled(false);
    }
    if (spLastPrecipRoot)
    {
        if (bHide)
            spLastPrecipRoot->SetAppCulled(true);
        else
            spLastPrecipRoot->SetAppCulled(false);
    }
}

class NiAVObject;
class TESObjectREFR;


NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);
NiLines* MakeLine(const NiPoint3& aStart, const NiColorA& aStartColor, const NiPoint3& aEnd, const NiColorA& aEndColor);
// Builds a box of the given extents in a colour.

// Declarations of code that stayed in its original file.
bool PickDistanceRecursive(NiPick* apPick, NiPoint3* apOrigin, NiPoint3* apDirection, float afRadius, NiAVObject* apObject);
__declspec(noreturn) void ThrowVectorLengthError();

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiNode* Main::WeatherRootNode()
{
    return spWeatherRoot;
}
