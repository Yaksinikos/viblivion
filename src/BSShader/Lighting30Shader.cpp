// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/lighting30shader.cpp).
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
#include "BSShader/Lighting30ShaderProperty.h"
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtility.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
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
#include <new>
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESObjectTREE.h"
#include "Types.h"
#include <windows.h>

// FUNCTION PC1.2.1 0x007FF060 XB1.2.1 0x8271B798 PC1.2 0x0080E2E0 PC1.1 0x0089F610 PC1.0 0x0089EA90 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007FAF10 XB1.2.1 0x827183C8 PC1.2 0x0080A190 PC1.1 0x0089B1D0 PC1.0 0x0089A650 XB1.0 ?.
SInt32 Lighting30Shader::GetShaderType()
{
    return 0x1B;
}

// Owning views of the shared lighting resources; the code below reads them through raw-pointer views.
// INIT PC1.2.1 0x00A11BB0 XB1.2.1 ? PC1.2 0x00A05180 PC1.1 0x009EE7B0 PC1.0 0x009DD160 XB1.0 ?.
// DEST PC1.2.1 0x00A27820 XB1.2.1 ? PC1.2 0x00A26EC0 PC1.1 0x009FB2E0 PC1.0 0x009E9C70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46ED8 XB1.2.1 ? PC1.2 0x00BA2A58 PC1.1 0x00B6CEF0 PC1.0 0x00B53268 XB1.0 ?. Name src: inferred
NiPointer<NiD3DPixelShader> g_aspLighting30PixelShadersA[39];

// INIT PC1.2.1 0x00A11BE0 XB1.2.1 ? PC1.2 0x00A051B0 PC1.1 0x009EE7E0 PC1.0 0x009DD190 XB1.0 ?.
// DEST PC1.2.1 0x00A27840 XB1.2.1 ? PC1.2 0x00A26EE0 PC1.1 0x009FB300 PC1.0 0x009E9C90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46C20 XB1.2.1 ? PC1.2 0x00BA27A0 PC1.1 0x00B6CB40 PC1.0 0x00B52EB8 XB1.0 ?. Name src: inferred
NiPointer<NiD3DPixelShader> g_aspLighting30PixelShadersB[39];

// INIT PC1.2.1 0x00A11C10 XB1.2.1 ? PC1.2 0x00A051E0 PC1.1 0x009EE810 PC1.0 0x009DD1C0 XB1.0 ?.
// DEST PC1.2.1 0x00A27860 XB1.2.1 ? PC1.2 0x00A26F00 PC1.1 0x009FB320 PC1.0 0x009E9CB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B47288 XB1.2.1 ? PC1.2 0x00BA2E08 PC1.1 0x00B6D2F8 PC1.0 0x00B53670 XB1.0 ?. Name src: FNV PDB
NiPointer<NiD3DVertexShader> Lighting30Shader::spVertexShader[32];

// INIT PC1.2.1 0x00A11C40 XB1.2.1 ? PC1.2 0x00A05210 PC1.1 0x009EE840 PC1.0 0x009DD1F0 XB1.0 ?.
// DEST PC1.2.1 0x00A27880 XB1.2.1 ? PC1.2 0x00A26F20 PC1.1 0x009FB340 PC1.0 0x009E9CD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B473D0 XB1.2.1 ? PC1.2 0x00BA2F50 PC1.1 0x00B6D378 PC1.0 0x00B536F0 XB1.0 ?. Name src: FNV PDB
NiD3DPassPtr Lighting30Shader::spPass[54];

// INIT PC1.2.1 0x00A11C70 XB1.2.1 ? PC1.2 0x00A05240 PC1.1 0x009EE870 PC1.0 0x009DD220 XB1.0 ?.
// DEST PC1.2.1 0x00A278A0 XB1.2.1 ? PC1.2 0x00A26F40 PC1.1 0x009FB360 PC1.0 0x009E9CF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46B98 XB1.2.1 ? PC1.2 0x00BA2718 PC1.1 0x00B6D060 PC1.0 0x00B533D8 XB1.0 ?. Name src: FNV PDB
NiPointer<NiD3DShaderConstantMapEntry> Lighting30Shader::pVertexConstantMapEntry[33];

// INIT PC1.2.1 0x00A11CA0 XB1.2.1 ? PC1.2 0x00A05270 PC1.1 0x009EE8A0 PC1.0 0x009DD250 XB1.0 ?.
// DEST PC1.2.1 0x00A278C0 XB1.2.1 ? PC1.2 0x00A26F60 PC1.1 0x009FB380 PC1.0 0x009E9D10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B47308 XB1.2.1 ? PC1.2 0x00BA2E88 PC1.1 0x00B6CF98 PC1.0 0x00B53310 XB1.0 ?. Name src: inferred
NiPointer<NiRefObject> g_aspLighting30EntriesB[49];

// INIT PC1.2.1 0x00A11CD0 XB1.2.1 ? PC1.2 0x00A052A0 PC1.1 0x009EE8D0 PC1.0 0x009DD280 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46CC8 XB1.2.1 ? PC1.2 0x00BA2848 PC1.1 0x00B6D0E8 PC1.0 0x00B53460 XB1.0 ?. Name src: FNV PDB
NiColorA Lighting30Shader::pVSConstant[33];

// INIT PC1.2.1 0x00A11D00 XB1.2.1 ? PC1.2 0x00A052D0 PC1.1 0x009EE900 PC1.0 0x009DD2B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46F78 XB1.2.1 ? PC1.2 0x00BA2AF8 PC1.1 0x00B6CBE0 PC1.0 0x00B52F58 XB1.0 ?. Name src: FNV PDB
NiColorA Lighting30Shader::pPSConstant[49];

