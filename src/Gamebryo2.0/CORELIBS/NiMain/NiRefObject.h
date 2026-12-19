// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h).
#ifndef GAMEBRYO_NIREFOBJECT_H
#define GAMEBRYO_NIREFOBJECT_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "Port/Win32.h"

class NiTexture;
#ifdef VIBLIVION
class NiRefObject;
// Render thread (Main.cpp): while it draws, objects main releases are parked and freed after main waits for it.
bool ParkDelete(NiRefObject* apObject);
#endif
// Gamebryo 2.0 intrusive reference-counted base class.
// Type location src: OR PDB.
// CLASS NiRefObject. Name src: EXE
class NiRefObject
{
    friend void MainShutdown_Release(void*& arpObject);
    friend void PlayerCharacter_ReleaseRef(void* apObject);
    friend void AssignTextureRef(NiTexture** appSlot, NiTexture* apNew);
    friend class SaveMenu;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiRefObject();
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x0055ACE0 XB1.2.1 ? PC1.2 F0x008CBEF0 PC1.1 0x006F0F30 PC1.0 0x0054F970 XB1.0 ? NiRefObject::~NiRefObject.
    virtual ~NiRefObject();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void IncRefCount();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00401050 XB1.2.1 0x82110248 PC1.2 0x00401050 PC1.1 0x00401000 PC1.0 0x00401060 XB1.0 ?.
    void DecRefCount();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetRefCount() const;

private:
    unsigned int m_uiRefCount; // 0x04. Name src: Gamebryo 1.2.2.6

    // GLOBAL PC1.2.1 0x00B3FD64 XB1.2.1 ? PC1.2 0x00BA4C64 PC1.1 0x00B63048 PC1.0 0x00B493C8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static unsigned int ms_uiObjects;

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static unsigned int GetTotalObjectCount();
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.inl"

#endif
