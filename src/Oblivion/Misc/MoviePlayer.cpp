// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Misc/MoviePlayer.cpp).
#include "OblivionVersion.h"
#include "BSShared/BSAssert.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"

#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#ifdef XENON
#include "Gamebryo2.0/CORELIBS/NiXenonRenderer/NiXenonRenderer.h"
#include <xgraphics.h>
#include <xmp.h>
#include <ppcintrinsics.h>
#endif
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Misc/MoviePlayer.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/GlobalFunc.h"
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/IOManager.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "Port/Platform.h"

// ---- settings this TU defines (initializer order) ----
// INIT PC1.2.1 0x009D9560 XB1.2.1 ? PC1.2 0x009D9280 PC1.1 0x00999F70 PC1.0 0x00999190 XB1.0 ?.
// DEST PC1.2.1 0x00A17060 XB1.2.1 ? PC1.2 0x00A16D80 PC1.1 0x009EF540 PC1.0 0x009DDEF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B03084 XB1.2.1 ? PC1.2 0x00B03084 PC1.1 0x00AEADDC PC1.0 0x00AD54D4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> MoviePlayer::sIntroSequence("sIntroSequence:General", "bethesda softworks HD720p.bik,2k games.bik,game studios.bik,Oblivion Legal.bik");
// INIT PC1.2.1 0x009D95C0 XB1.2.1 ? PC1.2 0x009D92E0 PC1.1 0x00999F90 PC1.0 0x009991B0 XB1.0 ?.
// DEST PC1.2.1 0x00A17090 XB1.2.1 ? PC1.2 0x00A16DB0 PC1.1 0x009EF550 PC1.0 0x009DDF00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0308C XB1.2.1 ? PC1.2 0x00B0308C PC1.1 0x00AEADAC PC1.0 0x00AD54A4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> MoviePlayer::sMainMenuMovieIntro("sMainMenuMovieIntro:General", "Oblivion iv logo.bik");
// INIT PC1.2.1 0x009D9620 XB1.2.1 ? PC1.2 0x009D9340 PC1.1 0x00999FB0 PC1.0 0x009991D0 XB1.0 ?.
// DEST PC1.2.1 0x00A170C0 XB1.2.1 ? PC1.2 0x00A16DE0 PC1.1 0x009EF560 PC1.0 0x009DDF10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B03094 XB1.2.1 ? PC1.2 0x00B03094 PC1.1 0x00AEAD9C PC1.0 0x00AD5494 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> MoviePlayer::sMainMenuMovie("sMainMenuMovie:General", "Map loop.bik");
// INIT PC1.2.1 0x009D9680 XB1.2.1 ? PC1.2 0x009D93A0 PC1.1 0x00999FD0 PC1.0 0x009991F0 XB1.0 ?.
// DEST PC1.2.1 0x00A170F0 XB1.2.1 ? PC1.2 0x00A16E10 PC1.1 0x009EF570 PC1.0 0x009DDF20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0309C XB1.2.1 ? PC1.2 0x00B0309C PC1.1 0x00AEADF0 PC1.0 0x00AD54E8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> MoviePlayer::sCreditsMenuMovie("sCreditsMenuMovie:General", "CreditsMenu.bik");
// INIT PC1.2.1 0x009D96E0 XB1.2.1 ? PC1.2 0x009D9400 PC1.1 0x00999FF0 PC1.0 0x00999210 XB1.0 ?.
// DEST PC1.2.1 0x00A17120 XB1.2.1 ? PC1.2 0x00A16E40 PC1.1 0x009EF580 PC1.0 0x009DDF30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B030A4 XB1.2.1 ? PC1.2 0x00B030A4 PC1.1 0x00AEADA4 PC1.0 0x00AD549C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> MoviePlayer::sOblivionIntro("sOblivionIntro:General", "OblivionIntro.bik");
// INIT PC1.2.1 0x009D9740 XB1.2.1 ? PC1.2 0x009D9460 PC1.1 0x0099A010 PC1.0 0x00999230 XB1.0 ?.
// DEST PC1.2.1 0x00A17150 XB1.2.1 ? PC1.2 0x00A16E70 PC1.1 0x009EF590 PC1.0 0x009DDF40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B030AC XB1.2.1 ? PC1.2 0x00B030AC PC1.1 0x00AEADCC PC1.0 0x00AD54C4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> MoviePlayer::fStaticScreenWaitTime("fStaticScreenWaitTime:General", 3.0f);
// INIT PC1.2.1 0x009D97A0 XB1.2.1 ? PC1.2 0x009D94C0 PC1.1 0x0099A030 PC1.0 0x00999250 XB1.0 ?.
// DEST PC1.2.1 0x00A17180 XB1.2.1 ? PC1.2 0x00A16EA0 PC1.1 0x009EF5A0 PC1.0 0x009DDF50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B030B4 XB1.2.1 ? PC1.2 0x00B030B4 PC1.1 0x00AEAD70 PC1.0 0x00AD5468 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> MoviePlayer::bPreloadIntroSequence("bPreloadIntroSequence:General", true);
// INIT PC1.2.1 0x009D9800 XB1.2.1 ? PC1.2 0x009D9520 PC1.1 0x0099A050 PC1.0 0x00999270 XB1.0 ?.
// DEST PC1.2.1 0x00A171B0 XB1.2.1 ? PC1.2 0x00A16ED0 PC1.1 0x009EF5B0 PC1.0 0x009DDF60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B030BC XB1.2.1 ? PC1.2 0x00B030BC PC1.1 0x00AEADBC PC1.0 0x00AD54B4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> MoviePlayer::iPreloadSizeLimit("iPreloadSizeLimit:General", 26214400);
// INIT PC1.2.1 0x009D9860 XB1.2.1 ? PC1.2 0x009D9580 PC1.1 0x0099A070 PC1.0 0x00999290 XB1.0 ?.
// DEST PC1.2.1 0x00A171E0 XB1.2.1 ? PC1.2 0x00A16F00 PC1.1 0x009EF5C0 PC1.0 0x009DDF70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B030C4 XB1.2.1 ? PC1.2 0x00B030C4 PC1.1 0x00AEADD4 PC1.0 0x00AD54CC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> MoviePlayer::iIntroSequencePriority("iIntroSequencePriority:General", 3);

// Declarations of code that stayed in its original file.
rhi::Texture* CreateTileTexture(rhi::Device* apDevice, D3DFORMAT aeFormat, UInt32 auiPitch, UInt32 auiBytesPerPixel, UInt32 auiWidth, UInt32 auiHeight);
void Draw_Bink_textures(BinkTextures* apTextures, float afX, float afY, float afScaleX, float afScaleY);

// Whether movie frames are held.
// GLOBAL PC1.2.1 0x00B33424 XB1.2.1 ? PC1.2 0x00B33424 PC1.1 0x00AEAD40 PC1.0 - XB1.0 ?. Name src: inferred
bool g_bMovieFramesHeld;
// The movie paused by a nested movie.
// Whether a preloaded movie is waiting.
// The preloaded movie.

static UInt32 RoundUpTileSize(UInt32 auiSize);
static void DrawTile(rhi::Device* apDevice, float afX, float afY, float afScaleX, float afScaleY, SInt32 aiWidth, SInt32 aiHeight);
static void SetTileRenderStates(rhi::Device* apDevice);
#ifdef XENON
// Bink YUV-to-RGB shader sources. Name src: RAD Bink SDK
static const char StrPositionAndTexCoordPassThrough[] =
    " struct VS_DATA                                         {                                           "
    "               float4 Pos : POSITION;                                 float4 T0: TEXCOORD0;         "
    "                     };                                                                             "
    "                               VS_DATA main( VS_DATA In )                             {             "
    "                                             return In;                                         }   "
    "                                                  ";
static const char StrYCrCbToRGBNoPixelAlpha[] =
    " sampler tex0   : register( s0 );       sampler tex1   : register( s1 );       sampler tex2   : regi"
    "ster( s2 );       float4  tor    : register( c0 );       float4  tog    : register( c1 );       floa"
    "t4  tob    : register( c2 );       float4  consts : register( c3 );                                 "
    "             struct VS_OUT                          {                                          float"
    "2 T0: TEXCOORD0;              };                                                                    "
    "        float4 main( VS_OUT In ) : COLOR       {                                        float4 c;   "
    "                           float4 p;                              c.x = tex2D( tex0, In.T0 ).x;     "
    "     c.y = tex2D( tex1, In.T0 ).x;          c.z = tex2D( tex2, In.T0 ).x;          c.w = consts.x;  "
    "                      p.x = dot( tor, c );                   p.y = dot( tog, c );                   "
    "p.z = dot( tob, c );                   p.w = consts.w;                        return p;             "
    "               }                                     ";
