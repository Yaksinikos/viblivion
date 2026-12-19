// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ModelLoader.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#include "BSHavok/bhkUtilFunctions.h"
#include "TESShared/GlobalFunc.h"
class NiObject;
#ifndef __clang__   // MSVC still uses the primary body; clang would leave it undefined
template <> NiPointer<NiObject>::~NiPointer();
#endif
#include "BSHavok/bhkBlendCollisionObjectAddRotation.h"
#include "TESShared/Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "BSShader/BSShaderManager.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESIconTree.h"
#include <new>
#include "BSShared/BSStream.h"
#include "TESShared/Settings/Setting.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "BSShared/WildCard.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TESCreature.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESBipedModelForm.h"
#include <intrin.h>
#include "TESShared/TESModel.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESAnimGroup.h"
#include <string.h>
#include <windows.h>
#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/TESObjectREFR.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/Animation.h"
#include "TESShared/TESAnimGroup.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSXFlags.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/BSFadeNode.h"
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "Gamebryo2.0/CORELIBS/NiMain/NiRangeLODData.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/FileIO/BSFileLoader.h"
#include "Oblivion/AI/BaseProcess.h"
#endif
#include "TESShared/GridDistant.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "Oblivion/AI/Character.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectANIO.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TES.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include <stdio.h>
#include "TESShared/IOManager.h"
#include "TESShared/ThreadSafeStructures.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESContainer.h"
#include "Oblivion/AI/CombatController.h"

#include "TESShared/Settings/Setting.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESDataHandler.h"

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.0/1.1 background model task: holds a reference on the model and KF it works on. Name src: EXE
// Type location src: inferred.
// CLASS ModelLoaderTask. Name src: EXE
class ModelLoaderTask : public BackgroundTask
{
public:
    // Name src: EXE.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004326F0 PC1.0 0x004327A0 XB1.0 ?.
    ModelLoaderTask(ModelLoader::QUEUED_FILE* apFile, Model* apModel, KFModel* apKFModel);
    // Name src: EXE.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432770 PC1.0 0x00432820 XB1.0 ?.
    virtual ~ModelLoaderTask();

    ModelLoader::QUEUED_FILE* pQueuedFile;  // 14. Name src: inferred
    Model* pModel;                          // 18. Name src: inferred
    KFModel* pKFModel;                      // 1C. Name src: inferred
};

// 1.0/1.1 background clone task. Name src: EXE
// Type location src: inferred.
// CLASS ModelLoaderCloneTask. Name src: EXE
class ModelLoaderCloneTask : public ModelLoaderTask
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ModelLoaderCloneTask(ModelLoader::QUEUED_FILE* apFile, Model* apModel, KFModel* apKFModel, bool abAttachOnly)
        : ModelLoaderTask(apFile, apModel, apKFModel)
    {
        bAttachOnly = abAttachOnly;
        bWasAppCulled = false;
    }
    // Drops the reference map entry and deletes the queued file. Name src: EXE
    // Name src: EXE.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434590 PC1.0 0x00434620 XB1.0 ?.
    virtual ~ModelLoaderCloneTask();
    // Clones the reference's 3D on the loader thread. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435C80 PC1.0 0x00435C80 XB1.0 ?.
    virtual void Run();
    // Finishes the clone on the main thread. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00437630 PC1.0 0x004376C0 XB1.0 ?.
    virtual void Finish();

    bool bAttachOnly;                            // 20. Name src: inferred
    bool bWasAppCulled;                            // 21. Name src: inferred
};

// 1.0/1.1 background stream load task. Name src: EXE
// Type location src: inferred.
// CLASS ModelLoaderStreamTask. Name src: EXE
class ModelLoaderStreamTask : public ModelLoaderTask
{
public:
    // Name src: EXE.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432C10 PC1.0 0x00432CC0 XB1.0 ?.
    ModelLoaderStreamTask(ModelLoader::QUEUED_FILE* apFile);
    // Name src: EXE.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432CB0 PC1.0 0x00432D60 XB1.0 ?.
    virtual ~ModelLoaderStreamTask();
    // Builds the model or KF from the read stream on the loader thread. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00436C90 PC1.0 0x00436D20 XB1.0 ?.
    virtual void Run();
    // Attaches the loaded model of the reference, or hands the KF to its idle. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432D10 PC1.0 0x00432DC0 XB1.0 ?.
    virtual void Finish();

    BSStream kStream;                       // 20. Name src: inferred
    bool bWasAppCulled;                           // 4B0. Name src: inferred
};

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434660 PC1.0 0x004346F0 XB1.0 ?.
Model::Model(const char* apPath, bool abPrepareObject)
{
    spObject3D = 0;
    char acPath[0x104];
    if (!_strnicmp(apPath, "Meshes\\", 7))
        strcpy(acPath, apPath);
    else
    {
        strcpy(acPath, "Meshes\\");
        strcat(acPath, apPath);
    }
    StreamHandle kHandle;
    kHandle.Load(acPath, 0);
    InitModel(apPath, kHandle.pStream, abPrepareObject);
}

// Name src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004326F0 PC1.0 0x004327A0 XB1.0 ?.
ModelLoaderTask::ModelLoaderTask(ModelLoader::QUEUED_FILE* apFile, Model* apModel, KFModel* apKFModel)
    : pQueuedFile(apFile), pModel(apModel), pKFModel(apKFModel)
{
    if (pModel)
        pModel->IncRefCount();
    if (pKFModel)
        pKFModel->IncRefCount();
}

