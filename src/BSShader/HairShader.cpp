// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/hairshader.cpp).
#include "BSShader/BlurShader.h"
#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiMain/WorldSnap.h"
#endif
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/CopyShader.h"
#include "BSShader/DebugShader.h"
#include "BSShader/DistantLODShader.h"
#include "BSShader/GeometryDecalShader.h"
#include "BSShader/GethitShader.h"
#include "BSShader/HairShader.h"
#include "BSShader/HairShaderProperty.h"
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
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SkinShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include <math.h>
#include "Types.h"

// FUNCTION PC1.2.1 0x0080D0F0 XB1.2.1 0x82726EF0 PC1.2 0x0081C510 PC1.1 0x008AAD60 PC1.0 0x008AA1F0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0080B2E0 XB1.2.1 0x82723638 PC1.2 0x0081A6E0 PC1.1 0x008A9070 PC1.0 0x008A8520 XB1.0 ?.
UInt32 HairShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    return ShadowLightShader::PreProcessPipeline(pkGeometry, pkSkin, pkRendererData, pkState, pkEffects, kWorld, kWorldBound);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0080B2F0 XB1.2.1 0x82724EF0 PC1.2 0x0081A710 PC1.1 0x008A90A0 PC1.0 0x008A8530 XB1.0 ?.
bool HairShader::PreparePasses()
{
    return ShadowLightShader::PreparePasses();
}

// INIT PC1.2.1 0x00A11E90 XB1.2.1 ? PC1.2 0x00A05460 PC1.1 0x009EEA90 PC1.0 0x009DD440 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B47774 XB1.2.1 0x82A8BCD8 PC1.2 0x00BA32F4 PC1.1 0x00B6D6E8 PC1.0 0x00B53A60 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(HairShader, ShadowLightShader);