static const char StrYCrCbAToRGBA[] =
    " sampler tex0   : register( s0 );       sampler tex1   : register( s1 );       sampler tex2   : regi"
    "ster( s2 );       sampler tex3   : register( s3 );       float4  tor    : register( c0 );       floa"
    "t4  tog    : register( c1 );       float4  tob    : register( c2 );       float4  consts : register("
    " c3 );                                              struct VS_OUT                          {        "
    "                                  float2 T0: TEXCOORD0;              };                             "
    "                                               float4 main( VS_OUT In ) : COLOR       {             "
    "                           float4 c;                              float4 p;                         "
    "     c.x = tex2D( tex0, In.T0 ).x;          c.y = tex2D( tex1, In.T0 ).x;          c.z = tex2D( tex2"
    ", In.T0 ).x;          c.w = consts.x;                        p.w = tex2D( tex3, In.T0 ).x;          "
    "p.x = dot( tor, c );                   p.y = dot( tog, c );                   p.z = dot( tob, c );  "
    "                 p.w *= consts.w;                       return p;                            }      "
    "                               ";

// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1130 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: RAD Bink SDK
static rhi::PixelShader* YCrCbToRGBNoPixelAlpha;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1134 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: RAD Bink SDK
static rhi::PixelShader* YCrCbAToRGBA;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1138 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: RAD Bink SDK
static rhi::VertexShader* PositionAndTexCoordPassThrough;

// Name src: RAD Bink SDK.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211B9D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Free_Bink_shaders()
{
    if (YCrCbToRGBNoPixelAlpha)
    {
        YCrCbToRGBNoPixelAlpha->Release();
        YCrCbToRGBNoPixelAlpha = 0;
    }
    if (YCrCbAToRGBA)
    {
        YCrCbAToRGBA->Release();
        YCrCbAToRGBA = 0;
    }
    if (PositionAndTexCoordPassThrough)
    {
        PositionAndTexCoordPassThrough->Release();
        PositionAndTexCoordPassThrough = 0;
    }
}

// Name src: RAD Bink SDK.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211BA48 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SInt32 Create_Bink_shaders(rhi::Device* apDevice)
{
    HRESULT hr;
    ID3DXBuffer* pBuffer = 0;
    if (!YCrCbToRGBNoPixelAlpha)
    {
        if (SUCCEEDED(D3DXCompileShader(StrYCrCbToRGBNoPixelAlpha, sizeof(StrYCrCbToRGBNoPixelAlpha), 0, 0, "main", "ps_2_0", 0, &pBuffer, 0, 0)))
        {
            hr = apDevice->CreatePixelShader((DWORD*)pBuffer->GetBufferPointer(), &YCrCbToRGBNoPixelAlpha);
            pBuffer->Release();
            if (FAILED(hr))
            {
                Free_Bink_shaders();
                return 0;
            }
        }
    }
    if (!YCrCbAToRGBA)
    {
        if (SUCCEEDED(D3DXCompileShader(StrYCrCbAToRGBA, sizeof(StrYCrCbAToRGBA), 0, 0, "main", "ps_2_0", 0, &pBuffer, 0, 0)))
        {
            hr = apDevice->CreatePixelShader((DWORD*)pBuffer->GetBufferPointer(), &YCrCbAToRGBA);
            pBuffer->Release();
            if (FAILED(hr))
            {
                Free_Bink_shaders();
                return 0;
            }
        }
    }
    if (!PositionAndTexCoordPassThrough)
    {
        if (SUCCEEDED(D3DXCompileShader(StrPositionAndTexCoordPassThrough, sizeof(StrPositionAndTexCoordPassThrough), 0, 0, "main", "vs_2_0", 0, &pBuffer, 0, 0)))
        {
            hr = apDevice->CreateVertexShader((DWORD*)pBuffer->GetBufferPointer(), &PositionAndTexCoordPassThrough);
            pBuffer->Release();
            if (FAILED(hr))
            {
                Free_Bink_shaders();
                return 0;
            }
        }
    }
    return 1;
}
#endif

static bool DecodeFrameToTiles(HBINK ahBink, BinkTextures* apTextures, BOOL abCopyAll);

// A pretransformed textured vertex.
// Type location src: inferred.
struct BinkVertex
{
    float x, y, z, rhw;  // Name src: inferred
    float u, v;  // Name src: inferred
};

// Rounds a tile remainder up to a power of two.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0040F640 XB1.2.1 - PC1.2 0x0040F610 PC1.1 0x0040F0F0 PC1.0 0x0040F220 XB1.0 -.
static UInt32 RoundUpTileSize(UInt32 auiSize)
{
    if (auiSize > 0x10)
    {
        if (auiSize > 0x40)
        {
            if (auiSize > 0x80)
            {
                if (auiSize > 0x100)
                    return auiSize > 0x200 ? 0x400 : 0x200;
                return 0x100;
            }
            return 0x80;
        }
        return auiSize > 0x20 ? 0x40 : 0x20;
    }
    if (auiSize > 4)
        return auiSize > 8 ? 0x10 : 8;
    if (auiSize > 2)
        return 4;
    return auiSize;
}

// Creates one cleared tile texture.
#ifndef XENON // no Xbox counterpart (PC-only API)
// Name src: inferred.
// FUNCTION PC1.2.1 0x0040F6A0 XB1.2.1 - PC1.2 0x0040F670 PC1.1 0x0040F150 PC1.0 0x0040F280 XB1.0 -.
rhi::Texture* CreateTileTexture(rhi::Device* apDevice, D3DFORMAT aeFormat, UInt32 auiPitch, UInt32 auiBytesPerPixel, UInt32 auiWidth, UInt32 auiHeight)
{
    rhi::Texture* texture = 0;
    D3DLOCKED_RECT rect;
    if ((apDevice->CreateTexture(auiWidth, auiHeight, 1, D3DUSAGE_DYNAMIC, aeFormat, D3DPOOL_DEFAULT, &texture, 0) >= 0
        || apDevice->CreateTexture(auiWidth, auiHeight, 1, 0, aeFormat, D3DPOOL_MANAGED, &texture, 0) >= 0)
        && texture->LockRect(0, &rect, 0, 0) >= 0)
    {
        UInt8* row = (UInt8*)rect.pBits;
        UInt32 size = auiBytesPerPixel * auiWidth;
        for (UInt32 i = 0; i < auiHeight; i++)
        {
            memset(row, 0, size);
            row += rect.Pitch;
        }
        texture->UnlockRect(0);
    }
    return texture;
}
#endif // !XENON

// Draws one tile as a screen-space quad.
#ifndef XENON // no Xbox counterpart (PC-only API)
// Name src: inferred.
// FUNCTION PC1.2.1 0x0040F760 XB1.2.1 - PC1.2 0x0040F730 PC1.1 0x0040F210 PC1.0 0x0040F340 XB1.0 -.
static void DrawTile(rhi::Device* apDevice, float afX, float afY, float afScaleX, float afScaleY, SInt32 aiWidth, SInt32 aiHeight)
{
    BinkVertex vertices[4];
    vertices[0].x = afX;
    vertices[0].y = afY;
    vertices[0].z = 0.0f;
    vertices[0].rhw = 1.0f;
    vertices[0].u = 0.0f;
    vertices[0].v = 0.0f;
    vertices[1] = vertices[0];
    vertices[1].y += aiHeight * afScaleY;
    vertices[1].v = 1.0f;
    vertices[2] = vertices[0];
    vertices[2].x += aiWidth * afScaleX;
    vertices[2].u = 1.0f;
    vertices[3] = vertices[2];
    vertices[3].y = vertices[1].y;
    vertices[3].v = 1.0f;
    apDevice->SetVertexShader(0);
    apDevice->SetPixelShader(0);
    apDevice->SetFVF(D3DFVF_XYZRHW | D3DFVF_TEX1);
    apDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, vertices, sizeof(BinkVertex));
}
#endif // !XENON

// Sets the states for drawing movie tiles.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0040F970 XB1.2.1 - PC1.2 0x0040F940 PC1.1 0x0040F6B0 PC1.0 0x0040F7E0 XB1.0 -.
static void SetTileRenderStates(rhi::Device* apDevice)
{
    apDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
#ifndef XENON // Xenon has no fixed-function texture stages
    apDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    apDevice->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    apDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    apDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
#endif
    apDevice->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
    apDevice->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    apDevice->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
    apDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    apDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
}