// Name src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432770 PC1.0 0x00432820 XB1.0 ?.
ModelLoaderTask::~ModelLoaderTask()
{
    if (pModel)
        pModel->DecRefCount();
    if (pKFModel)
        pKFModel->DecRefCount();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435220 PC1.0 0x00435360 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434590 PC1.0 0x00434620 XB1.0 ?.
ModelLoaderCloneTask::~ModelLoaderCloneTask()
{
    if (pQueuedFile)
    {
        if (pQueuedFile->pRef)
            pModelLoader->kQueuedReferencesMap.RemoveAt(pQueuedFile->uiMapKey);
        pQueuedFile->pTask = 0;
        delete pQueuedFile;
        pQueuedFile = 0;
    }
}

// Name src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432C10 PC1.0 0x00432CC0 XB1.0 ?.
ModelLoaderStreamTask::ModelLoaderStreamTask(ModelLoader::QUEUED_FILE* apFile) : ModelLoaderTask(apFile, 0, 0)
{
    bWasAppCulled = false;
}

// Name src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432CB0 PC1.0 0x00432D60 XB1.0 ?.
ModelLoaderStreamTask::~ModelLoaderStreamTask()
{
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsRefDisabled(TESObjectREFR* apRef)
{
    bool bResult;
    if (apRef)
        bResult = apRef->GetDisabled();
    else
        bResult = false;
    return bResult;
}

// Set while a creature editor-marker model is built.
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AEF068 PC1.0 0x00AD8390 XB1.0 ?. Name src: inferred
bool bBuildingCreatureMarker;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00436C90 PC1.0 0x00436D20 XB1.0 ?.
void ModelLoaderStreamTask::Run()
{
    if (!pQueuedFile)
        return;
    if (!pQueuedFile->bKF)
    {
        bBuildingCreatureMarker = false;
        if (pQueuedFile->pRef && pQueuedFile->pRef->IsActor() && ((Actor*)pQueuedFile->pRef)->IsCreature())
        {
            NiObjectNET* pTop = (NiObjectNET*)kStream.GetObjectAt(0);
            if (pTop)
            {
                BSXFlags* pBSX = (BSXFlags*)pTop->GetExtraData(BSXFlags::pTag);
                if (pBSX && pBSX->QEditorMarker())
                    bBuildingCreatureMarker = true;
            }
        }
        pModel = new Model(pQueuedFile->acFileName, &kStream, pQueuedFile->bPrepareObject);
        if (pModel)
        {
            pModel->IncRefCount();
            if (pModel->GetModel())
            {
                pModelLoader->pLock->Enter("na");
                pModelLoader->FinishModel(pModel, pQueuedFile->acFileName, false,
                    (NiBSLODNode::ENUM_LOD_MULT)pQueuedFile->uiLODFadeMult, (BSSimpleList<const char*>**)&pQueuedFile->pLODList,
                    pQueuedFile->bIgnoreMarker, pQueuedFile->bIncRef, pQueuedFile->pRef, pQueuedFile->pDistantData);
                pModelLoader->pModelMap->SetAt(pQueuedFile->acFileName, pModel);
                pModelLoader->pLock->Leave();
                return;
            }
            delete pModel;
            pModel = 0;
        }
    }
    else
    {
        pKFModel = new KFModel(pQueuedFile->acFileName, &kStream);
        if (pKFModel)
        {
            pKFModel->IncRefCount();
            if (pKFModel->GetSequence())
            {
                pModelLoader->pLock->Enter("na");
                pModelLoader->pKFModelMap->SetAt(pKFModel->GetFileName(), pKFModel);
                pModelLoader->pLock->Leave();
                return;
            }
            delete pKFModel;
            pKFModel = 0;
        }
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432D10 PC1.0 0x00432DC0 XB1.0 ?.
void ModelLoaderStreamTask::Finish()
{
    if (uiState == 2)
        return;
    if (!pQueuedFile->bKF)
    {
        if (!pModel || !pModel->GetModel())
            return;
        bool bDisabled = IsRefDisabled(pQueuedFile->pRef);
        if (pQueuedFile->pRef)
        {
            if (!bDisabled)
            {
                if (pQueuedFile->sp3D)
                    pQueuedFile->sp3D->SetAppCulled(bWasAppCulled);
                if (tes->IsCellLoaded(pQueuedFile->pRef->GetParentCell(), false))
                {
                    tes->AttachModel(pQueuedFile->pRef, pQueuedFile->pRef->GetParentCell(), pQueuedFile->sp3D, 0);
                    if (!pQueuedFile->pRef->m_spData3D)
                    {
                        Warning("Ref %s doesn't have 3D at end of attach, if NPC cancelling head",
                            pQueuedFile->pRef->GetFormEditorID());
                        pModelLoader->MarkFaceGenForDeletion(pQueuedFile->pRef);
                    }
                }
                else if (!pQueuedFile->sp3D && pDataHandler->GetCheckingModels())
                    pQueuedFile->pRef->Load3D();
            }
            else if (!pSaveLoadGame->GetLoading())
            {
                Script::InitActionList(pQueuedFile->pRef, pQueuedFile->pRef->GetExtra());
                Script::SetActionFlag(pQueuedFile->pRef, pQueuedFile->pRef->GetExtra(), 0x1000);
            }
        }
        if (pQueuedFile->pMagicItem)
            pQueuedFile->pMagicItem->FinishedLoading();
    }
    else if (pKFModel && pQueuedFile->pAnimIdle)
        pQueuedFile->pAnimIdle->Loaded(pKFModel);
}
#endif

// FUNCTION PC1.2.1 0x00436CB0 XB1.2.1 0x82152400 PC1.2 0x00436A40 PC1.1 0x00433630 PC1.0 0x004336E0 XB1.0 ?.
KFModel::~KFModel()
{
    delete (char*)pfilename;
    spSequence = 0;
    spAnimGroup = 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00436DA0 XB1.2.1 0x8214D230 PC1.2 0x00436B30 PC1.1 0x00433710 PC1.0 0x004337C0 XB1.0 ?.
void KFModel::InitSequence(const char* apFilename)
{
    if (spSequence)
    {
        char* pName = (char*)spSequence->GetName();
        if (pName)
        {
            char* pUnderscore = strchr(pName, '_');
            if (pUnderscore)
                *pUnderscore = 0;
        }
        spAnimGroup = TESAnimGroup::LoadAnimGroup(spSequence, apFilename);
        spSequence->SetSequenceName(apFilename);
    }
}

// FUNCTION PC1.2.1 0x00436DF0 XB1.2.1 0x82158798 PC1.2 0x00436B80 PC1.1 - PC1.0 - XB1.0 ?.
QueuedChildren::~QueuedChildren()
{
    RemoveAllChildren();
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DADD0 XB1.2.1 ? PC1.2 0x009DAAF0 PC1.1 0x0099DCD0 PC1.0 0x0099AF50 XB1.0 ?.
// DEST PC1.2.1 0x00A17C60 XB1.2.1 ? PC1.2 0x00A17980 PC1.1 0x009EFD50 PC1.0 0x009DE700 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05148 XB1.2.1 ? PC1.2 0x00B05148 PC1.1 0x00AED0A8 PC1.0 0x00AD7050 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODBoundRadiusMult("fLODBoundRadiusMult:LOD", 3.0f);
// INIT PC1.2.1 0x009DAE30 XB1.2.1 ? PC1.2 0x009DAB50 PC1.1 0x0099DCF0 PC1.0 0x0099AF70 XB1.0 ?.
// DEST PC1.2.1 0x00A17C90 XB1.2.1 ? PC1.2 0x00A179B0 PC1.1 0x009EFD60 PC1.0 0x009DE710 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05150 XB1.2.1 ? PC1.2 0x00B05150 PC1.1 0x00AED064 PC1.0 0x00AD700C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutPercent("fLODFadeOutPercent:LOD", 0.9f);

// GLOBAL PC1.2.1 0x00B33A1C XB1.2.1 0x82AF1238 PC1.2 0x00B33A1C PC1.1 0x00AECFDC PC1.0 0x00AD6F84 XB1.0 ?. Name src: OR PDB
ModelLoader* pModelLoader;

#include "TESShared/ModelLoader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004360A0 XB1.2.1 0x82287640 PC1.2 0x00435E30 PC1.1 - PC1.0 - XB1.0 ?.
// Same Gamebryo 1.2 body as NiTArray<NiPointer<NiTexture> >::SetSize.
template <>
void NiTArray<NiPointer<QueuedFile> >::SetSize(unsigned int maxSize)
{
    if (maxSize == m_usMaxSize)
        return;

    unsigned short i;
    if (maxSize < m_usSize)
    {
        for (i = static_cast<unsigned short>(maxSize); i < m_usSize; ++i)
        {
            if (m_pBase[i] != NiPointer<QueuedFile>(0))
            {
                m_pBase[i] = NiPointer<QueuedFile>(0);
                --m_usESize;
            }
        }
        m_usSize = static_cast<unsigned short>(maxSize);
    }

    NiPointer<QueuedFile>* pSaveBase = m_pBase;
    m_usMaxSize = static_cast<unsigned short>(maxSize);
    if (maxSize > 0)
    {
        m_pBase = new NiPointer<QueuedFile>[m_usMaxSize];
        for (i = 0; i < m_usSize; ++i)
            m_pBase[i] = pSaveBase[i];
        for (i = m_usSize; i < m_usMaxSize; ++i)
            m_pBase[i] = NiPointer<QueuedFile>(0);
    }
    else
        m_pBase = 0;
    delete[] pSaveBase;
}

class TESObjectTREE;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00434C00 XB1.2.1 0x8214D1A8 PC1.2 0x00434AD0 PC1.1 0x004327F0 PC1.0 0x004328A0 XB1.0 ?.
void Model::ModRefCount(SInt16 asVal)
{
    if (asVal > 0) {
        while (asVal--)
            InterlockedIncrement((volatile LONG*)&iRefCount);
    }
    else if (asVal < 0) {
        asVal = -asVal;
        while (asVal--)
            InterlockedDecrement((volatile LONG*)&this->iRefCount);
    }
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00435A10 XB1.2.1 ? PC1.2 0x004358E0 PC1.1 - PC1.0 - XB1.0 -.
void ModelLoader::TryAndRemoveModel(Model* apModel, const char* apModelFileName)
{
    if (apModel->GetRefCount() != 0)
        return;
    if (pSaveLoadGame && pSaveLoadGame->GetSaveGameLoading() && !pSaveLoadGame->GetLoadingGlobalData())
        return;
    pModelMap->RemoveAt(apModelFileName);
    apModel->~Model();
    operator delete(apModel);
}
#elif OBLIVION_VERSION >= OBLIVION_1_1_425
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435150 PC1.0 - XB1.0 -.
bool ModelLoader::TryAndRemoveModel(Model* apModel, const char* apModelFileName)
{
    bool bResult = false;
    if (!apModel->GetRefCount()
        && !(pSaveLoadGame && pSaveLoadGame->GetSaveGameLoading() && !pSaveLoadGame->GetLoadingGlobalData()))
    {
        pModelMap->RemoveAt(apModelFileName);
        delete apModel;
        bResult = true;
    }
    return bResult;
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00434800 XB1.2.1 ? PC1.2 0x00434700 PC1.1 - PC1.0 - XB1.0 -.
bool ModelLoader::AddModel(const char* apModelFileName, Model* apModel)
{
    return pModelMap->SetAt(apModelFileName, apModel, false);
}
#else

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00433CD0 PC1.0 0x00433DA0 XB1.0 ?.
void ModelLoader::AddModel(const char* apModelFileName, Model* apModel)
{
    pLock->Enter("na");
    Model* pmodel;
    if (pModelMap->GetAt(apModelFileName, pmodel))
    {
        Warning("Attempting to add model %s to the model map but it already exists there.", apModelFileName);
        pLock->Leave();
        return;
    }
    pModelMap->SetAt(apModelFileName, apModel);
    pLock->Leave();
}
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00434820 XB1.2.1 0x82155018 PC1.2 0x00434720 PC1.1 0x00433CA0 PC1.0 0x00433D70 XB1.0 ?.
Model* ModelLoader::FindModel(const char* apFilename)
{
    Model* pmodel = 0;
    if (pModelMap->GetAt(apFilename, pmodel))
        return pmodel;
    return 0;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004384E0 XB1.2.1 0x82153D78 PC1.2 0x00438280 PC1.1 - PC1.0 - XB1.0 -.
void ModelLoader::ReleaseModel(const char* apModelFileName, bool abDeleteIfUnreferenced, UInt32 aiNumDecrements)
{
    Model* pmodel = 0;
    if (pModelMap->GetAt(apModelFileName, pmodel)) {
        if (aiNumDecrements == 1)
            pmodel->DecRefCount();
        else
            pmodel->ModRefCount(-(SInt16)aiNumDecrements);
        if ((UInt8)abDeleteIfUnreferenced)
            TryAndRemoveModel(pmodel, apModelFileName);
    }
}
#else
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004337C0 PC1.0 0x00433890 XB1.0 ?.
bool ModelLoader::DecRefModel(const char* apModelFileName)
{
    Model* pmodel = 0;
    if (pModelMap->GetAt(apModelFileName, pmodel))
    {
        pmodel->DecRefCount();
        return true;
    }
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00433800 PC1.0 0x004338D0 XB1.0 ?.
bool ModelLoader::DecRefKF(const char* apKFFileName)
{
    KFModel* pkfModel = 0;
    if (pKFModelMap->GetAt(apKFFileName, pkfModel))
    {
        pkfModel->DecRefCount();
        return true;
    }
    return false;
}

#if OBLIVION_VERSION >= OBLIVION_1_1_425
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435240 PC1.0 - XB1.0 -.
bool ModelLoader::ReleaseModel(const char* apModelFileName)
{
    bool bResult = false;
    Model* pmodel = 0;
    pLock->Enter("na");
    if (pModelMap->GetAt(apModelFileName, pmodel))
    {
        if (pmodel->GetRefCount() > 0)
        {
            pmodel->DecRefCount();
            bResult = TryAndRemoveModel(pmodel, apModelFileName);
        }
        else
            Warning("Model %s already has 0 reference count, leaving in map\n", apModelFileName);
    }
    pLock->Leave();
    return bResult;
}
#else
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 0x00434D30 XB1.0 ?.
bool ModelLoader::ReleaseModel(const char* apModelFileName)
{
    Model* pmodel = 0;
    pLock->Enter("na");
    if (pModelMap->GetAt(apModelFileName, pmodel))
    {
        pmodel->DecRefCount();
        if (!pmodel->GetRefCount()
            && !(pSaveLoadGame && pSaveLoadGame->GetSaveGameLoading() && !pSaveLoadGame->GetLoadingGlobalData()))
        {
            pModelMap->RemoveAt(apModelFileName);
            delete pmodel;
        }
        pLock->Leave();
        return true;
    }
    pLock->Leave();
    return false;
}
#endif

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004352C0 PC1.0 0x00434DD0 XB1.0 ?.
bool ModelLoader::ReleaseModelCount(const char* apModelFileName, SInt16 asCount)
{
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    // 1.1 change: an over-release warns and zeroes the count, a normal release goes through TryAndRemoveModel.
    bool bResult = false;
    pLock->Enter("na");
    if (apModelFileName && asCount)
    {
        Model* pmodel = 0;
        if (pModelMap->GetAt(apModelFileName, pmodel) && pmodel)
        {
            if ((UInt16)asCount > pmodel->GetRefCount())
            {
                Warning("Model %s refcout is %d, requested count %d, setting to 0 and leaving in map\n", apModelFileName, pmodel->GetRefCount(), (UInt16)asCount);
                pmodel->ModRefCount(-pmodel->GetRefCount());
            }
            else
            {
                pmodel->ModRefCount(-asCount);
                bResult = TryAndRemoveModel(pmodel, apModelFileName);
            }
        }
    }
    pLock->Leave();
    return bResult;
#else
    pLock->Enter("na");
    if (apModelFileName && asCount)
    {
        Model* pmodel = 0;
        if (pModelMap->GetAt(apModelFileName, pmodel) && pmodel)
        {
            pmodel->ModRefCount(-asCount);
            if (!pmodel->GetRefCount())
            {
                pModelMap->RemoveAt(apModelFileName);
                delete pmodel;
            }
            pLock->Leave();
            return true;
        }
    }
    pLock->Leave();
    return false;
#endif
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434CC0 PC1.0 0x00434E60 XB1.0 ?.
bool ModelLoader::ReleaseKF(const char* apKFFileName)
{
    KFModel* pkfModel = 0;
    pLock->Enter("na");
    if (pKFModelMap->GetAt(apKFFileName, pkfModel))
    {
        pkfModel->DecRefCount();
        if (!pkfModel->GetRefCount()
            && !(g_bCharacterUnloading3D && pkfModel->GetAnimGroup()
                && ((TESAnimGroup*)pkfModel->GetAnimGroup())->IsPowerAttack()))
        {
            pKFModelMap->RemoveAt(apKFFileName);
            delete pkfModel;
        }
        pLock->Leave();
        return true;
    }
    pLock->Leave();
    return false;
}
#endif

// The animation map runs through the model map's iteration code (identical code).
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043BEB0 XB1.2.1 0x821556A0 PC1.2 0x0043BDB0 PC1.1 - PC1.0 - XB1.0 -.
void ModelLoader::ClearUnusedModels()
{
    if (pModelMap)
    {
        LockFreeStringMap<Model*>::LockFreeStringMapIterator iterator;
        do
        {
            Model* pmodel = 0;
            const char* pfileName = 0;
            if (pModelMap->GetNext(iterator, pfileName, pmodel, true) && pmodel && !pmodel->GetRefCount())
            {
                pModelMap->RemoveAt(pfileName);
                delete pmodel;
            }
        } while (!(iterator.cFlags & 2));
    }
    if (pKFModelMap)
    {
        LockFreeStringMap<KFModel*>::LockFreeStringMapIterator iterator;
        do
        {
            KFModel* pkfModel = 0;
            const char* pfileName = 0;
            if (((LockFreeMap<char const*, Model*>*)pKFModelMap)->GetNext(
                    (LockFreeMap<char const*, Model*>::LockFreeMapIterator&)iterator, pfileName, (Model*&)pkfModel, true)
                && pkfModel && !pkfModel->GetRefCount())
            {
                TESAnimGroup* pGroup = (TESAnimGroup*)pkfModel->GetAnimGroup();
                if (!pGroup || pGroup->GetType() < 0x16 || ((TESAnimGroup*)pkfModel->GetAnimGroup())->GetType() >= 0x1B)
                {
                    pKFModelMap->RemoveAt(pfileName);
                    delete pkfModel;
                }
            }
        } while (!(iterator.cFlags & 2));
    }
}
#else
// 1.0/1.1 model maps (BSTCaseInsensitiveStringMap over NiTStringMap).
// Name & args src: Gamebryo 1.2.2.6.
// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434170 PC1.0 F0x00434180 XB1.0 ? NiTMapBase<DFALL<Model *>,char const *,Model *>::~NiTMapBase.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434190 PC1.0 0x004341A0 XB1.0 ? NiTMap<char const *,Model *>::~NiTMap<char const *,Model *>.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004342D0 PC1.0 0x004342E0 XB1.0 ? NiTMap<char const *,KFModel *>::~NiTMap<char const *,KFModel *>.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004342B0 PC1.0 F0x004342C0 XB1.0 ? NiTMapBase<DFALL<KFModel *>,char const *,KFModel *>::~NiTMapBase.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434490 PC1.0 0x00434520 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434430 PC1.0 0x004344C0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434470 PC1.0 0x00434500 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00434B60 PC1.0 0x00433840 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432BF0 PC1.0 0x00432CA0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004344B0 PC1.0 0x00434540 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004344F0 PC1.0 0x00434580 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434510 PC1.0 0x004345A0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00436C30 PC1.0 0x00436CC0 XB1.0 ? BSTCaseInsensitiveStringMap<Model *>::`scalar deleting destructor'.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00436C60 PC1.0 0x00436CF0 XB1.0 ? BSTCaseInsensitiveStringMap<KFModel *>::`scalar deleting destructor'.

// Name & locals src: OR PDB. Args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434DF0 PC1.0 0x00434F90 XB1.0 ?.
void ModelLoader::ClearUnusedModels(bool abClearIdles)
{
    pLock->Enter("na");
    if (pModelMap)
    {
        NiTMapIterator iterator = pModelMap->GetFirstPos();
        while (iterator)
        {
            const char* pfileName;
            Model* pmodel;
            pModelMap->GetNext(iterator, pfileName, pmodel);
            if (pmodel && !pmodel->GetRefCount())
            {
                pModelMap->RemoveAt(pfileName);
                delete pmodel;
            }
        }
    }
    if (pKFModelMap)
    {
        NiTMapIterator iterator = pKFModelMap->GetFirstPos();
        while (iterator)
        {
            const char* pfileName;
            KFModel* pkfModel;
            pKFModelMap->GetNext(iterator, pfileName, pkfModel);
            if (pkfModel && !pkfModel->GetRefCount())
            {
                if (abClearIdles || !pkfModel->GetAnimGroup() || pkfModel->GetAnimGroup()->GetType() < 0x16
                    || pkfModel->GetAnimGroup()->GetType() >= 0x1B)
                {
                    pKFModelMap->RemoveAt(pfileName);
                    delete pkfModel;
                }
            }
        }
    }
    pLock->Leave();
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043DE30 XB1.2.1 0x82154000 PC1.2 0x0043DF70 PC1.1 0x00435460 PC1.0 0x00435460 XB1.0 -.
void ModelLoader::CancelReferencesForCell(TESObjectCELL* apCell)
{
    LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::LockFreeMapIterator iterator;
    do
    {
        TESObjectREFR* pref = 0;
        NiPointer<QueuedReference> spqueuedReference;
        if (pQueuedReferencesMap->GetNext(iterator, pref, spqueuedReference, true))
        {
            TESObjectREFR* reference = pref;
            if (reference->GetParentCell() == apCell)
                CancelReference(reference);
        }
    } while (!(iterator.cFlags & 2));
}
#else
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AED04C PC1.0 0x00AD6FF4 XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> bCloneModelsInBackground("bCloneModelsInBackground:BackgroundLoad", false);
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AED084 PC1.0 0x00AD702C XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> iBackgroundLoadLoading("iBackgroundLoadLoading:BackgroundLoad", (SInt32)1);
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AED054 PC1.0 0x00AD6FFC XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> iBackgroundLoadTreeMilliseconds("iBackgroundLoadTreeMilliseconds:BackgroundLoad", (SInt32)7);
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AED05C PC1.0 0x00AD7004 XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> iBackgroundLoadMilliseconds("iBackgroundLoadMilliseconds:BackgroundLoad", (SInt32)1);
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AED08C PC1.0 0x00AD7034 XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> iBackgroundLoadExtraMilliseconds("iBackgroundLoadExtraMilliseconds:BackgroundLoad", (SInt32)2);
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AECFFC PC1.0 0x00AD6FA4 XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> iBackgroundLoadExtraMin("iBackgroundLoadExtraMin:BackgroundLoad", (SInt32)5);
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AED0B4 PC1.0 0x00AD705C XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> iBackgroundLoadExtraMax("iBackgroundLoadExtraMax:BackgroundLoad", (SInt32)3000);
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AED018 PC1.0 0x00AD6FC0 XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> iBackgroundLoadFaceMult("iBackgroundLoadFaceMult:BackgroundLoad", (SInt32)200);
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AED020 PC1.0 0x00AD6FC8 XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> iBackgroundLoadExtraMinFPS("iBackgroundLoadExtraMinFPS:BackgroundLoad", (SInt32)10);
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AED074 PC1.0 0x00AD701C XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> iBackgroundLoadExtraMaxFPS("iBackgroundLoadExtraMaxFPS:BackgroundLoad", (SInt32)20);
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AED004 PC1.0 0x00AD6FAC XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> fBackgroundLoadClonedPerLoop("fBackgroundLoadClonedPerLoop:BackgroundLoad", 5.0f);
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AED040 PC1.0 0x00AD6FE8 XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> fBackgroundLoadingPerLoop("fBackgroundLoadingPerLoop:BackgroundLoad", 20.0f);
// Files finished this frame, counted against the per-loop settings.
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AED0D8 PC1.0 0x00AD7080 XB1.0 ?. Name src: inferred
float fFilesFinishedThisFrame = 0.0f;
// Loading-screen flag selecting iBackgroundLoadLoading.
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AECFE0 PC1.0 0x00AD6F88 XB1.0 ?. Name src: inferred
bool bBackgroundLoadLoading = false;
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AECFE4 PC1.0 0x00AD6F8C XB1.0 ?. Name src: EXE
UInt32 uiSleepMilliseconds = 0;
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AECFE8 PC1.0 0x00AD6F90 XB1.0 ?. Name src: EXE
float fCountMult = 0.0f;
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AECFEC PC1.0 0x00AD6F94 XB1.0 ?. Name src: EXE
float fFPSMult = 0.0f;
// The frame time. Defined with the main loop.
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AEEAC4 PC1.0 0x00AD7EE4 XB1.0 ?. Name src: inferred
extern float fLastFrameTime;

// Name src: inferred
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00433D30 PC1.0 0x00433E00 XB1.0 ?.
UInt32 ModelLoader::GetLoaderSleepTime()
{
    uiSleepMilliseconds = iBackgroundLoadLoading.uValue.u;
    if (bBackgroundLoadLoading)
        return uiSleepMilliseconds;
    UInt32 uiMilliseconds = pCurrentLoad ? iBackgroundLoadTreeMilliseconds.uValue.u : iBackgroundLoadMilliseconds.uValue.u;
    UInt32 uiExtra = iBackgroundLoadExtraMilliseconds.uValue.u;
    UInt32 uiCount = kFaceGenQueue.GetSize() * iBackgroundLoadFaceMult.uValue.i + kCloneTasks.GetSize() + kQueuedFiles.GetSize();
    float fFPS = 10.0f / fLastFrameTime;
    float fMinFPS = iBackgroundLoadExtraMinFPS.uValue.i * 10.0f;
    float fMaxFPS = iBackgroundLoadExtraMaxFPS.uValue.i * 10.0f;
    uiSleepMilliseconds = uiMilliseconds;
    if (uiExtra && pCurrentTask)
    {
        if (uiCount > (UInt32)iBackgroundLoadExtraMin.uValue.i)
        {
            float fCount = (float)(uiCount - iBackgroundLoadExtraMin.uValue.i);
            float fRange = (float)(iBackgroundLoadExtraMax.uValue.i - iBackgroundLoadExtraMin.uValue.i);
            fCountMult = fCount / fRange;
            if (fCountMult > 1.0f)
                fCountMult = 1.0f;
        }
        else
            fCountMult = 0.0f;
        if (fFPS > fMinFPS)
        {
            fFPSMult = (fFPS - fMinFPS) / (fMaxFPS - fMinFPS);
            if (fFPSMult > 1.0f)
                fFPSMult = 1.0f;
        }
        else
            fFPSMult = 0.0f;
        uiSleepMilliseconds = (UInt32)((fFPSMult + fCountMult) * uiExtra + uiMilliseconds);
        return uiSleepMilliseconds;
    }
    fCountMult = 0.0f;
    fFPSMult = 0.0f;
    return uiMilliseconds;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432B40 PC1.0 0x00432BD0 XB1.0 ?.
ModelLoader::QUEUED_FILE::QUEUED_FILE() : sp3D(0)
{
    bKF = false;
    pRef = 0;
    pOwnerRef = 0;
    bIgnoreMarker = false;
    pAnimIdle = 0;
    pMagicItem = 0;
    pLODList = 0;
    ucPriority = 0xFF;
    acFileName[0] = 0;
    fQueuedTime = 0;
    uiLODFadeMult = 0;
    pDistantData = 0;
    bIncRef = false;
    bPrepareObject = true;
    bCancelled = false;
    uiMapKey = 0;
    pTask = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432BA0 PC1.0 0x00432C30 XB1.0 ?.
ModelLoader::QUEUED_FILE::~QUEUED_FILE()
{
    pRef = 0;
    pOwnerRef = 0;
    pAnimIdle = 0;
    pMagicItem = 0;
    pLODList = 0;
    pDistantData = 0;
    pTask = 0;
}

// FOLDED 1.0 0x005B2CB0. Name src: EXE. Args src: Gamebryo 1.2.2.6
template <>
ModelLoader::QUEUED_FILE* NiTPointerListBase<NiTPointerAllocator<UInt32>, ModelLoader::QUEUED_FILE*>::Remove(
    ModelLoader::QUEUED_FILE* const& element)
{
    NiTListIterator pos = FindPos(element);
    return pos ? RemovePos(pos) : element;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435380 PC1.0 0x00435380 XB1.0 ?.
void ModelLoader::RemoveQueuedFile(QUEUED_FILE* apFile, NiTListIterator apPos)
{
    if (!apFile)
        return;
    if (pCurrentFile && pCurrentFile == apFile)
    {
        if (pCurrentTask)
        {
            pCurrentTask->WaitAndComplete();
            delete pCurrentTask;
            pCurrentTask = 0;
        }
        if (pCurrentLoad)
        {
            if (pCurrentLoad->pTask)
                pCurrentLoad->pTask->WaitAndComplete();
            pCurrentLoad = 0;
        }
        if (apPos)
            kQueuedFiles.RemovePos(apPos);
        else
            kQueuedFiles.Remove(pCurrentFile);
        pCurrentFile = 0;
    }
    else if (apPos)
        kQueuedFiles.RemovePos(apPos);
    else
        kQueuedFiles.Remove(apFile);
    if (apFile->pRef)
        kQueuedReferencesMap.RemoveAt(apFile->uiMapKey);
    if (apFile->pTask)
        apFile->pTask->uiState = 2;
}

// Updates the loading menu. Name src: inferred
void UpdateLoadingMenu(UInt32 auiFlags);

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435000 PC1.0 0x004351A0 XB1.0 ?.
void ModelLoader::FinishCloneTasks(bool abWait)
{
    if (!bCloneModelsInBackground.uValue.b || !kCloneTasks.GetSize())
        return;
    NiTListIterator kPos = kCloneTasks.GetHeadPos();
    bool bFinished = true;
    while (kPos && bFinished)
    {
        pCurrentCloneTask = kCloneTasks.Get(kPos);
        if (pCurrentCloneTask && abWait)
        {
            pCurrentCloneTask->WaitFinished();
            UpdateLoadingMenu(0);
        }
        if (pCurrentCloneTask && (bFinished = !pCurrentCloneTask->PollFinished()) == true)
        {
            kCloneTasks.RemovePos(kPos);
            delete pCurrentCloneTask;
            pCurrentCloneTask = 0;
        }
        else
            kPos = kCloneTasks.GetNextPos(kPos);
    }
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00433840 PC1.0 0x00433910 XB1.0 ?.
bool ModelLoader::IsModelQueued(TESObjectREFR* apRef, UInt8 aucPriority, TESModel* apModel)
{
    TESBoundObject* pBase = apRef->GetObjectReference();
    const char* pPath = apModel->GetModel();
    for (NiTListIterator kPos = kQueuedFiles.GetHeadPos(); kPos; kPos = kQueuedFiles.GetNextPos(kPos))
    {
        QUEUED_FILE* pFile = kQueuedFiles.Get(kPos);
        if (!pFile->bCancelled && pFile->pRef)
        {
            if (pFile->pRef->GetObjectReference() == pBase && pFile->ucPriority <= aucPriority)
                return true;
            if (!_stricmp(pFile->acFileName, pPath))
                return true;
        }
    }
    for (NiTListIterator kPos = kCloneTasks.GetHeadPos(); kPos; kPos = kCloneTasks.GetNextPos(kPos))
    {
        CLONE_TASK_DATA* pTask = kCloneTasks.Get(kPos);
        if (pTask && pTask->uiState != 2 && pTask->pQueuedFile)
        {
            QUEUED_FILE* pFile = pTask->pQueuedFile;
            if (pFile->pRef && !pFile->bCancelled && pFile->pRef)
            {
                if (pFile->pRef->GetObjectReference() == pBase && pFile->ucPriority <= aucPriority)
                    return true;
                if (!_stricmp(pFile->acFileName, pPath))
                    return true;
            }
        }
    }
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00433950 PC1.0 0x00433A20 XB1.0 ?.
bool ModelLoader::IsFileQueued(const char* apFileName)
{
    for (NiTListIterator kPos = kQueuedFiles.GetHeadPos(); kPos; kPos = kQueuedFiles.GetNextPos(kPos))
    {
        QUEUED_FILE* pFile = kQueuedFiles.Get(kPos);
        if (pFile && !pFile->bCancelled && !_stricmp(pFile->acFileName, apFileName))
            return true;
    }
    for (NiTListIterator kPos = kCloneTasks.GetHeadPos(); kPos; kPos = kCloneTasks.GetNextPos(kPos))
    {
        CLONE_TASK_DATA* pTask = kCloneTasks.Get(kPos);
        if (pTask && pTask->uiState != 2 && pTask->pQueuedFile && !pTask->pQueuedFile->bCancelled
            && !_stricmp(pTask->pQueuedFile->acFileName, apFileName))
            return true;
    }
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434F50 PC1.0 0x004350F0 XB1.0 ?.
bool ModelLoader::StartCloneTask(QUEUED_FILE* apFile, bool abAttachOnly, Model* apModel, KFModel* apKFModel)
{
    bool bResult = false;
    if (!apKFModel || apFile->pAnimIdle)
    {
        CLONE_TASK_DATA* pTask = new CLONE_TASK_DATA(apFile, apModel, apKFModel, abAttachOnly);
        if (pTask)
        {
            apFile->pTask = pTask;
            bResult = true;
            kCloneTasks.AddTail(pTask);
            BackgroundTaskManager::Get()->AddTask(pTask);
        }
    }
    return bResult;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004350B0 PC1.0 0x00435250 XB1.0 ?.
void ModelLoader::DeleteCloneTasks()
{
    for (NiTListIterator kPos = kCloneTasks.GetHeadPos(); kPos; kPos = kCloneTasks.GetNextPos(kPos))
    {
        CLONE_TASK_DATA* pTask = kCloneTasks.Get(kPos);
        if (pTask)
        {
            pTask->uiState = 2;
            pTask->WaitAndComplete();
            kCloneTasks.RemovePos(kPos);
            delete pTask;
        }
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435100 PC1.0 0x004352A0 XB1.0 ?.
void ModelLoader::FreeQueuedFileData(QUEUED_FILE* apFile)
{
    if (!apFile)
        return;
    if (apFile->pLODList)
    {
        delete apFile->pLODList;
        apFile->pLODList = 0;
    }
    if (apFile->pDistantData)
    {
        delete apFile->pDistantData;
        apFile->pDistantData = 0;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435670 PC1.0 0x00435670 XB1.0 ?.
void ModelLoader::RetireCurrentTask()
{
    if (!pCurrentTask)
        return;
    if (!pCurrentFile || pCurrentFile->bCancelled)
        pCurrentTask->uiState = 2;
    if (pCurrentTask->PollFinished())
        return;
    delete pCurrentTask;
    pCurrentTask = 0;
    if (pCurrentFile)
    {
        if (pCurrentFile->pRef)
            kQueuedReferencesMap.RemoveAt(pCurrentFile->uiMapKey);
        kQueuedFiles.Remove(pCurrentFile);
        FreeQueuedFileData(pCurrentFile);
        delete pCurrentFile;
        pCurrentFile = 0;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435710 PC1.0 0x00435710 XB1.0 ?.
void ModelLoader::FinishCurrentLoad()
{
    if (!pCurrentLoad)
        return;
    if (pCurrentFile && pCurrentFile->bCancelled && pCurrentLoad->pTask)
        pCurrentLoad->pTask->WaitAndComplete();
    if (pCurrentLoad->pTask && pCurrentLoad->pTask->PollFinished())
        return;
    if (pCurrentFile && !pCurrentFile->bCancelled && pCurrentFile->pRef
        && pCurrentFile->pRef->GetObjectReference()->GetFormType() == TREE_ID)
        tes->AttachModel(pCurrentFile->pRef, pCurrentFile->pRef->GetParentCell(), 0, 0);
    pCurrentLoad = 0;
    if (pCurrentFile)
    {
        if (pCurrentFile->pRef)
            kQueuedReferencesMap.RemoveAt(pCurrentFile->uiMapKey);
        kQueuedFiles.Remove(pCurrentFile);
        FreeQueuedFileData(pCurrentFile);
        delete pCurrentFile;
        pCurrentFile = 0;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435AF0 PC1.0 0x00435AF0 XB1.0 ?.
void ModelLoader::PlaceDistantLOD(Model* apModel, DISTANT_3D_LOC_DATA*& arpData)
{
    NiAVObject* pClone = (NiAVObject*)apModel->ConvertToFadeNode()->Clone();
    GridDistantArray::InitLODFadeNodeRange((BSFadeNode*)pClone);
    pClone->SetScale(arpData->fScale);
    pClone->SetTranslate(arpData->Position);
    NiMatrix3 kRotate = NiMatrix3::IDENTITY;
    NiMatrix3 kAxis;
    kAxis.MakeXRotation(arpData->Rotation.x);
    kRotate = kRotate * kAxis;
    kAxis.MakeYRotation(arpData->Rotation.y);
    kRotate = kRotate * kAxis;
    kAxis.MakeZRotation(arpData->Rotation.z);
    kRotate = kRotate * kAxis;
    pClone->SetRotate(kRotate);
    pClone->SetAppCulled(true);
    arpData->spDistantNode->AttachChild(pClone, true);
    pClone->Update(0.0f, false);
    pClone->UpdateProperties();
    BSShaderManager::PrepareObject(pClone, 1, 1, 0);
    BSShaderPPLightingProperty::SetFlagRecurse(pClone, 0x2000, 1);
    pClone->SetAppCulled(false);
    delete arpData;
    arpData = 0;
    apModel->IncRefCount();
}

extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> fLODBoundRadiusMult;
extern SettingT<INISettingCollection> fLODFadeOutPercent;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00436720 PC1.0 0x00436720 XB1.0 ?.
void ModelLoader::FinishModel(Model* apModel, const char* apPath, bool abMarker, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult,
    BSSimpleList<const char*>** appLODList, bool abIgnoreMarker, bool abIncRef, TESObjectREFR* apRef, DISTANT_3D_LOC_DATA*& arpData)
{
    if (*appLODList)
    {
        NiNode* pNode = apModel->GetModel();
        NiBSLODNode* pLODNode = apModel->ConvertToLODNode();
        UInt32 i = 0;
        NiRangeLODData* pRange = new NiRangeLODData;
        pLODNode->SetLODData(pRange);
        pNode->Update(0.0f, false);
        float fRadius = pNode->GetWorldBound().m_fRadius;
        float fDist = (float)(uGridsToLoad.uValue.u << 12) * 0.5f - (fRadius + 2048.0f);
        float fMaxDist = (*fLODBoundRadiusMult.GetFloatPtr() * fRadius < fDist) ? *fLODBoundRadiusMult.GetFloatPtr() * fRadius : fDist;
        float fNear = 0.0f;
        pLODNode->SetName(apPath);
        pNode->SetName("100");
        UInt32 uiBaseVerts = NiBSLODNode::RecursiveGetVertexCount(pNode, false);
        if (NiBSLODNode::HasMaterialAlpha(pNode) && !(apRef && apRef->IsMarker()))
            Warning("LOD File '%s' has an alpha value in the material property.\r\nAlpha must only be done by textures for LOD files.", apPath);
        BSSimpleList<const char*>* pIter = *appLODList;
        while (pIter)
        {
            const char* pName = pIter->GetItem();
            if (pName)
            {
                float fPercent = atoi(strrchr(pName, '.') + 1) * 0.01f;
                float fFar = (1.0f - fPercent) * fMaxDist;
                pRange->SetRange(i, fNear, fFar);
                fNear = fFar;
                i++;
                NiNode* pLevel = LoadFile(pName, false, NiBSLODNode::LOD_MULT_NONE, true, 0);
                pLevel->RemoveAllExtraData();
                pLODNode->SetAt(i, pLevel);
                UInt32 uiVerts = NiBSLODNode::RecursiveGetVertexCount(pLevel, false);
                float fMaxVerts = (fPercent + 0.02f) * uiBaseVerts;
                if (uiVerts > fMaxVerts)
                    Warning("LOD File '%s' has too many verticies.\r\nThis LOD level should have %d or less but has %d verts.", pName, (int)fMaxVerts, uiVerts);
                if (NiBSLODNode::HasMaterialAlpha(pLevel) && !(apRef && apRef->IsMarker()))
                    Warning("LOD File '%s' has an alpha value in the material property.\r\nAlpha must only be done by textures for LOD files.", pName);
                pIter->RemoveHead();
                delete (char*)pName;
            }
            else
                pIter = pIter->GetNext();
        }
        pRange->SetRange(i, fNear, fMaxDist);
        pLODNode->SetLODMultType(aeLODFadeMult);
        delete *appLODList;
        *appLODList = 0;
    }
    else if (aeLODFadeMult && (!abMarker || abIgnoreMarker || (apRef && !apRef->IsMarker() && apRef->GetFormID() != 0x103A033 && apRef->GetFormID() != 0xA3C29)))
    {
        BSFadeNode* pFade = apModel->ConvertToFadeNode();
        pFade->Update(0.0f, false);
        float fRadius = pFade->GetWorldBound().m_fRadius;
        if (fRadius < 0.001f)
        {
            if (apRef)
                fRadius = TESObjectREFR::GetBoundMax(apModel->GetModel()).z * 0.5f;
            else
                fRadius = 64.0f;
        }
        float fDist = (float)(uGridsToLoad.uValue.u << 12) * 0.5f - (fRadius + 2048.0f);
        float fFadeDist = (fRadius != 0.0f && *fLODBoundRadiusMult.GetFloatPtr() * fRadius < fDist)
            ? *fLODBoundRadiusMult.GetFloatPtr() * fRadius : fDist;
        if (NiBSLODNode::HasMaterialAlpha(pFade) && !(apRef && apRef->IsMarker()))
            Warning("FadeNode File '%s' has an alpha value in the material property.\r\nAlpha must only be done by textures for FadeNode files.", apPath);
        pFade->SetRange(fFadeDist * fLODFadeOutPercent.uValue.f, fFadeDist);
        pFade->SetLODMultType(aeLODFadeMult);
    }
    else if (arpData)
        PlaceDistantLOD(apModel, arpData);
    if (abIncRef)
        apModel->IncRefCount();
    ReplaceCollisionObjects(apModel->GetModel());
}

// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AECFF8 PC1.0 0x00AD6FA0 XB1.0 ?. Name src: inferred
DISTANT_3D_LOC_DATA* pDistant3DLocData;

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004370A0 PC1.0 0x00437130 XB1.0 ?.
NiNode* ModelLoader::LoadFile(const char* apFilename, bool abMarker, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult, bool abPrepareObject, BSStream* apStream)
{
    Model* pmodel = 0;
    pLock->Enter("na");
    if (pModelMap->GetAt(apFilename, pmodel))
    {
        pmodel->IncRefCount();
        pLock->Leave();
        return pmodel->GetModel();
    }
    if (apStream)
        pmodel = new Model(apFilename, apStream, abPrepareObject);
    else
    {
        pLock->Leave();
        pmodel = new Model(apFilename, abPrepareObject);
        pLock->Enter("na");
    }
    pmodel->IncRefCount();
    if (pmodel)
    {
        if (pmodel->GetModel())
        {
            pModelMap->SetAt(apFilename, pmodel);
            BSSimpleList<const char*>* pLODList = NiBSLODNode::BuildLevelFileList(apFilename);
            FinishModel(pmodel, apFilename, abMarker, aeLODFadeMult, &pLODList, false, false, 0, pDistant3DLocData);
            pLock->Leave();
            return pmodel->GetModel();
        }
        delete pmodel;
    }
    pLock->Leave();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00437470 PC1.0 0x00437500 XB1.0 ?.
void ModelLoader::LoadFlameNodes(QUEUED_FILE* apFile, NiNode* apNode)
{
    if (!apNode)
        return;
    BSXFlags* bsx = (BSXFlags*)apNode->GetExtraData(BSXFlags::pTag);
    if (bsx && apFile && apFile->pRef)
    {
        bool bFlame = bsx->QFlame();
        if (bFlame)
        {
            bool bRefFlag = (apFile->pRef->GetFormFlags() >> 7) & 1;
            if (!bRefFlag)
                ModelLoader::LoadFlames(apNode);
        }
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004374C0 PC1.0 0x00437550 XB1.0 ?.
void ModelLoader::FinishQueuedFile(QUEUED_FILE* apFile, bool abAttachOnly, Model* apModel, KFModel* apKFModel)
{
    if (!abAttachOnly)
    {
        if (apModel)
        {
            bool bDisabled = IsRefDisabled(apFile->pRef);
            if (apFile->pRef && !bDisabled)
            {
                if (tes->IsCellLoaded(apFile->pRef->GetParentCell(), false))
                {
                    LoadFlameNodes(apFile, apModel->GetModel());
                    tes->AttachModel(apFile->pRef, apFile->pRef->GetParentCell(), apFile->sp3D, 0);
                }
                else if (pDataHandler->GetCheckingModels() && !pCurrentFile->sp3D)
                    apFile->pRef->Load3D();
            }
            if (apFile->pMagicItem)
                apFile->pMagicItem->FinishedLoading();
            else if (apFile->pDistantData)
                PlaceDistantLOD(apModel, apFile->pDistantData);
            if (apFile->pLODList)
            {
                BSSimpleList<char*>* pNode = (BSSimpleList<char*>*)apFile->pLODList;
                do
                {
                    char* pItem = ((BSSimpleList<char*>*)apFile->pLODList)->m_item;
                    if (pItem)
                    {
                        pNode->RemoveHead();
                        delete pItem;
                    }
                    else
                        pNode = pNode->m_pkNext;
                } while (pNode);
                delete apFile->pLODList;
                apFile->pLODList = 0;
            }
        }
        if (apKFModel && apFile->pAnimIdle)
            apFile->pAnimIdle->Loaded(apKFModel);
    }
    else
        tes->AttachModel(apFile->pRef, apFile->pRef->GetParentCell(), 0, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004386F0 PC1.0 0x00438770 XB1.0 ?.
void ModelLoader::QueueModelList(BSSimpleList<char*>* apModelList, NiTListIterator apPos, UInt8 aucPriority,
    TESObjectREFR* apQueuedForRef, bool abKF, const char* apBasePath)
{
    BSSimpleList<char*>* pfileList = apModelList;
    if (pfileList)
    {
        do
        {
            char* pfileName = pfileList->m_item;
            if (pfileName)
            {
                QUEUED_FILE* pFile = new QUEUED_FILE;
                if (apBasePath)
                {
                    char pfullName[0x104];
                    strcpy(pfullName, apBasePath);
                    strcat(pfullName, pfileName);
                    strcpy(pFile->acFileName, pfullName);
                }
                else
                    strcpy(pFile->acFileName, pfileName);
                pFile->pOwnerRef = apQueuedForRef;
                pFile->ucPriority = aucPriority;
                pFile->bKF = abKF;
                if (apPos)
                    kQueuedFiles.InsertBefore((NiTPointerList<QUEUED_FILE*>::NiTListIterator)apPos, pFile);
                else
                    kQueuedFiles.AddHead(pFile);
                if (abKF)
                {
                    delete pfileName;
                    pfileList->RemoveHead();
                }
                else
                    pfileList = pfileList->m_pkNext;
            }
            else
                pfileList = pfileList->m_pkNext;
        } while (pfileList);
    }
    if (bPumpAfterDistantLOD)
        PumpQueue();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00438920 PC1.0 0x004389A0 XB1.0 ?.
void ModelLoader::QueueMagicItemModelList(BSSimpleList<char*>* apModelList, NiTListIterator apPos, UInt8* apucPriority,
    MagicItem* apMagicItem, bool* apbQueued, bool abKF, const char* apBasePath)
{
    BSSimpleList<char*>* pNode = apModelList;
    if (pNode)
    {
        do
        {
            char* pName = pNode->m_item;
            if (pName)
            {
                QUEUED_FILE* pFile = new QUEUED_FILE;
                if (apBasePath)
                {
                    char acPath[0x104];
                    strcpy(acPath, apBasePath);
                    strcat(acPath, pName);
                    strcpy(pFile->acFileName, acPath);
                }
                else
                    strcpy(pFile->acFileName, pName);
                pFile->ucPriority = *apucPriority;
                if (!*apbQueued)
                {
                    pFile->pMagicItem = apMagicItem;
                    *apucPriority -= 10;
                    *apbQueued = true;
                }
                pFile->bKF = abKF;
                if (apPos)
                    kQueuedFiles.InsertBefore((NiTPointerList<QUEUED_FILE*>::NiTListIterator)apPos, pFile);
                else
                    kQueuedFiles.AddHead(pFile);
                if (abKF)
                {
                    delete pName;
                    pNode->RemoveHead();
                }
                else
                    pNode = pNode->m_pkNext;
            }
            else
                pNode = pNode->m_pkNext;
        } while (pNode);
    }
    if (bPumpAfterDistantLOD)
        PumpQueue();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00439490 PC1.0 0x00439510 XB1.0 ?.
void ModelLoader::QueueMagicItem(MagicItem* apMagicItem, EffectSetting* apAVEffectSetting, UInt8 aucPriority)
{
    if (apMagicItem)
    {
        if (apAVEffectSetting)
        {
            QUEUED_FILE* pFile = 0;
            bool bQueued = false;
            if (apAVEffectSetting->cModel.Length() > 0)
            {
                pFile = QueueModelRecord(apAVEffectSetting, NiBSLODNode::LOD_MULT_NONE, aucPriority, 0, true, 0, false);
                if (pFile)
                {
                    pFile->bCancelled = false;
                    pFile->pMagicItem = apMagicItem;
                    bQueued = true;
                    --aucPriority;
                }
            }
            apAVEffectSetting->QueueEffect();
            EffectItemList* plist = apMagicItem;
            if (!plist->IsEmpty())
            {
                while (plist)
                {
                    EffectItem* pItem = plist->GetItem();
                    EffectSetting* pSetting = pItem->GetEffectSetting();
                    if (pSetting->IsAssociatedItemUsed())
                    {
                        if (!bQueued || !pSetting->IsAssociatedItemQueued())
                        {
                            TESForm* pForm = TESForm::GetFormByNumericID(pSetting->GetAssociatedItemID());
                            if (pForm)
                            {
                                if (pSetting->IsFlagSet(EffectSetting::USE_ASSOCIATED_WEAPON))
                                {
                                    if (pForm->GetFormType() == WEAP_ID)
                                    {
                                        TESModel* pModel = (TESObjectWEAP*)pForm;
                                        if (pModel->GetModelLength() > 0)
                                            pFile = QueueModelRecord(pModel, NiBSLODNode::GetLODMult((TESObject*)pForm),
                                                aucPriority, 0, true, 0, false);
                                    }
                                }
                                else if (pSetting->IsFlagSet(EffectSetting::USE_ASSOCIATED_ARMOR))
                                {
                                    if (pForm->GetFormType() == ARMO_ID)
                                    {
                                        QUEUED_FILE* pMale = QueueModelRecord(((TESObjectARMO*)pForm)->GetBipedTESModel(SEX_MALE),
                                            NiBSLODNode::GetLODMult((TESObject*)pForm), aucPriority, 0, true, 0, false);
                                        if (pMale && !bQueued)
                                        {
                                            pMale->pMagicItem = apMagicItem;
                                            bQueued = true;
                                            --aucPriority;
                                        }
                                        pFile = QueueModelRecord(((TESObjectARMO*)pForm)->GetBipedTESModel(SEX_FEMALE),
                                            NiBSLODNode::GetLODMult((TESObject*)pForm), aucPriority, 0, true, 0, false);
                                    }
                                }
                                else if (pSetting->IsFlagSet(EffectSetting::USE_ASSOCIATED_CREATURE))
                                {
                                    if (pForm->GetFormType() == NPC__ID)
                                    {
                                        BSSimpleList<char*>* pModels =
                                            (BSSimpleList<char*>*)((TESNPC*)pForm)->BuildDefaultModelList(true, true);
                                        NiTPointerList<QUEUED_FILE*>::NiTListIterator pos = kQueuedFiles.GetHeadPos();
                                        while (pos && kQueuedFiles.Get(pos)->ucPriority <= aucPriority)
                                            pos = pos->m_pkNext;
                                        QueueMagicItemModelList(pModels, pos, &aucPriority, apMagicItem, &bQueued, false, 0);
                                        pModels->RemoveAll();
                                        delete pModels;
                                    }
                                    if (pForm->GetFormType() == CREA_ID)
                                    {
                                        pFile = QueueModelRecord((TESCreature*)pForm, NiBSLODNode::GetLODMult((TESObject*)pForm),
                                            aucPriority, 0, false, 0, true);
                                        if (pFile)
                                            pFile->bIgnoreMarker = true;
                                    }
                                }
                            }
                            if (pFile && !bQueued)
                            {
                                pFile->pMagicItem = apMagicItem;
                                bQueued = true;
                                --aucPriority;
                            }
                            if (!pSetting->IsAssociatedItemLoaded() && !pSetting->IsAssociatedItemQueued()
                                && pSetting->IsFlagSet(EffectSetting::USE_ASSOCIATED_CREATURE))
                                MagicItem::iSummonedCreatureLoadedCount++;
                            pSetting->QueueAssociatedItem();
                        }
                    }
                    plist = static_cast<EffectItemList*>(plist->m_pkNext);
                }
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00439770 PC1.0 0x004397F0 XB1.0 ?.
ModelLoader::QUEUED_FILE* ModelLoader::QueueBoundObject(TESBoundObject* apBoundObject, UInt8 aucPriority,
    QUEUED_FILE* apFile, bool abSplitPath, TESObjectREFR* apQueuedForRef)
{
    if (apFile)
        apFile->bCancelled = false;
    if (apBoundObject && !apBoundObject->GetDeleted())
    {
        TESModel* pmodel = dynamic_cast<TESModel*>(apBoundObject);
        if (!pmodel && apQueuedForRef)
        {
            TESBipedModelForm* pBiped = dynamic_cast<TESBipedModelForm*>(apBoundObject);
            if (pBiped)
            {
                TESActorBase* pOwner = (TESActorBase*)apQueuedForRef->GetOwner();
                UInt32 uiSex = 0;
                if (pOwner && pOwner->GetFormType() == NPC__ID)
                    uiSex = pOwner->GetSex();
                pmodel = pBiped->GetWorldTESModel((SEX)uiSex);
            }
        }
        NiBSLODNode::ENUM_LOD_MULT eLODFadeMult = NiBSLODNode::GetLODMult((TESObject*)apBoundObject);
        if (apQueuedForRef && apQueuedForRef->GetVisibleDistant())
            eLODFadeMult = NiBSLODNode::LOD_MULT_DISTANTLOD;
        if (apBoundObject->GetFormType() == TREE_ID)
        {
            if (FileFinder::pFinder && FileFinder::pFinder->GetFileLoader() && FileFinder::pFinder->GetFileLoader()->bRequestsEnabled)
            {
                TESIconTree* pTexture = (TESObjectTREE*)apBoundObject;
                const char* pName = pTexture->TextureName.String();
                if (pName && *pName)
                {
                    char acPath[0x104];
                    char acStandardPath[0x104];
                    sprintf(acPath, "%s%s", pTexture->GetDefaultPath(), pTexture->GetTextureName());
                    StandardizeTexturePath(acPath, acStandardPath);
                    BSHash kDirectoryHash(acStandardPath, BSHash::HASH_DIRECTORY);
                    BSHash kFileHash(acStandardPath, BSHash::HASH_FILENAME);
                    BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_TEXTURES, kDirectoryHash,
                        kFileHash, acStandardPath);
                    if (pEntry)
                        tes->PreloadTextureEntry(pEntry);
                }
            }
        }
        apFile = QueueModelRecord(pmodel, eLODFadeMult, aucPriority, apFile, abSplitPath, apQueuedForRef, false);
        if (apFile)
            apFile->bCancelled = false;
    }
    return apFile;
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00438BB0 PC1.0 0x00438C30 XB1.0 ?.
ModelLoader::QUEUED_FILE* ModelLoader::QueueModelRecord(TESModel* apModel, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult,
    UInt8 aucPriority, QUEUED_FILE* apFile, bool abSplitPath, TESObjectREFR* apQueuedForRef, bool abForceQueue)
{
    QUEUED_FILE* pFile = apFile;
    if (pFile)
        pFile->bCancelled = false;
    if (!apModel)
        return pFile;
    const char* pModelPath = apModel->GetModel();
    if (!*pModelPath)
        return pFile;
    if (FileFinder::pFinder && FileFinder::pFinder->GetFileLoader() && FileFinder::pFinder->GetFileLoader()->bRequestsEnabled)
    {
        SInt32 iCount = apModel->TextureList.GetTextureCount();
        for (SInt32 i = 0; i < iCount; i++)
        {
            BSFileEntry* pEntry = apModel->TextureList.GetTextureOffsetArray()[i];
            if (pEntry)
                tes->PreloadTextureEntry(pEntry);
        }
    }
    if (!pFile)
        pFile = new QUEUED_FILE;
    pFile->pOwnerRef = apQueuedForRef;
    pFile->ucPriority = aucPriority;
    pFile->fQueuedTime = apModel->GetModelBoundSize();
    pFile->uiLODFadeMult = aeLODFadeMult;
    strcpy(pFile->acFileName, pModelPath);

    NiTListIterator kPos = kQueuedFiles.GetHeadPos();
    while (kPos)
    {
        QUEUED_FILE* pItem = kQueuedFiles.Get(kPos);
        if (!pItem->bCancelled && (pItem->ucPriority > aucPriority
            || (pItem->ucPriority == aucPriority && pItem->pRef && !(pFile->fQueuedTime < pItem->fQueuedTime))))
            break;
        kPos = kQueuedFiles.GetNextPos(kPos);
    }
    if (kPos)
        kPos = kQueuedFiles.InsertBefore((NiTPointerList<QUEUED_FILE*>::NiTListIterator)kPos, pFile);
    else
    {
        kQueuedFiles.AddTail(pFile);
        kPos = kQueuedFiles.GetTailPos();
    }
    if (bPumpAfterDistantLOD)
        PumpQueue();
    UInt8 ucPriority = aucPriority - 1;
    QueueModelList((BSSimpleList<char*>*)pFile->pLODList, kPos, ucPriority, apQueuedForRef, false, 0);

    bool bNPC = false;
    if (apQueuedForRef)
    {
        if (apQueuedForRef->GetFormType() == ACHR_ID)
            bNPC = true;
        else if (apQueuedForRef->GetFormType() != ACRE_ID)
            return pFile;
    }
    else if (!abForceQueue)
        return pFile;
    if (!bNPC)
    {
        TESCreature* pCreature = dynamic_cast<TESCreature*>(apModel);
        if (pCreature)
        {
            BSSimpleList<const char*>* pNIFFiles = pCreature->GetNIFFiles();
            char* pBasePath = new char[apModel->GetModelLength() + 1];
            strcpy(pBasePath, apModel->GetModel());
            char* pSlash = strrchr(pBasePath, '\\');
            if (pSlash)
                pSlash[1] = 0;
            QueueModelList((BSSimpleList<char*>*)pNIFFiles, kPos, ucPriority, apQueuedForRef, false, pBasePath);
            delete pBasePath;
            if (apQueuedForRef)
            {
                InventoryChanges* pChanges = InventoryChanges::GetInventoryChanges(apQueuedForRef, pCreature);
                ItemChange* pShield = pChanges->GetBestArmor(pCreature, BO_SHIELD, false);
                if (pShield)
                {
                    QueueBoundObject((TESBoundObject*)pShield->GetContainerObject(), ucPriority, 0, true, apQueuedForRef);
                    delete pShield;
                }
                float fValue;
                ItemChange* pWeapon = pChanges->GetBestWeapon(pCreature, fValue, WEAPON_NONE, false);
                if (pWeapon)
                {
                    QueueBoundObject((TESBoundObject*)pWeapon->GetContainerObject(), ucPriority, 0, true, apQueuedForRef);
                    delete pWeapon;
                }
                ItemChange* pAmmo = pChanges->GetBestAmmo(pCreature, false);
                if (pAmmo)
                {
                    QueueBoundObject((TESBoundObject*)pAmmo->GetContainerObject(), ucPriority, 0, true, apQueuedForRef);
                    delete pAmmo;
                }
            }
        }
    }

    if (abSplitPath)
    {
        const char* pSlash = strrchr(pModelPath, '\\');
        if (!pSlash || _strnicmp(pSlash + 1, "Skeleton", 8))
            return pFile;
        char acPath[0x104];
        strcpy(acPath, "Data\\");
        if (_strnicmp(pModelPath, "Meshes\\", 7))
            strcat(acPath, "Meshes\\");
        strcat(acPath, pModelPath);
        char* pName = strrchr(acPath, '\\');
        strcpy(pName, "\\Idle.KF");
        BSSimpleList<const char*>* pList = FileFinder::BuildFileList(acPath, pModelPath, true, 0);
        QueueModelList((BSSimpleList<char*>*)pList, kPos, ucPriority, apQueuedForRef, true, 0);
        delete pList;
        strcpy(pName, "\\Death.KF");
        pList = FileFinder::BuildFileList(acPath, pModelPath, true, 0);
        QueueModelList((BSSimpleList<char*>*)pList, kPos, ucPriority, apQueuedForRef, true, 0);
        delete pList;
        return pFile;
    }

    const char* pSlash = strrchr(pModelPath, '\\');
    Model* pModel;
    if ((!pModelMap->GetAt(pModelPath, pModel) && pSlash && !_strnicmp(pSlash + 1, "Skeleton", 8)) || abForceQueue)
    {
        if (!bNPC && (!apQueuedForRef || !IsModelQueued(apQueuedForRef, aucPriority, apModel)))
        {
            BSSimpleList<const char*>* pList = BuildKFFileList(pModelPath, 1);
            QueueModelList((BSSimpleList<char*>*)pList, kPos, ucPriority, apQueuedForRef, true, 0);
            delete pList;
        }
    }
    TESAnimation* pAnim = dynamic_cast<TESAnimation*>(apModel);
    if (!pAnim || !pAnim->HasKFFiles())
        return pFile;
    BSSimpleList<char*>* pList = new BSSimpleList<char*>;
    for (BSSimpleList<const char*>* pNode = pAnim->GetKFFiles(); pNode; pNode = pNode->m_pkNext)
    {
        const char* pSrc = pNode->m_item;
        char* pCopy = new char[strlen(pSrc) + 1];
        strcpy(pCopy, pSrc);
        pList->AddHead(pCopy);
    }
    char* pAnimPath = new char[apModel->GetModelLength() + 0xE];
    strcpy(pAnimPath, apModel->GetModel());
    char* pName = strrchr(pAnimPath, '\\');
    if (pName)
        strcpy(pName, "\\SpecialAnims\\");
    QueueModelList(pList, kPos, ucPriority, apQueuedForRef, true, pAnimPath);
    delete pAnimPath;
    delete pList;
    return pFile;
}

// Lets trees queue while the tree manager exists; never set in 1.0 code. Declared so the pre-1.2 caller
// compiles; not linked.
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AF9878 PC1.0 0x00AE07F8 XB1.0 ?. Name src: inferred
extern bool bAllowTreeQueue;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00439960 PC1.0 0x004399E0 XB1.0 ?.
void ModelLoader::QueueReference(TESObjectREFR* apRef, UInt8 aePriority)
{
    if (pSaveLoadGame->GetLoading() && !pSaveLoadGame->GetAllowChanges())
        return;
    if (!apRef || apRef->GetDeleted())
        return;
    if (apRef->Get3D() && !apRef->HasTemp3D())
        return;
    if (apRef->IsMarker() && apRef->GetObjectReference()->GetFormType() != LIGH_ID)
        return;
    if (apRef->GetObjectReference()->GetFormType() == SOUN_ID)
        return;
    if (pTreeManager && !bAllowTreeQueue && apRef->GetObjectReference()->GetFormType() == TREE_ID)
        return;
    if (apRef == (TESObjectREFR*)pPlayer)
        return;
    if (!pSaveLoadGame->GetLoading() && apRef->IsActor() && ((Actor*)apRef)->GetCurrentAIProcess()->GetProcessLevel()
        && ((Actor*)apRef)->GetCurrentAIProcess()->GetProcessLevel() != PROCESS_TYPE_MIDDLE_HIGH)
        Warning("Actor '%s' is queuing his art but is not in a high or Middlehigh process.", apRef->GetFormEditorID());
    if (apRef->IsActor() && ((Actor*)apRef)->GetCombatController())
        ((Actor*)apRef)->GetCombatController()->SetStrategy(CombatController::NONE);

    NiTListIterator pos;
    QUEUED_FILE* pFile = FindQueuedReference(apRef, pos);
    if (pFile)
        kQueuedFiles.RemovePos((NiTPointerList<QUEUED_FILE*>::NiTListIterator&)pos);
    pFile = QueueBoundObject(apRef->GetObjectReference(), aePriority, pFile, apRef->IsDead(false), apRef);
    if (pFile)
    {
        pFile->bCancelled = false;
        pFile->pRef = apRef;
        pFile->uiMapKey = apRef->GetFormID();
        kQueuedReferencesMap.SetAt(apRef->GetFormID(), apRef);
        BSFileLoader* pLoader = FileFinder::GetFinderFileLoader();
        if (apRef->GetVisibleDistant() && !apRef->Get3D() && !Interface::GetLoadingMenuVisible())
        {
            NiNode* pNode = 0;
            if (apRef->GetObjectReference()->GetFormType() != TREE_ID)
            {
                char acDistantFile[0x104];
                TESModel::GetDistantModelName(acDistantFile, apRef->GetObjectReference());
                Model* pModel = FindModel(acDistantFile);
                if (pModel && pModel->GetModel())
                {
                    NiObject* pClone = pModel->GetModel()->Clone();
                    if (pClone)
                    {
                        pNode = pClone->IsNode();
                        if (!pNode)
                        {
                            NiPointer<NiObject> spClone(pClone);
                        }
                        else if (pNode->IsFadeNode())
                            ((BSFadeNode*)pNode)->SetLODMultType(NiBSLODNode::LOD_MULT_DISTANTLOD);
                    }
                }
            }
            else if (!pLoader || !pLoader->bRequestsEnabled)
            {
                TESObjectTREE* pTree = (TESObjectTREE*)apRef->GetObjectReference();
                if (pTree)
                {
                    pNode = pTree->BuildDistant3D(0);
                    if (pNode)
                    {
                        NiGeometry* pGeom = (NiGeometry*)pNode->GetAt(0);
                        NiGeometryData* pData = pGeom->GetModelData();
                        pData->SetConsistency(NiGeometryData::STATIC);
                        pData->SetKeepFlags(0x11);
                        pData->SetCompressFlags(0x1F);
                        BSShaderManager::PrepareObject(pGeom, 1, 1, 1);
                        BSShaderProperty* pProp = (BSShaderProperty*)pGeom->GetProperty(NiProperty::SHADE);
                        if (pProp)
                        {
                            pProp->ulFlags |= 0x402000;
                            pProp->iLastRenderPassState = 0;
                        }
                    }
                }
            }
            if (pNode)
            {
                pNode->SetTranslate(apRef->GetLocationOnReference());
                pNode->SetRotate(apRef->GetOrientation());
                pNode->SetScale(apRef->GetScale());
                apRef->Set3DSimple(pNode);
                tes->AttachModel(apRef, apRef->GetParentCell(), 0, 0);
                apRef->SetHasTemp3D(true);
            }
        }
    }
    else
        tes->AttachModel(apRef, apRef->GetParentCell(), 0, 0);
    if (apRef->GetObjectReference()->GetFormType() == NPC__ID)
    {
        TESNPC* pNPC = (TESNPC*)apRef->GetObjectReference();
        if (pNPC)
        {
            BipedAnim* pBipedAnim = apRef->GetBiped();
            if (!pBipedAnim)
                pBipedAnim = pNPC->CreateBipedAnim(apRef);
            if (pBipedAnim)
            {
                pNPC->InitParts(apRef, pBipedAnim);
                pBipedAnim->QueueBipedParts(aePriority - 1);
                if (BSFaceGenManager::GetUseMultiThreading())
                    BSFaceGenManager::AddHeadToQueue(apRef, pBipedAnim, aePriority, 0);
            }
        }
    }
    if (apRef->IsActor())
        ((Actor*)apRef)->PreloadPermanentMagic();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435800 PC1.0 0x00435800 XB1.0 ?.
void ModelLoader::RequestArchiveEntries(UInt8 aucPriority)
{
    if (!FileFinder::pFinder)
        return;
    BSFileLoader* pLoader = FileFinder::pFinder->GetFileLoader();
    if (!pLoader)
        return;
    NiTListIterator kPos = kQueuedFiles.GetHeadPos();
    while (kPos)
    {
        QUEUED_FILE* pFile = kQueuedFiles.GetNext(kPos);
        if (pFile && pFile->ucPriority > aucPriority)
            return;
        Model* pModel = 0;
        if (!pFile || pFile->bCancelled || !pFile->acFileName[0])
            continue;
        if (pModelMap->GetAt(pFile->acFileName, pModel) && pModel)
            continue;
        BSStringT<char> kPath;
        BSFileEntry* pEntry;
        if (pFile->pRef && pFile->pRef->GetObjectReference() && pFile->pRef->GetObjectReference()->GetFormType() == TREE_ID)
        {
            kPath.SPrintF("Trees%s", pFile->acFileName);
            BSHash kFileHash(kPath.String(), BSHash::HASH_FILENAME);
            BSHash kDirectoryHash(kPath.String(), BSHash::HASH_DIRECTORY);
            pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_MESHES, kDirectoryHash, kFileHash, 0);
        }
        else
        {
            if (pFile->pRef && pFile->pRef->GetObjectReference() && pFile->pRef->GetObjectReference()->GetFormType() == NPC__ID)
                BSFaceGenManager::PreloadFaceGenFiles(dynamic_cast<TESNPC*>(pFile->pRef->GetObjectReference()));
            kPath.SPrintF("%s\\%s", "Meshes", pFile->acFileName);
            BSHash kFileHash(kPath.String(), BSHash::HASH_FILENAME);
            BSHash kDirectoryHash(kPath.String(), BSHash::HASH_DIRECTORY);
            pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_MESHES, kDirectoryHash, kFileHash, 0);
        }
        if (pEntry)
            pLoader->RequestEntry(0, pEntry);
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004328A0 PC1.0 0x00432950 XB1.0 ?.
inline bool ModelLoader::IsTreeLoading(QUEUED_FILE* apFile)
{
    bool bResult;
    if (apFile && !apFile->bCancelled)
        bResult = pTreeManager->IsTreeLoadPending(apFile->pRef);
    else
        bResult = false;
    return bResult;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004376E0 PC1.0 0x00437770 XB1.0 ?.
void ModelLoader::ProcessQueue()
{
    if (pCurrentFile || pCurrentTask || pCurrentLoad)
        return;
    if (kQueuedFiles.GetSize())
        pCurrentFile = kQueuedFiles.GetHead();
    if (pCurrentFile)
    {
        Model* pModel = 0;
        KFModel* pKFModel = 0;
        bool bTreeLoading = IsTreeLoading(pCurrentFile);
        if ((!pCurrentFile->bKF && pModelMap->GetAt(pCurrentFile->acFileName, pModel))
            || pKFModelMap->GetAt(pCurrentFile->acFileName, pKFModel) || bTreeLoading || pCurrentFile->bCancelled)
        {
            fFilesFinishedThisFrame += (pSaveLoadGame->GetLoading() || Interface::IsInMenuMode() || bBackgroundLoadLoading)
                ? fBackgroundLoadingPerLoop.uValue.f : fBackgroundLoadClonedPerLoop.uValue.f;
            if (fFilesFinishedThisFrame < 1.0f)
                pCurrentFile = 0;
            else
            {
                if (bCloneModelsInBackground.uValue.b)
                {
                    bool bBusy = false;
                    do
                    {
                        if (pCurrentFile->bCancelled)
                        {
                            RemoveQueuedFile(pCurrentFile, 0);
                            delete pCurrentFile;
                            pCurrentFile = 0;
                        }
                        else if (pCurrentFile->pRef && pCurrentFile->pRef->IsActor() && (!pKFModel || pCurrentFile->pAnimIdle))
                        {
                            FinishQueuedFile(pCurrentFile, bTreeLoading, pModel, pKFModel);
                            if (fFilesFinishedThisFrame >= 1.0f)
                                fFilesFinishedThisFrame -= 1.0;
                            if (pCurrentFile->pRef)
                                kQueuedReferencesMap.RemoveAt(pCurrentFile->uiMapKey);
                            kQueuedFiles.Remove(pCurrentFile);
                            FreeQueuedFileData(pCurrentFile);
                            delete pCurrentFile;
                            pCurrentFile = 0;
                        }
                        else
                        {
                            bBusy = !BackgroundTaskManager::Get()->IsThreadIdle();
                            if (!bBusy)
                            {
                                StartCloneTask(pCurrentFile, bTreeLoading, pModel, pKFModel);
                                kQueuedFiles.Remove(pCurrentFile);
                            }
                        }
                        if (!kQueuedFiles.GetSize() || fFilesFinishedThisFrame < 1.0f || bBusy)
                        {
                            pCurrentFile = 0;
                            break;
                        }
                        pCurrentFile = kQueuedFiles.GetHead();
                        pModel = 0;
                        pKFModel = 0;
                        bTreeLoading = IsTreeLoading(pCurrentFile);
                        if (bTreeLoading)
                            continue;
                        if (pCurrentFile->bKF)
                        {
                            pKFModelMap->GetAt(pCurrentFile->acFileName, pKFModel);
                            if (pKFModel)
                                continue;
                        }
                        else
                        {
                            pModelMap->GetAt(pCurrentFile->acFileName, pModel);
                            if (pModel)
                                continue;
                        }
                        if (!pCurrentFile->bCancelled)
                            break;
                    } while (pCurrentFile);
                }
                else
                {
                    for (;;)
                    {
                        if (!pKFModel || pCurrentFile->pAnimIdle)
                        {
                            FinishQueuedFile(pCurrentFile, bTreeLoading, pModel, pKFModel);
                            if (fFilesFinishedThisFrame >= 1.0f)
                                fFilesFinishedThisFrame -= 1.0f;
                        }
                        if (pCurrentFile->pRef)
                            kQueuedReferencesMap.RemoveAt(pCurrentFile->uiMapKey);
                        kQueuedFiles.Remove(pCurrentFile);
                        delete pCurrentFile;
                        if (!kQueuedFiles.GetSize() || fFilesFinishedThisFrame < 1.0f)
                        {
                            pCurrentFile = 0;
                            break;
                        }
                        pCurrentFile = kQueuedFiles.GetHead();
                        pModel = 0;
                        pKFModel = 0;
                        bTreeLoading = IsTreeLoading(pCurrentFile);
                        if (bTreeLoading)
                            continue;
                        if (pCurrentFile->bKF)
                        {
                            pKFModelMap->GetAt(pCurrentFile->acFileName, pKFModel);
                            if (pKFModel)
                                continue;
                        }
                        else
                        {
                            pModelMap->GetAt(pCurrentFile->acFileName, pModel);
                            if (pModel)
                                continue;
                        }
                        break;
                    }
                    if (fFilesFinishedThisFrame > 1.0f)
                        fFilesFinishedThisFrame = 0.0f;
                }
            }
        }
        while (pCurrentFile && pCurrentFile->bCancelled)
        {
            RemoveQueuedFile(pCurrentFile, 0);
            delete pCurrentFile;
            pCurrentFile = kQueuedFiles.GetSize() ? kQueuedFiles.GetHead() : 0;
        }
        if (pCurrentFile && !pCurrentTask && !pCurrentLoad)
        {
            if (pCurrentFile->pRef && pCurrentFile->pRef->GetObjectReference()->GetFormType() == TREE_ID)
            {
                pCurrentLoad = (STREAM_LOAD*)pTreeManager;
                ((BSTreeManager*)pCurrentLoad)->QueueTreeLoad(pCurrentFile->pRef,
                    (TESObjectTREE*)pCurrentFile->pRef->GetObjectReference());
            }
            else
            {
                pCurrentTask = new ModelLoaderStreamTask(pCurrentFile);
                BackgroundTaskManager::Get()->AddTask(pCurrentTask);
            }
        }
    }
    FinishCloneTasks(false);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00437D30 PC1.0 0x00437DC0 XB1.0 ?.
void ModelLoader::FinishFirstNonActorFile()
{
    static QUEUED_FILE* pLastCurrentFile = 0;
    if (pLastCurrentFile == pCurrentFile)
        return;
    TESObjectREFR* pLastOwnerRef = 0;
    Model* pModel = 0;
    KFModel* pKFModel = 0;
    NiTListIterator kPos = kQueuedFiles.GetHeadPos();
    while (kPos)
    {
        QUEUED_FILE* pFile = kQueuedFiles.GetNext(kPos);
        if (bCloneModelsInBackground.uValue.b && pFile->bCancelled)
        {
            RemoveQueuedFile(pFile, 0);
            delete pFile;
        }
        else if (pFile->pRef && pFile->pRef != pLastOwnerRef && !pFile->pRef->IsActor())
        {
            bool bTreeLoading = pFile->bCancelled ? false : pTreeManager->IsTreeLoadPending(pFile->pRef);
            if (pFile != pCurrentFile || (!pCurrentTask && !pCurrentLoad))
            {
                if ((!pFile->bKF && pModelMap->GetAt(pFile->acFileName, pModel))
                    || pKFModelMap->GetAt(pFile->acFileName, pKFModel) || bTreeLoading)
                {
                    if (bCloneModelsInBackground.uValue.b)
                    {
                        if (pFile->pRef && pFile->pRef->IsActor() && (!pKFModel || pFile->pAnimIdle))
                        {
                            FinishQueuedFile(pFile, bTreeLoading, pModel, pKFModel);
                            if (pFile == pCurrentFile)
                                pCurrentFile = 0;
                            if (pFile->pRef)
                                kQueuedReferencesMap.RemoveAt(pFile->uiMapKey);
                            kQueuedFiles.Remove(pFile);
                            FreeQueuedFileData(pFile);
                            delete pFile;
                        }
                        else
                        {
                            StartCloneTask(pFile, bTreeLoading, pModel, pKFModel);
                            if (pFile == pCurrentFile)
                                pCurrentFile = 0;
                            kQueuedFiles.Remove(pFile);
                        }
                    }
                    else
                    {
                        if (!pKFModel || pCurrentFile->pAnimIdle)
                            FinishQueuedFile(pFile, bTreeLoading, pModel, pKFModel);
                        if (pFile == pCurrentFile)
                            pCurrentFile = 0;
                        if (pFile->pRef)
                            kQueuedReferencesMap.RemoveAt(pFile->uiMapKey);
                        kQueuedFiles.Remove(pFile);
                        delete pFile;
                    }
                    return;
                }
            }
            pLastOwnerRef = pFile->pOwnerRef;
        }
    }
    pLastCurrentFile = pCurrentFile;
}

// Sleeps (abReal) or advances the fake clock by the time. Name src: inferred
void SleepOrAdvanceClock(UInt32 auiMilliseconds, bool abReal);

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00437F60 PC1.0 0x00437FF0 XB1.0 ?.
void ModelLoader::PumpQueue()
{
    static QUEUED_FILE* pLastFile = 0;
    static bool bIdle = false;
    static bool bRunning = false;
    if (bRunning)
        return;
    bRunning = true;
    if (pCurrentTask || pCurrentLoad || kFaceGenQueue.GetSize())
        SleepOrAdvanceClock(GetLoaderSleepTime(), bBackgroundLoadLoading);
    RetireCurrentTask();
    FinishCurrentLoad();
    ProcessQueue();
    if (BSFaceGenManager::GetUseMultiThreading())
        BSFaceGenManager::GetInstance()->ProcessCurrentQueue(); // static called through the instance: GetInstance() still runs
    if (!(kCloneTasks.GetSize() + kQueuedFiles.GetSize()) && !bIdle)
    {
        bIdle = true;
        bRunning = false;
        return;
    }
    if (pCurrentFile && pCurrentFile != pLastFile)
    {
        bIdle = false;
        pLastFile = pCurrentFile;
    }
    bRunning = false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435C80 PC1.0 0x00435C80 XB1.0 ?.
void ModelLoaderCloneTask::Run()
{
    bool bDisabled = IsRefDisabled(pQueuedFile->pRef);
    if (pQueuedFile->pRef && !bDisabled && (!pKFModel || pQueuedFile->pAnimIdle))
    {
        if (tes->IsCellLoaded(pQueuedFile->pRef->GetParentCell(), false))
        {
            SInt32 iTries = 0;
            bool bQueue = false;
            if (!Renderer::QCanResume())
            {
                do
                {
                    if (iTries >= 3)
                    {
                        bQueue = true;
                        break;
                    }
                    NiSleep(5);
                    iTries++;
                } while (!Renderer::QCanResume());
            }
            if (!bQueue && !pQueuedFile->pRef->IsActor() && (UInt8)tes->CanAttach3D(pQueuedFile->pRef)
                && !pQueuedFile->pRef->m_spData3D)
                pQueuedFile->sp3D = pQueuedFile->pRef->Load3D();
            if (pQueuedFile->sp3D)
            {
                bWasAppCulled = pQueuedFile->sp3D->GetAppCulled();
                pQueuedFile->sp3D->SetAppCulled(true);
            }
        }
        else if (pDataHandler->GetCheckingModels() && !pQueuedFile->pRef->m_spData3D)
            pQueuedFile->pRef->Load3D();
    }
    if (pModel && pQueuedFile->pDistantData)
        pModelLoader->PlaceDistantLOD(pModel, pQueuedFile->pDistantData);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00437630 PC1.0 0x004376C0 XB1.0 ?.
void ModelLoaderCloneTask::Finish()
{
    if (uiState == 2)
        return;
    if (pQueuedFile->sp3D)
        pQueuedFile->sp3D->SetAppCulled(bWasAppCulled);
    if (pKFModel && !pQueuedFile->pAnimIdle)
        return;
    pModelLoader->FinishQueuedFile(pQueuedFile, bAttachOnly, pModel, pKFModel);
    if (pQueuedFile->pRef && !pKFModel && !pQueuedFile->pRef->m_spData3D)
    {
        Warning("Ref %s doesn't have 3D at end of attach, if NPC cancelling head", pQueuedFile->pRef->GetFormEditorID());
        pModelLoader->MarkFaceGenForDeletion(pQueuedFile->pRef);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00435460 PC1.0 F0x00435460 XB1.0 ?.
void ModelLoader::CancelReferencesForCell(TESObjectCELL* apCell)
{
    if (!kQueuedFiles.GetSize() && !kCloneTasks.GetSize())
        return;
    NiTListIterator pos = kQueuedFiles.GetHeadPos();
    while (pos)
    {
        QUEUED_FILE* pFile = kQueuedFiles.GetNext(pos);
        if (pFile->pOwnerRef && pFile->pOwnerRef->GetParentCell() == apCell)
        {
            TESObjectREFR* pref = pFile->pRef;
            if (pref && pref->GetObjectReference() && pref->GetObjectReference()->GetFormType() == NPC__ID)
            {
                BSFaceGenManager::MarkNodeForDeletion(pref, false);
                BSFaceGenManager::MarkNodeForDeletion(pref, true);
            }
            if (bCloneModelsInBackground.uValue.b)
                pFile->bCancelled = true;
            else
            {
                NiTListIterator kRemovePos = pos ? kQueuedFiles.GetPrevPos(pos) : kQueuedFiles.GetTailPos();
                pos = kRemovePos ? kQueuedFiles.GetPrevPos(kRemovePos) : 0;
                RemoveQueuedFile(pFile, kRemovePos);
                delete pFile;
                if (!pos)
                    pos = kQueuedFiles.GetHeadPos();
            }
        }
    }
    for (NiTListIterator kPos = kCloneTasks.GetHeadPos(); kPos; kPos = kCloneTasks.GetNextPos(kPos))
    {
        CLONE_TASK_DATA* pTask = kCloneTasks.Get(kPos);
        QUEUED_FILE* pFile;
        if (pTask && (pFile = pTask->pQueuedFile) != 0 && pFile->pOwnerRef && pFile->pOwnerRef->GetParentCell() == apCell)
        {
            TESObjectREFR* pref = pFile->pRef;
            if (pref && pref->GetObjectReference() && pref->GetObjectReference()->GetFormType() == NPC__ID)
            {
                BSFaceGenManager::MarkNodeForDeletion(pref, false);
                BSFaceGenManager::MarkNodeForDeletion(pref, true);
            }
            if (pFile->pTask)
                pFile->pTask->uiState = 2;
        }
    }
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00439DC0 XB1.2.1 0x82153F50 PC1.2 0x00439C40 PC1.1 - PC1.0 - XB1.0 -.
void ModelLoader::CancelReference(TESObjectREFR* apRef)
{
    NiPointer<QueuedReference> spqueuedReference;
    if (pQueuedReferencesMap->GetAt(apRef, spqueuedReference))
        ((IOManager*)::pIOManager)->CancelTask(spqueuedReference);
    NiPointer<QueuedHelmet> spqueuedHelmet;
    if (pQueuedHelmetMap->GetAt(apRef, spqueuedHelmet))
        ((IOManager*)::pIOManager)->CancelTask(spqueuedHelmet);
}
#else
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432840 PC1.0 0x004328F0 XB1.0 ?.
void ModelLoader::MarkFaceGenForDeletion(TESObjectREFR* apRef)
{
    if (apRef && apRef->GetObjectReference() && apRef->GetObjectReference()->GetFormType() == NPC__ID)
    {
        BSFaceGenManager::MarkNodeForDeletion(apRef, false);
        BSFaceGenManager::MarkNodeForDeletion(apRef, true);
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00433A90 PC1.0 0x00433B60 XB1.0 ?.
ModelLoader::QUEUED_FILE* ModelLoader::FindQueuedReference(TESObjectREFR* apRef, NiTListIterator& arPos)
{
    TESObjectREFR* pQueuedRef;
    if (kQueuedReferencesMap.GetAt(apRef->GetFormID(), pQueuedRef) && (kQueuedFiles.GetSize() || kCloneTasks.GetSize()))
    {
        for (NiTListIterator kPos = kQueuedFiles.GetHeadPos(); kPos; kPos = kQueuedFiles.GetNextPos(kPos))
        {
            QUEUED_FILE* pQueued = kQueuedFiles.Get(kPos);
            if (pQueued->pRef && pQueued->pRef == apRef)
            {
                arPos = kPos;
                return pQueued;
            }
        }
    }
    return 0;
}

// 1.0/1.1: drops every queued file (marking queued NPC heads for deletion), deletes the clone tasks and, when
// asked, frees the unreferenced models.
// Name src: OR PDB. Args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00435A20 PC1.0 0x00435A20 XB1.0 ?.
void ModelLoader::CancelAllFiles(bool abClearUnused)
{
    NiTListIterator pos;
    while ((pos = kQueuedFiles.GetHeadPos()) != 0)
    {
        do
        {
            QUEUED_FILE* pFile = kQueuedFiles.GetNext(pos);
            NiTListIterator kRemovePos = pos ? kQueuedFiles.GetPrevPos(pos) : kQueuedFiles.GetTailPos();
            pos = kRemovePos ? kQueuedFiles.GetPrevPos(kRemovePos) : 0;
            TESObjectREFR* pRef = pFile->pRef;
            if (pRef && pRef->GetObjectReference() && pRef->GetObjectReference()->GetFormType() == NPC__ID)
            {
                BSFaceGenManager::MarkNodeForDeletion(pRef, false);
                BSFaceGenManager::MarkNodeForDeletion(pRef, true);
            }
            RemoveQueuedFile(pFile, kRemovePos);
            delete pFile;
        } while (pos);
    }
    DeleteCloneTasks();
    if (abClearUnused)
        ClearUnusedModels();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00436280 PC1.0 0x00436280 XB1.0 ?.
void ModelLoader::CancelReference(TESObjectREFR* apRef, bool abForce, UInt32 auiFlags)
{
    TESObjectREFR* pQueued;
    if (!kQueuedReferencesMap.GetAt(apRef->GetFormID(), pQueued))
        return;
    int iForce = abForce;
    NiTListIterator pos = kQueuedFiles.GetHeadPos();
    while (pos)
    {
        QUEUED_FILE* pFile = kQueuedFiles.GetNext(pos);
        if (pFile->pOwnerRef == apRef)
        {
            if (!iForce && bCloneModelsInBackground.uValue.b)
                pFile->bCancelled = true;
            else
            {
                NiTListIterator kRemovePos = pos ? kQueuedFiles.GetPrevPos(pos) : kQueuedFiles.GetTailPos();
                pos = kRemovePos ? kQueuedFiles.GetPrevPos(kRemovePos) : 0;
                RemoveQueuedFile(pFile, kRemovePos);
                delete pFile;
                if (!pos)
                    pos = kQueuedFiles.GetHeadPos();
            }
        }
    }
    NiTListIterator kPos = kCloneTasks.GetHeadPos();
    while (kPos)
    {
        CLONE_TASK_DATA* pTask = kCloneTasks.Get(kPos);
        if (pTask && pTask->pQueuedFile && pTask->pQueuedFile->pOwnerRef == apRef && pTask->pQueuedFile->pTask)
            pTask->pQueuedFile->pTask->uiState = 2;
        kPos = kCloneTasks.GetNextPos(kPos);
    }
    if (!abForce)
        MarkFaceGenForDeletion(apRef);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00439EC0 PC1.0 0x00439F20 XB1.0 ?.
void ModelLoader::LowerQueuedPriorities(TESObjectCELL* apCell, UInt8 aucPriority)
{
    if (!kQueuedFiles.GetSize())
        return;
    NiTListIterator pos = kQueuedFiles.GetHeadPos();
    while (pos)
    {
        QUEUED_FILE* pFile = kQueuedFiles.Get(pos);
        if (pFile->ucPriority > aucPriority)
            break;
        if (pFile->bCancelled)
        {
            NiTListIterator kRemovePos = pos;
            pos = kQueuedFiles.GetNextPos(pos);
            RemoveQueuedFile(pFile, kRemovePos);
            delete pFile;
        }
#if OBLIVION_VERSION >= OBLIVION_1_1_425
        // 1.1 leaves the file that is loading right now alone.
        else if (pFile->pRef && pFile->pRef->GetParentCell() != apCell && pFile != pCurrentFile)
#else
        else if (pFile->pRef && pFile->pRef->GetParentCell() != apCell)
#endif
        {
            UInt8 ucPriority = pFile->ucPriority + 1;
            TESObjectREFR* pRef = pFile->pRef;
            CancelReference(pRef, true, 1);
            QueueReference(pRef, ucPriority);
            pos = kQueuedFiles.GetHeadPos();
        }
        else
            pos = kQueuedFiles.GetNextPos(pos);
    }
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043DF10 XB1.2.1 0x82154D20 PC1.2 0x0043E050 PC1.1 0x00439DE0 PC1.0 0x00439E60 XB1.0 -.
void ModelLoader::UpdateQueuedReferencePriorities()
{
    LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::LockFreeMapIterator iterator;
    do
    {
        TESObjectREFR* pKey = 0;
        NiPointer<QueuedReference> spqueuedReference;
        if (pQueuedReferencesMap->GetNext(iterator, pKey, spqueuedReference, true))
        {
            QueuedReference* pTask = spqueuedReference;
            TESObjectCELL* pcell = pKey->GetParentCell();
            if (pcell)
            {
                IO_TASK_PRIORITY eoldPriority = (IO_TASK_PRIORITY)(UInt8)(pTask->Key >> 16);
                IO_TASK_PRIORITY enewPriority = tes->GetCellPriority(pcell, 0);
                if (eoldPriority != enewPriority)
                    pTask->Requeue(enewPriority);
            }
        }
    } while (!(iterator.cFlags & 2));
}
#else
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00439DE0 PC1.0 F0x00439E60 XB1.0 ?.
void ModelLoader::UpdateQueuedReferencePriorities()
{
    NiPoint3 kPlayerPos = pPlayer->GetLocationOnReference();
    NiTListIterator pos = kQueuedFiles.GetHeadPos();
    while (pos)
    {
        QUEUED_FILE* pFile = kQueuedFiles.Get(pos);
        if (pFile->bCancelled)
        {
            NiTListIterator kRemovePos = pos;
            pos = kQueuedFiles.GetNextPos(pos);
            RemoveQueuedFile(pFile, kRemovePos);
            delete pFile;
        }
        else if (pFile->pRef)
        {
            UInt8 enewPriority = (UInt8)tes->GetCellPriority(pFile->pRef->GetParentCell(), &kPlayerPos);
#if OBLIVION_VERSION >= OBLIVION_1_1_425
            // 1.1 leaves the reference that is loading right now alone.
            if (enewPriority != pFile->ucPriority
                && !(pCurrentFile && pCurrentFile->pRef && pFile->pRef && pCurrentFile->pRef == pFile->pRef))
#else
            if (enewPriority != pFile->ucPriority)
#endif
            {
                TESObjectREFR* pRef = pFile->pRef;
                CancelReference(pRef, true, 1);
                QueueReference(pRef, enewPriority);
                pos = kQueuedFiles.GetHeadPos();
            }
            else
                pos = kQueuedFiles.GetNextPos(pos);
        }
        else
            pos = kQueuedFiles.GetNextPos(pos);
    }
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043E000 XB1.2.1 0x82155218 PC1.2 0x0043E140 PC1.1 0x004339E0 PC1.0 0x00433AB0 XB1.0 -.
bool ModelLoader::IsFileQueuedForCell(TESObjectCELL* apCell)
{
    LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::LockFreeMapIterator iterator;
    do
    {
        TESObjectREFR* pRef = 0;
        NiPointer<QueuedReference> spqueuedReference;
        if (pQueuedReferencesMap->GetNext(iterator, pRef, spqueuedReference, true) && pRef->GetParentCell() == apCell)
            return true;
    } while (!(iterator.cFlags & 2));
    return false;
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004339E0 PC1.0 F0x00433AB0 XB1.0 ?.
bool ModelLoader::IsFileQueuedForCell(TESObjectCELL* apCell)
{
    if (!kQueuedFiles.GetSize() && !kCloneTasks.GetSize())
        return false;
    NiTListIterator pos = kQueuedFiles.GetHeadPos();
    while (pos)
    {
        QUEUED_FILE* pFile = kQueuedFiles.GetNext(pos);
        if (!pFile->bCancelled && pFile->pRef && pFile->pRef->GetParentCell() == apCell)
            return true;
    }
    pos = kCloneTasks.GetHeadPos();
    while (pos)
    {
        CLONE_TASK_DATA* pTask = kCloneTasks.GetNext(pos);
        if (pTask && pTask->pQueuedFile->pRef && pTask->pQueuedFile->pRef->GetParentCell() == apCell)
            return true;
    }
    return false;
}
#endif

#if OBLIVION_VERSION < OBLIVION_1_2_0214
bool g_bCharacterUnloading3D = false;
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AED368 PC1.0 0x00AD7310 XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> iExteriorPriority("iExteriorPriority:BackgroundLoad", (SInt32)50);
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00438540 XB1.2.1 0x82153E98 PC1.2 0x004382E0 PC1.1 - PC1.0 - XB1.0 -.
void ModelLoader::ReleaseKF(const char* apKFFileName, bool abDeleteIfUnreferenced)
{
    KFModel* pkfModel = 0;
    if (pKFModelMap->GetAt(apKFFileName, pkfModel))
    {
        pkfModel->DecRefCount();
        if (abDeleteIfUnreferenced && !pkfModel->GetRefCount())
        {
            pKFModelMap->RemoveAt(apKFFileName);
            delete pkfModel;
        }
    }
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004398D0 XB1.2.1 0x8214F1A8 PC1.2 0x00439750 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedTreeModel::Cancel(bool abFinished)
{
    QueuedFile::Cancel(abFinished);
    pTreeManager->RemoveBackgoundLoadedTree(pRef);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043D770 XB1.2.1 0x8214F260 PC1.2 0x0043D8D0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedMagicItem::QueueMe()
{
    bool beffectModelQueued = false;
    if (pEffectSetting->cModel.Length() > 0 && !pEffectSetting->IsEffectQueued())
    {
        pModelLoader->QueueModel(this->pEffectSetting, GetIOTaskPriority(), this, NiBSLODNode::LOD_MULT_NONE, false, true, false);
        beffectModelQueued = true;
    }
    this->pEffectSetting->QueueEffect();
    EffectItemList* plist = pMagicItem;
    if (!plist->IsEmpty())
    {
        while (plist)
        {
            EffectItem* pitem = plist->GetItem();
            EffectSetting* pes = pitem->GetEffectSetting();
            if (pes->IsAssociatedItemUsed())
            {
                if (!beffectModelQueued || !pes->IsAssociatedItemQueued())
                {
                    TESForm* pform = TESForm::GetFormByNumericID(pes->GetAssociatedItemID());
                    if (pform)
                    {
                        if (pes->IsFlagSet(EffectSetting::USE_ASSOCIATED_WEAPON))
                        {
                            if (pform->GetFormType() == WEAP_ID && static_cast<TESModel*>((TESObjectWEAP*)pform)->cModel.Length() > 0)
                                pModelLoader->QueueModel((TESObjectWEAP*)pform, GetIOTaskPriority(), this,
                                    NiBSLODNode::GetLODMult((TESObject*)pform), false, true, false);
                        }
                        else if (pes->IsFlagSet(EffectSetting::USE_ASSOCIATED_ARMOR))
                        {
                            if (pform->GetFormType() == ARMO_ID)
                            {
                                pModelLoader->QueueModel(((TESObjectARMO*)pform)->GetBipedTESModel(SEX_MALE), GetIOTaskPriority(), this,
                                    NiBSLODNode::GetLODMult((TESObject*)pform), false, true, false);
                                pModelLoader->QueueModel(((TESObjectARMO*)pform)->GetBipedTESModel(SEX_FEMALE), GetIOTaskPriority(), this,
                                    NiBSLODNode::GetLODMult((TESObject*)pform), false, true, false);
                            }
                        }
                        else if (pes->IsFlagSet(EffectSetting::USE_ASSOCIATED_CREATURE))
                        {
                            if (pform->GetFormType() == LVLC_ID)
                            {
                                TESContainer tempcont;
                                ((TESLevCreature*)pform)->CalculateCurrentFormList(
                                    pPlayer->GetLevel(), 1, &tempcont);
                                pform = tempcont.GetObjectbyIndex(0);
                            }
                            if (pform)
                            {
                                if (pform->GetFormType() == NPC__ID)
                                {
                                    BSSimpleList<const char*>* modelList = ((TESNPC*)pform)->BuildDefaultModelList(true, true);
                                    pModelLoader->QueueModelList(modelList, 0, GetIOTaskPriority(), this, 0);
                                    modelList->RemoveAll();
                                    delete modelList;
                                }
                                else if (pform->GetFormType() == CREA_ID)
                                {
                                    TESModel* pAnimList = (TESCreature*)pform;
                                    pModelLoader->QueueAnimations(pAnimList, GetIOTaskPriority(), this, 0, true, true);
                                    pModelLoader->QueueModel(pAnimList, GetIOTaskPriority(), this,
                                        NiBSLODNode::GetLODMult((TESObject*)pform), true, true, false);
                                    pModelLoader->QueueCreatureParts(pAnimList, GetIOTaskPriority(), this, 0);
                                }
                            }
                        }
                    }
                    if (!pes->IsAssociatedItemLoaded() && !pes->IsAssociatedItemQueued() && (pes->IsFlagSet(EffectSetting::USE_ASSOCIATED_CREATURE)))
                        MagicItem::iSummonedCreatureLoadedCount++;
                    pes->QueueAssociatedItem();
                }
            }
            plist = static_cast<EffectItemList*>(plist->m_pkNext);
        }
    }
    SetTaskFinished();
    CheckFinished();
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00437790 XB1.2.1 0x8214F800 PC1.2 0x00437520 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedMagicItem::CheckFinished()
{
    if (GetState() >= BS_TASK_STATE_FINISHED && (bool)GetAllChildrenFinished())
    {
        pMagicItem->FinishedLoading();
        if (!iRefCount)
            delete this;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004398F0 XB1.2.1 ? PC1.2 F0x00439920 PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 0x00439AF0 XB1.2.1 0x8214FDF0 PC1.2 0x00439970 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedAnimIdle::Cancel(bool abFinished)
{
    QueuedFile::Cancel(abFinished);
    pModelLoader->RemoveAnimIdleFromMap(pAnimIdle);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00439B60 XB1.2.1 0x821507C8 PC1.2 0x004399E0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedHelmet::Cancel(bool abFinished)
{
    QueuedFile::Cancel(abFinished);
    pModelLoader->RemoveHelmetFromMap(pRef);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00439B90 XB1.2.1 0x821510C0 PC1.2 0x00439A10 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedReference::Cancel(bool abFinished)
{
    if (spAttachDistant3DTask)
        spAttachDistant3DTask->SetTaskCanceled();
    QueuedFile::Cancel(abFinished);
    pModelLoader->RemoveReferenceFromMap(pRef);
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00439D20 XB1.2.1 ? PC1.2 0x00439BA0 PC1.1 0x004355C0 PC1.0 0x004355C0 XB1.0 -.
void ModelLoader::CancelAnimIdle(AnimIdle* apAnimIdle)
{
    NiPointer<QueuedAnimIdle> spqueuedAnimIdle;
    if (pQueuedAnimIdleMap->GetAt(apAnimIdle, spqueuedAnimIdle))
        ((IOManager*)pIOManager)->CancelTask(spqueuedAnimIdle);
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004355C0 PC1.0 F0x004355C0 XB1.0 ?.
void ModelLoader::CancelAnimIdle(AnimIdle* apAnimIdle)
{
    if (!kQueuedFiles.GetSize() && !kCloneTasks.GetSize())
        return;
    for (NiTListIterator kPos = kQueuedFiles.GetHeadPos(); kPos; kPos = kQueuedFiles.GetNextPos(kPos))
    {
        QUEUED_FILE* pFile = kQueuedFiles.Get(kPos);
        if (pFile && pFile->pAnimIdle && pFile->pAnimIdle == apAnimIdle)
        {
            if (bCloneModelsInBackground.uValue.b)
                pFile->bCancelled = true;
            else
            {
                RemoveQueuedFile(pFile, kPos);
                delete pFile;
            }
            break;
        }
    }
    for (NiTListIterator kPos = kCloneTasks.GetHeadPos(); kPos; kPos = kCloneTasks.GetNextPos(kPos))
    {
        CLONE_TASK_DATA* pTask = kCloneTasks.Get(kPos);
        if (pTask->pQueuedFile && pTask->pQueuedFile->pAnimIdle == apAnimIdle)
        {
            if (pTask->pQueuedFile && pTask->pQueuedFile->pTask)
                pTask->pQueuedFile->pTask->uiState = 2;
            return;
        }
    }
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// The clone queue shares the IOTask queue's Push (identical code).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043C530 XB1.2.1 ? PC1.2 0x0043C520 PC1.1 - PC1.0 - XB1.0 -.
void ModelLoader::AddBackgroundCloneReference(QueuedReference* apQueuedReference)
{
    BackgroundCloneThread* pThread = pBackgroundCloneThread;
    ((LockFreeQueue<NiPointer<IOTask> >*)pThread->pCloneReferencesQueue)->Push(apQueuedReference);
    pThread->SignalSemaphore();
}
#endif

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004385D0 PC1.0 0x00438650 XB1.0 ?.
ModelLoader::QUEUED_FILE* ModelLoader::PrecacheModel(const char* apModelFileName, bool abPrepareObject, UInt8 aucPriority)
{
    if (!apModelFileName || !*apModelFileName)
        return 0;
    QUEUED_FILE* pFile = new QUEUED_FILE;
    strcpy(pFile->acFileName, apModelFileName);
    pFile->ucPriority = aucPriority;
    pFile->bPrepareObject = abPrepareObject;
    NiTPointerList<QUEUED_FILE*>::NiTListIterator pos = kQueuedFiles.GetHeadPos();
    while (pos)
    {
        QUEUED_FILE* pQueued = kQueuedFiles.Get(pos);
        if (!pQueued->bCancelled && (pQueued->ucPriority > aucPriority
            || (pQueued->ucPriority == aucPriority && pQueued->pRef && pFile->fQueuedTime >= pQueued->fQueuedTime)))
            break;
        pos = pos->m_pkNext;
    }
    if (pos)
        kQueuedFiles.InsertBefore(pos, pFile);
    else
        kQueuedFiles.AddTail(pFile);
    if (bPumpAfterDistantLOD)
        PumpQueue();
    return pFile;
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004386C0 PC1.0 0x00438740 XB1.0 ?.
void ModelLoader::PrecacheModelFlagged(const char* apModelFileName, bool abPrepareObject, UInt8 aucPriority)
{
    QUEUED_FILE* pFile = PrecacheModel(apModelFileName, abPrepareObject, aucPriority);
    if (pFile)
        pFile->bIncRef = true;
}
#endif

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00438B60 PC1.0 0x00438BE0 XB1.0 ?.
void ModelLoader::QueueDistantLOD(const char* apFilename, DISTANT_3D_LOC_DATA* apDistantData)
{
    if (!apFilename || !*apFilename || !apDistantData || !apDistantData->spDistantNode)
        return;
    PrecacheModel(apFilename, true, 0x1E)->pDistantData = apDistantData;
    if (bPumpAfterDistantLOD)
        PumpQueue();
}
#else
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004385B0 XB1.2.1 0x82155310 PC1.2 0x00438350 PC1.1 - PC1.0 - XB1.0 -.
void ModelLoader::QueueDistantLOD(const char* apFilename, DISTANT_3D_LOC_DATA* apDistantData, TESTextureList* apTextureList)
{
    if (!apFilename || !*apFilename || !apDistantData || !apDistantData->spDistantNode)
        return;
    NiPointer<QueuedDistantLOD> spqueuedDistantLOD = new QueuedDistantLOD(apFilename, IO_TASK_PRIORITY_VERY_LOW, apDistantData);
    spqueuedDistantLOD->QueueMe(apTextureList);
}
#endif

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00438670 XB1.2.1 ? PC1.2 0x00438410 PC1.1 - PC1.0 - XB1.0 ?.
void ModelLoader::QueueTreeBillboard(const char* apFilename, TREE_BILLBOARD_DATA* apBillboardData)
{
    NiPointer<QueuedTreeBillboard> spqueuedTreeBillboard = new QueuedTreeBillboard(apFilename, apBillboardData);
    spqueuedTreeBillboard->QueueMe();
}

// Replaces the blend collision objects of the three spine bones with add-rotation ones.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00438730 XB1.2.1 0x82155858 PC1.2 0x004384D0 PC1.1 0x00433ED0 PC1.0 0x00433FA0 XB1.0 ?.
void ModelLoader::ReplaceCollisionObjects(NiAVObject* apSkeleton)
{
    if (!apSkeleton)
        return;
    const char* apNames[3] = { "Bip01 Spine2", "Bip01 Spine1", "Bip01 Spine" };
    for (int i = 0; i < 3; i++)
    {
        NiAVObject* pBone = apSkeleton->GetObjectByName(apNames[i]);
        if (!pBone || !pBone->GetCollisionObject())
            continue;
        bhkBlendCollisionObject* pOld = NiDynamicCast(bhkBlendCollisionObject, pBone->GetCollisionObject());
        if (!pOld)
            continue;
        bhkBlendCollisionObjectAddRotation* pNew = new bhkBlendCollisionObjectAddRotation;
        pNew->CopyFrom(pOld);
        pBone->SetCollisionObject(pNew);
    }
}

// BSTask counter and LockFreeMap instances: in the exe between 0x438730 and 0x439030; OR puts iTotalBSTaskCount in ModelLoader.obj.

typedef LockFreeMap<__int64, NiPointer<BSTask<__int64 > > > BSTaskMap;

// GLOBAL PC1.2.1 0x00B33A20 XB1.2.1 ? PC1.2 0x00B33A20 PC1.1 0x00AECFE4 PC1.0 0x00AD6F8C XB1.0 ?. Name src: OR PDB
volatile LONG iTotalBSTaskCount;

// A task type that only exists to emit BSTask's vtable and scalar deleting destructor.
// Type location src: inferred.
class BSTaskVtableEmitter : public BSTask<__int64 >
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void Run() {}
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void Finish() {}
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00438DB0 XB1.2.1 0x82627998 PC1.2 0x004BCE80 PC1.1 0x0061B8B0 PC1.0 0x0061BB20 XB1.0 ?.
UInt32 LockFreeMap<__int64, NiPointer<BSTask<__int64 > > >::GetCount()
{
    return iCount;
}
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 0x007C4820 PC1.0 0x007B5DF0 XB1.0 ?.
template <>
UInt32 BSTaskManager<__int64 >::GetThreadForTask(BSTask<__int64 >* apTask)
{
    return 0;
}


typedef LockFreeMap<char const *, Model * > ModelMap;
typedef ModelMap::HashListNode ModelMapNode;

// Pointer without the deletion mark.
typedef LockFreeMap<TESObjectREFR *, NiPointer<QueuedReference > > RefMap;
typedef RefMap::HashListNode RefMapNode;

// The reference-map destructor has the same body, but a different vtable.

typedef LockFreeMap<__int64, NiPointer<BSTask<__int64 > > > TaskMap;
typedef TaskMap::HashListNode TaskMapNode;

// Shared by every LockFreeMap: the interface layout does not depend on the key or value.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00438EB0 XB1.2.1 0x82158698 PC1.2 0x004BE0A0 PC1.1 - PC1.0 - XB1.0 ?.
void* ModelMap::AllocateInterface(UInt32 aiNum)
{
    return new LockFreeMapInterface(this, &pReferencedNodes[aiNum * 3], &pReferencedNodes[aiNum * 3 + 1], &pReferencedNodes[aiNum * 3 + 2]);
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00438DC0 XB1.2.1 0x82156B50 PC1.2 0x00438B70 PC1.1 - PC1.0 - XB1.0 ?.
LockFreeMap<char const*, Model*>::LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize)
{
    iCount = 0;
    iNumBuckets = auiNumBuckets;
    pBuckets = (MarkedPointer<HashListNode>*)new Bucket[auiNumBuckets];
    pReferencedNodes = (HashListNode**)new void*[auiMaxThreads * 3];
    iDeleteBatchSize = auiDeleteBatchSize;
    pInterfaceManager = new ThreadSpecificInterfaceManager(auiMaxThreads);
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00438F10 XB1.2.1 0x821570A8 PC1.2 0x00438CB0 PC1.1 - PC1.0 - XB1.0 ?.
LockFreeMap<char const*, KFModel*>::LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize)
{
    iCount = 0;
    iNumBuckets = auiNumBuckets;
    pBuckets = new Bucket[auiNumBuckets];
    pReferencedNodes = (void**)new void*[auiMaxThreads * 3];
    iDeleteBatchSize = auiDeleteBatchSize;
    pInterfaceManager = new ThreadSpecificInterfaceManager(auiMaxThreads);
}


// FUNCTION PC1.2.1 0x00439030 XB1.2.1 0x821599E8 PC1.2 0x00438EB0 PC1.1 0x00434570 PC1.0 0x00434600 XB1.0 ?.

// FUNCTION PC1.2.1 0x0043EEB0 XB1.2.1 0x82151A58 PC1.2 0x0043F150 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x00436690 XB1.2.1 ? PC1.2 0x00436420 PC1.1 0x00432CB0 PC1.0 0x00432D60 XB1.0 ?.

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
inline void ModelLoader::QueueAttachDistant3DTask(AttachDistant3DTask* apTask)
{
    pAttachDistant3DTaskQueue->Push(apTask);
}
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x0043AD10 XB1.2.1 0x8214EA80 PC1.2 0x0043AC10 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedDistantLOD::Run()
{
    QueuedModel::Run();
    if (spModel)
    {
        BuildDistantLOD(spModel, pDistantLODData);
        IOManager* pManager = (IOManager*)pIOManager;
        pManager->pPostProcessQueue->Push(NiPointer<IOTask>(this));
    }
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004378F0 XB1.2.1 0x8214FB50 PC1.2 0x00437680 PC1.1 - PC1.0 - XB1.0 -.
void QueuedKF::Finish()
{
    if (spKFModel && !GetAlreadyInKFMap())
    {
        if (!pModelLoader->pKFModelMap->SetAt(GetFileName(), spKFModel, false))
        {
            spKFModel = pModelLoader->FindKFModel(GetFileName());
        }
    }
    CheckFinished();
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043ADD0 XB1.2.1 0x8214FD40 PC1.2 0x0043ACD0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedAnimIdle::Finish()
{
    QueuedKF::Finish();
    AddToPostProcessQueue();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00437B60 XB1.2.1 0x82150818 PC1.2 0x004378F0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedHelmet::PostProcess()
{
    Model* pModel = spQueuedHelmetModel->GetModel();
    if (pModel && !GetTaskCanceled() && spClonedHelmetNode)
    {
        pModel->IncRefCount();
        pBipedAnim->AttachHelmet(spHelmetFaceGenModel, spClonedHelmetNode);
    }
    pModelLoader->RemoveHelmetFromMap(pRef);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00437BB0 XB1.2.1 0x82150900 PC1.2 0x00437940 PC1.1 - PC1.0 - XB1.0 ?.
void AttachDistant3DTask::PostProcess()
{
    if (!GetTaskCanceled() && pRef && !pRef->m_spData3D)
    {
        pRef->Set3DSimple(spNode);
        tes->AttachModel(pRef, pRef->GetParentCell(), 0, 0);
        pRef->SetHasTemp3D(true);
    }
    else
    {
        spNode = 0;
    }
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
inline bool ModelLoader::AddKF(const char* apKFFileName, KFModel* apKFModel)
{
    if (pKFModelMap->SetAt(apKFFileName, apKFModel, false))
        return apKFModel;
    return FindKFModel((char*)apKFFileName);
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043AE10 XB1.2.1 0x82150D10 PC1.2 0x0043AD10 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedReference::AttachDistant3D(NiNode* apNode)
{
    apNode->SetTranslate(pRef->GetLocationOnReference());
    apNode->SetRotate(pRef->GetOrientation());
    apNode->SetScale(pRef->GetScale());
    UInt32 uiMainThreadID = appMain->GetThread();
    if (uiMainThreadID == GetCurrentThreadId())
    {
        pRef->Set3DSimple(apNode);
        tes->AttachModel(pRef, pRef->GetParentCell(), 0, 0);
        pRef->SetHasTemp3D(true);
    }
    else
    {
        spAttachDistant3DTask = new AttachDistant3DTask(pRef, apNode);
        pModelLoader->QueueAttachDistant3DTask(spAttachDistant3DTask);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043B000 XB1.2.1 0x82151258 PC1.2 0x0043AF00 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedReference::Attach()
{
    if (!GetTaskCanceled())
    {
        TESObjectREFR* pObjRef = pRef;
        if (!pObjRef->GetDisabled() && !pObjRef->GetDelete() && tes->IsCellLoaded(pObjRef->GetParentCell(), false))
        {
            if (spModel)
                pModelLoader->LoadFlameNodes(pRef, spModel->GetModel());
            tes->AttachModel(pRef, pRef->GetParentCell(), (NiAVObject*)spCloned3D, 0);
        }
        pModelLoader->RemoveReferenceFromMap(pRef);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043B090 XB1.2.1 0x821517D0 PC1.2 0x0043AF90 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedCharacter::Attach()
{
    if (!GetTaskCanceled())
    {
        QueuedReference::Attach();
        if (spQueuedHead)
            spQueuedHead->Attach(pRef, ((Character*)pRef)->pBiped);
        if (spQueuedHelmet)
            spQueuedHelmet->QueuedHelmet::PostProcess();
    }
}

// FUNCTION PC1.2.1 0x00439BD0 XB1.2.1 0x82151550 PC1.2 0x00439A50 PC1.1 0x00452D60 PC1.0 F0x00452E50 XB1.0 ?.

// FUNCTION PC1.2.1 0x00439BF0 XB1.2.1 0x82151380 PC1.2 0x00439A70 PC1.1 0x00434B60 PC1.0 0x00452E50 XB1.0 ?.

// FUNCTION PC1.2.1 0x0043A8D0 XB1.2.1 0x8214E9A0 PC1.2 0x0043A920 PC1.1 0x00434B80 PC1.0 0x00434BF0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00437490 XB1.2.1 0x8214E490 PC1.2 0x00437220 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedDistantLOD::GenerateKey()
{
    QueuedFileEntry::GenerateKey();
}

// FUNCTION PC1.2.1 0x00439780 XB1.2.1 0x8214EA00 PC1.2 0x00439600 PC1.1 - PC1.0 0x00434130 XB1.0 ?.
QueuedDistantLOD::~QueuedDistantLOD()
{
    delete pDistantLODData;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004351E0 XB1.2.1 0x8214ECC8 PC1.2 0x004350B0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedDistantLOD::PostProcess()
{
    if (spFadeNode)
    {
        pDistantLODData->spDistantNode->AttachChild(this->spFadeNode, true);
        spFadeNode->Update(0.0f, false);
        spFadeNode->UpdateProperties();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00435060 XB1.2.1 0x8214EAD0 PC1.2 0x00434F30 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedDistantLOD::BuildDistantLOD(Model* apModel, DISTANT_3D_LOC_DATA* apOwner)
{
    NiAVObject* pClone = (NiAVObject*)apModel->ConvertToFadeNode()->Clone();
    GridDistantArray::InitLODFadeNodeRange((BSFadeNode*)pClone);
    spFadeNode = pClone;
    this->spFadeNode->SetScale(apOwner->fScale);
    spFadeNode->SetTranslate(apOwner->Position);
    NiMatrix3 kRotate = NiMatrix3::IDENTITY;
    NiMatrix3 kAxis;
    kAxis.MakeXRotation(apOwner->Rotation.x);
    kRotate = kRotate * kAxis;
    kAxis.MakeYRotation(apOwner->Rotation.y);
    kRotate = kRotate * kAxis;
    kAxis.MakeZRotation(apOwner->Rotation.z);
    kRotate = kRotate * kAxis;
    spFadeNode->SetRotate(kRotate);
    BSShaderManager::PrepareObject(spFadeNode, 1, 1, 0);
    BSShaderPPLightingProperty::SetFlagRecurse(spFadeNode, 0x2000, 1);
    apModel->IncRefCount();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00436FF0 XB1.2.1 0x8214D938 PC1.2 0x00436D80 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedFileEntry::GenerateKey()
{
    if (pFileEntry)
    {
        UInt16 usCount = GetNextCounter();
        UInt8 ucPriority = GetPriority();
        UInt32 uiOffset = pFileEntry->Offset();
        SetKey(GetFileIndex(), uiOffset, ucPriority, usCount);
    }
    else
        IOTask::GenerateKey();
}

// FUNCTION PC1.2.1 0x00439350 XB1.2.1 0x823E4C08 PC1.2 0x004391D0 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x004393B0 XB1.2.1 0x8214E1D0 PC1.2 0x00439230 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x00439880 XB1.2.1 0x8214EF58 PC1.2 0x00439700 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x004398F0 XB1.2.1 0x826D5A98 PC1.2 0x00439920 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x004392C0 XB1.2.1 0x8214D408 PC1.2 0x00439140 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x00439B20 XB1.2.1 0x8214FE50 PC1.2 0x004399A0 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x00439B40 XB1.2.1 0x82150140 PC1.2 0x004399C0 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x00437A70 XB1.2.1 ? PC1.2 0x00437800 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x00437C70 XB1.2.1 0x821509B8 PC1.2 0x00437A10 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x00437F40 XB1.2.1 ? PC1.2 0x00437CE0 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: inferred.
// FUNCTION PC1.2.1 0x00435C20 XB1.2.1 ? PC1.2 0x00435AF0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedChildren::RemoveAllChildren()
{
    for (unsigned short i = 0; i < m_usSize; ++i)
        m_pBase[i] = NiPointer<QueuedFile>();
    m_usSize = 0;
    m_usESize = 0;
}

// FUNCTION PC1.2.1 0x00436E90 XB1.2.1 0x8214D468 PC1.2 0x00436C20 PC1.1 - PC1.0 - XB1.0 ?.
QueuedFile::~QueuedFile()
{
    delete pChildren;
}

// FUNCTION PC1.2.1 0x004379A0 XB1.2.1 ? PC1.2 0x00437730 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x00435B50 XB1.2.1 ? PC1.2 0x00435A20 PC1.1 - PC1.0 - XB1.0 ?.
template <>
NiTArray<NiPointer<QueuedFile> >::NiTArray(unsigned int maxSize, unsigned int blockSize)
{
    m_usMaxSize = maxSize;
    m_usGrowBy = blockSize;
    m_usSize = 0;
    m_usESize = 0;
    if (m_usMaxSize > 0)
        m_pBase = new NiPointer<QueuedFile>[m_usMaxSize];
    else
        m_pBase = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004362F0 XB1.2.1 ? PC1.2 0x00436080 PC1.1 - PC1.0 - XB1.0 ?.
template <>
void NiTArray<NiPointer<QueuedFile> >::SetAt(unsigned int index, const NiPointer<QueuedFile>& element)
{
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A17C30 XB1.2.1 ? PC1.2 0x00A17950 PC1.1 - PC1.0 - XB1.0 ?.
    static NiPointer<QueuedFile> empty;
    if (index >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(index + 1);
// GLOBAL PC1.2.1 0x00B33A24 XB1.2.1 ? PC1.2 0x00B33A24 PC1.1 - PC1.0 - XB1.0 ? `NiTArray<NiPointer<QueuedFile> >::SetAt'::`2'::empty. Name src: inferred
// GLOBAL PC1.2.1 0x00B33A28 XB1.2.1 ? PC1.2 0x00B33A28 PC1.1 - PC1.0 - XB1.0 ? `NiTArray<NiPointer<QueuedFile> >::SetAt'::`2'::`local static guard'. Name src: inferred
        if (element != empty)
            ++m_usESize;
    }
    else if (element != empty)
    {
        if (m_pBase[index] == empty)
            ++m_usESize;
    }
    else if (m_pBase[index] != empty)
    {
        --m_usESize;
    }
    m_pBase[index] = element;
}

// FUNCTION PC1.2.1 0x00436830 XB1.2.1 0x82158A80 PC1.2 0x004365C0 PC1.1 - PC1.0 - XB1.0 ?.
template class NiTArray<NiPointer<QueuedFile> >;

// Name src: EXE.
// FUNCTION PC1.2.1 0x00436F30 XB1.2.1 0x8214D648 PC1.2 0x00436CC0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedFile::CheckFinished()
{
    if (spParent)
    {
        if (GetState() >= BS_TASK_STATE_FINISHED && (bool)GetAllChildrenFinished())
        {
            spParent->NotifyChildFinished(this);
            spParent = 0;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00434C60 XB1.2.1 0x8214D700 PC1.2 0x00434B30 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedFile::Requeue(IO_TASK_PRIORITY aeNewPriority)
{
    if (pChildren)
    {
        UInt32 uiSize = pChildren->GetSize();
        for (UInt32 i = 0; i < uiSize; i++)
        {
            QueuedFile* pqueuedFile = pChildren->GetAt(i);
            if (pqueuedFile)
                pqueuedFile->Requeue(aeNewPriority);
        }
    }
    ((IOManager*)pIOManager)->RequeueTask(this, aeNewPriority);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00435000 XB1.2.1 0x8214E520 PC1.2 0x00434ED0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedModel::QueueMe()
{
    TESTextureList* plist = 0;
    if (pTESModel)
        plist = pTESModel->GetTextureList();
    QueueMe(plist);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004392E0 XB1.2.1 0x8214D7A0 PC1.2 0x00439160 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedFile::Cancel(bool abFinished)
{
    if (pChildren)
    {
        UInt32 uiSize = pChildren->GetSize();
        for (UInt32 i = 0; i < uiSize; i++)
        {
            QueuedFile* pqueuedFile = pChildren->GetAt(i);
            if (pqueuedFile)
                ((BSTaskManager<__int64 >*)pIOManager)->CancelTask(pqueuedFile);
        }
    }
    spParent = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00434CB0 XB1.2.1 0x8214DA88 PC1.2 0x00434B80 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedFileEntry::LookupFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, bool abMesh)
{
    char pmodifiedFileName[260];
    BSHash directoryHash;
    BSHash fileHash;
    if (pFileName)
    {
        const char* pfileNameToLookup = pFileName;
        if (abMesh)
        {
            pModelLoader->StandardizeModelPath(pFileName, pmodifiedFileName);
            pfileNameToLookup = pmodifiedFileName;
        }
        BSHash::MakeDirAndFile(pfileNameToLookup, directoryHash, fileHash);
        BSFileEntry* pfileEntry = ArchiveManager::GetFileEntryForFile(aeArchiveTypeIndex, directoryHash, fileHash, pfileNameToLookup);
        pFileEntry = pfileEntry;
    }
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x004374A0 XB1.2.1 0x8214E498 PC1.2 0x00437230 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedModel::CheckFinished()
{
    if (!GetQueuedChildTextures())
        QueuedFile::CheckFinished();
    else if ((bool)GetAllChildrenFinished())
    {
        if (GetTaskPending())
            ((BSTaskManager<__int64 >*)pIOManager)->AddTask(this);
        else
            QueuedFile::CheckFinished();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004352B0 XB1.2.1 0x8214FD78 PC1.2 0x00435180 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedAnimIdle::PostProcess()
{
    if (spKFModel && !GetTaskCanceled())
        pAnimIdle->Loaded(spKFModel);
    pModelLoader->RemoveAnimIdleFromMap(pAnimIdle);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004354A0 XB1.2.1 0x82150A48 PC1.2 0x00435370 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedReference::QueueMe()
{
    if (pRef && pRef->GetVisibleDistant() && !pRef->Get3D() && !Interface::GetLoadingMenuVisible())
        UseDistant3D();
    QueueModels();
    SetTaskFinished();
    CheckFinished();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043DE00 XB1.2.1 0x821518D8 PC1.2 0x0043DF40 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedPlayer::QueueModels()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.2 change: player anims queue as a child of this task.
    pPlayer->QueuePlayerAnims((IO_TASK_PRIORITY)GetPriority(), this);
#endif
    QueuedCharacter::QueueModels();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043C820 XB1.2.1 0x8214FC58 PC1.2 0x0043C9A0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedAnimIdle::QueueMe()
{
    if (pAnimIdle)
    {
        for (SInt32 i = 0; i < 2; ++i)
        {
            if (pAnimIdle->pAnimObj[i])
            {
                TESObjectANIO* object = pAnimIdle->pAnimObj[i];
                pModelLoader->QueueModel(static_cast<TESModel*>(object), GetIOTaskPriority(), this, NiBSLODNode::LOD_MULT_ITEMS, 0, true, 0);
            }
        }
    }
    ((BSTaskManager<__int64 >*)pIOManager)->AddTask(this);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline BIPOBJECT* QH_GetSlot(BipedAnim* apBiped, UInt32 auiSlot)
{
    return apBiped->GetBipObject((BIPED_OBJECT)auiSlot);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043C8C0 XB1.2.1 0x821501D8 PC1.2 0x0043CA40 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedHelmet::QueueMe()
{
    spQueuedHelmetModel = pModelLoader->QueueModel(
        QH_GetSlot(pBipedAnim, 1)->pPart, GetIOTaskPriority(), this, NiBSLODNode::LOD_MULT_ACTORS, 0, true, 0);
    ((BSTaskManager<__int64 >*)pIOManager)->AddTask(this);
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043C9B0 XB1.2.1 0x82150AF8 PC1.2 0x0043CB70 PC1.1 - PC1.0 - XB1.0 -.
void QueuedReference::QueueModels()
{
    TESBoundObject* pobj = pRef->GetObjectReference();
    TESModel* ptesModel = pModelLoader->GetModelForBoundObject(pobj, pRef);
    if (ptesModel && strlen(ptesModel->GetModel()))
    {
        UInt32 priority = GetPriority();
        spQueuedModel = pModelLoader->QueueBoundObject(pobj, (IO_TASK_PRIORITY)priority, this, pRef);
        if (!spQueuedModel)
        {
            const char* pPath = ptesModel->GetModel();
            LockFreeCaseInsensitiveStringMap<Model*>* pMap = pModelLoader->pModelMap;
            Model* pFound = 0;
            bool bFound = pMap->GetAt(pPath, pFound);
            ((NiPointer<Model>&)spModel) = bFound ? pFound : 0;
        }
    }
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00437D40 XB1.2.1 0x82150C00 PC1.2 0x00437AE0 PC1.1 - PC1.0 - XB1.0 -.
void QueuedReference::UseDistant3D()
{
    char pdistantFile[260];
    TESModel::GetDistantModelName(pdistantFile, pRef->GetObjectReference());
    Model* pModel = pModelLoader->FindModel(pdistantFile);
    NiNode* ptempnode = 0;
    if (pModel && pModel->GetModel())
    {
        NiObject* pclone = pModel->GetModel()->Clone();
        if (pclone)
        {
            ptempnode = pclone->IsNode();
            if (!ptempnode)
            {
                NiPointer<NiObject> spClone(pclone);
            }
            else if (ptempnode->IsFadeNode())
            {
                ((BSFadeNode*)ptempnode)->SetLODMultType(NiBSLODNode::LOD_MULT_DISTANTLOD);
            }
        }
    }
    if (ptempnode)
        AttachDistant3D(ptempnode);
}
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x0043CAE0 XB1.2.1 0x82150F18 PC1.2 0x0043CCA0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedReference::CheckFinished()
{
    if (GetState() >= BS_TASK_STATE_FINISHED && (bool)GetAllChildrenFinished() && !GetTaskCanceled())
    {
        if (spQueuedModel && !spModel)
            ((NiPointer<Model>&)spModel) = (Model*)spQueuedModel->GetModel();
        if (spModel && !pRef->IsActor() && tes->IsCellLoaded(pRef->GetParentCell(), false)
            && (UInt8)tes->CanAttach3D(pRef) && !pRef->m_spData3D)
            pModelLoader->AddBackgroundCloneReference(this);
        else
            AddToPostProcessQueue();
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043CB90 XB1.2.1 0x821513E0 PC1.2 0x0043CD50 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedTree::QueueModels()
{
    TESObject* pobj = (TESObject*)pRef->GetObjectReference();
    UInt32 eLODFadeMult = NiBSLODNode::GetLODMult(pobj);
    if (pRef && pRef->GetVisibleDistant())
        eLODFadeMult = 6;
    pModelLoader->QueueTreeModel(pRef, (TESObjectTREE*)pobj, (IO_TASK_PRIORITY)GetPriority(), this, (NiBSLODNode::ENUM_LOD_MULT)eLODFadeMult);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00437E60 XB1.2.1 0x82151478 PC1.2 0x00437C00 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedTree::UseDistant3D()
{
    TESObjectTREE* ptree = (TESObjectTREE*)pRef->GetObjectReference();
    NiNode* ptempnode = ptree->BuildDistant3D(0);
    if (ptempnode)
    {
        NiGeometry* pgeom = (NiGeometry*)ptempnode->GetAt(0);
        NiGeometryData* pgeomData = pgeom->GetModelData();
        pgeomData->SetConsistency(NiGeometryData::STATIC);
        pgeomData->SetKeepFlags(0x11);
        pgeomData->SetCompressFlags(0x1F);
        BSShaderManager::PrepareObject(pgeom, 1, 1, 1);
        BSShaderProperty* pspplprop = (BSShaderProperty*)pgeom->GetProperty(NiProperty::SHADE);
        if (pspplprop)
        {
            pspplprop->ulFlags |= 0x402000;
            pspplprop->iLastRenderPassState = 0;
        }
        AttachDistant3D(ptempnode);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00434850 XB1.2.1 ? PC1.2 0x00434750 PC1.1 0x00432880 PC1.0 0x00432930 XB1.0 ?.
BSSimpleList<const char*>* ModelLoader::BuildFileList(const char* apSearchName, const char* apBaseFilename,
    BSSimpleList<const char*>* apFileList)
{
    return FileFinder::BuildFileList(apSearchName, apBaseFilename, true, apFileList);
}

// FUNCTION PC1.2.1 0x00437320 XB1.2.1 0x8214E230 PC1.2 0x004370B0 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x00437860 XB1.2.1 ? PC1.2 0x004375F0 PC1.1 - PC1.0 - XB1.0 ?.

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004359D0 XB1.2.1 ? PC1.2 0x004358A0 PC1.1 0x00434C80 PC1.0 0x00434CF0 XB1.0 -.
KFModel* ModelLoader::FindKFModel(NiControllerSequence* apSequence)
{
    if (apSequence)
    {
        const char* pPath = apSequence->GetName();
        KFModel* pkfModel = 0;
        return pKFModelMap->GetAt(pPath, pkfModel) ? pkfModel : 0;
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00434870 XB1.2.1 ? PC1.2 0x00434770 PC1.1 0x00433790 PC1.0 0x00433860 XB1.0 -.
KFModel* ModelLoader::FindKFModel(char* apFilename)
{
    KFModel* pkfModel = 0;
    return pKFModelMap->GetAt(apFilename, pkfModel) ? pkfModel : 0;
}
#else
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00433790 PC1.0 F0x00433860 XB1.0 ?.
KFModel* ModelLoader::FindKFModel(char* apFilename)
{
    KFModel* pkfModel = 0;
    if (apFilename && pKFModelMap->GetAt(apFilename, pkfModel))
        return pkfModel;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00434C80 PC1.0 F0x00434CF0 XB1.0 ?.
KFModel* ModelLoader::FindKFModel(NiControllerSequence* apSequence)
{
    if (apSequence)
        return FindKFModel((char*)apSequence->GetName());
    return 0;
}
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x00439400 XB1.2.1 0x8214E600 PC1.2 0x00439280 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedModel::Run()
{
    spModel = pModelLoader->FindModel(GetFileName());
    if (spModel)
    {
        SetAlreadyInModelMap(true);
        return;
    }
    char pfileName[MAX_PATH];
    const char* filename = GetFileName();
    pModelLoader->StandardizeModelPath(filename, pfileName);
    BSFile*pfile = (ArchiveFile*)GetFile(ARCHIVE_TYPE_INDEX_MESHES, ARCHIVE_TYPE_MESHES);
    BSStream kstream;
    if (kstream.Load(pfileName, pfile) || GetForceLoad())
    {
        Model* pModel = new Model(GetFileName(), &kstream, GetPrepareAfterLoad());
        spModel = pModel;
    }
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00439940 XB1.2.1 0x8214F9F8 PC1.2 0x00439770 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedKF::Run()
{
    spKFModel = pModelLoader->FindKFModel(GetFileName());
    if (spKFModel)
    {
        SetAlreadyInKFMap(true);
        return;
    }
    char pfileName[260];
    const char* filename = GetFileName();
    pModelLoader->StandardizeModelPath(filename, pfileName);
    BSFile*pfile = (ArchiveFile*)GetFile(ARCHIVE_TYPE_INDEX_MESHES, ARCHIVE_TYPE_MESHES);
    BSStream kstream;
    if (kstream.Load(pfileName, pfile))
        spKFModel = new KFModel(GetFileName(), &kstream);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0075FA90 XB1.2.1 ? PC1.2 F0x0089CD80 PC1.1 F0x00470EF0 PC1.0 F0x006FF250 XB1.0 ?.
// FUNCTION PC1.2.1 0x00437B40 XB1.2.1 0x82150278 PC1.2 0x004378D0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedHelmet::Run()
{
    if (!GetTaskCanceled())
        spHelmetFaceGenModel = pBipedAnim->LoadHelmetFaceGen();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043D000 XB1.2.1 0x821544F0 PC1.2 0x0043D1C0 PC1.1 - PC1.0 - XB1.0 ?.
void ModelLoader::QueueAnimations(TESModel* apModel, IO_TASK_PRIORITY aePriority, QueuedFile* apParent,
    TESObjectREFR* apQueuedForRef, bool abCreature, bool abForceAnimationLoad)
{
    char pfileName[260];
    char ppath[260];
    strcpy(pfileName, apModel->GetModel());
    char* plastBackSlash = strrchr(pfileName, '\\');
    if (apQueuedForRef && apQueuedForRef->IsDead(false))
    {
        if (!plastBackSlash || _strnicmp(plastBackSlash + 1, "Skeleton", 8))
            return;
        strcpy(ppath, "Data\\");
        if (_strnicmp(pfileName, "Meshes\\", 7))
            strcat(ppath, "Meshes\\");
        strcat(ppath, pfileName);
        char* plastSlash = strrchr(ppath, '\\');
        strcpy(plastSlash, "\\Idle.KF");
        BSSimpleList<const char*>* pfileList = FileFinder::BuildFileList(ppath, pfileName, true, 0);
        QueueKFList(pfileList, aePriority, apParent, 0);
        delete pfileList;
        strcpy(plastSlash, "\\Death.KF");
        pfileList = FileFinder::BuildFileList(ppath, pfileName, true, 0);
        QueueKFList(pfileList, aePriority, apParent, 0);
        delete pfileList;
        return;
    }
    plastBackSlash = strrchr(pfileName, '\\');
    Model* pmodel = 0;
    if ((!pModelMap->GetAt(pfileName, pmodel) && plastBackSlash && !_strnicmp(plastBackSlash + 1, "Skeleton", 8))
        || abForceAnimationLoad)
    {
        if (abCreature)
        {
            BSSimpleList<const char*>* pfileList = BuildKFFileList(pfileName, 1);
            QueueKFList(pfileList, aePriority, apParent, 0);
            delete pfileList;
        }
    }
    TESAnimation* panim = dynamic_cast<TESAnimation*>(apModel);
    if (!panim || !panim->HasKFFiles())
        return;
    BSSimpleList<const char*>* pfileList = new BSSimpleList<const char*>;
    for (BSSimpleList<const char*>* pNode = panim->GetKFFiles(); pNode; pNode = pNode->m_pkNext)
    {
        const char* pfilename = pNode->m_item;
        char* ptmpFilename = new char[strlen(pfilename) + 1];
        strcpy(ptmpFilename, pfilename);
        pfileList->AddHead(ptmpFilename);
    }
    strcpy(ppath, apModel->GetModel());
    char* plastSlash = strrchr(ppath, '\\');
    if (plastSlash)
        strcpy(plastSlash, "\\SpecialAnims\\");
    QueueKFList(pfileList, aePriority, apParent, ppath);
    delete pfileList;
}

// GLOBAL PC1.2.1 0x00A3721C XB1.2.1 ? PC1.2 0x00A37284 PC1.1 0x00A41328 PC1.0 0x00A30668 XB1.0 ?. Name src: inferred
extern const float g_fNegHalfPi = -1.5707964f;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043A7E0 XB1.2.1 0x8214D500 PC1.2 0x0043A830 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedFile::AddChild(QueuedFile* apChild)
{
    if (!pChildren)
        pChildren = new QueuedChildren(5, 10);
    pChildren->Add(NiPointer<QueuedFile>(apChild));
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00436FA0 XB1.2.1 ? PC1.2 0x00436D30 PC1.1 - PC1.0 - XB1.0 ?.
QueuedFileEntry::QueuedFileEntry(IO_TASK_PRIORITY aePriority)
    : QueuedFile(aePriority), pFileName(0), pFileEntry(0)
{
}

// FUNCTION PC1.2.1 0x00436FD0 XB1.2.1 0x8214D8E0 PC1.2 0x00436D60 PC1.1 - PC1.0 - XB1.0 ?.
QueuedFileEntry::~QueuedFileEntry()
{
    operator delete((void*)pFileName);
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00437C30 XB1.2.1 ? PC1.2 0x004379C0 PC1.1 - PC1.0 - XB1.0 ?.
QueuedReference::QueuedReference(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority)
    : QueuedFile(aePriority), pRef(apRef), spQueuedModel(0), spModel(0), spCloned3D(0), spAttachDistant3DTask(0)
{
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00437E20 XB1.2.1 ? PC1.2 0x00437BC0 PC1.1 - PC1.0 - XB1.0 ?.
QueuedTree::QueuedTree(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority)
    : QueuedReference(apRef, aePriority)
{
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00437F00 XB1.2.1 ? PC1.2 0x00437CA0 PC1.1 - PC1.0 - XB1.0 ?.
QueuedCharacter::QueuedCharacter(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority)
    : QueuedActor(apRef, aePriority), spQueuedHead(0), spQueuedHelmet(0)
{
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00437FE0 XB1.2.1 ? PC1.2 0x00437D80 PC1.1 - PC1.0 - XB1.0 ?.
QueuedCreature::QueuedCreature(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority)
    : QueuedActor(apRef, aePriority)
{
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00438020 XB1.2.1 ? PC1.2 0x00437DC0 PC1.1 - PC1.0 - XB1.0 ?.
QueuedPlayer::QueuedPlayer(IO_TASK_PRIORITY aePriority)
    : QueuedCharacter(pPlayer, aePriority)
{
}

// FUNCTION PC1.2.1 0x00437760 XB1.2.1 ? PC1.2 0x004374F0 PC1.1 - PC1.0 - XB1.0 ?.
QueuedMagicItem::QueuedMagicItem(MagicItem* apMagicItem, EffectSetting* apAVEffectSetting, IO_TASK_PRIORITY aePriority)
    : QueuedFile(aePriority)
{
    pMagicItem = apMagicItem;
    pEffectSetting = apAVEffectSetting;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00434600 XB1.2.1 0x8214D9F0 PC1.2 0x00434500 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedFileEntry::SetFileName(const char* apFileName)
{
    if (apFileName)
    {
        char* pCopy = (char*)FormHeap_Allocate(strlen(apFileName) + 1);
        pFileName = pCopy;
        const char* pSrc = apFileName;
        char* pDst = pCopy;
        char cChar;
        do
        {
            cChar = *pSrc++;
            *pDst++ = cChar;
        } while (cChar);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00434D40 XB1.2.1 0x8214DB98 PC1.2 0x00434C10 PC1.1 - PC1.0 - XB1.0 ?.
bool QueuedFileEntry::GetDescription(char* apDescription, char* apFileEntryTypeDescription)
{
    char pdescription[13000];
    if (GetFileEntry() && GetFileName())
        sprintf(apDescription, "Queued %s %s with file entry offset %i and size %i", apFileEntryTypeDescription, pFileName,
            pFileEntry->Offset(), pFileEntry->Size());
    else if (GetFileEntry())
        sprintf(apDescription, "Queued %s with file entry offset %i and size %i", apFileEntryTypeDescription,
            pFileEntry->Offset(), pFileEntry->Size());
    else
        sprintf(apDescription, "Queued %s %s", apFileEntryTypeDescription, pFileName);
    if (pChildren)
    {
        for (UInt32 i = 0; i < pChildren->GetSize(); i++)
        {
            if (pChildren->GetAt(i) && pChildren->GetAt(i)->GetDescription(pdescription))
            {
                strcat(apDescription, "\n * ");
                strcat(apDescription, pdescription);
            }
        }
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00435040 XB1.2.1 0x8214E990 PC1.2 F0x00401230 PC1.1 - PC1.0 - XB1.0 ?.
bool QueuedModel::GetDescription(char* apDescription)
{
    return QueuedFileEntry::GetDescription(apDescription, "model");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00435220 XB1.2.1 0x8214ED38 PC1.2 0x004350F0 PC1.1 - PC1.0 - XB1.0 ?.
bool QueuedDistantLOD::GetDescription(char* apDescription)
{
    return QueuedFileEntry::GetDescription(apDescription, "Distant LOD");
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00435240 XB1.2.1 0x8214EF48 PC1.2 0x00435110 PC1.1 - PC1.0 - XB1.0 ?.
bool QueuedTreeBillboard::GetDescription(char* apDescription)
{
    return QueuedFileEntry::GetDescription(apDescription, "Tree Billboard");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00435260 XB1.2.1 ? PC1.2 0x00435130 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedFile::Finish()
{
    CheckFinished();
}

// Name src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x004346A0 XB1.2.1 0x8214F108 PC1.2 0x004345C0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedTreeModel::Run()
{
    BSTreeNode* ptreeNode = ((BSTreeManager*)pTreeManager)->CreateTreeForReference(pRef, pTree);
    ((BSTreeManager*)pTreeManager)->AddBackgroundLoadedTree(pRef, ptreeNode);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00435270 XB1.2.1 0x8214F250 PC1.2 0x00435140 PC1.1 - PC1.0 - XB1.0 ?.
bool QueuedTreeModel::GetDescription(char* apDescription)
{
    return QueuedFileEntry::GetDescription(apDescription, "tree model");
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00437890 XB1.2.1 ? PC1.2 0x00437620 PC1.1 - PC1.0 - XB1.0 ?.
QueuedKF::QueuedKF(KFModel* apFileName, IO_TASK_PRIORITY aePriority)
    : QueuedFileEntry(aePriority), spKFModel(0)
{
    spKFModel = apFileName;
    SetTaskFinished();
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004377D0 XB1.2.1 0x8214F8B0 PC1.2 0x00437560 PC1.1 - PC1.0 - XB1.0 ?.
QueuedKF::QueuedKF(const char* apFileName, IO_TASK_PRIORITY aePriority)
    : QueuedFileEntry(aePriority), spKFModel(0)
{
    cFlags = 0;
    SetFileName(apFileName);
    LookupFileEntry(ARCHIVE_TYPE_INDEX_MESHES, true);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline QueuedAnimIdle::QueuedAnimIdle(const char* apFileName, IO_TASK_PRIORITY aePriority, AnimIdle* apAnimIdle, TESObjectREFR* apRef)
    : QueuedKF(apFileName, aePriority), pQueuedForRef(apRef), pAnimIdle(apAnimIdle)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00435290 XB1.2.1 0x8214FBE8 PC1.2 F0x00401230 PC1.1 - PC1.0 - XB1.0 ?.
bool QueuedKF::GetDescription(char* apDescription)
{
    return QueuedFileEntry::GetDescription(apDescription, "KF");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004352E0 XB1.2.1 0x8214FE40 PC1.2 0x004351B0 PC1.1 - PC1.0 - XB1.0 ?.
bool QueuedAnimIdle::GetDescription(char* apDescription)
{
    return QueuedFileEntry::GetDescription(apDescription, "AnimIdle");
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00437970 XB1.2.1 ? PC1.2 0x00437700 PC1.1 - PC1.0 - XB1.0 ?.
QueuedHead::QueuedHead(TESNPC* apNPC, IO_TASK_PRIORITY aePriority)
    : QueuedFile(aePriority), pNPC(apNPC), spBipedNode(0), spSkinnedNode(0)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004346D0 XB1.2.1 0x8214FED8 PC1.2 0x00434590 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedKF::QueueMe()
{
    ((BSTaskManager<__int64 >*)pIOManager)->AddTask(this);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00435020 XB1.2.1 0x8214E548 PC1.2 0x00434EF0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedModel::QueueMe(TESTextureList* apTextureList)
{
#ifdef XENON
    // the Xbox queues the model's texture list as child tasks first
    if (apTextureList)
    {
        for (UInt32 i = 0; i < apTextureList->GetTextureCount(); i++)
        {
            BSFileEntry* pEntry = apTextureList->GetTextureOffsetArray()[i];
            if (pEntry)
                pModelLoader->QueueTexture(pEntry, (IO_TASK_PRIORITY)GetPriority(), this);
        }
        SetQueuedChildTextures(true);
        CheckFinished();
    }
#endif
    if (!GetQueuedChildTextures())
        ((BSTaskManager<__int64 >*)pIOManager)->AddTask(this);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00434FE0 XB1.2.1 0x8214E080 PC1.2 0x00434EB0 PC1.1 - PC1.0 - XB1.0 ?.
bool QueuedTexture::GetDescription(char* apDescription)
{
    return QueuedFileEntry::GetDescription(apDescription, "texture");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00437A40 XB1.2.1 0x821500F0 PC1.2 0x004377D0 PC1.1 - PC1.0 - XB1.0 ?.
bool QueuedHead::GetDescription(char* apDescription)
{
    sprintf(apDescription, "Queued head for NPC %s", pNPC->GetFullName());
    return true;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00437350 XB1.2.1 0x8214E2B0 PC1.2 0x004370E0 PC1.1 - PC1.0 - XB1.0 ?.
QueuedModel::QueuedModel(TESModel* apModel, IO_TASK_PRIORITY aePriority, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult, UInt8 abConvertToFadeNode, bool abPrepareAfterLoad, bool bAddRefCount)
    : QueuedFileEntry(aePriority), spModel(0)
{
    pTESModel = apModel;
    eLODFadeMult = aeLODFadeMult;
    cFlags = 0;
    SetFileName(apModel->GetModel());
    LookupFileEntry(ARCHIVE_TYPE_INDEX_MESHES, true);
    SetConvertToFadeNode(abConvertToFadeNode);
    SetPrepareAfterLoad(abPrepareAfterLoad);
    SetAddRefCount(bAddRefCount);
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00437250 XB1.2.1 0x8214E090 PC1.2 0x00436FE0 PC1.1 - PC1.0 - XB1.0 ?.
QueuedModel::QueuedModel(const char* apFileName, IO_TASK_PRIORITY aePriority, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult, bool abConvertToFadeNode, bool abPrepareAfterLoad, bool bAddRefCount)
    : QueuedFileEntry(aePriority), spModel(0), pTESModel(0)
{
    eLODFadeMult = aeLODFadeMult;
    cFlags = 0;
    SetFileName(apFileName);
    LookupFileEntry(ARCHIVE_TYPE_INDEX_MESHES, true);
    SetConvertToFadeNode(abConvertToFadeNode);
    SetPrepareAfterLoad(abPrepareAfterLoad);
    SetAddRefCount(bAddRefCount);
}

// FUNCTION PC1.2.1 0x004374E0 XB1.2.1 ? PC1.2 0x00437270 PC1.1 - PC1.0 - XB1.0 ?.
QueuedDistantLOD::QueuedDistantLOD(const char* apFileName, IO_TASK_PRIORITY aePriority, DISTANT_3D_LOC_DATA* apOwner)
    : QueuedModel(apFileName, (IO_TASK_PRIORITY)aePriority, NiBSLODNode::LOD_MULT_NONE, false, true, false), pDistantLODData(apOwner), spFadeNode(0)
{
}

// FUNCTION PC1.2.1 0x004376A0 XB1.2.1 ? PC1.2 0x00437430 PC1.1 - PC1.0 - XB1.0 ?.
QueuedTreeModel::QueuedTreeModel(TESObjectREFR* apRef, TESObjectTREE* apTree, IO_TASK_PRIORITY aePriority, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult)
    : QueuedModel(apTree, aePriority, aeLODFadeMult, false, true, false)
{
    pRef = apRef;
    pTree = apTree;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043AC40 XB1.2.1 0x82159990 PC1.2 0x0043AB30 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedFile::SetParent(QueuedFile* apParent)
{
    spParent = apParent;
    if (spParent)
        spParent->AddChild(this);
}

// FUNCTION PC1.2.1 0x00437430 XB1.2.1 0x8214E3D8 PC1.2 0x004371C0 PC1.1 - PC1.0 - XB1.0 ?.
QueuedModel::QueuedModel(Model* apModel, IO_TASK_PRIORITY aePriority)
    : QueuedFileEntry(aePriority), spModel(0)
{
    spModel = apModel;
    SetTaskFinished();
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00437050 XB1.2.1 0x8214DD20 PC1.2 0x00436DE0 PC1.1 - PC1.0 - XB1.0 ?.
QueuedTexture::QueuedTexture(const char* apFileName, IO_TASK_PRIORITY aePriority)
    : QueuedFileEntry(aePriority), spTexture(0)
{
    SetFileName(apFileName);
    LookupFileEntry(ARCHIVE_TYPE_INDEX_TEXTURES, false);
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004371A0 XB1.2.1 0x8214DEA8 PC1.2 0x00436F30 PC1.1 - PC1.0 - XB1.0 ?.
QueuedTexture::QueuedTexture(NiTexture* apTexture, IO_TASK_PRIORITY aePriority)
    : QueuedFileEntry(aePriority), spTexture(0)
{
    spTexture = apTexture;
    SetTaskFinished();
}

#ifdef XENON
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline QueuedTexture::QueuedTexture(BSFileEntry* apFileEntry, IO_TASK_PRIORITY aePriority)
    : QueuedFileEntry(aePriority), spTexture(0)
{
    SetFileEntry(apFileEntry);
}
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x0043EB80 XB1.2.1 0x821502D0 PC1.2 0x0043EE20 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedHelmet::CheckFinished()
{
    if (eState >= BS_TASK_STATE_FINISHED && (bool)GetAllChildrenFinished() && !GetTaskCanceled())
    {
        if (pRef != pPlayer && spQueuedHelmetModel && spQueuedHelmetModel->GetModel() && spQueuedHelmetModel->GetModel()->GetModel())
        {
            spClonedHelmetNode = pBipedAnim->CloneHelmet(
                (BSFaceGenModel*)spHelmetFaceGenModel, spQueuedHelmetModel->GetModel()->GetModel());
            if (spClonedHelmetNode)
            {
                SInt32 i;
                bool bSkinned = false;
                for (i = 0; i < spClonedHelmetNode->GetArrayCount(); i++)
                {
                    NiAVObject* pobj = spClonedHelmetNode->GetAt(i);
                    if (pobj && pobj->IsGeometry() && ((NiGeometry*)pobj)->GetSkinInstance())
                    {
                        bSkinned = true;
                        break;
                    }
                }
                if (!bSkinned)
                {
                    BSFaceGenModel* pfgmodel = spHelmetFaceGenModel ? spHelmetFaceGenModel
                        : NiPointer<BSFaceGenModel>(pBipedAnim->LoadHelmetFaceGen());
                    if (pfgmodel)
                    {
                        for (i = 0; i < spClonedHelmetNode->GetArrayCount(); i++)
                        {
                            NiTriBasedGeom* pGeometry = (NiTriBasedGeom*)spClonedHelmetNode->GetAt(i);
                            if (!pGeometry || !pGeometry->GetModelData())
                                continue;
                            TESObjectREFR* pRequester = pBipedAnim->GetRequester();
                            if (pRequester && pRequester->GetObjectReference() && pBipedAnim->GetRequester()->GetObjectReference()->GetFormType() == NPC__ID)
                            {
                                TESNPC* pnpc = (TESNPC*)pBipedAnim->GetRequester()->GetObjectReference();
                                FR2MatrixVTC<float> fgcoord[2][2];
                                NiPointer<NiGeometryData> spdata = (NiGeometryData*)(NiObject*)pGeometry->GetModelData()->CreateDeepCopy();
                                pGeometry->SetModelData(spdata);
                                pnpc->GetFaceCoord(fgcoord);
                                BSFaceGenModelMap::DeleteCrit.Enter("QueuedHelmet::CheckFinished()");
                                if (!BSFaceGenManager::GetUseFaceGenHeads() || pfgmodel->ApplyCoordinateToExistingMesh((FaceGenData*)fgcoord, pGeometry, 1.0f, 0))
                                {
                                    NiMatrix3 matrot;
                                    matrot.MakeYRotation(g_fNegHalfPi);
                                    pGeometry->SetRotate(pGeometry->GetRotate() * matrot);
                                }
                                BSFaceGenModelMap::DeleteCrit.Leave();
                            }
                        }
                    }
                }
            }
        }
        if (!spParent)
            AddToPostProcessQueue();
    }
    QueuedFile::CheckFinished();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004346F0 XB1.2.1 0x821508C8 PC1.2 0x004345F0 PC1.1 - PC1.0 - XB1.0 ?.
bool QueuedHelmet::GetDescription(char* apDescription)
{
    sprintf(apDescription, "Queued helmet for biped anim %08X", (UInt32)(uintptr_t)pBipedAnim);
    return true;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// The queue code is shared with the IOTask queue.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043D3F0 XB1.2.1 0x82155B38 PC1.2 0x0043D5B0 PC1.1 - PC1.0 - XB1.0 -.
void ModelLoader::UpdateAttachDistant3DQueue()
{
    NiPointer<AttachDistant3DTask> spTask = pAttachDistant3DTaskQueue->Pop();
#ifdef VIBLIVION
    if (spTask)
        RenderThreadTouch(RT_TOUCH_LOADS);  // render thread: the tasks change the scene it is drawing
#endif
    while (spTask)
    {
        spTask->PostProcess();
        spTask = pAttachDistant3DTaskQueue->Pop();
    }
}
#endif

// FUNCTION PC1.2.1 0x0043E570 XB1.2.1 0x821591C0 PC1.2 0x0043E780 PC1.1 - PC1.0 - XB1.0 ?.
LockFreeStringMap<KFModel*>::~LockFreeStringMap()
{
    RemoveAll(true);
}

// FUNCTION PC1.2.1 0x0043EB10 XB1.2.1 0x82155F50 PC1.2 0x0043EDB0 PC1.1 0x0043A020 PC1.0 0x0043A070 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004348A0 XB1.2.1 0x821585C8 PC1.2 0x004347A0 PC1.1 0x006C8B00 PC1.0 0x0057AFA0 XB1.0 ?.
void LockFreeStringMap<Model*>::LockFreeStringMapIterator::DeleteKey(const char* apKey)
{
    operator delete((void*)apKey);
}

// FUNCTION PC1.2.1 0x00439CA0 XB1.2.1 0x82152490 PC1.2 0x00439B20 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x00439CE0 XB1.2.1 0x821524F0 PC1.2 0x00439B60 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x00438810 XB1.2.1 0x82155E90 PC1.2 0x004385B0 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x00438840 XB1.2.1 ? PC1.2 0x004385E0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00438C10 XB1.2.1 0x82158A68 PC1.2 0x00438C60 PC1.1 - PC1.0 - XB1.0 ?.
UInt32 LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::GetBucketForKey(TESObjectREFR* aKey)
{
#ifdef VIBLIVION
    return (UInt32)((uintptr_t)aKey % iNumBuckets);
#else
    return (UInt32)(uintptr_t)aKey % iNumBuckets;
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BD140 XB1.2.1 ? PC1.2 0x004BCE60 PC1.1 F0x007D7910 PC1.0 F0x00846440 XB1.0 ?.
TESObjectREFR* LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::CopyKey(TESObjectREFR* aKey)
{
    return aKey;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00642FF0 XB1.2.1 0x82158148 PC1.2 0x00438AA0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::IsKeyGreaterOrEqual(TESObjectREFR* aKey1, TESObjectREFR* aKey2)
{
    return aKey1 >= aKey2;
}

// Name src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00435300 XB1.2.1 0x8214FEF8 PC1.2 0x004351D0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedHead::Run()
{
    BSFaceGenModelMap::DeleteCrit.Enter("QueuedHead::Run()");
    BSFaceGenNiNode* pbipedNode = 0;
    BSFaceGenNiNode* pskinnedNode = 0;
    pNPC->InitHead(pbipedNode, pskinnedNode);
    spBipedNode = pbipedNode;
    spSkinnedNode = pskinnedNode;
    BSFaceGenModelMap::DeleteCrit.Leave();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004364E0 XB1.2.1 ? PC1.2 0x00436270 PC1.1 0x00432B20 PC1.0 0x00432C80 XB1.0 ?.
bool TESObjectREFR::IsMarker()
{
    TESObject* po = (TESObject*)data.pObjectReference;
    return po ? po->IsMarker() : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043B990 XB1.2.1 0x82153768 PC1.2 0x0043B890 PC1.1 - PC1.0 - XB1.0 ?.
NiPointer<QueuedModel> ModelLoader::QueueBoundObject(TESBoundObject* apBoundObject, IO_TASK_PRIORITY aePriority,
    QueuedFile* apParent, TESObjectREFR* apQueuedForRef)
{
    TESModel* pmodel = GetModelForBoundObject(apBoundObject, apQueuedForRef);
    NiBSLODNode::ENUM_LOD_MULT eLODFadeMult = NiBSLODNode::GetLODMult((TESObject*)apBoundObject);
    UInt32 bConvert;
    if (apQueuedForRef)
    {
        if (apQueuedForRef->GetVisibleDistant())
            eLODFadeMult = NiBSLODNode::LOD_MULT_DISTANTLOD;
        bConvert = !apQueuedForRef->IsMarker();
    }
    else
    {
        bConvert = false;
    }
    return pModelLoader->QueueModel(pmodel, aePriority, apParent, eLODFadeMult, bConvert, true, 0);
}

template NiPointer<QueuedHelmet>& NiPointer<QueuedHelmet>::operator=(const NiPointer<QueuedHelmet>&);

template NiPointer<QueuedHead>& NiPointer<QueuedHead>::operator=(const NiPointer<QueuedHead>&);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043DC00 XB1.2.1 0x821515D8 PC1.2 0x0043DD40 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedCharacter::QueueModels()
{
    TESNPC* pnpc = (TESNPC*)pRef->GetObjectReference();
    BipedAnim* pbipedAnim = pRef->GetBiped();
    if (!pbipedAnim)
        pbipedAnim = pnpc->CreateBipedAnim(pRef);
    if (pbipedAnim)
    {
        pnpc->InitParts(pRef, pbipedAnim);
        UInt32 helmetPriority = GetPriority();
        spQueuedHelmet = pbipedAnim->QueueBipedParts((IO_TASK_PRIORITY)helmetPriority, this);
        UInt32 headPriority = GetPriority();
        spQueuedHead = pModelLoader->QueueHead(pnpc, (IO_TASK_PRIORITY)headPriority, this);
    }
    pModelLoader->QueueAnimations(pnpc, (IO_TASK_PRIORITY)GetPriority(), this, pRef, false, false);
    ((Actor*)pRef)->PreloadPermanentMagic();
    QueuedReference::QueueModels();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043DD80 XB1.2.1 0x82151840 PC1.2 0x0043DEC0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedCreature::QueueModels()
{
    TESActorBase* pcreature = (TESActorBase*)pRef->GetObjectReference();
    TESModel* pmodel = pcreature;
    pModelLoader->QueueAnimations(pmodel, (IO_TASK_PRIORITY)GetPriority(), this, pRef, true, false);
    pModelLoader->QueueCreatureParts(pmodel, (IO_TASK_PRIORITY)GetPriority(), this, pRef);
    ((Actor*)pRef)->PreloadPermanentMagic();
    QueuedReference::QueueModels();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BDDA0 XB1.2.1 0x82158748 PC1.2 0x00437A00 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedReference::PostProcess()
{
    Attach();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043AF30 XB1.2.1 0x82151128 PC1.2 0x0043AE30 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedReference::BackgroundClone()
{
    if (tes->IsCellLoaded(pRef->GetParentCell(), false))
    {
        SInt32 iTries = 0;
        bool bQueue = false;
        if (!Renderer::QCanResume())
        {
            do
            {
                if (iTries >= 3)
                {
                    bQueue = true;
                    break;
                }
                NiSleep(5);
                iTries++;
            } while (!Renderer::QCanResume());
        }
        if (!bQueue && !pRef->IsActor() && (UInt8)tes->CanAttach3D(pRef) && !pRef->m_spData3D)
            spCloned3D = pRef->Load3D();
        IOManager* pManager = (IOManager*)pIOManager;
        pManager->pPostProcessQueue->Push(NiPointer<IOTask>(this));
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043CC20 XB1.2.1 0x82151B20 PC1.2 0x0043CDE0 PC1.1 - PC1.0 - XB1.0 ?.
void BackgroundCloneThread::ThreadUpdate()
{
    for (;;)
    {
        WaitSemaphore();
#ifdef VIBLIVION
        if (bStopRequested)
            return;
#endif
        InterlockedIncrement((volatile LONG*)&iRunningCount);
        NiPointer<QueuedReference> spqueuedReference = pCloneReferencesQueue->Pop();
        if (spqueuedReference)
        {
            while (spqueuedReference)
            {
                WaitPauseSemaphore();
#ifdef VIBLIVION
                if (bStopRequested)
                {
                    SignalPauseSemaphore();
                    InterlockedDecrement((volatile LONG*)&this->iRunningCount);
                    return;
                }
#endif
                if (!spqueuedReference->GetTaskCanceled())
                    spqueuedReference->BackgroundClone();
                spqueuedReference = this->pCloneReferencesQueue->Pop();
                SignalPauseSemaphore();
            }
        }
        else
        {
            WaitPauseSemaphore();
            SignalPauseSemaphore();
        }
        InterlockedDecrement((volatile LONG*)&this->iRunningCount);
#ifdef VIBLIVION
        if (bStopRequested)
            return;
#endif
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043B840 XB1.2.1 0x82152FE8 PC1.2 0x0043B740 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelLoader::QueueKF(const char* apKFFileName, IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
{
    KFModel* pkfModel = NULL;
    bool bResult = true;
    if (pKFModelMap->GetAt(apKFFileName, pkfModel))
    {
        if (apParent)
        {
            NiPointer<QueuedKF> spqueuedKF(new QueuedKF(pkfModel, aePriority));
            spqueuedKF->SetParent(apParent);
            spqueuedKF->CheckFinished();
        }
        else
            bResult = false;
    }
    else
    {
        NiPointer<QueuedKF> spqueuedKF(new QueuedKF(apKFFileName, aePriority));
        spqueuedKF->SetParent(apParent);
        spqueuedKF->QueueMe();
    }
    return bResult;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00438300 XB1.2.1 0x82153848 PC1.2 0x004380A0 PC1.1 - PC1.0 - XB1.0 -.
void ModelLoader::QueueMagicItem(MagicItem* apMagicItem, EffectSetting* apAVEffectSetting, IO_TASK_PRIORITY aePriority)
{
    if (apMagicItem && apAVEffectSetting)
    {
        NiPointer<QueuedMagicItem> spqueuedMagicItem(new QueuedMagicItem(apMagicItem, apAVEffectSetting, aePriority));
        spqueuedMagicItem->QueueMe();
    }
}
#endif

// FUNCTION PC1.2.1 0x0043E8C0 XB1.2.1 ? PC1.2 0x0043EB40 PC1.1 - PC1.0 - XB1.0 ?.
BackgroundCloneThread::~BackgroundCloneThread()
{
    delete pCloneReferencesQueue;
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00439C10 XB1.2.1 0x82151930 PC1.2 0x00439A90 PC1.1 - PC1.0 - XB1.0 ?.
BackgroundCloneThread::BackgroundCloneThread(UInt32 aiMaxThreads) : BSTaskThread(3, "BackgroundCloneThread")
{
    iRunningCount = 0;
    pCloneReferencesQueue = new LockFreeQueue<NiPointer<QueuedReference> >(aiMaxThreads, 8);
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004383B0 XB1.2.1 0x82153C18 PC1.2 0x00438150 PC1.1 - PC1.0 - XB1.0 -.
KFModel* ModelLoader::QueueAnimIdle(const char* apFilename, AnimIdle* apAnimIdle, IO_TASK_PRIORITY aePriority,
    TESObjectREFR* apQueuedForRef)
{
    KFModel* pkfModel;
    if (pKFModelMap->GetAt(apFilename, pkfModel))
        return pkfModel;
    NiPointer<QueuedAnimIdle> spqueuedAnimIdle(new QueuedAnimIdle(apFilename, aePriority, apAnimIdle, apQueuedForRef));
    if (pQueuedAnimIdleMap->SetAt(apAnimIdle, spqueuedAnimIdle, false))
        spqueuedAnimIdle->QueueMe();
    else
        spqueuedAnimIdle = 0;
    return NULL;
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004392E0 PC1.0 0x00439360 XB1.0 ?.
KFModel* ModelLoader::QueueAnimIdle(const char* apFilename, AnimIdle* apAnimIdle, UInt8 aePriority,
    TESObjectREFR* apQueuedForRef)
{
    KFModel* pkfModel;
    if (pKFModelMap->GetAt(apFilename, pkfModel))
        return pkfModel;
    for (SInt32 i = 0; i < 2; ++i)
    {
        if (apAnimIdle->pAnimObj[i])
            QueueModelRecord(apAnimIdle->pAnimObj[i], NiBSLODNode::LOD_MULT_ITEMS, aePriority - 1, 0, true, 0, false);
    }
    QUEUED_FILE* pFile = new QUEUED_FILE;
    pFile->pOwnerRef = apQueuedForRef;
    pFile->ucPriority = aePriority;
    pFile->pAnimIdle = apAnimIdle;
    pFile->bKF = true;
    strcpy(pFile->acFileName, apFilename);
    NiTPointerList<QUEUED_FILE*>::NiTListIterator pos = kQueuedFiles.GetHeadPos();
    while (pos)
    {
        QUEUED_FILE* pQueued = kQueuedFiles.Get(pos);
        if (!pQueued->bCancelled && pQueued->ucPriority >= aePriority)
            break;
        pos = pos->m_pkNext;
    }
    if (pos)
        kQueuedFiles.InsertBefore(pos, pFile);
    else
        kQueuedFiles.AddTail(pFile);
    if (bPumpAfterDistantLOD)
        PumpQueue();
    return 0;
}
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043B280 XB1.2.1 0x821528F8 PC1.2 0x0043B180 PC1.1 - PC1.0 - XB1.0 ?.
NiPointer<QueuedModel> ModelLoader::QueueModel(TESModel* apModel, IO_TASK_PRIORITY aePriority, QueuedFile* apParent,
    NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult, UInt8 abConvertToFadeNode, bool abPrepareAfterLoad, bool abAddRefCount)
{
    Model* pmodel = NULL;
    if (pModelMap->GetAt(apModel->GetModel(), pmodel))
    {
        if (abAddRefCount)
            pmodel->IncRefCount();
        if (apParent)
        {
            NiPointer<QueuedModel> spqueuedModel(new QueuedModel(pmodel, (IO_TASK_PRIORITY)aePriority));
            spqueuedModel->SetParent(apParent);
            spqueuedModel->CheckFinished();
            return spqueuedModel;
        }
        return NULL;
    }
    NiPointer<QueuedModel> spqueuedModel(new QueuedModel(apModel, (IO_TASK_PRIORITY)aePriority, (NiBSLODNode::ENUM_LOD_MULT)aeLODFadeMult, abConvertToFadeNode, abPrepareAfterLoad, abAddRefCount));
    spqueuedModel->SetParent(apParent);
    spqueuedModel->QueueMe();
    return spqueuedModel;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043B420 XB1.2.1 0x82152B08 PC1.2 0x0043B320 PC1.1 - PC1.0 - XB1.0 ?.
NiPointer<QueuedModel> ModelLoader::QueueModel(const char* apModelFileName, IO_TASK_PRIORITY aePriority, QueuedFile* apParent,
    NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult, bool abConvertToFadeNode, bool abPrepareAfterLoad, bool abAddRefCount)
{
    Model* pmodel = NULL;
    if (pModelMap->GetAt(apModelFileName, pmodel))
    {
        if (abAddRefCount)
            pmodel->IncRefCount();
        if (apParent)
        {
            NiPointer<QueuedModel> spqueuedModel(new QueuedModel(pmodel, (IO_TASK_PRIORITY)aePriority));
            spqueuedModel->SetParent(apParent);
            spqueuedModel->CheckFinished();
            return spqueuedModel;
        }
        return NULL;
    }
    NiPointer<QueuedModel> spqueuedModel(new QueuedModel(apModelFileName, aePriority, aeLODFadeMult, abConvertToFadeNode, abPrepareAfterLoad, abAddRefCount));
    spqueuedModel->SetParent(apParent);
    spqueuedModel->QueueMe();
    return spqueuedModel;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043B5E0 XB1.2.1 0x82152D08 PC1.2 0x0043B4E0 PC1.1 - PC1.0 - XB1.0 ?.
NiPointer<QueuedModel> ModelLoader::QueueModel(const char* apModelFileName, TESTextureList* apTextureList, IO_TASK_PRIORITY aePriority,
    QueuedFile* apParent, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult, bool abConvertToFadeNode, bool abPrepareAfterLoad, bool abAddRefCount)
{
    Model* pmodel = NULL;
    if (pModelMap->GetAt(apModelFileName, pmodel))
    {
        if (abAddRefCount)
            pmodel->IncRefCount();
        if (apParent)
        {
            NiPointer<QueuedModel> spqueuedModel(new QueuedModel(pmodel, (IO_TASK_PRIORITY)aePriority));
            spqueuedModel->SetParent(apParent);
            spqueuedModel->CheckFinished();
            return spqueuedModel;
        }
        return NULL;
    }
    NiPointer<QueuedModel> spqueuedModel(new QueuedModel(apModelFileName, (IO_TASK_PRIORITY)aePriority, (NiBSLODNode::ENUM_LOD_MULT)aeLODFadeMult, abConvertToFadeNode, abPrepareAfterLoad, abAddRefCount));
    spqueuedModel->SetParent(apParent);
    spqueuedModel->QueueMe(apTextureList);
    return spqueuedModel;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0043B780 XB1.2.1 0x82152EE0 PC1.2 0x0043B680 PC1.1 - PC1.0 - XB1.0 ?.
NiPointer<QueuedModel> ModelLoader::QueueTreeModel(TESObjectREFR* apRef, TESObjectTREE* apTree, IO_TASK_PRIORITY aePriority,
    QueuedFile* apParent, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult)
{
    NiPointer<QueuedModel> spTask = new QueuedTreeModel(apRef, apTree, aePriority, aeLODFadeMult);
    spTask->SetParent(apParent);
    spTask->QueueMe();
    return spTask;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00439EB0 XB1.2.1 0x82154E38 PC1.2 0x00439D30 PC1.1 - PC1.0 - XB1.0 -.
NiNode* ModelLoader::LoadFile(const char* apFilename, bool abMarker, NiBSLODNode::ENUM_LOD_MULT aeLODFadeMult, bool abPrepareObject)
{
    Model* pmodel = NULL;
    if (!pModelMap->GetAt(apFilename, pmodel))
    {
        IOManager* pManager = pIOManager;
        bool bpaused = pManager->PauseIfNotInIOManagerThread();
        QueuedModel queuedModel(apFilename, IO_TASK_PRIORITY_CRITICAL, aeLODFadeMult, !abMarker, abPrepareObject, false);
        queuedModel.SetForceLoad(true);
        queuedModel.QueuedModel::Run();
        queuedModel.QueuedModel::Finish();
        if (bpaused)
            pIOManager->Resume();
        pmodel = queuedModel.GetModel();
    }
    if (pmodel)
    {
        pmodel->IncRefCount();
        return pmodel->GetModel();
    }
    return NULL;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043C710 XB1.2.1 0x8214EFC0 PC1.2 0x0043C890 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedTreeModel::QueueMe()
{
    if (*pTree->GetTextureName())
    {
        char pbasefilename[0x104];
        char pfilename[0x104];
        strcpy(pbasefilename, pTree->GetDefaultPath());
        strcat(pbasefilename, pTree->GetTextureName());
        StandardizeTexturePath(pbasefilename, pfilename);
        pModelLoader->QueueTexture(pfilename, (IO_TASK_PRIORITY)GetPriority(), this);
        SetQueuedChildTextures(true);
        CheckFinished();
    }
    TESTextureList* pList = 0;
    if (pTESModel)
        pList = pTESModel->GetTextureList();
    ((QueuedModel*)this)->QueueMe(pList);
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00439FF0 XB1.2.1 0x82154F40 PC1.2 0x00439E70 PC1.1 0x00434BA0 PC1.0 0x00434C10 XB1.0 -.
KFModel* ModelLoader::LoadKF(const char* apFilename)
{
    KFModel* pkfModel = NULL;
    if (!pKFModelMap->GetAt(apFilename, pkfModel))
    {
        IOManager* pManager = pIOManager;
        bool bpaused = pManager->PauseIfNotInIOManagerThread();
        QueuedKF queuedKF(apFilename, IO_TASK_PRIORITY_CRITICAL);
        queuedKF.QueuedKF::Run();
        queuedKF.QueuedKF::Finish();
        if (bpaused)
            pIOManager->Resume();
        pkfModel = queuedKF.spKFModel;
    }
    if (pkfModel)
        pkfModel->IncRefCount();
    return pkfModel;
}
#else
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00434BA0 PC1.0 F0x00434C10 XB1.0 ?.
KFModel* ModelLoader::LoadKF(const char* apFilename)
{
    KFModel* pkfModel = 0;
    pLock->Enter("na");
    if (pKFModelMap->GetAt(apFilename, pkfModel) && pkfModel)
        pkfModel->IncRefCount();
    else
    {
        pLock->Leave();
        pkfModel = new KFModel(apFilename);
        pLock->Enter("na");
        pkfModel->IncRefCount();
        if (pkfModel && pkfModel->GetSequence())
            pKFModelMap->SetAt(apFilename, pkfModel);
    }
    pLock->Leave();
    return pkfModel;
}
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043A100 XB1.2.1 0x82155948 PC1.2 0x00439F80 PC1.1 0x00437250 PC1.0 0x004372E0 XB1.0 ?.
void ModelLoader::LoadFlames(NiNode* apNode)
{
    if (!apNode)
        return;
    const char* pname = apNode->GetName();
    if (pname && !_strnicmp(pname, "FlameNode", 9))
    {
        TESObjectSTAT* pflameObj = 0;
        if (isdigit(pname[9]))
            pflameObj = (TESObjectSTAT*)TESForm::GetFormByNumericID(pname[9] - 0x12);
        else if (isalpha(pname[9]))
            pflameObj = (TESObjectSTAT*)TESForm::GetFormByNumericID(tolower(pname[9]) - 0x39);
        Model* pcurrent = 0;
        if (!pModelMap->GetAt(pflameObj->GetModel(), pcurrent))
        {
            if (LoadFile(pflameObj->GetModel(), false, NiBSLODNode::LOD_MULT_NONE, 1))
            {
                if (pModelMap->GetAt(pflameObj->GetModel(), pcurrent))
                    pcurrent->DecRefCount();
            }
        }
    }
    for (UInt32 n = 0; n < apNode->GetArrayCount(); n++)
    {
        NiAVObject* pobj = apNode->GetAt(n);
        if (pobj && pobj->IsExactKindOf(&NiNode::ms_RTTI))
            ModelLoader::LoadFlames((NiNode*)pobj);
    }
}

// FUNCTION PC1.2.1 0x0043E4E0 XB1.2.1 0x821594B8 PC1.2 0x0043E810 PC1.1 - PC1.0 - XB1.0 ?.
LockFreeStringMap<Model*>::~LockFreeStringMap()
{
    RemoveAll(true);
}

// FUNCTION PC1.2.1 0x0043E600 XB1.2.1 0x82159448 PC1.2 0x0043ED90 PC1.1 0x00434DD0 PC1.0 0x00434F70 XB1.0 ?.
// FUNCTION PC1.2.1 ? XB1.2.1 ? PC1.2 F0x0043E780 PC1.1 0x00434D80 PC1.0 0x00434F20 XB1.0 ? NiTPointerListBase<NiTPointerAllocator<unsigned int>,QueueNode *>::~NiTPointerListBase.
// FUNCTION PC1.2.1 ? XB1.2.1 ? PC1.2 F0x0043ED90 PC1.1 F0x00434DD0 PC1.0 F0x00434F70 XB1.0 ? NiTPointerListBase<NiTPointerAllocator<unsigned int>,QueueNode *>::`scalar deleting destructor'.

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043E300 XB1.2.1 0x82159170 PC1.2 0x0043E440 PC1.1 - PC1.0 - XB1.0 ?.
UInt32 LockFreeStringMap<Model*>::GetBucketForKey(const char* apKey)
{
    UInt32 ihash = 0;
    while (*apKey)
        ihash = ihash * 33 + *apKey++;
    return ihash % iNumBuckets;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043E340 XB1.2.1 0x821593C8 PC1.2 0x0043E480 PC1.1 - PC1.0 - XB1.0 ?.
const char* LockFreeStringMap<Model*>::CopyKey(const char* apKey)
{
    char* pkeyCopy = (char*)FormHeap_Allocate(strlen(apKey) + 1);
    strcpy(pkeyCopy, apKey);
    return pkeyCopy;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0043E2B0 XB1.2.1 0x821585E0 PC1.2 0x0043E4D0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeStringMap<Model*>::IsKeyGreaterOrEqual(const char* apKey1, const char* apKey2)
{
    return strcmp(apKey1, apKey2) >= 0;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0043E390 XB1.2.1 0x82158590 PC1.2 0x0043E3F0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeStringMap<Model*>::IsKeyEqual(const char* apKey1, const char* apKey2)
{
    return strcmp(apKey1, apKey2) == 0;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043E720 XB1.2.1 0x82155C38 PC1.2 0x0043EA60 PC1.1 - PC1.0 - XB1.0 ?.
UInt32 LockFreeCaseInsensitiveStringMap<Model*>::GetBucketForKey(const char* apKey)
{
    UInt32 ihash = 0;
    while (*apKey)
        ihash = ihash * 33 + tolower(*apKey++);
    return ihash % iNumBuckets;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043E620 XB1.2.1 0x82155D80 PC1.2 0x0043E8A0 PC1.1 - PC1.0 - XB1.0 ?.
const char* LockFreeCaseInsensitiveStringMap<Model*>::CopyKey(const char* apKey)
{
    char* pkeyCopy = (char*)FormHeap_Allocate(strlen(apKey) + 1);
    char* ptemp = pkeyCopy;
    while (*apKey)
        *ptemp++ = (char)tolower(*apKey++);
    *ptemp = 0;
    return pkeyCopy;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0043E680 XB1.2.1 0x82155CA8 PC1.2 0x0043E900 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeCaseInsensitiveStringMap<Model*>::GetAt(const char* apKey, Model*& aData)
{
    char pkey[1000];
    char* ptemp = pkey;
    while (*apKey)
        *ptemp++ = (char)tolower(*apKey++);
    *ptemp = 0;
    ThreadSpecificInterfaceManager* pManager = (ThreadSpecificInterfaceManager*)pInterfaceManager;
    void* pTls = TlsGetValue(pManager->dwTlsIndex);
    LockFreeMapInterface* pInterface = pTls ? (LockFreeMapInterface*)pTls : (LockFreeMapInterface*)pManager->AddInterface(this);
    return pInterface->GetAt(pInterface->pOwner->GetBucketForKey(pkey), pkey, aData);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0043E760 XB1.2.1 0x82155E18 PC1.2 0x0043E9A0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeCaseInsensitiveStringMap<Model*>::SetAt(const char* apKey, Model* aData, bool abReplaceExisting)
{
    char pkey[1000];
    char* ptemp = pkey;
    while (*apKey)
        *ptemp++ = (char)tolower(*apKey++);
    *ptemp = 0;
    ThreadSpecificInterfaceManager* pManager = (ThreadSpecificInterfaceManager*)pInterfaceManager;
    void* pTls = TlsGetValue(pManager->dwTlsIndex);
    LockFreeMapInterface* pInterface = pTls ? (LockFreeMapInterface*)pTls : (LockFreeMapInterface*)pManager->AddInterface(this);
    return pInterface->SetAt(pInterface->pOwner->GetBucketForKey(pkey), pkey, aData, abReplaceExisting);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0043E820 XB1.2.1 0x82155D18 PC1.2 0x0043EAA0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeCaseInsensitiveStringMap<Model*>::RemoveAt(const char* apKey)
{
    char pkey[1000];
    char* ptemp = pkey;
    while (*apKey)
        *ptemp++ = (char)tolower(*apKey++);
    *ptemp = 0;
    ThreadSpecificInterfaceManager* pManager = (ThreadSpecificInterfaceManager*)pInterfaceManager;
    void* pTls = TlsGetValue(pManager->dwTlsIndex);
    LockFreeMapInterface* pInterface = pTls ? (LockFreeMapInterface*)pTls : (LockFreeMapInterface*)pManager->AddInterface(this);
    return pInterface->RemoveAt(pInterface->pOwner->GetBucketForKey(pkey), pkey);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00434B40 XB1.2.1 0x8214D0E8 PC1.2 0x00434A10 PC1.1 0x00433580 PC1.0 0x00433630 XB1.0 ?.
BSFadeNode* Model::ConvertToFadeNode()
{
    NiPointer<NiNode>& p3D = *(NiPointer<NiNode>*)&spObject3D;
    if (p3D)
    {
        BSFadeNode* pFadeNode;
        if (p3D->IsFadeNode())
            pFadeNode = (BSFadeNode*)(NiNode*)p3D;
        else
        {
            pFadeNode = new BSFadeNode(p3D);
            p3D = pFadeNode;
        }
        return pFadeNode;
    }
    return 0;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00433440 PC1.0 0x004334F0 XB1.0 ?.
NiBSLODNode* Model::ConvertToLODNode()
{
    if (spObject3D)
    {
        NiBSLODNode* pLODNode = new NiBSLODNode(this);
        while (spObject3D->GetExtraDataSize())
        {
            pLODNode->AddExtraData(spObject3D->GetExtraDataAt(0));
            spObject3D->RemoveExtraDataAt(0);
        }
        pLODNode->SetAt(0, spObject3D);
        spObject3D = 0;
        spObject3D = pLODNode;
        return pLODNode;
    }
    return 0;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00434650 XB1.2.1 ? PC1.2 0x00434550 PC1.1 - PC1.0 - XB1.0 ?.
BSFile* QueuedFileEntry::GetFile(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, ARCHIVE_TYPE aeArchiveType)
{
    if (pFileEntry)
        return (BSFile*)ArchiveManager::GetFileByFileEntry(aeArchiveTypeIndex, pFileEntry, -1, 0);
    if (pFileName)
        return (BSFile*)ArchiveManager::GetFile(pFileName, -1, aeArchiveType);
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043A8F0 XB1.2.1 ? PC1.2 0x0043A940 PC1.1 - PC1.0 - XB1.0 ?.
void ModelLoader::LoadFlameNodes(TESObjectREFR* apRef, NiNode* apNode)
{
    if (!apNode)
        return;
    BSXFlags* bsx = (BSXFlags*)apNode->GetExtraData(BSXFlags::pTag);
    if (bsx && apRef)
    {
        bool bFlame = bsx->QFlame();
        if (bFlame)
        {
            bool bRefFlag = (apRef->GetFormFlags() >> 7) & 1;
            if (!bRefFlag)
                ModelLoader::LoadFlames(apNode);
        }
    }
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043BAF0 XB1.2.1 0x82153A68 PC1.2 0x0043B9F0 PC1.1 - PC1.0 - XB1.0 -.
NiPointer<QueuedHelmet> ModelLoader::QueueHelmet(BipedAnim* apBipedAnim, IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
{
    NiPointer<QueuedHelmet> spqueuedHelmet(new QueuedHelmet(apBipedAnim, aePriority));
    if (pQueuedHelmetMap->SetAt((TESObjectREFR*)apBipedAnim->GetRequester(), spqueuedHelmet, false))
    {
        spqueuedHelmet->SetParent(apParent);
        spqueuedHelmet->QueueMe();
    }
    else
    {
        spqueuedHelmet = NULL;
    }
    return spqueuedHelmet;
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004354F0 XB1.2.1 0x821540E0 PC1.2 0x004353C0 PC1.1 0x00433A70 PC1.0 0x00433B40 XB1.0 -.
bool ModelLoader::IsReferenceQueued(TESObjectREFR* apRef)
{
    NiPointer<QueuedReference> spqueuedReference;
    return pQueuedReferencesMap->GetAt(apRef, spqueuedReference);
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00433A70 PC1.0 F0x00433B40 XB1.0 ?.
bool ModelLoader::IsReferenceQueued(TESObjectREFR* apRef)
{
    TESObjectREFR* pQueuedRef;
    return kQueuedReferencesMap.GetAt(apRef->GetFormID(), pQueuedRef) ? true : false;
}
#endif

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0043BA30 XB1.2.1 0x82153930 PC1.2 0x0043B930 PC1.1 - PC1.0 - XB1.0 ?.
NiPointer<QueuedHead> ModelLoader::QueueHead(TESNPC* apNPC, IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
{
    NiPointer<QueuedHead> spqueuedHead = new QueuedHead(apNPC, aePriority);
    spqueuedHead->SetParent(apParent);
    spqueuedHead->QueueMe();
    return spqueuedHead;
}

// Inlined into ModelLoader::QueueHelmet.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
QueuedHelmet::QueuedHelmet(BipedAnim* apBipedAnim, IO_TASK_PRIORITY aePriority)
    : QueuedFile(aePriority), pBipedAnim(apBipedAnim), spQueuedHelmetModel(0), spHelmetFaceGenModel(0), spClonedHelmetNode(0)
{
    pRef = (TESObjectREFR*)pBipedAnim->GetRequester();
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00435580 XB1.2.1 0x82154C60 PC1.2 0x00435450 PC1.1 - PC1.0 - XB1.0 -.
TESModel* ModelLoader::GetModelForBoundObject(TESBoundObject* apBoundObject, TESObjectREFR* apQueuedForRef)
{
    TESModel* pmodel = dynamic_cast<TESModel*>(apBoundObject);
    if (!pmodel)
    {
        TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>(apBoundObject);
        if (pbipedModel)
        {
            UInt32 esex = 0;
            if (apQueuedForRef)
            {
                TESActorBase* powner = (TESActorBase*)apQueuedForRef->GetOwner();
                if (powner && powner->GetFormType() == NPC__ID)
                    esex = powner->GetSex();
            }
            pmodel = pbipedModel->GetWorldTESModel((SEX)esex);
        }
    }
    return pmodel;
}
#endif

// GLOBAL PC1.2.1 0x00B05148 XB1.2.1 ? PC1.2 0x00B05148 PC1.1 0x00AED0A8 PC1.0 0x00AD7050 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fLODBoundRadiusMult;
// GLOBAL PC1.2.1 0x00B05150 XB1.2.1 ? PC1.2 0x00B05150 PC1.1 0x00AED064 PC1.0 0x00AD700C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fLODFadeOutPercent;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004395D0 XB1.2.1 0x8214E770 PC1.2 0x00439450 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedModel::Finish()
{
    if (spModel != 0)
    {
        if (GetAddRefCount())
            spModel->IncRefCount();
        if (!GetAlreadyInModelMap())
        {
            if (GetConvertToFadeNode() && eLODFadeMult)
            {
                BSFadeNode* pfadeNode = spModel->ConvertToFadeNode();
                pfadeNode->Update(0.0f, false);
                float fboundSize = pfadeNode->GetWorldBound().m_fRadius;
                if (fboundSize < 0.001f)
                {
                    fboundSize = TESObjectREFR::GetBoundMax(spModel->spObject3D).z * 0.5;
                }
                float fmaxDist = (float)(uGridsToLoad.uValue.u << 12) * 0.5 - (fboundSize + 2048.0);
                fmaxDist = (fboundSize != 0.0f && *fLODBoundRadiusMult.GetFloatPtr() * fboundSize < fmaxDist)
                    ? *fLODBoundRadiusMult.GetFloatPtr() * fboundSize : fmaxDist;
                pfadeNode->SetRange(fmaxDist * fLODFadeOutPercent.uValue.f, fmaxDist);
                pfadeNode->SetLODMultType((NiBSLODNode::ENUM_LOD_MULT)eLODFadeMult);
            }
            pModelLoader->ReplaceCollisionObjects(spModel->spObject3D.m_pObject);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            if (!pModelLoader->AddModel(GetFileName(), spModel))
            {
                spModel = pModelLoader->FindModel(GetFileName());
            }
#else
            pModelLoader->AddModel(GetFileName(), spModel);
#endif
        }
    }
    CheckFinished();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043CDE0 XB1.2.1 0x82154290 PC1.2 0x0043CFA0 PC1.1 - PC1.0 - XB1.0 ?.
void ModelLoader::QueueCreatureParts(TESModel* apModel, IO_TASK_PRIORITY aePriority, QueuedFile* apParent, TESObjectREFR* apQueuedForRef)
{
    TESCreature* pcreature = dynamic_cast<TESCreature*>(apModel);
    if (!pcreature)
        return;
    BSSimpleList<const char*>* pcreatureFileList = pcreature->GetNIFFiles();
    char ppath[MAX_PATH];
    strcpy(ppath, apModel->GetModel());
    char* plastSlash = strrchr(ppath, '\\');
    if (plastSlash)
        plastSlash[1] = 0;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // NIFT texture lists are new in 1.2
    QueueModelList(pcreatureFileList, pcreature->GetTextureListArray(), aePriority, apParent, ppath);
#else
    // UNVERIFIED: the 1.0/1.1 counterpart of this function has not been located yet.
    QueueModelList(pcreatureFileList, 0, aePriority, apParent, ppath);
#endif
    if (!apQueuedForRef)
        return;
    TESContainer* pcont = pcreature;
    InventoryChanges* pic = InventoryChanges::GetInventoryChanges(apQueuedForRef, pcont);
    ItemChange* pitem = pic->GetBestArmor(pcreature, BO_SHIELD, false);
    if (pitem)
    {
        QueueBoundObject((TESBoundObject*)pitem->GetContainerObject(), aePriority, apParent, apQueuedForRef);
        delete pitem;
    }
    float fval;
    pitem = pic->GetBestWeapon(pcreature, fval, WEAPON_NONE, 0);
    if (pitem)
    {
        QueueBoundObject((TESBoundObject*)pitem->GetContainerObject(), aePriority, apParent, apQueuedForRef);
        delete pitem;
    }
    pitem = pic->GetBestAmmo(pcreature, false);
    if (pitem)
    {
        QueueBoundObject((TESBoundObject*)pitem->GetContainerObject(), aePriority, apParent, apQueuedForRef);
        delete pitem;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043BC20 XB1.2.1 0x821549A8 PC1.2 0x0043BB20 PC1.1 - PC1.0 - XB1.0 ?.
void ModelLoader::QueueModelList(BSSimpleList<const char*>* apModelList, TESTextureListArray* apTextureListArray,
    IO_TASK_PRIORITY aePriority, QueuedFile* apParent, const char* apBasePath)
{
    char pfullName[MAX_PATH];
    BSSimpleList<const char*>* pfileList = apModelList;
    UInt32 icount = 0;
    if (!pfileList)
        return;
    do
    {
        const char* pfileName = pfileList->m_item;
        if (pfileName)
        {
            if (apBasePath)
            {
                strcpy(pfullName, apBasePath);
                strcat(pfullName, pfileName);
                pfileName = pfullName;
            }
            if (apTextureListArray)
            {
                TESTextureList* pTextures = apTextureListArray->GetAt(icount);
                QueueModel(pfileName, pTextures, aePriority, apParent, NiBSLODNode::LOD_MULT_NONE, false, true, false);
            }
            else
                QueueModel(pfileName, aePriority, apParent, NiBSLODNode::LOD_MULT_NONE, 0, true, 0);
        }
        icount++;
        pfileList = pfileList->m_pkNext;
    } while (pfileList);
}

// FUNCTION PC1.2.1 0x004390B0 XB1.2.1 ? PC1.2 0x00438F30 PC1.1 0x004347A0 PC1.0 0x00434830 XB1.0 ?.
Model::Model(const char* apFilename, class BSStream* apStream, bool abFlag)
{
    spObject3D = 0;
    InitModel(apFilename, apStream, abFlag);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00436880 XB1.2.1 0x8214CCE8 PC1.2 0x00436610 PC1.1 0x00432FF0 PC1.0 0x004330A0 XB1.0 ?.
void Model::InitModel(const char* apFilename, BSStream* apStream, bool abPrepareObject)
{
    iRefCount = 0;
    pFilename = (char*)FormHeap_Allocate(strlen(apFilename) + 1);
    strcpy((char*)this->pFilename, apFilename);
    if (!apStream->GetObjectCount())
    {
        Warning("Model Load Error: %s in %s.\r\nWill use the default object Marker_Error.NIF.\r\n",
        apStream->GetLastErrorMessage(), apFilename);
        apStream->FreeAllObjects();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (!apStream->Load("Meshes\\Marker_Error.NIF"))
#else
        if (!apStream->Load("Meshes\\Marker_Error.NIF", 0))
#endif
        {
            pFilename = 0;
            return;
        }
    }
    NiObject* pNewObject = apStream->GetObjectAt(0);
    bool bLoaded = false;
    if (pNewObject && pNewObject->IsNode())
    {
        const char* pname = ((NiObjectNET*)pNewObject)->GetName();
        if (pname && WildCard::Match(pname, "Bip[0-9][0-9]"))
        {
            spObject3D = new NiNode(0);
            this->spObject3D->SetAt(0, (NiAVObject*)pNewObject);
        }
        else
            spObject3D = (NiNode*)pNewObject;
    }
    else
    {
        for (UInt32 iChild = 0, iIndex = 0; iIndex < apStream->GetObjectCount(); iIndex++)
        {
            NiObject* pObject = apStream->GetObjectAt(iIndex);
            if (pObject && (pObject->IsNode() || pObject->IsGeometry()))
            {
                if (!spObject3D)
                    spObject3D = new NiNode(0);
                spObject3D->SetAt(iChild++, (NiAVObject*)pObject);
                bLoaded = true;
            }
        }
        if (!bLoaded)
            return;
    }
    RemoveEditorMarkers(spObject3D);
    char pmessage[0x104];
    strcpy(pmessage, "BASE ");
    strcat(pmessage, apFilename);
    spObject3D->SetName(pmessage);
    bool bshowWarning = MessageHandler::QDisableWarningMessageBox();
    MessageHandler::SetDisableWarningMessageBox(1);
    bool bDetached = false;
    NiProperty* pprop = spObject3D->GetProperty(NiProperty::ZBUFFER);
    if (pprop && ((NiZBufferProperty*)pprop)->IsEqualFast(*NiZBufferProperty::GetDefault()))
    {
        spObject3D->RemoveProperty(9);
        bDetached = true;
    }
    pprop = spObject3D->GetProperty(NiProperty::VERTEX_COLOR);
    if (pprop && ((NiVertexColorProperty*)pprop)->IsEqualFast(*NiVertexColorProperty::GetDefault()))
    {
        spObject3D->RemoveProperty(7);
        bDetached = true;
    }
    if (bDetached)
    {
        if (apStream->m_BSStreamHeader.pAuthor[0])
            Warning("%s: Reexport '%s' to get rid of the ZBuffer and/or VertextColor property.", apStream->m_BSStreamHeader.pAuthor, apFilename);
        else
            Warning("Reexport '%s' to get rid of the ZBuffer and/or VertextColor property.", apFilename);
    }
    MessageHandler::SetDisableWarningMessageBox(bshowWarning);
    if (abPrepareObject)
        BSShaderManager::PrepareObject(spObject3D, 1, 0, 1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00434710 XB1.2.1 0x82154148 PC1.2 0x00434610 PC1.1 - PC1.0 - XB1.0 ?.
void ModelLoader::StandardizeModelPath(const char* apFileName, char* apStandardizedFileName)
{
    UInt32 ilength = strlen(apFileName);
    if (ilength > 3 && !_stricmp(apFileName + ilength - 3, "spt"))
    {
        strcpy(apStandardizedFileName, "Trees");
        strcat(apStandardizedFileName, apFileName);
    }
    else if (_strnicmp(apFileName, "Meshes\\", 7))
    {
        strcpy(apStandardizedFileName, "Meshes\\");
        strcat(apStandardizedFileName, apFileName);
    }
    else
        strcpy(apStandardizedFileName, apFileName);
}

// FUNCTION PC1.2.1 0x004349B0 XB1.2.1 0x8214CBD8 PC1.2 0x00434880 PC1.1 0x00432E90 PC1.0 0x00432F40 XB1.0 ?.
Model::~Model()
{
    SetDeviceThreadMode(3);
    spObject3D = 0;
    SetDeviceThreadMode(2);
    delete[] pFilename;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00434A70 XB1.2.1 ? PC1.2 0x00434940 PC1.1 0x00432F40 PC1.0 0x00432FF0 XB1.0 ?.
Model::Model(const char* apFilename, NiNode* apObject3D)
{
    char* pPath = (char*)FormHeap_Allocate(strlen(apFilename) + 1);
    pFilename = pPath;
    strcpy((char*)this->pFilename, apFilename);
    spObject3D = apObject3D;
    iRefCount = 0;
}

#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "Oblivion/AI/BaseProcess.h"
#include "TESShared/BSTexturePalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "SDK/FaceGen/FanControls.hpp"
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include "SDK/FaceGen/binaryFile.hpp"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "TESShared/FaceGen/BSFaceGenMorphData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include <stdexcept>
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include <xmmintrin.h>
#include "BSHavok/bhkCharacterController.h"
#include "TESShared/ModelLoader.h"
#include "Types.h"
#include "TESShared/FileIO/BSFile.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCLOT.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "TESShared/ActorValue.h"
#include "TESShared/TESDataHandler.h"
#include "Oblivion/Interface/DebugText.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/Sky/Clouds.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Tile.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <mbstring.h>
#include "TESShared/BSSimpleList.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkWorldObject.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/AI/Actor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include <vector>
#include "BSHavok/bhkWorld.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include "TESShared/TESAIForm.h"
#include "Oblivion/Interface/MenuConsole.h"
#include <string>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/TESScriptCompiler.h"
#include "RHI/D3DXMath.h"
#include "TESShared/TESObjectCELL.h"
#include "BSShader/BSRenderedTexture.h"
#include "TESShared/TESTopic.h"
#include "BSHavok/bhkShape.h"
#include "Oblivion/AI/MobileObject.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "BSShader/BSShaderProperty.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/TESLand.h"
#include "TESShared/GridCell.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/DistantLODLoader.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "TESShared/TESConnectedPoint.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESIcon.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/ExteriorCellLoader.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include <float.h>
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "BSHavok/bhkRigidBody.h"
#include "TESShared/TESLandTexture.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "TESShared/TESPathGrid.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "TESShared/TESWater.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "BSShared/BSWindModifier.h"
#include "BSHavok/bhkWindListener.h"
#include "TESShared/TESCombatStyle.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESHair.h"
#include "TESShared/TESEyes.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESWeather.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/BirthSigns.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/HighProcess.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "TESShared/Sky/Moon.h"
#include <hkvisualize/hkDebugDisplay.h>
#include <hkmath/linear/hkVector4.h>
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "BSHavok/bhkCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/TESQuestTarget.h"
#include "Oblivion/Misc/SeenData.h"
#include "TESShared/Sky/Precipitation.h"
#include "BSHavok/bhkBlendController.h"
#include "TESShared/BSString.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "TESShared/ExtraDataList.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "TESShared/NiTreeCtrl.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/CellMopp.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkRefObject.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "TESShared/TESLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDefaultAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMultiTargetTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKeyExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendAccumTransformInterpolator.h"
#include "TESShared/TESForm.h"
#include "BSShader/BSShaderAccumulator.h"
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/AI/Creature.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESSkill.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "TESShared/TeleportData.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "TESShared/Package.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/TESEnchantableForm.h"
#include "Oblivion/AI/LowProcess.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "xmmintrin.h"
#include "TESShared/Magic/MagicSystem.h"
#include <hkdynamics/entity/hkRigidBody.h>
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/FaderManager.h"
#include <hkvisualize/type/hkColor.h>
#include "TESShared/Havok/HitCaster.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/entity/hkEntity.h>
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Magic/SunDamageEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include "TESShared/Havok/TEShavokUtilities.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include "TESShared/TESWeightForm.h"
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include "Oblivion/Interface/Menu.h"
#include <hkbase/memory/hkMemory.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "TESShared/TESTexture.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include <locale>
#include <streambuf>
#include <fstream>
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/BSTaskManager.h"

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004353D0 XB1.2.1 0x8214FFC0 PC1.2 0x004352A0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedHead::Attach(TESObjectREFR* apRef, BipedAnim* apBipedAnim)
{
    TESNPC* pnpc = (TESNPC*)apRef->GetObjectReference();
    pnpc->AttachHead(apRef, apBipedAnim, spBipedNode, spSkinnedNode);
    if (pnpc->GetActorValue(ActorValue::VAMPIRISM))
    {
        pnpc->SetVampirismEffect((float)pnpc->GetActorValue(ActorValue::VAMPIRISM));
        if (((Actor*)apRef)->GetCurrentAIProcess())
            ((Actor*)apRef)->GetCurrentAIProcess()->Set3DUpdateFlag(1);
    }
    if (apRef != pPlayer)
    {
        SetReferenceIDOnScenegraph(spBipedNode, apRef->GetFormID());
        if (spSkinnedNode)
            SetReferenceIDOnScenegraph(spSkinnedNode, apRef->GetFormID());
    }
    if (spSkinnedNode)
        spSkinnedNode->UpdateNodeBound();
    if (spSkinnedNode)
        spSkinnedNode->pActor = (Actor*)apRef;
    if (spBipedNode)
        spBipedNode->pActor = (Actor*)apRef;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Creates the model and animation maps, the queued load maps, the distant attach queue and the background clone
// thread, and starts the thread.
// FUNCTION PC1.2.1 0x0043E950 XB1.2.1 0x82151D60 PC1.2 0x0043EBD0 PC1.1 0x00436EF0 PC1.0 0x00436F80 XB1.0 -.
ModelLoader::ModelLoader()
{
    pModelMap = new LockFreeCaseInsensitiveStringMap<Model*>(4, 0x3F1, 0xC);
    pKFModelMap = new LockFreeCaseInsensitiveStringMap<KFModel*>(4, 0x3F1, 0xC);
    pQueuedReferencesMap = new LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >(3, 0x25, 0xC);
    pQueuedAnimIdleMap = new LockFreeMap<AnimIdle*, NiPointer<QueuedAnimIdle> >(3, 0x25, 0xC);
    pQueuedHelmetMap = new LockFreeMap<TESObjectREFR*, NiPointer<QueuedHelmet> >(3, 0x25, 0xC);
    pAttachDistant3DTaskQueue = new LockFreeQueue<NiPointer<AttachDistant3DTask> >(3, 8);
    pBackgroundCloneThread = new BackgroundCloneThread(3);
    pBackgroundCloneThread->StartThread();
}
#else
// Creates the model and animation maps and the loader lock.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00436EF0 PC1.0 F0x00436F80 XB1.0 ?.
ModelLoader::ModelLoader() : kQueuedReferencesMap(0x3E9)
{
    pModelMap = new BSTCaseInsensitiveStringMap<Model*>(0x3F1, true);
    pKFModelMap = new BSTCaseInsensitiveStringMap<KFModel*>(0x3F1, true);
    pCurrentFile = 0;
    pCurrentTask = 0;
    pCurrentLoad = 0;
    pLock = new BSCriticalSection;
    pCurrentCloneTask = 0;
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Reports and frees the models still loaded, frees the unused animations (and reports the rest), then deletes the
// maps, the queue and the clone thread.
// FUNCTION PC1.2.1 0x0043EED0 XB1.2.1 0x82152030 PC1.2 0x0043F170 PC1.1 0x00435DD0 PC1.0 0x00435DD0 XB1.0 -.
ModelLoader::~ModelLoader()
{
    TESBoundObject::CleanUp();
    if (pModelMap->GetCount())
    {
        Warning("ModelLoader still has %d NIF files.\r\n", pModelMap->GetCount());
        LockFreeStringMap<Model*>::LockFreeStringMapIterator iterator;
        do
        {
            const char* pfileName = 0;
            Model* pmodel = 0;
            if (pModelMap->GetNext(iterator, pfileName, pmodel, true))
            {
                Warning("%3d - %s\r\n", pmodel->GetRefCount(), pfileName);
                delete pmodel;
            }
        } while (!(iterator.cFlags & 2));
    }
    LockFreeStringMap<KFModel*>::LockFreeStringMapIterator iterator2;
    do
    {
        const char* pfileName = 0;
        KFModel* pkfModel = 0;
        if (((LockFreeMap<char const*, Model*>*)pKFModelMap)->GetNext(
                (LockFreeMap<char const*, Model*>::LockFreeMapIterator&)iterator2, pfileName, (Model*&)pkfModel, true)
            && pkfModel
            && (!pkfModel->GetAnimGroup() || ((TESAnimGroup*)pkfModel->GetAnimGroup())->IsPowerAttack()))
        {
            pKFModelMap->RemoveAt(pfileName);
            delete pkfModel;
        }
    } while (!(iterator2.cFlags & 2));
    if (((LockFreeMap<char const*, Model*>*)pKFModelMap)->GetCount())
    {
        Warning("ModelLoader still has %d KF files.\r\n", ((LockFreeMap<char const*, Model*>*)pKFModelMap)->GetCount());
        LockFreeStringMap<KFModel*>::LockFreeStringMapIterator iterator;
        do
        {
            const char* pfileName = 0;
            KFModel* pkfModel = 0;
            if (((LockFreeMap<char const*, Model*>*)pKFModelMap)->GetNext(
                    (LockFreeMap<char const*, Model*>::LockFreeMapIterator&)iterator, pfileName, (Model*&)pkfModel, true))
            {
                Warning("%3d - %s\r\n", pkfModel->GetRefCount(), pfileName);
                delete pkfModel;
            }
        } while (!(iterator.cFlags & 2));
    }
    delete pModelMap;
    delete pKFModelMap;
    delete pAttachDistant3DTaskQueue;
    delete pQueuedHelmetMap;
    delete pQueuedAnimIdleMap;
    delete pQueuedReferencesMap;
    delete pBackgroundCloneThread;
}
#else
// Reports and frees the models still loaded, frees the unused animations (and reports the rest), deletes the maps,
// drops every queued file and the load in flight, and stops the clone tasks.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00435DD0 PC1.0 F0x00435DD0 XB1.0 ?.
ModelLoader::~ModelLoader()
{
    bool bSavedWarnings = MessageHandler::QDisableWarningMessageBox();
    MessageHandler::SetDisableWarningMessageBox(true);
    const char* pfileName;
    Model* pmodel;
    KFModel* pkfModel;
    NiTMapIterator pos;
    if (pModelMap->GetCount())
    {
        Warning("ModelLoader still has %d NIF files.\r\n", pModelMap->GetCount());
        pos = pModelMap->GetFirstPos();
        while (pos)
        {
            pModelMap->GetNext(pos, pfileName, pmodel);
            if (pmodel)
            {
                Warning("  %d - %s\r\n", pmodel->GetRefCount(), pfileName);
                delete pmodel;
            }
            else
                Warning("  NULL entry");
        }
        pModelMap->RemoveAll();
    }
    NiTMapIterator kKFPos = pKFModelMap->GetFirstPos();
    while (kKFPos)
    {
        pKFModelMap->GetNext(kKFPos, pfileName, pkfModel);
        if (pkfModel && (!pkfModel->GetAnimGroup() || ((TESAnimGroup*)pkfModel->GetAnimGroup())->IsPowerAttack()))
        {
            delete pkfModel;
            pKFModelMap->RemoveAt(pfileName);
        }
    }
    if (pKFModelMap->GetCount())
    {
        Warning("ModelLoader still has %d KF files.\r\n", pKFModelMap->GetCount());
        pos = pKFModelMap->GetFirstPos();
        while (pos)
        {
            pKFModelMap->GetNext(pos, pfileName, pkfModel);
            if (pkfModel)
            {
                Warning("  %d - %s\r\n", pkfModel->GetRefCount(), pfileName);
                delete pkfModel;
            }
            else
                Warning("  NULL entry");
        }
        pKFModelMap->RemoveAll();
    }
    delete pModelMap;
    delete pKFModelMap;
    NiTListIterator kPos = kQueuedFiles.GetHeadPos();
    while (kPos)
    {
        QUEUED_FILE* pFile = kQueuedFiles.GetNext(kPos);
        RemoveQueuedFile(pFile, 0);
        FreeQueuedFileData(pFile);
        delete pFile;
    }
    pCurrentFile = 0;
    if (pCurrentTask)
    {
        pCurrentTask->WaitAndComplete();
        delete pCurrentTask;
    }
    pCurrentTask = 0;
    pCurrentLoad = 0;
    delete pLock;
    kQueuedFiles.RemoveAll();
    kQueuedReferencesMap.RemoveAll();
    DeleteCloneTasks();
    MessageHandler::SetDisableWarningMessageBox(bSavedWarnings);
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00438060 XB1.2.1 0x821531B0 PC1.2 0x00437E00 PC1.1 - PC1.0 - XB1.0 -.
void ModelLoader::QueueReference(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority)
{
    if (pSaveLoadGame->GetLoading() && !pSaveLoadGame->GetAllowChanges())
        return;
    if (apRef->IsMarker() && apRef->GetObjectReference()->GetFormType() != LIGH_ID)
        return;
    if (apRef->GetObjectReference()->GetFormType() == SOUN_ID)
        return;
    if (apRef->IsActor() && ((Actor*)apRef)->GetCombatController())
        ((Actor*)apRef)->GetCombatController()->SetStrategy(CombatController::NONE);

    NiPointer<QueuedReference> spqueuedReference;
    if (pQueuedReferencesMap->GetAt(apRef, spqueuedReference))
    {
        IO_TASK_PRIORITY eoldPriority = (IO_TASK_PRIORITY)(UInt8)(spqueuedReference->Key >> 16);
        if (eoldPriority != aePriority)
            spqueuedReference->Requeue(aePriority);
        return;
    }

    QueuedReference* pTask;
    if (apRef == (TESObjectREFR*)pPlayer)
        pTask = new QueuedPlayer((IO_TASK_PRIORITY)aePriority);
    else
    {
        switch (apRef->GetObjectReference()->GetFormType())
        {
        case TREE_ID: pTask = new QueuedTree(apRef, (IO_TASK_PRIORITY)aePriority); break;
        case NPC__ID: pTask = new QueuedCharacter(apRef, (IO_TASK_PRIORITY)aePriority); break;
        case CREA_ID: pTask = new QueuedCreature(apRef, (IO_TASK_PRIORITY)aePriority); break;
        default: pTask = new QueuedReference(apRef, (IO_TASK_PRIORITY)aePriority); break;
        }
    }
    spqueuedReference = pTask;
    if (pQueuedReferencesMap->SetAt(apRef, spqueuedReference, false))
        spqueuedReference->QueueMe();
    else
        spqueuedReference = 0;
}
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043BDA0 XB1.2.1 0x82154B58 PC1.2 0x0043BCA0 PC1.1 - PC1.0 - XB1.0 ?.
void ModelLoader::QueueKFList(BSSimpleList<const char*>* apKFList, IO_TASK_PRIORITY aePriority, QueuedFile* apParent, const char* apBasePath)
{
    char pfullName[MAX_PATH];
    BSSimpleList<const char*>* pfileList = apKFList;
    while (pfileList)
    {
        const char* pfileName = pfileList->m_item;
        if (pfileName)
        {
            const char* pfileNameCopy = pfileName;
            if (apBasePath)
            {
                strcpy(pfullName, apBasePath);
                strcat(pfullName, pfileName);
                pfileNameCopy = pfullName;
            }
            QueueKF(pfileNameCopy, aePriority, apParent);
            delete pfileName;
            pfileList->RemoveHead();
        }
        else
            pfileList = pfileList->m_pkNext;
    }
}

// Returns the list.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00435830 XB1.2.1 0x82155078 PC1.2 0x00435700 PC1.1 0x00433AF0 PC1.0 0x00433BC0 XB1.0 ?.
BSSimpleList<const char*>* ModelLoader::BuildKFFileList(const char* apBaseFilename, bool abUnused)
{
    char searchName[MAX_PATH];
    if (pIdleManager && pIdleManager->GetRootFilenameList(apBaseFilename))
    {
        BSSimpleList<const char*>* pbaseList = pIdleManager->GetRootFilenameList(apBaseFilename);
        BSSimpleList<const char*>* plist = new BSSimpleList<const char*>;
        for (; pbaseList; pbaseList = pbaseList->m_pkNext)
        {
            const char* pfilename = pbaseList->m_item;
            char* ptmpFilename = (char*)FormHeap_Allocate(strlen(pfilename) + 1);
            strcpy(ptmpFilename, pfilename);
            plist->AddHead(ptmpFilename);
        }
        return plist;
    }
    strcpy(searchName, XENON_DATA_ROOT "Data\\Meshes\\");
    strcat(searchName, apBaseFilename);
    char* pslash = strrchr(searchName, '\\');
    if (!pslash)
        return 0;
    strcpy(pslash, "\\*.KF");
    return FileFinder::BuildFileList(searchName, apBaseFilename, 1, 0);
}

// FUNCTION PC1.2.1 0x00436800 XB1.2.1 ? PC1.2 0x00436590 PC1.1 - PC1.0 - XB1.0 ?.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E620 XB1.2.1 ? PC1.2 F0x0043E8A0 PC1.1 - PC1.0 - XB1.0 ?.
const char* LockFreeCaseInsensitiveStringMap<KFModel*>::CopyKey(const char* apKey)
{
    return reinterpret_cast<LockFreeCaseInsensitiveStringMap<Model*>*>(this)->LockFreeCaseInsensitiveStringMap<Model*>::CopyKey(apKey);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E340 XB1.2.1 ? PC1.2 F0x0043E480 PC1.1 - PC1.0 - XB1.0 ?.
const char* LockFreeStringMap<KFModel*>::CopyKey(const char* apKey)
{
    return reinterpret_cast<LockFreeStringMap<Model*>*>(this)->LockFreeStringMap<Model*>::CopyKey(apKey);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E680 XB1.2.1 ? PC1.2 F0x0043E900 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeCaseInsensitiveStringMap<KFModel*>::GetAt(const char* apKey, KFModel*& aData)
{
    return reinterpret_cast<LockFreeCaseInsensitiveStringMap<Model*>*>(this)->LockFreeCaseInsensitiveStringMap<Model*>::GetAt(apKey, reinterpret_cast<Model*&>(aData));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E720 XB1.2.1 ? PC1.2 F0x0043EA60 PC1.1 - PC1.0 - XB1.0 ?.
unsigned int LockFreeCaseInsensitiveStringMap<KFModel*>::GetBucketForKey(const char* apKey)
{
    return reinterpret_cast<LockFreeCaseInsensitiveStringMap<Model*>*>(this)->LockFreeCaseInsensitiveStringMap<Model*>::GetBucketForKey(apKey);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E300 XB1.2.1 ? PC1.2 F0x0043E440 PC1.1 - PC1.0 - XB1.0 ?.
unsigned int LockFreeStringMap<KFModel*>::GetBucketForKey(const char* apKey)
{
    return reinterpret_cast<LockFreeStringMap<Model*>*>(this)->LockFreeStringMap<Model*>::GetBucketForKey(apKey);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E390 XB1.2.1 ? PC1.2 F0x0043E3F0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeStringMap<KFModel*>::IsKeyEqual(const char* apKey1, const char* apKey2)
{
    return reinterpret_cast<LockFreeStringMap<Model*>*>(this)->LockFreeStringMap<Model*>::IsKeyEqual(apKey1, apKey2);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E2B0 XB1.2.1 ? PC1.2 F0x0043E4D0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeStringMap<KFModel*>::IsKeyGreaterOrEqual(const char* apKey1, const char* apKey2)
{
    return reinterpret_cast<LockFreeStringMap<Model*>*>(this)->LockFreeStringMap<Model*>::IsKeyGreaterOrEqual(apKey1, apKey2);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E820 XB1.2.1 ? PC1.2 F0x0043EAA0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeCaseInsensitiveStringMap<KFModel*>::RemoveAt(const char* apKey)
{
    return reinterpret_cast<LockFreeCaseInsensitiveStringMap<Model*>*>(this)->LockFreeCaseInsensitiveStringMap<Model*>::RemoveAt(apKey);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E760 XB1.2.1 ? PC1.2 F0x0043E9A0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeCaseInsensitiveStringMap<KFModel*>::SetAt(const char* apKey, KFModel* aData, bool abReplaceExisting)
{
    return reinterpret_cast<LockFreeCaseInsensitiveStringMap<Model*>*>(this)->LockFreeCaseInsensitiveStringMap<Model*>::SetAt(apKey, reinterpret_cast<Model*>(aData), abReplaceExisting);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438DB0 XB1.2.1 0x82627998 PC1.2 F0x004BCE80 PC1.1 F0x0061B8B0 PC1.0 F0x0061BB20 XB1.0 ?.
template <class T>
UInt32 LockFreeQueue<T>::GetCount()
{
    return iCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00437600 XB1.2.1 0x8214EE70 PC1.2 0x00437390 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedTreeBillboard::CreateBillboard()
{
    NiNode* pNode = pBillboardData->pTree->BuildDistant3D(1);
    if (pNode)
    {
        DistantLODShaderProperty::DistantLODParam param;
        TREE_BILLBOARD_DATA* pData = pBillboardData;
        param.iBaseObjectID = pData->pTree->GetFormID();
        param.p3DData = pNode;
        param.pcGeomFilename = 0;
        DistantLODShaderProperty::AddDistantLOD(pData->iCellChunk, pData->iCellKey, pData->pInstancedNode, &param, pData->pLocArray, pData->pColorArray, (UInt16)pData->iArraySize);
        if (param.p3DData)
            delete param.p3DData;
        NiNode* pRoot = GridDistantArray::spDistant3DNode;
        pRoot->Update(0.0f, true);
        pRoot->UpdateProperties();
    }
}

// FUNCTION PC1.2.1 0x00437590 XB1.2.1 0x8214EDA8 PC1.2 0x00437320 PC1.1 - PC1.0 - XB1.0 ?.
QueuedTreeBillboard::~QueuedTreeBillboard()
{
    delete pBillboardData;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00434690 XB1.2.1 0x8214EE60 PC1.2 0x004345B0 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedTreeBillboard::PostProcess()
{
    CreateBillboard();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043AD60 XB1.2.1 0x8214EE20 PC1.2 0x0043AC60 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedTreeBillboard::Finish()
{
    if (pFileEntry)
        spTexturePalette->SetTexture(pFileEntry, spTexture);
    else if (pFileName)
        spTexturePalette->SetTexture(pFileName, spTexture);
    CheckFinished();
    AddToPostProcessQueue();
}

// FUNCTION PC1.2.1 0x00439860 XB1.2.1 0x8214ED48 PC1.2 0x004396E0 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x004392A0 XB1.2.1 0x8214D358 PC1.2 0x00439120 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x00439390 XB1.2.1 0x8214DDE0 PC1.2 0x00439210 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x00437110 XB1.2.1 0x8214DE40 PC1.2 0x00436EA0 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x00434EA0 XB1.2.1 0x8214DF60 PC1.2 0x00434D70 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedTexture::Run()
{
    if (pFileEntry)
        spTexture = spTexturePalette->GetTexture(pFileEntry, 0);
    else if (pFileName)
        spTexture = spTexturePalette->GetTexture(pFileName, 0);
    if (spTexture)
        return;
    if (GetFileName())
    {
        spTexture = NiSourceTexture::Create(pFileName, NiSourceTexture::ms_kDefaultPrefs, true);
        return;
    }
    if (pFileEntry)
    {
        ArchiveFile* pFile = ArchiveManager::GetFileByFileEntry(ARCHIVE_TYPE_INDEX_TEXTURES, pFileEntry, 0xFFFFFFFF, 0);
        if (pFile)
        {
            // The file is read as the persistent renderer data of the texture.
            (spTexture = NiSourceTexture::Create((NiPersistentSrcTextureRendererData*)pFile, NiSourceTexture::ms_kDefaultPrefs, true));
            return;
        }
    }
    if (pFileEntry)
        Warning("Could not get file for texture with file entry offset %i and size %i.", pFileEntry->Offset(),
            pFileEntry->Size());
    else if (pFileName)
        Warning("Could not get file for texture %s.", pFileName);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00434F90 XB1.2.1 ? PC1.2 0x00434E60 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedTexture::Finish()
{
    if (pFileEntry)
        spTexturePalette->SetTexture(pFileEntry, spTexture);
    else if (pFileName)
        spTexturePalette->SetTexture(pFileName, spTexture);
    CheckFinished();
}

// Queues the load of a texture, or hands back a loaded one to its parent.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043B0D0 XB1.2.1 0x82152550 PC1.2 0x0043AFD0 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelLoader::QueueTexture(const char* apTextureFileName, IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
{
    NiPointer<NiTexture> sptexture(spTexturePalette->GetTexture(apTextureFileName, NULL));
    if (sptexture)
    {
        if (apParent)
        {
            NiPointer<QueuedTexture> spTask(new QueuedTexture(sptexture, aePriority));
            spTask->SetParent(apParent);
            spTask->CheckFinished();
            return true;
        }
        return false;
    }
    NiPointer<QueuedTexture> spTask(new QueuedTexture(apTextureFileName, aePriority));
    spTask->SetParent(apParent);
    spTask->QueueMe();
    return true;
}

#ifdef XENON
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821526F8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool ModelLoader::QueueTexture(BSFileEntry* apEntry, IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
{
    NiPointer<NiTexture> sptexture(spTexturePalette->GetTexture(apEntry, NULL));
    if (sptexture)
    {
        if (apParent)
        {
            NiPointer<QueuedTexture> spTask(new QueuedTexture(sptexture, aePriority));
            spTask->SetParent(apParent);
            spTask->CheckFinished();
            return true;
        }
        return false;
    }
    NiPointer<QueuedTexture> spTask(new QueuedTexture(apEntry, aePriority));
    spTask->SetParent(apParent);
    spTask->QueueMe();
    return true;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
UInt8 QueuedTexture::GetFileIndex()
{
    return 0;
}

typedef LockFreeQueue<NiPointer<IOTask> > IOTaskQueue;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Node> inline bool QueueCompareExchange(Node* volatile* location,
    Node* desired, Node* expected)
{
#ifdef VIBLIVION
    return InterlockedCompareExchangePointer((void* volatile*)location, desired, expected) == expected;
#else
    bool result = InterlockedCompareExchange((volatile LONG*)location,
        (LONG)(uintptr_t)desired, (LONG)(uintptr_t)expected) == (LONG)(uintptr_t)expected;
    return result;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00436710 XB1.2.1 0x82159C68 PC1.2 0x004364A0 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
void LockFreeQueue<T>::LockFreeQueueInterface::Push(T* apItem)
{
    LockFreeQueueNode* volatile pTail = 0;
    LockFreeQueueNode* pNode = new LockFreeQueueNode;
    pNode->Data = *apItem;
    for (;;)
    {
        pTail = pQueue->pTail;
        *ppHazardHead = pTail;
        if (pTail != pQueue->pTail)
            continue;
        LockFreeQueueNode* pNext = pTail->pNext;
        if (pTail != pQueue->pTail)
            continue;
        LockFreeQueueNode* pCurrentTail = pTail;
        if (pNext)
        {
            QueueCompareExchange(&pQueue->pTail, pNext, pCurrentTail);
            continue;
        }
#ifdef VIBLIVION
        if (InterlockedCompareExchangePointer((void* volatile*)&pCurrentTail->pNext, pNode, 0) != 0)
#else
        if (InterlockedCompareExchange((volatile LONG*)&pCurrentTail->pNext, (LONG)(uintptr_t)pNode, 0) != 0)
#endif
            continue;
        pQueue->IncrementCount();
        QueueCompareExchange(&pQueue->pTail, pNode, pTail);
        *ppHazardHead = 0;
        return;
    }
}

// FUNCTION PC1.2.1 0x0043EB30 XB1.2.1 ? PC1.2 0x0043EDD0 PC1.1 F0x00546000 PC1.0 F0x00472300 XB1.0 ?.
template FR2MatrixVTC<float>::FR2MatrixVTC();

// Name src: EXE.
// FUNCTION PC1.2.1 0x00439050 XB1.2.1 0x826A6710 PC1.2 0x00438ED0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifndef VIBLIVION
template std::vector<float, FaceGenAlloc<float> >::iterator std::vector<float, FaceGenAlloc<float> >::erase(std::vector<float, FaceGenAlloc<float> >::iterator, std::vector<float, FaceGenAlloc<float> >::iterator);
#endif

extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fPotionT3RetMagMult;
extern SettingT<GameSettingCollection> fPotionT3AleMagMult;
extern SettingT<GameSettingCollection> fPotionT3CalMagMult;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fSneakBootWeightMult;
extern SettingT<GameSettingCollection> fSneakBootWeightBase;
extern SettingT<GameSettingCollection> fSneakTargetInCombatBonus;
extern SettingT<GameSettingCollection> fSneakRunningMult;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fSneakSkillMult;
extern SettingT<GameSettingCollection> fSneakTargetAttackBonus;
extern SettingT<GameSettingCollection> fSneakSwimmingLightMult;
extern SettingT<GameSettingCollection> fSneakSleepBonus;
extern SettingT<GameSettingCollection> fSneakBaseValue;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bFileSkipIconChecks;
extern SettingT<INISettingCollection> bFileShowIcons;
extern SettingT<INISettingCollection> bFileShowTextures;
extern SettingT<GameSettingCollection> fDebrisMinExtent;
extern SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed;
extern SettingT<INISettingCollection> iHavokUpdateType;
extern SettingT<INISettingCollection> bAddBipedWhenKeyframed;
extern SettingT<INISettingCollection> iMaxPicks;
extern SettingT<INISettingCollection> fChaseDeltaMult;
extern SettingT<INISettingCollection> iEntityBatchRemoveRate;
extern SettingT<INISettingCollection> fHavokMoveLimitMass;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> iInteriorBufferSize;
extern SettingT<INISettingCollection> iExteriorBufferSize;
extern SettingT<INISettingCollection> sSurfaceTexture;
extern SettingT<GameSettingCollection> sPlural;
extern SettingT<GameSettingCollection> sRemoveItemfromInventory;
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
extern SettingT<GameSettingCollection> fPotionT1MagMult;
extern SettingT<GameSettingCollection> fPotionT1RetMagMult;
extern SettingT<GameSettingCollection> fPotionT1RetDurMult;
extern SettingT<GameSettingCollection> fPotionT1CalMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleDurMult;
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fMagicDurMagBaseCostMult;
extern SettingT<GameSettingCollection> fWeatherTransMax;
extern SettingT<GameSettingCollection> fWeatherTransMin;
extern SettingT<GameSettingCollection> fWeatherTransAccel;

class GameSettingCollection;
extern SettingT<GameSettingCollection> fImpactShaderMaxDistance;
extern SettingT<GameSettingCollection> fImpactShaderMinMagnitude;
extern SettingT<GameSettingCollection> fImpactShaderMaxMagnitude;

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00435600 XB1.2.1 ? PC1.2 0x004354D0 PC1.1 0x00436360 PC1.0 0x00436360 XB1.0 -.
void ModelLoader::DisplayBackgroundLoadDebugText(SInt32 aiFontHeight, SInt32* aiLeftHeight, SInt32* aiRightHeight, bool abShowList)
{
    char acBuf[1000];
    SInt32 iY = *aiRightHeight;
    SInt32 iDetailY = *aiLeftHeight;
    sprintf(acBuf, "Queued IO Task Count: %d", pIOManager->GetCount());
    Interface::Print(acBuf, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, 0xFFFFFFFF);
    iY += aiFontHeight;
    sprintf(acBuf, "Queued Reference Count: %d", pQueuedReferencesMap->GetCount());
    Interface::Print(acBuf, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, 0xFFFFFFFF);
    iY += aiFontHeight;
    sprintf(acBuf, "Total BSTask Count: %d", iTotalBSTaskCount);
    Interface::Print(acBuf, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, 0xFFFFFFFF);
    iY += aiFontHeight;
    if (abShowList)
    {
        iDetailY = iDetailY + aiFontHeight + aiFontHeight * 4;
        UInt32 i = 0;
        SInt32 iStep = (SInt32)(aiFontHeight * -1.5);
        for (; i < 6; i++)
        {
            sprintf(acBuf, "Priority %i - Textures: %3i Meshes: %3i Misc: %3i", i, pIOManager->GetBucketCount(i * 3), pIOManager->GetBucketCount(i * 3 + 1), pIOManager->GetBucketCount(i * 3 + 2));
            Interface::Print(acBuf, (float)iDebugTextLeftRightOffset.uValue.i, (float)iDetailY, 1, 0xFFFFFFFF);
            iDetailY -= iStep;
        }
    }
    *aiLeftHeight = iDetailY;
    *aiRightHeight = iY;
}
#else
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00436360 PC1.0 F0x00436360 XB1.0 ?.
void ModelLoader::DisplayBackgroundLoadDebugText(SInt32 aiFontHeight, SInt32* aiLeftHeight, SInt32* aiRightHeight, bool abShowList)
{
    char acBuf[400];
    SInt32 iDetailY = *aiLeftHeight;
    SInt32 iY = *aiRightHeight;
    sprintf(acBuf, "Queued Count: %d", kCloneTasks.GetSize() + kQueuedFiles.GetSize());
    Interface::Print(acBuf, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, 0xFFFFFFFF);
    iY += aiFontHeight;
    sprintf(acBuf, "Sleep Milliseconds: %d", uiSleepMilliseconds);
    Interface::Print(acBuf, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, 0xFFFFFFFF);
    iY += aiFontHeight;
    sprintf(acBuf, "Count Mult: %0.2f", fCountMult);
    Interface::Print(acBuf, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, 0xFFFFFFFF);
    iY += aiFontHeight;
    sprintf(acBuf, "FPS Mult: %0.2f", fFPSMult);
    Interface::Print(acBuf, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, 0xFFFFFFFF);
    iY += aiFontHeight;
    if (abShowList)
    {
        NiTListIterator kPos;
        for (kPos = kQueuedFiles.GetHeadPos(); kPos; kPos = kQueuedFiles.GetNextPos(kPos))
        {
            QUEUED_FILE* pFile = kQueuedFiles.Get(kPos);
            if (pFile->bCancelled)
                continue;
            if (pFile->pOwnerRef)
                sprintf(acBuf, "%d/%.0f \"%s\" (%08x) ---> %s", pFile->ucPriority, pFile->fQueuedTime,
                    pFile->pOwnerRef->GetFullName(), pFile->pOwnerRef->GetFormID(), pFile->acFileName);
            else
                sprintf(acBuf, "%d/%.0f %s", pFile->ucPriority, pFile->fQueuedTime, pFile->acFileName);
            Interface::Print(acBuf, (float)iDebugTextLeftRightOffset.uValue.i, (float)iDetailY, 1, 0xFFFFFFFF);
            iDetailY += aiFontHeight;
            if (iDetailY > Renderer::GetScreenHeight() - 10)
                break;
        }
        for (kPos = kFaceGenQueue.GetHeadPos(); kPos; kPos = kFaceGenQueue.GetNextPos(kPos))
        {
            QueueNode* pNode = kFaceGenQueue.Get(kPos);
            if (!pNode->pRef)
                continue;
            sprintf(acBuf, "\"%s\" (%08x) ---> %d/%s/%s/%s/%s", pNode->pRef->GetFullName(), pNode->pRef->GetFormID(),
                pNode->ucPriority, pNode->pRef->m_spData3D ? "3D" : "X", pNode->bDone ? "Done" : "X",
                pNode->bAttached ? "Attached" : "X", pNode->bDelete ? "Delete" : "X");
            Interface::Print(acBuf, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, 0xFFFFFFFF);
            iY += aiFontHeight;
            if (iY > Renderer::GetScreenHeight() - 10)
                break;
        }
        static NiTPointerList<QueueNode*> kUnusedQueue;
    }
    *aiLeftHeight = iDetailY;
    *aiRightHeight = iY;
}
#endif

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00439140 XB1.2.1 ? PC1.2 0x00438FC0 PC1.1 0x00434A20 PC1.0 0x00434AB0 XB1.0 ?.
KFModel::KFModel(const char* apFilename, BSStream* apStream)
    : spSequence(0), spAnimGroup(0), iRefCount(0)
{
    spAnimGroup = 0;
    pfilename = ((char*)FormHeap_Allocate(strlen(apFilename) + 1));
    strcpy((char*)pfilename, apFilename);
    spSequence = NiControllerSequence::CreateSequenceFromFile(*apStream, 0);
    if (spSequence)
        InitSequence(apFilename);
    else
        Warning("Could not create ControllerManager Sequence for \"%s\".\r\n", pfilename);
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00434820 PC1.0 0x004348B0 XB1.0 ?.
KFModel::KFModel(const char* apFilename)
    : spSequence(0), spAnimGroup(0), iRefCount(0)
{
    spAnimGroup = 0;
    spSequence = 0;
    char acPath[260];
    if (_strnicmp(apFilename, "Meshes\\", 7))
    {
        strcpy(acPath, "Meshes\\");
        strcat(acPath, apFilename);
    }
    else
        strcpy(acPath, apFilename);
    char* pName = (char*)FormHeap_Allocate(strlen(acPath) + 1);
    pfilename = pName;
    strcpy((char*)pfilename, acPath);
    StreamHandle kStream;
    if (kStream.Load(pfilename, 0))
    {
        spSequence = NiControllerSequence::CreateSequenceFromFile(*kStream.pStream, 0);
        InitSequence(apFilename);
    }
    if (!spSequence)
        Warning("Could not create ControllerManager Sequence for \"%s\".\r\n", pfilename);
}
#endif

// FUNCTION PC1.2.1 0x0043D6D0 XB1.2.1 0x82158E20 PC1.2 0x0043D830 PC1.1 0x00472290 PC1.0 0x004722E0 XB1.0 ?.

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043A940 XB1.2.1 0x8214B4D0 PC1.2 0x00432690 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
T LockFreeQueue<T>::LockFreeQueueInterface::Pop()
{
    LockFreeQueueNode* volatile phead = 0;
    LockFreeQueueNode* volatile pnext;
    T data;
    for (;;)
    {
        phead = pQueue->pHead;
        *ppHazardHead = phead;
        if (phead != pQueue->pHead)
            continue;
        LockFreeQueueNode* ptail = pQueue->pTail;
        pnext = phead->pNext;
        *ppHazardNext = pnext;
        if (phead != pQueue->pHead)
            continue;
        if (!pnext)
        {
            *ppHazardHead = 0;
            return T();
        }
        if (phead == ptail)
        {
            QueueCompareExchange(&pQueue->pTail, pnext, ptail);
            continue;
        }
        data = pnext->Data;
        if (!QueueCompareExchange(&pQueue->pHead, pnext, phead))
            continue;
        pQueue->DecrementCount();
        pnext->Data = 0;
        *ppHazardHead = 0;
        *ppHazardNext = 0;
        DeleteNode(phead);
        return data;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00438A20 XB1.2.1 0x822B7F30 PC1.2 0x00438810 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
void LockFreeQueue<T>::DecrementCount()
{
    InterlockedDecrement(&iCount);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043A5F0 XB1.2.1 0x82159BE0 PC1.2 0x0043A3E0 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
void LockFreeQueue<T>::Push(T aData)
{
    GetInterface()->Push(&aData);
}

// Folded across the queue types (identical code).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043C030 XB1.2.1 ? PC1.2 0x00432870 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
T LockFreeQueue<T>::Pop()
{
    return GetInterface()->Pop();
}

// Destroys every node and the thread interfaces; unless abShutdown, rebuilds an empty queue.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043D510 XB1.2.1 0x82157290 PC1.2 0x00433B50 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
void LockFreeQueue<T>::RemoveAll(bool abCalledByDestructor)
{
    ThreadSpecificInterfaceManager* pManager = (ThreadSpecificInterfaceManager*)pInterfaceManager;
    UInt32 imaxThreads = pManager->uiMaxThreads;
    if (pInterfaceManager)
    {
        pManager->~ThreadSpecificInterfaceManager();
        operator delete(pManager);
    }
    iCount = 0;
    while (pHead)
    {
        LockFreeQueueNode* pNext = pHead->pNext;
        pHead->Data = 0;
        LockFreeQueueNode* pNode = pHead;
        delete pNode;
        pHead = pNext;
    }
    if (!abCalledByDestructor)
    {
        LockFreeQueueNode* pNode = new LockFreeQueueNode;
        pHead = pNode;
        pTail = pNode;
        pInterfaceManager = new ThreadSpecificInterfaceManager(imaxThreads);
    }
}

template void IOTaskQueue::Push(NiPointer<IOTask> aData);
template NiPointer<IOTask> IOTaskQueue::Pop();
// FUNCTION PC1.2.1 - XB1.2.1 0x8214B338 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template void LockFreeQueue<NiPointer<IOTask> >::RemoveAll(bool abShutdown);
template void IOTaskQueue::DecrementCount();
template UInt32 IOTaskQueue::GetCount();

// Type location src: inferred.
struct RefCountHolder
{
    LONG* pCounted;  // Name src: inferred

    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00435AF0 XB1.2.1 ? PC1.2 0x004359C0 PC1.1 - PC1.0 - XB1.0 ?.
    void Release();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00435B10 XB1.2.1 0x821560B0 PC1.2 0x004359E0 PC1.1 - PC1.0 - XB1.0 ?.
    RefCountHolder* Set(LONG* apNew);
};

// Drops the count held at +0xC of the pointed object.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00435AF0 XB1.2.1 ? PC1.2 0x004359C0 PC1.1 - PC1.0 - XB1.0 ?.
void RefCountHolder::Release()
{
    if (pCounted)
        InterlockedDecrement(pCounted + 3);
}

// Replaces the counted object, whose count is at +0xC.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00435B10 XB1.2.1 0x821560B0 PC1.2 0x004359E0 PC1.1 - PC1.0 - XB1.0 ?.
RefCountHolder* RefCountHolder::Set(LONG* apNew)
{
    if (pCounted != apNew)
    {
        if (pCounted)
            InterlockedDecrement(pCounted + 3);
        pCounted = apNew;
        if (apNew)
            InterlockedIncrement(apNew + 3);
    }
    return this;
}

// FUNCTION PC1.2.1 0x0043ACE0 XB1.2.1 ? PC1.2 0x00552400 PC1.1 0x004721B0 PC1.0 0x00546310 XB1.0 ?.
void EmitFR2MatrixVTCDtor(FR2MatrixVTC<float>* p) { p->FR2MatrixVTC<float>::~FR2MatrixVTC(); }

// FUNCTION PC1.2.1 0x00435AB0 XB1.2.1 ? PC1.2 0x00435980 PC1.1 - PC1.0 - XB1.0 ?.
template NiPointer<Model>& NiPointer<Model>::operator=(Model*);

// Drops a reference on the counted block the object points to.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00435A90 XB1.2.1 ? PC1.2 0x00435960 PC1.1 - PC1.0 - XB1.0 ?.
void __fastcall ReleaseRefCounted(UInt8** apThis)
{
    UInt8* pBlock = *apThis;
    if (pBlock)
        InterlockedDecrement((volatile LONG*)(pBlock + 4));
}

// FUNCTION PC1.2.1 0x00435E70 XB1.2.1 ? PC1.2 0x00435C00 PC1.1 - PC1.0 - XB1.0 ?.
ThreadSpecificInterfaceManager::ThreadSpecificInterfaceManager(UInt32 auiMaxThreads)
{
    iCount = 0;
    uiMaxThreads = auiMaxThreads;
    pEntries = new ThreadSpecificInterface[auiMaxThreads];
    dwTlsIndex = TlsAlloc();
}


// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// FUNCTION PC1.2.1 0x004BDDC0 XB1.2.1 ? PC1.2 0x004347B0 PC1.1 0x00433FA0 PC1.0 0x00434070 XB1.0 ?.
// FUNCTION PC1.2.1 F0x004BDDC0 XB1.2.1 ? PC1.2 F0x004347B0 PC1.1 F0x00433FA0 PC1.0 F0x00434070 XB1.0 ?.

typedef LockFreeMap<char const *, Model * > ModelMap;
typedef ModelMap::HashListNode ModelMapNode;

// Pointer without the deletion mark.
typedef LockFreeMap<TESObjectREFR *, NiPointer<QueuedReference > > RefMap;
typedef RefMap::HashListNode RefMapNode;

// The reference-map destructor has the same body, but a different vtable.

#if !DECOMP_LTCG
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
LockFreeMap<TESObjectREFR*, NiPointer<QueuedHelmet> >::~LockFreeMap()
{
    RemoveAll(true);
    operator delete((void*)pBuckets);
    delete pReferencedNodes;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
LockFreeMap<AnimIdle*, NiPointer<QueuedAnimIdle> >::~LockFreeMap()
{
    RemoveAll(true);
    operator delete((void*)pBuckets);
    delete pReferencedNodes;
}
#endif

typedef LockFreeMap<__int64, NiPointer<BSTask<__int64 > > > TaskMap;
typedef TaskMap::HashListNode TaskMapNode;

// Positions ppPrev/pCur on the first node whose key is not below aKey, unlinking marked nodes on the way.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043A260 XB1.2.1 0x82156C30 PC1.2 0x0043A0E0 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelMap::LockFreeMapInterface::Find(UInt32 aiBucket, const char* aKey)
{
    MarkedPointer<HashListNode> UnmarkedCurrentTemp;
    MarkedPointer<HashListNode> UnmarkedCurrent;
    MarkedPointer<HashListNode> UnmarkedNext;
    MarkedPointer<HashListNode>* volatile pBucket = &pOwner->pBuckets[aiBucket];
    for (;;)
    {
        do
        {
            pPrev = pBucket;
            Current = *pPrev;
            *pReferencedNodes[1] = Current.GetPointer();
            UnmarkedCurrentTemp.pPointer = Current.GetPointer();
            UnmarkedCurrentTemp.SetMark(false);
        } while (*pPrev != UnmarkedCurrentTemp);
        for (;;)
        {
            if (!Current.GetPointer())
                return false;
            Next = Current.GetPointer()->pNext;
            *pReferencedNodes[0] = Next.GetPointer();
            if (Next != Current.GetPointer()->pNext)
                break;
            const char* key = Current.GetPointer()->Key;
            UnmarkedCurrent.pPointer = Current.GetPointer();
            UnmarkedCurrent.SetMark(false);
            if (*pPrev != UnmarkedCurrent)
                break;
            if (!Next.GetMark())
            {
                if (pOwner->IsKeyGreaterOrEqual(key, aKey))
                    return pOwner->IsKeyEqual(key, aKey);
                pPrev = &Current.GetPointer()->pNext;
                *pReferencedNodes[2] = Current.GetPointer();
            }
            else
            {
                UnmarkedNext.pPointer = Next.GetPointer();
                UnmarkedNext.SetMark(false);
                if (!CompareAndSwapPtrEx((void* volatile*)pPrev, (void*)(intptr_t)UnmarkedNext, (void*)(intptr_t)UnmarkedCurrent))
                    break;
                DeleteNode(Current.GetPointer());
            }
            Current = Next;
            *pReferencedNodes[1] = Next.GetPointer();
        }
    }
}

// Frees the parked nodes that no thread currently protects with a hazard cell.
// Shared by every map whose nodes keep the deleted-list link at +4.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00435FE0 XB1.2.1 0x821578E0 PC1.2 0x00435D70 PC1.1 - PC1.0 - XB1.0 ?.
void ModelMap::LockFreeMapInterface::ScanForDeletedNodes()
{
    UInt32 ireferencedNodeCount = pOwner->GetMaxThreads() * 3;
    HashListNode** ppSnapshot = new HashListNode*[ireferencedNodeCount];
    memcpy(ppSnapshot, pOwner->pReferencedNodes, ireferencedNodeCount * sizeof(HashListNode*));
    HashListNode* pKept = 0;
    UInt32 inewDeleteCount = 0;
    while (pDeleteHead)
    {
        HashListNode* pNode = pDeleteHead;
        pDeleteHead = (HashListNode*)pNode->Data;
        bool bKeep = false;
        for (UInt32 i = 0; i < ireferencedNodeCount; i++)
        {
            if (pNode == ppSnapshot[i])
            {
                pNode->Data = (Model*)pKept;
                inewDeleteCount++;
                pKept = pNode;
                bKeep = true;
                break;
            }
        }
        if (!bKeep)
        {
            const char* pKey = pNode->Key;
            pNode->Data = 0;
            pOwner->DeleteKey(pKey);
            operator delete(pNode);
        }
    }
    operator delete(ppSnapshot);
    pDeleteHead = pKept;
    iDeleteCount = inewDeleteCount;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0043A780 XB1.2.1 ? PC1.2 0x0043A680 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelMap::LockFreeMapInterface::GetAt(UInt32 aiBucket, const char* aKey, Model*& arData)
{
    bool bResult = Find(aiBucket, aKey);
    if (bResult)
    {
        arData = Current.GetPointer()->Data;
        if (Current.GetPointer()->GetMark())
            bResult = false;
    }
    ClearReferencedNodes();
    return bResult;
}

// Like RemoveAt, but finds the node by its value; the count is left alone.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0043A680 XB1.2.1 0x822B8358 PC1.2 0x0043A580 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelMap::LockFreeMapInterface::Remove(UInt32 aiBucket, Model* const& arData)
{
    bool bResult;
    for (;;)
    {
        if (!FindValue(aiBucket, arData))
        {
            bResult = false;
            break;
        }
        MarkedPointer<HashListNode> UnmarkedNext(Next.GetPointer());
        UnmarkedNext.SetMark(false);
        MarkedPointer<HashListNode> MarkedNext(Next.GetPointer());
        MarkedNext.SetMark(true);
        if (!CompareAndSwapPtrEx((void* volatile*)&Current.GetPointer()->pNext, (void*)(intptr_t)MarkedNext, (void*)(intptr_t)UnmarkedNext))
            continue;
        MarkedPointer<HashListNode> UnmarkedCurrent(Current.GetPointer());
        UnmarkedCurrent.SetMark(false);
        if (CompareAndSwapPtrEx((void* volatile*)pPrev, (void*)(intptr_t)UnmarkedNext, (void*)(intptr_t)UnmarkedCurrent))
            DeleteNode(Current.GetPointer());
        else
            FindValue(aiBucket, arData);
        bResult = true;
        break;
    }
    ClearReferencedNodes();
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043C580 XB1.2.1 0x82159770 PC1.2 0x0043C5B0 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelMap::GetAt(const char* aKey, Model*& arData)
{
    LockFreeMapInterface* pInterface = GetInterface();
    return pInterface->GetAt(pInterface->pOwner->GetBucketForKey(aKey), aKey, arData);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043ACA0 XB1.2.1 0x822B7E80 PC1.2 0x0043AB90 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelMap::Remove(UInt32 aiBucket, Model* aValue)
{
    return GetInterface()->Remove(aiBucket, aValue);
}

// Loads the first live node of a bucket.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00435F10 XB1.2.1 0x82157A18 PC1.2 0x00435CA0 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelMap::LockFreeMapInterface::GetFirst(UInt32 aiBucket, const char*& arKey, Model*& arData)
{
    bool bresult;
    for (;;)
    {
        pPrev = &pOwner->pBuckets[aiBucket];
        Current = *pPrev;
        *pReferencedNodes[1] = Current.GetPointer();
        MarkedPointer<HashListNode> UnmarkedCurrentTemp;
        UnmarkedCurrentTemp.pPointer = Current.GetPointer();
        UnmarkedCurrentTemp.SetMark(false);
        if (*pPrev != UnmarkedCurrentTemp)
            continue;
        if (!Current.GetPointer())
        {
            bresult = false;
            break;
        }
        pOwner->DeleteKey(arKey);
        arKey = pOwner->CopyKey(Current.GetPointer()->Key);
        arData = Current.GetPointer()->Data;
        bresult = true;
        if (!Current.GetPointer()->GetMark())
            break;
    }
    ClearReferencedNodes();
    return bresult;
}

// Loads the first live node of a bucket.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00435D50 XB1.2.1 0x821573B0 PC1.2 0x00642A00 PC1.1 - PC1.0 - XB1.0 ?.
bool RefMap::LockFreeMapInterface::GetFirst(UInt32 aiBucket, TESObjectREFR*& arKey, NiPointer<QueuedReference>& arData)
{
    bool bresult;
    for (;;)
    {
        pPrev = &pOwner->pBuckets[aiBucket];
        Current = *pPrev;
        *pReferencedNodes[1] = Current.GetPointer();
        MarkedPointer<HashListNode> UnmarkedCurrentTemp;
        UnmarkedCurrentTemp.pPointer = Current.GetPointer();
        UnmarkedCurrentTemp.SetMark(false);
        if (*pPrev != UnmarkedCurrentTemp)
            continue;
        if (!Current.GetPointer())
        {
            bresult = false;
            break;
        }
        pOwner->DeleteKey(arKey);
        arKey = pOwner->CopyKey(Current.GetPointer()->Key);
        arData = Current.GetPointer()->Data;
        bresult = true;
        if (!Current.GetPointer()->GetMark())
            break;
    }
    ClearReferencedNodes();
    return bresult;
}

// Loads the first live node after arKey in the bucket.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0043A4E0 XB1.2.1 0x82157740 PC1.2 0x0043A2D0 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelMap::LockFreeMapInterface::GetNext(UInt32 aiBucket, const char*& arKey, Model*& arData)
{
    bool bresult;
    for (;;)
    {
        if (Find(aiBucket, arKey))
        {
            if (!Next.GetPointer())
            {
                bresult = false;
                break;
            }
            if (Next.GetPointer()->pNext.GetMark())
                continue;
            pOwner->DeleteKey(arKey);
            arKey = pOwner->CopyKey(Next.GetPointer()->Key);
            arData = Next.GetPointer()->Data;
            bresult = true;
            if (!Next.GetPointer()->pNext.GetMark())
                break;
            arData = 0;
        }
        else
        {
            if (!Current.GetPointer())
            {
                bresult = false;
                break;
            }
            if (Current.GetPointer()->pNext.GetMark())
                continue;
            pOwner->DeleteKey(arKey);
            arKey = pOwner->CopyKey(Current.GetPointer()->Key);
            arData = Current.GetPointer()->Data;
            bresult = true;
            if (!Current.GetPointer()->pNext.GetMark())
                break;
            arData = 0;
        }
    }
    ClearReferencedNodes();
    return bresult;
}

// Steps the iterator to the next node, moving on to later buckets when abNextBucket is set.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0043AB80 XB1.2.1 0x82157188 PC1.2 0x0043AA00 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelMap::GetNext(LockFreeMapIterator& arIterator, const char*& arKey, Model*& arData, bool abSwitchBuckets)
{
    bool bResult;
    if (arIterator.cFlags & 2)
        return false;
    do
    {
        if (!(arIterator.cFlags & 1))
        {
            bResult = GetInterface()->GetFirst(arIterator.iBucket, arIterator.LastKey, arData);
            arIterator.cFlags |= 1;
        }
        else
        {
            bResult = GetInterface()->GetNext(arIterator.iBucket, arIterator.LastKey, arData);
        }
        if (!bResult)
        {
            if (++arIterator.iBucket >= iNumBuckets)
            {
                arIterator.cFlags |= 2;
                break;
            }
            if (abSwitchBuckets == bResult)
                break;
            arIterator.cFlags &= ~1;
        }
    } while (!bResult);
    if (bResult)
        arKey = arIterator.LastKey;
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043C070 XB1.2.1 0x821567D8 PC1.2 0x0043BF30 PC1.1 - PC1.0 - XB1.0 ?.
bool RefMap::LockFreeMapInterface::Find(UInt32 aiBucket, TESObjectREFR* aKey)
{
    MarkedPointer<HashListNode> UnmarkedCurrentTemp;
    MarkedPointer<HashListNode> UnmarkedCurrent;
    MarkedPointer<HashListNode> UnmarkedNext;
    MarkedPointer<HashListNode>* pBucket = &pOwner->pBuckets[aiBucket];
    for (;;)
    {
        do
        {
            pPrev = pBucket;
            Current = *pPrev;
            *pReferencedNodes[1] = Current.GetPointer();
            UnmarkedCurrentTemp.pPointer = Current.GetPointer();
            UnmarkedCurrentTemp.SetMark(false);
        } while (*pPrev != UnmarkedCurrentTemp);
        for (;;)
        {
            if (!Current.GetPointer())
                return false;
            Next = Current.GetPointer()->pNext;
            *pReferencedNodes[0] = Next.GetPointer();
            if (Next != Current.GetPointer()->pNext)
                break;
            TESObjectREFR* key = Current.GetPointer()->Key;
            UnmarkedCurrent.pPointer = Current.GetPointer();
            UnmarkedCurrent.SetMark(false);
            if (*pPrev != UnmarkedCurrent)
                break;
            if (!Next.GetMark())
            {
                if (pOwner->IsKeyGreaterOrEqual(key, aKey))
                    return pOwner->IsKeyEqual(key, aKey);
                pPrev = &Current.GetPointer()->pNext;
                *pReferencedNodes[2] = Current.GetPointer();
            }
            else
            {
                UnmarkedNext.pPointer = Next.GetPointer();
                UnmarkedNext.SetMark(false);
                if (!CompareAndSwapPtrEx((void* volatile*)pPrev, (void*)(intptr_t)UnmarkedNext, (void*)(intptr_t)UnmarkedCurrent))
                    break;
                DeleteNode(Current.GetPointer());
            }
            Current = Next;
            *pReferencedNodes[1] = Next.GetPointer();
        }
    }
}

// Like Find, but matches the node holding the value.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043C220 XB1.2.1 0x821564C0 PC1.2 0x0043C0E0 PC1.1 - PC1.0 - XB1.0 ?.
bool RefMap::LockFreeMapInterface::FindValue(UInt32 aiBucket, const NiPointer<QueuedReference>& arData)
{
    MarkedPointer<HashListNode> UnmarkedCurrentTemp;
    MarkedPointer<HashListNode> UnmarkedCurrent;
    MarkedPointer<HashListNode> UnmarkedNext;
    MarkedPointer<HashListNode>* pBucket = &pOwner->pBuckets[aiBucket];
    for (;;)
    {
        pPrev = pBucket;
        Current = *pPrev;
        *pReferencedNodes[1] = Current.GetPointer();
        UnmarkedCurrentTemp.pPointer = Current.GetPointer();
        UnmarkedCurrentTemp.SetMark(false);
        if (*pPrev != UnmarkedCurrentTemp)
            continue;
        for (;;)
        {
            if (!Current.GetPointer())
                return false;
            Next = Current.GetPointer()->pNext;
            *pReferencedNodes[0] = Next.GetPointer();
            if (Next != Current.GetPointer()->pNext)
                break;
            NiPointer<QueuedReference> data = Current.GetPointer()->Data;
            UnmarkedCurrent.pPointer = Current.GetPointer();
            UnmarkedCurrent.SetMark(false);
            if (*pPrev != UnmarkedCurrent)
                break;
            if (!Next.GetMark())
            {
                if (data == arData)
                    return true;
                pPrev = &Current.GetPointer()->pNext;
                *pReferencedNodes[2] = Current.GetPointer();
            }
            else
            {
                UnmarkedNext.pPointer = Next.GetPointer();
                UnmarkedNext.SetMark(false);
                bool bSwapped = CompareAndSwapPtrEx((void* volatile*)pPrev, (void*)(intptr_t)UnmarkedNext, (void*)(intptr_t)UnmarkedCurrent);
                if (!bSwapped)
                    break;
                DeleteNode(Current.GetPointer());
            }
            Current = Next;
            *pReferencedNodes[1] = Next.GetPointer();
        }
    }
}

// Parks an unlinked node until no hazard cell protects it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043AB20 XB1.2.1 0x821F27C8 PC1.2 0x004BD470 PC1.1 - PC1.0 - XB1.0 ?.
void RefMap::LockFreeMapInterface::DeleteNode(HashListNode* apNode)
{
    apNode->Data = 0;
    *(HashListNode**)&apNode->Data = pDeleteHead;
    pDeleteHead = apNode;
    iDeleteCount++;
    if (iDeleteCount == pOwner->iDeleteBatchSize)
        ScanForDeletedNodes();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043A3F0 XB1.2.1 0x821F29A8 PC1.2 0x004BD0D0 PC1.1 - PC1.0 - XB1.0 ?.
void RefMap::LockFreeMapInterface::ScanForDeletedNodes()
{
    UInt32 ireferencedNodeCount = pOwner->GetMaxThreads() * 3;
    HashListNode** ppSnapshot = new HashListNode*[ireferencedNodeCount];
    memcpy(ppSnapshot, pOwner->pReferencedNodes, ireferencedNodeCount * sizeof(HashListNode*));
    HashListNode* pKept = 0;
    UInt32 inewDeleteCount = 0;
    while (pDeleteHead)
    {
        HashListNode* pNode = pDeleteHead;
        pDeleteHead = *(HashListNode**)&pNode->Data;
        bool bKeep = false;
        for (UInt32 i = 0; i < ireferencedNodeCount; i++)
        {
            if (pNode == ppSnapshot[i])
            {
                *(HashListNode**)&pNode->Data = pKept;
                inewDeleteCount++;
                pKept = pNode;
                bKeep = true;
                break;
            }
        }
        if (!bKeep)
        {
            TESObjectREFR* pKey = pNode->Key;
            *(HashListNode**)&pNode->Data = 0;
            pOwner->DeleteKey(pKey);
            delete pNode;
        }
    }
    operator delete(ppSnapshot);
    pDeleteHead = pKept;
    iDeleteCount = inewDeleteCount;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0043C5D0 XB1.2.1 ? PC1.2 0x0043C650 PC1.1 - PC1.0 - XB1.0 ?.
bool RefMap::LockFreeMapInterface::GetAt(UInt32 aiBucket, TESObjectREFR* aKey, NiPointer<QueuedReference>& arData)
{
    bool bResult = Find(aiBucket, aKey);
    if (bResult)
    {
        arData = Current.GetPointer()->Data;
        if (Current.GetPointer()->GetMark())
            bResult = false;
    }
    ClearReferencedNodes();
    return bResult;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0043C630 XB1.2.1 0x821582A8 PC1.2 0x0043C6B0 PC1.1 - PC1.0 - XB1.0 ?.
bool RefMap::LockFreeMapInterface::Remove(UInt32 aiBucket, const NiPointer<QueuedReference>& arData)
{
    bool bResult;
    for (;;)
    {
        if (!FindValue(aiBucket, arData))
        {
            bResult = false;
            break;
        }
        MarkedPointer<HashListNode> UnmarkedNext(Next.GetPointer());
        UnmarkedNext.SetMark(false);
        MarkedPointer<HashListNode> MarkedNext(Next.GetPointer());
        MarkedNext.SetMark(true);
        if (!CompareAndSwapPtrEx((void* volatile*)&Current.GetPointer()->pNext, (void*)(intptr_t)MarkedNext, (void*)(intptr_t)UnmarkedNext))
            continue;
        MarkedPointer<HashListNode> UnmarkedCurrent(Current.GetPointer());
        UnmarkedCurrent.SetMark(false);
        if (CompareAndSwapPtrEx((void* volatile*)pPrev, (void*)(intptr_t)UnmarkedNext, (void*)(intptr_t)UnmarkedCurrent))
            DeleteNode(Current.GetPointer());
        else
            FindValue(aiBucket, arData);
        bResult = true;
        break;
    }
    ClearReferencedNodes();
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0043E3E0 XB1.2.1 0x821584C0 PC1.2 0x0043E730 PC1.1 - PC1.0 - XB1.0 ?.
bool RefMap::GetAt(TESObjectREFR* aKey, NiPointer<QueuedReference>& arData)
{
    LockFreeMapInterface* pInterface = GetInterface();
    return pInterface->GetAt(pInterface->pOwner->GetBucketForKey(aKey), aKey, arData);
}

// FUNCTION PC1.2.1 0x004BD150 XB1.2.1 ? PC1.2 0x00438910 PC1.1 - PC1.0 - XB1.0 ?.
RefMapNode::HashListNode(TESObjectREFR* apKey, const NiPointer<QueuedReference>& aspValue)
{
    pNext.Clear();
    Key = apKey;
    Data = aspValue;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00643000 XB1.2.1 0x823E51C8 PC1.2 0x00642C10 PC1.1 - PC1.0 - XB1.0 ?.
bool RefMap::LockFreeMapInterface::SetAt(UInt32 aiBucket, TESObjectREFR* aKey, const NiPointer<QueuedReference>& arData, bool abReplace)
{
    bool bresult = true;
    HashListNode* pnode = 0;
    for (;;)
    {
        if (Find(aiBucket, aKey))
        {
            delete pnode;
            if (abReplace)
                Current.GetPointer()->Data = arData;
            else
                bresult = false;
            break;
        }
        if (!pnode)
            pnode = new HashListNode(pOwner->CopyKey(aKey), arData);
        MarkedPointer<HashListNode> UnmarkedCurrent(Current.GetPointer());
        UnmarkedCurrent.SetMark(false);
        MarkedPointer<HashListNode> UnmarkedNode(pnode);
        pnode->pNext = UnmarkedCurrent;
        UnmarkedNode.SetMark(false);
        if (CompareAndSwapPtrEx((void* volatile*)pPrev, (void*)(intptr_t)UnmarkedNode, (void*)(intptr_t)UnmarkedCurrent))
        {
            pOwner->IncrementCount();
            break;
        }
    }
    ClearReferencedNodes();
    return bresult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00643180 XB1.2.1 0x823E5150 PC1.2 0x00642D90 PC1.1 - PC1.0 - XB1.0 ?.
bool RefMap::SetAt(UInt32 aiBucket, TESObjectREFR* aKey, NiPointer<QueuedReference> aValue, bool abReplace)
{
    return GetInterface()->SetAt(aiBucket, aKey, aValue, abReplace);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043E430 XB1.2.1 0x82158428 PC1.2 0x0043E680 PC1.1 - PC1.0 - XB1.0 ?.
bool RefMap::SetAt(TESObjectREFR* aKey, NiPointer<QueuedReference> aValue, bool abReplace)
{
    LockFreeMapInterface* pInterface = GetInterface();
    return pInterface->SetAt(pInterface->pOwner->GetBucketForKey(aKey), aKey, aValue, abReplace);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043D630 XB1.2.1 0x82157EA0 PC1.2 0x0043D790 PC1.1 - PC1.0 - XB1.0 ?.
bool RefMap::Remove(UInt32 aiBucket, NiPointer<QueuedReference> aValue)
{
    return GetInterface()->Remove(aiBucket, aValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00438C20 XB1.2.1 0x82158160 PC1.2 0x00432330 PC1.1 - PC1.0 - XB1.0 ?.
bool RefMap::Remove(NiPointer<QueuedReference> aValue)
{
    for (UInt32 i = 0; i < iNumBuckets; i++)
    {
        if (Remove(i, aValue))
            return true;
    }
    return false;
}

// Name src: OR PDB
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline RefMap::LockFreeMapInterface::~LockFreeMapInterface()
{
    while (iDeleteCount)
        ScanForDeletedNodes();
}

// Drains and frees every thread interface of the map.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0043C4C0 XB1.2.1 0x821F2B30 PC1.2 0x004BD570 PC1.1 - PC1.0 - XB1.0 ?.
void __fastcall RefMap_DestroyInterfaces(ThreadSpecificInterfaceManager* apManager)
{
    for (UInt32 i = 0; i < apManager->uiMaxThreads; i++)
    {
		RefMap::LockFreeMapInterface* volatile pEntry = (RefMap::LockFreeMapInterface*)apManager->pEntries[i].pInterface;
        RefMap::LockFreeMapInterface* volatile pDelete = pEntry;
        if (pDelete)
        {
            RefMap::LockFreeMapInterface* pCur = pDelete;
            while (pCur->iDeleteCount)
				pCur->ScanForDeletedNodes();
			operator delete(pCur);
        }
    }
    operator delete(apManager->pEntries);
    TlsFree(apManager->dwTlsIndex);
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00438930 XB1.2.1 0x82156118 PC1.2 0x00438720 PC1.1 - PC1.0 - XB1.0 ?.
LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize)
{
    iCount = 0;
    iNumBuckets = auiNumBuckets;
    pBuckets = (MarkedPointer<HashListNode>*)new Bucket[auiNumBuckets];
    pReferencedNodes = (HashListNode**)new void*[auiMaxThreads * 3];
    iDeleteBatchSize = auiDeleteBatchSize;
    pInterfaceManager = new ThreadSpecificInterfaceManager(auiMaxThreads);
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00438A30 XB1.2.1 0x821561F8 PC1.2 0x00438820 PC1.1 - PC1.0 - XB1.0 ?.
LockFreeMap<AnimIdle*, NiPointer<QueuedAnimIdle> >::LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize)
{
    iCount = 0;
    iNumBuckets = auiNumBuckets;
    pBuckets = new Bucket[auiNumBuckets];
    pReferencedNodes = (void**)new void*[auiMaxThreads * 3];
    iDeleteBatchSize = auiDeleteBatchSize;
    pInterfaceManager = new ThreadSpecificInterfaceManager(auiMaxThreads);
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00438B20 XB1.2.1 0x821563E0 PC1.2 0x004389B0 PC1.1 - PC1.0 - XB1.0 ?.
LockFreeMap<TESObjectREFR*, NiPointer<QueuedHelmet> >::LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize)
{
    iCount = 0;
    iNumBuckets = auiNumBuckets;
    pBuckets = new Bucket[auiNumBuckets];
    pReferencedNodes = (void**)new void*[auiMaxThreads * 3];
    iDeleteBatchSize = auiDeleteBatchSize;
    pInterfaceManager = new ThreadSpecificInterfaceManager(auiMaxThreads);
}

typedef LockFreeMap<TESObjectREFR *, NiPointer<QueuedReference > > RefMap;

// Loads the first live node after arKey in the bucket.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00642BF0 XB1.2.1 0x821574D8 PC1.2 0x0043C380 PC1.1 - PC1.0 - XB1.0 ?.
bool RefMap::LockFreeMapInterface::GetNext(UInt32 aiBucket, TESObjectREFR*& arKey, NiPointer<QueuedReference>& arData)
{
    bool bresult;
    for (;;)
    {
        if (Find(aiBucket, arKey))
        {
            if (!Next.GetPointer())
            {
                bresult = false;
                break;
            }
            if (Next.GetPointer()->pNext.GetMark())
                continue;
        pOwner->DeleteKey(arKey);
        arKey = pOwner->CopyKey(Next.GetPointer()->Key);
        arData = Next.GetPointer()->Data;
        bresult = true;
        if (!Next.GetPointer()->pNext.GetMark())
            break;
        arData = 0;
        }
        else
        {
            if (!Current.GetPointer())
            {
                bresult = false;
                break;
            }
            if (Current.GetPointer()->GetMark())
                continue;
        pOwner->DeleteKey(arKey);
        arKey = pOwner->CopyKey(Current.GetPointer()->Key);
        arData = Current.GetPointer()->Data;
        bresult = true;
        if (!Current.GetPointer()->pNext.GetMark())
            break;
        arData = 0;
        }

    }
    ClearReferencedNodes();
    return bresult;
}

// Steps the iterator to the next node, moving on to later buckets when abNextBucket is set.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00642D90 XB1.2.1 0x821562D8 PC1.2 0x0043D6D0 PC1.1 - PC1.0 - XB1.0 ?.
bool RefMap::GetNext(LockFreeMapIterator& arIterator, TESObjectREFR*& arKey, NiPointer<QueuedReference>& arData, bool abSwitchBuckets)
{
    bool bResult;
    if (arIterator.cFlags & 2)
        return false;
    do
    {
        if (!(arIterator.cFlags & 1))
        {
            bResult = GetInterface()->GetFirst(arIterator.iBucket, arIterator.LastKey, arData);
            arIterator.cFlags |= 1;
        }
        else
        {
            bResult = GetInterface()->GetNext(arIterator.iBucket, arIterator.LastKey, arData);
        }
        if (!bResult)
        {
            if (++arIterator.iBucket >= iNumBuckets)
            {
                arIterator.cFlags |= 2;
                break;
            }
            if (abSwitchBuckets == bResult)
                break;
            arIterator.cFlags &= ~1;
        }
    } while (!bResult);
    if (bResult)
        arKey = arIterator.LastKey;
    return bResult;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043E0F0 XB1.2.1 0x82155440 PC1.2 0x0043E230 PC1.1 - PC1.0 - XB1.0 -.
void ModelLoader::CancelAllFiles()
{
    pIOManager->Pause();
    LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::LockFreeMapIterator iterator1;
    do
    {
        TESObjectREFR* pKey;
        NiPointer<QueuedReference> spqueuedReference;
        if (pQueuedReferencesMap->GetNext(iterator1, pKey, spqueuedReference, true))
            ((IOManager*)pIOManager)->CancelTask(spqueuedReference);
    } while (!(iterator1.cFlags & 2));
    LockFreeMap<AnimIdle*, NiPointer<QueuedAnimIdle> >::LockFreeMapIterator iterator2;
    do
    {
        AnimIdle* pKey;
        NiPointer<QueuedAnimIdle> spqueuedAnimIdle;
        if (pQueuedAnimIdleMap->GetNext(iterator2, pKey, spqueuedAnimIdle, true))
            ((IOManager*)pIOManager)->CancelTask(spqueuedAnimIdle);
    } while (!(iterator2.cFlags & 2));
    LockFreeMap<TESObjectREFR*, NiPointer<QueuedHelmet> >::LockFreeMapIterator iterator3;
    do
    {
        TESObjectREFR* pKey;
        NiPointer<QueuedHelmet> spqueuedHelmet;
        if (pQueuedHelmetMap->GetNext(iterator3, pKey, spqueuedHelmet, true))
            ((IOManager*)pIOManager)->CancelTask(spqueuedHelmet);
    } while (!(iterator3.cFlags & 2));
    ((IOManager*)pIOManager)->CancelAllTasks();
    pIOManager->Resume();
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004346D0 XB1.2.1 ? PC1.2 F0x00434590 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedHead::QueueMe()
{
    ((BSTaskManager<__int64 >*)pIOManager)->AddTask(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00435260 XB1.2.1 ? PC1.2 F0x00435130 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedTreeModel::Finish()
{
    CheckFinished();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004346D0 XB1.2.1 ? PC1.2 F0x00434590 PC1.1 - PC1.0 - XB1.0 ?.
void QueuedTexture::QueueMe()
{
    ((BSTaskManager<__int64 >*)pIOManager)->AddTask(this);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x004348A0 XB1.2.1 ? PC1.2 F0x004347A0 PC1.1 F0x006C8B00 PC1.0 F0x0057AFA0 XB1.0 ?.
void LockFreeStringMap<KFModel*>::DeleteKey(const char* apKey)
{
    operator delete((void*)apKey);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x004348A0 XB1.2.1 ? PC1.2 F0x004347A0 PC1.1 F0x006C8B00 PC1.0 F0x0057AFA0 XB1.0 ?.
void LockFreeStringMap<Model*>::DeleteKey(const char* apKey)
{
    operator delete((void*)apKey);
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void ModelLoader::DoNothing()
{
}

// FUNCTION PC1.2.1 F0x00436E90 XB1.2.1 ? PC1.2 F0x00436C20 PC1.1 - PC1.0 - XB1.0 ?.
QueuedMagicItem::~QueuedMagicItem()
{
}

// FUNCTION PC1.2.1 F0x00437F40 XB1.2.1 ? PC1.2 F0x00437CE0 PC1.1 - PC1.0 - XB1.0 ?.
QueuedPlayer::~QueuedPlayer()
{
}

// FUNCTION PC1.2.1 F0x00437C70 XB1.2.1 ? PC1.2 F0x00437A10 PC1.1 - PC1.0 F0x00452E70 XB1.0 ?.
QueuedTree::~QueuedTree()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BIPOBJECT* BipedAnim::GetBipObject(BIPED_OBJECT aeSlot)
{
    return &object[aeSlot];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
TESObjectREFR* BipedAnim::GetRequester()
{
    return m_pRequester;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
IO_TASK_PRIORITY IOTask::GetIOTaskPriority()
{
    return (IO_TASK_PRIORITY)GetPriority();
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
void ModelLoader::RemoveAnimIdleFromMap(AnimIdle* apAnimIdle)
{
    pQueuedAnimIdleMap->RemoveAt(apAnimIdle);
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
void ModelLoader::RemoveHelmetFromMap(TESObjectREFR* apRef)
{
    pQueuedHelmetMap->RemoveAt(apRef);
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
void ModelLoader::RemoveReferenceFromMap(TESObjectREFR* apRef)
{
    pQueuedReferencesMap->RemoveAt(apRef);
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void QueuedChildren::AddFinishedChild()
{
    InterlockedIncrement(&iNumChildrenFinished);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSFileEntry* QueuedFileEntry::GetFileEntry()
{
    return pFileEntry;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool QueuedKF::GetAlreadyInKFMap()
{
    return (cFlags & QUEUED_KF_ALREADY_IN_KF_MAP) != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void QueuedKF::SetAlreadyInKFMap(bool abSet)
{
    if (abSet) cFlags |= QUEUED_KF_ALREADY_IN_KF_MAP;
    else cFlags &= ~QUEUED_KF_ALREADY_IN_KF_MAP;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool QueuedModel::GetAddRefCount()
{
    return (cFlags & QUEUED_MODEL_ADD_REF_COUNT) != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool QueuedModel::GetAlreadyInModelMap()
{
    return (cFlags & QUEUED_MODEL_ALREADY_IN_MODEL_MAP) != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool QueuedModel::GetConvertToFadeNode()
{
    return (cFlags & QUEUED_MODEL_CONVERT_TO_FADE_NODE) != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool QueuedModel::GetForceLoad()
{
    return (cFlags & QUEUED_MODEL_FORCE_LOAD) != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool QueuedModel::GetPrepareAfterLoad()
{
    return (cFlags & QUEUED_MODEL_PREPARE_AFTER_LOAD) != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool QueuedModel::GetQueuedChildTextures()
{
    return (cFlags & QUEUED_MODEL_QUEUED_CHILD_TEXTURES) != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void QueuedModel::SetAddRefCount(bool abSet)
{
    if (abSet) cFlags |= QUEUED_MODEL_ADD_REF_COUNT;
    else cFlags &= ~QUEUED_MODEL_ADD_REF_COUNT;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void QueuedModel::SetAlreadyInModelMap(bool abSet)
{
    if (abSet) cFlags |= QUEUED_MODEL_ALREADY_IN_MODEL_MAP;
    else cFlags &= ~QUEUED_MODEL_ALREADY_IN_MODEL_MAP;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void QueuedModel::SetConvertToFadeNode(bool abSet)
{
    if (abSet) cFlags |= QUEUED_MODEL_CONVERT_TO_FADE_NODE;
    else cFlags &= ~QUEUED_MODEL_CONVERT_TO_FADE_NODE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void QueuedModel::SetForceLoad(bool abSet)
{
    if (abSet) cFlags |= QUEUED_MODEL_FORCE_LOAD;
    else cFlags &= ~QUEUED_MODEL_FORCE_LOAD;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void QueuedModel::SetPrepareAfterLoad(bool abSet)
{
    if (abSet) cFlags |= QUEUED_MODEL_PREPARE_AFTER_LOAD;
    else cFlags &= ~QUEUED_MODEL_PREPARE_AFTER_LOAD;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void QueuedModel::SetQueuedChildTextures(bool abSet)
{
    if (abSet) cFlags |= QUEUED_MODEL_QUEUED_CHILD_TEXTURES;
    else cFlags &= ~QUEUED_MODEL_QUEUED_CHILD_TEXTURES;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
TESTextureListArray* TESModelList::GetTextureListArray()
{
    return &TextureListArray;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESSaveLoadGame::GetLoadingGlobalData()
{
    return ((m_iSaveLoadStates >> 14) & 1) ? true : false;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#include "Oblivion/Misc/Main.h"
#include "TESShared/SleepManager.h"
#include "TESShared/TESTerrainLODManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Port/Platform.h"

void InitFlameNodeModels();

// Runs the model queue until every queued file up to a priority is finished, showing the progress on the
// loading screen.
// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00438020 PC1.0 0x004380B0 XB1.0 ?.
void ModelLoader::LoadQueuedPriority(UInt8 aucPriority, bool abWait)
{
    InitFlameNodeModels();
    MSG kMsg;
    memset(&kMsg, 0, sizeof(kMsg));
    bBackgroundLoadLoading = true;
    if (pDistantLODLoader)
        pDistantLODLoader->LoadAllQueuedCells();
    RequestArchiveEntries(abWait ? aucPriority : 0xFF);
    if (FileFinder::pFinder && FileFinder::pFinder->GetFileLoader())
    {
        if (TES::bSelectivePurgeUnusedOnFastTravel.uValue.b && !tes->bAllowUnusedPurge)
            spTexturePalette->PurgeUnusedTextures();
        BSFileLoader::ArchiveMap* pMap = 0;
        if ((FileFinder::pFinder ? FileFinder::pFinder->GetFileLoader() : 0)->GetArchiveMap(1, pMap, false))
            pMap->uiOrder = 0;
        pMap = 0;
        if ((FileFinder::pFinder ? FileFinder::pFinder->GetFileLoader() : 0)->GetArchiveMap(0, pMap, false))
            pMap->uiOrder = 1;
        (FileFinder::pFinder ? FileFinder::pFinder->GetFileLoader() : 0)->bPreloadTextures = true;
        (FileFinder::pFinder ? FileFinder::pFinder->GetFileLoader() : 0)->StartLoading();
    }

    UInt32 uiStart = kQueuedFiles.GetSize();
    if (uiStart)
    {
        UInt32 uiLast = uiStart;
        QUEUED_FILE* pFile = kQueuedFiles.GetHead();
        bool bLoadingMenu = Interface::GetLoadingMenuVisible();
        while (pFile)
        {
            if (pFile->ucPriority > aucPriority && !pFile->bCancelled)
                break;
            for (;;)
            {
                do
                {
#ifdef VIBLIVION_SDL
                    port::PumpEvents();
#else
                    while (PeekMessageA(&kMsg, 0, 0, 0, PM_REMOVE))
                    {
                        TranslateMessage(&kMsg);
                        DispatchMessageA(&kMsg);
                    }
#endif
                } while (!appMain->bGameActive && Renderer::QFullScreen());
                if (((NiD3DRenderer*)NiRenderer::GetRenderer())->GetD3DDevice()->TestCooperativeLevel() >= 0)
                    break;
                NiRenderer* pRenderer = NiRenderer::GetRenderer();
                if (pRenderer->GetOffScreenFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME
                    && pRenderer->GetFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME && pRenderer->Do_BeginFrame())
                    pRenderer->m_eOffScreenFrameState = NiRenderer::FRAMESTATE_INSIDE_FRAME;
                pRenderer = NiRenderer::GetRenderer();
                if (pRenderer->GetOffScreenFrameState() == NiRenderer::FRAMESTATE_INSIDE_FRAME
                    && pRenderer->GetFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME && pRenderer->Do_EndFrame())
                    pRenderer->m_eOffScreenFrameState = NiRenderer::FRAMESTATE_OUTSIDE_FRAME;
            }
            PumpQueue();
            FinishFirstNonActorFile();
            FinishCloneTasks(false);
            if (uiLast != kQueuedFiles.GetSize())
            {
                if (bLoadingMenu || (pSaveLoadGame->GetLoading() && pSaveLoadGame->GetSaveGameLoading()))
                {
                    uiLast = kQueuedFiles.GetSize();
                    float fPercent = (float)(uiStart - uiLast) / (float)uiStart * 100.0f;
                    if (pSaveLoadGame->GetLoading() && pSaveLoadGame->GetSaveGameLoading())
                        pSaveLoadGame->UpdateLoadingSequence(2, fPercent);
                    else
                        Interface::LoadingPercent(Interface::eLoadingCellModels, fPercent);
                }
            }
            else
                LoadingMenu::ChaseBarUpdate(false);
            if (kQueuedFiles.GetSize())
                pFile = kQueuedFiles.GetHead();
            else
            {
                if (!kCloneTasks.GetSize())
                    break;
                CLONE_TASK_DATA* pTask = kCloneTasks.GetHead();
                if (pTask)
                    pFile = pTask->pQueuedFile;
            }
        }
    }
    FinishCloneTasks(true);
    if (BSFaceGenManager::GetUseMultiThreading() && BSFaceGenManager::StillWork(aucPriority))
    {
        do
        {
            for (;;)
            {
                do
                {
#ifdef VIBLIVION_SDL
                    port::PumpEvents();
#else
                    while (PeekMessageA(&kMsg, 0, 0, 0, PM_REMOVE))
                    {
                        TranslateMessage(&kMsg);
                        DispatchMessageA(&kMsg);
                    }
#endif
                } while (!appMain->bGameActive && Renderer::QFullScreen());
                if (((NiD3DRenderer*)NiRenderer::GetRenderer())->GetD3DDevice()->TestCooperativeLevel() >= 0)
                    break;
                NiRenderer* pRenderer = NiRenderer::GetRenderer();
                if (pRenderer->GetOffScreenFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME
                    && pRenderer->GetFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME && pRenderer->Do_BeginFrame())
                    pRenderer->m_eOffScreenFrameState = NiRenderer::FRAMESTATE_INSIDE_FRAME;
                pRenderer = NiRenderer::GetRenderer();
                if (pRenderer->GetOffScreenFrameState() == NiRenderer::FRAMESTATE_INSIDE_FRAME
                    && pRenderer->GetFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME && pRenderer->Do_EndFrame())
                    pRenderer->m_eOffScreenFrameState = NiRenderer::FRAMESTATE_OUTSIDE_FRAME;
            }
            SleepManager::RequestSleep(GetLoaderSleepTime(), true);
            BSFaceGenManager::GetInstance()->ProcessCurrentQueue();
            LoadingMenu::ChaseBarUpdate(false);
        } while (BSFaceGenManager::StillWork(aucPriority));
    }
    g_bLoadTerrainLODSync = true;
    tes->GetWorldSpace()->GetTerrainLODManager()->UpdateLODTerrain(pPlayer->GetLocationOnReference(), false);
    g_bLoadTerrainLODSync = false;
    if (FileFinder::pFinder && FileFinder::pFinder->GetFileLoader() && !tes->pInteriorCell)
        tes->GetGridCellA()->AttachAllLand3D();
    bBackgroundLoadLoading = false;
    if (FileFinder::pFinder && FileFinder::pFinder->GetFileLoader())
    {
        FileFinder::pFinder->GetFileLoader()->Stop();
        BSFileLoader* pLoader = FileFinder::pFinder ? FileFinder::pFinder->GetFileLoader() : 0;
        pLoader->kLock180.Lock();
        pLoader->bRequestsEnabled = false;
        pLoader->kLock180.Unlock();
        (FileFinder::pFinder ? FileFinder::pFinder->GetFileLoader() : 0)->bPreloadTextures = false;
    }
    tes->SetupTemporaryParticleCache();
}
#endif

// Implicit destructor (jmp to base dtor); referenced from EH unwind funclets.
// FUNCTION PC1.2.1 0x00437EF0 XB1.2.1 ? PC1.2 0x00437C90 PC1.1 0x00452D80 PC1.0 F0x00452E70 XB1.0 ? QueuedActor::~QueuedActor.

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00436C80 PC1.0 ? XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00436C50 PC1.0 ? XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x004328D0 PC1.0 0x00432980 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00432930 PC1.0 0x004329E0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00432940 PC1.0 0x004329F0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438C20 XB1.2.1 0x82158160 PC1.2 F0x00432330 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::Remove(NiPointer<BSTask<__int64 > > aValue)
{
    for (UInt32 i = 0; i < iNumBuckets; i++)
    {
        if (Remove(i, aValue))
            return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438A20 XB1.2.1 0x822B7F30 PC1.2 F0x00438810 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<AnimIdle*,NiPointer<QueuedAnimIdle> >::DecrementCount()
{
    InterlockedDecrement((volatile LONG*)&iCount);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438A20 XB1.2.1 0x822B7F30 PC1.2 F0x00438810 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<TESObjectREFR*,BSTreeNode*>::DecrementCount()
{
    InterlockedDecrement((volatile LONG*)&iCount);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438A20 XB1.2.1 0x822B7F30 PC1.2 F0x00438810 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<TESObjectREFR*,NiPointer<QueuedHelmet> >::DecrementCount()
{
    InterlockedDecrement((volatile LONG*)&iCount);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438A20 XB1.2.1 0x822B7F30 PC1.2 F0x00438810 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<TESObjectREFR*,NiPointer<QueuedReference> >::DecrementCount()
{
    InterlockedDecrement((volatile LONG*)&iCount);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438A20 XB1.2.1 0x822B7F30 PC1.2 F0x00438810 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<const char*,KFModel*>::DecrementCount()
{
    InterlockedDecrement((volatile LONG*)&iCount);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438A20 XB1.2.1 0x822B7F30 PC1.2 F0x00438810 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<const char*,Model*>::DecrementCount()
{
    InterlockedDecrement((volatile LONG*)&iCount);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E3E0 XB1.2.1 0x821584C0 PC1.2 F0x0043E730 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<AnimIdle*,NiPointer<QueuedAnimIdle> >::GetAt(AnimIdle* aKey, NiPointer<QueuedAnimIdle>& arData)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::GetAt(reinterpret_cast<TESObjectREFR*>(aKey), reinterpret_cast<NiPointer<QueuedReference>&>(arData));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0043C580 XB1.2.1 0x82159770 PC1.2 F0x0043C5B0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,BSTreeNode*>::GetAt(TESObjectREFR* aKey, BSTreeNode*& arData)
{
    return reinterpret_cast<LockFreeMap<const char*, Model*>*>(this)->LockFreeMap<const char*, Model*>::GetAt(reinterpret_cast<const char*>(aKey), reinterpret_cast<Model*&>(arData));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E3E0 XB1.2.1 0x821584C0 PC1.2 F0x0043E730 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,NiPointer<QueuedHelmet> >::GetAt(TESObjectREFR* aKey, NiPointer<QueuedHelmet>& arData)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::GetAt(reinterpret_cast<TESObjectREFR*>(aKey), reinterpret_cast<NiPointer<QueuedReference>&>(arData));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0043C580 XB1.2.1 0x82159770 PC1.2 F0x0043C5B0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<const char*,KFModel*>::GetAt(const char* aKey, KFModel*& arData)
{
    return reinterpret_cast<LockFreeMap<const char*, Model*>*>(this)->LockFreeMap<const char*, Model*>::GetAt(aKey, reinterpret_cast<Model*&>(arData));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00438C10 XB1.2.1 0x82158A68 PC1.2 F0x00438C60 PC1.1 - PC1.0 - XB1.0 ?.
unsigned int LockFreeMap<AnimIdle*,NiPointer<QueuedAnimIdle> >::GetBucketForKey(AnimIdle* aKey)
{
    return (uintptr_t)aKey % iNumBuckets;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00438C10 XB1.2.1 0x82158A68 PC1.2 F0x00438C60 PC1.1 - PC1.0 - XB1.0 ?.
unsigned int LockFreeMap<TESObjectREFR*,BSTreeNode*>::GetBucketForKey(TESObjectREFR* aKey)
{
    return (uintptr_t)aKey % iNumBuckets;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00438C10 XB1.2.1 0x82158A68 PC1.2 F0x00438C60 PC1.1 - PC1.0 - XB1.0 ?.
unsigned int LockFreeMap<TESObjectREFR*,NiPointer<QueuedHelmet> >::GetBucketForKey(TESObjectREFR* aKey)
{
    return (uintptr_t)aKey % iNumBuckets;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00438C10 XB1.2.1 0x82158A68 PC1.2 F0x00438C60 PC1.1 - PC1.0 - XB1.0 ?.
unsigned int LockFreeMap<const char*,KFModel*>::GetBucketForKey(const char* aKey)
{
    return (uintptr_t)aKey % iNumBuckets;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00438C10 XB1.2.1 0x82158A68 PC1.2 F0x00438C60 PC1.1 - PC1.0 - XB1.0 ?.
unsigned int LockFreeMap<const char*,Model*>::GetBucketForKey(const char* aKey)
{
    return (uintptr_t)aKey % iNumBuckets;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438DB0 XB1.2.1 0x82627998 PC1.2 F0x004BCE80 PC1.1 F0x0061B8B0 PC1.0 F0x0061BB20 XB1.0 ?.
unsigned int LockFreeMap<AnimIdle*,NiPointer<QueuedAnimIdle> >::GetCount()
{
    return iCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438DB0 XB1.2.1 0x82627998 PC1.2 F0x004BCE80 PC1.1 F0x0061B8B0 PC1.0 F0x0061BB20 XB1.0 ?.
unsigned int LockFreeMap<TESObjectREFR*,BSTreeNode*>::GetCount()
{
    return iCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438DB0 XB1.2.1 0x82627998 PC1.2 F0x004BCE80 PC1.1 F0x0061B8B0 PC1.0 F0x0061BB20 XB1.0 ?.
unsigned int LockFreeMap<TESObjectREFR*,NiPointer<QueuedHelmet> >::GetCount()
{
    return iCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438DB0 XB1.2.1 0x82627998 PC1.2 F0x004BCE80 PC1.1 F0x0061B8B0 PC1.0 F0x0061BB20 XB1.0 ?.
unsigned int LockFreeMap<const char*,KFModel*>::GetCount()
{
    return iCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0043D630 XB1.2.1 0x82157EA0 PC1.2 F0x0043D790 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<AnimIdle*,NiPointer<QueuedAnimIdle> >::Remove(unsigned int aiBucket, NiPointer<QueuedAnimIdle> aValue)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::Remove(aiBucket, reinterpret_cast<NiPointer<QueuedReference>&>(aValue));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438C20 XB1.2.1 0x82158160 PC1.2 F0x00432330 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<AnimIdle*,NiPointer<QueuedAnimIdle> >::Remove(NiPointer<QueuedAnimIdle> aValue)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::Remove(reinterpret_cast<NiPointer<QueuedReference>&>(aValue));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0043ACA0 XB1.2.1 0x822B7E80 PC1.2 F0x0043AB90 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,BSTreeNode*>::Remove(unsigned int aiBucket, BSTreeNode* aValue)
{
    return reinterpret_cast<LockFreeMap<const char*, Model*>*>(this)->LockFreeMap<const char*, Model*>::Remove(aiBucket, reinterpret_cast<Model*>(aValue));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0043D630 XB1.2.1 0x82157EA0 PC1.2 F0x0043D790 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,NiPointer<QueuedHelmet> >::Remove(unsigned int aiBucket, NiPointer<QueuedHelmet> aValue)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::Remove(aiBucket, reinterpret_cast<NiPointer<QueuedReference>&>(aValue));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438C20 XB1.2.1 0x82158160 PC1.2 F0x00432330 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,NiPointer<QueuedHelmet> >::Remove(NiPointer<QueuedHelmet> aValue)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::Remove(reinterpret_cast<NiPointer<QueuedReference>&>(aValue));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0043ACA0 XB1.2.1 0x822B7E80 PC1.2 F0x0043AB90 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<const char*,KFModel*>::Remove(unsigned int aiBucket, KFModel* aValue)
{
    return reinterpret_cast<LockFreeMap<const char*, Model*>*>(this)->LockFreeMap<const char*, Model*>::Remove(aiBucket, reinterpret_cast<Model*>(aValue));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00643180 XB1.2.1 0x823E5150 PC1.2 F0x00642D90 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<AnimIdle*,NiPointer<QueuedAnimIdle> >::SetAt(unsigned int auiThread, AnimIdle* aKey, NiPointer<QueuedAnimIdle> aValue, bool abReplace)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::SetAt(auiThread, reinterpret_cast<TESObjectREFR*>(aKey), reinterpret_cast<NiPointer<QueuedReference>&>(aValue), abReplace);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E430 XB1.2.1 0x82158428 PC1.2 F0x0043E680 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<AnimIdle*,NiPointer<QueuedAnimIdle> >::SetAt(AnimIdle* aKey, NiPointer<QueuedAnimIdle> aValue, bool abReplace)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::SetAt(reinterpret_cast<TESObjectREFR*>(aKey), reinterpret_cast<NiPointer<QueuedReference>&>(aValue), abReplace);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00643180 XB1.2.1 0x823E5150 PC1.2 F0x00642D90 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,NiPointer<QueuedHelmet> >::SetAt(unsigned int auiThread, TESObjectREFR* aKey, NiPointer<QueuedHelmet> aValue, bool abReplace)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::SetAt(auiThread, reinterpret_cast<TESObjectREFR*>(aKey), reinterpret_cast<NiPointer<QueuedReference>&>(aValue), abReplace);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E430 XB1.2.1 0x82158428 PC1.2 F0x0043E680 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,NiPointer<QueuedHelmet> >::SetAt(TESObjectREFR* aKey, NiPointer<QueuedHelmet> aValue, bool abReplace)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::SetAt(reinterpret_cast<TESObjectREFR*>(aKey), reinterpret_cast<NiPointer<QueuedReference>&>(aValue), abReplace);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00642E50 XB1.2.1 0x821F2848 PC1.2 0x0043E520 PC1.1 - PC1.0 - XB1.0 ?.
void RefMap::RemoveAll(bool abCalledByDestructor)
{
    ThreadSpecificInterfaceManager* pManager = (ThreadSpecificInterfaceManager*)pInterfaceManager;
    if (!pManager)
        return;
    UInt32 imaxThreads = pManager->uiMaxThreads;
    RefMap_DestroyInterfaces(pManager);
    operator delete(pManager);
    pInterfaceManager = 0;
    iCount = 0;
    for (UInt32 i = 0; i < iNumBuckets; i++)
    {
        HashListNode* pnode = pBuckets[i].GetPointer();
        pBuckets[i].Clear();
        while (pnode)
        {
            HashListNode* pNextNode = pnode->pNext.GetPointer();
            pnode->pNext.Clear();
            pnode->Data = 0;
            DeleteKey(pnode->Key);
            delete pnode;
            pnode = pNextNode;
        }
    }
    if (!abCalledByDestructor)
        pInterfaceManager = new ThreadSpecificInterfaceManager(imaxThreads);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00642E50 XB1.2.1 ? PC1.2 F0x0043E520 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<TESObjectREFR*,NiPointer<QueuedHelmet> >::RemoveAll(bool abCalledByDestructor)
{
    reinterpret_cast<RefMap*>(this)->RefMap::RemoveAll(abCalledByDestructor);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00642E50 XB1.2.1 ? PC1.2 F0x0043E520 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<AnimIdle*,NiPointer<QueuedAnimIdle> >::RemoveAll(bool abCalledByDestructor)
{
    reinterpret_cast<RefMap*>(this)->RefMap::RemoveAll(abCalledByDestructor);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00642E50 XB1.2.1 ? PC1.2 F0x0043E520 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<unsigned int,NiPointer<ExteriorCellLoaderTask> >::RemoveAll(bool abCalledByDestructor)
{
    reinterpret_cast<RefMap*>(this)->RefMap::RemoveAll(abCalledByDestructor);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00642E50 XB1.2.1 ? PC1.2 F0x0043E520 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<unsigned int,NiPointer<DistantLODLoaderTask> >::RemoveAll(bool abCalledByDestructor)
{
    reinterpret_cast<RefMap*>(this)->RefMap::RemoveAll(abCalledByDestructor);
}
