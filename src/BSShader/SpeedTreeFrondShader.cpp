// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/speedtreefrondshader.cpp).
#include "BSShader/SpeedTreeBranchShader.h"
#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiMain/WorldSnap.h"
#endif
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Oblivion/BSFogProperty.h"
#include "Types.h"
#include "BSShader/GethitShader.h"

// FUNCTION PC1.2.1 0x0080E980 XB1.2.1 0x82729F40 PC1.2 0x0081DDB0 PC1.1 0x008AD410 PC1.0 0x008AC8A0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0080E0B0 XB1.2.1 0x82729560 PC1.2 0x0081D4C0 PC1.1 0x008ACB30 PC1.0 0x008ABFC0 XB1.0 ?.
SInt32 SpeedTreeFrondShader::GetShaderType()
{
    return 0x13;
}

// GLOBAL PC1.2.1 0x00B47780 XB1.2.1 0x82A8BCE0 PC1.2 0x00BA3300 PC1.1 0x00B6D6F0 PC1.0 0x00B53A68 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(SpeedTreeFrondShader, NiD3DDefaultShader);


// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080E500 XB1.2.1 0x82729950 PC1.2 0x0081D910 PC1.1 0x008ACF90 PC1.0 0x008AC420 XB1.0 ?.
void SpeedTreeFrondShader::CreateConstantMaps()
{
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("WorldViewProjTranspose", 0x20000009, 0, 0, 4, 0, 0, 0, 0, false);
        m_spVertexConstantMap->AddEntry("Ambient Color", 0x10000007, 0, 5, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[0].r, false);
        m_spVertexConstantMap->AddEntry("Diff Color 0", 0x10000007, 0, 6, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[1], false);
        m_spVertexConstantMap->AddEntry("Diff Color 1", 0x10000007, 0, 7, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[2], false);
        m_spVertexConstantMap->AddEntry("DirectronalLightDir", 0x10000007, 0, 8, 1, "", 0x10, 4, afDirectionalLightDir, false);
        m_spVertexConstantMap->AddEntry("PointLightPos", 0x10000007, 0, 9, 1, "", 0x10, 4, afPointLightPos, false);
        m_spVertexConstantMap->AddEntry("LightRadius", 0x10000007, 0, 0xA, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[17], false);
        m_spVertexConstantMap->AddEntry("FogParam | ShadowVolumeFatness", 0x10000007, 0, 0xE, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[26], false);
        m_spVertexConstantMap->AddEntry("FogColor | ShadowVolumeExtrudeDistance", 0x10000007, 0, 0xF, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[27], false);
        if (BSShaderManager::bHDR)
            m_spVertexConstantMap->AddEntry("Tree Dimmer", 0x10000004, 0, 0x10, 1, "", 4, 4, &BSShaderManager::fTreeDimmer, false);
        SpeedTreeShader::SetShaderConstants(m_spVertexConstantMap, 0x11);
    }
}


// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0080DDA0 XB1.2.1 ? PC1.2 0x0081D1B0 PC1.1 0x008AC840 PC1.0 0x008ABCD0 XB1.0 ?.
UInt32 SpeedTreeFrondShader::SetupTransformations(NiGeometry* geometry, const NiSkinInstance* skin, const NiSkinPartition::Partition* partition, NiGeometryData::RendererData* rendererData, const NiPropertyState* state, const NiDynamicEffectState* effects, const NiTransform& world, const NiBound& worldBound)
{
    m_pkD3DRenderer->SetModelTransform(world, false);
    const float* pWorld = (const float*)&world;
    D3DXMATRIX kMatrix;
    kMatrix._11 = pWorld[0] * world.m_fScale;
    kMatrix._12 = pWorld[3] * world.m_fScale;
    kMatrix._13 = pWorld[6] * world.m_fScale;
    kMatrix._21 = pWorld[1] * world.m_fScale;
    kMatrix._22 = pWorld[4] * world.m_fScale;
    kMatrix._23 = pWorld[7] * world.m_fScale;
    kMatrix._31 = pWorld[2] * world.m_fScale;
    kMatrix._32 = pWorld[5] * world.m_fScale;
    kMatrix._33 = pWorld[8] * world.m_fScale;
    kMatrix._41 = pWorld[9];
    kMatrix._42 = pWorld[10];
    kMatrix._43 = pWorld[11];
    kMatrix._14 = 0.0f;
    kMatrix._24 = 0.0f;
    kMatrix._34 = 0.0f;
    kMatrix._44 = 1.0f;
    D3DXMATRIX kInverse;
    D3DXMatrixInverse(&kInverse, 0, &kMatrix);
    D3DXVECTOR3 kDirection(-BSShaderLightingProperty::pShaderLightConstants[17].r, -BSShaderLightingProperty::pShaderLightConstants[17].g, -BSShaderLightingProperty::pShaderLightConstants[17].b);
    D3DXVECTOR3 kTransformed;
    D3DXVec3TransformNormal(&kTransformed, &kDirection, &kInverse);
    D3DXVec3Normalize(&kDirection, &kTransformed);
    *(D3DXVECTOR4*)afDirectionalLightDir = D3DXVECTOR4(kDirection.x, kDirection.y, kDirection.z, 0.0f);

    D3DXVECTOR3 kPosition(BSShaderLightingProperty::pShaderLightConstants[9].r, BSShaderLightingProperty::pShaderLightConstants[9].g, BSShaderLightingProperty::pShaderLightConstants[9].b);
    D3DXVECTOR3 kViewPosition;
    D3DXVec3TransformCoord(&kViewPosition, &kPosition, &kInverse);
    *(D3DXVECTOR4*)afPointLightPos = D3DXVECTOR4(kViewPosition.x, kViewPosition.y, kViewPosition.z, 1.0f);
    return 0;
}

