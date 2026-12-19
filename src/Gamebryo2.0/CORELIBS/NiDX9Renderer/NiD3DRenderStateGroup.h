// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DRenderStateGroup.h).
#ifndef GAMEBRYO_NID3DRENDERSTATEGROUP_H
#define GAMEBRYO_NID3DRENDERSTATEGROUP_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Types.h"

class NiD3DRenderState;
template <class T> class NiTObjectPool;

// Donor: GameBryo 2.3 CoreLibs/NiDX9Renderer/NiD3DRenderStateGroup.h.
// Type location src: FNV PDB.
// CLASS NiD3DRenderStateGroup. Name src: Gamebryo 1.2.2.6
class NiD3DRenderStateGroup
{
public:
    // Type location src: FNV PDB.
    // CLASS NiD3DRSEntry. Name src: Gamebryo 1.2.2.6
    class NiD3DRSEntry
    {
    public:
        // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x00772690 XB1.2.1 ? PC1.2 0x008AB4D0 PC1.1 0x006D7420 PC1.0 0x006D74D0 XB1.0 ?.
        NiD3DRSEntry();

        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        UInt32 GetRenderState() const { return m_uiRenderState; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        UInt32 GetValue() const { return m_uiValue; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetRenderState(UInt32 renderState) { m_uiRenderState = renderState; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetValue(UInt32 value) { m_uiValue = value; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiD3DRSEntry* GetNext() const { return m_pkNext; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetNext(NiD3DRSEntry* entry) { m_pkNext = entry; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiD3DRSEntry* GetPrev() const { return m_pkPrev; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetPrev(NiD3DRSEntry* entry) { m_pkPrev = entry; }

    protected:
        UInt32 m_uiRenderState;     // 00. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiValue;           // 04. Name src: Gamebryo 1.2.2.6
        NiD3DRSEntry* m_pkNext;     // 08. Name src: Gamebryo 1.2.2.6
        NiD3DRSEntry* m_pkPrev;     // 0C. Name src: Gamebryo 1.2.2.6
    };

    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007726A0 XB1.2.1 ? PC1.2 0x008AB4E0 PC1.1 0x006D7430 PC1.0 0x006D74E0 XB1.0 ?.
    __declspec(nothrow) NiD3DRenderStateGroup();
    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00772BB0 XB1.2.1 0x825CA538 PC1.2 0x008AB9F0 PC1.1 0x006D7980 PC1.0 0x006D79D0 XB1.0 ?.
    __declspec(nothrow) ~NiD3DRenderStateGroup();

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00772CD0 XB1.2.1 0x825CA6A8 PC1.2 0x008ABB10 PC1.1 0x006D7A90 PC1.0 0x006D7AE0 XB1.0 ?.
    void SetRenderState(UInt32 uiRenderState, UInt32 uiValue, bool bSave = false);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetRenderState(UInt32 uiRenderState, UInt32& uiValue, bool& bSave);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007726C0 XB1.2.1 ? PC1.2 0x008AB500 PC1.1 0x006D7450 PC1.0 0x006D7500 XB1.0 ?.
    UInt32 SetRenderStates();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00772720 XB1.2.1 ? PC1.2 0x008AB560 PC1.1 0x006D74B0 PC1.0 0x006D7560 XB1.0 ?.
    UInt32 RestoreRenderStates();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetTotalRenderStateCount() const { return m_uiStateCount + m_uiSavedStateCount; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNoSaveRenderStateCount() const { return m_uiStateCount; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSavedRenderStateCount() const { return m_uiSavedStateCount; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsRendererOwned() const { return m_bRendererOwned; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRendererOwned(bool owned) { m_bRendererOwned = owned; }

    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00772940 XB1.2.1 ? PC1.2 0x008AB780 PC1.1 0x006D76B0 PC1.0 0x006D7760 XB1.0 ?.
    static void SetD3DRenderer(NiD3DRenderer* pkD3DRenderer);
    static __declspec(nothrow) void InitializePools();
    static __declspec(nothrow) void ShutdownPools();
    static __declspec(nothrow) NiD3DRenderStateGroup* GetFreeRenderStateGroup();
    static __declspec(nothrow) void ReleaseRenderStateGroup(NiD3DRenderStateGroup* group);

protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00772750 XB1.2.1 ? PC1.2 0x008AB590 PC1.1 0x006D74E0 PC1.0 0x006D7590 XB1.0 ?.
    void RemoveRSEntryFromNoSaveList(NiD3DRSEntry* pkEntry);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00772790 XB1.2.1 ? PC1.2 0x008AB5D0 PC1.1 0x006D7520 PC1.0 0x006D75D0 XB1.0 ?.
    void RemoveRSEntryFromSavedList(NiD3DRSEntry* pkEntry);
    NiD3DRSEntry* FindRenderStateEntry(UInt32 uiState, bool& bInSaveList);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void InsertRSEntryIntoNoSaveList(NiD3DRSEntry* pkEntry);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void InsertRSEntryIntoSavedList(NiD3DRSEntry* pkEntry);

    // GLOBAL PC1.2.1 0x00B427A0 XB1.2.1 ? PC1.2 0x00BA3B20 PC1.1 0x00B00DC0 PC1.0 0x00AE7140 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiD3DRenderer* ms_pkD3DRenderer;
    // GLOBAL PC1.2.1 0x00B427A4 XB1.2.1 ? PC1.2 0x00BA3B24 PC1.1 0x00B00DC4 PC1.0 0x00AE7144 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiD3DRenderState* ms_pkD3DRenderState;
    // GLOBAL PC1.2.1 0x00B427A8 XB1.2.1 0x82A847A0 PC1.2 0x00BA3B28 PC1.1 0x00B00DC8 PC1.0 0x00AE7148 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiTObjectPool<NiD3DRenderStateGroup>* ms_pkRenderStateGroupPool;
    // GLOBAL PC1.2.1 0x00B427AC XB1.2.1 0x82A8465C PC1.2 0x00BA3B2C PC1.1 0x00B00DCC PC1.0 0x00AE714C XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiTObjectPool<NiD3DRSEntry>* ms_pkRenderStateEntryPool;

    bool m_bRendererOwned;          // 00. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiStateCount;          // 04. Name src: Gamebryo 1.2.2.6
    NiD3DRSEntry* m_pkRenderStates; // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiSavedStateCount;     // 0C. Name src: Gamebryo 1.2.2.6
    NiD3DRSEntry* m_pkSavedRenderStates; // 10. Name src: Gamebryo 1.2.2.6
#ifdef VIBLIVION
    UInt32 m_uiTes4Stamp = 0;   // renewed on every change to the group
    // State -> entry index over both lists, open addressing, built on the first find after a list change.
    // Shaders write states into their pass groups on every draw, and each write searched both lists.
    enum { kFindSlots = 32, kFindMax = 24 };
    UInt32 m_auiFindState[kFindSlots];   // state + 1; 0 is empty
    NiD3DRSEntry* m_apFindEntry[kFindSlots];
    UInt32 m_uiFindSaved = 0;   // slot bits: the entry is in the saved list
    bool m_bFindValid = false;
    bool m_bFindLinear = false;   // more entries than the index holds
    void FindBuild();
    NiD3DRSEntry* FindLinear(UInt32 uiState, bool& bInSaveList);
    void FindInvalidate() { m_bFindValid = false; }
#endif

public:
    // Donor API declarations (NiD3DRenderStateGroup; Gamebryo 2.3.0.1 / 1.2.2.6).
    static void SetD3DRenderState(NiD3DRenderState* pkRS);
    void RemoveRenderState(unsigned int uiRenderState);
    static void PurgeFreePool();
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DRenderStateGroup::InsertRSEntryIntoNoSaveList(NiD3DRSEntry* entry)
{
    if (m_pkRenderStates)
    {
        m_pkRenderStates->SetPrev(entry);
        entry->SetNext(m_pkRenderStates);
    }
    entry->SetPrev(0);
    m_pkRenderStates = entry;
    m_uiStateCount++;
#ifdef VIBLIVION
    FindInvalidate();
#endif
}

#endif
