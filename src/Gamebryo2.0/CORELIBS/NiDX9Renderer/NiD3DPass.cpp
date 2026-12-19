// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DPass.cpp).
#ifdef VIBLIVION
#include "FpsUnlockRepack.h"
#include "RHI/RHI.h"
#endif
#include <assert.h>
#include "BSShader/BlurShader.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStageGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPool.h"
#include <string.h>
#include "Types.h"
#include <windows.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

// GLOBAL PC1.2.1 0x00B28CB0 XB1.2.1 0x82A4DB18 PC1.2 0x00B2923C PC1.1 0x00AE4348 PC1.0 0x00ACED38 XB1.0 ?. Name src: Gamebryo 1.2.2.6
UInt32 NiD3DPass::ms_uiMaxTextureBlendStages = 2;
// GLOBAL PC1.2.1 0x00B28CB4 XB1.2.1 0x82A4DB1C PC1.2 0x00B29240 PC1.1 0x00AE434C PC1.0 0x00ACED3C XB1.0 ?. Name src: Gamebryo 1.2.2.6
UInt32 NiD3DPass::ms_uiMaxSimultaneousTextures = 2;
// GLOBAL PC1.2.1 0x00B28CB8 XB1.2.1 ? PC1.2 0x00B29244 PC1.1 0x00AE4350 PC1.0 0x00ACED40 XB1.0 ?. Name src: Gamebryo 1.2.2.6
UInt32 NiD3DPass::ms_uiMaxSamplers = 2;

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075FA40 XB1.2.1 ? PC1.2 0x00898920 PC1.1 0x006C4440 PC1.0 0x006C42C0 XB1.0 ?.
void NiD3DPass::SetMaxTextureBlendStages(UInt32 uiMaxTextureBlendStages)
{
    ms_uiMaxTextureBlendStages = uiMaxTextureBlendStages;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075FA50 XB1.2.1 ? PC1.2 0x00898930 PC1.1 0x006C4450 PC1.0 0x006C42D0 XB1.0 ?.
void NiD3DPass::SetMaxSimultaneousTextures(UInt32 uiMaxSimultaneousTextures)
{
    ms_uiMaxSimultaneousTextures = uiMaxSimultaneousTextures;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075FA60 XB1.2.1 ? PC1.2 0x00898940 PC1.1 0x006C4460 PC1.0 0x006C42E0 XB1.0 ?.
void NiD3DPass::SetMaxSamplers(UInt32 uiMaxSamplers)
{
    ms_uiMaxSamplers = uiMaxSamplers;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0075FA00 XB1.2.1 ? PC1.2 0x008988E0 PC1.1 0x006C4400 PC1.0 0x006C4280 XB1.0 ?.
bool NiD3DPass::CheckFreeStages(unsigned int uiStages, unsigned int uiTextures) const
{
    if (ms_uiMaxTextureBlendStages < m_uiCurrentStage + uiStages)
        return false;
    else if (ms_uiMaxSimultaneousTextures < m_uiTexturesPerPass + uiTextures)
        return false;
    else
        return ms_uiMaxSimultaneousTextures >= m_uiCurrentStage + uiTextures ? true : false;
}

// GLOBAL PC1.2.1 0x00B42038 XB1.2.1 ? PC1.2 0x00BA3438 PC1.1 0x00B00688 PC1.0 0x00AE69D0 XB1.0 ?. Name src: Gamebryo 2.3.0.1
D3DDevicePtr NiD3DPass::ms_pkD3DDevice = 0;
// GLOBAL PC1.2.1 0x00B4203C XB1.2.1 ? PC1.2 0x00BA343C PC1.1 0x00B0068C PC1.0 0x00AE69D4 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiD3DRenderer* NiD3DPass::ms_pkD3DRenderer = 0;
// GLOBAL PC1.2.1 0x00B42040 XB1.2.1 0x82A840B4 PC1.2 0x00BA3440 PC1.1 0x00B00690 PC1.0 0x00AE69D8 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiD3DRenderState* NiD3DPass::ms_pkD3DRenderState = 0;
// GLOBAL PC1.2.1 0x00B42044 XB1.2.1 0x82A840B8 PC1.2 0x00BA3444 PC1.1 0x00B00694 PC1.0 0x00AE69DC XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiTObjectPool<NiD3DPass>* NiD3DPass::ms_pkPassPool = 0;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0075FED0 XB1.2.1 0x825B2B98 PC1.2 0x00898CF0 PC1.1 0x006C4870 PC1.0 0x006C4750 XB1.0 ?.
template <>
inline void NiTArray<NiPointer<NiD3DTextureStage> >::SetAt(
    unsigned int index, const NiPointer<NiD3DTextureStage>& element)
{
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A26D40 XB1.2.1 ? PC1.2 0x00A270D0 PC1.1 0x009FA430 PC1.0 0x009E8DC0 XB1.0 ?.
    static NiPointer<NiD3DTextureStage> null;
    if (index >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(index + 1);
        if (element != null)
            ++m_usESize;
    }
    else if (element != null)
    {
        if (m_pBase[index] == null)
            ++m_usESize;
    }
    else
    {
        if (m_pBase[index] != null)
            --m_usESize;
    }
    m_pBase[index] = element;
}

// FUNCTION PC1.2.1 0x0075FE30 XB1.2.1 0x825B2AB8 PC1.2 0x00898C50 PC1.1 0x006C4810 PC1.0 0x006C46F0 XB1.0 ?.
template <>
inline NiTArray<NiPointer<NiD3DTextureStage> >::NiTArray(
    unsigned int maxSize, unsigned int blockSize)
{
    m_usMaxSize = maxSize;
    m_usGrowBy = blockSize;
    m_usSize = 0;
    m_usESize = 0;
    if (m_usMaxSize > 0)
        m_pBase = new NiPointer<NiD3DTextureStage>[m_usMaxSize];
    else
        m_pBase = 0;
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0075FF80 XB1.2.1 0x825B2C98 PC1.2 0x00898DA0 PC1.1 0x006C4920 PC1.0 0x006C4800 XB1.0 ?.
template <>
inline void NiTArray<NiPointer<NiD3DTextureStage> >::RemoveAll()
{
    for (unsigned short i = 0; i < m_usSize; ++i)
        m_pBase[i] = 0;
    m_usSize = 0;
    m_usESize = 0;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0075FB30 XB1.2.1 ? PC1.2 0x00898950 PC1.1 0x006C4540 PC1.0 0x006C4420 XB1.0 ?.
void NiD3DPass::SetD3DRenderer(NiD3DRenderer* pkD3DRenderer)
{
    ms_pkD3DRenderer = pkD3DRenderer;
    if (ms_pkD3DRenderer)
    {
        D3DDevicePtr pkD3DDevice = ms_pkD3DRenderer->GetD3DDevice();
        if (ms_pkD3DDevice)
            ms_pkD3DDevice->Release();
        ms_pkD3DDevice = pkD3DDevice;
        if (ms_pkD3DDevice)
            ms_pkD3DDevice->AddRef();
        ms_pkD3DRenderState = ms_pkD3DRenderer->GetRenderState();
    }
    else
    {
        if (ms_pkD3DDevice)
            ms_pkD3DDevice->Release();
        ms_pkD3DDevice = 0;
        ms_pkD3DRenderState = 0;
    }
}

// FUNCTION PC1.2.1 0x007601E0 XB1.2.1 0x825B2DE0 PC1.2 0x00899060 PC1.1 0x006C4BD0 PC1.0 0x006C4AB0 XB1.0 ?.
NiD3DPass::NiD3DPass()
    : m_uiCurrentStage(0), m_uiStageCount(0), m_uiTexturesPerPass(0),
      m_kStages(ms_uiMaxTextureBlendStages, 1),
      m_pkRenderStateGroup(0), m_spPixelConstantMap(0), m_pcPixelShaderProgramFile(0),
      m_pcPixelShaderEntryPoint(0), m_pcPixelShaderTarget(0), m_spPixelShader(0),
      m_spVertexConstantMap(0), m_pcVertexShaderProgramFile(0), m_pcVertexShaderEntryPoint(0),
      m_pcVertexShaderTarget(0), m_spVertexShader(0), m_bSoftwareVP(0), m_bRendererOwned(0),
      m_uiRefCount(0)
{
    m_szName[0] = 0;
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00760240 XB1.2.1 0x825B3240 PC1.2 0x008990C0 PC1.1 0x006C4C30 PC1.0 0x006C4B10 XB1.0 ?.
NiD3DPass::~NiD3DPass()
{
    NiD3DRenderStateGroup::ReleaseRenderStateGroup(m_pkRenderStateGroup);

    m_spPixelConstantMap = 0;
    NiFree(m_pcPixelShaderProgramFile);
    NiFree(m_pcPixelShaderEntryPoint);
    NiFree(m_pcPixelShaderTarget);
    m_spPixelShader = 0;
    m_spVertexConstantMap = 0;
    NiFree(m_pcVertexShaderProgramFile);
    NiFree(m_pcVertexShaderEntryPoint);
    NiFree(m_pcVertexShaderTarget);
    m_spVertexShader = 0;

    ReleaseTextureStages();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiD3DPass::ReleaseTextureStages()
{
    m_kStages.RemoveAll();
    m_uiCurrentStage = 0;
    m_uiStageCount = 0;
    m_uiTexturesPerPass = 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0075FBA0 XB1.2.1 0x825B26D8 PC1.2 0x008989C0 PC1.1 0x006C45B0 PC1.0 0x006C4490 XB1.0 ?.
UInt32 NiD3DPass::SetupShaderPrograms(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiSkinPartition::Partition* pkPartition, NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, void* kWorld, void* kWorldBound, UInt32 uiPass)
{
    NiD3DError eErr = NISHADERERR_OK;

    // Pixel Shader
    if (m_spPixelShader)
    {
        ms_pkD3DRenderState->SetPixelShader(
            m_spPixelShader->GetShaderHandle());
        if (m_spPixelConstantMap)
        {
            eErr = m_spPixelConstantMap->SetShaderConstants(m_spPixelShader,
                pkGeometry, pkSkin, pkPartition, pkBuffData, pkState, 
                pkEffects, kWorld, kWorldBound, uiPass);
        }
    }
    else
    {
        ms_pkD3DRenderState->SetPixelShader(0);
    }

    // Vertex Shader
    if (m_spVertexShader)
    {
        ms_pkD3DRenderState->SetVertexShader(
            m_spVertexShader->GetShaderHandle());
#if defined(_D3D_USE_DYNAMIC_PIPELINE_)
        ms_pkD3DRenderState->SetDeclaration(
            pkBuffData->GetVertexDeclaration());
#endif  //#if defined(_D3D_USE_DYNAMIC_PIPELINE_)
        if (m_spVertexConstantMap)
        {
            eErr = m_spVertexConstantMap->SetShaderConstants(m_spVertexShader,
                pkGeometry, pkSkin, pkPartition, pkBuffData, pkState, 
                pkEffects, kWorld, kWorldBound, uiPass);
        }

        // Set TSS states as required for the programmable pipeline
        for (unsigned int i = 0; i < ms_uiMaxTextureBlendStages; i++)
        {
            ms_pkD3DRenderState->SetTextureStageState(i, 
                D3DTSS_TEXCOORDINDEX, i);

            // Check specific stage for Projected texture transform flag,
            // which is the only valid texture transform value when
            // using vertex shaders
            unsigned int uiTexTrans = D3DTTFF_DISABLE;
            if (i < m_uiStageCount)
            {
                NiD3DTextureStage* pkStage = m_kStages.GetAt(i);
                if (pkStage)
                {
                    NiD3DTextureStageGroup* pkGroup = 
                        pkStage->GetTextureStageGroup();
                    if (pkGroup)
                    {
                        unsigned int uiValue = 0;
                        bool bSave = false;
                        bool bResult = pkGroup->GetStageState(
                            D3DTSS_TEXTURETRANSFORMFLAGS, uiValue, bSave);
                        if (bResult && 
                            (uiValue & D3DTTFF_PROJECTED) != 0)
                        {
                            uiTexTrans = D3DTTFF_PROJECTED;
                        }
                    }
                }
            } 
            ms_pkD3DRenderState->SetTextureStageState(i, 
                D3DTSS_TEXTURETRANSFORMFLAGS, uiTexTrans);
        }
    }
    else
    {
        ms_pkD3DRenderState->SetVertexShader(0);

        // Set the flexible vertex format 
        if (pkBuffData == NULL)
        {
            if (pkPartition)
            {
                pkBuffData = (NiGeometryBufferData*)pkPartition->m_pkBuffData;
            }
            else
            {
                pkBuffData = (NiGeometryBufferData*)
                    pkGeometry->GetModelData()->GetRendererData();
            }
            assert(pkBuffData);
        }
        if (pkBuffData->GetFVF())
        {
            ms_pkD3DRenderState->SetFVF(pkBuffData->GetFVF());
        }
        else
        {
            ms_pkD3DRenderState->SetDeclaration(
                pkBuffData->GetVertexDeclaration());
        }
    }

    return 0;
}

#ifdef VIBLIVION
namespace
{
    // Pass cache: consecutive draws through one pass mostly rebuild the stage, sampler and texture state that is
    // already there. When the pass is the one configured last and the API-side stage state has not changed since
    // (rhi::g_uiStageGen), only stages whose texture or stage group differs are configured again. A group's sampler
    // and stage values change (SetClampMode, SetFilterMode) before they reach the API, so each stage's group stamp is
    // kept too. Passes with texture transforms are never cached: their matrices can come from per-draw globals.
    struct PassCache
    {
        const void* pkPass;
        UInt32 uiGen;
        unsigned int uiStages;   // configured stages; DisableStage ran on this one
        UInt32 uiRet;
        const void* apkStage[8];
        const void* apkTex[8];
        const void* apkGroup[8];
        UInt32 auiGroupStamp[8];
    } s_kPassCache;
}
#endif

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075FD90 XB1.2.1 0x825B2978 PC1.2 0x00898BB0 PC1.1 0x006C4780 PC1.0 0x006C4660 XB1.0 ?.
UInt32 NiD3DPass::SetupRenderingPass(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, void* kWorld, void* kWorldBound, UInt32 uiPass)
{
    unsigned int uiRet = 0;

    if (m_spVertexShader)
    {
        ms_pkD3DRenderState->SetSoftwareVertexProcessing(
            m_spVertexShader->GetSoftwareVertexProcessing());
    }
    else
    {
        ms_pkD3DRenderState->SetSoftwareVertexProcessing(m_bSoftwareVP);
    }

    // Set the 'local' rendering states
    if (m_pkRenderStateGroup != NULL)
    {
        NiD3DError kErr = m_pkRenderStateGroup->SetRenderStates();
    }

#ifdef VIBLIVION
    if (FpsUnlock::bOptPassCache)
    {
        PassCache& k = s_kPassCache;
        bool bHit = k.pkPass == this && k.uiGen == rhi::g_uiStageGen;
        // The full run stops at the first null stage: a stage added after the cached ones is a miss.
        if (bHit && k.uiStages < m_kStages.GetSize())
            bHit = m_kStages.GetAt(k.uiStages) == 0;
        for (unsigned int i = 0; bHit && i < k.uiStages; i++)
        {
            NiD3DTextureStage* pkStage = m_kStages.GetAt(i);
            bHit = pkStage == k.apkStage[i] && !pkStage->m_bTextureTransform;
        }
        if (bHit)
        {
            for (unsigned int i = 0; i < k.uiStages; i++)
            {
                NiD3DTextureStage* pkStage = m_kStages.GetAt(i);
                NiD3DTextureStageGroup* pkGroup = pkStage->m_pkTextureStageGroup;
                if (pkStage->m_pkTexture != k.apkTex[i] || pkGroup != k.apkGroup[i] ||
                    pkGroup->ChangeStamp() != k.auiGroupStamp[i] || !pkStage->BoundIsCurrent())
                {
                    const UInt32 uiStageRet = pkStage->ConfigureStage();
                    if (i + 1 == k.uiStages)
                        k.uiRet = uiStageRet;
                    k.apkTex[i] = pkStage->m_pkTexture;
                    k.apkGroup[i] = pkGroup;
                    k.auiGroupStamp[i] = pkGroup->ChangeStamp();
                }
            }
            k.uiGen = rhi::g_uiStageGen;
            return k.uiRet;
        }
    }
#endif
    // Configure the stages and render states for this pass.
    unsigned int uiNumStages = m_kStages.GetSize();
    unsigned int ui = 0;
    for (; ui < uiNumStages; ui++)
    {
        NiD3DTextureStage* pkStage = m_kStages.GetAt(ui);
        if (pkStage)
        {
            uiRet = pkStage->ConfigureStage();
        }
        else
        {
            // All contiguous stages complete
            break;
        }
    }

#if !defined(_XENON)
    if (ui < ms_uiMaxSamplers)
        NiD3DTextureStage::DisableStage(ui);
#endif  //#if !defined(_XENON)
#ifdef VIBLIVION
    if (FpsUnlock::bOptPassCache)
    {
        // Fill the cache from this full run, unless a stage uses a texture transform or there are more than 8.
        PassCache& k = s_kPassCache;
        k.pkPass = 0;
        bool bOk = ui <= 8;
        for (unsigned int i = 0; bOk && i < ui; i++)
            bOk = !m_kStages.GetAt(i)->m_bTextureTransform;
        if (bOk)
        {
            k.pkPass = this;
            k.uiGen = rhi::g_uiStageGen;
            k.uiStages = ui;
            k.uiRet = uiRet;
            for (unsigned int i = 0; i < ui; i++)
            {
                NiD3DTextureStage* pkStage = m_kStages.GetAt(i);
                k.apkStage[i] = pkStage;
                k.apkTex[i] = pkStage->m_pkTexture;
                k.apkGroup[i] = pkStage->m_pkTextureStageGroup;
                k.auiGroupStamp[i] = pkStage->m_pkTextureStageGroup->ChangeStamp();
            }
        }
    }
#endif

    return uiRet;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F9E0 XB1.2.1 0x825B2418 PC1.2 0x008988C0 PC1.1 0x006C43E0 PC1.0 0x006C4260 XB1.0 ?.
UInt32 NiD3DPass::PostProcessRenderingPass(UInt32 uiPass)
{
    // Restore the 'local' rendering states
    if (m_pkRenderStateGroup != NULL)
        NiD3DError kErr = m_pkRenderStateGroup->RestoreRenderStates();

    return 0;
}

// FUNCTION PC1.2.1 0x00760460 XB1.2.1 0x825B3618 PC1.2 0x008992E0 PC1.1 0x006C4E30 PC1.0 0x006C4D10 XB1.0 ?.

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00760010 XB1.2.1 0x825B2EE0 PC1.2 0x00898E90 PC1.1 0x006C4A00 PC1.0 0x006C48E0 XB1.0 ?.
UInt32 NiD3DPass::SetStage(UInt32 uiStageNum, NiD3DTextureStage* pkStage)
{
    if (uiStageNum >= ms_uiMaxTextureBlendStages)
    {
        if (uiStageNum >= ms_uiMaxSamplers)
            return 1;
        m_kStages.SetAt(uiStageNum, pkStage);
    }
    NiD3DTextureStage* pkOldStage = m_kStages.GetAt(uiStageNum);
    if (pkOldStage)
    {
        m_uiStageCount--;
        if (NiPointer<NiTexture>(pkOldStage->m_pkTexture) != 0)
            m_uiTexturesPerPass--;
    }
    m_kStages.SetAt(uiStageNum, pkStage);
    if (pkStage)
    {
        pkStage->m_uiStage = uiStageNum;
        if (m_uiCurrentStage == uiStageNum)
            ++m_uiCurrentStage;
        ++m_uiStageCount;
        if (NiPointer<NiTexture>(pkStage->m_pkTexture) != 0)
            ++m_uiTexturesPerPass;
    }
    else if (m_uiCurrentStage == uiStageNum + 1)
    {
        while (m_uiCurrentStage != 0)
        {
            if (m_kStages.GetAt(m_uiCurrentStage - 1) == NULL)
            {
                m_uiCurrentStage--;
                break;
            }
        }
    }

    return NISHADERERR_OK;
}

// FUNCTION PC1.2.1 0x00760400 XB1.2.1 0x825B31A0 PC1.2 0x00899280 PC1.1 0x006C4DE0 PC1.0 0x006C4CC0 XB1.0 ?.
// Name & args src: EXE. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x0056B680 XB1.2.1 ? PC1.2 F0x008FB940 PC1.1 0x006C4490 PC1.0 0x006C4310 XB1.0 ?.
// Name & args src: EXE. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x0056B6A0 XB1.2.1 ? PC1.2 F0x008FB960 PC1.1 0x006C44E0 PC1.0 0x006C4360 XB1.0 ?.
// Name src: Gamebryo 2.3.0.1. Locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00760600 XB1.2.1 0x825B3548 PC1.2 0x00899480 PC1.1 0x006C4FD0 PC1.0 0x006C4EB0 XB1.0 ?.
// Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (NiD3DPassPtr -> NiPointer<NiD3DPass>).
// FUNCTION PC1.2.1 0x007606A0 XB1.2.1 0x825B36B8 PC1.2 0x00899520 PC1.1 0x006C5070 PC1.0 0x006C4F50 XB1.0 ?.
NiPointer<NiD3DPass> NiD3DPass::CreateNewPass()
{
    assert (ms_pkPassPool != NULL);
    NiPointer<NiD3DPass> spReturn = ms_pkPassPool->GetFreeObject();
    spReturn->SetRendererOwned();

    return spReturn;
}

// Name src: Gamebryo 2.6.0.0.
// FUNCTION PC1.2.1 0x007604D0 XB1.2.1 0x825B3440 PC1.2 0x00899350 PC1.1 0x006C4EA0 PC1.0 0x006C4D80 XB1.0 ?.
void NiD3DPass::DeleteThis()
{
    if (!m_bRendererOwned)
    {
        delete this;
        return;
    }
    m_spPixelConstantMap = 0;
    m_spPixelShader = 0;
    m_spVertexConstantMap = 0;
    m_spVertexShader = 0;
    NiD3DRenderStateGroup::ReleaseRenderStateGroup(m_pkRenderStateGroup);
    m_pkRenderStateGroup = 0;
    delete[] m_pcPixelShaderProgramFile;
    m_pcPixelShaderProgramFile = 0;
    delete[] m_pcPixelShaderEntryPoint;
    m_pcPixelShaderEntryPoint = 0;
    delete[] m_pcPixelShaderTarget;
    m_pcPixelShaderTarget = 0;
    delete[] m_pcVertexShaderProgramFile;
    m_pcVertexShaderProgramFile = 0;
    delete[] m_pcVertexShaderEntryPoint;
    m_pcVertexShaderEntryPoint = 0;
    delete[] m_pcVertexShaderTarget;
    m_pcVertexShaderTarget = 0;
    ReleaseTextureStages();
    m_bSoftwareVP = 0;
    ms_pkPassPool->ReleaseObject(this);
}

// GLOBAL PC1.2.1 0x00B4204C XB1.2.1 ? PC1.2 0x00BA344C PC1.1 0x00B0069C PC1.0 0x00AE69E4 XB1.0 ? `NiTArray<NiPointer<NiD3DTextureStage> >::SetAt'::`2'::$S1. Name src: inferred

// GLOBAL PC1.2.1 0x00B42048 XB1.2.1 ? PC1.2 0x00BA3448 PC1.1 0x00B00698 PC1.0 0x00AE69E0 XB1.0 ? `NiTArray<NiPointer<NiD3DTextureStage> >::SetAt'::`2'::null. Name src: inferred

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075F9D0 XB1.2.1 ? PC1.2 0x008988B0 PC1.1 0x006C43D0 PC1.0 0x006C4250 XB1.0 ?.
NiD3DRenderState* NiD3DPass::GetD3DRenderState()
{
    return ms_pkD3DRenderState;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0076C890 XB1.2.1 0x825C1B68 PC1.2 0x007BD6A0 PC1.1 0x006D1530 PC1.0 0x006D1530 XB1.0 ?.
template NiPointer<NiD3DPass>& NiPointer<NiD3DPass>::operator=(const NiPointer<NiD3DPass>&);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0075FFD0 XB1.2.1 0x825B2668 PC1.2 0x00898E50 PC1.1 0x006C49C0 PC1.0 0x006C48A0 XB1.0 ?.
void NiD3DPass::InitializePools()
{
    void* memory = FormHeap_Allocate(sizeof(NiTObjectPool<NiD3DPass>));
    ms_pkPassPool = memory ? new (memory) NiTObjectPool<NiD3DPass> : 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007603D0 XB1.2.1 0x825B2E80 PC1.2 0x00899250 PC1.1 0x006C4DB0 PC1.0 0x006C4C90 XB1.0 ?.
void NiD3DPass::ShutdownPools()
{
    delete ms_pkPassPool;
    ms_pkPassPool = NULL;
}

// FUNCTION PC1.2.1 0x0075FA70 XB1.2.1 ? PC1.2 0x007BD610 PC1.1 0x006C4470 PC1.0 0x006C42F0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00760170 XB1.2.1 0x825B2D10 PC1.2 0x00898FF0 PC1.1 0x006C4B60 PC1.0 0x006C4A40 XB1.0 ?.
template <>
NiTArray<NiPointer<NiD3DTextureStage> >::~NiTArray()
{
#ifdef VIBLIVION
    // Port fix: the #else body hand-codes the 4-byte new[] cookie; x64 uses 8, so freeing base - 4 corrupts the heap.
    delete[] m_pBase;
#else
    NiPointer<NiD3DTextureStage>* base = m_pBase;
    if (base)
    {
        SInt32 i = reinterpret_cast<SInt32*>(base)[-1];
        NiPointer<NiD3DTextureStage>* end = base + i;
        i -= 1;
        for (; i >= 0; --i)
        {
            --end;
            end->~NiPointer<NiD3DTextureStage>();
        }
        operator delete[](reinterpret_cast<UInt32*>(base) - 1);
    }
#endif
}

// FUNCTION PC1.2.1 0x007601C0 XB1.2.1 0x825B2D90 PC1.2 0x00899040 PC1.1 0x006C4BB0 PC1.0 0x006C4A90 XB1.0 ?.
template class NiTArray<NiPointer<NiD3DTextureStage > >;
