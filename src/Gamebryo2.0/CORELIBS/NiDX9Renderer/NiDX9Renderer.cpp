// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9Renderer.cpp).
#include <assert.h>
#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiMain/WorldSnap.h"
#endif
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderInterface.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DGeometryGroupManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtility.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX92DBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9IBManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9LightManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9RendererSDM.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9RenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9VBManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDynamicGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiUnsharedGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticles.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticlesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Misc/MoviePlayer.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/DirectX9/D3D9Device.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "Types.h"
#include <windows.h>
#include "TESShared/ThreadSafeStructures.h"
// Explicit specialization defined below (declared before first use).
template <>
NiD3DShaderInterface* NiTPointerListBase<NiTPointerAllocator<UInt32>, NiD3DShaderInterface*>::Remove(
    NiD3DShaderInterface* const& element);
struct HWND__;

// GLOBAL PC1.2.1 0x00B42154 XB1.2.1 ? PC1.2 0x00BA3554 PC1.1 0x00B007B0 PC1.0 0x00AE6AF8 XB1.0 ?. Name src: Gamebryo 2.3.0.1
rhi::Instance* g_pkD3D9;
// GLOBAL PC1.2.1 0x00B42070 XB1.2.1 ? PC1.2 0x00BA3470 PC1.1 0x00B006C0 PC1.0 0x00AE6A08 XB1.0 ?. Name src: Gamebryo 2.3.0.1
UInt8 g_aucD3DFormatSize[0x76];

