// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/speedtreebranchshader.h).
#ifndef GAMEBRYO_SPEEDTREEBRANCHSHADER_H
#define GAMEBRYO_SPEEDTREEBRANCHSHADER_H

#include "BSShader/BSShaderManager.h"
#include "BSShader/ShadowLightShader.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS SpeedTreeBranchShader. Name src: EXE
class SpeedTreeBranchShader : public ShadowLightShader
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00810B90 XB1.2.1 0x8272C5E8 PC1.2 0x0081FFC0 PC1.1 0x008AF610 PC1.0 0x008AEAA0 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00810AD0 XB1.2.1 0x8272B198 PC1.2 0x0081FF00 PC1.1 0x008AF560 PC1.0 0x008AE9F0 XB1.0 ?.
    SpeedTreeBranchShader(NiD3DShaderDeclaration* apDecl = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0080F1B0 XB1.2.1 0x8272B218 PC1.2 0x0081E5E0 PC1.1 0x008ADBB0 PC1.0 0x008AD040 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080F030 XB1.2.1 0x8272A6D0 PC1.2 0x0081E460 PC1.1 0x008ADA40 PC1.0 0x008ACED0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0080F1C0 XB1.2.1 0x8272B448 PC1.2 0x0081E5F0 PC1.1 0x008ADBC0 PC1.0 0x008AD050 XB1.0 ?.
    virtual bool Initialize();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00810950 XB1.2.1 0x8272C520 PC1.2 0x0081FD80 PC1.1 0x008AF390 PC1.0 0x008AE820 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080EFF0 XB1.2.1 0x8272B0D8 PC1.2 0x0081E420 PC1.1 0x008ADA10 PC1.0 0x008ACEA0 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00810AA0 XB1.2.1 0x8272B148 PC1.2 0x0081FED0 PC1.1 0x008AF530 PC1.0 0x008AE9C0 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0080F280 XB1.2.1 0x8272B588 PC1.2 0x0081E6B0 PC1.1 0x008ADC70 PC1.0 0x008AD100 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00883190 XB1.2.1 0x8278ACA8 PC1.2 0x008925F0 PC1.1 0x0092AA10 PC1.0 0x0092A510 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080FCE0 XB1.2.1 0x8272A760 PC1.2 0x0081F110 PC1.1 0x008AE720 PC1.0 0x008ADBB0 XB1.0 ?.
    virtual bool LoadVertexShaders();
    // Slot 0x30 (introduced here; SkinShader/ParallaxShader introduce their own 0x30).
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085BF20 XB1.2.1 0x82765770 PC1.2 0x0086B350 PC1.1 0x00931110 PC1.0 0x00930C10 XB1.0 ?.
    virtual void EnableConstantsForPass(UInt32 usPassEnum);
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00883260 XB1.2.1 0x8278ADA0 PC1.2 0x008926C0 PC1.1 0x0092AAD0 PC1.0 0x0092A5D0 XB1.0 ?.
    virtual void PresetPasses_1x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00884D50 XB1.2.1 0x8278B228 PC1.2 0x008941B0 PC1.1 0x0092C790 PC1.0 0x0092C290 XB1.0 ?.
    virtual void PresetPasses_2x();
    // Name & args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085BEA0 XB1.2.1 0x82765780 PC1.2 0x0086B2D0 PC1.1 0x00931080 PC1.0 0x00930B80 XB1.0 ?.
    virtual void UpdateTogglesConstant(NiGeometry* apGeometry, BSFogProperty* apFog, NiMaterialProperty* apMat);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00810630 XB1.2.1 0x8272AE50 PC1.2 0x0081FA60 PC1.1 0x008AF070 PC1.0 0x008AE500 XB1.0 ?.
    virtual void LoadPixelShaders();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0080FC20 XB1.2.1 0x8272C420 PC1.2 0x0081F050 PC1.1 0x008AE660 PC1.0 0x008ADAF0 XB1.0 ?.
    virtual UInt32 SetupShaderPrograms(NiGeometry*, const NiSkinInstance*, const NiSkinPartition::Partition*, NiGeometryData::RendererData*, const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085BF40 XB1.2.1 ? PC1.2 0x0086B370 PC1.1 0x00931130 PC1.0 0x00930C30 XB1.0 ?.
    void UpdatePipeline1x_AMBIENT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085BFD0 XB1.2.1 ? PC1.2 0x0086B400 PC1.1 0x009311B0 PC1.0 0x00930CB0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085C110 XB1.2.1 ? PC1.2 0x0086B540 PC1.1 0x009312E0 PC1.0 0x00930DE0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_F(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085C250 XB1.2.1 ? PC1.2 0x0086B680 PC1.1 0x00931420 PC1.0 0x00930F20 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFDIRANDPT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085D380 XB1.2.1 0x82766180 PC1.2 0x0086C7B0 PC1.1 0x009324C0 PC1.0 0x00931FC0 XB1.0 ?.
    void UpdatePipeline2x_AD2(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085D500 XB1.2.1 0x827662A0 PC1.2 0x0086C930 PC1.1 0x00932630 PC1.0 0x00932130 XB1.0 ?.
    void UpdatePipeline2x_AD2_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085D720 XB1.2.1 0x827663F0 PC1.2 0x0086CB50 PC1.1 0x00932830 PC1.0 0x00932330 XB1.0 ?.
    void UpdatePipeline2x_AD3(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085D8A0 XB1.2.1 0x82766510 PC1.2 0x0086CCD0 PC1.1 0x009329A0 PC1.0 0x009324A0 XB1.0 ?.
    void UpdatePipeline2x_AD3_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085C870 XB1.2.1 0x82765948 PC1.2 0x0086BCA0 PC1.1 0x00931A10 PC1.0 0x00931510 XB1.0 ?.
    void UpdatePipeline2x_ADT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085CA00 XB1.2.1 0x82765A78 PC1.2 0x0086BE30 PC1.1 0x00931B90 PC1.0 0x00931690 XB1.0 ?.
    void UpdatePipeline2x_ADT_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085CC20 XB1.2.1 0x82765BD8 PC1.2 0x0086C050 PC1.1 F0x00931A10 PC1.0 F0x00931510 XB1.0 ?.
    void UpdatePipeline2x_ADT2(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085CDB0 XB1.2.1 0x82765D08 PC1.2 0x0086C1E0 PC1.1 0x00931F20 PC1.0 0x00931A20 XB1.0 ?.
    void UpdatePipeline2x_ADT2_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085CFD0 XB1.2.1 0x82765E68 PC1.2 0x0086C400 PC1.1 0x00932130 PC1.0 0x00931C30 XB1.0 ?.
    void UpdatePipeline2x_ADTS(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085D160 XB1.2.1 0x827667C0 PC1.2 0x0086C590 PC1.1 0x009322B0 PC1.0 0x00931DB0 XB1.0 ?.
    void UpdatePipeline2x_ADTS_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085DAC0 XB1.2.1 0x82766660 PC1.2 0x0086CEF0 PC1.1 0x00932BA0 PC1.0 0x009326A0 XB1.0 ?.
    void UpdatePipeline2x_ADTS2(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085DC50 XB1.2.1 0x827667C0 PC1.2 0x0086D080 PC1.1 0x00932D20 PC1.0 0x00932820 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085C370 XB1.2.1 ? PC1.2 0x0086B7A0 PC1.1 0x00931530 PC1.0 0x00931030 XB1.0 ?.
    void UpdatePipeline1x_DIFFUSEDIR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085C450 XB1.2.1 ? PC1.2 0x0086B880 PC1.1 0x00931610 PC1.0 0x00931110 XB1.0 ?.
    void UpdatePipeline1x_DIFFUSEPT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085DE70 XB1.2.1 0x82766920 PC1.2 0x0086D2A0 PC1.1 0x00932F30 PC1.0 0x00932A30 XB1.0 ?.
    void UpdatePipeline2x_DIFFUSEPT2(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085DF60 XB1.2.1 0x827669D0 PC1.2 0x0086D390 PC1.1 F0x00932F30 PC1.0 F0x00932A30 XB1.0 ?.
    void UpdatePipeline2x_DIFFUSEPT3(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085C530 XB1.2.1 ? PC1.2 0x0086B960 PC1.1 0x009316F0 PC1.0 0x009311F0 XB1.0 ?.
    void UpdatePipeline1x_TEXTURE(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0085C610 XB1.2.1 ? PC1.2 0x0086BA40 PC1.1 0x009317C0 PC1.0 0x009312C0 XB1.0 ?.
    void UpdatePipeline2x_3XRENDERNORMALS_FIRE(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0085C6F0 XB1.2.1 0x82765810 PC1.2 0x0086BB20 PC1.1 0x009318A0 PC1.0 0x009313A0 XB1.0 ?.
    void UpdatePipeline2x_3XRENDERNORMALS_CLEAR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085E160 XB1.2.1 0x82766B80 PC1.2 0x0086D590 PC1.1 0x00933210 PC1.0 0x00932D10 XB1.0 ?.
    void UpdatePipeline2x_SPECULARDIR_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085E300 XB1.2.1 0x82766CA0 PC1.2 0x0086D730 PC1.1 0x009333A0 PC1.0 0x00932EA0 XB1.0 ?.
    void UpdatePipeline2x_SPECULARPT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0085E410 XB1.2.1 0x82766DA0 PC1.2 0x0086D840 PC1.1 0x009334A0 PC1.0 0x00932FA0 XB1.0 ?.
    void UpdatePipeline2x_LAND2xSPEC_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085C7D0 XB1.2.1 0x827658B8 PC1.2 0x0086BC00 PC1.1 0x00931980 PC1.0 0x00931480 XB1.0 ?.
    void UpdatePipeline2x_TEXEFFECT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085E050 XB1.2.1 0x82766A80 PC1.2 0x0086D480 PC1.1 0x00933110 PC1.0 0x00932C10 XB1.0 ?.
    void UpdatePipeline2x_SPECULARDIR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd);
    // FUNCTION PC1.2.1 0x0080F070 XB1.2.1 0x8272B228 PC1.2 0x0081E4A0 PC1.1 0x008ADA80 PC1.0 0x008ACF10 XB1.0 ?.
    virtual ~SpeedTreeBranchShader();

    NiPointer<NiD3DVertexShader> apkVertexShaders[0x1C]; // 9C. Name src: inferred
    NiPointer<NiD3DPixelShader> apkPixelShaders[0x0A]; // 10C. Name src: inferred
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00924E30 XB1.2.1 ? PC1.2 F0x006C07F0 PC1.1 F0x00686C40 PC1.0 F0x007A3C10 XB1.0 ?.
    virtual SInt32 GetShaderType();
};

// Type location src: inferred.
class NiD3DShaderConstantMap;
// Type location src: inferred.
class SpeedTreeShader
{
public:
    // Builds a translation matrix for the given slot (0-3) and stores its transpose in the matrix table.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1760 XB1.2.1 0x8270A618 PC1.2 0x008009C0 PC1.1 0x00895AC0 PC1.0 0x00895820 XB1.0 ?.
    static bool SetMatrixRotation(UInt32 auiSlot, float afX, float afY);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F16F0 XB1.2.1 0x8270A558 PC1.2 0x00800950 PC1.1 0x00895A60 PC1.0 0x008957C0 XB1.0 ?.
    static void SetShaderConstants(NiD3DShaderConstantMap* apMap, UInt32 auiRegister);
#ifdef VIBLIVION
    // Copies the wind matrices main set into the shader constants, while no frame is being drawn.
    static void PublishWindMatrices();
#endif
};

class NiRefObject;
// Name src: inferred.
// FUNCTION PC1.2.1 0x00883130 XB1.2.1 0x8278ABF0 PC1.2 0x00892590 PC1.1 0x0092A9B0 PC1.0 0x0092A4B0 XB1.0 ?.
NiRefObject* GetShadowLightPixelShader(UInt32 auiIndex);

extern float g_afSpeedTreeTreeData[4];

extern NiColorA g_akBranchColorsA[17];

extern NiColorA g_akBranchColorsB[11];

extern NiD3DPassPtr g_aspSpeedTreeBranchPasses[28];

#endif
