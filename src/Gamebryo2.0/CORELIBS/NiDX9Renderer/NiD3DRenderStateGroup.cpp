// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DRenderStateGroup.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPool.h"
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

// Donor: Gamebryo 2.3 NiD3DRenderStateGroup.cpp.

// GLOBAL PC1.2.1 0x00B427A0 XB1.2.1 ? PC1.2 0x00BA3B20 PC1.1 0x00B00DC0 PC1.0 0x00AE7140 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiD3DRenderer* NiD3DRenderStateGroup::ms_pkD3DRenderer;
// GLOBAL PC1.2.1 0x00B427A4 XB1.2.1 ? PC1.2 0x00BA3B24 PC1.1 0x00B00DC4 PC1.0 0x00AE7144 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiD3DRenderState* NiD3DRenderStateGroup::ms_pkD3DRenderState;
// GLOBAL PC1.2.1 0x00B427A8 XB1.2.1 0x82A847A0 PC1.2 0x00BA3B28 PC1.1 0x00B00DC8 PC1.0 0x00AE7148 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiTObjectPool<NiD3DRenderStateGroup>* NiD3DRenderStateGroup::ms_pkRenderStateGroupPool;
// GLOBAL PC1.2.1 0x00B427AC XB1.2.1 0x82A8465C PC1.2 0x00BA3B2C PC1.1 0x00B00DCC PC1.0 0x00AE714C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiTObjectPool<NiD3DRenderStateGroup::NiD3DRSEntry>* NiD3DRenderStateGroup::ms_pkRenderStateEntryPool;

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00772690 XB1.2.1 ? PC1.2 0x008AB4D0 PC1.1 0x006D7420 PC1.0 0x006D74D0 XB1.0 ?.
NiD3DRenderStateGroup::NiD3DRSEntry::NiD3DRSEntry()
    : m_uiRenderState(0), m_uiValue(0), m_pkNext(0), m_pkPrev(0)
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007726A0 XB1.2.1 ? PC1.2 0x008AB4E0 PC1.1 0x006D7430 PC1.0 0x006D74E0 XB1.0 ?.
NiD3DRenderStateGroup::NiD3DRenderStateGroup()
    : m_bRendererOwned(false), m_uiStateCount(0), m_pkRenderStates(0),
      m_uiSavedStateCount(0), m_pkSavedRenderStates(0)
{
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00772940 XB1.2.1 ? PC1.2 0x008AB780 PC1.1 0x006D76B0 PC1.0 0x006D7760 XB1.0 ?.
void NiD3DRenderStateGroup::SetD3DRenderer(NiD3DRenderer* pkD3DRenderer)
{
    ms_pkD3DRenderer = pkD3DRenderer;
    if (ms_pkD3DRenderer)
        ms_pkD3DRenderState = ms_pkD3DRenderer->m_pkD3DRenderState;
    else
        ms_pkD3DRenderState = 0;
}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiTPool -> NiTObjectPool; NiTPool -> NiTObjectPool).
// FUNCTION PC1.2.1 0x00772970 XB1.2.1 0x825CA178 PC1.2 0x008AB7B0 PC1.1 0x006D76E0 PC1.0 0x006D7790 XB1.0 ?.
void NiD3DRenderStateGroup::InitializePools()
{
    ms_pkRenderStateGroupPool = new NiTObjectPool<NiD3DRenderStateGroup>;
    ms_pkRenderStateEntryPool = 
        new NiTObjectPool<NiD3DRenderStateGroup::NiD3DRSEntry>(16);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00772B20 XB1.2.1 0x825CA3D8 PC1.2 0x008AB960 PC1.1 0x006D78F0 PC1.0 0x006D7940 XB1.0 ?.
void NiD3DRenderStateGroup::ShutdownPools()
{
    delete ms_pkRenderStateGroupPool;
    delete ms_pkRenderStateEntryPool;
}

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00772BB0 XB1.2.1 0x825CA538 PC1.2 0x008AB9F0 PC1.1 0x006D7980 PC1.0 0x006D79D0 XB1.0 ?.
NiD3DRenderStateGroup::~NiD3DRenderStateGroup()
{
    // Release the entries
    NiD3DRSEntry* pkCurr;
    NiD3DRSEntry* pkNext;

    pkCurr = m_pkRenderStates;
    while (pkCurr)
    {
        pkNext = pkCurr->GetNext();
        ms_pkRenderStateEntryPool->ReleaseObject(pkCurr);
        pkCurr = pkNext;
    }

    pkCurr = m_pkSavedRenderStates;
    while (pkCurr)
    {
        pkNext = pkCurr->GetNext();
        ms_pkRenderStateEntryPool->ReleaseObject(pkCurr);
        pkCurr = pkNext;
    }

    m_pkRenderStates = 0;
    m_pkSavedRenderStates = 0;
#ifdef VIBLIVION
    FindInvalidate();
#endif
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00772CD0 XB1.2.1 0x825CA6A8 PC1.2 0x008ABB10 PC1.1 0x006D7A90 PC1.0 0x006D7AE0 XB1.0 ?.
void NiD3DRenderStateGroup::SetRenderState(UInt32 uiRenderState, UInt32 uiValue, bool bSave)
{
    NiD3DRSEntry* pkRSEntry;
    bool bInSave = false;
    pkRSEntry = FindRenderStateEntry(uiRenderState, bInSave);
#ifdef VIBLIVION
    // An equal write leaves the group and its stamp alone.
    if (pkRSEntry && pkRSEntry->GetValue() == uiValue && bInSave == bSave)
        return;
    m_uiTes4Stamp = ++NiD3DRenderState::ms_uiStateStamp;
#endif
    if (pkRSEntry)
    {
        pkRSEntry->SetValue(uiValue);
        if (bInSave != bSave)
        {
            // Flip it to the other list
            if (bInSave)
            {
                RemoveRSEntryFromSavedList(pkRSEntry);
                InsertRSEntryIntoNoSaveList(pkRSEntry);
            }
            else
            {
                RemoveRSEntryFromNoSaveList(pkRSEntry);
                InsertRSEntryIntoSavedList(pkRSEntry);
            }
        }

        return;
    }

    // Wasn't in either... get an entry and add it
    pkRSEntry = ms_pkRenderStateEntryPool->GetFreeObject();
    assert(pkRSEntry);
    pkRSEntry->SetNext(NULL);
    pkRSEntry->SetPrev(NULL);
    pkRSEntry->SetRenderState(uiRenderState);
    pkRSEntry->SetValue(uiValue);
    if (bSave)
        InsertRSEntryIntoSavedList(pkRSEntry);
    else
        InsertRSEntryIntoNoSaveList(pkRSEntry);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiD3DRenderStateGroup::GetRenderState(UInt32 renderState, UInt32& value, bool& save)
{
    NiD3DRSEntry* entry = FindRenderStateEntry(renderState, save);
    if (entry)
    {
        value = entry->GetValue();
        return true;
    }
    return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007726C0 XB1.2.1 ? PC1.2 0x008AB500 PC1.1 0x006D7450 PC1.0 0x006D7500 XB1.0 ?.
UInt32 NiD3DRenderStateGroup::SetRenderStates()
{
    assert(ms_pkD3DRenderState);

#ifdef VIBLIVION
    // Skip the replay when this unchanged group was the last applied and no render state has changed since.
    static const NiD3DRenderStateGroup* s_pkLast;
    static UInt32 s_uiLastGroupStamp, s_uiLastStateStamp;
    const bool bStamp = !m_pkSavedRenderStates;
    if (bStamp && s_pkLast == this && s_uiLastGroupStamp == m_uiTes4Stamp &&
        s_uiLastStateStamp == NiD3DRenderState::ms_uiRenderStateStamp)
        return NISHADERERR_OK;
    struct Record
    {
        const NiD3DRenderStateGroup* p;
        bool b;
        ~Record()
        {
            s_pkLast = b ? p : 0;
            s_uiLastGroupStamp = p->m_uiTes4Stamp;
            s_uiLastStateStamp = NiD3DRenderState::ms_uiRenderStateStamp;
        }
    } kRecord{this, bStamp};
#endif
    NiD3DRSEntry* pkRSEntry;

    pkRSEntry = m_pkRenderStates;
    while (pkRSEntry)
    {
        ms_pkD3DRenderState->SetRenderState(
            (D3DRENDERSTATETYPE)pkRSEntry->GetRenderState(), 
            pkRSEntry->GetValue());

        pkRSEntry = pkRSEntry->GetNext();
    }

    pkRSEntry = m_pkSavedRenderStates;
    while (pkRSEntry)
    {
        ms_pkD3DRenderState->SetRenderState(
            (D3DRENDERSTATETYPE)pkRSEntry->GetRenderState(), 
            pkRSEntry->GetValue(), true);

        pkRSEntry = pkRSEntry->GetNext();
    }

    return NISHADERERR_OK;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00772720 XB1.2.1 ? PC1.2 0x008AB560 PC1.1 0x006D74B0 PC1.0 0x006D7560 XB1.0 ?.
UInt32 NiD3DRenderStateGroup::RestoreRenderStates()
{
    assert(ms_pkD3DRenderState);

    NiD3DRSEntry* pkRSEntry;

    pkRSEntry = m_pkSavedRenderStates;
    while (pkRSEntry)
    {
        ms_pkD3DRenderState->RestoreRenderState(
            (D3DRENDERSTATETYPE)pkRSEntry->GetRenderState());

        pkRSEntry = pkRSEntry->GetNext();
    }

    return NISHADERERR_OK;
}

// FUNCTION PC1.2.1 0x00772870 XB1.2.1 0x825C9FB0 PC1.2 0x008AB6B0 PC1.1 0x006D7600 PC1.0 0x006D76B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x007728D0 XB1.2.1 0x825CA0E8 PC1.2 0x008AB710 PC1.1 0x006D7650 PC1.0 0x006D7700 XB1.0 ?.
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007729E0 XB1.2.1 0x825CA238 PC1.2 0x008AB820 PC1.1 0x006D7750 PC1.0 0x006D7800 XB1.0 ?.
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00772A80 XB1.2.1 0x825CA308 PC1.2 0x008AB8C0 PC1.1 0x006D77F0 PC1.0 0x006D78A0 XB1.0 ?.
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00772DF0 XB1.2.1 0x825CCA58 PC1.2 0x008ABC30 PC1.1 0x006D7BC0 PC1.0 0x006D7C10 XB1.0 ?.
NiD3DRenderStateGroup* NiD3DRenderStateGroup::GetFreeRenderStateGroup()
{
    NiD3DRenderStateGroup* pkGroup = 
        ms_pkRenderStateGroupPool->GetFreeObject();

    if (!pkGroup->m_bRendererOwned)
    {
        // If the renderer owns this pass, it is part of the NiD3DPass pool
        pkGroup->m_bRendererOwned = true;
    }

    return pkGroup;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00772E30 XB1.2.1 0x825CA888 PC1.2 0x008ABC70 PC1.1 0x006D7C10 PC1.0 0x006D7C60 XB1.0 ?.
void NiD3DRenderStateGroup::ReleaseRenderStateGroup(NiD3DRenderStateGroup* pkGroup)
{
    if (!pkGroup || !pkGroup->m_bRendererOwned)
    {
        delete pkGroup;
        return;
    }
#ifdef VIBLIVION
    pkGroup->m_uiTes4Stamp = ++NiD3DRenderState::ms_uiStateStamp;
#endif

    // Release any entries
    NiD3DRSEntry* pkEntry;
    NiD3DRSEntry* pkNext;

    pkEntry = pkGroup->m_pkRenderStates;
    while (pkEntry)
    {
        pkNext = pkEntry->GetNext();
        ms_pkRenderStateEntryPool->ReleaseObject(pkEntry);
        pkEntry = pkNext;
    }
    pkGroup->m_pkRenderStates = 0;
    pkGroup->m_uiStateCount = 0;

    pkEntry = pkGroup->m_pkSavedRenderStates;
    while (pkEntry)
    {
        pkNext = pkEntry->GetNext();
        ms_pkRenderStateEntryPool->ReleaseObject(pkEntry);
        pkEntry = pkNext;
    }
    pkGroup->m_pkSavedRenderStates = 0;
    pkGroup->m_uiSavedStateCount = 0;
#ifdef VIBLIVION
    pkGroup->FindInvalidate();
#endif

    ms_pkRenderStateGroupPool->ReleaseObject(pkGroup);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00772750 XB1.2.1 ? PC1.2 0x008AB590 PC1.1 0x006D74E0 PC1.0 0x006D7590 XB1.0 ?.
void NiD3DRenderStateGroup::RemoveRSEntryFromNoSaveList(NiD3DRSEntry* pkEntry)
{
    // The assumption is that the entry has already been determined
    // to be in the no save list!
    NiD3DRSEntry* pkNext = pkEntry->GetNext();
    NiD3DRSEntry* pkPrev = pkEntry->GetPrev();

    if (pkNext)
        pkNext->SetPrev(pkPrev);
    if (pkPrev)
        pkPrev->SetNext(pkNext);

    if (pkEntry == m_pkRenderStates)
    {
        assert(!pkPrev);
        m_pkRenderStates = pkNext;
    }

    m_uiStateCount--;

    // Clear the entry just for safety?
    pkEntry->SetNext(0);
    pkEntry->SetPrev(0);
#ifdef VIBLIVION
    FindInvalidate();
#endif
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00772790 XB1.2.1 ? PC1.2 0x008AB5D0 PC1.1 0x006D7520 PC1.0 0x006D75D0 XB1.0 ?.
void NiD3DRenderStateGroup::RemoveRSEntryFromSavedList(NiD3DRSEntry* pkEntry)
{
    // The assumption is that the entry has already been determined
    // to be in the saved list!
    NiD3DRSEntry* pkNext = pkEntry->GetNext();
    NiD3DRSEntry* pkPrev = pkEntry->GetPrev();

    if (pkNext)
        pkNext->SetPrev(pkPrev);
    if (pkPrev)
        pkPrev->SetNext(pkNext);

    if (pkEntry == m_pkSavedRenderStates)
    {
        assert(!pkPrev);
        m_pkSavedRenderStates = pkNext;
    }

    m_uiSavedStateCount--;

    // Clear the entry just for safety?
    pkEntry->SetNext(0);
    pkEntry->SetPrev(0);
#ifdef VIBLIVION
    FindInvalidate();
#endif
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007727D0 XB1.2.1 ? PC1.2 0x008AB610 PC1.1 0x006D7560 PC1.0 0x006D7610 XB1.0 ?.
NiD3DRenderStateGroup::NiD3DRSEntry*
NiD3DRenderStateGroup::FindRenderStateEntry(UInt32 uiState, bool& bInSaveList)
{
#ifdef VIBLIVION
    if (!m_bFindValid)
        FindBuild();
    if (!m_bFindLinear)
    {
        UInt32 uiTag = uiState + 1;
        for (UInt32 i = (uiState * 0x9E3779B1u) >> 27;; i = (i + 1) & (kFindSlots - 1))
        {
            UInt32 uiSlot = m_auiFindState[i];
            if (uiSlot == uiTag || !uiSlot)
            {
                NiD3DRSEntry* pkFound = uiSlot ? m_apFindEntry[i] : 0;
                if (pkFound)
                    bInSaveList = ((m_uiFindSaved >> i) & 1) != 0;
                return pkFound;
            }
        }
    }
    return FindLinear(uiState, bInSaveList);
}

// The list search, as retail.
NiD3DRenderStateGroup::NiD3DRSEntry*
NiD3DRenderStateGroup::FindLinear(UInt32 uiState, bool& bInSaveList)
{
#endif
    NiD3DRSEntry* pkCheckEntry;
    
    // Check the no-save list first.
    pkCheckEntry = m_pkRenderStates;
    while (pkCheckEntry)
    {
        if (pkCheckEntry->GetRenderState() == uiState)
        {
            bInSaveList = false;
            return pkCheckEntry;
        }
        pkCheckEntry = pkCheckEntry->GetNext();
    }

    // Check the saved states
    pkCheckEntry = m_pkSavedRenderStates;
    while (pkCheckEntry)
    {
        if (pkCheckEntry->GetRenderState() == uiState)
        {
            bInSaveList = true;
            return pkCheckEntry;
        }
        pkCheckEntry = pkCheckEntry->GetNext();
    }

    // Not found!
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiD3DRenderStateGroup::InsertRSEntryIntoSavedList(NiD3DRSEntry* entry)
{
    if (m_pkSavedRenderStates)
    {
        m_pkSavedRenderStates->SetPrev(entry);
        entry->SetNext(m_pkSavedRenderStates);
    }
    entry->SetPrev(0);
    m_pkSavedRenderStates = entry;
    m_uiSavedStateCount++;
#ifdef VIBLIVION
    FindInvalidate();
#endif
}

#ifdef VIBLIVION
// Both lists into the index; a state already indexed keeps its first entry, as the list search finds the no-save
// list first. Too many entries: the list search stays.
void NiD3DRenderStateGroup::FindBuild()
{
    m_bFindValid = true;
    m_bFindLinear = m_uiStateCount + m_uiSavedStateCount > kFindMax;
    if (m_bFindLinear)
        return;
    memset(m_auiFindState, 0, sizeof(m_auiFindState));
    m_uiFindSaved = 0;
    for (int iList = 0; iList < 2; iList++)
        for (NiD3DRSEntry* p = iList ? m_pkSavedRenderStates : m_pkRenderStates; p; p = p->GetNext())
        {
            UInt32 uiState = p->GetRenderState();
            UInt32 i = (uiState * 0x9E3779B1u) >> 27;
            while (m_auiFindState[i] && m_auiFindState[i] != uiState + 1)
                i = (i + 1) & (kFindSlots - 1);
            if (m_auiFindState[i])
                continue;
            m_auiFindState[i] = uiState + 1;
            m_apFindEntry[i] = p;
            if (iList)
                m_uiFindSaved |= 1u << i;
        }
}
#endif

// FUNCTION PC1.2.1 0x00772820 XB1.2.1 ? PC1.2 0x008AB660 PC1.1 0x006D75B0 PC1.0 0x006D7660 XB1.0 ?.

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00772840 XB1.2.1 ? PC1.2 0x008AB680 PC1.1 0x006D75D0 PC1.0 0x006D7680 XB1.0 ?.

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00772ED0 XB1.2.1 0x825CA9D0 PC1.2 0x008ABD10 PC1.1 0x006D7CB0 PC1.0 0x006D7D00 XB1.0 ?.
template <>
NiTPoolContainer<NiD3DRenderStateGroup, NiTNewInterface<NiD3DRenderStateGroup> >::~NiTPoolContainer()
{
    delete[] m_pkObjectArray;
    delete m_pkNext;
}
