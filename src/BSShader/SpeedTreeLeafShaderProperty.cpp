// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/speedtreeleafshaderproperty.cpp).
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/SpeedTreeLeafShaderProperty.h"
#include "BSShader/SpeedTreeShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "BSShader/ShadowSceneNode.h"
#include <string.h>
#ifdef VIBLIVION
#include <mutex>
// No-destroy wrapper: ~STLSPData may run during late exit after BSShader statics unwind.
union PendingLeafMapsMutex
{
    std::mutex kMutex;
    PendingLeafMapsMutex() : kMutex() {}
    ~PendingLeafMapsMutex() {}
};
static PendingLeafMapsMutex s_kPendingLeafMapsMutex;
static STLSPData* s_pPendingLeafMapsHead = 0;
#endif

// INIT PC1.2.1 0x00A11AE0 XB1.2.1 ? PC1.2 0x00A050B0 PC1.1 0x009EE6E0 PC1.0 0x009DD090 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B468BC XB1.2.1 0x82A8B058 PC1.2 0x00BA243C PC1.1 0x00B6C880 PC1.0 0x00B52BF8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(SpeedTreeLeafShaderProperty, SpeedTreeShaderLightingProperty);

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1A60 XB1.2.1 0x8270C940 PC1.2 0x00800CC0 PC1.1 0x00895DF0 PC1.0 0x00895B50 XB1.0 ?.
UInt16 SpeedTreeLeafShaderProperty::GetLevel() { return sLevel; }

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1B30 XB1.2.1 0x8270C950 PC1.2 0x00800DB0 PC1.1 F0x00896500 PC1.0 F0x00896280 XB1.0 ?.
void* SpeedTreeLeafShaderProperty::GetLeafMaps()
{
    return spLeafDataA8 ? spLeafDataA8->pLeafMaps : 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1B50 XB1.2.1 0x8270C970 PC1.2 0x00800DD0 PC1.1 0x00895EB0 PC1.0 0x00895C30 XB1.0 ?.
void SpeedTreeLeafShaderProperty::SetLeafMaps(const void* apLeafMaps, UInt32 aiCount)
{
    if (spLeafDataA8)
        spLeafDataA8->SetLeafMaps((const float*)apLeafMaps, aiCount);
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1960 XB1.2.1 0x8270C8E0 PC1.2 0x00800BC0 PC1.1 0x00895CF0 PC1.0 0x00895A50 XB1.0 ?.
SpeedTreeLeafShaderProperty::SpeedTreeLeafShaderProperty(UInt16 asLevel, STSPData* apData, STLSPData* apLeafData)
    : SpeedTreeShaderLightingProperty(apData)
{
    spLeafDataA8 = apLeafData;
    sLevel = asLevel;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x007C2CE0 XB1.2.1 ? PC1.2 0x00800DA0 PC1.1 F0x00557BB0 PC1.0 F0x00558240 XB1.0 ?.
STLSPData* SpeedTreeLeafShaderProperty::GetLeafData()
{
    return spLeafDataA8;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1E60 XB1.2.1 0x8270CD18 PC1.2 0x008010E0 PC1.1 0x00896180 PC1.0 0x00895F00 XB1.0 ?.
NiObject* SpeedTreeLeafShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    SpeedTreeLeafShaderProperty* pClone = new SpeedTreeLeafShaderProperty(GetLevel(), GetData(), GetLeafData());
    CopyMembers(pClone, arCloneData);
    return pClone;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1CE0 XB1.2.1 0x8270CA30 PC1.2 0x00800F60 PC1.1 0x00896030 PC1.0 0x00895DB0 XB1.0 ?.
SpeedTreeLeafShaderProperty* SpeedTreeLeafShaderProperty::CreateCopy()
{
    SpeedTreeLeafShaderProperty* pCopy = new SpeedTreeLeafShaderProperty(GetLevel(), GetData(), GetLeafData());
    pCopy->SetBaseTexture(spBaseTexture);
    return pCopy;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007F1C30 XB1.2.1 ? PC1.2 0x00800EB0 PC1.1 0x00895F80 PC1.0 0x00895D00 XB1.0 ?.
void SpeedTreeLeafShaderProperty::CopyMembers(SpeedTreeLeafShaderProperty* apDest, NiCloningProcess& arCloneData)
{
    BSShaderLightingProperty::CopyMembers(apDest, arCloneData);
    apDest->SetBaseTexture(spBaseTexture);
    apDest->spLeafDataA8 = spLeafDataA8;
    apDest->sLevel = sLevel;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1DB0 XB1.2.1 0x8270CC60 PC1.2 0x00801030 PC1.1 0x008960E0 PC1.0 0x00895E60 XB1.0 ?.
void* SpeedTreeLeafShaderProperty::CreateRendererSpecificProperty(UInt32 apGeometry)
{
    UInt32 uiCount = GetVertexCount();
    NiAdditionalGeometryData* pBuffer = new NiAdditionalGeometryData((UInt16)uiCount, 1);
    pBuffer->SetDataBlockCount(1);
    pBuffer->SetDataBlock(0, (UInt8*)(uintptr_t)GetWindInfo(), uiCount << 4, false);
    pBuffer->SetDataStream(0, 0, 0, 4, (UInt16)uiCount, 0x10, 0x10);
    return pBuffer;
}

// Resolves a shader slot index to its scene node.

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1F00 XB1.2.1 0x8270CAF8 PC1.2 0x00801180 PC1.1 0x00896210 PC1.0 0x00895F90 XB1.0 ?.
BSShaderProperty::RenderPassList* SpeedTreeLeafShaderProperty::GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* asCount, bool abUpdateList)
{
    UInt16 usRenderMode = (UInt16)BSShaderManager::usRenderMode;
    UInt32 uiState = ((UInt32)usRenderMode << 8) | aiEnabledPasses;
    if (usRenderMode == 6)
        return &pLocalMapRenderPassList;
    if (iLastRenderPassState != aiEnabledPasses)
    {
        ClearRenderPasses();
        UInt8 ucSceneIndex = ulFlags >> 28;
        ShadowSceneLight* uiShadowData = BSShaderManager::GetShadowSceneNode(ucSceneIndex)->pSunLight;
        UInt16 uiLightCount = GetNumberofActiveNonShadowLights();
        if (uiLightCount == 0)
        {
            pRenderPassList.AddHead(new RenderPass(apGeom, BSSM_LEAVES, 1, 1, uiShadowData));
        }
        else
        {
            ShadowSceneLight* pLight = GetFirstActiveNonShadowLight();
            pRenderPassList.AddHead(new RenderPass(apGeom, BSSM_LEAVES, 1, 2, uiShadowData, pLight));
        }
        iLastRenderPassState = uiState;
    }
    *(UInt16*)asCount = 1;
    return &pRenderPassList;
}

// FUNCTION PC1.2.1 0x007F1B70 XB1.2.1 0x8270C988 PC1.2 0x00800DF0 PC1.1 0x00895ED0 PC1.0 0x00895C50 XB1.0 ?.
SpeedTreeLeafShaderProperty::~SpeedTreeLeafShaderProperty()
{
    spLeafDataA8 = 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F18A0 XB1.2.1 0x8270C700 PC1.2 0x00800B00 PC1.1 0x00895C50 PC1.0 0x008959B0 XB1.0 ?.
void STLSPData::SetLeafMaps(const float* apLeafMaps, UInt32 aiCount)
{
#ifdef VIBLIVION
    if (apLeafMaps && aiCount)
    {
        if (aiCount >= 0xC0)
            aiCount = 0xC0;
        std::lock_guard<std::mutex> kLock(s_kPendingLeafMapsMutex.kMutex);
        if (pLeafMapsPending)
        {
            memcpy(pLeafMapsPending, apLeafMaps, aiCount * 4);
            if (aiCount < 0xC0)
                memset((char*)pLeafMapsPending + aiCount * 4, 0, (0xC0 - aiCount) * 4);
            if (!bLeafMapsPending)
            {
                bLeafMapsPending = true;
                pPrevPending = 0;
                pNextPending = s_pPendingLeafMapsHead;
                if (s_pPendingLeafMapsHead)
                    s_pPendingLeafMapsHead->pPrevPending = this;
                s_pPendingLeafMapsHead = this;
            }
        }
    }
#else
    if (apLeafMaps && pLeafMaps)
    {
        if (aiCount)
        {
            if (aiCount >= 0xC0)
                aiCount = 0xC0;
            memcpy(pLeafMaps, apLeafMaps, aiCount * 4);
            if (aiCount < 0xC0)
                memset((char*)pLeafMaps + aiCount * 4, 0, (0xC0 - aiCount) * 4);
        }
    }
#endif
}

#ifdef VIBLIVION
void STLSPData::PublishAllLeafMaps()
{
    std::lock_guard<std::mutex> kLock(s_kPendingLeafMapsMutex.kMutex);
    STLSPData* pData = s_pPendingLeafMapsHead;
    s_pPendingLeafMapsHead = 0;
    while (pData)
    {
        STLSPData* pNext = pData->pNextPending;
        if (pData->pLeafMaps && pData->pLeafMapsPending)
            memcpy(pData->pLeafMaps, pData->pLeafMapsPending, 192 * sizeof(float));
        pData->pPrevPending = 0;
        pData->pNextPending = 0;
        pData->bLeafMapsPending = false;
        pData = pNext;
    }
}
#endif

// FUNCTION PC1.2.1 0x007F1810 XB1.2.1 0x8270C778 PC1.2 0x00800A70 PC1.1 0x00895BA0 PC1.0 0x00895900 XB1.0 ?.
STLSPData::STLSPData()
{
    pLeafMaps = operator new(192 * sizeof(float));
    memset(pLeafMaps, 0, 192 * sizeof(float));
#ifdef VIBLIVION
    pLeafMapsPending = operator new(192 * sizeof(float));
    memset(pLeafMapsPending, 0, 192 * sizeof(float));
    pPrevPending = 0;
    pNextPending = 0;
    bLeafMapsPending = false;
#endif
    fCurveScalar = 0.0f;
    fRock = 0.0f;
    fRustle = 0.0f;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1AD0 XB1.2.1 0x8270C238 PC1.2 0x00800D40 PC1.1 F0x00551470 PC1.0 0x00895BD0 XB1.0 ?.
NiTexture* SpeedTreeShaderLightingProperty::GetBaseTexture() { return spBaseTexture; }

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1A70 XB1.2.1 0x8270C1E0 PC1.2 0x00800CE0 PC1.1 0x00895E00 PC1.0 0x00895B70 XB1.0 ?.
D3DXVECTOR4* SpeedTreeShaderLightingProperty::GetWindInfo()
{
    return spDataA4 ? spDataA4->pWindInfo : 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1A90 XB1.2.1 0x8270C200 PC1.2 0x00800D00 PC1.1 0x00895E20 PC1.0 0x00895B90 XB1.0 ?.
UInt32 SpeedTreeShaderLightingProperty::GetVertexCount()
{
    return spDataA4 ? spDataA4->sVertexCount : 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1AB0 XB1.2.1 0x8270C220 PC1.2 0x00800D20 PC1.1 0x00895E40 PC1.0 0x00895BB0 XB1.0 ?.
void SpeedTreeShaderLightingProperty::SetData(D3DXVECTOR4* apWindInfo, UInt16 aiWindInfoCount)
{
    STSPData* pData = spDataA4;
    if (spDataA4)
    {
        pData->pWindInfo = apWindInfo;
        pData->sVertexCount = aiWindInfoCount;
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1AE0 XB1.2.1 ? PC1.2 0x00800D50 PC1.1 0x00895E60 PC1.0 0x00895BE0 XB1.0 ?.
void SpeedTreeShaderLightingProperty::SetBaseTexture(NiTexture* apBaseTexture)
{
    spBaseTexture = apBaseTexture;
}

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F1910 XB1.2.1 0x8270C770 PC1.2 0x00800B70 PC1.1 0x00895CC0 PC1.0 0x00895A20 XB1.0 ?.
void SpeedTreeLeafShaderProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    SpeedTreeShaderLightingProperty::GetViewerStrings(apStrings);
}

// FUNCTION PC1.2.1 0x007F1920 XB1.2.1 ? PC1.2 0x00800B80 PC1.1 0x00895CD0 PC1.0 0x00895A30 XB1.0 ?.
STLSPData::~STLSPData()
{
#ifdef VIBLIVION
    {
        std::lock_guard<std::mutex> kLock(s_kPendingLeafMapsMutex.kMutex);
        if (bLeafMapsPending)
        {
            if (pPrevPending)
                pPrevPending->pNextPending = pNextPending;
            else
                s_pPendingLeafMapsHead = pNextPending;
            if (pNextPending)
                pNextPending->pPrevPending = pPrevPending;
            pPrevPending = 0;
            pNextPending = 0;
            bLeafMapsPending = false;
        }
    }
    if (pLeafMapsPending)
        operator delete(pLeafMapsPending);
#endif
    if (pLeafMaps)
        delete pLeafMaps;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x007EB240 XB1.2.1 ? PC1.2 0x00800CD0 PC1.1 F0x00405350 PC1.0 F0x00802580 XB1.0 ?.
SInt32 SpeedTreeLeafShaderProperty::GetShaderPropertyType()
{
    return 9;
}
// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
bool SpeedTreeLeafShaderProperty::SetupGeometry(NiGeometry* apGeometry)
{
    return true;
}

