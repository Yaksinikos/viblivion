// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FaceGen/BSFaceGenNiNode.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include "TESShared/BSBipNode.h"
#ifdef VIBLIVION
#include "TESShared/BSTimer.h"
#endif
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenMorph.h"
#include "TESShared/FaceGen/BSFaceGenMorphData.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "SDK/FaceGen/FanControls.hpp"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"

extern SettingT<INISettingCollection> bDisableHeadTracking;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0055CEF0 XB1.2.1 0x822BE0B8 PC1.2 0x007E6750 PC1.1 0x00551470 PC1.0 F0x00895BD0 XB1.0 ?.
BSFaceGenAnimationData* BSFaceGenNiNode::GetAnimationData() const { return spAnimationData; }
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0055CE90 XB1.2.1 0x822B66E8 PC1.2 0x0055D3B0 PC1.1 0x00551410 PC1.0 0x005519F0 XB1.0 ?.
bool BSFaceGenNiNode::GetAnimationUpdate() const { return bAnimationUpdate; }
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055CEA0 XB1.2.1 0x822B66E0 PC1.2 0x0055D3C0 PC1.1 0x00551420 PC1.0 0x00551A00 XB1.0 ?.
void BSFaceGenNiNode::SetAnimationUpdate(bool abUpdate) { bAnimationUpdate = abUpdate; }
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0055CEB0 XB1.2.1 0x822B66D8 PC1.2 0x0055D3D0 PC1.1 0x00551430 PC1.0 0x00551A10 XB1.0 ?.
bool BSFaceGenNiNode::GetApplyRotToParent() const { return bApplyRotationToParent; }
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055CEC0 XB1.2.1 0x822B66D0 PC1.2 0x0055D3E0 PC1.1 0x00551440 PC1.0 0x00551A20 XB1.0 ?.
void BSFaceGenNiNode::SetApplyRotToParent(bool abApply) { bApplyRotationToParent = abApply; }
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0055CED0 XB1.2.1 0x822B66C8 PC1.2 0x0055D3F0 PC1.1 0x00551450 PC1.0 0x00551A30 XB1.0 ?.
bool BSFaceGenNiNode::GetFixedNormals() const { return bFixedNormals; }
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055CEE0 XB1.2.1 0x822B66C0 PC1.2 0x0055D400 PC1.1 0x00551460 PC1.0 0x00551A40 XB1.0 ?.
void BSFaceGenNiNode::SetFixedNormals(bool abFixedNormals) { bFixedNormals = abFixedNormals; }

// FUNCTION PC1.2.1 0x0055D190 XB1.2.1 0x822B4D98 PC1.2 0x0055D6A0 PC1.1 0x005516F0 PC1.0 0x00551CC0 XB1.0 ?.

// Geometry and morph source handed to the morph appliers.
// Type location src: inferred.
// CLASS FaceGenUpdateData. Name src: OR PDB
struct FaceGenUpdateData
{
    NiTriBasedGeom* ptri;                  // 00. Name src: OR PDB
    NiGeometryDataIteratorNiPoint3 iter;   // 04. Name src: OR PDB
    BSFaceGenMorphDataHead* pmorph;     // 10. Name src: OR PDB
    BSFaceGenBaseMorphExtraData* pmorphBase;   // 14. Name src: OR PDB
    UInt32 ivertCount;                         // 18. Name src: OR PDB
    bool bbaseApplied;                        // 1C. Name src: OR PDB
};

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0055C850 XB1.2.1 0x822B4E80 PC1.2 0x0055CD70 PC1.1 0x00550EC0 PC1.0 0x005514A0 XB1.0 ?.
void BSFaceGenNiNode::ApplyFacialExpressions(FaceGenUpdateData& arObjData)
{
    for (SInt32 i = 0; i < 13; i++)
    {
        float fWeight = ((BSFaceGenAnimationData*)GetAnimationData())->GetExpressionValue((BS_FACEGEN_EXPRESSION)i);
        if (fWeight > 0.0f && fWeight <= 1.0f && arObjData.pmorph->GetExpressionMorph((BS_FACEGEN_EXPRESSION)i))
        {
            if (!arObjData.bbaseApplied)
            {
                BSFaceGenManager::RefreshMeshFromBaseMorphExtraData(arObjData.ptri, arObjData.iter);
                arObjData.bbaseApplied = true;
            }
            arObjData.pmorph->GetExpressionMorph((BS_FACEGEN_EXPRESSION)i)->ApplyMorph(arObjData.iter, arObjData.ivertCount, arObjData.pmorphBase, fWeight);
        }
    }
}

