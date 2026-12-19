// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/bsshaderlightingproperty.cpp).
#include "BSShader/BSShaderProperty.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "BSShader/BSShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <new>
#include "BSShared/BSTPersistentList.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/FileIO/BSFile.h"
#include "Types.h"
#include <windows.h>
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/GethitShader.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"

// INIT PC1.2.1 0x00A11930 XB1.2.1 ? PC1.2 0x00A04F00 PC1.1 0x009EE5D0 PC1.0 0x009DCE70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4618C XB1.2.1 0x82A8AE40 PC1.2 0x00BA1D0C PC1.1 0x00B6C240 PC1.0 0x00B52288 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSShaderLightingProperty, BSShaderProperty);
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "BSShader/TallGrassShaderProperty.h"
#include "TESShared/IOManager.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "BSShader/BlurShader.h"
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
#include "BSShader/CopyShader.h"
#include "BSShader/DebugShader.h"
#include "BSShader/DistantLODShader.h"
#include "BSShader/GeometryDecalShader.h"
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
#include "BSShader/ShadowLightShader.h"
#include "BSShader/SkinShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSBound.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtility.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAmbientLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Oblivion/BSFogProperty.h"
#include "TESShared/MessageHandler.h"
#include "Oblivion/AI/PlayerCharacter.h"

// GLOBAL PC1.2.1 0x00B46138 XB1.2.1 ? PC1.2 0x00BA1CB8 PC1.1 0x00B6C260 PC1.0 0x00B522A8 XB1.0 ?. Name src: inferred
static SInt32 g_aiShadowLightSlotMode[9];

// Second debug color set by a console command.
// GLOBAL PC1.2.1 0x00B4616C XB1.2.1 ? PC1.2 0x00BA1CEC PC1.1 0x00B6C220 PC1.0 0x00B52268 XB1.0 ?. Name src: OR PDB
NiColorA BSShaderLightingProperty::pHairTint;

// GLOBAL PC1.2.1 0x00B43074 XB1.2.1 ? PC1.2 0x00B9EBB4 PC1.1 0x00B69021 PC1.0 0x00B4F369 XB1.0 ?. Name src: inferred
bool g_bHDRPassSelect;

// GLOBAL PC1.2.1 0x00B42F3D XB1.2.1 ? PC1.2 0x00B9EA7D PC1.1 0x00B68EF0 PC1.0 0x00B4F238 XB1.0 ?. Name src: FNV PDB
bool BSShaderManager::bPointLight;

// GLOBAL PC1.2.1 0x00B46924 XB1.2.1 ? PC1.2 0x00BA24A4 PC1.1 0x00B6C8D4 PC1.0 0x00B52C4C XB1.0 ?. Name src: inferred
float g_fShadowLightFade;

// Type location src: inferred.
template <class T>
class NiTPointerListPop : public NiTPointerList<T>
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline T PopHead()
    {
        NiTListItem<T>* pItem = this->m_pkHead;
        this->m_pkHead = pItem->m_pkNext;
        if (this->m_pkHead)
            this->m_pkHead->m_pkPrev = 0;
        else
            this->m_pkTail = 0;
        T element = pItem->m_element;
        this->DeleteItem(pItem);
        --this->m_uiCount;
        return element;
    }
};