// Draws the movie tiles.
#ifndef XENON // no Xbox counterpart (PC-only API)
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0040FA20 XB1.2.1 - PC1.2 0x0040F9F0 PC1.1 0x0040F750 PC1.0 0x0040F880 XB1.0 -.
void Draw_Bink_textures(BinkTextures* apTextures, float afX, float afY, float afScaleX, float afScaleY)
{
    SetTileRenderStates(apTextures->pDevice);
    apTextures->pDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
    apTextures->pDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    apTextures->pDevice->SetRenderState(D3DRS_COLORWRITEENABLE, 0xF);
    rhi::Texture** texture = apTextures->ppTextures;
    float tile = (float)apTextures->uiTileSize;
    float stepX = tile * afScaleX;
    float stepY = tile * afScaleY;
    float y = afY;
    float x;
    for (UInt32 row = 0; row < apTextures->uiTilesY; row++)
    {
        x = afX;
        for (UInt32 column = 0; column < apTextures->uiTilesX; column++)
        {
            apTextures->pDevice->SetTexture(0, *texture);
            ++texture;
            DrawTile(apTextures->pDevice, x, y, afScaleX, afScaleY, apTextures->uiTileSize, apTextures->uiTileSize);
            x += stepX;
        }
        if (apTextures->uiLastTileWidth)
        {
            apTextures->pDevice->SetTexture(0, *texture);
            ++texture;
            DrawTile(apTextures->pDevice, x, y, afScaleX, afScaleY, apTextures->uiLastTileWidth, apTextures->uiTileSize);
        }
        y += stepY;
    }
    if (apTextures->uiLastTileHeight)
    {
        x = afX;
        for (UInt32 column = 0; column < apTextures->uiTilesX; column++)
        {
            apTextures->pDevice->SetTexture(0, *texture);
            ++texture;
            DrawTile(apTextures->pDevice, x, y, afScaleX, afScaleY, apTextures->uiTileSize, apTextures->uiLastTileHeight);
            x += stepX;
        }
        if (apTextures->uiLastTileWidth)
        {
            apTextures->pDevice->SetTexture(0, *texture);
            DrawTile(apTextures->pDevice, x, y, afScaleX, afScaleY, apTextures->uiLastTileWidth, apTextures->uiLastTileHeight);
        }
    }
    apTextures->pDevice->SetRenderState(D3DRS_ZENABLE, TRUE);
    apTextures->pDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    apTextures->pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    apTextures->pDevice->SetTexture(0, 0);
}
#endif // !XENON

// Locks the next tile.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0040F880 XB1.2.1 - PC1.2 0x0040F850 PC1.1 0x0040F5C0 PC1.0 0x0040F6F0 XB1.0 -.
BOOL LockNextTile(BinkTextures* apTextures, void** appBits, UInt32* apPitch, UInt32* apX, UInt32* apY, UInt32* apWidth, UInt32* apHeight)
{
    D3DLOCKED_RECT rect;
    if (apTextures->uiCursor >= apTextures->uiCount || apTextures->ppTextures[apTextures->uiCursor]->LockRect(0, &rect, 0, 0) < 0)
    {
        apTextures->uiCursor = 0;
        return FALSE;
    }
    if (appBits)
        *appBits = rect.pBits;
    if (apPitch)
        *apPitch = rect.Pitch;
    UInt32 columns = apTextures->uiTilesX + (apTextures->uiLastTileWidth != 0);
    UInt32 row = apTextures->uiCursor / columns;
    UInt32 column = apTextures->uiCursor - row * columns;
    if (apX)
        *apX = column * apTextures->uiTileSize;
    if (apY)
        *apY = row * apTextures->uiTileSize;
    if (apWidth)
        *apWidth = column >= apTextures->uiTilesX ? apTextures->uiLastTileWidth : apTextures->uiTileSize;
    if (apHeight)
        *apHeight = row >= apTextures->uiTilesY ? apTextures->uiLastTileHeight : apTextures->uiTileSize;
    apTextures->uiCursor++;
    return TRUE;
}

#ifndef XENON // the Xbox decodes into Bink planes (Create_Bink_textures / Free_Bink_textures)
// Decodes the current frame into the tiles.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0040FCA0 XB1.2.1 - PC1.2 0x0040FC70 PC1.1 0x0040F980 PC1.0 0x0040FAB0 XB1.0 -.
static bool DecodeFrameToTiles(HBINK ahBink, BinkTextures* apTextures, BOOL abCopyAll)
{
    S32 result = 1;
    void* bits;
    UInt32 pitch;
    UInt32 x;
    UInt32 y;
    UInt32 width;
    UInt32 height;
    BinkDoFrame(ahBink);
    while (LockNextTile(apTextures, &bits, &pitch, &x, &y, &width, &height))
    {
        result = BinkCopyToBufferRect(ahBink, bits, pitch, ahBink->Height, 0, 0, x, y, width, height, (abCopyAll ? BINKCOPYALL : 0) | BINKSURFACE32);
        apTextures->ppTextures[apTextures->uiCursor - 1]->UnlockRect(0);
    }
    return result ? true : false;
}
#endif // !XENON

// GLOBAL PC1.2.1 0x00B33426 XB1.2.1 ? PC1.2 0x00B33426 PC1.1 0x00AEAD4D PC1.0 0x00AD5445 XB1.0 ?. Name src: OR PDB
bool MoviePlayer::bStopSequence;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0040FD90 XB1.2.1 INLINEE PC1.2 0x0040FD60 PC1.1 0x0040FBE0 PC1.0 0x0040FD40 XB1.0 ?.
void MoviePlayer::StopSequence()
{
    MoviePlayer::bStopSequence = true;
}

// GLOBAL PC1.2.1 0x00B33434 XB1.2.1 ? PC1.2 0x00B33434 PC1.1 0x00AEAD50 PC1.0 0x00AD5448 XB1.0 ?. Name src: OR PDB
void* MoviePlayer::hSequenceThreadHandle;

// Whether the loading thread is still running.
// Name src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0040FDA0 XB1.2.1 0x8211D488 PC1.2 0x0040FD70 PC1.1 0x0040FBF0 PC1.0 0x0040FD50 XB1.0 ?.
bool MoviePlayer::GetPlayingSequence()
{
    if (!MoviePlayer::hSequenceThreadHandle)
        return false;
    DWORD iexitCode;
    GetExitCodeThread(MoviePlayer::hSequenceThreadHandle, &iexitCode);
    return iexitCode == STILL_ACTIVE;
}

// GLOBAL PC1.2.1 0x00B33425 XB1.2.1 ? PC1.2 0x00B33425 PC1.1 0x00AEAD4C PC1.0 0x00AD5444 XB1.0 ?. Name src: OR PDB
bool MoviePlayer::bWaitingForSequenceToEnd;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0040FDD0 XB1.2.1 0x8211D4E0 PC1.2 0x0040FDA0 PC1.1 0x0040FC20 PC1.0 0x0040FD80 XB1.0 ?.
void MoviePlayer::WaitForSequenceToEnd()
{
    if (MoviePlayer::hSequenceThreadHandle)
    {
        MoviePlayer::bWaitingForSequenceToEnd = true;
#if defined(_WIN32) && defined(VIBLIVION_SDL)
        // The movie thread consumes skip input while the window thread waits here.
        while (WaitForSingleObject(MoviePlayer::hSequenceThreadHandle, 16) == WAIT_TIMEOUT)
            port::PumpLoadWindowEvents();
        CloseHandle(MoviePlayer::hSequenceThreadHandle);
#else
        WaitForSingleObject(MoviePlayer::hSequenceThreadHandle, INFINITE);
#endif
        MoviePlayer::hSequenceThreadHandle = NULL;
        MoviePlayer::bWaitingForSequenceToEnd = false;
    }
}

