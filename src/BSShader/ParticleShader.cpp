// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/particleshader.cpp).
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
#include "BSShader/ParticleShaderProperty.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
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
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "Types.h"
#include <windows.h>

// FUNCTION PC1.2.1 0x007E44C0 XB1.2.1 0x826FF180 PC1.2 0x007F34F0 PC1.1 0x00888790 PC1.0 0x0088A2D0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007E30C0 XB1.2.1 ? PC1.2 0x007F20F0 PC1.1 0x00887340 PC1.0 0x00888E80 XB1.0 ?.
SInt32 ParticleShader::GetShaderType()
{
    return 0x19;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007E2D50 XB1.2.1 0x826FE148 PC1.2 0x007F1D80 PC1.1 0x00886FD0 PC1.0 0x00888B10 XB1.0 ?.
UInt32 ParticleShader::SetupTransformations(NiGeometry* geometry,
    const NiSkinInstance* skin, const NiSkinPartition::Partition* partition,
    NiGeometryData::RendererData* rendererData, const NiPropertyState* state,
    const NiDynamicEffectState* effects, const NiTransform& world,
    const NiBound& worldBound)
{
    return NiD3DShader::SetupTransformations(geometry, skin, partition,
        rendererData, state, effects, world, worldBound);
}

// INIT PC1.2.1 0x00A11620 XB1.2.1 ? PC1.2 0x00A04BF0 PC1.1 0x009EE530 PC1.0 0x009DCF40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46018 XB1.2.1 ? PC1.2 0x00BA1B98 PC1.1 0x00B6C008 PC1.0 0x00B52928 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(ParticleShader, NiD3DDefaultShader);

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F35F0 XB1.2.1 0x8270CE10 PC1.2 0x007F1D60 PC1.1 F0x00886FA0 PC1.0 0x00896860 XB1.0 ?.
void ParticleShader::ReloadShaders()
{
    LoadShaders();
    LoadStagesAndPasses();
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007E3AC0 XB1.2.1 ? PC1.2 0x007F2AF0 PC1.1 0x00887D30 PC1.0 0x00889870 XB1.0 ?.
void ParticleShader::ClearPassStages()
{
    ClearPass(spParticlePass);
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E30D0 XB1.2.1 0x826FE5E0 PC1.2 0x007F2100 PC1.1 F0x00896FE0 PC1.0 F0x00896D80 XB1.0 ?.
void ParticleShader::SetCurrentPass(UInt32 aPass, UInt8 aFirstPass)
{
    ePass = aPass;
    bFirstPass = aFirstPass;
}


// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E2D90 XB1.2.1 0x826FE370 PC1.2 0x007F1DC0 PC1.1 0x00887000 PC1.0 0x00888B40 XB1.0 ?.
ParticleShader::ParticleShader(NiD3DShaderDeclaration* apShaderDecl)
{
    m_bUsesNiRenderState = 1;
    ePass = BSSM_PARTICLE;
    spParticlePass = 0;
    m_spShaderDecl = apShaderDecl;
    spParticleVertexShader = 0;
    spParticlePixelShader = 0;
    fPadB0 = 0.0f;
    *(NiPoint3*)Velocity = NiPoint3(0.0f, 0.0f, 0.0f);
    *(NiPoint3*)Acceleration = NiPoint3(0.0f, 0.0f, 0.0f);
    *(NiPoint3*)Wind = NiPoint3(0.0f, 0.0f, 0.0f);
    Color1 = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
    Color2 = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
    Color3 = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
    UInt32 uiCount = ParticleShader::GetNumParticles();
    pParticleData = new ParticleData[uiCount];
    memset(pParticleData, 0, uiCount * sizeof(ParticleData));
    memset(fVars, 0, sizeof(fVars));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007E3E00 XB1.2.1 0x826FF260 PC1.2 0x007F2E30 PC1.1 0x00888040 PC1.0 0x00889B80 XB1.0 ?.
UInt32 ParticleShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    BSShaderProperty* pProperty = (BSShaderProperty*)apState->GetShade();
    UInt32 bParticle = !pProperty ? 0 : pProperty->GetShaderPropertyType() == 14;
    ParticleShaderProperty* pParticle = bParticle ? (ParticleShaderProperty*)pProperty : 0;
    if (pParticle)
    {
        NiD3DTextureStage* pStage = spParticlePass->m_kStages.GetAt(0);
        ((NiD3DTextureStage*)pStage)->SetTexture((NiTexture*)(NiRefObject*)pParticle->spBaseTexture);
        pStage->SetClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
        fVars[0] = pParticle->fTimer;
        fVars[1] = pParticle->fLifetime;
        fVars[2] = pParticle->fNormalSpeed;
        fVars[3] = pParticle->fNormalAcceleration;
        memcpy(Velocity, &pParticle->Velocity, sizeof(NiPoint3));
        memcpy(Acceleration, &pParticle->Acceleration, sizeof(NiPoint3));
        Color1 = pParticle->Color1;
        Color2 = pParticle->Color2;
        Color3 = pParticle->Color3;
        fVars[4] = pParticle->ColorTime1;
        fVars[5] = pParticle->ColorTime2;
        fVars[6] = pParticle->ColorTime3;
        fVars[7] = ParticleShader::fFOVAdjust;
        fVars[8] = pParticle->Scale1;
        fVars[9] = pParticle->Scale2;
        fVars[10] = pParticle->ScaleTime1;
        fVars[11] = pParticle->ScaleTime2;
        if (pParticle->bWorldspace)
        {
#ifdef VIBLIVION
            fVars[12] = SnapWorld(apGeometry).m_Translate.x;
            fVars[13] = SnapWorld(apGeometry).m_Translate.y;
            fVars[14] = SnapWorld(apGeometry).m_Translate.z;
#else
            fVars[12] = apGeometry->GetWorldTranslate().x;
            fVars[13] = apGeometry->GetWorldTranslate().y;
            fVars[14] = apGeometry->GetWorldTranslate().z;
#endif
        }
        else
        {
            fVars[12] = 0.0f;
            fVars[13] = 0.0f;
            fVars[14] = 0.0f;
        }
        fVars[15] = pParticle->fAlpha;
        memcpy(pParticleData, pParticle->pInstanceData, ParticleShader::GetNumParticles() << 5);
        spParticlePass->SetRenderState(D3DRS_SRCBLEND, pParticle->eSrcBlendMode, false);
        spParticlePass->SetRenderState(D3DRS_DESTBLEND, pParticle->eDestBlendMode, false);
        spParticlePass->SetRenderState(D3DRS_BLENDOP, pParticle->eBlendOperation, true);
        spParticlePass->SetRenderState(D3DRS_ZFUNC, pParticle->eZTestFunction, false);
        m_kPasses.SetAt(m_uiPassCount, spParticlePass);
        ++m_uiPassCount;
    }
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007E3130 XB1.2.1 0x826FE180 PC1.2 0x007F2160 PC1.1 0x00887390 PC1.0 0x00888ED0 XB1.0 ?.
void ParticleShader::RecreateRendererData()
{
    if (m_spShaderDecl)
    {
        spParticleVertexShader->RecreateRendererData();
        spParticlePixelShader->RecreateRendererData();
    }
    NiD3DShader::RecreateRendererData();
}

// Cached particle buffer size.
// GLOBAL PC1.2.1 0x00B4600C XB1.2.1 0x82A8A7CC PC1.2 0x00BA1B8C PC1.1 0x00B6BFFC PC1.0 0x00B5291C XB1.0 ?. Name src: FNV PDB
UInt32 ParticleShader::iNumParticles;

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007E2D60 XB1.2.1 0x826FE328 PC1.2 0x007F1D90 PC1.1 0x00886FE0 PC1.0 0x00888B20 XB1.0 ?.
UInt32 ParticleShader::GetNumParticles()
{
    if (!ParticleShader::iNumParticles)
#ifdef XENON
        // Xbox 360 only: two fewer particles per batch.
        ParticleShader::iNumParticles = BSShaderManager::eShaderLevel >= 2 ? 0x76 : 0x28;
#else
        ParticleShader::iNumParticles = BSShaderManager::eShaderLevel >= 2 ? 0x78 : 0x28;
#endif
    return ParticleShader::iNumParticles;
}

// Shared particle geometry.
// GLOBAL PC1.2.1 0x00B46014 XB1.2.1 0x82A8A7D4 PC1.2 0x00BA1B94 PC1.1 0x00B6C004 PC1.0 0x00B52924 XB1.0 ?. Name src: inferred
extern NiPointer<NiRefObject> g_spParticleGeometry;

// Name src: inferred.
// FUNCTION PC1.2.1 0x007E30F0 XB1.2.1 ? PC1.2 0x007F2120 PC1.1 0x00887350 PC1.0 0x00888E90 XB1.0 ?.
void FreeParticleGeometry()
{
    g_spParticleGeometry = 0;
}

// Index/vertex table for particle quads.
float* GetParticleIndices();

// Builds the shared quad geometry used by all particles.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007E4120 XB1.2.1 0x826FF570 PC1.2 0x007F3150 PC1.1 0x00888370 PC1.0 0x00889EB0 XB1.0 ?.
NiGeometry* ParticleShader::GetParticleGeometry()
{
    if (!BSShaderManager::eShaderLevel)
        return 0;
    if (g_spParticleGeometry == 0)
    {
        UInt16 usCount = (UInt16)ParticleShader::GetNumParticles();
        int inumTriangles = usCount * 2;
        int inumVertices = usCount * 4;
        UInt16* pusTriangles = new UInt16[inumTriangles * 3];
        NiPoint3* pkVertices = new NiPoint3[inumVertices];
        NiPoint2* pkTexCoords = new NiPoint2[inumVertices];
        for (int i = 0; i < usCount; i++)
        {
            int usBase = i * 4;
            NiPoint3 kV0; kV0.x = -1.0f; kV0.y = -1.0f; kV0.z = 0.0f;
            NiPoint3 kV1; kV1.x = 1.0f; kV1.y = -1.0f; kV1.z = 0.0f;
            NiPoint3 kV2; kV2.x = 1.0f; kV2.y = 1.0f; kV2.z = 0.0f;
            NiPoint3 kV3; kV3.x = -1.0f; kV3.y = 1.0f; kV3.z = 0.0f;
            pkVertices[i * 4 + 0] = kV0;
            pkVertices[i * 4 + 1] = kV1;
            pkVertices[i * 4 + 2] = kV2;
            pkVertices[i * 4 + 3] = kV3;
            NiPoint2 kT0; kT0.x = 0.0f; kT0.y = 0.0f;
            NiPoint2 kT1; kT1.x = 1.0f; kT1.y = 0.0f;
            NiPoint2 kT2; kT2.x = 1.0f; kT2.y = 1.0f;
            NiPoint2 kT3; kT3.x = 0.0f; kT3.y = 1.0f;
            pkTexCoords[i * 4 + 0] = kT0;
            pkTexCoords[i * 4 + 1] = kT1;
            pkTexCoords[i * 4 + 2] = kT2;
            pkTexCoords[i * 4 + 3] = kT3;
            pusTriangles[i * 6 + 0] = usBase;
            pusTriangles[i * 6 + 1] = usBase + 1;
            pusTriangles[i * 6 + 2] = usBase + 2;
            pusTriangles[i * 6 + 3] = usBase + 3;
            pusTriangles[i * 6 + 4] = usBase;
            pusTriangles[i * 6 + 5] = usBase + 2;
        }
        NiTriShapeData* pData = new NiTriShapeData(inumVertices, pkVertices, 0, 0, pkTexCoords, 1,
            NiGeometryData::NBT_METHOD_NONE, inumTriangles, pusTriangles);
        NiAdditionalGeometryData* pAdditional = new NiAdditionalGeometryData(inumVertices, 1);
        pAdditional->SetDataBlockCount(1);
        pAdditional->SetDataBlock(0, (UInt8*)GetParticleIndices(), inumVertices * 4, true);
        pAdditional->SetDataStream(0, 0, 0, 1, inumVertices, 4, 4);
        pData->SetAdditionalGeometryData(pAdditional);
        NiTriShape* pShape = new NiTriShape(pData);
        NiBound bound = pShape->GetModelData()->GetBound();
        bound.m_fRadius = 512.0f;
        pShape->GetModelData()->SetBound(bound);
        g_spParticleGeometry = (NiRefObject*)pShape;
    }
    return (NiTriShape*)(NiRefObject*)g_spParticleGeometry;
}

// GLOBAL PC1.2.1 0x00B46010 XB1.2.1 0x82A8A7D0 PC1.2 0x00BA1B90 PC1.1 0x00B6C000 PC1.0 0x00B52920 XB1.0 ?. Name src: inferred
SInt32 g_iParticleLoadedCount;

// Attaches a cloned particle quad to a node and returns its shader property.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007E45F0 XB1.2.1 0x826FFA28 PC1.2 0x007F3620 PC1.1 0x008888B0 PC1.0 0x0088A3F0 XB1.0 ?.
ParticleShaderProperty* AttachParticleQuad(NiAVObject* apGeometry, NiAVObject* apTarget)
{
    if (apGeometry)
    {
        NiNode* pParent = apGeometry->IsNode();
        if (pParent)
        {
            NiTriShape* pShape = (NiTriShape*)ParticleShader::GetParticleGeometry()->Clone();
            NiBound kBound = pShape->GetModelData()->GetBound();
            float fTwice = apTarget->GetWorldBound().m_fRadius * 2.0f;
            float fRadius = kBound.m_fRadius;
            float fMax = (fRadius > fTwice) ? fRadius : fTwice;
            kBound.m_fRadius = fMax;
            pShape->GetModelData()->SetBound(kBound);
            pParent->AttachChild(pShape, true);
            pParent->Update(0.0f, false);
            BSShaderManager::PrepareObject(pShape, 0x16, 0, 1);
            BSShaderProperty* pFound = (BSShaderProperty*)pShape->GetProperty(NiProperty::SHADE);
            BOOL bMatch = !pFound ? 0 : pFound->GetShaderPropertyType() == 0xE;
            BSShaderProperty* pProperty = bMatch ? pFound : 0;
            if (pProperty)
            {
                ParticleShader::GetParticleGeometry();
                ++g_iParticleLoadedCount;
            }
            return (ParticleShaderProperty*)pProperty;
        }
    }
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007E3D50 XB1.2.1 0x826FF1D0 PC1.2 0x007F2D80 PC1.1 0x00887F90 PC1.0 0x00889AD0 XB1.0 ?.
bool ParticleShader::LoadStagesAndPasses()
{
    if (!(NiD3DPass*)spParticlePass)
        spParticlePass = NiD3DPass::CreateNewPass();
    PresetStages();
    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007E3160 XB1.2.1 0x826FE740 PC1.2 0x007F2190 PC1.1 0x008873C0 PC1.0 0x00888F00 XB1.0 ?.
void ParticleShader::CreateConstantMaps()
{
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("WorldViewProjTranspose", 0x20000009, 0, 0, 4, 0, 0, 0, 0, false);
        m_spVertexConstantMap->AddEntry("Color1", 0x10000007, 0, 8, 1, "", 0x10, 4, &Color1, false);
        m_spVertexConstantMap->AddEntry("Color2", 0x10000007, 0, 9, 1, "", 0x10, 4, &Color2, false);
        m_spVertexConstantMap->AddEntry("Color3", 0x10000007, 0, 0xA, 1, "", 0x10, 4, &Color3, false);
        m_spVertexConstantMap->AddEntry("Velocity", 0x10000007, 0, 0xB, 1, "", 0xC, 4, Velocity, false);
        m_spVertexConstantMap->AddEntry("Acceleration", 0x10000007, 0, 0xC, 1, "", 0xC, 4, Acceleration, false);
        m_spVertexConstantMap->AddEntry("fVars", 0x10000009, 0, 4, 4, "", 0x40, 4, fVars, false);
        UInt32 uiCount = ParticleShader::GetNumParticles();
#ifdef XENON
        // Xbox 360 only: the particle data starts at register 13.
        m_spVertexConstantMap->AddEntry("particle data", 0x10000009, 0, 0xD, uiCount + uiCount, "", uiCount << 5, 4, pParticleData, false);
#else
        m_spVertexConstantMap->AddEntry("particle data", 0x10000009, 0, 0xF, uiCount + uiCount, "", uiCount << 5, 4, pParticleData, false);
#endif
    }
    if (m_spPixelConstantMap == 0)
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
}


// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007E3590 XB1.2.1 0x826FE1E8 PC1.2 0x007F25C0 PC1.1 0x00887810 PC1.0 0x00889350 XB1.0 ?.
void ParticleShader::LoadShaders()
{
    BSShader::tshader vertexShaderParams;
    vertexShaderParams.pFilename = "particle\\v\\particle.v.hlsl";
    vertexShaderParams.pMacros[0].Name = 0;
    vertexShaderParams.pMacros[0].Definition = 0;
    vertexShaderParams.pMacros[1].Name = 0;
    memset(&vertexShaderParams.pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    char ptempFName[0x104];
    char pcacheFName[0x104];
    BSShader::MakePath(vertexShaderParams.pFilename, ptempFName);
    sprintf(pcacheFName, "PARTICLE.vso");
    spParticleVertexShader = BSShader::CompileVertexShaderHLSL(ptempFName, vertexShaderParams.pMacros, "vs_2_0", pcacheFName, 0, 0);
    const char* pcProfile = "ps_1_3";
    if (BSShaderManager::eShaderLevel >= 2)
        pcProfile = "ps_2_0";
    BSShader::tshader pixelShaderParams
;
    pixelShaderParams
.pFilename = "particle\\p\\particle.p.hlsl";
    pixelShaderParams
.pMacros[0].Name = 0;
    pixelShaderParams
.pMacros[0].Definition = 0;
    pixelShaderParams
.pMacros[1].Name = 0;
    memset(&pixelShaderParams
.pMacros[1].Definition, 0, 0x3C);
    BSShader::MakePath(pixelShaderParams
.pFilename, ptempFName);
    sprintf(pcacheFName, "PARTICLE.pso");
    spParticlePixelShader = BSShader::CompilePixelShaderHLSL(ptempFName, pixelShaderParams
.pMacros, pcProfile, pcacheFName, 0, 0);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007E44E0 XB1.2.1 0x826FF948 PC1.2 0x007F3510 PC1.1 0x008887B0 PC1.0 0x0088A2F0 XB1.0 ?.
bool ParticleShader::SetupGeometry(NiGeometry* apGeometry)
{
    BSShaderProperty* pProperty = (BSShaderProperty*)apGeometry->GetProperty(NiProperty::SHADE);
    SInt32 uiMatch = !pProperty ? 0 : pProperty->GetShaderPropertyType() == 14;
    if (!uiMatch)
    {
        if (pProperty)
        {
            apGeometry->RemoveProperty(4);
        }
        BSShaderProperty* pNew = new ParticleShaderProperty;
        apGeometry->AttachProperty(pNew);
        if (!pNew->SetupGeometry(apGeometry))
        {
            apGeometry->DetachProperty(pNew);
            return false;
        }
    }
    return NiD3DShader::SetupGeometry(apGeometry);
}

// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x007E3730 XB1.2.1 0x826FEC68 PC1.2 0x007F2760 PC1.1 0x008879B0 PC1.0 0x008894F0 XB1.0 ?.
void ParticleShader::PresetStages()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage;
    sppass = spParticlePass;
    if (sppass->GetStageCount() < 1)
        {
            spstage = NiD3DTextureStage::CreateNewStage();
            BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
            sppass->AppendStage(spstage);
        }
    sppass->m_spVertexShader = (NiD3DVertexShader*)spParticleVertexShader;
    sppass->m_spPixelShader = (NiD3DPixelShader*)spParticlePixelShader;
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
#ifdef XENON
    sppass->SetRenderState(D3DRS_HIGHPRECISIONBLENDENABLE, 1, false);
#endif
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
}

// GLOBAL PC1.2.1 0x00B46014 XB1.2.1 0x82A8A7D4 PC1.2 0x00BA1B94 PC1.1 0x00B6C004 PC1.0 0x00B52924 XB1.0 ?. Name src: inferred
extern NiPointer<NiRefObject> g_spParticleGeometry;

// GLOBAL PC1.2.1 0x00B46014 XB1.2.1 0x82A8A7D4 PC1.2 0x00BA1B94 PC1.1 0x00B6C004 PC1.0 0x00B52924 XB1.0 ?. Name src: inferred
extern NiPointer<NiRefObject> g_spParticleGeometry;

// FUNCTION PC1.2.1 0x007E3BD0 XB1.2.1 0x826FE5F0 PC1.2 0x007F2C00 PC1.1 0x00887E30 PC1.0 0x00889970 XB1.0 ?.
ParticleShader::~ParticleShader()
{
    g_spParticleGeometry = 0;
    delete pParticleData;
    pParticleData = 0;
    spParticlePass = 0;
    spParticleVertexShader = 0;
    spParticlePixelShader = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007E33A0 XB1.2.1 0x826FEA58 PC1.2 0x007F23D0 PC1.1 0x00887640 PC1.0 0x00889180 XB1.0 ?.
BSShaderManager::SDInfo* ParticleShader::CreateShader()
{
    ParticleShader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 5, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 3, 3, 2, 0);
    pPair->spShaderDecl->SetEntry(2, 5, 4, 3, 0);
    pPair->spShaderDecl->SetEntry(3, 7, 5, 1, 0);
    pPair->spShaderDecl->SetEntry(0, 4, 6, 0x80000000, 0, 0xA, 1, 0);
    NiObject* pDecl = (NiObject*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
    {
        bool bValid = pDecl->IsKindOf(&NiObject::ms_RTTI);
        pDecl = bValid ? pDecl : 0;
    }
    pshader = new ParticleShader((NiD3DShaderDeclaration*)pDecl);
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pshader->CreateConstantMaps();
    pPair->spShader = pshader;
    ((BSShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// Detaches every child of the node whose shade property is the given one.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007E39A0 XB1.2.1 0x826FEEF8 PC1.2 0x007F29D0 PC1.1 0x00887C20 PC1.0 0x00889760 XB1.0 ?.
void DetachChildrenWithProperty(NiObject* apObject, NiProperty* apProperty)
{
    if (!apObject)
        return;
    NiNode* pNode = apObject->IsNode();
    if (!pNode || !apProperty)
        return;
    for (UInt32 i = 0; i < pNode->GetArrayCount(); ++i)
    {
        NiAVObject* pChild = pNode->GetAt(i);
        BSShaderProperty* pFound = pChild ? (BSShaderProperty*)pChild->GetProperty(NiProperty::SHADE) : 0;
        BOOL bMatch = !pFound ? 0 : pFound->GetShaderPropertyType() == 0xE;
        BSShaderProperty* pProperty = bMatch ? pFound : 0;
        if (pProperty && pProperty == apProperty)
            pNode->DetachChildAt(i);
    }
    if (--g_iParticleLoadedCount <= 0)
    {
        g_spParticleGeometry = 0;
        g_iParticleLoadedCount = 0;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007DF570 XB1.2.1 ? PC1.2 F0x00808DE0 PC1.1 0x00886FC0 PC1.0 F0x00888B00 XB1.0 ?.
UInt32 ParticleShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    return NiD3DShader::PreProcessPipeline(pkGeometry, pkSkin, pkRendererData, pkState, pkEffects, kWorld, kWorldBound);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007E2D40 XB1.2.1 ? PC1.2 F0x007EE570 PC1.1 F0x00886F90 PC1.0 F0x00888AF0 XB1.0 ?.
bool ParticleShader::Initialize()
{
    return BSShader::Initialize();
}
