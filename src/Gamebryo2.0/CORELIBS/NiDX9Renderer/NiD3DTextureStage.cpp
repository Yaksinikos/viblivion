// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DTextureStage.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DGlobalConstantEntry.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStageGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPool.h"
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B42754 XB1.2.1 ? PC1.2 0x00BA3AD4 PC1.1 0x00B00D74 PC1.0 0x00AE70F4 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiD3DRenderer* NiD3DTextureStage::ms_pkD3DRenderer;
// GLOBAL PC1.2.1 0x00B42750 XB1.2.1 ? PC1.2 0x00BA3AD0 PC1.1 0x00B00D70 PC1.0 0x00AE70F0 XB1.0 ?. Name src: Gamebryo 2.3.0.1
D3DDevicePtr NiD3DTextureStage::ms_pkD3DDevice;
// GLOBAL PC1.2.1 0x00B42758 XB1.2.1 ? PC1.2 0x00BA3AD8 PC1.1 0x00B00D78 PC1.0 0x00AE70F8 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiD3DRenderState* NiD3DTextureStage::ms_pkD3DRenderState;
// GLOBAL PC1.2.1 0x00B4275C XB1.2.1 0x82A8466C PC1.2 0x00BA3ADC PC1.1 0x00B00D7C PC1.0 0x00AE70FC XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiTObjectPool<NiD3DTextureStage>* NiD3DTextureStage::ms_pkTextureStagePool;
// GLOBAL PC1.2.1 0x00B42760 XB1.2.1 ? PC1.2 0x00BA3AE0 PC1.1 0x00B00D80 PC1.0 0x00AE7100 XB1.0 ?. Name src: Gamebryo 2.3.0.1
D3DMATRIX NiD3DTextureStage::ms_kCalculatedTextureTransformation;

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00772060 XB1.2.1 0x825B25E0 PC1.2 0x008AAE40 PC1.1 0x006D6DE0 PC1.0 0x006D6E90 XB1.0 ?.
void NiD3DTextureStage::SetD3DRenderer(NiD3DRenderer* pkD3DRenderer)
{
    ms_pkD3DRenderer = pkD3DRenderer;
    if (ms_pkD3DRenderer)
    {
        rhi::Device* device = (rhi::Device*)pkD3DRenderer->m_pkD3DDevice;
        if (ms_pkD3DDevice)
            ((rhi::Device*)ms_pkD3DDevice)->Release();
        ms_pkD3DDevice = device;
        if (device)
            device->AddRef();
        ms_pkD3DRenderState = ms_pkD3DRenderer->m_pkD3DRenderState;
    }
    else
    {
        if (ms_pkD3DDevice)
            ((rhi::Device*)ms_pkD3DDevice)->Release();
        ms_pkD3DDevice = 0;
        ms_pkD3DRenderState = 0;
    }
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007720D0 XB1.2.1 ? PC1.2 0x008AAEB0 PC1.1 0x006D6E50 PC1.0 0x006D6F00 XB1.0 ?.
NiD3DTextureStage::NiD3DTextureStage() :
    m_uiStage(0), m_pkTexture(0), m_uiTextureFlags(0), m_uiTextureTransformFlags(TSTTF_IGNORE),
    m_pkGlobalEntry(0), m_bTextureTransform(false), m_bRendererOwned(false), m_uiRefCount(0),
    m_usObjTextureFlags(0)
{
    m_pkTextureStageGroup = 
        NiD3DTextureStageGroup::GetFreeTextureStageGroup();
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00772100 XB1.2.1 0x825CAAA8 PC1.2 0x008AAEE0 PC1.1 0x006D6E80 PC1.0 0x006D6F30 XB1.0 ?.
NiD3DTextureStage::~NiD3DTextureStage()
{
    if (m_pkGlobalEntry)
    {
        NiShaderFactory::ReleaseGlobalShaderConstant(
            m_pkGlobalEntry->GetKey());
    }
    NiD3DTextureStageGroup::ReleaseTextureStageGroup(m_pkTextureStageGroup);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007723C0 XB1.2.1 0x825CB920 PC1.2 0x008AB1A0 PC1.1 0x006D7140 PC1.0 0x006D71F0 XB1.0 ?.
void NiD3DTextureStage::InitializePools()
{
    void* memory = FormHeap_Allocate(sizeof(NiTObjectPool<NiD3DTextureStage>));
    ms_pkTextureStagePool = memory ? new (memory) NiTObjectPool<NiD3DTextureStage> : 0;
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00772500 XB1.2.1 0x825CBC90 PC1.2 0x008AB340 PC1.1 0x006D7280 PC1.0 0x006D7330 XB1.0 ?.
void NiD3DTextureStage::ShutdownPools()
{
    delete ms_pkTextureStagePool;
    ms_pkTextureStagePool = NULL;
}

// FUNCTION PC1.2.1 0x00772360 XB1.2.1 0x825CB7C8 PC1.2 0x008AB140 PC1.1 0x006D70F0 PC1.0 0x006D71A0 XB1.0 ?.
// Name src: Gamebryo 2.3.0.1. Locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00772430 XB1.2.1 0x825CBB68 PC1.2 0x008AB210 PC1.1 0x006D71B0 PC1.0 0x006D7260 XB1.0 ?.
// Name & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00772630 XB1.2.1 0x825CBE20 PC1.2 0x008AB470 PC1.1 0x006D73B0 PC1.0 0x006D7460 XB1.0 ?.
NiPointer<NiD3DTextureStage> NiD3DTextureStage::CreateNewStage()
{
    NiPointer<NiD3DTextureStage> spReturn = ms_pkTextureStagePool->GetFreeObject();
    spReturn->m_bRendererOwned = true;
    return spReturn;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00772560 XB1.2.1 0x825CBD70 PC1.2 0x008AB3A0 PC1.1 0x006D72E0 PC1.0 0x006D7390 XB1.0 ?.
void NiD3DTextureStage::DeleteThis()
{
    if (!m_bRendererOwned)
    {
        delete this;
        return;
    }
    m_pkTexture = 0;
    m_pkTextureStageGroup->RemoveAllStageStates();
    m_pkTextureStageGroup->RemoveAllSamplerStates();
    if (m_pkGlobalEntry)
        NiShaderFactory::ReleaseGlobalShaderConstant(m_pkGlobalEntry->GetKey());
    m_pkGlobalEntry = 0;
    m_uiStage = 0;
    m_uiTextureFlags = 0;
    m_uiTextureTransformFlags = 0;
    m_bTextureTransform = false;
    ms_pkTextureStagePool->ReleaseObject(this);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007715E0 XB1.2.1 0x825CAB40 PC1.2 0x008AA3C0 PC1.1 0x006D62C0 PC1.0 0x006D6370 XB1.0 ?.
void NiD3DTextureStage::SetClampMode(UInt32 eClamp)
{
    m_pkTextureStageGroup->SetSamplerState(D3DSAMP_ADDRESSU, NiD3DRenderer::GetD3DClampMode((NiTexturingProperty::ClampMode)eClamp).m_eU, false, false);
    m_pkTextureStageGroup->SetSamplerState(D3DSAMP_ADDRESSV, NiD3DRenderer::GetD3DClampMode((NiTexturingProperty::ClampMode)eClamp).m_eV, false, false);
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00771640 XB1.2.1 0x825CABC0 PC1.2 0x008AA420 PC1.1 0x006D6320 PC1.0 0x006D63D0 XB1.0 ?.
void NiD3DTextureStage::SetFilterMode(UInt32 eFilter)
{
    m_pkTextureStageGroup->SetSamplerState(D3DSAMP_MAGFILTER, NiD3DRenderer::GetD3DFilterMode((NiTexturingProperty::FilterMode)eFilter).m_eMag, false, false);
    m_pkTextureStageGroup->SetSamplerState(D3DSAMP_MINFILTER, NiD3DRenderer::GetD3DFilterMode((NiTexturingProperty::FilterMode)eFilter).m_eMin, false, false);
    m_pkTextureStageGroup->SetSamplerState(D3DSAMP_MIPFILTER, NiD3DRenderer::GetD3DFilterMode((NiTexturingProperty::FilterMode)eFilter).m_eMip, false, false);
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007716E0 XB1.2.1 ? PC1.2 0x008AA4C0 PC1.1 0x006D63A0 PC1.0 0x006D6450 XB1.0 ?.
void NiD3DTextureStage::ModifyClampMode(bool bNonPow2)
{
    if (bNonPow2 && (ms_pkD3DRenderer->GetFlags() & 8) == 0 &&
        (ms_pkD3DRenderer->GetFlags() & 4))
    {
        ms_pkD3DRenderState->SetSamplerState(m_uiStage, D3DSAMP_ADDRESSU, 3, false);
        ms_pkD3DRenderState->SetSamplerState(m_uiStage, D3DSAMP_ADDRESSV, 3, false);
        for (UInt32 i = 0; i < 8; i++)
        {
            ms_pkD3DRenderState->SetRenderState(
                (D3DRENDERSTATETYPE)(D3DRS_WRAP0 + i), 0);
            ms_pkD3DRenderState->SetRenderState(
                (D3DRENDERSTATETYPE)(D3DRS_WRAP8 + i), 0);
        }
    }
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00771790 XB1.2.1 ? PC1.2 0x008AA570 PC1.1 0x006D6430 PC1.0 0x006D64E0 XB1.0 ?.
void NiD3DTextureStage::DisableStage(UInt32 uiStage)
{
#ifdef VIBLIVION
    // Later stages are nearly always disabled already: call the setters only on a change.
    NiD3DRenderState* rs = ms_pkD3DRenderState;
    for (; uiStage < NiD3DPass::ms_uiMaxTextureBlendStages; uiStage++)
    {
        if (!rs->QTextureIs(uiStage, 0))
            rs->SetTexture(uiStage, 0);
        if (!rs->QStageStateIs(uiStage, D3DTSS_COLOROP, D3DTOP_DISABLE))
            rs->SetTextureStageState(uiStage, D3DTSS_COLOROP, D3DTOP_DISABLE);
        if (!rs->QStageStateIs(uiStage, D3DTSS_ALPHAOP, D3DTOP_DISABLE))
            rs->SetTextureStageState(uiStage, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
        if (!rs->QStageStateIs(uiStage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE))
            rs->SetTextureStageState(uiStage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
    }
    for (; uiStage < NiD3DPass::ms_uiMaxSamplers; uiStage++)
        if (!rs->QTextureIs(uiStage, 0))
            rs->SetTexture(uiStage, 0);
#else
    while (uiStage < NiD3DPass::ms_uiMaxTextureBlendStages)
    {
        ms_pkD3DRenderState->SetTexture(uiStage, 0);
        ms_pkD3DRenderState->SetTextureStageState(uiStage, D3DTSS_COLOROP, 
            D3DTOP_DISABLE);
        ms_pkD3DRenderState->SetTextureStageState(uiStage, D3DTSS_ALPHAOP, 
            D3DTOP_DISABLE);
        ms_pkD3DRenderState->SetTextureStageState(uiStage, 
            D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
        uiStage++;
    }

    while (uiStage < NiD3DPass::ms_uiMaxSamplers)
    {
        ms_pkD3DRenderState->SetTexture(uiStage, 0);
        uiStage++;
    }
#endif
}

// Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x00772150 XB1.2.1 ? PC1.2 0x008AAF30 PC1.1 0x006D6ED0 PC1.0 0x006D6F80 XB1.0 ?.
void NiD3DTextureStage::ApplyTextureTransform()
{
    // now, set up the texture coordinate transforms if coordinate
    // transforms are enabled
    if (!m_bTextureTransform)
    {
#ifdef VIBLIVION
        if (ms_pkD3DRenderState->QStageStateIs(m_uiStage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE))
            return;
#endif
        ms_pkD3DRenderState->SetTextureStageState(m_uiStage,
            D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
        return;
    }

    switch (m_uiTextureTransformFlags & TSTTF_SOURCE_MASK)
    {
    case TSTTF_IGNORE:
        {
            // warning - the following assumes that _TEXTUREX are
            // contiguous
#if !defined(_XENON)
            ms_pkD3DDevice->SetTransform(
                (D3DTRANSFORMSTATETYPE)(D3DTS_TEXTURE0 + m_uiStage),
                &m_kTextureTransformation);
#endif  //#if !defined(_XENON)
        }
        break;
    case TSTTF_GLOBAL:
        {
            if ((m_uiTextureTransformFlags & ~TSTTF_SOURCE_MASK) == 0)
            {
                // Set it directly
                assert(m_pkGlobalEntry);
#if !defined(_XENON)
                ms_pkD3DDevice->SetTransform(
                    (D3DTRANSFORMSTATETYPE)(D3DTS_TEXTURE0 + m_uiStage),
                    (CONST D3DMATRIX*)m_pkGlobalEntry->GetDataSource());
#endif  //#if !defined(_XENON)
            }
            else
            {
                unsigned int uiCalculationMethod =
                    m_uiTextureTransformFlags & ~TSTTF_SOURCE_MASK;
                D3DMATRIX* pkD3DMatSource =
                    (D3DMATRIX*)m_pkGlobalEntry->GetDataSource();

                if (CalculateTransformationMatrix(uiCalculationMethod,
                    pkD3DMatSource))
                {
#if !defined(_XENON)
                    ms_pkD3DDevice->SetTransform(
                        (D3DTRANSFORMSTATETYPE)(D3DTS_TEXTURE0 + m_uiStage),
                        &ms_kCalculatedTextureTransformation);
#endif  //#if !defined(_XENON)
                }
            }
        }
        break;
    case TSTTF_CONSTANT:
        {
            if ((m_uiTextureTransformFlags & ~TSTTF_SOURCE_MASK) == 0)
            {
                // Set it directly
                assert(m_pkGlobalEntry);
#if !defined(_XENON)
                ms_pkD3DDevice->SetTransform(
                    (D3DTRANSFORMSTATETYPE)(D3DTS_TEXTURE0 + m_uiStage),
                    &m_kTextureTransformation);
#endif  //#if !defined(_XENON)
            }
            else
            {
                unsigned int uiCalculationMethod =
                    m_uiTextureTransformFlags & ~TSTTF_SOURCE_MASK;
                D3DMATRIX* pkD3DMatSource = &m_kTextureTransformation;

                if (CalculateTransformationMatrix(uiCalculationMethod,
                    pkD3DMatSource))
                {
#if !defined(_XENON)
                    ms_pkD3DDevice->SetTransform(
                        (D3DTRANSFORMSTATETYPE)(D3DTS_TEXTURE0 + m_uiStage),
                        &ms_kCalculatedTextureTransformation);
#endif  //#if !defined(_XENON)
                }
            }
        }
        break;
    }
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiD3DTextureStage::GetTexCoordIndex() const
{
    unsigned int uiValue = 0;
    bool bSave = false;
    if (m_pkTextureStageGroup->GetStageState(D3DTSS_TEXCOORDINDEX, uiValue, bSave))
    {
        return uiValue;
    }
    return m_uiStage;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007721E0 XB1.2.1 ? PC1.2 0x008AAFC0 PC1.1 0x006D6F60 PC1.0 0x006D7010 XB1.0 ?.
void NiD3DTextureStage::ApplyTexture()
{
#ifdef VIBLIVION
    const UInt32 uiTexCoord = GetTexCoordIndex();
    if (!ms_pkD3DRenderState->QStageStateIs(m_uiStage, D3DTSS_TEXCOORDINDEX, uiTexCoord))
        ms_pkD3DRenderState->SetTextureStageState(m_uiStage, D3DTSS_TEXCOORDINDEX, uiTexCoord, false);
#else
    ms_pkD3DRenderState->SetTextureStageState(m_uiStage, D3DTSS_TEXCOORDINDEX,
        GetTexCoordIndex(), false);
#endif
    D3DBaseTexturePtr pkD3DTexture = 0;
    bool mipmap;
    bool bNonPow2;

    if (m_pkTexture)
    {
        bool bChanged;
        pkD3DTexture = ms_pkD3DRenderer->m_pkTextureManager->PrepareTextureForRendering(
            m_pkTexture, &bChanged, &mipmap, &bNonPow2);
    }

#ifdef VIBLIVION
    if (!ms_pkD3DRenderState->QTextureIs(m_uiStage, pkD3DTexture))
        ms_pkD3DRenderState->SetTexture(m_uiStage, pkD3DTexture);
#else
    ms_pkD3DRenderState->SetTexture(m_uiStage, pkD3DTexture);
#endif
    if (pkD3DTexture)
    {
        if (!mipmap)
            ms_pkD3DRenderState->SetSamplerState(m_uiStage, D3DSAMP_MIPFILTER, 0, false);
        ModifyClampMode(bNonPow2);
        ApplyTextureTransform();
    }
}

#ifdef VIBLIVION
bool NiD3DTextureStage::BoundIsCurrent()
{
    if (!m_pkTexture)
        return ms_pkD3DRenderState->QTextureIs(m_uiStage, 0);
    bool bChanged, bMipmap, bNonPow2;
    D3DBaseTexturePtr pkD3DTexture =
        ms_pkD3DRenderer->m_pkTextureManager->PrepareTextureForRendering(m_pkTexture, &bChanged, &bMipmap, &bNonPow2);
    return pkD3DTexture && ms_pkD3DRenderState->QTextureIs(m_uiStage, pkD3DTexture);
}
#endif

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00772400 XB1.2.1 0x825CBD10 PC1.2 0x008AB1E0 PC1.1 0x006D7180 PC1.0 0x006D7230 XB1.0 ?.
bool NiD3DTextureStage::ConfigureStage()
{
    if (m_pkTextureStageGroup->SetTextureStage(m_uiStage) != NISHADERERR_OK)
        return false;
    // Set the texture for the stage. We do this AFTER the confuration of
    // the stage as it can override the texture coordinate index setting.
    ApplyTexture();

    return true;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00771830 XB1.2.1 ? PC1.2 0x008AA610 PC1.1 0x006D64C0 PC1.0 0x006D6570 XB1.0 ?.
bool NiD3DTextureStage::CalculateTransformationMatrix(UInt32 uiCalculationMethod, const D3DMATRIX* pkD3DMatSource)
{
    bool bResult = true;

    // All of these functions will set the matrix to be used in
    // ms_kCalculatedTextureTransformation.

    switch (uiCalculationMethod)
    {
    case TSTTF_NI_WORLD_PARALLEL:
        {
            // We need to ensure that:
            //     D3DTSS_TEXCOORDINDEX = D3DTSS_TCI_CAMERASPACEPOSITION
            // and
            //     D3DTSS_TEXTURETRANSFORMFLAGS = D3DTTFF_COUNT2

            // kMat._14, kMat._24, kMat._34 and kMat._44 are always 0.0  

            // cam matrix = kWorldMat * m_invView
            const D3DMATRIX& kD3DInvView = ms_pkD3DRenderer->GetInvView();

            ms_kCalculatedTextureTransformation._11 = 
                pkD3DMatSource->_11 * kD3DInvView._11 +  
                pkD3DMatSource->_21 * kD3DInvView._12 +  
                pkD3DMatSource->_31 * kD3DInvView._13; 
            ms_kCalculatedTextureTransformation._21 = 
                pkD3DMatSource->_11 * kD3DInvView._21 +  
                pkD3DMatSource->_21 * kD3DInvView._22 +  
                pkD3DMatSource->_31 * kD3DInvView._23; 
            ms_kCalculatedTextureTransformation._31 = 
                pkD3DMatSource->_11 * kD3DInvView._31 +  
                pkD3DMatSource->_21 * kD3DInvView._32 +  
                pkD3DMatSource->_31 * kD3DInvView._33; 

            ms_kCalculatedTextureTransformation._12 = 
                pkD3DMatSource->_12 * kD3DInvView._11 +  
                pkD3DMatSource->_22 * kD3DInvView._12 +  
                pkD3DMatSource->_32 * kD3DInvView._13; 
            ms_kCalculatedTextureTransformation._22 = 
                pkD3DMatSource->_12 * kD3DInvView._21 +  
                pkD3DMatSource->_22 * kD3DInvView._22 +  
                pkD3DMatSource->_32 * kD3DInvView._23; 
            ms_kCalculatedTextureTransformation._32 = 
                pkD3DMatSource->_12 * kD3DInvView._31 +  
                pkD3DMatSource->_22 * kD3DInvView._32 +  
                pkD3DMatSource->_32 * kD3DInvView._33; 

            ms_kCalculatedTextureTransformation._13 = 
                pkD3DMatSource->_13 * kD3DInvView._11 +  
                pkD3DMatSource->_23 * kD3DInvView._12 +  
                pkD3DMatSource->_33 * kD3DInvView._13; 
            ms_kCalculatedTextureTransformation._23 = 
                pkD3DMatSource->_13 * kD3DInvView._21 +  
                pkD3DMatSource->_23 * kD3DInvView._22 +  
                pkD3DMatSource->_33 * kD3DInvView._23; 
            ms_kCalculatedTextureTransformation._33 = 
                pkD3DMatSource->_13 * kD3DInvView._31 +  
                pkD3DMatSource->_23 * kD3DInvView._32 +  
                pkD3DMatSource->_33 * kD3DInvView._33; 

            // cam trans = kWorldMat * pkInvViewTrans + kWorldTrans
            ms_kCalculatedTextureTransformation._41 = 
                pkD3DMatSource->_11 * kD3DInvView._41 +  
                pkD3DMatSource->_21 * kD3DInvView._42 +  
                pkD3DMatSource->_31 * kD3DInvView._43 + pkD3DMatSource->_41; 
            ms_kCalculatedTextureTransformation._42 = 
                pkD3DMatSource->_12 * kD3DInvView._41 +  
                pkD3DMatSource->_22 * kD3DInvView._42 +  
                pkD3DMatSource->_32 * kD3DInvView._43 + pkD3DMatSource->_42; 
            ms_kCalculatedTextureTransformation._43 = 
                pkD3DMatSource->_13 * kD3DInvView._41 +  
                pkD3DMatSource->_23 * kD3DInvView._42 +  
                pkD3DMatSource->_33 * kD3DInvView._43 + pkD3DMatSource->_43; 

            ms_kCalculatedTextureTransformation._14 = 0.0f;
            ms_kCalculatedTextureTransformation._24 = 0.0f;
            ms_kCalculatedTextureTransformation._34 = 0.0f;
            ms_kCalculatedTextureTransformation._44 = 0.0f;
        }
        break;
    case TSTTF_NI_WORLD_PERSPECTIVE:
        {
            // We need to ensure that:
            //     D3DTSS_TEXCOORDINDEX = D3DTSS_TCI_CAMERASPACEPOSITION
            // and
            //     D3DTSS_TEXTURETRANSFORMFLAGS = D3DTTFF_COUNTn

            // kMat._14, kMat._24, kMat._34 and kMat._44 are always 0.0  

            // cam matrix = kWorldMat * kInvMat
            const D3DMATRIX& kD3DInvView = ms_pkD3DRenderer->GetInvView();

            ms_kCalculatedTextureTransformation._11 = 
                pkD3DMatSource->_11 * kD3DInvView._11 +  
                pkD3DMatSource->_21 * kD3DInvView._12 +  
                pkD3DMatSource->_31 * kD3DInvView._13; 
            ms_kCalculatedTextureTransformation._21 = 
                pkD3DMatSource->_11 * kD3DInvView._21 +  
                pkD3DMatSource->_21 * kD3DInvView._22 +  
                pkD3DMatSource->_31 * kD3DInvView._23; 
            ms_kCalculatedTextureTransformation._31 = 
                pkD3DMatSource->_11 * kD3DInvView._31 +  
                pkD3DMatSource->_21 * kD3DInvView._32 +  
                pkD3DMatSource->_31 * kD3DInvView._33; 

            ms_kCalculatedTextureTransformation._12 = 
                pkD3DMatSource->_12 * kD3DInvView._11 +  
                pkD3DMatSource->_22 * kD3DInvView._12 +  
                pkD3DMatSource->_32 * kD3DInvView._13; 
            ms_kCalculatedTextureTransformation._22 = 
                pkD3DMatSource->_12 * kD3DInvView._21 +  
                pkD3DMatSource->_22 * kD3DInvView._22 +  
                pkD3DMatSource->_32 * kD3DInvView._23; 
            ms_kCalculatedTextureTransformation._32 = 
                pkD3DMatSource->_12 * kD3DInvView._31 +  
                pkD3DMatSource->_22 * kD3DInvView._32 +  
                pkD3DMatSource->_32 * kD3DInvView._33; 

            ms_kCalculatedTextureTransformation._13 = 
                pkD3DMatSource->_13 * kD3DInvView._11 +  
                pkD3DMatSource->_23 * kD3DInvView._12 +  
                pkD3DMatSource->_33 * kD3DInvView._13; 
            ms_kCalculatedTextureTransformation._23 = 
                pkD3DMatSource->_13 * kD3DInvView._21 +  
                pkD3DMatSource->_23 * kD3DInvView._22 +  
                pkD3DMatSource->_33 * kD3DInvView._23; 
            ms_kCalculatedTextureTransformation._33 = 
                pkD3DMatSource->_13 * kD3DInvView._31 +  
                pkD3DMatSource->_23 * kD3DInvView._32 +  
                pkD3DMatSource->_33 * kD3DInvView._33; 

            // cam trans = kWorldMat * pkInvViewTrans + kWorldTrans
            ms_kCalculatedTextureTransformation._41 = 
                pkD3DMatSource->_11 * kD3DInvView._41 +  
                pkD3DMatSource->_21 * kD3DInvView._42 +  
                pkD3DMatSource->_31 * kD3DInvView._43 + pkD3DMatSource->_41; 
            ms_kCalculatedTextureTransformation._42 = 
                pkD3DMatSource->_12 * kD3DInvView._41 +  
                pkD3DMatSource->_22 * kD3DInvView._42 +  
                pkD3DMatSource->_32 * kD3DInvView._43 + pkD3DMatSource->_42; 
            ms_kCalculatedTextureTransformation._43 = 
                pkD3DMatSource->_13 * kD3DInvView._41 +  
                pkD3DMatSource->_23 * kD3DInvView._42 +  
                pkD3DMatSource->_33 * kD3DInvView._43 + pkD3DMatSource->_43; 

            ms_kCalculatedTextureTransformation._14 = 0.0f;
            ms_kCalculatedTextureTransformation._24 = 0.0f;
            ms_kCalculatedTextureTransformation._34 = 0.0f;
            ms_kCalculatedTextureTransformation._44 = 0.0f;
        }
        break;
    case TSTTF_NI_WORLD_SPHERE_MAP:
        {
            // We need to ensure that:
            //     D3DTSS_TEXCOORDINDEX = 
            //         D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR
            // and
            //     D3DTSS_TEXTURETRANSFORMFLAGS = D3DTTFF_COUNT2

            // kMat._14, kMat._24, kMat._34 and kMat._44 are always 0.0  

            // cam matrix = kWorldMat * kInvMat
            // D3DMatrices are transposed with respect to NiMatrix3.
            const D3DMATRIX& kD3DInvView = ms_pkD3DRenderer->GetInvView();

            ms_kCalculatedTextureTransformation._11 = 
                pkD3DMatSource->_11 * kD3DInvView._11 +  
                pkD3DMatSource->_21 * kD3DInvView._12 +  
                pkD3DMatSource->_31 * kD3DInvView._13; 
            ms_kCalculatedTextureTransformation._21 = 
                pkD3DMatSource->_11 * kD3DInvView._21 +  
                pkD3DMatSource->_21 * kD3DInvView._22 +  
                pkD3DMatSource->_31 * kD3DInvView._23; 
            ms_kCalculatedTextureTransformation._31 = 
                pkD3DMatSource->_11 * kD3DInvView._31 +  
                pkD3DMatSource->_21 * kD3DInvView._32 +  
                pkD3DMatSource->_31 * kD3DInvView._33; 

            ms_kCalculatedTextureTransformation._12 = 
                pkD3DMatSource->_12 * kD3DInvView._11 +  
                pkD3DMatSource->_22 * kD3DInvView._12 +  
                pkD3DMatSource->_32 * kD3DInvView._13; 
            ms_kCalculatedTextureTransformation._22 = 
                pkD3DMatSource->_12 * kD3DInvView._21 +  
                pkD3DMatSource->_22 * kD3DInvView._22 +  
                pkD3DMatSource->_32 * kD3DInvView._23; 
            ms_kCalculatedTextureTransformation._32 = 
                pkD3DMatSource->_12 * kD3DInvView._31 +  
                pkD3DMatSource->_22 * kD3DInvView._32 +  
                pkD3DMatSource->_32 * kD3DInvView._33; 

            ms_kCalculatedTextureTransformation._13 = 
                pkD3DMatSource->_13 * kD3DInvView._11 +  
                pkD3DMatSource->_23 * kD3DInvView._12 +  
                pkD3DMatSource->_33 * kD3DInvView._13; 
            ms_kCalculatedTextureTransformation._23 = 
                pkD3DMatSource->_13 * kD3DInvView._21 +  
                pkD3DMatSource->_23 * kD3DInvView._22 +  
                pkD3DMatSource->_33 * kD3DInvView._23; 
            ms_kCalculatedTextureTransformation._33 = 
                pkD3DMatSource->_13 * kD3DInvView._31 +  
                pkD3DMatSource->_23 * kD3DInvView._32 +  
                pkD3DMatSource->_33 * kD3DInvView._33; 

            // cam trans is used directly
            ms_kCalculatedTextureTransformation._41 = pkD3DMatSource->_41;
            ms_kCalculatedTextureTransformation._42 = pkD3DMatSource->_42;
            ms_kCalculatedTextureTransformation._43 = pkD3DMatSource->_43;

            ms_kCalculatedTextureTransformation._14 = 0.0f;
            ms_kCalculatedTextureTransformation._24 = 0.0f;
            ms_kCalculatedTextureTransformation._34 = 0.0f;
            ms_kCalculatedTextureTransformation._44 = 0.0f;
        }
        break;
    case TSTTF_NI_CAMERA_SPHERE_MAP:
        {
            // We need to ensure that:
            //     D3DTSS_TEXCOORDINDEX = 
            //         D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR
            // and
            //     D3DTSS_TEXTURETRANSFORMFLAGS = D3DTTFF_COUNT2

            // This is always the same matrix in camera space
            memset((void*)&ms_kCalculatedTextureTransformation, 0, 
                sizeof(ms_kCalculatedTextureTransformation));

            ms_kCalculatedTextureTransformation._22 = 0.5f;
            ms_kCalculatedTextureTransformation._31 = 0.5f;
            
            ms_kCalculatedTextureTransformation._41 = 0.5f;
            ms_kCalculatedTextureTransformation._42 = 0.5f;
        }
        break;
    case TSTTF_NI_SPECULAR_CUBE_MAP:
        {
            // We need to ensure that:
            //     D3DTSS_TEXCOORDINDEX = 
            //         D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR
            // and
            //     D3DTSS_TEXTURETRANSFORMFLAGS = D3DTTFF_COUNT3

            // kMat._14, kMat._24, kMat._34 and kMat._44 are always 0.0  

            // cam matrix = kWorldMat * kInvMat
            // D3DMatrices are transposed with respect to NiMatrix3.
            const D3DMATRIX& kD3DInvView = ms_pkD3DRenderer->GetInvView();

            ms_kCalculatedTextureTransformation._11 = 
                pkD3DMatSource->_11 * kD3DInvView._11 +  
                pkD3DMatSource->_21 * kD3DInvView._12 +  
                pkD3DMatSource->_31 * kD3DInvView._13; 
            ms_kCalculatedTextureTransformation._21 = 
                pkD3DMatSource->_11 * kD3DInvView._21 +  
                pkD3DMatSource->_21 * kD3DInvView._22 +  
                pkD3DMatSource->_31 * kD3DInvView._23; 
            ms_kCalculatedTextureTransformation._31 = 
                pkD3DMatSource->_11 * kD3DInvView._31 +  
                pkD3DMatSource->_21 * kD3DInvView._32 +  
                pkD3DMatSource->_31 * kD3DInvView._33; 

            ms_kCalculatedTextureTransformation._12 = 
                pkD3DMatSource->_12 * kD3DInvView._11 +  
                pkD3DMatSource->_22 * kD3DInvView._12 +  
                pkD3DMatSource->_32 * kD3DInvView._13; 
            ms_kCalculatedTextureTransformation._22 = 
                pkD3DMatSource->_12 * kD3DInvView._21 +  
                pkD3DMatSource->_22 * kD3DInvView._22 +  
                pkD3DMatSource->_32 * kD3DInvView._23; 
            ms_kCalculatedTextureTransformation._32 = 
                pkD3DMatSource->_12 * kD3DInvView._31 +  
                pkD3DMatSource->_22 * kD3DInvView._32 +  
                pkD3DMatSource->_32 * kD3DInvView._33; 

            ms_kCalculatedTextureTransformation._13 = 
                pkD3DMatSource->_13 * kD3DInvView._11 +  
                pkD3DMatSource->_23 * kD3DInvView._12 +  
                pkD3DMatSource->_33 * kD3DInvView._13; 
            ms_kCalculatedTextureTransformation._23 = 
                pkD3DMatSource->_13 * kD3DInvView._21 +  
                pkD3DMatSource->_23 * kD3DInvView._22 +  
                pkD3DMatSource->_33 * kD3DInvView._23; 
            ms_kCalculatedTextureTransformation._33 = 
                pkD3DMatSource->_13 * kD3DInvView._31 +  
                pkD3DMatSource->_23 * kD3DInvView._32 +  
                pkD3DMatSource->_33 * kD3DInvView._33; 

            // cam trans is used directly
            ms_kCalculatedTextureTransformation._41 = pkD3DMatSource->_41; 
            ms_kCalculatedTextureTransformation._42 = pkD3DMatSource->_42; 
            ms_kCalculatedTextureTransformation._43 = pkD3DMatSource->_43; 

            ms_kCalculatedTextureTransformation._14 = 0.0f;
            ms_kCalculatedTextureTransformation._24 = 0.0f;
            ms_kCalculatedTextureTransformation._34 = 0.0f;
            ms_kCalculatedTextureTransformation._44 = 0.0f;
        }
        break;
    case TSTTF_NI_DIFFUSE_CUBE_MAP:
        {
            // We need to ensure that:
            //     D3DTSS_TEXCOORDINDEX = D3DTSS_TCI_CAMERASPACENORMAL
            // and
            //     D3DTSS_TEXTURETRANSFORMFLAGS = D3DTTFF_COUNT3

            // kMat._14, kMat._24, kMat._34 and kMat._44 are always 0.0  

            // cam matrix = kWorldMat * kInvMat
            // D3DMatrices are transposed with respect to NiMatrix3.
            const D3DMATRIX& kD3DInvView = ms_pkD3DRenderer->GetInvView();

            ms_kCalculatedTextureTransformation._11 = 
                pkD3DMatSource->_11 * kD3DInvView._11 +  
                pkD3DMatSource->_21 * kD3DInvView._12 +  
                pkD3DMatSource->_31 * kD3DInvView._13; 
            ms_kCalculatedTextureTransformation._21 = 
                pkD3DMatSource->_11 * kD3DInvView._21 +  
                pkD3DMatSource->_21 * kD3DInvView._22 +  
                pkD3DMatSource->_31 * kD3DInvView._23; 
            ms_kCalculatedTextureTransformation._31 = 
                pkD3DMatSource->_11 * kD3DInvView._31 +  
                pkD3DMatSource->_21 * kD3DInvView._32 +  
                pkD3DMatSource->_31 * kD3DInvView._33; 

            ms_kCalculatedTextureTransformation._12 = 
                pkD3DMatSource->_12 * kD3DInvView._11 +  
                pkD3DMatSource->_22 * kD3DInvView._12 +  
                pkD3DMatSource->_32 * kD3DInvView._13; 
            ms_kCalculatedTextureTransformation._22 = 
                pkD3DMatSource->_12 * kD3DInvView._21 +  
                pkD3DMatSource->_22 * kD3DInvView._22 +  
                pkD3DMatSource->_32 * kD3DInvView._23; 
            ms_kCalculatedTextureTransformation._32 = 
                pkD3DMatSource->_12 * kD3DInvView._31 +  
                pkD3DMatSource->_22 * kD3DInvView._32 +  
                pkD3DMatSource->_32 * kD3DInvView._33; 

            ms_kCalculatedTextureTransformation._13 = 
                pkD3DMatSource->_13 * kD3DInvView._11 +  
                pkD3DMatSource->_23 * kD3DInvView._12 +  
                pkD3DMatSource->_33 * kD3DInvView._13; 
            ms_kCalculatedTextureTransformation._23 = 
                pkD3DMatSource->_13 * kD3DInvView._21 +  
                pkD3DMatSource->_23 * kD3DInvView._22 +  
                pkD3DMatSource->_33 * kD3DInvView._23; 
            ms_kCalculatedTextureTransformation._33 = 
                pkD3DMatSource->_13 * kD3DInvView._31 +  
                pkD3DMatSource->_23 * kD3DInvView._32 +  
                pkD3DMatSource->_33 * kD3DInvView._33; 

            // cam trans is used directly
            ms_kCalculatedTextureTransformation._41 = pkD3DMatSource->_41; 
            ms_kCalculatedTextureTransformation._42 = pkD3DMatSource->_42; 
            ms_kCalculatedTextureTransformation._43 = pkD3DMatSource->_43; 

            ms_kCalculatedTextureTransformation._14 = 0.0f;
            ms_kCalculatedTextureTransformation._24 = 0.0f;
            ms_kCalculatedTextureTransformation._34 = 0.0f;
            ms_kCalculatedTextureTransformation._44 = 0.0f;
        }
        break;
    default:
        bResult = false;
        break;
    }
    
    return bResult;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0075FAE0 XB1.2.1 0x825B2550 PC1.2 0x007BD670 PC1.1 0x006C44B0 PC1.0 0x006C4330 XB1.0 ?.
template NiPointer<NiD3DTextureStage>& NiPointer<NiD3DTextureStage>::operator=(const NiPointer<NiD3DTextureStage>&);

// FUNCTION PC1.2.1 0x00772040 XB1.2.1 0x825CAA58 PC1.2 0x008AAE20 PC1.1 0x006D6DC0 PC1.0 0x006D6E70 XB1.0 ?.

// FUNCTION PC1.2.1 0x007722B0 XB1.2.1 0x825CB6B8 PC1.2 0x008AB090 PC1.1 0x006D7030 PC1.0 0x006D70E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x007724D0 XB1.2.1 0x825CBC38 PC1.2 0x008AB310 PC1.1 0x006D7250 PC1.0 0x006D7300 XB1.0 ?.
