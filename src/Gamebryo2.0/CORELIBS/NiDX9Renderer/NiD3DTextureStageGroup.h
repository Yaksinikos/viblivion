// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiD3DTextureStageGroup.h).
#ifndef GAMEBRYO_NID3DTEXTURESTAGEGROUP_H
#define GAMEBRYO_NID3DTEXTURESTAGEGROUP_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Types.h"

class NiD3DRenderState;
template <class T> class NiTObjectPool;

// Type location src: FNV PDB.
// CLASS NiD3DTextureStageGroup. Name src: Gamebryo 1.2.2.6
class NiD3DTextureStageGroup
{
public:
    // GLOBAL PC1.2.1 0x00B427B0 XB1.2.1 0x82A846F8 PC1.2 0x00BA3BE8 PC1.1 0x00B00DD0 PC1.0 0x00AE7150 XB1.0 ?. Name src: FNV PDB
    static UInt16 ms_ausSamplerStateToArrayIndex[14];
    enum
    {
        STAGEARRAYSIZE = 8,
        SAMPLERARRAYSIZE = 5
    };

    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00772F30 XB1.2.1 ? PC1.2 0x008B37C0 PC1.1 0x006D7D10 PC1.0 0x006D7D60 XB1.0 ?.
    NiD3DTextureStageGroup();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiD3DTextureStageGroup() {}

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00772FF0 XB1.2.1 ? PC1.2 0x008B3880 PC1.1 0x006D7DD0 PC1.0 0x006D7E20 XB1.0 ?.
    void SetStageState(UInt32 uiState, UInt32 uiValue, bool bSave = false);
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007730A0 XB1.2.1 ? PC1.2 0x008B3930 PC1.1 0x006D7E80 PC1.0 0x006D7ED0 XB1.0 ?.
    bool GetStageState(UInt32 uiState, UInt32& uiValue, bool& bSave);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00773100 XB1.2.1 0x825CC368 PC1.2 0x008B3990 PC1.1 0x006D7EE0 PC1.0 0x006D7F30 XB1.0 ?.
    void SetSamplerState(UInt32 uiState, UInt32 uiValue, bool bSave = false, bool bUseMapValue = false);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00773240 XB1.2.1 ? PC1.2 0x008B3AD0 PC1.1 0x006D8040 PC1.0 0x006D8090 XB1.0 ?.
    void RemoveAllStageStates();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00773270 XB1.2.1 ? PC1.2 0x008B3B00 PC1.1 0x006D8070 PC1.0 0x006D80C0 XB1.0 ?.
    void RemoveAllSamplerStates();

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00773440 XB1.2.1 ? PC1.2 0x008B3CD0 PC1.1 0x006D81D0 PC1.0 0x006D8220 XB1.0 ?.
    UInt32 SetTextureStage(UInt32 uiStage);
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007732B0 XB1.2.1 ? PC1.2 0x008B3B40 PC1.1 0x006D80A0 PC1.0 0x006D80F0 XB1.0 ?.
    UInt32 SetAllStageStates(UInt32 uiStage);
    // Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00773330 XB1.2.1 ? PC1.2 0x008B3BC0 PC1.1 0x006D8100 PC1.0 0x006D8150 XB1.0 ?.
    UInt32 SetAllStageSamplers(UInt32 uiStage);

    static __declspec(nothrow) void ShutdownPools();
    static __declspec(nothrow) void InitializePools();
    static __declspec(nothrow) NiD3DTextureStageGroup* GetFreeTextureStageGroup();
    static __declspec(nothrow) void ReleaseTextureStageGroup(NiD3DTextureStageGroup* group);

protected:
    friend int NiD3DShaderSystemShutdown();
    friend int InitializeShaderSystem(NiD3DRenderer* renderer);
    // GLOBAL PC1.2.1 0x00B42834 XB1.2.1 0x82A8479C PC1.2 0x00BA3C6C PC1.1 0x00B00E54 PC1.0 0x00AE71D4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiD3DRenderState* ms_pkD3DRenderState;
    // GLOBAL PC1.2.1 0x00B42838 XB1.2.1 ? PC1.2 0x00BA3C70 PC1.1 0x00B00E58 PC1.0 0x00AE71D8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiTObjectPool<NiD3DTextureStageGroup>* ms_pkTextureStageGroupPool;