// INIT PC1.2.1 0x00A11D30 XB1.2.1 ? PC1.2 0x00A05300 PC1.1 0x009EE930 PC1.0 0x009DD2E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46CBC XB1.2.1 ? PC1.2 0x00BA283C PC1.1 0x00B6CF8C PC1.0 0x00B53304 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(Lighting30Shader, NiD3DDefaultShader);

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007FAAB0 XB1.2.1 0x82716D78 PC1.2 0x00809D30 PC1.1 0x0089AD50 PC1.0 0x0089A1D0 XB1.0 ?.
void Lighting30Shader::ReloadShaders()
{
    LoadShaders();
    PresetStages();
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007FAAD0 XB1.2.1 ? PC1.2 0x00809D50 PC1.1 0x0089AD70 PC1.0 0x0089A1F0 XB1.0 ?.
void Lighting30Shader::SetLightData(UInt32 uiIndex, NiColorA kValue)
{
    if (uiIndex <= 0x13)
    {
        Lighting30Shader::pPSConstant[10 + uiIndex * 2] = kValue;
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007FAB00 XB1.2.1 ? PC1.2 0x00809D80 PC1.1 0x0089ADB0 PC1.0 0x0089A230 XB1.0 ?.
void Lighting30Shader::SetLightColor(UInt32 uiIndex, NiColorA kValue)
{
    if (uiIndex <= 0x13)
    {
        Lighting30Shader::pPSConstant[9 + uiIndex * 2] = kValue;
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007FAB30 XB1.2.1 ? PC1.2 0x00809DB0 PC1.1 0x0089ADF0 PC1.0 0x0089A270 XB1.0 ?.
void Lighting30Shader::SetAmbientColor(NiColorA kValue)
{
    Lighting30Shader::pPSConstant[0] = kValue;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007FED20 XB1.2.1 0x8271B3C8 PC1.2 0x0080DFA0 PC1.1 0x0089F270 PC1.0 0x0089E6F0 XB1.0 ?.
void Lighting30Shader::UpdatePipelineTexEffect(BSShaderPPLightingProperty* apBSSProp, NiD3DPass* apPass)
{
    BSShaderPPLightingProperty::TextureEffectData* pdata = apBSSProp->spTexEffectData;
    if (!pdata)
        return;
    NiD3DTextureStage* pStage = (NiD3DTextureStage*)(NiD3DTextureStage*)apPass->m_kStages.GetAt(0);
    NiTexture* pTarget;
    if (apBSSProp->GetNormalTexture(0))
        pTarget = apBSSProp->GetNormalTexture(0);
    else
        pTarget = ((apBSSProp->ulFlags & 0x80) > 0) ? (NiTexture*)g_spShaderGreyTexture : (NiTexture*)g_spShaderFlatNormalTexture;
    pStage->SetTexture((NiTexture*)(pTarget));
    ((NiD3DTextureStage*)pStage)->SetClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
    NiD3DTextureStage* pStage2 = (NiD3DTextureStage*)(NiD3DTextureStage*)apPass->m_kStages.GetAt(1);
    NiTexture* pTexture = pdata->spTexture;
    if (pdata->spTexture)
        pStage2->SetTexture((NiTexture*)(pTexture));
    else
        pStage2->SetTexture((NiTexture*)(g_spShaderWhiteTexture));
    ((NiD3DTextureStage*)pStage2)->SetClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
    ClearUnusedStages(apPass, 2);
    UInt32 uiValue = pdata->eSrcBlendMode;
    apPass->SetRenderState(D3DRS_SRCBLEND, uiValue, false);
    uiValue = pdata->eDestBlendMode;
    apPass->SetRenderState(D3DRS_DESTBLEND, uiValue, false);
    uiValue = pdata->eBlendOperation;
    apPass->SetRenderState(D3DRS_BLENDOP, uiValue, true);
    uiValue = pdata->eZTestFunction;
    apPass->SetRenderState(D3DRS_ZFUNC, uiValue, false);
}

// Values handed to the slot 25 setter.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007FECF0 XB1.2.1 0x827180B0 PC1.2 0x0080DF70 PC1.1 0x0089F240 PC1.0 0x0089E6C0 XB1.0 ?.
void Lighting30Shader::ClearPassStages()
{
    for (SInt32 i = 0; i < 54; i++)
        ClearPass(Lighting30Shader::spPass[i]);
}

// Shared shaders of the lighting passes.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007FB390 XB1.2.1 ? PC1.2 0x0080A610 PC1.1 0x0089B610 PC1.0 0x0089AA90 XB1.0 ?.
void Lighting30Shader::RecreateRendererData()
{
    if (m_spShaderDecl)
    {
        for (UInt32 i = 0; i < 32; ++i)
            if (Lighting30Shader::spVertexShader[i])
                Lighting30Shader::spVertexShader[i]->RecreateRendererData();
    }
    for (UInt32 i = 0; i < 39; ++i)
    {
        if (g_aspLighting30PixelShadersA[i])
            g_aspLighting30PixelShadersA[i]->RecreateRendererData();
        if (g_aspLighting30PixelShadersB[i])
            g_aspLighting30PixelShadersB[i]->RecreateRendererData();
    }
    NiD3DDefaultShader::RecreateRendererData();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007FB400 XB1.2.1 0x82718B20 PC1.2 0x0080A680 PC1.1 0x0089B680 PC1.0 0x0089AB00 XB1.0 ?.
UInt32 Lighting30Shader::SetupRenderingPass(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    BSShaderProperty* pProperty = (BSShaderProperty*)apState->GetAt(4);
    SInt32 uiMatch = !pProperty ? 0 : pProperty->GetShaderPropertyType() == 10;
    Lighting30ShaderProperty* pLighting = uiMatch ? (Lighting30ShaderProperty*)pProperty : 0;
    if (pLighting)
        pLighting->bLightsTransformed = false;
    return BSShader::SetupRenderingPass(apGeometry, apSkin, apRendererData, apState, apEffects, arWorld, arWorldBound);
}

// Shared passes of the lighting shader.
// GLOBAL PC1.2.1 0x00B473D0 XB1.2.1 ? PC1.2 0x00BA2F50 PC1.1 0x00B6D378 PC1.0 0x00B536F0 XB1.0 ?. Name src: inferred

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007FEC30 XB1.2.1 0x8271B300 PC1.2 0x0080DEB0 PC1.1 0x0089F190 PC1.0 0x0089E610 XB1.0 ?.
bool Lighting30Shader::LoadStagesAndPasses()
{
    for (UInt32 i = 0; i < 54; ++i)
        Lighting30Shader::spPass[i] = NiD3DPass::CreateNewPass();
    PresetStages();
    return true;
}

// Shared shaders of the lighting passes released on reset.
// GLOBAL PC1.2.1 0x00B46ED8 XB1.2.1 ? PC1.2 0x00BA2A58 PC1.1 0x00B6CEF0 PC1.0 0x00B53268 XB1.0 ?. Name src: inferred
extern NiPointer<NiD3DPixelShader> g_aspLighting30PixelShadersA[39];
// GLOBAL PC1.2.1 0x00B46C20 XB1.2.1 ? PC1.2 0x00BA27A0 PC1.1 0x00B6CB40 PC1.0 0x00B52EB8 XB1.0 ?. Name src: inferred
extern NiPointer<NiD3DPixelShader> g_aspLighting30PixelShadersB[39];

// Returns the vertex shader profile.

#pragma warning(push)
#pragma warning(disable: 4716)
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007FD560 XB1.2.1 0x82716F30 PC1.2 0x0080C7E0 PC1.1 0x0089DA50 PC1.0 0x0089CED0 XB1.0 ?.
bool Lighting30Shader::LoadVertexShaders()
{
    BSShader::tshader pshader[32];
    pshader[0].pFilename = "lighting\\3x\\SM3Lighting.v.hlsl";
    pshader[0].pMacros[0].Name = 0;
    memset(&pshader[0].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    pshader[1].pFilename = "lighting\\3x\\SM3Lighting.v.hlsl";
    pshader[1].pMacros[0].Name = "SKIN";
    pshader[1].pMacros[0].Definition = "";
    pshader[1].pMacros[1].Name = 0;
    memset(&pshader[1].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[2].pFilename = "lighting\\3x\\SM3Lighting.v.hlsl";
    pshader[2].pMacros[0].Name = "VC";
    pshader[2].pMacros[0].Definition = "";
    pshader[2].pMacros[1].Name = 0;
    memset(&pshader[2].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[3].pFilename = "lighting\\3x\\SM3Lighting.v.hlsl";
    pshader[3].pMacros[0].Name = "SKIN";
    pshader[3].pMacros[0].Definition = "";
    pshader[3].pMacros[1].Name = "VC";
    pshader[3].pMacros[1].Definition = "";
    pshader[3].pMacros[2].Name = 0;
    memset(&pshader[3].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[4].pFilename = "lighting\\3x\\SM3Lighting.v.hlsl";
    pshader[4].pMacros[0].Name = "PROJSHADOW";
    pshader[4].pMacros[0].Definition = "";
    pshader[4].pMacros[1].Name = 0;
    memset(&pshader[4].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[5].pFilename = "lighting\\3x\\SM3Lighting.v.hlsl";
    pshader[5].pMacros[0].Name = "SKIN";
    pshader[5].pMacros[0].Definition = "";
    pshader[5].pMacros[1].Name = "PROJSHADOW";
    pshader[5].pMacros[1].Definition = "";
    pshader[5].pMacros[2].Name = 0;
    memset(&pshader[5].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[6].pFilename = "lighting\\3x\\SM3Lighting.v.hlsl";
    pshader[6].pMacros[0].Name = "VC";
    pshader[6].pMacros[0].Definition = "";
    pshader[6].pMacros[1].Name = "PROJSHADOW";
    pshader[6].pMacros[1].Definition = "";
    pshader[6].pMacros[2].Name = 0;
    memset(&pshader[6].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[7].pFilename = "lighting\\3x\\SM3Lighting.v.hlsl";
    pshader[7].pMacros[0].Name = "SKIN";
    pshader[7].pMacros[0].Definition = "";
    pshader[7].pMacros[1].Name = "VC";
    pshader[7].pMacros[1].Definition = "";
    pshader[7].pMacros[2].Name = "PROJSHADOW";
    pshader[7].pMacros[2].Definition = "";
    pshader[7].pMacros[3].Name = 0;
    memset(&pshader[7].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pshader[8].pFilename = "lighting\\2x\\v\\EnvMap.v.hlsl";
    pshader[8].pMacros[0].Name = "SM3";
    pshader[8].pMacros[0].Definition = "";
    pshader[8].pMacros[1].Name = "ENVMAP";
    pshader[8].pMacros[1].Definition = 0;
    pshader[8].pMacros[2].Name = 0;
    memset(&pshader[8].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[9].pFilename = "lighting\\2x\\v\\EnvMap.v.hlsl";
    pshader[9].pMacros[0].Name = "SM3";
    pshader[9].pMacros[0].Definition = "";
    pshader[9].pMacros[1].Name = "ENVMAP";
    pshader[9].pMacros[1].Definition = 0;
    pshader[9].pMacros[2].Name = "VC";
    pshader[9].pMacros[2].Definition = "";
    pshader[9].pMacros[3].Name = 0;
    memset(&pshader[9].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pshader[10].pFilename = "lighting\\2x\\v\\EnvMap.v.hlsl";
    pshader[10].pMacros[0].Name = "SM3";
    pshader[10].pMacros[0].Definition = "";
    pshader[10].pMacros[1].Name = "ENVMAP";
    pshader[10].pMacros[1].Definition = 0;
    pshader[10].pMacros[2].Name = "SKIN";
    pshader[10].pMacros[2].Definition = "";
    pshader[10].pMacros[3].Name = 0;
    memset(&pshader[10].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pshader[11].pFilename = "lighting\\2x\\v\\EnvMap.v.hlsl";
    pshader[11].pMacros[0].Name = "SM3";
    pshader[11].pMacros[0].Definition = "";
    pshader[11].pMacros[1].Name = "ENVMAP";
    pshader[11].pMacros[1].Definition = 0;
    pshader[11].pMacros[2].Name = "SKIN";
    pshader[11].pMacros[2].Definition = "";
    pshader[11].pMacros[3].Name = "VC";
    pshader[11].pMacros[3].Definition = "";
    pshader[11].pMacros[4].Name = 0;
    memset(&pshader[11].pMacros[4].Definition, 0, 9 * sizeof(const char*));
    pshader[12].pFilename = "lighting\\2x\\v\\EnvMap.v.hlsl";
    pshader[12].pMacros[0].Name = "SM3";
    pshader[12].pMacros[0].Definition = "";
    pshader[12].pMacros[1].Name = "ENVMAP";
    pshader[12].pMacros[1].Definition = 0;
    pshader[12].pMacros[2].Name = "EYE";
    pshader[12].pMacros[2].Definition = 0;
    pshader[12].pMacros[3].Name = 0;
    memset(&pshader[12].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pshader[13].pFilename = "lighting\\3x\\SM3SimpleShadow.v.hlsl";
    pshader[13].pMacros[0].Name = 0;
    memset(&pshader[13].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    pshader[14].pFilename = "lighting\\3x\\SM3SimpleShadow.v.hlsl";
    pshader[14].pMacros[0].Name = "VC";
    pshader[14].pMacros[0].Definition = 0;
    pshader[14].pMacros[1].Name = 0;
    memset(&pshader[14].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[15].pFilename = "lighting\\3x\\SM3SimpleShadow.v.hlsl";
    pshader[15].pMacros[0].Name = "SKIN";
    pshader[15].pMacros[0].Definition = "";
    pshader[15].pMacros[1].Name = 0;
    memset(&pshader[15].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[16].pFilename = "lighting\\3x\\SM3SimpleShadow.v.hlsl";
    pshader[16].pMacros[0].Name = "SKIN";
    pshader[16].pMacros[0].Definition = "";
    pshader[16].pMacros[1].Name = "VC";
    pshader[16].pMacros[1].Definition = 0;
    pshader[16].pMacros[2].Name = 0;
    memset(&pshader[16].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[17].pFilename = "lighting\\2x\\v\\Decal.v.hlsl";
    pshader[17].pMacros[0].Name = "SM3";
    pshader[17].pMacros[0].Definition = 0;
    pshader[17].pMacros[1].Name = "MAXDECALS";
    pshader[17].pMacros[1].Definition = "8";
    pshader[17].pMacros[2].Name = 0;
    memset(&pshader[17].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[18].pFilename = "lighting\\3x\\SM3DepthMap.v.hlsl";
    pshader[18].pMacros[0].Name = 0;
    memset(&pshader[18].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    pshader[19].pFilename = "lighting\\3x\\SM3DepthMap.v.hlsl";
    pshader[19].pMacros[0].Name = "SKIN";
    pshader[19].pMacros[0].Definition = "";
    pshader[19].pMacros[1].Name = 0;
    memset(&pshader[19].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[20].pFilename = "lighting\\2x\\v\\renderNormals.v.hlsl";
    pshader[20].pMacros[0].Name = "SM3";
    pshader[20].pMacros[0].Definition = 0;
    pshader[20].pMacros[1].Name = 0;
    memset(&pshader[20].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[21].pFilename = "lighting\\2x\\v\\renderNormals.v.hlsl";
    pshader[21].pMacros[0].Name = "SM3";
    pshader[21].pMacros[0].Definition = 0;
    pshader[21].pMacros[1].Name = "SKIN";
    pshader[21].pMacros[1].Definition = "";
    pshader[21].pMacros[2].Name = 0;
    memset(&pshader[21].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[22].pFilename = "lighting\\2x\\v\\renderNormals.v.hlsl";
    pshader[22].pMacros[0].Name = "SM3";
    pshader[22].pMacros[0].Definition = 0;
    pshader[22].pMacros[1].Name = "FIRE";
    pshader[22].pMacros[1].Definition = "";
    pshader[22].pMacros[2].Name = 0;
    memset(&pshader[22].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[23].pFilename = "lighting\\2x\\v\\renderNormals.v.hlsl";
    pshader[23].pMacros[0].Name = "SM3";
    pshader[23].pMacros[0].Definition = 0;
    pshader[23].pMacros[1].Name = "CLEAR";
    pshader[23].pMacros[1].Definition = "";
    pshader[23].pMacros[2].Name = 0;
    memset(&pshader[23].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[24].pFilename = "lighting\\2x\\v\\renderNormals.v.hlsl";
    pshader[24].pMacros[0].Name = "SM3";
    pshader[24].pMacros[0].Definition = 0;
    pshader[24].pMacros[1].Name = "CLEAR";
    pshader[24].pMacros[1].Definition = "";
    pshader[24].pMacros[2].Name = "SKIN";
    pshader[24].pMacros[2].Definition = "";
    pshader[24].pMacros[3].Name = 0;
    memset(&pshader[24].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pshader[25].pFilename = "lighting\\2x\\v\\localMap.v.hlsl";
    pshader[25].pMacros[0].Name = "SM3";
    pshader[25].pMacros[0].Definition = 0;
    pshader[25].pMacros[1].Name = 0;
    memset(&pshader[25].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[26].pFilename = "lighting\\2x\\v\\localMap.v.hlsl";
    pshader[26].pMacros[0].Name = "SM3";
    pshader[26].pMacros[0].Definition = 0;
    pshader[26].pMacros[1].Name = "SKIN";
    pshader[26].pMacros[1].Definition = "";
    pshader[26].pMacros[2].Name = 0;
    memset(&pshader[26].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[27].pFilename = "lighting\\2x\\v\\localMap.v.hlsl";
    pshader[27].pMacros[0].Name = "SM3";
    pshader[27].pMacros[0].Definition = 0;
    pshader[27].pMacros[1].Name = "CLEAR";
    pshader[27].pMacros[1].Definition = "";
    pshader[27].pMacros[2].Name = 0;
    memset(&pshader[27].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[28].pFilename = "lighting\\1x\\v\\texEffect.v.hlsl";
    pshader[28].pMacros[0].Name = 0;
    memset(&pshader[28].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    pshader[29].pFilename = "lighting\\1x\\v\\texEffect.v.hlsl";
    pshader[29].pMacros[0].Name = "SKIN";
    pshader[29].pMacros[0].Definition = "";
    pshader[29].pMacros[1].Name = 0;
    memset(&pshader[29].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[30].pFilename = "lighting\\3x\\SM3ZOnly.v.hlsl";
    pshader[30].pMacros[0].Name = 0;
    memset(&pshader[30].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    pshader[31].pFilename = "lighting\\3x\\SM3ZOnly.v.hlsl";
    pshader[31].pMacros[0].Name = "SKIN";
    pshader[31].pMacros[0].Definition = "";
    pshader[31].pMacros[1].Name = 0;
    memset(&pshader[31].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    const char* pcProfile = GetVertexShaderProfile();
    for (SInt32 i = 0; i < 32; ++i)
    {
        char ptempFName[0x104];
        char pcacheFName
[0x104];
        BSShader::MakePath(pshader[i].pFilename, ptempFName);
        sprintf(pcacheFName
, "SM3%03i.vso", i);
        Lighting30Shader::spVertexShader[i] = BSShader::CompileVertexShaderHLSL(ptempFName, pshader[i].pMacros, pcProfile, pcacheFName
, 0, 0);
    }
#ifdef VIBLIVION
    return true;   // retail falls off the end; callers ignore the result
#endif
}
#pragma warning(pop)

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007FDDE0 XB1.2.1 0x82717648 PC1.2 0x0080D060 PC1.1 0x0089E2B0 PC1.0 0x0089D730 XB1.0 ?.
void Lighting30Shader::LoadPixelShaders()
{
    BSShader::tshader pshader[39];
    pshader[0].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[0].pMacros[0].Name = "MAXLIGHTS";
    pshader[0].pMacros[0].Definition = "9";
    pshader[0].pMacros[1].Name = 0;
    memset(&pshader[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[1].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[1].pMacros[0].Name = "MAXLIGHTS";
    pshader[1].pMacros[0].Definition = "8";
    pshader[1].pMacros[1].Name = "SPECULAR";
    pshader[1].pMacros[1].Definition = 0;
    pshader[1].pMacros[2].Name = 0;
    memset(&pshader[1].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[2].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[2].pMacros[0].Name = "MAXLIGHTS";
    pshader[2].pMacros[0].Definition = "8";
    pshader[2].pMacros[1].Name = "HAIR";
    pshader[2].pMacros[1].Definition = "1";
    pshader[2].pMacros[2].Name = 0;
    memset(&pshader[2].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[3].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[3].pMacros[0].Name = "MAXLIGHTS";
    pshader[3].pMacros[0].Definition = "7";
    pshader[3].pMacros[1].Name = "HAIR";
    pshader[3].pMacros[1].Definition = "1";
    pshader[3].pMacros[2].Name = "SPECULAR";
    pshader[3].pMacros[2].Definition = 0;
    pshader[3].pMacros[3].Name = 0;
    memset(&pshader[3].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pshader[4].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[4].pMacros[0].Name = "MAXLIGHTS";
    pshader[4].pMacros[0].Definition = "8";
    pshader[4].pMacros[1].Name = "PARALLAX";
    pshader[4].pMacros[1].Definition = "";
    pshader[4].pMacros[2].Name = 0;
    memset(&pshader[4].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[5].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[5].pMacros[0].Name = "MAXLIGHTS";
    pshader[5].pMacros[0].Definition = "8";
    pshader[5].pMacros[1].Name = "PARALLAX";
    pshader[5].pMacros[1].Definition = "";
    pshader[5].pMacros[2].Name = "SPECULAR";
    pshader[5].pMacros[2].Definition = 0;
    pshader[5].pMacros[3].Name = 0;
    memset(&pshader[5].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pshader[6].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[6].pMacros[0].Name = "MAXLIGHTS";
    pshader[6].pMacros[0].Definition = "8";
    pshader[6].pMacros[1].Name = "FACEGENBLEND";
    pshader[6].pMacros[1].Definition = "";
    pshader[6].pMacros[2].Name = 0;
    memset(&pshader[6].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[7].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[7].pMacros[0].Name = "MAXLIGHTS";
    pshader[7].pMacros[0].Definition = "8";
    pshader[7].pMacros[1].Name = "FACEGENBLEND";
    pshader[7].pMacros[1].Definition = "";
    pshader[7].pMacros[2].Name = "SPECULAR";
    pshader[7].pMacros[2].Definition = 0;
    pshader[7].pMacros[3].Name = 0;
    memset(&pshader[7].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pshader[8].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[8].pMacros[0].Name = "MAXLIGHTS";
    pshader[8].pMacros[0].Definition = "8";
    pshader[8].pMacros[1].Name = "GLOW";
    pshader[8].pMacros[1].Definition = "";
    pshader[8].pMacros[2].Name = 0;
    memset(&pshader[8].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[9].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[9].pMacros[0].Name = "MAXLIGHTS";
    pshader[9].pMacros[0].Definition = "8";
    pshader[9].pMacros[1].Name = "GLOW";
    pshader[9].pMacros[1].Definition = "";
    pshader[9].pMacros[2].Name = "SPECULAR";
    pshader[9].pMacros[2].Definition = 0;
    pshader[9].pMacros[3].Name = 0;
    memset(&pshader[9].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pshader[10].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[10].pMacros[0].Name = "MAXLIGHTS";
    pshader[10].pMacros[0].Definition = "8";
    pshader[10].pMacros[1].Name = "PROJSHADOW";
    pshader[10].pMacros[1].Definition = "";
    pshader[10].pMacros[2].Name = 0;
    memset(&pshader[10].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[11].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[11].pMacros[0].Name = "MAXLIGHTS";
    pshader[11].pMacros[0].Definition = "8";
    pshader[11].pMacros[1].Name = "SPECULAR";
    pshader[11].pMacros[1].Definition = 0;
    pshader[11].pMacros[2].Name = "PROJSHADOW";
    pshader[11].pMacros[2].Definition = "";
    pshader[11].pMacros[3].Name = 0;
    memset(&pshader[11].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pshader[12].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[12].pMacros[0].Name = "MAXLIGHTS";
    pshader[12].pMacros[0].Definition = "8";
    pshader[12].pMacros[1].Name = "HAIR";
    pshader[12].pMacros[1].Definition = "1";
    pshader[12].pMacros[2].Name = "PROJSHADOW";
    pshader[12].pMacros[2].Definition = "";
    pshader[12].pMacros[3].Name = 0;
    memset(&pshader[12].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pshader[13].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[13].pMacros[0].Name = "MAXLIGHTS";
    pshader[13].pMacros[0].Definition = "7";
    pshader[13].pMacros[1].Name = "HAIR";
    pshader[13].pMacros[1].Definition = "1";
    pshader[13].pMacros[2].Name = "SPECULAR";
    pshader[13].pMacros[2].Definition = 0;
    pshader[13].pMacros[3].Name = "PROJSHADOW";
    pshader[13].pMacros[3].Definition = "";
    pshader[13].pMacros[4].Name = 0;
    memset(&pshader[13].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    pshader[14].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[14].pMacros[0].Name = "MAXLIGHTS";
    pshader[14].pMacros[0].Definition = "8";
    pshader[14].pMacros[1].Name = "PARALLAX";
    pshader[14].pMacros[1].Definition = "";
    pshader[14].pMacros[2].Name = "PROJSHADOW";
    pshader[14].pMacros[2].Definition = "";
    pshader[14].pMacros[3].Name = 0;
    memset(&pshader[14].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pshader[15].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[15].pMacros[0].Name = "MAXLIGHTS";
    pshader[15].pMacros[0].Definition = "8";
    pshader[15].pMacros[1].Name = "PARALLAX";
    pshader[15].pMacros[1].Definition = "";
    pshader[15].pMacros[2].Name = "SPECULAR";
    pshader[15].pMacros[2].Definition = 0;
    pshader[15].pMacros[3].Name = "PROJSHADOW";
    pshader[15].pMacros[3].Definition = "";
    pshader[15].pMacros[4].Name = 0;
    memset(&pshader[15].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    pshader[16].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[16].pMacros[0].Name = "MAXLIGHTS";
    pshader[16].pMacros[0].Definition = "8";
    pshader[16].pMacros[1].Name = "FACEGENBLEND";
    pshader[16].pMacros[1].Definition = "";
    pshader[16].pMacros[2].Name = "PROJSHADOW";
    pshader[16].pMacros[2].Definition = "";
    pshader[16].pMacros[3].Name = 0;
    memset(&pshader[16].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pshader[17].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[17].pMacros[0].Name = "MAXLIGHTS";
    pshader[17].pMacros[0].Definition = "8";
    pshader[17].pMacros[1].Name = "FACEGENBLEND";
    pshader[17].pMacros[1].Definition = "";
    pshader[17].pMacros[2].Name = "SPECULAR";
    pshader[17].pMacros[2].Definition = 0;
    pshader[17].pMacros[3].Name = "PROJSHADOW";
    pshader[17].pMacros[3].Definition = "";
    pshader[17].pMacros[4].Name = 0;
    memset(&pshader[17].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    pshader[18].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[18].pMacros[0].Name = "MAXLIGHTS";
    pshader[18].pMacros[0].Definition = "8";
    pshader[18].pMacros[1].Name = "GLOW";
    pshader[18].pMacros[1].Definition = "";
    pshader[18].pMacros[2].Name = "PROJSHADOW";
    pshader[18].pMacros[2].Definition = "";
    pshader[18].pMacros[3].Name = 0;
    memset(&pshader[18].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pshader[19].pFilename = "lighting\\3x\\SM3Lighting.p.hlsl";
    pshader[19].pMacros[0].Name = "MAXLIGHTS";
    pshader[19].pMacros[0].Definition = "8";
    pshader[19].pMacros[1].Name = "GLOW";
    pshader[19].pMacros[1].Definition = "";
    pshader[19].pMacros[2].Name = "SPECULAR";
    pshader[19].pMacros[2].Definition = 0;
    pshader[19].pMacros[3].Name = "PROJSHADOW";
    pshader[19].pMacros[3].Definition = "";
    pshader[19].pMacros[4].Name = 0;
    memset(&pshader[19].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    pshader[20].pFilename = "lighting\\2x\\p\\EnvMap.p.hlsl";
    pshader[20].pMacros[0].Name = "SM3";
    pshader[20].pMacros[0].Definition = "";
    pshader[20].pMacros[1].Name = 0;
    memset(&pshader[20].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[21].pFilename = "lighting\\2x\\p\\EnvMap.p.hlsl";
    pshader[21].pMacros[0].Name = "SM3";
    pshader[21].pMacros[0].Definition = "";
    pshader[21].pMacros[1].Name = "WINDOW";
    pshader[21].pMacros[1].Definition = 0;
    pshader[21].pMacros[2].Name = 0;
    memset(&pshader[21].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[22].pFilename = "lighting\\2x\\p\\EnvMap.p.hlsl";
    pshader[22].pMacros[0].Name = "SM3";
    pshader[22].pMacros[0].Definition = "";
    pshader[22].pMacros[1].Name = "EYE";
    pshader[22].pMacros[1].Definition = 0;
    pshader[22].pMacros[2].Name = 0;
    memset(&pshader[22].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[23].pFilename = "lighting\\3x\\SM3SimpleShadow.p.hlsl";
    pshader[23].pMacros[0].Name = "SOFTSHADOW";
    pshader[23].pMacros[0].Definition = "4";
    pshader[23].pMacros[1].Name = "DEPTHBIAS";
    pshader[23].pMacros[1].Definition = "-2";
    pshader[23].pMacros[2].Name = 0;
    memset(&pshader[23].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[24].pFilename = "lighting\\2x\\p\\Decal.p.hlsl";
    pshader[24].pMacros[0].Name = "SM3";
    pshader[24].pMacros[0].Definition = 0;
    pshader[24].pMacros[1].Name = "MAXDECALS";
    pshader[24].pMacros[1].Definition = "8";
    pshader[24].pMacros[2].Name = 0;
    memset(&pshader[24].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[25].pFilename = "lighting\\2x\\p\\Decal.p.hlsl";
    pshader[25].pMacros[0].Name = "SM3";
    pshader[25].pMacros[0].Definition = 0;
    pshader[25].pMacros[1].Name = "MAXDECALS";
    pshader[25].pMacros[1].Definition = "8";
    pshader[25].pMacros[2].Name = "ALPHA";
    pshader[25].pMacros[2].Definition = 0;
    pshader[25].pMacros[3].Name = 0;
    memset(&pshader[25].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pshader[26].pFilename = "lighting\\3x\\SM3DepthMap.p.hlsl";
    pshader[26].pMacros[0].Name = 0;
    memset(&pshader[26].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    pshader[27].pFilename = "lighting\\3x\\SM3DepthMap.p.hlsl";
    pshader[27].pMacros[0].Name = 0;
    memset(&pshader[27].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    pshader[28].pFilename = "lighting\\2x\\p\\renderNormals.p.hlsl";
    pshader[28].pMacros[0].Name = "SM3";
    pshader[28].pMacros[0].Definition = 0;
    pshader[28].pMacros[1].Name = 0;
    memset(&pshader[28].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[29].pFilename = "lighting\\2x\\p\\renderNormals.p.hlsl";
    pshader[29].pMacros[0].Name = "SM3";
    pshader[29].pMacros[0].Definition = 0;
    pshader[29].pMacros[1].Name = 0;
    memset(&pshader[29].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[30].pFilename = "lighting\\2x\\p\\renderNormals.p.hlsl";
    pshader[30].pMacros[0].Name = "SM3";
    pshader[30].pMacros[0].Definition = 0;
    pshader[30].pMacros[1].Name = "FIRE";
    pshader[30].pMacros[1].Definition = "";
    pshader[30].pMacros[2].Name = 0;
    memset(&pshader[30].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[31].pFilename = "lighting\\2x\\p\\renderNormals.p.hlsl";
    pshader[31].pMacros[0].Name = "SM3";
    pshader[31].pMacros[0].Definition = 0;
    pshader[31].pMacros[1].Name = "CLEAR";
    pshader[31].pMacros[1].Definition = "";
    pshader[31].pMacros[2].Name = 0;
    memset(&pshader[31].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[32].pFilename = "lighting\\2x\\p\\renderNormals.p.hlsl";
    pshader[32].pMacros[0].Name = "SM3";
    pshader[32].pMacros[0].Definition = 0;
    pshader[32].pMacros[1].Name = "CLEAR";
    pshader[32].pMacros[1].Definition = "";
    pshader[32].pMacros[2].Name = 0;
    memset(&pshader[32].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[33].pFilename = "lighting\\2x\\p\\localMap.p.hlsl";
    pshader[33].pMacros[0].Name = "SM3";
    pshader[33].pMacros[0].Definition = 0;
    pshader[33].pMacros[1].Name = 0;
    memset(&pshader[33].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[34].pFilename = "lighting\\2x\\p\\localMap.p.hlsl";
    pshader[34].pMacros[0].Name = "SM3";
    pshader[34].pMacros[0].Definition = 0;
    pshader[34].pMacros[1].Name = "CLEAR";
    pshader[34].pMacros[1].Definition = 0;
    pshader[34].pMacros[2].Name = 0;
    memset(&pshader[34].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[35].pFilename = "lighting\\1x\\p\\texEffect.p.hlsl";
    pshader[35].pMacros[0].Name = "HQ";
    pshader[35].pMacros[0].Definition = "";
    pshader[35].pMacros[1].Name = 0;
    memset(&pshader[35].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[36].pFilename = "lighting\\1x\\p\\texEffect.p.hlsl";
    pshader[36].pMacros[0].Name = "HQ";
    pshader[36].pMacros[0].Definition = "";
    pshader[36].pMacros[1].Name = 0;
    memset(&pshader[36].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[37].pFilename = "lighting\\3x\\SM3ZOnly.p.hlsl";
    pshader[37].pMacros[0].Name = 0;
    memset(&pshader[37].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    pshader[38].pFilename = "lighting\\3x\\SM3ZOnly.p.hlsl";
    pshader[38].pMacros[0].Name = 0;
    memset(&pshader[38].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    const char* pcProfile = GetPixelShaderProfile(0);
    // Light-count overrides for the MAXLIGHTS (and HAIR) definitions, picked by the shader model the hardware reports.
    char acTwenty[3]; memcpy(acTwenty, "20", 3);
    char acFifteen[3]; memcpy(acFifteen, "15", 3);
    char acTen[3]; memcpy(acTen, "10", 3);
    char acEight[3] = "8";
    char acSeven[3] = "7";
    char acFour[3] = "4";
    char acTwo[3] = "2";
    for (SInt32 i = 0; i < 39; ++i)
    {
        char ptempFName[0x104];
        char pcacheFName
[0x104];
        BSShader::MakePath(pshader[i].pFilename, ptempFName);
        sprintf(pcacheFName
, "SM3%03i.pso", i);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        SInt32 iModel = BSShaderManager::eShaderLevel;  // 1.0/1.1 read the level directly
#else
        SInt32 iModel = BSShaderManager::GetShaderLevel(0);
#endif
        if (iModel == 7)
        {
            if (i < 0x14)
                pshader[i].pMacros[0].Definition = acTwenty;
            if (i == 2 || i == 3 || i == 0xC || i == 0xD)
                pshader[i].pMacros[1].Definition = acTwo;
            if (i == 0 || i == 2 || i == 4 || i == 8 || i == 0xC || i == 0xE || i == 0x12)
                pshader[i].pMacros[0].Definition = acFifteen;
            else if (i == 1 || i == 5 || i == 6 || i == 9 || i == 0xB || i == 0xF || i == 0x10)
                pshader[i].pMacros[0].Definition = acTen;
            else if (i < 0x14)
                pshader[i].pMacros[0].Definition = acEight;
            g_aspLighting30PixelShadersA[i] = BSShader::CompilePixelShaderHLSL(ptempFName, pshader[i].pMacros, pcProfile, pcacheFName
, 2, 1);
        }
        else if (iModel == 5)
        {
            if (i == 0 || i == 4 || i == 5 || i == 8 || i == 0xB || i == 0xE || i == 0xF || i == 0x10 || i == 0x11 || i == 9
                || i == 0xC || i == 0x12 || i == 0x13 || i == 6 || i == 7)
                pshader[i].pMacros[0].Definition = acSeven;
            g_aspLighting30PixelShadersA[i] = BSShader::CompilePixelShaderHLSL(ptempFName, pshader[i].pMacros, pcProfile, pcacheFName
, 0, 0);
        }
        else
        {
            g_aspLighting30PixelShadersA[i] = BSShader::CompilePixelShaderHLSL(ptempFName, pshader[i].pMacros, pcProfile, pcacheFName, 0, 0);
        }
        if (i < 0x14)
        {
            sprintf(pcacheFName
, "SM3LL%03i.pso", i);
            pshader[i].pMacros[0].Definition = acFour;
            g_aspLighting30PixelShadersB[i] = BSShader::CompilePixelShaderHLSL(ptempFName, pshader[i].pMacros, pcProfile, pcacheFName
, 0, 0);
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007FB250 XB1.2.1 0x82718948 PC1.2 0x0080A4D0 PC1.1 0x0089B4E0 PC1.0 0x0089A960 XB1.0 ?.
bool Lighting30Shader::Initialize()
{
    BSShader::Initialize();
    for (int i = 0; i < 32; i++)
        Lighting30Shader::spVertexShader[i] = 0;
    for (SInt32 i = 0; i < 39; ++i)
    {
        g_aspLighting30PixelShadersA[i] = 0;
        g_aspLighting30PixelShadersB[i] = 0;
    }
    for (int i = 0; i < 54; i++)
        Lighting30Shader::spPass[i] = 0;
    for (UInt32 i = 0; i < 33; ++i)
        Lighting30Shader::pVSConstant[i] = NiColorA::BLACK;
    for (UInt32 i = 0; i < 49; ++i)
        Lighting30Shader::pPSConstant[i] = NiColorA::BLACK;
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007FF350 XB1.2.1 0x8271BB68 PC1.2 0x0080E5D0 PC1.1 0x0089F950 PC1.0 0x0089EDD0 XB1.0 ?.
bool Lighting30Shader::SetupGeometry(NiGeometry* apGeometry)
{
    BSShaderProperty* pProperty = (BSShaderProperty*)apGeometry->GetProperty(NiProperty::SHADE);
    SInt32 uiMatch = !pProperty ? 0 : pProperty->GetShaderPropertyType() == 10;
    if (!uiMatch)
    {
        if (pProperty)
        {
            apGeometry->RemoveProperty(4);
        }
        BSShaderPPLightingProperty* pNew = new Lighting30ShaderProperty;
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
// FUNCTION PC1.2.1 0x007FB470 XB1.2.1 0x82718BB8 PC1.2 0x0080A6F0 PC1.1 0x0089B6E0 PC1.0 0x0089AB60 XB1.0 ?.
UInt32 Lighting30Shader::PreProcessPipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    NiPropertyState* pState = (NiPropertyState*)apState;
    BSShaderProperty* pShade = (BSShaderProperty*)pState->GetAt(4);
    NiAlphaProperty* pAlpha = (NiAlphaProperty*)pState->GetAt(0);
    int iIs = 0;
    if (pShade)
        iIs = pShade->GetShaderPropertyType() == 10;
    BSShaderProperty* pProp = iIs ? (BSShaderProperty*)pState->GetAt(4) : 0;
    if (g_iShaderMode < 0x156 || g_iShaderMode > 0x15A)
    {
        bool bBlend = false;
        bool bTest = false;
        if (pAlpha)
        {
            if (pAlpha->GetAlphaTesting())
            {
                if (!((pProp->ulFlags & 0x800) > 0) || pProp->GetAlpha() < 1.0)
                    bTest = true;
            }
            if (pAlpha->GetAlphaBlending())
            {
                if (pProp->GetAlpha() < 1.0 || (pProp->ulFlags & 0x100) > 0)
                    bBlend = true;
            }
        }
        if ((bBlend || bTest) && (UInt16)BSShaderManager::usRenderMode != 5)
        {
            if (bBlend)
            {
                m_pkD3DRenderState->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
                m_pkD3DRenderState->SetRenderState(D3DRS_SRCBLEND, m_pkD3DRenderState->m_auiAlphaBlendModes[pAlpha->GetSrcBlendMode()], false);
                m_pkD3DRenderState->SetRenderState(D3DRS_DESTBLEND, m_pkD3DRenderState->m_auiAlphaBlendModes[pAlpha->GetDestBlendMode()], false);
            }
            else
                m_pkD3DRenderState->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
            if (bTest)
            {
                m_pkD3DRenderState->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
                m_pkD3DRenderState->SetRenderState(D3DRS_ALPHAFUNC, m_pkD3DRenderState->m_auiAlphaTestModes[pAlpha->GetTestMode()], false);
                m_pkD3DRenderState->SetRenderState(D3DRS_ALPHAREF, pAlpha->GetTestRef(), false);
            }
            else
                m_pkD3DRenderState->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
        }
        else if ((g_iShaderMode < 0x14E || g_iShaderMode > 0x151) && (UInt16)BSShaderManager::usRenderMode != 5)
        {
            m_pkD3DRenderState->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
            m_pkD3DRenderState->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
        }
        else
        {
            if (pAlpha->GetAlphaTesting() || (pAlpha->GetAlphaBlending() && (UInt16)BSShaderManager::usRenderMode == 5))
            {
                m_pkD3DRenderState->ApplyAlpha(pAlpha);
                if (pAlpha->GetAlphaBlending())
                {
                    m_pkD3DRenderState->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
                    if (!pAlpha->GetAlphaTesting())
                    {
                        m_pkD3DRenderState->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
                        m_pkD3DRenderState->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
                        m_pkD3DRenderState->SetRenderState(D3DRS_ALPHAREF, 0x80, false);
                    }
                }
            }
            else if ((UInt16)BSShaderManager::usRenderMode != 5)
            {
                m_pkD3DRenderState->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
                m_pkD3DRenderState->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
                m_pkD3DRenderState->SetRenderState(D3DRS_ALPHAREF, 0, false);
            }
            else
                m_pkD3DRenderState->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
        }
    }
    m_pkD3DRenderState->ApplyStencil((const NiStencilProperty*)pState->GetAt(5));
    m_pkD3DRenderState->ApplyWireframe((const NiWireframeProperty*)pState->GetAt(8));
    return 0;
}

// GLOBAL PC1.2.1 0x00B46B3C XB1.2.1 ? PC1.2 0x00BA26BC PC1.1 0x00B6CAE0 PC1.0 0x00B52E58 XB1.0 ?. Name src: inferred
float g_fL30UOffset;
// GLOBAL PC1.2.1 0x00B46B40 XB1.2.1 ? PC1.2 0x00BA26C0 PC1.1 0x00000000 PC1.0 0x00000000 XB1.0 ?. Name src: inferred
float g_fL30VOffset;
// GLOBAL PC1.2.1 0x00B46B48 XB1.2.1 ? PC1.2 0x00BA26C8 PC1.1 0x00B6CAF8 PC1.0 0x00B52E70 XB1.0 ?. Name src: inferred
float g_afL30FillColor[4];
// GLOBAL PC1.2.1 0x00B46B58 XB1.2.1 ? PC1.2 0x00BA26D8 PC1.1 0x00B6CAFC PC1.0 0x00B52E74 XB1.0 ?. Name src: inferred
float g_afL30RimColor[4];
// GLOBAL PC1.2.1 0x00B46B68 XB1.2.1 ? PC1.2 0x00BA26E8 PC1.1 0x00B6CAEC PC1.0 0x00B52E64 XB1.0 ?. Name src: inferred
float g_afL30Vars[4];
// GLOBAL PC1.2.1 0x00B46B78 XB1.2.1 ? PC1.2 0x00BA26F8 PC1.1 0x00B6CB1C PC1.0 0x00B52E94 XB1.0 ?. Name src: inferred
float g_afL30FogColor[4];
// GLOBAL PC1.2.1 0x00B46B88 XB1.2.1 ? PC1.2 0x00BA2708 PC1.1 0x00B6CAE0 PC1.0 0x00B52E58 XB1.0 ?. Name src: inferred
float g_afL30FogParam[4];

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007FEE40 XB1.2.1 0x8271B548 PC1.2 0x0080E0C0 PC1.1 0x0089F3D0 PC1.0 0x0089E850 XB1.0 ?.
void Lighting30Shader::UpdateTexEffectConstants(NiGeometry* apGeometry, BSShaderProperty* apBSSProp, NiD3DPass* apPass)
{
    if (!apBSSProp)
        return;
    BSShaderPPLightingProperty::TextureEffectData* pData = ((BSShaderPPLightingProperty*)apBSSProp)->spTexEffectData;
    if (pData)
    {
        *(NiColorA*)&g_afL30FillColor[0] = pData->CurrentFillColor;
        *(NiColorA*)&g_afL30RimColor[0] = pData->CurrentRimColor;
        g_fL30UOffset = pData->fTextureUOffset;
        g_fL30VOffset = pData->fTextureVOffset;
        g_afL30Vars[0] = pData->fEdgeExponent;
        g_afL30Vars[1] = 1.0f;
    }
    *(NiColorA*)&g_afL30FogColor[0] = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
    *(NiColorA*)&g_afL30FogParam[0] = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
    if (apGeometry)
    {
        NiPropertyState* pState = apGeometry->GetPropertyState();
        BSFogProperty* pFog = (BSFogProperty*)pState->GetAt(NiProperty::FOG);
        if (pFog)
        {
            float fStart = pFog->Start;
            float fEnd = pFog->End;
            if (fEnd != 0.0f || fStart != 0.0f)
            {
                NiColor kfogcolor = pFog->GetFogColor();
                *(NiColorA*)&g_afL30FogParam[0] = NiColorA(fEnd, fEnd - fStart, 1.0f, 0.0f);
                *(NiColorA*)&g_afL30FogColor[0] = NiColorA(kfogcolor.r, kfogcolor.g, kfogcolor.b, 0.0f);
            }
        }
    }
}

// GLOBAL PC1.2.1 0x00B46964 XB1.2.1 ? PC1.2 0x00BA24E4 PC1.1 0x00B6C90C PC1.0 0x00B52C84 XB1.0 ?. Name src: FNV PDB
bool Lighting30Shader::bVSConstantEnable[33];
// GLOBAL PC1.2.1 0x00B46930 XB1.2.1 ? PC1.2 0x00BA24B0 PC1.1 0x00B6C8D8 PC1.0 0x00B52C50 XB1.0 ?. Name src: FNV PDB
bool Lighting30Shader::bPSConstantEnable[49];
// GLOBAL PC1.2.1 0x00B2DCFC XB1.2.1 ? PC1.2 0x00B28BAC PC1.1 0x00AE7BBC PC1.0 0x00AD25AC XB1.0 ?. Name src: inferred
SInt32 g_iLighting30Level = 20;

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007FAC40 XB1.2.1 0x82718270 PC1.2 0x00809EC0 PC1.1 0x0089AF20 PC1.0 0x0089A3A0 XB1.0 ?.
Lighting30Shader::Lighting30Shader(NiRefObject* apShaderDecl, NiRefObject* apSkinnedShaderDecl, NiRefObject* apShaderDeclVC, NiRefObject* apSkinnedShaderDeclVC)
{
    m_spShaderDecl = (NiD3DShaderDeclaration*)apShaderDecl;
    spShaderDecl = apShaderDecl;
    spSkinnedShaderDecl = apSkinnedShaderDecl;
    spShaderDeclVC = apShaderDeclVC;
    spSkinnedShaderDeclVC = apSkinnedShaderDeclVC;
    spTexEffectPConstantMap = 0;
    spTexEffectVConstantMap = 0;
    spDefaultPixelConstantMap = 0;
    spDefaultVertexConstantMap = 0;
    pkConstantGroup = 0;
    memset(Lighting30Shader::bVSConstantEnable, 0, sizeof(Lighting30Shader::bVSConstantEnable));
    memset(Lighting30Shader::bPSConstantEnable, 0, sizeof(Lighting30Shader::bPSConstantEnable));
    if (BSShaderManager::eShaderLevel < 7)
        g_iLighting30Level = 8;
}

// The default depth range: a constant (1.2's 0x00A93350 is its pooled __real@48f42400 literal in .rdata,
// shared with other TUs).
const float g_fLighting30DepthDefault = 500000.0f;

// Builds the depth pass of the lighting shader.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007FF080 XB1.2.1 0x8271B7E8 PC1.2 0x0080E300 PC1.1 0x0089F630 PC1.0 0x0089EAB0 XB1.0 ?.
UInt32 Lighting30Shader::UpdateDepthMap(BSShaderPPLightingProperty* apSource, UInt32 auiType, const NiPropertyState* apArgs)
{
    NiD3DPass* pPass = UpdatePass(auiType, apSource, false);
    if ((apSource->ulFlags & 2) > 0)
        m_spShaderDecl = (NiD3DShaderDeclaration*)(NiRefObject*)spSkinnedShaderDecl;
    else
        m_spShaderDecl = (NiD3DShaderDeclaration*)(NiRefObject*)spShaderDecl;
    Lighting30Shader::pPSConstant[6].r = 0.0f;
    Lighting30Shader::pPSConstant[6].g = 0.0f;
    pkConstantGroup->SetRegisterCount(0xB);
    Lighting30Shader::pVertexConstantMapEntry[32]->m_bActive = false;
    Lighting30Shader::pVertexConstantMapEntry[31]->m_bActive = false;
    for (SInt32 i = 0; i < g_iLighting30Level; ++i)
    {
        Lighting30Shader::bPSConstantEnable[10 + i * 2] = 0;
        Lighting30Shader::bPSConstantEnable[9 + i * 2] = 0;
    }
    Lighting30Shader::bPSConstantEnable[10] = 1;
    BSFogProperty* pFog = (BSFogProperty*)apArgs->GetFog();
    if (pFog)
    {
        float fNear = pFog->Start;
        float fFar = pFog->End;
        if (fFar == 0.0f && fNear == 0.0f)
        {
            Lighting30Shader::pVSConstant[15] = NiColorA(g_fLighting30DepthDefault, 0.0f, 1.0f, 0.0f);
            Lighting30Shader::pVSConstant[16] = NiColorA::BLACK;
        }
        else
        {
            NiColor kFogColor = pFog->GetFogColor();
            float fRange = fFar - fNear;
            Lighting30Shader::pVSConstant[15] = NiColorA(fFar, fRange, 1.0f, 0.0f);
            Lighting30Shader::pVSConstant[16] = NiColorA(kFogColor.r, kFogColor.g, kFogColor.b, 1.0f);
        }
    }
    else
    {
        Lighting30Shader::pVSConstant[15] = NiColorA(g_fLighting30DepthDefault, 0.0f, 1.0f, 0.0f);
        Lighting30Shader::pVSConstant[16] = NiColorA::BLACK;
    }
    NiMaterialProperty* pMat = (NiMaterialProperty*)apArgs->GetMaterial();
    if (pMat && pMat->GetAlpha() < 1.0f)
        Lighting30Shader::pPSConstant[3].r = pMat->GetAlpha();
    else
        Lighting30Shader::pPSConstant[3].r = 1.0f;
    m_spVertexConstantMap->SortByEnabled();
    m_spPixelConstantMap->SortByEnabled();
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    m_kPasses.SetAt(m_uiPassCount, pPass);
    ++m_uiPassCount;
    return 0;
}

// GLOBAL PC1.2.1 0x00B46B44 XB1.2.1 ? PC1.2 0x00BA26C4 PC1.1 0x00B6D1C8 PC1.0 0x00B53540 XB1.0 ?. Name src: inferred
float g_fL30InvBoundDiameter;

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007FCC80 XB1.2.1 0x8271A850 PC1.2 0x0080BF00 PC1.1 0x0089CFC0 PC1.0 0x0089C440 XB1.0 ?.
void Lighting30Shader::CreateConstantMaps()
{
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddPredefinedEntry("WorldViewProjTranspose", 0x20000009, 0, "");
        Lighting30Shader::pVertexConstantMapEntry[0] = m_spVertexConstantMap->GetEntry("WorldViewProjTranspose");
        m_spVertexConstantMap->AddPredefinedEntry("SkinWorldViewProjTranspose", 0x20000009, 1, "");
        Lighting30Shader::pVertexConstantMapEntry[1] = m_spVertexConstantMap->GetEntry("SkinWorldViewProjTranspose");
        m_spVertexConstantMap->AddPredefinedEntry("WorldViewTranspose", 0x20000009, 5, "");
        Lighting30Shader::pVertexConstantMapEntry[3] = m_spVertexConstantMap->GetEntry("WorldViewTranspose");
        m_spVertexConstantMap->AddPredefinedEntry("SkinWorldViewTranspose", 0x20000009, 6, "");
        Lighting30Shader::pVertexConstantMapEntry[4] = m_spVertexConstantMap->GetEntry("SkinWorldViewTranspose");
        m_spVertexConstantMap->AddEntry("BoneMatrix3", 0x20000009, 0x120000, 0x1f, 0x36, 0, 0, 0, 0, false);
        Lighting30Shader::pVertexConstantMapEntry[2] = m_spVertexConstantMap->GetEntry("BoneMatrix3");
        m_spVertexConstantMap->AddEntry("ConstantGroup", 0x10000009, 0, 0xa, 0x15, "", 0x150, 4, &Lighting30Shader::pVSConstant[10].r, false);
        m_spVertexConstantMap->AddEntry("decal fade", 0x10000009, 0, 0x20, 8, "", 0x80, 4, &g_akDecalFade[0].r, false);
        Lighting30Shader::pVertexConstantMapEntry[31] = m_spVertexConstantMap->GetEntry("decal fade");
        m_spVertexConstantMap->AddEntry("decal proj", 0x10000009, 0, 0x28, 0x20, "", 0x200, 4, g_afDecalProjections, false);
        Lighting30Shader::pVertexConstantMapEntry[32] = m_spVertexConstantMap->GetEntry("decal proj");
    }
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("ConstantGroup", 0x10000009, 0, 0, 0x31, "", 0x310, 4, &Lighting30Shader::pPSConstant[0].r, false);
        pkConstantGroup = m_spPixelConstantMap->GetEntry("ConstantGroup");
    }
    spDefaultVertexConstantMap = m_spVertexConstantMap;
    spDefaultPixelConstantMap = m_spPixelConstantMap;
    if (spTexEffectVConstantMap == 0)
    {
        NiPointer<NiD3DSCM_Vertex>& spMap = *(NiPointer<NiD3DSCM_Vertex>*)&spTexEffectVConstantMap;
        spMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        spMap->AddPredefinedEntry("WorldViewProjTranspose", 0x20000009, 0, "");
        spMap->AddPredefinedEntry("SkinWorldViewProjTranspose", 0x20000009, 4, "");
        spMap->AddEntry("BoneMatrix3", 0x20000009, 0x120000, 0xe, 0x36, 0, 0, 0, 0, false);
        spMap->AddEntry("EyePosition", 0x10000007, 0, 8, 1, "", 0x10, 4, &Lighting30Shader::pVSConstant[14].r, false);
        spMap->AddEntry("U Offset", 0x10000004, 0, 9, 1, "", 4, 4, &g_fL30UOffset, false);
        spMap->AddEntry("V Offset", 0x10000004, 0, 0xa, 1, "", 4, 4, &g_fL30VOffset, false);
        spMap->AddEntry("InvBoundDiameter", 0x10000004, 0, 0xb, 1, "", 4, 4, &g_fL30InvBoundDiameter, false);
        spMap->AddEntry("FogParam", 0x10000007, 0, 0xc, 1, "", 0x10, 4, g_afL30FogParam, false);
        spMap->AddEntry("FogColor", 0x10000007, 0, 0xd, 1, "", 0x10, 4, g_afL30FogColor, false);
    }
    if (spTexEffectPConstantMap == 0)
    {
        NiPointer<NiD3DSCM_Pixel>& spMap = *(NiPointer<NiD3DSCM_Pixel>*)&spTexEffectPConstantMap;
        spMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        spMap->AddEntry("Fill Color", 0x10000007, 0, 0, 1, "", 0x10, 4, g_afL30FillColor, false);
        spMap->AddEntry("Rim Color", 0x10000007, 0, 1, 1, "", 0x10, 4, g_afL30RimColor, false);
        spMap->AddEntry("Vars", 0x10000007, 0, 2, 1, "", 0x10, 4, g_afL30Vars, false);
    }
}

// Per-pass mask tables of the lighting passes.
UInt32 Lighting30Shader::ulVertexConstantFlags[54];
UInt32 Lighting30Shader::ulPixelConstantFlags[54];

// Empty in Oblivion;
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void Lighting30Shader::DisableNonVolatileConstantsForPass(UInt32 auiPassEnum)
{
}

// Switches the lighting shader to the constant maps of a pass and refreshes its feature flags.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007FD260 XB1.2.1 0x8271AFD0 PC1.2 0x0080C4E0 PC1.1 0x0089D750 PC1.0 0x0089CBD0 XB1.0 ?.
void Lighting30Shader::EnableConstantsForPass(UInt16 auiPassEnum, bool abAlphaPass)
{
    Lighting30Shader* pkThis = (Lighting30Shader*)(NiD3DShader*)BSShaderManager::GetSDInfo(0x1A)->spShader;
    UInt16 usPass = (UInt16)auiPassEnum;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: pass ranges as two compares.
    if (pkThis && usPass >= BSSM_3XTEXEFFECT && usPass <= BSSM_3XTEXEFFECT_S)
#else
    if (pkThis && (UInt16)(usPass - 0x15E) <= 1)
#endif
    {
        pkThis->m_spPixelConstantMap = pkThis->spTexEffectPConstantMap;
        pkThis->m_spVertexConstantMap = pkThis->spTexEffectVConstantMap;
    }
    else
    {
        pkThis->m_spPixelConstantMap = pkThis->spDefaultPixelConstantMap;
        pkThis->m_spVertexConstantMap = pkThis->spDefaultVertexConstantMap;
    }
    UInt32 uiIndex;
    if (usPass == 4)
        uiIndex = 1;
    else if (usPass == 5)
        uiIndex = 2;
    else
        uiIndex = usPass - 0x12A;
    for (SInt32 i = 0; i < 0x21; ++i)
    {
        if (i < 5)
        {
            if (Lighting30Shader::pVertexConstantMapEntry[i])
                Lighting30Shader::pVertexConstantMapEntry[i]->m_bActive = (Lighting30Shader::ulVertexConstantFlags[uiIndex] & (1 << (i + 1))) != 0;
        }
        else
            Lighting30Shader::bVSConstantEnable[i] = (Lighting30Shader::ulVertexConstantFlags[uiIndex] & (1 << (i + 1))) != 0;
    }
    for (SInt32 i = 0; i < 0x31; ++i)
        Lighting30Shader::bPSConstantEnable[i] = (Lighting30Shader::ulPixelConstantFlags[uiIndex] & (1 << (i + 1))) != 0;
    memset(&Lighting30Shader::bPSConstantEnable[5], 1, 3);
    memset(&Lighting30Shader::bVSConstantEnable[0x10], 1, 3);
    NiD3DPass* pPass;
    if (usPass == 4 || usPass == 5)
        pPass = Lighting30Shader::spPass[uiIndex];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    else if (usPass >= BSSM_3XRENDERNORMALS && usPass <= BSSM_3XLOCALMAP_CLEAR)
#else
    else if ((UInt16)(usPass - 0x156) <= 7)
#endif
    {
        pPass = Lighting30Shader::spPass[usPass - 0x12A];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 0xF, false);
        return;
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    else if (usPass > BSSM_3XOCCLUSION && usPass <= BSSM_3XTEXEFFECT_S)
#else
    else if ((UInt16)(usPass - 0x12B) <= 0x34)
#endif
    {
        pPass = Lighting30Shader::spPass[usPass - 0x12A];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
        return;
    }
    else
        pPass = Lighting30Shader::spPass[usPass - 0x12A];
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 0, false);
}

// FUNCTION PC1.2.1 0x007FAF20 XB1.2.1 0x827183D0 PC1.2 0x0080A1A0 PC1.1 0x0089B1E0 PC1.0 0x0089A660 XB1.0 ?.
Lighting30Shader::~Lighting30Shader()
{
    for (SInt32 i = 0; i < 32; i++)
        Lighting30Shader::spVertexShader[i] = 0;
    for (SInt32 i = 0; i < 39; i++)
    {
        g_aspLighting30PixelShadersA[i] = 0;
        g_aspLighting30PixelShadersB[i] = 0;
    }
    // The value table holds the shared lighting passes here.
    for (SInt32 i = 0; i < 54; i++)
        Lighting30Shader::spPass[i] = 0;
    m_spShaderDecl = 0;
    spShaderDecl = 0;
    spSkinnedShaderDecl = 0;
    spShaderDeclVC = 0;
    spSkinnedShaderDeclVC = 0;
    pkConstantGroup = 0;
}

// The ShadowProjData constants, shared with ShadowLightShader.

// Sets up the light, eye, world and clip plane constants of a lit pass.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007FB6F0 XB1.2.1 0x82718F78 PC1.2 0x0080A970 PC1.1 0x0089B980 PC1.0 0x0089AE00 XB1.0 ?.
UInt32 Lighting30Shader::SetupTransformations(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiSkinPartition::Partition* apPartition, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    BSShaderProperty* pProperty = (BSShaderProperty*)apState->GetShade();
    int iLighting;
    if (!pProperty)
        iLighting = 0;
    else
        iLighting = pProperty->GetShaderPropertyType() == 0xA;
    BSShaderProperty* pLighting = iLighting ? pProperty : 0;
    SInt32 iPassType = g_iShaderMode;
    bool bSkinned = (pLighting->ulFlags & 2) > 0;
    if (bSkinned)
    {
        if (!apPartition)
            return 0;
        if (!m_uiCurrentPass)
            BSShaderManager::pRenderer->CalculateBoneMatrices((NiSkinInstance*)apSkin, arWorld, false, 3, true);
        m_pkD3DRenderState->SetBoneCount(apPartition->m_usBonesPerVertex);
    }
    m_pkD3DRenderer->SetModelTransform(arWorld, false);
    if ((UInt16)BSShaderManager::usRenderMode == 5)
    {
        ShadowSceneLight* pFirst = BSShaderManager::pCurrentRenderPass->ppSceneLights[0];
        float fRadius = ((NiLight*)pFirst->GetLight())->GetSpecularColor().r; // radius in the specular slot
        if (!apSkin)
            fRadius /= arWorld.m_fScale;
        Lighting30Shader::pPSConstant[9].a = fRadius;
        return 0;
    }
    ShadowSceneLight** ppLights = BSShaderManager::pCurrentRenderPass->ppSceneLights;
    Lighting30ShaderProperty* pSetup = (Lighting30ShaderProperty*)pLighting;
    D3DXMATRIX kInverse;
    if (!pSetup->bLightsTransformed)
    {
        pSetup->bLightsTransformed = true;
        D3DXMatrixIdentity(&kInverse);
        D3DXMATRIX kBones;
        D3DXMatrixIdentity(&kBones);
        if (bSkinned && apSkin)
        {
            const D3DXMATRIX& rSrc = *(const D3DXMATRIX*)apSkin->GetSkinToWorldWorldToSkinMatrix();
            kBones._11 = rSrc._11;
            kBones._12 = rSrc._12;
            kBones._13 = rSrc._13;
            kBones._21 = rSrc._21;
            kBones._22 = rSrc._22;
            kBones._23 = rSrc._23;
            kBones._31 = rSrc._31;
            kBones._32 = rSrc._32;
            kBones._33 = rSrc._33;
            kBones._41 = rSrc._41 + NiRenderer::PosAdjust[0];
            kBones._42 = rSrc._42 + NiRenderer::PosAdjust[1];
            kBones._43 = rSrc._43 + NiRenderer::PosAdjust[2];
            kBones._14 = rSrc._14;
            kBones._24 = rSrc._24;
            kBones._34 = rSrc._34;
            kBones._44 = rSrc._44;
            D3DXMatrixInverse(&kInverse, 0, &kBones);
        }
        else
        {
            NiTransform kInvert;
            arWorld.Invert(kInvert);
            float fScale = kInvert.m_fScale;
            kInverse._11 = kInvert.m_Rotate.GetEntry(0, 0) * fScale;
            kInverse._12 = kInvert.m_Rotate.GetEntry(1, 0) * fScale;
            kInverse._13 = kInvert.m_Rotate.GetEntry(2, 0) * fScale;
            kInverse._21 = kInvert.m_Rotate.GetEntry(0, 1) * fScale;
            kInverse._22 = kInvert.m_Rotate.GetEntry(1, 1) * fScale;
            kInverse._23 = kInvert.m_Rotate.GetEntry(2, 1) * fScale;
            kInverse._31 = kInvert.m_Rotate.GetEntry(0, 2) * fScale;
            kInverse._32 = kInvert.m_Rotate.GetEntry(1, 2) * fScale;
            kInverse._33 = kInvert.m_Rotate.GetEntry(2, 2) * fScale;
            kInverse._41 = kInvert.m_Translate.x;
            kInverse._42 = kInvert.m_Translate.y;
            kInverse._43 = kInvert.m_Translate.z;
            kInverse._44 = 1.0f;
        }
        if (Lighting30Shader::bVSConstantEnable[10])
        {
            if (ppLights && !(*ppLights)->bCubeShadowMap && !(iPassType >= BSSM_3XENVMAP && iPassType <= BSSM_3XENVMAP_EYE))
            {
                D3DXMATRIXA16 kModel(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                D3DXMATRIX kTransposed(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                if (apSkin)
                    kModel = *(const D3DXMATRIX*)apSkin->GetSkinToWorldWorldToSkinMatrix();
                else
                    NiD3DUtility::GetD3DFromNi(kModel, arWorld);
                kModel._41 += NiRenderer::PosAdjust[0];
                kModel._42 += NiRenderer::PosAdjust[1];
                kModel._43 += NiRenderer::PosAdjust[2];
                ShadowSceneLight** ppCurrent = BSShaderManager::pCurrentRenderPass->ppSceneLights;
                ShadowSceneLight* pLight = ((g_iShaderMode >= 0x14E && g_iShaderMode <= 0x151)) ? ppCurrent[0] : ppCurrent[1];
                D3DXMATRIXA16 kProduct;
                D3DXMatrixMultiply(&kProduct, &kModel, (const D3DXMATRIX*)pLight->kViewProjection);
                kTransposed = kProduct;
                D3DXMatrixTranspose(&kTransposed, &kTransposed);
                *(D3DXMATRIX*)&Lighting30Shader::pVSConstant[10] = kTransposed;
            }
            else
            {
                D3DXMATRIX kCamera = m_pkD3DRenderer->m_kD3DMat;
                D3DXMatrixTranspose(&kCamera, &kCamera);
                ((D3DXMATRIX*)&Lighting30Shader::pVSConstant[10])->_11 = kCamera._11;
                ((D3DXMATRIX*)&Lighting30Shader::pVSConstant[10])->_12 = kCamera._12;
                ((D3DXMATRIX*)&Lighting30Shader::pVSConstant[10])->_13 = kCamera._13;
                ((D3DXMATRIX*)&Lighting30Shader::pVSConstant[10])->_14 = kCamera._14;
                ((D3DXMATRIX*)&Lighting30Shader::pVSConstant[10])->_21 = kCamera._21;
                ((D3DXMATRIX*)&Lighting30Shader::pVSConstant[10])->_22 = kCamera._22;
                ((D3DXMATRIX*)&Lighting30Shader::pVSConstant[10])->_23 = kCamera._23;
                ((D3DXMATRIX*)&Lighting30Shader::pVSConstant[10])->_24 = kCamera._24;
                ((D3DXMATRIX*)&Lighting30Shader::pVSConstant[10])->_31 = kCamera._31;
                ((D3DXMATRIX*)&Lighting30Shader::pVSConstant[10])->_32 = kCamera._32;
                ((D3DXMATRIX*)&Lighting30Shader::pVSConstant[10])->_33 = kCamera._33;
                ((D3DXMATRIX*)&Lighting30Shader::pVSConstant[10])->_34 = kCamera._34;
                ((D3DXMATRIX*)&Lighting30Shader::pVSConstant[10])->_41 = kCamera._41;
                ((D3DXMATRIX*)&Lighting30Shader::pVSConstant[10])->_42 = kCamera._42;
                ((D3DXMATRIX*)&Lighting30Shader::pVSConstant[10])->_43 = kCamera._43;
                ((D3DXMATRIX*)&Lighting30Shader::pVSConstant[10])->_44 = kCamera._44;
            }
        }
        if (!(iPassType >= BSSM_3XDECAL && iPassType <= BSSM_3XDECAL_A))
        {
            SInt32 iDirectional = (SInt32)Lighting30Shader::pPSConstant[6].r;
            SInt32 iPoints = (SInt32)Lighting30Shader::pPSConstant[6].g;
            SInt32 i = 0;
            if (!(iPassType >= BSSM_3XLIGHTING_SIMPLESHADOW && iPassType <= BSSM_3XLIGHTING_SIMPLESHADOW_VcS))
            {
                for (; i < iDirectional; ++i)
                {
                    float* pLight = &Lighting30Shader::pPSConstant[10 + i * 2].r;
                    NiPoint3 kNeg = -*(NiPoint3*)pLight;
                    D3DXVECTOR3 kIn(kNeg.x, kNeg.y, kNeg.z);
                    D3DXVECTOR3 kOut;
                    D3DXVec3TransformNormal(&kOut, &kIn, &kInverse);
                    D3DXVec3Normalize(&kIn, &kOut);
                    NiPoint3 kDirection;
                    kDirection = NiPoint3(kIn.x, kIn.y, kIn.z);
                    kDirection.Unitize();
                    NiColorA kLight;
                    kLight = NiColorA(kDirection.x, kDirection.y, kDirection.z, 0.0f);
                    *(NiColorA*)pLight = kLight;
                }
            }
            for (SInt32 j = 0; j < iPoints; ++j)
            {
                float* pLight = &Lighting30Shader::pPSConstant[10 + (i + j) * 2].r;
                D3DXVECTOR3 kIn(pLight[0], pLight[1], pLight[2]);
                float fRadius = pLight[3];
                D3DXVECTOR3 kOut;
                D3DXVec3TransformCoord(&kOut, &kIn, &kInverse);
                NiPoint3 kPos(kOut.x, kOut.y, kOut.z);
                if (!apSkin)
                {
                    if (iPassType == BSSM_3XLIGHTING_SIMPLESHADOW || iPassType == BSSM_3XLIGHTING_SIMPLESHADOW_Vc)
                    {
                        float fScale = arWorld.m_fScale;
                        kPos.x *= fScale;
                        kPos.y *= fScale;
                        kPos.z *= fScale;
                    }
                    else
                        fRadius /= arWorld.m_fScale;
                }
                *(NiColorA*)pLight = NiColorA(kPos.x, kPos.y, kPos.z, fRadius);
            }
        }
        NiColorA kSource = BSShaderLightingProperty::pShaderLightConstants[28];
        if (iPassType >= BSSM_3XENVMAP && iPassType <= BSSM_3XENVMAP_EYE)
        {
            D3DXVECTOR3 kLocal(kSource.r - NiRenderer::PosAdjust[0], kSource.g - NiRenderer::PosAdjust[1], kSource.b - NiRenderer::PosAdjust[2]);
            Lighting30Shader::pVSConstant[14] = NiColorA(kLocal.x, kLocal.y, kLocal.z, 1.0f);
            Lighting30Shader::pPSConstant[1] = NiColorA(kLocal.x, kLocal.y, kLocal.z, 1.0f);
        }
        else
        {
            D3DXVECTOR3 kIn(kSource.r, kSource.g, kSource.b);
            D3DXVECTOR3 kOut;
            D3DXVec3TransformCoord(&kOut, &kIn, &kInverse);
            Lighting30Shader::pVSConstant[14] = NiColorA(kOut.x, kOut.y, kOut.z, 1.0f);
            Lighting30Shader::pPSConstant[1] = NiColorA(kOut.x, kOut.y, kOut.z, 1.0f);
        }
    }
    if (Lighting30Shader::bVSConstantEnable[21])
    {
        D3DXMATRIX kWorld;
        if (bSkinned && apSkin)
        {
            NiPoint3 kOrigin(NiRenderer::PosAdjust[0], NiRenderer::PosAdjust[1], NiRenderer::PosAdjust[2]);
            kWorld = D3DXMATRIX(1.0f, 0.0f, 0.0f, kOrigin.x, 0.0f, 1.0f, 0.0f, kOrigin.y, 0.0f, 0.0f, 1.0f, kOrigin.z, 0.0f, 0.0f, 0.0f, 1.0f);
        }
        else
        {
            const float* pWorld = (const float*)&arWorld;
            kWorld = D3DXMATRIX(pWorld[0], pWorld[1], pWorld[2], pWorld[9], pWorld[3], pWorld[4], pWorld[5], pWorld[10], pWorld[6], pWorld[7], pWorld[8], pWorld[11], 0.0f, 0.0f, 0.0f, pWorld[12]);
        }
        D3DXMATRIX kConstants = kWorld;
        Lighting30Shader::pVSConstant[21] = NiColorA(kConstants._11, kConstants._12, kConstants._13, kConstants._14);
        Lighting30Shader::pVSConstant[22] = NiColorA(kConstants._21, kConstants._22, kConstants._23, kConstants._24);
        Lighting30Shader::pVSConstant[23] = NiColorA(kConstants._31, kConstants._32, kConstants._33, kConstants._34);
        Lighting30Shader::pVSConstant[24] = NiColorA(kConstants._41, kConstants._42, kConstants._43, kConstants._44);
        for (UInt32 i = 0; i < 8; ++i)
            (&Lighting30Shader::pVSConstant[25].r)[i] = ShadowLightShader::ShadowProjData[i];
    }
    if (Lighting30Shader::bVSConstantEnable[27] && apSkin)
    {
        D3DXMATRIX kProjection = *(const D3DXMATRIX*)apSkin->GetSkinToWorldWorldToSkinMatrix();
        D3DXMatrixTranspose(&kProjection, &kProjection);
        *(D3DXMATRIX*)&Lighting30Shader::pVSConstant[27] = kProjection;
    }
    rhi::Device* pDevice = ((NiD3DRenderer*)BSShaderManager::pRenderer)->m_pkD3DDevice9;
    if (iPassType < BSSM_3XLIGHTING_SIMPLESHADOW || iPassType > BSSM_3XLIGHTING_SIMPLESHADOW_VcS)
        return 0;
    ShadowSceneLight* pFrustum = *ppLights;
    if (!pFrustum->bClipSpacePlanesReady)
    {
        D3DXMATRIX kView = m_pkD3DRenderer->m_kD3DView;
        const float fOriginY = NiRenderer::PosAdjust[1];
        const float fOriginX = NiRenderer::PosAdjust[0];
        const float fOriginZ = NiRenderer::PosAdjust[2];
        kView._41 = -((fOriginY * kView._21 + fOriginX * kView._11) + fOriginZ * kView._31);
        kView._42 = -((fOriginX * kView._12 + fOriginY * kView._22) + fOriginZ * kView._32);
        kView._43 = -((fOriginY * kView._23 + fOriginX * kView._13) + fOriginZ * kView._33);
        D3DXMATRIX kProj = m_pkD3DRenderer->m_kD3DProj;
        D3DXMATRIX kProduct;
        D3DXMatrixMultiply(&kProduct, &kView, &kProj);
        D3DXMATRIX kInverseProduct;
        D3DXMatrixInverse(&kInverseProduct, 0, &kProduct);
        D3DXMATRIX kInv;
        D3DXMatrixTranspose(&kInv, &kInverseProduct);
        float afPlanes[6][4];
        for (UInt32 i = 0; i < 6; ++i)
        {
            D3DXPLANE kPlane(pFrustum->kShadowCameraPlanes[i].m_kNormal.x, pFrustum->kShadowCameraPlanes[i].m_kNormal.y, pFrustum->kShadowCameraPlanes[i].m_kNormal.z, -pFrustum->kShadowCameraPlanes[i].m_fConstant);
            D3DXPlaneNormalize(&kPlane, &kPlane);
            D3DXPlaneTransform(&kPlane, &kPlane, &kInv);
            afPlanes[i][0] = kPlane.a;
            afPlanes[i][1] = kPlane.b;
            afPlanes[i][2] = kPlane.c;
            afPlanes[i][3] = kPlane.d;
            pDevice->SetClipPlane(i, afPlanes[i]);
        }
        pFrustum->bClipSpacePlanesReady = 1;
        memcpy(pFrustum->pfClipSpacePlanes, afPlanes, sizeof(afPlanes));
        return 0;
    }
    for (UInt32 i = 0; i < 6; ++i)
        pDevice->SetClipPlane(i, pFrustum->pfClipSpacePlanes[i]);
    return 0;
}
//// VARIANT e

// Picks the lighting pass for the pass type and fills the emissive, light and fog constants.
// Shadow parameters of the first scene light (pixel constant).
// World bound centre of the geometry relative to the origin.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007FF4A0 XB1.2.1 0x8271BC80 PC1.2 0x0080E720 PC1.1 0x0089FA80 PC1.0 0x0089EF00 XB1.0 ?.
UInt32 Lighting30Shader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    BSShaderProperty* pProperty = (BSShaderProperty*)apState->GetShade();
    int iLighting = !pProperty ? 0 : (pProperty->GetShaderPropertyType() == 10);
    SInt32 iPassType = g_iShaderMode;
    BSShaderLightingProperty* pLighting = iLighting ? (BSShaderLightingProperty*)pProperty : 0;
    if ((UInt16)BSShaderManager::usRenderMode == 5)
        return UpdateDepthMap((BSShaderPPLightingProperty*)pLighting, iPassType, apState);
    NiMaterialProperty* pMaterial = (NiMaterialProperty*)apState->GetMaterial();
    NiColor kEmit = pMaterial->GetEmittance();
    UpdateSkyConstants((BSShaderPPLightingProperty*)pLighting, pMaterial, iPassType);
    if (kEmit != NiColor::BLACK)
    {
        if (BSShaderManager::bHDR)
        {
            float fScale = GetHDREmissiveMult();
            kEmit.r = fScale * kEmit.r;
            kEmit.g = fScale * kEmit.g;
            kEmit.b = fScale * kEmit.b;
        }
        if (!((BSShaderPPLightingProperty*)pLighting)->GetGlowTexture(0))
        {
            NiColorA kAmbient = *Lighting30Shader::pPSConstant;
            kAmbient.r = kEmit.r + kAmbient.r;
            kAmbient.g = kEmit.g + kAmbient.g;
            kAmbient.b = kEmit.b + kAmbient.b;
            if (!BSShaderManager::bHDR)
            {
                if (!(kAmbient.r < 1.0f))
                    kAmbient.r = 1.0f;
                if (!(kAmbient.g < 1.0f))
                    kAmbient.g = 1.0f;
                if (!(kAmbient.b < 1.0f))
                    kAmbient.b = 1.0f;
            }
            *Lighting30Shader::pPSConstant = kAmbient;
        }
        else
        {
            if (!BSShaderManager::bHDR)
            {
                if (!(kEmit.r < 1.0f))
                    kEmit.r = 1.0f;
                if (!(kEmit.g < 1.0f))
                    kEmit.g = 1.0f;
                if (!(kEmit.b < 1.0f))
                    kEmit.b = 1.0f;
            }
            Lighting30Shader::pPSConstant[4] = NiColorA(kEmit.r, kEmit.g, kEmit.b, 0.0f);
        }
    }
    SInt32 uiFlags = BSShaderManager::iEnabledPasses;
    bool bSpecular = (uiFlags & 8) > 0 && (pLighting->ulFlags & 1) > 0;
    Lighting30Shader::pPSConstant[5].r = (uiFlags & 1) > 0 ? 1.0f : 0.0f;
    Lighting30Shader::pPSConstant[5].g = (uiFlags & 2) > 0 ? 1.0f : 0.0f;
    Lighting30Shader::pPSConstant[5].b = (uiFlags & 4) > 0 ? 1.0f : 0.0f;
    Lighting30Shader::pPSConstant[5].a = bSpecular ? 1.0f : 0.0f;
    // The simple-shadow passes always override the specular toggle.
    if (iPassType == BSSM_3XLIGHTING_SIMPLESHADOW || iPassType == BSSM_3XLIGHTING_SIMPLESHADOW_Vc)
        Lighting30Shader::pPSConstant[5].a = (pLighting->ulFlags & 0x800) > 0 ? 0.0f : 1.0f;
    Lighting30Shader::pVSConstant[18] = NiColorA::BLACK;
    if (iPassType < BSSM_3XENVMAP)
    {
        UInt8 ucLights = BSShaderManager::pCurrentRenderPass->ucMaxNumLights;
        UInt16 usPoints;
        if (ucLights > 0)
            usPoints = (UInt16)(((g_iLighting30Level < ucLights) ? g_iLighting30Level : ucLights) - 1);
        else
            usPoints = 0;
        Lighting30Shader::pPSConstant[6].r = 1.0f;
        Lighting30Shader::pPSConstant[6].g = (float)usPoints;
        Lighting30Shader::pPSConstant[6].b = pMaterial->GetShineness();
        pkConstantGroup->SetRegisterCount(usPoints * 2 + 0xB);
        bool bColors = apGeometry->GetModelData()->GetColors() != 0;
        Lighting30Shader::pPSConstant[6].a = bColors ? 1.0f : 0.0f;
        SInt32 i = 0;
        for (; i < usPoints + 1; ++i)
        {
            Lighting30Shader::bPSConstantEnable[10 + i * 2] = 1;
            Lighting30Shader::bPSConstantEnable[9 + i * 2] = 1;
        }
        for (; i < g_iLighting30Level; ++i)
        {
            Lighting30Shader::bPSConstantEnable[10 + i * 2] = 0;
            Lighting30Shader::bPSConstantEnable[9 + i * 2] = 0;
        }
        Lighting30Shader::pVertexConstantMapEntry[32]->m_bActive = false;
        Lighting30Shader::pVertexConstantMapEntry[31]->m_bActive = false;
    }
    else if (iPassType >= BSSM_3XDECAL && iPassType <= BSSM_3XDECAL_A)
    {
        Lighting30Shader::pVertexConstantMapEntry[32]->m_bActive = true;
        Lighting30Shader::pVertexConstantMapEntry[31]->m_bActive = true;
        memset(&Lighting30Shader::bPSConstantEnable[9], 1, 8);
        pkConstantGroup->SetRegisterCount(0x11);
    }
    else if (iPassType == BSSM_3XENVMAP_EYE)
    {
        if (!pLighting->GetNumberofActiveLights() && BSShaderAccumulator::bInterface)
            Lighting30Shader::pPSConstant[9] = NiColorA(0.5f, 0.5f, 0.5f, 1.0f);
        else
            Lighting30Shader::pPSConstant[9] = *Lighting30Shader::pPSConstant;
        pkConstantGroup->SetRegisterCount(0xA);
        Lighting30Shader::bPSConstantEnable[9] = 1;
        Lighting30Shader::bPSConstantEnable[10] = 0;
        for (SInt32 i = 1; i < g_iLighting30Level; ++i)
        {
            Lighting30Shader::bPSConstantEnable[10 + i * 2] = 0;
            Lighting30Shader::bPSConstantEnable[9 + i * 2] = 0;
        }
        Lighting30Shader::pVertexConstantMapEntry[32]->m_bActive = false;
    }
    else if (iPassType >= BSSM_3XLIGHTING_SIMPLESHADOW && iPassType <= BSSM_3XLIGHTING_SIMPLESHADOW_VcS)
    {
        pkConstantGroup->SetRegisterCount(0xB);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        // 1.2 change: no directional light count, one point light, and the vertex entry off.
        Lighting30Shader::pPSConstant[6].r = 0.0f;
        Lighting30Shader::pPSConstant[6].g = 1.0f;
        Lighting30Shader::pVertexConstantMapEntry[32]->m_bActive = false;
#else
        Lighting30Shader::pPSConstant[6].r = 1.0f;
#endif
    }
    else
    {
        pkConstantGroup->SetRegisterCount(9);
        memset(&Lighting30Shader::bPSConstantEnable[9], 0, g_iLighting30Level * 2);
        Lighting30Shader::pPSConstant[6].r = 0.0f;
        Lighting30Shader::pPSConstant[6].g = 0.0f;
        Lighting30Shader::pVertexConstantMapEntry[32]->m_bActive = false;
    }
    m_spVertexConstantMap->SortByEnabled();
    m_spPixelConstantMap->SortByEnabled();
    NiD3DPass* pPass = UpdatePass(iPassType, pLighting, bSpecular);
    if (!pPass)
        return 0;
    if (iPassType >= BSSM_3XTEXEFFECT && iPassType <= BSSM_3XTEXEFFECT_S)
        UpdateTexEffectConstants(apGeometry, pLighting, pPass);
    if ((pLighting->ulFlags & 2) > 0)
        m_spShaderDecl = (NiD3DShaderDeclaration*)(NiRefObject*)spSkinnedShaderDecl;
    else
        m_spShaderDecl = (NiD3DShaderDeclaration*)(NiRefObject*)spShaderDecl;
    if (Lighting30Shader::bVSConstantEnable[15])
    {
        BSFogProperty* pFog = (BSFogProperty*)apState->GetFog();
        if (pFog)
        {
            float fStart = pFog->Start;
            float fEnd = pFog->End;
            if (fEnd == 0.0f && fStart == 0.0f)
            {
                Lighting30Shader::pVSConstant[15] = NiColorA(g_fLighting30DepthDefault, 0.0f, 1.0f, 0.0f);
                Lighting30Shader::pVSConstant[16] = NiColorA::BLACK;
            }
            else
            {
                NiColor kColor = pFog->GetFogColor();
                float fRange = fEnd - fStart;
                Lighting30Shader::pVSConstant[15] = NiColorA(fEnd, fRange, 1.0f, 0.0f);
                Lighting30Shader::pVSConstant[16] = NiColorA(kColor.r, kColor.g, kColor.b, 1.0f);
            }
        }
        else
        {
            Lighting30Shader::pVSConstant[15] = NiColorA(g_fLighting30DepthDefault, 0.0f, 1.0f, 0.0f);
            Lighting30Shader::pVSConstant[16] = NiColorA::BLACK;
        }
    }
    Lighting30Shader::pPSConstant[3] = NiColorA::WHITE;
    if (!BSShaderAccumulator::bInterface && (iPassType >= BSSM_3XENVMAP && iPassType <= BSSM_3XENVMAP_EYE))
    {
        if (pMaterial->GetAlpha() < 1.0f)
            Lighting30Shader::pPSConstant[3].r = pMaterial->GetAlpha() * ((BSShaderPPLightingProperty*)pLighting)->fEnvMapLODFade;
        else
            Lighting30Shader::pPSConstant[3].r = ((BSShaderPPLightingProperty*)pLighting)->fEnvMapLODFade;
    }
    else if (pMaterial->GetAlpha() < 1.0f)
        Lighting30Shader::pPSConstant[3].r = pMaterial->GetAlpha();
    else
        Lighting30Shader::pPSConstant[3].r = 1.0f;
    if ((iPassType < BSSM_3XENVMAP || iPassType > BSSM_3XTEXEFFECT_S) || (iPassType >= BSSM_3XLIGHTING_SIMPLESHADOW && iPassType <= BSSM_3XLIGHTING_SIMPLESHADOW_VcS))
    {
        BSShaderPPLightingProperty* pPPLighting = (BSShaderPPLightingProperty*)pLighting;
        pPass->GetStage(0)->m_pkTexture = (NiTexture*)(pPPLighting->GetDiffuseTexture(0));
        NiD3DTextureStage* pStage1 = pPass->GetStage(1);
        pStage1->m_pkTexture = ((NiTexture*)(pPPLighting->GetNormalTexture(0)
            ? (NiTexture*)pPPLighting->GetNormalTexture(0)
            : (NiTexture*)(NiTexture*)g_spShaderFlatNormalTexture));
        Lighting30Shader::pPSConstant[7] = NiColorA::BLACK;
        if (pLighting->GetNumberofLights() > 0 && (g_iShaderMode >= 0x14E && g_iShaderMode <= 0x151))
        {
            ShadowSceneLight* pLight = BSShaderManager::pCurrentRenderPass->ppSceneLights[0];
            if (((pLight->bCastShadow && pLight->spDynamicShadowMap) || pLight->bShadowSpotlight) && BSShaderManager::pCurrentRenderPass->ucMaxNumLights > 0)
            {
                if (pLight->bCastShadow && BSShaderManager::GetShadows())
                {
                    Lighting30Shader::pPSConstant[7].g = 1.0f;
                    NiD3DTextureStage* pStage = (NiD3DTextureStage*)pPass->GetStage(2);
                    ((NiD3DTextureStage*)pStage)->SetTexture((NiTexture*)(pLight->spDynamicShadowMap->GetTexture()));
                    pStage->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
                    pStage->SetClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
                }
                float fFade = BSShaderManager::pCurrentRenderPass->ppSceneLights[0]->fSpotlightFalloff;
                Lighting30Shader::pPSConstant[7].a = pLight->bShadowSpotlight ? 0.0f : 1.0f;
                Lighting30Shader::pPSConstant[7].b = fFade;
            }
        }
    }
    if (iPassType == BSSM_3XENVMAP_EYE)
    {
#ifdef VIBLIVION
        NiPoint3 kCenter = SnapWorldBound(apGeometry).GetCenter() - NiRenderer::PosAdjust;
#else
        NiPoint3 kCenter = apGeometry->GetWorldBound().GetCenter() - NiRenderer::PosAdjust;
#endif
        Lighting30Shader::pVSConstant[20].r = kCenter.x;
        Lighting30Shader::pVSConstant[20].g = kCenter.y;
        Lighting30Shader::pVSConstant[20].b = kCenter.z;
    }
    // Slope-scaled depth bias (0xAF) and depth bias (0xC3): pulled forward for dynamic alpha, pushed back for the
    // 0x14E-0x151 passes.
    float fBias;
    if (pLighting->ulFlags & 0x80000)
    {
        fBias = 1.0f;
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, *(UInt32*)&fBias, false);
        fBias = 0.0005f;
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_DEPTHBIAS, *(UInt32*)&fBias, false);
    }
    // Vanilla 1.0/1.1 (levels 4/6) and 1.2 applied D3DRS_DEPTHBIAS = -0.0001f (~1,678 24-bit ULPs) to
    // BSSM_3XLIGHTING_SIMPLESHADOW.._VcS, pulling occluded actor geometry through front surfaces (#31).
    // Using -2 ULPs constant (-2.0f / 16777215.0f) plus -1.0f slope-scaled bias prevents clip-plane
    // re-triangulation Z-fighting (D3DRS_CLIPPLANEENABLE = 63) including close-up grazing walls and D32F
    // without reintroducing self-shadow pull-through; bSave = true restores 0.0f on pass exit.
    else if (iPassType >= BSSM_3XLIGHTING_SIMPLESHADOW && iPassType <= BSSM_3XLIGHTING_SIMPLESHADOW_VcS)
    {
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        fBias = -1.0f;
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, *(UInt32*)&fBias, true);
        fBias = -2.0f / 16777215.0f;
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_DEPTHBIAS, *(UInt32*)&fBias, true);
    }
    else
    {
        fBias = 0.0f;
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, *(UInt32*)&fBias, false);
        fBias = 0.0f;
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_DEPTHBIAS, *(UInt32*)&fBias, false);
    }
    m_kPasses.SetAt(m_uiPassCount, pPass);
    ++m_uiPassCount;
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007FC7D0 XB1.2.1 0x8271A1F0 PC1.2 0x0080BA50 PC1.1 0x0089CB60 PC1.0 0x0089BFE0 XB1.0 ?.
BSShaderManager::SDInfo* Lighting30Shader::CreateShader()
{
    Lighting30Shader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 6, 1);
    NiDX9ShaderDeclaration* pB = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 8, 1);
    NiDX9ShaderDeclaration* pC = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 4, 1);
    NiDX9ShaderDeclaration* pD = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 8, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 3, 3, 2, 0);
    pPair->spShaderDecl->SetEntry(2, 5, 4, 3, 0);
    pPair->spShaderDecl->SetEntry(3, 7, 5, 1, 0);
    pPair->spShaderDecl->SetEntry(0, 4, 0xe, 0x80000000, 2, 6, 0, 0);
    pPair->spShaderDecl->SetEntry(0, 5, 0xf, 0x80000001, 2, 7, 0, 0);
    pB->SetEntry(0, 0, 0, 2, 0);
    pB->SetEntry(1, 1, 1, 3, 0);
    pB->SetEntry(2, 2, 2, 4, 0);
    pB->SetEntry(3, 3, 3, 2, 0);
    pB->SetEntry(4, 5, 4, 3, 0);
    pB->SetEntry(5, 7, 5, 1, 0);
    pB->SetEntry(0, 6, 0xe, 0x80000000, 2, 6, 0, 0);
    pB->SetEntry(0, 7, 0xf, 0x80000001, 2, 7, 0, 0);
    pC->SetEntry(0, 0, 0, 2, 0);
    pC->SetEntry(1, 3, 3, 2, 0);
    pC->SetEntry(2, 5, 4, 3, 0);
    pC->SetEntry(3, 7, 5, 1, 0);
    pD->SetEntry(0, 0, 0, 2, 0);
    pD->SetEntry(1, 3, 3, 2, 0);
    pD->SetEntry(2, 5, 4, 3, 0);
    pD->SetEntry(3, 7, 5, 1, 0);
    pD->SetEntry(0, 4, 0xe, 0x80000000, 2, 6, 0, 0);
    pD->SetEntry(0, 5, 0xf, 0x80000001, 2, 7, 0, 0);
    pD->SetEntry(0, 6, 8, 0x80000002, 3, 5, 1, 0);
    pD->SetEntry(0, 7, 9, 0x80000003, 3, 5, 2, 0);
    NiObject* pRaw = (NiObject*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    NiObject* pDecl;
    pDecl = pRaw;
    if (!pRaw)
    {
        pDecl = pRaw;
    }
    else
    {
        bool bKind = pRaw->IsKindOf(&NiObject::ms_RTTI);
        pDecl = bKind ? pRaw : 0;
    }
    bool bKindB = ((NiObject*)pB)->IsKindOf(&NiObject::ms_RTTI);
    NiObject* pDeclB = bKindB ? (NiObject*)pB : 0;
    bool bKindC = ((NiObject*)pC)->IsKindOf(&NiObject::ms_RTTI);
    NiObject* pDeclC = bKindC ? (NiObject*)pC : 0;
    bool bKindD = ((NiObject*)pD)->IsKindOf(&NiObject::ms_RTTI);
    NiObject* pDeclD = bKindD ? (NiObject*)pD : 0;
    pshader = new Lighting30Shader((NiRefObject*)pDecl, (NiRefObject*)pDeclB, (NiRefObject*)pDeclC, (NiRefObject*)pDeclD);
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pshader->CreateConstantMaps();
    pPair->spShader = pshader;
    ((Lighting30Shader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// GLOBAL PC1.2.1 0x00B2DD00 XB1.2.1 ? PC1.2 0x00B28BB0 PC1.1 0x00AE7BC0 PC1.0 0x00AD25B0 XB1.0 ?. Name src: inferred
SInt32 g_iShaderQualityLimit = 4;

// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00862600 XB1.2.1 0x8276B838 PC1.2 0x00871A30 PC1.1 0x00909D70 PC1.0 0x00909850 XB1.0 ?.
void Lighting30Shader::ClearUnusedStages(NiD3DPass* apPass, UInt32 auiFirstUnusedStage)
{
    for (UInt32 i = auiFirstUnusedStage; i < apPass->m_uiStageCount; ++i)
    {
        NiD3DTextureStage* pstage = apPass->m_kStages.m_pBase[i];
        if (pstage && pstage->m_pkTexture.m_pObject)
        {
            pstage->m_pkTexture->DecRefCount();
            pstage->m_pkTexture.m_pObject = 0;
        }
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00862AD0 XB1.2.1 ? PC1.2 0x00871F00 PC1.1 0x0090A230 PC1.0 0x00909D10 XB1.0 ?.
void Lighting30Shader::SetPixelShader(NiD3DPass* apOwner, SInt32 aiLevel, UInt32 auiIndex)
{
    if (aiLevel < 0x147)
    {
        if ((SInt32)(Lighting30Shader::pPSConstant[6].r + Lighting30Shader::pPSConstant[6].g) <= g_iShaderQualityLimit)
        {
            apOwner->SetPixelShader(g_aspLighting30PixelShadersB[auiIndex]);
            return;
        }
        apOwner->SetPixelShader(g_aspLighting30PixelShadersA[auiIndex]);
        return;
    }
    apOwner->SetPixelShader(g_aspLighting30PixelShadersA[auiIndex]);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00862730 XB1.2.1 ? PC1.2 0x00871B60 PC1.1 0x00909EA0 PC1.0 0x00909980 XB1.0 ?.
void Lighting30Shader::SetNormalMap(NiD3DPass* apPass, BSShaderPPLightingProperty* apL30Prop, UInt32 auiStageNum)
{
    NiD3DTextureStage* pstage = apPass->m_kStages.m_pBase[auiStageNum];
    NiTexture* pNormalMap;
    if (apL30Prop->GetNormalTexture(0))
        pNormalMap = apL30Prop->GetNormalTexture(0);
    else
        pNormalMap = (apL30Prop->ulFlags & 0x80) > 0 ? (NiTexture*)g_spShaderGreyTexture : (NiTexture*)g_spShaderFlatNormalTexture;
    *(NiPointer<NiRefObject>*)&pstage->m_pkTexture = (NiRefObject*)pNormalMap;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x008627C0 XB1.2.1 ? PC1.2 0x00871BF0 PC1.1 0x00909F30 PC1.0 0x00909A10 XB1.0 ?.
float Lighting30Shader::SetupDecalProjections(BSShaderLightingProperty* apOwner)
{
    SInt32 i = 0;
    DECAL_DATA* pDecal = apOwner->GetNextDecal();
    if (!pDecal)
        pDecal = apOwner->GetFirstDecal();
    while (pDecal && i < g_iDecalMax)
    {
        NiTransform kCopy = pDecal->pProjection;
        float* d = (float*)&kCopy;
        D3DXMATRIX kMatrix;
        float* afMatrix = (float*)&kMatrix;
        afMatrix[0] = d[0];
        afMatrix[1] = d[1];
        afMatrix[2] = d[2];
        afMatrix[3] = d[9];
        afMatrix[4] = d[3];
        afMatrix[5] = d[4];
        afMatrix[6] = d[5];
        afMatrix[7] = d[10];
        afMatrix[8] = d[6];
        afMatrix[9] = d[7];
        afMatrix[10] = d[8];
        afMatrix[11] = d[11];
        afMatrix[12] = 0.0f;
        afMatrix[13] = 0.0f;
        afMatrix[14] = 0.0f;
        afMatrix[15] = d[12];
        *(D3DXMATRIX*)&g_afDecalProjections[i * 16] = kMatrix;
        float fPower = pow(pDecal->fTimer, 5);
        g_akDecalFade[i].r = 1.0f - fPower;
        NiColorA* pOffset = &Lighting30Shader::pPSConstant[9 + i];
        switch (pDecal->cSubTexture)
        {
        case 1:
            *pOffset = NiColorA(0.0f, 0.0f, 0.5f, 0.0f);
            break;
        case 0:
            *pOffset = NiColorA(0.5f, 0.0f, 0.5f, 0.0f);
            break;
        case 2:
            *pOffset = NiColorA(0.5f, 0.0f, 0.0f, 0.0f);
            break;
        case 3:
            *pOffset = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
            break;
        default:
            if (g_pfnShaderLog)
                g_pfnShaderLog("Invalid sub texture in decal", 0);
            break;
        }
        ++i;
        if (i < g_iDecalMax)
            pDecal = apOwner->GetNextDecal();
    }
    return (float)i;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007FAB60 XB1.2.1 0x82718100 PC1.2 0x00809DE0 PC1.1 0x0089AE20 PC1.0 0x0089A2A0 XB1.0 ?.
void Lighting30Shader::UpdateSkyConstants(BSShaderPPLightingProperty* apLight, const NiMaterialProperty* apMaterial, UInt32 auiId)
{
    if (!apLight)
        return;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (auiId - 0x156 > 2)
        return;
#else
    // 1.2 change: the id range test was signed.
    if ((SInt32)auiId < 0x156 || (SInt32)auiId > 0x158)
        return;
#endif
    if (apLight->bRefractionOverride)
    {
        NiColor kEmit = apMaterial->GetEmittance();
        Lighting30Shader::pPSConstant[8].r = kEmit.r * 0.255f;
        if (auiId == 0x158)
            Lighting30Shader::pVSConstant[19].r = BSShaderManager::GetTimer(0, 1) / 3600.0f * 6.28318023681640625f * kEmit.g * 255.0f;
    }
    else
    {
        Lighting30Shader::pPSConstant[8].r = apLight->GetRefractionPower();
        if (auiId == 0x158)
        {
            SInt32 iPeriod = apLight->iRefractionFirePeriod;
            Lighting30Shader::pVSConstant[19].r = BSShaderManager::GetTimer(0, 1) / 3600.0f * 6.28318023681640625f * iPeriod;
        }
    }
}

// GLOBAL PC1.2.1 0x00B2DD00 XB1.2.1 ? PC1.2 0x00B28BB0 PC1.1 0x00AE7BC0 PC1.0 0x00AD25B0 XB1.0 ?. Name src: inferred
extern SInt32 g_iShaderQualityLimit;

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x007FAA90 XB1.2.1 ? PC1.2 F0x0081A6F0 PC1.1 F0x008A9080 PC1.0 F0x008927C0 XB1.0 ?.
void Lighting30Shader::LoadShaders()
{
    LoadVertexShaders();
    LoadPixelShaders();
}