// Retail allocates a plain BSShaderProperty here.
// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007ED640 XB1.2.1 0x82705088 PC1.2 0x007FC840 PC1.1 0x0088EBB0 PC1.0 0x0087F870 XB1.0 ?.
NiObject* BSShaderLightingProperty::CreateClone(NiCloningProcess& arCloneData)
{
    BSShaderProperty* pDest = new BSShaderProperty;
    BSShaderProperty::CopyMembers(pDest, arCloneData);
    return pDest;
}

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007EE5D0 XB1.2.1 0x82706BE0 PC1.2 0x007FD820 PC1.1 0x0088F940 PC1.0 0x008805C0 XB1.0 ?.
void BSShaderLightingProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    BSShaderProperty::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    apStrings->Add(NiGetViewerString("number of lights", (UInt16)kLights.GetSize()));
    apStrings->Add(NiGetViewerString("active lights", GetNumberofActiveLights()));
    if (kDecals.GetSize() > 0)
        apStrings->Add(NiGetViewerString("number of decals", kDecals.GetSize()));
    UInt32 uiID = uiReferenceID;
    apStrings->Add(NiGetViewerString("Reference ID", uiID));
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007ECB10 XB1.2.1 0x82704F80 PC1.2 0x007FBD10 PC1.1 0x0088DE00 PC1.0 0x0087EA80 XB1.0 ?.
void BSShaderLightingProperty::CopyMembers(BSShaderLightingProperty* pDest, NiCloningProcess& arCloneData)
{
    BSShaderProperty::CopyMembers(pDest, arCloneData);
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007EE720 XB1.2.1 0x82706D98 PC1.2 0x007FD970 PC1.1 0x0088FAC0 PC1.0 0x00880740 XB1.0 ?.
void BSShaderLightingProperty::RemoveLight(ShadowSceneLight* apSSLight)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_LIGHTS);   // the render thread walks kLights while it draws
#endif
    kLights.Remove(apSSLight);
    iLastRenderPassState = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007EE740 XB1.2.1 0x82706E58 PC1.2 0x007FD990 PC1.1 0x0088FAF0 PC1.0 0x00880770 XB1.0 ?.
void BSShaderLightingProperty::RemoveDecal(DECAL_DATA* apDecal)
{
    if (kDecals.IsEmpty())
        return;
    DECAL_DATA* pItem = GetFirstDecal();
    while (pItem)
    {
        if (pItem == apDecal)
        {
            kDecals.Remove(pItem);
            iLastRenderPassState = 0;
            return;
        }
        pItem = GetNextDecal();
    }
}

// FUNCTION PC1.2.1 0x007EE440 XB1.2.1 0x82706B40 PC1.2 0x007FD690 PC1.1 0x0088F780 PC1.0 0x00880400 XB1.0 ?.
BSShaderLightingProperty::BSShaderLightingProperty()
{
    kLights.RemoveAll();
    pLightIter = 0;
    kDecals.RemoveAll();
    fForcedDarkness = 1.0f;
    pDecalIter = 0;
    uiReferenceID = 0;
}

