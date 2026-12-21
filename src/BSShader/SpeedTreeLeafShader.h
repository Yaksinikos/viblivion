// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/SpeedTreeLeafShader.h).
#ifndef GAMEBRYO_SPEEDTREELEAFSHADER_H
#define GAMEBRYO_SPEEDTREELEAFSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Types.h"

// CLASS SpeedTreeLeafShader. Name src: EXE
class BSShaderLightingProperty;
// Type location src: FNV PDB.
class SpeedTreeLeafShader : public BSShader
{
public:
    // GLOBAL PC1.2.1 0x00B4672C XB1.2.1 ? PC1.2 0x00BA22AC PC1.1 0x00B6C700 PC1.0 0x00B52A78 XB1.0 ?. Name src: FNV PDB
    static float fRockTime;
    // GLOBAL PC1.2.1 0x00B46730 XB1.2.1 ? PC1.2 0x00BA22B0 PC1.1 0x00B6C704 PC1.0 0x00B52A7C XB1.0 ?. Name src: FNV PDB
    static float fRustleTime;
    // The leaf vertex shader's "grouped constants" block (registers 0xB..0x10).
    // GLOBAL PC1.2.1 0x00B46738 XB1.2.1 ? PC1.2 0x00BA22B8 PC1.1 0x00B6C708 PC1.0 0x00B52A80 XB1.0 ?. Name src: FNV PDB
    static NiColorA pGroupedVertexConstants[6];
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F0210 XB1.2.1 0x8270A810 PC1.2 0x007FF470 PC1.1 0x00894500 PC1.0 0x00894260 XB1.0 ?.
    static void UpdateWindTimers(float fA, float fB, float fC, float fD);
#ifdef VIBLIVION
    // Copies the leaf wind timers/powers main set into the draw-side state while no frame is being drawn.
    static void PublishWindTimers();
#endif
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1410 XB1.2.1 0x8270BAF0 PC1.2 0x00800670 PC1.1 0x008957B0 PC1.0 0x00895510 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // FUNCTION PC1.2.1 0x007F1200 XB1.2.1 0x8270B2A8 PC1.2 0x00800460 PC1.1 0x00895580 PC1.0 0x008952E0 XB1.0 ?.
    SpeedTreeLeafShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007F0370 XB1.2.1 0x8270AA58 PC1.2 0x007FF5D0 PC1.1 0x00894660 PC1.0 0x008943C0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F13B0 XB1.2.1 0x8270BCB0 PC1.2 0x00800610 PC1.1 0x00895750 PC1.0 0x008954B0 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Prepares the leaf pass for the geometry.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F0BC0 XB1.2.1 0x8270B5C8 PC1.2 0x007FFE20 PC1.1 0x00894ED0 PC1.0 0x00894C30 XB1.0 ?.
    void UpdatePipelineForInstance(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F15E0 XB1.2.1 0x8270BD38 PC1.2 0x00800840 PC1.1 0x00895950 PC1.0 0x008956B0 XB1.0 ?.
    virtual UInt32 SetupTransformations(NiGeometry* geometry, const NiSkinInstance* skin, const NiSkinPartition::Partition* partition, NiGeometryData::RendererData* rendererData, const NiPropertyState* state, const NiDynamicEffectState* effects, const NiTransform& world, const NiBound& worldBound);
    // Uploads the cached light data after the transform.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1170 XB1.2.1 ? PC1.2 0x008003D0 PC1.1 0x008954C0 PC1.0 0x00895220 XB1.0 ?.
    static void UpdateScaleAdjustment();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F0100 XB1.2.1 0x8270B168 PC1.2 0x007FF360 PC1.1 0x00894400 PC1.0 0x00894160 XB1.0 ?.
    void UpdatePointLights(BSShaderLightingProperty* apSTLSProp, const void* d3dInvWorld, float afWorldScale);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F09D0 XB1.2.1 0x8270B450 PC1.2 0x007FFC30 PC1.1 0x00894CE0 PC1.0 0x00894A40 XB1.0 ?.
    void LoadStagesAndPasses();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F07D0 XB1.2.1 0x8270AE58 PC1.2 0x007FFA30 PC1.1 0x00894AC0 PC1.0 0x00894820 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F0380 XB1.2.1 0x8270AA70 PC1.2 0x007FF5E0 PC1.1 0x00894670 PC1.0 0x008943D0 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1150 XB1.2.1 0x8270B290 PC1.2 0x008003B0 PC1.1 0x008954B0 PC1.0 0x00895210 XB1.0 ?.
    virtual void ClearPassStages();
    // FUNCTION PC1.2.1 0x007F0250 XB1.2.1 0x8270A858 PC1.2 0x007FF4B0 PC1.1 0x00894540 PC1.0 0x008942A0 XB1.0 ?.
    virtual ~SpeedTreeLeafShader();

    float pLeafMaps[192];                // 7C. Name src: FNV PDB
    NiPointer<NiD3DVertexShader> pVertexShader[4]; // 37C. Name src: FNV PDB
    NiPointer<NiD3DPixelShader> pPixelShader[2]; // 38C. Name src: FNV PDB
    NiD3DPassPtr sp1StagePass;               // 394. Name src: FNV PDB
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* geometry);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0080DD90 XB1.2.1 ? PC1.2 F0x007FF350 PC1.1 F0x008943F0 PC1.0 F0x0088BAB0 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C16C0 XB1.2.1 ? PC1.2 F0x007199D0 PC1.1 F0x0052E3F0 PC1.0 F0x0052E980 XB1.0 ?.
    virtual SInt32 GetShaderType();
};

#endif