// FUNCTION PC1.2.1 0x0080E8C0 XB1.2.1 0x82729EB8 PC1.2 0x0081DCF0 PC1.1 0x008AD360 PC1.0 0x008AC7F0 XB1.0 ?.
SpeedTreeFrondShader::SpeedTreeFrondShader()
{
    afPointLightPos[0] = 0.0f;
    afPointLightPos[1] = 0.0f;
    afPointLightPos[2] = 0.0f;
    afPointLightPos[3] = 0.0f;
    afDirectionalLightDir[0] = 0.0f;
    afDirectionalLightDir[1] = 0.0f;
    afDirectionalLightDir[2] = 0.0f;
    afDirectionalLightDir[3] = 0.0f;
}


// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080E0C0 XB1.2.1 0x82729568 PC1.2 0x0081D4D0 PC1.1 0x008ACB40 PC1.0 0x008ABFD0 XB1.0 ?.
void SpeedTreeFrondShader::LoadShaders()
{
    char ptempFName[0x104];
    char pcacheFName[0x104];
    SInt32 i;
    BSShader::tshader pvs1Shader[4];
    BSShader::tshader pps1Shader
[2];
    pvs1Shader[0].pFilename = "speedtree\\frond.v.hlsl";
    pvs1Shader[0].pMacros[0].Name = 0;
    pvs1Shader[0].pMacros[0].Definition = 0;
    pvs1Shader[0].pMacros[1].Name = 0;
    memset(&pvs1Shader[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pvs1Shader[1].pFilename = "speedtree\\frond.v.hlsl";
    pvs1Shader[1].pMacros[0].Name = "FOG";
    pvs1Shader[1].pMacros[0].Definition = "";
    pvs1Shader[1].pMacros[1].Name = 0;
    pvs1Shader[1].pMacros[1].Definition = 0;
    memset(&pvs1Shader[1].pMacros[2].Name, 0, BSSHADER_MACRO_TAIL(2, Name));
    pvs1Shader[2].pFilename = "speedtree\\frond.v.hlsl";
    pvs1Shader[2].pMacros[0].Name = "PT";
    pvs1Shader[2].pMacros[0].Definition = "";
    pvs1Shader[2].pMacros[1].Name = 0;
    pvs1Shader[2].pMacros[1].Definition = 0;
    memset(&pvs1Shader[2].pMacros[2].Name, 0, BSSHADER_MACRO_TAIL(2, Name));
    pvs1Shader[3].pFilename = "speedtree\\frond.v.hlsl";
    pvs1Shader[3].pMacros[0].Name = "PT";
    pvs1Shader[3].pMacros[0].Definition = "";
    pvs1Shader[3].pMacros[1].Name = "FOG";
    pvs1Shader[3].pMacros[1].Definition = "";
    pvs1Shader[3].pMacros[2].Name = 0;
    memset(&pvs1Shader[3].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pps1Shader
[0].pFilename = "speedtree\\frond.p.hlsl";
    pps1Shader
[0].pMacros[0].Name = 0;
    pps1Shader
[0].pMacros[0].Definition = 0;
    pps1Shader
[0].pMacros[1].Name = 0;
    memset(&pps1Shader
[0].pMacros[1].Definition, 0, 0x3C);
    pps1Shader
[1].pFilename = "speedtree\\frond.p.hlsl";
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
            sprintf(pcacheFName, "STFROND%03i.vso", i);
            aspVertexShaders[i] = BSShader::CompileVertexShaderHLSL(ptempFName, pvs1Shader[i].pMacros, "vs_1_1", pcacheFName, 0, 0);
        }
        else
            aspVertexShaders[i] = 0;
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
                sprintf(pcacheFName, "STFROND2%03i.pso", i);
                aspPixelShaders[i] = BSShader::CompilePixelShaderHLSL(ptempFName, pps1Shader
[i].pMacros, "ps_2_0", pcacheFName, 0, 0);
            }
            else
                aspPixelShaders[i] = 0;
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
                sprintf(pcacheFName, "STFROND%03i.pso", i);
                aspPixelShaders[i] = BSShader::CompilePixelShaderHLSL(ptempFName, pps1Shader
[i].pMacros, "ps_1_3", pcacheFName, 0, 0);
            }
            else
                aspPixelShaders[i] = 0;
        }
    }
}

