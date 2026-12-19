// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiGeometryBufferData.h).
#ifndef GAMEBRYO_NIGEOMETRYBUFFERDATA_H
#define GAMEBRYO_NIGEOMETRYBUFFERDATA_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"

class NiVBChip;
class NiGeometryGroup;

// Donor: GameBryo 2.3 CoreLibs/NiDX9Renderer/NiGeometryBufferData.h.
// DX9 handles remain opaque until the renderer resource ABI is promoted.
// Type location src: FNV PDB.
// CLASS NiGeometryBufferData. Name src: Gamebryo 1.2.2.6
class NiGeometryBufferData : public NiGeometryData::RendererData
{
    friend class NiDX9VertexBufferManager;
public:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0077D780 XB1.2.1 0x825E2990 PC1.2 0x008BF7D0 PC1.1 0x006E2590 PC1.0 0x006E2630 XB1.0 ?.
    NiGeometryBufferData() throw();
    // Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00778110 XB1.2.1 0x825D54E0 PC1.2 0x008B92B0 PC1.1 0x006DCE10 PC1.0 0x006DCE60 XB1.0 ?.
    ~NiGeometryBufferData();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFlags() const { return m_uiFlags; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometryGroup* GetGeometryGroup() const { return m_pkGeometryGroup; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFVF() const { return m_uiFVF; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DVertexDeclaration GetVertexDeclaration() const
    { return m_hDeclaration; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetVertCount() const { return m_uiVertCount; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetMaxVertCount() const { return m_uiMaxVertCount; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSoftwareVP() const { return m_bSoftwareVP; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetStreamCount() const { return m_uiStreamCount; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetVertexStride(UInt32 index) const
    { return index < m_uiStreamCount ? m_puiVertexStride[index] : 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00761AC0 XB1.2.1 0x8254CF70 PC1.2 0x0089AA40 PC1.1 0x006C6680 PC1.0 0x006C6560 XB1.0 ?.
    NiVBChip* GetVBChip(UInt32 index) const
    {
        if (index < m_uiStreamCount)
            return m_ppkVBChip[index];
        else
            return 0;
    }
#ifdef VIBLIVION
    // The chip array IsVBChipValid walks before each draw.
    void PrefetchVBChips() const { VIBLIVION_PREFETCH(m_ppkVBChip); }
    // The first chip, once the array has arrived.
    void PrefetchVBChip0() const { if (m_uiStreamCount && m_ppkVBChip) VIBLIVION_PREFETCH(m_ppkVBChip[0]); }
#endif
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00777F10 XB1.2.1 0x825D5238 PC1.2 0x008B90B0 PC1.1 0x006DCC20 PC1.0 0x006DCC70 XB1.0 ?.
    bool IsVBChipValid() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveVBChip(UInt32 index)
    {
        if (index < m_uiStreamCount)
            m_ppkVBChip[index] = 0;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveAllVBChips();
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearVBChips()
    {
        if (m_ppkVBChip)
            memset(m_ppkVBChip, 0, m_uiStreamCount * sizeof(NiVBChip*));
    }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetIndexCount() const { return m_uiIndexCount; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetIBSize() const { return m_uiIBSize; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    rhi::IndexBuffer* GetIB() const { return m_pkIB; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetBaseVertexIndex() const { return m_uiBaseVertexIndex; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00777F40 XB1.2.1 0x825D5290 PC1.2 0x008B90E0 PC1.1 0x006DCC60 PC1.0 0x006DCCB0 XB1.0 ?.
    void RemoveIB();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    D3DPRIMITIVETYPE GetType() const { return m_eType; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetTriCount() const { return m_uiTriCount; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetMaxTriCount() const { return m_uiMaxTriCount; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumArrays() const { return m_uiNumArrays; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const UInt16* GetArrayLengths() const { return m_pusArrayLengths; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const UInt16* GetIndexArray() const { return m_pusIndexArray; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool ContainsVertexData(UInt32 shaderParameter) const;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlags(UInt32 flags) { m_uiFlags = flags; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetGeometryGroup(NiGeometryGroup* group) { m_pkGeometryGroup = group; }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x00777F70 XB1.2.1 0x825D52E0 PC1.2 0x008B9110 PC1.1 0x006DCC80 PC1.0 0x006DCCD0 XB1.0 ?.
    void SetStreamCount(UInt32 uiStreamCount);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007780A0 XB1.2.1 0x825D5430 PC1.2 0x008B9240 PC1.1 0x006DCDA0 PC1.0 0x006DCDF0 XB1.0 ?.
    void SetFVF(unsigned int uiFVF);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007780D0 XB1.2.1 0x825D5478 PC1.2 0x008B9270 PC1.1 0x006DCDD0 PC1.0 0x006DCE20 XB1.0 ?.
    void SetVertexDeclaration(NiD3DVertexDeclaration hDecl);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetVertCount(UInt32 count, UInt32 maxCount)
    { m_uiVertCount = count; m_uiMaxVertCount = maxCount; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSoftwareVP(bool softwareVP) { m_bSoftwareVP = softwareVP; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBaseVertexIndex(UInt32 index) { m_uiBaseVertexIndex = index; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetVBChip(UInt32 uiStream, NiVBChip* pkChip);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetVertexStride(UInt32 stream, UInt32 stride)
    {
        if (stream < m_uiStreamCount)
            m_puiVertexStride[stream] = stride;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIB(rhi::IndexBuffer* pkIB, unsigned int uiIndexCount,
        unsigned int uiIBSize)
    { m_pkIB = pkIB; m_uiIndexCount = uiIndexCount; m_uiIBSize = uiIBSize; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetType(D3DPRIMITIVETYPE type) { m_eType = type; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIndices(UInt32 triCount, UInt32 maxTriCount,
        const UInt16* indexArray, const UInt16* arrayLengths, UInt32 numArrays)
    { m_uiTriCount = triCount; m_uiMaxTriCount = maxTriCount;
      m_pusIndexArray = indexArray; m_pusArrayLengths = arrayLengths;
      m_uiNumArrays = numArrays; }

protected:
    UInt32 m_uiFlags;  // Name src: Gamebryo 1.2.2.6
    NiGeometryGroup* m_pkGeometryGroup;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiFVF;  // Name src: Gamebryo 1.2.2.6
    rhi::VertexDeclaration* m_hDeclaration;  // Name src: Gamebryo 1.2.2.6
    bool m_bSoftwareVP;  // Name src: Gamebryo 1.2.2.6
    // This is the number of verts to be drawn, and the maximum number of
    // verts that will ever be drawn, while each NiVBChip holds the number of
    // vertices allocated in the VBs.
    UInt32 m_uiVertCount;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiMaxVertCount;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiStreamCount;  // Name src: Gamebryo 1.2.2.6
    UInt32* m_puiVertexStride;  // Name src: Gamebryo 1.2.2.6
    NiVBChip** m_ppkVBChip;  // Name src: Gamebryo 1.2.2.6
    // This is the number of indices that will be used in a Draw call, while
    // m_uiIBSize holds the total number of indices allocated in the IB.
    UInt32 m_uiIndexCount;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiIBSize;  // Name src: Gamebryo 1.2.2.6
    rhi::IndexBuffer* m_pkIB;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiBaseVertexIndex;  // Name src: Gamebryo 1.2.2.6
    D3DPRIMITIVETYPE m_eType;  // Name src: Gamebryo 1.2.2.6
    // Number of triangles drawn versus the maximum that will ever be drawn.
    UInt32 m_uiTriCount;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiMaxTriCount;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumArrays;  // Name src: Gamebryo 1.2.2.6
    const UInt16* m_pusArrayLengths;  // Name src: Gamebryo 1.2.2.6
    const UInt16* m_pusIndexArray;  // Name src: Gamebryo 1.2.2.6

public:
    // Donor API declarations (NiGeometryBufferData; Gamebryo 2.3.0.1 / 1.2.2.6).
    void* GetPBData() const;
    void SetPBSize(unsigned int uiPBSize);
    void SetPBData(void* pvPBData);
    const bool GetCompressedData() const;
    void SetCompressedData(bool bCompressedData);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeometryBufferData::SetVBChip(UInt32 stream, NiVBChip* chip)
{
    if (stream < m_uiStreamCount && m_ppkVBChip)
        m_ppkVBChip[stream] = chip;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeometryBufferData::RemoveAllVBChips()
{
    for (UInt32 i = 0; i < m_uiStreamCount; ++i)
        RemoveVBChip(i);
}

// Donor-compatible storage initialization. Renderer resource release is
// deferred until the target DX9 ownership helpers are mapped.
// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0077D780 XB1.2.1 0x825E2990 PC1.2 0x008BF7D0 PC1.1 0x006E2590 PC1.0 0x006E2630 XB1.0 ?.
inline NiGeometryBufferData::NiGeometryBufferData() throw() :
    m_uiFlags(0),
    m_pkGeometryGroup(NULL),
    m_uiFVF(0),
    m_hDeclaration(0),
    m_bSoftwareVP(false),
    m_uiVertCount(0),
    m_uiMaxVertCount(0),
    m_uiStreamCount(0),
    m_puiVertexStride(NULL),
    m_ppkVBChip(NULL),
    m_uiIndexCount(0),
    m_uiIBSize(0),
    m_pkIB(NULL),
    m_uiBaseVertexIndex(0),
    m_eType(D3DPT_TRIANGLELIST),
    m_uiTriCount(0),
    m_uiMaxTriCount(0),
    m_uiNumArrays(0),
    m_pusArrayLengths(NULL),
    m_pusIndexArray(NULL)
{ /* */ }

#endif
