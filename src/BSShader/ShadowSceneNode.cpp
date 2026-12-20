// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/shadowscenenode.cpp).
#include "OblivionVersion.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#include "BSHavok/bhkBlendController.h"
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/TallGrassShader.h"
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
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSwitchNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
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
#include "Oblivion/AI/PlayerCharacter.h"

// FUNCTION PC1.2.1 0x007C8240 XB1.2.1 0x826DCB80 PC1.2 0x007D6F30 PC1.1 0x0087F250 PC1.0 0x00880DC0 XB1.0 ?.

// INIT PC1.2.1 0x00A112A0 XB1.2.1 ? PC1.2 0x00A04870 PC1.1 0x009EE250 PC1.0 0x009DCC00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B43388 XB1.2.1 0x82A87A04 PC1.2 0x00B9EF08 PC1.1 0x00B69284 PC1.0 0x00B4F604 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(ShadowSceneNode, NiNode);

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C7560 XB1.2.1 0x826DB530 PC1.2 0x007D6250 PC1.1 0x008662E0 PC1.0 0x00865E80 XB1.0 ?.
void ShadowSceneNode::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    NiNode::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    apStrings->Add(NiGetViewerString("light count", (unsigned short)lLightList.GetSize()));
    UInt32 uiCount = lLightList.GetSize();
    int iShadowLights = 0;
    for (SInt32 i = 0; i < (UInt16)uiCount; i++)
    {
        UInt16 usIndex = (UInt16)i;
        ShadowSceneLight* pLight;
        if (usIndex >= uiCount)
        {
            pLight = 0;
        }
        else
        {
            NiTListIterator kPos = lLightList.GetHeadPos();
            pLight = lLightList.GetNext(kPos);
            for (SInt32 j = 0; j < usIndex; j++)
                pLight = lLightList.GetNext(kPos);
        }
        if (pLight->bCastShadow)
            iShadowLights++;
    }
    apStrings->Add(NiGetViewerString("shadow light count", iShadowLights));
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C7EF0 XB1.2.1 0x826DC778 PC1.2 0x007D6BE0 PC1.1 0x00866D40 PC1.0 0x00866D60 XB1.0 ?.
void ShadowSceneNode::FindAndCullLightRecurse(NiNode* apNode, bool abCull)
{
    UInt32 uiCount = apNode->GetChildCount();
    for (UInt32 i = 0; i < uiCount; ++i)
    {
        NiAVObject* pChild = apNode->GetAt(i);
        if (!pChild)
            continue;
        if (pChild->IsKindOf(&NiLight::ms_RTTI))
        {
            if (abCull)
                RemoveLight((NiLight*)pChild);
            else
                AddLight((NiLight*)pChild, true);
        }
        else if (pChild->IsNode())
        {
            FindAndCullLightRecurse((NiNode*)pChild, abCull);
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C6230 XB1.2.1 0x826DAAF8 PC1.2 0x007D4C80 PC1.1 0x00864E00 PC1.0 0x00864B50 XB1.0 ?.
ShadowSceneLight* ShadowSceneNode::GetLight(NiLight* apLight)
{
    NiTListIterator kPos = lLightList.GetHeadPos();
    while (kPos)
    {
        ShadowSceneLight* pEntry = lLightList.GetNext(kPos);
        if (pEntry && pEntry->GetLight() == (const NiLight*)apLight)
            return pEntry;
    }
    return 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C5F60 XB1.2.1 0x826DA790 PC1.2 0x007D49B0 PC1.1 0x00864B60 PC1.0 0x008648B0 XB1.0 ?.
void ShadowSceneNode::UpdateQueuedLight(ShadowSceneLight* apSSLight)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_LIGHTS);   // the render thread walks lLightList and the lit geometry lists
#endif
    if (apSSLight->bCastShadow)
        return;
    bool bCulled = apSSLight->GetLight()->GetBit(1);
    if (bCulled)
    {
        apSSLight->RemoveAllTriShapes();
        return;
    }
    apSSLight->InsertUnusedFence();
    for (UInt32 i = 0; i < GetChildCount(); ++i)
    {
        NiAVObject* pChild = GetAt(i);
        if (pChild)
        {
            NiNode* pNode = pChild->IsNode();
            if (pNode)
                apSSLight->AddObject(pNode);
        }
    }
    reinterpret_cast<ShadowSceneLight*>(apSSLight)->RemoveUnusedGeom();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C6020 XB1.2.1 0x826DA8C0 PC1.2 0x007D4A70 PC1.1 0x00864C20 PC1.0 0x00864970 XB1.0 ?.
void ShadowSceneNode::UpdateDynamicLight(ShadowSceneLight* apSSLight)
{
    if (apSSLight->bPointLight && apSSLight->bDynamicLight && !apSSLight->bCastShadow)
    {
        NiLight* pLight = apSSLight->GetLight();
        BLENDKEY kCached = *(BLENDKEY*)apSSLight->bPointPosition;
        const BLENDKEY* pWorld = (const BLENDKEY*)&pLight->GetWorldTranslate();
        if (kCached != *pWorld && apSSLight->usFrustumCull != 0xFF)
        {
            apSSLight->SetDynamicPosition(*(NiPoint3*)pWorld);
            UpdateQueuedLight(apSSLight);
        }
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C6100 XB1.2.1 0x826DA9A0 PC1.2 0x007D4B50 PC1.1 0x00864CF0 PC1.0 0x00864A40 XB1.0 ?.
bool ShadowSceneNode::UpdateQueuedObjectLighting(NiAVObject* apObject, ShadowSceneNode* apSceneNode)
{
    if (!apSceneNode)
    {
        BSShaderProperty* pRaw = (BSShaderProperty*)apObject->GetProperty(NiProperty::SHADE);
        if (!pRaw)
            return true;
        BSShaderProperty* pProperty = (pRaw->GetShaderPropertyType() != 0xFFFFFFFF) ? pRaw : 0;
        if (pProperty)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
            apSceneNode = BSShaderManager::GetShadowSceneNode(pProperty->ulFlags >> 28); // 1.0/1.1: no UInt8 narrowing
#else
            UInt8 ucIndex = pProperty->ulFlags >> 28;
            apSceneNode = BSShaderManager::GetShadowSceneNode(ucIndex);
#endif
        }
    }
    if (!apSceneNode->RemoveLightsFromGeom((NiTriBasedGeom*)apObject))
        return false;
    NiTListIterator kPos = apSceneNode->lLightList.GetHeadPos();
    while (kPos)
    {
        ShadowSceneLight* pEntry = apSceneNode->lLightList.GetNext(kPos);
        if (pEntry)
        {
            if (pEntry->BoundWithinLightRadius(apObject, pEntry->GetLight()))
                pEntry->AddTriGeom(apObject);
        }
    }
    return true;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C5D90 XB1.2.1 0x826DA508 PC1.2 0x007D47E0 PC1.1 0x008649A0 PC1.0 0x008646F0 XB1.0 ?.
void ShadowSceneNode::RemoveObjectRecurse(NiNode* apNode)
{
    for (UInt32 i = 0; i < apNode->GetArrayCount(); ++i)
    {
        NiAVObject* pChild = apNode->GetAt(i);
        if (!pChild)
            continue;
        if (pChild->IsTriBasedGeom())
        {
            BSShaderProperty* pShader = (BSShaderProperty*)pChild->GetProperty(NiProperty::SHADE);
            unsigned int bValid = pShader && (SInt32)pShader->GetShaderPropertyType() >= 1 && (SInt32)pShader->GetShaderPropertyType() <= 10;
            BSShaderProperty* pValid = bValid ? pShader : 0;
            if (pValid)
            {
                NiTListIterator kPos = lLightList.GetHeadPos();
                while (kPos)
                {
                    ShadowSceneLight* pscenelight = lLightList.GetNext(kPos);
                    if (pscenelight)
                        reinterpret_cast<ShadowSceneLight*>(pscenelight)->RemoveTriGeom(pChild);
                }
            }
        }
        else
        {
            NiNode* pNode = pChild->IsNode();
            if (pNode)
                RemoveObjectRecurse(pNode);
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C6570 XB1.2.1 0x826DADB0 PC1.2 0x007D4FC0 PC1.1 0x00865160 PC1.0 0x00864EB0 XB1.0 ?.
float ShadowSceneNode::GetLuminanceAtPoint(NiPoint3 apPoint, SInt32& inumberlights, float& afAmbientLum, float& afDirectionalLum, NiLight* apIgnore)
{
    float fSum = 0.0f;
    NiTListIterator kPos = lLightList.GetHeadPos();
    while (kPos)
    {
        ShadowSceneLight* pscenelight = lLightList.GetNext(kPos);
        if (pscenelight)
        {
            fSum += pscenelight->GetLuminanceAtPoint(apPoint, apIgnore);
            if (fSum > 0.0f)
                ++inumberlights;
        }
    }
    NiColor kAmbient = pSunLight->GetLight()->GetAmbientColor();
    afAmbientLum = max(kAmbient.r, max(kAmbient.g, kAmbient.b));
    NiColor kDiffuse = pSunLight->GetLight()->GetDiffuseColor();
    afDirectionalLum = max(kDiffuse.r, max(kDiffuse.g, kDiffuse.b));
    return fSum;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C58F0 XB1.2.1 ? PC1.2 0x007D4320 PC1.1 0x00864320 PC1.0 0x008641F0 XB1.0 ?.
template void NiTListBase<NiTPointerAllocator<unsigned int>, NiPointer<ShadowSceneLight> >::MoveToBefore(NiTListIterator, NiTListIterator);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C5950 XB1.2.1 ? PC1.2 0x007D4380 PC1.1 0x00864380 PC1.0 0x00864250 XB1.0 ?.
template void NiTListBase<NiTPointerAllocator<unsigned int>, NiPointer<ShadowSceneLight> >::MoveToAfter(NiTListIterator, NiTListIterator);

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C6DE0 XB1.2.1 0x826D9E60 PC1.2 0x007D59F0 PC1.1 0x00865AB0 PC1.0 0x00865770 XB1.0 ?.
void ShadowSceneNode::SortShadowLights(ShadowSceneLight* apPlayerShadow)
{
    if (!kShadowLightFadingInFence)
    {
        lShadowLightList.AddHead(kShadowLightFadingInFenceObject);
        kShadowLightFadingInFence = lShadowLightList.m_pkHead;
    }
    else
    {
        lShadowLightList.MoveToBefore(kShadowLightFadingInFence, lShadowLightList.m_pkHead);
    }
    if (!kShadowLightActiveFence)
    {
        lShadowLightList.AddHead(kShadowLightActiveFenceObject);
        kShadowLightActiveFence = lShadowLightList.m_pkHead;
    }
    else
    {
        lShadowLightList.MoveToBefore(kShadowLightActiveFence, lShadowLightList.m_pkHead);
    }
    if (!kShadowLightFadingInFence)
        return;
    NiTListItem<NiPointer<ShadowSceneLight> >* pNode = kShadowLightFadingInFence->m_pkNext;
    NiTListItem<NiPointer<ShadowSceneLight> >* pNext;
    while (pNode)
    {
        pNext = pNode->m_pkNext;
        ShadowSceneLight* pscenelight = pNode->m_element;
        if (pscenelight)
        {
            if (pscenelight->fShadowLODDimmerElapsed <= 0.1f && pscenelight->fShadowFadeElapsed < BSShaderManager::fShadowFadeTime)
            {
                lShadowLightList.MoveToBefore(pNode, kShadowLightActiveFence);
            }
            else
            {
                bool bMove = false;
                if (!(pscenelight->GetLight()->m_uFlags & 1) && (!(pscenelight->fShadowLODDimmerElapsed >= 0.9f) || !(pscenelight->fShadowFadeElapsed < BSShaderManager::fShadowFadeTime)))
                    bMove = true;
                if (bMove)
                {
                    if (pscenelight == apPlayerShadow)
                        lShadowLightList.MoveToAfter(pNode, kShadowLightActiveFence);
                    else
                        lShadowLightList.MoveToBefore(pNode, kShadowLightFadingInFence);
                }
            }
        }
        pNode = pNext;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C6310 XB1.2.1 0x826DAC10 PC1.2 0x007D4D60 PC1.1 0x00864EE0 PC1.0 0x00864C30 XB1.0 ?.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
bool ShadowSceneNode::UpdateWindowReflections(NiAVObject* apScene, NiCamera* apCamera)
{
    bool bWasSet = (apScene->m_uFlags & 1) ? true : false;
    apScene->m_uFlags &= ~1;
    NiPointer<BSCubeMapCamera>* pspCamera = &spCubeMapCamera;
    if (!*pspCamera)
        *pspCamera = new BSCubeMapCamera(3);
    (*pspCamera)->eCubeMapType = 3;
    (*pspCamera)->SetTranslate(apScene->GetWorldTransform().m_Translate);
    if (!pWindowReflectionEnvMap)
        pWindowReflectionEnvMap = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_ENVMAP_WINDOWS);
    (*pspCamera)->spRenderedCubeMap = GetWindowReflectionEnvMap();
    (*pspCamera)->spCubeMapScene = apScene;
    SInt32 iFace = iCurrentCubeMapFace;
    (*pspCamera)->Click(iCurrentCubeMapFace);
    iCurrentCubeMapFace++;
    (*pspCamera)->spRenderedCubeMap = 0;
    if (bWasSet)
        apScene->m_uFlags |= 1;
    else
        apScene->m_uFlags &= ~1;
    if (iCurrentCubeMapFace < 6)
        return false;
    iCurrentCubeMapFace = 0;
    return true;
}
#else
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C6310 XB1.2.1 0x826DAC10 PC1.2 0x007D4D60 PC1.1 - PC1.0 - XB1.0 -.
bool ShadowSceneNode::UpdateWindowReflections(NiAVObject* apScene, NiCamera* apCamera, bool abFullUpdate)
{
    bool bWasSet = (apScene->m_uFlags & 1) ? true : false;
    apScene->m_uFlags &= ~1;
    NiPointer<BSCubeMapCamera>* pspCamera = &spCubeMapCamera;
    if (!*pspCamera)
        *pspCamera = new BSCubeMapCamera(3);
    (*pspCamera)->eCubeMapType = 3;
    (*pspCamera)->SetTranslate(apScene->GetWorldTransform().m_Translate);
    if (!pWindowReflectionEnvMap || abFullUpdate)
    {
        if (pWindowReflectionEnvMap)
            BSShaderManager::pTextureManager->ReturnRenderedTexture(pWindowReflectionEnvMap);
        pWindowReflectionEnvMap = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_ENVMAP_WINDOWS);
    }
    (*pspCamera)->spRenderedCubeMap = GetWindowReflectionEnvMap();
    (*pspCamera)->spCubeMapScene = apScene;
    SInt32 iFace;
    if (abFullUpdate)
        iFace = -1;
    else
        iFace = iCurrentCubeMapFace++;
    (*pspCamera)->Click(iFace);
    (*pspCamera)->spRenderedCubeMap = 0;
    if (bWasSet)
        apScene->m_uFlags |= 1;
    else
        apScene->m_uFlags &= ~1;
    if (iCurrentCubeMapFace < 6)
        return false;
    iCurrentCubeMapFace = 0;
    return true;
}
#endif

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C6770 XB1.2.1 0x826DAFF0 PC1.2 0x007D51C0 PC1.1 0x00865370 PC1.0 0x008650C0 XB1.0 ?.
void ShadowSceneNode::UpdateDynamicShadows(NiCullingProcess& arCuller)
{
    BSShaderManager::GetAccumulator();
    if (BSShaderAccumulator::bFreezeGeometryBatch)
        return;
    NiPointer<BSCubeMapCamera>* pspCamera = &spCubeMapCamera;
    if (!*pspCamera)
        *pspCamera = new BSCubeMapCamera(0);
    (*pspCamera)->eCubeMapType = 0;
    UInt16 usOldMode = (UInt16)BSShaderManager::usRenderMode;
    BSShaderManager::SetRenderMode(5);
    if (lShadowLightList.m_uiCount)
    {
        NiTListIterator kPos = lShadowLightList.GetHeadPos();
        while (kPos)
        {
            ShadowSceneLight* pLight = lShadowLightList.GetNext(kPos);
            bool bValid = (pLight && pLight->GetLight() != 0) ? true : false;
            if (bValid)
            {
                bool bActive = !(pLight->GetLight()->m_uFlags & 1);
                if (bActive)
                {
                    pLight->GetLight()->Update(0.0f, true);
                    if (pLight->usFrustumCull != 0xFF)
                    {
                        BSShaderManager::pShadowMapLight = pLight;
                        pLight->RenderDepthMap(*pspCamera, &arCuller);
                    }
                }
                else
                {
                    pLight->RemoveAllTriShapes();
                }
            }
        }
        BSShaderManager::pShadowMapLight = 0;
    }
    (*pspCamera)->spRenderedCubeMap = 0;
    BSShaderManager::SetRenderMode(usOldMode);
}

// FUNCTION PC1.2.1 0x007C7340 XB1.2.1 0x826DB3F0 PC1.2 0x007D6030 PC1.1 0x008660D0 PC1.0 0x00865C70 XB1.0 ?.
ShadowSceneNode::ShadowSceneNode() : NiNode(0)
{
    SetName("shadow scene node");
    lLightList.RemoveAll();
    lShadowLightList.RemoveAll();
    pSunLight = 0;
    pWindowReflectionEnvMap = 0;
    spDebugVisLines = 0;
    usFrameLines = 0xFFFF;
    iCurrentCubeMapFace = 0;
    bDisableLightUpdate = 0;
    kShadowLightActiveFenceObject = new ShadowSceneLight();
    kShadowLightFadingInFenceObject = new ShadowSceneLight();
    kShadowLightActiveFence = 0;
    kShadowLightFadingInFence = 0;
}

// FUNCTION PC1.2.1 0x007C8000 XB1.2.1 0x826DC8F0 PC1.2 0x007D6CF0 PC1.1 0x00866E50 PC1.0 0x008664C0 XB1.0 ?.
ShadowSceneNode::~ShadowSceneNode()
{
    if (BSShaderManager::GetShadowSceneNode(cSceneGraphIndex) == this)
        BSShaderAccumulator::SetShadowSceneNode(cSceneGraphIndex, 0);
    RemoveAllLights();
    kShadowLightActiveFenceObject = 0;
    kShadowLightFadingInFenceObject = 0;
    delete pSunLight;
    if (pWindowReflectionEnvMap)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(pWindowReflectionEnvMap);
    pWindowReflectionEnvMap = 0;
    spDebugVisLines = 0;
}

// NiTListBase::Remove instantiation for the light lists.
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (kPos -> pos; kPos -> pos; kPos -> pos).
// FUNCTION PC1.2.1 F0x007D5F80 XB1.2.1 ? PC1.2 0x007D5F50 PC1.1 0x00866000 PC1.0 0x00866160 XB1.0 ?.
template <>
NiPointer<ShadowSceneLight> NiTPointerListBase<NiTPointerAllocator<UInt32>, NiPointer<ShadowSceneLight> >::Remove(
    const NiPointer<ShadowSceneLight>& element)
{
    NiTListIterator pos = FindPos(element);
    return pos ? RemovePos(pos) : element;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C77C0 XB1.2.1 0x826DBEE0 PC1.2 0x007D64B0 PC1.1 0x00866530 PC1.0 0x00866310 XB1.0 ?.
void ShadowSceneNode::RemoveLight(ShadowSceneLight* apLight)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_LIGHTS);   // the render thread walks lLightList and the lit geometry lists
#endif
    if (apLight)
    {
        NiPointer<ShadowSceneLight> spKey(apLight);
        NiPointer<ShadowSceneLight> spRemoved = lLightList.Remove(spKey);
    }
}

// Re-sorts the light entries by their priority for the given camera.
// Name src: EXE. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x007C1740 XB1.2.1 ? PC1.2 F0x004A0300 PC1.1 0x00864460 PC1.0 0x00865300 XB1.0 ?.
// FUNCTION PC1.2.1 F0x007D1FD0 XB1.2.1 ? PC1.2 F0x007CFF10 PC1.1 0x00864520 PC1.0 0x008653C0 XB1.0 ?.
// FUNCTION PC1.2.1 F0x007C17D0 XB1.2.1 ? PC1.2 F0x007D5590 PC1.1 0x00865640 PC1.0 0x00865B50 XB1.0 ?.
// FUNCTION PC1.2.1 0x007C71B0 XB1.2.1 0x826DBAE0 PC1.2 0x007D5DC0 PC1.1 0x00865E90 PC1.0 0x00865FF0 XB1.0 ?.
void ShadowSceneNode::ReorderLightPriority(NiCamera* apCamera)
{
    NiTListIterator kPos = lLightList.GetHeadPos();
    pSunLight->GetLuminanceToBound(apCamera);
    while (kPos)
    {
        NiTListIterator kCurrent = kPos;
        ShadowSceneLight* pscenelight = lLightList.GetNext(kPos);
        float fPriority = pscenelight->GetLuminanceToBound(apCamera);
        NiPointer<ShadowSceneLight> spOther;
        NiTListIterator kSearch = lLightList.GetHeadPos();
        while (kSearch != kCurrent)
        {
            NiTListIterator kFound = kSearch;
            spOther = lLightList.GetNext(kSearch);
            if (spOther->GetLODDimmer() < fPriority)
            {
                lLightList.RemovePos(kFound);
                lLightList.InsertBefore((NiTListItem<NiPointer<ShadowSceneLight> >*)kFound, spOther);
                break;
            }
        }
    }
}

// GLOBAL PC1.2.1 0x00B2D18C XB1.2.1 ? PC1.2 0x00B2801C PC1.1 0x00AE7778 PC1.0 0x00AD2168 XB1.0 ?. Name src: inferred
SInt32 g_iShadowSceneSavedFlags = -1;
// GLOBAL PC1.2.1 0x00B46064 XB1.2.1 ? PC1.2 0x00BA1BE4 PC1.1 0x00B6C050 PC1.0 0x00B52970 XB1.0 ?. Name src: inferred
float g_afGrassWindMagnitude[2];
// GLOBAL PC1.2.1 0x00B2C670 XB1.2.1 ? PC1.2 0x00B27500 PC1.1 0x00AE7590 PC1.0 0x00AD1F78 XB1.0 ?. Name src: inferred
float g_fShadowSceneFogScale = 0.2f;

// Culls the scene lights against the camera and renders the shadow passes.
// Fog vertex shader constants ("FogParam": end, end - start; "FogColor").

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x007C78D0 XB1.2.1 0x826DC048 PC1.2 0x007D65C0 PC1.1 0x00866630 PC1.0 0x00866700 XB1.0 ?.
void ShadowSceneNode::OnVisible(NiCullingProcess& arCuller)
{
    NiCamera* pCamera = const_cast<NiCamera*>(arCuller.GetCamera());
    if (!bDisableLightUpdate)
    {
        for (NiTListIterator kPos = lLightList.GetHeadPos(); kPos; )
        {
            ShadowSceneLight* pEntry = lLightList.GetNext(kPos);
            if (!pEntry)
                continue;
            NiLight* pLight = pEntry->GetLight();
            if (pLight && pLight->GetRefCount() != 1)
            {
                if (pEntry->bDynamicLight)
                    UpdateDynamicLight(pEntry);
                if (pEntry->bCastShadow && BSShaderManager::GetShadows())
                    continue;
                pEntry->TestFrustumCull(arCuller);
            }
            else
                RemoveLight(pEntry);
        }
        ReorderLightPriority(pCamera);
    }
    g_cSceneGraph = cSceneGraphIndex;
    if ((NiCamera*)g_spShadowSceneCamera != (NiCamera*)pCamera)
        g_spShadowSceneCamera = (NiCamera*)pCamera;
    if (BSShaderManager::eShaderLevel == 0)
    {
        NiAlphaAccumulator* pAccumulator = new NiAlphaAccumulator();
        NiAccumulator* pOld = NiRenderer::GetRenderer()->GetSorter();
        NiRenderer::GetRenderer()->SetSorter(pAccumulator);
        pAccumulator->StartAccumulating((NiCamera*)pCamera);
        NiNode::OnVisible(arCuller);
        pAccumulator->FinishAccumulating();
        NiRenderer::GetRenderer()->SetSorter(pOld);
        return;
    }
    if (BSShaderManager::bLiteBrite == 1)
    {
        if (g_iShadowSceneSavedFlags == -1)
            g_iShadowSceneSavedFlags = BSShaderManager::iEnabledPasses;
        BSShaderManager::iEnabledPasses = 4;
    }
    else if (g_iShadowSceneSavedFlags != -1)
    {
        BSShaderManager::iEnabledPasses = g_iShadowSceneSavedFlags;
        g_iShadowSceneSavedFlags = -1;
    }
    NiPoint3 kPosition = pCamera->GetWorldTranslate();
    SetLightColorSlot(0x1C, NiColorA(kPosition.x, kPosition.y, kPosition.z, 0.0f));
    NiPoint3 kDir = ((NiCamera*)pCamera)->GetWorldDirection();
    SetLightColorSlot(0x1D, NiColorA(kDir.x, kDir.y, kDir.z, 0.0f));
    NiPoint3 kRight = ((NiCamera*)pCamera)->GetWorldRightVector();
    SetLightColorSlot(0x1E, NiColorA(kRight.x, kRight.y, kRight.z, 0.0f));
    BSFogProperty* pFog = (BSFogProperty*)GetProperty(NiProperty::FOG);
    if (pFog)
    {
        float fStart = pFog->Start;
        float fEnd = pFog->End;
        NiColor kColor = pFog->GetFogColor();
        float fDiff = fEnd - fStart;
        BSShaderLightingProperty::pShaderLightConstants[26] = NiColorA(fEnd, fDiff, 0.0f, 0.0f);
        BSShaderLightingProperty::pShaderLightConstants[27] = NiColorA(kColor.r, kColor.g, kColor.b, 0.0f);
    }
    TallGrassShader::pGroupedVertexConstants[4].b = g_afGrassWindMagnitude[0] + (g_afGrassWindMagnitude[1] - g_afGrassWindMagnitude[0]) * g_fShadowSceneFogScale;
    NiPointer<BSShaderAccumulator> pshaderAccum = BSShaderManager::GetAccumulator();
    if (pshaderAccum->GetRefCount() == 1)
        pshaderAccum->IncRefCount();
    BSShaderAccumulator* pAccumulator = pshaderAccum;
    NiPointer<NiAccumulator> spOld = NiRenderer::GetRenderer()->GetSorter();
    NiRenderer::GetRenderer()->SetSorter(pAccumulator);
    pAccumulator->StartAccumulating((NiCamera*)pCamera);
    pAccumulator->m_bClearZEnabled = true;
    NiNode::OnVisible(arCuller);
    pshaderAccum->bDrawOnFinish = true;
#ifdef VIBLIVION
    // The scene is culled: main can go on to the next frame.
    if (g_bRtSceneCull)
    {
        g_bRtSceneCull = false;
        RenderThreadRelease();
    }
#endif
    pAccumulator->FinishAccumulating();
    NiRenderer::GetRenderer()->SetSorter(spOld);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C7E50 XB1.2.1 0x826DC680 PC1.2 0x007D6B40 PC1.1 0x00866C90 PC1.0 0x008663C0 XB1.0 ?.
void ShadowSceneNode::RemoveAllLights()
{
    NiTListIterator kPos = lLightList.GetHeadPos();
    while (kPos)
    {
        ShadowSceneLight* pscenelight = lLightList.GetNext(kPos);
        if (pscenelight)
            RemoveLight(pscenelight);
    }
    lLightList.RemoveAll();
    lShadowLightList.RemoveAll();
    kShadowLightActiveFence = 0;
    kShadowLightFadingInFence = 0;
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    // 1.0 leaves the shadow lights in place.
    RemoveAllShadowLights();
#endif
}

// INIT PC1.2.1 0x00A112C0 XB1.2.1 ? PC1.2 0x00A04890 PC1.1 0x009EE270 PC1.0 0x009DCC20 XB1.0 ?.
// DEST PC1.2.1 0x00A275A0 XB1.2.1 ? PC1.2 0x00A26C40 PC1.1 0x009FB000 PC1.0 0x009E9990 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B43400 XB1.2.1 ? PC1.2 0x00B9EF80 PC1.1 0x00B69300 PC1.0 0x00B4F680 XB1.0 ?. Name src: OR PDB
NiCriticalSection ShadowSceneNode::SSNCrit;

// Name src: inferred.
// FUNCTION PC1.2.1 0x007C59E0 XB1.2.1 ? PC1.2 0x006BB3E0 PC1.1 0x006A2700 PC1.0 0x006A2570 XB1.0 ?.
NiAVObject* ShadowSceneNode::GetFrameLineChild()
{
    SInt32 iIndex = iFrameLineIndex;
    if (iIndex >= 0 && iIndex < m_kChildren.m_usSize)
        return m_kChildren.m_pBase[iIndex].m_pObject;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C5AB0 XB1.2.1 ? PC1.2 0x007D4500 PC1.1 0x008646A0 PC1.0 0x008643F0 XB1.0 ?.
ShadowSceneLight* ShadowSceneNode::GetFirstShadowLight()
{
    kShadowLightListIterator = lShadowLightList.GetHeadPos();
    if (!kShadowLightListIterator)
        return 0;
    ShadowSceneLight* pLight = lShadowLightList.GetNext(kShadowLightListIterator);
    while (kShadowLightListIterator && (!pLight || !pLight->GetLight()))
        pLight = lShadowLightList.GetNext(kShadowLightListIterator);
    return pLight;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C5B50 XB1.2.1 ? PC1.2 0x007D45A0 PC1.1 0x00864740 PC1.0 0x00864490 XB1.0 ?.
ShadowSceneLight* ShadowSceneNode::GetNextShadowLight()
{
    ShadowSceneLight* pLight = 0;
    if (kShadowLightListIterator)
    {
        pLight = lShadowLightList.GetNext(kShadowLightListIterator);
        while (kShadowLightListIterator && (!pLight || !pLight->GetLight()))
            pLight = lShadowLightList.GetNext(kShadowLightListIterator);
    }
    return pLight;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C5BE0 XB1.2.1 0x826DA330 PC1.2 0x007D4630 PC1.1 0x008647E0 PC1.0 0x00864530 XB1.0 ?.
void ShadowSceneNode::DisableAllShadowLights()
{
    NiTListIterator kPos = lShadowLightList.GetHeadPos();
    while (kPos)
    {
        ShadowSceneLight* pscenelight = lShadowLightList.GetNext(kPos);
        if (pscenelight && pscenelight->GetLight())
        {
            BSShaderManager::pTextureManager->ReturnFrustumShadowTexture(pscenelight->spDynamicShadowMap);
            pscenelight->spDynamicShadowMap = 0;
            pscenelight->GetLight()->SetBit(true, 1);
            reinterpret_cast<ShadowSceneLight*>(pscenelight)->ClearRenderPasses();
        }
    }
}

// GLOBAL PC1.2.1 0x00B43384 XB1.2.1 ? PC1.2 0x00B9EF04 PC1.1 0x00B69280 PC1.0 0x00B4F600 XB1.0 ?. Name src: OR PDB
#ifdef VIBLIVION  // keep SSNCrit enabled during save loads and exterior light streaming as well as interior loads
bool ShadowSceneNode::bEnableSSNCrit = true;
#else
bool ShadowSceneNode::bEnableSSNCrit;
#endif

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C5D00 XB1.2.1 0x826D9920 PC1.2 0x007D4750 PC1.1 0x00864900 PC1.0 0x00864650 XB1.0 ?.
void ShadowSceneNode::AddObject(NiAVObject* apObject)
{
    if (apObject && apObject->GetAppCulled() != true)
    {
        bool bLocked = false;
        if (ShadowSceneNode::bEnableSSNCrit)
        {
            ShadowSceneNode::SSNCrit.Lock();
            bLocked = true;
        }
        NiTListIterator kPos = lLightList.GetHeadPos();
        while (kPos)
        {
            ShadowSceneLight* pEntry = lLightList.GetNext(kPos);
            if (pEntry)
                pEntry->AddObject(apObject);
        }
        if (bLocked)
            ShadowSceneNode::SSNCrit.Unlock();
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C5E70 XB1.2.1 0x826DA628 PC1.2 0x007D48C0 PC1.1 0x00864A70 PC1.0 0x008647C0 XB1.0 ?.
void ShadowSceneNode::RemoveObject(NiAVObject* apObject)
{
    if (apObject)
    {
        NiNode* pnode = apObject->IsNode();
        if (pnode)
        {
            bool bLocked = false;
            if (ShadowSceneNode::bEnableSSNCrit)
            {
                ShadowSceneNode::SSNCrit.Lock();
                bLocked = true;
            }
            RemoveObjectRecurse(pnode);
            if (bLocked)
                ShadowSceneNode::SSNCrit.Unlock();
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C7EB0 XB1.2.1 0x826DC708 PC1.2 0x007D6BA0 PC1.1 0x00866CF0 PC1.0 0x00866470 XB1.0 ?.
void ShadowSceneNode::UpdateLighting(bool abForceFull, bool abAddLights)
{
    if (abForceFull)
    {
        NiTListIterator kPos = lLightList.GetHeadPos();
        while (kPos)
        {
            ShadowSceneLight* pscenelight = lLightList.GetNext(kPos);
            if (pscenelight)
                UpdateQueuedLight(pscenelight);
        }
        if (!abAddLights)
            RemoveAllLights();
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C7DC0 XB1.2.1 0x826DC590 PC1.2 0x007D6AB0 PC1.1 0x00866C00 PC1.0 0x00866CD0 XB1.0 ?.
void ShadowSceneNode::RemoveLight(NiLight* apLight)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_LIGHTS);   // the render thread walks lLightList and the lit geometry lists
#endif
    if (apLight)
    {
        NiTListIterator kPos = lLightList.GetHeadPos();
        while (kPos)
        {
            ShadowSceneLight* pEntry = lLightList.GetNext(kPos);
            if (pEntry)
            {
                bool bMatch = pEntry->GetLight() == apLight;
                if (bMatch)
                {
                    RemoveLight(pEntry);
                    return;
                }
            }
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C7F90 XB1.2.1 0x826DC850 PC1.2 0x007D6C80 PC1.1 0x00866DE0 PC1.0 0x00866E00 XB1.0 ?.
void ShadowSceneNode::FindAndCullLight(NiNode* apNode, bool abCull)
{
    if (apNode)
    {
        bool bLocked = false;
        if (ShadowSceneNode::bEnableSSNCrit)
        {
            ShadowSceneNode::SSNCrit.Lock();
            bLocked = true;
        }
        FindAndCullLightRecurse(apNode, abCull);
        if (bLocked)
            ShadowSceneNode::SSNCrit.Unlock();
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C7030 XB1.2.1 0x826DB890 PC1.2 0x007D5C40 PC1.1 0x00865D10 PC1.0 0x008659D0 XB1.0 ?.
void ShadowSceneNode::SetLightCastShadows(NiLight* apLight, bool abCastShadows)
{
    ShadowSceneLight* psslight = GetLight((NiLight*)apLight);
    if (psslight)
        psslight->SetCastShadow(abCastShadows);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C6FF0 XB1.2.1 0x826DB828 PC1.2 0x007D5C00 PC1.1 0x00865CD0 PC1.0 0x00865990 XB1.0 ?.
void ShadowSceneNode::UpdateLight(NiLight* apLight)
{
    ShadowSceneLight* pscenelight = GetLight(apLight);
    if (apLight->GetAppCulled())
        pscenelight->RemoveAllTriShapes();
    else if (pscenelight)
        UpdateQueuedLight(pscenelight);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C5850 XB1.2.1 0x826D9808 PC1.2 0x007D4280 PC1.1 0x00864290 PC1.0 0x00864160 XB1.0 ?.
void ShadowSceneNode::SetSunLight(NiDirectionalLight* apLight)
{
    if (pSunLight)
    {
        delete pSunLight;
        pSunLight = 0;
    }
    pSunLight = new ShadowSceneLight();
    pSunLight->SetLight(apLight);
}

// Adds a light to the scene or updates the shadow flag of its entry.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C6AE0 XB1.2.1 0x826DB6F8 PC1.2 0x007D56F0 PC1.1 0x008657C0 PC1.0 0x00865480 XB1.0 ?.
ShadowSceneLight* ShadowSceneNode::AddLight(NiLight* apLight, bool abDynamic)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_LIGHTS);   // the render thread walks lLightList and the lit geometry lists
#endif
    ShadowSceneLight* pEntry = GetLight(apLight);
    if (pEntry)
    {
        pEntry->bDynamicLight = abDynamic;
        UpdateQueuedLight(pEntry);
        return pEntry;
    }
    {
        pEntry = new ShadowSceneLight();
        pEntry->bDynamicLight = abDynamic;
        pEntry->SetLight(apLight);
        {
            NiPointer<ShadowSceneLight> spEntry = pEntry;
            ((NiTPointerList<NiPointer<ShadowSceneLight> >&)lLightList).AddTail(spEntry);
        }
        if (pEntry->bCastShadow)
        {
            BSRenderedTexture* pTexture;
            if (pEntry->GetCubeShadowMap())
            {
                pTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_SHADOWS_SHADOWMAP);
                pTexture->GetRenderTargetGroup()->AttachDepthStencilBuffer((NiDepthStencilBuffer*)BSShaderManager::pTextureManager->GetShadowDepthBuffer());
            }
            else
            {
                pTexture = BSShaderManager::pTextureManager->BorrowFrustumShadowTexture();
            }
            pEntry->SetDynamicShadowMap(pTexture);
        }
    }
    UpdateQueuedLight(pEntry);
    return pEntry;
}

// Removes the sorted entry that renders the given object.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C76D0 XB1.2.1 0x826DBDB0 PC1.2 0x007D63C0 PC1.1 0x00866450 PC1.0 0x00866230 XB1.0 ?.
void ShadowSceneNode::RemoveShadowLight(NiAVObject* apObject)
{
    NiTListIterator kPos = lShadowLightList.GetHeadPos();
    while (kPos)
    {
        ShadowSceneLight* pEntry = lShadowLightList.GetNext(kPos);
        if (pEntry && pEntry->spShadowScene.m_pObject == (NiRefObject*)apObject)
        {
            NiPointer<ShadowSceneLight> spEntry = pEntry;
            lShadowLightList.Remove(spEntry);
            return;
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C6C30 XB1.2.1 0x826D9C88 PC1.2 0x007D5840 PC1.1 0x00865900 PC1.0 0x008655C0 XB1.0 ?.
ShadowSceneLight* ShadowSceneNode::AddShadowLight(NiAVObject* apObject)
{
    ShadowSceneLight* pEntry = 0;
    NiTListIterator kPos = lShadowLightList.GetHeadPos();
    while (kPos)
    {
        ShadowSceneLight* pCandidate = lShadowLightList.GetNext(kPos);
        if (pCandidate && pCandidate->spShadowScene.m_pObject == (NiRefObject*)apObject)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            // 1.0/1.1: the found light is revived and returned inside the loop.
            pCandidate->GetLight()->SetAppCulled(false);
            pCandidate->SetFadeTarget(1.0f, false);
            return pCandidate;
#else
            pEntry = pCandidate;
            break;
#endif
        }
    }
    if (pEntry)
    {
        pEntry->GetLight()->SetAppCulled(false);
        pEntry->SetFadeTarget(1.0f, false);
    }
    else
    {
        pEntry = new ShadowSceneLight();
        pEntry->bDynamicLight = true;
        NiPointLight* pLight = new NiPointLight();
        pLight->SetAppCulled(false);
        pEntry->SetLight(pLight);
        pEntry->SetCastShadow(true);
        pEntry->bCubeShadowMap = false;
        pEntry->SetShadowScene(apObject);
        {
            NiPointer<ShadowSceneLight> spEntry = pEntry;
            ((NiTPointerList<NiPointer<ShadowSceneLight> >&)lShadowLightList).AddTail(spEntry);
        }
    }
    return pEntry;
}

// Tells whether a node can be lit by this scene.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C5750 XB1.2.1 0x826D99F0 PC1.2 0x007D4180 PC1.1 0x00864180 PC1.0 0x00864050 XB1.0 ?.
bool ShadowSceneNode::RemoveLightsFromGeom(NiTriBasedGeom* apGeom)
{
    bool bResult = true;
    BSShaderProperty* pShader = (BSShaderProperty*)apGeom->GetProperty(NiProperty::SHADE);
    if (pShader)
    {
        unsigned int bValid = (SInt32)pShader->GetShaderPropertyType() >= 1 && (SInt32)pShader->GetShaderPropertyType() <= 10;
        BSShaderLightingProperty* pLighting = bValid ? (BSShaderLightingProperty*)pShader : 0;
        if (pLighting)
        {
            UInt8 ucIndex = cSceneGraphIndex;
            if ((UInt8)(pLighting->ulFlags >> 28) != ucIndex)
            {
                *((UInt8*)&pLighting->ulFlags + 3) = 0;
                pLighting->ulFlags |= (UInt32)ucIndex << 28;
                pLighting->iLastRenderPassState = 0xFFFFFFFF;
            }
            UInt32 uiRefCount = apGeom->GetRefCount();
            if (uiRefCount <= pLighting->GetNumberofLights())
                bResult = false;
            SInt32 iCount = pLighting->GetNumberofLights();
            if (iCount > 0)
            {
                ShadowSceneLight* pFirst = pLighting->GetFirstLight();
                if (!pFirst->bCastShadow)
                    reinterpret_cast<ShadowSceneLight*>(pFirst)->RemoveTriGeom(apGeom);
                for (SInt32 i = 1; i < iCount; i++)
                {
                    ShadowSceneLight* pNext = pLighting->GetNextLight();
                    if (pNext && !pNext->bCastShadow)
                        reinterpret_cast<ShadowSceneLight*>(pNext)->RemoveTriGeom(apGeom);
                }
            }
        }
    }
    return bResult;
}

// Stores the normalized light direction rotated into the space of a transform.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007C8520 XB1.2.1 0x826E5180 PC1.2 0x007D72C0 PC1.1 - PC1.0 - XB1.0 ?.
void ShadowLightShader::SetLightDirection(const NiTransform* apkTransform)
{
    D3DXMATRIX kMatrix;
    float afInverse[13];
    D3DXVECTOR3 kDirection;
    D3DXVECTOR3 kResult;
    kMatrix._43 = 0.0f;
    kMatrix._42 = 0.0f;
    kMatrix._41 = 0.0f;
    kMatrix._34 = 0.0f;
    kMatrix._32 = 0.0f;
    kMatrix._31 = 0.0f;
    kMatrix._24 = 0.0f;
    kMatrix._23 = 0.0f;
    kMatrix._21 = 0.0f;
    kMatrix._14 = 0.0f;
    kMatrix._13 = 0.0f;
    kMatrix._12 = 0.0f;
    kMatrix._44 = 1.0f;
    kMatrix._33 = 1.0f;
    kMatrix._22 = 1.0f;
    kMatrix._11 = 1.0f;
    apkTransform->Invert(*(NiTransform*)afInverse);
    float fScale = afInverse[12];
    kMatrix._11 = afInverse[0] * fScale;
    kMatrix._12 = afInverse[3] * fScale;
    kMatrix._13 = afInverse[6] * fScale;
    kMatrix._21 = afInverse[1] * fScale;
    kMatrix._22 = afInverse[4] * fScale;
    kMatrix._23 = afInverse[7] * fScale;
    kMatrix._31 = afInverse[2] * fScale;
    kMatrix._32 = afInverse[5] * fScale;
    kMatrix._33 = afInverse[8] * fScale;
    kMatrix._41 = afInverse[9];
    kMatrix._42 = afInverse[10];
    kMatrix._43 = afInverse[11];
    kMatrix._44 = 1.0f;
    kDirection.x = -BSShaderLightingProperty::pShaderLightConstants[17].r;
    kDirection.y = -BSShaderLightingProperty::pShaderLightConstants[17].g;
    kDirection.z = -BSShaderLightingProperty::pShaderLightConstants[17].b;
    D3DXVec3TransformNormal(&kResult, &kDirection, &kMatrix);
    D3DXVec3Normalize(&kDirection, &kResult);
    g_akShadowLightLightDirs[0].r = kDirection.x;
    g_akShadowLightLightDirs[0].g = kDirection.y;
    g_akShadowLightLightDirs[0].b = kDirection.z;
    g_akShadowLightLightDirs[0].a = 0.0f;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007C87C0 XB1.2.1 0x826E45E8 PC1.2 0x007D7560 PC1.1 0x00870CB0 PC1.0 0x00870AA0 XB1.0 ?.
void ShadowLightShader::UpdateSkyConstants(BSShaderPPLightingProperty* apLight, const NiMaterialProperty* apMaterial, UInt32 auiId)
{
    if (!apLight)
        return;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (auiId - 0x160 > 2)
        return;
#else
    // 1.2 change: the id range test was signed.
    if ((SInt32)auiId < 0x160 || (SInt32)auiId > 0x162)
        return;
#endif
    if (apLight->bRefractionOverride)
    {
        NiColor kEmit = apMaterial->GetEmittance();
        g_fSceneSkySunValue = kEmit.r * 0.255f;
        if (auiId == 0x162)
            g_fSceneSkyGlowValue = BSShaderManager::GetTimer(0, 1) / 3600.0f * 6.28318023681640625f * kEmit.g * 255.0f;
    }
    else
    {
        g_fSceneSkySunValue = apLight->GetRefractionPower();
        if (auiId == 0x162)
        {
            SInt32 iPeriod = apLight->iRefractionFirePeriod;
            g_fSceneSkyGlowValue = BSShaderManager::GetTimer(0, 1) / 3600.0f * 6.28318023681640625f * iPeriod;
        }
    }
}

// Updates the light entries of every visible geometry below an object; switch nodes only
// visit their active child.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C7050 XB1.2.1 0x826DB8D0 PC1.2 0x007D5C60 PC1.1 0x00865D30 PC1.0 0x008659F0 XB1.0 ?.
bool ShadowSceneNode::UpdateQueuedObjectLightingList(NiAVObject* apObject, ShadowSceneNode* apSceneNode)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_LIGHTS);  // light lists are the render thread's until it is done
#endif
    if (!apObject)
        return true;
    NiNode* pNode = apObject->IsNode();
    if (!pNode)
    {
        NiTriBasedGeom* pGeom = apObject->IsTriBasedGeom();
        if (pGeom)
            return ShadowSceneNode::UpdateQueuedObjectLighting((NiAVObject*)pGeom, apSceneNode);
        return true;
    }
    bool bResult = true;
    UInt32 i = 0;
    NiSwitchNode* pSwitch = NiDynamicCast(NiSwitchNode, pNode);
    if (pSwitch)
    {
        SInt32 iIndex = pSwitch->GetIndex();
        if (iIndex >= 0 && iIndex < (SInt32)pSwitch->GetArrayCount())
        {
            NiAVObject* pChild = pSwitch->m_kChildren.m_pBase[iIndex].m_pObject;
            if (pChild && !pChild->GetAppCulled())
            {
                if (pChild->IsTriBasedGeom())
                {
                    bResult &= ShadowSceneNode::UpdateQueuedObjectLighting(pChild, apSceneNode);
                }
                else
                {
                    NiNode* pChildNode = pChild->IsNode();
                    if (pChildNode && !pChildNode->GetAppCulled())
                        bResult &= ShadowSceneNode::UpdateQueuedObjectLightingList(pChildNode, apSceneNode);
                }
            }
        }
    }
    else
    {
        for (; i < pNode->GetArrayCount(); i++)
        {
            NiAVObject* pChild = pNode->GetAt(i);
            if (!pChild || pChild->GetAppCulled())
                continue;
            if (pChild->IsTriBasedGeom())
            {
                bResult &= ShadowSceneNode::UpdateQueuedObjectLighting(pChild, apSceneNode);
            }
            else
            {
                NiNode* pChildNode = pChild->IsNode();
                if (pChildNode && !pChildNode->GetAppCulled())
                    bResult &= ShadowSceneNode::UpdateQueuedObjectLightingList(pChildNode, apSceneNode);
            }
        }
    }
    return bResult;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C62D0 XB1.2.1 ? PC1.2 0x007D4D20 PC1.1 0x00864EA0 PC1.0 0x00864BF0 XB1.0 ?.
ShadowSceneLight* ShadowSceneNode::GetLight(UInt16 auiIndex)
{
    if (auiIndex >= lLightList.m_uiCount)
        return 0;
    NiTListIterator kPos = lLightList.GetHeadPos();
    ShadowSceneLight* pData = lLightList.GetNext(kPos);
    for (SInt32 i = 0; i < auiIndex; i++)
        pData = lLightList.GetNext(kPos);
    return pData;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C6740 XB1.2.1 ? PC1.2 0x007D5190 PC1.1 0x00865340 PC1.0 0x00865090 XB1.0 ?.
UInt16 ShadowSceneNode::GetActiveLightCount()
{
    UInt32 uiCount = 0;
    for (NiTListItem<NiPointer<ShadowSceneLight> >* pNode = lLightList.m_pkHead; pNode; )
    {
        NiPointer<ShadowSceneLight>* ppData = &pNode->m_element;
        pNode = pNode->m_pkNext;
        ShadowSceneLight* pscenelight = *ppData;
        if (pscenelight && pscenelight->usFrustumCull != 0xFF)
            ++uiCount;
    }
    return uiCount;
}

// Returns the shadow map of every sorted light to the texture manager and drops the shadow depth buffer.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C5EF0 XB1.2.1 0x826DA6E0 PC1.2 0x007D4940 PC1.1 0x00864AF0 PC1.0 0x00864840 XB1.0 ?.
void ShadowSceneNode::ReleaseAllShadowMaps()
{
    NiTListIterator kPos = lShadowLightList.GetHeadPos();
    while (kPos)
    {
        ShadowSceneLight* pscenelight = lShadowLightList.GetNext(kPos);
        if (pscenelight)
        {
            BSShaderManager::pTextureManager->ReturnFrustumShadowTexture(pscenelight->spDynamicShadowMap);
            pscenelight->spDynamicShadowMap = 0;
        }
    }
    BSShaderManager::pTextureManager->ClearShadowDepthBuffer();
}

// Removes every sorted light from the light list and empties the sorted list.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C7880 XB1.2.1 0x826DBFD0 PC1.2 0x007D6570 PC1.1 0x008665E0 PC1.0 0x00866420 XB1.0 ?.
void ShadowSceneNode::RemoveAllShadowLights()
{
    NiTListIterator kPos = lShadowLightList.GetHeadPos();
    while (kPos)
    {
        ShadowSceneLight* pscenelight = lShadowLightList.GetNext(kPos);
        if (pscenelight)
            RemoveLight(pscenelight);
    }
    lShadowLightList.RemoveAll();
    kShadowLightActiveFence = 0;
    kShadowLightFadingInFence = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSRenderedTexture* ShadowSceneNode::GetWindowReflectionEnvMap()
{
    return pWindowReflectionEnvMap;
}