// Builds the frond pass with one texture stage and the frond vertex and pixel shaders.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080E730 XB1.2.1 0x82729F90 PC1.2 0x0081DB40 PC1.1 0x008AD1E0 PC1.0 0x008AC670 XB1.0 ?.
void SpeedTreeFrondShader::LoadStagesAndPasses()
{
    NiD3DPassPtr& spPass = spPass94;
    spPass = NiD3DPass::CreateNewPass();
    NiPointer<NiD3DTextureStage> spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spPass->AppendStage(spStage);
    spPass->m_spVertexShader = (NiD3DVertexShader*)aspVertexShaders[0];
    spPass->m_spPixelShader = (NiD3DPixelShader*)aspPixelShaders[0];
}


// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0080E9A0 XB1.2.1 0x8272A270 PC1.2 0x0081DDD0 PC1.1 0x008AD430 PC1.0 0x008AC8C0 XB1.0 ?.
UInt32 SpeedTreeFrondShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    NiPropertyState* pState = (NiPropertyState*)apState;
    const NiAlphaProperty* pAlpha = (const NiAlphaProperty*)pState->GetAt(0);
    m_pkD3DRenderState->ApplyAlpha(pAlpha);
    const NiStencilProperty* pStencil = (const NiStencilProperty*)pState->GetAt(5);
    m_pkD3DRenderState->ApplyStencil(pStencil);
    const NiZBufferProperty* pZBuffer = (const NiZBufferProperty*)pState->GetAt(9);
    m_pkD3DRenderState->ApplyZBuffer(pZBuffer);
    const NiWireframeProperty* pWireframe = (const NiWireframeProperty*)pState->GetAt(8);
    m_pkD3DRenderState->ApplyWireframe(pWireframe);
    BSFogProperty* pFog = (BSFogProperty*)apState->GetFog();
    bool bFog = false;
    if (pFog)
    {
        float fNear = pFog->Start;
        float fFar = pFog->End;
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
        if (fDist > fNear || fDist + arWorldBound.GetRadius() > fNear)
        {
            float fDiff = fFar - fNear;
            NiColor kColor = pFog->GetFogColor();
            BSShaderLightingProperty::pShaderLightConstants[26] = NiColorA(fFar, fDiff, 0.0f, 0.0f);
            BSShaderLightingProperty::pShaderLightConstants[27] = NiColorA(kColor.r, kColor.g, kColor.b, 0.0f);
            bFog = true;
        }
    }
    if (BSShaderManager::bLiteBrite)
        SetLightColorSlot(0, NiColorA(1.0f, 1.0f, 1.0f, 1.0f));
    BSShaderProperty* pProperty = (BSShaderProperty*)apState->GetShade();
    UInt32 uiMatch = !pProperty ? 0 : pProperty->GetShaderPropertyType() == 8;
    SpeedTreeShaderLightingProperty* pShaderProperty = uiMatch ? (SpeedTreeShaderLightingProperty*)pProperty : 0;
    NiRenderer* pkRenderer = (NiRenderer*)BSShaderManager::pRenderer;
    NiD3DRenderer* pRenderer;
    if (!pkRenderer)
        pRenderer = 0;
    else
        pRenderer = (NiD3DRenderer*)pkRenderer->DynamicCast(&NiD3DRenderer::ms_RTTI);
    if (pShaderProperty && pRenderer)
    {
        NiD3DPassPtr& spPass = spPass94;
        NiPointer<NiD3DTextureStage> spStage = spPass->GetStage(0);
        ((NiD3DTextureStage*)spStage)->SetTexture(pShaderProperty->GetBaseTexture());
        if (pShaderProperty->GetNumberofActiveLights() == 0)
        {
            if (bFog)
            {
                ((NiD3DPass*)(NiD3DPass*)spPass)->SetVertexShader(aspVertexShaders[1]);
                ((NiD3DPass*)(NiD3DPass*)spPass)->SetPixelShader(aspPixelShaders[1]);
            }
            else
            {
                ((NiD3DPass*)(NiD3DPass*)spPass)->SetVertexShader(aspVertexShaders[0]);
                ((NiD3DPass*)(NiD3DPass*)spPass)->SetPixelShader(aspPixelShaders[0]);
            }
        }
        else
        {
            if (bFog)
            {
                ((NiD3DPass*)(NiD3DPass*)spPass)->SetVertexShader(aspVertexShaders[3]);
                ((NiD3DPass*)(NiD3DPass*)spPass)->SetPixelShader(aspPixelShaders[1]);
            }
            else
            {
                ((NiD3DPass*)(NiD3DPass*)spPass)->SetVertexShader(aspVertexShaders[2]);
                ((NiD3DPass*)(NiD3DPass*)spPass)->SetPixelShader(aspPixelShaders[0]);
            }
        }
        if ((UInt16)BSShaderManager::usRenderMode == 4)
        {
            { NiD3DPass* pPass = spPass; if (!pPass->m_pkRenderStateGroup) pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup(); pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_STENCILENABLE, 1, false); }
            { NiD3DPass* pPass = spPass; if (!pPass->m_pkRenderStateGroup) pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup(); pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_STENCILFUNC, D3DCMP_ALWAYS, false); }
            { NiD3DPass* pPass = spPass; if (!pPass->m_pkRenderStateGroup) pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup(); pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_INCR, false); }
            { NiD3DPass* pPass = spPass; if (!pPass->m_pkRenderStateGroup) pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup(); pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP, false); }
            { NiD3DPass* pPass = spPass; if (!pPass->m_pkRenderStateGroup) pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup(); pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP, false); }
        }
        else
        {
            NiD3DPass* pPass = spPass;
            if (!pPass->m_pkRenderStateGroup)
                pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
            pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_STENCILENABLE, 0, false);
        }
        { NiD3DPass* pPass = spPass; if (!pPass->m_pkRenderStateGroup) pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup(); pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false); }
