// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/shadowscenelight.cpp).
#include "BSShader/ImageSpaceManager.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/Lighting30Shader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSBound.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSwitchNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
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
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <math.h>
#include <new>
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESWater.h"
#include <windows.h>
#include "TESShared/BSAnimGroupSequence.h"

// Colour scaling used by the light blend below.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline NiColor LightBlendScale(const NiColor& arColor, float afScale)
{
    NiColor kResult = arColor;
    kResult.r *= afScale;
    kResult.g *= afScale;
    kResult.b *= afScale;
    return kResult;
}

// FUNCTION PC1.2.1 0x007EE210 XB1.2.1 ? PC1.2 0x007FD410 PC1.1 0x0088E110 PC1.0 F0x0087EDD0 XB1.0 ?.
template NiTPointerListBase<NiTPointerAllocator<UInt32>, ShadowSceneLight * >::~NiTPointerListBase();

// FUNCTION PC1.2.1 0x007D6370 XB1.2.1 0x826F04F8 PC1.2 0x007E5320 PC1.1 0x0086B580 PC1.0 0x0086B3B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C59C0 XB1.2.1 ? PC1.2 0x007D43F0 PC1.1 0x00864440 PC1.0 0x00864310 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, NiPointer<ShadowSceneLight > >;

// FUNCTION PC1.2.1 0x007ECC20 XB1.2.1 ? PC1.2 0x007FBE20 PC1.1 0x0088E160 PC1.0 0x0087ED40 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, ShadowSceneLight * >;

// FUNCTION PC1.2.1 0x007C6AC0 XB1.2.1 ? PC1.2 0x007D56D0 PC1.1 0x0087F230 PC1.0 0x008671E0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C69C0 XB1.2.1 ? PC1.2 0x007D5410 PC1.1 0x008643F0 PC1.0 0x008642C0 XB1.0 ?.
template NiTPointerListBase<NiTPointerAllocator<UInt32>, NiPointer<ShadowSceneLight> >::~NiTPointerListBase();

// FUNCTION PC1.2.1 0x007EE2F0 XB1.2.1 ? PC1.2 0x007FD4F0 PC1.1 0x0088F640 PC1.0 0x0087EE40 XB1.0 ?.

// Instantiated in Bethesda shader code (built with C++ EH), not in the
// NiDX9Renderer library.
// FUNCTION PC1.2.1 0x007D5490 XB1.2.1 ? PC1.2 0x007E4520 PC1.1 0x0086A740 PC1.0 0x00880DE0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007D5470 XB1.2.1 ? PC1.2 0x007E4500 PC1.1 0x0087A9E0 PC1.0 0x0087A810 XB1.0 ?.

