// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiRefObject.inl).
// Inline functions of NiRefObject.h; included at the end of it, like Gamebryo's NiRefObject.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiRefObject::GetTotalObjectCount()
{
    return ms_uiObjects;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiRefObject::NiRefObject()
{
    m_uiRefCount = 0;
    NiAtomicIncrement(ms_uiObjects);
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x0055ACE0 XB1.2.1 ? PC1.2 F0x008CBEF0 PC1.1 0x006F0F30 PC1.0 0x0054F970 XB1.0 ?.
inline NiRefObject::~NiRefObject()
{
    NiAtomicDecrement(ms_uiObjects);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00401050 XB1.2.1 0x82110248 PC1.2 0x00401050 PC1.1 0x00401000 PC1.0 0x00401060 XB1.0 ?.
inline void NiRefObject::DecRefCount()
{
    if (NiAtomicDecrement(m_uiRefCount) == 0)
#ifdef VIBLIVION
        if (!ParkDelete(this))  // parks only on main, while the render thread draws
#endif
        delete this;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiRefObject::IncRefCount()
{
    InterlockedIncrement((LONG*)&m_uiRefCount);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiRefObject::GetRefCount() const
{
    return m_uiRefCount;
}
