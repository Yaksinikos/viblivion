// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DTextureStage.h).
#ifndef GAMEBRYO_NID3DTEXTURESTAGE_H
#define GAMEBRYO_NID3DTEXTURESTAGE_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "SDK/DirectX9/D3D9Device.h"
#include "Types.h"
#include "OblivionVersion.h"

class NiTexture;
class NiD3DTextureStageGroup;
class NiD3DGlobalConstantEntry;
class NiD3DRenderState;
template <class T> class NiTObjectPool;

// Type location src: FNV PDB.
// CLASS NiD3DTextureStage. Name src: Gamebryo 1.2.2.6
class NiD3DTextureStage
{
public:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007720D0 XB1.2.1 ? PC1.2 0x008AAEB0 PC1.1 0x006D6E50 PC1.0 0x006D6F00 XB1.0 ?.
    __declspec(nothrow) NiD3DTextureStage();
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00772100 XB1.2.1 0x825CAAA8 PC1.2 0x008AAEE0 PC1.1 0x006D6E80 PC1.0 0x006D6F30 XB1.0 ?.
    __declspec(nothrow) ~NiD3DTextureStage();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetStage() const { return m_uiStage; }
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075FB10 XB1.2.1 ? PC1.2 0x007D76B0 PC1.1 0x006C4520 PC1.0 0x006C4400 XB1.0 ?.
    NiPointer<NiTexture> GetTexture() const throw();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetTextureFlags() const { return m_uiTextureFlags; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DTextureStageGroup* GetTextureStageGroup() const { return m_pkTextureStageGroup; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetTextureTransformFlags() const { return m_uiTextureTransformFlags; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    D3DMATRIX GetTextureTransformation() const { return m_kTextureTransformation; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRendererOwned(bool v) { m_bRendererOwned = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStage(UInt32 v) { m_uiStage = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTextureFlags(UInt32 v) { m_uiTextureFlags = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTextureTransformFlags(UInt32 v) { m_uiTextureTransformFlags = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTextureTransformation(D3DMATRIX v) { m_kTextureTransformation = v; }
    // Reference counting used by NiPointer<NiD3DTextureStage>.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void IncRefCount() { ++m_uiRefCount; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DecRefCount()
    {
        if (--m_uiRefCount == 0)
            DeleteThis();
    }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00772560 XB1.2.1 0x825CBD70 PC1.2 0x008AB3A0 PC1.1 0x006D72E0 PC1.0 0x006D7390 XB1.0 ?.
    void DeleteThis();
    // Static renderer hookup and pool management.
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00772060 XB1.2.1 0x825B25E0 PC1.2 0x008AAE40 PC1.1 0x006D6DE0 PC1.0 0x006D6E90 XB1.0 ?.
    static void SetD3DRenderer(NiD3DRenderer* pkD3DRenderer);
    static __declspec(nothrow) void InitializePools();
    static __declspec(nothrow) void ShutdownPools();
    static __declspec(nothrow) NiPointer<NiD3DTextureStage> CreateNewStage();
    void SetTextureTransformFlags(UInt32 uiFlags, const char* pszGlobalName = 0);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00771640 XB1.2.1 0x825CABC0 PC1.2 0x008AA420 PC1.1 0x006D6320 PC1.0 0x006D63D0 XB1.0 ?.
    void SetFilterMode(UInt32 eFilter);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007715E0 XB1.2.1 0x825CAB40 PC1.2 0x008AA3C0 PC1.1 0x006D62C0 PC1.0 0x006D6370 XB1.0 ?.
    void SetClampMode(UInt32 eClamp);
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007716E0 XB1.2.1 ? PC1.2 0x008AA4C0 PC1.1 0x006D63A0 PC1.0 0x006D6450 XB1.0 ?.
    void ModifyClampMode(bool bNonPow2);
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00771790 XB1.2.1 ? PC1.2 0x008AA570 PC1.1 0x006D6430 PC1.0 0x006D64E0 XB1.0 ?.
    static void DisableStage(UInt32 uiStage);
    // Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x00772150 XB1.2.1 ? PC1.2 0x008AAF30 PC1.1 0x006D6ED0 PC1.0 0x006D6F80 XB1.0 ?.
    void ApplyTextureTransform();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007721E0 XB1.2.1 ? PC1.2 0x008AAFC0 PC1.1 0x006D6F60 PC1.0 0x006D7010 XB1.0 ?.
    void ApplyTexture();
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00772400 XB1.2.1 0x825CBD10 PC1.2 0x008AB1E0 PC1.1 0x006D7180 PC1.0 0x006D7230 XB1.0 ?.
    bool ConfigureStage();
#ifdef VIBLIVION
    // Pass cache: whether the texture this stage would bind is already bound, without changing any state.
    bool BoundIsCurrent();
#endif
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00771830 XB1.2.1 ? PC1.2 0x008AA610 PC1.1 0x006D64C0 PC1.0 0x006D6570 XB1.0 ?.
    bool CalculateTransformationMatrix(UInt32 uiCalculationMethod, const D3DMATRIX* pkD3DMatSource);

    // GLOBAL PC1.2.1 0x00B42754 XB1.2.1 ? PC1.2 0x00BA3AD4 PC1.1 0x00B00D74 PC1.0 0x00AE70F4 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static NiD3DRenderer* ms_pkD3DRenderer;
    // GLOBAL PC1.2.1 0x00B42750 XB1.2.1 ? PC1.2 0x00BA3AD0 PC1.1 0x00B00D70 PC1.0 0x00AE70F0 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static D3DDevicePtr ms_pkD3DDevice;
    // GLOBAL PC1.2.1 0x00B42758 XB1.2.1 ? PC1.2 0x00BA3AD8 PC1.1 0x00B00D78 PC1.0 0x00AE70F8 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static NiD3DRenderState* ms_pkD3DRenderState;
    // GLOBAL PC1.2.1 0x00B4275C XB1.2.1 0x82A8466C PC1.2 0x00BA3ADC PC1.1 0x00B00D7C PC1.0 0x00AE70FC XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static NiTObjectPool<NiD3DTextureStage>* ms_pkTextureStagePool;
    // GLOBAL PC1.2.1 0x00B42760 XB1.2.1 ? PC1.2 0x00BA3AE0 PC1.1 0x00B00D80 PC1.0 0x00AE7100 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static D3DMATRIX ms_kCalculatedTextureTransformation;

    UInt32 m_uiStage;                            // 00. Name src: Gamebryo 1.2.2.6
    NiPointer<NiTexture> m_pkTexture;            // 04. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiTextureFlags;                     // 08. Name src: Gamebryo 1.2.2.6
    NiD3DTextureStageGroup* m_pkTextureStageGroup; // 0C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiTextureTransformFlags;            // 10. Name src: Gamebryo 1.2.2.6
    NiD3DGlobalConstantEntry* m_pkGlobalEntry;   // 14. Name src: Gamebryo 1.2.2.6
    D3DMATRIX m_kTextureTransformation;          // 18. Name src: Gamebryo 1.2.2.6
    UInt16 m_usObjTextureFlags;                  // 58. Name src: Gamebryo 2.3.0.1
    bool m_bTextureTransform;                    // 5A. Name src: Gamebryo 1.2.2.6
    bool m_bRendererOwned;                       // 5B. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRefCount;                         // 5C. Name src: Gamebryo 1.2.2.6

public:
    // Donor API declarations (NiD3DTextureStage; Gamebryo 2.3.0.1 / 1.2.2.6).
    // Type location src: Gamebryo 2.3.0.1.
    enum TSTextureFlags { TSTF_IGNORE = 0x00000000, TSTF_NONE = 0x00100000, TSTF_NDL_BASE = 0x00200000, TSTF_NDL_DARK = 0x00300000, TSTF_NDL_DETAIL = 0x00400000, TSTF_NDL_GLOSS = 0x00500000, TSTF_NDL_GLOW = 0x00600000, TSTF_NDL_BUMP = 0x00700000, TSTF_NDL_NORMAL = 0x00800000, TSTF_NDL_PARALLAX = 0x00900000, TSTF_NDL_TYPEMASK = 0x00F00000, TSTF_MAP_DECAL = 0x01000000, TSTF_MAP_SHADER = 0x02000000, TSTF_MAP_MASK = 0x0F000000, TSTF_MAP_USE_INDEX = 0x10000000, TSTF_MAP_USE_MASK = 0xF0000000, TSTF_INDEX_MASK = 0x0000FFFF, };
    // Type location src: Gamebryo 2.3.0.1.
    enum TSTextureTransformFlags { TSTTF_IGNORE = 0x00000000, TSTTF_GLOBAL = 0x10000000, TSTTF_CONSTANT = 0x20000000, TSTTF_SOURCE_MASK = 0xf0000000, TSTTF_NI_NO_CALC = 0x00000000, TSTTF_NI_WORLD_PARALLEL = 0x00000001, TSTTF_NI_WORLD_PERSPECTIVE = 0x00000002, TSTTF_NI_WORLD_SPHERE_MAP = 0x00000003, TSTTF_NI_CAMERA_SPHERE_MAP = 0x00000004, TSTTF_NI_SPECULAR_CUBE_MAP = 0x00000005, TSTTF_NI_DIFFUSE_CUBE_MAP = 0x00000006 };
    // Type location src: Gamebryo 2.3.0.1.
    enum TSObjTextureFlags { TSOTF_IGNORE = 0x0000, TSOTF_INDEX_MASK = 0x00FF, TSOTF_TYPE_MASK = 0xFF00, TSOTF_TYPE_SHIFT = 8 };
    static void SetD3DDevice(D3DDevicePtr pkD3DDevice);
    static void SetD3DRenderState(NiD3DRenderState* pkRS);
    bool GetUseIndexFromMap();
    unsigned short GetObjTextureFlags() const;
#if defined(XENON) || OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: the PC build moved this out of line into NiD3DDefaultShader.cpp.
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTexture(NiTexture* pkTexture) { m_pkTexture = pkTexture; }
#else
    void SetTexture(NiTexture* pkTexture);
#endif
    void SetNDLMap(unsigned int uiNDLMap);
    void SetDecalMap(unsigned int uiDecal);
    void SetShaderMap(unsigned int uiShaderMap);
    void SetUseIndexFromMap(bool bUse);
    void SetStageState(unsigned int uiState, unsigned int uiValue, bool bSave = false);
    void SetSamplerState(unsigned int uiState, unsigned int uiValue, bool bSave = false);
    void RemoveStageState(unsigned int uiState);
    void RemoveSamplerState(unsigned int uiState);
    bool IsTextureTransformation() const;
    void SetObjTextureFlags(unsigned short usObjTextureFlags);
    bool IsRendererOwned() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetTexCoordIndex() const;
    bool GetSaveTexCoordIndex() const;
    void ReturnStageToPool();
    void ModifyFilterMode(bool bMipmap, bool bAllowMiplerp);
    static NiCriticalSection ms_kTextureStagePoolCriticalSection;
};

#if DECOMP_LTCG
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
template <> void NiTArray<NiPointer<NiD3DTextureStage> >::SetAt(unsigned int index,
    const NiPointer<NiD3DTextureStage>& element);
#endif

#endif
