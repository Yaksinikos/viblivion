// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/SpeedTreeLeafShaderProperty.h).
#ifndef GAMEBRYO_SPEEDTREELEAFSHADERPROPERTY_H
#define GAMEBRYO_SPEEDTREELEAFSHADERPROPERTY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS STLSPData. Name src: EXE
class STLSPData : public NiRefObject
{
public:
    // FUNCTION PC1.2.1 0x007F1810 XB1.2.1 0x8270C778 PC1.2 0x00800A70 PC1.1 0x00895BA0 PC1.0 0x00895900 XB1.0 ?.
    STLSPData();
    // FUNCTION PC1.2.1 0x007F1920 XB1.2.1 ? PC1.2 0x00800B80 PC1.1 0x00895CD0 PC1.0 0x00895A30 XB1.0 ?.
    virtual ~STLSPData();

    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F18A0 XB1.2.1 0x8270C700 PC1.2 0x00800B00 PC1.1 0x00895C50 PC1.0 0x008959B0 XB1.0 ?.
    void SetLeafMaps(const float* apSource, UInt32 uiCount);
#ifdef VIBLIVION
    // Copies staged leaf billboard maps into pLeafMaps while no frame is being drawn.
    static void PublishAllLeafMaps();
#endif

    void* pLeafMaps;                            // 08. Name src: FNV PDB
    float fCurveScalar;                            // 0C. Name src: FNV PDB
    float fRock;                            // 10. Name src: FNV PDB
    float fRustle;                            // 14. Name src: FNV PDB
    float fRockSpeed;                          // 18 tree rock speed (TESObjectTREE::GetRockSpeed); not set by the ctor. Name src: inferred
    float fRustleSpeed;                        // 1C tree rustle speed (TESObjectTREE::GetRustleSpeed); not set by the ctor. Name src: inferred
#ifdef VIBLIVION
    void* pLeafMapsPending;                    // staged leaf maps written by main/loader while the render thread draws
    STLSPData* pPrevPending;
    STLSPData* pNextPending;
    bool bLeafMapsPending;
#endif
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCurveScalar(float afValue) { fCurveScalar = afValue; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRock(float afValue) { fRock = afValue; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRustle(float afValue) { fRustle = afValue; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRockSpeed(float afValue) { fRockSpeed = afValue; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRustleSpeed(float afValue) { fRustleSpeed = afValue; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetCurveScalar() const { return fCurveScalar; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetRock() const { return fRock; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetRustle() const { return fRustle; }
};

#endif
