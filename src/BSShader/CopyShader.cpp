// File src: inferred.
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/CopyShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElementsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
extern NiColorA g_akCopyBlurData[];
#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX92DBufferData.h"
#include "TESShared/Settings/XINISetting.h"
#include "RHI/RHI.h"

#ifdef __SWITCH__
// FSR upscale of the scene; iFSRQuality 0: RCAS over bilinear, 1: EASU + RCAS.
SettingT<INISettingCollection> bFSR("bFSR:Display", false);
SettingT<INISettingCollection> iFSRQuality("iFSRQuality:Display", 0);
SettingT<INISettingCollection> fFSRSharpness("fFSRSharpness:Display", 0.2f);   // stops: 0 sharpest
#endif
#endif

// FUNCTION PC1.2.1 0x008048C0 XB1.2.1 0x826F1B58 PC1.2 0x00813E30 PC1.1 0x008A1450 PC1.0 0x008A08D0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00804790 XB1.2.1 0x826F1A28 PC1.2 0x00813D00 PC1.1 0x008A1340 PC1.0 0x008A07C0 XB1.0 ?.
CopyShader::CopyShader()
{
    m_bUsesNiRenderState = 1;
    for (SInt32 i = 0; i < 2; ++i)
        apkVertexShaders[i] = 0;
    for (SInt32 i = 0; i < 3; ++i)
        apkPixelShaders[i] = 0;
    uiMode = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x008046C0 XB1.2.1 0x826F2490 PC1.2 0x00813C30 PC1.1 0x008A1270 PC1.0 0x008A06F0 XB1.0 ?.
void CopyShader::SetPassShaders()
{
    switch (uiMode)
    {
    case 0:
        spPass[0]->SetVertexShader(apkVertexShaders[0]);
        spPass[0]->SetPixelShader(apkPixelShaders[0]);
        return;
    case 1:
        spPass[0]->SetVertexShader(apkVertexShaders[0]);
        spPass[0]->SetPixelShader(apkPixelShaders[0]);
        return;
    case 2:
        spPass[0]->SetVertexShader(apkVertexShaders[1]);
        spPass[0]->SetPixelShader(apkPixelShaders[1]);
        return;
    case 3:
        spPass[0]->SetVertexShader(apkVertexShaders[0]);
        spPass[0]->SetPixelShader(apkPixelShaders[2]);
        return;
    case 4:
        spPass[0]->SetVertexShader(apkVertexShaders[0]);
        spPass[0]->SetPixelShader(apkPixelShaders[2]);
        return;
    }
}

// Textures used by the first two copy modes.
// Blur level of the copy (1 based).
// GLOBAL PC1.2.1 0x00B474C8 XB1.2.1 0x82A8A454 PC1.2 0x00BA3048 PC1.1 0x00B6D454 PC1.0 0x00B537CC XB1.0 ?. Name src: inferred
UInt16 g_usCopyBlurLevel;
#ifdef XENON
// Number of separable blur passes the next copy runs instead of copying (shader model 2 and up).
// GLOBAL PC1.2.1 - XB1.2.1 0x82A8A450 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
UInt16 g_usCopyBlurPasses;
#endif
// Constant sets for the seven blur levels, 0xF0 bytes each.
// GLOBAL PC1.2.1 0x00A93780 XB1.2.1 ? PC1.2 0x00A8ED68 PC1.1 0x00A6CE90 PC1.0 0x00A5C238 XB1.0 ?. Name src: inferred
extern const float g_aafCopyBlurConstants[7][60] = {
    { -7.0f, -7.0f, 0.0f, 0.0f, -6.0f, -6.0f, 0.0f, 0.0f, -5.0f, -5.0f, 0.0f, 0.0f, -4.0f, -4.0f, 0.0f, 0.0f, -3.0f, -3.0f, 0.0f, 0.0f, -2.0f, -2.0f, 0.0f, 0.0f, -1.0f, -1.0f, 0.135335f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.135335f, 0.0f, 2.0f, 2.0f, 0.0f, 0.0f, 3.0f, 3.0f, 0.0f, 0.0f, 4.0f, 4.0f, 0.0f, 0.0f, 5.0f, 5.0f, 0.0f, 0.0f, 6.0f, 6.0f, 0.0f, 0.0f, 7.0f, 7.0f, 0.0f, 0.0f },
    { -7.0f, -7.0f, 0.0f, 0.0f, -6.0f, -6.0f, 0.0f, 0.0f, -5.0f, -5.0f, 0.0f, 0.0f, -4.0f, -4.0f, 0.0f, 0.0f, -3.0f, -3.0f, 0.0f, 0.0f, -2.0f, -2.0f, 0.135335f, 0.0f, -1.0f, -1.0f, 0.606531f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.606531f, 0.0f, 2.0f, 2.0f, 0.135335f, 0.0f, 3.0f, 3.0f, 0.0f, 0.0f, 4.0f, 4.0f, 0.0f, 0.0f, 5.0f, 5.0f, 0.0f, 0.0f, 6.0f, 6.0f, 0.0f, 0.0f, 7.0f, 7.0f, 0.0f, 0.0f },
    { -7.0f, -7.0f, 0.0f, 0.0f, -6.0f, -6.0f, 0.0f, 0.0f, -5.0f, -5.0f, 0.0f, 0.0f, -4.0f, -4.0f, 0.0f, 0.0f, -3.0f, -3.0f, 0.135335f, 0.0f, -2.0f, -2.0f, 0.411112f, 0.0f, -1.0f, -1.0f, 0.800737f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.800737f, 0.0f, 2.0f, 2.0f, 0.411112f, 0.0f, 3.0f, 3.0f, 0.135335f, 0.0f, 4.0f, 4.0f, 0.0f, 0.0f, 5.0f, 5.0f, 0.0f, 0.0f, 6.0f, 6.0f, 0.0f, 0.0f, 7.0f, 7.0f, 0.0f, 0.0f },
    { -7.0f, -7.0f, 0.0f, 0.0f, -6.0f, -6.0f, 0.0f, 0.0f, -5.0f, -5.0f, 0.0f, 0.0f, -4.0f, -4.0f, 0.135335f, 0.0f, -3.0f, -3.0f, 0.324652f, 0.0f, -2.0f, -2.0f, 0.606531f, 0.0f, -1.0f, -1.0f, 0.882497f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.882497f, 0.0f, 2.0f, 2.0f, 0.606531f, 0.0f, 3.0f, 3.0f, 0.324652f, 0.0f, 4.0f, 4.0f, 0.135335f, 0.0f, 5.0f, 5.0f, 0.0f, 0.0f, 6.0f, 6.0f, 0.0f, 0.0f, 7.0f, 7.0f, 0.0f, 0.0f },
    { -7.0f, -7.0f, 0.0f, 0.0f, -6.0f, -6.0f, 0.0f, 0.0f, -5.0f, -5.0f, 0.135335f, 0.0f, -4.0f, -4.0f, 0.278037f, 0.0f, -3.0f, -3.0f, 0.486752f, 0.0f, -2.0f, -2.0f, 0.726149f, 0.0f, -1.0f, -1.0f, 0.923116f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.923116f, 0.0f, 2.0f, 2.0f, 0.726149f, 0.0f, 3.0f, 3.0f, 0.486752f, 0.0f, 4.0f, 4.0f, 0.278037f, 0.0f, 5.0f, 5.0f, 0.135335f, 0.0f, 6.0f, 6.0f, 0.0f, 0.0f, 7.0f, 7.0f, 0.0f, 0.0f },
    { -7.0f, -7.0f, 0.0f, 0.0f, -6.0f, -6.0f, 0.135335f, 0.0f, -5.0f, -5.0f, 0.249352f, 0.0f, -4.0f, -4.0f, 0.411112f, 0.0f, -3.0f, -3.0f, 0.606531f, 0.0f, -2.0f, -2.0f, 0.800737f, 0.0f, -1.0f, -1.0f, 0.945959f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.945959f, 0.0f, 2.0f, 2.0f, 0.800737f, 0.0f, 3.0f, 3.0f, 0.606531f, 0.0f, 4.0f, 4.0f, 0.411112f, 0.0f, 5.0f, 5.0f, 0.249352f, 0.0f, 6.0f, 6.0f, 0.135335f, 0.0f, 7.0f, 7.0f, 0.0f, 0.0f },
    { -7.0f, -7.0f, 0.135335f, 0.0f, -6.0f, -6.0f, 0.230066f, 0.0f, -5.0f, -5.0f, 0.360448f, 0.0f, -4.0f, -4.0f, 0.52045f, 0.0f, -3.0f, -3.0f, 0.692569f, 0.0f, -2.0f, -2.0f, 0.849366f, 0.0f, -1.0f, -1.0f, 0.960005f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.960005f, 0.0f, 2.0f, 2.0f, 0.849366f, 0.0f, 3.0f, 3.0f, 0.692569f, 0.0f, 4.0f, 4.0f, 0.52045f, 0.0f, 5.0f, 5.0f, 0.360448f, 0.0f, 6.0f, 6.0f, 0.230066f, 0.0f, 7.0f, 7.0f, 0.135335f, 0.0f },
};
// Divisor applied to the constants of each blur level.
// GLOBAL PC1.2.1 0x00A93760 XB1.2.1 ? PC1.2 0x00A8ED48 PC1.1 0x00A6CE70 PC1.0 0x00A5C218 XB1.0 ?. Name src: inferred
extern const float g_afCopyBlurDivisor[7] = { 1.270671f, 2.483732f, 3.69437f, 4.898031f, 6.09878f, 7.298055f, 8.49648f };
// GLOBAL PC1.2.1 0x00B2E03C XB1.2.1 ? PC1.2 0x00B28F54 PC1.1 0x00B6D468 PC1.0 0x00B537E0 XB1.0 ?. Name src: inferred
static float g_afCopyBlurScale[4] = { 1.0f, 1.0f, 0.0f, 0.0f };

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008048E0 XB1.2.1 0x826F2540 PC1.2 0x00813E50 PC1.1 0x008A1470 PC1.0 0x008A08F0 XB1.0 ?.
UInt32 CopyShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    NiD3DPassPtr spPass;
    NiPointer<NiD3DTextureStage> spStage;
    spPass = BSShader::spPass[0];
    if (spPass != 0)
    {
        switch (uiMode)
        {
        case 0:
            spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
            spStage->SetTexture(spRenderedTexture7C->GetTexture());
            spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
            break;
        case 1:
            spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
            spStage->SetTexture(g_spCopySourceTexture);
            spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
            break;
        case 2:
            spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
            spStage->SetTexture(g_spCopyOverlayTexture);
            spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            // 1.2 change: the copy overlay is multiplied in instead of alpha blended.
            spPass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
            spPass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
#else
            spPass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
            spPass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
#endif
            break;
        case 3:
        {
            spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
            SInt32 iIndex = max(0, min(6, g_usCopyBlurLevel - 1));
            spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
            spStage->SetTexture(spRenderedTexture7C->GetTexture());
            UInt32 uiWidth = spRenderedTexture7C->GetWidth();
            g_afCopyBlurScale[0] = 1.0f / (float)uiWidth;
            g_afCopyBlurScale[1] = 0.0f;
            memcpy(&g_akCopyBlurData[0].r, g_aafCopyBlurConstants[iIndex], 60 * sizeof(float));
            for (int iBlock = 0; iBlock < 3; ++iBlock)
            {
                for (int iRow = 0; iRow < 5; ++iRow)
                    g_akCopyBlurData[iBlock * 5 + iRow].b /= g_afCopyBlurDivisor[iIndex];
            }
            break;
        }
        case 4:
        {
            spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
            SInt32 iIndex = max(0, min(6, g_usCopyBlurLevel - 1));
            spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
            spStage->SetTexture(spRenderedTexture7C->GetTexture());
            g_afCopyBlurScale[0] = 0.0f;
            UInt32 uiHeight = spRenderedTexture7C->GetWidth();
            g_afCopyBlurScale[1] = 1.0f / (float)uiHeight;
            memcpy(&g_akCopyBlurData[0].r, g_aafCopyBlurConstants[iIndex], 60 * sizeof(float));
            for (int iBlock = 0; iBlock < 3; ++iBlock)
            {
                for (int iRow = 0; iRow < 5; ++iRow)
                    g_akCopyBlurData[iBlock * 5 + iRow].b /= g_afCopyBlurDivisor[iIndex];
            }
            break;
        }
        }
        SetPassShaders();
    }
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00804510 XB1.2.1 0x826F22D0 PC1.2 0x00813A80 PC1.1 0x008A10C0 PC1.0 0x008A0540 XB1.0 ?.
bool CopyShader::LoadStagesAndPasses()
{
    spPass[0] = NiD3DPass::CreateNewPass();
    NiPointer<NiD3DTextureStage> spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    spPass[0]->SetStage(spPass[0]->m_uiCurrentStage, spStage);
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    }
    SetPassShaders();
    return true;
}