// FUNCTION PC1.2.1 0x0055CD70 XB1.2.1 0x822B4CE8 PC1.2 0x0055D290 PC1.1 0x00551300 PC1.0 0x005518E0 XB1.0 ?.
BSFaceGenNiNode::BSFaceGenNiNode() : NiNode(0)
{
    bFixedNormals = 0;
    bForceBaseMorph = 0;
    bAnimationUpdate = 1;
    bRotatedLastUpdate = true;
    bApplyRotationToParent = 0;
    fLastTime = -1.0f;
    bUsingLoResHead = false;
    bIAmPlayerCharacter = false;
    spAnimationData = 0;
    BaseRotation = NiMatrix3::IDENTITY;
    bIAmInDialouge = false;
    pActor = 0;
}

// FUNCTION PC1.2.1 0x0055CF50 XB1.2.1 ? PC1.2 0x0055D460 PC1.1 0x005514D0 PC1.0 0x00551AA0 XB1.0 ?.
BSFaceGenNiNode::~BSFaceGenNiNode()
{
    pActor = 0;
}

// Name src: Gamebryo. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0055CFE0 XB1.2.1 0x822B5E00 PC1.2 0x0055D4F0 PC1.1 0x00551550 PC1.0 0x00551B20 XB1.0 ?.
void BSFaceGenNiNode::CopyMembers(BSFaceGenNiNode* apDest, NiCloningProcess& arCloneData)
{
    if (!apDest)
        return;
    NiNode::CopyMembers(apDest, arCloneData);
    apDest->spAnimationData = spAnimationData;
    apDest->BaseRotation = BaseRotation;
    apDest->bForceBaseMorph = bForceBaseMorph;
    apDest->bFixedNormals = bFixedNormals;
    apDest->bAnimationUpdate = bAnimationUpdate;
    apDest->bRotatedLastUpdate = bRotatedLastUpdate;
    apDest->fLastTime = fLastTime;
    apDest->bUsingLoResHead = bUsingLoResHead;
    apDest->bIAmPlayerCharacter = bIAmPlayerCharacter;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0055C900 XB1.2.1 0x822B4F88 PC1.2 0x0055CE20 PC1.1 0x00550F60 PC1.0 0x00551540 XB1.0 ?.
void BSFaceGenNiNode::ApplyFacialModifiers(FaceGenUpdateData& arObjData)
{
    for (SInt32 emod = 0; emod < 17; emod++)
    {
        float feyeSetNeg;
        float feyeSetPos;
        float fval;
        switch (emod)
        {
        case 8:
        case 11:
            BSFaceGenManager::FixExclusiveValues(((BSFaceGenAnimationData*)GetAnimationData())->GetModifierValue(BS_FG_MODIFIER_LOOK_DOWN),
                ((BSFaceGenAnimationData*)GetAnimationData())->GetModifierValue(BS_FG_MODIFIER_LOOK_UP), feyeSetNeg, feyeSetPos);
            fval = (emod == 8) ? feyeSetNeg : feyeSetPos;
            break;
        case 9:
        case 10:
            BSFaceGenManager::FixExclusiveValues(((BSFaceGenAnimationData*)GetAnimationData())->GetModifierValue(BS_FG_MODIFIER_LOOK_LEFT),
                ((BSFaceGenAnimationData*)GetAnimationData())->GetModifierValue(BS_FG_MODIFIER_LOOK_RIGHT), feyeSetNeg, feyeSetPos);
            fval = (emod == 9) ? feyeSetNeg : feyeSetPos;
            break;
        case 14:
        case 15:
        case 16:
            continue;
        default:
            fval = ((BSFaceGenAnimationData*)GetAnimationData())->GetModifierValue((BS_FACEGEN_MODIFIER)emod);
            break;
        }
        if (fval > 0.0f && fval <= 1.0f && arObjData.pmorph->GetModifierMorph((BS_FACEGEN_MODIFIER)emod))
        {
            if (!arObjData.bbaseApplied)
            {
                BSFaceGenManager::RefreshMeshFromBaseMorphExtraData(arObjData.ptri, arObjData.iter);
                arObjData.bbaseApplied = true;
            }
            arObjData.pmorph->GetModifierMorph((BS_FACEGEN_MODIFIER)emod)->ApplyMorph(arObjData.iter, arObjData.ivertCount, arObjData.pmorphBase, fval);
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0055CAA0 XB1.2.1 0x822B5200 PC1.2 0x0055CFC0 PC1.1 0x005510F0 PC1.0 0x005516D0 XB1.0 ?.
void BSFaceGenNiNode::ApplyFacialPhonemes(FaceGenUpdateData& arObjData)
{
    for (SInt32 i = 0; i < 16; i++)
    {
        float fWeight = ((BSFaceGenAnimationData*)GetAnimationData())->GetPhonemeValue((BS_FACEGEN_PHONEME)i);
        if (fWeight > 0.0f && fWeight <= 1.0f && arObjData.pmorph->GetPhonemeMorph((BS_FACEGEN_PHONEME)i))
        {
            if (!arObjData.bbaseApplied)
            {
                BSFaceGenManager::RefreshMeshFromBaseMorphExtraData(arObjData.ptri, arObjData.iter);
                arObjData.bbaseApplied = true;
            }
            arObjData.pmorph->GetPhonemeMorph((BS_FACEGEN_PHONEME)i)->ApplyMorph(arObjData.iter, arObjData.ivertCount, arObjData.pmorphBase, fWeight);
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0055CB50 XB1.2.1 0x822B5308 PC1.2 0x0055D070 PC1.1 0x00551190 PC1.0 0x00551770 XB1.0 ?.
void BSFaceGenNiNode::ApplyFacialCustomMorphs(FaceGenUpdateData& arObjData)
{
    float fWeight = ((BSFaceGenAnimationData*)GetAnimationData())->GetCustomMorphValue(BS_FG_CUSTOM_MORPH_VAMPIRISM);
    if (fWeight > 0.0f && fWeight <= 1.0f && arObjData.pmorph->GetCustomMorph(BS_FG_CUSTOM_MORPH_VAMPIRISM))
    {
        if (!arObjData.bbaseApplied)
        {
            BSFaceGenManager::RefreshMeshFromBaseMorphExtraData(arObjData.ptri, arObjData.iter);
            arObjData.bbaseApplied = true;
        }
        arObjData.pmorph->GetCustomMorph(BS_FG_CUSTOM_MORPH_VAMPIRISM)->ApplyMorph(arObjData.iter, arObjData.ivertCount, arObjData.pmorphBase, fWeight);
    }
}

// Name src: Gamebryo. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0055D8C0 XB1.2.1 0x822B5DA0 PC1.2 0x0055DDD0 PC1.1 0x00551DF0 PC1.0 0x005523B0 XB1.0 ?.
NiObject* BSFaceGenNiNode::CreateClone(NiCloningProcess& arCloneData)
{
    BSFaceGenNiNode* pnode = new BSFaceGenNiNode;
    CopyMembers(pnode, arCloneData);
    return pnode;
}

// INIT PC1.2.1 0x009F8ED0 XB1.2.1 ? PC1.2 0x009F8BF0 PC1.1 0x009C5390 PC1.0 0x009B6C10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39DB8 XB1.2.1 0x82AF2D70 PC1.2 0x00B39DB8 PC1.1 0x00AF977C PC1.0 0x00AE0724 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSFaceGenNiNode, NiNode);

// Node the face-gen heads look at.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0055CBF0 XB1.2.1 ? PC1.2 0x0055D110 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const NiPoint3& BSFaceGenManager::GetCameraPosition()
{
    if (BSFaceGenManager::pWorldCamera)
        return BSFaceGenManager::pWorldCamera->GetWorldTranslate();
    return NiPoint3::ZERO;
}

// LOD distance setting (fLodDistance:LOD) value.

// Picks the head LOD by distance to the look-at node, or forced by aiForce.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0055CC60 XB1.2.1 0x822B5798 PC1.2 0x0055D180 PC1.1 0x00551220 PC1.0 0x00551800 XB1.0 ?.
void BSFaceGenNiNode::CheckLOD(BS_FACEGEN_LOD aiForceLOD)
{
    NiPoint3 cameraloc = BSFaceGenManager::GetCameraPosition();
    float fDist = (cameraloc - GetWorldTranslate()).Length();
    if ((fDist > BSFaceGenManager::GetLodDistance() + 10.0f && !bUsingLoResHead) || aiForceLOD == BS_FACEGEN_LOD_LOW)
        BSFaceGenManager::ReplaceFaceMeshLOD(this, 0);
    else if ((fDist < BSFaceGenManager::GetLodDistance() - 10.0f && bUsingLoResHead) || aiForceLOD == BS_FACEGEN_LOD_HIGH)
        BSFaceGenManager::ReplaceFaceMeshLOD(this, 1);
}

// Talking distance setting (fTalkingDistance:LOD) value.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055CC10 XB1.2.1 0x822B4E18 PC1.2 0x0055D130 PC1.1 0x00550E70 PC1.0 0x00551450 XB1.0 ?.
void BSFaceGenNiNode::SetBaseRotation(NiMatrix3& aRot)
{
    BaseRotation = aRot;
    bRotatedLastUpdate = true;
    SetRotate(GetBaseRotation());
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0055D1B0 XB1.2.1 0x822B53F8 PC1.2 0x0055D6C0 PC1.1 0x00551710 PC1.0 0x00551CE0 XB1.0 ?.
void BSFaceGenNiNode::UpdateAllChildrenMorphData(bool abChanged)
{
    FaceGenUpdateData objdata;
    objdata.iter.m_pvCurrentPosition = 0;
    objdata.iter.m_iStride = 0;
    objdata.iter.m_bCompressed = false;
    UInt32 iobjCount = GetArrayCount();
    for (UInt32 i = 0; i < iobjCount; i++)
    {
        objdata.bbaseApplied = false;
        NiAVObject* pobj = GetAt(i);
        if (!pobj)
            continue;
        objdata.ptri = pobj->IsTriBasedGeom();
        if (!objdata.ptri || !objdata.ptri->GetModelData())
            continue;
        objdata.pmorph = BSFaceGenManager::GetFaceGenMorphDataHead(objdata.ptri);
        if (!objdata.pmorph)
            continue;
        objdata.pmorphBase = BSFaceGenManager::GetFaceGenBaseMorphExtraData(objdata.ptri);
        if (!objdata.pmorphBase)
            continue;
        if (!objdata.ptri->GetModelData()->LockPackedVertexData(true))
            continue;
        objdata.ptri->GetModelData()->GetVerticesIterator(objdata.iter);
        objdata.ivertCount = objdata.ptri->GetModelData()->GetVertexCount();
        if (abChanged || bForceBaseMorph)
        {
            BSFaceGenManager::RefreshMeshFromBaseMorphExtraData(objdata.ptri, objdata.iter);
            objdata.bbaseApplied = true;
            bForceBaseMorph = false;
        }
#if OBLIVION_VERSION < OBLIVION_1_1_425
        NiPoint3 cameraloc = BSFaceGenManager::GetCameraPosition();
        float dist = (cameraloc - GetWorldTranslate()).Length();
        float morphdist = BSFaceGenManager::GetLodDistance();
        float talkdist = BSFaceGenManager::GetTalkingLodDistance();
        if (Main::GetSceneIsComplex())
        {
            morphdist *= 0.25f;
            talkdist *= 0.25f;
        }
        bool bmodAdded = false;
        bool bphoAdded = false;
        if (dist <= talkdist + 10.0f || bIAmInDialouge || Interface::GetMenuMode())
        {
            ApplyFacialPhonemes(objdata);
            bphoAdded = true;
            if (dist <= morphdist + 10.0f || bIAmInDialouge || Interface::GetMenuMode())
            {
                ApplyFacialExpressions(objdata);
                ApplyFacialModifiers(objdata);
                ApplyFacialCustomMorphs(objdata);
                bmodAdded = true;
            }
        }
#else // 1.1 change: the modifier distance test moved before the phonemes.
        bool bmodAdded = false;
        bool bphoAdded = false;
        NiPoint3 cameraloc = BSFaceGenManager::GetCameraPosition();
        float dist = (cameraloc - GetWorldTranslate()).Length();
        float morphdist = BSFaceGenManager::GetLodDistance();
        float talkdist = BSFaceGenManager::GetTalkingLodDistance();
        if (Main::GetSceneIsComplex())
        {
            morphdist *= 0.25f;
            talkdist *= 0.25f;
        }
        bool bdomodifiers = false;
        if (dist <= talkdist + 10.0f || bIAmInDialouge || Interface::GetMenuMode())
        {
            if (dist <= morphdist + 10.0f || bIAmInDialouge || Interface::GetMenuMode())
                bdomodifiers = true;
            ApplyFacialPhonemes(objdata);
            bphoAdded = true;
            if (bdomodifiers)
            {
                ApplyFacialExpressions(objdata);
                ApplyFacialModifiers(objdata);
                ApplyFacialCustomMorphs(objdata);
                bmodAdded = bphoAdded;
            }
        }
#endif
        if (((BSFaceGenAnimationData*)GetAnimationData())->GetDead())
        {
            if (!bmodAdded && ((BSFaceGenAnimationData*)GetAnimationData())->GetModifierValue(BS_FG_MODIFIER_BLINK_LEFT) > 0.0f && m_pkParent->IsFadeNode())
                ApplyFacialModifiers(objdata);
        }
        else if (!bphoAdded && dist > BSFaceGenManager::GetLodDistance() - 10.0f)
        {
            ((BSFaceGenAnimationData*)GetAnimationData())->ResetCurrentMorphs(0.0f, 1, 1, 1, 1, 0);
        }

#ifdef VIBLIVION
        FaceGenHoldChanged(objdata.ptri->GetModelData());
#endif
        objdata.ptri->GetModelData()->UnlockPackedVertexData();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055D090 XB1.2.1 0x822B65C8 PC1.2 0x0055D5A0 PC1.1 0x005515F0 PC1.0 0x00551BC0 XB1.0 ?.
void BSFaceGenNiNode::FixSkinInstances(NiNode* apRoot, bool abWarnOnFail)
{
    if (!apRoot)
        return;
    UInt32 iobjCount = GetArrayCount();
    for (UInt32 iobj = 0; iobj < iobjCount; ++iobj)
    {
        NiAVObject* pChild = GetAt(iobj);
        if (!pChild)
            continue;
        NiTriBasedGeom* ptri = pChild->IsTriBasedGeom();
        if (!ptri)
            continue;
        NiSkinInstance* pskin = ((NiGeometry*)ptri)->GetSkinInstance();
        if (!pskin)
            continue;
        if (!pskin->GetSkinData())
            continue;
        NiSkinData* pData = pskin->GetSkinData();
        NiAVObject* const* pobjTemp = pskin->GetBones();
        UInt32 iboneCount = pData->GetBoneCount();
        if (pobjTemp && iboneCount)
        {
            for (UInt32 j = 0; j < iboneCount; ++j)
            {
                NiAVObject* pbone = apRoot->GetObjectByName(pobjTemp[j]->GetName());
                if (pbone)
                    pskin->SetBone(j, pbone);
                else if (abWarnOnFail)
                    Warning("Could not find bone \"%s\" for the head node.", pobjTemp[j]->GetName());
            }
            pskin->SetRootParent(this);
        }
    }
}

// Frame time of the last update.
// GLOBAL PC1.2.1 0x00B39DB0 XB1.2.1 ? PC1.2 0x00B39DB0 PC1.1 0x00AF9758 PC1.0 0x00AE0700 XB1.0 ?. Name src: OR PDB
UInt32 iCurrentFaceGenTime;
// Frame time of the update before.
// GLOBAL PC1.2.1 0x00B39DB4 XB1.2.1 ? PC1.2 0x00B39DB4 PC1.1 0x00AF9754 PC1.0 0x00AE06FC XB1.0 ?. Name src: OR PDB
UInt32 iLastFaceGenTime;
// GLOBAL PC1.2.1 0x00B3BD00 XB1.2.1 0x82AF34FC PC1.2 0x00B3BD00 PC1.1 0x00AFE438 PC1.0 0x00AE4C60 XB1.0 ?. Name src: inferred
extern ProcessLists g_processManager;

// Advances the face animation by the frame time, turns the head of the parent toward its tracking target and
// remorphs the face geometry when the animation changed and the actor is close enough to be seen.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055D4C0 XB1.2.1 0x822B5880 PC1.2 0x0055D9D0 PC1.1 0x00551A10 PC1.0 0x00551FD0 XB1.0 ?.
void BSFaceGenNiNode::UpdateDownwardPass(float afTime, bool abUpdateControllers)
{
    if (GetAppCulled())
    {
        NiNode::UpdateDownwardPass(afTime, abUpdateControllers);
        return;
    }
    ((BSFaceGenAnimationData*)GetAnimationData())->GetDead();
    if (BSFaceGenManager::GetUseLOD() && !bIAmPlayerCharacter && afTime > 0.0f)
        CheckLOD(BS_FACEGEN_LOD_NONE);
    if (GetAnimationData() && (abUpdateControllers || ((BSFaceGenAnimationData*)GetAnimationData())->GetMustUpdate())
        && (fLastTime != afTime
            || (GetAnimationData() && ((BSFaceGenAnimationData*)GetAnimationData())->GetMustUpdate())))
    {
        fLastTime = afTime;
        bool bchanged;
        if (bAnimationUpdate && ((BSFaceGenAnimationData*)GetAnimationData())->ShouldHeadTrack())
        {
            ((BSFaceGenAnimationData*)GetAnimationData())->SetMustUpdate(false);
            bchanged = ((BSFaceGenAnimationData*)GetAnimationData())->Update((iCurrentFaceGenTime - iLastFaceGenTime) * 0.001f);
        }
        else
            bchanged = ((BSFaceGenAnimationData*)GetAnimationData())->GetChangedLastUpdate();
        if (bAnimationUpdate && ((BSFaceGenAnimationData*)GetAnimationData())->ShouldHeadTrack() && bApplyRotationToParent && !bDisableHeadTracking.uValue.b)
        {
            NiNode* pParent = m_pkParent;
            NiMatrix3 rotmods = NiMatrix3::IDENTITY;
            NiMatrix3 rottrack = NiMatrix3::IDENTITY;
#ifdef VIBLIVION
            // Match the body's frame delta. The FaceGen clock can stand still for several frames at high FPS.
            rottrack = ((BSFaceGenAnimationData*)GetAnimationData())->GetHeadTrackRotation(appTimer.GetSeconds(), pParent);
#else
            rottrack = ((BSFaceGenAnimationData*)GetAnimationData())->GetHeadTrackRotation((iCurrentFaceGenTime - iLastFaceGenTime) * 0.001f, pParent);
#endif
            ((BSFaceGenAnimationData*)GetAnimationData())->GetModifierValuesAsRotation(rotmods);
            NiNode* pRotated = m_pkParent;
            pRotated->SetWorldRotate(pRotated->GetWorldRotate() * rottrack * rotmods);
            ((BSBipNode*)m_pkParent)->UpdateNodeButSkip(0.0f, false, this);
            bool beyeTrackingChanged = ((BSFaceGenAnimationData*)GetAnimationData())->UpdateEyeTracking((iCurrentFaceGenTime - iLastFaceGenTime) * 0.001f, m_pkParent);
            if (bchanged || beyeTrackingChanged)
                bchanged = true;
        }
        SetRotate(GetBaseRotation());

        if (bchanged
            && (((BSFaceGenAnimationData*)GetAnimationData())->GetDead()
                || g_processManager.IsActorNCloseToPlayer(pActor, 10)
                || pActor == (Actor*)pPlayer || Interface::GetMenuMode()))
            UpdateAllChildrenMorphData(bchanged);
        NiNode::UpdateDownwardPass(afTime, abUpdateControllers);
        ((BSFaceGenAnimationData*)GetAnimationData())->SetShouldHeadTrack(1);
        return;
    }
    NiNode::UpdateDownwardPass(afTime, abUpdateControllers);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0055D940 XB1.2.1 0x822B5ED8 PC1.2 0x0055DE50 PC1.1 0x00551E60 PC1.0 0x00552420 XB1.0 ?.
void BSFaceGenNiNode::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    NiNode::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    char* message = new char[0x20];
    sprintf(message, "bForceBaseMorph = %s", bForceBaseMorph ? "true" : "false");
    apStrings->Add(message);
    message = new char[0x20];
    sprintf(message, "bFixedNormals = %s", bFixedNormals ? "true" : "false");
    apStrings->Add(message);
    message = new char[0x20];
    sprintf(message, "bAnimationUpdate = %s", bAnimationUpdate ? "true" : "false");
    apStrings->Add(message);
    message = new char[0x20];
    sprintf(message, "bRotatedLastUpdate = %s", bRotatedLastUpdate ? "true" : "false");
    apStrings->Add(message);
    message = new char[0x20];
    sprintf(message, "bApplyRotationToParent = %s", bApplyRotationToParent ? "true" : "false");
    apStrings->Add(message);
    message = new char[0x20];
    sprintf(message, "bUsingLoResHead = %s", bUsingLoResHead ? "true" : "false");
    apStrings->Add(message);
    message = new char[0x20];
    sprintf(message, "bIAmPlayerCharacter = %s", bIAmPlayerCharacter ? "true" : "false");
    apStrings->Add(message);
    message = new char[0x20];
    sprintf(message, "bIAmInDialouge = %s", bIAmInDialouge ? "true" : "false");
    apStrings->Add(message);
    message = new char[0x20];
    sprintf(message, "fLastTime = %0.3f", fLastTime);
    apStrings->Add(message);
    message = new char[0x20];
    sprintf(message, "pActor = %08X", (UInt32)(uintptr_t)pActor);
    apStrings->Add(message);
    if (pActor)
    {
        message = new char[0x20];
        sprintf(message, "pActor->iFormID = %08X", pActor->GetFormID());
        apStrings->Add(message);
    }
    message = new char[0x20];
    sprintf(message, "spAnimationData = %08X", (BSFaceGenAnimationData*)spAnimationData);
    apStrings->Add(message);
    if (spAnimationData)
    {
        SInt32 i;
        for (i = 0; i < 13; ++i)
        {
            if (spAnimationData->GetExpressionValue((BS_FACEGEN_EXPRESSION)i) != FLT_MAX)
                apStrings->Add(NiGetViewerString(BSFaceGenManager::GetFaceGenExpressionText((BS_FACEGEN_EXPRESSION)i), spAnimationData->GetExpressionValue((BS_FACEGEN_EXPRESSION)i)));
        }
        for (i = 0; i < 17; ++i)
        {
            if (spAnimationData->GetModifierValue((BS_FACEGEN_MODIFIER)i) != FLT_MAX)
                apStrings->Add(NiGetViewerString(BSFaceGenManager::GetFaceGenModifierText((BS_FACEGEN_MODIFIER)i), spAnimationData->GetModifierValue((BS_FACEGEN_MODIFIER)i)));
        }
        for (i = 0; i < 16; ++i)
        {
            if (spAnimationData->GetPhonemeValue((BS_FACEGEN_PHONEME)i) != FLT_MAX)
                apStrings->Add(NiGetViewerString(BSFaceGenManager::GetFaceGenPhonemeText((BS_FACEGEN_PHONEME)i), spAnimationData->GetPhonemeValue((BS_FACEGEN_PHONEME)i)));
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void BSFaceGenAnimationData::SetShouldHeadTrack(bool aShouldHeadTrack)
{
    bShouldHeadTrack = aShouldHeadTrack;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSFaceGenAnimationData::ShouldHeadTrack()
{
    return bShouldHeadTrack;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float BSFaceGenManager::GetLodDistance()
{
    return fLodDistance.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float BSFaceGenManager::GetTalkingLodDistance()
{
    return fTalkingDistance.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSFaceGenManager::GetUseLOD()
{
    return bUseFaceGenLOD.uValue.b;
}