namespace
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline bool IsLight(NiDynamicEffect* effect)
    {
        const NiRTTI* rtti = effect->GetRTTI();
        while (rtti)
        {
            if (rtti == &NiLight::ms_RTTI)
                return true;
            rtti = rtti->GetBaseRTTI();
        }
        return false;
    }
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0040C1B0 XB1.2.1 ? PC1.2 0x0040C180 PC1.1 0x004084F0 PC1.0 0x00408620 XB1.0 ?.
unsigned int NiDX9Renderer::AddResetNotificationFunc(
    RESETNOTIFYFUNC pfnNotify, void* pvData)
{
    unsigned int uiReturn = m_kResetNotifyFuncs.Add(pfnNotify);
    m_kResetNotifyFuncData.SetAtGrow(uiReturn, pvData);

    return uiReturn;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0040C280 XB1.2.1 ? PC1.2 0x0040C250 PC1.1 0x00408560 PC1.0 0x00408690 XB1.0 ?.
UInt32 NiDX9Renderer::AddLostDeviceNotificationFunc(NiDX9NotifyFunction pfnNotify, void* pvData)
{
    unsigned int uiReturn = m_kLostDeviceNotifyFuncs.Add(pfnNotify);
    m_kLostDeviceNotifyFuncData.SetAtGrow(uiReturn, pvData);

    return uiReturn;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076B310 XB1.2.1 ? PC1.2 0x008A4230 PC1.1 0x006D0060 PC1.0 0x006D0030 XB1.0 ?.
void NiDX9Renderer::Do_BatchRenderShape(NiTriShape* pkTriShape)
{
    AddToBatch(pkTriShape);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 F0x0076B310 XB1.2.1 ? PC1.2 F0x008A4230 PC1.1 F0x006D0060 PC1.0 F0x006D0030 XB1.0 ?.
void NiDX9Renderer::Do_BatchRenderStrips(NiTriStrips* pkTriShape)
{
    AddToBatch(pkTriShape);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00769F20 XB1.2.1 ? PC1.2 0x008A2E40 PC1.1 0x006CEC50 PC1.0 0x006CEC20 XB1.0 ?.
UInt32 NiDX9Renderer::GetFlags() const { return m_uiRendFlags; }
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00769F70 XB1.2.1 ? PC1.2 0x008A2E90 PC1.1 0x006CECA0 PC1.0 0x006CEC70 XB1.0 ?.
void NiDX9Renderer::SetDepthClear(float fZClear)
{
    m_fZClear = fZClear;
}
// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00769F80 XB1.2.1 ? PC1.2 0x008A2EA0 PC1.1 0x006CECB0 PC1.0 0x006CEC80 XB1.0 ?.
float NiDX9Renderer::GetDepthClear() const { return m_fZClear; }
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0076A170 XB1.2.1 ? PC1.2 0x008A3090 PC1.1 0x006CEE10 PC1.0 0x006CEDE0 XB1.0 ?.
void NiDX9Renderer::SetStencilClear(UInt32 uiClear)
{
    m_uiStencilClear = uiClear;
}
// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076A180 XB1.2.1 ? PC1.2 0x008A30A0 PC1.1 0x006CEE20 PC1.0 0x006CEDF0 XB1.0 ?.
UInt32 NiDX9Renderer::GetStencilClear() const { return m_uiStencilClear; }
// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00762590 XB1.2.1 ? PC1.2 0x0089B490 PC1.1 0x006C71D0 PC1.0 0x006C70B0 XB1.0 ?.
NiRenderTargetGroup* NiDX9Renderer::GetDefaultRenderTargetGroup() const
{
    return m_spDefaultRenderTargetGroup;
}
// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00769F60 XB1.2.1 ? PC1.2 0x008A2E80 PC1.1 0x006CEC90 PC1.0 0x006CEC60 XB1.0 ?.
NiRenderTargetGroup* NiDX9Renderer::GetCurrentRenderTargetGroup()
{
    return m_pkCurrRenderTargetGroup;
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00769F10 XB1.2.1 ? PC1.2 0x008A2E30 PC1.1 0x006CEC40 PC1.0 0x006CEC10 XB1.0 ?.
bool NiDX9Renderer::GetWidescreen() { return m_bWidescreen; }
// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00762570 XB1.2.1 ? PC1.2 0x0089B470 PC1.1 0x006C71B0 PC1.0 0x006C7090 XB1.0 ?.
UInt32 NiDX9Renderer::GetMaxBuffersPerRenderTargetGroup() const
{
    return m_uiMaxNumRenderTargets;
}
// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00762580 XB1.2.1 ? PC1.2 0x0089B480 PC1.1 0x006C71C0 PC1.0 0x006C70A0 XB1.0 ?.
bool NiDX9Renderer::GetIndependentBufferBitDepths() const
{
    return m_bIndependentBitDepths;
}

// Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (m_spDefaultRenderTargetGroup -> m_pkCurrOnscreenRenderTargetGroup).
// FUNCTION PC1.2.1 0x007625A0 XB1.2.1 0x825BCB60 PC1.2 0x0089B4A0 PC1.1 0x006C71E0 PC1.0 0x006C70C0 XB1.0 ?.
NiDepthStencilBuffer* NiDX9Renderer::GetDefaultDepthStencilBuffer() const
{
    return m_pkCurrOnscreenRenderTargetGroup->GetDepthStencilBuffer();
}

// Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (m_spDefaultRenderTargetGroup -> m_pkCurrOnscreenRenderTargetGroup).
// FUNCTION PC1.2.1 0x007625B0 XB1.2.1 0x825BCB78 PC1.2 0x0089B4B0 PC1.1 0x006C71F0 PC1.0 0x006C70D0 XB1.0 ?.
Ni2DBuffer* NiDX9Renderer::GetDefaultBackBuffer() const
{
    return m_pkCurrOnscreenRenderTargetGroup->GetBuffer(0);
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00769F90 XB1.2.1 0x825BC9F0 PC1.2 0x008A2EB0 PC1.1 0x006CECC0 PC1.0 0x006CEC90 XB1.0 ?.
void NiDX9Renderer::SetBackgroundColor(const NiColor& kColor)
{
    unsigned char ucR = (unsigned char)(kColor.r * 255.0f);
    unsigned char ucG = (unsigned char)(kColor.g * 255.0f);
    unsigned char ucB = (unsigned char)(kColor.b * 255.0f);
    m_uiBackground = D3DCOLOR_XRGB(ucR, ucG, ucB);
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0076A040 XB1.2.1 0x825BCA50 PC1.2 0x008A2F60 PC1.1 0x006CED20 PC1.0 0x006CECF0 XB1.0 ?.
void NiDX9Renderer::SetBackgroundColor(const NiColorA& kColor)
{
    unsigned char ucR = (unsigned char)(kColor.r * 255.0f);
    unsigned char ucG = (unsigned char)(kColor.g * 255.0f);
    unsigned char ucB = (unsigned char)(kColor.b * 255.0f);
    unsigned char ucA = (unsigned char)(kColor.a * 255.0f);
    m_uiBackground = D3DCOLOR_ARGB(ucA, ucR, ucG, ucB);
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0076A110 XB1.2.1 0x825BCAC8 PC1.2 0x008A3030 PC1.1 0x006CED90 PC1.0 0x006CED60 XB1.0 ?.
void NiDX9Renderer::GetBackgroundColor(NiColorA& kColor) const
{
    const float fConstant = 1.0f / 255.0f;
    kColor.a = ((m_uiBackground >> 24) & 0xff) * fConstant;
    kColor.r = ((m_uiBackground >> 16) & 0xff) * fConstant;
    kColor.g = ((m_uiBackground >> 8) & 0xff) * fConstant;
    kColor.b = (m_uiBackground & 0xff) * fConstant;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007640A0 XB1.2.1 ? PC1.2 0x007D7690 PC1.1 0x006C8DC0 PC1.0 0x006C8C90 XB1.0 ?.
void NiD3DUtility::GetD3DFromNi(D3DMATRIX& kD3D, const NiTransform& kNi)
{
    GetD3DFromNi(kD3D, kNi.m_Rotate, kNi.m_Translate, kNi.m_fScale);
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00764A20 XB1.2.1 ? PC1.2 0x0089D970 PC1.1 0x006C9740 PC1.0 0x006C9640 XB1.0 ?.
bool NiDX9Renderer::ValidateRenderTargetGroup(NiRenderTargetGroup* pkTarget)
{
    UInt32 buffers = pkTarget->GetBufferCount();
    if (buffers > GetMaxBuffersPerRenderTargetGroup())
        return false;

    for (UInt32 i = 0; i < buffers; ++i)
    {
        NiDX92DBufferData* data = static_cast<NiDX92DBufferData*>(
            pkTarget->GetBufferRendererData(i));
        if (!data || !data->m_pkSurface)
            return false;

        for (UInt32 j = 0; j < i; ++j)
        {
            NiDX92DBufferData* other = static_cast<NiDX92DBufferData*>(
                pkTarget->GetBufferRendererData(j));
            D3DSURFACE_DESC desc;
            if (other->m_pkSurface->GetDesc(
                    &desc) < 0)
                return false;
            if (desc.MultiSampleType != 0)
                return false;
            if (data->GetWidth() != desc.Width ||
                data->GetHeight() != desc.Height)
                return false;
            if (!GetIndependentBufferBitDepths())
            {
                UInt8 otherBits;
                if (static_cast<UInt32>(desc.Format) >= 0x76)
                    otherBits = 0;
                else
                    otherBits = g_aucD3DFormatSize[desc.Format];
                if (otherBits != reinterpret_cast<const NiPixelFormat*>(
                        data->GetPixelFormat())->GetBitsPerPixel())
                    return false;
            }
        }
    }

    Ni2DBuffer::RendererData* rendererData =
        pkTarget->GetDepthStencilBufferRendererData();
    NiDX92DBufferData* depthData = NiDynamicCast(NiDX9DepthStencilBufferData,
        (NiDX92DBufferData*)rendererData);
    if (depthData && !depthData->m_pkSurface)
        return false;
    return true;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00764BB0 XB1.2.1 0x825B7DD8 PC1.2 0x0089DB00 PC1.1 0x006C98B0 PC1.0 0x006C97B0 XB1.0 ?.
bool NiDX9Renderer::IsDepthBufferCompatible(Ni2DBuffer* pkBuffer, NiDepthStencilBuffer* pkDSBuffer)
{
    if (pkBuffer->GetWidth() > pkDSBuffer->GetWidth() ||
        pkBuffer->GetHeight() > pkDSBuffer->GetHeight())
        return false;
    if (pkDSBuffer == NULL)
        return true;

    // Render target must be smaller than Depth Stencil
    if ((pkBuffer->GetWidth() > pkDSBuffer->GetWidth()) || 
        pkBuffer->GetHeight() > pkDSBuffer->GetHeight())
    {
        return false;
    }

    NiDX92DBufferData* pkColorData =
        (NiDX92DBufferData*)pkBuffer->GetRendererData();
    assert(pkColorData);

    NiDX92DBufferData* pkDepthData =
        (NiDX92DBufferData*)pkDSBuffer->GetRendererData();
    assert(pkDepthData);

    D3DSURFACE_DESC kBufferDesc;
    D3DSURFACE_DESC kDepthDesc;
    pkColorData->m_pkSurface->GetDesc(&kBufferDesc);
    pkDepthData->m_pkSurface->GetDesc(&kDepthDesc);

    if (kBufferDesc.MultiSampleQuality != kDepthDesc.MultiSampleQuality ||
        kBufferDesc.MultiSampleType != kDepthDesc.MultiSampleType)
        return false;

    const NiPixelFormat* adapterFormat =
        m_spDefaultRenderTargetGroup->GetPixelFormat(0);
    D3DFORMAT eAdapterFormat = (D3DFORMAT)adapterFormat->GetRendererHint();
    D3DDEVTYPE eDevType = (D3DDEVTYPE)m_uiDevType;
    UInt32 uiAdapter = m_uiAdapter;
    HRESULT hr = g_pkD3D9->CheckDepthStencilMatch(uiAdapter, eDevType,
        eAdapterFormat, kBufferDesc.Format,
        kDepthDesc.Format);
    return (bool)(hr >= 0);
}

extern NiDX9TextureData* NiDX9SourceCubeMapData_Create(NiTexture* texture,
    NiDX9Renderer* renderer);
extern void NiDX9Warning(const char* format, ...);
extern const char* NiDX9ErrorString(unsigned int result);

// Type location src: inferred.
struct NiD3DRect
{
    SInt32 left;  // Name src: inferred
    SInt32 top;  // Name src: inferred
    SInt32 right;  // Name src: inferred
    SInt32 bottom;  // Name src: inferred
};

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00762480 XB1.2.1 0x825B4D10 PC1.2 0x0089B380 PC1.1 0x006C70F0 PC1.0 0x006C6FD0 XB1.0 ?.
const char* NiDX9Renderer::GetDriverInfo() const
{
    D3DADAPTER_IDENTIFIER9 kD3DAdapterIdentifier9;

    m_acDriverDesc[0] = 0;
    memset((void*)&kD3DAdapterIdentifier9, 0, sizeof(kD3DAdapterIdentifier9));

    if (SUCCEEDED(g_pkD3D9->GetAdapterIdentifier(m_uiAdapter, 0,
        &kD3DAdapterIdentifier9)))
    {
        const char* deviceType;
        switch (m_uiDevType)
        {
        case 1:
            deviceType = "HAL";
            break;
        case 2:
            deviceType = "REF";
            break;
        case 3:
            deviceType = "SW";
            break;
        default:
            deviceType = "???";
            break;
        }
        NiSprintf(m_acDriverDesc, 512, "%s (%s-%s)",
            kD3DAdapterIdentifier9.Description, deviceType,
            GetBehaviorString());
    }

    return m_acDriverDesc;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00761C50 XB1.2.1 0x8255FF38 PC1.2 0x0089AB50 PC1.1 0x006C6840 PC1.0 0x006C6720 XB1.0 ?.
const char* NiDX9Renderer::GetBehaviorString() const
{
    m_acBehavior[0] = '\0';

    if (m_uiBehaviorFlags & D3DCREATE_PUREDEVICE)
        NiStrcat(m_acBehavior, 32, "PURE");
    if (m_uiBehaviorFlags & D3DCREATE_MULTITHREADED)
        NiStrcat(m_acBehavior, 32, " MT");
    if (m_uiBehaviorFlags & D3DCREATE_HARDWARE_VERTEXPROCESSING)
        NiStrcat(m_acBehavior, 32, " HWVP");
    if (m_uiBehaviorFlags & D3DCREATE_MIXED_VERTEXPROCESSING)
        NiStrcat(m_acBehavior, 32, " MIXVP");
    if (m_uiBehaviorFlags & D3DCREATE_SOFTWARE_VERTEXPROCESSING)
        NiStrcat(m_acBehavior, 32, " SWVP");

    return m_acBehavior;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00763F60 XB1.2.1 ? PC1.2 0x007E5A30 PC1.1 0x006C8C80 PC1.0 0x006C8B50 XB1.0 ?.
void NiDX9Renderer::LockCriticalSection()
{
    m_kRendererLock.Lock();
    if (m_kRendererLock.GetCurrentLockCount() == 1)
        Do_LockRenderer();
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00763FA0 XB1.2.1 0x8211D910 PC1.2 0x007E5A70 PC1.1 0x006C8CC0 PC1.0 0x006C8B90 XB1.0 ?.
void NiDX9Renderer::UnlockCriticalSection()
{
    if (m_kRendererLock.GetCurrentLockCount() == 1)
        Do_UnlockRenderer();
    m_kRendererLock.Unlock();
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00763FE0 XB1.2.1 0x825B6CE8 PC1.2 0x0089CF50 PC1.1 0x006C8D00 PC1.0 0x006C8BD0 XB1.0 ?.
void NiDX9Renderer::LockPrecacheCriticalSection()
{
    LockCriticalSection();
    m_kPrecacheCriticalSection.Lock();
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00764040 XB1.2.1 0x825B6D38 PC1.2 0x0089CFB0 PC1.1 0x006C8D60 PC1.0 0x006C8C30 XB1.0 ?.
void NiDX9Renderer::UnlockPrecacheCriticalSection()
{
    m_kPrecacheCriticalSection.Unlock();
    UnlockCriticalSection();
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiDelete -> delete).
// FUNCTION PC1.2.1 0x00767860 XB1.2.1 0x825BE598 PC1.2 0x008A07B0 PC1.1 0x006CC400 PC1.0 0x006CC300 XB1.0 ?.
void NiDX9Renderer::PurgeGeometryData(NiGeometryData* pkData)
{
    if (pkData)
    {
        NiGeometryBufferData* pkBuffData = (NiGeometryBufferData*)
            pkData->GetRendererData();

        if (!pkBuffData)
            return;

        // Remove any PrePackObjects using this data
        if (pkBuffData->GetVBChip(0))
        {
            LockPrecacheCriticalSection();
            for (unsigned int i = 0; i < pkBuffData->GetStreamCount(); i++)
            {
                NiVBBlock* pkBlock = pkBuffData->GetVBChip(i)->GetBlock();
                PrePackObject* pkPrePack = NULL;
                if (m_kPrePackObjects.GetAt(pkBlock, pkPrePack))
                {
                    PrePackObject* pkPreviousPrePack = NULL;
                    while (pkPrePack != NULL)
                    {
                        if (pkPrePack->m_pkData == pkData)
                        {
                            PrePackObject* pkDelete = pkPrePack;
                            PrePackObject* pkNext = NULL;
                            if (pkPreviousPrePack)
                            {
                                pkPreviousPrePack->m_pkNext = 
                                    pkPrePack->m_pkNext;
                                pkNext = pkPrePack->m_pkNext;
                            }
                            else if (pkPrePack->m_pkNext)
                            {
                                m_kPrePackObjects.SetAt(pkBlock, 
                                    pkPrePack->m_pkNext);
                                pkNext = pkPrePack->m_pkNext;
                            }
                            else
                            {
                                m_kPrePackObjects.RemoveAt(pkBlock);
                            }

                            pkDelete->m_pkNext = NULL;
                            delete pkDelete;

                            pkPrePack = pkNext;
                        }
                        else
                        {
                            pkPreviousPrePack = pkPrePack;
                            pkPrePack = pkPrePack->m_pkNext;
                        }
                    }
                }
            }
            UnlockPrecacheCriticalSection();
        }

        m_pkGeometryGroupManager->RemoveObjectFromGroup(pkData);
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiDelete -> delete).
// FUNCTION PC1.2.1 0x00767990 XB1.2.1 0x825BE710 PC1.2 0x008A08E0 PC1.1 0x006CC530 PC1.0 0x006CC430 XB1.0 ?.
void NiDX9Renderer::PurgeSkinPartitionRendererData(NiSkinPartition* pkSkinPartition)
{
    if (pkSkinPartition)
    {
        NiSkinPartition::Partition* pkPartitions = 
            pkSkinPartition->GetPartitions();

        if (pkPartitions == NULL)
            return;

        NiGeometryBufferData* pkBuffData = 
            (NiGeometryBufferData*)pkPartitions->m_pkBuffData;

        if (!pkBuffData)
            return;

        unsigned int uiPartitionCount = pkSkinPartition->GetPartitionCount();

        // Remove any PrePackObjects using this data
        for (unsigned int ui = 0; ui < uiPartitionCount; ui++)
        {
            pkBuffData = (NiGeometryBufferData*)pkPartitions[ui].m_pkBuffData;
            if (pkBuffData->GetVBChip(0))
            {
                LockPrecacheCriticalSection();
                for (unsigned int i = 0; i < pkBuffData->GetStreamCount(); i++)
                {
                    NiVBBlock* pkBlock = pkBuffData->GetVBChip(i)->GetBlock();
                    PrePackObject* pkPrePack = NULL;
                    if (m_kPrePackObjects.GetAt(pkBlock, pkPrePack))
                    {
                        PrePackObject* pkPreviousPrePack = NULL;
                        while (pkPrePack != NULL)
                        {
                            if (pkPrePack->m_pkPartition == &pkPartitions[ui])
                            {
                                PrePackObject* pkDelete = pkPrePack;
                                PrePackObject* pkNext = NULL;
                                if (pkPreviousPrePack)
                                {
                                    pkPreviousPrePack->m_pkNext = 
                                        pkPrePack->m_pkNext;
                                    pkNext = pkPrePack->m_pkNext;
                                }
                                else if (pkPrePack->m_pkNext)
                                {
                                    m_kPrePackObjects.SetAt(pkBlock, 
                                        pkPrePack->m_pkNext);
                                    pkNext = pkPrePack->m_pkNext;
                                }
                                else
                                {
                                    m_kPrePackObjects.RemoveAt(pkBlock);
                                }

                                pkDelete->m_pkNext = NULL;
                                delete pkDelete;

                                pkPrePack = pkNext;
                            }
                            else
                            {
                                pkPreviousPrePack = pkPrePack;
                                pkPrePack = pkPrePack->m_pkNext;
                            }
                        }
                    }
                }
                UnlockPrecacheCriticalSection();
            }
        }

        m_pkGeometryGroupManager->RemoveSkinPartitionFromGroup(
            pkSkinPartition);
    }
}

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00765290 XB1.2.1 0x825B5258 PC1.2 0x0089E1E0 PC1.1 0x006C9F60 PC1.0 0x006C9E60 XB1.0 ?.
bool NiDX9Renderer::PurgeTexture(NiTexture* pkTexture)
{
    NiDX9TextureData* data =
        reinterpret_cast<NiDX9TextureData*>(pkTexture->GetRendererData());
    if (data)
    {
        if (data->GetAsRenderedTexture())
        {
            if (pkTexture->IsKindOf(&NiRenderedCubeMap::ms_RTTI))
            {
                NiRenderedCubeMap* pkRenderedCubeMap =
                    static_cast<NiRenderedCubeMap*>(pkTexture);
                for (UInt32 face = 0; face < 6; ++face)
                    pkRenderedCubeMap->m_aspFaceBuffers[face]->m_spRendererData = 0;
            }
            else
            {
                Ni2DBuffer* buffer =
                    static_cast<NiRenderedTexture*>(pkTexture)->GetBuffer();
                buffer->m_spRendererData = 0;
            }
        }
        pkTexture->SetRendererData(0);
        delete data;
    }

    return true;
}

// Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiDX92DBufferDataPtr -> NiPointer<NiDX92DBufferData>; -NIMETRICS_DX9RENDERER_RECORDMETRICS; +(void)0).
// FUNCTION PC1.2.1 0x00769340 XB1.2.1 ? PC1.2 0x008A2250 PC1.1 0x006CDEF0 PC1.0 0x006CDEC0 XB1.0 ?.
bool NiDX9Renderer::Do_DisplayFrame()
{
    if (!m_bDeviceLost)
    {
        while (m_kBuffersToUseAtDisplayFrame.GetSize())
        {
            NiPointer<NiDX92DBufferData> spBuffer = 
                m_kBuffersToUseAtDisplayFrame.RemoveHead();

            spBuffer->DisplayFrame();
        }
    }

    ((void)0);

    return true;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00768890 XB1.2.1 0x825BC6D0 PC1.2 0x008A17E0 PC1.1 0x006CD3B0 PC1.0 0x006CD2B0 XB1.0 ?.
bool NiDX9Renderer::IsHardwareSkinned(const NiGeometry* geometry,const NiD3DShaderInterface* shader)
{
    if (geometry->GetModelData()->GetRendererData())
        return false;
    NiSkinInstance* skin = geometry->GetSkinInstance();
    if (!skin)
        return false;
    NiSkinPartition* partition = skin->GetSkinPartition();
    if (!partition)
        return false;
    if (partition->GetPartitions()->m_pkBuffData)
        return true;
    if (GetFlags() & 2)
        return true;

    if (!shader)
        shader = static_cast<const NiD3DShaderInterface*>(NiShader::DynamicCast(&NiD3DShaderInterface::ms_RTTI,
            geometry->GetShader()));
    if (m_uiVertexShaderVersion > 0xFFFE0000 && shader &&
        const_cast<NiD3DShaderInterface*>(shader)->GetVSPresentAllPasses())
        return true;
    if (m_bMixedVertexProcessing && shader)
    {
        NiD3DShaderInterface* iface = const_cast<NiD3DShaderInterface*>(shader);
        if (iface->GetShaderDecl() &&
            static_cast<NiDX9ShaderDeclaration*>(
                iface->GetShaderDecl())->GetSoftwareVertexProcessing())
            return true;
    }
    return false;
}

namespace
{
    // Issues the draw calls for one geometry buffer. The index array lengths
    // describe the strips; without them the triangle count is used.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DrawBufferData(rhi::Device* device, NiGeometryBufferData* buffer,
        UInt32 type, UInt32 vertexCount)
    {
        if (!buffer->GetIB())
        {
            device->DrawPrimitive((D3DPRIMITIVETYPE)(type), buffer->GetBaseVertexIndex(),
                buffer->GetTriCount());
            return;
        }
        UInt32 start = 0;
        for (UInt32 i = 0; i < buffer->GetNumArrays(); ++i)
        {
            const UInt16* lengths = buffer->GetArrayLengths();
            UInt32 primitives = lengths ? lengths[i] - 2U : buffer->GetTriCount();
            device->DrawIndexedPrimitive((D3DPRIMITIVETYPE)(type), buffer->GetBaseVertexIndex(), 0,
                vertexCount, start, primitives);
            start += primitives + 2;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x007694F0 XB1.2.1 0x825BD828 PC1.2 0x008A2400 PC1.1 0x006CE0C0 PC1.0 0x006CE090 XB1.0 ?.
void NiDX9Renderer::Do_OnlyRenderShape(NiTriShape* pkTriShape)
{
    if (m_bDeviceLost)
        return;

    NiGeometryData* pkData = pkTriShape->GetModelData();
    if (pkData->GetActiveVertexCount() == 0)
        return;

    NiSkinInstance* pkSkinInstance = pkTriShape->GetSkinInstance();
    bool bHWSkinned = IsHardwareSkinned(pkTriShape, NULL);
    NiGeometryBufferData* pkBuffData = (NiGeometryBufferData*)
        ((NiGeometryData*)pkTriShape->GetModelData())->GetRendererData();

    // The batch's shader passes were set up by Do_BeginBatch.
    NiD3DShaderInterface* pkShader = (NiD3DShaderInterface*)NiShader::DynamicCast(
        &NiD3DShaderInterface::ms_RTTI, pkTriShape->GetShader());
    pkShader->FirstPass();

    m_pkRenderState->CommitShaderConstants();

    if (bHWSkinned)
    {
        NiSkinPartition* pkSkinPartition = pkSkinInstance->GetSkinPartition();
        unsigned int uiPartitionCount = pkSkinPartition->GetPartitionCount();
        NiSkinPartition::Partition* pkPartitionArray =
            pkSkinPartition->GetPartitions();

        D3DPRIMITIVETYPE eType = (pkPartitionArray[0].m_usStrips == 0) ?
            D3DPT_TRIANGLELIST : D3DPT_TRIANGLESTRIP;

        for (unsigned int uiPartition = 0; uiPartition < uiPartitionCount;
            uiPartition++)
        {
            NiSkinPartition::Partition* pkCurrPartition =
                &pkPartitionArray[uiPartition];

            if (pkShader == m_spLegacyDefaultShader &&
                pkCurrPartition->m_usBones > m_uiHWBones)
            {
                // Can't render a partition with too many bones without
                // a shader
                Warning("DrawSkinnedPrimitive> Cannot render "
                    "partition with %d bones without a shader!\n",
                    pkCurrPartition->m_usBones);
                continue;
            }

            NiGeometryBufferData* pkPartitionData =
                (NiGeometryBufferData*)pkCurrPartition->m_pkBuffData;

            unsigned int uiStartIndex = 0;
            for (unsigned int i = 0; i < pkPartitionData->GetNumArrays(); i++)
            {
                unsigned int uiPrimitiveCount;
                if (pkPartitionData->GetArrayLengths())
                {
                    // Assumes multiple arrays mean strips
                    uiPrimitiveCount =
                        pkPartitionData->GetArrayLengths()[i] - 2;
                }
                else
                {
                    uiPrimitiveCount = pkPartitionData->GetTriCount();
                }

                m_pkD3DDevice9->DrawIndexedPrimitive(eType,
                    pkPartitionData->GetBaseVertexIndex(), 0,
                    pkCurrPartition->m_usVertices, uiStartIndex,
                    uiPrimitiveCount);

                uiStartIndex += uiPrimitiveCount + 2;
            }
        }
    }
    else if (pkBuffData->GetIB())
    {
        unsigned int uiStartIndex = 0;
        for (unsigned int i = 0; i < pkBuffData->GetNumArrays(); i++)
        {
            unsigned int uiPrimitiveCount;
            const unsigned short* pusArrayLengths =
                pkBuffData->GetArrayLengths();
            if (pusArrayLengths)
            {
                // Assumes multiple arrays mean strips
                uiPrimitiveCount = pusArrayLengths[i] - 2;
            }
            else
            {
                uiPrimitiveCount = pkBuffData->GetTriCount();
            }

            m_pkD3DDevice9->DrawIndexedPrimitive(pkBuffData->GetType(),
                pkBuffData->GetBaseVertexIndex(), 0,
                pkBuffData->GetVertCount(), uiStartIndex,
                uiPrimitiveCount);

            uiStartIndex += uiPrimitiveCount + 2;
        }
    }
    else
    {
        m_pkD3DDevice9->DrawPrimitive(pkBuffData->GetType(),
            pkBuffData->GetBaseVertexIndex(), pkBuffData->GetTriCount());
    }

    pkData->ClearRevisionID();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00769700 XB1.2.1 ? PC1.2 0x008A2610 PC1.1 0x006CE2D0 PC1.0 0x006CE2A0 XB1.0 ?.
void NiDX9Renderer::Do_OnlyRenderTristrips(NiTriStrips* pkTriStrips)
{
    if (m_bDeviceLost)
        return;

    NiGeometryData* pkData = pkTriStrips->GetModelData();
    if (pkData->GetActiveVertexCount() == 0)
        return;

    NiSkinInstance* pkSkinInstance = pkTriStrips->GetSkinInstance();
    NiBound kWorldBound = pkTriStrips->GetWorldBound();
    bool bHWSkinned = IsHardwareSkinned(pkTriStrips, NULL);
    NiGeometryBufferData* pkBuffData = (NiGeometryBufferData*)
        ((NiGeometryData*)pkTriStrips->GetModelData())->GetRendererData();

    // The batch's shader passes were set up by Do_BeginBatch.
    NiD3DShaderInterface* pkShader = (NiD3DShaderInterface*)NiShader::DynamicCast(
        &NiD3DShaderInterface::ms_RTTI, pkTriStrips->GetShader());
    pkShader->FirstPass();

    m_kWorldBound = kWorldBound;

    m_pkRenderState->CommitShaderConstants();

    if (bHWSkinned)
    {
        NiSkinPartition* pkSkinPartition = pkSkinInstance->GetSkinPartition();
        unsigned int uiPartitionCount = pkSkinPartition->GetPartitionCount();
        NiSkinPartition::Partition* pkPartitionArray =
            pkSkinPartition->GetPartitions();

        D3DPRIMITIVETYPE eType = (pkPartitionArray[0].m_usStrips == 0) ?
            D3DPT_TRIANGLELIST : D3DPT_TRIANGLESTRIP;

        for (unsigned int uiPartition = 0; uiPartition < uiPartitionCount;
            uiPartition++)
        {
            NiSkinPartition::Partition* pkCurrPartition =
                &pkPartitionArray[uiPartition];

            if (pkShader == m_spLegacyDefaultShader &&
                pkCurrPartition->m_usBones > m_uiHWBones)
            {
                // Can't render a partition with too many bones without
                // a shader
                Warning("DrawSkinnedPrimitive> Cannot render "
                    "partition with %d bones without a shader!\n",
                    pkCurrPartition->m_usBones);
                continue;
            }

            NiGeometryBufferData* pkPartitionData =
                (NiGeometryBufferData*)pkCurrPartition->m_pkBuffData;

            unsigned int uiStartIndex = 0;
            for (unsigned int i = 0; i < pkPartitionData->GetNumArrays(); i++)
            {
                unsigned int uiPrimitiveCount;
                if (pkPartitionData->GetArrayLengths())
                {
                    // Assumes multiple arrays mean strips
                    uiPrimitiveCount =
                        pkPartitionData->GetArrayLengths()[i] - 2;
                }
                else
                {
                    uiPrimitiveCount = pkPartitionData->GetTriCount();
                }

                m_pkD3DDevice9->DrawIndexedPrimitive(eType,
                    pkPartitionData->GetBaseVertexIndex(), 0,
                    pkCurrPartition->m_usVertices, uiStartIndex,
                    uiPrimitiveCount);

                uiStartIndex += uiPrimitiveCount + 2;
            }
        }
    }
    else if (pkBuffData->GetIB())
    {
        unsigned int uiStartIndex = 0;
        for (unsigned int i = 0; i < pkBuffData->GetNumArrays(); i++)
        {
            unsigned int uiPrimitiveCount;
            const unsigned short* pusArrayLengths =
                pkBuffData->GetArrayLengths();
            if (pusArrayLengths)
            {
                // Assumes multiple arrays mean strips
                uiPrimitiveCount = pusArrayLengths[i] - 2;
            }
            else
            {
                uiPrimitiveCount = pkBuffData->GetTriCount();
            }

            m_pkD3DDevice9->DrawIndexedPrimitive(pkBuffData->GetType(),
                pkBuffData->GetBaseVertexIndex(), 0,
                pkBuffData->GetVertCount(), uiStartIndex,
                uiPrimitiveCount);

            uiStartIndex += uiPrimitiveCount + 2;
        }
    }
    else
    {
        m_pkD3DDevice9->DrawPrimitive(pkBuffData->GetType(),
            pkBuffData->GetBaseVertexIndex(), pkBuffData->GetTriCount());
    }

    pkData->ClearRevisionID();
}

namespace
{
    // Writes a transform into a 4x4 palette entry.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void StoreBoneMatrix4(float* dest, const NiTransform& transform,
        bool transpose)
    {
        for (UInt32 row = 0; row < 3; ++row)
        {
            for (UInt32 column = 0; column < 3; ++column)
            {
                float value = ((const float*)&transform.m_Rotate)[row * 3 + column] *
                    transform.m_fScale;
                dest[transpose ? column * 4 + row : row * 4 + column] = value;
            }
        }
        for (UInt32 i = 0; i < 3; ++i)
            dest[transpose ? 12 + i : 3 + i * 4] = (&transform.m_Translate.x)[i];
        if (transpose)
        {
            dest[3] = dest[7] = dest[11] = 0.0f;
        }
        else
        {
            dest[12] = dest[13] = dest[14] = 0.0f;
        }
        dest[15] = 1.0f;
    }

    // Three-register form: three rows of four floats.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void StoreBoneMatrix3(float* dest, const NiTransform& transform)
    {
        for (UInt32 row = 0; row < 3; ++row)
        {
            for (UInt32 column = 0; column < 3; ++column)
                dest[row * 4 + column] = ((const float*)&transform.m_Rotate)[row * 3 + column] *
                    transform.m_fScale;
            dest[row * 4 + 3] = (&transform.m_Translate.x)[row];
        }
    }
}

// Name src: Gamebryo 2.3.0.1. Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007655F0 XB1.2.1 0x825B8D08 PC1.2 0x0089E540 PC1.1 0x006CA2B0 PC1.0 0x006CA1B0 XB1.0 ?.
void NiDX9Renderer::CalculateBoneMatrices(const NiSkinInstance* skin,
    const NiTransform& kWorld, bool bTranspose, UInt32 boneMatrixRegisters,
    bool bPalettizedBones)
{
    if (skin->GetFrameID() == m_pkVBManager->GetFrameID())
        return;
#ifdef VIBLIVION
    // Render thread: RenderNormals ends a frame after the release; keep the cull's matrices, not main's live skeleton.
    if (WorldSnap::bOn && WorldSnap::bFrozen && skin->GetFrameID() == WorldSnap::uiSceneFrame && bPalettizedBones
        && boneMatrixRegisters == 3 && skin->GetBoneMatrixRegisters() == 3
        && NiRenderer::PosAdjust == WorldSnap::kSceneOrigin)
        return;
#endif

    ((NiSkinInstance*)skin)->SetFrameID(m_pkVBManager->GetFrameID());

    const NiSkinData* pkSkinData = skin->GetSkinData();
    unsigned int uiBones = pkSkinData->GetBoneCount();

    unsigned int uiNumStoredBoneMatrices = 
        skin->GetNumBoneMatrices();
    float* pfBoneMatrices = (float*)skin->GetBoneMatrices();

    unsigned int uiNumStoredBoneMatrixRegisters = 
        skin->GetBoneMatrixRegisters();

    // If only using 3 registers, matrices must be transposed.
    if (boneMatrixRegisters == 3)
        bTranspose = true;

    if ((uiBones > uiNumStoredBoneMatrices) ||
        (boneMatrixRegisters != uiNumStoredBoneMatrixRegisters))
    {
        delete[] pfBoneMatrices;
        if (boneMatrixRegisters == 4)
            pfBoneMatrices = (float*)(new D3DMATRIX[uiBones]);
        else
            pfBoneMatrices = new float[uiBones * 12];

        (void)(pfBoneMatrices != NULL);

        // Initialize constant elements of each new matrix:
        if (boneMatrixRegisters == 4)
        {
            for (unsigned int i = 0; i < uiBones; i++)
            {
                unsigned int uiIndex = 16 * i;
                if (bTranspose)
                {
                    pfBoneMatrices[uiIndex + 12] =
                        pfBoneMatrices[uiIndex + 13] =
                        pfBoneMatrices[uiIndex + 14] = 0.0f;
                }
                else
                {
                    pfBoneMatrices[uiIndex + 3] =
                        pfBoneMatrices[uiIndex + 7] =
                        pfBoneMatrices[uiIndex + 11] = 0.0f;
                }
                pfBoneMatrices[uiIndex + 15] = 1.0f;
            }
        }

        ((NiSkinInstance*)skin)->SetBoneMatrixBuffer(
            pfBoneMatrices, uiBones, boneMatrixRegisters);
    }

    NiTransform kSkinFromWorld, kWorldFromSkinFromWorld;
    skin->GetWorldToSkinTransform(kSkinFromWorld);
    kWorldFromSkinFromWorld = kWorld * kSkinFromWorld;

    bool bSetNormalizeNormals = false;

    if ((kSkinFromWorld.m_fScale < 0.99f) && 
        (kSkinFromWorld.m_fScale > 1.01f))
    {
        bSetNormalizeNormals = true;
    }

    if (bPalettizedBones)
    {
        D3DMATRIX* pkSkin2World_World2Skin = 
            (D3DMATRIX*)skin->GetSkinToWorldWorldToSkinMatrix();
        if (!pkSkin2World_World2Skin)
        {
            pkSkin2World_World2Skin = new D3DMATRIX;
            assert(pkSkin2World_World2Skin);
            ((NiSkinInstance*)skin)->SetSkinToWorldWorldToSkinMatrix(
                pkSkin2World_World2Skin);
            pkSkin2World_World2Skin->_14 = 0.0f;
            pkSkin2World_World2Skin->_24 = 0.0f;
            pkSkin2World_World2Skin->_34 = 0.0f;
            pkSkin2World_World2Skin->_44 = 1.0f;
        }

        NiD3DUtility::GetD3DFromNiAbsolute(*pkSkin2World_World2Skin,
            kWorldFromSkinFromWorld.m_Rotate, kWorldFromSkinFromWorld.m_Translate,
            kWorldFromSkinFromWorld.m_fScale);
    }

    NiAVObject*const* ppkBones = skin->GetBones();
    const NiSkinData::BoneData* pkBoneData = pkSkinData->GetBoneData();

    for (unsigned int i = 0; i < uiBones; i++)
    {
        NiTransform kBoneMatrix = 
            ppkBones[i]->GetWorldTransform() *
            pkBoneData[i].m_kSkinToBone;

        if ((ppkBones[i]->GetWorldScale() < 0.99f) && 
            (ppkBones[i]->GetWorldScale() > 1.01f))
        {
            bSetNormalizeNormals = true;
        }

        if (bPalettizedBones == false)
            kBoneMatrix = kWorldFromSkinFromWorld * kBoneMatrix;

        if (boneMatrixRegisters == 4)
        {
            D3DMATRIX* pkD3DMat = &(((D3DMATRIX*)pfBoneMatrices)[i]);
            if (bTranspose)
                NiD3DUtility::GetD3DTransposeFromNi(*pkD3DMat, kBoneMatrix.m_Rotate,
                    kBoneMatrix.m_Translate, kBoneMatrix.m_fScale);
            else
                NiD3DUtility::GetD3DFromNi(*pkD3DMat, kBoneMatrix);
        }
        else
        {
            unsigned int uiIndex = 4 * 3 * i;
            //  Store it... directly in the 'shader constant' map
            pfBoneMatrices[uiIndex + 0] = 
                kBoneMatrix.m_Rotate.GetEntry(0,0) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex + 4] = 
                kBoneMatrix.m_Rotate.GetEntry(1,0) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex + 8] = 
                kBoneMatrix.m_Rotate.GetEntry(2,0) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex + 1] = 
                kBoneMatrix.m_Rotate.GetEntry(0,1) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex + 5] = 
                kBoneMatrix.m_Rotate.GetEntry(1,1) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex + 9] = 
                kBoneMatrix.m_Rotate.GetEntry(2,1) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex + 2] = 
                kBoneMatrix.m_Rotate.GetEntry(0,2) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex + 6] = 
                kBoneMatrix.m_Rotate.GetEntry(1,2) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex +10] = 
                kBoneMatrix.m_Rotate.GetEntry(2,2) * kBoneMatrix.m_fScale;
            pfBoneMatrices[uiIndex + 3] = kBoneMatrix.m_Translate.x -
                NiRenderer::PosAdjust.x;
            pfBoneMatrices[uiIndex + 7] = kBoneMatrix.m_Translate.y -
                NiRenderer::PosAdjust.y;
            pfBoneMatrices[uiIndex + 11] = kBoneMatrix.m_Translate.z -
                NiRenderer::PosAdjust.z;
        }
    }

    // Set the normalize normals flag in the render state
    m_pkRenderState->SetInternalNormalizeNormals(bSetNormalizeNormals);
}

// Type location src: inferred.
struct SourceNormalVertex
{
    float x, y, z;  // Name src: FNV PDB
    float nx, ny, nz;  // Name src: inferred
    unsigned int color;  // Name src: FNV PDB
    float tu, tv;  // Name src: FNV PDB
};

// Type location src: inferred.
struct SimpleLineVertex
{
    float x, y, z;  // Name src: FNV PDB
};

// Type location src: inferred.
struct TexturedLineVertex
{
    float x, y, z;  // Name src: FNV PDB
    float tu, tv;  // Name src: FNV PDB
};

// Type location src: inferred.
struct ColoredLineVertex
{
    float x, y, z;  // Name src: FNV PDB
    D3DCOLOR color;  // Name src: FNV PDB
};

// Type location src: inferred.
struct SourceVertex
{
    float x, y, z;  // Name src: FNV PDB
    D3DCOLOR color;  // Name src: FNV PDB
    float tu, tv;  // Name src: FNV PDB
};

static const unsigned int SourceNormalVertexFVF =
    D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_DIFFUSE | D3DFVF_TEX1;

#define SOURCE_NORMAL_VERTEX(kCorner, fU, fV, uiColor) \
    pkVerts->x = kCorner.x; \
    pkVerts->y = kCorner.y; \
    pkVerts->z = kCorner.z; \
    pkVerts->nx = kModelNormal.x; \
    pkVerts->ny = kModelNormal.y; \
    pkVerts->nz = kModelNormal.z; \
    pkVerts->color = uiColor; \
    pkVerts->tu = fU; \
    pkVerts->tv = fV; \
    pkVerts++;

#define SOURCE_NORMAL_QUAD(uiColor) \
    { \
    const NiPoint3 kCorner00 = *pkP - kV0; \
    SOURCE_NORMAL_VERTEX(kCorner00, 0.0f, 1.0f, uiColor) \
    const NiPoint3 kCorner01 = *pkP - kV1; \
    SOURCE_NORMAL_VERTEX(kCorner01, 1.0f, 1.0f, uiColor) \
    const NiPoint3 kCorner10 = *pkP + kV0; \
    SOURCE_NORMAL_VERTEX(kCorner10, 1.0f, 0.0f, uiColor) \
    const NiPoint3 kCorner11 = *pkP + kV1; \
    SOURCE_NORMAL_VERTEX(kCorner11, 0.0f, 0.0f, uiColor) \
    }

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00765990 XB1.2.1 0x825B9278 PC1.2 0x0089E8E0 PC1.1 0x006CA630 PC1.0 0x006CA530 XB1.0 ?.
void NiDX9Renderer::Do_RenderPoints(NiParticles* pkParticles)
{
    ((void)0);

    if (m_bDeviceLost)
        return;

    // 2.0: fully transparent blended particles are skipped.
    if (m_pkCurrProp->GetAlpha()->GetAlphaBlending() &&
        m_pkCurrProp->GetMaterial()->GetAlpha() <= 0.0f)
        return;

    NiParticlesData* pkData =
        static_cast<NiParticlesData*>((NiGeometryData*)pkParticles->GetModelData());
#ifdef VIBLIVION
    NiTransform kWorld = SnapWorld(pkParticles);
    NiBound kWorldBound = SnapWorldBound(pkParticles);
#else
    NiTransform kWorld = pkParticles->GetWorldTransform();
    NiBound kWorldBound = pkParticles->GetWorldBound();
#endif

    unsigned short usP = pkData->GetActiveVertexCount();
    unsigned short usMaxP = pkData->GetVertexCount();

    if (usP == 0)
        return;

    // Place object in dynamic group if it is not already in a group
    m_pkGeometryGroupManager->AddObjectToGroup(
        static_cast<NiGeometryGroup*>(m_pkDynamicGroup), pkData, 0, false,
        0, 0);

    // for now, we need to use 4 times as many verts as points
    unsigned int uiVerts = usP << 2;
    unsigned int uiMaxVerts = usMaxP << 2;

    NiGeometryBufferData* pkBuffData =
        (NiGeometryBufferData*)pkData->GetRendererData();
    pkBuffData->SetStreamCount(1);
    pkBuffData->SetVertCount(uiVerts, uiMaxVerts);
    pkBuffData->SetIndices(usP * 2, usMaxP * 2, NULL, NULL, 1);
    m_kWorldBound = kWorldBound;

    { // Set buffer flags
        bool bColors = true;
        bool bNorms = true;
        bool bBinormsTangents = false;
        unsigned int uiT = 1;
        pkBuffData->SetFlags(CreateVertexFlags(bColors, bNorms, 
            bBinormsTangents, uiT));
    }

    // a static array of connectivities: 0,1,2,3,4,5,6,7...
    rhi::IndexBuffer* pkSrcIB =
        m_pkIBManager->ResizeTempPointConnectivity(uiVerts);
    if (pkSrcIB == 0)
        return;

    // now, pack the incoming data into the D3D vertices
    NiColorA* pkC = pkData->GetColors();
    float* pfR = pkData->GetRadii();
    float* pfS = pkData->GetSizes();
    NiPoint3* pkP = pkData->GetVertices();
    float* pfA = pkData->GetRotationAngles();
    // ignore particle normals!

    // Manually set the transforms (geometry and camera) before making sprites
    m_pkRenderState->SetBoneCount(0);

    // This code replaces a call to SetModelTransform. The only difference
    // is that the scale is not applied to m_kModelCamRight and m_kModelCamUp.
    NiD3DUtility::GetD3DFromNi(m_kD3DMat, kWorld);
    m_pkD3DDevice9->SetTransform(D3DTS_WORLD, &m_kD3DMat);
    m_pkRenderState->SetModelTransform(kWorld);
    m_kModelCamRight = m_kCamRight * kWorld.m_Rotate;
    m_kModelCamUp = m_kCamUp * kWorld.m_Rotate;

    // The normal vector for each quad.
    const NiPoint3 kModelNormal = m_kModelCamRight.Cross(m_kModelCamUp);

    NiVBChip* pkChip = NULL;

    // Grab dynamic chip
    pkBuffData->SetFVF(SourceNormalVertexFVF);
    pkBuffData->SetVertexStride(0, sizeof(SourceNormalVertex));
    m_pkVBManager->AllocateBufferSpace(pkBuffData, 0);
    pkChip = pkBuffData->GetVBChip(0);

    if (!pkChip->GetVB())
        return;

    unsigned int uiSize = sizeof(SourceNormalVertex) * uiVerts;
    assert(uiSize <= pkChip->GetSize());

    SourceNormalVertex* pkVerts = (SourceNormalVertex*)m_pkVBManager->LockVB(
        pkChip->GetVB(), pkChip->GetOffset(), pkChip->GetSize(),
        pkChip->GetLockFlags());

    if (pkVerts == NULL)
        return;

    if (pfA)
    {
        if (pkC)
        {
            unsigned int i;
            for (i = 0; i < usP; i++)
            {
                unsigned int uiColor =
                    (FastFloatToInt(pkC->a*255.0f) << 24) |
                    (FastFloatToInt(pkC->r*255.0f) << 16) |
                    (FastFloatToInt(pkC->g*255.0f) << 8) |
                    FastFloatToInt(pkC->b*255.0f);

                float fSize = (*pfR) * (*pfS);
                float fSinA, fCos;
                NiSinCos(*pfA, fSinA, fCos);
                float fC1 = fSize * (fCos + fSinA);
                float fC2 = fSize * (fCos - fSinA);
                const NiPoint3 kV0 = ((fC1 * m_kModelCamRight) + (fC2 * m_kModelCamUp));
                const NiPoint3 kV1 = ((-fC2 * m_kModelCamRight) + (fC1 * m_kModelCamUp));

                SOURCE_NORMAL_QUAD(uiColor)

                pkP++;
                pkC++;
                pfR++;
                pfS++;
                pfA++;
            }
        }
        else
        {
            unsigned int i;
            for (i = 0; i < usP; i++)
            {
                float fSize = (*pfR) * (*pfS);
                float fSinA, fCos;
                NiSinCos(*pfA, fSinA, fCos);
                float fC1 = fSize * (fCos + fSinA);
                float fC2 = fSize * (fCos - fSinA);
                const NiPoint3 kV0 = ((fC1 * m_kModelCamRight) + (fC2 * m_kModelCamUp));
                const NiPoint3 kV1 = ((-fC2 * m_kModelCamRight) + (fC1 * m_kModelCamUp));

                SOURCE_NORMAL_QUAD(0xffffffff)

                pkP++;
                pfR++;
                pfS++;
                pfA++;
            }
        }
    }
    else
    {
        // Top left and top right corner offset vectors - the others are
        // just + and - of these.
        const NiPoint3 kModelTopLeft = m_kModelCamUp - m_kModelCamRight;
        const NiPoint3 kModelTopRight = m_kModelCamUp + m_kModelCamRight;

        if (pkC)
        {
            unsigned int i;
            for (i = 0; i < usP; i++)
            {
                unsigned int uiColor =
                    (FastFloatToInt(pkC->a*255.0) << 24) |
                    (FastFloatToInt(pkC->r*255.0) << 16) |
                    (FastFloatToInt(pkC->g*255.0) << 8) |
                    FastFloatToInt(pkC->b*255.0);

                float fSize = (*pfR) * (*pfS);
                const NiPoint3 kV0 = (fSize * kModelTopRight);
                const NiPoint3 kV1 = (fSize * kModelTopLeft);

                SOURCE_NORMAL_QUAD(uiColor)

                pkP++;
                pkC++;
                pfR++;
                pfS++;
            }
        }
        else
        {
            unsigned int i;
            for (i = 0; i < usP; i++)
            {
                float fSize = (*pfR) * (*pfS);
                const NiPoint3 kV0 = fSize * kModelTopRight;
                const NiPoint3 kV1 = fSize * kModelTopLeft;

                SOURCE_NORMAL_QUAD(0xffffffff)

                pkP++;
                pfR++;
                pfS++;
            }
        }
    }

    m_pkVBManager->UnlockVB(pkChip->GetVB());

    unsigned int uiRet;

    // Preprocess the pipeline
    uiRet = m_spLegacyDefaultShader->PreProcessPipeline(NULL, NULL, pkBuffData,
        m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    if (uiRet != 0)
        return;

    // Update the pipeline
    uiRet = m_spLegacyDefaultShader->UpdatePipeline(NULL, NULL, pkBuffData, m_pkCurrProp,
        m_pkCurrEffects, kWorld, kWorldBound);

    unsigned int uiRemainingPasses = m_spLegacyDefaultShader->FirstPass();

    // Prepare the geometry for rendering manually
    m_pkD3DDevice9->SetStreamSource(0, (rhi::VertexBuffer*)pkChip->GetVB(),
        0, pkBuffData->GetVertexStride(0));
    m_pkD3DDevice9->SetIndices(pkSrcIB);

    unsigned int uiMetricDPCalls = 0;

    while (uiRemainingPasses != 0)
    {
        // Setup the rendering pass
        uiRet = m_spLegacyDefaultShader->SetupRenderingPass(NULL, NULL, pkBuffData,
            m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        // Set the shader programs

        // Set the shader programs
        // This is to give the shader final 'override' authority
        uiRet = m_spLegacyDefaultShader->SetupShaderPrograms(NULL, NULL, NULL, pkBuffData,
            m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        assert(pkSrcIB);

        m_pkRenderState->CommitShaderConstants();

        m_pkD3DDevice9->DrawIndexedPrimitive(pkBuffData->GetType(), 
            pkBuffData->GetBaseVertexIndex(), 0,
            pkBuffData->GetVertCount(), 0, pkBuffData->GetTriCount());

        uiMetricDPCalls++;
        ((void)0);
        ((void)0);

        // Perform any post-rendering steps
        uiRet = m_spLegacyDefaultShader->PostRender(NULL, NULL, NULL, pkBuffData,
            m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        // Inform the shader to move to the next pass
        uiRemainingPasses = m_spLegacyDefaultShader->NextPass();
    }

    // PostProcess the pipeline
    m_spLegacyDefaultShader->PostProcessPipeline(NULL, NULL, pkBuffData, 
        m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    ((void)0);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00766880 XB1.2.1 0x825B97F0 PC1.2 0x0089F7D0 PC1.1 0x006CB450 PC1.0 0x006CB350 XB1.0 ?.
void NiDX9Renderer::Do_RenderLines(NiLines* pkLines)
{
    ((void)0);

    if (m_bDeviceLost)
        return;

    NiLinesData* pkData = (NiLinesData*)pkLines->GetModelData();
    assert(pkData);

    unsigned short usP = pkData->GetVertexCount();
    if (usP == 0)
        return;

#ifdef VIBLIVION
    NiTransform kWorld = SnapWorld(pkLines);
    NiBound kWorldBound = SnapWorldBound(pkLines);
#else
    NiTransform kWorld = pkLines->GetWorldTransform();
    NiBound kWorldBound = pkLines->GetWorldBound();
#endif

    // Place object in dynamic group if it is not already in a group
    m_pkGeometryGroupManager->AddObjectToGroup(
        static_cast<NiGeometryGroup*>(m_pkDynamicGroup), pkData, 0, false,
        0, 0);

    m_kWorldBound = kWorldBound;

    NiBool* pkL = pkData->GetFlags();
    NiPoint3* pkP = pkData->GetVertices();
    NiPoint2* pkT = pkData->GetTextures();
    NiColorA* pkC = pkData->GetColors();

    unsigned int uiConn = 0;
    //  Pack the index buffer
    rhi::IndexBuffer* pkSrcIB =
        m_pkIBManager->ResizeTempLineConnectivity(usP, pkL, uiConn);
    if (pkSrcIB == 0 || uiConn == 0)
        return;
    unsigned int uiVertexFVF = D3DFVF_XYZ;
    unsigned int uiVertexStride = sizeof(float) * 3;

    if (pkT)
    {
        uiVertexFVF |= D3DFVF_TEXCOORDSIZE2(0) | D3DFVF_TEX1;
        uiVertexStride += sizeof(float) * 2;
    }
    if (pkC)
    {
        uiVertexFVF |= D3DFVF_DIFFUSE;
        uiVertexStride += sizeof(unsigned int);
    }

    NiGeometryBufferData* pkBuffData =
        (NiGeometryBufferData*)pkData->GetRendererData();

    // Grab dynamic chip
    pkBuffData->SetStreamCount(1);
    pkBuffData->SetVertCount(usP, usP);
    pkBuffData->SetFVF(uiVertexFVF);
    pkBuffData->SetVertexStride(0, uiVertexStride);
    m_pkVBManager->AllocateBufferSpace(pkBuffData, 0);
    NiVBChip* pkChip = pkBuffData->GetVBChip(0);

    if (!pkChip->GetVB())
        return;

    // Now, we need to lock the buffer and fill it...
    void* pvVerts = m_pkVBManager->LockVB(pkChip->GetVB(),
        pkChip->GetOffset(), pkChip->GetSize(), pkChip->GetLockFlags());

    if (pkT && pkC)
    {
        SourceVertex* pkVerts = (SourceVertex*)pvVerts;

        if (pkVerts == NULL)
        {
            return;
        }

        //  Loop through and fill it...
        for (unsigned int ui = 0; ui < usP; ui++)
        {
            pkVerts->x = pkP->x;
            pkVerts->y = pkP->y;
            pkVerts->z = pkP->z;
            pkVerts->color =
                (FastFloatToInt(pkC->a * 255.0f) << 24) |
                (FastFloatToInt(pkC->r * 255.0f) << 16) |
                (FastFloatToInt(pkC->g * 255.0f) <<  8) |
                 FastFloatToInt(pkC->b * 255.0f);
            pkVerts->tu = pkT->x;
            pkVerts->tv = pkT->y;

            pkVerts++;
            pkP++;
            pkC++;
            pkT++;
        }
    }
    else if (pkT)
    {
        TexturedLineVertex* pkVerts = (TexturedLineVertex*)pvVerts;

        if (pkVerts == NULL)
        {
            return;
        }

        //  Loop through and fill it...
        for (unsigned int ui = 0; ui < usP; ui++)
        {
            pkVerts->x = pkP->x;
            pkVerts->y = pkP->y;
            pkVerts->z = pkP->z;
            pkVerts->tu = pkT->x;
            pkVerts->tv = pkT->y;

            pkVerts++;
            pkP++;
            pkT++;
        }
    }
    else if (pkC)
    {
        ColoredLineVertex* pkVerts = (ColoredLineVertex*)pvVerts;

        if (pkVerts == NULL)
        {
            return;
        }

        //  Loop through and fill it...
        for (unsigned int ui = 0; ui < usP; ui++)
        {
            pkVerts->x = pkP->x;
            pkVerts->y = pkP->y;
            pkVerts->z = pkP->z;
            pkVerts->color =
                (FastFloatToInt(pkC->a * 255.0f) << 24) |
                (FastFloatToInt(pkC->r * 255.0f) << 16) |
                (FastFloatToInt(pkC->g * 255.0f) <<  8) |
                 FastFloatToInt(pkC->b * 255.0f);

            pkVerts++;
            pkP++;
            pkC++;
        }
    }
    else
    {
        SimpleLineVertex* pkVerts = (SimpleLineVertex*)pvVerts;

        if (pkVerts == NULL)
        {
            return;
        }

        //  Loop through and fill it...
        for (unsigned int ui = 0; ui < usP; ui++)
        {
            pkVerts->x = pkP->x;
            pkVerts->y = pkP->y;
            pkVerts->z = pkP->z;

            pkVerts++;
            pkP++;
        }
    }

    m_pkVBManager->UnlockVB(pkChip->GetVB());

    unsigned int uiRet;

    // Preprocess the pipeline
    uiRet = m_spLegacyDefaultShader->PreProcessPipeline(NULL, NULL, pkBuffData,
        m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    if (uiRet != 0)
        return;

    // Update the pipeline
    uiRet = m_spLegacyDefaultShader->UpdatePipeline(NULL, NULL, pkBuffData, m_pkCurrProp,
        m_pkCurrEffects, kWorld, kWorldBound);

    unsigned int uiRemainingPasses = m_spLegacyDefaultShader->FirstPass();

    // Prepare the geometry for rendering manually
    m_pkD3DDevice9->SetStreamSource(0, (rhi::VertexBuffer*)pkChip->GetVB(),
        0, pkBuffData->GetVertexStride(0));
    m_pkD3DDevice9->SetIndices(pkSrcIB);

    unsigned int uiMetricDPCalls = 0;

    while (uiRemainingPasses != 0)
    {
        // Setup the rendering pass
        uiRet = m_spLegacyDefaultShader->SetupRenderingPass(NULL, NULL, pkBuffData,
            m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        // Set the transformations
        uiRet = m_spLegacyDefaultShader->SetupTransformations(NULL, NULL, NULL, pkBuffData,
            m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        // Set the shader programs
        // This is to give the shader final 'override' authority
        uiRet = m_spLegacyDefaultShader->SetupShaderPrograms(NULL, NULL, NULL, pkBuffData,
            m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        assert(pkSrcIB);

        m_pkRenderState->CommitShaderConstants();

        m_pkD3DDevice9->DrawIndexedPrimitive(D3DPT_LINELIST,
            pkBuffData->GetBaseVertexIndex(), 0,
            pkBuffData->GetVertCount(), 0, uiConn / 2);

        uiMetricDPCalls++;
        ((void)0);

        // Perform any post-rendering steps
        uiRet = m_spLegacyDefaultShader->PostRender(NULL, NULL, NULL, pkBuffData,
            m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        // Inform the shader to move to the next pass
        uiRemainingPasses = m_spLegacyDefaultShader->NextPass();
    }

    // PostProcess the pipeline
    m_spLegacyDefaultShader->PostProcessPipeline(NULL, NULL, pkBuffData, 
        m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    ((void)0);
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076B160 XB1.2.1 0x825BF818 PC1.2 0x008A4080 PC1.1 0x006CFE90 PC1.0 0x006CFE60 XB1.0 ?.
void NiDX9Renderer::Do_RenderScreenTexture(NiScreenTexture* pkScreenTexture)
{
    if (m_bDeviceLost || !pkScreenTexture || !pkScreenTexture->GetNumScreenRects())
        return;
    NiPropertyState* pkOldProp = m_pkCurrProp;
    NiDynamicEffectState* pkOldEffects = m_pkCurrEffects;

    // Set up special set of properties (with CTD) for screen textures
    if (m_spScreenTexturePropertyState == 0)
    {
        m_spScreenTexturePropertyState = new NiPropertyState;

        // use vertex colors
        NiVertexColorProperty* pkVertex = new NiVertexColorProperty;
        pkVertex->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
        pkVertex->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
        m_spScreenTexturePropertyState->SetProperty(pkVertex);

        // use alpha blending
        NiAlphaProperty* pkAlpha = new NiAlphaProperty;
        pkAlpha->SetAlphaBlending(true);
        pkAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
        pkAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
        m_spScreenTexturePropertyState->SetProperty(pkAlpha);

        // disable z-buffering
        NiZBufferProperty* pkZBuf = new NiZBufferProperty;
        pkZBuf->SetZBufferTest(false);
        pkZBuf->SetZBufferWrite(false);
        m_spScreenTexturePropertyState->SetProperty(pkZBuf);
    }
    m_spScreenTexturePropertyState->SetProperty(pkScreenTexture->GetTexturingProperty());
    m_pkCurrProp = m_spScreenTexturePropertyState;
    m_pkCurrEffects = NULL;

    // Place object in default group if it is not already in a group
    m_pkGeometryGroupManager->AddObjectToGroup(m_pkDefaultGroup,
        pkScreenTexture);
    PackScreenTextureGeomBuffer(pkScreenTexture);

    NiTransform kWorld;
    kWorld.m_Rotate = NiMatrix3::IDENTITY;
    kWorld.m_Translate = NiPoint3::ZERO;
    kWorld.m_fScale = 1.0f;
    NiBound kWorldBound;
    DrawPrimitive(NULL, NULL, NULL, *(const NiTransform*)&kWorld,
        kWorldBound, pkScreenTexture->GetRendererData());
    m_spScreenTexturePropertyState->SetProperty(NiTexturingProperty::GetDefault());
    m_pkCurrProp = pkOldProp;
    m_pkCurrEffects = pkOldEffects;
}

// GLOBAL PC1.2.1 0x00B3F828 XB1.2.1 ? PC1.2 0x00BA4728 PC1.1 0x00B01B80 PC1.0 0x00AE7F00 XB1.0 ?. Name src: inferred
static char g_acRendererCreateError[0x100];
#ifdef VIBLIVION
const char* NiDX9RendererCreateError() { return g_acRendererCreateError; }   // for Renderer.cpp's message
#endif

// Copies a renderer creation error message.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00761A90 XB1.2.1 ? PC1.2 0x0089AA10 PC1.1 0x006C6650 PC1.0 0x006C6530 XB1.0 ?.
void SetRendererCreateError(const char* message)
{
    if (message)
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        strncpy_s(g_acRendererCreateError, 0x100, message, 0xFF);
#else
        strncpy(g_acRendererCreateError, message, 0xFF)[0xFF] = 0;
#endif
    else
        g_acRendererCreateError[0] = 0;
}

// GLOBAL PC1.2.1 0x00B42160 XB1.2.1 ? PC1.2 0x00BA3560 PC1.1 0x00B007BC PC1.0 0x00AE6B04 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiDX9SystemDesc* g_pkSystemDesc;
// GLOBAL PC1.2.1 0x00B420E6 XB1.2.1 ? PC1.2 0x00BA34E6 PC1.1 0x00B007A4 PC1.0 0x00AE6AEC XB1.0 ?. Name src: inferred
bool g_bNVPerfHUD;

extern char g_acRendererCreateError[256];

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiDX9Renderer::SetLastErrorString(const char* pcStr)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    strncpy_s(g_acRendererCreateError, 256, pcStr, 255);
#else
    strncpy(g_acRendererCreateError, pcStr, 255)[255] = 0;
#endif
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline D3DSWAPEFFECT NiDX9Renderer::GetSwapEffect(UInt32 eMode,
    UInt32 uiFBMode)
{
    // Must use discard with a multisampled framebuffer
    if ((uiFBMode != 0) && (uiFBMode != 1))
        return D3DSWAPEFFECT_DISCARD;

    switch (eMode)
    {
    case 1:
        return D3DSWAPEFFECT_DISCARD;
    case 2:
        return D3DSWAPEFFECT_FLIP;
    case 3:
        return D3DSWAPEFFECT_COPY;
    default:
        return D3DSWAPEFFECT_DISCARD;
    }
}

extern UInt32 FrameBufferFormatToD3D(UInt32 index);

// Name & locals src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00761E60 XB1.2.1 0x825B4900 PC1.2 0x0089AD60 PC1.1 0x006C6AD0 PC1.0 0x006C69B0 XB1.0 ?.
bool NiDX9Renderer::InitializePresentParams(void* kWndDevice, UInt32 uiWidth, UInt32 uiHeight, UInt32 uiUseFlags, UInt32 uiFBMode, UInt32 eFBFormat, UInt32 eDSFormat, UInt32 uiBackBufferCount, UInt32 eSwapEffect, UInt32 uiRefreshRate, UInt32 ePresentationInterval, D3DPRESENT_PARAMETERS& kD3DPresentParams)
{
    // Assumes that the following members are valid at call time:
    // m_pkDeviceInfo
    // m_uiAdapter, m_eDevType
    // m_kWndDevice

    bool bWindowed = (uiUseFlags & USE_FULLSCREEN) ? false : true;

    const D3DCAPS9& kD3dCaps9 = m_pkDeviceDesc->m_kD3DCaps9;

    unsigned int uiBitDepth = 32;
    if (uiUseFlags & USE_16BITBUFFERS)
        uiBitDepth = 16;

    // If eFBFormat is UNKNOWN, then the renderer must come up with the best
    // format, based on supported formats in the hardware
    if (eFBFormat == FBFMT_UNKNOWN)
    {
        eFBFormat = m_pkDeviceDesc->GetDisplayFormatIndex(bWindowed,
            uiBitDepth);
        if (eFBFormat == 0)
        {
            SetLastErrorString("Creation failed: Could not find desired "
                "framebuffer format");
            Warning("NiDX9Renderer::Initialize> No matching "
                "framebuffer format available\n");

            return false;
        }
    }

    UInt32 eD3DFBFormat = FrameBufferFormatToD3D(eFBFormat);

    if (eDSFormat == 0)
    {
        eDSFormat = m_pkDeviceDesc->GetNearestDepthStencilFormat(
            eD3DFBFormat, eD3DFBFormat, uiBitDepth, uiUseFlags & USE_STENCIL);
        if (eDSFormat == 0)
        {
            SetLastErrorString("Creation failed: Could not find desired "
                "depth/stencil format");
            Warning("NiDX9Renderer::Initialize> No matching "
                "depth/stencil format available\n");

            return false;
        }
    }

    memset((void*)&kD3DPresentParams, 0, sizeof(kD3DPresentParams));

    kD3DPresentParams.BackBufferWidth = uiWidth;
    kD3DPresentParams.BackBufferHeight = uiHeight;

    kD3DPresentParams.BackBufferFormat = (D3DFORMAT)eD3DFBFormat;

    kD3DPresentParams.MultiSampleType = GetMultiSampleType(uiFBMode);
    if (kD3DPresentParams.MultiSampleType == D3DMULTISAMPLE_NONMASKABLE)
    {
        kD3DPresentParams.MultiSampleQuality =
            (uiFBMode & ~FBMODE_MULTISAMPLES_NONMASKABLE);
    }
    else
    {
        kD3DPresentParams.MultiSampleQuality = 0;
    }

    kD3DPresentParams.AutoDepthStencilFormat = (D3DFORMAT)eDSFormat;

    kD3DPresentParams.EnableAutoDepthStencil =
        (uiUseFlags & USE_MANUALDEPTHSTENCIL) ? false : true;

    kD3DPresentParams.BackBufferCount = uiBackBufferCount;

    kD3DPresentParams.Windowed = bWindowed;

    kD3DPresentParams.SwapEffect = GetSwapEffect(eSwapEffect, uiFBMode);
    kD3DPresentParams.Flags = (uiFBMode == FBMODE_LOCKABLE)
        ? D3DPRESENTFLAG_LOCKABLE_BACKBUFFER : 0;

    kD3DPresentParams.hDeviceWindow = (HWND)kWndDevice;

    kD3DPresentParams.FullScreen_RefreshRateInHz = uiRefreshRate;
    kD3DPresentParams.PresentationInterval =
        GetPresentInterval(ePresentationInterval);

    ///////////////////////
    // Multisample Validate
    DWORD uiQualityLevels;
    HRESULT eD3dRet = g_pkD3D9->CheckDeviceMultiSampleType(m_uiAdapter,
        m_eDevType, kD3DPresentParams.BackBufferFormat,
        kD3DPresentParams.Windowed, kD3DPresentParams.MultiSampleType,
        &uiQualityLevels);

    if (FAILED(eD3dRet))
    {
        Warning("NiDX9Renderer::Initialize> Could not support "
            "requested antialiasing mode - disabling\n");
        kD3DPresentParams.MultiSampleType = D3DMULTISAMPLE_NONE;
    }
    else if (uiQualityLevels <= kD3DPresentParams.MultiSampleQuality)
    {
        kD3DPresentParams.MultiSampleQuality = uiQualityLevels - 1;
    }

    ///////////////////////////////////
    // Backbuffer number validate
    // This cannot be fully validated until we create the device, but we'll
    // avoid at least one iteration by validating the basic range
    if (kD3DPresentParams.BackBufferCount == 0)
        kD3DPresentParams.BackBufferCount = 1;
    else if (kD3DPresentParams.BackBufferCount > 3)
        kD3DPresentParams.BackBufferCount = 3;

    unsigned int uiRequestedRefresh 
        = kD3DPresentParams.FullScreen_RefreshRateInHz;

    ///////////////////////////////////
    // Fullscreen display mode validate (including refresh rate)
    // Iterate over all modes, looking for a match - will return a

    if (kD3DPresentParams.Windowed)
    {
        kD3DPresentParams.FullScreen_RefreshRateInHz = 0;
    }
    else
    {
        if (!((NiDX9AdapterDesc*)m_pkAdapterDesc)->GetMatchingMode(
            kD3DPresentParams.BackBufferFormat,
            kD3DPresentParams.BackBufferWidth,
            kD3DPresentParams.BackBufferHeight,
            &kD3DPresentParams.FullScreen_RefreshRateInHz))
        {
#if defined(VIBLIVION_SDL) && !defined(__SWITCH__)
            // Fullscreen is a borderless window over the desktop that Present scales into: any size works.
            kD3DPresentParams.FullScreen_RefreshRateInHz = 0;
#else
            SetRendererCreateError("Creation failed: Could not match desired "
                "fullscreen mode");
            Warning("NiDX9Renderer::Initialize> Could not find "
                "matching fullscreen display mode\n");

            return false;
#endif
        }

        if (uiRequestedRefresh
            != kD3DPresentParams.FullScreen_RefreshRateInHz)
        {
            Warning("NiDX9Renderer::Initialize> Could not match "
                "requested fullscreen refresh rate - using closest\n");
        }
    }

    ////////////////////////////
    // Present Interval Validate
    if (kD3DPresentParams.Windowed)
    {
        kD3DPresentParams.PresentationInterval =
            D3DPRESENT_INTERVAL_IMMEDIATE;
    }
    else if (!(kD3DPresentParams.PresentationInterval &
        kD3dCaps9.PresentationIntervals))
    {
        kD3DPresentParams.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
    }

    return true;
}

NiDX9Renderer::FilterSettings NiDX9Renderer::ms_akD3DFilterMapping[NiTexturingProperty::FILTER_MAX_MODES];
NiDX9Renderer::AddressSettings NiDX9Renderer::ms_akD3DAddressMapping[NiTexturingProperty::CLAMP_MAX_MODES];

// GLOBAL PC1.2.1 0x00B4215C XB1.2.1 ? PC1.2 0x00BA355C PC1.1 0x00B007B8 PC1.0 0x00AE6B00 XB1.0 ?. Name src: Gamebryo 2.3.0.1
UInt32 g_uiProjectedTextureFlags;

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00762110 XB1.2.1 0x825B7450 PC1.2 0x0089B010 PC1.1 0x006C6D80 PC1.0 0x006C6C60 XB1.0 ?.
bool NiDX9Renderer::QueryDeviceCaps(const D3DPRESENT_PARAMETERS& kPresentParams)
{
    // Device capability initialization
    HRESULT hr = m_pkD3DDevice9->GetDeviceCaps(&m_kD3DCaps9);

    if (FAILED(hr))
    {
        SetLastErrorString("Creation failed: Could not query device caps");
        Warning("NiDX9Renderer::Initialize> Could not query device caps "
            "- FAILING\n");
        return false;
    }

    // The device must be able to handle 2-texture, 2-stage multitexture for
    // now, as we assume it.
    if ((m_kD3DCaps9.MaxTextureBlendStages < 2) ||
        (m_kD3DCaps9.MaxSimultaneousTextures < 2))
    {
        SetLastErrorString("Creation failed: Device does not support "
            "single-pass multi-texture");
        Warning("NiDX9Renderer::Initialize> Device does not support single-pass "
            "multi-texture - FAILING\n");
        return false;
    }

    m_uiRendFlags = 0;

    if ((m_kD3DCaps9.TextureCaps & D3DPTEXTURECAPS_POW2) == 0)
        m_uiRendFlags |= CAPS_NONPOW2_TEXT;
    else if (m_kD3DCaps9.TextureCaps & D3DPTEXTURECAPS_NONPOW2CONDITIONAL)
        m_uiRendFlags |= CAPS_NONPOW2_CONDITIONAL_TEXT;

    m_uiHWBones = m_kD3DCaps9.MaxVertexBlendMatrices;

    // Software vertex processing allows 4 "HW" bones
    if (m_bSWVertexCapable && !m_bSWVertexSwitchable)
        m_uiHWBones = 4;

    if (m_uiHWBones >= 4)
        m_uiRendFlags |= CAPS_HARDWARESKINNING;

    m_uiMaxStreams = m_kD3DCaps9.MaxStreams;
    m_uiMaxPixelShaderVersion = m_kD3DCaps9.PixelShaderVersion;
    m_uiMaxVertexShaderVersion = m_kD3DCaps9.VertexShaderVersion;
    m_bMipmapCubeMaps =
        (m_kD3DCaps9.TextureCaps & D3DPTEXTURECAPS_MIPCUBEMAP) != 0;
    m_bDynamicTexturesCapable =
        (m_kD3DCaps9.Caps2 & D3DCAPS2_DYNAMICTEXTURES) != 0;
    m_uiMaxNumRenderTargets =
        (kPresentParams.MultiSampleType != D3DMULTISAMPLE_NONE ? 1 :
        m_kD3DCaps9.NumSimultaneousRTs);
    m_bIndependentBitDepths = (m_kD3DCaps9.PrimitiveMiscCaps &
        D3DPMISCCAPS_MRTINDEPENDENTBITDEPTHS) != 0;
    m_bMRTPostPixelShaderBlending = (m_kD3DCaps9.PrimitiveMiscCaps &
        D3DPMISCCAPS_MRTPOSTPIXELSHADERBLENDING) != 0;

    // Setup the default shader version information
    m_kShaderLibraryVersion.SetSystemPixelShaderVersion(
        m_uiMaxPixelShaderVersion);
    m_kShaderLibraryVersion.SetMinPixelShaderVersion(D3DPS_VERSION(0, 0));
    m_kShaderLibraryVersion.m_uiRequestedPixelShaderVersion =
        m_uiMaxPixelShaderVersion;
    m_kShaderLibraryVersion.SetSystemVertexShaderVersion(
        m_uiMaxVertexShaderVersion);
    m_kShaderLibraryVersion.SetMinVertexShaderVersion(D3DVS_VERSION(0, 0));
    m_kShaderLibraryVersion.m_uiRequestedVertexShaderVersion =
        m_uiMaxVertexShaderVersion;
    m_kShaderLibraryVersion.SetSystemUserVersion(D3DVS_VERSION(0, 0));
    m_kShaderLibraryVersion.SetMinUserVersion(D3DVS_VERSION(0, 0));
    m_kShaderLibraryVersion.m_uiRequestedUserVersion = D3DVS_VERSION(0, 0);
    m_kShaderLibraryVersion.SetPlatform(2);

    NiD3DPass::SetMaxTextureBlendStages(
        m_kD3DCaps9.MaxTextureBlendStages);
    NiD3DPass::SetMaxSimultaneousTextures(
        m_kD3DCaps9.MaxSimultaneousTextures);

    if (m_uiMaxPixelShaderVersion >= D3DPS_VERSION(2, 0))
        NiD3DPass::SetMaxSamplers(16);
    else
        NiD3DPass::SetMaxSamplers(m_kD3DCaps9.MaxTextureBlendStages);

    // Address mappings
    ms_akD3DAddressMapping[NiTexturingProperty::WRAP_S_WRAP_T].m_eU =
        D3DTADDRESS_WRAP;
    ms_akD3DAddressMapping[NiTexturingProperty::WRAP_S_WRAP_T].m_eV =
        D3DTADDRESS_WRAP;
    ms_akD3DAddressMapping[NiTexturingProperty::WRAP_S_CLAMP_T].m_eU =
        D3DTADDRESS_WRAP;
    ms_akD3DAddressMapping[NiTexturingProperty::WRAP_S_CLAMP_T].m_eV =
        D3DTADDRESS_CLAMP;
    ms_akD3DAddressMapping[NiTexturingProperty::CLAMP_S_WRAP_T].m_eU =
        D3DTADDRESS_CLAMP;
    ms_akD3DAddressMapping[NiTexturingProperty::CLAMP_S_WRAP_T].m_eV =
        D3DTADDRESS_WRAP;
    ms_akD3DAddressMapping[NiTexturingProperty::CLAMP_S_CLAMP_T].m_eU =
        D3DTADDRESS_CLAMP;
    ms_akD3DAddressMapping[NiTexturingProperty::CLAMP_S_CLAMP_T].m_eV =
        D3DTADDRESS_CLAMP;

    // FILTER_NEAREST
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_NEAREST].m_eMag =
        D3DTEXF_POINT;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_NEAREST].m_eMin =
        D3DTEXF_POINT;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_NEAREST].m_eMip =
        D3DTEXF_NONE;
    //  FILTER_BILERP
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_BILERP].m_eMag =
        D3DTEXF_LINEAR;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_BILERP].m_eMin =
        D3DTEXF_LINEAR;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_BILERP].m_eMip =
        D3DTEXF_NONE;
    //  FILTER_TRILERP
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_TRILERP].m_eMag =
        D3DTEXF_LINEAR;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_TRILERP].m_eMin =
        D3DTEXF_LINEAR;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_TRILERP].m_eMip =
        D3DTEXF_LINEAR;
    //  FILTER_NEAREST_MIPNEAREST
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_NEAREST_MIPNEAREST].m_eMag =
        D3DTEXF_POINT;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_NEAREST_MIPNEAREST].m_eMin =
        D3DTEXF_POINT;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_NEAREST_MIPNEAREST].m_eMip =
        D3DTEXF_POINT;
    //  FILTER_NEAREST_MIPLERP
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_NEAREST_MIPLERP].m_eMag =
        D3DTEXF_POINT;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_NEAREST_MIPLERP].m_eMin =
        D3DTEXF_POINT;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_NEAREST_MIPLERP].m_eMip =
        D3DTEXF_LINEAR;
    //  FILTER_BILERP_MIPNEAREST
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_BILERP_MIPNEAREST].m_eMag =
        D3DTEXF_LINEAR;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_BILERP_MIPNEAREST].m_eMin =
        D3DTEXF_LINEAR;
    ms_akD3DFilterMapping[NiTexturingProperty::FILTER_BILERP_MIPNEAREST].m_eMip =
        D3DTEXF_POINT;

    // Projected
    if (m_kD3DCaps9.TextureCaps & D3DPTEXTURECAPS_PROJECTED)
        g_uiProjectedTextureFlags = D3DTTFF_COUNT3 | D3DTTFF_PROJECTED;
    else
        g_uiProjectedTextureFlags = D3DTTFF_COUNT2;

    return true;
}

// The onscreen target map holds its groups through smart pointers.
// Type location src: inferred.
class NiDX9OnscreenRTGMap
    : public NiTPointerMap<void*, NiPointer<NiRenderTargetGroup> >
{
public:
    // Gamebryo 2.0 SetAt: an existing item is cleared and set again.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00768980 XB1.2.1 ? PC1.2 0x008A18D0 PC1.1 0x006E0810 PC1.0 0x006E0870 XB1.0 ?.
    void SetAt(void* kKey, NiPointer<NiRenderTargetGroup> spValue)
    {
        UInt32 uiIndex = KeyToHashIndex(kKey);
        NiTMapItem<void*, NiPointer<NiRenderTargetGroup> >* pkItem = m_ppkHashTable[uiIndex];
        while (pkItem)
        {
            if (IsKeysEqual(kKey, pkItem->m_key))
            {
                ClearValue(pkItem);
                StoreValue(pkItem, kKey, spValue);
                return;
            }
            pkItem = pkItem->m_pkNext;
        }
        pkItem = NewItem();
        StoreValue(pkItem, kKey, spValue);
        pkItem->m_pkNext = m_ppkHashTable[uiIndex];
        m_ppkHashTable[uiIndex] = pkItem;
        m_uiCount++;
    }

    // The map is really NiTPointerMap<void*, NiRenderTargetGroup*>. A NiPointer by value fit its raw-pointer
    // SetValue on x86, but x64 passes it by address, which stored a stack address in the map.
    void StoreValue(NiTMapItem<void*, NiPointer<NiRenderTargetGroup> >* pkItem, void* kKey,
        const NiPointer<NiRenderTargetGroup>& spValue)
    {
#ifdef VIBLIVION
        // The map's reference keeps the default group alive (m_spDefaultRenderTargetGroup is raw here); never released.
        pkItem->m_key = kKey;
        NiRenderTargetGroup* pkGroup = spValue;
        if (pkGroup)
            pkGroup->IncRefCount();
        *reinterpret_cast<NiRenderTargetGroup**>(&pkItem->m_val) = pkGroup;
#else
        SetValue(pkItem, kKey, spValue);
#endif
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x007B2600 XB1.2.1 ? PC1.2 F0x004A1A70 PC1.1 F0x006909F0 PC1.0 F0x008563F0 XB1.0 ?.
    void GetNextRTG(NiTMapIterator& pos, void*& key,
        NiPointer<NiRenderTargetGroup>& value) const
    {
        NiTMapItem<void*, NiPointer<NiRenderTargetGroup> >* item =
            static_cast<NiTMapItem<void*, NiPointer<NiRenderTargetGroup> >*>(
            pos);
        key = item->m_key;
        value = item->m_val;
        if (item->m_pkNext)
        {
            pos = item->m_pkNext;
            return;
        }
        UInt32 bucket = KeyToHashIndex(item->m_key) + 1;
        while (bucket < m_uiHashSize)
        {
            if (m_ppkHashTable[bucket])
            {
                pos = m_ppkHashTable[bucket];
                return;
            }
            ++bucket;
        }
        pos = 0;
    }
};

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Set while rendering with a horizontal clip plane: world-space view, near plane replaced by the plane; absent in 1.2.
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00B00780 PC1.0 0x00AE6AC8 XB1.0 ?. Name src: inferred
bool g_bClipPlaneEnabled;
// Height of that clip plane.
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00B007A8 PC1.0 0x00AE6AF0 XB1.0 ?. Name src: inferred
float g_fClipPlaneHeight;
#endif

// Name src: EXE. Args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076A1C0 XB1.2.1 0x825BCBB0 PC1.2 0x008A30E0 PC1.1 0x006CEE50 PC1.0 0x006CEE20 XB1.0 ?.
bool NiDX9Renderer::Initialize(UInt32 uiWidth, UInt32 uiHeight, UInt32 uiUseFlags, HWND kWndDevice, HWND kWndFocus, UInt32 uiAdapter, UInt32 eDesc, UInt32 eFBFormat, UInt32 eDSFormat, UInt32 ePresentationInterval, UInt32 eSwapEffect, UInt32 uiFBMode, UInt32 uiBackBufferCount, UInt32 uiRefreshRate)
{
    m_uiCreationWidth = uiWidth;
    m_uiCreationHeight = uiHeight;
    m_uiCreationUseFlags = uiUseFlags;
    m_kCreationWndDevice = kWndDevice;
    m_kCreationWndFocus = kWndFocus;
    m_uiCreationAdapter = uiAdapter;
    m_eCreationDesc = eDesc;
    m_eCreationFBFormat = eFBFormat;
    m_eCreationDSFormat = eDSFormat;
    m_eCreationPresentationInterval = ePresentationInterval;
    m_eCreationSwapEffect = eSwapEffect;
    m_uiCreationFBMode = uiFBMode;
    m_uiCreationBackBufferCount = uiBackBufferCount;
    m_uiCreationRefreshRate = uiRefreshRate;

#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: clears the externally supplied device override before creating.
    g_bClipPlaneEnabled = false;
    g_fClipPlaneHeight = 0.0f;
#endif

    GetSystemDesc();

    //  Adapter
    m_uiAdapter = uiAdapter;

    m_kWndDevice = (void*)kWndDevice;
    m_kWndFocus = (void*)kWndFocus;

    if (!ExpandDeviceType(eDesc, m_uiDevType, m_uiBehaviorFlags))
    {
        SetLastErrorString("Creation failed: Invalid 3D device type");
        Error("NiDX9Renderer::Initialize> Invalid device ID specified - "
            "FAILING\n");

        return false;
    }

    if (uiUseFlags & USE_FPU_PRESERVE)
        m_uiBehaviorFlags |= D3DCREATE_FPU_PRESERVE;

    if (uiUseFlags & USE_MULTITHREADED)
        m_uiBehaviorFlags |= D3DCREATE_MULTITHREADED;

    m_pkAdapterDesc = (void*)g_pkSystemDesc->GetAdapter(m_uiAdapter);

    if (!m_pkAdapterDesc)
    {
        SetLastErrorString("Creation failed: Invalid Adapter");
        Error("NiDX9Renderer::Initialize> Invalid Adapter specified - "
            "FAILING\n");

        return false;
    }

    m_pkDeviceDesc = (NiDX9DeviceDesc*)((const NiDX9AdapterDesc*)
        m_pkAdapterDesc)->GetDevice((D3DDEVTYPE)m_uiDevType);

    if (!m_pkDeviceDesc)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        SetRendererCreateError("Creation failed: Invalid 3D device type");
#else
        SetLastErrorString("Creation failed: Invalid 3D device type");
#endif
        Error("NiDX9Renderer::Initialize> Invalid device ID specified - "
            "FAILING\n");

        return false;
    }

    HRESULT eD3dRet;

    D3DPRESENT_PARAMETERS kD3DPresentParams;
    memset(&kD3DPresentParams, 0, sizeof(kD3DPresentParams));

    while (1)
    {
        Message("NiDX9Renderer::Initialize> Attempting to create "
            "rendering device\n");

        if (!g_pkSystemDesc->GetAdapter(m_uiAdapter)->GetDevice(
            (D3DDEVTYPE)m_uiDevType))
        {
            SetLastErrorString(
                "Creation failed: Requested device not valid");
            Warning("NiDX9Renderer::Initialize> No device of specified "
                "type \n");
        }
        else
        {
            if (InitializePresentParams(m_kWndDevice, uiWidth, uiHeight,
                uiUseFlags, uiFBMode, eFBFormat, eDSFormat, uiBackBufferCount,
                eSwapEffect, uiRefreshRate, ePresentationInterval,
                kD3DPresentParams))
            {
                // Cache the backbuffer count (Validate may change it)
                uiBackBufferCount = kD3DPresentParams.BackBufferCount;

                // Route the device through NVPerfHUD when it is present.
                g_bNVPerfHUD = false;
                for (UInt32 i = 0; i < g_pkD3D9->GetAdapterCount(); i++)
                {
                    D3DADAPTER_IDENTIFIER9 kIdentifier;
                    g_pkD3D9->GetAdapterIdentifier(i, 0, &kIdentifier);
                    if (strcmp(kIdentifier.Description,
                        "NVIDIA NVPerfHUD") == 0)
                    {
                        m_uiAdapter = i;
                        m_uiDevType = D3DDEVTYPE_REF;
                        g_bNVPerfHUD = true;
                        break;
                    }
                }

                //  Create the device
                eD3dRet = g_pkD3D9->CreateDevice(m_uiAdapter, m_eDevType,
                    (HWND)m_kWndFocus, m_uiBehaviorFlags, &kD3DPresentParams,
                    &m_pkD3DDevice9);

                m_bWidescreen = (kD3DPresentParams.BackBufferHeight * 100) /
                    (kD3DPresentParams.BackBufferWidth * 100) != 75;

                if (SUCCEEDED(eD3dRet))
                    break;

                // If the call failed and D3D changed the backbuffer count
                // for us in the creation call, then we should try again with
                // the new (valid) backbuffer count
                if (uiBackBufferCount != kD3DPresentParams.BackBufferCount)
                {
                    Warning("NiDX9Renderer::Initialize> Specified number of "
                        "backbuffers was invalid - trying fewer "
                        "backbuffers\n");

                    eD3dRet = g_pkD3D9->CreateDevice(m_uiAdapter,
                        m_eDevType, (HWND)m_kWndFocus, m_uiBehaviorFlags,
                        &kD3DPresentParams, &m_pkD3DDevice9);

                    if (SUCCEEDED(eD3dRet))
                        break;
                }
            }
        }

        if (eDesc == DEVDESC_REF)
        {
            SetLastErrorString("Creation failed: Could not create "
                "reference device");
            Error("NiDX9Renderer::Initialize> Could not create requested "
                "reference device - FAILING\n");

            return false;
        }

        // Try the next "lower" device type
        eDesc = eDesc + 1;

        // We do _not_ fall back to the reference device automatically -
        // an app must request it specifically
        if (eDesc == DEVDESC_REF)
        {
            // do not change error string - earlier functions set better
            // error messages
            Error("NiDX9Renderer::Initialize> Could not create hardware "
                "device of any type - FAILING\n");

            return false;
        }

        Warning("NiDX9Renderer::Initialize> Could not create device of "
            "desired type - trying next-lower device type\n");

        if (!ExpandDeviceType(eDesc, m_uiDevType, m_uiBehaviorFlags))
        {
            SetRendererCreateError("Creation failed: Invalid 3D device type");
            Error("NiDX9Renderer::Initialize> Invalid device ID specified - "
                "FAILING\n");

            return false;
        }
    }

    if (!m_pkD3DDevice9)
    {
        SetLastErrorString("Creation failed: Could not create hardware "
            "device");
        Error("NiDX9Renderer::Initialize> Could not create device of any "
            "type - FAILING\n");

        return false;
    }

    if (!QueryDeviceCaps(kD3DPresentParams))
    {
        // do not set error string - InitializeDeviceCaps will set it
        return false;
    }

    // Store info about software vertex processing
    m_bSWVertexCapable = 
        ((m_uiBehaviorFlags & D3DCREATE_HARDWARE_VERTEXPROCESSING) == 0);
    m_bSWVertexSwitchable =
        ((m_uiBehaviorFlags & D3DCREATE_MIXED_VERTEXPROCESSING) != 0);

    // Add info to the current onscreen render target
    Ni2DBuffer* pkBackBuffer = NULL;
    NiDepthStencilBuffer* pkDepthBuffer = NULL;
    NiDX9ImplicitBufferData* pkBackData =
        NiDX9ImplicitBufferData::Create(
        m_pkD3DDevice9, kD3DPresentParams, pkBackBuffer);
    NiDX9ImplicitDepthStencilBufferData* pkDepthData = 
    NiDX9ImplicitDepthStencilBufferData::Create(
        m_pkD3DDevice9, pkDepthBuffer);

    m_spDefaultRenderTargetGroup = NiRenderTargetGroup::Create(1, this);
    m_spDefaultRenderTargetGroup->AttachBuffer(pkBackBuffer, 0);
    m_spDefaultRenderTargetGroup->AttachDepthStencilBuffer(pkDepthBuffer);

    ((NiDX9OnscreenRTGMap&)m_kOnscreenRenderTargetGroups).SetAt(
        (void*)kWndDevice,
        NiPointer<NiRenderTargetGroup>(m_spDefaultRenderTargetGroup));

    m_pkCurrRenderTargetGroup = m_spDefaultRenderTargetGroup;
    m_pkCurrOnscreenRenderTargetGroup = m_spDefaultRenderTargetGroup;

    if (!CreateTextureFormats())
    {
        // do not set error string - InitializeTextureDefaults will set it
        Error("NiDX9Renderer::Initialize> Could not initialize texture "
            "defaults - FAILING\n");

        return false;
    }

    // Create render state manager
    m_pkRenderState = NiDX9RenderState::Create(this, &m_kD3DCaps9, true);

    // Initialize the shader system
    InitializeShaderSystem(this);

    m_spLegacyDefaultShader = new NiD3DDefaultShader;
    m_spLegacyDefaultShader->Initialize(this);

    //  Create the vertex buffer manager
    m_pkVBManager = new NiDX9VertexBufferManager(m_pkD3DDevice9);
    assert(m_pkVBManager);

    //  Create the index buffer manager
    m_pkIBManager = new NiDX9IndexBufferManager(m_pkD3DDevice9);
    assert(m_pkIBManager);

    //  Create the texture manager
    m_pkTextureManager = new NiDX9TextureManager(this);
    assert(m_pkTextureManager);

    assert(pkBackData);

    // Create NiGeometryGroupManager
    m_pkGeometryGroupManager = NiD3DGeometryGroupManager::Create(
        m_pkD3DDevice9, m_pkVBManager);
    m_pkGeometryGroupManager->SetHWSkinning(
        (GetFlags() & CAPS_HARDWARESKINNING) != 0);

    // Create default groups
    m_pkDefaultGroup = (NiUnsharedGeometryGroup*)m_pkGeometryGroupManager->
        CreateGroup(NiGeometryGroupManager::UNSHARED);
    m_pkDynamicGroup = (NiDynamicGeometryGroup*)m_pkGeometryGroupManager->
        CreateGroup(NiGeometryGroupManager::DYNAMIC);

    // Lights initialization
    m_pkLightManager =
        new NiDX9LightManager(m_pkRenderState, m_pkD3DDevice9);

    if (pkBackData->m_kD3DPresentParams.MultiSampleType !=
        D3DMULTISAMPLE_NONE)
    {
        m_pkRenderState->SetAntiAlias(true);
    }

    // Camera initialization
    NiFrustum kFrust;
    kFrust.m_fLeft = kFrust.m_fBottom = -1.0f;
    kFrust.m_fRight = kFrust.m_fTop = 1.0f;
    kFrust.m_fNear = 0.1f;
    kFrust.m_fFar = 1.0f;

    NiRect<float> kPort;
    kPort.m_left = 0.0f;
    kPort.m_right = 1.0f;
    kPort.m_top = 1.0f;
    kPort.m_bottom = 0.0f;
    Do_SetCameraData(NiPoint3::ZERO, NiPoint3::UNIT_X, NiPoint3::UNIT_Y,
        NiPoint3::UNIT_Z, kFrust, kPort);

    return true;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NiNew -> new).
// FUNCTION PC1.2.1 0x00768470 XB1.2.1 0x825BEAD0 PC1.2 0x008A13C0 PC1.1 0x006CCF90 PC1.0 0x006CCE90 XB1.0 ?.
bool NiDX9Renderer::PrePackGeometryBuffer(NiGeometry* pkGeom, NiGeometryData* pkData, UInt16 usTriCount, UInt16 usMaxTriCount, const UInt16* pusIndexArray, const UInt16* pusArrayLengths, UInt16 usArrayCount, NiD3DShaderDeclaration* pkShaderDecl)
{
    NiGeometryBufferData* pkBuffData = (NiGeometryBufferData*)
        pkData->GetRendererData();
    assert(pkBuffData);
    if (pkBuffData->IsVBChipValid())
    {
        // Already packed?
        return true;
    }

    unsigned short usVertexCount = pkData->GetActiveVertexCount();
    unsigned short usMaxVertexCount = pkData->GetVertexCount();

    pkBuffData->SetVertCount(usVertexCount, usMaxVertexCount);
    pkBuffData->SetIndices(usTriCount, usMaxTriCount, pusIndexArray, 
        pusArrayLengths, usArrayCount);

    bool bSuccess = ReservePrepackedBufferSpace(pkBuffData, pkData, NULL, 
        pkShaderDecl);

    if (bSuccess)
    {
        unsigned int uiNumStreams = pkBuffData->GetStreamCount();
        for (unsigned int i = 0; i < uiNumStreams; i++)
        {
            // Each stream gets its own PrePack object
            NiVBBlock* pkBlock = pkBuffData->GetVBChip(i)->GetBlock();

            PrePackObject* pkPrePack = new PrePackObject;
            pkPrePack->m_pkData = pkData;
            pkPrePack->m_pkSkin = NULL;
            pkPrePack->m_pkPartition = NULL;
            pkPrePack->m_pkShaderDecl = pkShaderDecl;
            pkPrePack->m_uiBonesPerPartition = 0;
            pkPrePack->m_uiBonesPerVertex = 0;

            pkPrePack->m_pkBuffData = pkBuffData;
            pkPrePack->m_uiStream = i;

            PrePackObject* pkCurrentPrePack;
            if (m_kPrePackObjects.GetAt(pkBlock, pkCurrentPrePack))
                pkPrePack->m_pkNext = pkCurrentPrePack;
            else
                pkPrePack->m_pkNext = NULL;

            m_kPrePackObjects.SetAt(pkBlock, pkPrePack);
        }
    }

    return bSuccess;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert; NIASSERT -> assert; NiNew -> new).
// FUNCTION PC1.2.1 0x00768580 XB1.2.1 0x825BC0B8 PC1.2 0x008A14D0 PC1.1 0x006CD0A0 PC1.0 0x006CCFA0 XB1.0 ?.
bool NiDX9Renderer::PrePackSkinnedGeometryBuffer(NiGeometry* pkGeom, NiGeometryData* pkData, NiSkinInstance* pkSkin, NiD3DShaderDeclaration* pkShaderDecl, UInt32 uiBonesPerPartition, UInt32 uiBonesPerVertex)
{
    // Check for hardware skinning - should not prepack skinned if software
    assert(IsHardwareSkinned(pkGeom));

    //  Check partition for packing
    NiSkinPartition* pkSkinPartition = pkSkin->GetSkinPartition();
    assert(pkSkinPartition);
    NiSkinPartition::Partition* pkPartitionArray = 
        pkSkinPartition->GetPartitions();
    unsigned int uiNumPartitions = pkSkinPartition->GetPartitionCount();

    bool bReturn = true;
    for (unsigned int uiPartition = 0; uiPartition < uiNumPartitions; 
        uiPartition++)
    {
        NiSkinPartition::Partition* pkCurrPartition = 
            &pkPartitionArray[uiPartition];
        assert(pkCurrPartition);

        NiGeometryBufferData* pkBuffData = 
            (NiGeometryBufferData*)pkCurrPartition->m_pkBuffData;
        if (pkBuffData->IsVBChipValid())
        {
            //  Already packed?
            continue;
        }

        unsigned short usVertexCount = pkCurrPartition->m_usVertices;
        unsigned short usTriCount = pkCurrPartition->m_usTriangles;
        const unsigned short* pusIndexArray = 
            pkCurrPartition->m_pusTriList;
        const unsigned short* pusArrayLengths = 
            pkCurrPartition->m_pusStripLengths;
        unsigned short usArrayCount = pkCurrPartition->m_usStrips;

        pkBuffData->SetVertCount(usVertexCount, usVertexCount);
        pkBuffData->SetIndices(usTriCount, usTriCount, pusIndexArray, 
            pusArrayLengths, (usArrayCount == 0 ? 1 : usArrayCount));

        bool bSuccess = ReservePrepackedBufferSpace(pkBuffData, pkData, 
            pkCurrPartition, pkShaderDecl);

        if (bSuccess)
        {
            unsigned int uiNumStreams = pkBuffData->GetStreamCount();
            for (unsigned int i = 0; i < uiNumStreams; i++)
            {
                // Each stream gets its own PrePack object
                NiVBBlock* pkBlock = pkBuffData->GetVBChip(i)->GetBlock();

                PrePackObject* pkPrePack = new PrePackObject;
                pkPrePack->m_pkData = pkData;
                pkPrePack->m_pkSkin = pkSkin;
                pkPrePack->m_pkPartition = pkCurrPartition;
                pkPrePack->m_pkShaderDecl = pkShaderDecl;
                pkPrePack->m_uiBonesPerPartition = uiBonesPerPartition;
                pkPrePack->m_uiBonesPerVertex = uiBonesPerVertex;
                pkPrePack->m_pkNext = NULL;

                pkPrePack->m_pkBuffData = pkBuffData;
                pkPrePack->m_uiStream = i;

                PrePackObject* pkCurrentPrePack;
                if (m_kPrePackObjects.GetAt(pkBlock, pkCurrentPrePack))
                    pkPrePack->m_pkNext = pkCurrentPrePack;
                else
                    pkPrePack->m_pkNext = NULL;

                m_kPrePackObjects.SetAt(pkBlock, pkPrePack);
            }
        }
        else
        {
            bReturn = false;
        }
    }

    return bReturn;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00768E90 XB1.2.1 0x825BF4A8 PC1.2 0x008A1DA0 PC1.1 0x006CD9F0 PC1.0 0x006CD9C0 XB1.0 ?.
bool NiDX9Renderer::PrecacheGeometry(NiGeometry* geometry,
    UInt32 bonesPerPartition, UInt32 bonesPerVertex,
    NiD3DShaderDeclaration* declaration)
{
    if (!geometry || !geometry->IsKindOf(&NiTriBasedGeom::ms_RTTI))
        return false;

    NiGeometryData* data = geometry->GetModelData();
    NiSkinInstance* pkSkinInstance = geometry->GetSkinInstance();
    bool bHWSkinned = IsHardwareSkinned(geometry, 0);
    if (pkSkinInstance && !bHWSkinned)
        data->SetConsistency(NiGeometryData::VOLATILE);
    if (data->GetConsistency() == NiGeometryData::VOLATILE)
        return true;

    LockPrecacheCriticalSection();

    NiD3DShaderDeclaration* pkDecl = declaration;
    if (!pkDecl)
    {
        void* shader = NiShader::DynamicCast(&NiD3DShaderInterface::ms_RTTI,
            geometry->GetShader());
        if (shader)
            pkDecl = static_cast<NiD3DShaderInterface*>(shader)->GetShaderDecl();
    }

    m_pkGeometryGroupManager->AddObjectToGroup(static_cast<NiGeometryGroup*>(m_pkDefaultGroup), data, pkSkinInstance,
        bHWSkinned, bonesPerPartition, bonesPerVertex);

    bool success = false;
    if (bHWSkinned)
    {
        success = PrePackSkinnedGeometryBuffer(geometry, data, pkSkinInstance,
            pkDecl, bonesPerPartition, bonesPerVertex);
    }
    else
    {
        if (NiRTTI::IsObjectOfRTTIType(&NiTriShape::ms_RTTI, geometry))
        {
            NiTriShapeData* shapeData = static_cast<NiTriShapeData*>(data);
            UInt16 usActive = shapeData->GetActiveTriangleCount();
            UInt16 usMaxTriCount = shapeData->GetTriangleCount();
            const UInt16* pusIndexArray = shapeData->GetTriList();
            success = PrePackGeometryBuffer(geometry, data, usActive,
                usMaxTriCount, pusIndexArray, 0, 1, pkDecl);
        }
        else if (NiRTTI::IsObjectOfRTTIType(&NiTriStrips::ms_RTTI, geometry))
        {
            NiTriStripsData* stripData = static_cast<NiTriStripsData*>(data);
            UInt16 usActive = stripData->GetActiveTriangleCount();
            UInt16 usMaxTriCount = stripData->GetTriangleCount();
            const UInt16* pusIndexArray = stripData->GetStripLists();
            const UInt16* pusArrayLengths = stripData->GetStripLengths();
            UInt16 usArrayCount = stripData->m_usStrips;
            success = PrePackGeometryBuffer(geometry, data, usActive,
                usMaxTriCount, pusIndexArray, pusArrayLengths, usArrayCount, pkDecl);
        }
    }

    UnlockPrecacheCriticalSection();
    return success;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076D4F0 XB1.2.1 ? PC1.2 0x008A61E0 PC1.1 0x006D2130 PC1.0 0x006D2120 XB1.0 ?.
bool NiDX9DepthStencilBufferData::HasValidDepthBuffer() const
{
    if (m_pkPixelFormat && m_pkSurface)
    {
        unsigned int uiBits = m_pkPixelFormat->GetBits(
            NiPixelFormat::COMP_DEPTH);
        if (uiBits > 0)
            return true;
        else
            return false;
    }
    else
    {
        return false;
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076D510 XB1.2.1 ? PC1.2 0x008A6200 PC1.1 0x006D2150 PC1.0 0x006D2140 XB1.0 ?.
bool NiDX9DepthStencilBufferData::HasValidStencilBuffer() const
{
    if (m_pkPixelFormat && m_pkSurface)
    {
        unsigned int uiBits = m_pkPixelFormat->GetBits(
            NiPixelFormat::COMP_STENCIL);
        if (uiBits > 0)
            return true;
        else
            return false;
    }
    else
    {
        return false;
    }
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00764C70 XB1.2.1 0x825B7B38 PC1.2 0x0089DBC0 PC1.1 0x006C9960 PC1.0 0x006C9860 XB1.0 ?.
void NiDX9Renderer::Do_ClearBuffer(const NiRect<float>* pkR, unsigned int uiMode)
{
    if (!uiMode || m_bDeviceLost)
        return;

    UInt32 width = m_pkCurrRenderTargetGroup->GetWidth(0);
    UInt32 height = m_pkCurrRenderTargetGroup->GetHeight(0);

    D3DRECT clear;
    if (pkR)
    {
        float fW = (float)width;
        float fH = (float)height;
        clear.x1 = (SInt32)(fW * pkR->m_left);
        clear.y1 = (SInt32)(fH * (1.0f - pkR->m_top));
        clear.x2 = (SInt32)(fW * pkR->m_right);
        clear.y2 = (SInt32)(fH * (1.0f - pkR->m_bottom));
    }
    else
    {
        clear.x1 = 0;
        clear.y1 = 0;
        clear.x2 = (SInt32)width;
        clear.y2 = (SInt32)height;
    }

    UInt32 flags = uiMode & 1;
    NiDX9DepthStencilBufferData* pkDSData =
        NiDynamicCast(NiDX9DepthStencilBufferData,
            (NiDX92DBufferData*)m_pkCurrRenderTargetGroup->GetDepthStencilBufferRendererData());
    if (pkDSData)
    {
        flags |= (uiMode & 4) && pkDSData->HasValidDepthBuffer() ? 2 : 0;
        flags |= (uiMode & 2) && pkDSData->HasValidStencilBuffer() ? 4 : 0;
    }

    D3DVIEWPORT9 saved;
    static_cast<rhi::Device*>(m_pkD3DDevice)->GetViewport(&saved);
    m_kD3DPort.Width = m_pkCurrRenderTargetGroup->GetWidth(0);
    m_kD3DPort.Height =
        m_pkCurrRenderTargetGroup->GetHeight(0);
    static_cast<rhi::Device*>(m_pkD3DDevice)->SetViewport(&m_kD3DPort);
    static_cast<rhi::Device*>(m_pkD3DDevice)->Clear(1, &clear, flags, m_uiBackgroundColor, m_fZClear,
        m_uiStencilClear);
    static_cast<rhi::Device*>(m_pkD3DDevice)->SetViewport(&saved);
}

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00762640 XB1.2.1 0x825B80B0 PC1.2 0x0089B540 PC1.1 0x006C72C0 PC1.0 0x006C71A0 XB1.0 ?.
void NiDX9Renderer::Do_SetCameraData(const NiPoint3& kWorldLoc,
    const NiPoint3& kWorldDir, const NiPoint3& kWorldUp, const NiPoint3& kWorldRight,
    const NiFrustum& kFrustum, const NiRect<float>& kPort)
{
    if (!m_bDeviceLost)
    {
        // 2.0 renders camera-relative: the camera sits at the origin and
        // its location offsets every world transform instead.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: rendering is always camera-relative.
        NiPoint3 kOrigin;
        if (g_bClipPlaneEnabled)
        {
            NiRenderer::PosAdjust = NiPoint3::ZERO;
            kOrigin = kWorldLoc;
        }
        else
        {
            NiRenderer::PosAdjust = kWorldLoc;
            kOrigin = NiPoint3::ZERO;
        }
#else
        NiRenderer::PosAdjust = kWorldLoc;
        NiPoint3 kOrigin = NiPoint3::ZERO;
#endif

        // View matrix update
        m_kD3DView._11 = kWorldRight.x;
        m_kD3DView._12 = kWorldUp.x;
        m_kD3DView._13 = kWorldDir.x;
        m_kD3DView._14 = 0.0f;
        m_kD3DView._21 = kWorldRight.y;
        m_kD3DView._22 = kWorldUp.y;
        m_kD3DView._23 = kWorldDir.y;
        m_kD3DView._24 = 0.0f;
        m_kD3DView._31 = kWorldRight.z;
        m_kD3DView._32 = kWorldUp.z;
        m_kD3DView._33 = kWorldDir.z;
        m_kD3DView._34 = 0.0f;
        m_kD3DView._41 = -(kWorldRight * kOrigin);
        m_kD3DView._42 = -(kWorldUp * kOrigin);
        m_kD3DView._43 = -(kWorldDir * kOrigin);
        m_kD3DView._44 = 1.0f;

        m_kInvView._11 = kWorldRight.x;
        m_kInvView._12 = kWorldRight.y;
        m_kInvView._13 = kWorldRight.z;
        m_kInvView._14 = 0.0f;
        m_kInvView._21 = kWorldUp.x;
        m_kInvView._22 = kWorldUp.y;
        m_kInvView._23 = kWorldUp.z;
        m_kInvView._24 = 0.0f;
        m_kInvView._31 = kWorldDir.x;
        m_kInvView._32 = kWorldDir.y;
        m_kInvView._33 = kWorldDir.z;
        m_kInvView._34 = 0.0f;
        m_kInvView._41 = kOrigin.x;
        m_kInvView._42 = kOrigin.y;
        m_kInvView._43 = kOrigin.z;
        m_kInvView._44 = 1.0f;

        m_pkD3DDevice9->SetTransform(D3DTS_VIEW, &m_kD3DView);

        m_kModelCamRight = kWorldRight;
        m_kCamRight = kWorldRight;
        m_kModelCamUp = kWorldUp;
        m_kCamUp = kWorldUp;

        m_fNearDepth = kFrustum.m_fNear;
        m_fDepthRange = kFrustum.m_fFar - kFrustum.m_fNear;

        // Projection matrix update
        float fRmL = kFrustum.m_fRight - kFrustum.m_fLeft;
        float fRpL = kFrustum.m_fRight + kFrustum.m_fLeft;
        float fTmB = kFrustum.m_fTop - kFrustum.m_fBottom;
        float fTpB = kFrustum.m_fTop + kFrustum.m_fBottom;
        float fInvFmN = 1.0f / m_fDepthRange;

        if (kFrustum.m_bOrtho)
        {
            if (m_pkRenderState->GetLeftHanded())
            {
                m_kD3DProj._11 = -2.0f / fRmL;
                m_kD3DProj._21 = 0.0f;
                m_kD3DProj._31 = 0.0f;
                m_kD3DProj._41 = fRpL / fRmL;
            }
            else
            {
                m_kD3DProj._11 = 2.0f / fRmL;
                m_kD3DProj._21 = 0.0f;
                m_kD3DProj._31 = 0.0f;
                m_kD3DProj._41 = -fRpL / fRmL;
            }

            m_kD3DProj._12 = 0.0f;
            m_kD3DProj._22 = 2.0f / fTmB;
            m_kD3DProj._32 = 0.0f;
            m_kD3DProj._42 = -fTpB / fTmB;
            m_kD3DProj._13 = 0.0f;
            m_kD3DProj._23 = 0.0f;
            m_kD3DProj._33 = fInvFmN;
            m_kD3DProj._43 = -(kFrustum.m_fNear * fInvFmN);

            // A "w-friendly" projection matrix to make fog, w-buffering work
            m_kD3DProj._14 = 0.0f;
            m_kD3DProj._24 = 0.0f;
            m_kD3DProj._34 = 0.0f;
            m_kD3DProj._44 = 1.0f;
        }
        else
        {
            if (m_pkRenderState->GetLeftHanded())
            {
                m_kD3DProj._11 = -2.0f / fRmL;
                m_kD3DProj._21 = 0.0f;
                m_kD3DProj._31 = fRpL / fRmL;
                m_kD3DProj._41 = 0.0f;
            }
            else
            {
                m_kD3DProj._11 = 2.0f / fRmL;
                m_kD3DProj._21 = 0.0f;
                m_kD3DProj._31 = -fRpL / fRmL;
                m_kD3DProj._41 = 0.0f;
            }
            m_kD3DProj._12 = 0.0f;
            m_kD3DProj._22 = 2.0f / fTmB;
            m_kD3DProj._32 = -fTpB / fTmB;
            m_kD3DProj._42 = 0.0f;
            m_kD3DProj._13 = 0.0f;
            m_kD3DProj._23 = 0.0f;
            m_kD3DProj._33 = kFrustum.m_fFar * fInvFmN;
            m_kD3DProj._43 = -(kFrustum.m_fNear * kFrustum.m_fFar * fInvFmN);

            // A "w-friendly" projection matrix to make fog, w-buffering work
            m_kD3DProj._14 = 0.0f;
            m_kD3DProj._24 = 0.0f;
            m_kD3DProj._34 = 1.0f;
            m_kD3DProj._44 = 0.0f;
        }

#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: the near plane is no longer replaced by the horizontal clip plane.
        if (g_bClipPlaneEnabled)
        {
            // Oblique near plane through the clip plane, in view space.
            D3DXVECTOR3 kPoint(0.0f, 0.0f, g_fClipPlaneHeight);
            D3DXVECTOR4 kNormal(0.0f, 0.0f, 1.0f, 0.0f);
            D3DXVECTOR4 kViewNormal;
            D3DXVECTOR3 kViewPoint;
            D3DXVec4Transform(&kViewNormal, &kNormal, (const D3DXMATRIX*)&m_kD3DView);
            D3DXVec3Normalize((D3DXVECTOR3*)&kViewNormal, (D3DXVECTOR3*)&kViewNormal);
            D3DXVec3TransformCoord(&kViewPoint, &kPoint, (const D3DXMATRIX*)&m_kD3DView);
            float fD = -(kViewPoint.z * kViewNormal.z + kViewPoint.y * kViewNormal.y + kViewPoint.x * kViewNormal.x);
            float fQx = NiSign(kViewNormal.x) / m_kD3DProj._11;
            float fQy = NiSign(kViewNormal.y) / m_kD3DProj._22;
            float fQw = (1.0f - m_kD3DProj._33) / m_kD3DProj._43;
            float fScale = 1.0f / (fQw * fD + fQy * kViewNormal.y + fQx * kViewNormal.x + kViewNormal.z);
            m_kD3DProj._13 = kViewNormal.x * fScale;
            m_kD3DProj._23 = kViewNormal.y * fScale;
            m_kD3DProj._33 = kViewNormal.z * fScale;
            m_kD3DProj._43 = fD * fScale;
        }
#endif

        m_pkD3DDevice9->SetTransform(D3DTS_PROJECTION, &m_kD3DProj);

        // Viewport update
        assert(m_pkCurrRenderTargetGroup);
        float fWidth = (float)m_pkCurrRenderTargetGroup->GetWidth(0);
        float fHeight = (float)m_pkCurrRenderTargetGroup->GetHeight(0);

        D3DVIEWPORT9 kD3DPort;

        kD3DPort.X = (unsigned int)(kPort.m_left * fWidth);
        kD3DPort.Y = (unsigned int)((1.0f - kPort.m_top) * fHeight);
        kD3DPort.Width =
            (unsigned int)((kPort.m_right - kPort.m_left) * fWidth);
        kD3DPort.Height =
            (unsigned int)((kPort.m_top - kPort.m_bottom) * fHeight);
        kD3DPort.MinZ = 0.0f;
        kD3DPort.MaxZ = 1.0f;

        m_pkD3DDevice9->SetViewport(&kD3DPort);

        // Fog information to the camera
        assert(m_pkRenderState);
        m_pkRenderState->SetCameraNearAndFar(kFrustum.m_fNear,
            kFrustum.m_fFar);
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00762BE0 XB1.2.1 ? PC1.2 0x0089BAE0 PC1.1 0x006C7940 PC1.0 0x006C7820 XB1.0 ?.
void NiDX9Renderer::Do_SetScreenSpaceCameraData(const NiRect<float>* pkPort)
{
    if (!m_bDeviceLost)
    {
        // Screen elements are in normalized display coordinates, (x,y), where 
        // 0 <= x <= 1 
        // 0 <= y <= 1
        // 0 <= z <= 9999
        // The screen buffer width is w and the screen height is h.
        // The camera parameters are:
        // Camera location: (1/2, 1/2, -1)
        // Camera right:    (1,  0, 0)
        // Camera up:       (0, -1, 0)
        // Camera dir:      (0,  0, 1)
        // Camera frustum:
        //      Left:   -1/2 + 1/(2*w)
        //      Right:  1/2 + 1/(2*w)
        //      Top:    1/2 - 1/(2*h)
        //      Bottom: -1/2 - 1/(2*h)
        //      Near:   1
        //      Far:    10000

        assert(m_pkCurrRenderTargetGroup);
        unsigned int uiWidth = m_pkCurrRenderTargetGroup->GetWidth(0);
        unsigned int uiHeight = m_pkCurrRenderTargetGroup->GetHeight(0);
        float fWidth = (float)uiWidth;
        float fHeight = (float)uiHeight;

        // View matrix update
        m_kD3DView._11 = 1.0f;    
        m_kD3DView._12 = 0.0f;    
        m_kD3DView._13 = 0.0f;
        m_kD3DView._14 = 0.0f;
        m_kD3DView._21 = 0.0f; 
        m_kD3DView._22 = -1.0;    
        m_kD3DView._23 = 0.0f;
        m_kD3DView._24 = 0.0f;
        m_kD3DView._31 = 0.0f; 
        m_kD3DView._32 = 0.0f;    
        m_kD3DView._33 = 1.0f;
        m_kD3DView._34 = 0.0f;
        m_kD3DView._41 = -0.5f;
        m_kD3DView._42 = 0.5f;
        m_kD3DView._43 = 1.0f;
        m_kD3DView._44 = 1.0f;

        m_kInvView._11 = 1.0f;
        m_kInvView._12 = 0.0f;
        m_kInvView._13 = 0.0f;
        m_kInvView._14 = 0.0f;
        m_kInvView._21 = 0.0f;
        m_kInvView._22 = -1.0f;
        m_kInvView._23 = 0.0f;
        m_kInvView._24 = 0.0f;
        m_kInvView._31 = 0.0f;
        m_kInvView._32 = 0.0f;
        m_kInvView._33 = 1.0f;
        m_kInvView._34 = 0.0f;
        m_kInvView._41 = 0.5f;
        m_kInvView._42 = 0.5f;
        m_kInvView._43 = -1.0f;
        m_kInvView._44 = 1.0f;

        m_pkD3DDevice9->SetTransform(D3DTS_VIEW, &m_kD3DView);

        m_kModelCamRight = NiPoint3(1.0f, 0.0f, 0.0f);
        m_kCamRight = m_kModelCamRight;
        m_kModelCamUp = NiPoint3(0.0f, -1.0f, 0.0f);
        m_kCamUp = m_kModelCamUp;

        m_fNearDepth = 1.0f;
        m_fDepthRange = 9999.0f;
        const float fNearDepthDivDepthRange = 1.0f / 9999.0f;

        // Projection matrix update
        m_kD3DProj._11 = 2.0f;
        m_kD3DProj._21 = 0.0f;
        m_kD3DProj._31 = 0.0f; 
        m_kD3DProj._41 = -1.0f / fWidth;
        m_kD3DProj._12 = 0.0f;
        m_kD3DProj._22 = 2.0f;
        m_kD3DProj._32 = 0.0f; 
        m_kD3DProj._42 = 1.0f / fHeight;
        m_kD3DProj._13 = 0.0f;
        m_kD3DProj._23 = 0.0f;
        m_kD3DProj._33 = fNearDepthDivDepthRange; 
        m_kD3DProj._43 = -fNearDepthDivDepthRange; 
        m_kD3DProj._14 = 0.0f;
        m_kD3DProj._24 = 0.0f;
        m_kD3DProj._34 = 0.0f;
        m_kD3DProj._44 = 1.0f;               

        m_pkD3DDevice9->SetTransform(D3DTS_PROJECTION, &m_kD3DProj);

        // Viewport update
        D3DVIEWPORT9 kD3DPort;

        if (pkPort)
        {
            kD3DPort.X = (unsigned int)(pkPort->m_left * fWidth);
            kD3DPort.Y = (unsigned int)((1.0f - pkPort->m_top) * fHeight);
            kD3DPort.Width = 
                (unsigned int)((pkPort->m_right - pkPort->m_left) * fWidth);
            kD3DPort.Height = 
                (unsigned int)((pkPort->m_top - pkPort->m_bottom) * fHeight);
        }
        else
        {
            kD3DPort.X = 0;
            kD3DPort.Y = 0;
            kD3DPort.Width = uiWidth;
            kD3DPort.Height = uiHeight;
        }

        kD3DPort.MinZ = 0.0f;     
        kD3DPort.MaxZ = 1.0f;

        m_pkD3DDevice9->SetViewport(&kD3DPort);

        // Fog information to the camera
        assert(m_pkRenderState);
        m_pkRenderState->SetCameraNearAndFar(1.0f, 10000.0f);
    }
}

// Name & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00766F30 XB1.2.1 0x825BDE70 PC1.2 0x0089FE80 PC1.1 0x006CBAE0 PC1.0 0x006CB9E0 XB1.0 ?.
void NiDX9Renderer::Do_EndBatch()
{
    if (m_pkBatchHead == 0 || m_bDeviceLost)
    {
        m_spBatchedShader = 0;
        m_pkBatchedPropertyState = 0;
        m_pkBatchedEffectState = 0;
        EmptyBatch();
        return;
    }
    
    // Batched objects are expected to have the _same_ render states -
    // including number of texture passes, skinning, presence of 
    // normals/colors, etc.  Essentially, transforms and actual vertex
    // data values are all that can be different.

    // Set up render state for first batched object
    BatchedObject* pkCurrObject = m_pkBatchHead;
    NiGeometryBufferData* pkBuffData = pkCurrObject->m_pkBuffData;
    NiGeometry* pkGeometry = pkCurrObject->m_pkGeometry;
    const NiGeometryData* pkData = pkGeometry->GetModelData();
    const NiSkinInstance* pkSkinInstance = pkGeometry->GetSkinInstance();
#ifdef VIBLIVION
    const NiTransform* pkWorld = &SnapWorld(pkGeometry);
    const NiBound* pkWorldBound = &SnapWorldBound(pkGeometry);
#else
    const NiTransform* pkWorld = &pkGeometry->GetWorldTransform();
    const NiBound* pkWorldBound = &pkGeometry->GetWorldBound();
#endif

    assert(m_pkBatchedPropertyState);
    assert(m_spBatchedShader);

    unsigned int uiRet;

    // Preprocess the pipeline
    uiRet = m_spBatchedShader->PreProcessPipeline(pkGeometry, pkSkinInstance, 
        pkBuffData, m_pkBatchedPropertyState, m_pkBatchedEffectState, 
        *pkWorld, *pkWorldBound);

    if (uiRet != 0)
    {
        assert(!"PreProcess failed - skipping render");
        m_spBatchedShader = 0;
        m_pkBatchedPropertyState = 0;
        m_pkBatchedEffectState = 0;
        EmptyBatch();
        return;
    }

    // Update the pipeline
    uiRet = m_spBatchedShader->UpdatePipeline(pkGeometry, pkSkinInstance, 
        pkBuffData, m_pkBatchedPropertyState, m_pkBatchedEffectState, 
        *pkWorld, *pkWorldBound);

    unsigned int uiRemainingPasses = m_spBatchedShader->FirstPass();
    bool bFirstBoneMatrixUpdate = true;

    unsigned int uiMetricDPCalls = 0;

    //uiPasses
    while (uiRemainingPasses != 0)
    {
        pkCurrObject = m_pkBatchHead;
        pkBuffData = pkCurrObject->m_pkBuffData;
        pkGeometry = pkCurrObject->m_pkGeometry;
        pkData = pkGeometry->GetModelData();
        pkSkinInstance = pkGeometry->GetSkinInstance();
#ifdef VIBLIVION
        pkWorld = &SnapWorld(pkGeometry);
        pkWorldBound = &SnapWorldBound(pkGeometry);
#else
        pkWorld = &pkGeometry->GetWorldTransform();
        pkWorldBound = &pkGeometry->GetWorldBound();
#endif

        // Setup the rendering pass
        uiRet = m_spBatchedShader->SetupRenderingPass(pkGeometry, 
            pkSkinInstance, pkBuffData, m_pkBatchedPropertyState, 
            m_pkBatchedEffectState, *pkWorld, *pkWorldBound);

        // For each batched object (or partition)
        while (pkCurrObject)
        {
            pkBuffData = pkCurrObject->m_pkBuffData;
            pkGeometry = pkCurrObject->m_pkGeometry;
            NiSkinPartition::Partition* pkPartition = 
                pkCurrObject->m_pkCurrPartition;
            pkData = pkGeometry->GetModelData();
            pkSkinInstance = pkGeometry->GetSkinInstance();
#ifdef VIBLIVION
            pkWorld = &SnapWorld(pkGeometry);
            pkWorldBound = &SnapWorldBound(pkGeometry);
#else
            pkWorld = &pkGeometry->GetWorldTransform();
            pkWorldBound = &pkGeometry->GetWorldBound();
#endif

            // This should be a more generic check that compares the
            // number of bones the shader supports with the number of bones
            // in the partition
            if ((NiD3DShaderInterface*)m_spBatchedShader == m_spLegacyDefaultShader &&
                pkPartition &&
                pkPartition->m_usBones > m_uiHWBones)
            {
                // Can't render a partition with too many bones without
                // a shader
                Warning("EndBatch> Cannot render "
                    "partition with %d bones without a shader!\n", 
                    pkPartition->m_usBones);

                continue;
            }

            // Set the transformations
            uiRet = m_spBatchedShader->SetupTransformations(pkGeometry, 
                pkSkinInstance, pkPartition, pkBuffData, 
                m_pkBatchedPropertyState, m_pkBatchedEffectState, *pkWorld, 
                *pkWorldBound);

            // Prepare the geometry for rendering
            pkBuffData = (NiGeometryBufferData*)
                m_spBatchedShader->PrepareGeometryForRendering(
                pkGeometry, pkPartition, pkBuffData, 
                m_pkBatchedPropertyState);

            // Set the shader programs
            // This is to give the shader final 'override' authority
            uiRet = m_spBatchedShader->SetupShaderPrograms(pkGeometry, 
                pkSkinInstance, pkPartition, pkBuffData, 
                m_pkBatchedPropertyState, m_pkBatchedEffectState, *pkWorld, 
                *pkWorldBound);

            m_pkRenderState->CommitShaderConstants();

            if (pkBuffData->GetIB())
            {
                unsigned int uiStartIndex = 0;
                for (unsigned int i = 0; i < pkBuffData->GetNumArrays(); i++)
                {
                    unsigned int uiPrimitiveCount;
                    const unsigned short* pusArrayLengths = 
                        pkBuffData->GetArrayLengths();
                    if (pusArrayLengths)
                    {
                        // Assumes multiple arrays mean strips
                        uiPrimitiveCount = pusArrayLengths[i] - 2;
                    }
                    else
                    {
                        assert(pkBuffData->GetNumArrays() == 1);
                        uiPrimitiveCount = pkBuffData->GetTriCount();
                    }

                    m_pkD3DDevice9->DrawIndexedPrimitive(pkBuffData->GetType(),
                        pkBuffData->GetBaseVertexIndex(), 0, 
                        pkBuffData->GetVertCount(), uiStartIndex, 
                        uiPrimitiveCount);

                    uiStartIndex += uiPrimitiveCount + 2;

                    uiMetricDPCalls++;
                    ((void)0);
                    ((void)0);
                }
            }
            else
            {
                m_pkD3DDevice9->DrawPrimitive(pkBuffData->GetType(), 
                    pkBuffData->GetBaseVertexIndex(), 
                    pkBuffData->GetTriCount());

                uiMetricDPCalls++;
                ((void)0);
                ((void)0);
            }

            // Perform any post-rendering steps
            uiRet = m_spBatchedShader->PostRender(pkGeometry, pkSkinInstance, 
                pkPartition, pkBuffData, m_pkBatchedPropertyState, 
                m_pkBatchedEffectState, *pkWorld, *pkWorldBound);

            pkCurrObject = pkCurrObject->m_pkNext;
        }

        // Inform the shader to move to the next pass
        uiRemainingPasses = m_spBatchedShader->NextPass();
    }

    // Make sure batched data objects are current
    pkCurrObject = m_pkBatchHead;
    while (pkCurrObject)
    {
        pkCurrObject->m_pkGeometry->GetModelData()->ClearRevisionID();
        pkCurrObject = pkCurrObject->m_pkNext;
    }

    // PostProcess the pipeline
    m_spBatchedShader->PostProcessPipeline(pkGeometry, pkSkinInstance, 
        pkBuffData, m_pkBatchedPropertyState, m_pkBatchedEffectState, 
        *pkWorld, *pkWorldBound);

    m_spBatchedShader = 0;

    m_pkBatchedPropertyState = 0;
    m_pkBatchedEffectState = 0;

    EmptyBatch();

    // NOTE: This could lead to an issue where is a single object in the
    // batch requires this flag, all objects rendered after it will also
    // normalize the normals!
    // Reset the normalize normals flag
    m_pkRenderState->SetInternalNormalizeNormals(false);

    ((void)0);
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00762550 XB1.2.1 0x825B3768 PC1.2 0x0089B450 PC1.1 0x006C7190 PC1.0 0x006C7070 XB1.0 ?.
const NiPixelFormat* NiDX9Renderer::FindClosestPixelFormat(NiTexture::FormatPrefs& kFmtPrefs) const
{
    return NiDX9TextureData::FindClosestPixelFormat(kFmtPrefs,
        m_aapkTextureFormats[TEXUSE_TEX]);
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00764770 XB1.2.1 0x825B7710 PC1.2 0x0089D6C0 PC1.1 0x006C94A0 PC1.0 0x006C93A0 XB1.0 ?.
const NiPixelFormat* NiDX9Renderer::FindClosestDepthStencilFormat(const NiPixelFormat* pkFrontBufferFormat, unsigned int uiDepthBPP, unsigned int uiStencilBPP) const
{
    if (!pkFrontBufferFormat)
        return 0;

    NiDX9OnscreenBufferData* pkData = (NiDX9OnscreenBufferData*)NiDX9OnscreenBufferData::DynamicCast(&NiDX9OnscreenBufferData::ms_RTTI, (NiDX92DBufferData*)
        m_spDefaultRenderTargetGroup->GetBufferRendererData(0));
    assert(pkData);

    SInt32 eD3DFBFormat =
        NiDX9PixelFormat::DetermineD3DFormat(*pkFrontBufferFormat);
    UInt32 closest = m_pkDeviceDesc->GetNearestDepthStencilFormat(
        pkData->m_kD3DPresentParams.BackBufferFormat,
        eD3DFBFormat, uiDepthBPP, uiStencilBPP);
    if (!closest)
        return 0;
    return NiDX9PixelFormat::CreateFromD3DFormat(closest);
}

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (pkIm -> pkTexture).
// FUNCTION PC1.2.1 0x007625C0 XB1.2.1 0x825B37C0 PC1.2 0x0089B4C0 PC1.1 0x006C7200 PC1.0 0x006C70E0 XB1.0 ?.
bool NiDX9Renderer::PrecacheTexture(NiTexture* pkTexture, bool bForceLoad, bool bLocked)
{
    return m_pkTextureManager->PrecacheTexture(pkTexture, bForceLoad, bLocked);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007625D0 XB1.2.1 0x825B37D8 PC1.2 0x0089B4D0 PC1.1 0x006C7210 PC1.0 0x006C70F0 XB1.0 ?.
bool NiDX9Renderer::PurgeAllTextures(bool bPurgeLocked)
{
    NiDX9TextureData::ClearTextureData(this);
    return true;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007625E0 XB1.2.1 0x825B52A8 PC1.2 0x0089B4E0 PC1.1 0x006C7220 PC1.0 0x006C7100 XB1.0 ?.
bool NiDX9Renderer::SetMipmapSkipLevel(UInt32 uiSkip)
{
    NiDX9SourceTextureData::ms_uiSkipLevels = uiSkip;
    return true;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007625F0 XB1.2.1 0x825B52B8 PC1.2 0x0089B4F0 PC1.1 0x006C7230 PC1.0 0x006C7110 XB1.0 ?.
UInt32 NiDX9Renderer::GetMipmapSkipLevel() const { return NiDX9SourceTextureData::ms_uiSkipLevels; }

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00767810 XB1.2.1 ? PC1.2 0x008A0760 PC1.1 0x006CC3B0 PC1.0 0x006CC2B0 XB1.0 ?.
void NiDX9Renderer::PurgeEffect(NiDynamicEffect* pLight)
{
    NiLight* light = 0;
    if (pLight)
        light = IsLight(pLight) ? static_cast<NiLight*>(pLight) : 0;
    if (light)
        m_pkLightManager->RemoveLight(*light);
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00762600 XB1.2.1 ? PC1.2 0x0089B500 PC1.1 0x006C7240 PC1.0 0x006C7120 XB1.0 ?.
bool NiDX9Renderer::Do_EndFrame()
{
    if (!m_bDeviceLost)
    {
        if (FAILED(m_pkD3DDevice9->EndScene()))
        {
#ifdef _DEBUG
            Warning("NiDX9Renderer::Do_EndFrame> FAILED - Lost Device?");
#endif
            // Do not re-open the scene if this call fails
            return false;
        }

        m_pkVBManager->EndFrame();
    }

    return true;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00763020 XB1.2.1 0x825B5BC0 PC1.2 0x0089BF20 PC1.1 0x006C7CD0 PC1.0 0x006C7BB0 XB1.0 ?.
void NiDX9Renderer::PurgeScreenTextureRendererData(NiScreenTexture* pkScreenTexture)
{
    if (pkScreenTexture)
    {
        NiGeometryBufferData* pkBuffData = (NiGeometryBufferData*)pkScreenTexture->GetRendererData();

        if (!pkBuffData)
            return;

        m_pkGeometryGroupManager->RemoveObjectFromGroup(pkScreenTexture);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (pfS2WW2S -> pkS2WW2S; pfS2WW2S -> pkS2WW2S).
// FUNCTION PC1.2.1 0x00763050 XB1.2.1 0x825B5BF0 PC1.2 0x0089BF50 PC1.1 0x006C7D00 PC1.0 0x006C7BE0 XB1.0 ?.
void NiDX9Renderer::PurgeSkinInstance(NiSkinInstance* pkSkinInstance)
{
    D3DMATRIX* pkMatrices = (D3DMATRIX*)pkSkinInstance->GetBoneMatrices();
    delete[] pkMatrices;
    pkSkinInstance->SetBoneMatrices(NULL, 0);

    float* pkS2WW2S = 
        (float*)pkSkinInstance->GetSkinToWorldWorldToSkinMatrix();
    delete [] pkS2WW2S;
    pkSkinInstance->SetSkinToWorldWorldToSkinMatrix(NULL);
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00763010 XB1.2.1 ? PC1.2 0x0089BF10 PC1.1 0x006C7CC0 PC1.0 0x006C7BA0 XB1.0 ?.
void NiDX9Renderer::PurgeMaterial(NiMaterialProperty* pkMaterial)
{
    m_pkRenderState->PurgeMaterial(pkMaterial);
}

// Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00769F30 XB1.2.1 ? PC1.2 0x008A2E50 PC1.1 0x006CEC60 PC1.0 0x006CEC30 XB1.0 ?.
bool NiDX9Renderer::GetLeftRightSwap() const
{ 
    assert(m_pkRenderState);
    return m_pkRenderState->GetLeftHanded(); 
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00769F40 XB1.2.1 ? PC1.2 0x008A2E60 PC1.1 0x006CEC70 PC1.0 0x006CEC40 XB1.0 ?.
bool NiDX9Renderer::SetLeftRightSwap(bool bSwap)
{
    assert(m_pkRenderState);
    m_pkRenderState->SetLeftHanded(bSwap); 
    return true;
}

// Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0076A190 XB1.2.1 ? PC1.2 0x008A30B0 PC1.1 0x006CEE30 PC1.0 0x006CEE00 XB1.0 ?.
float NiDX9Renderer::GetMaxFogValue() const
{
    assert(m_pkRenderState);
    return m_pkRenderState->GetMaxFogValue();
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0076A1A0 XB1.2.1 ? PC1.2 0x008A30C0 PC1.1 0x006CEE40 PC1.0 0x006CEE10 XB1.0 ?.
void NiDX9Renderer::SetMaxFogValue(float fFogVal)
{
    assert(m_pkRenderState);
    m_pkRenderState->SetMaxFogValue(fFogVal);
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00768700 XB1.2.1 0x825BC370 PC1.2 0x008A1650 PC1.1 0x006CD220 PC1.0 0x006CD120 XB1.0 ?.
bool NiDX9Renderer::CreateRenderedTextureRendererData(NiRenderedTexture* pkTexture)
{
    NiDX9RenderedTextureData* pkData = 
        (NiDX9RenderedTextureData*)pkTexture->GetRendererData();
    if (pkData)
        return true;

    pkData = NiDX9RenderedTextureData::Create(pkTexture, this); 
    if (!pkData)
        return false;

    m_kRenderedTextures.SetAt(pkTexture, pkData);

    return true;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00768740 XB1.2.1 ? PC1.2 0x008A1690 PC1.1 0x006CD260 PC1.0 0x006CD160 XB1.0 ?.
bool NiDX9Renderer::CreateRenderedCubeMapRendererData(NiRenderedCubeMap* pkCubeMap)
{
    NiDX9RenderedCubeMapData* pkData = 
        (NiDX9RenderedCubeMapData*)pkCubeMap->GetRendererData();
    if (pkData)
        return true;

    pkData = NiDX9RenderedCubeMapData::Create(pkCubeMap, this); 
    if (!pkData)
        return false;

    m_kRenderedCubeMaps.SetAt(pkCubeMap, pkData);

    return true;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00768780 XB1.2.1 0x825B60C0 PC1.2 0x008A16D0 PC1.1 0x006CD2A0 PC1.0 0x006CD1A0 XB1.0 ?.
bool NiDX9Renderer::CreateDynamicTextureRendererData(NiDynamicTexture* pkTexture)
{
    NiDX9DynamicTextureData* pkDynTxtrData = NULL;

    NiDX9TextureData* pkTxtrData =
        (NiDX9TextureData*)(pkTexture->GetRendererData());
    if (pkTxtrData)
    {
        pkDynTxtrData = pkTxtrData->GetAsDynamicTexture();
        if (pkDynTxtrData)
            return true;
    }

    pkDynTxtrData = NiDX9DynamicTextureData::Create(pkTexture);
    if (!pkDynTxtrData)
        return false;

    m_kDynamicTextures.SetAt(pkTexture, pkDynTxtrData);

    return true;
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00768830 XB1.2.1 ? PC1.2 0x008A1780 PC1.1 0x006CD350 PC1.0 0x006CD250 XB1.0 ?.
void NiDX9Renderer::RemoveRenderedCubeMapData(NiRenderedCubeMap* pkCubeMap)
{
    pkCubeMap->SetRendererData(NULL);
    m_kRenderedCubeMaps.RemoveAt(pkCubeMap);
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00768850 XB1.2.1 0x825B6160 PC1.2 0x008A17A0 PC1.1 0x006CD370 PC1.0 0x006CD270 XB1.0 ?.
void NiDX9Renderer::RemoveRenderedTextureData(NiRenderedTexture* pkTexture)
{
    pkTexture->SetRendererData(NULL);
    m_kRenderedTextures.RemoveAt(pkTexture);
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00768870 XB1.2.1 ? PC1.2 0x008A17C0 PC1.1 0x006CD390 PC1.0 0x006CD290 XB1.0 ?.
void NiDX9Renderer::RemoveDynamicTextureData(NiDynamicTexture* pkTexture)
{
    pkTexture->SetRendererData(NULL);
    m_kDynamicTextures.RemoveAt(pkTexture);
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00762FB0 XB1.2.1 ? PC1.2 0x0089BEB0 PC1.1 0x006C7C60 PC1.0 0x006C7B40 XB1.0 ?.
void NiDX9Renderer::Do_BeginBatch(NiPropertyState* pkPropertyState, NiDynamicEffectState* pkEffectState)
{
    assert(m_pkBatchHead == 0);

    m_pkBatchedPropertyState = pkPropertyState;
    m_pkBatchedEffectState = pkEffectState;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00763130 XB1.2.1 0x825BB5D0 PC1.2 0x0089C030 PC1.1 0x006C7DC0 PC1.0 0x006C7CA0 XB1.0 ?.
bool NiDX9Renderer::PackSkinnedGeometryBuffer(NiGeometryBufferData* pkBuffData, NiGeometryData* pkData, const NiSkinInstance* pkSkin, NiSkinPartition::Partition* pkPartition, NiD3DShaderDeclaration* pkShaderDecl, bool bForce)
{
    assert(pkSkin && pkPartition);

    if (!pkBuffData || !pkData)
        return false;

    bool bVBChipsValid = pkBuffData->IsVBChipValid();

    if (!bForce && bVBChipsValid && 
        pkData->GetConsistency() == NiGeometryData::STATIC)
    {
        return true;
    }

    { // Set buffer flags
        bool bColors = (pkData->GetColors() != NULL);
        bool bNorms = (pkData->GetNormals() != NULL);
        unsigned int uiT = pkData->GetTextureSets();
        pkBuffData->SetFlags(CreateVertexFlags(bColors, bNorms, false, uiT));
    }
    
    unsigned short usVertexCount = pkPartition->m_usVertices;
    unsigned short usTriCount = pkPartition->m_usTriangles;
    unsigned int uiIndexCount;
    const unsigned short* pusIndexArray = pkPartition->m_pusTriList;
    const unsigned short* pusArrayLengths = pkPartition->m_pusStripLengths;
    unsigned short usArrayCount = pkPartition->m_usStrips;
    assert(pusIndexArray);

    if (usArrayCount == 0)
    {
        // TriShape instance...
        uiIndexCount = 3 * usTriCount;
        usArrayCount = 1;
        assert(pusArrayLengths == NULL);
    }
    else // (usArrayCount != 0)
    {
        uiIndexCount = usTriCount + 2 * usArrayCount;
        assert(pusArrayLengths);
    }

    unsigned int uiNumStreams = 
        (pkShaderDecl ? pkShaderDecl->GetStreamCount() : 1);

    unsigned short usDirtyFlags = pkData->GetRevisionID();
    NiGeometryData::Consistency eConst = pkData->GetConsistency();
    switch (eConst)
    {
    default:
        if (!bForce)
            break;
    case NiGeometryData::VOLATILE:
        usDirtyFlags = NiGeometryData::DIRTY_MASK;
        break;
    }

    if (bVBChipsValid)
    {
        // Packed buffer already exists - check stream count
        if (uiNumStreams != pkBuffData->GetStreamCount())
        {
            pkBuffData->SetStreamCount(uiNumStreams);
            usDirtyFlags = NiGeometryData::DIRTY_MASK;
        }
    }
    else
    {
        // Packed buffer does not yet exist
        NiGeometryGroup* pkGeomGroup = pkBuffData->GetGeometryGroup();
        for (unsigned int i = 0; i < uiNumStreams; i++)
            pkGeomGroup->ReleaseChip(pkBuffData, i);

        pkBuffData->SetStreamCount(uiNumStreams);
        pkBuffData->SetBaseVertexIndex(0);
        usDirtyFlags = NiGeometryData::DIRTY_MASK;
    }

    pkBuffData->SetVertCount(usVertexCount, usVertexCount);
    pkBuffData->SetIndices(usTriCount, usTriCount, pusIndexArray, 
        pusArrayLengths, usArrayCount);

    // Vertex buffers
    // Always repack if TRIANGLE_COUNT_MASK is set, even if fewer
    // triangles are used.
    // This means that the VB will be repacked uless TRIANGLE_INDEX_COUNT
    // is set.
    if ((usDirtyFlags & ~NiTriBasedGeomData::TRIANGLE_INDEX_MASK) != 0)
    {
        for (unsigned int i = 0; i < uiNumStreams; i++)
        {
            NiVBChip* pkExistingVBChip = pkBuffData->GetVBChip(i);
            NiVBChip* pkSrcVBChip = NULL;

            if (pkShaderDecl)
            {
                pkSrcVBChip = pkShaderDecl->PackUntransformedVB(pkData, 
                    (NiSkinInstance*)pkSkin, pkPartition,  
                    usDirtyFlags, pkExistingVBChip, i);
            }

            // Pack via the standard method on failure, or no shader decl
            if (pkSrcVBChip == NULL && uiNumStreams == 1)
            {
                pkSrcVBChip = m_pkVBManager->PackSkinnedVB(pkData, pkSkin, 
                    pkPartition, usDirtyFlags, pkExistingVBChip);
            }

            if (pkSrcVBChip == NULL)
            {
                // Packing failed for some reason...
                return false;
            }
        }
    }

    // Index Buffers
    // Always repack if TRIANGLE_COUNT_MASK is set, even if fewer
    // triangles are used.
    if ((usDirtyFlags & (NiTriBasedGeomData::TRIANGLE_INDEX_MASK | 
        NiTriBasedGeomData::TRIANGLE_COUNT_MASK)) != 0)
    {
        rhi::IndexBuffer* pkExistingIB = pkBuffData->GetIB();
        unsigned int uiIBSize = pkBuffData->GetIBSize();

        rhi::IndexBuffer* pkSrcIB = m_pkIBManager->PackBuffer(
            pusIndexArray, uiIndexCount, uiIndexCount, pkExistingIB, 
            uiIBSize, D3DPOOL_MANAGED, 
            (pkBuffData->GetSoftwareVP() ? D3DUSAGE_SOFTWAREPROCESSING : 0));

        if (pkSrcIB == NULL)
        {
            // Packing IB failed for some reason
            return false;
        }

        if (pkExistingIB != pkSrcIB)
        {
            pkBuffData->RemoveIB();
            pkBuffData->SetIB(pkSrcIB, uiIndexCount, uiIBSize);
        }
    }

    // Don't clear revision ID, since other partitions will need to be packed
    // as well, using the same geometry data object

    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00767B40 XB1.2.1 0x825BAFB8 PC1.2 0x008A0A90 PC1.1 0x006CC6A0 PC1.0 0x006CC5A0 XB1.0 ?.
bool NiDX9Renderer::PackGeometryBuffer(NiGeometryBufferData* buffer,
    NiGeometryData* data, NiSkinInstance* pkSkinInstance,
    NiD3DShaderDeclaration* declaration, bool bForce)
{
    if (!buffer || !data)
        return false;

    const bool bVBChipsValid = buffer->IsVBChipValid();
    if (!bForce && bVBChipsValid && (data->GetDirtyFlags() & 0xF000) == 0x4000)
        return true;
    bool normals = (data->GetNormals() != 0);
    UInt32 textureSets = data->GetDataFlags() & 0x3F;

    UInt32 bufferFlags = 0;
    if (data->GetColors())
        bufferFlags = 0x400000;
    if (normals)
        bufferFlags |= 0x800000;
    buffer->SetFlags((textureSets << 24) | bufferFlags);

    const UInt16 activeVertices = data->GetActiveVertexCount();
    const UInt16 totalVertices = data->GetVertexCount();
    UInt16 triangles;
    UInt16 maxTriangles;
    UInt32 indexCount;
    const UInt16* indexArray = 0;
    const UInt16* arrayLengths = 0;
    UInt16 arrayCount;
    if (data->IsKindOf(&NiTriShapeData::ms_RTTI))
    {
        NiTriShapeData* shapeData = static_cast<NiTriShapeData*>(data);
        triangles = shapeData->GetActiveTriangleCount();
        maxTriangles = shapeData->m_usTriangles;
        indexArray = shapeData->GetTriList();
        arrayLengths = 0;
        arrayCount = 1;
        indexCount = maxTriangles * 3;
    }
    else if (NiRTTI::IsObjectOfRTTIType(&NiTriStripsData::ms_RTTI, data))
    {
        NiTriStripsData* stripData = static_cast<NiTriStripsData*>(data);
        triangles = stripData->GetActiveTriangleCount();
        maxTriangles = stripData->m_usTriangles;
        indexArray = stripData->GetStripLists();
        arrayLengths = stripData->GetStripLengths();
        arrayCount = stripData->m_usStrips;
        indexCount = maxTriangles + arrayCount * 2;
    }

    const UInt32 streamCount = declaration ? declaration->m_uiStreamCount : 1;
    UInt32 dirty = data->GetDirtyFlags() & 0xFFF;
    if (pkSkinInstance)
    {
        if (pkSkinInstance->GetFrameID() != m_pkVBManager->GetFrameID())
        {
            dirty |= 3;
            pkSkinInstance->SetFrameID(m_pkVBManager->GetFrameID());
        }
    }
    if ((data->GetDirtyFlags() & 0xF000) == 0x8000 || bForce)
        dirty = 0xFFF;

    if (bVBChipsValid)
    {
        if (streamCount != buffer->GetStreamCount())
        {
            buffer->SetStreamCount(streamCount);
            dirty = 0xFFF;
        }
    }
    else
    {
        NiGeometryGroup* pkGeomGroup = buffer->GetGeometryGroup();
        for (UInt32 i = 0; i < streamCount; ++i)
            pkGeomGroup->ReleaseChip(buffer, i);
        buffer->SetStreamCount(streamCount);
        buffer->SetBaseVertexIndex(0);
        dirty = 0xFFF;
    }

    buffer->SetVertCount(activeVertices, totalVertices);
    buffer->SetIndices(triangles, maxTriangles, indexArray, arrayLengths,
        arrayCount);

    if (dirty & ~0x10u)
    {
        for (UInt32 i = 0; i < streamCount; ++i)
        {
            NiVBChip* pkExistingVBChip = buffer->GetVBChip(i);
            NiVBChip* pkVBChip = NULL;
            if (declaration)
                pkVBChip = static_cast<NiDX9ShaderDeclaration*>(declaration)
                    ->PackUntransformedVB(data, pkSkinInstance, 0, static_cast<UInt16>(dirty),
                    pkExistingVBChip, i, 0);
            if (pkVBChip == NULL)
            {
                if (streamCount != 1)
                    return false;
                if (!m_pkVBManager->PackUntransformedVB(data, pkSkinInstance, dirty, pkExistingVBChip, 0))
                    return false;
            }
        }
    }

    if (indexArray && (dirty & 0x30))
    {
        rhi::IndexBuffer* pkExistingIB = buffer->GetIB();
        UInt32 ibSize = buffer->GetIBSize();
        rhi::IndexBuffer* pkSrcIB = m_pkIBManager->PackBuffer(indexArray, indexCount,
            indexCount, (rhi::IndexBuffer*)pkExistingIB, ibSize, D3DPOOL_MANAGED,
            buffer->GetSoftwareVP() ? 0x10 : 0);
        if (!pkSrcIB)
            return false;
        if (pkExistingIB != pkSrcIB)
        {
            buffer->RemoveIB();
            buffer->SetIB(pkSrcIB, indexCount, ibSize);
        }
    }
    data->ClearChanges();
    return true;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007647E0 XB1.2.1 ? PC1.2 0x0089D730 PC1.1 0x006C9510 PC1.0 0x006C9410 XB1.0 ?.
bool NiDX9Renderer::Do_BeginUsingRenderTargetGroup(NiRenderTargetGroup* pkTarget, unsigned int uiClearMode)
{
    if (!m_bDeviceLost)
    {
        NiDX92DBufferData::ClearRenderTarget(m_pkD3DDevice9, 1);
        NiDX92DBufferData::ClearRenderTarget(m_pkD3DDevice9, 2);
        NiDX92DBufferData::ClearRenderTarget(m_pkD3DDevice9, 3);

        for (UInt32 i = 0; i < pkTarget->GetBufferCount(); ++i)
        {
            NiDX92DBufferData* pkBuffData = NiDynamicCast(NiDX92DBufferData,
                (NiDX92DBufferData*)pkTarget->GetBufferRendererData(i));
            if (pkBuffData && !pkBuffData->SetRenderTarget(m_pkD3DDevice9, i))
            {
                Do_BeginUsingRenderTargetGroup(m_pkCurrRenderTargetGroup,
                    uiClearMode);
                NiDX9Warning("NiDX9Renderer::BeginUsingRenderTargetGroup> "
                    "Failed - %s", "Setting an output target failed. "
                    "Resetting to previous target.");
                return false;
            }
        }

        NiDX9DepthStencilBufferData* depthTarget =
            NiDynamicCast(NiDX9DepthStencilBufferData,
            (NiDX92DBufferData*)pkTarget->GetDepthStencilBufferRendererData());
        if (depthTarget)
        {
            if (!depthTarget->SetDepthTarget(m_pkD3DDevice9))
            {
                Do_BeginUsingRenderTargetGroup(m_pkCurrRenderTargetGroup,
                    uiClearMode);
                NiDX9Warning("NiDX9Renderer::BeginUsingRenderTargetGroup> "
                    "Failed - %s", "Setting the depth/stencil buffer failed. "
                    "Resetting to previous target.");
                return false;
            }
        }
        else if (!NiDX9DepthStencilBufferData::SetNULLDepthStencilTarget(
            (rhi::Device*)m_pkD3DDevice))
        {
            Do_BeginUsingRenderTargetGroup(m_pkCurrRenderTargetGroup, uiClearMode);
            NiDX9Warning("NiDX9Renderer::BeginUsingRenderTargetGroup> "
                "Failed - %s", "Setting the depth/stencil buffer to NULL "
                "failed. Resetting to previous target.");
            return false;
        }

        m_pkCurrRenderTargetGroup = pkTarget;
        if (NiDynamicCast(NiDX9OnscreenBufferData,
            (NiDX92DBufferData*)pkTarget->GetBufferRendererData(0)))
            m_pkCurrOnscreenRenderTargetGroup = pkTarget;

        Do_ClearBuffer(0, uiClearMode);
    }
    return true;
}

// Name & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00768D60 XB1.2.1 0x825B77B8 PC1.2 0x008A1C70 PC1.1 0x006CD8E0 PC1.0 0x006CD8B0 XB1.0 ?.
bool NiDX9Renderer::Do_EndUsingRenderTargetGroup()
{
    // Gamebryo 2.0: no m_bDeviceLost gate and the current groups stay set (2.3 deltas).
    assert(m_pkCurrRenderTargetGroup);

    for (unsigned int ui = 0; 
        ui < m_pkCurrRenderTargetGroup->GetBufferCount(); ui++)
    {
        NiDX92DBufferData* pkBuffData = (NiDX92DBufferData*)m_pkCurrRenderTargetGroup->GetBufferRendererData(ui);
        if (pkBuffData)
            pkBuffData = pkBuffData->DynamicCast(&NiDX92DBufferData::ms_RTTI);
        assert(pkBuffData);

        // Store for DisplayFrame
        if (pkBuffData->CanDisplayFrame())
        {
            // Only store once
            if (!m_kBuffersToUseAtDisplayFrame.FindPos(pkBuffData))
                m_kBuffersToUseAtDisplayFrame.AddTail(pkBuffData);
        }
    }
    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0076B3F0 XB1.2.1 ? PC1.2 0x008A4310 PC1.1 0x006D0150 PC1.0 0x006D0120 XB1.0 ?.
bool NiDX9Renderer::LostDeviceRestore()
{
    HRESULT eD3dRet = m_pkD3DDevice9->TestCooperativeLevel();
    if (eD3dRet == D3DERR_DEVICENOTRESET)
    {
        bool bSuccess = Recreate();
        m_bDeviceLost = !bSuccess;
        return bSuccess;
    }
    else if (eD3dRet == D3DERR_DEVICELOST)
    {
        if (m_bDeviceLost == false)
        {
            m_bDeviceLost = true;

            unsigned int uiFuncCount = m_kLostDeviceNotifyFuncs.GetSize();
            for (unsigned int i = 0; i < uiFuncCount; i++)
            {
                LOSTDEVICENOTIFYFUNC pfnFunc = 
                    m_kLostDeviceNotifyFuncs.GetAt(i);
                void* pvData = m_kLostDeviceNotifyFuncData.GetAt(i);
                if (pfnFunc)
                {
                    bool bResult = (*pfnFunc)(pvData);

                    if (bResult == false)
                    {
                        Error("NiDX9Renderer::LostDeviceRestore> "
                            "Lost device notification function failed\n");
                        return false;
                    }
                }
            }
        }
        return false;
    }
    else
    {
        assert(SUCCEEDED(eD3dRet));
        return true;
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076BE00 XB1.2.1 ? PC1.2 0x008A4D20 PC1.1 0x006D09F0 PC1.0 0x006D09C0 XB1.0 ?.
bool NiDX9Renderer::Do_BeginFrame()
{
    if (LostDeviceRestore())
    {
        PerformPrecache();

        m_spLegacyDefaultShader->NextFrame();
        m_pkLightManager->NextFrame();

        // Reset any states we are tracking frame-by-frame
        // BeginScene
        if (FAILED(m_pkD3DDevice9->BeginScene()))
        {
#ifdef _DEBUG
            Warning("NiDX9Renderer::Do_BeginFrame> FAILED "
                "- probably alt-tabbed away from app");
#endif
            return false;
        }

        while (m_kBuffersToUseAtDisplayFrame.GetSize())
            m_kBuffersToUseAtDisplayFrame.RemoveHead();
    }

    return true;
}

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00764E50 XB1.2.1 ? PC1.2 0x0089DDA0 PC1.1 0x006C9B20 PC1.0 0x006C9A20 XB1.0 ?.
NiPixelData* NiDX9Renderer::TakeScreenShot(const NiRect<UInt32>* pkScreenRect)
{
    if (m_bDeviceLost)
        return 0;

    NiD3DRect rect;
    NiD3DRect* rectPtr = 0;
    UInt32 width = m_pkCurrOnscreenRenderTargetGroup->GetWidth(0);
    UInt32 height =
        m_pkCurrOnscreenRenderTargetGroup->GetHeight(0);

    if (pkScreenRect)
    {
        if (pkScreenRect->m_left >= width || pkScreenRect->m_top >= height)
            return 0;
        UInt32 left = pkScreenRect->m_left;
        UInt32 top = pkScreenRect->m_top;
        UInt32 clipWidth = pkScreenRect->m_right - left + 1;
        if (clipWidth + left > width)
            clipWidth = width - left;
        UInt32 clipHeight = pkScreenRect->m_bottom - top + 1;
        if (clipHeight + top > height)
            clipHeight = height - top;
        rect.left = left;
        rect.right = left + clipWidth;
        rect.top = top;
        rect.bottom = top + clipHeight;
        rectPtr = &rect;
    }

    NiDX92DBufferData* pkBuffData = NiDX92DBufferData::DynamicCast(
        &NiDX92DBufferData::ms_RTTI, static_cast<NiDX92DBufferData*>(
        m_pkCurrOnscreenRenderTargetGroup->GetBufferRendererData(0)));
    rhi::Surface* surface = pkBuffData->m_pkSurface;

    D3DSURFACE_DESC kDesc;
    surface->GetDesc(&kDesc);
    D3DLOCKED_RECT locked;
    if (surface->LockRect(&locked, (const RECT *)(rectPtr), 0x10) < 0)
        return 0;

    NiPixelData* pixels = new NiPixelData(width, height,
        *m_pkCurrOnscreenRenderTargetGroup->GetPixelFormat(0), 1, 1);
    if (!pixels)
    {
        surface->UnlockRect();
        return NULL;
    }

    UInt32 rowSize = pixels->GetWidth(0) * pixels->GetPixelStride();
    UInt8* destination = pixels->GetPixels(0);
    const UInt8* source = static_cast<const UInt8*>(locked.pBits);
    for (UInt32 row = 0; row < height; ++row)
    {
        memcpy(destination, source, rowSize);
        destination += rowSize;
        source += locked.Pitch;
    }
    surface->UnlockRect();
    return pixels;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00764FE0 XB1.2.1 ? PC1.2 0x0089DF30 PC1.1 0x006C9CB0 PC1.0 0x006C9BB0 XB1.0 ?.
bool NiDX9Renderer::FastCopy(const Ni2DBuffer* pkSrc, Ni2DBuffer* pkDest, const NiRect<unsigned int>* pkSrcRect, unsigned int uiDestX, unsigned int uiDestY) const
{
    if (m_bDeviceLost)
        return false;

    NiDX92DBufferData* sourceData =
        reinterpret_cast<NiDX92DBufferData*>(pkSrc->m_spRendererData.m_pObject);
    NiDX92DBufferData* destinationData = reinterpret_cast<NiDX92DBufferData*>(
        pkDest->m_spRendererData.m_pObject);
    if (!sourceData || !destinationData)
    {
        NiDX9Warning("NiDX9Renderer::FastCopy> Failed - %s",
            "No RendererData found");
        return false;
    }
    if (*reinterpret_cast<const NiPixelFormat*>(sourceData->GetPixelFormat())
        != *reinterpret_cast<const NiPixelFormat*>(
            destinationData->GetPixelFormat()))
    {
        NiDX9Warning("NiDX9Renderer::FastCopy> Failed - %s",
            "Pixel formats do not match");
        return false;
    }

    void* sourceSurface = sourceData->m_pkSurface;
    void* destinationSurface =
        destinationData->m_pkSurface;
    if (!sourceSurface || !destinationSurface)
    {
        NiDX9Warning("NiDX9Renderer::FastCopy> Failed - %s",
            "NULL Surface found");
        return false;
    }

    NiD3DRect sourceArea;
    NiD3DRect destinationArea;
    if (pkSrcRect)
    {
        sourceArea.left = pkSrcRect->m_left;
        sourceArea.right = pkSrcRect->m_right;
        sourceArea.top = pkSrcRect->m_top;
        sourceArea.bottom = pkSrcRect->m_bottom;
    }
    destinationArea.right = sourceArea.right + uiDestX;
    destinationArea.left = uiDestX;
    destinationArea.top = uiDestY;
    destinationArea.bottom = sourceArea.bottom + uiDestY;
    long result;
    if (pkSrcRect)
        result = static_cast<rhi::Device*>(m_pkD3DDevice)->StretchRect(
            (rhi::Surface *)(sourceSurface), (const RECT *)(&sourceArea), (rhi::Surface *)(destinationSurface), (const RECT *)(&destinationArea),
            (D3DTEXTUREFILTERTYPE)(0));
    else
        result = static_cast<rhi::Device*>(m_pkD3DDevice)->StretchRect(
            (rhi::Surface *)(sourceSurface), 0, (rhi::Surface *)(destinationSurface), 0, (D3DTEXTUREFILTERTYPE)(0));
    if (result < 0)
    {
        NiDX9Warning("NiDX9Renderer::FastCopy> Failed StretchRect - %s",
            NiDX9ErrorString(result));
        return false;
    }
    return true;
}

// Name src: EXE. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert; NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00765120 XB1.2.1 ? PC1.2 0x0089E070 PC1.1 0x006C9DF0 PC1.0 0x006C9CF0 XB1.0 ?.
bool NiDX9Renderer::Copy(const Ni2DBuffer* pkSrc, Ni2DBuffer* pkDest, const NiRect<UInt32>* pkSrcRect, const NiRect<UInt32>* pkDestRect, Ni2DBuffer::CopyFilterPreference ePref) const
{
    if (m_bDeviceLost)
        return false;

    assert(pkSrc != NULL);
    assert(pkDest != NULL);

    NiDX92DBufferData* pkSrcRendData = (NiDX92DBufferData*)
        pkSrc->GetRendererData();
    NiDX92DBufferData* pkDestRendData = (NiDX92DBufferData*)
        pkDest->GetRendererData();

    if (pkSrcRendData == NULL || pkDestRendData == NULL)
    {
        Warning("NiDX9Renderer::Copy> "
           "Failed - %s", "No RendererData found");
        return false;
    }
    
    rhi::Surface* pkSourceSurface = pkSrcRendData->GetSurface();
    rhi::Surface* pkDestSurface = pkDestRendData->GetSurface();

    if (pkSourceSurface == NULL || pkDestSurface == NULL)
    {
        Warning("NiDX9Renderer::Copy> "
           "Failed - %s", "NULL Surface found");
        return false;
    }

    RECT kD3DSrcRect;
    if (pkSrcRect != NULL)
    {
        kD3DSrcRect.left    = pkSrcRect->m_left;
        kD3DSrcRect.right   = pkSrcRect->m_right;
        kD3DSrcRect.top     = pkSrcRect->m_top;
        kD3DSrcRect.bottom  = pkSrcRect->m_bottom;
    }
    else
    {
        kD3DSrcRect.left    = 0;
        kD3DSrcRect.right   = pkSrc->GetWidth();
        kD3DSrcRect.top     = 0;
        kD3DSrcRect.bottom  = pkSrc->GetHeight();
    }

    RECT kD3DDestRect;
    if (pkDestRect != NULL)
    {
        kD3DDestRect.left    = pkDestRect->m_left;
        kD3DDestRect.right   = pkDestRect->m_right;
        kD3DDestRect.top     = pkDestRect->m_top;
        kD3DDestRect.bottom  = pkDestRect->m_bottom;
    }
    else
    {
        kD3DDestRect.left    = 0;
        kD3DDestRect.right   = pkDest->GetWidth();
        kD3DDestRect.top     = 0;
        kD3DDestRect.bottom  = pkDest->GetHeight();
    }

    D3DTEXTUREFILTERTYPE eFilterType;
    switch (ePref)
    {
        default:
        case Ni2DBuffer::COPY_FILTER_NONE:
            eFilterType = D3DTEXF_NONE;
            break;
        case Ni2DBuffer::COPY_FILTER_POINT:
            eFilterType = D3DTEXF_POINT;
            break;
        case Ni2DBuffer::COPY_FILTER_LINEAR:
            eFilterType = D3DTEXF_LINEAR;
            break;
    }

    assert(m_pkD3DDevice9);
    HRESULT hr = m_pkD3DDevice9->StretchRect(pkSourceSurface,
        &kD3DSrcRect, pkDestSurface, &kD3DDestRect,
        eFilterType);

    if (FAILED(hr))
    {
        Warning("NiDX9Renderer::Copy> "
           "Failed StretchRect - %s", 
            NiDX9ErrorString((unsigned int)hr));
        return false;
    }
    return true;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00763560 XB1.2.1 0x825BC280 PC1.2 0x0089C460 PC1.1 0x006C8200 PC1.0 0x006C80E0 XB1.0 ?.
bool NiDX9Renderer::CreateSourceTextureRendererData(NiSourceTexture* pkTexture)
{
    LockSourceDataCriticalSection();
    NiDX9TextureData* pkData = 
        (NiDX9TextureData*)(pkTexture->GetRendererData());

    if (!pkData)
        pkData = NiDX9SourceTextureData::Create(pkTexture, this); 
    UnlockSourceDataCriticalSection();

    if (!pkData)
        return false;

    return true;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007635C0 XB1.2.1 0x825B6038 PC1.2 0x0089C4C0 PC1.1 0x006C8260 PC1.0 0x006C8140 XB1.0 ?.
bool NiDX9Renderer::CreateSourceCubeMapRendererData(NiSourceCubeMap* pkCubeMap)
{
    LockSourceDataCriticalSection();
    NiDX9SourceCubeMapData* pkData 
        = (NiDX9SourceCubeMapData*)pkCubeMap->GetRendererData();

    if (pkData)
        return true;
    NiDX9TextureData* data = NiDX9SourceCubeMapData_Create(pkCubeMap, this);
    m_kSourceDataCriticalSection.Unlock();
    return data ? true : false;
}

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x007687D0 XB1.2.1 ? PC1.2 0x008A1720 PC1.1 0x006CD2F0 PC1.0 0x006CD1F0 XB1.0 ?.
bool NiDX9Renderer::Create2DBufferRendererData(Ni2DBuffer* pkBuffer,
    const NiPixelFormat* pkFormat)
{
    if (!pkBuffer || !pkFormat)
        return false;

    if (pkBuffer->IsKindOf(&NiDepthStencilBuffer::ms_RTTI))
    {
        NiDepthStencilBuffer* pkDSB = (NiDepthStencilBuffer*)pkBuffer;
        NiDX9AdditionalDepthStencilBufferData* pkData =
            NiDX9AdditionalDepthStencilBufferData::Create((rhi::Device*)m_pkD3DDevice, pkDSB, pkFormat);
        return pkData ? true : false;
    }

    return false;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00763620 XB1.2.1 0x825BC488 PC1.2 0x0089C520 PC1.1 0x006C82D0 PC1.0 0x006C81B0 XB1.0 ?.
void* NiDX9Renderer::LockDynamicTexture(const NiTexture::RendererData* pkRData, SInt32& iPitch)
{
    // Discard the entire pixel buffer.  Caller will refill with pixels.
    
    iPitch = 0; // Initialize in case there's an error return.

    NiDX9TextureData* pkTxtrData = (NiDX9TextureData*)(pkRData);
    if (!pkTxtrData)
        return NULL;

    // Call GetAsDynamicTexture() so app won't crash in case this function
    // gets called using a non-dynamic texture, accidentally.
    NiDX9DynamicTextureData* pkDynTxtrData = pkTxtrData->GetAsDynamicTexture();
    if (!pkDynTxtrData)
        return NULL;

    // Sanity check - error return if dynamic texture is already locked.
    if (pkDynTxtrData->IsLocked())
        return NULL;

    D3DTexturePtr pkD3DTexture = NULL;
    DWORD dwLockingFlags = 0;
    if (IsDynamicTexturesCapable())
    {   // Get the video memory texture.
        pkD3DTexture = (D3DTexturePtr)(pkDynTxtrData->GetD3DTexture());
        dwLockingFlags = D3DLOCK_DISCARD;
    }
    else
    {   // Get the system memory texture.
        pkD3DTexture = (D3DTexturePtr)(pkDynTxtrData->GetSysMemTexture());
    }

    if (!pkD3DTexture)
        return NULL;

    // Lock the bits of the texture, whether video or system memory.
    D3DLOCKED_RECT kLockedRect;
    HRESULT eD3dRet = pkD3DTexture->LockRect(0, &kLockedRect, NULL,
        dwLockingFlags);
    if (FAILED(eD3dRet))
    {
        NiDX9Renderer::Warning("NiDX9Renderer::LockDynamicTexture Failed> "
            "LockRect - %s", NiDX9ErrorString((unsigned int)eD3dRet));
        return NULL;
    }

    iPitch = kLockedRect.Pitch;
    void* pvBits = (void*)(kLockedRect.pBits);
    pkDynTxtrData->SetLocked(true);

    return pvBits;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007636F0 XB1.2.1 0x825BC578 PC1.2 0x0089C5F0 PC1.1 0x006C8390 PC1.0 0x006C8270 XB1.0 ?.
bool NiDX9Renderer::UnLockDynamicTexture(const NiTexture::RendererData* pkRData)
{
    NiDX9TextureData* pkTxtrData = (NiDX9TextureData*)(pkRData);
    if (!pkTxtrData)
        return false;

    // Call GetAsDynamicTexture() so app won't crash in case this function
    // gets called using a non-dynamic texture, accidentally.
    NiDX9DynamicTextureData* pkDynTxtrData =
        pkTxtrData->GetAsDynamicTexture();
    if (!pkDynTxtrData)
        return false;

    // Sanity check - error return if dynamic texture is already unlocked.
    if (!pkDynTxtrData->IsLocked())
        return false;

    D3DTexturePtr pkD3DTexture = NULL;
    if (IsDynamicTexturesCapable())
    {   // Get the video memory texture.
        pkD3DTexture = (D3DTexturePtr)(pkDynTxtrData->GetD3DTexture());
    }
    else
    {   // Get the system memory texture.
        pkD3DTexture = (D3DTexturePtr)(pkDynTxtrData->GetSysMemTexture());
    }
    if (!pkD3DTexture)
        return false;

    HRESULT eD3dRet = pkD3DTexture->UnlockRect(0);
    if (FAILED(eD3dRet))
    {
        NiDX9Renderer::Warning(
            "NiDX9Renderer::UnLockDynamicTexture Failed> "
            "UnlockRect - %s", NiDX9ErrorString((unsigned int)eD3dRet));
        return false;
    }

    if (!IsDynamicTexturesCapable())
    {
        // Get the video memory texture.
        D3DTexturePtr pkD3DVidMemTexture =
            (D3DTexturePtr)(pkDynTxtrData->GetD3DTexture());
        if (!pkD3DVidMemTexture)
            return false;

        // Update the video memory texture.
        eD3dRet =
            m_pkD3DDevice9->UpdateTexture(pkD3DTexture, pkD3DVidMemTexture);
        if (FAILED(eD3dRet))
        {
            NiDX9Renderer::Warning(
                "NiDX9Renderer::UnLockDynamicTexture Failed> "
                "UpdateTexture - %s",
                NiDX9ErrorString((unsigned int)eD3dRet));
            return false;
        }
    }

    pkDynTxtrData->SetLocked(false);

    return true;
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x00768AC0 XB1.2.1 ? PC1.2 F0x00416640 PC1.1 0x006CD5C0 PC1.0 0x006CD5C0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >,NiVBBlock *,NiDX9Renderer::PrePackObject *>;

// FUNCTION PC1.2.1 0x00768BB0 XB1.2.1 ? PC1.2 0x008A1AC0 PC1.1 0x006CD730 PC1.0 0x006CD700 XB1.0 ?.
template class NiTPointerListBase<NiTPointerAllocator<unsigned int>,NiPointer<NiDX92DBufferData> >;

// FUNCTION PC1.2.1 0x00768BE0 XB1.2.1 ? PC1.2 0x008A1AF0 PC1.1 0x006CD760 PC1.0 0x006CD730 XB1.0 ?.
template class NiTPointerListBase<NiTPointerAllocator<unsigned int>,NiD3DShaderInterface *>;

// FUNCTION PC1.2.1 0x0076B490 XB1.2.1 ? PC1.2 0x008A43B0 PC1.1 0x006CE7F0 PC1.0 0x006CE7C0 XB1.0 ?.
template class NiTPointerMap<NiVBBlock *,NiDX9Renderer::PrePackObject *>;

// FUNCTION PC1.2.1 0x0076B4D0 XB1.2.1 ? PC1.2 0x008A43F0 PC1.1 0x006CE830 PC1.0 0x006CE800 XB1.0 ?.
template class NiTPointerMap<HWND__ *,NiPointer<NiRenderTargetGroup> >;

// FUNCTION PC1.2.1 0x0076B510 XB1.2.1 ? PC1.2 0x008A4430 PC1.1 0x006CE870 PC1.0 0x006CE840 XB1.0 ?.
template class NiTPointerMap<NiRenderedTexture *,NiDX9RenderedTextureData *>;

// FUNCTION PC1.2.1 0x0076B550 XB1.2.1 ? PC1.2 0x008A4470 PC1.1 0x006CE8B0 PC1.0 0x006CE880 XB1.0 ?.
template class NiTPointerMap<NiRenderedCubeMap *,NiDX9RenderedCubeMapData *>;

// FUNCTION PC1.2.1 0x0076B590 XB1.2.1 ? PC1.2 0x008A44B0 PC1.1 0x006CE8F0 PC1.0 0x006CE8C0 XB1.0 ?.
template class NiTPointerMap<NiDynamicTexture *,NiDX9DynamicTextureData *>;

// FUNCTION PC1.2.1 0x00775390 XB1.2.1 ? PC1.2 0x008B65B0 PC1.1 0x006DA1C0 PC1.0 0x006DA210 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >,_D3DFORMAT,NiDX9DeviceDesc::DisplayFormatInfo::RenderTargetInfo *>;

// FUNCTION PC1.2.1 0x007753C0 XB1.2.1 ? PC1.2 0x008B65E0 PC1.1 0x006DA2B0 PC1.0 0x006DA300 XB1.0 ?.
template class NiTPointerListBase<NiTPointerAllocator<unsigned int>,NiDX9DeviceDesc::DisplayFormatInfo *>;

// FUNCTION PC1.2.1 0x00775D60 XB1.2.1 ? PC1.2 0x008B6F80 PC1.1 0x006E40B0 PC1.0 0x006DA330 XB1.0 ?.
template class NiTPointerMap<_D3DFORMAT,NiDX9DeviceDesc::DisplayFormatInfo::RenderTargetInfo *>;

// FUNCTION PC1.2.1 0x00776370 XB1.2.1 ? PC1.2 0x008B7550 PC1.1 0x006DB170 PC1.0 0x006DB1C0 XB1.0 ?.
template class NiTPointerListBase<NiTPointerAllocator<unsigned int>,NiLight *>;

// FUNCTION PC1.2.1 0x00776C00 XB1.2.1 ? PC1.2 0x008B7D90 PC1.1 0x006E3FB0 PC1.0 0x006DB5D0 XB1.0 ?.
template class NiTPointerMap<NiLight *,NiDX9LightManager::LightEntry *>;

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x00763F30 XB1.2.1 ? PC1.2 0x0089CE70 PC1.1 F0x006C8BB0 PC1.0 0x006C8A80 XB1.0 ?.
template class NiTArray<bool (*)(void *)>;

// FUNCTION PC1.2.1 0x00763EB0 XB1.2.1 ? PC1.2 0x0089CDF0 PC1.1 0x006C8B10 PC1.0 0x006C8A00 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, NiD3DShaderInterface * >;

// Name src: inferred.
// FUNCTION PC1.2.1 0x00774990 XB1.2.1 ? PC1.2 0x008B5BB0 PC1.1 0x006D9790 PC1.0 0x006D97E0 XB1.0 ?.
UInt32 NiDX9GetD3DFormatIndex(UInt32 format)
{
    switch (format)
    {
    case 0:
        return 0;
    case 20:
        return 1;
    case 21:
        return 2;
    case 22:
        return 3;
    case 23:
        return 4;
    case 24:
        return 5;
    case 25:
        return 6;
    case 26:
        return 7;
    case 27:
        return 8;
    case 28:
        return 9;
    case 29:
        return 10;
    case 30:
        return 11;
    case 111:
        return 12;
    case 112:
        return 13;
    case 113:
        return 14;
    case 114:
        return 15;
    case 115:
        return 16;
    case 116:
        return 17;
    default:
        return 0;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00774AE0 XB1.2.1 ? PC1.2 0x008B5D00 PC1.1 0x006D98E0 PC1.0 0x006D9930 XB1.0 ?.
void NiDX9GetDepthStencilBits(UInt32 format, UInt32* depthBits,
    UInt32* stencilBits)
{
    switch (format)
    {
    case 70:
        *depthBits = 16;
        *stencilBits = 0;
        return;
    case 75:
        *depthBits = 24;
        *stencilBits = 8;
        return;
    case 71:
        *depthBits = 32;
        *stencilBits = 0;
        return;
    case 73:
        *depthBits = 15;
        *stencilBits = 1;
        return;
    case 80:
        *depthBits = 16;
        *stencilBits = 0;
        return;
    case 77:
        *depthBits = 24;
        *stencilBits = 0;
        return;
    case 79:
        *depthBits = 24;
        *stencilBits = 4;
        return;
    default:
        *depthBits = 0;
        *stencilBits = 0;
        return;
    }
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00774BD0 XB1.2.1 0x825E9BE8 PC1.2 0x008B5DF0 PC1.1 0x006D99D0 PC1.0 0x006D9A20 XB1.0 ?.
char* NiDX9SystemDesc::GetD3D9FormatString(D3DFORMAT format)
{
    switch (format)
    {
    case 0x14:
        return "D3DFMT_R8G8B8";
    case 0x15:
        return "D3DFMT_A8R8G8B8";
    case 0x16:
        return "D3DFMT_X8R8G8B8";
    case 0x17:
        return "D3DFMT_R5G6B5";
    case 0x18:
        return "D3DFMT_X1R5G5B5";
    case 0x19:
        return "D3DFMT_A1R5G5B5";
    case 0x1A:
        return "D3DFMT_A4R4G4B4";
    case 0x1B:
        return "D3DFMT_R3G3B2";
    case 0x1C:
        return "D3DFMT_A8";
    case 0x1D:
        return "D3DFMT_A8R3G3B2";
    case 0x1E:
        return "D3DFMT_X4R4G4B4";
    case 0x1F:
        return "D3DFMT_A2B10G10R10";
    case 0x20:
        return "D3DFMT_A8B8G8R8";
    case 0x21:
        return "D3DFMT_X8B8G8R8";
    case 0x22:
        return "D3DFMT_G16R16";
    case 0x23:
        return "D3DFMT_A2R10G10B10";
    case 0x24:
        return "D3DFMT_A16B16G16R16";
    case 0x28:
        return "D3DFMT_A8P8";
    case 0x29:
        return "D3DFMT_P8";
    case 0x32:
        return "D3DFMT_L8";
    case 0x33:
        return "D3DFMT_A8L8";
    case 0x34:
        return "D3DFMT_A4L4";
    case 0x3C:
        return "D3DFMT_V8U8";
    case 0x3D:
        return "D3DFMT_L6V5U5";
    case 0x3E:
        return "D3DFMT_X8L8V8U8";
    case 0x3F:
        return "D3DFMT_Q8W8V8U8";
    case 0x40:
        return "D3DFMT_V16U16";
    case 0x43:
        return "D3DFMT_A2W10V10U10";
    case 0x46:
        return "D3DFMT_D16_LOCKABLE";
    case 0x47:
        return "D3DFMT_D32";
    case 0x49:
        return "D3DFMT_D15S1";
    case 0x4B:
        return "D3DFMT_D24S8";
    case 0x4D:
        return "D3DFMT_D24X8";
    case 0x4F:
        return "D3DFMT_D24X4S4";
    case 0x50:
        return "D3DFMT_D16";
    case 0x52:
        return "D3DFMT_D32F_LOCKABLE";
    case 0x53:
        return "D3DFMT_D24FS8";
    case 0x51:
        return "D3DFMT_L16";
    case 0x64:
        return "D3DFMT_VERTEXDATA";
    case 0x65:
        return "D3DFMT_INDEX16";
    case 0x66:
        return "D3DFMT_INDEX32";
    case 0x6E:
        return "D3DFMT_Q16W16V16U16";
    case 0x6F:
        return "D3DFMT_R16F";
    case 0x70:
        return "D3DFMT_G16R16F";
    case 0x71:
        return "D3DFMT_A16B16G16R16F";
    case 0x72:
        return "D3DFMT_R32F";
    case 0x73:
        return "D3DFMT_G32R32F";
    case 0x74:
        return "D3DFMT_A32B32G32R32F";
    case 0x75:
        return "D3DFMT_CxV8U8";
    case 0x3154454D:
        return "D3DFMT_MULTI2_ARGB8";
    case 0x32545844:
        return "D3DFMT_DXT2";
    case 0x31545844:
        return "D3DFMT_DXT1";
    case 0x32595559:
        return "D3DFMT_YUY2";
    case 0x33545844:
        return "D3DFMT_DXT3";
    case 0x34545844:
        return "D3DFMT_DXT4";
    case 0x42475247:
        return "D3DFMT_G8R8_G8B8";
    case 0x35545844:
        return "D3DFMT_DXT5";
    case 0x47424752:
        return "D3DFMT_R8G8_B8G8";
    case 0x59565955:
        return "D3DFMT_UYVY";
    default:
        return "UNKNOWN";
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00774EE0 XB1.2.1 ? PC1.2 0x008B6100 PC1.1 0x006D9CE0 PC1.0 0x006D9D30 XB1.0 ?.
SInt32 NiDX9GetD3DFormatBits(SInt32 format)
{
    switch (format)
    {
    case 27:
    case 28:
    case 41:
    case 50:
    case 52:
        return 8;
    case 23:
    case 24:
    case 25:
    case 26:
    case 29:
    case 30:
    case 34:
    case 40:
    case 51:
    case 60:
    case 61:
    case 70:
    case 73:
    case 80:
    case 81:
    case 101:
    case 111:
    case 117:
        return 16;
    case 20:
        return 24;
    case 21:
    case 22:
    case 31:
    case 32:
    case 33:
    case 35:
    case 62:
    case 63:
    case 64:
    case 67:
    case 71:
    case 75:
    case 77:
    case 79:
    case 82:
    case 83:
    case 102:
    case 112:
    case 114:
        return 32;
    case 36:
    case 110:
    case 113:
    case 115:
        return 64;
    case 116:
        return 128;
    case 0x0:
    case 0x64:
    case 0x3154454D:
    case 0x32545844:
    case 0x31545844:
    case 0x32595559:
    case 0x33545844:
    case 0x34545844:
    case 0x35545844:
    case 0x42475247:
    case 0x47424752:
    case 0x59565955:
        return 0;
    default:
        return -1;
    }
}

// FUNCTION PC1.2.1 0x00775010 XB1.2.1 ? PC1.2 0x008B6230 PC1.1 0x006D9E40 PC1.0 0x006D9E90 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, NiDX9DeviceDesc::DisplayFormatInfo * >;

// FUNCTION PC1.2.1 0x007762B0 XB1.2.1 ? PC1.2 0x008B7490 PC1.1 0x006DB0A0 PC1.0 0x006DB0F0 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, NiLight * >;

// FUNCTION PC1.2.1 0x007D1FB0 XB1.2.1 ? PC1.2 0x007E0FC0 PC1.1 0x00867180 PC1.0 0x00867000 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, NiPointer<NiAVObject > >;

// FUNCTION PC1.2.1 0x00763E90 XB1.2.1 ? PC1.2 0x0089CDD0 PC1.1 F0x006C8B10 PC1.0 0x006C89E0 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, NiPointer<NiDX92DBufferData > >;

// FUNCTION PC1.2.1 0x007D1F90 XB1.2.1 ? PC1.2 0x007E0FA0 PC1.1 F0x0086C280 PC1.0 F0x0086C0B0 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, NiPointer<NiTriBasedGeom > >;

// FUNCTION PC1.2.1 0x00768B80 XB1.2.1 ? PC1.2 0x008A1A36 PC1.1 0x006CD6C0 PC1.0 0x006CD6C0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, NiDynamicTexture *, NiDX9DynamicTextureData * >;

// FUNCTION PC1.2.1 0x00776340 XB1.2.1 ? PC1.2 0x008B7520 PC1.1 0x006DB130 PC1.0 0x006DB180 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, NiLight *, NiDX9LightManager::LightEntry * >;

// FUNCTION PC1.2.1 0x00768B50 XB1.2.1 ? PC1.2 0x008A1A30 PC1.1 0x006CD680 PC1.0 0x006CD680 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, NiRenderedCubeMap *, NiDX9RenderedCubeMapData * >;

// FUNCTION PC1.2.1 0x00768B20 XB1.2.1 ? PC1.2 0x008A1A00 PC1.1 0x006CD640 PC1.0 0x006CD640 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, NiRenderedTexture *, NiDX9RenderedTextureData * >;

// Name src: EXE.
// FUNCTION PC1.2.1 0x00768A50 XB1.2.1 0x825B72E0 PC1.2 0x008BBE90 PC1.1 0x006CD490 PC1.0 0x006E1510 XB1.0 ?.

// FUNCTION PC1.2.1 0x00768AF0 XB1.2.1 ? PC1.2 0x008A19D0 PC1.1 0x006CD600 PC1.0 0x006CD600 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, HWND__ *, NiPointer<NiRenderTargetGroup > >;

// Name src: inferred.
// FUNCTION PC1.2.1 0x00775090 XB1.2.1 ? PC1.2 0x008B62B0 PC1.1 0x006D9EC0 PC1.0 0x006D9F10 XB1.0 ?.
UInt32 NiDX9AdapterDesc::ModeDesc::GetNearestRefreshRate(UInt32 rate)
{
    if (rate == 0)
        return 0;

#ifdef VIBLIVION
    // Retail starts from best = 0, so a match at the list head returned 0 (driver default).
    NiTListIterator position = m_kRefreshRates.GetHeadPos();
    UInt32 best = m_kRefreshRates.GetNext(position);
    UInt32 bestDelta = abs(int(best - rate));
#else
    NiTListIterator position = m_kRefreshRates.GetHeadPos();
    UInt32 bestDelta = abs(int(m_kRefreshRates.GetNext(position) - rate));
    UInt32 best = 0;
#endif
    while (position)
    {
        UInt32 current = m_kRefreshRates.GetNext(position);
        UInt32 delta = abs(int(current - rate));
        if (delta < bestDelta)
        {
            bestDelta = delta;
            best = current;
        }
    }
    return best;
}

extern void NiDX9GetDepthStencilBits(UInt32 format, UInt32* depthBits,
    UInt32* stencilBits);

static const UInt32 s_auiDepthStencilFormats[9] =
    { 70, 71, 73, 75, 77, 79, 82, 83, 80 };

// Name src: inferred.
// FUNCTION PC1.2.1 0x007750F0 XB1.2.1 ? PC1.2 0x008B6310 PC1.1 0x006D9F20 PC1.0 0x006D9F70 XB1.0 ?.
UInt32 NiDX9DeviceDesc::DisplayFormatInfo::GetNearestDepthStencilFormat(
    UInt32 renderTargetFormat, UInt32 depthBits, UInt32 stencilBits)
{
    UInt32 best = 0;
    RenderTargetInfo* info = 0;
    if (m_kRenderTargets.GetAt((_D3DFORMAT)renderTargetFormat, info))
    {
        UInt32 closest = 0;
        UInt32 bestDepth = 0;
        UInt32 bestStencil = 0;
        for (UInt32 i = 0; i < DEPTH_STENCIL_NUM; i++)
        {
            if (!info->m_akFullscreenDSFormats[i].m_bValid)
                continue;
            UInt32 format = s_auiDepthStencilFormats[i];
            UInt32 depth = 0;
            UInt32 stencil = 0;
            NiDX9GetDepthStencilBits(format, &depth, &stencil);
            if ((abs((int)bestDepth - (int)depthBits) >= abs((int)depth - (int)depthBits)) &&
                (abs((int)bestStencil - (int)stencilBits) >= abs((int)stencil - (int)stencilBits)))
            {
                bestDepth = depth;
                bestStencil = stencil;
                closest = format;
            }
        }
        best = closest;
    }
    return best;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00775280 XB1.2.1 ? PC1.2 0x008B64A0 PC1.1 0x006DA0B0 PC1.0 0x006DA100 XB1.0 ?.
UInt32 NiDX9DeviceDesc::GetNearestDepthStencilFormat(UInt32 backBufferFormat,
    UInt32 frontBufferFormat, UInt32 depthBits, UInt32 stencilBits)
{
    NiTListIterator position = m_kScreenFormats.GetHeadPos();
    while (position)
    {
        DisplayFormatInfo* info = m_kScreenFormats.GetNext(position);
        if (info && info->m_eFormat == (_D3DFORMAT)backBufferFormat)
        {
            if (stencilBits)
            {
                if (depthBits > 16)
                {
                    depthBits = 24;
                    if (stencilBits != 1)
                        stencilBits = 8;
                }
                else if (stencilBits != 1)
                {
                    depthBits = 24;
                    stencilBits = 8;
                }
                else
                {
                    depthBits = 15;
                    stencilBits = 1;
                }
            }
            return info->GetNearestDepthStencilFormat(frontBufferFormat,
                depthBits, stencilBits);
        }
    }
    return 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00775320 XB1.2.1 ? PC1.2 0x008B6540 PC1.1 0x006DA150 PC1.0 0x006DA1A0 XB1.0 ?.
NiDX9AdapterDesc::ModeDesc* NiDX9AdapterDesc::GetMatchingMode(UInt32 format,
    UInt32 width, UInt32 height, UInt32* refreshRate)
{
    ModeDesc* match = 0;
    for (UInt32 i = 0; i < m_kModeList.m_usSize; i++)
    {
        ModeDesc* mode = m_kModeList.m_pBase[i];
        if (mode && mode->m_eD3DFormat == (_D3DFORMAT)format &&
            mode->m_uiWidth == width && mode->m_uiHeight == height)
        {
            match = mode;
            *refreshRate = mode->GetNearestRefreshRate(*refreshRate);
        }
    }
    return match;
}

extern UInt32 FrameBufferFormatToD3D(UInt32 index);

// FUNCTION PC1.2.1 0x007753F0 XB1.2.1 ? PC1.2 0x008B6610 PC1.1 0x006DA320 PC1.0 0x006DA370 XB1.0 ?.
NiDX9DeviceDesc::DisplayFormatInfo::DisplayFormatInfo(rhi::Instance* d3d,
    UInt32 adapter, UInt32 deviceType, _D3DFORMAT format, bool bFullscreen,
    bool bWindowed)
    : m_kRenderTargets(37)
{
    m_eFormat = format;
    m_bFullscreen = bFullscreen;
    m_bWindowed = bWindowed;

    for (UInt32 target = 0; target < 18; target++)
    {
        if (target == 0)
            continue;
        UInt32 targetFormat = FrameBufferFormatToD3D(target);
        if (d3d->CheckDeviceFormat(adapter, (D3DDEVTYPE)deviceType, format,
            D3DUSAGE_RENDERTARGET, D3DRTYPE_SURFACE, (D3DFORMAT)targetFormat) < 0)
            continue;

        RenderTargetInfo* pkRenderTarget = new RenderTargetInfo();

        UInt32 windowedMask = 0;
        UInt32 fullscreenMask = 0;
        UInt32 windowedQuality = 0;
        UInt32 fullscreenQuality = 0;

        UInt32 i = 0;
        for (; i < 16; i++)
        {
            DWORD result;
            D3DMULTISAMPLE_TYPE type = (D3DMULTISAMPLE_TYPE)(i + 1);
            if (bWindowed &&
                d3d->CheckDeviceMultiSampleType(adapter, (D3DDEVTYPE)deviceType,
                format, TRUE, type, &result) >= 0)
            {
                if (type == D3DMULTISAMPLE_NONMASKABLE)
                    windowedQuality = result;
                windowedMask |= (1 << i);
            }

            if (bFullscreen &&
                d3d->CheckDeviceMultiSampleType(adapter, (D3DDEVTYPE)deviceType,
                format, FALSE, type, &result) >= 0)
            {
                if (type == D3DMULTISAMPLE_NONMASKABLE)
                    fullscreenQuality = result;
                fullscreenMask |= (1 << i);
            }
        }

        // Check for depth stencil support for the render target type
        bool bDSFound = false;
        for (i = 0; i < DEPTH_STENCIL_NUM; i++)
        {
            UInt32 depthFormat = s_auiDepthStencilFormats[i];

            if (d3d->CheckDeviceFormat(adapter, (D3DDEVTYPE)deviceType, format,
                D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, (D3DFORMAT)depthFormat) < 0)
                continue;

            if (d3d->CheckDepthStencilMatch(adapter, (D3DDEVTYPE)deviceType, format,
                (D3DFORMAT)targetFormat, (D3DFORMAT)depthFormat) < 0)
                continue;

            bDSFound = true;

            DepthStencilInfo* windowedInfo = &(pkRenderTarget->m_akWindowedDSFormats[i]);
            DepthStencilInfo* fullscreenInfo = &(pkRenderTarget->m_akFullscreenDSFormats[i]);

            windowedInfo->m_bValid = bWindowed;
            fullscreenInfo->m_bValid = bFullscreen;

            for (UInt32 msIndex = 0; msIndex < 16; msIndex++)
            {
                UInt32 mask = 1 << msIndex;
                D3DMULTISAMPLE_TYPE type = (D3DMULTISAMPLE_TYPE)(msIndex + 1);

                if ((windowedMask | mask) != 0)
                {
                    DWORD result;
                    if (d3d->CheckDeviceMultiSampleType(adapter,
                        (D3DDEVTYPE)deviceType, (D3DFORMAT)depthFormat, TRUE,
                        type, &result) >= 0)
                    {
                        if (type == D3DMULTISAMPLE_NONMASKABLE)
                            windowedInfo->m_ucMultiSampleQuality = (UInt8)result;
                        windowedInfo->m_usMultiSampleTypes |= mask;
                    }
                }

                if ((fullscreenMask | mask) != 0)
                {
                    DWORD result;
                    if (d3d->CheckDeviceMultiSampleType(adapter,
                        (D3DDEVTYPE)deviceType, (D3DFORMAT)depthFormat, FALSE,
                        type, &result) >= 0)
                    {
                        if (type == D3DMULTISAMPLE_NONMASKABLE)
                            fullscreenInfo->m_ucMultiSampleQuality = (UInt8)result;
                        fullscreenInfo->m_usMultiSampleTypes |= mask;
                    }
                }
            }
        }

        if (bDSFound)
            m_kRenderTargets.SetAt((_D3DFORMAT)targetFormat, pkRenderTarget);
        else
            delete pkRenderTarget;
    }
}

extern SInt32 NiDX9GetD3DFormatBits(SInt32 format);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007759A0 XB1.2.1 ? PC1.2 0x008B6BC0 PC1.1 0x006DA880 PC1.0 0x006DA8D0 XB1.0 ?.
NiDX9AdapterDesc::ModeDesc::ModeDesc(D3DDISPLAYMODE& kD3DMode) :
    m_uiWidth(kD3DMode.Width),
    m_uiHeight(kD3DMode.Height),
    m_eD3DFormat(kD3DMode.Format)
{
    m_kRefreshRates.AddHead(kD3DMode.RefreshRate);
    m_uiBPP = NiDX9SystemDesc::GetBPPFromFormat(kD3DMode.Format);
}

// FUNCTION PC1.2.1 0x00775780 XB1.2.1 ? PC1.2 0x008B69A0 PC1.1 0x006DA620 PC1.0 0x006DA670 XB1.0 ?.
NiDX9DeviceDesc::NiDX9DeviceDesc(rhi::Instance* d3d, UInt32 adapter,
    UInt32 deviceType, UInt32 renderFormat,
    NiTPointerList<UInt32>* kFormats) throw()
    : m_kD3DDevType(deviceType)
{
    if (!(d3d->GetDeviceCaps(adapter,
        (D3DDEVTYPE)m_kD3DDevType, &m_kD3DCaps9) < 0))
    {
        NiTListIterator position = kFormats->GetHeadPos();
        while (position)
        {
            UInt32 format = kFormats->GetNext(position);
            if (!format)
                continue;
            UInt32 count = d3d->GetAdapterModeCount(adapter, (D3DFORMAT)format);
            for (UInt32 i = 0; i < count; i++)
            {
                D3DDISPLAYMODE mode;
                bool windowed = false;
                bool fullscreen = false;
                if (d3d->EnumAdapterModes(adapter, (D3DFORMAT)format, i, &mode) >= 0)
                {
                    d3d->CheckDeviceType(adapter, (D3DDEVTYPE)m_kD3DDevType,
                        mode.Format, mode.Format, FALSE);
                    fullscreen = true;
                }
                if (d3d->CheckDeviceType(adapter, (D3DDEVTYPE)m_kD3DDevType,
                    (D3DFORMAT)renderFormat, mode.Format, TRUE) >= 0)
                    windowed = true;
                if (!fullscreen && !windowed)
                    continue;

                NiTListIterator screen = m_kScreenFormats.GetHeadPos();
                bool known = false;
                while (screen)
                {
                    DisplayFormatInfo* info = m_kScreenFormats.GetNext(screen);
                    if (info && info->m_eFormat == (_D3DFORMAT)mode.Format)
                    {
                        known = true;
                        break;
                    }
                }
                if (!known)
                {
                    DisplayFormatInfo* info = new DisplayFormatInfo(d3d,
                        adapter, m_kD3DDevType, (_D3DFORMAT)mode.Format,
                        fullscreen, windowed);
                    m_kScreenFormats.AddTail(info);
                }
            }
        }
    }
    else
    {
        m_kD3DCaps9.DeviceType = (D3DDEVTYPE)0;
    }

    NiTListIterator screen = m_kScreenFormats.GetHeadPos();
    while (screen)
    {
        DisplayFormatInfo* info = m_kScreenFormats.GetNext(screen);
        if (info->m_eFormat == (_D3DFORMAT)renderFormat)
        {
            if (info->m_bWindowed)
            {
                m_bRenderWindowed = true;
                return;
            }
            break;
        }
    }
    m_bRenderWindowed = false;
}

// Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00775A20 XB1.2.1 0x825CF0A8 PC1.2 0x008B6C40 PC1.1 0x006DA900 PC1.0 0x006DA950 XB1.0 ?.
NiDX9AdapterDesc::NiDX9AdapterDesc(rhi::Instance* pkD3D9, UInt32 adapter,
    NiTPointerList<UInt32>* kFormats) throw()
    : m_uiAdapter(adapter), m_kModeList(32, 16)
{
    pkD3D9->GetAdapterIdentifier(m_uiAdapter, 0, &m_kAdapterIdentifier);

    NiTListIterator kIter = kFormats->GetHeadPos();
    while (kIter)
    {
        D3DFORMAT eFormat = (D3DFORMAT)kFormats->GetNext(kIter);
        if (eFormat == D3DFMT_UNKNOWN)
            continue;

        D3DDISPLAYMODE kD3DMode;
        unsigned int uiTotalAdapterModes = pkD3D9->GetAdapterModeCount(
            m_uiAdapter, eFormat);

        for (unsigned int i = 0; i < uiTotalAdapterModes; i++)
        {
            HRESULT eD3dRet = pkD3D9->EnumAdapterModes(m_uiAdapter, eFormat,
                i, &kD3DMode);
            if (FAILED(eD3dRet))
                continue;

            ModeDesc* pkCurrentMode = NULL;

            for (unsigned int j = 0; j < m_kModeList.GetSize(); j++)
            {
                ModeDesc* pkMode = m_kModeList.GetAt(j);

                if (pkMode && (pkMode->m_eD3DFormat == eFormat) &&
                    (pkMode->m_uiWidth == kD3DMode.Width) &&
                    (pkMode->m_uiHeight == kD3DMode.Height))
                {
                    pkCurrentMode = pkMode;
                    pkMode->m_kRefreshRates.AddTail(kD3DMode.RefreshRate);
                }
            }

            if (pkCurrentMode == NULL)
            {
                pkCurrentMode = new ModeDesc(kD3DMode);

                m_kModeList.Add(pkCurrentMode);
            }
        }
    }

    D3DDISPLAYMODE kCurrDisplaymode;
    pkD3D9->GetAdapterDisplayMode(m_uiAdapter, &kCurrDisplaymode);

    m_pkHALDeviceDesc = new NiDX9DeviceDesc(pkD3D9, adapter, 1, kCurrDisplaymode.Format,
        kFormats);
    m_pkREFDeviceDesc = new NiDX9DeviceDesc(pkD3D9, adapter, 2, kCurrDisplaymode.Format,
        kFormats);
}

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007756F0 XB1.2.1 ? PC1.2 0x008B6910 PC1.1 0x006DA200 PC1.0 0x006DA250 XB1.0 ?.
NiDX9DeviceDesc::DisplayFormatInfo::~DisplayFormatInfo()
{
    NiTMapIterator kIter = m_kRenderTargets.GetFirstPos();

    while (kIter)
    {
        D3DFORMAT eFormat;
        RenderTargetInfo* pkRenderTarget;
        m_kRenderTargets.GetNext(kIter, eFormat, pkRenderTarget);

        delete pkRenderTarget;
    }
}

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00775DA0 XB1.2.1 ? PC1.2 0x008B6FC0 PC1.1 0x006DA830 PC1.0 0x006DA880 XB1.0 ?.
NiDX9DeviceDesc::~NiDX9DeviceDesc()
{
    NiTListIterator kListPos = m_kScreenFormats.GetHeadPos();
    while (kListPos)
    {
        DisplayFormatInfo* pkFormatInfo = m_kScreenFormats.GetNext(kListPos);
        delete pkFormatInfo;
    }
}

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00775E30 XB1.2.1 ? PC1.2 0x008B7050 PC1.1 0x006DAC40 PC1.0 0x006DAC90 XB1.0 ?.
NiDX9AdapterDesc::~NiDX9AdapterDesc()
{
    for (unsigned int i = 0; i < m_kModeList.GetSize(); i++)
    {
        delete m_kModeList.GetAt(i);
    }

    delete m_pkHALDeviceDesc;
    delete m_pkREFDeviceDesc;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00775CC0 XB1.2.1 0x825CF2B8 PC1.2 0x008B6EE0 PC1.1 0x006DABA0 PC1.0 0x006DABF0 XB1.0 ?.
void NiDX9SystemDesc::Enumerate(rhi::Instance* d3d,
    NiTPointerList<UInt32>* formats)
{
    m_uiAdapterCount = d3d->GetAdapterCount();
    m_kAdapterList.SetSize(m_uiAdapterCount);
    for (UInt32 i = 0; i < m_uiAdapterCount; i++)
    {
        NiDX9AdapterDesc* adapter = new NiDX9AdapterDesc(d3d, i, formats);
        m_kAdapterList.SetAt(i, adapter);
    }
}

// Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00775DF0 XB1.2.1 ? PC1.2 0x008B7010 PC1.1 0x006DAD20 PC1.0 0x006DAD70 XB1.0 ?.
NiDX9SystemDesc::NiDX9SystemDesc(rhi::Instance* pkD3D9, NiTPointerList<UInt32>* kFormats) throw()
{
    m_uiAdapterCount = 0;
    Enumerate(pkD3D9, kFormats);
}

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00775F10 XB1.2.1 ? PC1.2 0x008B7130 PC1.1 0x006DAD60 PC1.0 0x006DADB0 XB1.0 ?.
NiDX9SystemDesc::~NiDX9SystemDesc() throw()
{
    for (unsigned int i = 0; i < m_kAdapterList.GetSize(); i++)
    {
        NiDX9AdapterDesc* pkAdapter = m_kAdapterList.GetAt(i);
        delete pkAdapter;
    }
}

extern UInt32 NiDX9GetD3DFormatIndex(UInt32 format);

// Name src: inferred.
// FUNCTION PC1.2.1 0x007751F0 XB1.2.1 0x825CEAD8 PC1.2 0x008B6410 PC1.1 0x006DA020 PC1.0 0x006DA070 XB1.0 ?.
UInt32 NiDX9DeviceDesc::GetDisplayFormatIndex(bool windowed, UInt32 bits)
{
    UInt32 result = 0;
    if (windowed)
    {
        NiTListItem<DisplayFormatInfo*>* position =
            m_kScreenFormats.GetHeadPos();
        while (position)
        {
            DisplayFormatInfo* info = m_kScreenFormats.GetNext(position);
            if (info && info->m_bWindowed)
                {
                result = NiDX9GetD3DFormatIndex(info->m_eFormat);
                break;
            }
        }
    }
    else
    {
        NiTListItem<DisplayFormatInfo*>* position =
            m_kScreenFormats.GetHeadPos();
        while (position)
        {
            DisplayFormatInfo* info = m_kScreenFormats.GetNext(position);
            if (info && info->m_bFullscreen &&
                NiDX9GetD3DFormatBits(info->m_eFormat) == (SInt32)bits)
                {
                result = NiDX9GetD3DFormatIndex(info->m_eFormat);
                break;
            }
        }
    }
    return result;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00767EA0 XB1.2.1 0x825BBA38 PC1.2 0x008A0DF0 PC1.1 0x006CCA00 PC1.0 0x006CC900 XB1.0 ?.
void NiDX9Renderer::PackScreenTextureBuffer(NiScreenTexture* screen,
    UInt16 dirtyFlags)
{
    NiGeometryBufferData* pkBuffData =
        (NiGeometryBufferData*)screen->GetRendererData();

    const unsigned short usNumScreenRects =
        (unsigned short)screen->GetNumScreenRects();
    const unsigned short usVertexCount = 4 * usNumScreenRects;
    const unsigned int uiIndexCount = usVertexCount * 3 / 2;

    bool bNumRectsDirty = (dirtyFlags & 0x8) != 0;

    pkBuffData->SetVertCount(usVertexCount, usVertexCount);
    pkBuffData->SetIndices(2 * usNumScreenRects, 2 * usNumScreenRects,
        NULL, NULL, 1);

    // Vertex buffers
    NiVBChip* pkExistingVBChip = pkBuffData->GetVBChip(0);
    if (bNumRectsDirty)
    {
        if (usVertexCount > m_usNumScreenTextureVerts)
        {
            delete[] m_pkScreenTextureVerts;
            delete[] m_pkScreenTextureColors;
            delete[] m_pkScreenTextureTexCoords;
            m_pkScreenTextureVerts = new NiPoint2[usVertexCount];
            m_pkScreenTextureColors = new NiColorA[usVertexCount];
            m_pkScreenTextureTexCoords = new NiPoint2[usVertexCount];
            m_usNumScreenTextureVerts = usVertexCount;
        }

        if (pkExistingVBChip && (usVertexCount >
            pkExistingVBChip->GetSize() / pkBuffData->GetVertexStride(0)))
        {
            dirtyFlags = 0xF;
        }
    }

    if ((dirtyFlags | ~0x8) != 0)
    {
        int iScreenWidth = m_pkCurrRenderTargetGroup->GetWidth(0);
        int iScreenHeight = m_pkCurrRenderTargetGroup->GetHeight(0);

        unsigned short usTexWidth =
            (unsigned short)screen->GetTexture()->GetWidth();
        unsigned short usTexHeight =
            (unsigned short)screen->GetTexture()->GetHeight();

        float fInverseU = 1.0f / (float)usTexWidth;
        float fInverseV = 1.0f / (float)usTexHeight;

        unsigned short i = 0;
        for (; i < usNumScreenRects; i++)
        {
            const NiScreenTexture::ScreenRect& kScreenRect =
                screen->GetScreenRect(i);

            short sPixLeft = kScreenRect.m_sPixLeft;
            while (sPixLeft < 0)
                sPixLeft += iScreenWidth;
            while (sPixLeft >= iScreenWidth)
                sPixLeft -= iScreenWidth;

            short sPixTop = kScreenRect.m_sPixTop;
            while (sPixTop < 0)
                sPixTop += iScreenHeight;
            while (sPixTop >= iScreenHeight)
                sPixTop -= iScreenHeight;

            float fScreenLeft = (float)sPixLeft - 0.5f;
            float fScreenTop = (float)sPixTop - 0.5f;
            float fScreenRight = fScreenLeft +
                (float)kScreenRect.m_usPixWidth;
            float fScreenBottom = fScreenTop +
                (float)kScreenRect.m_usPixHeight;
            float fTexLeft = fInverseU * ((float)kScreenRect.m_usTexLeft);
            float fTexTop = fInverseV * ((float)kScreenRect.m_usTexTop);
            float fTexRight = fTexLeft +
                fInverseU * (float)kScreenRect.m_usPixWidth;
            float fTexBottom = fTexTop +
                fInverseV * (float)kScreenRect.m_usPixHeight;

            for (unsigned short j = 0; j < 4; j++)
            {
                unsigned short usIndex = i * 4 + j;
                m_pkScreenTextureVerts[usIndex].x =
                    (j / 2 == 0 ? fScreenLeft : fScreenRight);
                m_pkScreenTextureVerts[usIndex].y =
                    (j % 2 == 0 ? fScreenTop : fScreenBottom);
                m_pkScreenTextureColors[usIndex] = kScreenRect.m_kColor;
                m_pkScreenTextureTexCoords[usIndex].x =
                    (j / 2 == 0 ? fTexLeft : fTexRight);
                m_pkScreenTextureTexCoords[usIndex].y =
                    (j % 2 == 0 ? fTexTop : fTexBottom);
            }
        }

        NiVBChip* pkSrcChip = m_pkVBManager->PackTransformedVB(pkBuffData,
            usVertexCount, m_pkScreenTextureVerts, m_pkScreenTextureColors,
            m_pkScreenTextureTexCoords, dirtyFlags, pkExistingVBChip, 0);

        if (pkSrcChip == NULL)
        {
            return;
        }
    }

    // Index buffers
    if (bNumRectsDirty)
    {
        if (uiIndexCount > m_uiNumScreenTextureIndices)
        {
            delete[] m_pusScreenTextureIndices;
            m_pusScreenTextureIndices = new unsigned short[uiIndexCount];
            m_uiNumScreenTextureIndices = uiIndexCount;

            unsigned short usIndex = 0;
            for (unsigned int i = 0; i < usVertexCount; i += 4)
            {
                m_pusScreenTextureIndices[usIndex++] = i;
                m_pusScreenTextureIndices[usIndex++] = i + 1;
                m_pusScreenTextureIndices[usIndex++] = i + 2;
                m_pusScreenTextureIndices[usIndex++] = i + 2;
                m_pusScreenTextureIndices[usIndex++] = i + 1;
                m_pusScreenTextureIndices[usIndex++] = i + 3;
            }
        }

        rhi::IndexBuffer* pkExistingIB = pkBuffData->GetIB();
        unsigned int uiIBSize = pkBuffData->GetIBSize();

        rhi::IndexBuffer* pkSrcIB = m_pkIBManager->PackBuffer(
            m_pusScreenTextureIndices, uiIndexCount, uiIndexCount,
            pkExistingIB, uiIBSize, D3DPOOL_MANAGED,
            (pkBuffData->GetSoftwareVP() ? D3DUSAGE_SOFTWAREPROCESSING : 0));

        if (pkExistingIB != pkSrcIB)
        {
            pkBuffData->RemoveIB();
            pkBuffData->SetIB(pkSrcIB, uiIndexCount, uiIBSize);
        }
    }
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00769B60 XB1.2.1 0x825BEA10 PC1.2 0x008A2A70 PC1.1 0x006CE770 PC1.0 0x006CE740 XB1.0 ?.
void NiDX9Renderer::PackScreenTextureGeomBuffer(NiScreenTexture* screen)
{
    if (!screen)
        return;

    NiGeometryBufferData* buffer = screen->GetRendererData();
    bool bVBChipsValid = buffer->IsVBChipValid();
    buffer->SetFlags(0x1400000);
    buffer->SetStreamCount(1);
    UInt16 dirty = screen->GetDirtyFlags();
    NiGeometryGroup* pkGeomGroup = buffer->GetGeometryGroup();
    if (!bVBChipsValid)
    {
        pkGeomGroup->ReleaseChip(buffer, 0);
        buffer->SetBaseVertexIndex(0);
        dirty = 0xF;
    }
    else if (pkGeomGroup->IsDynamic())
    {
        dirty = 0xF;
    }
    if (dirty)
        PackScreenTextureBuffer(screen, dirty);
    screen->MarkAsChanged(0);
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007672F0 XB1.2.1 0x825BA510 PC1.2 0x008A0240 PC1.1 0x006CBEC0 PC1.0 0x006CBDC0 XB1.0 ?.
void NiDX9Renderer::DrawPrimitive(NiGeometry* pkGeometry, NiGeometryData* pkData, NiSkinInstance* pkSkinInstance, const NiTransform& kWorld, const NiBound& kWorldBound, NiGeometryBufferData* pkBuffData)
{
    assert(!m_bDeviceLost);

    NiD3DShaderInterface* pkShader = NULL;
    if (pkGeometry)
    {
        pkShader = (NiD3DShaderInterface*)NiShader::DynamicCast(
            &NiD3DShaderInterface::ms_RTTI, pkGeometry->GetShader());
    }

    // 2.0 has no materials: fall back to the legacy default shader.
    if (pkShader == NULL)
        pkShader = m_spLegacyDefaultShader;

    unsigned int uiRet;

    // Preprocess the pipeline
    uiRet = pkShader->PreProcessPipeline(pkGeometry, pkSkinInstance,
        pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    if (uiRet != 0)
        return;

    // Update the pipeline
    uiRet = pkShader->UpdatePipeline(pkGeometry, pkSkinInstance, pkBuffData,
        m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    unsigned int uiRemainingPasses = pkShader->FirstPass();

    unsigned int uiMetricDPCalls = 0;

    //uiPasses
    while (uiRemainingPasses != 0)
    {
        // Setup the rendering pass
        uiRet = pkShader->SetupRenderingPass(pkGeometry, pkSkinInstance,
            pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld,
            kWorldBound);

        // Set the transformations
        uiRet = pkShader->SetupTransformations(pkGeometry, pkSkinInstance,
            NULL, pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld,
            kWorldBound);

        // Prepare the geometry for rendering
        pkBuffData = (NiGeometryBufferData*)
            pkShader->PrepareGeometryForRendering(pkGeometry, NULL,
            pkBuffData, m_pkCurrProp);

        // Set the shader programs
        // This is to give the shader final 'override' authority
        uiRet = pkShader->SetupShaderPrograms(pkGeometry, pkSkinInstance, NULL,
            pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        m_pkRenderState->CommitShaderConstants();

        if (pkBuffData->GetIB())
        {
            unsigned int uiStartIndex = 0;
            for (unsigned int i = 0; i < pkBuffData->GetNumArrays(); i++)
            {
                unsigned int uiPrimitiveCount;
                const unsigned short* pusArrayLengths =
                    pkBuffData->GetArrayLengths();
                if (pusArrayLengths)
                {
                    // Assumes multiple arrays mean strips
                    uiPrimitiveCount = pusArrayLengths[i] - 2;
                }
                else
                {
                    assert(pkBuffData->GetNumArrays() == 1);
                    uiPrimitiveCount = pkBuffData->GetTriCount();
                }

                m_pkD3DDevice9->DrawIndexedPrimitive(pkBuffData->GetType(), 
                    pkBuffData->GetBaseVertexIndex(), 0,
                    pkBuffData->GetVertCount(), uiStartIndex,
                    uiPrimitiveCount);

                uiStartIndex += uiPrimitiveCount + 2;

                uiMetricDPCalls++;
                ((void)0);
                ((void)0);
            }
        }
        else
        {
            m_pkD3DDevice9->DrawPrimitive(pkBuffData->GetType(), 
                pkBuffData->GetBaseVertexIndex(), pkBuffData->GetTriCount());

            uiMetricDPCalls++;
            ((void)0);
            ((void)0);
        }

        // Perform any post-rendering steps
        uiRet = pkShader->PostRender(pkGeometry, pkSkinInstance, NULL,
            pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        // Inform the shader to move to the next pass
        uiRemainingPasses = pkShader->NextPass();
    }

    // PostProcess the pipeline
    pkShader->PostProcessPipeline(pkGeometry, pkSkinInstance, pkBuffData,
        m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    // Reset the normalize normals flag
    m_pkRenderState->SetInternalNormalizeNormals(false);

    ((void)0);
}

// Name & locals src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00767520 XB1.2.1 0x825BA818 PC1.2 0x008A0470 PC1.1 0x006CC0E0 PC1.0 0x006CBFE0 XB1.0 ?.
void NiDX9Renderer::DrawSkinnedPrimitive(NiGeometry* pkGeometry,
    NiGeometryData* pkData, NiSkinInstance* pkSkinInstance,
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    if (!pkSkinInstance)
        return;

    // Setup the texture coordinate count and normals flag
    // Do this by checking the first partition
    NiSkinPartition* pkSkinPartition = pkSkinInstance->GetSkinPartition();
    assert(pkSkinPartition);

    NiSkinPartition::Partition* pkPartitionArray = 
        pkSkinPartition->GetPartitions();
    assert(pkPartitionArray);

    D3DPRIMITIVETYPE eType = (pkPartitionArray[0].m_usStrips == 0) ? 
        D3DPT_TRIANGLELIST : D3DPT_TRIANGLESTRIP;

    NiD3DShaderInterface* pkShader = NULL;
    if (pkGeometry)
    {
        pkShader = (NiD3DShaderInterface*)NiShader::DynamicCast(
            &NiD3DShaderInterface::ms_RTTI, pkGeometry->GetShader());
    }

    // 2.0 has no materials: fall back to the legacy default shader.
    if (pkShader == NULL)
        pkShader = m_spLegacyDefaultShader;

    NiGeometryBufferData* pkBuffData = 
        (NiGeometryBufferData*)pkPartitionArray->m_pkBuffData;

    // Preprocess the pipeline
    unsigned int uiRet = pkShader->PreProcessPipeline(pkGeometry,
        pkSkinInstance, pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld,
        kWorldBound);

    if (uiRet != 0)
    {
        assert(!"PreProcess failed - skipping render");
        return;
    }

    uiRet = pkShader->UpdatePipeline(pkGeometry, pkSkinInstance, pkBuffData, 
        m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    unsigned int uiPartitionCount = pkSkinPartition->GetPartitionCount();

    unsigned int uiRemainingPasses = pkShader->FirstPass();

    while (uiRemainingPasses != 0)
    {
        uiRet = pkShader->SetupRenderingPass(pkGeometry, pkSkinInstance, 
            pkBuffData, m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

        m_kWorldBound = kWorldBound;

        for (unsigned int uiPartition = 0; uiPartition < uiPartitionCount; 
            uiPartition++)
        {
            NiSkinPartition::Partition* pkCurrPartition = 
                &pkPartitionArray[uiPartition];

            // This should be a more generic check that compares the
            // number of bones the shader supports with the number of bones
            // in the partition
            if (pkShader == m_spLegacyDefaultShader &&
                pkCurrPartition->m_usBones > m_uiHWBones)
            {
                // Can't render a partition with too many bones without
                // a shader
                Warning("DrawSkinnedPrimitive> Cannot render "
                    "partition with %d bones without a shader!\n", 
                    pkCurrPartition->m_usBones);

                continue;
            }

            pkBuffData = pkCurrPartition->m_pkBuffData;

            uiRet = pkShader->SetupTransformations(pkGeometry, pkSkinInstance, 
                pkCurrPartition, pkBuffData, m_pkCurrProp, m_pkCurrEffects, 
                kWorld, kWorldBound);

            pkBuffData = (NiGeometryBufferData*)
                pkShader->PrepareGeometryForRendering(pkGeometry, 
                pkCurrPartition, pkBuffData, m_pkCurrProp);
            if (!pkBuffData)
            {
                assert(0);
                return;
            }

            uiRet = pkShader->SetupShaderPrograms(pkGeometry, pkSkinInstance, 
                pkCurrPartition, pkBuffData, m_pkCurrProp, m_pkCurrEffects, 
                kWorld, kWorldBound);

            m_pkRenderState->CommitShaderConstants();

            // Render
            unsigned int uiStartIndex = 0;
            for (unsigned int i = 0; i < pkBuffData->GetNumArrays(); i++)
            {
                unsigned int uiPrimitiveCount;
                if (pkBuffData->GetArrayLengths())
                {
                    // Assumes multiple arrays mean strips
                    uiPrimitiveCount = pkBuffData->GetArrayLengths()[i] - 2;
                }
                else
                {
                    assert (pkBuffData->GetNumArrays() == 1);
                    uiPrimitiveCount = pkBuffData->GetTriCount();
                }

                m_pkD3DDevice9->DrawIndexedPrimitive(eType, 
                    pkBuffData->GetBaseVertexIndex(), 0, 
                    pkCurrPartition->m_usVertices, uiStartIndex, 
                    uiPrimitiveCount);

                uiStartIndex += uiPrimitiveCount + 2;
            }

            uiRet = pkShader->PostRender(pkGeometry, pkSkinInstance, 
                pkCurrPartition, pkBuffData, m_pkCurrProp, m_pkCurrEffects, 
                kWorld, kWorldBound);
        }

        pkData->ClearRevisionID();

        uiRemainingPasses = pkShader->NextPass();
    }
    
    pkShader->PostProcessPipeline(pkGeometry, pkSkinInstance, pkBuffData, 
        m_pkCurrProp, m_pkCurrEffects, kWorld, kWorldBound);

    // Reset the normalize normals flag
    m_pkRenderState->SetInternalNormalizeNormals(false);
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007693E0 XB1.2.1 0x825BDB30 PC1.2 0x008A22F0 PC1.1 0x006CDFB0 PC1.0 0x006CDF80 XB1.0 ?.
void NiDX9Renderer::Do_RenderShape(NiTriShape* pkTriShape)
{
    NiGeometry* geometry = pkTriShape;
    if (m_bDeviceLost)
        return;
    NiGeometryData* data = geometry->GetModelData();
    if (!data->GetActiveVertexCount())
        return;

    NiSkinInstance* skin = geometry->GetSkinInstance();
#ifdef VIBLIVION
    NiTransform world = SnapWorld(geometry);
    NiBound bound = SnapWorldBound(geometry);
#else
    NiTransform world = geometry->GetWorldTransform();
    NiBound bound = geometry->GetWorldBound();
#endif
    bool skinned = IsHardwareSkinned(geometry, 0);

    if (data->GetConsistency() != NiGeometryData::VOLATILE &&
        (!skin || skinned))
        m_pkGeometryGroupManager->AddObjectToGroup(m_pkDefaultGroup, data, skin, skinned, 0, 0);
    else
        m_pkGeometryGroupManager->AddObjectToGroup(m_pkDynamicGroup, data, skin, skinned, 0, 0);

    if (skinned)
        DrawSkinnedPrimitive(geometry, data, skin, world, bound);
    else
        DrawPrimitive(geometry, data, skin, world, bound,
            (NiGeometryBufferData*)data->GetRendererData());
}

// GLOBAL PC1.2.1 0x00B42164 XB1.2.1 ? PC1.2 0x00BA3564 PC1.1 0x00B007C0 PC1.0 0x00AE6B08 XB1.0 ?. Name src: inferred
BatchedObject* BatchedObject::ms_pkFreeList = 0;

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00769960 XB1.2.1 0x825BE380 PC1.2 0x008A2870 PC1.1 0x006CE530 PC1.0 0x006CE500 XB1.0 ?.
void NiDX9Renderer::AddToBatch(NiGeometry* pkGeometry)
{
    assert(pkGeometry);

    NiGeometryData* pkData = pkGeometry->GetModelData();
    NiSkinInstance* pkSkinInstance = pkGeometry->GetSkinInstance();
#ifdef VIBLIVION
    const NiTransform& kWorld = SnapWorld(pkGeometry);
    const NiBound& kWorldBound = SnapWorldBound(pkGeometry);
#else
    const NiTransform& kWorld = pkGeometry->GetWorldTransform();
    const NiBound& kWorldBound = pkGeometry->GetWorldBound();
#endif

    if (m_spBatchedShader == NULL)
    {
        m_spBatchedShader = (NiD3DShaderInterface*)NiShader::DynamicCast(
            &NiD3DShaderInterface::ms_RTTI, pkGeometry->GetShader());

        // 2.0 has no materials: fall back to the legacy default shader.
        if (m_spBatchedShader == NULL)
            m_spBatchedShader = m_spLegacyDefaultShader;
    }

    if (pkData->GetActiveVertexCount() == 0)
        return;

    bool bHWSkinned = IsHardwareSkinned(pkGeometry, m_spBatchedShader);

    if (pkData->GetConsistency() == NiGeometryData::VOLATILE ||
        (pkSkinInstance != NULL && !bHWSkinned))
    {
        // Dynamic geometry group
        m_pkGeometryGroupManager->AddObjectToGroup(m_pkDynamicGroup, 
            pkData, pkSkinInstance, bHWSkinned, 0, 0);
    }
    else
    {
        // Default geometry group
        m_pkGeometryGroupManager->AddObjectToGroup(m_pkDefaultGroup, 
            pkData, pkSkinInstance, bHWSkinned, 0, 0);
    }

    if (bHWSkinned)
    {
        // Place partitions in batch
        NiSkinPartition* pkSkinPartition = pkSkinInstance->GetSkinPartition();
        assert(pkSkinPartition);

        NiSkinPartition::Partition* pkPartitionArray =
            pkSkinPartition->GetPartitions();
        assert(pkPartitionArray);

        unsigned int uiNumPartitions = pkSkinPartition->GetPartitionCount();
        for (unsigned int i = 0; i < uiNumPartitions; i++)
        {
            BatchedObject* pkBatch = BatchedObject::GetNextAvailable();
            pkBatch->m_pkGeometry = pkGeometry;
            pkBatch->m_pkCurrPartition = &pkPartitionArray[i];
            pkBatch->m_pkBuffData =
                (NiGeometryBufferData*)pkPartitionArray[i].m_pkBuffData;

            pkBatch->m_pkNext = 0;

            if (m_pkBatchTail)
            {
                assert(m_pkBatchHead);
                m_pkBatchTail->m_pkNext = pkBatch;
            }
            else
            {
                assert(!m_pkBatchTail);
                m_pkBatchHead = pkBatch;
            }

            m_pkBatchTail = pkBatch;
        }
    }
    else
    {
        // Place object in batch
        BatchedObject* pkBatch = BatchedObject::GetNextAvailable();
        pkBatch->m_pkGeometry = pkGeometry;
        pkBatch->m_pkCurrPartition = 0;
        pkBatch->m_pkBuffData = (NiGeometryBufferData*)
            pkData->GetRendererData();

        pkBatch->m_pkNext = 0;

        if (m_pkBatchTail)
        {
            assert(m_pkBatchHead);
            m_pkBatchTail->m_pkNext = pkBatch;
        }
        else
        {
            assert(!m_pkBatchTail);
            m_pkBatchHead = pkBatch;
        }

        m_pkBatchTail = pkBatch;
    }
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00769B10 XB1.2.1 0x825BABA8 PC1.2 0x008A2A20 PC1.1 0x006CE720 PC1.0 0x006CE6F0 XB1.0 ?.
void NiDX9Renderer::RegisterD3DShader(NiD3DShaderInterface* pkD3DShader)
{
    m_kD3DShaders.AddHead(pkD3DShader);
}

template <>
NiDynamicEffect* NiTPointerListBase<NiTPointerAllocator<UInt32>, NiDynamicEffect*>::Remove(
    NiDynamicEffect* const& element);

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0076B320 XB1.2.1 0x825BE8C0 PC1.2 0x008A4240 PC1.1 0x006D0070 PC1.0 0x006D0040 XB1.0 ?.
void NiDX9Renderer::ReleaseD3DShader(NiD3DShaderInterface* pkD3DShader)
{
    pkD3DShader->SetD3DRenderer(0);

    m_kD3DShaders.Remove(pkD3DShader);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00762FD0 XB1.2.1 ? PC1.2 0x0089BED0 PC1.1 0x006C7C80 PC1.0 0x006C7B60 XB1.0 ?.
void NiDX9Renderer::EmptyBatch()
{
    BatchedObject* object = m_pkBatchHead;
    while (object)
    {
        BatchedObject* pkNextBatch = object->m_pkNext;
        BatchedObject* freeList = BatchedObject::ms_pkFreeList;
        BatchedObject::ms_pkFreeList = object;
        object->m_pkNext = freeList;
        object = pkNextBatch;
    }
    m_pkBatchHead = 0;
    m_pkBatchTail = 0;
}

// GLOBAL PC1.2.1 0x00B42150 XB1.2.1 ? PC1.2 0x00BA3550 PC1.1 0x00B007AC PC1.0 0x00AE6AF4 XB1.0 ?. Name src: inferred
HMODULE g_hD3D9Module;
typedef rhi::Instance* (__stdcall *Direct3DCreate9Function)(UInt32 sdkVersion);
// GLOBAL PC1.2.1 0x00B42158 XB1.2.1 ? PC1.2 0x00BA3558 PC1.1 0x00B007B4 PC1.0 0x00AE6AFC XB1.0 ?. Name src: inferred
Direct3DCreate9Function g_pfnDirect3DCreate9;

// GLOBAL PC1.2.1 0x00B3F828 XB1.2.1 ? PC1.2 0x00BA4728 PC1.1 0x00B01B80 PC1.0 0x00AE7F00 XB1.0 ?. Name src: inferred
extern char g_acRendererCreateError[256];

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00761DF0 XB1.2.1 0x825B6B18 PC1.2 0x0089ACF0 PC1.1 0x006C6A60 PC1.0 0x006C6940 XB1.0 ?.
SInt32 NiDX9Renderer::CreateDirect3D()
{
    SInt32 result = 0;
    if (!g_pkD3D9)
    {
        // RHI: the D3D9 runtime (LoadLibraryA("D3D9.DLL") + Direct3DCreate9) or the Vulkan backend, picked by
        // [Display] iRenderBackend.
        rhi::Instance* pkCreated = g_pkD3D9 = rhi::CreateInstance(rhi::GetConfiguredBackend());
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        if (!pkCreated)
        {
            NiDX9Warning("Create D3D9 instance...FAILED\n");
            result = -1;
        }
        else
            NiDX9Warning("Create D3D9 instance...SUCCESSFUL\n");
#else
        // 1.0/1.1: the success arm is the fall-through block.
        if (pkCreated)
            NiDX9Warning("Create D3D9 instance...SUCCESSFUL\n");
        else
        {
            NiDX9Warning("Create D3D9 instance...FAILED\n");
            result = -1;
        }
#endif
    }
    return result;
}

// INIT PC1.2.1 0x00A109B0 XB1.2.1 ? PC1.2 0x00A05630 PC1.1 0x009D95E0 PC1.0 0x009C7F90 XB1.0 ?.
// DEST PC1.2.1 0x00A26DA0 XB1.2.1 ? PC1.2 0x00A27130 PC1.1 0x009FA490 PC1.0 0x009E8E20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B28E00 XB1.2.1 ? PC1.2 0x00B2938C PC1.1 0x00AE439C PC1.0 0x00ACED8C XB1.0 ?. Name src: inferred
NiTPointerList<UInt32> g_kDX9DisplayFormats;

// Releases the Direct3D objects and the display format list at shutdown.
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007645C0 XB1.2.1 ? PC1.2 0x0089D510 PC1.1 0x006C92F0 PC1.0 0x006C91F0 XB1.0 ?.
void NiDX9Renderer::_SDMShutdown()
{
    if (g_pkD3D9)
    {
        g_pkD3D9->Release();
        g_pkD3D9 = 0;
    }
    delete g_pkSystemDesc;
    g_pkSystemDesc = 0;
    if (g_hD3D9Module)
        FreeLibrary(g_hD3D9Module);
    g_pfnDirect3DCreate9 = 0;
    g_kDX9DisplayFormats.RemoveAll();
}

// INIT PC1.2.1 0x00A109D0 XB1.2.1 ? PC1.2 0x00A05650 PC1.1 0x009D9600 PC1.0 0x009C7FB0 XB1.0 ?.
// DEST PC1.2.1 0x00A26D60 XB1.2.1 ? PC1.2 0x00A270F0 PC1.1 0x009FA450 PC1.0 0x009E8DE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42170 XB1.2.1 ? PC1.2 0x00BA3570 PC1.1 0x00B007D0 PC1.0 0x00AE6B18 XB1.0 ?. Name src: inferred
NiPointer<NiRefObject> g_aspRendererStaticShaders[256];

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00763DE0 XB1.2.1 0x825BC7D8 PC1.2 0x0089CCE0 PC1.1 0x006C8A70 PC1.0 0x006C8950 XB1.0 ?.
const NiDX9SystemDesc* NiDX9Renderer::GetSystemDesc()
{
    if (g_pkSystemDesc)
        return g_pkSystemDesc;
    rhi::Instance* pkD3D9 = rhi::CreateInstance(rhi::GetConfiguredBackend());
    if (pkD3D9)
    {
        g_pkSystemDesc = new NiDX9SystemDesc(pkD3D9, &g_kDX9DisplayFormats);
        pkD3D9->Release();
    }
    return g_pkSystemDesc;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0076B090 XB1.2.1 ? PC1.2 0x008A3FB0 PC1.1 0x006CFDC0 PC1.0 0x006CFD90 XB1.0 ?.
NiDX9Renderer::RecreateStatus NiDX9Renderer::Recreate(UInt32 width, UInt32 height)
{
    NiDX92DBufferData* bufferData = (NiDX92DBufferData*)
        m_spDefaultRenderTargetGroup->GetBuffer(0)->GetRendererData();
    NiDX9OnscreenBufferData* onscreen = !bufferData ? 0 :
        (NiDX9OnscreenBufferData*)bufferData->DynamicCast(&NiDX9OnscreenBufferData::ms_RTTI);
    D3DPRESENT_PARAMETERS* parameters = &onscreen->m_kD3DPresentParams;
    D3DPRESENT_PARAMETERS saved;
    memcpy(&saved, parameters, sizeof(saved));
    parameters->BackBufferWidth = width;
    parameters->BackBufferHeight = height;
    if (!Recreate())
    {
        Warning("NiDX9Renderer::Recreate> Could not reset device to "
            "desired parameters - trying to recover original values\n");
        memcpy(parameters, &saved, sizeof(saved));
        if (!Recreate())
        {
            Error("NiDX9Renderer::Recreate> Could not recover original "
                "presentation parameters\n");

            return RECREATESTATUS_FAILED;
        }
        return RECREATESTATUS_RESTORED;
    }
    return RECREATESTATUS_OK;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0076BD40 XB1.2.1 ? PC1.2 0x008A4C60 PC1.1 0x006D0930 PC1.0 0x006D0900 XB1.0 ?.
NiDX9Renderer* NiDX9Renderer::Create(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiUseFlags, HWND kWndDevice, HWND kWndFocus, UInt32 uiAdapter,
    DeviceDesc eDesc, FrameBufferFormat eFBFormat, DepthStencilFormat eDSFormat,
    PresentationInterval ePresentationInterval, SwapEffect eSwapEffect, UInt32 uiFBMode,
    UInt32 uiBackBufferCount, UInt32 uiRefreshRate)
{
    if (CreateDirect3D() == -1)
    {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        strncpy_s(g_acRendererCreateError, 256,
            "Creation failed: Could not initialize DirectX9", 255);
#else
        strncpy(g_acRendererCreateError,
            "Creation failed: Could not initialize DirectX9", 255)[255] = 0;
#endif
        NiDX9Warning("NiDX9Renderer::Create> Invalid device ID specified - "
            "FAILING\n");
        return 0;
    }

    // Create an 'empty' instance of the renderer
    NiDX9Renderer* pkR = new NiDX9Renderer;
    if (!pkR->Initialize(uiWidth, uiHeight, uiUseFlags, kWndDevice,
        kWndFocus, uiAdapter, eDesc, eFBFormat, eDSFormat,
        ePresentationInterval, eSwapEffect, uiFBMode, uiBackBufferCount,
        uiRefreshRate))
    {
        delete pkR;
        pkR = 0;
    }
    return pkR;
}

namespace
{
    // Type location src: inferred.
    struct RawMapItem
    {
        RawMapItem* m_pkNext;  // Name src: inferred
        void* m_pvKey;  // Name src: inferred
        void* m_pvValue;  // Name src: inferred
    };

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    template <class Map>
    inline RawMapItem* RawMapFirst(const Map& map)
    {
        RawMapItem** table = reinterpret_cast<RawMapItem**>(map.m_ppkHashTable);
        for (UInt32 i = 0; i < map.m_uiHashSize; ++i)
            if (table[i])
                return table[i];
        return 0;
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    template <class Map>
    inline RawMapItem* RawMapNext(const Map& map, RawMapItem* item)
    {
        if (item->m_pkNext)
            return item->m_pkNext;
        RawMapItem** table = reinterpret_cast<RawMapItem**>(map.m_ppkHashTable);
        UInt32 bucket = (UInt32)(reinterpret_cast<size_t>(item->m_pvKey)) %
            map.m_uiHashSize;
        for (++bucket; bucket < map.m_uiHashSize; ++bucket)
            if (table[bucket])
                return table[bucket];
        return 0;
    }

    typedef bool (__cdecl *ResetNotifyFunction)(bool, void*);

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Ni2DBuffer::RendererData* CastKind(const NiRTTI* type,
        Ni2DBuffer::RendererData* rendererData)
    {
        return NiDX92DBufferData::DynamicCast(type,
            (NiDX92DBufferData*)rendererData);
    }
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0076A970 XB1.2.1 ? PC1.2 0x008A3890 PC1.1 0x006CF630 PC1.0 0x006CF600 XB1.0 ?.
bool NiDX9Renderer::Recreate()
{
    // Release non-managed resources
    m_pkLightManager->ReleaseLights();

    m_pkIBManager->DestroyDefaultBuffers();
    m_pkVBManager->DestroyDefaultBuffers();

    NiDX92DBufferData::ClearRenderTarget(m_pkD3DDevice9, 1);
    NiDX92DBufferData::ClearRenderTarget(m_pkD3DDevice9, 2);
    NiDX92DBufferData::ClearRenderTarget(m_pkD3DDevice9, 3);

    NiDX9OnscreenRTGMap& kOnscreenGroups =
        (NiDX9OnscreenRTGMap&)m_kOnscreenRenderTargetGroups;
    NiTMapIterator pkIter = kOnscreenGroups.GetFirstPos();
    while (pkIter)
    {
        void* kHWND;
        NiPointer<NiRenderTargetGroup> spRenderTargetGroup;
        const Ni2DBuffer* pkBuffer;
        NiDX9OnscreenBufferData* pkTarget;
        NiDX9DepthStencilBufferData* pkDSTarget;

        kOnscreenGroups.GetNextRTG(pkIter, kHWND, spRenderTargetGroup);

        pkBuffer = spRenderTargetGroup->GetBuffer(0);
        assert(pkBuffer);

        pkTarget = NiDynamicCast(NiDX9OnscreenBufferData,
            (NiDX92DBufferData*)pkBuffer->GetRendererData());

        assert(pkTarget);
        pkTarget->Shutdown();

        pkBuffer = spRenderTargetGroup->GetDepthStencilBuffer();
        if (pkBuffer)
        {
            pkDSTarget = NiDynamicCast(NiDX9DepthStencilBufferData,
            (NiDX92DBufferData*)pkBuffer->GetRendererData());

            if (pkDSTarget)
                pkDSTarget->Shutdown();
        }
    }

    NiTMapIterator kPos = m_kRenderedTextures.GetFirstPos();
    while (kPos)
    {
        NiRenderedTexture* pkRenderedTex;
        NiDX9RenderedTextureData* pkTexData;
        m_kRenderedTextures.GetNext(kPos, pkRenderedTex, pkTexData);

#ifdef VIBLIVION
        // CreateSurf uses D3DPOOL_MANAGED for non-target textures. Cells outside the
        // active grid can still hold locks on these masks when the window is resized.
        if (pkTexData && !pkRenderedTex->m_ucUnrecovered3C)
            continue;
#endif
        PurgeTexture(pkRenderedTex);

        m_kRenderedTextures.SetAt(pkRenderedTex, 0);
    }

    kPos = m_kRenderedCubeMaps.GetFirstPos();
    while (kPos)
    {
        NiRenderedCubeMap* pkRenderedCubeMap;
        NiDX9RenderedCubeMapData* pkCubeMapData;
        m_kRenderedCubeMaps.GetNext(kPos, pkRenderedCubeMap, pkCubeMapData);

        PurgeTexture(pkRenderedCubeMap);

        m_kRenderedCubeMaps.SetAt(pkRenderedCubeMap, 0);
    }

    kPos = m_kDynamicTextures.GetFirstPos();
    while (kPos)
    {
        NiDynamicTexture* pkDynTxtr;
        NiDX9DynamicTextureData* pkDynTxtrData;
        m_kDynamicTextures.GetNext(kPos, pkDynTxtr, pkDynTxtrData);

        pkDynTxtr->SetRendererData(NULL);
            delete pkDynTxtrData;

        m_kDynamicTextures.SetAt(pkDynTxtr, 0);
    }

    NiDX9AdditionalDepthStencilBufferData::ShutdownAll();

    NiTListIterator kShaderPos = m_kD3DShaders.GetHeadPos();
    while (kShaderPos)
    {
        NiD3DShaderInterface* pkD3DShader =
            m_kD3DShaders.GetNext(kShaderPos);
        pkD3DShader->HandleLostDevice();
    }

    m_pkDynamicGroup->Purge();

    // Notify any application-set functions about device reset
    unsigned int uiFuncCount = m_kResetNotifyFuncs.GetSize();
    unsigned int i = 0;
    for (; i < uiFuncCount; i++)
    {
        RESETNOTIFYFUNC pfnFunc = m_kResetNotifyFuncs.GetAt(i);
        void* pvData = m_kResetNotifyFuncData.GetAt(i);
        if (pfnFunc)
        {
            bool bResult = (*pfnFunc)(true, pvData);

            if (bResult == false)
            {
                Error("NiDX9Renderer::Recreate> Reset notification function "
                    "failed before device reset - FAILING\n");
                return false;
            }
        }
    }

    const Ni2DBuffer* pkBuffer = m_spDefaultRenderTargetGroup->GetBuffer(0);
    NiDX9OnscreenBufferData* pkOnscreenBuffData =
        NiDynamicCast(NiDX9OnscreenBufferData,
            (NiDX92DBufferData*)pkBuffer->GetRendererData());

    HRESULT eD3dRet = m_pkD3DDevice9->Reset((D3DPRESENT_PARAMETERS*)
        &pkOnscreenBuffData->m_kD3DPresentParams);

    if (FAILED(eD3dRet))
        return false;

    m_uiResetCounter++;

    // Recreate all of the onscreen buffers

    // Recreate all of the onscreen buffers - be careful when dealing with
    // the current onscreen buffer, as it will already have been created
    // again when the device
    pkIter = m_kOnscreenRenderTargetGroups.GetFirstPos();
    while (pkIter)
    {
        void* kHWND;
        NiPointer<NiRenderTargetGroup> spRenderTargetGroup;
        const Ni2DBuffer* pkBuffer;
        NiDX9OnscreenBufferData* pkTarget;
        NiDX9DepthStencilBufferData* pkDSTarget;

        kOnscreenGroups.GetNextRTG(pkIter, kHWND, spRenderTargetGroup);

        pkBuffer = spRenderTargetGroup->GetBuffer(0);
        assert(pkBuffer);

        pkTarget = NiDynamicCast(NiDX9OnscreenBufferData,
            (NiDX92DBufferData*)pkBuffer->GetRendererData());

        assert(pkTarget);
        // This call may fail if the window is iconified, etc
        pkTarget->Recreate(m_pkD3DDevice9);

        pkDSTarget = NiDynamicCast(NiDX9DepthStencilBufferData,
            (NiDX92DBufferData*)spRenderTargetGroup->GetDepthStencilBufferRendererData());
        if (pkDSTarget)
            pkDSTarget->Recreate(m_pkD3DDevice9);
    }

    m_pkCurrRenderTargetGroup = m_pkCurrOnscreenRenderTargetGroup;

    if (!CreateTextureFormats())
    {
        // do not set error string - InitializeTextureDefaults will set it
        Error("NiDX9Renderer::Recreate> Could not initialize texture defaults "
            "- FAILING\n");
        return false;
    }

    kPos = m_kRenderedTextures.GetFirstPos();
    while (kPos)
    {
        NiRenderedTexture* pkRenderedTex;
        NiDX9RenderedTextureData* pkTexData;
        m_kRenderedTextures.GetNext(kPos, pkRenderedTex, pkTexData);

        CreateRenderedTextureRendererData(pkRenderedTex);
    }

    kPos = m_kRenderedCubeMaps.GetFirstPos();
    while (kPos)
    {
        NiRenderedCubeMap* pkRenderedCubeMap;
        NiDX9RenderedCubeMapData* pkCubeMapData;
        m_kRenderedCubeMaps.GetNext(kPos, pkRenderedCubeMap, pkCubeMapData);

        CreateRenderedCubeMapRendererData(pkRenderedCubeMap);
    }

    kPos = m_kDynamicTextures.GetFirstPos();
    while (kPos)
    {
        NiDynamicTexture* pkDynTxtr;
        NiDX9DynamicTextureData* pkDynTxtrData;
        m_kDynamicTextures.GetNext(kPos, pkDynTxtr, pkDynTxtrData);

        CreateDynamicTextureRendererData(pkDynTxtr);
    }

    NiDX9AdditionalDepthStencilBufferData::RecreateAll(m_pkD3DDevice9);

    kShaderPos = m_kD3DShaders.GetHeadPos();
    while (kShaderPos)
    {
        NiD3DShaderInterface* pkD3DShader =
            m_kD3DShaders.GetNext(kShaderPos);
        pkD3DShader->HandleResetDevice();
    }

    m_pkRenderState->InitRenderModes();
    m_pkLightManager->InitRenderModes();

    // Notify any application-set functions about device reset
    for (i = 0; i < uiFuncCount; i++)
    {
        RESETNOTIFYFUNC pfnFunc = m_kResetNotifyFuncs.GetAt(i);
        void* pvData = m_kResetNotifyFuncData.GetAt(i);
        if (pfnFunc)
        {
            bool bResult = (*pfnFunc)(false, pvData);

            if (bResult == false)
            {
                Error("NiDX9Renderer::Recreate> Reset notification function "
                    "failed after device reset - FAILING\n");
                return false;
            }
        }
    }

    return true;
}

// Resets every renderer member to its pre-Create state.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007641A0 XB1.2.1 ? PC1.2 0x0089D0F0 PC1.1 0x006C8EC0 PC1.0 0x006C8DC0 XB1.0 ?.
void NiDX9Renderer::InitializeMembers()
{
    m_pkD3DDevice = 0;
    memset(&m_kD3DCaps9, 0, sizeof(m_kD3DCaps9));
    m_fZClear = 1.0f;
    m_kWndDevice = 0;
    m_acDriverDesc[0] = 0;
    m_uiAdapter = 0;
    m_kWndFocus = 0;
    m_uiBehaviorFlags = 0;
    m_bSoftwareVertexProcessing = false;
    m_bMixedVertexProcessing = false;
    m_uiHWBones = 0;
    m_uiMaxStreams = 0;
    m_uiMaxPixelShaderVersion = 0;
    m_uiVertexShaderVersion = 0;
    m_bMipmapCubeMaps = false;
    m_bDynamicTexturesCapable = false;
    m_uiMaxNumRenderTargets = 0;
    m_bIndependentBitDepths = false;
    m_bMRTPostPixelShaderBlending = false;
    m_uiResetCounter = 0;
    m_bDeviceLost = false;
    m_uiBackgroundColor = 0xFF808080;
    m_uiStencilClear = 0;
    m_uiRendFlags = 0;
    m_acBehavior[0] = 0;
    m_uiDevType = 1;
    m_kCamRight = NiPoint3::UNIT_X;
    m_kCamUp = NiPoint3::UNIT_Y;
    m_kModelCamRight = NiPoint3::UNIT_X;
    m_kModelCamUp = NiPoint3::UNIT_Y;
    m_fNearDepth = 0.1f;
    m_fDepthRange = 100.0f;
    memset(&m_kD3DIdentity, 0, sizeof(m_kD3DIdentity));
    m_kD3DIdentity._44 = 1.0f;
    m_kD3DIdentity._33 = 1.0f;
    m_kD3DIdentity._22 = 1.0f;
    m_kD3DIdentity._11 = 1.0f;
    m_pkBatchHead = 0;
    m_pkBatchTail = 0;
    memset(&m_kD3DPort, 0, sizeof(m_kD3DPort));
    m_kD3DPort.X = 0;
    m_kD3DPort.Width = 1;
    m_kD3DPort.MinZ = 0.0f;
    m_kD3DPort.Height = 1;
    m_kD3DPort.Y = 0;
    m_kD3DPort.MaxZ = 1.0f;
    for (UInt32 i = 0; i < 4; i++)
    {
        for (UInt32 j = 0; j < 22; j++)
            m_aapkTextureFormats[i][j] = 0;
        m_apkDefaultTextureFormat[i] = 0;
        m_aspDefaultTextureData[i] = 0;
    }
    m_afD3DWorld[3] = 0.0f;
    m_afD3DWorld[7] = 0.0f;
    m_afD3DWorld[11] = 0.0f;
    m_afD3DWorld[15] = 1.0f;
    m_eReplacementDataFormat = 22;
    m_pkCurrRenderTargetGroup = 0;
    m_pkCurrOnscreenRenderTargetGroup = 0;
    m_pkVBManager = 0;
    m_pkIBManager = 0;
    m_pkTextureManager = 0;
    m_pkD3DRenderState = 0;
    m_pkLightManager = 0;
    m_pkGeometryGroupManager = 0;
    m_pkDefaultGroup = 0;
    m_pkDynamicGroup = 0;
    m_pkScreenTextureVerts = 0;
    m_pkScreenTextureColors = 0;
    m_pkScreenTextureTexCoords = 0;
    m_pusScreenTextureIndices = 0;
    m_usNumScreenTextureVerts = 0;
    m_uiNumScreenTextureIndices = 0;
    memset(g_aucD3DFormatSize, 0, sizeof(g_aucD3DFormatSize));
    g_aucD3DFormatSize[0x14] = 0x18;
    g_aucD3DFormatSize[0x15] = 0x20;
    g_aucD3DFormatSize[0x16] = 0x20;
    g_aucD3DFormatSize[0x17] = 0x10;
    g_aucD3DFormatSize[0x18] = 0x10;
    g_aucD3DFormatSize[0x19] = 0x10;
    g_aucD3DFormatSize[0x1A] = 0x10;
    g_aucD3DFormatSize[0x1B] = 0x08;
    g_aucD3DFormatSize[0x1C] = 0x08;
    g_aucD3DFormatSize[0x1D] = 0x10;
    g_aucD3DFormatSize[0x1E] = 0x10;
    g_aucD3DFormatSize[0x1F] = 0x20;
    g_aucD3DFormatSize[0x20] = 0x20;
    g_aucD3DFormatSize[0x21] = 0x20;
    g_aucD3DFormatSize[0x22] = 0x20;
    g_aucD3DFormatSize[0x23] = 0x20;
    g_aucD3DFormatSize[0x24] = 0x40;
    g_aucD3DFormatSize[0x28] = 0x10;
    g_aucD3DFormatSize[0x29] = 0x08;
    g_aucD3DFormatSize[0x32] = 0x08;
    g_aucD3DFormatSize[0x33] = 0x10;
    g_aucD3DFormatSize[0x34] = 0x08;
    g_aucD3DFormatSize[0x3C] = 0x10;
    g_aucD3DFormatSize[0x3D] = 0x10;
    g_aucD3DFormatSize[0x3E] = 0x20;
    g_aucD3DFormatSize[0x3F] = 0x20;
    g_aucD3DFormatSize[0x40] = 0x20;
    g_aucD3DFormatSize[0x43] = 0x20;
    g_aucD3DFormatSize[0x46] = 0x10;
    g_aucD3DFormatSize[0x47] = 0x20;
    g_aucD3DFormatSize[0x49] = 0x10;
    g_aucD3DFormatSize[0x4B] = 0x20;
    g_aucD3DFormatSize[0x4D] = 0x20;
    g_aucD3DFormatSize[0x4F] = 0x20;
    g_aucD3DFormatSize[0x50] = 0x10;
    g_aucD3DFormatSize[0x52] = 0x20;
    g_aucD3DFormatSize[0x53] = 0x20;
    g_aucD3DFormatSize[0x51] = 0x10;
    g_aucD3DFormatSize[0x65] = 0x10;
    g_aucD3DFormatSize[0x66] = 0x20;
    g_aucD3DFormatSize[0x6E] = 0x40;
    g_aucD3DFormatSize[0x6F] = 0x10;
    g_aucD3DFormatSize[0x70] = 0x20;
    g_aucD3DFormatSize[0x71] = 0x40;
    g_aucD3DFormatSize[0x72] = 0x20;
    g_aucD3DFormatSize[0x73] = 0x40;
    g_aucD3DFormatSize[0x74] = 0x80;
    g_aucD3DFormatSize[0x75] = 0x10;
}

// FUNCTION PC1.2.1 0x00769BE0 XB1.2.1 ? PC1.2 0x008A2B00 PC1.1 0x006CE930 PC1.0 0x006CE900 XB1.0 ?.
NiDX9Renderer::NiDX9Renderer() throw()
    : m_spBatchedShader(0), m_spScreenTexturePropertyState(0), m_spClipperImage(0),

    m_spLegacyDefaultShader(0)
{
    InitializeMembers();
}

extern int NiD3DShaderSystemShutdown();
extern NiPointer<NiRefObject> g_aspRendererStaticShaders[256];

namespace
{
    // Type location src: inferred.
    template <class Map>
    struct HashAccess : public Map
    {
        using Map::KeyToHashIndex;
    };

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void NiDX9ReleaseRef(NiRefObject*& object)
    {
        if (object)
            object->DecRefCount();
        object = 0;
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void NiDX9ClearRef(NiRefObject*& object)
    {
        if (object)
        {
            object->DecRefCount();
            object = 0;
        }
    }
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0076B350 XB1.2.1 0x825BE908 PC1.2 0x008A4270 PC1.1 0x006D00A0 PC1.0 0x006D0070 XB1.0 ?.
void NiDX9Renderer::PurgeD3DShader(NiD3DShaderInterface* pkD3DShader)
{
    pkD3DShader->DestroyRendererData();
    pkD3DShader->SetD3DRenderer(0);

    m_kD3DShaders.Remove(pkD3DShader);
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0076B380 XB1.2.1 ? PC1.2 0x008A42A0 PC1.1 0x006D00D0 PC1.0 0x006D00A0 XB1.0 ?.
void NiDX9Renderer::PurgeAllD3DShaders()
{
    while (!m_kD3DShaders.IsEmpty())
        PurgeD3DShader(m_kD3DShaders.GetHead());
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007640C0 XB1.2.1 ? PC1.2 0x0089D010 PC1.1 0x006C8DE0 PC1.0 0x006C8CB0 XB1.0 ?.
inline void NiDX9Renderer::RemoveAllResetNotificationFuncs()
{
    m_kResetNotifyFuncs.RemoveAll();
    m_kResetNotifyFuncData.RemoveAll();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00764130 XB1.2.1 ? PC1.2 0x0089D080 PC1.1 0x006C8E50 PC1.0 0x006C8D20 XB1.0 ?.
inline void NiDX9Renderer::RemoveAllLostDeviceNotificationFuncs()
{
    m_kLostDeviceNotifyFuncs.RemoveAll();
    m_kLostDeviceNotifyFuncData.RemoveAll();
}

// FUNCTION PC1.2.1 0x0076B5D0 XB1.2.1 0x825BECC0 PC1.2 0x008A44F0 PC1.1 0x006D01F0 PC1.0 0x006D01C0 XB1.0 ?.
NiDX9Renderer::~NiDX9Renderer() throw()
{
    if (m_pkD3DDevice9)
    {
        // Set ALL stage texture to 0
        unsigned int ui;
        if (m_pkRenderState)
        {
            for (UInt32 i = 0; i < NiD3DPass::ms_uiMaxTextureBlendStages; i++)
            {
                m_pkD3DRenderState->SetTexture(i, NULL);
            }
        }
        for (UInt32 i = 0; i < m_uiMaxStreams; i++)
            static_cast<rhi::Device*>(m_pkD3DDevice)->SetStreamSource(
                i, 0, 0, 0);
        static_cast<rhi::Device*>(m_pkD3DDevice)->SetIndices(0);
    }

    for (UInt32 i = 0; i < 4; i++)
    {
        for (UInt32 j = 0; j < 22; j++)
            delete m_aapkTextureFormats[i][j];
        m_aspDefaultTextureData[i] = 0;
    }

    EmptyBatch();
    BatchedObject::Purge();

    NiTMapIterator kIter = m_kPrePackObjects.GetFirstPos();
    while (kIter)
    {
        NiVBBlock* pkBlock;
        PrePackObject* pkObject;
        m_kPrePackObjects.GetNext(kIter, pkBlock, pkObject);
        while (pkObject)
        {
            // Keep the linked list up-to-date as we remove objects!
            // This is because the list may be used during the deletion of 
            // another object (possibly released when the PrePackObject is
            // destroyed) to release resources.

            // We know there is no "previous" member to this object, because
            // we're removing them all.
            PrePackObject* pkNext = pkObject->m_pkNext;
            delete pkObject;
            pkObject = pkNext;
        }
    }

    PurgeAllD3DShaders();
    NiD3DShaderSystemShutdown();
    NiDX9AdditionalDepthStencilBufferData::ShutdownAll();
    m_kRenderedTextures.RemoveAll();
    m_kRenderedCubeMaps.RemoveAll();
    m_kDynamicTextures.RemoveAll();
    
    NiDX9TextureData::ClearTextureData(this);

    // loop for each onscreen buffer
    NiDX9OnscreenRTGMap& kOnscreenGroups =
        (NiDX9OnscreenRTGMap&)m_kOnscreenRenderTargetGroups;
    kIter = kOnscreenGroups.GetFirstPos();
    while (kIter)
    {
        void* kHWND;
        NiPointer<NiRenderTargetGroup> spRenderTargetGroup;

        kOnscreenGroups.GetNextRTG(kIter, kHWND, spRenderTargetGroup);
        if (spRenderTargetGroup)
        {
            for (unsigned int ui = 0;
                ui < spRenderTargetGroup->GetBufferCount();
                ui++)
            {
                Ni2DBuffer* pkBuffer = spRenderTargetGroup->GetBuffer(ui);
                if (pkBuffer)
                {
                    NiDX9ClearRef(reinterpret_cast<NiRefObject*&>(
                        pkBuffer->m_spRendererData));
                }
            }

            Ni2DBuffer* pkBuffer =
                spRenderTargetGroup->GetDepthStencilBuffer();
            if (pkBuffer)
            {
                NiDX9ClearRef(reinterpret_cast<NiRefObject*&>(
                    pkBuffer->m_spRendererData));
            }
        }
    }

    m_kOnscreenRenderTargetGroups.RemoveAll();

    NiDX9ClearRef(reinterpret_cast<NiRefObject*&>(m_spScreenTexturePropertyState));
    delete m_pkVBManager;
    m_pkVBManager = 0;
    if (m_pkIBManager)
    {
        delete m_pkIBManager;
        m_pkIBManager = 0;
    }
    if (m_pkGeometryGroupManager)
    {
        m_pkGeometryGroupManager->DestroyGroup(m_pkDefaultGroup);
        m_pkGeometryGroupManager->DestroyGroup(m_pkDynamicGroup);
        delete m_pkGeometryGroupManager;
        m_pkGeometryGroupManager = NULL;
    }

    delete m_pkRenderState;
    m_pkRenderState = NULL;

    delete m_pkTextureManager;
    m_pkTextureManager = 0;
    delete m_pkLightManager;
    m_pkLightManager = 0;
    for (UInt32 i = 0; i < 256; i++)
        g_aspRendererStaticShaders[i] = 0;

    if (m_pkD3DDevice)
    {
        static_cast<rhi::Device*>(m_pkD3DDevice)->Release();
        m_pkD3DDevice = 0;
    }
    delete[] m_pkScreenTextureVerts;
    delete[] m_pkScreenTextureColors;
    delete[] m_pkScreenTextureTexCoords;
    NiFree( m_pusScreenTextureIndices);

    RemoveAllResetNotificationFuncs();
    RemoveAllLostDeviceNotificationFuncs();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007633D0 XB1.2.1 0x825B5DA8 PC1.2 0x0089C2D0 PC1.1 0x006C8070 PC1.0 0x006C7F50 XB1.0 ?.
bool NiDX9Renderer::ReservePrepackedBufferSpace(NiGeometryBufferData* pkBuffData,
    NiGeometryData* data, NiSkinPartition::Partition* pkPartition,
    NiD3DShaderDeclaration* pkShaderDecl)
{
    UInt32 fvf = 0;
    NiD3DVertexDeclaration hDeclaration = 0;
    UInt32 streams = 0;
    UInt32 stride = 0;
    UInt32 positionOffset, blendOffset, normalOffset, colorOffset,
        textureOffset;
    if (!pkShaderDecl ||
        !pkShaderDecl->GenerateVertexParameters(hDeclaration, streams))
    {
        if (pkPartition && pkPartition->m_usBones > 4)
            return false;
        streams = 1;
        m_pkVBManager->GenerateVertexParameters(data, pkPartition, fvf, stride,
            positionOffset, blendOffset, normalOffset, colorOffset,
            textureOffset);
    }
    pkBuffData->SetStreamCount(streams);
    if (fvf)
    {
        pkBuffData->SetFVF(fvf);
        pkBuffData->SetVertexStride(0, stride);
    }
    else
    {
        pkBuffData->SetVertexDeclaration(hDeclaration);
        for (UInt32 i = 0; i < streams; i++)
            pkBuffData->SetVertexStride(i, pkShaderDecl->GetVertexStride(i));
    }
    bool normals = data->GetNormals() != 0;
    UInt32 textureSets = data->GetTextureSets() & 0x3F;
    UInt32 flags = 0;
    if (data->GetColors())
        flags = 0x400000;
    if (normals)
        flags |= 0x800000;
    pkBuffData->SetFlags((textureSets << 24) | flags);
    if (pkShaderDecl && m_bSWVertexCapable)
        pkBuffData->SetSoftwareVP(pkShaderDecl->GetSoftwareVertexProcessing());
    for (UInt32 i = 0; i < streams; i++)
    {
        if (!m_pkVBManager->AllocateBufferSpace(pkBuffData, i))
        {
            // Clear out existing chips
            while (i > 0)
                pkBuffData->GetGeometryGroup()->ReleaseChip(pkBuffData, i--);

            return false;
        }
    }

    return true;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00765480 XB1.2.1 0x825B8CC0 PC1.2 0x0089E3D0 PC1.1 0x006CA160 PC1.0 0x006CA060 XB1.0 ?.
void NiDX9Renderer::SetModelTransform(const NiTransform& kXform, bool bPushToDevice)
{
    NiD3DUtility::GetD3DFromNi(m_kD3DMat, kXform);

    if (bPushToDevice)
        m_pkD3DDevice9->SetTransform(D3DTS_WORLD, &m_kD3DMat);

    m_pkRenderState->SetModelTransform(kXform);

    NiMatrix3 kRotScale = kXform.m_Rotate*kXform.m_fScale;
    m_kModelCamRight = m_kCamRight*kRotScale;
    m_kModelCamUp = m_kCamUp*kRotScale;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00765560 XB1.2.1 ? PC1.2 0x0089E4B0 PC1.1 0x006CA230 PC1.0 0x006CA130 XB1.0 ?.
void NiDX9Renderer::SetSkinnedModelTransforms(const NiSkinInstance* pkSkin, const NiSkinPartition::Partition* pkPartition, const NiTransform& kWorld)
{
    assert(pkPartition->m_usBones == HW_BONE_LIMIT);

    m_pkRenderState->SetModelTransform(kWorld);

    NiD3DUtility::GetD3DFromNi(m_kD3DMat, kWorld);

    // Quick-out if there are more than HW_BONE_LIMIT
    if (pkPartition->m_usBones > HW_BONE_LIMIT)
        return;

    D3DMATRIX* pkBoneMatrics = (D3DMATRIX*)pkSkin->GetBoneMatrices();
    for (unsigned int i = 0; i < HW_BONE_LIMIT; i++)
    {
        unsigned int uiBone = pkPartition->m_pusBones[i];

        m_pkD3DDevice9->SetTransform(D3DTS_WORLDMATRIX(i),
            &pkBoneMatrics[uiBone]);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00761CE0 XB1.2.1 ? PC1.2 0x0089ABE0 PC1.1 0x006C6950 PC1.0 0x006C6830 XB1.0 ?.
D3DMULTISAMPLE_TYPE NiDX9Renderer::GetMultiSampleType(UInt32 uiMode)
{
    if ((uiMode & FBMODE_MULTISAMPLES_NONMASKABLE) != 0)
        return D3DMULTISAMPLE_NONMASKABLE;

    switch (uiMode)
    {
    case FBMODE_MULTISAMPLES_2:
        return D3DMULTISAMPLE_2_SAMPLES;
    case FBMODE_MULTISAMPLES_3:
        return D3DMULTISAMPLE_3_SAMPLES;
    case FBMODE_MULTISAMPLES_4:
        return D3DMULTISAMPLE_4_SAMPLES;
    case FBMODE_MULTISAMPLES_5:
        return D3DMULTISAMPLE_5_SAMPLES;
    case FBMODE_MULTISAMPLES_6:
        return D3DMULTISAMPLE_6_SAMPLES;
    case FBMODE_MULTISAMPLES_7:
        return D3DMULTISAMPLE_7_SAMPLES;
    case FBMODE_MULTISAMPLES_8:
        return D3DMULTISAMPLE_8_SAMPLES;
    case FBMODE_MULTISAMPLES_9:
        return D3DMULTISAMPLE_9_SAMPLES;
    case FBMODE_MULTISAMPLES_10:
        return D3DMULTISAMPLE_10_SAMPLES;
    case FBMODE_MULTISAMPLES_11:
        return D3DMULTISAMPLE_11_SAMPLES;
    case FBMODE_MULTISAMPLES_12:
        return D3DMULTISAMPLE_12_SAMPLES;
    case FBMODE_MULTISAMPLES_13:
        return D3DMULTISAMPLE_13_SAMPLES;
    case FBMODE_MULTISAMPLES_14:
        return D3DMULTISAMPLE_14_SAMPLES;
    case FBMODE_MULTISAMPLES_15:
        return D3DMULTISAMPLE_15_SAMPLES;
    case FBMODE_MULTISAMPLES_16:
        return D3DMULTISAMPLE_16_SAMPLES;
    case FBMODE_DEFAULT:
    case FBMODE_LOCKABLE:
        return D3DMULTISAMPLE_NONE;
    default:
        assert(false);
    }

    return D3DMULTISAMPLE_NONE;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00761DA0 XB1.2.1 ? PC1.2 0x0089ACA0 PC1.1 0x006C6A10 PC1.0 0x006C68F0 XB1.0 ?.
UInt32 NiDX9Renderer::GetPresentInterval(UInt32 ePresentationInterval)
{
    switch (ePresentationInterval)
    {
    case PRESENT_INTERVAL_IMMEDIATE:
        return D3DPRESENT_INTERVAL_IMMEDIATE;
    case PRESENT_INTERVAL_ONE:
        return D3DPRESENT_INTERVAL_ONE;
    case PRESENT_INTERVAL_TWO:
        return D3DPRESENT_INTERVAL_TWO;
    case PRESENT_INTERVAL_THREE:
        return D3DPRESENT_INTERVAL_THREE;
    case PRESENT_INTERVAL_FOUR:
        return D3DPRESENT_INTERVAL_FOUR;
    }

    return D3DPRESENT_INTERVAL_DEFAULT;
}

// INIT PC1.2.1 0x00A10990 XB1.2.1 ? PC1.2 0x00A05610 PC1.1 0x009D95C0 PC1.0 0x009C7F70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42168 XB1.2.1 0x82A8417C PC1.2 0x00BA3568 PC1.1 0x00B007C4 PC1.0 0x00AE6B0C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiDX9Renderer, NiRenderer);

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007623D0 XB1.2.1 0x825CF430 PC1.2 0x0089B2D0 PC1.1 0x006C7040 PC1.0 0x006C6F20 XB1.0 ?.
bool NiDX9Renderer::ExpandDeviceType(UInt32 eDesc, UInt32& eDevType, UInt32& uiBehaviorFlags)
{
    // Remove VP/pure flags from uiBehaviorFlags
    uiBehaviorFlags &= ~(D3DCREATE_HARDWARE_VERTEXPROCESSING | 
        D3DCREATE_MIXED_VERTEXPROCESSING |
        D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_PUREDEVICE);

    switch (eDesc)
    {
        case DEVDESC_PURE:
            eDevType = D3DDEVTYPE_HAL;
            uiBehaviorFlags |= D3DCREATE_HARDWARE_VERTEXPROCESSING |
                D3DCREATE_PUREDEVICE;
            break;
        case DEVDESC_HAL_HWVERTEX:
            eDevType = D3DDEVTYPE_HAL;
            uiBehaviorFlags |= D3DCREATE_HARDWARE_VERTEXPROCESSING;
            break;
        case DEVDESC_HAL_MIXEDVERTEX:
            eDevType = D3DDEVTYPE_HAL;
            uiBehaviorFlags |= D3DCREATE_MIXED_VERTEXPROCESSING;
            break;
        case DEVDESC_HAL_SWVERTEX:
            eDevType = D3DDEVTYPE_HAL;
            uiBehaviorFlags |= D3DCREATE_SOFTWARE_VERTEXPROCESSING;
            break;
        case DEVDESC_REF_HWVERTEX:
            eDevType = D3DDEVTYPE_REF;
            uiBehaviorFlags |= D3DCREATE_HARDWARE_VERTEXPROCESSING;
            break;
        case DEVDESC_REF_MIXEDVERTEX:
            eDevType = D3DDEVTYPE_REF;
            uiBehaviorFlags |= D3DCREATE_MIXED_VERTEXPROCESSING;
            break;
        case DEVDESC_REF:
            eDevType = D3DDEVTYPE_REF;
            uiBehaviorFlags |= D3DCREATE_SOFTWARE_VERTEXPROCESSING;
            break;
        default:
            return false;
    };

    return true;
}

// Name src: inferred. Args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00765370 XB1.2.1 0x825B7E58 PC1.2 0x0089E2C0 PC1.1 0x006CA040 PC1.0 0x006C9F40 XB1.0 ?.
void NiDX9Renderer::FreeGeometricData(NiGeometryData* pkData, NiSkinInstance* pkSkin, NiSkinPartition::Partition* pkPartition)
{
    if (!pkData || pkData->GetConsistency() != NiGeometryData::STATIC)
        return;

    UInt16 usVertices = pkData->GetVertexCount();
    UInt32 uiKeep = pkData->GetKeepFlags();
    if (uiKeep == 0)
    {
        pkData->Replace(usVertices, 0, 0, 0, 0, 0,
            pkData->GetNormalBinormalTangentMethod());
    }
    else
    {
        NiPoint3* pkVertex = 0;
        NiPoint3* pkNormal = 0;
        NiColorA* pkColor = 0;
        NiPoint2* pkTexture = 0;
        UInt16 usSets = 0;
        if (uiKeep & 1)
            pkVertex = pkData->GetVertices();
        if (uiKeep & 2)
            pkNormal = pkData->GetNormals();
        if (uiKeep & 4)
            pkColor = pkData->GetColors();
        if (uiKeep & 8)
        {
            pkTexture = pkData->GetTextures();
            usSets = pkData->GetTextureSets();
        }
        pkData->Replace(usVertices, pkVertex, pkNormal, pkColor,
            pkTexture, usSets, pkData->GetNormalBinormalTangentMethod());
    }

    if (pkPartition)
    {
        if (!(uiKeep & 0x20))
            pkSkin->GetSkinData()->FreeBoneVertData();
    }
    else if (!(uiKeep & 0x10))
    {
        if (NiRTTI::IsObjectOfRTTIType(&NiTriShapeData::ms_RTTI, pkData))
        {
            NiTriShapeData* pkShape = (NiTriShapeData*)pkData;
            pkShape->Replace(pkShape->GetTriangleCount(), 0);
        }
        else if (NiRTTI::IsObjectOfRTTIType(&NiTriStripsData::ms_RTTI, pkData))
        {
            NiTriStripsData* pkStrips = (NiTriStripsData*)pkData;
            pkStrips->Replace(pkStrips->GetStripCount(), pkStrips->GetStripLengths(), 0);
        }
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007637D0 XB1.2.1 ? PC1.2 0x0089C6D0 PC1.1 0x006C8460 PC1.0 0x006C8340 XB1.0 ?.
void NiDX9Renderer::CreatePixelFormatArray(NiPixelFormat** ppkFormatArray, unsigned int uiUsage, D3DRESOURCETYPE eType)
{
    D3DFORMAT eAdapterFormat = (D3DFORMAT)m_spDefaultRenderTargetGroup->
        GetPixelFormat(0)->GetRendererHint();

    NiPixelFormat* pkPixFmt;
    for (unsigned int ui = 0; ui < TEX_NUM; ui++)
    {
        switch (ui)
        {
        case TEX_RGB555:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::BGR555);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_RGB565:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::BGR565);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_RGBA5551:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::BGRA5551);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_RGBA4444:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::BGRA4444);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_RGBA8888:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::BGRA8888);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_PAL8:
        case TEX_PALA8:
            pkPixFmt = NULL;
            break;
        case TEX_DXT1:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::DXT1);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_DXT3:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::DXT3);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_DXT5:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::DXT5);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_BUMP88:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::BUMP16);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_BUMPLUMA556:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::BUMPLUMA556);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_BUMPLUMA888:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::BUMPLUMA32);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_RGB888:
        case TEX_DEFAULT:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::BGRX8888);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_L8:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::I8);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_A8:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::A8);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_R16F:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::R16);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_RG32F:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::RG32);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_RGBA64F:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::RGBA64);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_R32F:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::R32);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_RG64F:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::RG64);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        case TEX_RGBA128F:
            pkPixFmt = new NiPixelFormat(NiPixelFormat::RGBA128);
                assert(pkPixFmt);
            pkPixFmt->SetRendererHint(
                NiDX9PixelFormat::DetermineD3DFormat(*pkPixFmt));
            pkPixFmt->SetExtraData(ui);
            break;
        }

        if (pkPixFmt)
        {
            delete ppkFormatArray[ui];

            if (g_pkD3D9->CheckDeviceFormat(m_uiAdapter,
                (D3DDEVTYPE)m_uiDevType, eAdapterFormat, 0, eType,
                (D3DFORMAT)pkPixFmt->GetRendererHint()))
            {
                delete pkPixFmt;
                pkPixFmt = NULL;
            }

            ppkFormatArray[ui] = pkPixFmt;
        }
    }
}

// Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
// FUNCTION PC1.2.1 0x00764630 XB1.2.1 0x825B4BE8 PC1.2 0x0089D580 PC1.1 0x006C9360 PC1.0 0x006C9260 XB1.0 ?.
bool NiDX9Renderer::GenerateDefaultTextureData()
{
    const unsigned int uiDefaultFormatNum = 6;
    TexFormat aeFormats[uiDefaultFormatNum] =
    {
        TEX_RGB565,
        TEX_RGB555,
        TEX_RGB888,
        TEX_RGBA4444,
        TEX_RGBA5551,
        TEX_RGBA8888
    };

    unsigned int uiFmtIndex, uiUsage;
    for (uiUsage = 0; uiUsage < TEXUSE_NUM; uiUsage++)
    {
        m_apkDefaultTextureFormat[uiUsage] = NULL;

        for (uiFmtIndex = 0; uiFmtIndex < uiDefaultFormatNum; uiFmtIndex++)
        {
            TexFormat eFmt = aeFormats[uiFmtIndex];

            if (m_aapkTextureFormats[uiUsage][eFmt])
            {
                m_apkDefaultTextureFormat[uiUsage] =
                    m_aapkTextureFormats[uiUsage][eFmt];
                break;
            }
        }

        if (m_apkDefaultTextureFormat[uiUsage])
        {
            m_aspDefaultTextureData[uiUsage] = new NiPixelData(4, 4,
                *m_apkDefaultTextureFormat[uiUsage], 1);

            unsigned char* pkPixels =
                m_aspDefaultTextureData[uiUsage]->GetPixels();
            memset(pkPixels, 0xff,
                4 * 4 * m_aspDefaultTextureData[uiUsage]->GetPixelStride());
        }
    }

    // Must find a nonrendered, flat texture format (other types such
    // as cubes and rendered textures are optional)
    if (!m_apkDefaultTextureFormat[TEXUSE_TEX])
        return false;

    NiTexture::RendererData::SetTextureReplacementFormat(
        *m_apkDefaultTextureFormat[TEXUSE_TEX]);
    m_eReplacementDataFormat = (TexFormat)
        m_apkDefaultTextureFormat[TEXUSE_TEX]->GetExtraData();

    return true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00768C10 XB1.2.1 ? PC1.2 0x008A1B20 PC1.1 0x006CD790 PC1.0 0x006CD760 XB1.0 ?.
bool NiDX9Renderer::CreateTextureFormats()
{
    // Texture initialization.  Dynamic textures use Source Texture formats.
    CreatePixelFormatArray(m_aapkTextureFormats[TEXUSE_TEX], 0,
        D3DRTYPE_TEXTURE);
    CreatePixelFormatArray(m_aapkTextureFormats[TEXUSE_RENDERED_TEX],
        D3DUSAGE_RENDERTARGET, D3DRTYPE_TEXTURE);
    CreatePixelFormatArray(m_aapkTextureFormats[TEXUSE_CUBE], 0,
        D3DRTYPE_CUBETEXTURE);
    CreatePixelFormatArray(m_aapkTextureFormats[TEXUSE_RENDERED_CUBE],
        D3DUSAGE_RENDERTARGET, D3DRTYPE_CUBETEXTURE);
    GenerateDefaultTextureData();

    // Create default "clipper" texture
    NiPixelFormat* pkDefault = m_apkDefaultTextureFormat[TEXUSE_TEX];

    NiPointer<NiPixelData> spRaw = new NiPixelData(2, 1, *pkDefault);
    unsigned char* pkData = spRaw->GetPixels();
    if (pkDefault->GetBitsPerPixel() == 16)
    {
        pkData[0] = pkData[1] = 0;
        pkData[2] = pkData[3] = 255;
    }
    else if (pkDefault->GetBitsPerPixel() == 32)
    {
        pkData[0] = pkData[1] = pkData[2] = pkData[3] = 0;
        pkData[4] = pkData[5] = pkData[6] = pkData[7] = 255;
    }

    NiTexture::FormatPrefs kPrefs;
    kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;
    kPrefs.m_eAlphaFmt = NiTexture::FormatPrefs::NONE;
    m_spClipperImage =
        NiSourceTexture::Create(spRaw, kPrefs);

    return true;
}

// Name & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00769030 XB1.2.1 0x825BD3A8 PC1.2 0x008A1F40 PC1.1 0x006CDBA0 PC1.0 0x006CDB70 XB1.0 ?.
void NiDX9Renderer::PerformPrecache()
{
    LockPrecacheCriticalSection();
    NiTMapIterator kIter = m_kPrePackObjects.GetFirstPos();
    PrePackObject* pkDeleteList = NULL;

    while (kIter)
    {
        NiVBBlock* pkVBBlock;
        PrePackObject* pkPrePack;
        m_kPrePackObjects.GetNext(kIter, pkVBBlock, pkPrePack);
        if (pkPrePack == NULL)
            continue;
        
        if (pkVBBlock)
        {
            // Pack entire block in one fell swoop

            // Get size of lock
            unsigned int uiLockBegin = 0xffffffff;
            unsigned int uiLockEnd = 0;
            PrePackObject* pkIterator = pkPrePack;
            NiVBChip* pkChip = NULL;

            while (pkIterator)
            {
                PrePackObject* pkNext = pkIterator->m_pkNext;
                pkChip = pkIterator->m_pkBuffData->GetVBChip(
                    pkIterator->m_uiStream);

                if (pkChip->GetOffset() < uiLockBegin)
                {
                    uiLockBegin = pkChip->GetOffset();
                }
                if (pkChip->GetSize() + pkChip->GetOffset() > uiLockEnd)
                {
                    uiLockEnd = pkChip->GetSize() + pkChip->GetOffset();
                }

                pkIterator = pkNext;
            }

            assert(uiLockEnd <= pkVBBlock->GetSize());

            if (uiLockEnd <= uiLockBegin)
                continue;

            unsigned int uiLockSize = uiLockEnd - uiLockBegin;

            // Lock buffer
            void* pvLockedBuff = m_pkVBManager->LockVB(pkChip->GetVB(), 
                uiLockBegin, uiLockSize, pkChip->GetLockFlags());

            // Pack each object
            pkIterator = pkPrePack;
            while (pkIterator)
            {
                PrePackObject* pkNext = pkIterator->m_pkNext;
                NiGeometryBufferData* pkBuffData = pkIterator->m_pkBuffData;
                pkChip = pkBuffData->GetVBChip(pkIterator->m_uiStream);

                NiVBChip* pkNewChip = NULL;
                void* pvDest = (unsigned char*)pvLockedBuff + 
                    pkChip->GetOffset();

                if (pkIterator->m_pkShaderDecl)
                {
                    pkNewChip = pkIterator->m_pkShaderDecl->
                        PackUntransformedVB(pkIterator->m_pkData, 
                        pkIterator->m_pkSkin, pkIterator->m_pkPartition, 
                        NiGeometryData::DIRTY_MASK, pkChip, 
                        pkIterator->m_uiStream, pvDest);

                    assert(pkNewChip == NULL || pkNewChip == pkChip);
                }

                if (pkNewChip == NULL)
                {
                    // Can only pack one stream without shader declaration
                    assert(pkIterator->m_uiStream == 0);

                    // Caps have already been checked for HW skinning
                    if (pkIterator->m_pkPartition)
                    {
                        pkNewChip = m_pkVBManager->PackSkinnedVB(
                            pkIterator->m_pkData, pkIterator->m_pkSkin, 
                            pkIterator->m_pkPartition, 
                            NiGeometryData::DIRTY_MASK, pkChip, pvDest);
                    }
                    else
                    {
                        pkNewChip = m_pkVBManager->PackUntransformedVB(
                            pkIterator->m_pkData, pkIterator->m_pkSkin, 
                            NiGeometryData::DIRTY_MASK, pkChip, pvDest);
                    }

                    assert(pkNewChip == pkChip);
                }

                // Only pack index array on stream 0
                if (pkIterator->m_uiStream == 0)
                {
                    const unsigned short* pusIndexArray = 
                        pkBuffData->GetIndexArray();
                    if (pusIndexArray)
                    {
                        const unsigned short* pusIndexCount = 
                            pkBuffData->GetArrayLengths();
                        unsigned int uiIndexCount = 0;
                        unsigned int uiMaxIndexCount = 0;

                        if (pusIndexCount)
                        {
                            unsigned int uiNumArrays = 
                                pkBuffData->GetNumArrays();
                            while (uiNumArrays--)
                                uiIndexCount += pusIndexCount[uiNumArrays];
                            uiMaxIndexCount = uiIndexCount;
                        }
                        else
                        {
                            D3DPRIMITIVETYPE eType = pkBuffData->GetType();
                            if (eType == D3DPT_TRIANGLELIST)
                            {
                                uiIndexCount = 3 * pkBuffData->GetTriCount();
                                uiMaxIndexCount = 
                                    3 * pkBuffData->GetMaxTriCount();
                            }
                            else if (eType == D3DPT_TRIANGLESTRIP)
                            {
                                uiIndexCount = pkBuffData->GetTriCount() + 2;
                                uiMaxIndexCount = 
                                    pkBuffData->GetMaxTriCount() + 2;
                            }
                            else
                            {
                                assert(false);
                            }
                        }

                        unsigned int uiIBSize = pkBuffData->GetIBSize();
                        rhi::IndexBuffer* pkIB = 
                            m_pkIBManager->PackBuffer(pusIndexArray, 
                            uiIndexCount, uiMaxIndexCount, pkBuffData->GetIB(),
                            uiIBSize, D3DPOOL_MANAGED, 
                            (pkBuffData->GetSoftwareVP() ? 
                            D3DUSAGE_SOFTWAREPROCESSING : 0));
                        pkBuffData->SetIB(pkIB, uiIndexCount, uiIBSize);
                        assert(pkIB);
                    }
                }

                // Put object on delete list
                pkIterator->m_pkNext = pkDeleteList;
                pkDeleteList = pkIterator;

                pkIterator = pkNext;
            }

            // Unlock
            m_pkVBManager->UnlockVB(pkChip->GetVB());
        }
        else
        {
            // Each chip will be packed separately

            // Pack each object - VB and IB at the same time
            PrePackObject* pkIterator = pkPrePack;
            while (pkIterator)
            {
                PrePackObject* pkNext = pkIterator->m_pkNext;

                // Only pack when encountering the first stream, since
                // packing here will fill in all streams.
                if (pkIterator->m_uiStream == 0)
                {
                    // Caps have already been checked for HW skinning
                    if (pkIterator->m_pkPartition)
                    {
                        PackSkinnedGeometryBuffer(pkIterator->m_pkBuffData, 
                            pkIterator->m_pkData, pkIterator->m_pkSkin,
                            pkIterator->m_pkPartition, 
                            pkIterator->m_pkShaderDecl,
                            true);
                    }
                    else
                    {
                        PackGeometryBuffer(pkIterator->m_pkBuffData, 
                            pkIterator->m_pkData, pkIterator->m_pkSkin, 
                            pkIterator->m_pkShaderDecl, 
                            true);
                    }
                }

                // Put object on delete list
                pkIterator->m_pkNext = pkDeleteList;
                pkDeleteList = pkIterator;

                pkIterator = pkNext;
            }
        }
    }
    m_kPrePackObjects.RemoveAll();

    // Delete prepack lists and destroy data if requested
    while (pkDeleteList)
    {
        PrePackObject* pkNext = pkDeleteList->m_pkNext;

        if (pkDeleteList->m_pkData->GetConsistency() == 
            NiGeometryData::STATIC)
        {
            // Only deal with this when encountering first stream
            if (pkDeleteList->m_uiStream == 0)
            {
                NiGeometryData* pkData = pkDeleteList->m_pkData;
                pkData->ClearRevisionID();

                //  Free it if they requested it freed...
                FreeGeometricData(pkData,
                    pkDeleteList->m_pkSkin, pkDeleteList->m_pkPartition);
            }
        }

        delete pkDeleteList;
        pkDeleteList = pkNext;
    }
    UnlockPrecacheCriticalSection();
}

class NiD3DShaderInterface;

// NiTListBase::Remove instantiation for this element type.
// Name src: EXE. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00776690 XB1.2.1 ? PC1.2 F0x007FD640 PC1.1 F0x006FEBC0 PC1.0 F0x005B2CB0 XB1.0 ?.
template <>
NiD3DShaderInterface* NiTPointerListBase<NiTPointerAllocator<UInt32>, NiD3DShaderInterface*>::Remove(
    NiD3DShaderInterface* const& element)
{
    NiTListIterator pos = FindPos(element);
    if (pos)
        return RemovePos(pos);
    return element;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00763E80 XB1.2.1 0x825E2850 PC1.2 0x008F8640 PC1.1 0x00499EE0 PC1.0 0x00552C80 XB1.0 ?.
bool NiTMapBase<NiTPointerAllocator<unsigned int>, const NiObject*, unsigned int>::IsKeysEqual(const NiObject* first, const NiObject* second) const
{
    return first == second;
}

// INIT PC1.2.1 0x00A109C0 XB1.2.1 ? PC1.2 0x00A05640 PC1.1 0x009D95F0 PC1.0 0x009C7FA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42570 XB1.2.1 ? PC1.2 0x00BA3970 PC1.1 0x00B00BD0 PC1.0 0x00AE6F18 XB1.0 ?. Name src: Gamebryo 1.2.2.6
static NiDX9RendererSDM NiDX9RendererSDMObject;

static UInt32 RoundUpTileSize(UInt32 auiSize);
static void DrawTile(rhi::Device* apDevice, float afX, float afY, float afScaleX, float afScaleY, SInt32 aiWidth, SInt32 aiHeight);
static void SetTileRenderStates(rhi::Device* apDevice);
static bool DecodeFrameToTiles(HBINK ahBink, BinkTextures* apTextures, BOOL abCopyAll);

// Name src: inferred.
// FUNCTION PC1.2.1 0x00768960 XB1.2.1 ? PC1.2 0x008A18B0 PC1.1 0x006CD470 PC1.0 0x006CD370 XB1.0 ?.
void NiDX9Renderer::SetVertexFormat(UInt32 auiFVF)
{
    if (m_spLegacyDefaultShader)
        m_spLegacyDefaultShader->SetPassFVF(auiFVF);
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x00763ED0 XB1.2.1 ? PC1.2 0x0089CE10 PC1.1 0x006A1FD0 PC1.0 0x006C8A20 XB1.0 ?.
template class NiTArray<bool (*)(bool,void *)>;

// FUNCTION PC1.2.1 0x007D1F70 XB1.2.1 ? PC1.2 0x007E0F80 PC1.1 0x0086C260 PC1.0 0x0086C090 XB1.0 ?.

// FUNCTION PC1.2.1 0x007D1F80 XB1.2.1 ? PC1.2 0x007E0F90 PC1.1 0x00867160 PC1.0 0x00866F40 XB1.0 ?.

extern float g_afLightSlotOutput[3][4];

// Name src: EXE. Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007D1FD0 XB1.2.1 ? PC1.2 F0x007CFF10 PC1.1 F0x0086C2C0 PC1.0 F0x0086C0F0 XB1.0 ?.
template <>
inline NiPointer<NiRefObject> NiTPointerListBase<NiTPointerAllocator<UInt32>, NiPointer<NiRefObject> >::RemoveTail()
{
    NiTListItem<NiPointer<NiRefObject> >* pkNode = m_pkTail;
    m_pkTail = pkNode->m_pkPrev;
    if (m_pkTail)
        m_pkTail->m_pkNext = 0;
    else
        m_pkHead = 0;
    NiPointer<NiRefObject> element = pkNode->m_element;
    DeleteItem(pkNode);
    --m_uiCount;
    return element;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiDX9Renderer::UseQuickDecals(bool bQuickDecals)
{
    assert(m_spLegacyDefaultShader);
    m_spLegacyDefaultShader->UseQuickDecals(bQuickDecals);
}

// FUNCTION PC1.2.1 0x00775060 XB1.2.1 ? PC1.2 0x008B6280 PC1.1 0x006D9E90 PC1.0 0x006D9EE0 XB1.0 ?.
template class NiTArray<NiDX9AdapterDesc * >;

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x00763F00 XB1.2.1 ? PC1.2 0x0089CE40 PC1.1 F0x006C8B80 PC1.0 0x006C8A50 XB1.0 ?.
template class NiTArray<void * >;

// FUNCTION PC1.2.1 0x00775030 XB1.2.1 ? PC1.2 0x008B6250 PC1.1 0x006D9E60 PC1.0 0x006D9EB0 XB1.0 ?.
template class NiTArray<NiDX9AdapterDesc::ModeDesc *>;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00763E80 XB1.2.1 0x825E2850 PC1.2 F0x008F8640 PC1.1 F0x00499EE0 PC1.0 F0x00552C80 XB1.0 ?.
bool LockFreeMap<AnimIdle*,NiPointer<QueuedAnimIdle> >::IsKeyEqual(AnimIdle* aKey1, AnimIdle* aKey2)
{
    return aKey1 == aKey2;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00763E80 XB1.2.1 0x825E2850 PC1.2 F0x008F8640 PC1.1 F0x00499EE0 PC1.0 F0x00552C80 XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,BSTreeNode*>::IsKeyEqual(TESObjectREFR* aKey1, TESObjectREFR* aKey2)
{
    return aKey1 == aKey2;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00763E80 XB1.2.1 0x825E2850 PC1.2 F0x008F8640 PC1.1 F0x00499EE0 PC1.0 F0x00552C80 XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,NiPointer<QueuedHelmet> >::IsKeyEqual(TESObjectREFR* aKey1, TESObjectREFR* aKey2)
{
    return aKey1 == aKey2;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00763E80 XB1.2.1 0x825E2850 PC1.2 F0x008F8640 PC1.1 F0x00499EE0 PC1.0 F0x00552C80 XB1.0 ?.
bool LockFreeMap<const char*,KFModel*>::IsKeyEqual(const char* aKey1, const char* aKey2)
{
    return aKey1 == aKey2;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00763E80 XB1.2.1 0x825E2850 PC1.2 F0x008F8640 PC1.1 F0x00499EE0 PC1.0 F0x00552C80 XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,NiPointer<QueuedReference> >::IsKeyEqual(TESObjectREFR* aKey1, TESObjectREFR* aKey2)
{
    return aKey1 == aKey2;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00763E80 XB1.2.1 0x825E2850 PC1.2 F0x008F8640 PC1.1 F0x00499EE0 PC1.0 F0x00552C80 XB1.0 ?.
bool LockFreeMap<char const *,Model*>::IsKeyEqual(const char* aKey1, const char* aKey2)
{
    return aKey1 == aKey2;
}
