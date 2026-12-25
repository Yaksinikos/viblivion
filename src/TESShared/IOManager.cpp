// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/IOManager.cpp).
#include <intrin.h>
#ifdef VIBLIVION
#include "RenderThread.h"
bool g_bIOFrameStart, g_bIOPostProcessDeferred;
#endif
#include <new>
#include "Oblivion/AI/PlayerCharacter.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/BSTaskManager.h"
#include "TESShared/IOManager.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"
#include <windows.h>

// ---- BSTaskManager<__int64> / LockFreeMap<__int64> instantiations (OR: BSTaskManager.inl, ThreadSafeStructures.inl; exe layout: this TU) ----
typedef LockFreeMap<__int64, NiPointer<BSTask<__int64 > > > BSTaskMap;
typedef LockFreeMap<__int64, NiPointer<BSTask<__int64 > > > TaskMap;
typedef TaskMap::HashListNode TaskMapNode;
typedef LockFreeMap<char const *, Model * > ModelMap;
typedef ModelMap::HashListNode ModelMapNode;
typedef LockFreeMap<TESObjectREFR *, NiPointer<QueuedReference > > RefMap;
typedef RefMap::HashListNode RefMapNode;

// FUNCTION PC1.2.1 0x00434230 XB1.2.1 0x8214A1B0 PC1.2 0x00434130 PC1.1 - PC1.0 - XB1.0 ?.
template <>
BSTaskManager<__int64 >::BSTaskManager(UInt32 auiMaxThreads, UInt32 auiNumTaskThreads, UInt32 auiNumBuckets)
    : BSTaskMap(auiMaxThreads + auiNumTaskThreads, auiNumBuckets, 12),
      iNumThreadsPaused(0), iPauseCount(0), iNumTaskThreads(auiNumTaskThreads)
{
    pBucketCounts = new volatile LONG[auiNumBuckets];
    memset((void*)pBucketCounts, 0, auiNumBuckets * 4);
    pThreads = new BSTaskManagerThread<__int64 >*[iNumTaskThreads];
    for (UInt32 i = 0; i < iNumTaskThreads; i++)
    {
        pThreads[i] = new BSTaskManagerThread<__int64 >(this, i + 2);
        pThreads[i]->StartThread();
    }
}

