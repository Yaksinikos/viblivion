// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/speedtreeleafshader.cpp).
#include "BSShader/BlurShader.h"
#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiMain/WorldSnap.h"
#endif
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/CopyShader.h"
#include "BSShader/DebugShader.h"
#include "BSShader/DistantLODShader.h"
#include "BSShader/GeometryDecalShader.h"
#include "BSShader/GethitShader.h"
#include "BSShader/HairShader.h"
#include "BSShader/HDRShader.h"
#include "BSShader/Lighting30Shader.h"
#include "BSShader/MapShader.h"
#include "BSShader/MenuBGShader.h"
#include "BSShader/ParallaxShader.h"
#include "BSShader/ParticleShader.h"
#include "BSShader/PrecipitationShader.h"
#include "BSShader/RefractionShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SkinShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/SpeedTreeLeafShaderProperty.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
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
#ifdef VIBLIVION
#include <float.h>
static double s_dRockTime = 0.0;
static double s_dRustleTime = 0.0;
static double s_dRockTimeDraw = 0.0;
static double s_dRustleTimeDraw = 0.0;
static float s_fPrevRockTime = 0.0f;
static float s_fPrevRustleTime = 0.0f;
static float s_fRockWindPowerNext = 0.0f;
static float s_fRustleWindPowerNext = 0.0f;
static bool s_bLeafWindPending = false;
// Exact hardware period of STLEAF000/001.vso (`mad r2.w, r1.w, 0.499999553f, 0.25f; expp r6.y, r2.w`).
static const double kLeafShaderExppPeriod = 1.0 / (double)0.499999553f;
#endif
#include <new>
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "BSShader/TallGrassShaderProperty.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include <windows.h>
#include "BSShader/PrecipitationShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <intrin.h>
#include "Types.h"
#include "BSShader/ShadowSceneNode.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

// FUNCTION PC1.2.1 0x007F1390 XB1.2.1 0x8270B400 PC1.2 0x008005F0 PC1.1 0x00895730 PC1.0 0x00895490 XB1.0 ?.

// INIT PC1.2.1 0x00A11A20 XB1.2.1 ? PC1.2 0x00A04FF0 PC1.1 0x009EE6C0 PC1.0 0x009DD070 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46798 XB1.2.1 0x82A8AFD8 PC1.2 0x00BA2318 PC1.1 0x00B6C768 PC1.0 0x00B52AE0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(SpeedTreeLeafShader, NiD3DDefaultShader);

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1150 XB1.2.1 0x8270B290 PC1.2 0x008003B0 PC1.1 0x008954B0 PC1.0 0x00895210 XB1.0 ?.
void SpeedTreeLeafShader::ClearPassStages()
{
    ClearPass(sp1StagePass);
}