// GLOBAL PC1.2.1 0x00B474CC XB1.2.1 ? PC1.2 0x00BA304C PC1.1 0x00B6D458 PC1.0 0x00B537D0 XB1.0 ?. Name src: inferred
extern float g_afCopyRowOne[4];
// GLOBAL PC1.2.1 0x00B474DC XB1.2.1 ? PC1.2 0x00BA305C PC1.1 0x00B6D45C PC1.0 0x00B537D4 XB1.0 ?. Name src: inferred
float g_afCopyRowTwo[4];
// GLOBAL PC1.2.1 0x00B2E03C XB1.2.1 ? PC1.2 0x00B28F54 PC1.1 0x00B6D468 PC1.0 0x00B537E0 XB1.0 ?. Name src: inferred
extern float g_afCopyBlurScale[4];

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00803C90 XB1.2.1 0x826F1550 PC1.2 0x008131E0 PC1.1 0x008A0840 PC1.0 0x0089FCC0 XB1.0 ?.
bool CopyShader::SetupGeometry(NiGeometry* apGeometry)
{
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("texRatio0", 0x10000007, 0, 6, 1, "", 0x10, 4, afTexRatio0, false);
        m_spVertexConstantMap->AddEntry("RowOne", 0x10000007, 0, 8, 1, "", 0x10, 4, g_afCopyRowOne, false);
        m_spVertexConstantMap->AddEntry("RowTwo", 0x10000007, 0, 9, 1, "", 0x10, 4, g_afCopyRowTwo, false);
    }
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("blurscale", 0x10000007, 0, 3, 1, "", 0x10, 4, g_afCopyBlurScale, false);
        m_spPixelConstantMap->AddEntry("blurdata", 0x10000009, 0, 4, 0x10, "", 0x100, 4, &g_akCopyBlurData[0].r, false);
    }
    return NiD3DShader::SetupGeometry(apGeometry);
}