#ifndef XENON // the Xbox decodes into Bink planes (Create_Bink_textures / Free_Bink_textures)
// Creates the textures a movie is decoded into.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0040FEE0 XB1.2.1 - PC1.2 0x0040FEB0 PC1.1 0x0040F330 PC1.0 0x0040F460 XB1.0 -.
BinkTextures* Create_Bink_textures(rhi::Device* apDevice, UInt32 auiWidth, UInt32 auiHeight, UInt32 auiBytesPerPixel, UInt32 auiTileSize, D3DFORMAT aeFormat)
{
    UInt32 tilesX = auiWidth / auiTileSize;
    UInt32 remWidth = auiWidth % auiTileSize;
    UInt32 pitch = (auiWidth * auiBytesPerPixel + 0xF) & ~0xF;
    UInt32 lastWidth = RoundUpTileSize(remWidth);
    UInt32 tilesY = auiHeight / auiTileSize;
    UInt32 remHeight = auiHeight % auiTileSize;
    UInt32 lastHeight = RoundUpTileSize(remHeight);
    UInt32 count = (auiWidth + auiTileSize - 1) / auiTileSize * ((auiHeight + auiTileSize - 1) / auiTileSize);
#ifdef VIBLIVION  // pointer array: 8 bytes per texture
    BinkTextures* textures = (BinkTextures*)g_formHeap.AllocateMemory(count * sizeof(rhi::Texture*) + sizeof(BinkTextures), 1);
#else
    BinkTextures* textures = (BinkTextures*)g_formHeap.AllocateMemory(count * 4 + sizeof(BinkTextures), 1);
#endif
    if (!textures)
        return 0;
    memset(textures, 0, sizeof(BinkTextures));
    textures->uiWidth = auiWidth;
    textures->uiBytesPerPixel = auiBytesPerPixel;
    textures->uiLastTileWidth = lastWidth;
    textures->pDevice = apDevice;
    textures->uiLastTileHeight = lastHeight;
    textures->uiHeight = auiHeight;
    textures->uiRemWidth = remWidth;
    textures->uiTilesX = tilesX;
    textures->uiCount = count;
    textures->uiRemHeight = remHeight;
    textures->uiPitch = pitch;
    textures->ppTextures = (rhi::Texture**)(textures + 1);
    textures->uiTilesY = tilesY;
    textures->uiTileSize = auiTileSize;
    textures->eFormat = aeFormat;
    rhi::Texture** texture = textures->ppTextures;
    for (UInt32 y = 0; y < textures->uiTilesY; y++)
    {
        for (UInt32 x = 0; x < textures->uiTilesX; x++)
            *texture++ = CreateTileTexture(apDevice, textures->eFormat, textures->uiPitch, textures->uiBytesPerPixel, textures->uiTileSize, textures->uiTileSize);
        if (textures->uiLastTileWidth)
            *texture++ = CreateTileTexture(apDevice, textures->eFormat, textures->uiPitch, textures->uiBytesPerPixel, textures->uiLastTileWidth, textures->uiTileSize);
    }
    if (textures->uiLastTileHeight)
    {
        for (UInt32 x = 0; x < textures->uiTilesX; x++)
            *texture++ = CreateTileTexture(apDevice, textures->eFormat, textures->uiPitch, textures->uiBytesPerPixel, textures->uiTileSize, textures->uiLastTileHeight);
        if (textures->uiLastTileWidth)
            *texture = CreateTileTexture(apDevice, textures->eFormat, textures->uiPitch, textures->uiBytesPerPixel, textures->uiLastTileWidth, textures->uiLastTileHeight);
    }
    for (UInt32 i = 0; i < textures->uiCount; i++)
    {
        if (!textures->ppTextures[i])
        {
            for (UInt32 j = 0; j < textures->uiCount; j++)
            {
                if (textures->ppTextures[j])
                {
                    textures->ppTextures[j]->Release();
                    textures->ppTextures[j] = 0;
                }
            }
            g_formHeap.FreeIfNotNull(textures);
            return 0;
        }
    }
    textures->uiReserved18 = 0;
    return textures;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00410110 XB1.2.1 - PC1.2 0x004100E0 PC1.1 0x0040F570 PC1.0 0x0040F6A0 XB1.0 -.
void Movie::FreeTextures(BinkTextures* apTextures)
{
    if (apTextures->ppTextures)
    {
        for (UInt32 i = 0; i < apTextures->uiCount; i++)
        {
            if (apTextures->ppTextures[i])
                apTextures->ppTextures[i]->Release();
        }
        apTextures->ppTextures = 0;
        g_formHeap.FreeIfNotNull(apTextures);
    }
}
#endif // !XENON

// Largest movie preloaded into memory.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00410160 XB1.2.1 0x8211C460 PC1.2 0x00410130 PC1.1 0x0040FA50 PC1.0 0x0040FB80 XB1.0 ?.
bool Movie::OpenBink(const char* apFileName, bool abSkipWarning, bool abPreloadBink, bool abForcePreload)
{
    BS_ASSERT_LINE(!pBink, "C:\\Projects\\tes4\\Oblivion\\misc\\MoviePlayer.cpp", 1813);
    BS_ASSERT_LINE(!pTextureSet, "C:\\Projects\\tes4\\Oblivion\\misc\\MoviePlayer.cpp", 1815);
    char path[MAX_PATH];
    strcpy(path, XENON_DATA_ROOT "Data\\Video\\");
    strcat(path, apFileName);
    UInt32 flags = 0;
    struct _stat st;
#ifdef VIBLIVION
    // A mod folder can supply the movie, so the preload size limit is checked against the layered file.
    if ((abPreloadBink || abForcePreload) && port::StatReadFile(path, &st) != -1 &&
        (st.st_size <= MoviePlayer::iPreloadSizeLimit.uValue.i || abForcePreload))
#else
    if ((abPreloadBink || abForcePreload) && _stat(path, &st) != -1 && (st.st_size <= MoviePlayer::iPreloadSizeLimit.uValue.i || abForcePreload))
#endif
        flags = BINKPRELOADALL;
    bool suspended = false;
#ifdef VIBLIVION // BinkOpen allocates and starts a thread: a main thread suspended mid-allocation could deadlock it
    if (false)
#else
    if (appMain)
#endif
    {
        UInt32 mainThreadID = appMain->GetThread();
        if (GetCurrentThreadId() != mainThreadID)
        {
            suspended = true;
            SuspendThread(appMain->GetThreadHandle());
            flags |= 0x8000000;
        }
    }
    bool result = true;
    pBink = BinkOpen(path, flags);
    if (!this->pBink)
    {
        if (!abSkipWarning)
            Warning("Could not open %s for playback.", apFileName);
        ePlayingState = MOVIE_NOT_PLAYING;
        result = false;
    }
    if (suspended)
        ResumeThread(appMain->GetThreadHandle());
    return result;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
Movie::~Movie()
{
    ClearData();
}

#ifdef XENON
// Physical memory allocation that frees heap memory and retries on failure.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82111AA8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void* PhysicalAllocRetry(SIZE_T auiSize, ULONG_PTR auiMaxAddress, ULONG_PTR auiAlignment, DWORD auiProtect);

// Releases a Bink texture set's textures and their physical memory (RAD's Xenon sample code).
// Name src: RAD Bink SDK.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211BC38 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Free_Bink_textures(rhi::Device* apDevice, BINKTEXTURESET* apSet)
{
    for (S32 i = 0; i < apSet->bink_buffers.TotalFrames; i++)
    {
        BINKFRAMETEXTURES* bt = &apSet->textures[i];
        BINKFRAMEPLANESET* bp = &apSet->bink_buffers.Frames[i];
        if (bt->Ytexture)
        {
            XPhysicalFree(bp->YPlane.Buffer);
            g_formHeap.FreeIfNotNull(bt->Ytexture);
        }
        if (bt->cRtexture)
        {
            XPhysicalFree(bp->cRPlane.Buffer);
            g_formHeap.FreeIfNotNull(bt->cRtexture);
        }
        if (bt->cBtexture)
        {
            XPhysicalFree(bp->cBPlane.Buffer);
            g_formHeap.FreeIfNotNull(bt->cBtexture);
        }
        if (bt->Atexture)
        {
            XPhysicalFree(bp->APlane.Buffer);
            g_formHeap.FreeIfNotNull(bt->Atexture);
        }
    }
}

// Creates one linear 8-bit plane texture over its own physical memory.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211BD28 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static S32 Create_Bink_texture(U32 auiWidth, U32 auiHeight, D3DFORMAT aeFormat, rhi::Texture** appTexture, void** appBuffer,
    U32* apPitch, U32* apSize)
{
    rhi::Texture* texture = (rhi::Texture*)g_formHeap.Allocate(sizeof(rhi::Texture), true);
    if (!texture)
        return 0;
    UINT size = XGSetTextureHeader(auiWidth, auiHeight, 1, D3DUSAGE_CPU_CACHED_MEMORY, aeFormat, (D3DPOOL)0, 0,
        XGHEADER_CONTIGUOUS_MIP_OFFSET, 0, texture, 0, 0);
    size = (size + 0xFFF) & ~0xFFF;
    void* buffer = PhysicalAllocRetry(size, MAXULONG_PTR, 0x1000, PAGE_READWRITE);
    if (!buffer)
    {
        g_formHeap.Free(texture);
        return 0;
    }
    XGOffsetResourceAddress(texture, buffer);
    *apPitch = auiWidth;
    *appTexture = texture;
    *appBuffer = buffer;
    *apSize = size;
    D3DLOCKED_RECT lr;
    texture->LockRect(0, &lr, 0, 0);
    *apPitch = lr.Pitch;
    texture->UnlockRect(0);
    return 1;
}

// Creates the plane textures for each Bink frame buffer (RAD's Xenon sample code).
// Name src: RAD Bink SDK.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211BE48 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
S32 Create_Bink_textures(rhi::Device* apDevice, BINKTEXTURESET* apSet)
{
    BINKFRAMEBUFFERS* bb = &apSet->bink_buffers;
    for (S32 i = 0; i < bb->TotalFrames; i++)
    {
        BINKFRAMETEXTURES* bt = &apSet->textures[i];
        BINKFRAMEPLANESET* bp = &bb->Frames[i];
        bt->Ytexture = 0;
        bt->cRtexture = 0;
        bt->cBtexture = 0;
        bt->Atexture = 0;
        if ((bp->YPlane.Allocate && !Create_Bink_texture(bb->YABufferWidth, bb->YABufferHeight, D3DFMT_LIN_L8, &bt->Ytexture,
                &bp->YPlane.Buffer, &bp->YPlane.BufferPitch, &bt->Ysize))
            || (bp->cRPlane.Allocate && !Create_Bink_texture(bb->cRcBBufferWidth, bb->cRcBBufferHeight, D3DFMT_LIN_L8, &bt->cRtexture,
                &bp->cRPlane.Buffer, &bp->cRPlane.BufferPitch, &bt->cRsize))
            || (bp->cBPlane.Allocate && !Create_Bink_texture(bb->cRcBBufferWidth, bb->cRcBBufferHeight, D3DFMT_LIN_L8, &bt->cBtexture,
                &bp->cBPlane.Buffer, &bp->cBPlane.BufferPitch, &bt->cBsize))
            || (bp->APlane.Allocate && !Create_Bink_texture(bb->YABufferWidth, bb->YABufferHeight, D3DFMT_LIN_L8, &bt->Atexture,
                &bp->APlane.Buffer, &bp->APlane.BufferPitch, &bt->Asize)))
        {
            Free_Bink_textures(apDevice, apSet);
            return 0;
        }
    }
    return 1;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004102C0 XB1.2.1 0x8211CB40 PC1.2 0x00410290 PC1.1 0x00410050 PC1.0 0x004101B0 XB1.0 ?.
void Movie::ClearData()
{
    if (pBink)
        BinkClose(this->pBink);
#ifdef XENON // the device is shared with the renderer's thread
    if (pTextureSet)
    {
        NiXenonRenderer* pRenderer = (NiXenonRenderer*)((NiRenderer*)Renderer::spRenderer.m_pObject);
        pRenderer->LockCriticalSection();
        Free_Bink_textures((rhi::Device*)dxDevice, pTextureSet);
        g_formHeap.FreeIfNotNull(pTextureSet);
        ((rhi::Device*)dxDevice)->SetPixelShader(0);
        ((rhi::Device*)dxDevice)->SetVertexShader(0);
        pRenderer->UnlockCriticalSection();
    }
#else
    if (pTextureSet)
        FreeTextures(this->pTextureSet);
#endif
    pBink = 0;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    fScale = 1.0f;
#endif
    dxDevice = 0;
    pTextureSet = 0;
    iFrameCount = 0;
    iNumFramesSkipped = 0;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    fScale = 1.0f;
#endif
    fXCoordOffset = 0.0f;
    fYCoordOffset = 0.0f;
    ePlayingState = MOVIE_NOT_PLAYING;
    bLoading = false;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004104C0 XB1.2.1 0x8211C750 PC1.2 0x00410490 PC1.1 0x0040FE70 PC1.0 0x0040FFD0 XB1.0 ?.
bool Movie::LoadBink(const char* apFileName, bool abSkipWarning, bool abPreloadBink, bool abLetterBoxed)
{
    if (!pBink && !OpenBink(apFileName, abSkipWarning, abPreloadBink, false))
        return false;
    dxDevice = ((NiD3DRenderer*)Renderer::spRenderer.m_pObject)->m_pkD3DDevice9;
    float scale = abLetterBoxed ? (float)Renderer::GetScreenWidth() / (float)this->pBink->Width : (float)Renderer::GetScreenHeight() / (float)this->pBink->Height;
    fScale = scale;
    fXCoordOffset = abLetterBoxed ? 0.0f : (float)((Renderer::GetScreenWidth() - pBink->Width * scale) * 0.5f);
    fYCoordOffset = !abLetterBoxed ? 0.0f : (float)((Renderer::GetScreenHeight() - scale * pBink->Height) * 0.5f);
#ifdef XENON // Bink decodes straight into the textures' physical memory; no warning on failure
    pTextureSet = (BINKTEXTURESET*)g_formHeap.Allocate(sizeof(BINKTEXTURESET), true);
    BinkGetFrameBuffersInfo(pBink, &pTextureSet->bink_buffers);
    if (pTextureSet->bink_buffers.cRcBBufferHeight == 304)
        pTextureSet->bink_buffers.cRcBBufferHeight = 300;
    if (!Create_Bink_textures((rhi::Device*)dxDevice, pTextureSet))
    {
        ePlayingState = MOVIE_NOT_PLAYING;
        return false;
    }
    BinkRegisterFrameBuffers(pBink, &pTextureSet->bink_buffers);
#else
    pTextureSet = Create_Bink_textures((rhi::Device*)this->dxDevice, pBink->Width, pBink->Height, 4, 0x100, D3DFMT_X8R8G8B8);
    if (!this->pTextureSet)
    {
        if (!abSkipWarning)
            Warning("Could not allocate textures for %s playback.", apFileName);
        ePlayingState = MOVIE_NOT_PLAYING;
        return false;
    }
#endif
    return true;
}

#ifdef VIBLIVION
void Movie::FitToScreen()
{
    if (!pBink || !pBink->Width || !pBink->Height)
        return;
    float fW = (float)Renderer::GetScreenWidth(), fH = (float)Renderer::GetScreenHeight();
    float fScaleW = fW / (float)pBink->Width, fScaleH = fH / (float)pBink->Height;
    // The menu background fills the screen, cropping the long side; other movies fit inside it.
    bool bFill = GetPlayingBackground();
    fScale = (fScaleW > fScaleH) == bFill ? fScaleW : fScaleH;
    fXCoordOffset = (fW - fScale * pBink->Width) * 0.5f;
    fYCoordOffset = (fH - fScale * pBink->Height) * 0.5f;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004105F0 XB1.2.1 INLINEE PC1.2 0x004105C0 PC1.1 0x0040FF90 PC1.0 0x004100F0 XB1.0 ?.
bool Movie::PlayBackground(const char* apPath, bool abAsync)
{
    ePlayingState = MOVIE_PLAYING_BACKGROUND;
    bLoading = true;
#ifdef XENON // the Xbox loads it like any other movie
    bool result = LoadBink(apPath, true, abAsync, false);
    bLoading = false;
    return result;
#else
    if (pBink || OpenBink(apPath, true, abAsync, false))
    {
        dxDevice = ((NiD3DRenderer*)Renderer::spRenderer.m_pObject)->m_pkD3DDevice9;
        float scale = (float)Renderer::GetScreenHeight() / (float)this->pBink->Height;
        fScale = scale;
        fXCoordOffset = (Renderer::GetScreenWidth() - pBink->Width * scale) * 0.5f;
        fYCoordOffset = 0.0f;
        pTextureSet = Create_Bink_textures((rhi::Device*)this->dxDevice, pBink->Width, pBink->Height, 4, 0x100, D3DFMT_X8R8G8B8);
        if (!this->pTextureSet)
            this->ePlayingState = MOVIE_NOT_PLAYING;
        else
        {
            bLoading = false;
            return true;
        }
    }
    bLoading = false;
    return false;
#endif
}

// Routes Bink sound through DirectSound.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00410310 XB1.2.1 INLINEE PC1.2 0x004102E0 PC1.1 0x0040FBB0 PC1.0 0x0040FD10 XB1.0 ?.
void InitBinkSound()
{
    if (appMain->GetAudioManager() && AudioManager::bSoundEnabled.uValue.b)
#ifdef XENON
        BinkSetSoundSystem(BinkOpenXAudio, 0);
#elif defined(VIBLIVION) // the FFmpeg Bink stand-in plays through the game's DirectSound object
        BinkSetSoundSystem(BinkOpenDirectSound, (UINTa)appMain->GetAudioManager()->pDirectSound);
#else
        BinkSetSoundSystem(BinkOpenDirectSound, 0);
#endif
}

// GLOBAL PC1.2.1 0x00B33428 XB1.2.1 ? PC1.2 0x00B33428 PC1.1 0x00AEAD44 PC1.0 0x00AD543C XB1.0 ?. Name src: OR PDB
Movie* MoviePlayer::pCurrentMovie;

// GLOBAL PC1.2.1 0x00B3342C XB1.2.1 ? PC1.2 0x00B3342C PC1.1 0x00AEAD48 PC1.0 0x00AD5440 XB1.0 ?. Name src: OR PDB
Movie* MoviePlayer::pPausedMovie;

// Pauses the current movie.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00410340 XB1.2.1 0x8211D6A0 PC1.2 0x00410310 PC1.1 0x0040FC50 PC1.0 0x0040FDB0 XB1.0 ?.
void MoviePlayer::Pause()
{
    if (MoviePlayer::pCurrentMovie)
    {
        if (MoviePlayer::pPausedMovie)
            Warning("Trying to pause a movie while another movie is already paused.  This is not currently supported.");
        MoviePlayer::pCurrentMovie->Pause();
        MoviePlayer::pPausedMovie = MoviePlayer::pCurrentMovie;
        MoviePlayer::pCurrentMovie = 0;
    }
}

// Pumps window messages and polls the skip keys.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00410390 XB1.2.1 0x8211D6F8 PC1.2 0x00410360 PC1.1 0x0040FCA0 PC1.0 0x0040FE00 XB1.0 ?.
bool MoviePlayer::CheckContinuePlaying(bool abAllowInterruption)
{
#ifndef XENON  // the Xbox has no window message pump or lost device
#ifdef VIBLIVION_SDL
    port::PumpEvents();
#else
    MSG msg;
    while (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
#endif
    if (((rhi::Device*)((NiD3DRenderer*)NiRenderer::GetRenderer())->m_pkD3DDevice9)->TestCooperativeLevel() < 0)
        return false;
#endif
    if (MoviePlayer::bStopSequence)
        return false;
    if (InterfaceManager::Instance(false, true) && MoviePlayer::pCurrentMovie && MoviePlayer::pCurrentMovie->ePlayingState != MOVIE_PLAYING_BACKGROUND && Tile::GetMenuByClass(Interface::eMessageMenu))
        return false;
    if (abAllowInterruption || MoviePlayer::bWaitingForSequenceToEnd)
    {
        Controls* input = appMain->GetControls();
        input->Poll();
        if (input->GetUserAction((USERACTIONS)UACTN_ACTIVATE, (TOGGLE_FLAGS)TF_PRESSED) || input->GetUserAction(UACTN_OPTIONSMENU, TF_PRESSED))
        {
            if (MoviePlayer::GetPlayingSequence())
                MoviePlayer::bStopSequence = true;
            input->Poll();
            return false;
        }
    }
    return true;
}

#ifndef XENON // the PC decodes into tiles; the Xbox version below decodes into Bink planes
// Name src: inferred.
// FUNCTION PC1.2.1 0x004106C0 XB1.2.1 0x8211CC20 PC1.2 0x00410690 PC1.1 0x004100A0 PC1.0 0x00410200 XB1.0 ?.
bool Movie::Pass(bool abSkippable, bool abLoop)
{
    if (!MoviePlayer::CheckContinuePlaying(abSkippable))
        return false;
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    // 1.0 always waits on the decoder.
    if (!g_bMovieFramesHeld)
#endif
    {
        if (!BinkWait(pBink))
        {
            if (DecodeFrameToTiles(this->pBink, pTextureSet, FALSE))
                SendProgramFlowMessage("Bink playback: Skipped frame #%i.  Total skipped: %i", iFrameCount, ++iNumFramesSkipped);
            BinkNextFrame(pBink);
            this->iFrameCount++;
        }
        else if (ePlayingState != MOVIE_PLAYING_BACKGROUND)
        {
            Sleep(1);
            return true;
        }
    }
    rhi::Device* device = (rhi::Device*)dxDevice;
    NiD3DRenderer* renderer = ((NiD3DRenderer*)Renderer::spRenderer.m_pObject);
    device->Clear(0, 0, D3DCLEAR_TARGET, 0xFF000000, 1.0f, 0);
    if (renderer->m_eFrameState != 1)
        ((rhi::Device*)this->dxDevice)->BeginScene();
#ifdef VIBLIVION
    FitToScreen();
#endif
    Draw_Bink_textures(this->pTextureSet, fXCoordOffset, fYCoordOffset, fScale, fScale);
    if (renderer->m_eFrameState != 1)
        ((rhi::Device*)dxDevice)->EndScene();
    if (this->ePlayingState != MOVIE_PLAYING_BACKGROUND)
        ((rhi::Device*)dxDevice)->Present(0, 0, 0, 0);
    renderer->SetVertexFormat(D3DFVF_XYZRHW | D3DFVF_TEX1);
    if (iFrameCount < pBink->Frames || abLoop)
        return true;
    return false;
}
#else
// Flushes the CPU-written Bink planes out of the data cache for the GPU (RAD's Xenon sample code).
// Name src: RAD Bink SDK.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211C330 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static void Sync_Bink_textures(BINKTEXTURESET* apSet)
{
    for (S32 i = 0; i < apSet->bink_buffers.TotalFrames; i++)
    {
        BINKFRAMETEXTURES* bt = &apSet->textures[i];
        BINKFRAMEPLANESET* bp = &apSet->bink_buffers.Frames[i];
        U32 o;
        if (bp->YPlane.Buffer && bt->Ysize)
            for (o = 0; o < bt->Ysize; o += 128)
                __dcbst(o, bp->YPlane.Buffer);
        if (bp->cRPlane.Buffer && bt->cRsize)
            for (o = 0; o < bt->cRsize; o += 128)
                __dcbst(o, bp->cRPlane.Buffer);
        if (bp->cBPlane.Buffer && bt->cBsize)
            for (o = 0; o < bt->cBsize; o += 128)
                __dcbst(o, bp->cBPlane.Buffer);
        if (bp->APlane.Buffer && bt->Asize)
            for (o = 0; o < bt->Asize; o += 128)
                __dcbst(o, bp->APlane.Buffer);
    }
}

// Waits until the GPU is done with the textures Bink decodes into next (RAD's Xenon sample code).
// Name src: RAD Bink SDK.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static void Wait_for_Bink_textures(BINKTEXTURESET* apSet)
{
    S32 i = apSet->bink_buffers.FrameNum + 1;
    if (i >= apSet->bink_buffers.TotalFrames || !apSet->textures[i].Ytexture)
        i = 0;
    if (apSet->textures[i].Ytexture)
        apSet->textures[i].Ytexture->BlockUntilNotBusy();
}

// A pretransformed, textured movie vertex.
// Type location src: inferred.
// CLASS POS_TC_VERTEX. Name src: RAD Bink SDK
struct POS_TC_VERTEX
{
    F32 sx, sy, sz; // Name src: RAD Bink SDK
    F32 tu, tv;     // Name src: RAD Bink SDK
};

// YCrCb to RGB rows (c0-c2) plus the constants row (c3); c3.w is the alpha level.
// GLOBAL PC1.2.1 - XB1.2.1 0x82A6F918 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
static F32 afYCrCbToRGB[16] = {
    1.164123535f, 1.595794678f, 0.0f, -0.87065506f,
    1.164123535f, -0.813476563f, -0.391448975f, 0.529705048f,
    1.164123535f, 0.0f, 2.017822266f, -1.081668854f,
    1.0f, 0.0f, 0.0f, 0.0f};

// Draws the current Bink frame through the YCrCb pixel shaders (RAD's Xenon sample code).
// Name src: RAD Bink SDK. Locals src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211BFA8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Draw_Bink_textures(rhi::Device* apDevice, BINKTEXTURESET* apSet, U32 auiWidth, U32 auiHeight, F32 afX, F32 afY,
    F32 afScaleX, F32 afScaleY, F32 afAlpha)
{
    POS_TC_VERTEX vertices[4];
    S32 i;
    for (i = 0; i < 4; i++)
    {
        apDevice->SetSamplerState(i, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        apDevice->SetSamplerState(i, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        apDevice->SetSamplerState(i, D3DSAMP_ADDRESSU, D3DTADDRESS_MIRROR);
        apDevice->SetSamplerState(i, D3DSAMP_ADDRESSV, D3DTADDRESS_MIRROR);
    }
    apDevice->SetTexture(0, apSet->textures[apSet->bink_buffers.FrameNum].Ytexture);
    apDevice->SetTexture(1, apSet->textures[apSet->bink_buffers.FrameNum].cRtexture);
    apDevice->SetTexture(2, apSet->textures[apSet->bink_buffers.FrameNum].cBtexture);
    apDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
    apDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    apDevice->SetRenderState(D3DRS_VIEWPORTENABLE, FALSE);
    afYCrCbToRGB[15] = afAlpha;
    apDevice->SetPixelShaderConstantF(0, afYCrCbToRGB, 4);
    apDevice->SetFVF(D3DFVF_XYZ | D3DFVF_TEX1);
    apDevice->SetVertexShader(PositionAndTexCoordPassThrough);
    if (apSet->textures[apSet->bink_buffers.FrameNum].Atexture)
    {
        apDevice->SetTexture(3, apSet->textures[apSet->bink_buffers.FrameNum].Atexture);
        apDevice->SetPixelShader(YCrCbAToRGBA);
        apDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        apDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        apDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    }
    else
    {
        apDevice->SetPixelShader(YCrCbToRGBNoPixelAlpha);
        apDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    }
    vertices[0].sx = afX;
    vertices[0].sy = afY;
    vertices[0].sz = 0.0f;
    vertices[0].tu = 0.0f;
    vertices[0].tv = 0.0f;
    vertices[1] = vertices[0];
    vertices[1].tv = 1.0f;
    vertices[1].sy = afY + (F32)(S32)auiHeight * afScaleY;
    vertices[2] = vertices[1];
    vertices[2].tu = 1.0f;
    vertices[2].sx = afX + (F32)(S32)auiWidth * afScaleX;
    vertices[3] = vertices[2];
    // As in the exe: the fourth vertex ends up equal to the third.
    vertices[3].sy = vertices[1].sy;
    vertices[3].tv = 1.0f;
    apDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, vertices, sizeof(POS_TC_VERTEX));
    apDevice->SetRenderState(D3DRS_ZENABLE, TRUE);
    apDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    apDevice->SetRenderState(D3DRS_VIEWPORTENABLE, TRUE);
    apDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    apDevice->SetTexture(0, 0);
    apDevice->SetTexture(1, 0);
    apDevice->SetTexture(2, 0);
    if (apSet->textures[apSet->bink_buffers.FrameNum].Atexture)
        apDevice->SetTexture(3, 0);
}

// Decodes and draws the next frame; the Xbox decodes straight into the textures and counts skipped frames silently.
// Name src: inferred.
// FUNCTION PC1.2.1 0x004106C0 XB1.2.1 0x8211CC20 PC1.2 0x00410690 PC1.1 0x004100A0 PC1.0 0x00410200 XB1.0 ?.
bool Movie::Pass(bool abSkippable, bool abLoop)
{
    bool bFlag = false;
    if (!MoviePlayer::CheckContinuePlaying(abSkippable))
        return false;
    if (!g_bMovieFramesHeld)
    {
        if (!BinkWait(pBink))
        {
            if (ePlayingState != MOVIE_PLAYING_BACKGROUND)
                BSRenderedTexture::Start(0, 0);
            Wait_for_Bink_textures(pTextureSet);
            BinkDoFrame(pBink);
            if (BinkShouldSkip(pBink))
                bFlag = true;
            else
                Sync_Bink_textures(pTextureSet);
            if (bFlag)
                iNumFramesSkipped++;
            BinkNextFrame(pBink);
            iFrameCount++;
        }
        else if (ePlayingState != MOVIE_PLAYING_BACKGROUND)
        {
            Sleep(1);
            return true;
        }
    }
    else
    {
        // Held frames: keep decoding until a frame is actually shown.
        if (ePlayingState != MOVIE_PLAYING_BACKGROUND)
            BSRenderedTexture::Start(0, 0);
        Wait_for_Bink_textures(pTextureSet);
        do
        {
            if (!BinkWait(pBink))
            {
                BinkDoFrame(pBink);
                if (!BinkShouldSkip(pBink))
                {
                    Sync_Bink_textures(pTextureSet);
                    bFlag = true;
                }
                BinkNextFrame(pBink);
                iFrameCount++;
                if (iFrameCount >= pBink->Frames && !abLoop)
                    break;
            }
        } while (!bFlag);
    }
    dxDevice->Clear(0, 0, D3DCLEAR_TARGET, 0xFF000000, 1.0f, 0);
#ifdef VIBLIVION
    FitToScreen();
#endif
    Draw_Bink_textures(dxDevice, pTextureSet, pBink->Width, pBink->Height, fXCoordOffset, fYCoordOffset, fScale, fScale, 1.0f);
    if (ePlayingState != MOVIE_PLAYING_BACKGROUND)
        EndAndDisplayFrame();
    else
    {
        dxDevice->SetPixelShader(0);
        dxDevice->SetVertexShader(0);
    }
    if (iFrameCount < pBink->Frames || abLoop)
        return true;
    return false;
}
#endif // !XENON

// Renders a frame of the current movie.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00410810 XB1.2.1 INLINEE PC1.2 0x004107E0 PC1.1 0x004101D0 PC1.0 0x00410330 XB1.0 ?.
bool MoviePlayer::Update(bool abAllowInterruption, bool abLoop)
{
    if (MoviePlayer::pCurrentMovie && MoviePlayer::pCurrentMovie->GetPlaying())
        return MoviePlayer::pCurrentMovie->Pass(abAllowInterruption, abLoop);
    return false;
}

// How long a splash screen stays up, in seconds.

// Shows a splash image until its time runs out or it is skipped.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00410840 XB1.2.1 0x8211D540 PC1.2 0x00410810 PC1.1 0x00410200 PC1.0 0x00410360 XB1.0 ?.
void MoviePlayer::ShowStaticScreen(char* apPath)
{
    char path[MAX_PATH];
    strcpy(path, "Data\\Video\\");
    strcat(path, apPath);
    rhi::Texture* texture = 0;
    rhi::Device* device = (rhi::Device*)((NiD3DRenderer*)Renderer::spRenderer.m_pObject)->m_pkD3DDevice9;
    // RHI: was D3DXCreateTextureFromFileA; read the file and use the backend's loader.
    {
#ifdef VIBLIVION
        FILE* pFile = port::OpenReadFile(path, "rb");
#else
        FILE* pFile = fopen(path, "rb");
#endif
        if (!pFile)
            return;
        fseek(pFile, 0, SEEK_END);
        long iSize = ftell(pFile);
        fseek(pFile, 0, SEEK_SET);
        void* pData = malloc(iSize > 0 ? iSize : 1);
        size_t iRead = fread(pData, 1, iSize, pFile);
        fclose(pFile);
        HRESULT hr = (iSize > 0 && iRead == (size_t)iSize) ? device->CreateTextureFromFileInMemory(pData, (UINT)iSize, &texture) : E_FAIL;
        free(pData);
        if (FAILED(hr))
            return;
    }
    device->Clear(0, 0, D3DCLEAR_TARGET, 0xFF000000, 1.0f, 0);
#ifndef XENON  // the Xbox only clears and presents; the image is never drawn
    device->BeginScene();
#endif
    D3DSURFACE_DESC desc;
    memset(&desc, 0, sizeof(desc));
    texture->GetLevelDesc(0, &desc);
#ifndef XENON
    float x = (float)Renderer::GetScreenHeight() / (float)desc.Height;
    x = (Renderer::GetScreenWidth() - x * desc.Width) * 0.5f;
    SetTileRenderStates(device);
    device->SetTexture(0, texture);
    DrawTile(device, x, 0.0f, 1.0f, 1.0f, (SInt32)(Renderer::GetScreenWidth() - x * 2.0f), Renderer::GetScreenHeight());
    device->EndScene();
#endif
    device->Present(0, 0, 0, 0);
    UInt32 end = (UInt32)((float)GetTickCount() + MoviePlayer::fStaticScreenWaitTime.uValue.f * 1000.0f);
    while (end > GetTickCount() && MoviePlayer::CheckContinuePlaying(true))
        ;
    texture->Release();
}

// Plays the movie to the end.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00410A70 XB1.2.1 0x8211C8F8 PC1.2 0x00410A40 PC1.1 0x004103F0 PC1.0 0x00410550 XB1.0 ?.
bool Movie::Play(const char* apFileName, bool abAllowInterruption, bool abSkipWarning, bool abLoop, bool abPreloadBink, bool abLetterBoxed)
{
    ePlayingState = MOVIE_PLAYING;
    AudioManager* sound = appMain->GetAudioManager();
    if (sound)
        sound->Mute();
#ifdef XENON
    XMPOverrideBackgroundMusic();
#endif
    bLoading = true;
    if (!LoadBink(apFileName, abSkipWarning, abPreloadBink, abLetterBoxed))
    {
        bLoading = false;
        return false;
    }
    bLoading = false;
#ifdef XENON
    if (MoviePlayer::bSuspendRendererForMovieLoad)
        SetDeviceThreadMode(3);
#endif
    while (Pass(abAllowInterruption, abLoop))
        ;
    bool finished = iFrameCount >= pBink->Frames;
    ClearData();
    if (sound)
    {
        sound->UnMute();
#ifdef XENON
        if (MoviePlayer::bSuspendRendererForMovieLoad)
            SetDeviceThreadMode(2);
#endif
        sound->UnMute();
    }
#ifdef XENON
    XMPRestoreBackgroundMusic();
#endif
    return finished;
}

// Stops the current movie and resumes a paused one.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00410B00 XB1.2.1 0x8211D1C8 PC1.2 0x00410AD0 PC1.1 0x00410490 PC1.0 0x004105F0 XB1.0 ?.
void MoviePlayer::Stop()
{
    Movie* movie = MoviePlayer::pCurrentMovie;
    if (movie)
    {
        delete movie;
        MoviePlayer::pCurrentMovie = 0;
    }
    if (MoviePlayer::pPausedMovie)
    {
        MoviePlayer::pCurrentMovie = MoviePlayer::pPausedMovie;
        MoviePlayer::pPausedMovie = 0;
        MoviePlayer::pCurrentMovie->Resume();
    }
}

// Stops every movie.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00410B80 XB1.2.1 INLINEE PC1.2 0x00410B50 PC1.1 0x00410510 PC1.0 0x00410670 XB1.0 ?.
void MoviePlayer::Shutdown()
{
    while (MoviePlayer::pCurrentMovie)
        MoviePlayer::Stop();
}

// GLOBAL PC1.2.1 0x00B33430 XB1.2.1 0x82AF1147 PC1.2 0x00B33430 PC1.1 0x00AEAD4F PC1.0 0x00AD5447 XB1.0 ?. Name src: OR PDB
bool MoviePlayer::bSuspendRendererForMovieLoad;

// GLOBAL PC1.2.1 0x00B33431 XB1.2.1 ? PC1.2 0x00B33431 PC1.1 0x00AEAD64 PC1.0 0x00AD545C XB1.0 ?. Name src: OR PDB
bool MoviePlayer::bUseThreadLoadedMovie;

// GLOBAL PC1.2.1 0x00B33440 XB1.2.1 ? PC1.2 0x00B33440 PC1.1 0x00AEAD5C PC1.0 0x00AD5454 XB1.0 ?. Name src: OR PDB
Movie* MoviePlayer::pThreadLoadedMovie;

#ifdef XENON
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211CED8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool MoviePlayer::Open(const char* apFileName, bool abSkipWarning, bool abPreloadBink, bool abForcePreload)
{
    MoviePlayer::pCurrentMovie = new Movie;
    bool result = MoviePlayer::pCurrentMovie->OpenBink(apFileName, abSkipWarning, abPreloadBink, abForcePreload);
    if (!result)
        MoviePlayer::Stop();
    return result;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00410BA0 XB1.2.1 0x8211CFA0 PC1.2 0x00410B70 PC1.1 0x00410530 PC1.0 0x00410690 XB1.0 ?.
bool MoviePlayer::Play(const char* apFileName, bool abAllowInterruption, bool abSkipWarning, bool abLoop, bool abPreloadBink, bool abLetterBoxed, bool abAlreadyOpened)
{
    if (!abAlreadyOpened)
    {
        MoviePlayer::Pause();
        Movie* movie;
        if (MoviePlayer::bUseThreadLoadedMovie && (movie = MoviePlayer::pThreadLoadedMovie) != 0)
        {
            MoviePlayer::pThreadLoadedMovie = 0;
            MoviePlayer::bUseThreadLoadedMovie = false;
        }
        else
            movie = new Movie;
        MoviePlayer::pCurrentMovie = movie;
    }
    bool result = MoviePlayer::pCurrentMovie->Play(apFileName, abAllowInterruption, abSkipWarning, abLoop, abPreloadBink, abLetterBoxed);
    MoviePlayer::Stop();
    return result;
}

// Starts a background movie.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00410C40 XB1.2.1 0x8211D0A8 PC1.2 0x00410C10 PC1.1 0x004105D0 PC1.0 0x00410730 XB1.0 ?.
bool MoviePlayer::PlayBackground(const char* apFileName, bool abPreloadBink)
{
    MoviePlayer::Pause();
    Movie* movie;
    if (MoviePlayer::bUseThreadLoadedMovie && (movie = MoviePlayer::pThreadLoadedMovie) != 0)
    {
        MoviePlayer::pThreadLoadedMovie = 0;
        MoviePlayer::SetUseThreadLoadedMovie(false);
    }
    else
        movie = new Movie;
    MoviePlayer::pCurrentMovie = movie;
    bool result = movie->PlayBackground(apFileName, abPreloadBink);
    if (!result)
        MoviePlayer::Stop();
    return result;
}

// GLOBAL PC1.2.1 0x00B33427 XB1.2.1 ? PC1.2 0x00B33427 PC1.1 0x00AEAD4E PC1.0 0x00AD5446 XB1.0 ?. Name src: OR PDB
bool MoviePlayer::bLetterBoxedSequence;

// Plays the movies and textures of a comma separated list.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00410D10 XB1.2.1 0x8211D250 PC1.2 0x00410CE0 PC1.1 0x004106A0 PC1.0 0x00410800 XB1.0 ?.
void MoviePlayer::PlaySequence(char* apString)
{
    char* pCopy = (char*)g_formHeap.AllocateMemory(strlen(apString) + 1, 1);
    strcpy(pCopy, apString);
    for (char* pToken = (char*)_mbstok((unsigned char*)pCopy, (const unsigned char*)","); pToken;
         pToken = (char*)_mbstok(0, (const unsigned char*)","))
    {
        if (!MoviePlayer::bStopSequence && MoviePlayer::CheckContinuePlaying(true))
        {
            const char* pExt = pToken + strlen(pToken) - 3;
            if (!_mbsicmp((const unsigned char*)pExt, (const unsigned char*)"bik"))
                MoviePlayer::Play(pToken, true, true, false, MoviePlayer::bPreloadIntroSequence.uValue.b, MoviePlayer::bLetterBoxedSequence, false);
            else if (!_mbsicmp((const unsigned char*)pExt, (const unsigned char*)"dds"))
                MoviePlayer::ShowStaticScreen(pToken);
        }
    }
    g_formHeap.FreeIfNotNull(pCopy);
    MoviePlayer::bStopSequence = false;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00410E20 XB1.2.1 0x8211D3E0 PC1.2 0x00410DF0 PC1.1 0x004107A0 PC1.0 0x00410900 XB1.0 ?.
UInt32 __stdcall MoviePlayer::PlaySequenceThread(void* apString)
{
    MoviePlayer::PlaySequence((char*)apString);
    DWORD dwResult = 0;
#if !defined(_WIN32) || !defined(VIBLIVION_SDL)
    if (MoviePlayer::bWaitingForSequenceToEnd == (UInt8)dwResult)
        MoviePlayer::hSequenceThreadHandle = (HANDLE)(uintptr_t)dwResult;
#endif
    return dwResult;
}

void SetThreadName(DWORD dwThreadID, const char* szThreadName);

// Movie player thread priority level.
// GLOBAL PC1.2.1 0x00B33438 XB1.2.1 ? PC1.2 0x00B33438 PC1.1 0x00AEAD54 PC1.0 0x00AD544C XB1.0 ?. Name src: OR PDB
int MoviePlayer::iCurrentSequenceThreadPriority;

// Sets the movie player thread priority from a level.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0040FE00 XB1.2.1 0x8211D890 PC1.2 0x0040FDD0 PC1.1 0x0040FDB0 PC1.0 0x0040FF10 XB1.0 ?.
void MoviePlayer::SetSequenceThreadPriority(int aiPriority)
{
    int iThreadPriority;
    switch (aiPriority)
    {
    case 0:
        iThreadPriority = THREAD_PRIORITY_LOWEST;
        break;
    case 1:
        iThreadPriority = THREAD_PRIORITY_BELOW_NORMAL;
        break;
    default:
        iThreadPriority = THREAD_PRIORITY_NORMAL;
        break;
    case 3:
        iThreadPriority = THREAD_PRIORITY_ABOVE_NORMAL;
        break;
    case 4:
        iThreadPriority = THREAD_PRIORITY_HIGHEST;
        break;
    case 5:
        iThreadPriority = THREAD_PRIORITY_TIME_CRITICAL;
        break;
    }
    MoviePlayer::iCurrentSequenceThreadPriority = aiPriority;
    SetThreadPriority(MoviePlayer::hSequenceThreadHandle, iThreadPriority);
}

#ifdef XENON
// Id of the main thread, recorded when the movie thread takes over the device.
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1150 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
UInt32 g_uiMainThreadID;
#endif

// Starts the movie player thread for a list of movies.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00410E40 XB1.2.1 INLINEE PC1.2 0x00410E10 PC1.1 0x004107D0 PC1.0 0x00410930 XB1.0 ?.
void MoviePlayer::StartSequence(const char* apString, bool abLetterBoxed, int aiSequencePriority)
{
    DWORD isequenceThreadID;
    MoviePlayer::hSequenceThreadHandle = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)MoviePlayer::PlaySequenceThread, (LPVOID)apString, CREATE_SUSPENDED, &isequenceThreadID);
    SetThreadName(isequenceThreadID, "MoviePlayer");
    MoviePlayer::bLetterBoxedSequence = abLetterBoxed;
    if (aiSequencePriority == -1)
        MoviePlayer::SetSequenceThreadPriority(MoviePlayer::iIntroSequencePriority.uValue.i);
    else
        MoviePlayer::SetSequenceThreadPriority(aiSequencePriority);
#ifdef XENON // the movie thread runs on its own hardware thread and takes the D3D device from the main thread
    XSetThreadProcessor(MoviePlayer::hSequenceThreadHandle, 2);
    NiXenonRenderer* pRenderer = (NiXenonRenderer*)((NiRenderer*)Renderer::spRenderer.m_pObject);
    D3DDevice_ReleaseThreadOwnership(pRenderer->m_pkD3DDevice9);
    pRenderer->iOwningThread = 0;
    g_uiMainThreadID = GetCurrentThreadId();
#endif
    ResumeThread(MoviePlayer::hSequenceThreadHandle);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void* Main::GetThreadHandle()
{
    return hThreadHandle;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void MoviePlayer::SetUseThreadLoadedMovie(bool a)
{
    bUseThreadLoadedMovie = a;
}
