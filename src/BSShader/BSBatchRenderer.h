// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/bsbatchrenderer.h).
#ifndef BSSHADER_BSBATCHRENDERER_H
#define BSSHADER_BSBATCHRENDERER_H

#include "Types.h"

class NiGeometry;
class NiD3DShader;
class NiD3DPass;
class NiTexture;
class ShadowLightShader;
class NiPropertyState;
class BSShaderProperty;
class NiDynamicEffectState;
class NiTransform;
class SpeedTreeBranchShader;

// Type location src: FNV PDB.
struct BSBatchRenderer
{
    // FUNCTION PC1.2.1 0x007F5B50 XB1.2.1 0x827102D0 PC1.2 0x00804DB0 PC1.1 0x008B86A0 PC1.0 0x008B8490 XB1.0 ?.
    BSBatchRenderer();
    // FUNCTION PC1.2.1 F0x006C4090 XB1.2.1 ? PC1.2 F0x008F8590 PC1.1 F0x00788920 PC1.0 F0x0076AC10 XB1.0 ?.
    ~BSBatchRenderer();

    // Renders the queued geometry of one pass through its shaders.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F9410 XB1.2.1 0x82715448 PC1.2 0x008086A0 PC1.1 0x008BBF60 PC1.0 0x008BBD50 XB1.0 ?.
    void RenderDistantLODPassList(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apQueue, UInt16 ausPass);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F6FC0 XB1.2.1 0x827123F0 PC1.2 0x00806250 PC1.1 0x008B9B40 PC1.0 0x008B9930 XB1.0 ?.
    void RenderShadowLightPassList(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apQueue, UInt16 ausPass);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F7680 XB1.2.1 0x82712CD8 PC1.2 0x00806910 PC1.1 0x008BA200 PC1.0 0x008B9FF0 XB1.0 ?.
    void RenderTallGrassPassList(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apQueue, UInt16 ausPass);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F7EE0 XB1.2.1 0x82713808 PC1.2 0x00807170 PC1.1 0x008BAA40 PC1.0 0x008BA830 XB1.0 ?.
    void RenderSpeedTreeBranchPassList(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apQueue, UInt16 ausPass);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F86C0 XB1.2.1 0x82714280 PC1.2 0x00807950 PC1.1 0x008BB210 PC1.0 0x008BB000 XB1.0 ?.
    void RenderTransformPassList(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apQueue, UInt16 ausPass);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F8DB0 XB1.2.1 0x82714BD8 PC1.2 0x00808040 PC1.1 0x008BB910 PC1.0 0x008BB700 XB1.0 ?.
    void RenderAlphaTestPassList(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apQueue, UInt16 ausPass);
    // Flag masks of the pass enum (member helpers; the body does not use this).
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F5C40 XB1.2.1 ? PC1.2 0x00804EA0 PC1.1 0x008B8790 PC1.0 0x008B8580 XB1.0 ?.
    UInt32 GetVertexConstantMask(UInt16 ausPassEnum);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F5E80 XB1.2.1 ? PC1.2 0x008050E0 PC1.1 0x008B89C0 PC1.0 0x008B87B0 XB1.0 ?.
    UInt32 GetPixelConstantMask(UInt16 ausPassEnum);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F60F0 XB1.2.1 0x82711748 PC1.2 0x00805350 PC1.1 0x008B8C20 PC1.0 0x008B8A10 XB1.0 ?.
    void UpdatePassLights(UInt16 ausUnused, BSShaderProperty::RenderPass* apNew, BSShaderLightingProperty* apSource, BSShaderProperty::RenderPass* apOld);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F68C0 XB1.2.1 0x82711998 PC1.2 0x00805B50 PC1.1 0x008B9470 PC1.0 0x008B9260 XB1.0 ?.
    void EnableLightConstantsForPass(UInt16 ausIndex, bool abFlag, UInt32 auiMaskA, UInt32 auiMaskB, ShadowLightShader* apShader);
    // Inverse of a transform as a 4x4 matrix (member helper; the body does not use this).
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F5B80 XB1.2.1 0x827117D0 PC1.2 0x00804DE0 PC1.1 0x008B86C0 PC1.0 0x008B84B0 XB1.0 ?.
    void GetInverseTransformMatrix(const NiTransform* apkTransform, float* afOut);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F6A30 XB1.2.1 0x82711BA0 PC1.2 0x00805CC0 PC1.1 0x008B95D0 PC1.0 0x008B93C0 XB1.0 ?.
    void PrepareGeometry(NiGeometry* apGeometry);
    // Pass builder dispatch of the shadow light shader (member helper; the body does not use this).
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F6150 XB1.2.1 0x82711068 PC1.2 0x008053B0 PC1.1 0x008B8C80 PC1.0 0x008B8A70 XB1.0 ?.
    void UpdateLandPipeline(NiGeometry* apGeometry, UInt16 ausPassEnum, const NiPropertyState* apState, BSShaderProperty* apProperty, ShadowLightShader* apShader);
    // Pass builder dispatch of the SpeedTree branch shader (member helper; the body does not use this).
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F63D0 XB1.2.1 ? PC1.2 0x00805630 PC1.1 0x008B8F00 PC1.0 0x008B8CF0 XB1.0 ?.
    void UpdateSpeedTreeBranchPipeline(NiGeometry* apGeometry, UInt16 ausPassEnum, const NiPropertyState* apState, BSShaderProperty* apProperty, SpeedTreeBranchShader* apShader);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F6AE0 XB1.2.1 0x82711CE8 PC1.2 0x00805D70 PC1.1 0x008B9670 PC1.0 0x008B9460 XB1.0 ?.
    void UpdateAlphaTestPipeline(NiGeometry* apGeometry, UInt16 ausPass, const NiPropertyState* apState, BSShaderProperty* apProperty, ShadowLightShader* apShader);
    // Binds the changed textures, render states and shader constants of a pass.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F6BF0 XB1.2.1 0x82711DF8 PC1.2 0x00805E80 PC1.1 0x008B9780 PC1.0 0x008B9570 XB1.0 ?.
    void RenderGeometryPass(NiGeometry* apGeometry, NiD3DShader* apShader, NiD3DPass* apPass, bool abApplyStates);
#ifdef VIBLIVION
    // LandFuse: RenderShadowLightPassList for the LANDAD_A and LAND2xDIFF_A lists, a land chunk's run of layer passes
    // drawn as one.
    void RenderLandLayerListFused(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apQueue, UInt16 ausPass);
    // RenderGeometryPass without the draw.
    void PrepareGeometryPass(NiGeometry* apGeometry, NiD3DShader* apShader, NiD3DPass* apPass);
#endif

    NiTexture** apTextures;           // 00. Name src: inferred
};

#endif
