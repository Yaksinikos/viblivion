// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiAVObject.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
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
#include <string.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include <windows.h>

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiTListBase<NiTPointerAllocator<unsigned int>,
    NiPointer<NiProperty> >::AddHead(NiProperty* property)
{
    NiTListItem<NiPointer<NiProperty> >* node = static_cast<NiTListItem<NiPointer<NiProperty> >*>(NewItem());
    node->m_pkNext = m_pkHead;
    node->m_pkPrev = 0;
    new (&node->m_element) NiPointer<NiProperty>(property);
    if (m_pkHead)
        m_pkHead->m_pkPrev = node;
    else
        m_pkTail = node;
    m_pkHead = node;
    ++m_uiCount;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiTListBase<NiTPointerAllocator<unsigned int>,
    NiPointer<NiProperty> >::AddTail(NiProperty* property)
{
    NiTListItem<NiPointer<NiProperty> >* node = static_cast<NiTListItem<NiPointer<NiProperty> >*>(NewItem());
    node->m_pkNext = 0;
    node->m_pkPrev = m_pkTail;
    new (&node->m_element) NiPointer<NiProperty>(property);
    if (m_pkTail)
        m_pkTail->m_pkNext = node;
    else
        m_pkHead = node;
    m_pkTail = node;
    ++m_uiCount;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00707A60 XB1.2.1 0x825F1900 PC1.2 0x008D3100 PC1.1 0x006FD690 PC1.0 0x006FD880 XB1.0 ?.
void NiAVObject::ProcessPropertyClones(NiTPointerList<NiPointer<NiProperty> >* pkList, NiCloningProcess& kCloning)
{
    NiTListIterator kPos = pkList->GetTailPos();
    while (kPos)
    {
        NiProperty* pkProperty = pkList->GetPrev(kPos);
        bool bTemp;
        bool bProcessed = kCloning.m_pkProcessMap->GetAt(pkProperty, bTemp);
        if (!bProcessed)
        {
            pkProperty->ProcessClone(kCloning);
        }
    }
}

// FUNCTION PC1.2.1 0x00708450 XB1.2.1 0x825F2638 PC1.2 0x008D3AF0 PC1.1 0x006FDF80 PC1.0 0x006FE170 XB1.0 ?.
NiAVObject::NiAVObject()
{
    m_uFlags = 0;
    m_pkParent = 0;
    SetAppCulled(false);
    m_kLocal.MakeIdentity();
    m_kWorld.MakeIdentity();
    m_kWorldBound.SetCenterAndRadius(NiPoint3::ZERO, 0.0f);
    SetSelectiveUpdate(true);
    SetSelectiveUpdateTransforms(true);
    SetSelectiveUpdatePropertyControllers(true);
    SetSelectiveUpdateRigid(false);
    m_spCollisionObject = 0;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00707CA0 XB1.2.1 0x825F1A88 PC1.2 0x008D3340 PC1.1 0x006FCFF0 PC1.0 0x006FD1E0 XB1.0 ?.
NiAVObject::~NiAVObject()
{
    DetachAllProperties();
    m_spCollisionObject = 0;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007074B0 XB1.2.1 0x825F16D0 PC1.2 0x008D2B50 PC1.1 0x006FD0E0 PC1.0 0x006FD2D0 XB1.0 ?.
void NiAVObject::AttachParent(NiNode* pkParent)
{
    NiNode* pkOldParent = GetParent();
    if (pkOldParent) // node currently has a parent, detach from it
        pkOldParent->DetachChild(this);

    m_pkParent = pkParent;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00707E40 XB1.2.1 0x825F2180 PC1.2 0x008D34E0 PC1.1 0x006FD960 PC1.0 0x006FDB50 XB1.0 ?.
void NiAVObject::CloneProperties(NiAVObject* pkDest,
    NiTPointerList<NiPointer<NiProperty> >* pkList,
    NiCloningProcess& kCloning)
{
    NiTListItem<NiPointer<NiProperty> >* node = pkList->m_pkTail;
    while (node)
    {
        NiPointer<NiProperty>* element = &node->m_element;
        node = node->m_pkPrev;
        NiProperty* property = *element;
        if (property->Type() < NiProperty::MAX_TYPES)
        {
            pkDest->AttachProperty(static_cast<NiProperty*>(
                property->CreateSharedClone(kCloning)));
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00707530 XB1.2.1 0x825F1788 PC1.2 0x008D2BD0 PC1.1 0x006FD150 PC1.0 0x006FD340 XB1.0 ?.
NiProperty* NiAVObject::GetProperty(SInt32 iType) const
{
    if (iType >= NiProperty::MAX_TYPES)
        return 0;

    NiTListItem<NiPointer<NiProperty> >* kPos = m_kPropertyList.m_pkHead;
    while (kPos)
    {
        NiPointer<NiProperty>* element = &kPos->m_element;
        kPos = kPos->m_pkNext;
        NiProperty* pkProperty = *element;
        if (pkProperty && pkProperty->Type() == static_cast<int>(iType))
            return pkProperty;
    }

    return 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00707770 XB1.2.1 0x825F1DC8 PC1.2 0x008D2E10 PC1.1 0x006FD370 PC1.0 0x006FD560 XB1.0 ?.
bool NiAVObject::HasTransformController() const
{
    NiTimeController* pkCtrl;
    for (pkCtrl = GetControllers(); pkCtrl != NULL;
         pkCtrl = pkCtrl->GetNext())
    {
        if (pkCtrl->IsTransformController())
            return true;
    }

    return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007077A0 XB1.2.1 ? PC1.2 0x008D2E40 PC1.1 0x006FD3A0 PC1.0 0x006FD590 XB1.0 ?.
bool NiAVObject::HasPropertyController() const
{
    NiTListIterator kPos = m_kPropertyList.GetHeadPos();
    while (kPos)
    {
        NiProperty* pkProperty = m_kPropertyList.GetNext(kPos);
        if (pkProperty && pkProperty->GetControllers())
        {
            return true;
        }        
    }
    return false;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007077D0 XB1.2.1 0x825F1E88 PC1.2 0x008D2E70 PC1.1 0x006FD3D0 PC1.0 0x006FD5C0 XB1.0 ?.
NiPointer<NiPropertyState> NiAVObject::PushLocalProperties(NiPropertyState* pkParentState, bool bCopyOnChange)
{
    if (m_kPropertyList.IsEmpty())
        return NiPointer<NiPropertyState>(pkParentState);

    NiPointer<NiPropertyState> spState;
    PropertyStateCrit.Lock();
    if (bCopyOnChange)
        spState = new NiPropertyState(*pkParentState);
    else
        spState = pkParentState;
    NiTListItem<NiPointer<NiProperty> >* kPos = m_kPropertyList.m_pkHead;
    while (kPos)
    {
        NiPointer<NiProperty>* element = &kPos->m_element;
        kPos = kPos->m_pkNext;
        NiProperty* property = *element;
        if (!property)
            continue;
        const int type = property->Type();
#ifdef VIBLIVION
        // Some NIFs carry a plain NiFogProperty. Keep the inherited scene fog
        // since the lighting shaders read BSFogProperty's extra Start and End fields.
        if (type == NiProperty::FOG && !NiIsKindOf(BSFogProperty, property))
            continue;
#endif
        spState->SetAt(type, property);
    }
    PropertyStateCrit.Unlock();
    return spState;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007073D0 XB1.2.1 0x825F1800 PC1.2 0x008D2AB0 PC1.1 0x006FCEE0 PC1.0 0x006FD080 XB1.0 ?.
void NiAVObject::Cull(NiCullingProcess& kCuller)
{
    if (!GetAppCulled())
        kCuller.Process(this);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007073F0 XB1.2.1 0x825F1830 PC1.2 0x008D2AD0 PC1.1 0x006FCF00 PC1.0 0x006FD0A0 XB1.0 ?.
NiAVObject* NiAVObject::GetObjectByName(const char* pcName)
{
    if (pcName == 0 || GetName() == 0)
        return 0;

    if (strcmp(pcName, GetName()) == 0)
        return this;

    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00707A40 XB1.2.1 0x825F1880 PC1.2 0x008D30E0 PC1.1 0x006FD640 PC1.0 0x006FD830 XB1.0 ?.
void NiAVObject::PurgeRendererData(NiRenderer* pkRenderer)
{
    NiProperty* pkProperty = GetProperty(NiProperty::MATERIAL);

    if (pkProperty != NULL)
        pkRenderer->PurgeMaterial((NiMaterialProperty*) pkProperty);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00707E90 XB1.2.1 0x825F21F0 PC1.2 0x008D3530 PC1.1 0x006FD9B0 PC1.0 0x006FDBA0 XB1.0 ?.
void NiAVObject::CopyMembers(NiAVObject* pkDest, NiCloningProcess& kCloning)
{
    NiObjectNET::CopyMembers(pkDest, kCloning);

    // copy flags and model data
    pkDest->m_uFlags = m_uFlags;
    pkDest->m_kLocal = m_kLocal;

    // clone properties
    if (!m_kPropertyList.IsEmpty())
    {
        CloneProperties(pkDest, &m_kPropertyList, kCloning);
    }

    // clone Collision object.
    if (m_spCollisionObject)
    {
        NiCollisionObject* pColObj =
            NiSmartPointerCast(NiCollisionObject,m_spCollisionObject);

        pkDest->SetCollisionObject(
            (NiCollisionObject*)pColObj->CreateClone(kCloning));
    }

    // note: world data is not copied.  Clone must be added to scene graph 
    // and Updated to generate this data
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00707AB0 XB1.2.1 0x825F1970 PC1.2 0x008D3150 PC1.1 0x006FD6F0 PC1.0 0x006FD8E0 XB1.0 ?.
void NiAVObject::ProcessClone(NiCloningProcess& kCloning)
{
    NiObjectNET::ProcessClone(kCloning);

    if (!m_kPropertyList.IsEmpty())
    {
        ProcessPropertyClones(&m_kPropertyList, kCloning);
    }

    if (m_spCollisionObject)
    {
        m_spCollisionObject->ProcessClone(kCloning);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007081B0 XB1.2.1 0x825F2280 PC1.2 0x008D3850 PC1.1 0x006FDCF0 PC1.0 0x006FDEE0 XB1.0 ?.
void NiAVObject::LinkObject(NiStream& kStream)
{
    NiObjectNET::LinkObject(kStream);

    // link the properties
    int uiListSize = kStream.GetNumberOfLinkIDs();

    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 8))
    {
        while (uiListSize--)
            m_kPropertyList.AddTail(
                (NiProperty*) kStream.GetObjectFromLinkID());
    }
    else
    {
        while (uiListSize--)
            m_kPropertyList.AddHead(
                (NiProperty*) kStream.GetObjectFromLinkID());

        if (kStream.GetFileVersion() >= NiStream::GetVersion(5, 0, 0, 19))
        {
            // Must be greater than/equal to version 5.0.0.19
            m_spCollisionObject = 
                (NiCollisionObject*) kStream.GetObjectFromLinkID();

            if (m_spCollisionObject)
                m_spCollisionObject->Convert(kStream.GetFileVersion());
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00707AF0 XB1.2.1 0x825F19F0 PC1.2 0x008D3190 PC1.1 0x006FD730 PC1.0 0x006FD920 XB1.0 ?.
bool NiAVObject::RegisterStreamables(NiStream& kStream)
{
    if (!NiObjectNET::RegisterStreamables(kStream))
        return false;

    // register properties
    NiTListIterator kPos = m_kPropertyList.GetHeadPos();
    while (kPos)
    {
        NiProperty* pkProperty = m_kPropertyList.GetNext(kPos);
        if (pkProperty)
            pkProperty->RegisterStreamables(kStream);
    }
    if (m_spCollisionObject)
        m_spCollisionObject->RegisterStreamables(kStream);

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00708330 XB1.2.1 0x825F2D58 PC1.2 0x008D39D0 PC1.1 0x006FDE70 PC1.0 0x006FE060 XB1.0 ?.
void NiAVObject::SaveBinary(NiStream& kStream)
{
    NiObjectNET::SaveBinary(kStream);

    // save native type members
    NiStreamSaveBinary(kStream, m_uFlags);
    m_kLocal.m_Translate.SaveBinary(kStream);
    m_kLocal.m_Rotate.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_kLocal.m_fScale);

    // save property pointers
    int iListSize = m_kPropertyList.GetSize();
    NiStreamSaveBinary(kStream, iListSize);
    if (iListSize > 0)
    {
        // save in reverse order because properties will link faster that way

        NiProperty** ppkProperty = new NiProperty*[iListSize];
        int i = 0;
        NiTListIterator kPos = m_kPropertyList.GetHeadPos();
        while (kPos)
        {
            ppkProperty[i++] = m_kPropertyList.GetNext(kPos);
        }

        for (i = iListSize - 1; i >= 0; i--)
            kStream.SaveLinkID(ppkProperty[i]);
        NiFree(ppkProperty);
    }

    kStream.SaveLinkID(m_spCollisionObject);
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007086B0 XB1.2.1 0x825F2EC8 PC1.2 0x008D3D50 PC1.1 0x006FE1D0 PC1.0 0x006FE3C0 XB1.0 ?.
void NiAVObject::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObjectNET::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiAVObject::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bAppCulled", GetAppCulled()));
    pkStrings->Add(m_kLocal.m_Translate.GetViewerString("m_localTranslate"));
    pkStrings->Add(m_kLocal.m_Rotate.GetViewerString("m_localRotate"));
    pkStrings->Add(NiGetViewerString("m_fLocalScale", m_kLocal.m_fScale));

    pkStrings->Add(m_kWorld.m_Translate.GetViewerString("m_worldTranslate"));
    pkStrings->Add(m_kWorld.m_Rotate.GetViewerString("m_worldRotate"));
    pkStrings->Add(NiGetViewerString("m_worldScale", m_kWorld.m_fScale));
    pkStrings->Add(m_kWorldBound.GetViewerString("m_kWorldBound"));

    pkStrings->Add(NiGetViewerString("SelUpdate", GetSelectiveUpdate()));
    pkStrings->Add(NiGetViewerString("SelUpdateTransforms", 
        GetSelectiveUpdateTransforms()));
    pkStrings->Add(NiGetViewerString("SelUpdateRigid", 
        GetSelectiveUpdateRigid()));
    pkStrings->Add(NiGetViewerString("SelUpdatePropControllers", 
        GetSelectiveUpdatePropertyControllers()));

    if (!m_kPropertyList.IsEmpty())
    {
        NiTListIterator kPos = m_kPropertyList.GetHeadPos();
        while (kPos)
        {
            NiProperty* pkProperty = m_kPropertyList.GetNext(kPos);
            pkStrings->Add(NiGetViewerString(
                pkProperty->GetRTTI()->GetName(), pkProperty));
        }
    }

    if (m_spCollisionObject)
        pkStrings->Add(NiGetViewerString("m_spCollisionObject", 
            m_spCollisionObject));
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00573880 XB1.2.1 0x826C1FC0 PC1.2 0x0057D1F0 PC1.1 0x00570F30 PC1.0 0x00564B40 XB1.0 ?.
void NiTListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiProperty> >::FreeAllNodes()
{
    NiTListItem<NiPointer<NiProperty> >* current = m_pkHead;
    while (current)
    {
        NiTListItem<NiPointer<NiProperty> >* item = current;
        current = current->m_pkNext;
        DeleteItem(item);
    }
    m_uiCount = 0;
    m_pkHead = 0;
    m_pkTail = 0;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiTPointerListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiProperty> >::~NiTPointerListBase()
{
    FreeAllNodes();
}

template <class T0, class T1> class NiTListBase;
template <class T0, class T1> class NiTPointerListBase;
template <class T0> class NiTPointerList;

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x007C16B0 XB1.2.1 0x826408F8 PC1.2 0x007D5470 PC1.1 0x006A0450 PC1.0 0x006CD4C0 XB1.0 ?.
void NiTPointerListBase<NiTPointerAllocator<unsigned int>,
    NiPointer<NiProperty> >::AddTail(const NiPointer<NiProperty>& element)
{
    NiTListItem<NiPointer<NiProperty> >* pkNode = static_cast<NiTListItem<NiPointer<NiProperty> >*>(NewItem());
    pkNode->m_element = element;
    pkNode->m_pkNext = 0;
    pkNode->m_pkPrev = m_pkTail;
    if (m_pkTail)
        m_pkTail->m_pkNext = pkNode;
    else
        m_pkHead = pkNode;
    m_pkTail = pkNode;
    m_uiCount++;
}

// FUNCTION PC1.2.1 0x00708540 XB1.2.1 0x825F2710 PC1.2 0x008D3BE0 PC1.1 0x006FD850 PC1.0 0x006FDA40 XB1.0 ?.

// FUNCTION PC1.2.1 0x00707450 XB1.2.1 ? PC1.2 0x008D2B30 PC1.1 0x006FCF80 PC1.0 0x006FD170 XB1.0 ?.

// Out-of-line base destructor, only resetting the vtable.
// FUNCTION PC1.2.1 0x00707440 XB1.2.1 ? PC1.2 0x008D2B20 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiTListBaseNiPropertyDestruct(NiTListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiProperty> >* apList)
{
    apList->NiTListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiProperty> >::~NiTListBase();
}

// FUNCTION PC1.2.1 0x00707C70 XB1.2.1 ? PC1.2 0x008D3310 PC1.1 0x006FCFA0 PC1.0 0x006FD190 XB1.0 ?.

// FUNCTION PC1.2.1 0x00707C80 XB1.2.1 ? PC1.2 0x008D3320 PC1.1 0x006FD870 PC1.0 0x006FDA60 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00707370 XB1.2.1 0x825F1620 PC1.2 0x008D2A50 PC1.1 0x006FCE70 PC1.0 0x006FD020 XB1.0 ?.
void NiAVObject::Update(float fTime, bool bUpdateControllers)
{
    UpdateDownwardPass(fTime, bUpdateControllers);

    if (m_pkParent)
        m_pkParent->UpdateUpwardPass();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIMETRICS_MAIN_INCREMENTUPDATES; +(void)0).
// FUNCTION PC1.2.1 0x00707580 XB1.2.1 0x825F1B50 PC1.2 0x008D2C20 PC1.1 0x006FD1A0 PC1.0 0x006FD390 XB1.0 ?.
void NiAVObject::UpdateDownwardPass(float fTime, bool bUpdateControllers)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    ((void)0);

    if (bUpdateControllers)
        UpdateObjectControllers(fTime);

    UpdateWorldData();
    UpdateWorldBound();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007073A0 XB1.2.1 0x825F1678 PC1.2 0x008D2A80 PC1.1 0x006FCEA0 PC1.0 0x006FD050 XB1.0 ?.
void NiAVObject::UpdateSelected(float fTime)
{
    UpdateSelectedDownwardPass(fTime);

    if (m_pkParent)
        m_pkParent->UpdateUpwardPass();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00709E30 XB1.2.1 ? PC1.2 0x008D5580 PC1.1 - PC1.0 - XB1.0 ?.
void NiAVObject::DoSelectedUpdate(float fTime)
{
    if (GetSelectiveUpdate())
    {
        if (GetSelectiveUpdateRigid())
            UpdateRigidDownwardPass(fTime);
        else 
            UpdateSelectedDownwardPass(fTime);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIMETRICS_MAIN_INCREMENTUPDATES; +(void)0).
// FUNCTION PC1.2.1 0x007075B0 XB1.2.1 0x825F1BB8 PC1.2 0x008D2C50 PC1.1 0x006FD1D0 PC1.0 0x006FD3C0 XB1.0 ?.
void NiAVObject::UpdateSelectedDownwardPass(float fTime)
{
    // NOTE: When changing UpdateDownwardPass, UpdateSelectedDownwardPass,
    // or UpdateRigidDownwardPass, remember to make equivalent changes
    // the all of these functions.

    ((void)0);

    UpdateObjectControllers(fTime, GetSelectiveUpdatePropertyControllers());

    if (GetSelectiveUpdateTransforms())
    {
        UpdateWorldData();
        UpdateWorldBound();
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NIMETRICS_MAIN_INCREMENTUPDATES();).
// FUNCTION PC1.2.1 F0x007075B0 XB1.2.1 ? PC1.2 F0x008D2C50 PC1.1 F0x006FD1D0 PC1.0 F0x006FD3C0 XB1.0 ?.
void NiAVObject::UpdateRigidDownwardPass(float fTime)
{
    UpdateObjectControllers(fTime, GetSelectiveUpdatePropertyControllers());

    if (GetSelectiveUpdateTransforms())
    {
        UpdateWorldData();
        UpdateWorldBound();
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007075F0 XB1.2.1 0x825F1C30 PC1.2 0x008D2C90 PC1.1 0x006FD210 PC1.0 0x006FD400 XB1.0 ?.
void NiAVObject::UpdateControllers(float fTime)
{
    UpdateObjectControllers(fTime);
}

// INIT PC1.2.1 0x00A09BE0 XB1.2.1 ? PC1.2 0x00A05BF0 PC1.1 0x009DBA10 PC1.0 0x009CA3C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FA80 XB1.2.1 0x82A84F80 PC1.2 0x00BA4980 PC1.1 0x00B62000 PC1.0 0x00B48380 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiAVObject, NiObjectNET);

// INIT PC1.2.1 0x00A09C00 XB1.2.1 ? PC1.2 0x00A05C10 PC1.1 0x009DBA30 PC1.0 0x009CA3E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FA00 XB1.2.1 ? PC1.2 0x00BA4900 PC1.1 0x00B61F80 PC1.0 0x00B48300 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiCriticalSection NiAVObject::PropertyStateCrit;

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00707610 XB1.2.1 0x825F1C38 PC1.2 0x008D2CB0 PC1.1 0x006FD220 PC1.0 0x006FD410 XB1.0 ?.
void NiAVObject::UpdateProperties()
{
    // get the property state incident upon the object's parent, or the empty 
    // state if the object is a root
    NiPointer<NiPropertyState> spParentState;
    PropertyStateCrit.Lock();
    if (m_pkParent)
        spParentState = m_pkParent->UpdatePropertiesUpward();
    else
        spParentState = new NiPropertyState;

    // Compute the local state and pass it down the subtree
    UpdatePropertiesDownward(spParentState);
    spParentState = 0;
    PropertyStateCrit.Unlock();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00707D80 XB1.2.1 0x825F2898 PC1.2 0x008D3420 PC1.1 0x006FD890 PC1.0 0x006FDA80 XB1.0 ?.
void NiAVObject::SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid)
{
    // Sets the SelectiveUpdate flag by checking to see if the 
    // object is animated.

    // Sets the SelectiveUpdateTransforms flag if the object has any
    // ancestors with animated transforms.

    // Sets the SelectiveUpdatePropertyControllers flag if the object has
    // any animated property controllers.

    // Sets the SelectiveUpdateRigid flag to true, but returns bRigid 
    // as false if the object has animated transforms.

    bRigid = !HasTransformController();

    if (!bSelectiveUpdateTransforms)
    {
        // set SelectiveUpdateTransforms flag
        // if there are any transform controllers.
        bSelectiveUpdateTransforms = !bRigid;
    }

    // check for any controllers on the properties
    bool bSelectiveUpdatePropertyControllers = HasPropertyController();
    
    if (bSelectiveUpdatePropertyControllers || bSelectiveUpdateTransforms ||
        GetControllers() != NULL)
        bSelectiveUpdate = true;
    else
        bSelectiveUpdate = false;

    SetSelectiveUpdate(bSelectiveUpdate);
    SetSelectiveUpdateTransforms(bSelectiveUpdateTransforms);
    SetSelectiveUpdatePropertyControllers(
        bSelectiveUpdatePropertyControllers);
    SetSelectiveUpdateRigid(true);
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (NiDynamicEffectStatePtr -> NiPointer<NiDynamicEffectState>).
// FUNCTION PC1.2.1 0x00707980 XB1.2.1 0x825F2068 PC1.2 0x008D3020 PC1.1 0x006FD590 PC1.0 0x006FD780 XB1.0 ?.
void NiAVObject::UpdateEffects()
{
    // get the effect state incident upon the object's parent, or NULL (the
    // empty state) if the object is a root
    NiPointer<NiDynamicEffectState> spParentState = NULL;
    if (m_pkParent)
        spParentState = m_pkParent->UpdateEffectsUpward();

    // Compute the local state and pass it down the subtree
    UpdateEffectsDownward(spParentState);
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00707F00 XB1.2.1 0x825F29D8 PC1.2 0x008D35A0 PC1.1 0x006FDA30 PC1.0 0x006FDC20 XB1.0 ?.
void NiAVObject::LoadBinary(NiStream& kStream)
{
    NiObjectNET::LoadBinary(kStream);

    // read native type members
    NiStreamLoadBinary(kStream, m_uFlags);

    if (kStream.GetFileVersion() < 0x0401000B)
    {
        unsigned short usFlags = m_uFlags;
        m_uFlags <<= 1;
        m_uFlags &= ~0x000f;
        usFlags &= 0x0007;
        m_uFlags |= usFlags;
    }

    if (kStream.GetFileVersion() < 0x0401000C)
    {
        unsigned short usFlags = m_uFlags;
        m_uFlags <<= 4;
        m_uFlags &= ~0x00ff;
        usFlags &= 0x000f;
        m_uFlags |= usFlags;

        m_uFlags |= 0x0010;
        m_uFlags |= 0x0020;
        m_uFlags |= 0x0040;
        m_uFlags &= ~0x0080;
    }

    if (kStream.GetFileVersion() < 0x05000001)
    {
        unsigned short usFlags = m_uFlags;
        m_uFlags <<= 1;
        m_uFlags &= ~0x01ff;
        usFlags &= 0x00ff;
        m_uFlags |= usFlags;
    }

    m_kLocal.m_Translate.LoadBinary(kStream);
    m_kLocal.m_Rotate.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_kLocal.m_fScale);

    if (kStream.GetFileVersion() < 0x05000013)
    {
        enum { USE_OBBS = 2, NO_TEST = 4, PROPAGATE_POS = 8 };

        unsigned short usPropagationBits = (m_uFlags >> 1) & 0x7;
        unsigned short usFlags = m_uFlags;
        m_uFlags >>= 3;
        m_uFlags &= 0xFFFE;
        usFlags &= 0x0001;
        m_uFlags |= usFlags;

        NiPoint3 kVel(0.0f, 0.0f, 0.0f);
        kVel.LoadBinary(kStream);

        kStream.ReadMultipleLinkIDs();

        void* pkBV;
        bool bABV;
        if (kStream.GetFileVersion() < 0x04010000)
        {
            NiStreamLoadBinary(kStream, pkBV);
            bABV = (pkBV != 0);
        }
        else
        {
            NiStreamLoadBinary(kStream, bABV);
        }

        if (strcmp(kStream.GetLastLoadedRTTI(), "NiCollisionSwitch") == 0)
        {
            if (GetBit(PROPAGATE_POS) == 0)
                usPropagationBits = NO_TEST;
        }

        if (bABV || kVel != NiPoint3::ZERO || usPropagationBits != USE_OBBS)
        {
            NiObject* pkObj = NiStream::CreateObjectByRTTI("NiCollisionData");

            if (pkObj)
            {
                m_spCollisionObject = (NiCollisionObject*)pkObj;

                size_t kArray[4];
                kArray[0] = (size_t)this;
                kArray[1] = usPropagationBits;
                kArray[2] = bABV;
                kArray[3] = (size_t)&kStream;
                m_spCollisionObject->Initialize((void*)kArray);
            }
        }
    }
    else
    {
        kStream.ReadMultipleLinkIDs();
        kStream.ReadLinkID();
    }

    if (kStream.GetFileVersion() < 0x0A000102)
    {
        kStream.SetLastNiAVObjectFlags(m_uFlags);
        m_uFlags &= 0x3F;
    }

    if (kStream.GetFileVersion() < 0x0A000106)
    {
        if (m_spCollisionObject)
            m_spCollisionObject->Convert(kStream.GetFileVersion(), 0);
    }

    if (kStream.GetFileVersion() < 0x14000004)
        m_uFlags &= 0xFFBF;
    m_uFlags = (UInt16)((m_uFlags & 0xFFEF) | 0xE);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00707B50 XB1.2.1 0x825F2508 PC1.2 0x008D31F0 PC1.1 0x006FD780 PC1.0 0x006FD970 XB1.0 ?.
bool NiAVObject::IsEqual(NiObject* pkObject)
{
    if (!NiObjectNET::IsEqual(pkObject))
        return false;

    NiAVObject* pkAVObject = (NiAVObject*) pkObject;

    if (GetAppCulled() != pkAVObject->GetAppCulled())
        return false;

    if (m_kLocal != pkAVObject->m_kLocal)
        return false;

    unsigned int uiCount0 = m_kPropertyList.GetSize();
    unsigned int uiCount1 = pkAVObject->m_kPropertyList.GetSize();
    if (uiCount0 != uiCount1)
        return false;

    if (uiCount0 > 0)
    {
        NiTListIterator kPos0 = m_kPropertyList.GetHeadPos();
        NiTListIterator kPos1 = pkAVObject->m_kPropertyList.GetHeadPos();
        while (kPos0)
        {
            NiProperty* pkProperty0 = m_kPropertyList.GetNext(kPos0);
            NiProperty* pkProperty1 = 
                pkAVObject->m_kPropertyList.GetNext(kPos1);
            if ((pkProperty0 && !pkProperty1) || 
                (!pkProperty0 && pkProperty1))
            {
                return false;
            }

            if (pkProperty0 && !pkProperty0->IsEqual(pkProperty1))
                return false;
        }
    }

    NiCollisionObject* pkCO1 = GetCollisionObject();
    NiCollisionObject* pkCO2 = pkAVObject->GetCollisionObject();

    if (pkCO1 && pkCO2)
    {
        // The collision objects are involved.
        if (pkCO1->IsEqual(pkCO2) == false)
            return false;
    }
    else
    {
        // If equal, they are NULL
        if (pkCO1 != pkCO2)
            return false;
    }

    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00A26A40 XB1.2.1 ? PC1.2 0x00A272C0 PC1.1 0x009FA600 PC1.0 0x009E8F90 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004A0E50 XB1.2.1 0x821CF560 PC1.2 0x004A0CD0 PC1.1 0x00499380 PC1.0 0x00499410 XB1.0 ?.
NiPointer<NiProperty> NiTPointerListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiProperty> >::Remove(
    const NiPointer<NiProperty>& element)
{
    void* pos = FindPos(element);
    return pos ? RemovePos(pos) : element;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00708560 XB1.2.1 0x825F2760 PC1.2 0x008D3C00 PC1.1 0x006FE080 PC1.0 0x006FE270 XB1.0 ?.
NiPointer<NiProperty> NiAVObject::RemoveProperty(int iType)
{
    if (iType >= 10)
        return 0;
    NiTListIterator kPos = m_kPropertyList.GetHeadPos();
    while (kPos)
    {
        NiPointer<NiProperty> spProperty = m_kPropertyList.GetNext(kPos);
        if (spProperty && spProperty->Type() == iType)
        {
            m_kPropertyList.Remove(spProperty);
            return spProperty;
        }
    }
    return 0;
}

typedef NiTPointerListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiProperty> > NiPropertyListBase;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x004F0F60 XB1.2.1 ? PC1.2 F0x008A2AF0 PC1.1 F0x0085B0D0 PC1.0 F0x004F1FE0 XB1.0 ?.
void* NiPropertyListBase::NewItem()
{
    return ((NiTPointerAllocator<unsigned int>*)&m_uiCount)->Allocate();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007C3190 XB1.2.1 ? PC1.2 F0x006B90A0 PC1.1 F0x0086C870 PC1.0 F0x0086A430 XB1.0 ?.
void NiPropertyListBase::DeleteItem(void* item)
{
    NiTListItem<NiPointer<NiProperty> >* node = static_cast<NiTListItem<NiPointer<NiProperty> >*>(item);
    node->m_element = 0;
    ((NiTPointerAllocator<unsigned int>*)&m_uiCount)->Deallocate(node);
}

typedef NiTListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiProperty> > NiPropertyListTBase;

// Unlinks the head node and returns its element.
// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x004A0480 XB1.2.1 0x826ED768 PC1.2 0x007E0FE0 PC1.1 0x0086C690 PC1.0 0x0086C4C0 XB1.0 ?.
NiPointer<NiProperty> NiTPointerListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiProperty> >::RemoveHead()
{
    NiTListItem<NiPointer<NiProperty> >* pkNode = m_pkHead;
    m_pkHead = m_pkHead->m_pkNext;
    if (m_pkHead)
        m_pkHead->m_pkPrev = 0;
    else
        m_pkTail = 0;
    NiPointer<NiProperty> element = pkNode->m_element;
    DeleteItem(pkNode);
    m_uiCount--;
    return element;
}

// Unlinks the tail node and returns its element.
// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x004A0510 XB1.2.1 0x826D9B70 PC1.2 0x004A0390 PC1.1 0x00498930 PC1.0 0x00498A20 XB1.0 ?.
NiPointer<NiProperty> NiTPointerListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiProperty> >::RemoveTail()
{
    NiTListItem<NiPointer<NiProperty> >* pkNode = m_pkTail;
    m_pkTail = m_pkTail->m_pkPrev;
    if (m_pkTail)
        m_pkTail->m_pkNext = 0;
    else
        m_pkHead = 0;
    NiPointer<NiProperty> element = pkNode->m_element;
    DeleteItem(pkNode);
    m_uiCount--;
    return element;
}

// Unlinks the node at position, advances position to the next node and returns its element.
// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004A0630 XB1.2.1 0x821CF650 PC1.2 0x004A04B0 PC1.1 0x00498D60 PC1.0 0x00498E60 XB1.0 ?.
NiPointer<NiProperty> NiTPointerListBase<NiTPointerAllocator<unsigned int>, NiPointer<NiProperty> >::RemovePos(void*& position)
{
    NiTListItem<NiPointer<NiProperty> >* pkNode = static_cast<NiTListItem<NiPointer<NiProperty> >*>(position);
    if (pkNode == m_pkHead)
    {
        position = pkNode->m_pkNext;
        return RemoveHead();
    }
    if (pkNode == m_pkTail)
    {
        position = 0;
        return RemoveTail();
    }
    NiTListItem<NiPointer<NiProperty> >* pkPrev = pkNode->m_pkPrev;
    NiTListItem<NiPointer<NiProperty> >* pkNext = pkNode->m_pkNext;
    position = pkNext;
    if (pkPrev)
        pkPrev->m_pkNext = pkNext;
    if (pkNext)
        pkNext->m_pkPrev = pkPrev;
    NiPointer<NiProperty> element = pkNode->m_element;
    DeleteItem(pkNode);
    m_uiCount--;
    return element;
}

// Retail list destructors for lists held by shader code. Emitted from Bethesda shader code (built with C++ EH).

extern float g_afLightSlotOutput[3][4];

// Name src: EXE.
// FUNCTION PC1.2.1 0x007C1740 XB1.2.1 ? PC1.2 0x004A0300 PC1.1 0x008671C0 PC1.0 0x00867040 XB1.0 ?.
template NiPointer<NiRefObject> NiTPointerListBase<NiTPointerAllocator<UInt32>, NiPointer<NiRefObject> >::RemoveHead();

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 F0x007AA860 XB1.2.1 ? PC1.2 F0x008D43B0 PC1.1 F0x004340B0 PC1.0 F0x006D28B0 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 F0x007AA860 XB1.2.1 ? PC1.2 F0x008D43B0 PC1.1 F0x004340B0 PC1.0 F0x006D28B0 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 F0x007C17D0 XB1.2.1 ? PC1.2 F0x007D5590 PC1.1 F0x0086A600 PC1.0 F0x0086A470 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 F0x007C17D0 XB1.2.1 ? PC1.2 F0x007D5590 PC1.1 F0x0086A600 PC1.0 F0x0086A470 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 F0x006AA320 XB1.2.1 ? PC1.2 F0x004FB570 PC1.1 F0x00859B00 PC1.0 F0x00856300 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 F0x004A0E50 XB1.2.1 ? PC1.2 F0x004A0CD0 PC1.1 F0x00499380 PC1.0 F0x00499410 XB1.0 ?.
// FUNCTION PC1.2.1 F0x007C17D0 XB1.2.1 ? PC1.2 F0x007D5590 PC1.1 F0x0086A600 PC1.0 F0x0086A470 XB1.0 ?.
template <>
NiPointer<NiRefObject> NiTPointerListBase<NiTPointerAllocator<UInt32>, NiPointer<NiRefObject> >::RemovePos(
    NiTListIterator& pos)
{
    if (pos == m_pkHead)
    {
        pos = pos->m_pkNext;
        return RemoveHead();
    }
    if (pos == m_pkTail)
    {
        pos = 0;
        return RemoveTail();
    }
    NiTListItem<NiPointer<NiRefObject> >* pkNode = pos;
    NiTListItem<NiPointer<NiRefObject> >* pkPrev = pkNode->m_pkPrev;
    NiTListItem<NiPointer<NiRefObject> >* pkNext = pkNode->m_pkNext;
    pos = pkNext;
    if (pkPrev)
        pkPrev->m_pkNext = pkNext;
    if (pkNext)
        pkNext->m_pkPrev = pkPrev;
    NiPointer<NiRefObject> element = pkNode->m_element;
    DeleteItem(pkNode);
    --m_uiCount;
    return element;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void NiAVObject::ApplyTransform(class NiMatrix3 const &,class NiPoint3 const &,bool)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void NiAVObject::UpdatePropertiesDownward(class NiPropertyState * pkParentState)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void NiAVObject::UpdateEffectsDownward(class NiDynamicEffectState * pkParentState)
{
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void NiAVObject::OnVisible(class NiCullingProcess &)
{
}


// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiAVObject::UpdateNodeBound()
{
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00499380 PC1.0 F0x00499410 XB1.0 ?.
#endif
