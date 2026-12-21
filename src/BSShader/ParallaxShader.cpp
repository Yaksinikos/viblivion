// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/parallaxshader.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStageGroup.h"
#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiMain/WorldSnap.h"
#endif
#include "BSShader/BlurShader.h"
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/CopyShader.h"
#include "BSShader/DebugShader.h"
#include "BSShader/DistantLODShader.h"
#include "BSShader/GeometryDecalShader.h"
#include "BSShader/GethitShader.h"
#include "BSShader/HairShader.h"
#include "BSShader/HDRShader.h"
#include "BSShader/Lighting30Shader.h"
#include "BSShader/MapShader.h"
#include "BSShader/MenuBGShader.h"
#include "BSShader/ParallaxShader.h"
#include "BSShader/ParticleShader.h"
#include "BSShader/PrecipitationShader.h"
#include "BSShader/RefractionShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#ifdef VIBLIVION
#include "BSShader/LandFuseShader.h"
#include "FpsUnlock.h"
#include <vector>
namespace
{
bool LandFuseUsable();
bool LandFusePointUsable();
}
#endif
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SkinShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DGeometryGroupManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include <windows.h>

// FUNCTION PC1.2.1 0x008091B0 XB1.2.1 0x82722B10 PC1.2 0x008184C0 PC1.1 0x008A6D20 PC1.0 0x008A61E0 XB1.0 ?.

// INIT PC1.2.1 0x00A11E20 XB1.2.1 ? PC1.2 0x00A053F0 PC1.1 0x009EEA20 PC1.0 0x009DD3D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B47614 XB1.2.1 ? PC1.2 0x00BA3194 PC1.1 0x00B6D688 PC1.0 0x00B53A00 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(ParallaxShader, ShadowLightShader);

// Values handed to the slot 25 setter.