// FUNCTION PC1.2.1 0x007D5390 XB1.2.1 ? PC1.2 0x007E4390 PC1.1 0x00867390 PC1.0 0x00866FB0 XB1.0 ?.
template NiTPointerListBase<NiTPointerAllocator<UInt32>, NiPointer<NiTriBasedGeom> >::~NiTPointerListBase();

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00405AD0 XB1.2.1 ? PC1.2 0x00405AA0 PC1.1 0x00405450 PC1.0 0x00405670 XB1.0 ?.
NiPointer<NiLight> ShadowSceneLight::GetLight()
{
    return spLight;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007C8510 XB1.2.1 ? PC1.2 0x007D72B0 PC1.1 0x00870B60 PC1.0 0x00870950 XB1.0 ?.
UInt8 GetCurrentAccumulationHint()
{
    if (BSShaderManager::pCurrentRenderPass)
        return BSShaderManager::pCurrentRenderPass->eAccumulationHint;
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007D21F0 XB1.2.1 0x826ED038 PC1.2 0x007E11F0 PC1.1 0x00867580 PC1.0 0x008673A0 XB1.0 ?.
void ShadowSceneLight::RemoveAllTriShapes()
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_LIGHTS);   // the render thread walks the lit geometry and their light lists
#endif
    NiTListIterator kPos = lGeomList.GetHeadPos();
    while (kPos)
    {
        NiAVObject* pObject = lGeomList.GetNext(kPos);
        BSShaderProperty* pShader = (BSShaderProperty*)pObject->GetProperty(NiProperty::SHADE);
        if (pShader)
        {
            UInt32 uiLighting = (SInt32)pShader->GetShaderPropertyType() >= 1 && (SInt32)pShader->GetShaderPropertyType() <= 10;
            BSShaderProperty* pLighting = uiLighting ? pShader : 0;
            if (pLighting)
                ((BSShaderLightingProperty*)pLighting)->RemoveLight(this);
        }
    }
    g_iShaderMode = -1;
    BSShaderManager::pCurrentRenderPass = 0;
    lGeomList.RemoveAll();
    lRootList.RemoveAll();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007D5ED0 XB1.2.1 0x826F0AD8 PC1.2 0x007E4F60 PC1.1 0x0086B100 PC1.0 0x0086AF30 XB1.0 ?.
void ShadowSceneLight::InsertUnusedFence()
{
    if (kGeomListFenceObject == 0)
    {
        kGeomListFenceObject = new NiTriShape(0);
        kGeomListFenceObject->SetName("fence");
    }
    lGeomList.AddHead((const NiPointer<NiTriBasedGeom>&)kGeomListFenceObject);
    kGeomListFence = lGeomList.m_pkHead;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D3370 XB1.2.1 0x826EEAC8 PC1.2 0x007E2370 PC1.1 0x00868760 PC1.0 0x00868580 XB1.0 ?.
void ShadowSceneLight::SetCastShadow(bool abCastShadow)
{
    if (bCastShadow && !abCastShadow || !BSShaderManager::GetShadows())
    {
        if (spDynamicShadowMap)
        {
            BSShaderManager::pTextureManager->ReturnFrustumShadowTexture(spDynamicShadowMap);
            spDynamicShadowMap = 0;
        }
    }
    bCastShadow = abCastShadow;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D3400 XB1.2.1 0x826EEB60 PC1.2 0x007E2400 PC1.1 0x008687F0 PC1.0 0x00868610 XB1.0 ?.
void ShadowSceneLight::SetLight(NiLight* apLight)
{
    spLight = apLight;
    bPointLight = NiObject::IsKindOf(&NiPointLight::ms_RTTI, apLight);
    if (bPointLight)
    {
        if (bDynamicLight)
        {
            const NiPoint3& rkPos = apLight->GetWorldTranslate();
            *(NiPoint3*)bPointPosition = rkPos;
        }
    }
    else
        fShadowLODDimmer = 1.0f;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007C5720 XB1.2.1 ? PC1.2 0x007D4150 PC1.1 0x00864160 PC1.0 0x00864030 XB1.0 ?.
void ShadowSceneLight::SetDynamicPosition(NiPoint3 akPos)
{
    *(NiPoint3*)bPointPosition = akPos;
}

// Whether an object's world bound can be lit by a light: directional lights
// always pass, otherwise the bound is tested against the light's planes or
// its radius (stored in the specular red channel).
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007D2EA0 XB1.2.1 0x826ED0F0 PC1.2 0x007E1EA0 PC1.1 0x00868330 PC1.0 0x00868150 XB1.0 ?.
bool ShadowSceneLight::BoundWithinLightRadius(NiAVObject* apNode, NiLight* apLight)
{
    if (!apLight)
        return false;
    if (apLight->GetRTTI() == &NiDirectionalLight::ms_RTTI)
        return true;

    bool bResult = true;
    NiBound kBound = apNode->GetWorldBound();
    if (spShadowCamera)
    {
        for (UInt32 i = 0; i < 6; i++)
        {
            UInt32 uiBit = 1 << i;
            if (uiShadowCameraActivePlanes & uiBit)
            {
                int iSide = kBound.WhichSide(kShadowCameraPlanes[i]);
                if (iSide == 2)
                    bResult = false;
                else if (iSide == 1)
                    uiShadowCameraActivePlanes &= ~uiBit;
            }
        }
    }
    else
    {
        NiPoint3 kDiff = apLight->GetWorldTranslate() - kBound.GetCenter();
        float fDist = kDiff.Length() - kBound.GetRadius();
        bResult = fDist < apLight->GetSpecularColor().r;
    }
    return bResult;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D2FF0 XB1.2.1 0x826ED438 PC1.2 0x007E1FF0 PC1.1 0x00868460 PC1.0 0x00868280 XB1.0 ?.
float ShadowSceneLight::GetLuminanceToBound(NiAVObject* apBound)
{
    NiPoint3 kPos = apBound->GetWorldTranslate();
    NiLight* pLight = spLight;
    float fRadius = pLight->GetSpecularColor().r;
    NiPoint3 kLightPos = pLight->GetWorldTranslate();
    NiColor kDiffuse = pLight->GetDiffuseColor();
    fLODDimmer = 1.0f;
    if (bPointLight)
    {
        NiPoint3 kDelta = kPos - kLightPos;
        float fDist = kDelta.Length() / fRadius;
        fDist = min(1.0f, max(0.0f, fDist));
        fLODDimmer = 1.0f - fDist * fDist;
    }
    float fMax = max(kDiffuse.r, max(kDiffuse.g, kDiffuse.b));
    fLODDimmer = fMax * fLODDimmer;
    return fLODDimmer;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D31B0 XB1.2.1 ? PC1.2 0x007E21B0 PC1.1 0x008685E0 PC1.0 0x00868400 XB1.0 ?.
float ShadowSceneLight::GetLuminanceAtPoint(NiPoint3 apPoint, NiLight* apIgnore)
{
    NiLight* pLight = spLight;
    if (pLight == apIgnore || bCastShadow == true)
        return 0.0f;
    float fRadius = pLight->GetSpecularColor().r;
    NiPoint3 plightPos = pLight->GetWorldTranslate();
    NiColor plightColor = pLight->GetDiffuseColor();
    fLODDimmer = 1.0f;
    if (bPointLight)
    {
        NiPoint3 kDelta = apPoint - plightPos;
        float fDist = kDelta.Length() / fRadius;
        fDist = min(1.0f, max(0.0f, fDist));
        fLODDimmer = 1.0f - fDist * fDist;
    }
    float fMax = max(plightColor.r, max(plightColor.g, plightColor.b));
    fLODDimmer = fMax * fLODDimmer;
    return fLODDimmer;
}

// GLOBAL PC1.2.1 0x00A430CC XB1.2.1 0x820BD5DC PC1.2 0x00A431DC PC1.1 0x00A326C0 PC1.0 0x00A21998 XB1.0 ?. Name src: inferred
extern const float g_fShadowLightAngle;

// FUNCTION PC1.2.1 0x007D6060 XB1.2.1 0x826F0278 PC1.2 0x007E5010 PC1.1 0x0086B2A0 PC1.0 0x0086B0D0 XB1.0 ?.
ShadowSceneLight::ShadowSceneLight()
{
    fLODDimmer = 0.0f;
    uiShadowCameraActivePlanes = 0x3f;
    fShadowLODDimmer = 0.0f;
    bCubeShadowMap = true;
    fShadowLODDimmerTarget = 0.0f;
    bCastShadow = false;
    bPointLight = false;
    bDynamicLight = false;
    *(NiPoint3*)bPointPosition = NiPoint3::ZERO;
    usFrustumCull = 0;
    spSpecularAttenuationTexture = 0;
    spLight = 0;
    spFrustumVis = 0;
    spDynamicShadowMap = 0;
    kViewProjection[0x38 / 4] = 0.0f;
    kViewProjection[0x34 / 4] = 0.0f;
    kViewProjection[0x30 / 4] = 0.0f;
    kViewProjection[0x2C / 4] = 0.0f;
    kViewProjection[0x24 / 4] = 0.0f;
    kViewProjection[0x20 / 4] = 0.0f;
    kViewProjection[0x1C / 4] = 0.0f;
    kViewProjection[0x18 / 4] = 0.0f;
    kViewProjection[0x10 / 4] = 0.0f;
    kViewProjection[0x0C / 4] = 0.0f;
    kViewProjection[0x08 / 4] = 0.0f;
    kViewProjection[0x04 / 4] = 0.0f;
    kViewProjection[0x3C / 4] = 1.0f;
    kViewProjection[0x28 / 4] = 1.0f;
    kViewProjection[0x14 / 4] = 1.0f;
    kViewProjection[0x00 / 4] = 1.0f;
    fSpotlightFOV = g_fShadowLightAngle;
    bCubeShadowMap = false;
    bShadowSpotlight = false;
    bShowDebugTexture = false;
    fSpotlightFalloff = 1.0f;
    spShadowScene = 0;
    kGeomListFence = 0;
    kGeomListFenceObject = 0;
    spShadowCamera = 0;
    fShadowFadeElapsed = 0.0f;
    fShadowLODDimmerElapsed = 1.0f;
    bClipSpacePlanesReady = 0;
    memset(pfClipSpacePlanes, 0, sizeof(pfClipSpacePlanes));
}

// Whether the float at +0x2C is non-zero.

// Recursively adds the geometry under an object to this light.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D59E0 XB1.2.1 0x826F0850 PC1.2 0x007E4A70 PC1.1 0x0086AC60 PC1.0 0x0086AA90 XB1.0 ?.
bool ShadowSceneLight::ParseObjectAddRadius(NiAVObject* apObject)
{
    if (!BSShaderManager::eShaderLevel)
        return false;
    UInt32 uiSaved = uiShadowCameraActivePlanes;
    if (BoundWithinLightRadius(apObject, spLight))
    {
        NiNode* pNode = apObject->IsNode();
        if (pNode)
        {
            UInt32 i = 0;
            NiSwitchNode* pSwitch = pNode->IsExactKindOf(&NiSwitchNode::ms_RTTI) ? (NiSwitchNode*)pNode : 0;
            if (pSwitch)
            {
                NiAVObject* pActive = pSwitch->GetActiveChild();
                if (pActive && HasWorldBound(pActive) && !pActive->GetAppCulled())
                    ParseObjectAddRadius(pActive);
            }
            else
            {
                for (; i < pNode->GetArrayCount(); ++i)
                {
                    NiAVObject* pChild = pNode->GetAt(i);
                    if (pChild && pChild->GetWorldBound().GetRadius() != 0.0f && !pChild->GetAppCulled())
                        ParseObjectAddRadius(pChild);
                }
            }
        }
        else if (apObject->IsTriBasedGeom())
        {
            AddTriGeom((NiAVObject*)apObject->IsTriBasedGeom());
        }
    }
    uiShadowCameraActivePlanes = uiSaved;
    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007D4570 XB1.2.1 0x826EF430 PC1.2 0x007E3570 PC1.1 0x00869800 PC1.0 0x00869620 XB1.0 ?.
void ShadowSceneLight::RenderCubeDepthMap(BSCubeMapCamera* apCamera, NiCullingProcess* arCuller)
{
    if (!apCamera || !(fShadowLODDimmerTarget > 0.0f))
        return;
    if (!spDynamicShadowMap)
    {
        BSRenderedTexture* pTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_SHADOWS_SHADOWMAP);
        pTexture->GetRenderTargetGroup()->AttachDepthStencilBuffer((NiDepthStencilBuffer*)BSShaderManager::pTextureManager->GetShadowDepthBuffer());
        SetDynamicShadowMap(pTexture);
    }
    apCamera->SetRenderedCubeMap(spDynamicShadowMap);
    NiFrustum kFrustum = apCamera->GetViewFrustum();
    kFrustum.m_fFar = GetLight()->GetSpecularColor().r;
    apCamera->SetViewFrustum(kFrustum);
    apCamera->SetTranslate(GetLight()->GetWorldTransform().m_Translate);
    apCamera->pShadowLight = this;
    apCamera->Click(-1);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00499310 XB1.2.1 ? PC1.2 0x007D4410 PC1.1 0x00492270 PC1.0 0x004925A0 XB1.0 ?.
void ShadowSceneLight::SetDynamicShadowMap(BSRenderedTexture* apDynamicShadowMap)
{
    spDynamicShadowMap = apDynamicShadowMap;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007C5A60 XB1.2.1 ? PC1.2 0x007D44B0 PC1.1 0x00864630 PC1.0 0x00864380 XB1.0 ?.
void BSCubeMapCamera::SetRenderedCubeMap(BSRenderedTexture* apRenderedCubeMap)
{
    spRenderedCubeMap = apRenderedCubeMap;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007C5A10 XB1.2.1 ? PC1.2 0x007D4460 PC1.1 0x008645E0 PC1.0 0x00864330 XB1.0 ?.
void ShadowSceneLight::SetShadowScene(NiAVObject* apObject)
{
    spShadowScene = apObject;
}

// Updates the fade state and visibility of the light against the camera frustum.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D6390 XB1.2.1 0x826F0C98 PC1.2 0x007E5340 PC1.1 0x0086B5A0 PC1.0 0x0086B3D0 XB1.0 ?.
void ShadowSceneLight::TestFrustumCull(NiCullingProcess& arCuller)
{
    BSShaderManager::GetAccumulator();
    if (BSShaderAccumulator::bRequestRenderPassesScenegraph)
        return;
    NiLight* pLight = spLight;
    NiBound kbound;
    kbound.m_kCenter = pLight->GetWorldTranslate();
    kbound.m_fRadius = pLight->GetSpecularColor().r; // radius in the specular slot
    NiPoint3& kCenter = kbound.m_kCenter;
    float& fRadius = kbound.m_fRadius;
    bool bFlag = bCastShadow;
    UInt32 uiResult = 0;
    bool bInside = true;
    if (bFlag && spShadowCamera)
        uiResult = FrustumFrustumIntersection(arCuller.GetCamera(), (const NiCamera*)(NiCamera*)spShadowCamera) ? 0 : 0xFF;
    else
    {
        NiFrustumPlanes pkFrustPlanes = arCuller.GetFrustumPlanes();
        for (UInt32 i = 0; i < 6; ++i)
        {
            if (!pkFrustPlanes.IsPlaneActive(i))
                continue;
            NiPlane pplane = pkFrustPlanes.GetPlane(i);
            if (kbound.WhichSide(pplane) == 2)
            {
                uiResult = 0xFF;
                break;
            }
            if (pplane.WhichSide(kCenter) == 2)
                bInside = false;
        }
        if (uiResult != 0xFF && !bInside && bFlag && BSShaderManager::GetShadows() && bCubeShadowMap)
        {
            for (UInt16 i = 0; i < 6; ++i)
            {
                if (!CubeFaceFrustumFrustumIntersection(kbound, arCuller, i))
                    uiResult |= 1 << i;
            }
        }
    }
    float fNewD4 = fShadowLODDimmer;
    float fNewD8 = fShadowLODDimmerTarget;
    float fFade = 0.0f;
    if ((UInt16)uiResult != 0xFF)
    {
        NiPoint3 keyepos = arCuller.GetCamera()->GetWorldTranslate();
        float fDistance = (kCenter - keyepos).Length() - fRadius;
        // Light fade: full inside the start distance, culled beyond a non-zero end distance, linear in between.
        if (fDistance < BSShaderManager::fLightLODStartFade || BSShaderManager::fLightLODEnd == 0.0f)
            fNewD4 = 1.0f;
        else if (fDistance > BSShaderManager::fLightLODEnd)
        {
            uiResult = 0xFF;
            fNewD4 = 0.0f;
            fNewD8 = 0.0f;
        }
        else
            fNewD4 = 1.0f - (fDistance - BSShaderManager::fLightLODStartFade) / (BSShaderManager::fLightLODEnd - BSShaderManager::fLightLODStartFade);
        // Shadow fade of shadow-casting lights, same shape with its own distances.
        if (fNewD4 > 0.0f && bCastShadow)
        {
            if (fDistance < BSShaderManager::fShadowLODStartFade || BSShaderManager::fShadowLODEnd == 0.0f)
                fNewD8 = 1.0f;
            else if (fDistance > BSShaderManager::fShadowLODEnd)
                fNewD8 = 0.0f;
            else
                fNewD8 = 1.0f - (fDistance - BSShaderManager::fShadowLODStartFade) / (BSShaderManager::fShadowLODEnd - BSShaderManager::fShadowLODStartFade);
        }
        if (spShadowScene)
        {
            NiProperty* pProperty = ((NiAVObject*)(NiRefObject*)spShadowScene)->GetProperty(NiProperty::MATERIAL);
            if (pProperty)
                fNewD8 *= ((NiMaterialProperty*)pProperty)->GetAlpha();
        }
        float fExtra;
        if (BSShaderManager::pTimerFunction)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            fExtra = BSShaderManager::pTimerFunction(1);
#else
            fExtra = BSShaderManager::pTimerFunction(1, 1);
#endif
        else
            fExtra = 0.0f;
        fShadowFadeElapsed = fShadowFadeElapsed + fExtra;
        float fRatio = (fShadowFadeElapsed / BSShaderManager::fShadowFadeTime > 1.0f) ? 1.0f : fShadowFadeElapsed / BSShaderManager::fShadowFadeTime;
        if (fShadowLODDimmerElapsed == 0.0f)
            fNewD8 = (1.0f - fRatio) * fNewD8;
        else
            fNewD8 = fRatio * fNewD8;
    }
    // Visibility changed: culled state flipped, or a fade reached or left zero.
    if ((usFrustumCull == 0xFF && (UInt16)uiResult != 0xFF) || (usFrustumCull != 0xFF && (UInt16)uiResult == 0xFF)
        || (fShadowLODDimmer == 0.0f && fNewD4 > 1.0f)
        || (fShadowLODDimmer > 0.0f && fNewD4 == 0.0f)
        || (fShadowLODDimmerTarget == 0.0f && fNewD8 > 0.0f)
        || (fShadowLODDimmerTarget > 0.0f && fNewD8 == 0.0f))
    {
        for (NiTListIterator kIter = lGeomList.GetHeadPos(); kIter; )
        {
            NiTriBasedGeom* pGeom = lGeomList.GetNext(kIter);
            NiProperty* pProperty = pGeom->GetProperty(NiProperty::SHADE);
            if (pProperty)
                ((BSShaderProperty*)pProperty)->iLastRenderPassState = 0;
        }
        if (fShadowLODDimmerTarget == 0.0f && spDynamicShadowMap)
        {
            BSShaderManager::pTextureManager->ReturnFrustumShadowTexture(spDynamicShadowMap);
            spDynamicShadowMap = 0;
        }
    }
    fShadowLODDimmer = fNewD4;
    usFrustumCull = (UInt16)uiResult;
    fShadowLODDimmerTarget = fNewD8;
}

// Tests the light cube map face with a temporary camera placed at the light.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D5B20 XB1.2.1 0x826F0A48 PC1.2 0x007E4BB0 PC1.1 0x0086AD90 PC1.0 0x0086ABC0 XB1.0 ?.
bool ShadowSceneLight::CubeFaceFrustumFrustumIntersection(NiBound aBound, NiCullingProcess& arCuller, UInt16 ausCubeFace)
{
    NiAVObject* pParent = (NiAVObject*)arCuller.GetCamera();
    NiPoint3 kDir;
    NiPoint3 kUp;
    NiPoint3 kRight;
    NiPoint3 kCenter = aBound.GetCenter();
    switch (ausCubeFace)
    {
    case 0:
        kDir = -NiPoint3::UNIT_X;
        kUp = -NiPoint3::UNIT_Y;
        kRight = kDir.Cross(kUp);
        break;
    case 1:
        kDir = NiPoint3::UNIT_X;
        kUp = -NiPoint3::UNIT_Y;
        kRight = kDir.Cross(kUp);
        break;
    case 2:
        kDir = -NiPoint3::UNIT_Y;
        kUp = NiPoint3::UNIT_Z;
        kRight = kDir.Cross(kUp);
        break;
    case 3:
        kDir = NiPoint3::UNIT_Y;
        kUp = -NiPoint3::UNIT_Z;
        kRight = kDir.Cross(kUp);
        break;
    case 4:
        kDir = -NiPoint3::UNIT_Z;
        kUp = -NiPoint3::UNIT_Y;
        kRight = kDir.Cross(kUp);
        break;
    case 5:
        kDir = NiPoint3::UNIT_Z;
        kUp = -NiPoint3::UNIT_Y;
        kRight = kDir.Cross(kUp);
        break;
    }
    BSCubeMapCamera kcubeCamera(0);
    kcubeCamera.SetTranslate(kCenter);
    kcubeCamera.SetupTransformation((NiRenderedCubeMap::FaceID)ausCubeFace);
    kcubeCamera.Update(0.0f, true);
    return FrustumFrustumIntersection((const NiCamera*)pParent, (const NiCamera*)&kcubeCamera);
}

// FUNCTION PC1.2.1 0x007D54B0 XB1.2.1 0x826ED8E8 PC1.2 0x007E4540 PC1.1 0x0086A760 PC1.0 0x0086A590 XB1.0 ?.
ShadowSceneLight::~ShadowSceneLight()
{
    RemoveAllTriShapes();
    spSpecularAttenuationTexture = 0;
    spLight = 0;
    if (spDynamicShadowMap)
        BSShaderManager::pTextureManager->ReturnFrustumShadowTexture(spDynamicShadowMap);
    spDynamicShadowMap = 0;
    usFrustumCull = 0;
    spFrustumVis = 0;
    spShadowCamera = 0;
    spShadowScene = 0;
    kGeomListFence = 0;
    kGeomListFenceObject = 0;
}

// Culls every geometry of the light's list through the culling process, selecting the pass per geometry.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D2070 XB1.2.1 0x826EDC50 PC1.2 0x007E1070 PC1.1 0x008673E0 PC1.0 0x00867200 XB1.0 ?.
bool ShadowSceneLight::Display(NiCullingProcess* arCuller)
{
    if (spLight->GetAppCulled())
        return true;
    NiTListIterator kPos = lGeomList.m_pkHead;
    while (kPos)
    {
        NiTriBasedGeom* pGeom = lGeomList.GetNext(kPos);
        if (!pGeom)
            continue;
        if (!pGeom->GetShader())
            continue;
        NiShader* pShader = pGeom->GetShader();
        BSShaderProperty* pProp = (BSShaderProperty*)pGeom->GetProperty(NiProperty::SHADE);
        if (pProp->uiObjectType == 0)
            pProp->uiObjectType = BSShaderManager::pObjectTypeCallback ? BSShaderManager::pObjectTypeCallback(pGeom) : 0;
        if (!(BSShaderManager::uiObjectTypeShadowMask & (1 << pProp->uiObjectType)) || !pShader)
            continue;
        bool bFlag = NiRenderer::GetRenderer()->GetSorter()->IsAccumulating();
        bool bSelect = false;
        if (pShader->GetShaderType() >= 1 && pShader->GetShaderType() <= 5)
        {
            if (!bFlag)
            {
                if (pGeom->GetSkinInstance())
                {
                    g_iShaderMode = 0x14;
                    BSShaderManager::pCurrentRenderPass = 0;
                    ShadowLightShader::EnableConstantsForPass(0x14, 0);
                }
                else
                {
                    g_iShaderMode = 0x10;
                    BSShaderManager::pCurrentRenderPass = 0;
                    ShadowLightShader::EnableConstantsForPass(0x10, 0);
                }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                ((NiD3DShader*)pShader)->m_spVertexConstantMap->SortByEnabled();
                ((NiD3DShader*)pShader)->m_spPixelConstantMap->SortByEnabled();
#else
                bSelect = true;
#endif
            }
        }
        else if (pShader->GetShaderType() == 0x1B)
        {
            if (!bFlag)
            {
                if (pGeom->GetSkinInstance())
                {
                    g_iShaderMode = 0x155;
                    BSShaderManager::pCurrentRenderPass = 0;
                    Lighting30Shader::EnableConstantsForPass(0x155, 0);
                }
                else
                {
                    g_iShaderMode = 0x154;
                    BSShaderManager::pCurrentRenderPass = 0;
                    Lighting30Shader::EnableConstantsForPass(0x154, 0);
                }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                ((NiD3DShader*)pShader)->m_spVertexConstantMap->SortByEnabled();
                ((NiD3DShader*)pShader)->m_spPixelConstantMap->SortByEnabled();
#else
                bSelect = true;
#endif
            }
        }
        else
            continue;
        if (bSelect)
        {
            ((NiD3DShader*)pShader)->m_spVertexConstantMap->SortByEnabled();
            ((NiD3DShader*)pShader)->m_spPixelConstantMap->SortByEnabled();
        }
        pGeom->Cull(*arCuller);
    }
    return true;
}

// Retargets the fade value, rescaling the fade progress unless abFlag resets it.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D1ED0 XB1.2.1 ? PC1.2 0x007E0EE0 PC1.1 0x008670B0 PC1.0 0x00866E90 XB1.0 ?.
void ShadowSceneLight::SetFadeTarget(float afTarget, bool abForce)
{
    if (fShadowLODDimmerElapsed == afTarget)
        return;
    if (abForce)
        fShadowFadeElapsed = 1.0f;
    else
    {
        float fProgress = min(1.0, max(0.0, fShadowFadeElapsed / BSShaderManager::fShadowFadeTime));
        fShadowFadeElapsed = BSShaderManager::fShadowFadeTime * (1.0f - fProgress);
    }
    fShadowLODDimmerElapsed = afTarget;
}

class NiD3DDefaultShader;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <> inline void NiTListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiTriBasedGeom> >::MoveToBefore(NiTListItem<NiPointer<NiTriBasedGeom> >* kMove, NiTListItem<NiPointer<NiTriBasedGeom> >* kBefore)
{
    if (kMove == kBefore)
        return;
    if (m_pkHead == kMove)
        m_pkHead = kMove->m_pkNext;
    if (m_pkHead == kBefore)
        m_pkHead = kMove;
    if (m_pkTail == kMove)
        m_pkTail = kMove->m_pkPrev;
    if (kMove->m_pkNext)
        kMove->m_pkNext->m_pkPrev = kMove->m_pkPrev;
    if (kMove->m_pkPrev)
        kMove->m_pkPrev->m_pkNext = kMove->m_pkNext;
    NiTListItem<NiPointer<NiTriBasedGeom> >* pkPrev = kBefore->m_pkPrev;
    kMove->m_pkPrev = pkPrev;
    kMove->m_pkNext = kBefore;
    if (pkPrev)
        pkPrev->m_pkNext = kMove;
    kBefore->m_pkPrev = kMove;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D5790 XB1.2.1 0x826F0548 PC1.2 0x007E4820 PC1.1 0x0086AA40 PC1.0 0x0086A870 XB1.0 ?.
void ShadowSceneLight::AddTriGeom(NiAVObject* apTriGeom)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_LIGHTS);   // the render thread walks the lit geometry and their light lists
#endif
    NiGeometry* pView = (NiGeometry*)apTriGeom;
    bool bNoShader;
    bNoShader = (GetDefaultShader((NiGeometry*)apTriGeom) && pView->GetPropertyState() != 0) ? false : true;
    if (bNoShader)
        return;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.2 change: property state read under PropertyStateCrit.
    NiAVObject::PropertyStateCrit.Lock();
#endif
    BSShaderLightingProperty* pShader = (BSShaderLightingProperty*)(NiProperty*)(*pView->GetPropertyState())[NiPropertyState::SHADE];
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    NiAVObject::PropertyStateCrit.Unlock();
#endif
    if (!pShader)
        return;
    if ((SInt32)pShader->GetShaderPropertyType() < 1 || (SInt32)pShader->GetShaderPropertyType() > 10)
        return;
    NiTListIterator kPos = kGeomListFence;
    while (kPos)
    {
        NiTListIterator kPrev = kPos;
        if ((NiTriBasedGeom*)lGeomList.GetNext(kPos) == (NiTriBasedGeom*)apTriGeom)
        {
            lGeomList.MoveToBefore((NiTListItem<NiPointer<NiTriBasedGeom> >*)kPrev, (NiTListItem<NiPointer<NiTriBasedGeom> >*)kGeomListFence);
            if (bDynamicLight && !bCastShadow)
            {
                NiBound kSphere = apTriGeom->GetWorldBound();
                pShader->ResortLights(&kSphere);
            }
            return;
        }
        else
            continue;
    }
    int iAccept = (pShader->ulFlags & 0x1000) > 0 ? pShader->GetShaderPropertyType() == 4 : 1;
    if (!iAccept)
        return;
    pShader->AttachLight(this, &apTriGeom->GetWorldBound());
    lGeomList.AddHead(NiPointer<NiTriBasedGeom>((NiTriBasedGeom*)apTriGeom));
}

// Points the shadow camera of a directional light at its lit node and fits the frustum to the node bound.

void NiDrawScene(NiCamera* pkCamera, NiAVObject* pkScene, NiCullingProcess& kCuller, NiVisibleArray* pkVisibleSet);

// Renders the shadow map of the light: aims a camera from the light at the shadowed object, fits a frustum to its
// bound, culls the object into the shadow accumulator and keeps the light's view and projection matrices. Without
// shadow rendering the matrices are built directly. Releases the shadow map when the light casts no shadow.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007D46C0 XB1.2.1 0x826EF590 PC1.2 0x007E36C0 PC1.1 0x00869950 PC1.0 0x00869770 XB1.0 ?.
void ShadowSceneLight::RenderFrustumDepthMap(NiCullingProcess* arCuller)
{
    if (!((GetCastShadow() && BSShaderManager::GetShadows()) || bShadowSpotlight) || usFrustumCull == 0xFF || fShadowLODDimmerTarget <= 0.05)
    {
        if (spDynamicShadowMap)
        {
            BSShaderManager::pTextureManager->ReturnFrustumShadowTexture(spDynamicShadowMap);
            spDynamicShadowMap = 0;
        }
        return;
    }
    if (!spDynamicShadowMap)
    {
        BSRenderedTexture* pTexture = BSShaderManager::pTextureManager->BorrowFrustumShadowTexture();
        if (!pTexture)
        {
            GetLight()->m_uFlags |= 1;
            return;
        }
        SetDynamicShadowMap(pTexture);
    }

    NiTransform kLight = spLight->GetWorldTransform();
    NiPoint3 kDir = ((NiAVObject*)(NiRefObject*)spShadowScene)->GetWorldBound().m_kCenter - kLight.m_Translate;
    kDir.Unitize();
    NiPoint3 kUp = -NiPoint3::UNIT_Z;
    NiPoint3 kRight = kDir.UnitCross(kUp);
    if (kRight.x < 0.01 && kRight.x > -0.01 && kRight.y < 0.01 && kRight.y > -0.01 && kRight.z < 0.01
        && kRight.z > -0.01)
        kUp = NiPoint3::UNIT_X;
    kUp = kDir.UnitCross(kRight);
    kRight = -kRight;

    NiFrustum kFrustum(false);
    kFrustum.m_bOrtho = false;
    float fRadius = ((NiAVObject*)(NiRefObject*)spShadowScene)->GetWorldBound().m_fRadius;
    NiPoint3 kDelta = spLight->GetWorldTranslate() - ((NiAVObject*)(NiRefObject*)spShadowScene)->GetWorldBound().m_kCenter;
    float fDist = kDelta.Length();
    float fAngle = fRadius / fDist * 110.0;
    fSpotlightFOV = fAngle;
    fAngle = fAngle * 0.5 * 0.017453279346227646;
    float fTan = tan(fAngle);
    kFrustum.m_fLeft = -fTan;
    kFrustum.m_fRight = fTan;
    kFrustum.m_fTop = fTan;
    kFrustum.m_fBottom = -fTan;
    kFrustum.m_fNear = 1.0f;
    kFrustum.m_fFar = spLight->GetSpecularColor().r;
    NiRenderer* pRenderer = BSShaderManager::pRenderer;
    NiRect<float> kPort(0.0f, 1.0f, 1.0f, 0.0f);

    NiPoint3 kPos;
    D3DXMATRIXA16 kView;
    D3DXMATRIXA16 kProj;
    if (bCastShadow && BSShaderManager::GetShadows())
    {
        NiPointer<BSShaderAccumulator> spAccum(BSShaderManager::GetAccumulator());
        NiPointer<NiAccumulator> spOldAccum(pRenderer->GetSorter());
        pRenderer->SetAccumulator(spAccum);
        if (!spShadowCamera)
            spShadowCamera = new NiCamera;
        spShadowCamera->SetTranslate(kLight.m_Translate);
        spShadowCamera->Update(0.0f, true);
        kPos = ((NiAVObject*)(NiRefObject*)spShadowScene)->GetWorldBound().m_kCenter;
        BSBound* pBound = (BSBound*)((NiAVObject*)(NiRefObject*)spShadowScene)->GetExtraData(BSBound::pTag);
        NiPoint3 kDim = pBound->GetExtents();
        if (kDim.z > kDim.x + kDim.y)
            kPos += NiPoint3::UNIT_Z * 10.0;
        spShadowCamera->LookAtWorldPoint(kPos, kUp);
        spShadowCamera->SetViewFrustum(kFrustum);
        spShadowCamera->SetViewPort(kPort);
        spShadowCamera->Update(0.0f, true);
        kRight = spShadowCamera->GetWorldRightVector();
        kUp = spShadowCamera->GetWorldUpVector();
        kDir = spShadowCamera->GetWorldDirection();
        float fNear = kFrustum.m_fNear;
        float fFar = kFrustum.m_fFar;
        spShadowCamera->FitNearAndFarToBound(((NiAVObject*)(NiRefObject*)spShadowScene)->GetWorldBound());
        kFrustum = spShadowCamera->GetViewFrustum();
        kFrustum.m_fFar += 400.0;
        ((NiFrustumPlanes*)kShadowCameraPlanes)->Set(kFrustum, spShadowCamera->GetWorldTransform());
        kFrustum.m_fNear = fNear;
        kFrustum.m_fFar = fFar;
        spShadowCamera->SetViewFrustum(kFrustum);

        NiColorA kSaved = NiColorA::BLACK;
        NiRenderer::GetRenderer()->GetBackgroundColor(kSaved);
        NiColorA kWhite(1.0f, 1.0f, 1.0f, 1.0f);
        NiRenderer::GetRenderer()->SetBackgroundColor(kWhite);
        BSRenderedTexture::StartOffscreen(7, spDynamicShadowMap->GetRenderTargetGroup());
        NiRenderer::GetRenderer()->SetBackgroundColor(kSaved);
        pRenderer->SetCameraData(kLight.m_Translate, kDir, kUp, kRight, kFrustum, *(const NiRect<float>*)&kPort);
        spAccum->StartAccumulating(spShadowCamera);
        spAccum->m_bClearZEnabled = true;
        NiCullingProcess kCuller(0);
        kCuller.SetCamera(spShadowCamera);
        kCuller.SetFrustum(kFrustum);
        kCuller.m_kPlanes.DisableAllPlanes();
        NiDrawScene(spShadowCamera, (NiAVObject*)(NiRefObject*)spShadowScene, kCuller, 0);
        ((BSShaderAccumulator*)spAccum)->bDrawOnFinish = true;
        spAccum->FinishAccumulating();
        pRenderer->SetCameraData(NiPoint3::ZERO, kDir, kUp, kRight, kFrustum, *(const NiRect<float>*)&kPort);
        kView = *(D3DXMATRIX*)&((NiD3DRenderer*)pRenderer)->m_kD3DView;
        kProj = *(D3DXMATRIX*)&((NiD3DRenderer*)pRenderer)->m_kD3DProj;
        BSRenderedTexture::StopOffscreen();
        pRenderer->SetAccumulator(spOldAccum);
        if (spAccum->GetRefCount() < 2)
            spAccum->IncRefCount();
        if (bShowDebugTexture)
            SetDebugTextureToRender(spDynamicShadowMap->GetTexture());
        bClipSpacePlanesReady = 0;
    }
    else
    {
        kPos = NiPoint3::ZERO;
        kView._11 = kRight.x;
        kView._12 = kUp.x;
        kView._13 = kDir.x;
        kView._14 = 0.0f;
        kView._21 = kRight.y;
        kView._22 = kUp.y;
        kView._23 = kDir.y;
        kView._24 = 0.0f;
        kView._31 = kRight.z;
        kView._32 = kUp.z;
        kView._33 = kDir.z;
        kView._34 = 0.0f;
        float fDot = kRight.x * kPos.x + kRight.y * kPos.y + kRight.z * kPos.z;
        kView._41 = -fDot;
        fDot = kUp.x * kPos.x + kUp.y * kPos.y + kUp.z * kPos.z;
        kView._42 = -fDot;
        fDot = kDir.x * kPos.x + kDir.y * kPos.y + kDir.z * kPos.z;
        kView._43 = -fDot;
        kView._44 = 1.0f;
        float fWidth = kFrustum.m_fRight - kFrustum.m_fLeft;
        float fHeight = kFrustum.m_fTop - kFrustum.m_fBottom;
        float fInvDepth = 1.0f / (kFrustum.m_fFar - kFrustum.m_fNear);
        kProj._11 = 2.0 / fWidth;
        kProj._12 = 0.0f;
        kProj._13 = 0.0f;
        kProj._14 = 0.0f;
        kProj._21 = 0.0f;
        kProj._22 = 2.0 / fHeight;
        kProj._23 = 0.0f;
        kProj._24 = 0.0f;
        float fSum = kFrustum.m_fLeft + kFrustum.m_fRight;
        kProj._31 = -fSum / fWidth;
        fSum = kFrustum.m_fTop + kFrustum.m_fBottom;
        kProj._32 = -fSum / fHeight;
        kProj._33 = fInvDepth * kFrustum.m_fFar;
        kProj._34 = 1.0f;
        kProj._41 = 0.0f;
        kProj._42 = 0.0f;
        kProj._43 = -(kFrustum.m_fNear * kFrustum.m_fFar * fInvDepth);
        kProj._44 = 0.0f;
    }

    D3DXMATRIX* pView = (D3DXMATRIX*)kShadowView;
    *pView = kView;
    float fDot = kRight.x * kLight.m_Translate.x + kRight.y * kLight.m_Translate.y + kRight.z * kLight.m_Translate.z;
    pView->_41 = -fDot;
    D3DXMATRIX* pProj = (D3DXMATRIX*)kShadowProj;
    *pProj = kProj;
    fDot = kUp.x * kLight.m_Translate.x + kUp.y * kLight.m_Translate.y + kUp.z * kLight.m_Translate.z;
    pView->_42 = -fDot;
    fDot = kDir.x * kLight.m_Translate.x + kDir.y * kLight.m_Translate.y + kDir.z * kLight.m_Translate.z;
    pView->_43 = -fDot;
    D3DXMatrixMultiply(&kProj, pView, pProj);
    *(D3DXMATRIX*)kViewProjection = kProj;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline BSShaderProperty* GetLitShaderProperty(BSShaderProperty* apProp)
{
    int iIn = (SInt32)apProp->GetShaderPropertyType() >= 1 && (SInt32)apProp->GetShaderPropertyType() <= 10;
    return iIn ? apProp : 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007D59C0 XB1.2.1 ? PC1.2 0x007E4A50 PC1.1 0x0086AC40 PC1.0 0x0086AA70 XB1.0 ?.
void ShadowSceneLight::RenderDepthMap(BSCubeMapCamera* apCamera, NiCullingProcess* apCuller)
{
    if (bCubeShadowMap)
        RenderCubeDepthMap(apCamera, apCuller);
    else
        RenderFrustumDepthMap(apCuller);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007D5320 XB1.2.1 0x826ED6C0 PC1.2 0x007E4320 PC1.1 0x0086A590 PC1.0 0x0086A330 XB1.0 ?.
void ShadowSceneLight::ClearRenderPasses()
{
    for (NiTListItem<NiAVObject*>* pNode = (NiTListItem<NiAVObject*>*)kGeomListFence; pNode; )
    {
        NiAVObject** ppObject = &pNode->m_element;
        pNode = pNode->m_pkNext;
        NiAVObject* pObject = *ppObject;
        if (pObject)
        {
            BSShaderProperty* pLit = 0;
            BSShaderProperty* pRaw = (BSShaderProperty*)pObject->GetProperty(NiProperty::SHADE);
            if (pRaw)
                pLit = GetLitShaderProperty(pRaw);
            if (pLit)
                pLit->iLastRenderPassState = 0;
        }
    }
    kGeomListFence = 0;
}

// NiTListBase::Remove instantiation for the geometry list.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x007C17D0 XB1.2.1 0x826E02E0 PC1.2 0x007D5590 PC1.1 0x0086A600 PC1.0 0x0086A470 XB1.0 ?.
// FUNCTION PC1.2.1 0x007D1FD0 XB1.2.1 ? PC1.2 0x007CFF10 PC1.1 0x0086C2C0 PC1.0 0x0086C0F0 XB1.0 ?.
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (kPos -> pos; kPos -> pos; kPos -> pos).
// FUNCTION PC1.2.1 0x007D5F80 XB1.2.1 0x826F0B68 PC1.2 F0x007D5F50 PC1.1 0x0086B1D0 PC1.0 0x0086B000 XB1.0 ?.
template <>
NiPointer<NiTriBasedGeom> NiTPointerListBase<NiTPointerAllocator<UInt32>, NiPointer<NiTriBasedGeom> >::Remove(
    const NiPointer<NiTriBasedGeom>& element)
{
    NiTListIterator pos = FindPos(element);
    return pos ? RemovePos(pos) : element;
}

// Returns whether the view frusta of two cameras overlap.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D34C0 XB1.2.1 0x826EEC10 PC1.2 0x007E24C0 PC1.1 0x008688A0 PC1.0 0x008686C0 XB1.0 ?.
bool ShadowSceneLight::FrustumFrustumIntersection(const NiCamera* apCamera1, const NiCamera* apCamera2)
{
    NiPoint3 akFrustPoints1[5];
    NiPoint3 akFrustPoints2[5];
    UInt8 aaucEdges[8][2];
    aaucEdges[0][0] = 0; aaucEdges[0][1] = 1;
    aaucEdges[1][0] = 0; aaucEdges[1][1] = 2;
    aaucEdges[2][0] = 0; aaucEdges[2][1] = 3;
    aaucEdges[3][0] = 0; aaucEdges[3][1] = 4;
    aaucEdges[4][0] = 1; aaucEdges[4][1] = 2;
    aaucEdges[5][0] = 1; aaucEdges[5][1] = 3;
    aaucEdges[6][0] = 2; aaucEdges[6][1] = 4;
    aaucEdges[7][0] = 3; aaucEdges[7][1] = 4;
    NiPoint3 kDir;
    NiPoint3 kUp;
    NiPoint3 kRight;
    NiPoint3 kPos;
    float fFar = 0.0f;
    NiFrustumPlanes kPlanes1;
    NiFrustumPlanes kPlanes2;
    kPos = apCamera1->GetWorldTranslate();
    kDir = apCamera1->GetWorldDirection();
    kUp = apCamera1->GetWorldUpVector() * apCamera1->GetViewFrustum().m_fTop;
    kRight = apCamera1->GetWorldRightVector() * apCamera1->GetViewFrustum().m_fRight;
    fFar = apCamera1->GetViewFrustum().m_fFar;
    akFrustPoints1[0] = kPos;
    akFrustPoints1[1] = kPos + kDir * fFar + kUp * fFar + kRight * fFar;
    akFrustPoints1[2] = kPos + kDir * fFar + kUp * fFar - kRight * fFar;
    akFrustPoints1[3] = kPos + kDir * fFar - kUp * fFar + kRight * fFar;
    akFrustPoints1[4] = kPos + kDir * fFar - kUp * fFar - kRight * fFar;
    kPos = apCamera2->GetWorldTranslate();
    kDir = apCamera2->GetWorldDirection();
    kUp = apCamera2->GetWorldUpVector() * apCamera2->GetViewFrustum().m_fTop;
    kRight = apCamera2->GetWorldRightVector() * apCamera2->GetViewFrustum().m_fRight;
    fFar = apCamera2->GetViewFrustum().m_fFar;
    akFrustPoints2[0] = kPos;
    akFrustPoints2[1] = kPos + kDir * fFar + kUp * fFar + kRight * fFar;
    akFrustPoints2[2] = kPos + kDir * fFar + kUp * fFar - kRight * fFar;
    akFrustPoints2[3] = kPos + kDir * fFar - kUp * fFar + kRight * fFar;
    akFrustPoints2[4] = kPos + kDir * fFar - kUp * fFar - kRight * fFar;
    NiCullingProcess kcullproc(0);
    kcullproc.SetCamera(apCamera1);
    kcullproc.SetFrustum(apCamera1->GetViewFrustum());
    kPlanes1 = kcullproc.GetFrustumPlanes();
    kcullproc.SetCamera(apCamera2);
    kcullproc.SetFrustum(apCamera2->GetViewFrustum());
    kPlanes2 = kcullproc.GetFrustumPlanes();
    NiFrustumPlanes kPlanes;
    NiPoint3* pkPoints = 0;
    for (SInt32 i = 0; i < 2; i++)
    {
        switch (i)
        {
        case 0:
            pkPoints = akFrustPoints1;
            kPlanes = kPlanes2;
            break;
        case 1:
            pkPoints = akFrustPoints2;
            kPlanes = kPlanes1;
            break;
        }
        for (SInt32 j = 0; j < 5; j++)
        {
            bool bInside = true;
            for (SInt32 k = 0; k < 6; k++)
            {
                if (kPlanes.GetPlane(k).WhichSide(pkPoints[j]) != NiPlane::POSITIVE_SIDE)
                {
                    bInside = false;
                    break;
                }
            }
            if (bInside)
                return true;
        }
    }
    for (SInt32 i = 0; i < 2; i++)
    {
        switch (i)
        {
        case 0:
            pkPoints = akFrustPoints1;
            kPlanes = kPlanes2;
            break;
        case 1:
            pkPoints = akFrustPoints2;
            kPlanes = kPlanes1;
            break;
        }
        for (SInt32 j = 0; j < 8; j++)
        {
            NiPoint3 kP0 = pkPoints[aaucEdges[j][0]];
            NiPoint3 kP1 = pkPoints[aaucEdges[j][1]];
            for (SInt32 k = 0; k < 6; k++)
            {
                int iSide0 = kPlanes.GetPlane(k).WhichSide(kP0);
                int iSide1 = kPlanes.GetPlane(k).WhichSide(kP1);
                if (iSide0 != iSide1)
                {
                    NiPoint3 kIntersect = NiPoint3::ZERO;
                    float fT = 0.0f;
                    NiPoint3 kNormal = kPlanes.GetPlane(k).GetNormal();
                    fT = (kNormal * kPlanes.GetPlane(k).GetConstant() - kP0).Dot(kNormal) / (kP1 - kP0).Dot(kNormal);
                    kIntersect = kP0 + fT * (kP1 - kP0);
                    if (fT >= 0.0f && fT <= 1.0f)
                    {
                        bool bInside = true;
                        for (SInt32 l = 0; l < 6; l++)
                        {
                            if (l == k)
                                continue;
                            if (kPlanes.GetPlane(l).WhichSide(kIntersect) == NiPlane::NEGATIVE_SIDE)
                            {
                                bInside = false;
                                break;
                            }
                        }
                        if (bInside)
                            return true;
                    }
                }
                else if (iSide0 == NiPlane::NO_SIDE && iSide1 == NiPlane::NO_SIDE)
                    return true;
            }
        }
    }
    return false;
}

// FUNCTION PC1.2.1 0x007D53F0 XB1.2.1 ? PC1.2 0x007E4480 PC1.1 0x00867340 PC1.0 0x00866F50 XB1.0 ?.

// FUNCTION PC1.2.1 0x007D5450 XB1.2.1 ? PC1.2 0x007E44E0 PC1.1 F0x00867390 PC1.0 F0x00866FB0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007D5460 XB1.2.1 ? PC1.2 0x007E44F0 PC1.1 F0x00867340 PC1.0 F0x00866F50 XB1.0 ?.

class WadingWaterData;

// FUNCTION PC1.2.1 0x00499240 XB1.2.1 ? PC1.2 0x00499110 PC1.1 0x004921D0 PC1.0 0x00492500 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int>,WadingWaterData *>;

// FUNCTION PC1.2.1 0x00499250 XB1.2.1 0x821CD318 PC1.2 0x00499120 PC1.1 0x004921E0 PC1.0 0x00492510 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, WadingWaterData * >;

// FUNCTION PC1.2.1 0x007C59B0 XB1.2.1 ? PC1.2 0x007D43E0 PC1.1 0x008643E0 PC1.0 0x008642B0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007D6A40 XB1.2.1 0x826F1308 PC1.2 0x007E59F0 PC1.1 0x0086BC60 PC1.0 0x0086BA90 XB1.0 ?.
void ShadowSceneLight::RemoveUnusedGeom()
{
    NiTListItem<NiAVObject*>* pNode = (NiTListItem<NiAVObject*>*)kGeomListFence;
    while (pNode)
    {
        NiAVObject*& rData = pNode->m_element;
        pNode = pNode->m_pkNext;
        if (rData)
            RemoveTriGeom(rData);
    }
    kGeomListFence = 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D6940 XB1.2.1 0x826F11C0 PC1.2 0x007E58F0 PC1.1 0x0086BB70 PC1.0 0x0086B9A0 XB1.0 ?.
void ShadowSceneLight::RemoveTriGeom(NiAVObject* apTriGeom)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_LIGHTS);   // the render thread walks the lit geometry and their light lists
#endif
    NiAVObject* pObject = apTriGeom;
    BSShaderProperty* pProperty = (BSShaderProperty*)pObject->GetProperty(NiProperty::SHADE);
    if (pProperty)
    {
        int bMatch;
        if ((SInt32)pProperty->GetShaderPropertyType() >= 1 && (SInt32)pProperty->GetShaderPropertyType() <= 10)
            bMatch = 1;
        else
            bMatch = 0;
        BSShaderLightingProperty* pOwner = bMatch ? (BSShaderLightingProperty*)pProperty : 0;
        if (pOwner)
            pOwner->RemoveLight(this);
    }
    NiPointer<NiTriBasedGeom> spKey((NiTriBasedGeom*)apTriGeom);
    NiPointer<NiTriBasedGeom> spRemoved = lGeomList.Remove(spKey);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00499270 XB1.2.1 ? PC1.2 0x00499140 PC1.1 - PC1.0 - XB1.0 ?.
void WaterShader::SetWaterShaderReflectionTexture(NiTexture* apTexture)
{
    pReflectionTexture = apTexture;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004992C0 XB1.2.1 ? PC1.2 0x00499190 PC1.1 0x00492220 PC1.0 0x00492550 XB1.0 ?.
void WaterShader::SetWaterShaderNormalMapTexture(NiTexture* apTexture)
{
    pNormalMapTexture = apTexture;
}

// FUNCTION PC1.2.1 0x007C6AB0 XB1.2.1 ? PC1.2 0x007D56C0 PC1.1 F0x008643F0 PC1.0 F0x008642C0 XB1.0 ?.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D6900 XB1.2.1 0x826F1120 PC1.2 0x007E58B0 PC1.1 0x0086BB20 PC1.0 0x0086B950 XB1.0 ?.
void ShadowSceneLight::AddObject(NiAVObject* apAVObject)
{
    if (apAVObject)
    {
        NiNode* pnode = apAVObject->IsNode();
        if (pnode && !(apAVObject->GetFlags() & 1) && pnode->GetWorldBound().m_fRadius != 0.0f)
            ParseObjectAddRadius(pnode);
    }
}

// Empty memory-context hook.
// Name src: inferred.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
void SetWaterMemoryContext(UInt32 auiContext)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00499360 XB1.2.1 ? PC1.2 0x004991E0 PC1.1 0x004922C0 PC1.0 0x004925F0 XB1.0 ?.
void WaterShader::SetWaterShaderInteriorReflectionTexture(NiTexture* apTexture)
{
    pInteriorReflectionTexture = apTexture;
}

// FUNCTION PC1.2.1 0x004993B0 XB1.2.1 0x821C6FA0 PC1.2 0x00499230 PC1.1 0x00492310 PC1.0 0x00492640 XB1.0 ?.
WadingWaterData::~WadingWaterData()
{
    BaseProcess* pProcess;
    if (!bRemoveMe && pActor && (pProcess = pActor->GetCurrentAIProcess()) != 0 && !pProcess->GetProcessLevel())
    {
        HighProcess* process = (HighProcess*)pActor->GetCurrentAIProcess();
        process->pWadingWater = 0;
    }
    pWadingWaterGeometry = 0;
    spSimHeightMap = 0;
    spSimNormalMap = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007C8480 XB1.2.1 ? PC1.2 0x007D71A0 PC1.1 0x00870B00 PC1.0 0x008708F0 XB1.0 ?.
float BSShaderPPLightingProperty::GetRefractionPower()
{
    // Clamped with nested min/max macros, so the member is re-read.
    return ((0.0f > fRefractionPower ? 0.0f : fRefractionPower) < 10.0f ? (0.0f > fRefractionPower ? 0.0f : fRefractionPower) : 10.0f) / 10.0f;
}

#define BSMAX(a, b) (((a) > (b)) ? (a) : (b))
#define BSMIN(a, b) (((a) < (b)) ? (a) : (b))
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D2280 XB1.2.1 0x826EDE60 PC1.2 0x007E1280 PC1.1 0x00867610 PC1.0 0x00867430 XB1.0 ?.
void ShadowSceneLight::ComputeWeightedShadowLight(BSShaderLightingProperty* apLightingProperty, NiPoint3 aTargetCenter)
{
    // GLOBAL PC1.2.1 0x00B45CD0 XB1.2.1 ? PC1.2 0x00BA1850 PC1.1 0x00B69420 PC1.0 0x00B4F7A0 XB1.0 ?. Name src: inferred
    static float g_afLightBlendWeightCopy[0x28];
    // GLOBAL PC1.2.1 0x00B45C30 XB1.2.1 ? PC1.2 0x00BA17B0 PC1.1 0x00B69380 PC1.0 0x00B4F700 XB1.0 ?. Name src: inferred
    static float g_afLightBlendWeight[0x28];
    NiExtraData* pExtra = ((NiAVObject*)(NiRefObject*)spShadowScene)->GetExtraData(BSBound::pTag);
    NiPoint3 kCenter = ((NiAVObject*)(NiRefObject*)spShadowScene)->GetWorldTranslate() + ((BSBound*)pExtra)->GetCenter();
    NiPoint3 kextents = ((BSBound*)pExtra)->GetExtents();
    float fMax = max(kextents.x, kextents.y);
    float fRadius = max(fMax, kextents.z);

    ShadowSceneLight* pLight = 0;
    SInt32 iCount = 0;
    UInt32 uiIndex = 0;
    if (apLightingProperty)
    {
        pLight = apLightingProperty->GetFirstActiveLight();
        iCount = apLightingProperty->GetNumberofActiveLights();
    }
    else
    {
        pLight = BSShaderManager::GetShadowSceneNode(0)->GetLight((UInt16)0);
        while (pLight)
        {
            if (!pLight->bCastShadow)
                ++iCount;
            pLight = BSShaderManager::GetShadowSceneNode(0)->GetLight((UInt16)iCount);
        }
        uiIndex = 0;
        pLight = BSShaderManager::GetShadowSceneNode(0)->GetLight((UInt16)0);
    }
    if (iCount >= 0x28)
        iCount = 0x28;

    float fTotal = 0.0f;
    for (SInt32 i = 0; i < iCount; ++i)
    {
        if (pLight)
        {
            NiPoint3 kLightPos = ((NiLight*)pLight->GetLight())->GetWorldTranslate();
            float fWeight = BSMIN(1.0f, BSMAX(0.0f, 1.0f - ((kLightPos - kCenter).Length() - fRadius) / ((NiLight*)pLight->GetLight())->GetSpecularColor().r));
            g_afLightBlendWeightCopy[i] = fWeight;
            g_afLightBlendWeight[i] = fWeight;
            fTotal += fWeight;
        }
        if (apLightingProperty)
            pLight = apLightingProperty->GetNextActiveLight();
        else
            pLight = BSShaderManager::GetShadowSceneNode(0)->GetLight((UInt16)(++uiIndex));
    }

    float fBlended = 0.0f;
    NiPoint3 kDirection = NiPoint3::ZERO;
    NiColor kColor = NiColor::BLACK;
    if (apLightingProperty)
        pLight = apLightingProperty->GetFirstActiveLight();
    else
    {
        uiIndex = 0;
        pLight = BSShaderManager::GetShadowSceneNode(0)->GetLight((UInt16)0);
    }
    ShadowSceneLight* pSun = BSShaderManager::GetShadowSceneNode(0)->pSunLight;
    NiDirectionalLight* pdirlight = (NiDirectionalLight*)(NiLight*)pSun->GetLight();
    NiPoint3 kSunDirection = -pdirlight->GetWorldDirection();
    kSunDirection.Unitize();
    if (fTotal == 0.0f)
    {
        kDirection = kSunDirection;
        kColor = pdirlight->GetDiffuseColor();
    }
    else
    {
        for (SInt32 i = 0; i < iCount; ++i)
        {
            if (pLight)
            {
                float fNormal = g_afLightBlendWeight[i] / fTotal;
                if (fNormal > 0.0f)
                {
                    fBlended += (((NiLight*)pLight->GetLight())->GetSpecularColor().r * g_afLightBlendWeight[i]
                        + (1.0f - g_afLightBlendWeight[i]) * 1000.0) * fNormal;
                    NiPoint3 kToLight = ((NiLight*)pLight->GetLight())->GetWorldTranslate() - kCenter;
                    kToLight.Unitize();
                    kToLight = kToLight * g_afLightBlendWeight[i] + kSunDirection * (1.0f - g_afLightBlendWeight[i]);
                    kDirection += kToLight * fNormal;
                    NiColor kBlend = LightBlendScale(((NiLight*)pLight->GetLight())->GetDiffuseColor(), g_afLightBlendWeight[i])
                        + LightBlendScale(pdirlight->GetDiffuseColor(), 1.0f - g_afLightBlendWeight[i]);
                    kBlend *= fNormal;
                    kColor += kBlend;
                }
            }
            if (apLightingProperty)
                pLight = apLightingProperty->GetNextActiveLight();
            else
                pLight = BSShaderManager::GetShadowSceneNode(0)->GetLight((UInt16)(++uiIndex));
        }
    }
    kDirection.Unitize();
    kDirection.z = BSMAX(0.75, kDirection.z);
    kDirection.Unitize();

    float fScale = BSMIN(256.0, ((NiAVObject*)(NiRefObject*)spShadowScene)->GetWorldScale() * fRadius) * 2.5;
    ((NiAVObject*)(NiLight*)spLight)->m_kLocal.m_Translate = kDirection * fScale + kCenter;
    // The blended radius slot is reused for the scaled light distance.
    fBlended = fScale * 6.0;
    ((NiAVObject*)(NiLight*)spLight)->Update(0.0f, true);

    float fLuminance = kColor.r * 0.4 + kColor.g * 0.4 + kColor.b * 0.4;
    fLuminance = fLuminance < 0.8 ? 0.8 : (fLuminance > 1.0f ? 1.0f : fLuminance);
    NiLight* psunlight = spLight;
    psunlight->SetDiffuseColor(NiColor(fLuminance, fLuminance, fLuminance));
    psunlight->SetSpecularColor(NiColor(fBlended, 0.0f, 0.0f));
}
#undef BSMAX
#undef BSMIN