// FUNCTION PC1.2.1 0x007EE4F0 XB1.2.1 0x82706F20 PC1.2 0x007FD740 PC1.1 0x0088F830 PC1.0 0x008804B0 XB1.0 ?.
BSShaderLightingProperty::~BSShaderLightingProperty()
{
    kLights.RemoveAll();
    pLightIter = 0;
    while (kDecals.m_uiCount)
    {
        DECAL_DATA* pDecal = kDecals.m_pkHead->m_element;
        static_cast<NiTPointerListPop<DECAL_DATA*>&>(kDecals).PopHead();
        delete pDecal;
    }
    pDecalIter = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007ED1A0 XB1.2.1 0x82705878 PC1.2 0x007FC3A0 PC1.1 0x0088E670 PC1.0 0x0087F330 XB1.0 ?.
ShadowSceneLight* BSShaderLightingProperty::GetFirstActiveLight()
{
    pLightIter = kLights.GetHeadPos();
    if (!pLightIter)
        return 0;
    ShadowSceneLight* pLight = kLights.GetNext(pLightIter);
    while (pLightIter && pLight && (pLight->usFrustumCull == 0xFF || pLight->GetLight()->GetAppCulled()))
        pLight = kLights.GetNext(pLightIter);
    if (pLight && (pLight->usFrustumCull == 0xFF || pLight->GetLight()->GetAppCulled()))
        return 0;
    return pLight;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007ED3B0 XB1.2.1 0x82705C00 PC1.2 0x007FC5B0 PC1.1 0x0088E8E0 PC1.0 0x0087F5A0 XB1.0 ?.
ShadowSceneLight* BSShaderLightingProperty::GetNextActiveLight()
{
    ShadowSceneLight* pLight = 0;
    if (pLightIter)
    {
        pLight = kLights.GetNext(pLightIter);
        while (pLight && pLightIter && (pLight->usFrustumCull == 0xFF || pLight->GetLight()->GetAppCulled()))
            pLight = kLights.GetNext(pLightIter);
    }
    if (pLight && (pLight->usFrustumCull == 0xFF || pLight->GetLight()->GetAppCulled()))
        return 0;
    return pLight;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007ED2A0 XB1.2.1 0x82705A30 PC1.2 0x007FC4A0 PC1.1 0x0088E7A0 PC1.0 0x0087F460 XB1.0 ?.
ShadowSceneLight* BSShaderLightingProperty::GetFirstActiveNonShadowLight()
{
    pLightIter = kLights.GetHeadPos();
    if (!pLightIter)
        return 0;
    ShadowSceneLight* pLight = kLights.GetNext(pLightIter);
    while (pLightIter && pLight && (pLight->usFrustumCull == 0xFF || pLight->GetLight()->GetAppCulled() || pLight->bCastShadow == true))
        pLight = kLights.GetNext(pLightIter);
    if (pLight && (pLight->usFrustumCull == 0xFF || pLight->GetLight()->GetAppCulled() || pLight->bCastShadow == true))
        return 0;
    return pLight;
}

// Tells whether the target light comes before the first light that is farther from the sphere; otherwise reports
// that farther light's list node.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007ECC60 XB1.2.1 0x82705228 PC1.2 0x007FBE60 PC1.1 0x0088E1A0 PC1.0 0x0087EE60 XB1.0 ?.
bool BSShaderLightingProperty::IsAttachedToLight(ShadowSceneLight* apSSLight, const NiBound* apObjBound, NiTListItem<ShadowSceneLight*>** apInsertPosition)
{
    *apInsertPosition = 0;
    if (kLights.GetSize() < 1)
        return false;
    NiTListItem<ShadowSceneLight*>* pItem = kLights.GetHeadPos();
    NiTListItem<ShadowSceneLight*>* pNext = pItem->m_pkNext;
    ShadowSceneLight* plight = pItem->m_element;
    float fTargetRange = ((NiLight*)apSSLight->GetLight())->GetSpecularColor().r;
    if (!plight)
        return false;
    float fTargetDistance = ((((NiLight*)apSSLight->GetLight())->GetWorldTranslate() - apObjBound->m_kCenter).Length()
        - apObjBound->m_fRadius) / fTargetRange;
    do
    {
        if (plight == apSSLight)
            return true;
        if (!*apInsertPosition)
        {
            float fRange = ((NiLight*)plight->GetLight())->GetSpecularColor().r;
            float fDistance = ((((NiLight*)plight->GetLight())->GetWorldTranslate() - apObjBound->m_kCenter).Length()
                - apObjBound->m_fRadius) / fRange;
            if (fTargetDistance < fDistance)
            {
                *apInsertPosition = pItem;
                return false;
            }
        }
        if (!pNext)
            return false;
        pItem = pNext;
        plight = kLights.GetNext((void*&)pNext);
    } while (plight);
    return false;
}

// Sorts the lights by their distance from the sphere and invalidates the cached passes if anything moved.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007ECEC0 XB1.2.1 0x82705500 PC1.2 0x007FC0C0 PC1.1 0x0088E3B0 PC1.0 0x0087F070 XB1.0 ?.
void BSShaderLightingProperty::ResortLights(NiBound* apObjBound)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_LIGHTS);   // the render thread walks kLights while it draws
#endif
    NiTListItem<ShadowSceneLight*>* pPos = kLights.GetHeadPos();
    bool bMoved = false;
    if (!pPos)
        return;
    do
    {
        NiTListItem<ShadowSceneLight*>* pCurrent = pPos;
        ShadowSceneLight* pLight = kLights.GetNext(pPos);
        NiTListItem<ShadowSceneLight*>* pSearch = kLights.GetHeadPos();
        float fRange = ((NiLight*)pLight->GetLight())->GetSpecularColor().r;
        float fCurrent = ((((NiLight*)pLight->GetLight())->GetWorldTranslate() - apObjBound->m_kCenter).Length()
            - apObjBound->m_fRadius) / fRange;
        while (pSearch != pCurrent && pSearch)
        {
            NiTListItem<ShadowSceneLight*>* pOtherItem = pSearch;
            ShadowSceneLight* pOther = kLights.GetNext(pSearch);
            float fOtherRange = ((NiLight*)pOther->GetLight())->GetSpecularColor().r;
            float fOther = ((((NiLight*)pOther->GetLight())->GetWorldTranslate() - apObjBound->m_kCenter).Length()
                - apObjBound->m_fRadius) / fOtherRange;
            if (fCurrent < fOther)
            {
                kLights.MoveToBefore(pCurrent, pOtherItem);
                pSearch = 0;
                bMoved = true;
            }
        }
    } while (pPos);
    if (bMoved)
        iLastRenderPassState = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007ED4B0 XB1.2.1 0x82705DF8 PC1.2 0x007FC6B0 PC1.1 0x0088EA00 PC1.0 0x0087F6C0 XB1.0 ?.
ShadowSceneLight* BSShaderLightingProperty::GetNextActiveNonShadowLight()
{
    ShadowSceneLight* pLight = 0;
    if (pLightIter)
    {
        pLight = kLights.GetNext(pLightIter);
        while (pLight && pLightIter && (pLight->usFrustumCull == 0xFF || pLight->GetLight()->GetAppCulled() || pLight->bCastShadow == true))
            pLight = kLights.GetNext(pLightIter);
    }
    if (pLight && (pLight->usFrustumCull == 0xFF || pLight->GetLight()->GetAppCulled() || pLight->bCastShadow == true))
        return 0;
    return pLight;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007ED160 XB1.2.1 0x82704F88 PC1.2 0x007FC360 PC1.1 0x0088E620 PC1.0 0x0087F2E0 XB1.0 ?.
ShadowSceneLight* BSShaderLightingProperty::GetFirstLight()
{
    pLightIter = kLights.GetHeadPos();
    if (!pLightIter)
        return 0;
    return kLights.GetNext(pLightIter);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007ED180 XB1.2.1 ? PC1.2 0x007FC380 PC1.1 0x0088E650 PC1.0 0x0087F310 XB1.0 ?.
ShadowSceneLight* BSShaderLightingProperty::GetNextLight()
{
    if (pLightIter)
        return kLights.GetNext(pLightIter);
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007ED5C0 XB1.2.1 0x82704FE0 PC1.2 0x007FC7C0 PC1.1 0x0088EB30 PC1.0 0x0087F7F0 XB1.0 ?.
UInt16 BSShaderLightingProperty::GetNumberofLights()
{
    return (UInt16)kLights.GetSize();
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007EE330 XB1.2.1 0x82706008 PC1.2 0x007FD530 PC1.1 0x0088F660 PC1.0 0x008802E0 XB1.0 ?.
void BSShaderLightingProperty::AttachLight(ShadowSceneLight* apSSLight, const NiBound* apObjBound)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_LIGHTS);   // the render thread walks kLights while it draws
#endif
    NiTListItem<ShadowSceneLight*>* pFarther;
    if (!IsAttachedToLight(apSSLight, apObjBound, &pFarther))
    {
        if (pFarther)
            kLights.InsertBefore(pFarther, apSSLight);
        else
            kLights.AddTail(apSSLight);
    }
    iLastRenderPassState = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007ED5D0 XB1.2.1 0x82704FF0 PC1.2 0x007FC7D0 PC1.1 0x0088EB40 PC1.0 0x0087F800 XB1.0 ?.
UInt16 BSShaderLightingProperty::GetNumberofActiveLights()
{
    UInt16 usCount = 0;
    NiTListIterator kPos = kLights.GetHeadPos();
    while (kPos)
    {
        ShadowSceneLight* pLight = kLights.GetNext(kPos);
        if (pLight && pLight->usFrustumCull != 0xFF)
            usCount++;
    }
    return usCount;
}

// Binds the textures of one pass and adds it to the render list.
// Resets the light slot modes and fills the light slots with their defaults.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007ECB20 XB1.2.1 0x827050D8 PC1.2 0x007FBD20 PC1.1 0x0088DE10 PC1.0 0x0087EA90 XB1.0 ?.
void ResetLightSlots()
{
    static NiColorA kAmbient(0.001f, 0.0f, 0.0f, 0.0f);
    SInt32 i = 0;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    memset(g_aiShadowLightSlotMode, 0, 8 * sizeof(g_aiShadowLightSlotMode[0]));
#endif
    for (; i < 8; i++)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        g_aiShadowLightSlotMode[i] = 0; // 1.0/1.1: cleared per slot
#endif
        UInt16 usIndex = (UInt16)i;
        BSShaderLightingProperty::pShaderLightConstants[(UInt16)(usIndex + 0x11)] = kAmbient;
        BSShaderLightingProperty::pShaderLightConstants[(UInt16)(usIndex + 1)] = NiColorA::BLACK;
    }
}

// Writes the color and direction of one light into the shader constant tables.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007EDCD0 XB1.2.1 0x82706688 PC1.2 0x007FCED0 PC1.1 0x0088F180 PC1.0 0x0087FE40 XB1.0 ?.
void SetLight3x(SInt32 aiSlot, ShadowSceneLight* apLight, float afScale)
{
    if (aiSlot >= 20)
        return;
    if (!apLight)
    {
        Lighting30Shader::SetLightColor(aiSlot, NiColorA::BLACK);
        return;
    }
    NiLight* pLight = apLight->GetLight();
    bool bFlag = apLight->bPointLight;
    float fIntensity;
    float afColor[3];
    if (!bFlag)
    {
        if (pLight)
        {
            NiPoint3 kDir = ((NiDirectionalLight*)pLight)->m_kWorldDir;
            kDir.Unitize();
            Lighting30Shader::SetLightData(aiSlot, NiColorA(kDir.x, kDir.y, kDir.z, 1.0f));
        }
        if (!g_bSeparateAmbientLight || NiRTTI::IsObjectOfRTTIType(&NiAmbientLight::ms_RTTI, (NiObject*)pLight))
        {
            float fFade = g_fShadowLightFade;
            fIntensity = pLight->GetDimmer();
            if (!BSShaderManager::bHDR && fIntensity > 1.0)
                fIntensity = 1.0f;
            *(NiColor*)afColor = pLight->m_kAmb;
            afColor[0] *= fIntensity;
            afColor[1] *= fIntensity;
            afColor[2] *= fIntensity;
            if (0.0f < fFade)
            {
                float fLuminance = afColor[0] * 0.33f + afColor[1] * 0.34f + afColor[2] + 0.33f;
                if (fLuminance <= 0.0f)
                {
                    afColor[0] = g_fShadowLightFade;
                    afColor[1] = g_fShadowLightFade;
                    afColor[2] = g_fShadowLightFade;
                }
                else
                {
                    float fRatio = g_fShadowLightFade / fLuminance;
                    if (g_fShadowLightFade < fLuminance)
                        fRatio = 1.0f;
                    afColor[0] = (afColor[0] + 0.1f) * fRatio;
                    afColor[1] = (afColor[1] + 0.1f) * fRatio;
                    afColor[2] = (afColor[2] + 0.1f) * fRatio;
                }
            }
            afColor[0] *= afScale;
            afColor[1] *= afScale;
            afColor[2] *= afScale;
            Lighting30Shader::SetAmbientColor(NiColorA(afColor[0], afColor[1], afColor[2], 1.0f));
        }
    }
    else if (pLight)
    {
        float fOne = pLight->m_kSpec.r;
        float afDir[4];
        afDir[0] = pLight->GetWorldTranslate().x;
        afDir[1] = pLight->GetWorldTranslate().y;
        afDir[2] = pLight->GetWorldTranslate().z;
        afDir[3] = fOne;
        Lighting30Shader::SetLightData(aiSlot, NiColorA(afDir[0], afDir[1], afDir[2], afDir[3]));
    }
    fIntensity = pLight->GetDimmer();
    if (!BSShaderManager::bHDR && fIntensity > 1.0)
        fIntensity = 1.0f;
    *(NiColor*)afColor = pLight->m_kDiff;
    afColor[0] *= fIntensity;
    afColor[1] *= fIntensity;
    afColor[2] *= fIntensity;
    afColor[0] *= afScale;
    afColor[1] *= afScale;
    afColor[2] *= afScale;
    float fTint = apLight->fShadowLODDimmer;
    afColor[0] *= fTint;
    afColor[1] *= fTint;
    afColor[2] *= fTint;
    if (bFlag)
    {
        // Darkened actors (fForcedDarkness < 1) get no point light at all.
        if (afScale < 1.0f)
        {
            afColor[0] = NiColor::BLACK.r;
            afColor[1] = NiColor::BLACK.g;
            afColor[2] = NiColor::BLACK.b;
        }
    }
    else if (BSShaderManager::bHDR && !g_bHDRPassSelect)
        *((NiColor*)afColor) = *((NiColor*)afColor) * BSShaderManager::fSunlightDimmer;
    Lighting30Shader::SetLightColor(aiSlot, NiColorA(afColor[0], afColor[1], afColor[2], apLight->fShadowLODDimmerTarget));
}

// Writes the light colors of one light into the slot tables and records its mode.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007ED6C0 XB1.2.1 0x82706078 PC1.2 0x007FC8C0 PC1.1 0x0088EC20 PC1.0 0x0087F8E0 XB1.0 ?.
void BSShaderLightingProperty::SetLight1x2x(SInt32 aiSlot, ShadowSceneLight* apLight, float afScale)
{
    if (aiSlot >= 8)
        return;
    if (!apLight)
    {
        BSShaderLightingProperty::pShaderLightConstants[(UInt16)(aiSlot + 1)] = NiColorA::BLACK;
        return;
    }
    // The light is only read through the raw pointer; the smart pointer is released immediately.
    NiLight* pLight = apLight->GetLight();
    bool bPoint = apLight->bPointLight;
    float afColor[3];
    float fIntensity;
    if (!bPoint)
    {
        if (pLight)
        {
            NiPoint3 kDir = ((NiDirectionalLight*)pLight)->m_kWorldDir;
            kDir.Unitize();
            SetLightColorSlot((UInt16)(aiSlot + 0x11), NiColorA(kDir.x, kDir.y, kDir.z, 1.0f));
        }
        if (!g_bSeparateAmbientLight || NiRTTI::IsObjectOfRTTIType(&NiAmbientLight::ms_RTTI, (NiObject*)pLight))
        {
            fIntensity = pLight->GetDimmer();
            if (!BSShaderManager::bHDR && 1.0 < fIntensity)
                fIntensity = 1.0f;
            *(NiColor*)afColor = pLight->m_kAmb;
            afColor[0] *= fIntensity;
            afColor[1] *= fIntensity;
            afColor[2] *= fIntensity;
            float fFade = g_fShadowLightFade;
            if (fFade > 0.0f)
            {
                // Lifts dim lights to the fade luminance; black lights become grey.
                float fLuminance = afColor[0] * 0.33f + afColor[1] * 0.34f + afColor[2] + 0.33f;
                if (fLuminance <= 0.0f)
                {
                    *(NiColor*)afColor = NiColor(fFade, fFade, fFade);
                }
                else
                {
                    float fRatio = fLuminance > fFade ? 1.0f : fFade / fLuminance;
                    *(NiColor*)afColor = NiColor((afColor[0] + 0.1f) * fRatio, (afColor[1] + 0.1f) * fRatio, (afColor[2] + 0.1f) * fRatio);
                }
            }
            afColor[0] *= afScale;
            afColor[1] *= afScale;
            afColor[2] *= afScale;
            BSShaderLightingProperty::pShaderLightConstants[0] = NiColorA(afColor[0], afColor[1], afColor[2], 1.0f);
        }
    }
    else if (pLight)
    {
        // Point lights pass their world position.
        NiPoint3 kPos = pLight->GetWorldTranslate();
        SetLightColorSlot((UInt16)(aiSlot + 9), NiColorA(kPos.x, kPos.y, kPos.z, 1.0f));
    }
    fIntensity = pLight->GetDimmer();
    if (!BSShaderManager::bHDR && 1.0 < fIntensity)
        fIntensity = 1.0f;
    NiColor kDiff = pLight->m_kDiff;
    kDiff *= fIntensity;
    *(NiColor*)afColor = kDiff;
    afColor[0] *= afScale;
    afColor[1] *= afScale;
    afColor[2] *= afScale;
    float fTint = apLight->fShadowLODDimmer;
    afColor[0] *= fTint;
    afColor[1] *= fTint;
    afColor[2] *= fTint;
    if (bPoint)
    {
        // Darkened actors (fForcedDarkness < 1) get no point light at all.
        if (afScale < 1.0f)
        {
            *(NiColor*)afColor = NiColor::BLACK;
        }
    }
    else if (BSShaderManager::bHDR && !g_bHDRPassSelect)
        *((NiPoint3*)afColor) *= BSShaderManager::fSunlightDimmer;
    float fW = apLight->fShadowLODDimmerTarget;
    // Some pass types scale the light by the parallax property of the current object (kinds 5..10).
    UInt16 usPass = (UInt16)g_iShaderMode;
    if ((usPass >= 0x10F && usPass <= 0x129) || usPass == BSSM_LAND2xSPECDIR || usPass == BSSM_LAND2xSPEC || (UInt16)(usPass - BSSM_LAND2xSPECDIR_A) <= 2)
    {
        BSShaderProperty* pProperty;
        if (BSShaderManager::pCurrentRenderPass->pGeometry->GetProperty(NiProperty::SHADE)
            && ((BSShaderProperty*)BSShaderManager::pCurrentRenderPass->pGeometry->GetProperty(NiProperty::SHADE))->GetShaderPropertyType() >= 5
            && ((BSShaderProperty*)BSShaderManager::pCurrentRenderPass->pGeometry->GetProperty(NiProperty::SHADE))->GetShaderPropertyType() <= 10
            && (pProperty = (BSShaderProperty*)BSShaderManager::pCurrentRenderPass->pGeometry->GetProperty(NiProperty::SHADE)) != 0)
        {
            float fParallax = static_cast<BSShaderPPLightingProperty*>(pProperty)->fWaterDepthCameraOffset;
            afColor[0] *= fParallax;
            afColor[1] *= fParallax;
            afColor[2] *= fParallax;
        }
    }
    BSShaderLightingProperty::pShaderLightConstants[(UInt16)(aiSlot + 1)] = NiColorA(afColor[0], afColor[1], afColor[2], fW);
    if (bPoint)
    {
        NiColor kSpec = pLight->m_kSpec;
        BSShaderLightingProperty::pShaderLightConstants[(UInt16)(aiSlot + 0x11)] = NiColorA(kSpec.r, 0.0f, 0.0f, 1.0f);
    }
    BSShaderManager::bPointLight = bPoint;
    g_aiShadowLightSlotMode[aiSlot] = bPoint ? 2 : 1;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007EE1D0 XB1.2.1 0x827051D0 PC1.2 0x007FD3D0 PC1.1 0x0088F5D0 PC1.0 0x00880290 XB1.0 ?.
DECAL_DATA* BSShaderLightingProperty::GetFirstDecal()
{
    pDecalIter = kDecals.GetHeadPos();
    if (!pDecalIter)
        return 0;
    return kDecals.GetNext(pDecalIter);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007EE1F0 XB1.2.1 ? PC1.2 0x007FD3F0 PC1.1 0x0088F600 PC1.0 0x008802C0 XB1.0 ?.
DECAL_DATA* BSShaderLightingProperty::GetNextDecal()
{
    return pDecalIter ? kDecals.GetNext(pDecalIter) : 0;
}