// Light object the leaf shader samples.
// Leaf shader light vectors. Names unknown.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F07D0 XB1.2.1 0x8270AE58 PC1.2 0x007FFA30 PC1.1 0x00894AC0 PC1.0 0x00894820 XB1.0 ?.
void SpeedTreeLeafShader::CreateConstantMaps()
{
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("WorldViewProjTranspose", 0x20000009, 0, 0, 4, 0, 0, 0, 0, false);
        m_spVertexConstantMap->AddEntry("Ambient Color", 0x10000007, 0, 5, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[0].r, false);
        m_spVertexConstantMap->AddEntry("Diff Color 0", 0x10000007, 0, 6, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[1], false);
        m_spVertexConstantMap->AddEntry("Diff Color 1", 0x10000007, 0, 7, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[2], false);
        m_spVertexConstantMap->AddEntry("FogParam | ShadowVolumeFatness", 0x10000007, 0, 8, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[26], false);
        m_spVertexConstantMap->AddEntry("FogColor | ShadowVolumeExtrudeDistance", 0x10000007, 0, 9, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[27], false);
        if (BSShaderManager::bHDR)
            m_spVertexConstantMap->AddEntry("Tree Dimmer", 0x10000004, 0, 0xA, 1, "", 4, 4, &BSShaderManager::fTreeDimmer, false);
        m_spVertexConstantMap->AddEntry("grouped constants", 0x10000009, 0, 0xB, 6, "", 0x60, 4, pGroupedVertexConstants, false);
        SpeedTreeShader::SetShaderConstants(m_spVertexConstantMap, 0x11);
        m_spVertexConstantMap->AddEntry("leaf data", 0x10000009, 0, 0x22, 0x30, "", 0x300, 4, pLeafMaps, false);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F13B0 XB1.2.1 0x8270BCB0 PC1.2 0x00800610 PC1.1 0x00895750 PC1.0 0x008954B0 XB1.0 ?.
UInt32 SpeedTreeLeafShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apBuffData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& aWorld, const NiBound& aWorldBound)
{
    ResetPasses();
    UpdatePipelineForInstance(apGeometry, apSkin, apBuffData, apState, apEffects, aWorld, aWorldBound);
    m_kPasses.SetAt(m_uiPassCount, sp1StagePass);
    ++m_uiPassCount;
    return 0;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F15E0 XB1.2.1 0x8270BD38 PC1.2 0x00800840 PC1.1 0x00895950 PC1.0 0x008956B0 XB1.0 ?.
UInt32 SpeedTreeLeafShader::SetupTransformations(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiSkinPartition::Partition* apPartition, NiGeometryData::RendererData* apBuffData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& aWorld, const NiBound& aWorldBound)
{
    m_pkD3DRenderer->SetModelTransform(aWorld, false);
    const float* pWorld = (const float*)&aWorld;
    D3DXMATRIX kMatrix;
    kMatrix._11 = pWorld[12] * pWorld[0];
    kMatrix._12 = pWorld[3] * pWorld[12];
    kMatrix._13 = pWorld[6] * pWorld[12];
    kMatrix._21 = pWorld[1] * pWorld[12];
    kMatrix._22 = pWorld[4] * pWorld[12];
    kMatrix._23 = pWorld[7] * pWorld[12];
    kMatrix._31 = pWorld[2] * pWorld[12];
    kMatrix._32 = pWorld[5] * pWorld[12];
    kMatrix._33 = pWorld[8] * pWorld[12];
    kMatrix._41 = pWorld[9];
    kMatrix._42 = pWorld[10];
    kMatrix._43 = pWorld[11];
    kMatrix._14 = 0.0f;
    kMatrix._24 = 0.0f;
    kMatrix._34 = 0.0f;
    kMatrix._44 = 1.0f;
    D3DXMATRIX kInverse;
    D3DXMatrixInverse(&kInverse, 0, &kMatrix);
    BSShaderProperty* pProperty = (BSShaderProperty*)apState->GetShade();
    int bLighting = !pProperty ? 0 : pProperty->GetShaderPropertyType() == 9;
    UpdatePointLights(bLighting ? (BSShaderLightingProperty*)pProperty : 0, &kInverse, pWorld[12]);
    UpdateScaleAdjustment();
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1170 XB1.2.1 ? PC1.2 0x008003D0 PC1.1 0x008954C0 PC1.0 0x00895220 XB1.0 ?.
void SpeedTreeLeafShader::UpdateScaleAdjustment()
{
    NiPoint3 kWorldUp = g_spShadowSceneCamera->GetWorldUpVector();
    NiPoint3 kWorldRight = g_spShadowSceneCamera->GetWorldRightVector();
    pGroupedVertexConstants[3].r = kWorldUp.x;
    pGroupedVertexConstants[3].g = kWorldUp.y;
    pGroupedVertexConstants[3].b = kWorldUp.z;
    pGroupedVertexConstants[3].a = 0.0f;
    pGroupedVertexConstants[2].r = kWorldRight.x;
    pGroupedVertexConstants[2].g = kWorldRight.y;
    pGroupedVertexConstants[2].b = kWorldRight.z;
    pGroupedVertexConstants[2].a = 0.0f;
}

// FUNCTION PC1.2.1 0x007F1200 XB1.2.1 0x8270B2A8 PC1.2 0x00800460 PC1.1 0x00895580 PC1.0 0x008952E0 XB1.0 ?.
SpeedTreeLeafShader::SpeedTreeLeafShader()
{
    memset(pLeafMaps, 0, sizeof(pLeafMaps));
    pGroupedVertexConstants[2] = NiColorA(1.0f, 1.0f, 1.0f, 1.0f);
    pGroupedVertexConstants[3] = NiColorA(1.0f, 1.0f, 1.0f, 1.0f);
    pGroupedVertexConstants[4] = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
    pGroupedVertexConstants[5] = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F0380 XB1.2.1 0x8270AA70 PC1.2 0x007FF5E0 PC1.1 0x00894670 PC1.0 0x008943D0 XB1.0 ?.
void SpeedTreeLeafShader::LoadShaders()
{
    SInt32 i;
    char ptempFName[0x104];
    char pcacheFName[0x104];
    BSShader::tshader pvs1Shader[4];
    BSShader::tshader pps1Shader
[2];
    pvs1Shader[0].pFilename = "speedtree\\leaf.v.hlsl";
    pvs1Shader[0].pMacros[0].Name = 0;
    pvs1Shader[0].pMacros[0].Definition = 0;
    pvs1Shader[0].pMacros[1].Name = 0;
    memset(&pvs1Shader[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pvs1Shader[1].pFilename = "speedtree\\leaf.v.hlsl";
    pvs1Shader[1].pMacros[0].Name = "FOG";
    pvs1Shader[1].pMacros[0].Definition = "";
    pvs1Shader[1].pMacros[1].Name = 0;
    pvs1Shader[1].pMacros[1].Definition = 0;
    memset(&pvs1Shader[1].pMacros[2].Name, 0, BSSHADER_MACRO_TAIL(2, Name));
    pvs1Shader[2].pFilename = "speedtree\\leaf.v.hlsl";
    pvs1Shader[2].pMacros[0].Name = "PT";
    pvs1Shader[2].pMacros[0].Definition = "";
    pvs1Shader[2].pMacros[1].Name = 0;
    pvs1Shader[2].pMacros[1].Definition = 0;
    memset(&pvs1Shader[2].pMacros[2].Name, 0, BSSHADER_MACRO_TAIL(2, Name));
    pvs1Shader[3].pFilename = "speedtree\\leaf.v.hlsl";
    pvs1Shader[3].pMacros[0].Name = "PT";
    pvs1Shader[3].pMacros[0].Definition = "";
    pvs1Shader[3].pMacros[1].Name = "FOG";
    pvs1Shader[3].pMacros[1].Definition = "";
    pvs1Shader[3].pMacros[2].Name = 0;
    memset(&pvs1Shader[3].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pps1Shader
[0].pFilename = "speedtree\\leaf.p.hlsl";
    pps1Shader
[0].pMacros[0].Name = 0;
    pps1Shader
[0].pMacros[0].Definition = 0;
    pps1Shader
[0].pMacros[1].Name = 0;
    memset(&pps1Shader
[0].pMacros[1].Definition, 0, 0x3C);
    pps1Shader
[1].pFilename = "speedtree\\leaf.p.hlsl";
    pps1Shader
[1].pMacros[0].Name = "FOG";
    pps1Shader
[1].pMacros[0].Definition = "";
    pps1Shader
[1].pMacros[1].Name = 0;
    pps1Shader
[1].pMacros[1].Definition = 0;
    memset(&pps1Shader
[1].pMacros[2].Name, 0, 0x38);
    for (i = 0; i < 4; ++i)
    {
        if (pvs1Shader[i].pFilename)
        {
            BSShader::MakePath(pvs1Shader[i].pFilename, ptempFName);
            sprintf(pcacheFName, "STLEAF%03i.vso", i);
            pVertexShader[i] = BSShader::CompileVertexShaderHLSL(ptempFName, pvs1Shader[i].pMacros, "vs_1_1", pcacheFName, 0, 0);
        }
        else
            pVertexShader[i] = 0;
    }
    if (BSShaderManager::eShaderLevel >= 2)
    {
        for (i = 0; i < 2; ++i)
        {
            if (pps1Shader
[i].pFilename)
            {
                BSShader::MakePath(pps1Shader
[i].pFilename, ptempFName);
                sprintf(pcacheFName, "STLEAF2%03i.pso", i);
                pPixelShader[i] = BSShader::CompilePixelShaderHLSL(ptempFName, pps1Shader
[i].pMacros, "ps_2_0", pcacheFName, 0, 0);
            }
            else
                pPixelShader[i] = 0;
        }
    }
    else
    {
        for (i = 0; i < 2; ++i)
        {
            if (pps1Shader
[i].pFilename)
            {
                BSShader::MakePath(pps1Shader
[i].pFilename, ptempFName);
                sprintf(pcacheFName, "STLEAF%03i.pso", i);
                pPixelShader[i] = BSShader::CompilePixelShaderHLSL(ptempFName, pps1Shader
[i].pMacros, "ps_1_3", pcacheFName, 0, 0);
            }
            else
                pPixelShader[i] = 0;
        }
    }
}

// Builds the leaf pass with one texture stage and the leaf vertex and pixel shaders.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F09D0 XB1.2.1 0x8270B450 PC1.2 0x007FFC30 PC1.1 0x00894CE0 PC1.0 0x00894A40 XB1.0 ?.
void SpeedTreeLeafShader::LoadStagesAndPasses()
{
    sp1StagePass = NiD3DPass::CreateNewPass();
    NiPointer<NiD3DTextureStage> spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
    sp1StagePass->SetStage(sp1StagePass->m_uiCurrentStage, spStage);
    sp1StagePass->m_spVertexShader = (NiD3DVertexShader*)pVertexShader[0];
    sp1StagePass->m_spPixelShader = (NiD3DPixelShader*)pPixelShader[0];
    NiD3DPass* pPass = sp1StagePass;
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, 1, false);
    pPass = sp1StagePass;
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    pPass = sp1StagePass;
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
}

// FUNCTION PC1.2.1 0x007F0250 XB1.2.1 0x8270A858 PC1.2 0x007FF4B0 PC1.1 0x00894540 PC1.0 0x008942A0 XB1.0 ?.
SpeedTreeLeafShader::~SpeedTreeLeafShader()
{
    for (UInt32 i = 0; i < 4; ++i)
        pVertexShader[i] = 0;
    for (UInt32 i = 0; i < 2; ++i)
        pPixelShader[i] = 0;
}

#define LEAF_SET_RS(a, b) { NiD3DPass* pPass = sp1StagePass; if (!pPass->m_pkRenderStateGroup) pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup(); pPass->m_pkRenderStateGroup->SetRenderState(a, b, false); }

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F0BC0 XB1.2.1 0x8270B5C8 PC1.2 0x007FFE20 PC1.1 0x00894ED0 PC1.0 0x00894C30 XB1.0 ?.
void SpeedTreeLeafShader::UpdatePipelineForInstance(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apBuffData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& aWorld, const NiBound& aWorldBound)
{
    NiPropertyState* pState = (NiPropertyState*)apState;
    const NiAlphaProperty* pAlphaProperty = (const NiAlphaProperty*)pState->GetAt(0);
    m_pkD3DRenderState->ApplyAlpha(pAlphaProperty);
    const NiZBufferProperty* pZBufferProperty = (const NiZBufferProperty*)pState->GetAt(9);
    m_pkD3DRenderState->ApplyZBuffer(pZBufferProperty);
    const NiWireframeProperty* pWireframeProperty = (const NiWireframeProperty*)pState->GetAt(8);
    m_pkD3DRenderState->ApplyWireframe(pWireframeProperty);
    BSFogProperty* pbsfog = (BSFogProperty*)apState->GetFog();
    bool bFog = false;
    if (pbsfog)
    {
        float fNear = pbsfog->Start;
        float fFar = pbsfog->End;
        NiPoint3 kEye;
        kEye.x = BSShaderLightingProperty::pShaderLightConstants[28].r;
        kEye.y = BSShaderLightingProperty::pShaderLightConstants[28].g;
        kEye.z = BSShaderLightingProperty::pShaderLightConstants[28].b;
#ifdef VIBLIVION
        NiPoint3 kDelta = SnapWorld(apGeometry).m_Translate - kEye;
#else
        NiPoint3 kDelta = apGeometry->GetWorldTranslate() - kEye;
#endif
        float fDist = kDelta.Length();
        if (fDist > fNear || fDist + aWorldBound.GetRadius() > fNear)
        {
            float fDiff = fFar - fNear;
            NiColor kfogcolor = pbsfog->GetFogColor();
            BSShaderLightingProperty::pShaderLightConstants[26] = NiColorA(fFar, fDiff, 0.0f, 0.0f);
            BSShaderLightingProperty::pShaderLightConstants[27] = NiColorA(kfogcolor.r, kfogcolor.g, kfogcolor.b, 0.0f);
            bFog = true;
        }
    }
    if (BSShaderManager::bLiteBrite)
    {
        SetLightColorSlot(0, NiColorA(1.0f, 1.0f, 1.0f, 1.0f));
        SetLightColorSlot(1, NiColorA(0.0f, 0.4f, 0.0f, 0.0f));
    }
    BSShaderProperty* pProperty = (BSShaderProperty*)apState->GetShade();
    SInt32 uiMatch = !pProperty ? 0 : pProperty->GetShaderPropertyType() == 9;
    SpeedTreeLeafShaderProperty* pstlsprop = uiMatch ? (SpeedTreeLeafShaderProperty*)pProperty : 0;
    memcpy(pLeafMaps, pstlsprop->GetLeafMaps(), sizeof(pLeafMaps));
    float fLeaf18 = pstlsprop->GetLeafData()->fRockSpeed;
#ifdef VIBLIVION
    double dRock = _finite(fLeaf18) ? fmod((double)fLeaf18 * s_dRockTimeDraw, kLeafShaderExppPeriod) : 0.0;
    if (dRock < 0.0)
        dRock += kLeafShaderExppPeriod;
    pGroupedVertexConstants[4].g = (float)dRock;
    float fLeaf1C = pstlsprop->GetLeafData()->fRustleSpeed;
    double dRustle = _finite(fLeaf1C) ? fmod((double)fLeaf1C * s_dRustleTimeDraw, kLeafShaderExppPeriod) : 0.0;
    if (dRustle < 0.0)
        dRustle += kLeafShaderExppPeriod;
    pGroupedVertexConstants[5].g = (float)dRustle;
#else
    pGroupedVertexConstants[4].g = fLeaf18 * fRockTime;
    float fLeaf1C = pstlsprop->GetLeafData()->fRustleSpeed;
    pGroupedVertexConstants[5].g = fLeaf1C * fRustleTime;
#endif
    pGroupedVertexConstants[4].b = pstlsprop->GetLeafData()->fRustle;
    pGroupedVertexConstants[5].b = pstlsprop->GetLeafData()->fRock;
    g_afSpeedTreeTreeData[0] = 0.0f;
    g_afSpeedTreeTreeData[1] = 0.0f;
    g_afSpeedTreeTreeData[2] = 0.0f;
    g_afSpeedTreeTreeData[3] = 0.0f;
    g_afSpeedTreeTreeData[1] = pstlsprop->GetLeafData()->fCurveScalar;
    NiPointer<NiD3DTextureStage> spStage = sp1StagePass.m_pObject->m_kStages.GetAt(0);
    spStage->m_pkTexture = pstlsprop->GetBaseTexture();
    if (BSShaderManager::bLiteBrite)
    {
        ((NiD3DPass*)sp1StagePass)->SetVertexShader(pVertexShader[0]);
        ((NiD3DPass*)sp1StagePass)->SetPixelShader(pPixelShader[0]);
    }
    else if (pstlsprop->GetNumberofActiveLights() == 0)
    {
        if (bFog)
        {
            ((NiD3DPass*)sp1StagePass)->SetVertexShader(pVertexShader[1]);
            ((NiD3DPass*)sp1StagePass)->SetPixelShader(pPixelShader[1]);
        }
        else
        {
            ((NiD3DPass*)sp1StagePass)->SetVertexShader(pVertexShader[0]);
            ((NiD3DPass*)sp1StagePass)->SetPixelShader(pPixelShader[0]);
        }
    }
    else if (bFog)
    {
        ((NiD3DPass*)sp1StagePass)->SetVertexShader(pVertexShader[3]);
        ((NiD3DPass*)sp1StagePass)->SetPixelShader(pPixelShader[1]);
    }
    else
    {
        ((NiD3DPass*)sp1StagePass)->SetVertexShader(pVertexShader[2]);
        ((NiD3DPass*)sp1StagePass)->SetPixelShader(pPixelShader[0]);
    }
    if ((UInt16)BSShaderManager::usRenderMode == 4)
    {
        LEAF_SET_RS(0x34, 1)
        LEAF_SET_RS(0x38, 8)
        LEAF_SET_RS(0x37, 7)
        LEAF_SET_RS(0x35, 1)
        LEAF_SET_RS(0x36, 1)
    }
    else
        LEAF_SET_RS(0x34, 0)
    LEAF_SET_RS(0xA8, 7)
    LEAF_SET_RS(0x1C, 0)
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1410 XB1.2.1 0x8270BAF0 PC1.2 0x00800670 PC1.1 0x008957B0 PC1.0 0x00895510 XB1.0 ?.
BSShaderManager::SDInfo* SpeedTreeLeafShader::CreateShader()
{
    SpeedTreeLeafShader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 4, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 3, 3, 2, 0);
    pPair->spShaderDecl->SetEntry(2, 7, 5, 1, 0);
    pPair->spShaderDecl->SetEntry(0, 3, 8, 0x80000000, 3, 2, 0, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pshader = new SpeedTreeLeafShader;
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pshader->CreateConstantMaps();
    pPair->spShader = pshader;
    ((SpeedTreeLeafShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// INIT PC1.2.1 0x00A11A40 XB1.2.1 ? PC1.2 0x00A05010 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46738 XB1.2.1 ? PC1.2 0x00BA22B8 PC1.1 0x00B6C708 PC1.0 0x00B52A80 XB1.0 ?. Name src: FNV PDB
NiColorA SpeedTreeLeafShader::pGroupedVertexConstants[6];

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
bool SpeedTreeLeafShader::SetupGeometry(NiGeometry* apGeometry)
{
    return false;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x0080DD90 XB1.2.1 ? PC1.2 F0x007FF350 PC1.1 F0x008943F0 PC1.0 F0x0088BAB0 XB1.0 ?.
void SpeedTreeLeafShader::ReloadShaders()
{
    LoadShaders();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008C16C0 XB1.2.1 ? PC1.2 F0x007199D0 PC1.1 F0x0052E3F0 PC1.0 F0x0052E980 XB1.0 ?.
SInt32 SpeedTreeLeafShader::GetShaderType()
{
    return 20;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F0100 XB1.2.1 0x8270B168 PC1.2 0x007FF360 PC1.1 0x00894400 PC1.0 0x00894160 XB1.0 ?.
void SpeedTreeLeafShader::UpdatePointLights(BSShaderLightingProperty* apSTLSProp, const void* d3dInvWorld, float afWorldScale)
{
    D3DXVECTOR3 kDirection(-BSShaderLightingProperty::pShaderLightConstants[17].r, -BSShaderLightingProperty::pShaderLightConstants[17].g, -BSShaderLightingProperty::pShaderLightConstants[17].b);
    D3DXVECTOR4 kViewDirection;
    D3DXVECTOR3 kTransformed;
    D3DXVec3TransformNormal(&kTransformed, &kDirection, (const D3DXMATRIX*)d3dInvWorld);
    D3DXVec3Normalize(&kDirection, &kTransformed);
    kViewDirection.x = kDirection.x;
    kViewDirection.y = kDirection.y;
    kViewDirection.z = kDirection.z;
    kViewDirection.w = 0.0f;
    *(D3DXVECTOR4*)&pGroupedVertexConstants[0] = kViewDirection;
    if (apSTLSProp->GetNumberofActiveLights() > 0)
    {
        D3DXVECTOR3 kPosition(BSShaderLightingProperty::pShaderLightConstants[10].r, BSShaderLightingProperty::pShaderLightConstants[10].g, BSShaderLightingProperty::pShaderLightConstants[10].b);
        D3DXVECTOR3 kViewPosition;
        D3DXVec3TransformCoord(&kViewPosition, &kPosition, (const D3DXMATRIX*)d3dInvWorld);
        pGroupedVertexConstants[1].r = kViewPosition.x;
        pGroupedVertexConstants[1].g = kViewPosition.y;
        pGroupedVertexConstants[1].b = kViewPosition.z;
        pGroupedVertexConstants[1].a = BSShaderLightingProperty::pShaderLightConstants[18].r / afWorldScale;
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F0210 XB1.2.1 0x8270A810 PC1.2 0x007FF470 PC1.1 0x00894500 PC1.0 0x00894260 XB1.0 ?.
void SpeedTreeLeafShader::UpdateWindTimers(float afRockWindPower, float afRustleWindPower, float afScaledRockTimeDelta, float afScaledRustleTimeDelta)
{
#ifdef VIBLIVION
    s_fRockWindPowerNext = afRockWindPower;
    s_fRustleWindPowerNext = afRustleWindPower;
    if (fRockTime != s_fPrevRockTime)
        s_dRockTime = _finite(fRockTime) ? (double)fRockTime : 0.0;
    if (fRustleTime != s_fPrevRustleTime)
        s_dRustleTime = _finite(fRustleTime) ? (double)fRustleTime : 0.0;
    if (_finite(afScaledRockTimeDelta))
        s_dRockTime += (double)afScaledRockTimeDelta;
    if (_finite(afScaledRustleTimeDelta))
        s_dRustleTime += (double)afScaledRustleTimeDelta;
    fRockTime = (float)s_dRockTime;
    fRustleTime = (float)s_dRustleTime;
    s_fPrevRockTime = fRockTime;
    s_fPrevRustleTime = fRustleTime;
    s_bLeafWindPending = true;
#else
    pGroupedVertexConstants[4].r = afRockWindPower;
    pGroupedVertexConstants[5].r = afRustleWindPower;
    fRockTime += afScaledRockTimeDelta;
    fRustleTime += afScaledRustleTimeDelta;
#endif
}

#ifdef VIBLIVION
void SpeedTreeLeafShader::PublishWindTimers()
{
    if (!s_bLeafWindPending)
        return;
    s_bLeafWindPending = false;
    pGroupedVertexConstants[4].r = s_fRockWindPowerNext;
    pGroupedVertexConstants[5].r = s_fRustleWindPowerNext;
    s_dRockTimeDraw = s_dRockTime;
    s_dRustleTimeDraw = s_dRustleTime;
}
#endif
