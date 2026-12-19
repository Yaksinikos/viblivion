// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/speedtreebranchshader.cpp).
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
#include "BSShader/ShadowLightShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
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
#include <new>
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include <windows.h>
#include "BSShader/GethitShader.h"
#include "BSShader/ParallaxShader.h"

// FUNCTION PC1.2.1 0x00810B70 XB1.2.1 0x8272C850 PC1.2 0x0081FFA0 PC1.1 0x008AF5F0 PC1.0 0x008AEA80 XB1.0 ?.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00810B90 XB1.2.1 0x8272C5E8 PC1.2 0x0081FFC0 PC1.1 0x008AF610 PC1.0 0x008AEAA0 XB1.0 ?.
BSShaderManager::SDInfo* SpeedTreeBranchShader::CreateShader()
{
    SpeedTreeBranchShader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 6, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 3, 3, 2, 0);
    pPair->spShaderDecl->SetEntry(2, 7, 5, 1, 0);
    pPair->spShaderDecl->SetEntry(0, 3, 8, 0x80000000, 2, 6, 0, 0);
    pPair->spShaderDecl->SetEntry(0, 4, 9, 0x80000001, 2, 7, 0, 0);
    pPair->spShaderDecl->SetEntry(0, 5, 0xa, 0x80000002, 3, 2, 0, 0);
    NiObject* pDecl = (NiObject*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
    {
        bool bKind = pDecl->IsKindOf(&NiObject::ms_RTTI);
        pDecl = bKind ? pDecl : 0;
    }
    pshader = new SpeedTreeBranchShader((NiD3DShaderDeclaration*)pDecl);
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pshader->PreparePasses();
    pshader->CreateConstantMaps();
    pPair->spShader = pshader;
    ((SpeedTreeBranchShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// INIT PC1.2.1 0x00A11ED0 XB1.2.1 ? PC1.2 0x00A054A0 PC1.1 0x009EEAD0 PC1.0 0x009DD480 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B47800 XB1.2.1 0x82A8BCE8 PC1.2 0x00BA3380 PC1.1 0x00B6D768 PC1.0 0x00B53AE0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(SpeedTreeBranchShader, ShadowLightShader);

// Values handed to the slot 25 setter.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00810AA0 XB1.2.1 0x8272B148 PC1.2 0x0081FED0 PC1.1 0x008AF530 PC1.0 0x008AE9C0 XB1.0 ?.
void SpeedTreeBranchShader::ClearPassStages()
{
    for (SInt32 i = 0; i < 28; i++)
        ClearPass(g_aspSpeedTreeBranchPasses[i]);
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0080F030 XB1.2.1 0x8272A6D0 PC1.2 0x0081E460 PC1.1 0x008ADA40 PC1.0 0x008ACED0 XB1.0 ?.
bool SpeedTreeBranchShader::SetupGeometry(NiGeometry* apGeometry)
{
    BSShaderProperty* pProperty = (BSShaderProperty*)apGeometry->GetProperty(NiProperty::SHADE);
    SInt32 uiMatch = (UInt32)(uintptr_t)pProperty;
    if (pProperty)
        uiMatch = pProperty->GetShaderPropertyType() == 7;
    BSShaderProperty* pShaderProperty = uiMatch ? pProperty : 0;
    pShaderProperty->SetupGeometry(apGeometry);
    return true;
}

// Shared passes released on reset.
// INIT PC1.2.1 0x00A11EF0 XB1.2.1 ? PC1.2 0x00A054C0 PC1.1 0x009EEAF0 PC1.0 0x009DD4A0 XB1.0 ?.
// DEST PC1.2.1 0x00A27A10 XB1.2.1 ? PC1.2 0x00A270B0 PC1.1 0x009FB4D0 PC1.0 0x009E9E60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B47790 XB1.2.1 0x82A8BCF0 PC1.2 0x00BA3310 PC1.1 0x00B6D6F8 PC1.0 0x00B53A70 XB1.0 ?. Name src: inferred
NiD3DPassPtr g_aspSpeedTreeBranchPasses[28];

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0080F1C0 XB1.2.1 0x8272B448 PC1.2 0x0081E5F0 PC1.1 0x008ADBC0 PC1.0 0x008AD050 XB1.0 ?.
bool SpeedTreeBranchShader::Initialize()
{
    BSShader::Initialize();
    NiPointer<NiD3DVertexShader>* ppVertexShader = (NiPointer<NiD3DVertexShader>*)apkVertexShaders;
    UInt32 uiCount = 0x1C;
    do
    {
        *ppVertexShader = 0;
        ++ppVertexShader;
    }
    while (--uiCount);
    NiPointer<NiD3DPixelShader>* ppPixelShader = (NiPointer<NiD3DPixelShader>*)apkPixelShaders;
    uiCount = 0xA;
    do
    {
        *ppPixelShader = 0;
        ++ppPixelShader;
    }
    while (--uiCount);
    for (int i = 0; i < 28; i++)
        g_aspSpeedTreeBranchPasses[i] = 0;
    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080EFF0 XB1.2.1 0x8272B0D8 PC1.2 0x0081E420 PC1.1 0x008ADA10 PC1.0 0x008ACEA0 XB1.0 ?.
void SpeedTreeBranchShader::ReloadShaders()
{
    LoadShaders();
    PresetPasses_1x();
    if (BSShaderManager::eShaderLevel >= 2)
        PresetPasses_2x();
}

// GLOBAL PC1.2.1 0x00B467A0 XB1.2.1 ? PC1.2 0x00BA2320 PC1.1 0x00B6C770 PC1.0 0x00B52AE8 XB1.0 ?. Name src: inferred
float g_afSpeedTreeTreeData[4];
// GLOBAL PC1.2.1 0x00B467B8 XB1.2.1 0x82A8AED0 PC1.2 0x00BA2338 PC1.1 0x00B6C780 PC1.0 0x00B52AF8 XB1.0 ?. Name src: inferred
D3DXMATRIX g_akShaderSlotMatrices[4];
#ifdef VIBLIVION
// Wind matrices main sets for the next frame: every pass of a tree must see the same ones (blue-white trunks).
static D3DXMATRIX s_akShaderSlotMatricesNext[4];
static bool s_bWindMatricesPending;
#endif

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F16F0 XB1.2.1 0x8270A558 PC1.2 0x00800950 PC1.1 0x00895A60 PC1.0 0x008957C0 XB1.0 ?.
void SpeedTreeShader::SetShaderConstants(NiD3DShaderConstantMap* apMap, UInt32 auiRegister)
{
    apMap->AddEntry("TreeData", 0x10000007, 0, auiRegister, 1, "", 0x10, 4, g_afSpeedTreeTreeData, false);
    apMap->AddEntry("WindMatrices", 0x10000009, 0, auiRegister + 1, 0x10, "", 0x100, 4, ((float*)g_akShaderSlotMatrices), false);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00810950 XB1.2.1 0x8272C520 PC1.2 0x0081FD80 PC1.1 0x008AF390 PC1.0 0x008AE820 XB1.0 ?.
void SpeedTreeBranchShader::CreateConstantMaps()
{
    if (m_spVertexConstantMap == 0)
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
    if (m_spPixelConstantMap == 0)
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
    spDefaultPixelConstantMap = m_spPixelConstantMap;
    spDefaultVertexConstantMap = m_spVertexConstantMap;
    SpeedTreeShader::SetShaderConstants(m_spVertexConstantMap, 0x25);
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00810AD0 XB1.2.1 0x8272B198 PC1.2 0x0081FF00 PC1.1 0x008AF560 PC1.0 0x008AE9F0 XB1.0 ?.
SpeedTreeBranchShader::SpeedTreeBranchShader(NiD3DShaderDeclaration* apShaderDecl)
    : ShadowLightShader(apShaderDecl, 0, 0, 0)
{
}

// The original leaves eax untouched on return.
#pragma warning(disable: 4716)
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080FCE0 XB1.2.1 0x8272A760 PC1.2 0x0081F110 PC1.1 0x008AE720 PC1.0 0x008ADBB0 XB1.0 ?.
bool SpeedTreeBranchShader::LoadVertexShaders()
{
    BSShader::tshader akHigh[18];
    BSShader::tshader akLow[10];
    akLow[0].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akLow[0].pMacros[0].Name = "TREE";
    akLow[0].pMacros[0].Definition = "";
    akLow[0].pMacros[1].Name = 0;
    memset(&akLow[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akLow[1].pFilename = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    akLow[1].pMacros[0].Name = "TREE";
    akLow[1].pMacros[0].Definition = "";
    akLow[1].pMacros[1].Name = "VC";
    akLow[1].pMacros[1].Definition = "";
    akLow[1].pMacros[2].Name = 0;
    memset(&akLow[1].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akLow[2].pFilename = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    akLow[2].pMacros[0].Name = "TREE";
    akLow[2].pMacros[0].Definition = "";
    akLow[2].pMacros[1].Name = "VC";
    akLow[2].pMacros[1].Definition = "";
    akLow[2].pMacros[2].Name = 0;
    memset(&akLow[2].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akLow[3].pFilename = "lighting\\1x\\v\\ambDiffuseDirAndPt.v.hlsl";
    akLow[3].pMacros[0].Name = "TREE";
    akLow[3].pMacros[0].Definition = "";
    akLow[3].pMacros[1].Name = 0;
    memset(&akLow[3].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akLow[4].pFilename = "lighting\\1x\\v\\diffuseDir.v.hlsl";
    akLow[4].pMacros[0].Name = "TREE";
    akLow[4].pMacros[0].Definition = "";
    akLow[4].pMacros[1].Name = 0;
    memset(&akLow[4].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akLow[5].pFilename = "lighting\\1x\\v\\diffusePt.v.hlsl";
    akLow[5].pMacros[0].Name = "TREE";
    akLow[5].pMacros[0].Definition = "";
    akLow[5].pMacros[1].Name = 0;
    memset(&akLow[5].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akLow[6].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akLow[6].pMacros[0].Name = "TREE";
    akLow[6].pMacros[0].Definition = "";
    akLow[6].pMacros[1].Name = "VC";
    akLow[6].pMacros[1].Definition = "";
    akLow[6].pMacros[2].Name = 0;
    memset(&akLow[6].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akLow[7].pFilename = "lighting\\1x\\v\\specularDir.v.hlsl";
    akLow[7].pMacros[0].Name = "TREE";
    akLow[7].pMacros[0].Definition = "";
    akLow[7].pMacros[1].Name = 0;
    memset(&akLow[7].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akLow[8].pFilename = "lighting\\1x\\v\\specularPt.v.hlsl";
    akLow[8].pMacros[0].Name = "TREE";
    akLow[8].pMacros[0].Definition = "";
    akLow[8].pMacros[1].Name = 0;
    memset(&akLow[8].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akLow[9].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akLow[9].pMacros[0].Name = "TREE";
    akLow[9].pMacros[0].Definition = "";
    akLow[9].pMacros[1].Name = "FOG";
    akLow[9].pMacros[1].Definition = "";
    akLow[9].pMacros[2].Name = 0;
    memset(&akLow[9].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akHigh[0].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akHigh[0].pMacros[0].Name = "LIGHTS";
    akHigh[0].pMacros[0].Definition = "2";
    akHigh[0].pMacros[1].Name = "TREE";
    akHigh[0].pMacros[1].Definition = "";
    akHigh[0].pMacros[2].Name = 0;
    memset(&akHigh[0].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akHigh[1].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akHigh[1].pMacros[0].Name = "LIGHTS";
    akHigh[1].pMacros[0].Definition = "2";
    akHigh[1].pMacros[1].Name = "PROJ_SHADOW";
    akHigh[1].pMacros[1].Definition = "";
    akHigh[1].pMacros[2].Name = "TREE";
    akHigh[1].pMacros[2].Definition = "";
    akHigh[1].pMacros[3].Name = 0;
    memset(&akHigh[1].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akHigh[2].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akHigh[2].pMacros[0].Name = "LIGHTS";
    akHigh[2].pMacros[0].Definition = "3";
    akHigh[2].pMacros[1].Name = "TREE";
    akHigh[2].pMacros[1].Definition = "";
    akHigh[2].pMacros[2].Name = 0;
    memset(&akHigh[2].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akHigh[3].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akHigh[3].pMacros[0].Name = "LIGHTS";
    akHigh[3].pMacros[0].Definition = "3";
    akHigh[3].pMacros[1].Name = "PROJ_SHADOW";
    akHigh[3].pMacros[1].Definition = "";
    akHigh[3].pMacros[2].Name = "TREE";
    akHigh[3].pMacros[2].Definition = "";
    akHigh[3].pMacros[3].Name = 0;
    memset(&akHigh[3].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akHigh[4].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akHigh[4].pMacros[0].Name = "TREE";
    akHigh[4].pMacros[0].Definition = "";
    akHigh[4].pMacros[1].Name = 0;
    memset(&akHigh[4].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akHigh[5].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akHigh[5].pMacros[0].Name = "PROJ_SHADOW";
    akHigh[5].pMacros[0].Definition = "";
    akHigh[5].pMacros[1].Name = "TREE";
    akHigh[5].pMacros[1].Definition = "";
    akHigh[5].pMacros[2].Name = 0;
    memset(&akHigh[5].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akHigh[6].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akHigh[6].pMacros[0].Name = "LIGHTS";
    akHigh[6].pMacros[0].Definition = "2";
    akHigh[6].pMacros[1].Name = "TREE";
    akHigh[6].pMacros[1].Definition = "";
    akHigh[6].pMacros[2].Name = 0;
    memset(&akHigh[6].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akHigh[7].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akHigh[7].pMacros[0].Name = "LIGHTS";
    akHigh[7].pMacros[0].Definition = "2";
    akHigh[7].pMacros[1].Name = "PROJ_SHADOW";
    akHigh[7].pMacros[1].Definition = "";
    akHigh[7].pMacros[2].Name = "TREE";
    akHigh[7].pMacros[2].Definition = "";
    akHigh[7].pMacros[3].Name = 0;
    memset(&akHigh[7].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akHigh[8].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akHigh[8].pMacros[0].Name = "SPECULAR";
    akHigh[8].pMacros[0].Definition = "";
    akHigh[8].pMacros[1].Name = "TREE";
    akHigh[8].pMacros[1].Definition = "";
    akHigh[8].pMacros[2].Name = 0;
    memset(&akHigh[8].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akHigh[9].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akHigh[9].pMacros[0].Name = "SPECULAR";
    akHigh[9].pMacros[0].Definition = "";
    akHigh[9].pMacros[1].Name = "PROJ_SHADOW";
    akHigh[9].pMacros[1].Definition = "";
    akHigh[9].pMacros[2].Name = "TREE";
    akHigh[9].pMacros[2].Definition = "";
    akHigh[9].pMacros[3].Name = 0;
    memset(&akHigh[9].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akHigh[10].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akHigh[10].pMacros[0].Name = "SPECULAR";
    akHigh[10].pMacros[0].Definition = "";
    akHigh[10].pMacros[1].Name = "LIGHTS";
    akHigh[10].pMacros[1].Definition = "2";
    akHigh[10].pMacros[2].Name = "TREE";
    akHigh[10].pMacros[2].Definition = "";
    akHigh[10].pMacros[3].Name = 0;
    memset(&akHigh[10].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akHigh[11].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akHigh[11].pMacros[0].Name = "SPECULAR";
    akHigh[11].pMacros[0].Definition = "";
    akHigh[11].pMacros[1].Name = "LIGHTS";
    akHigh[11].pMacros[1].Definition = "2";
    akHigh[11].pMacros[2].Name = "PROJ_SHADOW";
    akHigh[11].pMacros[2].Definition = "";
    akHigh[11].pMacros[3].Name = "TREE";
    akHigh[11].pMacros[3].Definition = "";
    akHigh[11].pMacros[4].Name = 0;
    memset(&akHigh[11].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akHigh[12].pFilename = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    akHigh[12].pMacros[0].Name = "LIGHTS";
    akHigh[12].pMacros[0].Definition = "2";
    akHigh[12].pMacros[1].Name = "TREE";
    akHigh[12].pMacros[1].Definition = "";
    akHigh[12].pMacros[2].Name = 0;
    memset(&akHigh[12].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akHigh[13].pFilename = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    akHigh[13].pMacros[0].Name = "LIGHTS";
    akHigh[13].pMacros[0].Definition = "3";
    akHigh[13].pMacros[1].Name = "TREE";
    akHigh[13].pMacros[1].Definition = "";
    akHigh[13].pMacros[2].Name = 0;
    memset(&akHigh[13].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akHigh[14].pFilename = "lighting\\2x\\v\\Specular.v.hlsl";
    akHigh[14].pMacros[0].Name = "TREE";
    akHigh[14].pMacros[0].Definition = "";
    akHigh[14].pMacros[1].Name = 0;
    memset(&akHigh[14].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akHigh[15].pFilename = "lighting\\2x\\v\\Specular.v.hlsl";
    akHigh[15].pMacros[0].Name = "PROJ_SHADOW";
    akHigh[15].pMacros[0].Definition = "";
    akHigh[15].pMacros[1].Name = "TREE";
    akHigh[15].pMacros[1].Definition = "";
    akHigh[15].pMacros[2].Name = 0;
    memset(&akHigh[15].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akHigh[16].pFilename = "lighting\\2x\\v\\Specular.v.hlsl";
    akHigh[16].pMacros[0].Name = "POINT";
    akHigh[16].pMacros[0].Definition = "";
    akHigh[16].pMacros[1].Name = "TREE";
    akHigh[16].pMacros[1].Definition = "";
    akHigh[16].pMacros[2].Name = 0;
    memset(&akHigh[16].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akHigh[17].pFilename = "lighting\\2x\\v\\SimpleShadow.v.hlsl";
    akHigh[17].pMacros[0].Name = "SHADOWMAP";
    akHigh[17].pMacros[0].Definition = "";
    akHigh[17].pMacros[1].Name = "TREE";
    akHigh[17].pMacros[1].Definition = "";
    akHigh[17].pMacros[2].Name = 0;
    memset(&akHigh[17].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    char ptempFName[0x104];
    char pcacheFName
[0x104];
    SInt32 i;
    for (i = 0; i < 10; ++i)
    {
        if (akLow[i].pFilename)
        {
            BSShader::MakePath(akLow[i].pFilename, ptempFName);
            sprintf(pcacheFName
, "STB1%03i.vso", i);
            apkVertexShaders[i] = BSShader::CompileVertexShaderHLSL(ptempFName, akLow[i].pMacros, "vs_1_1", pcacheFName
, 0, 0);
        }
        else
            apkVertexShaders[i] = 0;
    }
    if (BSShaderManager::eShaderLevel >= 2)
    {
        for (i = 0; i < 18; ++i)
        {
            BSShader::MakePath(akHigh[i].pFilename, ptempFName);
            sprintf(pcacheFName
, "STB2%03i.vso", i);
            apkVertexShaders[10 + i] = BSShader::CompileVertexShaderHLSL(ptempFName, akHigh[i].pMacros, "vs_2_0", pcacheFName
, 0, 0);
        }
    }
#ifdef VIBLIVION
    return true;   // retail falls off the end; callers ignore the result
#endif
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00810630 XB1.2.1 0x8272AE50 PC1.2 0x0081FA60 PC1.1 0x008AF070 PC1.0 0x008AE500 XB1.0 ?.
void SpeedTreeBranchShader::LoadPixelShaders()
{
    char ptempFName[0x104];
    char pcacheFName
[0x104];
    SInt32 i;
    char szSpec[_CVTBUFSIZE];
    _gcvt(g_fSpeedTreeSpecMult, 12, szSpec);
    BSShader::tshader pps1Shader[10];
    pps1Shader[0].pFilename = "lighting\\1x\\p\\base.p.hlsl";
    pps1Shader[0].pMacros[0].Name = 0;
    memset(&pps1Shader[0].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    pps1Shader[1].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    pps1Shader[1].pMacros[0].Name = "VC";
    pps1Shader[1].pMacros[0].Definition = "";
    pps1Shader[1].pMacros[1].Name = 0;
    memset(&pps1Shader[1].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pps1Shader[2].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    pps1Shader[2].pMacros[0].Name = "VC";
    pps1Shader[2].pMacros[0].Definition = "";
    pps1Shader[2].pMacros[1].Name = 0;
    memset(&pps1Shader[2].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pps1Shader[3].pFilename = "lighting\\1x\\p\\ambDiffDirAndPt.p.hlsl";
    pps1Shader[3].pMacros[0].Name = 0;
    memset(&pps1Shader[3].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    pps1Shader[4].pFilename = "lighting\\1x\\p\\diffuseDir.p.hlsl";
    pps1Shader[4].pMacros[0].Name = 0;
    memset(&pps1Shader[4].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    pps1Shader[5].pFilename = "lighting\\1x\\p\\diffusePt.p.hlsl";
    pps1Shader[5].pMacros[0].Name = 0;
    memset(&pps1Shader[5].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    pps1Shader[6].pFilename = "lighting\\1x\\p\\base.p.hlsl";
    pps1Shader[6].pMacros[0].Name = "TEX";
    pps1Shader[6].pMacros[0].Definition = "";
    pps1Shader[6].pMacros[1].Name = "VC";
    pps1Shader[6].pMacros[1].Definition = "";
    pps1Shader[6].pMacros[2].Name = 0;
    memset(&pps1Shader[6].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pps1Shader[7].pFilename = "lighting\\1x\\p\\specularDir.p.hlsl";
    pps1Shader[7].pMacros[0].Name = "SPECMULT";
    pps1Shader[7].pMacros[0].Definition = szSpec;
    pps1Shader[7].pMacros[1].Name = 0;
    memset(&pps1Shader[7].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pps1Shader[8].pFilename = "lighting\\1x\\p\\specularPt.p.hlsl";
    pps1Shader[8].pMacros[0].Name = "SPECMULT";
    pps1Shader[8].pMacros[0].Definition = szSpec;
    pps1Shader[8].pMacros[1].Name = 0;
    memset(&pps1Shader[8].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pps1Shader[9].pFilename = "lighting\\1x\\p\\base.p.hlsl";
    pps1Shader[9].pMacros[0].Name = "FOG";
    pps1Shader[9].pMacros[0].Definition = "";
    pps1Shader[9].pMacros[1].Name = 0;
    memset(&pps1Shader[9].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    for (i = 0; i < 10; ++i)
    {
        if (pps1Shader[i].pFilename)
        {
            BSShader::MakePath(pps1Shader[i].pFilename, ptempFName);
            sprintf(pcacheFName
, "STB1%03i.pso", i);
            apkPixelShaders[i] = BSShader::CompilePixelShaderHLSL(ptempFName, pps1Shader[i].pMacros, "ps_1_3", pcacheFName
, 0, 0);
        }
        else
            apkPixelShaders[i] = 0;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0080FC20 XB1.2.1 0x8272C420 PC1.2 0x0081F050 PC1.1 0x008AE660 PC1.0 0x008ADAF0 XB1.0 ?.
UInt32 SpeedTreeBranchShader::SetupShaderPrograms(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiSkinPartition::Partition* apPartition, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ShadowLightShader** ppShared = (ShadowLightShader**)&BSShaderManager::GetSDInfo(1)->spShader;
    ShadowLightShader* pShared = *ppShared;
    pShared->m_spPixelConstantMap->SetShaderConstants(m_spCurrentPass->m_spPixelShader, apGeometry, apSkin, apPartition, (NiGeometryBufferData*)apRendererData, apState, apEffects, &arWorld, &arWorldBound, m_uiCurrentPass, true);
    pShared->m_spVertexConstantMap->SetShaderConstants(m_spCurrentPass->m_spVertexShader, apGeometry, apSkin, apPartition, (NiGeometryBufferData*)apRendererData, apState, apEffects, &arWorld, &arWorldBound, m_uiCurrentPass, true);
    return NiD3DShader::SetupShaderPrograms(apGeometry, apSkin, apPartition, apRendererData, apState, apEffects, arWorld, arWorldBound);
}

// GLOBAL PC1.2.1 0x00A37CC8 XB1.2.1 0x820BD940 PC1.2 0x00A37D50 PC1.1 0x00A06F1C PC1.0 0x009F61D4 XB1.0 ?. Name src: inferred
extern float g_fShaderSlotDefaultScale;

// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);
// GLOBAL PC1.2.1 0x00B2DE00 XB1.2.1 ? PC1.2 0x00B28CB0 PC1.1 0x00AE7CB0 PC1.0 0x00AD26A0 XB1.0 ?. Name src: inferred
NiColorA g_akBranchColorsA[17] = {
    NiColorA(0.0f, 1.0f, 0.0f, 1.0f),
    NiColorA(0.0f, 0.875f, 0.125f, 1.0f),
    NiColorA(0.0f, 0.75f, 0.25f, 1.0f),
    NiColorA(0.0f, 0.625f, 0.375f, 1.0f),
    NiColorA(0.0f, 0.5f, 0.5f, 1.0f),
    NiColorA(0.0f, 0.375f, 0.625f, 1.0f),
    NiColorA(0.0f, 0.25f, 0.75f, 1.0f),
    NiColorA(0.0f, 0.125f, 0.875f, 1.0f),
    NiColorA(0.0f, 0.0f, 1.0f, 1.0f),
    NiColorA(0.125f, 0.0f, 0.875f, 1.0f),
    NiColorA(0.25f, 0.0f, 0.75f, 1.0f),
    NiColorA(0.375f, 0.0f, 0.625f, 1.0f),
    NiColorA(0.5f, 0.0f, 0.5f, 1.0f),
    NiColorA(0.625f, 0.0f, 0.375f, 1.0f),
    NiColorA(0.75f, 0.0f, 0.25f, 1.0f),
    NiColorA(0.875f, 0.0f, 0.125f, 1.0f),
    NiColorA(1.0f, 0.0f, 0.0f, 1.0f),
};
// GLOBAL PC1.2.1 0x00B2DD50 XB1.2.1 ? PC1.2 0x00B28C00 PC1.1 0x00AE7C00 PC1.0 0x00AD25F0 XB1.0 ?. Name src: inferred
NiColorA g_akBranchColorsB[11] = {
    NiColorA(0.0f, 0.0f, 0.0f, 1.0f),
    NiColorA(0.0f, 0.11f, 0.0f, 1.0f),
    NiColorA(0.0f, 0.22f, 0.0f, 1.0f),
    NiColorA(0.0f, 0.33f, 0.0f, 1.0f),
    NiColorA(0.0f, 0.44f, 0.0f, 1.0f),
    NiColorA(0.0f, 0.55f, 0.0f, 1.0f),
    NiColorA(0.0f, 0.66f, 0.0f, 1.0f),
    NiColorA(0.0f, 0.77f, 0.0f, 1.0f),
    NiColorA(0.0f, 0.88f, 0.0f, 1.0f),
    NiColorA(0.0f, 1.0f, 0.0f, 1.0f),
    NiColorA(1.0f, 0.0f, 0.0f, 1.0f),
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0080F280 XB1.2.1 0x8272B588 PC1.2 0x0081E6B0 PC1.1 0x008ADC70 PC1.0 0x008AD100 XB1.0 ?.
UInt32 SpeedTreeBranchShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    SInt32 iPassType = g_iShaderMode;
    NiPointer<NiRefObject> spUnused;
    bool bColorSet = false;
    UInt32 uiIndex = 0;
    BSShaderProperty* pProperty = (BSShaderProperty*)apState->GetShade();
    int iLight = pProperty && (SInt32)pProperty->GetShaderPropertyType() >= 1
        && (SInt32)pProperty->GetShaderPropertyType() <= 10;
    BSShaderProperty* pLightProperty = iLight ? pProperty : 0;
    BSShaderProperty* pAlphaProperty = 0;
    if (pLightProperty)
    {
        int iAlpha = pProperty && (SInt32)pProperty->GetShaderPropertyType() >= 5
            && (SInt32)pProperty->GetShaderPropertyType() <= 10;
        pAlphaProperty = iAlpha ? pProperty : 0;
    }
    if (!pProperty)
    {
        if (g_pfnShaderLog)
            g_pfnShaderLog("Attempting to render geometry with a shader, but no shader property", 0);
        return 0;
    }
    bool bSkinned = (pProperty->ulFlags & 2) > 0;
    if (apState->GetAlpha() && ((NiAlphaProperty*)apState->GetAlpha())->GetAlphaBlending())
    {
        float fAlpha = pProperty->GetAlpha();
        NiColorA kColor = *(const NiColorA*)&BSShaderLightingProperty::pShaderLightConstants[0].r;
        BSShaderLightingProperty::pShaderLightConstants[0] = NiColorA(kColor.r, kColor.g, kColor.b, fAlpha);
        bColorSet = true;
    }
    else
        pProperty->SetAlpha(1.0f);
#ifndef XENON
    // Pass/light-count debug colouring is not in the Xbox build.
    if (pLightProperty)
    {
        switch ((UInt16)BSShaderManager::usRenderMode)
        {
        case 1:
        {
            UInt16 usCount = ((BSShaderLightingProperty*)pLightProperty)->GetNumberofActiveLights();
            if (usCount > 10)
                usCount = 10;
            SetLightColorSlot(0, g_akBranchColorsB[usCount]);
            SetLightColorSlot(0x19, NiColorA::BLACK);
            break;
        }
        case 2:
        {
            UInt16 usCount = pLightProperty->GetNumberofPasses(apGeometry);
            if (usCount > 0x10)
                usCount = 0x10;
            SetLightColorSlot(0, g_akBranchColorsA[usCount]);
            SetLightColorSlot(0x19, NiColorA::BLACK);
            break;
        }
        }
    }
#endif
    if (bSkinned)
        m_spShaderDecl = (NiD3DShaderDeclaration*)(NiRefObject*)spSkinnedShaderDecl;
    else
        m_spShaderDecl = (NiD3DShaderDeclaration*)m_spDecl7C;
    switch (iPassType)
    {
        case BSSM_AMBIENT_Sb: UpdatePipeline1x_AMBIENT(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0; break;
        case BSSM_AMBDIFFTEX_Sb: UpdatePipeline1x_AMBDIFFTEX(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 1; break;
        case BSSM_AMBDIFFTEX_SbF: UpdatePipeline1x_AMBDIFFTEX_F(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 2; break;
        case BSSM_AMBDIFFDIRANDPT_Sb: UpdatePipeline1x_AMBDIFFDIRANDPT(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 3; break;
        case BSSM_DIFFUSEDIR_Sb: UpdatePipeline1x_DIFFUSEDIR(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 4; break;
        case BSSM_DIFFUSEPT_Sb: UpdatePipeline1x_DIFFUSEPT(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 5; break;
        case BSSM_TEXTURE_Sb: UpdatePipeline1x_TEXTURE(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 6; break;
        case 0x113: UpdatePipeline2x_3XRENDERNORMALS_FIRE(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 7; break;
        case 0x114: UpdatePipeline2x_3XRENDERNORMALS_CLEAR(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 8; break;
        case BSSM_FOG_Sb: UpdatePipeline2x_TEXEFFECT(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 9; break;
        case BSSM_AD2_Sb: UpdatePipeline2x_AD2(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0xa; break;
        case BSSM_AD2_SbShp: UpdatePipeline2x_AD2_Shp(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0xb; break;
        case BSSM_AD3_Sb: UpdatePipeline2x_AD3(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0xc; break;
        case BSSM_AD3_SbShp: UpdatePipeline2x_AD3_Shp(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0xd; break;
        case BSSM_ADT_Sb: UpdatePipeline2x_ADT(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0xe; break;
        case BSSM_ADT_SbShp: UpdatePipeline2x_ADT_Shp(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0xf; break;
        case BSSM_ADT2_Sb: UpdatePipeline2x_ADT2(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0x10; break;
        case BSSM_ADT2_SbShp: UpdatePipeline2x_ADT2_Shp(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0x11; break;
        case BSSM_ADTS_Sb: UpdatePipeline2x_ADTS(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0x12; break;
        case BSSM_ADTS_SbShp: UpdatePipeline2x_ADTS_Shp(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0x13; break;
        case BSSM_ADTS2_Sb: UpdatePipeline2x_ADTS2(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0x14; break;
        case BSSM_ADTS2_SbShp: UpdatePipeline2x_ADTS2_Shp(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0x15; break;
        case BSSM_DIFFUSEPT2_Sb: UpdatePipeline2x_DIFFUSEPT2(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0x16; break;
        case BSSM_DIFFUSEPT3_Sb: UpdatePipeline2x_DIFFUSEPT3(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0x17; break;
        case BSSM_2x_SPECULARDIR_Sb: UpdatePipeline2x_SPECULARDIR(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0x18; break;
        case BSSM_2x_SPECULARDIR_SbShp: UpdatePipeline2x_SPECULARDIR_Shp(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0x19; break;
        case BSSM_2x_SPECULARPT_Sb: UpdatePipeline2x_SPECULARPT(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0x1A; break;
        case BSSM_2x_SIMPLESHADOW_Sb: UpdatePipeline2x_LAND2xSPEC_A(apGeometry, apSkin, apState, pAlphaProperty, 0); uiIndex = 0x1a; break;

    default:
        return ShadowLightShader::UpdatePipeline(apGeometry, apSkin, apRendererData, apState, apEffects, arWorld, arWorldBound);
    }
    if (iPassType >= 0 && iPassType < BSSM_SHADOWLIGHT_PASS_COUNT)
    {
#ifndef XENON
        g_aspSpeedTreeBranchPasses[(UInt16)uiIndex]->SetRenderState(D3DRS_FOGENABLE, 0, false);
        // No specular alpha-write or self-illum alpha-only colour masks on Xbox.
        if (iPassType >= BSSM_SPECULARDIR && iPassType <= BSSM_2x_SPECULARPT_Sb)
            g_aspSpeedTreeBranchPasses[(UInt16)uiIndex]->SetRenderState(D3DRS_COLORWRITEENABLE, 0xF, false);
        else if (iPassType == BSSM_SELFILLUMALPHA || iPassType == BSSM_SELFILLUMALPHA_S || iPassType == BSSM_SELFILLUMALPHABLOCK || iPassType == BSSM_SELFILLUMALPHABLOCK_S)
            g_aspSpeedTreeBranchPasses[(UInt16)uiIndex]->SetRenderState(D3DRS_COLORWRITEENABLE, 8, false);
        else
#endif
        if (iPassType == 0)
            g_aspSpeedTreeBranchPasses[16]->SetRenderState(D3DRS_COLORWRITEENABLE, iPassType, false);
        else if (iPassType == 1)
            g_aspSpeedTreeBranchPasses[18]->SetRenderState(D3DRS_COLORWRITEENABLE, 0, false);
        else
            g_aspSpeedTreeBranchPasses[(UInt16)uiIndex]->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
    }
    NiD3DPassPtr& pStatePass = g_aspSpeedTreeBranchPasses[(UInt16)uiIndex];
    if ((UInt16)BSShaderManager::usRenderMode == 4)
    {
        pStatePass->SetRenderState(D3DRS_STENCILENABLE, 1, false);
        pStatePass->SetRenderState(D3DRS_STENCILFUNC, D3DCMP_ALWAYS, false);
        pStatePass->SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_INCR, false);
        pStatePass->SetRenderState(D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP, false);
        pStatePass->SetRenderState(D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP, false);
    }
    else
        pStatePass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    if (iPassType >= BSSM_LIT_PASS_FIRST && iPassType <= BSSM_FOG_Sb)
    {
        bool bAccum = BSShaderManager::pCurrentRenderPass && BSShaderManager::pCurrentRenderPass->eAccumulationHint;
        if (bAccum)
        {
            if (!bColorSet) pStatePass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false); else pStatePass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
            pStatePass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
            pStatePass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
        }
        else
        {
            pStatePass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
            pStatePass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
            pStatePass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
        }
    }
    else if (iPassType <= BSSM_ADTS2_SGPxShp && iPassType > BSSM_ZONLY_At)
        if (bColorSet) pStatePass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false); else pStatePass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    if (BSShaderManager::pCurrentRenderPass && !BSShaderManager::pCurrentRenderPass->bFirstPass)
        BSShaderLightingProperty::pShaderLightConstants[31].g = 0.0f;
    return 0;
}

// Returns the shared pixel shader of a table index.

// Builds the remaining branch passes.

// Light position staging copy.

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0085C610 XB1.2.1 ? PC1.2 0x0086BA40 PC1.1 0x009317C0 PC1.0 0x009312C0 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_3XRENDERNORMALS_FIRE(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiD3DPass* spPass = g_aspSpeedTreeBranchPasses[7];
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, spPass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0085C6F0 XB1.2.1 0x82765810 PC1.2 0x0086BB20 PC1.1 0x009318A0 PC1.0 0x009313A0 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_3XRENDERNORMALS_CLEAR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiD3DPass* spPass = g_aspSpeedTreeBranchPasses[26];
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, spPass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0085E410 XB1.2.1 0x82766DA0 PC1.2 0x0086D840 PC1.1 0x009334A0 PC1.0 0x00932FA0 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_LAND2xSPEC_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    ShadowSceneLight* pLight = BSShaderManager::pCurrentRenderPass->ppSceneLights[0];
    NiD3DPass* spPass = g_aspSpeedTreeBranchPasses[27];
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pStage, apProperty);
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = pLight->spDynamicShadowMap->GetTexture();
    pStage->SetClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, spPass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085C7D0 XB1.2.1 0x827658B8 PC1.2 0x0086BC00 PC1.1 0x00931980 PC1.0 0x00931480 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_TEXEFFECT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspSpeedTreeBranchPasses[9];
    SetFogParameters((BSFogProperty*)pFog);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, spPass);
        ++m_uiPassCount;
    }
}

// FUNCTION PC1.2.1 0x0080F070 XB1.2.1 0x8272B228 PC1.2 0x0081E4A0 PC1.1 0x008ADA80 PC1.0 0x008ACF10 XB1.0 ?.
SpeedTreeBranchShader::~SpeedTreeBranchShader()
{
    for (UInt32 i = 0; i < 28; ++i)
        apkVertexShaders[i] = 0;
    for (UInt32 i = 0; i < 10; ++i)
        apkPixelShaders[i] = 0;
    for (int i = 0; i < 28; i++)
        g_aspSpeedTreeBranchPasses[i] = 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1760 XB1.2.1 0x8270A618 PC1.2 0x008009C0 PC1.1 0x00895AC0 PC1.0 0x00895820 XB1.0 ?.
bool SpeedTreeShader::SetMatrixRotation(UInt32 aiIndex, float afXRot, float afYRot)
{
    if (aiIndex >= 4)
        return false;
    D3DXMATRIX kMatrix;
    D3DXMatrixIdentity(&kMatrix);
    D3DXMatrixRotationYawPitchRoll(&kMatrix, afXRot, afYRot, 0.0f);
    D3DXMatrixTranspose(&kMatrix, &kMatrix);
#ifdef VIBLIVION
    s_akShaderSlotMatricesNext[aiIndex] = kMatrix;
    s_bWindMatricesPending = true;
#else
    g_akShaderSlotMatrices[aiIndex] = kMatrix;
#endif
    return true;
}

#ifdef VIBLIVION
void SpeedTreeShader::PublishWindMatrices()
{
    if (!s_bWindMatricesPending)
        return;
    s_bWindMatricesPending = false;
    for (int i = 0; i < 4; i++)
        g_akShaderSlotMatrices[i] = s_akShaderSlotMatricesNext[i];
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00924E30 XB1.2.1 ? PC1.2 F0x006C07F0 PC1.1 F0x00686C40 PC1.0 F0x007A3C10 XB1.0 ?.
SInt32 SpeedTreeBranchShader::GetShaderType()
{
    return 5;
}