#ifndef XENON
        { NiD3DPass* pPass = spPass; if (!pPass->m_pkRenderStateGroup) pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup(); pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_FOGENABLE, 0, false); }
#endif
        m_kPasses.SetAt(m_uiPassCount, spPass);
        ++m_uiPassCount;
    }
    return 0;
}

// FUNCTION PC1.2.1 0x0080DF80 XB1.2.1 0x82729350 PC1.2 0x0081D390 PC1.1 0x008ACA10 PC1.0 0x008ABEA0 XB1.0 ?.
SpeedTreeFrondShader::~SpeedTreeFrondShader()
{
    for (UInt32 i = 0; i < 4; ++i)
        aspVertexShaders[i] = 0;
    for (UInt32 i = 0; i < 2; ++i)
        aspPixelShaders[i] = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080EE10 XB1.2.1 0x8272A088 PC1.2 0x0081E240 PC1.1 0x008AD860 PC1.0 0x008ACCF0 XB1.0 ?.
BSShaderManager::SDInfo* SpeedTreeFrondShader::CreateShader()
{
    SpeedTreeFrondShader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 5, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 3, 3, 2, 0);
    pPair->spShaderDecl->SetEntry(2, 5, 4, 3, 0);
    pPair->spShaderDecl->SetEntry(3, 7, 5, 1, 0);
    pPair->spShaderDecl->SetEntry(0, 4, 8, 0x80000000, 3, 2, 0, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pshader = new SpeedTreeFrondShader;
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pshader->CreateConstantMaps();
    pPair->spShader = pshader;
    ((SpeedTreeFrondShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
bool SpeedTreeFrondShader::SetupGeometry(NiGeometry* apGeometry)
{
    return false;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x007AF800 XB1.2.1 ? PC1.2 0x0081DCD0 PC1.1 F0x0085E580 PC1.0 F0x0085E3B0 XB1.0 ?.
void SpeedTreeFrondShader::ClearPassStages()
{
    ClearPass(spPass94);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x0080DD90 XB1.2.1 ? PC1.2 F0x007FF350 PC1.1 F0x008943F0 PC1.0 F0x0088BAB0 XB1.0 ?.
void SpeedTreeFrondShader::ReloadShaders()
{
    LoadShaders();
}