    bool m_bRendererOwned;                              // 00. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumSavedStages;                          // 04. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiSavedStageArrayIter;                     // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_auiSavedStageArray[STAGEARRAYSIZE];        // 0C. Name src: Gamebryo 1.2.2.6
    bool m_abSavedStageValid[STAGEARRAYSIZE];           // 2C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumStages;                               // 34. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiStageArrayIter;                          // 38. Name src: Gamebryo 1.2.2.6
    UInt32 m_auiStageArray[STAGEARRAYSIZE];             // 3C. Name src: Gamebryo 1.2.2.6
    bool m_abStageValid[STAGEARRAYSIZE];                // 5C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumSavedSamplers;                        // 64. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiSavedSamplerArrayIter;                   // 68. Name src: Gamebryo 1.2.2.6
    UInt32 m_auiSavedSamplerArray[SAMPLERARRAYSIZE];    // 6C. Name src: Gamebryo 1.2.2.6
    bool m_abSavedSamplerValid[SAMPLERARRAYSIZE];       // 80. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumSamplers;                             // 88. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiSamplerArrayIter;                        // 8C. Name src: Gamebryo 1.2.2.6
    UInt32 m_auiSamplerArray[SAMPLERARRAYSIZE];         // 90. Name src: Gamebryo 1.2.2.6
    bool m_abSamplerValid[SAMPLERARRAYSIZE];            // A4. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumUseMapValue;                          // AC. Name src: Gamebryo 2.3.0.1
    bool m_abSamplerUseMapValue[SAMPLERARRAYSIZE];      // B0. Name src: Gamebryo 2.3.0.1
#ifdef VIBLIVION
    // renewed on every change to the group's states
    UInt32 m_uiTes4Stamp = 0;
    void Touch();
public:
    UInt32 ChangeStamp() const { return m_uiTes4Stamp; }
#endif

public:
    // Donor API declarations (NiD3DTextureStageGroup; Gamebryo 2.3.0.1 / 1.2.2.6).
    static void SetD3DRenderState(NiD3DRenderState* pkRS);
    void RemoveStageState(unsigned int uiState);
    void RemoveSamplerState(unsigned int uiState);
    bool GetSamplerState(unsigned int uiState, unsigned int& uiValue, bool& bSave, bool& bUseMapValue);
    unsigned int GetTotalStageStateCount() const;
    unsigned int GetNoSaveStageStateCount() const;
    unsigned int GetSavedStageStateCount() const;
    unsigned int GetTotalSamplerStateCount() const;
    unsigned int GetNoSaveSamplerStateCount() const;
    unsigned int GetSavedSamplerStateCount() const;
    unsigned int GetUseMapValueCount() const;
    bool GetFirstNoSaveStageState(unsigned int& uiState, unsigned int& uiValue);
    bool GetNextNoSaveStageState(unsigned int& uiState, unsigned int& uiValue);
    bool GetFirstSavedStageState(unsigned int& uiState, unsigned int& uiValue);
    bool GetNextSavedStageState(unsigned int& uiState, unsigned int& uiValue);
    bool GetFirstNoSaveSamplerState(unsigned int& uiState, unsigned int& uiValue, bool& bUseMapValue);
    bool GetNextNoSaveSamplerState(unsigned int& uiState, unsigned int& uiValue, bool& bUseMapValue);
    bool GetFirstSavedSamplerState(unsigned int& uiState, unsigned int& uiValue, bool& bUseMapValue);
    bool GetNextSavedSamplerState(unsigned int& uiState, unsigned int& uiValue, bool& bUseMapValue);
    static void PurgeFreePool();
};

#endif
