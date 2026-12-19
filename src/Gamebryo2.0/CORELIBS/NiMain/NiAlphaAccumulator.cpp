// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiMain/WorldSnap.h"
#endif
#include <intrin.h>

// INIT PC1.2.1 0x00A09F30 XB1.2.1 ? PC1.2 0x00A05F40 PC1.1 0x009DD470 PC1.0 0x009CBE20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD1C XB1.2.1 0x82A85544 PC1.2 0x00BA4C1C PC1.1 0x00B62F8C PC1.0 0x00B4930C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiAlphaAccumulator, NiBackToFrontAccumulator);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071A8E0 XB1.2.1 0x8260EE80 PC1.2 0x008E62B0 PC1.1 0x00738590 PC1.0 0x00738740 XB1.0 ?.
NiAlphaAccumulator::NiAlphaAccumulator()
    : m_bObserveNoSortHint(true), m_bSortByClosestPoint(false)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiAlphaAccumulator::CopyMembers(NiAlphaAccumulator* dest,
    NiCloningProcess& cloning)
{
    NiBackToFrontAccumulator::CopyMembers(dest, cloning);
    dest->m_bObserveNoSortHint = m_bObserveNoSortHint;
    dest->m_bSortByClosestPoint = m_bSortByClosestPoint;
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0071AC10 XB1.2.1 0x8260F080 PC1.2 0x008E6600 PC1.1 0x007388A0 PC1.0 0x00738A50 XB1.0 ?.
void NiAlphaAccumulator::RegisterObjectArray(NiVisibleArray& kArray)
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();

    const unsigned int uiQuantity = kArray.GetCount();
    for (unsigned int i = 0; i < uiQuantity; i++)
    {
        NiGeometry& kObject = kArray.GetAt(i);

#if OBLIVION_VERSION < OBLIVION_1_2_0214
        const NiPropertyState* pkState = kObject.GetPropertyState();
#else
        // 1.2 change: reads the raw property state instead of a NiPropertyStatePtr temporary.
        const NiPropertyState* pkState = kObject.GetPropertyStateP();
#endif

        const NiAlphaProperty *pkAlpha = pkState->GetAlpha();

        // Every property state should have a valid alpha property
        assert(pkAlpha);

        if (pkAlpha->GetAlphaBlending() &&
            !(m_bObserveNoSortHint && pkAlpha->GetNoSorter()))
        {
            if (kObject.GetSortObject())
            {
                m_kItems.AddTail(&kObject);
                continue;
            }
        }
        kObject.RenderImmediate(pkRenderer);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0071ACE0 XB1.2.1 0x8260F148 PC1.2 0x008E66D0 PC1.1 0x007389A0 PC1.0 0x00738B50 XB1.0 ?.
bool NiAlphaAccumulator::RegisterObject(NiGeometry* apGeometry)
{
    NiRenderer* renderer = NiRenderer::GetRenderer();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    NiPropertyState* pkState = apGeometry->GetPropertyState();
    NiAlphaProperty* pkAlpha = pkState->GetAlpha();
#else
    // 1.2 change: reads the raw property state instead of a NiPropertyStatePtr temporary.
    NiAlphaProperty* pkAlpha = apGeometry->GetPropertyStateP()->GetAlpha();
#endif
    if (pkAlpha->GetAlphaBlending() &&
        !(m_bObserveNoSortHint && pkAlpha->GetNoSorter()))
    {
        if (apGeometry->GetSortObject())
        {
            m_kItems.AddTail(apGeometry);
            return true;
        }
    }
    apGeometry->RenderImmediate(renderer);
    return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0071AA00 XB1.2.1 0x8260F1F8 PC1.2 0x008E63F0 PC1.1 0x00738690 PC1.0 0x00738840 XB1.0 ?.
void NiAlphaAccumulator::Sort()
{
    if (!m_kItemsToSortAndRender)
        m_kItemsToSortAndRender = &m_kItems;
    m_iNumItems = m_kItemsToSortAndRender->m_uiCount;
    if (!m_iNumItems)
        return;

    if (m_iNumItems > m_iMaxItems)
    {
        delete[] m_ppkItems;
        m_iMaxItems = m_iNumItems;
        m_ppkItems = new NiGeometry*[m_iMaxItems];
        delete[] m_pfDepths;
        m_pfDepths = new float[m_iMaxItems];
    }

    NiTListItem<NiGeometry*>* pkPos = m_kItemsToSortAndRender->GetHeadPos();
    NiPoint3 kViewDir = m_pkCamera->GetWorldDirection();
    if (m_bSortByClosestPoint)
    {
        for (int i = 0; i < m_iNumItems; i++)
        {
            NiGeometry*& pkItem = pkPos->m_element;
        pkPos = pkPos->m_pkNext;
            m_ppkItems[i] = pkItem;
#ifdef VIBLIVION
            // the drawn frame's bounds: the render thread sorts while main moves the scene
            const NiBound& kBound = SnapWorldBound(pkItem);
            m_pfDepths[i] = kViewDir * kBound.m_kCenter - kBound.GetRadius();
#else
            m_pfDepths[i] =
                kViewDir * m_ppkItems[i]->GetWorldBound().m_kCenter -
                m_ppkItems[i]->GetWorldBound().GetRadius();
#endif
        }
    }
    else
    {
        for (int i = 0; i < m_iNumItems; i++)
        {
            NiGeometry*& pkItem = pkPos->m_element;
        pkPos = pkPos->m_pkNext;
            m_ppkItems[i] = pkItem;
#ifdef VIBLIVION
            m_pfDepths[i] = SnapWorldBound(pkItem).m_kCenter * kViewDir;
#else
            m_pfDepths[i] =
                m_ppkItems[i]->GetWorldBound().m_kCenter * kViewDir;
#endif
        }
    }

    SortObjectsByDepth(0, m_iNumItems - 1);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071AB70 XB1.2.1 0x8260F000 PC1.2 0x008E6560 PC1.1 0x00738810 PC1.0 0x007389C0 XB1.0 ?.
NiObject* NiAlphaAccumulator::CreateClone(NiCloningProcess& kCloning)
{
    NiAlphaAccumulator* pkAccum = new NiAlphaAccumulator;
    CopyMembers(pkAccum, kCloning);
    return pkAccum;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071A9B0 XB1.2.1 0x8260EF60 PC1.2 0x008E63A0 PC1.1 0x00738650 PC1.0 0x00738800 XB1.0 ?.
bool NiAlphaAccumulator::IsEqual(NiObject* pkObject)
{
    if (!NiBackToFrontAccumulator::IsEqual(pkObject))
        return false;

    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x007331D0 XB1.2.1 0x8262C908 PC1.2 0x008FE0D0 PC1.1 0x007B6B20 PC1.0 0x007B6A70 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071A920 XB1.2.1 0x8260EEE0 PC1.2 0x008E62F0 PC1.1 0x007385D0 PC1.0 0x00738780 XB1.0 ?.
NiObject* NiAlphaAccumulator::CreateObject()
{
    return new NiAlphaAccumulator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071A9A0 XB1.2.1 ? PC1.2 F0x008E6370 PC1.1 0x00738640 PC1.0 0x007387F0 XB1.0 ?.
void NiAlphaAccumulator::LoadBinary(NiStream& kStream)
{
    NiBackToFrontAccumulator::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 F0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
bool NiAlphaAccumulator::RegisterStreamables(NiStream& kStream)
{
    return NiBackToFrontAccumulator::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiAlphaAccumulator::LinkObject(NiStream& kStream)
{
    NiBackToFrontAccumulator::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiAlphaAccumulator::SaveBinary(NiStream& kStream)
{
    NiBackToFrontAccumulator::SaveBinary(kStream);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071A910 XB1.2.1 ? PC1.2 0x008E62E0 PC1.1 0x007385C0 PC1.0 0x00738770 XB1.0 ?.
NiAlphaAccumulator::~NiAlphaAccumulator()
{
}
