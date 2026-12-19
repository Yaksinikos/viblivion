// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Tile3D.cpp).
#include "BSShared/BSCloningProcess.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Tile3D.h"

#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TES.h"
#include "TESShared/TESObjectREFR.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x0058FF50 XB1.2.1 0x822F1070 PC1.2 0x0058FEB0 PC1.1 0x00582F40 PC1.0 0x00583370 XB1.0 ?.
Tile3D::Tile3D()
{
    pModel = 0;
    pAniManager = 0;
    pCurrentSequence = 0;
    fTime = -1.0f;
}

// FUNCTION PC1.2.1 0x0058FFE0 XB1.2.1 0x822F1148 PC1.2 0x0058FF40 PC1.1 0x00582FD0 PC1.0 0x00583400 XB1.0 ?.

// FUNCTION PC1.2.1 0x00590670 XB1.2.1 ? PC1.2 0x005905D0 PC1.1 0x00583840 PC1.0 0x00583A00 XB1.0 ?.
Tile3D::~Tile3D()
{
    pModelLoader->ReleaseFile(pFilename.m_data);
    if (!bReleased)
        Release();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005905F0 XB1.2.1 0x822F12E8 PC1.2 0x00590550 PC1.1 0x005835D0 PC1.0 0x00583790 XB1.0 ?.
void Tile3D::Init(Tile* apParent, const char* apName, Tile* apReplacedTile)
{
    Tile::Init(apParent, apName, apReplacedTile);
    Set(Tile::eRed, 255.0f);
    Set(Tile::eGreen, 255.0f);
    Set(Tile::eBlue, 255.0f);
    Set(Tile::eAlpha, 255.0f);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool Tile3D::FindManagerNode(NiNode* apNode)
{
    NiControllerManager* pManager = (NiControllerManager*)apNode->GetController(&NiControllerManager::ms_RTTI);
    if (pManager)
    {
        pAniManager = pManager;
        return true;
    }
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00590C20 XB1.2.1 0x822F1398 PC1.2 0x00590B80 PC1.1 0x00583BE0 PC1.0 0x00583DA0 XB1.0 ?.
NiNode* Tile3D::MakeNode()
{
    if (pModel)
    {
        pModel->m_pkParent = 0;
        if (pModel)
            delete pModel;
    }
    pModel = new NiNode(0);
    NiNode* pparent = pParent->GetParentModel();
    if (!pparent)
        pparent = InterfaceManager::Instance(false, true)->GetInterfaceRoot();
    pparent->AttachChild(pModel, true);
    UpdateNIF();
    pModel->AddExtraData(new Tile::Extra(this, pModel));
    return pModel;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00590970 XB1.2.1 0x822F14F0 PC1.2 0x005908D0 PC1.1 0x005838E0 PC1.0 0x00583AA0 XB1.0 ?.
void Tile3D::UpdateNIF()
{
    const char* pName = GetString(Tile::eFilename);
    if (strstr(pName, "\\Data"))
    {
        const char* pFile = GetString(Tile::eFilename);
        pFilename.SPrintF("%s", pFile);
    }
    else
    {
        const char* pFile = GetString(Tile::eFilename);
        pFilename.SPrintF("%s\\Menus\\%s", "Meshes", pFile);
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.2 change: menu models are loaded as markers.
    NiNode* pnif = pModelLoader->LoadFile(pFilename.String(), true, NiBSLODNode::LOD_MULT_NONE, 0);
#else
    NiNode* pnif = pModelLoader->LoadFile(pFilename.String(), false, NiBSLODNode::LOD_MULT_NONE, 0);
#endif
    if (!pnif)
    {
        Warning("Missing NIF for animated menu object: %s", pFilename.String());
        return;
    }
    if (pnif->GetParent())
    {
        BSCloningProcess cloneData(1.0f);
        if (HasMorpherController(pnif))
            pnif = (NiNode*)tes->CreateDeepCopySameTextures(pnif, cloneData);
        else
            pnif = (NiNode*)pnif->Clone(cloneData);
    }
    FindManagerNode(pnif);
    for (;;)
    {
        if (!pModel->GetAt(0))
            break;
        NiPointer<NiAVObject> spChild = pModel->DetachChildAt(0);
    }
    RemoveProperties(pnif);
    NiMaterialProperty* pmaterial = new NiMaterialProperty();
    pmaterial->SetAlpha(0.0f);
    pmaterial->SetEmittance(NiColor(1.0f, 1.0f, 1.0f));
    pnif->AttachProperty(pmaterial);
    pnif->AttachProperty(InterfaceManager::Instance(false, true)->GetAlphaProp());
    pModel->AttachChild(pnif, true);
    Set(Tile::eLocus, 2.0f);
    pModel->SetAppCulled(GetFloat(Tile::eVisible) == 1.0f);
    pModel->UpdateEffects();
    pModel->UpdateProperties();
    bfNeedsUpdate = bfNeedsUpdate ^ 0x40 | 9;
    InterfaceManager::Instance(false, true)->bNeedToUpdate = 1;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00590810 XB1.2.1 0x822F18E0 PC1.2 0x00590770 PC1.1 0x005836F0 PC1.0 0x005838B0 XB1.0 ?.
void Tile3D::RemoveProperties(NiNode* pTarget)
{
    pTarget->RemoveProperty(NiProperty::MATERIAL);
    pTarget->RemoveProperty(NiProperty::ALPHA);
    pTarget->CompactChildArray();
    for (UInt32 a = 0; a < pTarget->GetChildCount(); a++)
    {
        NiAVObject* pobj = pTarget->GetAt(a);
        if (pobj)
        {
            pobj->RemoveProperty(NiProperty::MATERIAL);
            pobj->RemoveProperty(NiProperty::ALPHA);
            NiNode* pn = pobj->IsNode();
            if (pn)
                RemoveProperties(pn);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00590720 XB1.2.1 0x822F1A80 PC1.2 0x00590680 PC1.1 0x00583BC0 PC1.0 0x00583D80 XB1.0 ?.
Tile* Tile3D::PostParse(SInt32 aiTrait, float afValue, const char* axString)
{
    if (aiTrait == 0xFDE)
        pCurrentName.Set("", 0);
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00590740 XB1.2.1 0x822F1AC0 PC1.2 0x005906A0 PC1.1 0x00583640 PC1.0 0x00583800 XB1.0 ?.
bool Tile3D::PlaySequence(const char* apSequenceName)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // the render thread updates this tile's sequence
#endif
    if (pModel && pAniManager && apSequenceName)
    {
        typedef NiTMapBase<NiTPointerAllocator<UInt32>, const char*, NiControllerSequence*> IndexMapBase;
        NiControllerSequence* uiValue;
        if (pAniManager->m_kStringMap.GetAt(apSequenceName, uiValue))
        {
            NiControllerSequence* pSequence = (NiControllerSequence*)uiValue;
            if (pSequence)
            {
                if (pCurrentSequence)
                {
                    if (pCurrentSequence->GetState() == NiControllerSequence::ANIMATING)
                        UpdateSequence(99999.0f);
                    pCurrentSequence->Deactivate(0.0f, false);
                }
                if (pSequence->GetState() != NiControllerSequence::INACTIVE)
                    pSequence->Deactivate(0.0f, false);
                if (pAniManager->ActivateSequence(pSequence, 0, true, 1.0f, 0.0f, 0))
                {
                    pAniManager->SetActive(true);
                    pCurrentSequence = pSequence;
                    return true;
                }
            }
        }
        return false;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00590D20 XB1.2.1 0x822F1BE8 PC1.2 0x00590C80 PC1.1 0x00583CD0 PC1.0 0x00583E90 XB1.0 ?.
bool Tile3D::UpdateSequence(float afValue)
{
    BSStringT<char> xstr(GetString(Tile::eAnimation));
    char* pName = xstr.m_data;
    if ((pCurrentName.m_data || pName) && pCurrentName.CompareI(pName))
    {
        pCurrentName.Set(pName, 0);
        if (pCurrentName.Length() && !PlaySequence(pCurrentName.m_data))
            pCurrentName.Free();
    }
    if (!pModel || !pAniManager || GetFloat(Tile::eVisible) == 1.0f)
        return false;
    if (GetFloat(Tile::eVisible) == 1.0f)
        pModel->m_uFlags |= 1;
    NiControllerSequence* pSequence = pCurrentSequence;
    if (!pSequence)
        return false;
    float fOffset = pSequence->GetOffset();
    if (fOffset == -NI_INFINITY)
        pModel->Update(0.0f, true);
    else if (!(afValue != -1.0f))
    {
        float ftime = pSequence->GetLastTime();
        pModel->Update(ftime + appTimer.GetSeconds(), true);
        if (BSAnimGroupSequence::PlaySounds(pCurrentSequence, 0))
        {
            pAniManager->DeactivateSequence(pCurrentSequence, 0.0f);
            pCurrentSequence = 0;
            pAniManager->SetActive(false);
        }
    }
    else
    {
        pModel->Update(afValue, true);
    }
    return true;
}