// Returns the vertex shader profile.
// Returns the pixel shader profile.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008041B0 XB1.2.1 0x826F1780 PC1.2 0x00813720 PC1.1 0x008A0D40 PC1.0 0x008A01C0 XB1.0 ?.
void CopyShader::LoadShaders()
{
    char szName[0x104];
    char szPath[0x104];
    BSShader::tshader akVertex[2];
    akVertex[0].pFilename = "imagespace\\1x\\v\\copy.v.hlsl";
    akVertex[0].pMacros[0].Name = 0;
    akVertex[0].pMacros[0].Definition = 0;
    akVertex[0].pMacros[1].Name = 0;
    memset(&akVertex[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akVertex[1].pFilename = "imagespace\\1x\\v\\copy.v.hlsl";
    akVertex[1].pMacros[0].Name = "MASK";
    akVertex[1].pMacros[0].Definition = "";
    akVertex[1].pMacros[1].Name = 0;
    memset(&akVertex[1].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    for (SInt32 i = 0; i < 2; ++i)
    {
        if (akVertex[i].pFilename)
        {
            BSShader::MakePath(akVertex[i].pFilename, szPath);
            sprintf(szName, "COPY%03i.vso", i);
            apkVertexShaders[i] = BSShader::CompileVertexShaderHLSL(szPath, akVertex[i].pMacros, GetVertexShaderProfile(), szName, 0, 0);
        }
    }
    BSShader::tshader akPixel[3];
    akPixel[0].pFilename = "imagespace\\1x\\p\\copy.p.hlsl";
    akPixel[0].pMacros[0].Name = 0;
    akPixel[0].pMacros[0].Definition = 0;
    akPixel[0].pMacros[1].Name = 0;
    memset(&akPixel[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[1].pFilename = "imagespace\\1x\\p\\copy.p.hlsl";
    akPixel[1].pMacros[0].Name = "MASK";
    akPixel[1].pMacros[0].Definition = 0;
    akPixel[1].pMacros[1].Name = 0;
    memset(&akPixel[1].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[2].pFilename = 0;
    memset(&akPixel[2].pMacros[0], 0, BSSHADER_MACRO_TAIL(0, Name));
    if (BSShaderManager::eShaderLevel < 2)
    {
        for (SInt32 i = 0; i < 2; ++i)
        {
            if (akPixel[i].pFilename)
            {
                BSShader::MakePath(akPixel[i].pFilename, szPath);
                sprintf(szName, "COPY%03i.pso", i);
                apkPixelShaders[i] = BSShader::CompilePixelShaderHLSL(szPath, akPixel[i].pMacros, GetPixelShaderProfile(0), szName, 0, 0);
            }
        }
    }
    else
    {
        for (SInt32 i = 0; i < 3; ++i)
        {
            if (akPixel[i].pFilename)
            {
                BSShader::MakePath(akPixel[i].pFilename, szPath);
                sprintf(szName, "COPY%03i.pso", i);
                apkPixelShaders[i] = BSShader::CompilePixelShaderHLSL(szPath, akPixel[i].pMacros, GetPixelShaderProfile(0), szName, 0, 0);
            }
        }
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00803E40 XB1.2.1 0x826F1D10 PC1.2 0x008133B0 PC1.1 0x008A0A30 PC1.0 0x0089FEB0 XB1.0 ?.
void CopyShader::Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect)
{
    float fSourceWidth;
    float fSourceHeight;
    if (g_spCopySourceTexture)
    {
        fSourceWidth = (float)g_spCopySourceTexture->GetWidth();
        fSourceHeight = (float)g_spCopySourceTexture->GetHeight();
    }
    else if (g_spCopyOverlayTexture)
    {
        fSourceWidth = (float)g_spCopyOverlayTexture->GetWidth();
        fSourceHeight = (float)g_spCopyOverlayTexture->GetHeight();
    }
    else if (*appSource)
    {
        UInt32 uiWidth = (*appSource)->GetWidth();
        fSourceWidth = (float)uiWidth;
        UInt32 uiHeight = (*appSource)->GetHeight();
        fSourceHeight = (float)uiHeight;
    }
    else
    {
        fSourceWidth = 64.0f;
        fSourceHeight = 64.0f;
    }
    float fRatioX;
    float fRatioY;
    if (g_bBlurP20Flag)
    {
        fRatioX = 1.0f;
        fRatioY = 1.0f;
    }
    else
    {
        float fTargetWidth;
        float fTargetHeight;
        if (*appTarget)
        {
            UInt32 uiWidth = (*appTarget)->GetWidth();
            fTargetWidth = (float)uiWidth;
            UInt32 uiHeight = (*appTarget)->GetHeight();
            fTargetHeight = (float)uiHeight;
        }
        else
        {
            NiRenderTargetGroup* pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
            fTargetWidth = (float)pGroup->GetWidth(0);
            pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
            fTargetHeight = (float)pGroup->GetHeight(0);
        }
        fRatioX = fTargetWidth / fSourceWidth;
        fRatioY = fTargetHeight / fSourceHeight;
    }
    afTexRatio0[0] = fRatioX;
    afTexRatio0[1] = fRatioY;
    float fHalfX = 0.5f / fSourceWidth;
    afTexRatio0[2] = fHalfX + 0.0f;
    float fHalfY = 0.5f / fSourceHeight;
    afTexRatio0[3] = 0.0f + fHalfY;
    NiRect<float> kRect;
    kRect.m_left = 0.0f;
    kRect.m_bottom = 0.0f;
    if (abFullRect)
    {
        kRect.m_right = 1.0f;
        kRect.m_top = 1.0f;
    }
    else
    {
        kRect.m_right = fRatioX;
        kRect.m_top = fRatioY;
    }
#ifdef XENON  // blur in place: a horizontal pass into the target, then a vertical pass back into the source
    if (g_usCopyBlurPasses && BSShaderManager::eShaderLevel >= 2)
    {
        BSRenderedTexture* pSource = *appSource;
        BSRenderedTexture* pTarget = *appTarget;
        for (SInt32 i = 0; i < g_usCopyBlurPasses; i++)
        {
            uiMode = 3;
            SetRenderedTexture(pSource);
            BSRenderedTexture::StartOffscreen(0, pTarget->GetRenderTargetGroup());
            NiRenderer::GetRenderer()->SetScreenSpaceCameraData(0);
            ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
            BSRenderedTexture::StopOffscreen();
            uiMode = 4;
            SetRenderedTexture(pTarget);
            BSRenderedTexture::StartOffscreen(0, pSource->GetRenderTargetGroup());
            NiRenderer::GetRenderer()->SetScreenSpaceCameraData(0);
            ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
            BSRenderedTexture::StopOffscreen();
        }
        return;
    }
#endif
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    abFullRect = false;
    if (pRenderer->GetFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME && pRenderer->GetOffScreenFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME)
    {
        abFullRect = true;
        if (*appTarget)
            BSRenderedTexture::StartOffscreen(1, (*appTarget)->GetRenderTargetGroup());
        else
            BSRenderedTexture::Start(1, 0);
    }
    if (g_spCopyOverlayTexture)
    {
        uiMode = 2;
        NiRenderer::GetRenderer()->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
    }
    else if (g_spCopySourceTexture)
    {
        uiMode = 1;
        NiRenderer::GetRenderer()->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
    }
    else
    {
        uiMode = 0;
        SetRenderedTexture(*appSource);
        NiRenderer::GetRenderer()->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
    }
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    if (abFullRect && *appTarget)
        BSRenderedTexture::StopOffscreen();
}

// FUNCTION PC1.2.1 0x00803B80 XB1.2.1 0x826F1370 PC1.2 0x008130D0 PC1.1 0x008A0730 PC1.0 0x0089FBB0 XB1.0 ?.
CopyShader::~CopyShader()
{
    for (UInt32 i = 0; i < 3; ++i)
        apkVertexShaders[i] = 0;
    for (UInt32 i = 0; i < 3; ++i)
        apkPixelShaders[i] = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00804C50 XB1.2.1 0x826F1BA8 PC1.2 0x008141C0 PC1.1 0x008A1800 PC1.0 0x008A0C80 XB1.0 ?.
BSShaderManager::SDInfo* CopyShader::CreateShader()
{
    CopyShader* pShader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 2, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 7, 5, 1, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pShader = new CopyShader;
    pShader->Initialize();
    pShader->LoadShaders();
    pShader->LoadStagesAndPasses();
    pPair->spShader = pShader;
    ((BSShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// INIT PC1.2.1 0x00A11D60 XB1.2.1 ? PC1.2 0x00A05330 PC1.1 0x009EE950 PC1.0 0x009DD300 XB1.0 ?.
// DEST PC1.2.1 0x00A27910 XB1.2.1 ? PC1.2 0x00A26FB0 PC1.1 0x009FB3A0 PC1.0 0x009E9D30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B474EC XB1.2.1 ? PC1.2 0x00BA306C PC1.1 0x00B6D478 PC1.0 0x00B537F0 XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spCopyOverlayTexture;

// INIT PC1.2.1 0x00A11D70 XB1.2.1 ? PC1.2 0x00A05340 PC1.1 0x009EE960 PC1.0 0x009DD310 XB1.0 ?.
// DEST PC1.2.1 0x00A27940 XB1.2.1 ? PC1.2 0x00A26FE0 PC1.1 0x009FB3D0 PC1.0 0x009E9D60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B474F0 XB1.2.1 ? PC1.2 0x00BA3070 PC1.1 0x00B6D47C PC1.0 0x00B537F4 XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spCopySourceTexture;

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool CopyShader::IsActive() const
{
    return 1;
}

// INIT PC1.2.1 0x00A11D80 XB1.2.1 ? PC1.2 0x00A05350 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B474F8 XB1.2.1 ? PC1.2 0x00BA3078 PC1.1 0x00B6D480 PC1.0 0x00B537F8 XB1.0 ?. Name src: inferred
NiColorA g_akCopyBlurData[16];

// Defined in Oblivion/AI/PlayerCharacter.cpp.

// Name src: inferred.
// FUNCTION PC1.2.1 0x008033D0 XB1.2.1 0x8271E1B8 PC1.2 0x00812920 PC1.1 0x0089A740 PC1.0 0x00899BE0 XB1.0 ?.
void BSImageSpaceRenderer::CreateQuad()
{
    NiScreenElements* pQuad = new NiScreenElements(new NiScreenElementsData(false, false, 1, 1, 1, 4, 1, 2, 1));
    spQuad = pQuad;
    ((NiScreenElementsData*)(NiGeometryData*)spQuad->GetModelData())->Insert(4, 0, 0);
    ((NiScreenElementsData*)(NiGeometryData*)spQuad->GetModelData())->SetRectangle(0, -1.0f, 1.0f, 2.0f, -2.0f);
    ((NiScreenElementsData*)(NiGeometryData*)spQuad->GetModelData())->UpdateBound();
    ((NiScreenElementsData*)(NiGeometryData*)spQuad->GetModelData())->SetTextures(0, 0, 0.0f, 0.0f, 1.0f, 1.0f);
    spQuad->UpdateProperties();
    spQuad->Update(0.0f, true);
}

// Frees the nodes of the list at the start of the data (the shared NiTListBase::FreeAllNodes code).
// Name src: inferred.
// FUNCTION PC1.2.1 0x00803560 XB1.2.1 0x8271E0A8 PC1.2 0x00812AB0 PC1.1 0x0089A8A0 PC1.0 0x00899D40 XB1.0 ?.
void BSImageSpaceRenderer::Clear()
{
    ((NiTListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiProperty> >*)this)->FreeAllNodes();
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00803570 XB1.2.1 0x8271E5B8 PC1.2 0x00812AC0 PC1.1 0x0089A8B0 PC1.0 0x00899D50 XB1.0 ?.
void BSImageSpaceRenderer::RenderShader(BSImageSpaceShader* apShader, NiD3DRenderer* apRenderer, BSRenderedTexture* apSource, BSRenderedTexture* apTarget)
{
    if (apShader)
    {
        if (spQuad == 0)
            CreateQuad();
        spQuad->SetShader(apShader);
        apShader->SetupGeometry(spQuad);
        apShader->Render(spQuad, &apSource, &apTarget, true);
        spQuad->m_spShader = 0;
    }
}

// FUNCTION PC1.2.1 0x00803690 XB1.2.1 0x8271E0B0 PC1.2 0x00812BE0 PC1.1 0x0089A650 PC1.0 0x00899AF0 XB1.0 ?.
BSImageSpaceRenderer::~BSImageSpaceRenderer()
{
    ((NiTListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiProperty> >*)this)->FreeAllNodes();
    m_spTexture = 0;
    pCopyShader = 0;
    spQuad = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00803790 XB1.2.1 ? PC1.2 0x00812CE0 PC1.1 0x0089A950 PC1.0 0x00899DD0 XB1.0 ?.
void BSImageSpaceRenderer::AddShader(BSImageSpaceShader* apShader)
{
    NiTListItem<BSImageSpaceShader*>* pItem = NewItem();
    pItem->m_element = apShader;
    pItem->m_pkNext = 0;
    pItem->m_pkPrev = m_pkTail;
    if (m_pkTail)
    {
        m_pkTail->m_pkNext = pItem;
        m_pkTail = pItem;
        ++m_uiCount;
    }
    else
    {
        m_pkHead = pItem;
        m_pkTail = pItem;
        ++m_uiCount;
    }
}

// Runs every enabled shader over the source texture in turn, ping-ponging through a temporary and ending in the target.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008037D0 XB1.2.1 0x8271E340 PC1.2 0x00812D20 PC1.1 0x0089A990 PC1.0 0x00899E10 XB1.0 ?.
void BSImageSpaceRenderer::RenderEffects(NiRenderer* apOwner, BSRenderedTexture* apSource, BSRenderedTexture* apTarget)
{
    if (spQuad == 0)
        CreateQuad();
    NiTListIterator kPos = GetHeadPos();
    BSImageSpaceShader* pShader = GetNext(kPos);
    NiTPointerList<BSImageSpaceShader*> kEnabled;
    while (pShader)
    {
        if (pShader->IsActive())
            kEnabled.AddTail(pShader);
        if (!kPos)
            break;
        pShader = GetNext(kPos);
    }
    NiTListIterator kEnabledPos = kEnabled.GetHeadPos();
#ifdef VIBLIVION
    NiRenderTargetGroup* pBack = apOwner->GetDefaultRenderTargetGroup();
    // Not kept (no 0x20): adaptive resolution changes the size, and the pool frees sizes no longer borrowed.
    BSRenderedTexture* pFsr = 0;
    UInt32 uiSceneW = apSource ? apSource->GetWidth() : 0, uiSceneH = apSource ? apSource->GetHeight() : 0;
    // Only a chain drawn to the screen: the menu background passes its own texture as the target.
#ifdef __SWITCH__
    if (bFSR.uValue.b && !apTarget && rhi::g_pActiveDevice && pBack && uiSceneW && uiSceneW < pBack->GetWidth(0))
        pFsr = BSShaderManager::pTextureManager->BorrowRenderedTexture(apOwner, uiSceneW, uiSceneH, 0x06, 0, 0);
#endif
    bool bToBack = !pFsr;
    BSRenderedTexture*& rLast = pFsr ? pFsr : apTarget;
#else
    bool bToBack = true;
    BSRenderedTexture*& rLast = apTarget;
#endif
    if (!kEnabledPos)
    {
        if (pCopyShader)
        {
            spQuad->SetShader(pCopyShader);
            pCopyShader->SetupGeometry(spQuad);
#ifdef VIBLIVION
            pCopyShader->Render(spQuad, &apSource, &rLast, bToBack);
#else
            pCopyShader->Render(spQuad, &apSource, &apTarget, true);
#endif
        }
    }
    else
    {
#ifdef VIBLIVION
        if (pFsr)
            m_spTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(apOwner, uiSceneW, uiSceneH, 0x06, 0, 0);
        else
#endif
        m_spTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(apOwner, BSTextureManager::TEX_IMAGESPACE_SWAP);
        BSRenderedTexture* pSource = apSource;
        BSRenderedTexture* pTemp = m_spTexture;
        BSImageSpaceShader* pShader = kEnabled.GetNext(kEnabledPos);
        while (pShader)
        {
            spQuad->m_spShader = pShader;
            pShader->SetupGeometry(spQuad);
            bool bLast = kEnabledPos == 0;
            if (pSource)
#ifdef VIBLIVION
                pShader->Render(spQuad, &pSource, bLast ? &rLast : &pTemp, bLast && bToBack);
#else
                pShader->Render(spQuad, &pSource, bLast ? &apTarget : &pTemp, bLast);
#endif
            BSRenderedTexture* pSwap = pSource;
            pSource = pTemp;
            pTemp = pSwap;
            pShader = kEnabledPos ? kEnabled.GetNext(kEnabledPos) : 0;
        }
        BSShaderManager::pTextureManager->ReturnRenderedTexture(m_spTexture);
    }
#if defined(VIBLIVION) && defined(__SWITCH__)
    if (pFsr)
    {
        NiDX92DBufferData* pSrc = (NiDX92DBufferData*)pFsr->GetTexture()->GetBuffer()->GetRendererData();
        NiDX92DBufferData* pDst = (NiDX92DBufferData*)pBack->GetBufferRendererData(0);
        rhi::g_pActiveDevice->FsrUpscale(pSrc->GetSurface(), pDst->GetSurface(), fFSRSharpness.uValue.f,
                                         iFSRQuality.uValue.i < 1);
        BSShaderManager::pTextureManager->ReturnRenderedTexture(pFsr);
    }
#endif
    spQuad->m_spShader = 0;
}

// FUNCTION PC1.2.1 0x00803A30 XB1.2.1 0x8271E670 PC1.2 0x00812F80 PC1.1 0x0089AC10 PC1.0 0x0089A090 XB1.0 ?.
BSImageSpaceRenderer::BSImageSpaceRenderer()
{
    RemoveAll();
    m_spTexture = 0;
    pCopyShader = 0;
    spQuad = 0;
    BSShaderManager::SDInfo* pEntry = BSShaderManager::GetSDInfo(0x12);
    if (pEntry && pEntry->spShader)
        AddShader((BSImageSpaceShader*)(NiD3DShader*)pEntry->spShader);
#ifdef VIBLIVION
    // HDR tone maps first, then bloom (active only while bBlurShader) glows the result.
    if (BSShaderManager::bHDR)
    {
        pEntry = BSShaderManager::GetSDInfo(8);
        if (pEntry && pEntry->spShader)
            AddShader((BSImageSpaceShader*)(NiD3DShader*)pEntry->spShader);
    }
    pEntry = BSShaderManager::GetSDInfo(7);
#else
    if (!BSShaderManager::bHDR)
        pEntry = BSShaderManager::GetSDInfo(7);
    else
        pEntry = BSShaderManager::GetSDInfo(8);
#endif
    if (pEntry && pEntry->spShader)
        AddShader((BSImageSpaceShader*)(NiD3DShader*)pEntry->spShader);
    if (BSShaderManager::bUseRefractionShader)
    {
        pEntry = BSShaderManager::GetSDInfo(0x15);
        if (pEntry && pEntry->spShader)
            AddShader((BSImageSpaceShader*)(NiD3DShader*)pEntry->spShader);
    }
    pEntry = BSShaderManager::GetSDInfo(0xB);
    if (pEntry && pEntry->spShader)
        AddShader((BSImageSpaceShader*)(NiD3DShader*)pEntry->spShader);
    pEntry = BSShaderManager::GetSDInfo(0xC);
    if (pEntry)
        pCopyShader = (BSImageSpaceShader*)(NiD3DShader*)pEntry->spShader;
}

// Retail list destructors for lists held by shader code. Emitted from Bethesda shader code (built with C++ EH).

template void NiTPointerListBase<NiTPointerAllocator<UInt32>, BSImageSpaceShader * >::AddTail(BSImageSpaceShader * const&);

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008000F0 XB1.2.1 0x826C7280 PC1.2 0x007BD5F0 PC1.1 0x0085FF90 PC1.0 0x00898D40 XB1.0 ?.
void CopyShader::ReloadShaders()
{
    LoadShaders();
    SetPassShaders();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
UInt32 CopyShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    m_pkD3DRenderState->ApplyWireframe((const NiWireframeProperty*)((NiPropertyState*)pkState)->GetAt(8));
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0073D5D0 XB1.2.1 ? PC1.2 F0x0090AE30 PC1.1 - PC1.0 - XB1.0 ?.
SInt32 CopyShader::GetShaderType()
{
    return 12;
}