// FUNCTION PC1.2.1 0x004343C0 XB1.2.1 0x8214A2E0 PC1.2 0x004342C0 PC1.1 - PC1.0 - XB1.0 ?.
template <>
BSTaskManager<__int64 >::~BSTaskManager()
{
    for (UInt32 i = 0; i < iNumTaskThreads; i++)
        delete pThreads[i];
    delete[] pThreads;
    delete[] pBucketCounts;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00433BC0 XB1.2.1 0x8214A950 PC1.2 0x004339A0 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
void BSTaskManagerThread<T >::ThreadUpdate()
{
    for (;;)
    {
        WaitSemaphore();
#ifdef VIBLIVION
        if (bStopRequested)
            return;
#endif
        BSTaskManagerIterator<T > iterator;
        bool btaskRun = false;
        do
        {
            if (!TestPauseSemaphore())
            {
                WaitPauseSemaphore();
                iterator.Reset();
            }
#ifdef VIBLIVION
            if (bStopRequested)
            {
                SignalPauseSemaphore();
                return;
            }
#endif
            NiPointer<BSTask<T > > sptask;
            T iKey;
            if (pOwner->GetNext(iterator, iKey, sptask, !btaskRun))
            {
                BSTask<T >* pTask = sptask;
                if (pTask->GetState() == BS_TASK_STATE_QUEUED)
                {
                    bool switched = pTask->SwitchState(
                        BS_TASK_STATE_QUEUED, BS_TASK_STATE_RUNNING);
                    if (switched)
                    {
                        btaskRun = true;
                        pOwner->RunTask(pTask);
                        pOwner->FinishTask(pTask);
                    }
                }
            }
            else if (!(iterator.cFlags & 2))
            {
                iterator.Reset();
                btaskRun = false;
            }
            SignalPauseSemaphore();
        } while (!(iterator.cFlags & 2));
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00431FF0 XB1.2.1 0x8214CAC8 PC1.2 0x00431CF0 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
bool BSTaskManager<T >::AddTask(BSTask<T >* apTask)
{
    apTask->eState = BS_TASK_STATE_QUEUED;
    if (SetAt(apTask->Key, apTask, false))
    {
        T taskKey = apTask->Key;
        InterlockedIncrement(&pBucketCounts[GetBucketForKey(taskKey)]);
        pThreads[GetThreadForTask(apTask)]->SignalSemaphore();
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00434350 XB1.2.1 0x8214C1B8 PC1.2 0x00434250 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
void BSTaskManager<T >::RunTask(BSTask<T >* apTask)
{
    apTask->Run();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00431D10 XB1.2.1 0x8214A388 PC1.2 0x00431AC0 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
inline bool BSTaskManager<T >::RemoveTask(BSTask<T >* apTask)
{
    T key = apTask->Key;
    if (RemoveAt(key))
    {
        T taskKey = apTask->Key;
        InterlockedDecrement(&pBucketCounts[GetBucketForKey(taskKey)]);
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00434360 XB1.2.1 0x8214C150 PC1.2 0x00434260 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
void BSTaskManager<T >::FinishTask(BSTask<T >* apTask)
{
    apTask->eState = BS_TASK_STATE_FINISHED;
    apTask->Finish();
    apTask->SetTaskFinished();
    RemoveTask(apTask);
}

// Steps the iterator to the next node, moving on to later buckets when abNextBucket is set.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00433970 XB1.2.1 0x8214C9D8 PC1.2 0x00433750 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
void BSTaskManager<T >::CancelAllTasks()
{
    bool bfound;
    do
    {
        bfound = false;
        BSTaskManagerIterator<T > iterator;
        do
        {
            NiPointer<BSTask<T > > sptask;
            T iKey;
            if (GetNext(iterator, iKey, sptask, true))
            {
                CancelTask(sptask);
                bfound = true;
            }
        } while (!(iterator.cFlags & 2));
    } while (bfound);
}

// Cancels a task: waits while it runs or finishes, then switches it to canceled.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00432130 XB1.2.1 0x8214A428 PC1.2 0x00431E30 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
void BSTaskManager<T >::CancelTask(BSTask<T >* apTask)
{
    volatile LONG* pState = &apTask->eState;
    for (;;)
    {
        LONG estate = *pState;
        switch (estate)
        {
        case BS_TASK_STATE_PENDING:
            if (InterlockedCompareExchange(pState, BS_TASK_STATE_CANCELED, estate) == estate)
            {
                apTask->Cancel(false);
                return;
            }
            break;
        case BS_TASK_STATE_QUEUED:
        case 2:
            if (InterlockedCompareExchange(pState, BS_TASK_STATE_CANCELED, estate) == estate)
            {
                apTask->Cancel(false);
                RemoveTask(apTask);
                return;
            }
            break;
        case BS_TASK_STATE_RUNNING:
            while (estate == BS_TASK_STATE_RUNNING)
            {
                Sleep(1);
                estate = *pState;
            }
            break;
        case BS_TASK_STATE_FINISHED:
            while (estate == BS_TASK_STATE_FINISHED)
            {
                Sleep(1);
                estate = *pState;
            }
            break;
        case BS_TASK_STATE_COMPLETED:
            if (InterlockedCompareExchange(pState, BS_TASK_STATE_CANCELED, estate) == estate)
            {
                apTask->Cancel(true);
                return;
            }
            break;
        default:
            return;
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004348B0 XB1.2.1 0x82155FC0 PC1.2 0x004BDAA0 PC1.1 - PC1.0 - XB1.0 ?.
template class NiPointer<BSTask<__int64 > >;
template void BSTaskManager<__int64 >::CancelTask(BSTask<__int64 >* apTask);   // used by ModelLoader: emitted even when inlined here

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00431FA0 XB1.2.1 ? PC1.2 0x00431CA0 PC1.1 - PC1.0 - XB1.0 ?.
void BackgroundCloneThread::Resume()
{
    UInt32 uiThread = iThreadID;
    if (uiThread != GetCurrentThreadId())
        BSTaskThread::Resume();
}

// FUNCTION PC1.2.1 0x00432090 XB1.2.1 ? PC1.2 0x00431D90 PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 0x004341F0 XB1.2.1 0x8214B8A0 PC1.2 0x004340F0 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004BCB70 XB1.2.1 0x821F19B0 PC1.2 0x007D1880 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x00431D60 XB1.2.1 0x82156A80 PC1.2 0x004BDD40 PC1.1 - PC1.0 - XB1.0 ?.
void* ThreadSpecificInterfaceManager::AddInterface(InterfacedClass* apOwner)
{
    void* pInterface = 0;
    UInt32 uiIndex = InterlockedIncrement(&iCount) - 1;
    if (uiIndex < uiMaxThreads)
    {
        pInterface = apOwner->AllocateInterface(uiIndex);
        pEntries[uiIndex].pInterface = pInterface;
        pEntries[uiIndex].uiThreadID = GetCurrentThreadId();
        TlsSetValue(dwTlsIndex, pInterface);
    }
    else
    {
        char acMessage[MAX_PATH];
        sprintf(acMessage, "Could not add new interface for thread %08X in ThreadSpecificInterfaceManager::AddInterface.  Max threads is: %i\n",
            GetCurrentThreadId(), uiMaxThreads);
        OutputDebugStringA(acMessage);
        DebugBreak();
    }
    return pInterface;
}

template <class T0> class BSTaskManagerThread;

// FUNCTION PC1.2.1 0x00431F30 XB1.2.1 ? PC1.2 0x00431C30 PC1.1 F0x00423590 PC1.0 0x00423690 XB1.0 ?.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00433760 XB1.2.1 0x8214ABE0 PC1.2 0x00433540 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::GetNext(LockFreeMapIterator& arIterator, __int64& arKey, NiPointer<BSTask<__int64 > >& arData, bool abSwitchBuckets)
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


// FUNCTION PC1.2.1 0x00432690 XB1.2.1 ? PC1.2 0x00432400 PC1.1 - PC1.0 - XB1.0 ?.
TaskMapNode::HashListNode(__int64 aKey, const NiPointer<BSTask<__int64 > >& aspValue)
{
    pNext.Clear();
#ifdef VIBLIVION
    pDeletedNext = 0;
#endif
    Key = aKey;
    Data = aspValue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00432A60 XB1.2.1 0x8214ACF8 PC1.2 0x004328B0 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::LockFreeMapInterface::Find(UInt32 aiBucket, __int64 aKey)
{
    MarkedPointer<HashListNode> UnmarkedCurrent;
    MarkedPointer<HashListNode> UnmarkedNext;
    MarkedPointer<HashListNode>* pBucket = &pOwner->pBuckets[aiBucket];
    for (;;)
    {
        pPrev = pBucket;
        Current = *pPrev;
        *pReferencedNodes[1] = Current.GetPointer();
        MarkedPointer<HashListNode> UnmarkedCurrentTemp;
        UnmarkedCurrentTemp.pPointer = Current.GetPointer();
        UnmarkedCurrentTemp.SetMark(false);
        if (*pPrev != UnmarkedCurrentTemp)
            continue;
        bool bRestart = false;
        for (;;)
        {
            if (!Current.GetPointer())
                return false;
            Next = Current.GetPointer()->pNext;
            *pReferencedNodes[0] = Next.GetPointer();
            if (Next != Current.GetPointer()->pNext)
                {
                    bRestart = true;
                    break;
                }
            __int64 key = Current.GetPointer()->Key;
            UnmarkedCurrent.pPointer = Current.GetPointer();
            UnmarkedCurrent.SetMark(false);
            if (*pPrev != UnmarkedCurrent)
                {
                    bRestart = true;
                    break;
                }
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
                if (CompareAndSwapPtrEx((void* volatile*)pPrev, (void*)(intptr_t)UnmarkedNext, (void*)(intptr_t)UnmarkedCurrent))
                    DeleteNode(Current.GetPointer());
                else
                    {
                    bRestart = true;
                    break;
                }
            }
            Current = Next;
            *pReferencedNodes[1] = Next.GetPointer();
        }
        if (bRestart)
            continue;
    }
}

// Like Find, but matches the node holding the value.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00432C30 XB1.2.1 0x8214AFA0 PC1.2 0x00432A80 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::LockFreeMapInterface::FindValue(UInt32 aiBucket, const NiPointer<BSTask<__int64 > >& arData)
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
            NiPointer<BSTask<__int64 > > data = Current.GetPointer()->Data;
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
// FUNCTION PC1.2.1 0x00432A00 XB1.2.1 0x8214B2B8 PC1.2 0x00432630 PC1.1 - PC1.0 - XB1.0 ?.
void TaskMap::LockFreeMapInterface::DeleteNode(HashListNode* apNode)
{
    apNode->Data = 0;
#ifdef VIBLIVION
    apNode->pDeletedNext = pDeleteHead;
#else
    *(HashListNode**)&apNode->Data = pDeleteHead;
#endif
    pDeleteHead = apNode;
    iDeleteCount++;
    if (iDeleteCount == pOwner->iDeleteBatchSize)
        ScanForDeletedNodes();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004328B0 XB1.2.1 0x8214BC10 PC1.2 0x00432540 PC1.1 - PC1.0 - XB1.0 ?.
void TaskMap::LockFreeMapInterface::ScanForDeletedNodes()
{
    UInt32 ireferencedNodeCount = pOwner->GetMaxThreads() * 3;
    HashListNode** ppSnapshot = new HashListNode*[ireferencedNodeCount];
    memcpy(ppSnapshot, pOwner->pReferencedNodes, ireferencedNodeCount * sizeof(HashListNode*));
    HashListNode* pKept = 0;
    UInt32 inewDeleteCount = 0;
    while (pDeleteHead)
    {
        HashListNode* pNode = pDeleteHead;
#ifdef VIBLIVION
        pDeleteHead = pNode->pDeletedNext;
#else
        pDeleteHead = *(HashListNode**)&pNode->Data;
#endif
        bool bKept = false;
        for (UInt32 i = 0; i < ireferencedNodeCount; i++)
        {
            if (pNode == ppSnapshot[i])
            {
#ifdef VIBLIVION
                pNode->pDeletedNext = pKept;
#else
                *(HashListNode**)&pNode->Data = pKept;
#endif
                inewDeleteCount++;
                pKept = pNode;
                bKept = true;
                break;
            }
        }
        if (!bKept)
        {
            __int64 Key = pNode->Key;
#ifndef VIBLIVION
            *(HashListNode**)&pNode->Data = 0;
#endif
            pOwner->DeleteKey(Key);
            delete pNode;
        }
    }
    delete ppSnapshot;
    pDeleteHead = pKept;
    iDeleteCount = inewDeleteCount;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00433180 XB1.2.1 ? PC1.2 0x00432F60 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::LockFreeMapInterface::GetAt(UInt32 aiBucket, __int64 aKey, NiPointer<BSTask<__int64 > >& arData)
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
// FUNCTION PC1.2.1 0x00433380 XB1.2.1 0x8214C478 PC1.2 0x00433160 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::LockFreeMapInterface::RemoveAt(UInt32 aiBucket, __int64 aKey)
{
    bool bResult;
    MarkedPointer<HashListNode> UnmarkedNext;
    MarkedPointer<HashListNode> MarkedNext;
    for (;;)
    {
        if (!Find(aiBucket, aKey))
        {
            bResult = false;
            break;
        }
        UnmarkedNext.pPointer = Next.GetPointer();
        UnmarkedNext.SetMark(false);
        MarkedNext.pPointer = Next.GetPointer();
        MarkedNext.SetMark(true);
        if (!CompareAndSwapPtrEx((void* volatile*)&Current.GetPointer()->pNext, (void*)(intptr_t)MarkedNext, (void*)(intptr_t)UnmarkedNext))
            continue;
#ifdef VIBLIVION
        // The thread that unlinks the node releases the task in DeleteNode, as in Remove. Retail also released it
        // here, racing the DeleteNode of another thread's Find: both dropped a reference, and a finished tree
        // billboard was freed while still in the post-process queue (IOManager::UpdateQueue during a save load).
#else
        Current.GetPointer()->Data = 0;
#endif
        MarkedPointer<HashListNode> UnmarkedCurrent(Current.GetPointer());
        UnmarkedCurrent.SetMark(false);
        if (CompareAndSwapPtrEx((void* volatile*)pPrev, (void*)(intptr_t)UnmarkedNext, (void*)(intptr_t)UnmarkedCurrent))
            DeleteNode(Current.GetPointer());
        else
            Find(aiBucket, aKey);
        pOwner->DecrementCount();
        bResult = true;
        break;
    }
    ClearReferencedNodes();
    return bResult;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00432520 XB1.2.1 0x8214B7C0 PC1.2 0x004321C0 PC1.1 - PC1.0 - XB1.0 ?.
LockFreeMap<__int64, NiPointer<BSTask<__int64> > >::LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize)
{
    iCount = 0;
    iNumBuckets = auiNumBuckets;
    pBuckets = (MarkedPointer<HashListNode>*)new Bucket[auiNumBuckets];
    pReferencedNodes = (HashListNode**)new void*[auiMaxThreads * 3];
    iDeleteBatchSize = auiDeleteBatchSize;
    pInterfaceManager = new ThreadSpecificInterfaceManager(auiMaxThreads);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00432610 XB1.2.1 0x8214C208 PC1.2 0x004322B0 PC1.1 - PC1.0 - XB1.0 ?.
UInt32 TaskMap::GetBucketForKey(__int64 aKey)
{
    return (UInt32)aKey % iNumBuckets;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00432620 XB1.2.1 ? PC1.2 0x004322C0 PC1.1 - PC1.0 - XB1.0 ?.
__int64 TaskMap::CopyKey(__int64 aKey)
{
    return aKey;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00432630 XB1.2.1 0x8214C1E8 PC1.2 0x004322D0 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::IsKeyGreaterOrEqual(__int64 aKey1, __int64 aKey2)
{
    return aKey1 >= aKey2;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00432660 XB1.2.1 0x8214C1D0 PC1.2 0x00432300 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::IsKeyEqual(__int64 aKey1, __int64 aKey2)
{
    return aKey1 == aKey2;
}

// Loads the first live node after arKey in the bucket.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00432ED0 XB1.2.1 0x8214BA48 PC1.2 0x00432D20 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::LockFreeMapInterface::GetNext(UInt32 aiBucket, __int64& arKey, NiPointer<BSTask<__int64 > >& arData)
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

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00433ED0 XB1.2.1 0x8214C908 PC1.2 0x00433DD0 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::GetAt(__int64 aKey, NiPointer<BSTask<__int64 > >& arData)
{
    LockFreeMapInterface* pInterface = GetInterface();
    return pInterface->GetAt(pInterface->pOwner->GetBucketForKey(aKey), aKey, arData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004331F0 XB1.2.1 0x8214C6C0 PC1.2 0x00432FD0 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::LockFreeMapInterface::SetAt(UInt32 aiBucket, __int64 aKey, const NiPointer<BSTask<__int64 > >& arData, bool abReplaceExisting)
{
    bool bresult = true;
    HashListNode* pnode = 0;
    bool bFound = Find(aiBucket, aKey);
    if (!bFound)
    {
        do
        {
            if (!pnode)
                pnode = new HashListNode(pOwner->CopyKey(aKey), arData);
            MarkedPointer<HashListNode> UnmarkedCurrent(Current.GetPointer());
            MarkedPointer<HashListNode> UnmarkedNode(pnode);
            UnmarkedCurrent.SetMark(false);
            pnode->pNext = UnmarkedCurrent;
            UnmarkedNode.SetMark(false);
            if (CompareAndSwapPtrEx((void* volatile*)pPrev, (void*)(intptr_t)UnmarkedNode, (void*)(intptr_t)UnmarkedCurrent))
            {
                pOwner->IncrementCount();
                break;
            }
            bFound = Find(aiBucket, aKey);
        } while (!bFound);
    }
    if (bFound)
    {
        delete pnode;
        if (abReplaceExisting)
            Current.GetPointer()->Data = arData;
        else
            bresult = false;
    }
    ClearReferencedNodes();
    return bresult;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004334B0 XB1.2.1 0x8214C290 PC1.2 0x00433290 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::LockFreeMapInterface::Remove(UInt32 aiBucket, const NiPointer<BSTask<__int64 > >& arData)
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

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004338C0 XB1.2.1 0x8214C890 PC1.2 0x004336A0 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::SetAt(UInt32 aiBucket, __int64 aKey, NiPointer<BSTask<__int64 > > aValue, bool abReplace)
{
    return GetInterface()->SetAt(aiBucket, aKey, aValue, abReplace);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00433F20 XB1.2.1 0x8214C628 PC1.2 0x00433E20 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::SetAt(__int64 aKey, NiPointer<BSTask<__int64 > > aValue, bool abReplace)
{
    LockFreeMapInterface* pInterface = GetInterface();
    return pInterface->SetAt(pInterface->pOwner->GetBucketForKey(aKey), aKey, aValue, abReplace);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00433FD0 XB1.2.1 0x8214C410 PC1.2 0x00433ED0 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::RemoveAt(__int64 aKey)
{
    LockFreeMapInterface* pInterface = GetInterface();
    return pInterface->RemoveAt(pInterface->pOwner->GetBucketForKey(aKey), aKey);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00433820 XB1.2.1 0x8214C228 PC1.2 0x00433600 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::Remove(UInt32 aiBucket, NiPointer<BSTask<__int64 > > aValue)
{
    return GetInterface()->Remove(aiBucket, aValue);
}

// Loads the first live node of a bucket.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00431E10 XB1.2.1 0x8214B920 PC1.2 0x00431B10 PC1.1 - PC1.0 - XB1.0 ?.
bool TaskMap::LockFreeMapInterface::GetFirst(UInt32 aiBucket, __int64& arKey, NiPointer<BSTask<__int64 > >& arData)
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

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00433D70 XB1.2.1 0x8214BD98 PC1.2 0x00433C70 PC1.1 - PC1.0 - XB1.0 ?.
void TaskMap::RemoveAll(bool abCalledByDestructor)
{
    ThreadSpecificInterfaceManager* pManager = (ThreadSpecificInterfaceManager*)pInterfaceManager;
    if (!pManager)
        return;
    UInt32 imaxThreads = pManager->uiMaxThreads;
    TaskMap_DestroyInterfaces(pManager);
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


// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DACB0 XB1.2.1 ? PC1.2 0x009DA9D0 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A17BA0 XB1.2.1 ? PC1.2 0x00A178C0 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B048E4 XB1.2.1 ? PC1.2 0x00B048E4 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iPostProcessMilliseconds("iPostProcessMilliseconds:BackgroundLoad", 5);
// INIT PC1.2.1 0x009DAD10 XB1.2.1 ? PC1.2 0x009DAA30 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A17BD0 XB1.2.1 ? PC1.2 0x00A178F0 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B048EC XB1.2.1 ? PC1.2 0x00B048EC PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iPostProcessMillisecondsLoadingQueuedPriority("iPostProcessMillisecondsLoadingQueuedPriority:BackgroundLoad", 20);
// INIT PC1.2.1 0x009DAD70 XB1.2.1 ? PC1.2 0x009DAA90 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A17C00 XB1.2.1 ? PC1.2 0x00A17920 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B048F4 XB1.2.1 ? PC1.2 0x00B048F4 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iPostProcessMillisecondsEditor("iPostProcessMillisecondsEditor:BackgroundLoad", 50);

// GLOBAL PC1.2.1 0x00B33A08 XB1.2.1 ? PC1.2 0x00B33A08 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
__int64 iPerformanceCounterFrequency;

class IOManager;
// GLOBAL PC1.2.1 0x00B33A10 XB1.2.1 0x82AF122C PC1.2 0x00B33A10 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
IOManager* pIOManager;

// GetCount and GetThreadForTask are the base.
// BSTaskManager versions, in src/BSSystem/BSTaskManager.cpp.

// FUNCTION PC1.2.1 0x00434480 XB1.2.1 0x821496C8 PC1.2 0x00434380 PC1.1 - PC1.0 - XB1.0 ?.
IOManager::IOManager() : BSTaskManager<__int64 >(2, 1, 0x12)
{
    eLoadingQueuedPriority = IO_TASK_PRIORITY_COUNT;
    pPostProcessQueue = new LockFreeQueue<NiPointer<IOTask> >(3, 8);
    QueryPerformanceFrequency((LARGE_INTEGER*)&iPerformanceCounterFrequency);
    iIOManagerThreadID = pThreads[0]->GetThreadID();
}

// FUNCTION PC1.2.1 0x00434550 XB1.2.1 0x82149898 PC1.2 0x00434450 PC1.1 - PC1.0 - XB1.0 ?.
IOManager::~IOManager()
{
    delete pPostProcessQueue;
}

// FUNCTION PC1.2.1 0x004345E0 XB1.2.1 0x82149838 PC1.2 0x004344E0 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004341D0 XB1.2.1 0x8214A0C8 PC1.2 0x004340D0 PC1.1 - PC1.0 - XB1.0 ?.
void IOManager::CancelAllTasks()
{
    BSTaskManager<__int64 >::CancelAllTasks();
    pPostProcessQueue->RemoveAll(0);
}

// Stores a new key in a task and requeues it if it is waiting.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00432220 XB1.2.1 0x8214A600 PC1.2 0x00431F20 PC1.1 - PC1.0 - XB1.0 ?.
template <>
bool BSTaskManager<__int64 >::RequeueTask(BSTask<__int64 >* apTask, __int64 aNewKey)
{
    BS_TASK_STATE eState = apTask->GetState();
    if (eState == BS_TASK_STATE_PENDING)
    {
        apTask->Key = aNewKey;
        return true;
    }
    if (eState < BS_TASK_STATE_RUNNING && apTask->SwitchState(eState, BS_TASK_STATE_MOVING))
    {
        RemoveTask(apTask);
        apTask->Key = aNewKey;
        if (apTask->SwitchState(BS_TASK_STATE_MOVING, BS_TASK_STATE_PENDING))
            AddTask(apTask);
        return true;
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00432820 XB1.2.1 ? PC1.2 0x004324B0 PC1.1 - PC1.0 - XB1.0 ?.
bool IOManager::RequeueTask(IOTask* apTask, IO_TASK_PRIORITY aeNewPriority)
{
    __int64 ikey = (apTask->Key & 0xFFFFFFFFFF00FFFFi64) + (__int64)(SInt32)aeNewPriority * 0x10000;
    return BSTaskManager<__int64 >::RequeueTask(apTask, ikey);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00431F50 XB1.2.1 ? PC1.2 0x00431C50 PC1.1 - PC1.0 - XB1.0 ?.
void BSTaskThread::Pause()
{
#ifdef VIBLIVION
    if (bStopRequested)
        return;
#endif
    SignalSemaphore();
    WaitPauseSemaphore();
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x004322B0 XB1.2.1 0x8214A718 PC1.2 0x00431FB0 PC1.1 - PC1.0 - XB1.0 ?.
template <>
bool BSTaskManager<__int64 >::Pause()
{
    if (InterlockedIncrement(&iPauseCount) == 1)
    {
        while (iNumThreadsPaused)
            Sleep(1);
        for (UInt32 i = 0; i < iNumTaskThreads; i++)
        {
            BSTaskManagerThread<__int64 >* pThread = pThreads[i];
            pThread->Pause();
            InterlockedIncrement(&iNumThreadsPaused);
        }
        return true;
    }
    return false;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00432350 XB1.2.1 0x8214A830 PC1.2 0x00432050 PC1.1 - PC1.0 - XB1.0 ?.
template <>
bool BSTaskManager<__int64 >::Resume()
{
    if (iPauseCount && !InterlockedDecrement(&iPauseCount))
    {
        while (iNumThreadsPaused != iNumTaskThreads)
            Sleep(1);
        for (UInt32 i = 0; i < iNumTaskThreads; i++)
        {
            BSTaskManagerThread<__int64 >* pThread = pThreads[i];
            pThread->Resume();
            InterlockedDecrement(&iNumThreadsPaused);
        }
        return true;
    }
    return false;
}

// FUNCTION PC1.2.1 F0x00439000 XB1.2.1 ? PC1.2 F0x00438E80 PC1.1 F0x00432680 PC1.0 F0x00432730 XB1.0 ?.
// FUNCTION PC1.2.1 0x00436500 XB1.2.1 ? PC1.2 0x00436290 PC1.1 - PC1.0 - XB1.0 ?.
IOTask::IOTask(IO_TASK_PRIORITY aePriority) throw()
{
    SetPriority(aePriority);
}

// GLOBAL PC1.2.1 0x00B33A14 XB1.2.1 ? PC1.2 0x00B33A14 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
volatile LONG IOTask::iStaticCounter;

// GLOBAL PC1.2.1 0x00B33A18 XB1.2.1 ? PC1.2 0x00B33A18 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
volatile LONG IOTask::iStaticOffset;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00436560 XB1.2.1 ? PC1.2 0x004362F0 PC1.1 - PC1.0 - XB1.0 ?.
void IOTask::SetKey(char acFileIndex, UInt32 aiOffset, UInt8 acPriority, UInt16 asCounter)
{
    Key = (((__int64)acFileIndex * 0x100000000i64 + aiOffset) * 0x100 + acPriority) * 0x10000 + asCounter;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004365F0 XB1.2.1 0x82159F88 PC1.2 0x00436380 PC1.1 - PC1.0 - XB1.0 ?.
void IOTask::GenerateKey()
{
    UInt16 usCount = GetNextCounter();
    SetKey(2, GetNextOffset(), GetPriority(), usCount);
}

// Tasks at or above the current priority are queued as top priority; the key
// count is bumped until the key is unique.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004320A0 XB1.2.1 0x82149AF8 PC1.2 0x00431DA0 PC1.1 - PC1.0 - XB1.0 ?.
bool IOManager::AddTask(BSTask<__int64 >* apTask)
{
    IOTask* pioTask = (IOTask*)apTask;
    if (eLoadingQueuedPriority != IO_TASK_PRIORITY_COUNT && pioTask->GetPriority() <= (SInt32)eLoadingQueuedPriority)
        pioTask->SetPriority(0);
    pioTask->GenerateKey();
    while (!BSTaskManager<__int64 >::AddTask(pioTask))
        pioTask->IncrementCounter();
    return true;
}

// GLOBAL PC1.2.1 0x00B048E4 XB1.2.1 ? PC1.2 0x00B048E4 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iPostProcessMilliseconds;
// GLOBAL PC1.2.1 0x00B048EC XB1.2.1 ? PC1.2 0x00B048EC PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iPostProcessMillisecondsLoadingQueuedPriority;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00433590 XB1.2.1 0x82149918 PC1.2 0x00433370 PC1.1 - PC1.0 - XB1.0 ?.
void IOManager::UpdateQueue()
{
#ifdef VIBLIVION
    bool bWork = pPostProcessQueue->GetCount() || pModelLoader->pAttachDistant3DTaskQueue->GetCount();
    // Attaching now would wait on the render thread; Main.cpp reruns it.
    if (bWork && g_bIOFrameStart && RenderThreadBusyOnMain())
    {
        g_bIOPostProcessDeferred = true;
        return;
    }
    g_bIOPostProcessDeferred = false;  // any run serves it
    // Before the budget: a render thread wait counted in it leaves one load a frame ("Loading area..." stall).
    if (bWork)
        RenderThreadTouch(RT_TOUCH_LOADS);
#endif
    LARGE_INTEGER imaxTime;
    QueryPerformanceCounter(&imaxTime);
    if (eLoadingQueuedPriority == IO_TASK_PRIORITY_COUNT)
        imaxTime.QuadPart += (__int64)iPostProcessMilliseconds.uValue.u * iPerformanceCounterFrequency / 1000;
    else
        imaxTime.QuadPart += (__int64)iPostProcessMillisecondsLoadingQueuedPriority.uValue.u * iPerformanceCounterFrequency / 1000;
    pModelLoader->UpdateAttachDistant3DQueue();
    NiPointer<IOTask> sptask = pPostProcessQueue->Pop();
#ifdef VIBLIVION
    if (sptask)
        RenderThreadTouch(RT_TOUCH_LOADS);  // render thread: finished loads attach to and change the scene it is drawing
#endif
    while (sptask)
    {
        sptask->PostProcess();
        pModelLoader->DoNothing();
        LARGE_INTEGER icurrentTime;
        QueryPerformanceCounter(&icurrentTime);
        if (icurrentTime.QuadPart >= imaxTime.QuadPart)
        {
            sptask = 0;
            break;
        }
        sptask = pPostProcessQueue->Pop();
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00432860 XB1.2.1 0x82149FD8 PC1.2 0x004324F0 PC1.1 - PC1.0 - XB1.0 ?.
void IOManager::Pause()
{
    if (BSTaskManager<__int64 >::Pause())
        pModelLoader->PauseBackgroundCloning();
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00432890 XB1.2.1 0x8214A050 PC1.2 0x00432520 PC1.1 - PC1.0 - XB1.0 ?.
void IOManager::Resume()
{
    if (BSTaskManager<__int64 >::Resume())
        pModelLoader->ResumeBackgroundCloning();
}

// Loading flag bit 11.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsLoadingSaveGame()
{
    return pSaveLoadGame->GetSaveGameLoading();
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Raises the IO priority and runs the queue until every task up to it is done,
// showing the progress on the loading screen.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00434020 XB1.2.1 0x82149BC8 PC1.2 0x00433F20 PC1.1 - PC1.0 - XB1.0 -.
void IOManager::LoadQueuedPriority(IO_TASK_PRIORITY aePriority)
{
    IOManager* pManager = (IOManager*)this;
    if (!pManager->GetCount() && !pManager->pPostProcessQueue->GetCount() &&
        !pModelLoader->GetBackgroundCloningCount())
    {
        pManager->eLoadingQueuedPriority = IO_TASK_PRIORITY_COUNT;
        return;
    }
    {
        pManager->eLoadingQueuedPriority = aePriority;
        pManager->RequeuePrioritiesToNewPriority(aePriority, IO_TASK_PRIORITY_CRITICAL);
        UInt32 uiSum = pManager->GetQueuedCount(aePriority);
        UInt32 uiQueued = pManager->pPostProcessQueue->GetCount();
        BackgroundCloneThread* pClone = pModelLoader->pBackgroundCloneThread;
        UInt32 iloadCount = pClone->iRunningCount + (pClone->pCloneReferencesQueue->GetCount() + uiSum) + uiQueued;
        UInt32 icurrentCount = iloadCount;
        if (icurrentCount)
        {
            float fStart = (float)iloadCount;
            do
            {
                float fpercent = (float)(iloadCount - icurrentCount) / fStart * 100.0;
                if (pSaveLoadGame->GetLoading() && IsLoadingSaveGame())
                    pSaveLoadGame->UpdateLoadingSequence(2, fpercent);
                else
                    Interface::LoadingPercent(Interface::eLoadingCellModels, fpercent);
                UInt32 uiTasks = pManager->GetCount();
                if (uiTasks > pManager->pPostProcessQueue->GetCount())
#ifdef VIBLIVION
                    Sleep(1);    // was 50 ms per poll while loader tasks run
#else
                    Sleep(50);
#endif
                pManager->UpdateQueue();
                uiSum = pManager->GetQueuedCount(aePriority);
                uiQueued = pManager->pPostProcessQueue->GetCount();
                pClone = pModelLoader->pBackgroundCloneThread;
                icurrentCount = pClone->iRunningCount + (pClone->pCloneReferencesQueue->GetCount() + uiSum) + uiQueued;
            } while (icurrentCount);
        }
    }
    pManager->eLoadingQueuedPriority = IO_TASK_PRIORITY_COUNT;
}
#endif

typedef LockFreeQueue<NiPointer<IOTask> > IOTaskQueue;
typedef IOTaskQueue::LockFreeQueueNode IOTaskNode;
typedef IOTaskQueue::LockFreeQueueInterface IOTaskQueueInterface;

// Name src: OR PDB. Deletes every thread interface after draining its parked nodes
// FUNCTION PC1.2.1 0x004330A0 XB1.2.1 0x8214B6F8 PC1.2 0x0043AAC0 PC1.1 - PC1.0 - XB1.0 ?.
ThreadSpecificInterfaceManager::~ThreadSpecificInterfaceManager()
{
    for (UInt32 i = 0; i < uiMaxThreads; i++)
    {
        IOTaskQueueInterface* volatile pEntry = (IOTaskQueueInterface*)pEntries[i].pInterface;
        IOTaskQueueInterface* volatile pDelete = pEntry;
        if (pDelete)
        {
            IOTaskQueueInterface* pCurrent = pDelete;
            pCurrent->~IOTaskQueueInterface();
            operator delete(pCurrent);
        }
    }
    operator delete(pEntries);
    TlsFree(dwTlsIndex);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00432740 XB1.2.1 0x8214BEF8 PC1.2 0x00438DA0 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
void LockFreeQueue<T>::LockFreeQueueInterface::ScanForDeletedNodes()
{
    UInt32 ireferencedNodeCount = pQueue->GetMaxThreads();
    ireferencedNodeCount += ireferencedNodeCount;
    LockFreeQueueNode** ppSnapshot = new LockFreeQueueNode*[ireferencedNodeCount];
    memcpy(ppSnapshot, pQueue->pReferencedNodes, ireferencedNodeCount * sizeof(LockFreeQueueNode*));
    LockFreeQueueNode* pKept = 0;
    UInt32 inewDeleteCount = 0;
    while (pDeletedList)
    {
        LockFreeQueueNode* pNode = pDeletedList;
        pDeletedList = *(LockFreeQueueNode**)&pNode->Data;
        bool found = false;
        for (UInt32 i = 0; i < ireferencedNodeCount; ++i)
        {
            if (pNode == ppSnapshot[i])
            {
                found = true;
                break;
            }
        }
        if (found)
        {
            *(LockFreeQueueNode**)&pNode->Data = pKept;
            inewDeleteCount++;
            pKept = pNode;
        }
        else
        {
            pNode->Data.m_pObject = 0;
            delete pNode;
        }
    }
    operator delete(ppSnapshot);
    pDeletedList = pKept;
    uiDeletedCount = inewDeleteCount;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004329A0 XB1.2.1 ? PC1.2 0x0043A270 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
void LockFreeQueue<T>::LockFreeQueueInterface::DeleteNode(LockFreeQueueNode* apNode)
{
    apNode->Data = 0;
    *(LockFreeQueueNode**)&apNode->Data = pDeletedList;
    uiDeletedCount++;
    pDeletedList = apNode;
    if (uiDeletedCount == pQueue->iDeleteBatchSize)
        ScanForDeletedNodes();
}

// Folded with the same function of the other queue types and of LockFreeMap.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004324D0 XB1.2.1 0x82157E18 PC1.2 0x004386D0 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
void* LockFreeQueue<T>::AllocateInterface(UInt32 aiNum)
{
    return new LockFreeQueueInterface(this, &pReferencedNodes[aiNum * 2],
        &pReferencedNodes[aiNum * 2 + 1]);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004324C0 XB1.2.1 0x82157F08 PC1.2 0x004BCE70 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
void LockFreeQueue<T>::IncrementCount()
{
    InterlockedIncrement(&iCount);
}

template void IOTaskQueueInterface::DeleteNode(IOTaskNode* apNode);

// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <>
inline NiPointer<QueuedReference>& NiPointer<QueuedReference>::operator=(const NiPointer<QueuedReference>& arOther)
{
    if (m_pObject != arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->DecRefCount();
        m_pObject = arOther.m_pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    return *this;
}

typedef LockFreeMap<char const *, Model * > ModelMap;
typedef ModelMap::HashListNode ModelMapNode;

// Pointer without the deletion mark.
typedef LockFreeMap<TESObjectREFR *, NiPointer<QueuedReference > > RefMap;
typedef RefMap::HashListNode RefMapNode;

// The reference-map destructor has the same body, but a different vtable.

typedef LockFreeMap<__int64, NiPointer<BSTask<__int64 > > > TaskMap;
typedef TaskMap::HashListNode TaskMapNode;

// Drains and frees every thread interface of the map.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00433110 XB1.2.1 0x8214C068 PC1.2 0x00432EF0 PC1.1 - PC1.0 - XB1.0 ?.
void __fastcall TaskMap_DestroyInterfaces(ThreadSpecificInterfaceManager* apManager)
{
    for (UInt32 i = 0; i < apManager->uiMaxThreads; i++)
    {
        TaskMap::LockFreeMapInterface* volatile pEntry = (TaskMap::LockFreeMapInterface*)apManager->pEntries[i].pInterface;
        TaskMap::LockFreeMapInterface* volatile pDelete = pEntry;
        if (pDelete)
        {
            TaskMap::LockFreeMapInterface* pCur = pDelete;
            while (pCur->iDeleteCount)
                pCur->ScanForDeletedNodes();
            operator delete(pCur);
        }
    }
    operator delete(apManager->pEntries);
    TlsFree(apManager->dwTlsIndex);
}

// FUNCTION PC1.2.1 0x00439000 XB1.2.1 - PC1.2 0x00438E80 PC1.1 0x00432680 PC1.0 0x00432730 XB1.0 ?.

#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "TESShared/FileIO/BSFileLoader.h"
// Turns archive requests on or off under the request lock (TES::ReloadGridCells enables them).
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004326A0 PC1.0 0x00432750 XB1.0 ?.
void BSFileLoader::SetRequestsEnabled(bool abValue)
{
    kLock180.Lock();
    bRequestsEnabled = abValue;
    kLock180.Unlock();
}
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00433A40 XB1.2.1 0x82149E98 PC1.2 0x00433820 PC1.1 - PC1.0 - XB1.0 ?.
void IOManager::RequeuePrioritiesToNewPriority(IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority)
{
    if (aeOldPriority > aeNewPriority)
    {
        if (BSTaskManager<__int64 >::Pause())
            pModelLoader->PauseBackgroundCloning();
        BSTaskManagerIterator<__int64 > iterator;
        iterator.SetBucket((aeNewPriority + 1) * 3);
        while (!(iterator.cFlags & 2))
        {
            __int64 ikey = 0;
            NiPointer<BSTask<__int64 > > sptask;
            if (GetNext(iterator, ikey, sptask, true))
            {
                if ((UInt8)(ikey >> 16) > aeOldPriority)
                    break;
                ((IOTask*)(BSTask<__int64 >*)sptask)->Requeue(aeNewPriority);
            }
        }
        if (BSTaskManager<__int64 >::Resume())
            pModelLoader->ResumeBackgroundCloning();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void IOTask::IncrementCounter()
{
    Key = (Key & 0xFFFFFFFFFFFF0000i64) + GetNextCounter();
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "TESShared/IOInterface.h"

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432150 PC1.0 0x00432200 XB1.0 ?.
UInt32 BackgroundTask::PollFinished()
{
    UInt32 eState = uiState;
    if (eState == 1 || eState == 2)
    {
        if (kSemaphore.GetCount() > 0)
        {
            kSemaphore.Wait();
            Finish();
            uiState = 0;
            if (eState == 2)
                Cleanup();
        }
    }
    return uiState;
}

// Name src: inferred
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432290 PC1.0 0x00432340 XB1.0 ?.
bool BackgroundTaskManager::IsQueueThread()
{
    return GetCurrentThreadId() == GetThreadID();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432470 PC1.0 0x00432520 XB1.0 ?.
void BackgroundTask::WaitFinished()
{
    if (GetCurrentThreadId() != BackgroundTaskManager::Get()->GetThreadID())
    {
        UInt32 eState = uiState;
        if (eState == 1 || eState == 2)
        {
            kSemaphore.Wait();
            Finish();
            uiState = 0;
            if (eState == 2)
                Cleanup();
        }
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004324E0 PC1.0 0x00432590 XB1.0 ?.
void BackgroundTask::WaitAndComplete()
{
    if (GetCurrentThreadId() != BackgroundTaskManager::Get()->GetThreadID())
    {
        if (uiState == 1 || uiState == 2)
        {
            kSemaphore.Wait();
            Finish();
            uiState = 0;
            Cleanup();
        }
    }
}

// FUNCTION PC1.2.1 F0x00439000 XB1.2.1 - PC1.2 F0x00438E80 PC1.1 0x00432680 PC1.0 0x00432730 XB1.0 ?.

// Name src: inferred
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004321B0 PC1.0 0x00432260 XB1.0 ?.
BackgroundTaskManager::BackgroundTaskManager()
    : BackgroundLoader(true, 0, 0x400, 0x400, 0x400), pCurrentTask(0)
{
    memset(apQueue, 0, sizeof(apQueue));
    uiHead = 0;
    uiTail = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432230 PC1.0 0x004322E0 XB1.0 ?.
BackgroundTaskManager::~BackgroundTaskManager()
{
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x007DB010 XB1.2.1 F0x8271DD10 PC1.2 F0x007EA010 PC1.1 0x004322B0 PC1.0 0x00432360 XB1.0 ?.
void BackgroundTaskManager::AddTask(BackgroundTask* apTask)
{
    BackgroundLoadActivate("IOManager", 2);
    if (GetCurrentThreadId() == GetThreadID())
    {
        apTask->uiState = 1;
        apTask->Run();
        apTask->kSemaphore.Signal();
        return;
    }
    EnterCriticalSection("na");
    WaitEndSemaphore();
    apTask->uiState = 1;
    kQueueLock.Enter("na");
    apQueue[uiHead] = apTask;
    uiHead = (uiHead + 1) & 0x3FF;
    kQueueLock.Leave();
    BackgroundLoadBegin();
    LeaveCriticalSection();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432370 PC1.0 0x00432420 XB1.0 ?.
void BackgroundTaskManager::RunNextTask()
{
    kQueueLock.Enter("na");
    pCurrentTask = apQueue[uiTail];
    apQueue[uiTail] = 0;
    uiTail = (uiTail + 1) & 0x3FF;
    kQueueLock.Leave();
    if (pCurrentTask)
    {
        if (pCurrentTask->uiState != 2)
            pCurrentTask->Run();
        pCurrentTask->kSemaphore.Signal();
    }
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004323F0 PC1.0 0x004324A0 XB1.0 ? IOManager::`scalar deleting destructor'.

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432410 PC1.0 0x004324C0 XB1.0 ?.
BackgroundTaskManager* BackgroundTaskManager::Get()
{
    static BackgroundTaskManager kManager;
    return &kManager;
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x0049F450 XB1.2.1 ? PC1.2 F0x0049F2D0 PC1.1 0x00497A00 PC1.0 0x00497B00 XB1.0 ?.
IOLock::IOLock()
{
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x0049F460 XB1.2.1 ? PC1.2 F0x0049F2E0 PC1.1 0x00497A10 PC1.0 0x00497B10 XB1.0 ?.
IOLock::~IOLock()
{
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x0049F470 XB1.2.1 ? PC1.2 F0x0049F2F0 PC1.1 0x00497A20 PC1.0 0x00497B20 XB1.0 ?.
void IOLock::Lock()
{
    Enter("na");
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00497A30 PC1.0 0x00497B30 XB1.0 ?.
void IOLock::Unlock()
{
    Leave();
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004324C0 XB1.2.1 0x82157F08 PC1.2 F0x004BCE70 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<AnimIdle*,NiPointer<QueuedAnimIdle> >::IncrementCount()
{
    InterlockedIncrement((volatile LONG*)&iCount);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004324C0 XB1.2.1 0x82157F08 PC1.2 F0x004BCE70 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<TESObjectREFR*,BSTreeNode*>::IncrementCount()
{
    InterlockedIncrement((volatile LONG*)&iCount);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004324C0 XB1.2.1 0x82157F08 PC1.2 F0x004BCE70 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<TESObjectREFR*,NiPointer<QueuedHelmet> >::IncrementCount()
{
    InterlockedIncrement((volatile LONG*)&iCount);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004324C0 XB1.2.1 0x82157F08 PC1.2 F0x004BCE70 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<TESObjectREFR*,NiPointer<QueuedReference> >::IncrementCount()
{
    InterlockedIncrement((volatile LONG*)&iCount);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004324C0 XB1.2.1 0x82157F08 PC1.2 F0x004BCE70 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<const char*,KFModel*>::IncrementCount()
{
    InterlockedIncrement((volatile LONG*)&iCount);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004324C0 XB1.2.1 0x82157F08 PC1.2 F0x004BCE70 PC1.1 - PC1.0 - XB1.0 ?.
void LockFreeMap<const char*,Model*>::IncrementCount()
{
    InterlockedIncrement((volatile LONG*)&iCount);
}