// The original leaves eax untouched on return.
#pragma warning(disable: 4716)
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00807450 XB1.2.1 0x8271FFF0 PC1.2 0x008169C0 PC1.1 0x008A4FA0 PC1.0 0x008A4460 XB1.0 ?.
bool ParallaxShader::LoadVertexShaders()
{
    BSShader::tshader akSrc[36];
    akSrc[0].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akSrc[0].pMacros[0].Name = "PARALLAX";
    akSrc[0].pMacros[0].Definition = "";
    akSrc[0].pMacros[1].Name = 0;
    memset(&akSrc[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akSrc[1].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akSrc[1].pMacros[0].Name = "SKIN";
    akSrc[1].pMacros[0].Definition = "";
    akSrc[1].pMacros[1].Name = "PARALLAX";
    akSrc[1].pMacros[1].Definition = "";
    akSrc[1].pMacros[2].Name = 0;
    memset(&akSrc[1].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[2].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akSrc[2].pMacros[0].Name = "PARALLAX";
    akSrc[2].pMacros[0].Definition = "";
    akSrc[2].pMacros[1].Name = "PROJ_SHADOW";
    akSrc[2].pMacros[1].Definition = "";
    akSrc[2].pMacros[2].Name = 0;
    memset(&akSrc[2].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[3].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akSrc[3].pMacros[0].Name = "SKIN";
    akSrc[3].pMacros[0].Definition = "";
    akSrc[3].pMacros[1].Name = "PARALLAX";
    akSrc[3].pMacros[1].Definition = "";
    akSrc[3].pMacros[2].Name = "PROJ_SHADOW";
    akSrc[3].pMacros[2].Definition = "";
    akSrc[3].pMacros[3].Name = 0;
    memset(&akSrc[3].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[4].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akSrc[4].pMacros[0].Name = "LIGHTS";
    akSrc[4].pMacros[0].Definition = "2";
    akSrc[4].pMacros[1].Name = "PARALLAX";
    akSrc[4].pMacros[1].Definition = "";
    akSrc[4].pMacros[2].Name = 0;
    memset(&akSrc[4].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[5].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akSrc[5].pMacros[0].Name = "SKIN";
    akSrc[5].pMacros[0].Definition = "";
    akSrc[5].pMacros[1].Name = "LIGHTS";
    akSrc[5].pMacros[1].Definition = "2";
    akSrc[5].pMacros[2].Name = "PARALLAX";
    akSrc[5].pMacros[2].Definition = "";
    akSrc[5].pMacros[3].Name = 0;
    memset(&akSrc[5].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[6].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akSrc[6].pMacros[0].Name = "LIGHTS";
    akSrc[6].pMacros[0].Definition = "2";
    akSrc[6].pMacros[1].Name = "PARALLAX";
    akSrc[6].pMacros[1].Definition = "";
    akSrc[6].pMacros[2].Name = "PROJ_SHADOW";
    akSrc[6].pMacros[2].Definition = "";
    akSrc[6].pMacros[3].Name = 0;
    memset(&akSrc[6].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[7].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akSrc[7].pMacros[0].Name = "SKIN";
    akSrc[7].pMacros[0].Definition = "";
    akSrc[7].pMacros[1].Name = "LIGHTS";
    akSrc[7].pMacros[1].Definition = "2";
    akSrc[7].pMacros[2].Name = "PARALLAX";
    akSrc[7].pMacros[2].Definition = "";
    akSrc[7].pMacros[3].Name = "PROJ_SHADOW";
    akSrc[7].pMacros[3].Definition = "";
    akSrc[7].pMacros[4].Name = 0;
    memset(&akSrc[7].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akSrc[8].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akSrc[8].pMacros[0].Name = "SPECULAR";
    akSrc[8].pMacros[0].Definition = "";
    akSrc[8].pMacros[1].Name = "PARALLAX";
    akSrc[8].pMacros[1].Definition = "";
    akSrc[8].pMacros[2].Name = 0;
    memset(&akSrc[8].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[9].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akSrc[9].pMacros[0].Name = "SPECULAR";
    akSrc[9].pMacros[0].Definition = "";
    akSrc[9].pMacros[1].Name = "SKIN";
    akSrc[9].pMacros[1].Definition = "";
    akSrc[9].pMacros[2].Name = "PARALLAX";
    akSrc[9].pMacros[2].Definition = "";
    akSrc[9].pMacros[3].Name = 0;
    memset(&akSrc[9].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[10].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akSrc[10].pMacros[0].Name = "SPECULAR";
    akSrc[10].pMacros[0].Definition = "";
    akSrc[10].pMacros[1].Name = "PARALLAX";
    akSrc[10].pMacros[1].Definition = "";
    akSrc[10].pMacros[2].Name = "PROJ_SHADOW";
    akSrc[10].pMacros[2].Definition = "";
    akSrc[10].pMacros[3].Name = 0;
    memset(&akSrc[10].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[11].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akSrc[11].pMacros[0].Name = "SPECULAR";
    akSrc[11].pMacros[0].Definition = "";
    akSrc[11].pMacros[1].Name = "SKIN";
    akSrc[11].pMacros[1].Definition = "";
    akSrc[11].pMacros[2].Name = "PARALLAX";
    akSrc[11].pMacros[2].Definition = "";
    akSrc[11].pMacros[3].Name = "PROJ_SHADOW";
    akSrc[11].pMacros[3].Definition = "";
    akSrc[11].pMacros[4].Name = 0;
    memset(&akSrc[11].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akSrc[12].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akSrc[12].pMacros[0].Name = "SPECULAR";
    akSrc[12].pMacros[0].Definition = "";
    akSrc[12].pMacros[1].Name = "LIGHTS";
    akSrc[12].pMacros[1].Definition = "2";
    akSrc[12].pMacros[2].Name = "PARALLAX";
    akSrc[12].pMacros[2].Definition = "";
    akSrc[12].pMacros[3].Name = 0;
    memset(&akSrc[12].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[13].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akSrc[13].pMacros[0].Name = "SPECULAR";
    akSrc[13].pMacros[0].Definition = "";
    akSrc[13].pMacros[1].Name = "SKIN";
    akSrc[13].pMacros[1].Definition = "";
    akSrc[13].pMacros[2].Name = "LIGHTS";
    akSrc[13].pMacros[2].Definition = "2";
    akSrc[13].pMacros[3].Name = "PARALLAX";
    akSrc[13].pMacros[3].Definition = "";
    akSrc[13].pMacros[4].Name = 0;
    memset(&akSrc[13].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akSrc[14].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akSrc[14].pMacros[0].Name = "SPECULAR";
    akSrc[14].pMacros[0].Definition = "";
    akSrc[14].pMacros[1].Name = "LIGHTS";
    akSrc[14].pMacros[1].Definition = "2";
    akSrc[14].pMacros[2].Name = "PARALLAX";
    akSrc[14].pMacros[2].Definition = "";
    akSrc[14].pMacros[3].Name = "PROJ_SHADOW";
    akSrc[14].pMacros[3].Definition = "";
    akSrc[14].pMacros[4].Name = 0;
    memset(&akSrc[14].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akSrc[15].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akSrc[15].pMacros[0].Name = "SPECULAR";
    akSrc[15].pMacros[0].Definition = "";
    akSrc[15].pMacros[1].Name = "SKIN";
    akSrc[15].pMacros[1].Definition = "";
    akSrc[15].pMacros[2].Name = "LIGHTS";
    akSrc[15].pMacros[2].Definition = "2";
    akSrc[15].pMacros[3].Name = "PARALLAX";
    akSrc[15].pMacros[3].Definition = "";
    akSrc[15].pMacros[4].Name = "PROJ_SHADOW";
    akSrc[15].pMacros[4].Definition = "";
    akSrc[15].pMacros[5].Name = 0;
    memset(&akSrc[15].pMacros[5].Definition, 0, BSSHADER_MACRO_TAIL(5, Definition));
    akSrc[16].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akSrc[16].pMacros[0].Name = "LIGHTS";
    akSrc[16].pMacros[0].Definition = "2";
    akSrc[16].pMacros[1].Name = "PARALLAX";
    akSrc[16].pMacros[1].Definition = "";
    akSrc[16].pMacros[2].Name = 0;
    memset(&akSrc[16].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[17].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akSrc[17].pMacros[0].Name = "SKIN";
    akSrc[17].pMacros[0].Definition = "";
    akSrc[17].pMacros[1].Name = "LIGHTS";
    akSrc[17].pMacros[1].Definition = "2";
    akSrc[17].pMacros[2].Name = "PARALLAX";
    akSrc[17].pMacros[2].Definition = "";
    akSrc[17].pMacros[3].Name = 0;
    memset(&akSrc[17].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[18].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akSrc[18].pMacros[0].Name = "LIGHTS";
    akSrc[18].pMacros[0].Definition = "2";
    akSrc[18].pMacros[1].Name = "PARALLAX";
    akSrc[18].pMacros[1].Definition = "";
    akSrc[18].pMacros[2].Name = "PROJ_SHADOW";
    akSrc[18].pMacros[2].Definition = "";
    akSrc[18].pMacros[3].Name = 0;
    memset(&akSrc[18].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[19].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akSrc[19].pMacros[0].Name = "SKIN";
    akSrc[19].pMacros[0].Definition = "";
    akSrc[19].pMacros[1].Name = "LIGHTS";
    akSrc[19].pMacros[1].Definition = "2";
    akSrc[19].pMacros[2].Name = "PARALLAX";
    akSrc[19].pMacros[2].Definition = "";
    akSrc[19].pMacros[3].Name = "PROJ_SHADOW";
    akSrc[19].pMacros[3].Definition = "";
    akSrc[19].pMacros[4].Name = 0;
    memset(&akSrc[19].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akSrc[20].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akSrc[20].pMacros[0].Name = "LIGHTS";
    akSrc[20].pMacros[0].Definition = "3";
    akSrc[20].pMacros[1].Name = "PARALLAX";
    akSrc[20].pMacros[1].Definition = "";
    akSrc[20].pMacros[2].Name = 0;
    memset(&akSrc[20].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[21].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akSrc[21].pMacros[0].Name = "SKIN";
    akSrc[21].pMacros[0].Definition = "";
    akSrc[21].pMacros[1].Name = "LIGHTS";
    akSrc[21].pMacros[1].Definition = "3";
    akSrc[21].pMacros[2].Name = "PARALLAX";
    akSrc[21].pMacros[2].Definition = "";
    akSrc[21].pMacros[3].Name = 0;
    memset(&akSrc[21].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[22].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akSrc[22].pMacros[0].Name = "LIGHTS";
    akSrc[22].pMacros[0].Definition = "3";
    akSrc[22].pMacros[1].Name = "PARALLAX";
    akSrc[22].pMacros[1].Definition = "";
    akSrc[22].pMacros[2].Name = "PROJ_SHADOW";
    akSrc[22].pMacros[2].Definition = "";
    akSrc[22].pMacros[3].Name = 0;
    memset(&akSrc[22].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[23].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akSrc[23].pMacros[0].Name = "SKIN";
    akSrc[23].pMacros[0].Definition = "";
    akSrc[23].pMacros[1].Name = "LIGHTS";
    akSrc[23].pMacros[1].Definition = "3";
    akSrc[23].pMacros[2].Name = "PARALLAX";
    akSrc[23].pMacros[2].Definition = "";
    akSrc[23].pMacros[3].Name = "PROJ_SHADOW";
    akSrc[23].pMacros[3].Definition = "";
    akSrc[23].pMacros[4].Name = 0;
    memset(&akSrc[23].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akSrc[24].pFilename = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    akSrc[24].pMacros[0].Name = "LIGHTS";
    akSrc[24].pMacros[0].Definition = "2";
    akSrc[24].pMacros[1].Name = "PARALLAX";
    akSrc[24].pMacros[1].Definition = "";
    akSrc[24].pMacros[2].Name = 0;
    memset(&akSrc[24].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[25].pFilename = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    akSrc[25].pMacros[0].Name = "SKIN";
    akSrc[25].pMacros[0].Definition = "";
    akSrc[25].pMacros[1].Name = "LIGHTS";
    akSrc[25].pMacros[1].Definition = "2";
    akSrc[25].pMacros[2].Name = "PARALLAX";
    akSrc[25].pMacros[2].Definition = "";
    akSrc[25].pMacros[3].Name = 0;
    memset(&akSrc[25].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[26].pFilename = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    akSrc[26].pMacros[0].Name = "LIGHTS";
    akSrc[26].pMacros[0].Definition = "3";
    akSrc[26].pMacros[1].Name = "PARALLAX";
    akSrc[26].pMacros[1].Definition = "";
    akSrc[26].pMacros[2].Name = 0;
    memset(&akSrc[26].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[27].pFilename = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    akSrc[27].pMacros[0].Name = "SKIN";
    akSrc[27].pMacros[0].Definition = "";
    akSrc[27].pMacros[1].Name = "LIGHTS";
    akSrc[27].pMacros[1].Definition = "2";
    akSrc[27].pMacros[2].Name = "PARALLAX";
    akSrc[27].pMacros[2].Definition = "";
    akSrc[27].pMacros[3].Name = 0;
    memset(&akSrc[27].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[28].pFilename = "lighting\\2x\\v\\Texture.v.hlsl";
    akSrc[28].pMacros[0].Name = "PARALLAX";
    akSrc[28].pMacros[0].Definition = "";
    akSrc[28].pMacros[1].Name = 0;
    memset(&akSrc[28].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akSrc[29].pFilename = "lighting\\2x\\v\\Texture.v.hlsl";
    akSrc[29].pMacros[0].Name = "SKIN";
    akSrc[29].pMacros[0].Definition = "";
    akSrc[29].pMacros[1].Name = "PARALLAX";
    akSrc[29].pMacros[1].Definition = "";
    akSrc[29].pMacros[2].Name = 0;
    memset(&akSrc[29].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[30].pFilename = "lighting\\2x\\v\\Specular.v.hlsl";
    akSrc[30].pMacros[0].Name = "PARALLAX";
    akSrc[30].pMacros[0].Definition = "";
    akSrc[30].pMacros[1].Name = 0;
    memset(&akSrc[30].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akSrc[31].pFilename = "lighting\\2x\\v\\Specular.v.hlsl";
    akSrc[31].pMacros[0].Name = "SKIN";
    akSrc[31].pMacros[0].Definition = "";
    akSrc[31].pMacros[1].Name = "PARALLAX";
    akSrc[31].pMacros[1].Definition = "";
    akSrc[31].pMacros[2].Name = 0;
    memset(&akSrc[31].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[32].pFilename = "lighting\\2x\\v\\Specular.v.hlsl";
    akSrc[32].pMacros[0].Name = "PARALLAX";
    akSrc[32].pMacros[0].Definition = "";
    akSrc[32].pMacros[1].Name = "PROJ_SHADOW";
    akSrc[32].pMacros[1].Definition = "";
    akSrc[32].pMacros[2].Name = 0;
    memset(&akSrc[32].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[33].pFilename = "lighting\\2x\\v\\Specular.v.hlsl";
    akSrc[33].pMacros[0].Name = "SKIN";
    akSrc[33].pMacros[0].Definition = "";
    akSrc[33].pMacros[1].Name = "PARALLAX";
    akSrc[33].pMacros[1].Definition = "";
    akSrc[33].pMacros[2].Name = "PROJ_SHADOW";
    akSrc[33].pMacros[2].Definition = "";
    akSrc[33].pMacros[3].Name = 0;
    memset(&akSrc[33].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[34].pFilename = "lighting\\2x\\v\\Specular.v.hlsl";
    akSrc[34].pMacros[0].Name = "POINT";
    akSrc[34].pMacros[0].Definition = "";
    akSrc[34].pMacros[1].Name = "PARALLAX";
    akSrc[34].pMacros[1].Definition = "";
    akSrc[34].pMacros[2].Name = 0;
    memset(&akSrc[34].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[35].pFilename = "lighting\\2x\\v\\Specular.v.hlsl";
    akSrc[35].pMacros[0].Name = "POINT";
    akSrc[35].pMacros[0].Definition = "";
    akSrc[35].pMacros[1].Name = "SKIN";
    akSrc[35].pMacros[1].Definition = "";
    akSrc[35].pMacros[2].Name = "PARALLAX";
    akSrc[35].pMacros[2].Definition = "";
    akSrc[35].pMacros[3].Name = 0;
    memset(&akSrc[35].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    char szPath[0x104];
    char szName[0x104];
    if (BSShaderManager::eShaderLevel >= 2)
    {
        for (SInt32 i = 0; i < 0x24; ++i)
        {
            BSShader::MakePath(akSrc[i].pFilename, szPath);
            sprintf(szName, "PAR2%03i.vso", i);
            apkVertexShaders[i] = BSShader::CompileVertexShaderHLSL(szPath, akSrc[i].pMacros, "vs_2_0", szName, 0, 0);
        }
    }
#ifdef VIBLIVION
    return true;   // retail falls off the end; callers ignore the result
#endif
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00808190 XB1.2.1 0x827221A8 PC1.2 0x00817700 PC1.1 0x008A5D00 PC1.0 0x008A51C0 XB1.0 ?.
void ParallaxShader::LoadPixelShaders()
{
    BSShader::tshader akSrc[30];
    akSrc[0].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akSrc[0].pMacros[0].Name = "PARALLAX";
    akSrc[0].pMacros[0].Definition = "";
    akSrc[0].pMacros[1].Name = 0;
    memset(&akSrc[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akSrc[1].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akSrc[1].pMacros[0].Name = "PARALLAX";
    akSrc[1].pMacros[0].Definition = "";
    akSrc[1].pMacros[1].Name = "SI";
    akSrc[1].pMacros[1].Definition = "";
    akSrc[1].pMacros[2].Name = 0;
    memset(&akSrc[1].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[2].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akSrc[2].pMacros[0].Name = "PARALLAX";
    akSrc[2].pMacros[0].Definition = "";
    akSrc[2].pMacros[1].Name = "PROJ_SHADOW";
    akSrc[2].pMacros[1].Definition = "";
    akSrc[2].pMacros[2].Name = 0;
    memset(&akSrc[2].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[3].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akSrc[3].pMacros[0].Name = "PARALLAX";
    akSrc[3].pMacros[0].Definition = "";
    akSrc[3].pMacros[1].Name = "SI";
    akSrc[3].pMacros[1].Definition = "";
    akSrc[3].pMacros[2].Name = "PROJ_SHADOW";
    akSrc[3].pMacros[2].Definition = "";
    akSrc[3].pMacros[3].Name = 0;
    memset(&akSrc[3].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[4].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akSrc[4].pMacros[0].Name = "LIGHTS";
    akSrc[4].pMacros[0].Definition = "2";
    akSrc[4].pMacros[1].Name = "PARALLAX";
    akSrc[4].pMacros[1].Definition = "";
    akSrc[4].pMacros[2].Name = 0;
    memset(&akSrc[4].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[5].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akSrc[5].pMacros[0].Name = "LIGHTS";
    akSrc[5].pMacros[0].Definition = "2";
    akSrc[5].pMacros[1].Name = "PARALLAX";
    akSrc[5].pMacros[1].Definition = "";
    akSrc[5].pMacros[2].Name = "SI";
    akSrc[5].pMacros[2].Definition = "";
    akSrc[5].pMacros[3].Name = 0;
    memset(&akSrc[5].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[6].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akSrc[6].pMacros[0].Name = "LIGHTS";
    akSrc[6].pMacros[0].Definition = "2";
    akSrc[6].pMacros[1].Name = "PARALLAX";
    akSrc[6].pMacros[1].Definition = "";
    akSrc[6].pMacros[2].Name = "PROJ_SHADOW";
    akSrc[6].pMacros[2].Definition = "";
    akSrc[6].pMacros[3].Name = 0;
    memset(&akSrc[6].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[7].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akSrc[7].pMacros[0].Name = "LIGHTS";
    akSrc[7].pMacros[0].Definition = "2";
    akSrc[7].pMacros[1].Name = "PARALLAX";
    akSrc[7].pMacros[1].Definition = "";
    akSrc[7].pMacros[2].Name = "SI";
    akSrc[7].pMacros[2].Definition = "";
    akSrc[7].pMacros[3].Name = "PROJ_SHADOW";
    akSrc[7].pMacros[3].Definition = "";
    akSrc[7].pMacros[4].Name = 0;
    memset(&akSrc[7].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akSrc[8].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akSrc[8].pMacros[0].Name = "SPECULAR";
    akSrc[8].pMacros[0].Definition = "";
    akSrc[8].pMacros[1].Name = "PARALLAX";
    akSrc[8].pMacros[1].Definition = "";
    akSrc[8].pMacros[2].Name = 0;
    memset(&akSrc[8].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[9].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akSrc[9].pMacros[0].Name = "SPECULAR";
    akSrc[9].pMacros[0].Definition = "";
    akSrc[9].pMacros[1].Name = "PARALLAX";
    akSrc[9].pMacros[1].Definition = "";
    akSrc[9].pMacros[2].Name = "SI";
    akSrc[9].pMacros[2].Definition = "";
    akSrc[9].pMacros[3].Name = 0;
    memset(&akSrc[9].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[10].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akSrc[10].pMacros[0].Name = "SPECULAR";
    akSrc[10].pMacros[0].Definition = "";
    akSrc[10].pMacros[1].Name = "PARALLAX";
    akSrc[10].pMacros[1].Definition = "";
    akSrc[10].pMacros[2].Name = "PROJ_SHADOW";
    akSrc[10].pMacros[2].Definition = "";
    akSrc[10].pMacros[3].Name = 0;
    memset(&akSrc[10].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[11].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akSrc[11].pMacros[0].Name = "SPECULAR";
    akSrc[11].pMacros[0].Definition = "";
    akSrc[11].pMacros[1].Name = "PARALLAX";
    akSrc[11].pMacros[1].Definition = "";
    akSrc[11].pMacros[2].Name = "SI";
    akSrc[11].pMacros[2].Definition = "";
    akSrc[11].pMacros[3].Name = "PROJ_SHADOW";
    akSrc[11].pMacros[3].Definition = "";
    akSrc[11].pMacros[4].Name = 0;
    memset(&akSrc[11].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akSrc[12].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    akSrc[12].pMacros[0].Name = "LIGHTS";
    akSrc[12].pMacros[0].Definition = "2";
    akSrc[12].pMacros[1].Name = "PARALLAX";
    akSrc[12].pMacros[1].Definition = "";
    akSrc[12].pMacros[2].Name = 0;
    memset(&akSrc[12].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[13].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    akSrc[13].pMacros[0].Name = "LIGHTS";
    akSrc[13].pMacros[0].Definition = "2";
    akSrc[13].pMacros[1].Name = "PARALLAX";
    akSrc[13].pMacros[1].Definition = "";
    akSrc[13].pMacros[2].Name = "SI";
    akSrc[13].pMacros[2].Definition = "";
    akSrc[13].pMacros[3].Name = 0;
    memset(&akSrc[13].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[14].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    akSrc[14].pMacros[0].Name = "LIGHTS";
    akSrc[14].pMacros[0].Definition = "2";
    akSrc[14].pMacros[1].Name = "PARALLAX";
    akSrc[14].pMacros[1].Definition = "";
    akSrc[14].pMacros[2].Name = "PROJ_SHADOW";
    akSrc[14].pMacros[2].Definition = "";
    akSrc[14].pMacros[3].Name = 0;
    memset(&akSrc[14].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[15].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    akSrc[15].pMacros[0].Name = "LIGHTS";
    akSrc[15].pMacros[0].Definition = "2";
    akSrc[15].pMacros[1].Name = "PARALLAX";
    akSrc[15].pMacros[1].Definition = "";
    akSrc[15].pMacros[2].Name = "SI";
    akSrc[15].pMacros[2].Definition = "";
    akSrc[15].pMacros[3].Name = "PROJ_SHADOW";
    akSrc[15].pMacros[3].Definition = "";
    akSrc[15].pMacros[4].Name = 0;
    memset(&akSrc[15].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akSrc[16].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    akSrc[16].pMacros[0].Name = "LIGHTS";
    akSrc[16].pMacros[0].Definition = "3";
    akSrc[16].pMacros[1].Name = "PARALLAX";
    akSrc[16].pMacros[1].Definition = "";
    akSrc[16].pMacros[2].Name = 0;
    memset(&akSrc[16].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[17].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    akSrc[17].pMacros[0].Name = "LIGHTS";
    akSrc[17].pMacros[0].Definition = "3";
    akSrc[17].pMacros[1].Name = "PARALLAX";
    akSrc[17].pMacros[1].Definition = "";
    akSrc[17].pMacros[2].Name = "SI";
    akSrc[17].pMacros[2].Definition = "";
    akSrc[17].pMacros[3].Name = 0;
    memset(&akSrc[17].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[18].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    akSrc[18].pMacros[0].Name = "LIGHTS";
    akSrc[18].pMacros[0].Definition = "3";
    akSrc[18].pMacros[1].Name = "PARALLAX";
    akSrc[18].pMacros[1].Definition = "";
    akSrc[18].pMacros[2].Name = "PROJ_SHADOW";
    akSrc[18].pMacros[2].Definition = "";
    akSrc[18].pMacros[3].Name = 0;
    memset(&akSrc[18].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[19].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    akSrc[19].pMacros[0].Name = "LIGHTS";
    akSrc[19].pMacros[0].Definition = "3";
    akSrc[19].pMacros[1].Name = "PARALLAX";
    akSrc[19].pMacros[1].Definition = "";
    akSrc[19].pMacros[2].Name = "SI";
    akSrc[19].pMacros[2].Definition = "";
    akSrc[19].pMacros[3].Name = "PROJ_SHADOW";
    akSrc[19].pMacros[3].Definition = "";
    akSrc[19].pMacros[4].Name = 0;
    memset(&akSrc[19].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akSrc[20].pFilename = "lighting\\2x\\p\\DiffusePt.p.hlsl";
    akSrc[20].pMacros[0].Name = "LIGHTS";
    akSrc[20].pMacros[0].Definition = "2";
    akSrc[20].pMacros[1].Name = "PARALLAX";
    akSrc[20].pMacros[1].Definition = "";
    akSrc[20].pMacros[2].Name = 0;
    memset(&akSrc[20].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[21].pFilename = "lighting\\2x\\p\\DiffusePt.p.hlsl";
    akSrc[21].pMacros[0].Name = "LIGHTS";
    akSrc[21].pMacros[0].Definition = "3";
    akSrc[21].pMacros[1].Name = "PARALLAX";
    akSrc[21].pMacros[1].Definition = "";
    akSrc[21].pMacros[2].Name = 0;
    memset(&akSrc[21].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[22].pFilename = "lighting\\2x\\p\\Texture.p.hlsl";
    akSrc[22].pMacros[0].Name = "PARALLAX";
    akSrc[22].pMacros[0].Definition = "";
    akSrc[22].pMacros[1].Name = 0;
    memset(&akSrc[22].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akSrc[23].pFilename = "lighting\\2x\\p\\Specular.p.hlsl";
    akSrc[23].pMacros[0].Name = "PARALLAX";
    akSrc[23].pMacros[0].Definition = "";
    akSrc[23].pMacros[1].Name = 0;
    memset(&akSrc[23].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akSrc[24].pFilename = "lighting\\2x\\p\\Specular.p.hlsl";
    akSrc[24].pMacros[0].Name = "PARALLAX";
    akSrc[24].pMacros[0].Definition = "";
    akSrc[24].pMacros[1].Name = "PROJ_SHADOW";
    akSrc[24].pMacros[1].Definition = "";
    akSrc[24].pMacros[2].Name = 0;
    memset(&akSrc[24].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[25].pFilename = "lighting\\2x\\p\\Specular.p.hlsl";
    akSrc[25].pMacros[0].Name = "POINT";
    akSrc[25].pMacros[0].Definition = "";
    akSrc[25].pMacros[1].Name = "PARALLAX";
    akSrc[25].pMacros[1].Definition = "";
    akSrc[25].pMacros[2].Name = 0;
    memset(&akSrc[25].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akSrc[26].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akSrc[26].pMacros[0].Name = "SPECULAR";
    akSrc[26].pMacros[0].Definition = "";
    akSrc[26].pMacros[1].Name = "LIGHTS";
    akSrc[26].pMacros[1].Definition = "2";
    akSrc[26].pMacros[2].Name = "PARALLAX";
    akSrc[26].pMacros[2].Definition = "";
    akSrc[26].pMacros[3].Name = 0;
    memset(&akSrc[26].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akSrc[27].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akSrc[27].pMacros[0].Name = "SPECULAR";
    akSrc[27].pMacros[0].Definition = "";
    akSrc[27].pMacros[1].Name = "LIGHTS";
    akSrc[27].pMacros[1].Definition = "2";
    akSrc[27].pMacros[2].Name = "PARALLAX";
    akSrc[27].pMacros[2].Definition = "";
    akSrc[27].pMacros[3].Name = "SI";
    akSrc[27].pMacros[3].Definition = "";
    akSrc[27].pMacros[4].Name = 0;
    memset(&akSrc[27].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akSrc[28].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akSrc[28].pMacros[0].Name = "SPECULAR";
    akSrc[28].pMacros[0].Definition = "";
    akSrc[28].pMacros[1].Name = "LIGHTS";
    akSrc[28].pMacros[1].Definition = "2";
    akSrc[28].pMacros[2].Name = "PARALLAX";
    akSrc[28].pMacros[2].Definition = "";
    akSrc[28].pMacros[3].Name = "PROJ_SHADOW";
    akSrc[28].pMacros[3].Definition = "";
    akSrc[28].pMacros[4].Name = 0;
    memset(&akSrc[28].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akSrc[29].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akSrc[29].pMacros[0].Name = "SPECULAR";
    akSrc[29].pMacros[0].Definition = "";
    akSrc[29].pMacros[1].Name = "LIGHTS";
    akSrc[29].pMacros[1].Definition = "2";
    akSrc[29].pMacros[2].Name = "PARALLAX";
    akSrc[29].pMacros[2].Definition = "";
    akSrc[29].pMacros[3].Name = "SI";
    akSrc[29].pMacros[3].Definition = "";
    akSrc[29].pMacros[4].Name = "PROJ_SHADOW";
    akSrc[29].pMacros[4].Definition = "";
    akSrc[29].pMacros[5].Name = 0;
    memset(&akSrc[29].pMacros[5].Definition, 0, BSSHADER_MACRO_TAIL(5, Definition));
    char szPath[0x104];
    char szName[0x104];
    SInt32 iQuality = BSShaderManager::eShaderLevel;
    if (iQuality >= 2)
    {
        SInt32 i;
        for (i = 0; i < 26; ++i)
        {
            BSShader::MakePath(akSrc[i].pFilename, szPath);
            sprintf(szName, "PAR2%03i.pso", i);
            apkPixelShaders[i] = BSShader::CompilePixelShaderHLSL(szPath, akSrc[i].pMacros, "ps_2_0", szName, 0, 0);
        }
        if (iQuality >= 5)
        {
            for (i = 26; i < 30; ++i)
            {
                BSShader::MakePath(akSrc[i].pFilename, szPath);
                sprintf(szName, "PAR2%03i.pso", i);
                apkPixelShaders[i] = BSShader::CompilePixelShaderHLSL(szPath, akSrc[i].pMacros, "ps_2_0", szName, 0, 0);
            }
        }
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00808DF0 XB1.2.1 0x827229A8 PC1.2 F0x0081A000 PC1.1 0x008A6990 PC1.0 0x008A5E50 XB1.0 ?.
void ParallaxShader::CreateConstantMaps()
{
    ShadowLightShader** ppShared = (ShadowLightShader**)&BSShaderManager::GetSDInfo(1)->spShader;
    ShadowLightShader* pslsshader = *ppShared;
    NiPointer<NiD3DShaderConstantMap> ppixelshcmap = pslsshader->m_spPixelConstantMap;
    NiPointer<NiD3DShaderConstantMap> pvertexshcmap = pslsshader->m_spVertexConstantMap;
    m_spVertexConstantMap = pvertexshcmap;
    m_spPixelConstantMap = ppixelshcmap;
    spTexEffectPConstantMap = (NiD3DShaderConstantMap*)pslsshader->spTexEffectPConstantMap;
    spTexEffectVConstantMap = (NiD3DShaderConstantMap*)pslsshader->spTexEffectVConstantMap;
    spDefaultPixelConstantMap = (NiD3DShaderConstantMap*)pslsshader->spDefaultPixelConstantMap;
    spDefaultVertexConstantMap = (NiD3DShaderConstantMap*)pslsshader->spDefaultVertexConstantMap;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00809050 XB1.2.1 0x827208C0 PC1.2 0x00818360 PC1.1 0x008A6BD0 PC1.0 0x008A6090 XB1.0 ?.
void ParallaxShader::ClearPassStages()
{
    for (SInt32 i = 0; i < 60; i++)
        ClearPass(g_aspParallaxPasses[i]);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00809660 XB1.2.1 0x82722D08 PC1.2 0x00815AE0 PC1.1 0x008A7180 PC1.0 0x008A3550 XB1.0 ?.
void ParallaxShader::ReloadShaders()
{
    LoadShaders();
    PresetPasses();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008067A0 XB1.2.1 0x8271FF68 PC1.2 0x00815D10 PC1.1 0x008A42A0 PC1.0 0x008A3760 XB1.0 ?.
void ParallaxShader::RecreateRendererData()
{
    NiPointer<NiD3DVertexShader>* ppVertexShader = apkVertexShaders;
    UInt32 iCount = 0x24;
    do { if (*ppVertexShader) (*ppVertexShader)->RecreateRendererData(); ++ppVertexShader; } while (--iCount);
    NiPointer<NiD3DPixelShader>* ppPixelShader = apkPixelShaders;
    iCount = 0x1E;
    do { if (*ppPixelShader) (*ppPixelShader)->RecreateRendererData(); ++ppPixelShader; } while (--iCount);
    ShadowLightShader::RecreateRendererData();
}

// Shared passes released on reset.
// INIT PC1.2.1 0x00A11DF0 XB1.2.1 ? PC1.2 0x00A053C0 PC1.1 0x009EE9F0 PC1.0 0x009DD3A0 XB1.0 ?.
// DEST PC1.2.1 0x00A279D0 XB1.2.1 ? PC1.2 0x00A27070 PC1.1 0x009FB490 PC1.0 0x009E9E20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B47620 XB1.2.1 ? PC1.2 0x00BA31A0 PC1.1 0x00B6D598 PC1.0 0x00B53910 XB1.0 ?. Name src: inferred
NiD3DPassPtr g_aspParallaxPasses[60];

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008066E0 XB1.2.1 0x82720BD8 PC1.2 0x00815C50 PC1.1 0x008A41F0 PC1.0 0x008A36B0 XB1.0 ?.
bool ParallaxShader::Initialize()
{
    BSShader::Initialize();
    NiPointer<NiD3DVertexShader>* ppVertexShader = (NiPointer<NiD3DVertexShader>*)apkVertexShaders;
    UInt32 uiCount = 0x24;
    do
    {
        *ppVertexShader = 0;
        ++ppVertexShader;
    }
    while (--uiCount);
    NiPointer<NiD3DPixelShader>* ppPixelShader = (NiPointer<NiD3DPixelShader>*)apkPixelShaders;
    uiCount = 0x1E;
    do
    {
        *ppPixelShader = 0;
        ++ppPixelShader;
    }
    while (--uiCount);
    for (int i = 0; i < 60; i++)
        g_aspParallaxPasses[i] = 0;
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008094D0 XB1.2.1 0x82722B60 PC1.2 0x008187E0 PC1.1 0x008A7000 PC1.0 0x008A64C0 XB1.0 ?.
bool ParallaxShader::SetupGeometry(NiGeometry* apGeometry)
{
    BSShaderProperty* pProperty = (BSShaderProperty*)apGeometry->GetProperty(NiProperty::SHADE);
    if (!pProperty || (SInt32)pProperty->GetShaderPropertyType() < 5 || (SInt32)pProperty->GetShaderPropertyType() > 10)
    {
        if (pProperty)
        {
            apGeometry->RemoveProperty(UInt32(4));
        }
        BSShaderPPLightingProperty* pNew = new BSShaderPPLightingProperty;
        apGeometry->AttachProperty(pNew);
        pNew->ulFlags |= 0x800;
        pNew->iLastRenderPassState = 0;
        apGeometry->RemoveProperty(UInt32(0));
        if (!pNew->SetupGeometry(apGeometry))
        {
            apGeometry->DetachProperty(pNew);
            apGeometry->m_spShader = 0;
            return false;
        }
        if (!pNew->GetNormalTexture(0))
            return false;
    }
    return true;
}

// FUNCTION PC1.2.1 0x00809080 XB1.2.1 0x82720910 PC1.2 0x00818390 PC1.1 0x008A6C00 PC1.0 0x008A60C0 XB1.0 ?.
ParallaxShader::ParallaxShader(NiD3DShaderDeclaration* apDecl, NiRefObject* apB) : ShadowLightShader(apDecl, apB, 0, 0)
{
    bFirstPass = false;
    m_spDecl7C = apDecl;
    spSkinnedShaderDecl = apB;
    ePass = 0xFFFFFFFF;
}

// Texture target handed to the parallax height stage.
// Per-pass-type key words (shared with ShadowLightShader/Hair/Skin/SpeedTreeBranch), indexed by eBSSMPassEnum: the Xbox stores land at the
// Xbox enum values (BSSM_AD2_Px = 18 there, 76 on PC);
// GLOBAL PC1.2.1 0x00B43B20 XB1.2.1 ? PC1.2 0x00B9F6A0 PC1.1 0x00B69C98 PC1.0 0x00B50018 XB1.0 ?. Name src: inferred
UInt32 g_auiPassKey[0x1A4];
// Per-pass-type flag words, indexed by eBSSMPassEnum.
// GLOBAL PC1.2.1 0x00B441B0 XB1.2.1 ? PC1.2 0x00B9FD30 PC1.1 0x00B6A320 PC1.0 0x00B506A0 XB1.0 ?. Name src: inferred
UInt32 g_auiPassValue[0x1A4];

// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);
extern void SetLightColorSlot(UInt16 ausSlot, NiColorA akValue);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008067F0 XB1.2.1 0x82720D18 PC1.2 0x00815D60 PC1.1 0x008A42F0 PC1.0 0x008A37B0 XB1.0 ?.
UInt32 ParallaxShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    SInt32 iPassType = g_iShaderMode;
    NiPointer<NiRefObject> spUnused;
    UInt16 uiIndex = 0;
    BSShaderProperty* pProperty = (BSShaderProperty*)apState->GetShade();
    bool bColorSet = false;
    BSShaderProperty* pLightProperty = 0;
    // each bound re-reads the virtual type
    int bLight = pProperty && (SInt32)pProperty->GetShaderPropertyType() >= 1 && (SInt32)pProperty->GetShaderPropertyType() <= 10;
    pLightProperty = bLight ? pProperty : 0;
    BSShaderProperty* pAlphaProperty = 0;
    if (pLightProperty)
        {
        int bAlpha = pProperty && (SInt32)pProperty->GetShaderPropertyType() >= 5 && (SInt32)pProperty->GetShaderPropertyType() <= 10;
        pAlphaProperty = bAlpha ? pProperty : 0;
    }
    if (!pProperty)
    {
        if (g_pfnShaderLog)
            g_pfnShaderLog("Attempting to render geometry with a shader, but no shader property", 0);
        return 0;
    }
    if (apState->GetAlpha() && ((NiAlphaProperty*)apState->GetAlpha())->GetAlphaBlending() && pProperty->GetAlpha() < 1.0f)
    {
        float fAlpha = pProperty->GetAlpha();
        NiColorA kColor = *(const NiColorA*)&BSShaderLightingProperty::pShaderLightConstants[0].r;
        BSShaderLightingProperty::pShaderLightConstants[0] = NiColorA(kColor.r, kColor.g, kColor.b, fAlpha);
        bColorSet = true;
    }
    else
        pProperty->SetAlpha(1.0f);
#ifndef XENON
    // Pass/light-count debug colouring is not in the Xbox build.
    if (pLightProperty)
    {
        switch ((UInt16)BSShaderManager::usRenderMode)
        {
        case 2:
        {
            UInt16 usCount = pLightProperty->GetNumberofPasses(apGeometry);
            if (usCount > 0x10)
                usCount = 0x10;
            SetLightColorSlot(0, g_akBranchColorsA[usCount]);
            SetLightColorSlot(0x19, NiColorA::BLACK);
            break;
        }
        case 1:
        {
            UInt16 usCount = ((BSShaderLightingProperty*)pLightProperty)->GetNumberofActiveLights();
            if (usCount > 10)
                usCount = 10;
            SetLightColorSlot(0, g_akBranchColorsB[usCount]);
            SetLightColorSlot(0x19, NiColorA::BLACK);
            break;
        }
        }
    }
#endif
    switch (iPassType)
    {
        case BSSM_AD2_Px: UpdatePipeline2x_AD2_Px(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 0; break;
        case BSSM_AD2_GPx: UpdatePipeline2x_AD2_GPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 1; break;
        case BSSM_AD2_SPx: UpdatePipeline2x_AD2_SPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 2; break;
        case BSSM_AD2_SGPx: UpdatePipeline2x_AD2_SGPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 3; break;
        case BSSM_AD2_PxShp: UpdatePipeline2x_AD2_PxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 4; break;
        case BSSM_AD2_GPxShp: UpdatePipeline2x_AD2_GPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 5; break;
        case BSSM_AD2_SPxShp: UpdatePipeline2x_AD2_SPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 6; break;
        case BSSM_AD2_SGPxShp: UpdatePipeline2x_AD2_SGPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 7; break;
        case BSSM_AD3_Px: UpdatePipeline2x_AD3_Px(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 8; break;
        case BSSM_AD3_GPx: UpdatePipeline2x_AD3_GPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 9; break;
        case BSSM_AD3_SPx: UpdatePipeline2x_AD3_SPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 10; break;
        case BSSM_AD3_SGPx: UpdatePipeline2x_AD3_SGPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 11; break;
        case BSSM_AD3_PxShp: UpdatePipeline2x_AD3_PxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 12; break;
        case BSSM_AD3_GPxShp: UpdatePipeline2x_AD3_GPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 13; break;
        case BSSM_AD3_SPxShp: UpdatePipeline2x_AD3_SPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 14; break;
        case BSSM_AD3_SGPxShp: UpdatePipeline2x_AD3_SGPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 15; break;
        case BSSM_ADT_Px: UpdatePipeline2x_ADT_Px(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 16; break;
        case BSSM_ADT_GPx: UpdatePipeline2x_ADT_GPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 17; break;
        case BSSM_ADT_SPx: UpdatePipeline2x_ADT_SPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 18; break;
        case BSSM_ADT_SGPx: UpdatePipeline2x_ADT_SGPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 19; break;
        case BSSM_ADT_PxShp: UpdatePipeline2x_ADT_PxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 20; break;
        case BSSM_ADT_GPxShp: UpdatePipeline2x_ADT_GPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 21; break;
        case BSSM_ADT_SPxShp: UpdatePipeline2x_ADT_SPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 22; break;
        case BSSM_ADT_SGPxShp: UpdatePipeline2x_ADT_SGPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 23; break;
        case BSSM_ADT2_Px: UpdatePipeline2x_ADT2_Px(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 24; break;
        case BSSM_ADT2_GPx: UpdatePipeline2x_ADT2_GPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 25; break;
        case BSSM_ADT2_SPx: UpdatePipeline2x_ADT2_SPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 26; break;
        case BSSM_ADT2_SGPx: UpdatePipeline2x_ADT2_SGPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 27; break;
        case BSSM_ADT2_PxShp: UpdatePipeline2x_ADT2_PxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 28; break;
        case BSSM_ADT2_GPxShp: UpdatePipeline2x_ADT2_GPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 29; break;
        case BSSM_ADT2_SPxShp: UpdatePipeline2x_ADT2_SPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 30; break;
        case BSSM_ADT2_SGPxShp: UpdatePipeline2x_ADT2_SGPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 31; break;
        case BSSM_ADTS_Px: UpdatePipeline2x_ADTS_Px(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 32; break;
        case BSSM_ADTS_GPx: UpdatePipeline2x_ADTS_GPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 33; break;
        case BSSM_ADTS_SPx: UpdatePipeline2x_ADTS_SPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 34; break;
        case BSSM_ADTS_SGPx: UpdatePipeline2x_ADTS_SGPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 35; break;
        case BSSM_ADTS_PxShp: UpdatePipeline2x_ADTS_PxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 36; break;
        case BSSM_ADTS_GPxShp: UpdatePipeline2x_ADTS_GPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 37; break;
        case BSSM_ADTS_SPxShp: UpdatePipeline2x_ADTS_SPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 38; break;
        case BSSM_ADTS_SGPxShp: UpdatePipeline2x_ADTS_SGPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 39; break;
        case BSSM_ADTS2_Px: UpdatePipeline2x_ADTS2_Px(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 40; break;
        case BSSM_ADTS2_GPx: UpdatePipeline2x_ADTS2_GPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 41; break;
        case BSSM_ADTS2_SPx: UpdatePipeline2x_ADTS2_SPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 42; break;
        case BSSM_ADTS2_SGPx: UpdatePipeline2x_ADTS2_SGPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 43; break;
        case BSSM_ADTS2_PxShp: UpdatePipeline2x_ADTS2_PxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 44; break;
        case BSSM_ADTS2_GPxShp: UpdatePipeline2x_ADTS2_GPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 45; break;
        case BSSM_ADTS2_SPxShp: UpdatePipeline2x_ADTS2_SPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 46; break;
        case BSSM_ADTS2_SGPxShp: UpdatePipeline2x_ADTS2_SGPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 47; break;
        case BSSM_DIFFUSEPT2_Px: UpdatePipeline2x_DIFFUSEPT2_Px(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 48; break;
        case BSSM_DIFFUSEPT2_SPx: UpdatePipeline2x_DIFFUSEPT2_SPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 49; break;
        case BSSM_DIFFUSEPT3_Px: UpdatePipeline2x_DIFFUSEPT3_Px(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 50; break;
        case BSSM_DIFFUSEPT3_SPx: UpdatePipeline2x_DIFFUSEPT3_SPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 51; break;
        case BSSM_TEXTURE_Px: UpdatePipeline2x_TEXTURE_Px(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 52; break;
        case BSSM_TEXTURE_SPx: UpdatePipeline2x_TEXTURE_SPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 53; break;
        case BSSM_2x_SPECULARDIR_Px: UpdatePipeline2x_SPECULARDIR_Px(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 54; break;
        case BSSM_2x_SPECULARDIR_SPx: UpdatePipeline2x_SPECULARDIR_SPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 55; break;
        case BSSM_2x_SPECULARDIR_PxShp: UpdatePipeline2x_SPECULARDIR_PxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 56; break;
        case BSSM_2x_SPECULARDIR_SPxShp: UpdatePipeline2x_SPECULARDIR_SPxShp(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 57; break;
        case BSSM_2x_SPECULARPT_Px: UpdatePipeline2x_SPECULARPT_Px(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 58; break;
        case BSSM_2x_SPECULARPT_SPx: UpdatePipeline2x_SPECULARPT_SPx(apGeometry, apSkin, apState, pAlphaProperty); uiIndex = 59; break;
    default:
        return ShadowLightShader::UpdatePipeline(apGeometry, apSkin, apRendererData, apState, apEffects, arWorld, arWorldBound);
    }
    if (iPassType >= 0 && iPassType < BSSM_SHADOWLIGHT_PASS_COUNT)
    {
#ifndef XENON
        g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_FOGENABLE, 0, false);
        // The Xbox build only special-cases passes 0 and 1 here: no specular alpha-write or
        // self-illum alpha-only colour masks.
        if (iPassType >= BSSM_SPECULARDIR && iPassType <= BSSM_2x_SPECULARPT_Sb)
            g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_COLORWRITEENABLE, 0xF, false);
        else if (iPassType == BSSM_SELFILLUMALPHA || iPassType == BSSM_SELFILLUMALPHA_S || iPassType == BSSM_SELFILLUMALPHABLOCK || iPassType == BSSM_SELFILLUMALPHABLOCK_S)
            g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_COLORWRITEENABLE, 8, false);
        else
#endif
        if (iPassType == 0)
            g_aspParallaxPasses[16]->SetRenderState(D3DRS_COLORWRITEENABLE, 0, false);
        else if (iPassType == 1)
            g_aspParallaxPasses[18]->SetRenderState(D3DRS_COLORWRITEENABLE, 0, false);
        else
            g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
    }
    if ((UInt16)BSShaderManager::usRenderMode == 4)
    {
        g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_STENCILENABLE, 1, false);
        g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_STENCILFUNC, D3DCMP_ALWAYS, false);
        g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_INCR, false);
        g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP, false);
        g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP, false);
    }
    else
        g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    if (iPassType >= BSSM_LIT_PASS_FIRST && iPassType <= BSSM_FOG_S)
    {
        if (BSShaderManager::pCurrentRenderPass && BSShaderManager::pCurrentRenderPass->eAccumulationHint)
        {
            if (!(bColorSet))
            {
                g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
            }
            else
            {
                g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
                m_pkD3DRenderState->ApplyAlpha((NiAlphaProperty*)apState->GetAlpha());
            }
            g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
            g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
        }
        else
        {
            g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
            g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
            g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
        }
    }
    else if (iPassType <= BSSM_ADTS2_SGPxShp && iPassType > BSSM_ZONLY_At)
    {
        if (bColorSet)
            g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
        else
            g_aspParallaxPasses[uiIndex]->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    }
    if (BSShaderManager::pCurrentRenderPass && !BSShaderManager::pCurrentRenderPass->bFirstPass)
        BSShaderLightingProperty::pShaderLightConstants[31].g = 0.0f;
    return 0;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008736F0 XB1.2.1 0x8277E7A0 PC1.2 0x00882B50 PC1.1 0x0091B380 PC1.0 0x0091AEB0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_AD2_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[0];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008738A0 XB1.2.1 ? PC1.2 0x00882D00 PC1.1 0x0091B520 PC1.0 0x0091B050 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_AD2_GPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[1];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00873AA0 XB1.2.1 0x8277E9E0 PC1.2 0x00882F00 PC1.1 0x0091B710 PC1.0 0x0091B240 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_AD2_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[2];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00873C50 XB1.2.1 0x8277EAF8 PC1.2 0x008830B0 PC1.1 0x0091B8B0 PC1.0 0x0091B3E0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_AD2_SGPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[3];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00873E50 XB1.2.1 0x8277EC28 PC1.2 0x008832B0 PC1.1 0x0091BAA0 PC1.0 0x0091B5D0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_AD2_PxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[4];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00874090 XB1.2.1 0x8277ED70 PC1.2 0x008834F0 PC1.1 0x0091BCD0 PC1.0 0x0091B800 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_AD2_GPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[5];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00874310 XB1.2.1 0x8277EED0 PC1.2 0x00883770 PC1.1 0x0091BF30 PC1.0 0x0091BA60 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_AD2_SPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[6];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00874550 XB1.2.1 ? PC1.2 0x008839B0 PC1.1 0x0091C160 PC1.0 0x0091BC90 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_AD2_SGPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[7];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008747D0 XB1.2.1 ? PC1.2 0x00883C30 PC1.1 0x0091C3C0 PC1.0 0x0091BEF0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_AD3_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[8];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00874980 XB1.2.1 0x8277E8B0 PC1.2 0x00883DE0 PC1.1 0x0091C560 PC1.0 0x0091C090 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_AD3_GPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[9];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00874B80 XB1.2.1 0x8277F178 PC1.2 0x00883FE0 PC1.1 0x0091C750 PC1.0 0x0091C280 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_AD3_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[10];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00874D30 XB1.2.1 ? PC1.2 0x00884190 PC1.1 0x0091C8F0 PC1.0 0x0091C420 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_AD3_SGPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[11];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00874F30 XB1.2.1 ? PC1.2 0x00884390 PC1.1 0x0091CAE0 PC1.0 0x0091C610 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_AD3_PxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[12];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00875170 XB1.2.1 ? PC1.2 0x008845D0 PC1.1 0x0091CD10 PC1.0 0x0091C840 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_AD3_GPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[13];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008753F0 XB1.2.1 ? PC1.2 0x00884850 PC1.1 0x0091CF70 PC1.0 0x0091CAA0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_AD3_SPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[14];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00875630 XB1.2.1 ? PC1.2 0x00884A90 PC1.1 0x0091D1A0 PC1.0 0x0091CCD0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_AD3_SGPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[15];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008758B0 XB1.2.1 ? PC1.2 0x00884D10 PC1.1 0x0091D400 PC1.0 0x0091CF30 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADT_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[16];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00875A10 XB1.2.1 0x8277FC58 PC1.2 0x00884E70 PC1.1 0x0091D550 PC1.0 0x0091D080 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADT_GPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[17];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00875BD0 XB1.2.1 0x8277FB58 PC1.2 0x00885030 PC1.1 0x0091D700 PC1.0 0x0091D230 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADT_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[18];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00875D30 XB1.2.1 0x8277FE70 PC1.2 0x00885190 PC1.1 0x0091D850 PC1.0 0x0091D380 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADT_SGPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[19];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00875EF0 XB1.2.1 0x8277FF88 PC1.2 0x00885350 PC1.1 0x0091DA00 PC1.0 0x0091D530 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADT_PxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[20];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008760F0 XB1.2.1 0x827800B8 PC1.2 0x00885550 PC1.1 0x0091DBF0 PC1.0 0x0091D720 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADT_GPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[21];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00876340 XB1.2.1 0x82780200 PC1.2 0x008857A0 PC1.1 0x0091DE10 PC1.0 0x0091D940 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADT_SPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[22];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00876540 XB1.2.1 0x82780330 PC1.2 0x008859A0 PC1.1 0x0091E000 PC1.0 0x0091DB30 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADT_SGPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[23];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00876790 XB1.2.1 0x82780478 PC1.2 0x00885BF0 PC1.1 0x0091E220 PC1.0 0x0091DD50 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADT2_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[24];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00876940 XB1.2.1 0x82780590 PC1.2 0x00885DA0 PC1.1 0x0091E3C0 PC1.0 0x0091DEF0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADT2_GPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[25];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00876B40 XB1.2.1 ? PC1.2 0x00885FA0 PC1.1 0x0091E5B0 PC1.0 0x0091E0E0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADT2_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[26];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00876CF0 XB1.2.1 ? PC1.2 0x00886150 PC1.1 0x0091E750 PC1.0 0x0091E280 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADT2_SGPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[27];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00876EF0 XB1.2.1 0x82780908 PC1.2 0x00886350 PC1.1 0x0091E940 PC1.0 0x0091E470 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADT2_PxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[28];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00877130 XB1.2.1 ? PC1.2 0x00886590 PC1.1 0x0091EB70 PC1.0 0x0091E6A0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADT2_GPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[29];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008773B0 XB1.2.1 ? PC1.2 0x00886810 PC1.1 0x0091EDD0 PC1.0 0x0091E900 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADT2_SPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[30];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008775F0 XB1.2.1 ? PC1.2 0x00886A50 PC1.1 0x0091F000 PC1.0 0x0091EB30 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADT2_SGPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[31];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00877870 XB1.2.1 ? PC1.2 0x00886CD0 PC1.1 0x0091F260 PC1.0 0x0091ED90 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADTS_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[32];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00877A20 XB1.2.1 ? PC1.2 0x00886E80 PC1.1 0x0091F400 PC1.0 0x0091EF30 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADTS_GPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[33];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00877C30 XB1.2.1 ? PC1.2 0x00887090 PC1.1 0x0091F5F0 PC1.0 0x0091F120 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADTS_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[34];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00877DE0 XB1.2.1 ? PC1.2 0x00887240 PC1.1 0x0091F790 PC1.0 0x0091F2C0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADTS_SGPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[35];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00877FF0 XB1.2.1 ? PC1.2 0x00887450 PC1.1 0x0091F980 PC1.0 0x0091F4B0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADTS_PxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[36];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00878240 XB1.2.1 ? PC1.2 0x008876A0 PC1.1 0x0091FBB0 PC1.0 0x0091F6E0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADTS_GPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[37];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008784C0 XB1.2.1 ? PC1.2 0x00887920 PC1.1 0x0091FE20 PC1.0 0x0091F950 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADTS_SPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[38];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00878710 XB1.2.1 ? PC1.2 0x00887B70 PC1.1 0x00920050 PC1.0 0x0091FB80 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADTS_SGPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[39];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00878990 XB1.2.1 0x82781C88 PC1.2 0x00887DF0 PC1.1 0x009202C0 PC1.0 0x0091FDF0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADTS2_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[40];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00878B40 XB1.2.1 0x82781DA0 PC1.2 0x00887FA0 PC1.1 0x00920460 PC1.0 0x0091FF90 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADTS2_GPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[41];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00878D50 XB1.2.1 0x82781C88 PC1.2 0x008881B0 PC1.1 0x00920650 PC1.0 0x00920180 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADTS2_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[42];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00878F00 XB1.2.1 0x82781DA0 PC1.2 0x00888360 PC1.1 0x009207F0 PC1.0 0x00920320 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADTS2_SGPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[43];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00879110 XB1.2.1 0x82781ED8 PC1.2 0x00888570 PC1.1 0x009209E0 PC1.0 0x00920510 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADTS2_PxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[44];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00879360 XB1.2.1 0x82782050 PC1.2 0x008887C0 PC1.1 0x00920C10 PC1.0 0x00920740 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADTS2_GPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[45];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008795E0 XB1.2.1 0x827821E8 PC1.2 0x00888A40 PC1.1 0x00920E80 PC1.0 0x009209B0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADTS2_SPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspParallaxPasses[46];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00879830 XB1.2.1 0x82782360 PC1.2 0x00888C90 PC1.1 0x009210B0 PC1.0 0x00920BE0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_ADTS2_SGPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* spPass = g_aspParallaxPasses[47];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetGlowTexture(0);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00879AB0 XB1.2.1 0x827824F8 PC1.2 0x00888F10 PC1.1 0x00921320 PC1.0 0x00920E50 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_DIFFUSEPT2_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiD3DPass* spPass = g_aspParallaxPasses[48];
    UpdateTogglesConstant(apGeometry, 0, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00879C40 XB1.2.1 0x827825E8 PC1.2 0x008890A0 PC1.1 0x009214A0 PC1.0 0x00920FD0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_DIFFUSEPT2_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiD3DPass* spPass = g_aspParallaxPasses[49];
    UpdateTogglesConstant(apGeometry, 0, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00879DD0 XB1.2.1 0x827826D8 PC1.2 0x00889230 PC1.1 0x00921620 PC1.0 0x00921150 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_DIFFUSEPT3_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiD3DPass* spPass = g_aspParallaxPasses[50];
    UpdateTogglesConstant(apGeometry, 0, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00879F60 XB1.2.1 0x827827C8 PC1.2 0x008893C0 PC1.1 0x009217A0 PC1.0 0x009212D0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_DIFFUSEPT3_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiD3DPass* spPass = g_aspParallaxPasses[51];
    UpdateTogglesConstant(apGeometry, 0, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0087A0F0 XB1.2.1 ? PC1.2 0x00889550 PC1.1 0x00921920 PC1.0 0x00921450 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_TEXTURE_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiD3DPass* spPass = g_aspParallaxPasses[52];
    UpdateTogglesConstant(apGeometry, 0, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0087A1E0 XB1.2.1 0x827828B8 PC1.2 0x00889640 PC1.1 0x00921A00 PC1.0 0x00921530 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_TEXTURE_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiD3DPass* spPass = g_aspParallaxPasses[53];
    UpdateTogglesConstant(apGeometry, 0, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0087A2D0 XB1.2.1 0x82782A18 PC1.2 0x00889730 PC1.1 0x00921AE0 PC1.0 0x00921610 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_SPECULARDIR_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiD3DPass* spPass = g_aspParallaxPasses[54];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0087A420 XB1.2.1 0x82782B10 PC1.2 0x00889880 PC1.1 0x00921C20 PC1.0 0x00921750 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_SPECULARDIR_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiD3DPass* spPass = g_aspParallaxPasses[55];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0087A570 XB1.2.1 0x82782C08 PC1.2 0x008899D0 PC1.1 0x00921D60 PC1.0 0x00921890 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_SPECULARDIR_PxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiD3DPass* spPass = g_aspParallaxPasses[56];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0087A750 XB1.2.1 0x82782D30 PC1.2 0x00889BB0 PC1.1 0x00921F30 PC1.0 0x00921A60 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_SPECULARDIR_SPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiD3DPass* spPass = g_aspParallaxPasses[57];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0087A930 XB1.2.1 0x82782E58 PC1.2 0x00889D90 PC1.1 0x00922100 PC1.0 0x00921C30 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_SPECULARPT_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiD3DPass* spPass = g_aspParallaxPasses[58];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0087AAC0 XB1.2.1 0x82782F68 PC1.2 0x00889F20 PC1.1 0x00922290 PC1.0 0x00921DC0 XB1.0 ?.
void ParallaxShader::UpdatePipeline2x_SPECULARPT_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiD3DPass* spPass = g_aspParallaxPasses[59];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// FUNCTION PC1.2.1 0x00806590 XB1.2.1 0x827209B8 PC1.2 0x00815B00 PC1.1 0x008A40B0 PC1.0 0x008A3570 XB1.0 ?.
ParallaxShader::~ParallaxShader()
{
    for (UInt32 i = 0; i < 36; ++i)
        apkVertexShaders[i] = 0;
    for (UInt32 i = 0; i < 30; ++i)
        apkPixelShaders[i] = 0;
    for (int i = 0; i < 60; i++)
        g_aspParallaxPasses[i] = 0;
}

// Builds a 4x4 matrix from the inverse of a transform.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007F5B80 XB1.2.1 0x827117D0 PC1.2 0x00804DE0 PC1.1 0x008B86C0 PC1.0 0x008B84B0 XB1.0 ?.
void BSBatchRenderer::GetInverseTransformMatrix(const NiTransform* apkTransform, float* afOut)
{
    float afInverse[13];
    afOut[14] = 0.0f;
    afOut[13] = 0.0f;
    afOut[12] = 0.0f;
    afOut[11] = 0.0f;
    afOut[9] = 0.0f;
    afOut[8] = 0.0f;
    afOut[7] = 0.0f;
    afOut[6] = 0.0f;
    afOut[4] = 0.0f;
    afOut[3] = 0.0f;
    afOut[2] = 0.0f;
    afOut[1] = 0.0f;
    afOut[15] = 1.0f;
    afOut[10] = 1.0f;
    afOut[5] = 1.0f;
    afOut[0] = 1.0f;
    apkTransform->Invert(*(NiTransform*)afInverse);
    float fScale = afInverse[12];
    afOut[0] = afInverse[0] * fScale;
    afOut[1] = afInverse[3] * fScale;
    afOut[2] = afInverse[6] * fScale;
    afOut[4] = afInverse[1] * fScale;
    afOut[5] = afInverse[4] * fScale;
    afOut[6] = afInverse[7] * fScale;
    afOut[8] = afInverse[2] * fScale;
    afOut[9] = afInverse[5] * fScale;
    afOut[10] = afInverse[8] * fScale;
    afOut[12] = afInverse[9];
    afOut[13] = afInverse[10];
    afOut[14] = afInverse[11];
    afOut[15] = 1.0f;
}

// Records a geometry's states in the renderer and adds its data to the geometry group.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007F6A30 XB1.2.1 0x82711BA0 PC1.2 0x00805CC0 PC1.1 0x008B95D0 PC1.0 0x008B93C0 XB1.0 ?.
void BSBatchRenderer::PrepareGeometry(NiGeometry* apGeometry)
{
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    pRenderer->m_pkCurrProp = ((NiGeometry*)apGeometry)->GetPropertyState();
    pRenderer->m_pkCurrEffects = ((NiGeometry*)apGeometry)->GetEffectState();
    pRenderer->m_pkGeometryGroupManager->AddObjectToGroup((NiGeometryGroup*)pRenderer->m_pkDefaultGroup, apGeometry->GetModelData(), 0, false, 0, 0);
}

// Fills a pass with the diffuse and normal textures of a property.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007F6AE0 XB1.2.1 0x82711CE8 PC1.2 0x00805D70 PC1.1 0x008B9670 PC1.0 0x008B9460 XB1.0 ?.
void BSBatchRenderer::UpdateAlphaTestPipeline(NiGeometry* apGeometry, UInt16 ausPass, const NiPropertyState* apState, BSShaderProperty* apProperty, ShadowLightShader* apShader)
{
    NiD3DPass* pPass = ShadowLightShader::spPass[ausPass];
    NiD3DTextureStage* pStage = pPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = ((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = pPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)apShader->GetNormalMap(apProperty, 0);
    UInt8 ucValue = apState->GetAlpha()->GetTestRef();
    pPass->SetRenderState(D3DRS_ALPHAREF, ucValue, false);
    if (((NiGeometry*)apGeometry)->GetModelData()->GetColors())
        BSShaderLightingProperty::pShaderLightConstants[31].r = 1.0f;
    else
        BSShaderLightingProperty::pShaderLightConstants[31].r = 0.0f;
}

extern void ResetLightSlots();

// Name src: inferred.
// FUNCTION PC1.2.1 0x007F9410 XB1.2.1 0x82715448 PC1.2 0x008086A0 PC1.1 0x008BBF60 PC1.0 0x008BBD50 XB1.0 ?.
void BSBatchRenderer::RenderDistantLODPassList(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apQueue, UInt16 ausPass)
{
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::ListItem* pPos = apQueue->pHead;
    BSShaderProperty::RenderPass* pItem = apQueue->GetNext(pPos);
    NiGeometry* pGeom = pItem->pGeometry;
    NiGeometryData* pData = pGeom->GetModelData();
    NiPropertyState* pState = ((NiGeometry*)pGeom)->GetPropertyState();
    BSShaderProperty* pProp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
    NiD3DShader* pShader = (NiD3DShader*)pGeom->GetShader();
    pRenderer->GetD3DDevice()->SetSamplerState(0, D3DSAMP_MIPMAPLODBIAS, *(DWORD*)&BSShaderManager::fLODTreeMipMapLODBias);
    // Geometry with no passes for this shader is skipped up to the first one that has some.
    DistantLODGroup* pGroup = ((DistantLODShaderProperty*)pProp)->pGroup;
    while (pGroup->GetInstanceCount() == 0)
    {
        if (!pPos)
        {
            ((BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >*)apQueue)->RemoveAll();
            return;
        }
        pItem = apQueue->GetNext(pPos);
        pGeom = pItem->pGeometry;
        pData = pGeom->GetModelData();
        pState = ((NiGeometry*)pGeom)->GetPropertyState();
        pProp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
        pShader = (NiD3DShader*)pGeom->GetShader();
        pGroup = ((DistantLODShaderProperty*)pProp)->pGroup;
    }
#ifdef VIBLIVION
    NiTransform kWorld = SnapWorld(pGeom);
    NiBound kBound = SnapWorldBound(pGeom);
#else
    NiTransform kWorld = pGeom->GetWorldTransform();
    NiBound kBound = pGeom->GetWorldBound();
#endif
    g_iShaderMode = ausPass;
    BSShaderManager::pCurrentRenderPass = pItem;
    ResetLightSlots();
    UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, 0);
    PrepareGeometry(pGeom);
    NiGeometryData::RendererData* pRendererData = pData->GetRendererData();
    pShader->PreProcessPipeline(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->UpdatePipeline(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->FirstPass();
    NiD3DPass* pPass = pShader->m_spCurrentPass;
    pShader->SetupRenderingPass(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->SetupTransformations(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->PrepareGeometryForRendering(pGeom, 0, pRendererData, pState);
    pShader->SetupShaderPrograms(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pGeom->OnlyRenderImmediate(NiRenderer::GetRenderer());
    NiGeometryData* pPrevData = pData;
    memset(apTextures, 0, NiD3DPass::ms_uiMaxTextureBlendStages * sizeof(NiTexture*));
    while (pPos)
    {
        pItem = apQueue->GetNext(pPos);
        pGeom = pItem->pGeometry;
        pData = pGeom->GetModelData();
        pState = ((NiGeometry*)pGeom)->GetPropertyState();
        pProp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
        pGroup = ((DistantLODShaderProperty*)pProp)->pGroup;
        if (pGroup->GetInstanceCount() <= 0U)
            continue;
        g_iShaderMode = ausPass;
        BSShaderManager::pCurrentRenderPass = pItem;
        if (pPrevData != pData)
        {
            PrepareGeometry(pGeom);
            pRendererData = pData->GetRendererData();
#ifdef VIBLIVION
            kWorld = SnapWorld(pGeom);
            kBound = SnapWorldBound(pGeom);
#else
            kWorld = pGeom->GetWorldTransform();
            kBound = pGeom->GetWorldBound();
#endif
            pShader->UpdatePipeline(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
            pShader->FirstPass();
            pPass = pShader->m_spCurrentPass;
            pShader->SetupTransformations(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
            pShader->PrepareGeometryForRendering(pGeom, 0, pRendererData, pState);
            RenderGeometryPass(pGeom, pShader, pPass, false);
        }
        else
        {
            // Same geometry data again: only the draw counts of the renderer data are refreshed.
            ((DistantLODShader*)pShader)->UpdateInstanceData(pProp);
            NiTriBasedGeomData* pTriData = (NiTriBasedGeomData*)pData;
            NiGeometryBufferData* pBuffer = (NiGeometryBufferData*)pRendererData;
            bool bStrips = ((DistantLODShaderProperty*)pProp)->pGroup->pInfo->bTristrip;
            UInt16 usTriangles;
            const UInt16* pusIndices;
            if (bStrips)
            {
                usTriangles = pTriData->GetActiveTriangleCount();
                pusIndices = ((NiTriStripsData*)pData)->GetStripLists();
            }
            else
            {
                usTriangles = pTriData->GetActiveTriangleCount();
                pusIndices = ((NiTriShapeData*)pData)->GetTriList();
            }
            pBuffer->SetIndices(usTriangles, pTriData->GetTriangleCount(), pusIndices, 0, 1);
            RenderGeometryPass(pGeom, pShader, pPass, false);
        }
        pPrevData = pData;
    }
    ((BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >*)apQueue)->RemoveAll();
    pShader->NextPass();
    pRenderer->m_pkD3DRenderState->SetInternalNormalizeNormals(0);
    pRenderer->GetD3DDevice()->SetSamplerState(0, D3DSAMP_MIPMAPLODBIAS, 0);
}

// Binds the changed textures, render states and shader constants of a pass for a geometry.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007F6BF0 XB1.2.1 0x82711DF8 PC1.2 0x00805E80 PC1.1 0x008B9780 PC1.0 0x008B9570 XB1.0 ?.
void BSBatchRenderer::RenderGeometryPass(NiGeometry* apGeometry, NiD3DShader* apShader, NiD3DPass* apPass, bool abApplyStates)
{
    NiGeometryData::RendererData* pRendererData = apGeometry->GetModelData()->GetRendererData();
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    NiD3DRenderState* pRenderState = pRenderer->m_pkD3DRenderState;
    NiD3DTextureManager* pTextureManager = pRenderer->m_pkTextureManager;
    UInt32 uiCount = apPass->m_uiStageCount;
    UInt32 i;
    for (i = 0; i < uiCount; i++)
    {
        NiD3DTextureStage* pStage = apPass->m_kStages.GetAt(i);
        bool bChanged = pStage && apTextures[i] != pStage->GetTexture();
        if (bChanged)
        {
            apTextures[i] = pStage->GetTexture();
            if (pStage->GetTexture() != 0)

            {
                bool bTextureChanged;
                bool bMipmap;
                bool bNonPow2;
                pRenderState->SetTexture(i, pTextureManager->PrepareTextureForRendering(pStage->GetTexture(), &bTextureChanged, &bMipmap, &bNonPow2));
            }
        }
        else if (!pStage)
            break;
    }
    if (abApplyStates && apPass->m_pkRenderStateGroup)
        apPass->m_pkRenderStateGroup->SetRenderStates();
    if (i < NiD3DPass::ms_uiMaxSamplers)
        NiD3DTextureStage::DisableStage(i);
    if (apPass->m_spPixelShader && apShader->m_spPixelConstantMap)
    {
#ifdef VIBLIVION
        apShader->m_spPixelConstantMap->SetShaderConstants(apPass->m_spPixelShader, apGeometry, 0, 0, (NiGeometryBufferData*)pRendererData, ((NiGeometry*)apGeometry)->GetPropertyState(), ((NiGeometry*)apGeometry)->GetEffectState(), &SnapWorld(apGeometry), &SnapWorldBound(apGeometry), 0, false);
#else
        apShader->m_spPixelConstantMap->SetShaderConstants(apPass->m_spPixelShader, apGeometry, 0, 0, (NiGeometryBufferData*)pRendererData, ((NiGeometry*)apGeometry)->GetPropertyState(), ((NiGeometry*)apGeometry)->GetEffectState(), &apGeometry->GetWorldTransform(), &apGeometry->GetWorldBound(), 0, false);
#endif
    }
    if (apPass->m_spVertexShader && apShader->m_spVertexConstantMap)
    {
#ifdef VIBLIVION
        apShader->m_spVertexConstantMap->SetShaderConstants(apPass->m_spVertexShader, apGeometry, 0, 0, (NiGeometryBufferData*)pRendererData, ((NiGeometry*)apGeometry)->GetPropertyState(), ((NiGeometry*)apGeometry)->GetEffectState(), &SnapWorld(apGeometry), &SnapWorldBound(apGeometry), 0, false);
#else
        apShader->m_spVertexConstantMap->SetShaderConstants(apPass->m_spVertexShader, apGeometry, 0, 0, (NiGeometryBufferData*)pRendererData, ((NiGeometry*)apGeometry)->GetPropertyState(), ((NiGeometry*)apGeometry)->GetEffectState(), &apGeometry->GetWorldTransform(), &apGeometry->GetWorldBound(), 0, false);
#endif
    }
    apGeometry->OnlyRenderImmediate(NiRenderer::GetRenderer());
}

extern void EnableConstantsForPassKey(UInt16 ausKey);

// Name src: inferred.
// FUNCTION PC1.2.1 0x007F6FC0 XB1.2.1 0x827123F0 PC1.2 0x00806250 PC1.1 0x008B9B40 PC1.0 0x008B9930 XB1.0 ?.
void BSBatchRenderer::RenderShadowLightPassList(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apQueue, UInt16 ausPass)
{
#ifdef VIBLIVION
    if ((ausPass == BSSM_LANDAD_A && FpsUnlock::bOptLandFuse && LandFuseUsable())
        || (ausPass == BSSM_LAND2xDIFF_A && FpsUnlock::bOptLandFusePoint && LandFusePointUsable()))
    {
        RenderLandLayerListFused(apQueue, ausPass);
        return;
    }
#endif
    NiRenderer* pRenderer = NiRenderer::GetRenderer();
    bool bLit = false;
    UInt32 uiMaskA = GetVertexConstantMask(ausPass);
    UInt32 uiMaskB = GetPixelConstantMask(ausPass);
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::ListItem* pPos = apQueue->pHead;
    BSShaderProperty::RenderPass* pItem = apQueue->GetNext(pPos);
    NiGeometry* pGeom = pItem->pGeometry;
    NiGeometryData* pData = pGeom->GetModelData();
#ifdef VIBLIVION
    NiTransform kWorld = SnapWorld(pGeom);
    NiBound kBound = SnapWorldBound(pGeom);
#else
    NiTransform kWorld = pGeom->GetWorldTransform();
    NiBound kBound = pGeom->GetWorldBound();
#endif
    NiPropertyState* pState = ((NiGeometry*)pGeom)->GetPropertyState();
    NiD3DShader* pShader = (NiD3DShader*)pGeom->GetShader();
    BSShaderProperty* pProp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
    g_iShaderMode = ausPass;
    BSShaderManager::pCurrentRenderPass = pItem;
    ResetLightSlots();
    UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, 0);
    PrepareGeometry(pGeom);
    NiGeometryData::RendererData* pRendererData = pData->GetRendererData();
    pShader->PreProcessPipeline(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->UpdatePipeline(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->FirstPass();
    NiD3DPass* pPass = pShader->m_spCurrentPass;
    pShader->SetupRenderingPass(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->SetupTransformations(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->PrepareGeometryForRendering(pGeom, 0, pRendererData, pState);
    pShader->SetupShaderPrograms(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    NiD3DRenderState* pRenderState = ((NiD3DRenderer*)NiRenderer::GetRenderer())->m_pkD3DRenderState;
    UInt16 usIndex = NiD3DTextureStageGroup::ms_ausSamplerStateToArrayIndex[D3DSAMP_MIPFILTER];
    if (usIndex < 5)
    {
        UInt32* puiCurrent = &pRenderState->m_akSamplerStateSettings[1][usIndex].m_uiCurrValue;
        if (*puiCurrent != 2)
        {
            *puiCurrent = 2;
#ifdef VIBLIVION
            NiD3DRenderState::TouchStage(1);
#endif
            ((rhi::Device*)pRenderState->m_pkD3DDevice)->SetSamplerState(D3DSAMP_ADDRESSU, (D3DSAMPLERSTATETYPE)7, 2);
        }
    }
    pGeom->OnlyRenderImmediate(NiRenderer::GetRenderer());
    EnableConstantsForPassKey(ausPass);
    NiGeometryData* pPrevData = pData;
    memset(apTextures, 0, NiD3DPass::ms_uiMaxTextureBlendStages * sizeof(NiTexture*));
    while (pPos)
    {
        BSShaderProperty::RenderPass* pPrevItem = pItem;
        pItem = apQueue->GetNext(pPos);
        g_iShaderMode = ausPass;
        BSShaderManager::pCurrentRenderPass = pItem;
        pGeom = pItem->pGeometry;
        pData = pGeom->GetModelData();
        pState = ((NiGeometry*)pGeom)->GetPropertyState();
        pProp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
        if (pPrevData != pData)
        {
            if (bLit)
            {
                EnableLightConstantsForPass(ausPass, false, uiMaskA, uiMaskB, (ShadowLightShader*)pShader);
                bLit = false;
            }
            PrepareGeometry(pGeom);
            pRendererData = pData->GetRendererData();
#ifdef VIBLIVION
            kWorld = SnapWorld(pGeom);
            kBound = SnapWorldBound(pGeom);
#else
            kWorld = pGeom->GetWorldTransform();
            kBound = pGeom->GetWorldBound();
#endif
            UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, pPrevItem);
            UpdateLandPipeline(pGeom, ausPass, pState, pProp, (ShadowLightShader*)pShader);
            pShader->SetupTransformations(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
            pShader->PrepareGeometryForRendering(pGeom, 0, pRendererData, pState);
            RenderGeometryPass(pGeom, pShader, pPass, false);
        }
        else
        {
            if (!bLit)
            {
                EnableLightConstantsForPass(ausPass, true, uiMaskA, uiMaskB, (ShadowLightShader*)pShader);
                bLit = true;
            }
            UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, pPrevItem);
            UpdateLandPipeline(pGeom, ausPass, pState, pProp, (ShadowLightShader*)pShader);
            D3DXMATRIX kMatrix;
            GetInverseTransformMatrix(&kWorld, (float*)&kMatrix);
            ((ShadowLightShader*)pShader)->UpdatePointLights(&kMatrix, kWorld.m_fScale, ausPass, pGeom->GetSkinInstance());
            RenderGeometryPass(pGeom, pShader, pPass, false);
        }
        pPrevData = pData;
    }
    ((BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >*)apQueue)->RemoveAll();
    pShader->NextPass();
    ((NiD3DRenderer*)pRenderer)->m_pkD3DRenderState->SetInternalNormalizeNormals(0);
}

#ifdef VIBLIVION
namespace
{
// LandFuse shaders by layer set, fixed-point target and draw (colour or alpha), built on first use.
rhi::PixelShader* s_apLandFuseShader[256][2][2];
// The game's LANDAD_A shader the fused ones copy, and whether its light term is clamped.
NiD3DPixelShaderHandle s_hLandFuseRetail;
bool s_bLandFuseUsable, s_bLandFuseLightSat;

void LandFuseRelease(rhi::PixelShader** apShaders, UInt32 auiCount)
{
    for (UInt32 i = 0; i < auiCount; i++)
        if (apShaders[i])
        {
            apShaders[i]->Release();
            apShaders[i] = 0;
        }
}

rhi::PixelShader* LandFuseShaderFor(rhi::Device* apDevice, UInt32 auiLayers, bool abSat, bool abAlpha)
{
    rhi::PixelShader*& pShader = s_apLandFuseShader[auiLayers][abSat][abAlpha];
    if (!pShader)
    {
        std::vector<UInt32> kCode = LandFuseShader::Build(auiLayers, abSat, abAlpha, s_bLandFuseLightSat);
        if (FAILED(apDevice->CreatePixelShader((const DWORD*)kCode.data(), &pShader)))
            pShader = 0;
    }
    return pShader;
}

// Fusion needs the layer pass's shader to be the one LandFuseShader copies; checked once per shader object.
bool LandFuseUsable()
{
    NiD3DPass* pPass = ShadowLightShader::spPass[BSSM_LANDAD_A];
    NiD3DPixelShaderHandle hShader = pPass && pPass->m_spPixelShader ? pPass->m_spPixelShader->GetShaderHandle() : 0;
    if (!hShader)
        return false;
    if (hShader != s_hLandFuseRetail)
    {
        s_hLandFuseRetail = hShader;
        UINT uiSize = 0;
        std::vector<UInt32> kCode;
        if (SUCCEEDED(hShader->GetFunction(0, &uiSize)) && uiSize >= 8)
        {
            kCode.resize(uiSize / 4);
            if (FAILED(hShader->GetFunction(kCode.data(), &uiSize)))
                kCode.clear();
        }
        bool bLightSat = false;
        s_bLandFuseUsable = !kCode.empty() && LandFuseShader::Retail(kCode.data(), (UInt32)kCode.size(), bLightSat);
        if (s_bLandFuseUsable && bLightSat != s_bLandFuseLightSat)
        {
            // built for the other form: build again
            s_bLandFuseLightSat = bLightSat;
            LandFuseRelease(&s_apLandFuseShader[0][0][0], sizeof(s_apLandFuseShader) / sizeof(rhi::PixelShader*));
        }
        fprintf(stderr, "LandFuse: layer shader %s%s\n", s_bLandFuseUsable ? "recognised" : "not recognised, layers drawn one by one",
            s_bLandFuseUsable ? (bLightSat ? " (light term clamped)" : " (light term unclamped)") : "");
    }
    return s_bLandFuseUsable;
}

// LAND2xDIFF_A: the fused shaders repeat the game's own layer shader (LandFuseShader::BuildPoint), by layer set and
// fixed-point target.
rhi::PixelShader* s_apLandFusePoint[256][2];
NiD3DPixelShaderHandle s_hLandFusePointRetail;
bool s_bLandFusePointUsable;
std::vector<UInt32> s_kLandFusePointBody;

rhi::PixelShader* LandFusePointShaderFor(rhi::Device* apDevice, UInt32 auiLayers, bool abSat)
{
    rhi::PixelShader*& pShader = s_apLandFusePoint[auiLayers][abSat];
    if (!pShader)
    {
        std::vector<UInt32> kCode = LandFuseShader::BuildPoint(s_kLandFusePointBody, auiLayers, abSat);
        if (FAILED(apDevice->CreatePixelShader((const DWORD*)kCode.data(), &pShader)))
            pShader = 0;
    }
    return pShader;
}

bool LandFusePointUsable()
{
    NiD3DPass* pPass = ShadowLightShader::spPass[BSSM_LAND2xDIFF_A];
    NiD3DPixelShaderHandle hShader = pPass && pPass->m_spPixelShader ? pPass->m_spPixelShader->GetShaderHandle() : 0;
    if (!hShader)
        return false;
    if (hShader != s_hLandFusePointRetail)
    {
        s_hLandFusePointRetail = hShader;
        UINT uiSize = 0;
        std::vector<UInt32> kCode;
        if (SUCCEEDED(hShader->GetFunction(0, &uiSize)) && uiSize >= 8)
        {
            kCode.resize(uiSize / 4);
            if (FAILED(hShader->GetFunction(kCode.data(), &uiSize)))
                kCode.clear();
        }
        std::vector<UInt32> kBody;
        s_bLandFusePointUsable = !kCode.empty() && LandFuseShader::RetailPoint(kCode.data(), (UInt32)kCode.size(), kBody);
        if (s_bLandFusePointUsable && kBody != s_kLandFusePointBody)
        {
            s_kLandFusePointBody = kBody;
            LandFuseRelease(&s_apLandFusePoint[0][0], sizeof(s_apLandFusePoint) / sizeof(rhi::PixelShader*));
        }
        fprintf(stderr, "LandFuse: point layer shader %s\n", s_bLandFusePointUsable ? "recognised" : "not recognised, layers drawn one by one");
    }
    return s_bLandFusePointUsable;
}

// One land chunk's run of layer passes: layer index (1-8, increasing) and the pass's two textures for each. Point
// light layers also share their three lights.
struct LandRun
{
    NiTexture* apTexture[16];
    ShadowSceneLight* apLight[3];
    UInt32 uiLayers, uiCount, uiLast;
    bool bPoint;
    void Begin() { uiLayers = uiCount = uiLast = 0; }
    static ShadowSceneLight* Light(const BSShaderProperty::RenderPass* apItem, UInt32 i)
    {
        return i < apItem->ucMaxNumLights ? apItem->ppSceneLights[i] : 0;
    }
    bool Fits(const BSShaderProperty::RenderPass* apItem) const
    {
        const UInt32 uiIndex = apItem->ucNumLights;
        if (uiIndex < 1 || uiIndex > 8 || uiIndex <= uiLast)
            return false;
        if (bPoint)
            for (UInt32 i = 0; i < 3; ++i)
                if (Light(apItem, i) != apLight[i])
                    return false;
        return true;
    }
    void Add(NiD3DPass* apPass, const BSShaderProperty::RenderPass* apItem)
    {
        const UInt32 uiIndex = apItem->ucNumLights;
        if (!uiCount)
            for (UInt32 i = 0; i < 3; ++i)
                apLight[i] = Light(apItem, i);
        apTexture[2 * uiCount] = apPass->m_kStages.GetAt(0)->GetTexture();
        apTexture[2 * uiCount + 1] = apPass->m_kStages.GetAt(1)->GetTexture();
        uiLayers |= uiIndex >= 1 && uiIndex <= 8 ? 1u << (uiIndex - 1) : 0;
        uiLast = uiIndex;
        ++uiCount;
    }
};
}

// RenderGeometryPass without the draw (abApplyStates false).
void BSBatchRenderer::PrepareGeometryPass(NiGeometry* apGeometry, NiD3DShader* apShader, NiD3DPass* apPass)
{
    NiGeometryData::RendererData* pRendererData = apGeometry->GetModelData()->GetRendererData();
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    NiD3DRenderState* pRenderState = pRenderer->m_pkD3DRenderState;
    NiD3DTextureManager* pTextureManager = pRenderer->m_pkTextureManager;
    UInt32 uiCount = apPass->m_uiStageCount;
    UInt32 i;
    for (i = 0; i < uiCount; i++)
    {
        NiD3DTextureStage* pStage = apPass->m_kStages.GetAt(i);
        bool bChanged = pStage && apTextures[i] != pStage->GetTexture();
        if (bChanged)
        {
            apTextures[i] = pStage->GetTexture();
            if (pStage->GetTexture() != 0)
            {
                bool bTextureChanged;
                bool bMipmap;
                bool bNonPow2;
                pRenderState->SetTexture(i, pTextureManager->PrepareTextureForRendering(pStage->GetTexture(), &bTextureChanged, &bMipmap, &bNonPow2));
            }
        }
        else if (!pStage)
            break;
    }
    if (i < NiD3DPass::ms_uiMaxSamplers)
        NiD3DTextureStage::DisableStage(i);
    if (apPass->m_spPixelShader && apShader->m_spPixelConstantMap)
    {
        apShader->m_spPixelConstantMap->SetShaderConstants(apPass->m_spPixelShader, apGeometry, 0, 0, (NiGeometryBufferData*)pRendererData, ((NiGeometry*)apGeometry)->GetPropertyState(), ((NiGeometry*)apGeometry)->GetEffectState(), &SnapWorld(apGeometry), &SnapWorldBound(apGeometry), 0, false);
    }
    if (apPass->m_spVertexShader && apShader->m_spVertexConstantMap)
    {
        apShader->m_spVertexConstantMap->SetShaderConstants(apPass->m_spVertexShader, apGeometry, 0, 0, (NiGeometryBufferData*)pRendererData, ((NiGeometry*)apGeometry)->GetPropertyState(), ((NiGeometry*)apGeometry)->GetEffectState(), &SnapWorld(apGeometry), &SnapWorldBound(apGeometry), 0, false);
    }
}

// RenderShadowLightPassList for BSSM_LANDAD_A and BSSM_LAND2xDIFF_A. A land chunk queues one pass per texture layer
// (per group of three point lights for LAND2xDIFF_A), each drawing the whole chunk again with one layer's textures and
// its weight from the vertex colours; the queue is sorted by geometry, so a chunk's layers come in a row. Each run is
// drawn once, with every layer's textures bound and a shader that blends the layers as the passes would
// (LandFuseShader.h); a run of one layer is drawn as retail draws it.
void BSBatchRenderer::RenderLandLayerListFused(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apQueue, UInt16 ausPass)
{
    NiRenderer* pRenderer = NiRenderer::GetRenderer();
    NiD3DRenderState* pRS = ((NiD3DRenderer*)pRenderer)->m_pkD3DRenderState;
    NiD3DTextureManager* pTextureManager = ((NiD3DRenderer*)pRenderer)->m_pkTextureManager;
    rhi::Device* pDevice = (rhi::Device*)pRS->m_pkD3DDevice;
    bool bLit = false;
    UInt32 uiMaskA = GetVertexConstantMask(ausPass);
    UInt32 uiMaskB = GetPixelConstantMask(ausPass);
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::ListItem* pPos = apQueue->pHead;
    BSShaderProperty::RenderPass* pItem = apQueue->GetNext(pPos);
    NiGeometry* pGeom = pItem->pGeometry;
    NiGeometryData* pData = pGeom->GetModelData();
    NiTransform kWorld = SnapWorld(pGeom);
    NiBound kBound = SnapWorldBound(pGeom);
    NiPropertyState* pState = ((NiGeometry*)pGeom)->GetPropertyState();
    NiD3DShader* pShader = (NiD3DShader*)pGeom->GetShader();
    BSShaderProperty* pProp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
    g_iShaderMode = ausPass;
    BSShaderManager::pCurrentRenderPass = pItem;
    ResetLightSlots();
    UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, 0);
    PrepareGeometry(pGeom);
    NiGeometryData::RendererData* pRendererData = pData->GetRendererData();
    pShader->PreProcessPipeline(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->UpdatePipeline(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->FirstPass();
    NiD3DPass* pPass = pShader->m_spCurrentPass;
    pShader->SetupRenderingPass(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->SetupTransformations(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->PrepareGeometryForRendering(pGeom, 0, pRendererData, pState);
    pShader->SetupShaderPrograms(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    UInt16 usIndex = NiD3DTextureStageGroup::ms_ausSamplerStateToArrayIndex[D3DSAMP_MIPFILTER];
    if (usIndex < 5)
    {
        UInt32* puiCurrent = &pRS->m_akSamplerStateSettings[1][usIndex].m_uiCurrValue;
        if (*puiCurrent != 2)
        {
            *puiCurrent = 2;
            NiD3DRenderState::TouchStage(1);
            pDevice->SetSamplerState(D3DSAMP_ADDRESSU, (D3DSAMPLERSTATETYPE)7, 2);
        }
    }
    // The target decides what the blend clamps: a fixed-point target clamps each layer's colour and weight, and
    // without alpha there is no alpha to keep.
    bool bSat = true, bTargetAlpha = true;
    {
        rhi::Surface* pTarget = 0;
        D3DSURFACE_DESC kDesc;
        if (SUCCEEDED(pDevice->GetRenderTarget(0, &pTarget)) && pTarget)
        {
            if (SUCCEEDED(pTarget->GetDesc(&kDesc)))
            {
                bSat = !(kDesc.Format >= D3DFMT_R16F && kDesc.Format <= D3DFMT_A32B32G32R32F);
                bTargetAlpha = kDesc.Format != D3DFMT_X8R8G8B8 && kDesc.Format != D3DFMT_R5G6B5;
            }
            pTarget->Release();
        }
    }
    // Samplers 2 and up take the layer textures past the first with the sampler states of 0 and 1; their own states
    // come back at the end.
    UInt32 auiSaved[16][14];
    UInt32 uiStagesUsed = 2;
    LandRun kRun;
    kRun.bPoint = ausPass == BSSM_LAND2xDIFF_A;
    auto Flush = [&](NiGeometry* apGeom) {
        if (kRun.uiCount < 2)
        {
            apGeom->OnlyRenderImmediate(pRenderer);
            return;
        }
        rhi::PixelShader* pColour = kRun.bPoint ? LandFusePointShaderFor(pDevice, kRun.uiLayers, bSat) : LandFuseShaderFor(pDevice, kRun.uiLayers, bSat, false);
        rhi::PixelShader* pAlpha = !kRun.bPoint && bTargetAlpha && FpsUnlock::bOptLandFuseAlpha ? LandFuseShaderFor(pDevice, kRun.uiLayers, bSat, true) : 0;
        if (!pColour || (!kRun.bPoint && bTargetAlpha && FpsUnlock::bOptLandFuseAlpha && !pAlpha))
        {
            // no shader: the layers one by one, as retail
            apGeom->OnlyRenderImmediate(pRenderer);
            return;
        }
        UInt32 uiStages = 2 * kRun.uiCount;
        for (UInt32 s = uiStagesUsed; s < uiStages; ++s)
        {
            for (UInt32 t = D3DSAMP_ADDRESSU; t <= D3DSAMP_DMAPOFFSET; ++t)
            {
                DWORD dwValue = 0;
                pDevice->GetSamplerState(s, (D3DSAMPLERSTATETYPE)t, &dwValue);
                auiSaved[s][t] = dwValue;
                DWORD dwFrom = 0;
                if (NiD3DTextureStageGroup::ms_ausSamplerStateToArrayIndex[t] < 5)
                    pRS->SetSamplerState(s, t, pRS->GetSamplerState(s & 1, t));
                else if (SUCCEEDED(pDevice->GetSamplerState(s & 1, (D3DSAMPLERSTATETYPE)t, &dwFrom)))
                    pDevice->SetSamplerState(s, (D3DSAMPLERSTATETYPE)t, dwFrom);
            }
        }
        if (uiStages > uiStagesUsed)
            uiStagesUsed = uiStages;
        for (UInt32 s = 0; s < uiStages; ++s)
        {
            bool bTextureChanged, bMipmap, bNonPow2;
            NiTexture* pTexture = kRun.apTexture[s];
            pRS->SetTexture(s, pTexture ? pTextureManager->PrepareTextureForRendering(pTexture, &bTextureChanged, &bMipmap, &bNonPow2) : 0);
        }
        apTextures[0] = kRun.apTexture[0];
        apTextures[1] = kRun.apTexture[1];
        NiD3DPixelShaderHandle hShader = pRS->GetPixelShader();
        if (kRun.bPoint)
        {
            // the layers add up: sum a C and sum a^2 with ONE/ONE; no alpha test, as a pixel where every weight is
            // zero adds nothing
            UInt32 uiSrc = pRS->GetRenderState(D3DRS_SRCBLEND);
            UInt32 uiDst = pRS->GetRenderState(D3DRS_DESTBLEND);
            UInt32 uiTest = pRS->GetRenderState(D3DRS_ALPHATESTENABLE);
            pRS->SetPixelShader(pColour);
            pRS->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
            pRS->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
            pRS->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
            apGeom->OnlyRenderImmediate(pRenderer);
            pRS->SetRenderState(D3DRS_SRCBLEND, uiSrc);
            pRS->SetRenderState(D3DRS_DESTBLEND, uiDst);
            pRS->SetRenderState(D3DRS_ALPHATESTENABLE, uiTest);
            pRS->SetPixelShader(hShader);
            return;
        }
        UInt32 uiSeparate = pRS->GetRenderState(D3DRS_SEPARATEALPHABLENDENABLE);
        UInt32 uiSrcAlpha = pRS->GetRenderState(D3DRS_SRCBLENDALPHA);
        UInt32 uiDstAlpha = pRS->GetRenderState(D3DRS_DESTBLENDALPHA);
        pRS->SetPixelShader(pColour);
        pRS->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, TRUE);
        pRS->SetRenderState(D3DRS_SRCBLENDALPHA, D3DBLEND_ZERO);
        pRS->SetRenderState(D3DRS_DESTBLENDALPHA, D3DBLEND_INVSRCALPHA);
        apGeom->OnlyRenderImmediate(pRenderer);
        pRS->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, uiSeparate);
        pRS->SetRenderState(D3DRS_SRCBLENDALPHA, uiSrcAlpha);
        pRS->SetRenderState(D3DRS_DESTBLENDALPHA, uiDstAlpha);
        if (pAlpha)
        {
            UInt32 uiWrite = pRS->GetRenderState(D3DRS_COLORWRITEENABLE);
            UInt32 uiSrc = pRS->GetRenderState(D3DRS_SRCBLEND);
            UInt32 uiDst = pRS->GetRenderState(D3DRS_DESTBLEND);
            pRS->SetPixelShader(pAlpha);
            pRS->SetRenderState(D3DRS_COLORWRITEENABLE, 0x8 /* alpha */);
            pRS->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
            pRS->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
            apGeom->OnlyRenderImmediate(pRenderer);
            pRS->SetRenderState(D3DRS_COLORWRITEENABLE, uiWrite);
            pRS->SetRenderState(D3DRS_SRCBLEND, uiSrc);
            pRS->SetRenderState(D3DRS_DESTBLEND, uiDst);
        }
        pRS->SetPixelShader(hShader);
    };
    kRun.Begin();
    kRun.Add(pPass, pItem);
    EnableConstantsForPassKey(ausPass);
    NiGeometryData* pPrevData = pData;
    NiGeometry* pPrevGeom = pGeom;
    memset(apTextures, 0, NiD3DPass::ms_uiMaxTextureBlendStages * sizeof(NiTexture*));
    apTextures[0] = kRun.apTexture[0];
    apTextures[1] = kRun.apTexture[1];
    while (pPos)
    {
        BSShaderProperty::RenderPass* pPrevItem = pItem;
        pItem = apQueue->GetNext(pPos);
        g_iShaderMode = ausPass;
        BSShaderManager::pCurrentRenderPass = pItem;
        pGeom = pItem->pGeometry;
        pData = pGeom->GetModelData();
        pState = ((NiGeometry*)pGeom)->GetPropertyState();
        pProp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
        if (pPrevData != pData)
        {
            Flush(pPrevGeom);
            if (bLit)
            {
                EnableLightConstantsForPass(ausPass, false, uiMaskA, uiMaskB, (ShadowLightShader*)pShader);
                bLit = false;
            }
            PrepareGeometry(pGeom);
            pRendererData = pData->GetRendererData();
            kWorld = SnapWorld(pGeom);
            kBound = SnapWorldBound(pGeom);
            UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, pPrevItem);
            UpdateLandPipeline(pGeom, ausPass, pState, pProp, (ShadowLightShader*)pShader);
            pShader->SetupTransformations(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
            pShader->PrepareGeometryForRendering(pGeom, 0, pRendererData, pState);
            PrepareGeometryPass(pGeom, pShader, pPass);
            kRun.Begin();
            kRun.Add(pPass, pItem);
        }
        else
        {
            if (!bLit)
            {
                EnableLightConstantsForPass(ausPass, true, uiMaskA, uiMaskB, (ShadowLightShader*)pShader);
                bLit = true;
            }
            UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, pPrevItem);
            UpdateLandPipeline(pGeom, ausPass, pState, pProp, (ShadowLightShader*)pShader);
            if (!kRun.Fits(pItem))
            {
                // a layer the run can't take: draw the run so far and start another
                Flush(pGeom);
                if (kRun.bPoint)
                {
                    D3DXMATRIX kMatrix;
                    GetInverseTransformMatrix(&kWorld, (float*)&kMatrix);
                    ((ShadowLightShader*)pShader)->UpdatePointLights(&kMatrix, kWorld.m_fScale, ausPass, pGeom->GetSkinInstance());
                }
                PrepareGeometryPass(pGeom, pShader, pPass);
                kRun.Begin();
            }
            kRun.Add(pPass, pItem);
        }
        pPrevData = pData;
        pPrevGeom = pGeom;
    }
    Flush(pPrevGeom);
    for (UInt32 s = 2; s < uiStagesUsed; ++s)
    {
        pRS->SetTexture(s, 0);
        for (UInt32 t = D3DSAMP_ADDRESSU; t <= D3DSAMP_DMAPOFFSET; ++t)
        {
            if (NiD3DTextureStageGroup::ms_ausSamplerStateToArrayIndex[t] < 5)
                pRS->SetSamplerState(s, t, auiSaved[s][t]);
            else
                pDevice->SetSamplerState(s, (D3DSAMPLERSTATETYPE)t, auiSaved[s][t]);
        }
    }
    ((BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >*)apQueue)->RemoveAll();
    pShader->NextPass();
    ((NiD3DRenderer*)pRenderer)->m_pkD3DRenderState->SetInternalNormalizeNormals(0);
}
#endif


// Name src: inferred.
// FUNCTION PC1.2.1 0x007F8DB0 XB1.2.1 0x82714BD8 PC1.2 0x00808040 PC1.1 0x008BB910 PC1.0 0x008BB700 XB1.0 ?.
void BSBatchRenderer::RenderAlphaTestPassList(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apQueue, UInt16 ausPass)
{
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    bool bLit = false;
    UInt32 uiMaskA = GetVertexConstantMask(ausPass);
    UInt32 uiMaskB = GetPixelConstantMask(ausPass);
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::ListItem* pPos = apQueue->pHead;
    BSShaderProperty::RenderPass* pItem = apQueue->GetNext(pPos);
    NiGeometry* pGeom = pItem->pGeometry;
    NiGeometryData* pData = pGeom->GetModelData();
#ifdef VIBLIVION
    NiTransform kWorld = SnapWorld(pGeom);
    NiBound kBound = SnapWorldBound(pGeom);
#else
    NiTransform kWorld = pGeom->GetWorldTransform();
    NiBound kBound = pGeom->GetWorldBound();
#endif
    NiPropertyState* pState = ((NiGeometry*)pGeom)->GetPropertyState();
    NiD3DShader* pShader = (NiD3DShader*)pGeom->GetShader();
    BSShaderProperty* pProp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
    g_iShaderMode = ausPass;
    BSShaderManager::pCurrentRenderPass = pItem;
    ResetLightSlots();
    UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, 0);
    PrepareGeometry(pGeom);
    NiGeometryData::RendererData* pRendererData = pData->GetRendererData();
    pShader->PreProcessPipeline(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->UpdatePipeline(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->FirstPass();
    NiD3DPass* pPass = pShader->m_spCurrentPass;
    pShader->SetupRenderingPass(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->SetupTransformations(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->PrepareGeometryForRendering(pGeom, 0, pRendererData, pState);
    pShader->SetupShaderPrograms(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pGeom->OnlyRenderImmediate(NiRenderer::GetRenderer());
    EnableConstantsForPassKey(ausPass);
    NiGeometryData* pPrevData = pData;
    memset(apTextures, 0, NiD3DPass::ms_uiMaxTextureBlendStages * sizeof(NiTexture*));
    pRenderer->GetD3DDevice()->SetSamplerState(0, D3DSAMP_MIPMAPLODBIAS, *(DWORD*)&BSShaderManager::fLocalTreeMipMapLODBias);
    BSShaderProperty::RenderPass* pPrevItem = pItem;
    while (pPos)
    {
        pItem = apQueue->GetNext(pPos);
        g_iShaderMode = ausPass;
        BSShaderManager::pCurrentRenderPass = pItem;
        pGeom = pItem->pGeometry;
        pData = pGeom->GetModelData();
        pState = ((NiGeometry*)pGeom)->GetPropertyState();
        pProp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
#ifdef VIBLIVION
        kWorld = SnapWorld(pGeom);
        kBound = SnapWorldBound(pGeom);
#else
        kWorld = pGeom->GetWorldTransform();
        kBound = pGeom->GetWorldBound();
#endif
        if (pPrevData != pData)
        {
            if (bLit)
            {
                EnableLightConstantsForPass(ausPass, false, uiMaskA, uiMaskB, (ShadowLightShader*)pShader);
                bLit = false;
            }
            PrepareGeometry(pGeom);
            pRendererData = pData->GetRendererData();
            UpdateAlphaTestPipeline(pGeom, ausPass, pState, pProp, (ShadowLightShader*)pShader);
            {
                pShader->SetupTransformations(pGeom, 0, 0, pRendererData, pState, ((NiGeometry*)pGeom)->GetEffectState(), kWorld, kBound);
            }
            pShader->PrepareGeometryForRendering(pGeom, 0, pRendererData, pState);
            ((NiD3DRenderer*)pRenderer)->SetModelTransform(kWorld, false);
            RenderGeometryPass(pGeom, pShader, pPass, true);
        }
        else
        {
            if (!bLit)
            {
                EnableLightConstantsForPass(ausPass, true, uiMaskA, uiMaskB, (ShadowLightShader*)pShader);
                bLit = true;
            }
            ((ShadowLightShader*)pShader)->SetLightDirection(&kWorld);
            UpdateAlphaTestPipeline(pGeom, ausPass, pState, pProp, (ShadowLightShader*)pShader);
            ((NiD3DRenderer*)pRenderer)->SetModelTransform(kWorld, false);
            RenderGeometryPass(pGeom, pShader, pPass, true);
        }
        pPrevItem = pItem;
        pPrevData = pData;
    }
    ((BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >*)apQueue)->RemoveAll();
    pShader->NextPass();
    ((NiD3DRenderer*)pRenderer)->m_pkD3DRenderState->SetInternalNormalizeNormals(0);
    ((NiD3DRenderer*)pRenderer)->GetD3DDevice()->SetSamplerState(0, D3DSAMP_MIPMAPLODBIAS, 0);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007F86C0 XB1.2.1 0x82714280 PC1.2 0x00807950 PC1.1 0x008BB210 PC1.0 0x008BB000 XB1.0 ?.
void BSBatchRenderer::RenderTransformPassList(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apQueue, UInt16 ausPass)
{
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::ListItem* pPos = apQueue->pHead;
    BSShaderProperty::RenderPass* pItem = apQueue->GetNext(pPos);
    NiGeometry* pGeom = pItem->pGeometry;
    NiGeometryData* pData = pGeom->GetModelData();
#ifdef VIBLIVION
    NiTransform kWorld = SnapWorld(pGeom);
    NiBound kBound = SnapWorldBound(pGeom);
#else
    NiTransform kWorld = pGeom->GetWorldTransform();
    NiBound kBound = pGeom->GetWorldBound();
#endif
    NiPropertyState* pState = ((NiGeometry*)pGeom)->GetPropertyState();
    NiD3DShader* pShader = (NiD3DShader*)pGeom->GetShader();
    BSShaderProperty* pProp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
    g_iShaderMode = ausPass;
    BSShaderManager::pCurrentRenderPass = pItem;
    ResetLightSlots();
    UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, 0);
    PrepareGeometry(pGeom);
    NiGeometryData::RendererData* pRendererData = pData->GetRendererData();
    pShader->PreProcessPipeline(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->UpdatePipeline(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->FirstPass();
    NiD3DPass* pPass = pShader->m_spCurrentPass;
    pShader->SetupRenderingPass(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->SetupTransformations(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->PrepareGeometryForRendering(pGeom, 0, pRendererData, pState);
    pShader->SetupShaderPrograms(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pGeom->OnlyRenderImmediate(NiRenderer::GetRenderer());
    NiGeometryData* pPrevData = pData;
    memset(apTextures, 0, NiD3DPass::ms_uiMaxTextureBlendStages * sizeof(NiTexture*));
    while (pPos)
    {
        BSShaderProperty::RenderPass* pPrevItem = pItem;
        pItem = apQueue->GetNext(pPos);
        g_iShaderMode = ausPass;
        BSShaderManager::pCurrentRenderPass = pItem;
        pGeom = pItem->pGeometry;
        pData = pGeom->GetModelData();
        pState = ((NiGeometry*)pGeom)->GetPropertyState();
        pProp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
#ifdef VIBLIVION
        kWorld = SnapWorld(pGeom);
        kBound = SnapWorldBound(pGeom);
#else
        kWorld = pGeom->GetWorldTransform();
        kBound = pGeom->GetWorldBound();
#endif
        D3DXMATRIX kMatrix;
        if (pPrevData != pData)
        {
            PrepareGeometry(pGeom);
            pRendererData = pData->GetRendererData();
            UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, pPrevItem);
            ((SpeedTreeLeafShader*)pShader)->UpdatePipelineForInstance(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
            ((NiD3DRenderer*)pRenderer)->SetModelTransform(kWorld, false);
            GetInverseTransformMatrix(&kWorld, (float*)&kMatrix);
            ((SpeedTreeLeafShader*)pShader)->UpdatePointLights((BSShaderLightingProperty*)pProp, &kMatrix, kWorld.m_fScale);
            pShader->PrepareGeometryForRendering(pGeom, 0, pRendererData, pState);
            NiD3DVertexShader* pVS = pPass->m_spVertexShader;
            NiD3DRenderState* pRenderState = pRenderer->m_pkD3DRenderState;
            pRenderState->SetVertexShader(pVS->GetShaderHandle());
        }
        else
        {
            UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, pPrevItem);
            ((SpeedTreeLeafShader*)pShader)->UpdatePipelineForInstance(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
            ((NiD3DRenderer*)pRenderer)->SetModelTransform(kWorld, false);
            GetInverseTransformMatrix(&kWorld, (float*)&kMatrix);
            ((SpeedTreeLeafShader*)pShader)->UpdatePointLights((BSShaderLightingProperty*)pProp, &kMatrix, kWorld.m_fScale);
            NiD3DVertexShader* pVS = pPass->m_spVertexShader;
            NiD3DRenderState* pRenderState = pRenderer->m_pkD3DRenderState;
            pRenderState->SetVertexShader(pVS->GetShaderHandle());
        }
        NiD3DRenderState* pPSRenderState = pRenderer->m_pkD3DRenderState;
        pPSRenderState->SetPixelShader(pPass->m_spPixelShader->GetShaderHandle());
        RenderGeometryPass(pGeom, pShader, pPass, true);
        pPrevData = pData;
    }
    ((BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >*)apQueue)->RemoveAll();
    pShader->NextPass();
    ((NiD3DRenderer*)pRenderer)->m_pkD3DRenderState->SetInternalNormalizeNormals(0);
}

class SpeedTreeBranchShader;
extern void SetShadowLightMatrix(const NiTransform* apTransform);

// Name src: inferred.
// FUNCTION PC1.2.1 0x007F7EE0 XB1.2.1 0x82713808 PC1.2 0x00807170 PC1.1 0x008BAA40 PC1.0 0x008BA830 XB1.0 ?.
void BSBatchRenderer::RenderSpeedTreeBranchPassList(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apQueue, UInt16 ausPass)
{
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    bool bLit = false;
    UInt32 uiMaskA = GetVertexConstantMask(ausPass);
    UInt32 uiMaskB = GetPixelConstantMask(ausPass);
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::ListItem* pPos = apQueue->pHead;
    BSShaderProperty::RenderPass* pItem = apQueue->GetNext(pPos);
    NiGeometry* pGeom = pItem->pGeometry;
    NiGeometryData* pData = pGeom->GetModelData();
#ifdef VIBLIVION
    NiTransform kWorld = SnapWorld(pGeom);
    NiBound kBound = SnapWorldBound(pGeom);
#else
    NiTransform kWorld = pGeom->GetWorldTransform();
    NiBound kBound = pGeom->GetWorldBound();
#endif
    NiPropertyState* pState = ((NiGeometry*)pGeom)->GetPropertyState();
    NiD3DShader* pShader = (NiD3DShader*)pGeom->GetShader();
    BSShaderProperty* pProp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
    NiD3DShader* pBranch = (NiD3DShader*)BSShaderManager::GetSDInfo(1)->spShader;
    g_iShaderMode = ausPass;
    BSShaderManager::pCurrentRenderPass = pItem;
    ResetLightSlots();
    UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, 0);
    PrepareGeometry(pGeom);
    NiGeometryData::RendererData* pRendererData = pData->GetRendererData();
    pShader->PreProcessPipeline(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->UpdatePipeline(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->FirstPass();
    NiD3DPass* pPass = pShader->m_spCurrentPass;
    pShader->SetupRenderingPass(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->SetupTransformations(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->PrepareGeometryForRendering(pGeom, 0, pRendererData, pState);
    pShader->SetupShaderPrograms(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pGeom->OnlyRenderImmediate(NiRenderer::GetRenderer());
    EnableConstantsForPassKey(ausPass);
    NiGeometryData* pPrevData = pData;
    memset(apTextures, 0, NiD3DPass::ms_uiMaxTextureBlendStages * sizeof(NiTexture*));
    while (pPos)
    {
        BSShaderProperty::RenderPass* pPrevItem = pItem;
        pItem = apQueue->GetNext(pPos);
        g_iShaderMode = ausPass;
        BSShaderManager::pCurrentRenderPass = pItem;
        pGeom = pItem->pGeometry;
        pData = pGeom->GetModelData();
        pState = ((NiGeometry*)pGeom)->GetPropertyState();
        pProp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
#ifdef VIBLIVION
        kWorld = SnapWorld(pGeom);
        kBound = SnapWorldBound(pGeom);
#else
        kWorld = pGeom->GetWorldTransform();
        kBound = pGeom->GetWorldBound();
#endif
        if (pPrevData != pData)
        {
            if (bLit)
            {
                EnableLightConstantsForPass(ausPass, false, uiMaskA, uiMaskB, (ShadowLightShader*)pBranch);
                bLit = false;
            }
            PrepareGeometry(pGeom);
            pRendererData = pData->GetRendererData();
            UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, pPrevItem);
            UpdateSpeedTreeBranchPipeline(pGeom, ausPass, pState, pProp, (SpeedTreeBranchShader*)pShader);
            if (!pItem->bFirstPass)
                BSShaderLightingProperty::pShaderLightConstants[31].g = 0.0f;
            pShader->SetupTransformations(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
            pShader->PrepareGeometryForRendering(pGeom, 0, pRendererData, pState);
            pShader->m_spPixelConstantMap->SetShaderConstants(pPass->m_spPixelShader, pGeom, 0, 0, (NiGeometryBufferData*)pRendererData, pState, pGeom->GetEffectState(), &kWorld, &kBound, 0, true);
            pShader->m_spVertexConstantMap->SetShaderConstants(pPass->m_spVertexShader, pGeom, 0, 0, (NiGeometryBufferData*)pRendererData, pState, pGeom->GetEffectState(), &kWorld, &kBound, 0, true);
            RenderGeometryPass(pGeom, pBranch, pPass, false);
        }
        else
        {
            if (!bLit)
            {
                EnableLightConstantsForPass(ausPass, true, uiMaskA, uiMaskB, (ShadowLightShader*)pBranch);
                bLit = true;
            }
            UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, pPrevItem);
            UpdateSpeedTreeBranchPipeline(pGeom, ausPass, pState, pProp, (SpeedTreeBranchShader*)pShader);
            if (!pItem->bFirstPass)
                BSShaderLightingProperty::pShaderLightConstants[31].g = 0.0f;
            SetShadowLightMatrix(&kWorld);
            ((NiD3DRenderer*)pRenderer)->SetModelTransform(kWorld, false);
            D3DXMATRIX kMatrix;
            GetInverseTransformMatrix(&kWorld, (float*)&kMatrix);
            ((ShadowLightShader*)pBranch)->UpdatePointLights(&kMatrix, kWorld.m_fScale, ausPass, pGeom->GetSkinInstance());
            RenderGeometryPass(pGeom, pBranch, pPass, false);
        }
        pPrevData = pData;
    }
    ((BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >*)apQueue)->RemoveAll();
    pShader->NextPass();
    ((NiD3DRenderer*)pRenderer)->m_pkD3DRenderState->SetInternalNormalizeNormals(0);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007F7680 XB1.2.1 0x82712CD8 PC1.2 0x00806910 PC1.1 0x008BA200 PC1.0 0x008B9FF0 XB1.0 ?.
void BSBatchRenderer::RenderTallGrassPassList(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apQueue, UInt16 ausPass)
{
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >::ListItem* pPos = apQueue->pHead;
    BSShaderProperty::RenderPass* pItem = apQueue->GetNext(pPos);
    NiGeometry* pGeom = pItem->pGeometry;
    NiGeometryData* pData = pGeom->GetModelData();
    NiD3DShader* pShader = (NiD3DShader*)pGeom->GetShader();
    NiPropertyState* pState = ((NiGeometry*)pGeom)->GetPropertyState();
    BSShaderProperty* pProp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
    // Geometry with no passes for this shader is skipped up to the first one that has some.
    TallGrassGroup* pGroup = ((TallGrassShaderProperty*)pProp)->pGroup;
    while (!pGroup->iInstanceCount)
    {
        if (!pPos)
        {
            ((BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >*)apQueue)->RemoveAll();
            return;
        }
        pItem = apQueue->GetNext(pPos);
        pGeom = pItem->pGeometry;
        pData = pGeom->GetModelData();
        pShader = (NiD3DShader*)pGeom->GetShader();
        pState = ((NiGeometry*)pGeom)->GetPropertyState();
        pProp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
        pGroup = ((TallGrassShaderProperty*)pProp)->pGroup;
    }
#ifdef VIBLIVION
    NiTransform kWorld = SnapWorld(pGeom);
    NiBound kBound = SnapWorldBound(pGeom);
#else
    NiTransform kWorld = pGeom->GetWorldTransform();
    NiBound kBound = pGeom->GetWorldBound();
#endif
    g_iShaderMode = ausPass;
    BSShaderManager::pCurrentRenderPass = pItem;
    ResetLightSlots();
    UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, 0);
    PrepareGeometry(pGeom);
    NiGeometryData::RendererData* pRendererData = pData->GetRendererData();
    pShader->PreProcessPipeline(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->UpdatePipeline(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->FirstPass();
    NiD3DPass* pPass = pShader->m_spCurrentPass;
    pShader->SetupRenderingPass(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->SetupTransformations(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pShader->PrepareGeometryForRendering(pGeom, 0, pRendererData, pState);
    pShader->SetupShaderPrograms(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
    pGeom->OnlyRenderImmediate(NiRenderer::GetRenderer());
    NiGeometryData* pPrevData = pData;
    memset(apTextures, 0, NiD3DPass::ms_uiMaxTextureBlendStages * sizeof(NiTexture*));
    while (pPos)
    {
        pItem = apQueue->GetNext(pPos);
        pGeom = pItem->pGeometry;
        pData = pGeom->GetModelData();
        pState = ((NiGeometry*)pGeom)->GetPropertyState();
        pProp = (BSShaderProperty*)pState->GetAt(NiPropertyState::SHADE);
        pGroup = ((TallGrassShaderProperty*)pProp)->pGroup;
        if (pGroup->iInstanceCount <= 0)
            continue;
        g_iShaderMode = ausPass;
        BSShaderManager::pCurrentRenderPass = pItem;
        if (pPrevData != pData)
        {
            PrepareGeometry(pGeom);
            pRendererData = pData->GetRendererData();
#ifdef VIBLIVION
            kWorld = SnapWorld(pGeom);
            kBound = SnapWorldBound(pGeom);
#else
            kWorld = pGeom->GetWorldTransform();
            kBound = pGeom->GetWorldBound();
#endif
            UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, 0);
            pShader->UpdatePipeline(pGeom, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
            pShader->FirstPass();
            pPass = pShader->m_spCurrentPass;
            pShader->SetupTransformations(pGeom, 0, 0, pRendererData, pState, pGeom->GetEffectState(), kWorld, kBound);
            pShader->PrepareGeometryForRendering(pGeom, 0, pRendererData, pState);
            NiD3DVertexShader* pVS = pPass->m_spVertexShader;
            NiD3DRenderState* pRenderState = pRenderer->m_pkD3DRenderState;
            pRenderState->SetVertexShader(pVS->GetShaderHandle());
            pRenderState = pRenderer->m_pkD3DRenderState;
            pRenderState->SetPixelShader(pPass->m_spPixelShader->GetShaderHandle());
            RenderGeometryPass(pGeom, pShader, pPass, false);
        }
        else
        {
            // Same geometry data again: only the draw counts of the renderer data are refreshed.
            UpdatePassLights(ausPass, pItem, (BSShaderLightingProperty*)pProp, 0);
            ((TallGrassShader*)pShader)->SetupConstants(pGeom, (TallGrassShaderProperty*)pProp);
            NiTriBasedGeomData* pTriData = (NiTriBasedGeomData*)pData;
            NiGeometryBufferData* pBuffer = (NiGeometryBufferData*)pRendererData;
            UInt16 usActive;
            UInt16* pusIndices;
            if (((TallGrassShaderProperty*)pProp)->pGroup->spCachedGeometry->bTristrip)
            {
                usActive = pTriData->GetActiveTriangleCount();
                pusIndices = ((NiTriStripsData*)pData)->GetStripLists();
            }
            else
            {
                usActive = pTriData->GetActiveTriangleCount();
                pusIndices = ((NiTriShapeData*)pData)->GetTriList();
            }
            pBuffer->SetIndices(usActive, pTriData->GetTriangleCount(), pusIndices, 0, 1);
            if (ausPass == BSSM_GRASS_SIMPLESHADOW)
            {
                // The shadow pass binds the first light's shadow map to stage 1.
                NiD3DTextureStage* pStage = pPass->m_kStages.GetAt(1);
                ShadowSceneLight* pLight = *pItem->ppSceneLights;
                NiTexture* pTexture = (NiTexture*)pLight->spDynamicShadowMap->GetTexture();
                pStage->m_pkTexture = pTexture;
                ((TallGrassShader*)pShader)->UpdateShadowLights(0, kWorld);
            }
            else if (TallGrassShaderProperty::bPointLighting && ((BSShaderLightingProperty*)pProp)->GetNumberofActiveNonShadowLights() > 0)
            {
                D3DXMATRIX kMatrix;
                GetInverseTransformMatrix(&kWorld, (float*)&kMatrix);
                ((TallGrassShader*)pShader)->UpdatePointLights(pProp, &kMatrix, kWorld.m_fScale, ausPass);
            }
            RenderGeometryPass(pGeom, pShader, pPass, false);
        }
        pPrevData = pData;
    }
    ((BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >*)apQueue)->RemoveAll();
    pShader->NextPass();
    pRenderer->m_pkD3DRenderState->SetInternalNormalizeNormals(0);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008091D0 XB1.2.1 0x82721DB8 PC1.2 0x008184E0 PC1.1 0x008A6D40 PC1.0 0x008A6200 XB1.0 ?.
BSShaderManager::SDInfo* ParallaxShader::CreateShader()
{
    ParallaxShader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 6, 1);
    NiDX9ShaderDeclaration* pSecond = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 8, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 3, 3, 2, 0);
    pPair->spShaderDecl->SetEntry(2, 5, 4, 3, 0);
    pPair->spShaderDecl->SetEntry(3, 7, 5, 1, 0);
    pPair->spShaderDecl->SetEntry(0, 4, 0xe, 0x80000000, 2, 6, 0, 0);
    pPair->spShaderDecl->SetEntry(0, 5, 0xf, 0x80000001, 2, 7, 0, 0);
    pSecond->SetEntry(0, 0, 0, 2, 0);
    pSecond->SetEntry(1, 1, 1, 3, 0);
    pSecond->SetEntry(2, 2, 2, 4, 0);
    pSecond->SetEntry(3, 3, 3, 2, 0);
    pSecond->SetEntry(4, 5, 4, 3, 0);
    pSecond->SetEntry(5, 7, 5, 1, 0);
    pSecond->SetEntry(0, 6, 0xe, 0x80000000, 2, 6, 0, 0);
    pSecond->SetEntry(0, 7, 0xf, 0x80000001, 2, 7, 0, 0);
    NiObject* pDecl = (NiObject*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
    {
        bool bKind = pDecl->IsKindOf(&NiObject::ms_RTTI);
        pDecl = bKind ? pDecl : 0;
    }
    bool bKindSecond = ((NiObject*)pSecond)->IsKindOf(&NiObject::ms_RTTI);
    NiObject* pDeclSecond = bKindSecond ? (NiObject*)pSecond : 0;
    pshader = new ParallaxShader((NiD3DShaderDeclaration*)pDecl, (NiRefObject*)pDeclSecond);
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pshader->PreparePasses();
    pshader->CreateConstantMaps();
    pPair->spShader = pshader;
    ((ParallaxShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// Size in bytes of the per-pass constant block for a pass enum.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007F5E80 XB1.2.1 ? PC1.2 0x008050E0 PC1.1 0x008B89C0 PC1.0 0x008B87B0 XB1.0 ?.
UInt32 BSBatchRenderer::GetPixelConstantMask(UInt16 ausPassEnum)
{
    UInt32 uiSize = 0;
    switch (ausPassEnum)
    {
    case 0x48:
    case 0x49:
    case 0x6A:
    case 0x75:
        return 0x30;
    case 0x2F:
    case 0x30:
    case 0xE6:
    case 0x113:
    case 0x114:
        return 0x8;
    case 0x33:
    case 0xEE:
        return 0x18;
    case 0x54:
    case 0x5F:
        return 0x10;
    case 0x76:
    case 0x82:
    case 0x90:
    case 0xC5:
        return 0x100;
    case 0x9D:
    case 0xAA:
    case 0xB8:
    case 0xD2:
    case 0xDF:
        return 0x110;
    case 0x18:
    case 0xE7:
    case 0x10B:
    case 0x168:
    case BSSM_FOG_Sb:
        return 0;
    case 0xFC:
    case 0x169:
        return 0x38;
    case 0x172:
        return 0xBC;
    case 0x16D:
    case 0x16E:
    case 0x16F:
    case 0x170:
    case 0x171:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.2 change: pass 0x176 was added, shifting the later pass ids up by one.
    case 0x176:
#endif
        return 0x30;
    case 0x16A:
    case BSSM_ADT_Sbb:
        return 0x100;
    case 0x16B:
    case 0x173:
    case 0x175:
        return 0x130;
    case 0x174:
        return 0x138;
    case 0x11B:
    case 0x122:
    case 0x129:
    case 0x16C:
        uiSize = 0x108;
        break;
    }
    return uiSize;
}

// Flag mask of the pass enum.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007F5C40 XB1.2.1 ? PC1.2 0x00804EA0 PC1.1 0x008B8790 PC1.0 0x008B8580 XB1.0 ?.
UInt32 BSBatchRenderer::GetVertexConstantMask(UInt16 ausPassEnum)
{
    UInt32 uiFlags = 0;
    switch (ausPassEnum)
    {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.2 change: pass 0x76 gets its own constant mask (0x12 before).
    case 0x76:
        return 0x82;
#endif
    case 0x33:
    case 0x54:
    case 0x5F:
    case 0x9D:
    case 0xAA:
    case 0xD2:
    case 0xDF:
        return 0x1012;
    case 0x6A:
    case 0x75:
        return 0x3012;
    case 0x168:
    case 0x16C:
    case 0x171:
    case 0x174:
        return 0x800;
    case 0x169:
    case 0x172:
        return 0x3800;
    case 0x18:
    case 0x2F:
    case 0x30:
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    case 0x76:
#endif
    case 0x82:
    case 0x90:
    case 0xB8:
    case 0xC5:
    case 0xE6:
    case 0x10B:
    case 0x113:
    case 0x11B:
    case 0x122:
    case BSSM_ADT_Sbb:
    case BSSM_FOG_Sb:
        return 0x12;
    case 0xE7:
    case 0x114:
    case 0x129:
        uiFlags = 0x802;
        break;
    case 0xEE:
        return 0x1802;
    case 0xFC:
        return 0x3802;
    }
    return uiFlags;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0073FD50 XB1.2.1 ? PC1.2 F0x004A5520 PC1.1 F0x0081E460 PC1.0 F0x00632E30 XB1.0 ?.
SInt32 ParallaxShader::GetShaderType()
{
    return 3;
}