// Values handed to the slot 25 setter.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080CEF0 XB1.2.1 0x827256B0 PC1.2 0x0081C310 PC1.1 0x008AAB70 PC1.0 0x008AA000 XB1.0 ?.
void HairShader::ClearPassStages()
{
    for (SInt32 i = 0; i < 2; i++)
        ClearPass(ShadowLightShader::spPass[i]);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0080B710 XB1.2.1 0x82724EF8 PC1.2 0x0081AB30 PC1.1 0x008A9470 PC1.0 0x008A8900 XB1.0 ?.
void HairShader::RecreateRendererData()
{
    if (m_spShaderDecl)
    {
        NiPointer<NiD3DVertexShader>* ppVertexShader = apkVertexShadersA;
        UInt32 iCount = 7;
        do { if (*ppVertexShader) (*ppVertexShader)->RecreateRendererData(); ++ppVertexShader; } while (--iCount);
        ppVertexShader = apkVertexShadersB;
        iCount = 7;
        do { if (*ppVertexShader) (*ppVertexShader)->RecreateRendererData(); ++ppVertexShader; } while (--iCount);
    }
    for (UInt32 i = 0; i < 3; i++)
    {
        if (apkPixelShadersA[i]) apkPixelShadersA[i]->RecreateRendererData();
        if (apkPixelShadersB[i]) apkPixelShadersB[i]->RecreateRendererData();
    }
    ShadowLightShader::RecreateRendererData();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0080DC40 XB1.2.1 0x82727D80 PC1.2 0x0081D060 PC1.1 0x008AB860 PC1.0 0x008AACF0 XB1.0 ?.
bool HairShader::SetupGeometry(NiGeometry* apGeometry)
{
    BSShaderProperty* pProperty = (BSShaderProperty*)apGeometry->GetProperty(NiProperty::SHADE);
    int iMatch = 0;
    if (pProperty)
        iMatch = pProperty->GetShaderPropertyType() == 6;
    if (!iMatch)
    {
        if (pProperty)
        {
            apGeometry->RemoveProperty(4);
        }
        BSShaderPPLightingProperty* pNew = new HairShaderProperty;
        apGeometry->AttachProperty(pNew);
        if (!pNew->SetupGeometry(apGeometry))
        {
            apGeometry->DetachProperty(pNew);
            apGeometry->m_spShader = 0;
            return false;
        }
        if (!pNew->GetNormalTexture(0))
            return false;
    }
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0080B5D0 XB1.2.1 0x82725D38 PC1.2 0x0081A9F0 PC1.1 0x008A9350 PC1.0 0x008A87E0 XB1.0 ?.
bool HairShader::Initialize()
{
    BSShader::Initialize();
    {
        NiPointer<NiD3DVertexShader>* pp = (NiPointer<NiD3DVertexShader>*)apkVertexShadersA;
        UInt32 uiCount = 7;
        do
        {
            *pp = 0;
            ++pp;
        }
        while (--uiCount);
    }
    {
        NiPointer<NiD3DVertexShader>* pp = (NiPointer<NiD3DVertexShader>*)apkVertexShadersB;
        UInt32 uiCount = 7;
        do
        {
            *pp = 0;
            ++pp;
        }
        while (--uiCount);
    }
    {
        NiPointer<NiD3DPixelShader>* pp = (NiPointer<NiD3DPixelShader>*)apkPixelShadersA;
        UInt32 uiCount = 3;
        do
        {
            *pp = 0;
            ++pp;
        }
        while (--uiCount);
    }
    {
        NiPointer<NiD3DPixelShader>* pp = (NiPointer<NiD3DPixelShader>*)apkPixelShadersB;
        UInt32 uiCount = 3;
        do
        {
            *pp = 0;
            ++pp;
        }
        while (--uiCount);
    }
    {
        NiPointer<NiD3DPass>* pp = (NiPointer<NiD3DPass>*)aspPasses;
        UInt32 uiCount = 2;
        do
        {
            *pp = 0;
            ++pp;
        }
        while (--uiCount);
    }
    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080C8B0 XB1.2.1 0x82726A50 PC1.2 0x0081BCD0 PC1.1 0x008AA540 PC1.0 0x008A99D0 XB1.0 ?.
bool HairShader::LoadStagesAndPasses()
{
    NiD3DPassPtr* pPass = aspPasses;
    UInt32 iCount = 2;
    do
    {
        *pPass = NiD3DPass::CreateNewPass();
        {
            NiPointer<NiD3DTextureStage> spStage = NiD3DTextureStage::CreateNewStage();
            BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
            (*pPass)->SetStage((*pPass)->m_uiCurrentStage, spStage);
            spStage = NiD3DTextureStage::CreateNewStage();
            BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
            (*pPass)->SetStage((*pPass)->m_uiCurrentStage, spStage);
            spStage = NiD3DTextureStage::CreateNewStage();
            BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
            (*pPass)->SetStage((*pPass)->m_uiCurrentStage, spStage);
            spStage = NiD3DTextureStage::CreateNewStage();
            BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
            (*pPass)->SetStage((*pPass)->m_uiCurrentStage, spStage);
            spStage = NiD3DTextureStage::CreateNewStage();
            BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
            (*pPass)->SetStage((*pPass)->m_uiCurrentStage, spStage);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            if (BSShaderManager::eShaderLevel >= 2)  // 1.0/1.1 read the level directly
#else
            if (BSShaderManager::GetShaderLevel(0) >= 2)
#endif
            {
                spStage = NiD3DTextureStage::CreateNewStage();
                BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
                (*pPass)->SetStage((*pPass)->m_uiCurrentStage, spStage);
            }
        }
        ++pPass;
    }
    while (--iCount);
    g_auiPassKey[BSSM_ADTS_ONELIGHT] = 0x20082;
    g_auiPassValue[BSSM_ADTS_ONELIGHT] = 0x10C;
    g_auiPassKey[BSSM_ADTS_DIRANDPT] = 0x23982;
    g_auiPassValue[BSSM_ADTS_DIRANDPT] = 0x13C;
    return true;
}

// The original leaves eax untouched on return.
#pragma warning(disable: 4716)
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080BFB0 XB1.2.1 0x82724FE0 PC1.2 0x0081B3D0 PC1.1 0x008A9C30 PC1.0 0x008A90C0 XB1.0 ?.
bool HairShader::LoadVertexShaders()
{
    BSShader::tshader akVertexB[7];
    BSShader::tshader akVertexA[7];
    akVertexA[0].pFilename = "hair\\1x\\hair.v.hlsl";
    akVertexA[0].pMacros[0].Name = "DIRP";
    akVertexA[0].pMacros[0].Definition = "";
    akVertexA[0].pMacros[1].Name = 0;
    memset(&akVertexA[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akVertexA[1].pFilename = "hair\\1x\\hair.v.hlsl";
    akVertexA[1].pMacros[0].Name = "DIRP";
    akVertexA[1].pMacros[0].Definition = "";
    akVertexA[1].pMacros[1].Name = "PTS";
    akVertexA[1].pMacros[1].Definition = "";
    akVertexA[1].pMacros[2].Name = 0;
    memset(&akVertexA[1].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akVertexA[2].pFilename = "hair\\1x\\hair.v.hlsl";
    akVertexA[2].pMacros[0].Name = "PTP";
    akVertexA[2].pMacros[0].Definition = "";
    akVertexA[2].pMacros[1].Name = "DIRS";
    akVertexA[2].pMacros[1].Definition = "";
    akVertexA[2].pMacros[2].Name = 0;
    memset(&akVertexA[2].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akVertexA[3].pFilename = "hair\\1x\\hair.v.hlsl";
    akVertexA[3].pMacros[0].Name = "DIRP";
    akVertexA[3].pMacros[0].Definition = "";
    akVertexA[3].pMacros[1].Name = "PTS";
    akVertexA[3].pMacros[1].Definition = "";
    akVertexA[3].pMacros[2].Name = "PTT";
    akVertexA[3].pMacros[2].Definition = "";
    akVertexA[3].pMacros[3].Name = 0;
    memset(&akVertexA[3].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akVertexA[4].pFilename = "hair\\1x\\hair.v.hlsl";
    akVertexA[4].pMacros[0].Name = "PTP";
    akVertexA[4].pMacros[0].Definition = "";
    akVertexA[4].pMacros[1].Name = "DIRS";
    akVertexA[4].pMacros[1].Definition = "";
    akVertexA[4].pMacros[2].Name = "PTT";
    akVertexA[4].pMacros[2].Definition = "";
    akVertexA[4].pMacros[3].Name = 0;
    memset(&akVertexA[4].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akVertexA[5].pFilename = "hair\\1x\\hair.v.hlsl";
    akVertexA[5].pMacros[0].Name = "PTP";
    akVertexA[5].pMacros[0].Definition = "";
    akVertexA[5].pMacros[1].Name = "PTS";
    akVertexA[5].pMacros[1].Definition = "";
    akVertexA[5].pMacros[2].Name = "PTT";
    akVertexA[5].pMacros[2].Definition = "";
    akVertexA[5].pMacros[3].Name = 0;
    memset(&akVertexA[5].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akVertexA[6].pFilename = "hair\\1x\\hair.v.hlsl";
    akVertexA[6].pMacros[0].Name = "PTP";
    akVertexA[6].pMacros[0].Definition = "";
    akVertexA[6].pMacros[1].Name = "PTS";
    akVertexA[6].pMacros[1].Definition = "";
    akVertexA[6].pMacros[2].Name = 0;
    memset(&akVertexA[6].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akVertexB[0].pFilename = "hair\\2x\\hair.v.hlsl";
    akVertexB[0].pMacros[0].Name = "DIRP";
    akVertexB[0].pMacros[0].Definition = "";
    akVertexB[0].pMacros[1].Name = 0;
    memset(&akVertexB[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akVertexB[1].pFilename = "hair\\2x\\hair.v.hlsl";
    akVertexB[1].pMacros[0].Name = "DIRP";
    akVertexB[1].pMacros[0].Definition = "";
    akVertexB[1].pMacros[1].Name = "PTS";
    akVertexB[1].pMacros[1].Definition = "";
    akVertexB[1].pMacros[2].Name = 0;
    memset(&akVertexB[1].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akVertexB[2].pFilename = "hair\\2x\\hair.v.hlsl";
    akVertexB[2].pMacros[0].Name = "PTP";
    akVertexB[2].pMacros[0].Definition = "";
    akVertexB[2].pMacros[1].Name = "DIRS";
    akVertexB[2].pMacros[1].Definition = "";
    akVertexB[2].pMacros[2].Name = 0;
    memset(&akVertexB[2].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akVertexB[3].pFilename = "hair\\2x\\hair.v.hlsl";
    akVertexB[3].pMacros[0].Name = "DIRP";
    akVertexB[3].pMacros[0].Definition = "";
    akVertexB[3].pMacros[1].Name = "PTS";
    akVertexB[3].pMacros[1].Definition = "";
    akVertexB[3].pMacros[2].Name = "PTT";
    akVertexB[3].pMacros[2].Definition = "";
    akVertexB[3].pMacros[3].Name = 0;
    memset(&akVertexB[3].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akVertexB[4].pFilename = "hair\\2x\\hair.v.hlsl";
    akVertexB[4].pMacros[0].Name = "PTP";
    akVertexB[4].pMacros[0].Definition = "";
    akVertexB[4].pMacros[1].Name = "DIRS";
    akVertexB[4].pMacros[1].Definition = "";
    akVertexB[4].pMacros[2].Name = "PTT";
    akVertexB[4].pMacros[2].Definition = "";
    akVertexB[4].pMacros[3].Name = 0;
    memset(&akVertexB[4].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akVertexB[5].pFilename = "hair\\2x\\hair.v.hlsl";
    akVertexB[5].pMacros[0].Name = "PTP";
    akVertexB[5].pMacros[0].Definition = "";
    akVertexB[5].pMacros[1].Name = "PTS";
    akVertexB[5].pMacros[1].Definition = "";
    akVertexB[5].pMacros[2].Name = "PTT";
    akVertexB[5].pMacros[2].Definition = "";
    akVertexB[5].pMacros[3].Name = 0;
    memset(&akVertexB[5].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akVertexB[6].pFilename = "hair\\2x\\hair.v.hlsl";
    akVertexB[6].pMacros[0].Name = "PTP";
    akVertexB[6].pMacros[0].Definition = "";
    akVertexB[6].pMacros[1].Name = "PTS";
    akVertexB[6].pMacros[1].Definition = "";
    akVertexB[6].pMacros[2].Name = 0;
    memset(&akVertexB[6].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    char ptempFName[0x104];
    char pcacheFName
[0x104];
    SInt32 i;
    for (i = 0; i < 7; ++i)
    {
        if (akVertexA[i].pFilename)
        {
            BSShader::MakePath(akVertexA[i].pFilename, ptempFName);
            sprintf(pcacheFName
, "HAIR1%03i.vso", i);
            apkVertexShadersA[i] = BSShader::CompileVertexShaderHLSL(ptempFName, akVertexA[i].pMacros, "vs_1_1", pcacheFName
, 0, 0);
        }
    }
    if (BSShaderManager::eShaderLevel >= 2)
    {
        for (i = 0; i < 7; ++i)
        {
            BSShader::MakePath(akVertexB[i].pFilename, ptempFName);
            sprintf(pcacheFName
, "HAIR2%03i.vso", i);
            apkVertexShadersB[i] = BSShader::CompileVertexShaderHLSL(ptempFName, akVertexB[i].pMacros, "vs_2_0", pcacheFName
, 0, 0);
        }
    }
#ifdef VIBLIVION
    return true;   // retail falls off the end; callers ignore the result
#endif
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080C560 XB1.2.1 0x82725408 PC1.2 0x0081B980 PC1.1 0x008AA1F0 PC1.0 0x008A9680 XB1.0 ?.
void HairShader::LoadPixelShaders()
{
    char szName[0x104];
    char szPath[0x104];
    BSShader::tshader akLow[3];
    akLow[0].pFilename = "hair\\1x\\hair.p.hlsl";
    akLow[0].pMacros[0].Name = "DIRP";
    akLow[0].pMacros[0].Definition = "";
    akLow[0].pMacros[1].Name = 0;
    memset(&akLow[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akLow[1].pFilename = "hair\\1x\\hair.p.hlsl";
    akLow[1].pMacros[0].Name = "PTP";
    akLow[1].pMacros[0].Definition = "";
    akLow[1].pMacros[1].Name = 0;
    memset(&akLow[1].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akLow[2].pFilename = "hair\\1x\\hair.p.hlsl";
    akLow[2].pMacros[0].Name = "DIRP";
    akLow[2].pMacros[0].Definition = "";
    akLow[2].pMacros[1].Name = "NOSPECULAR";
    akLow[2].pMacros[1].Definition = "";
    akLow[2].pMacros[2].Name = 0;
    memset(&akLow[2].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    BSShader::tshader akHigh[3];
    akHigh[0].pFilename = "hair\\2x\\hair.p.hlsl";
    akHigh[0].pMacros[0].Name = "TEX";
    akHigh[0].pMacros[0].Definition = "";
    akHigh[0].pMacros[1].Name = "DIR";
    akHigh[0].pMacros[1].Definition = "";
    akHigh[0].pMacros[2].Name = 0;
    memset(&akHigh[0].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akHigh[1].pFilename = "hair\\2x\\hair.p.hlsl";
    akHigh[1].pMacros[0].Name = "TEX";
    akHigh[1].pMacros[0].Definition = "";
    akHigh[1].pMacros[1].Name = "DIR";
    akHigh[1].pMacros[1].Definition = "";
    akHigh[1].pMacros[2].Name = "POINT";
    akHigh[1].pMacros[2].Definition = "1";
    akHigh[1].pMacros[3].Name = 0;
    memset(&akHigh[1].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akHigh[2].pFilename = "hair\\2x\\hair.p.hlsl";
    akHigh[2].pMacros[0].Name = "TEX";
    akHigh[2].pMacros[0].Definition = "";
    akHigh[2].pMacros[1].Name = "DIR";
    akHigh[2].pMacros[1].Definition = "";
    akHigh[2].pMacros[2].Name = "POINT";
    akHigh[2].pMacros[2].Definition = "2";
    akHigh[2].pMacros[3].Name = 0;
    memset(&akHigh[2].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    for (SInt32 i = 0; i < 3; ++i)
    {
        if (akLow[i].pFilename)
        {
            BSShader::MakePath(akLow[i].pFilename, szPath);
            sprintf(szName, "HAIR1%03i.pso", i);
            apkPixelShadersA[i] = BSShader::CompilePixelShaderHLSL(szPath, akLow[i].pMacros, "ps_1_3", szName, 0, 0);
        }
    }
    if (BSShaderManager::eShaderLevel >= 2)
    {
        for (SInt32 i = 0; i < 3; ++i)
        {
            BSShader::MakePath(akHigh[i].pFilename, szPath);
            sprintf(szName, "HAIR2%03i.pso", i);
            apkPixelShadersB[i] = BSShader::CompilePixelShaderHLSL(szPath, akHigh[i].pMacros, "ps_2_0", szName, 0, 0);
        }
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080CC90 XB1.2.1 ? PC1.2 0x0081C0B0 PC1.1 0x008AA930 PC1.0 0x008A9DC0 XB1.0 ?.
void HairShader::CreateConstantMaps()
{
    ShadowLightShader* pslsshader = (ShadowLightShader*)BSShaderManager::GetSDInfo(1)->spShader.m_pObject;
    NiPointer<NiD3DShaderConstantMap> ppixelshcmap = pslsshader->m_spPixelConstantMap;
    NiPointer<NiD3DShaderConstantMap> pvertexshcmap = pslsshader->m_spVertexConstantMap;
    m_spVertexConstantMap = pvertexshcmap;
    m_spPixelConstantMap = ppixelshcmap;
    spTexEffectPConstantMap = (NiD3DShaderConstantMap*)pslsshader->spTexEffectPConstantMap;
    spTexEffectVConstantMap = (NiD3DShaderConstantMap*)pslsshader->spTexEffectVConstantMap;
    spDefaultPixelConstantMap = (NiD3DShaderConstantMap*)pslsshader->spDefaultPixelConstantMap;
    spDefaultVertexConstantMap = (NiD3DShaderConstantMap*)pslsshader->spDefaultVertexConstantMap;
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0080CF20 XB1.2.1 0x82725700 PC1.2 0x0081C340 PC1.1 0x008AABA0 PC1.0 0x008AA030 XB1.0 ?.
HairShader::HairShader(NiD3DShaderDeclaration* apShaderDecl, NiRefObject* apSkinnedShaderDecl) : ShadowLightShader(apShaderDecl, apSkinnedShaderDecl, 0, 0)
{
    bFirstPass = false;
    spHairShaderDecl = apShaderDecl;
    spSkinnedHairShaderDecl = apSkinnedShaderDecl;
    m_spShaderDecl = (NiD3DShaderDeclaration*)(NiRefObject*)spSkinnedHairShaderDecl;
    ePass = 0xFFFFFFFF;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0080D110 XB1.2.1 0x82726F40 PC1.2 0x0081C530 PC1.1 0x008AAD80 PC1.0 0x008AA210 XB1.0 ?.
UInt32 HairShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    SInt32 iPassType = g_iShaderMode;
    if ((iPassType >= BSSM_RENDERNORMALS && iPassType <= BSSM_RENDERNORMALS_FIRE) || (iPassType >= BSSM_DEPTHMAP && iPassType <= BSSM_DEPTHMAP_SAt) || iPassType == BSSM_LOCALMAP)
    {
        BSShaderManager::GetSDInfo(1);
        return ShadowLightShader::UpdatePipeline(apGeometry, apSkin, apRendererData, apState, apEffects, arWorld, arWorldBound);
    }
    HairShaderProperty* pProperty = (HairShaderProperty*)apState->GetShade();
    bool bFlag400 = false;
    bool bFlag800 = false;
    bool bFlag1000 = false;
    bool bLightDiffers = true;
    if (pProperty)
    {
        UInt32 uiFlags = pProperty->ulFlags;
        bFlag400 = (uiFlags & 0x400) > 0;
        bFlag800 = (uiFlags & 0x800) > 0;
        bFlag1000 = (uiFlags & 0x1000) > 0;
        UInt8 ucSceneIndex = uiFlags >> 28;
        ShadowSceneLight* pShadowLight = BSShaderManager::GetShadowSceneNode(ucSceneIndex)->pSunLight;
        bLightDiffers = pShadowLight->GetLight()->m_kSpec != NiColor::BLACK;
        float fAlpha = pProperty->GetAlpha();
        NiColorA kColor = *(const NiColorA*)&BSShaderLightingProperty::pShaderLightConstants[0].r;
        BSShaderLightingProperty::pShaderLightConstants[0] = NiColorA(kColor.r, kColor.g, kColor.b, fAlpha);
    }
    NiD3DPassPtr& pPass = aspPasses[0];
    if ((UInt16)BSShaderManager::usRenderMode == 4)
    {
        pPass->SetRenderState(D3DRS_STENCILENABLE, 1, false);
        pPass->SetRenderState(D3DRS_STENCILFUNC, D3DCMP_ALWAYS, false);
        pPass->SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_INCR, false);
        pPass->SetRenderState(D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP, false);
        pPass->SetRenderState(D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP, false);
    }
    else
        pPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    SInt32 iQuality = BSShaderManager::eShaderLevel;
    if (!BSShaderManager::bAllow20ShaderHair)
        iQuality = 1;
    NiPointer<NiD3DVertexShader>* pVertex;
    NiPointer<NiD3DPixelShader>* pPixel;
    if (iQuality == 1)
    {
        BSShaderLightingProperty::pShaderLightConstants[31] = pProperty->pHairTintColor;
        pVertex = apkVertexShadersA;
        pPixel = apkPixelShadersA;
    }
    else
    {
        BSShaderLightingProperty::pHairTint = pProperty->pHairTintColor;
        pVertex = apkVertexShadersB;
        pPixel = apkPixelShadersB;
    }
    m_spShaderDecl = apSkin ? (NiD3DShaderDeclaration*)(NiRefObject*)spSkinnedHairShaderDecl : (NiD3DShaderDeclaration*)(NiRefObject*)spHairShaderDecl;
    switch (iPassType)
    {
    case BSSM_TEXEFFECT:
        UpdatePipeline1x_TEXEFFECT(apGeometry, apSkin, apState, (BSShaderProperty*)pProperty);
        break;
    case BSSM_TEXEFFECT_S:
        UpdatePipeline1x_TEXEFFECT_S(apGeometry, apSkin, apState, (BSShaderProperty*)pProperty);
        break;
    case BSSM_2x_TEXEFFECT:
        UpdatePipeline2x_TEXEFFECT(apGeometry, apSkin, apState, (BSShaderProperty*)pProperty);
        break;
    case BSSM_2x_TEXEFFECT_S:
        UpdatePipeline2x_TEXEFFECT_S(apGeometry, apSkin, apState, (BSShaderProperty*)pProperty);
        break;
    case 0xE0:
    {
        NiPointer<NiD3DTextureStage> spStage = (NiD3DTextureStage*)pPass->m_kStages.GetAt(0);
        spStage->SetTexture(pProperty->GetDiffuseTexture(0));
        spStage = (NiD3DTextureStage*)pPass->m_kStages.GetAt(1);
        spStage->SetTexture(pProperty->GetNormalTexture(0));
        spStage = (NiD3DTextureStage*)pPass->m_kStages.GetAt(2);
        spStage->SetTexture((NiTexture*)(NiRefObject*)pProperty->spHeightMap);
        spStage = (NiD3DTextureStage*)pPass->m_kStages.GetAt(3);
        spStage->SetTexture(g_spLighting30TargetD);
        if (iQuality >= 2)
        {
            spStage = (NiD3DTextureStage*)pPass->m_kStages.GetAt(5);
            spStage->SetTexture((NiTexture*)(NiRefObject*)pProperty->spHairLayerMap);
        }
#ifndef XENON
        pPass->SetRenderState(D3DRS_FOGENABLE, 0, false);
#endif
        pPass->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
        pPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
        pPass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
        pPass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
        pPass->SetRenderState(D3DRS_ZENABLE, 1, false);
        pPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
        pPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
            pPass->SetVertexShader(pVertex[0]);
            if (bLightDiffers)
                pPass->SetPixelShader(pPixel[0]);
            else
                pPass->SetPixelShader(pPixel[2]);
        m_kPasses.SetAt(m_uiPassCount, aspPasses[0]);
        ++m_uiPassCount;
        break;
    }
    case 0xE1:
    {
        NiPointer<NiD3DTextureStage> spStage = (NiD3DTextureStage*)pPass->m_kStages.GetAt(0);
        spStage->SetTexture(pProperty->GetDiffuseTexture(0));
        spStage = (NiD3DTextureStage*)pPass->m_kStages.GetAt(1);
        spStage->SetTexture(pProperty->GetNormalTexture(0));
        spStage = (NiD3DTextureStage*)pPass->m_kStages.GetAt(2);
        spStage->SetTexture((NiTexture*)(NiRefObject*)pProperty->spHeightMap);
        spStage = (NiD3DTextureStage*)pPass->m_kStages.GetAt(3);
        spStage->SetTexture(g_spLighting30TargetD);
        if (iQuality >= 2)
        {
            spStage = (NiD3DTextureStage*)pPass->m_kStages.GetAt(5);
            spStage->SetTexture((NiTexture*)(NiRefObject*)pProperty->spHairLayerMap);
        }
#ifndef XENON
        pPass->SetRenderState(D3DRS_FOGENABLE, 0, false);
#endif
        pPass->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
        pPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
        pPass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
        pPass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
        pPass->SetRenderState(D3DRS_ZENABLE, 1, false);
        pPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
        pPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
        if (!bFlag400 && !bLightDiffers)
        {
            if (BSShaderManager::eShaderLevel >= 2) pPass->SetPixelShader(pPixel[1]); else pPass->SetPixelShader(pPixel[0]);
            if (bFlag800)
            {
                if (bFlag1000)
                    if (BSShaderManager::eShaderLevel >= 2) pPass->SetVertexShader(pVertex[6]); else pPass->SetVertexShader(pVertex[3]);
                else
                    if (BSShaderManager::eShaderLevel >= 2) pPass->SetVertexShader(pVertex[5]); else pPass->SetVertexShader(pVertex[1]);
            }
            else
                pPass->SetVertexShader(pVertex[0]);
        }
        else
        {
            pPass->SetPixelShader(pPixel[1]);
            if (bFlag1000) pPass->SetVertexShader(pVertex[4]); else pPass->SetVertexShader(pVertex[2]);
        }
        m_kPasses.SetAt(m_uiPassCount, aspPasses[0]);
        ++m_uiPassCount;
        break;
    }
    }
    return 0;
}

// Smoothed light state kept per hair light.

// Smooths the hair light positions and colors toward the current lights.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0080B7A0 XB1.2.1 0x82725F48 PC1.2 0x0081ABC0 PC1.1 0x008A94F0 PC1.0 0x008A8980 XB1.0 ?.
UInt32 HairShader::SetupTransformations(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiSkinPartition::Partition* apPartition, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    HairShaderProperty* pProperty = (HairShaderProperty*)apState->GetShade();
    if (pProperty && BSShaderManager::eShaderLevel >= 2)
    {
        pProperty->GetFirstLight();
        UInt32 uiFlags = pProperty->ulFlags;
        SInt32 iCount = 1;
        if ((uiFlags & 0x800) > 0)
            iCount = 2;
        if ((uiFlags & 0x1000) > 0)
            iCount += 1;
        ShadowSceneLight* pLight = pProperty->GetFirstLight();
#ifdef VIBLIVION
        NiPoint3 kGeometry = SnapWorld(apGeometry).m_Translate;
#else
        NiPoint3 kGeometry = apGeometry->GetWorldTranslate();
#endif
        for (SInt32 i = 0; i < iCount; ++i)
        {
            float* pPosition = &BSShaderLightingProperty::pShaderLightConstants[9 + i].r;
            float* pSmoothPosition = &pProperty->pHairLightPos[i].x;
            float* pIntensity = &pProperty->fHairLightRadius[i];
            if (pLight)
            {
                NiPoint3 kLight;
                if (pLight->bPointLight)
                {
                    kLight = pLight->GetLight()->GetWorldTranslate();
                }
                else
                {
                    NiColorA kDirection = BSShaderLightingProperty::pShaderLightConstants[17 + i];
                    NiPoint3 kScaled(kDirection.r * 1000.0, kDirection.g * 1000.0, kDirection.b * 1000.0);
                    NiPoint3 kPosition = kGeometry + kScaled;
                    *(NiColorA*)pPosition = NiColorA(kPosition.x, kPosition.y, kPosition.z, 100000.0f);
                    kLight = kPosition;
                }
                NiColorA kTargetColor = BSShaderLightingProperty::pShaderLightConstants[1 + i];
                float* afTarget = &kTargetColor.r;
                float fRadius = ((NiLight*)pLight->GetLight())->GetSpecularColor().r; // radius in the specular slot
                NiPoint3& kSmooth = *(NiPoint3*)pSmoothPosition;
                NiColorA& kColor = pProperty->pHairLightColor[i];
                NiColorA& kTarget = *(NiColorA*)afTarget;
                if (*pIntensity == 0.0f)
                {
                    kSmooth = kLight;
                    *pIntensity = fRadius;
                }
                else if (kSmooth != kLight || *pIntensity != fRadius || kColor != kTarget)
                {
                    float fDeltaRadius = fRadius - *pIntensity;
                    NiPoint3 kDirection = kLight - kGeometry;
                    float fRatio = kDirection.Unitize() / fRadius;
                    NiPoint3 kCurrent = kSmooth - kGeometry;
                    kCurrent.Unitize();
                    NiPoint3 kDiff = kDirection - kCurrent;
                    if (!(kDirection * kCurrent < 0.95) && !(kDiff.Length() > 16.0f))
                    {
                        kSmooth = kLight;
                        if (fabs(fDeltaRadius) > 16.0f)
                        {
                            *pIntensity += fDeltaRadius * 0.2f;
                        }
                        else
                        {
                            *pIntensity = fRadius;
                            float fDeltaR = afTarget[0] - pProperty->pHairLightColor[i].r;
                            float fDeltaG = afTarget[1] - pProperty->pHairLightColor[i].g;
                            float fDeltaB = afTarget[2] - pProperty->pHairLightColor[i].b;
                            if (!(fabs(fDeltaR) > 0.1f) && !(fabs(fDeltaG) > 0.1f) && !(fabs(fDeltaB) > 0.1f))
                            {
                                kColor = kTarget;
                            }
                            else
                            {
                                if (fabs(fDeltaR) > 0.05)
                                    pProperty->pHairLightColor[i].r += fDeltaR * 0.2f;
                                else
                                    pProperty->pHairLightColor[i].r = afTarget[0];
                                if (fabs(fDeltaG) > 0.05)
                                    pProperty->pHairLightColor[i].g += fDeltaG * 0.2f;
                                else
                                    pProperty->pHairLightColor[i].g = afTarget[1];
                                if (fabs(fDeltaB) > 0.05)
                                    pProperty->pHairLightColor[i].b += fDeltaB * 0.2f;
                                else
                                    pProperty->pHairLightColor[i].b = afTarget[2];
                            }
                        }
                    }
                    else
                    {
                        NiPoint3 kNew = kCurrent + kDiff * 0.2f;
                        kSmooth = kGeometry + kNew * fRatio * *pIntensity;
                    }
                }
                *(NiColorA*)pPosition = NiColorA(pSmoothPosition[0], pSmoothPosition[1], pSmoothPosition[2], *pIntensity);
                BSShaderLightingProperty::pShaderLightConstants[1 + i] = pProperty->pHairLightColor[i];
            }
            else
            {
                *(NiPoint3*)pSmoothPosition = NiPoint3::ZERO;
                *pIntensity = 0.0f;
                pProperty->pHairLightColor[i] = NiColorA::BLACK;
            }
            pLight = pProperty->GetNextLight();
        }
    }
    return ShadowLightShader::SetupTransformations(apGeometry, apSkin, apPartition, apRendererData, apState, apEffects, arWorld, arWorldBound);
}

// FUNCTION PC1.2.1 0x0080B300 XB1.2.1 0x827257E0 PC1.2 0x0081A720 PC1.1 0x008A90B0 PC1.0 0x008A8540 XB1.0 ?.
HairShader::~HairShader()
{
    for (UInt32 i = 0; i < 7; ++i)
        apkVertexShadersA[i] = 0;
    for (UInt32 i = 0; i < 7; ++i)
        apkVertexShadersB[i] = 0;
    for (UInt32 i = 0; i < 3; ++i)
        apkPixelShadersA[i] = 0;
    for (UInt32 i = 0; i < 3; ++i)
        apkPixelShadersB[i] = 0;
    for (UInt32 i = 0; i < 2; ++i)
        aspPasses[i] = 0;
    bFirstPass = 0;
    spHairShaderDecl = 0;
    spSkinnedHairShaderDecl = 0;
    ePass = 0xFFFFFFFF;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080D940 XB1.2.1 0x82726660 PC1.2 0x0081CD60 PC1.1 0x008AB5A0 PC1.0 0x008AAA30 XB1.0 ?.
BSShaderManager::SDInfo* HairShader::CreateShader()
{
    HairShader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 6, 1);
    NiDX9ShaderDeclaration* pSecond = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 8, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 3, 3, 2, 0);
    pPair->spShaderDecl->SetEntry(2, 5, 4, 3, 0);
    pPair->spShaderDecl->SetEntry(3, 7, 5, 1, 0);
    pPair->spShaderDecl->SetEntry(0, 4, 0xe, 0x80000000, 2, 6, 0, 0);
    pPair->spShaderDecl->SetEntry(0, 5, 0xf, 0x80000001, 2, 7, 0, 0);
    pSecond->SetEntry(0, 0, 0, 2, 0);
    pSecond->SetEntry(1, 1, 1, 3, 0);
    pSecond->SetEntry(2, 2, 2, 4, 0);
    pSecond->SetEntry(3, 3, 3, 2, 0);
    pSecond->SetEntry(4, 5, 4, 3, 0);
    pSecond->SetEntry(5, 7, 5, 1, 0);
    pSecond->SetEntry(0, 6, 0xe, 0x80000000, 2, 6, 0, 0);
    pSecond->SetEntry(0, 7, 0xf, 0x80000001, 2, 7, 0, 0);
    NiObject* pDecl = (NiObject*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
    {
        bool bKind = pDecl->IsKindOf(&NiObject::ms_RTTI);
        pDecl = bKind ? pDecl : 0;
    }
    bool bKindSecond = ((NiObject*)pSecond)->IsKindOf(&NiObject::ms_RTTI);
    NiObject* pDeclSecond = bKindSecond ? (NiObject*)pSecond : 0;
    pshader = new HairShader((NiD3DShaderDeclaration*)pDecl, (NiRefObject*)pDeclSecond);
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pshader->PreparePasses();
    pshader->CreateConstantMaps();
    pPair->spShader = pshader;
    ((HairShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x0080DD90 XB1.2.1 ? PC1.2 F0x007FF350 PC1.1 F0x008943F0 PC1.0 F0x0088BAB0 XB1.0 ?.
void HairShader::ReloadShaders()
{
    LoadShaders();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008CF6B0 XB1.2.1 ? PC1.2 F0x008D4DD0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
SInt32 HairShader::GetShaderType()
{
    return 2;
}
