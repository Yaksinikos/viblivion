// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/VideoMenu.cpp).
#include "BSHavok/bhkBlendController.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SourceTextureData.h"
#include "BSShader/TallGrassShaderProperty.h"
#ifdef XENON
#include "Oblivion/Interface/TileText.h"
#include "Oblivion/Misc/XGamerProfile.h"
#include "Oblivion/Misc/XNotifyListener.h"
#endif
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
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
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "BSShared/BSWindModifier.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <math.h>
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
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Menus/VideoMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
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
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/MessageHandler.h"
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
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "Oblivion/Misc/Main.h"
#ifdef VIBLIVION
#include "Port/Platform.h"
#include "RHI/RHI.h"
#include "FpsUnlock.h"
#endif

UInt16 VideoMenu::ucMessageFlags;

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FC700 XB1.2.1 ? PC1.2 0x009FC420 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A24EA0 XB1.2.1 ? PC1.2 0x00A24BC0 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B147FC XB1.2.1 ? PC1.2 0x00B147FC PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fTreeLODDefault("fTreeLODDefault:LOD", 1.2f);
// INIT PC1.2.1 0x009FC760 XB1.2.1 ? PC1.2 0x009FC480 PC1.1 0x009CEC80 PC1.0 0x009BEED0 XB1.0 ?.
// DEST PC1.2.1 0x00A24ED0 XB1.2.1 ? PC1.2 0x00A24BF0 PC1.1 0x009F9AD0 PC1.0 0x009E8450 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14804 XB1.2.1 ? PC1.2 0x00B14804 PC1.1 0x00AFD254 PC1.0 0x00AE3C54 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fTreeLODMin("fTreeLODMin:LOD", 0.02f);
// INIT PC1.2.1 0x009FC7C0 XB1.2.1 ? PC1.2 0x009FC4E0 PC1.1 0x009CECA0 PC1.0 0x009BEEF0 XB1.0 ?.
// DEST PC1.2.1 0x00A24F00 XB1.2.1 ? PC1.2 0x00A24C20 PC1.1 0x009F9AE0 PC1.0 0x009E8460 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1480C XB1.2.1 ? PC1.2 0x00B1480C PC1.1 0x00AFD24C PC1.0 0x00AE3C4C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fTreeLODMax("fTreeLODMax:LOD", 2.0f);
// INIT PC1.2.1 0x009FC820 XB1.2.1 ? PC1.2 0x009FC540 PC1.1 0x009CECC0 PC1.0 0x009BEF10 XB1.0 ?.
// DEST PC1.2.1 0x00A24F30 XB1.2.1 ? PC1.2 0x00A24C50 PC1.1 0x009F9AF0 PC1.0 0x009E8470 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14814 XB1.2.1 ? PC1.2 0x00B14814 PC1.1 0x00AFD2BC PC1.0 0x00AE3CBC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fActorLODDefault("fActorLODDefault:LOD", 5.0f);
// INIT PC1.2.1 0x009FC880 XB1.2.1 ? PC1.2 0x009FC5A0 PC1.1 0x009CECE0 PC1.0 0x009BEF30 XB1.0 ?.
// DEST PC1.2.1 0x00A24F60 XB1.2.1 ? PC1.2 0x00A24C80 PC1.1 0x009F9B00 PC1.0 0x009E8480 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1481C XB1.2.1 ? PC1.2 0x00B1481C PC1.1 0x00AFD1F8 PC1.0 0x00AE3BF8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fActorLODMin("fActorLODMin:LOD", 2.0f);
// INIT PC1.2.1 0x009FC8E0 XB1.2.1 ? PC1.2 0x009FC600 PC1.1 0x009CED00 PC1.0 0x009BEF50 XB1.0 ?.
// DEST PC1.2.1 0x00A24F90 XB1.2.1 ? PC1.2 0x00A24CB0 PC1.1 0x009F9B10 PC1.0 0x009E8490 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14824 XB1.2.1 ? PC1.2 0x00B14824 PC1.1 0x00AFD25C PC1.0 0x00AE3C5C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fActorLODMax("fActorLODMax:LOD", 15.0f);
// INIT PC1.2.1 0x009FC940 XB1.2.1 ? PC1.2 0x009FC660 PC1.1 0x009CED20 PC1.0 0x009BEF70 XB1.0 ?.
// DEST PC1.2.1 0x00A24FC0 XB1.2.1 ? PC1.2 0x00A24CE0 PC1.1 0x009F9B20 PC1.0 0x009E84A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1482C XB1.2.1 ? PC1.2 0x00B1482C PC1.1 0x00AFD294 PC1.0 0x00AE3C94 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fItemLODDefault("fItemLODDefault:LOD", 2.0f);
// INIT PC1.2.1 0x009FC9A0 XB1.2.1 ? PC1.2 0x009FC6C0 PC1.1 0x009CED40 PC1.0 0x009BEF90 XB1.0 ?.
// DEST PC1.2.1 0x00A24FF0 XB1.2.1 ? PC1.2 0x00A24D10 PC1.1 0x009F9B30 PC1.0 0x009E84B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14834 XB1.2.1 ? PC1.2 0x00B14834 PC1.1 0x00AFD2B4 PC1.0 0x00AE3CB4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fItemLODMin("fItemLODMin:LOD", 1.0f);
// INIT PC1.2.1 0x009FCA00 XB1.2.1 ? PC1.2 0x009FC720 PC1.1 0x009CED60 PC1.0 0x009BEFB0 XB1.0 ?.
// DEST PC1.2.1 0x00A25020 XB1.2.1 ? PC1.2 0x00A24D40 PC1.1 0x009F9B40 PC1.0 0x009E84C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1483C XB1.2.1 ? PC1.2 0x00B1483C PC1.1 0x00AFD2E4 PC1.0 0x00AE3CE4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fItemLODMax("fItemLODMax:LOD", 15.0f);
// INIT PC1.2.1 0x009FCA60 XB1.2.1 ? PC1.2 0x009FC780 PC1.1 0x009CED80 PC1.0 0x009BEFD0 XB1.0 ?.
// DEST PC1.2.1 0x00A25050 XB1.2.1 ? PC1.2 0x00A24D70 PC1.1 0x009F9B50 PC1.0 0x009E84D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14844 XB1.2.1 ? PC1.2 0x00B14844 PC1.1 0x00AFD230 PC1.0 0x00AE3C30 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fObjectLODDefault("fObjectLODDefault:LOD", 5.0f);
// INIT PC1.2.1 0x009FCAC0 XB1.2.1 ? PC1.2 0x009FC7E0 PC1.1 0x009CEDA0 PC1.0 0x009BEFF0 XB1.0 ?.
// DEST PC1.2.1 0x00A25080 XB1.2.1 ? PC1.2 0x00A24DA0 PC1.1 0x009F9B60 PC1.0 0x009E84E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1484C XB1.2.1 ? PC1.2 0x00B1484C PC1.1 0x00AFD200 PC1.0 0x00AE3C00 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fObjectLODMin("fObjectLODMin:LOD", 1.0f);
// INIT PC1.2.1 0x009FCB20 XB1.2.1 ? PC1.2 0x009FC840 PC1.1 0x009CEDC0 PC1.0 0x009BF010 XB1.0 ?.
// DEST PC1.2.1 0x00A250B0 XB1.2.1 ? PC1.2 0x00A24DD0 PC1.1 0x009F9B70 PC1.0 0x009E84F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14854 XB1.2.1 ? PC1.2 0x00B14854 PC1.1 0x00AFD2A4 PC1.0 0x00AE3CA4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fObjectLODMax("fObjectLODMax:LOD", 15.0f);
// INIT PC1.2.1 0x009FCB80 XB1.2.1 ? PC1.2 0x009FC8A0 PC1.1 0x009CEDE0 PC1.0 0x009BF030 XB1.0 ?.
// DEST PC1.2.1 0x00A250E0 XB1.2.1 ? PC1.2 0x00A24E00 PC1.1 0x009F9B80 PC1.0 0x009E8500 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1485C XB1.2.1 ? PC1.2 0x00B1485C PC1.1 0x00AFD1F0 PC1.0 0x00AE3BF0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fGammaMin("fGammaMin:Display", 1.4f);
// INIT PC1.2.1 0x009FCBE0 XB1.2.1 ? PC1.2 0x009FC900 PC1.1 0x009CEE00 PC1.0 0x009BF050 XB1.0 ?.
// DEST PC1.2.1 0x00A25110 XB1.2.1 ? PC1.2 0x00A24E30 PC1.1 0x009F9B90 PC1.0 0x009E8510 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14864 XB1.2.1 ? PC1.2 0x00B14864 PC1.1 0x00AFD244 PC1.0 0x00AE3C44 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fGammaMax("fGammaMax:Display", 0.6f);
// INIT PC1.2.1 0x009FCC40 XB1.2.1 ? PC1.2 0x009FC960 PC1.1 0x009CEE20 PC1.0 0x009BF070 XB1.0 ?.
// DEST PC1.2.1 0x00A25140 XB1.2.1 ? PC1.2 0x00A24E60 PC1.1 0x009F9BA0 PC1.0 0x009E8520 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1486C XB1.2.1 ? PC1.2 0x00B1486C PC1.1 0x00AFD28C PC1.0 0x00AE3C8C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iActorShadowExtMin("iActorShadowExtMin:Display", 0);
// INIT PC1.2.1 0x009FCCA0 XB1.2.1 ? PC1.2 0x009FC9C0 PC1.1 0x009CEE40 PC1.0 0x009BF090 XB1.0 ?.
// DEST PC1.2.1 0x00A25170 XB1.2.1 ? PC1.2 0x00A24E90 PC1.1 0x009F9BB0 PC1.0 0x009E8530 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14874 XB1.2.1 ? PC1.2 0x00B14874 PC1.1 0x00AFD2C4 PC1.0 0x00AE3CC4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iActorShadowExtMax("iActorShadowExtMax:Display", 10);
// INIT PC1.2.1 0x009FCD00 XB1.2.1 ? PC1.2 0x009FCA20 PC1.1 0x009CEE60 PC1.0 0x009BF0B0 XB1.0 ?.
// DEST PC1.2.1 0x00A251A0 XB1.2.1 ? PC1.2 0x00A24EC0 PC1.1 0x009F9BC0 PC1.0 0x009E8540 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1487C XB1.2.1 ? PC1.2 0x00B1487C PC1.1 0x00AFD2AC PC1.0 0x00AE3CAC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iActorShadowIntMin("iActorShadowIntMin:Display", 0);
// INIT PC1.2.1 0x009FCD60 XB1.2.1 ? PC1.2 0x009FCA80 PC1.1 0x009CEE80 PC1.0 0x009BF0D0 XB1.0 ?.
// DEST PC1.2.1 0x00A251D0 XB1.2.1 ? PC1.2 0x00A24EF0 PC1.1 0x009F9BD0 PC1.0 0x009E8550 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14884 XB1.2.1 ? PC1.2 0x00B14884 PC1.1 0x00AFD278 PC1.0 0x00AE3C78 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iActorShadowIntMax("iActorShadowIntMax:Display", 10);
// INIT PC1.2.1 0x009FCDC0 XB1.2.1 ? PC1.2 0x009FCAE0 PC1.1 0x009CEEA0 PC1.0 0x009BF0F0 XB1.0 ?.
// DEST PC1.2.1 0x00A25200 XB1.2.1 ? PC1.2 0x00A24F20 PC1.1 0x009F9BE0 PC1.0 0x009E8560 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1488C XB1.2.1 ? PC1.2 0x00B1488C PC1.1 0x00AFD2DC PC1.0 0x00AE3CDC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fSpecularStartMin("fSpecularStartMin:Display", 0.0f);
// INIT PC1.2.1 0x009FCE20 XB1.2.1 ? PC1.2 0x009FCB40 PC1.1 0x009CEEC0 PC1.0 0x009BF110 XB1.0 ?.
// DEST PC1.2.1 0x00A25230 XB1.2.1 ? PC1.2 0x00A24F50 PC1.1 0x009F9BF0 PC1.0 0x009E8570 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14894 XB1.2.1 ? PC1.2 0x00B14894 PC1.1 0x00AFD264 PC1.0 0x00AE3C64 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fSpecularStartMax("fSpecualrStartMax:Display", 1e+03f);

// FUNCTION PC1.2.1 0x00587CD0 XB1.2.1 0x822E5AB8 PC1.2 0x00587CA0 PC1.1 0x0057B0D0 PC1.0 0x0057B2B0 XB1.0 ?.
// The game also sets the list vtable here.
// FUNCTION PC1.2.1 0x00587BC0 XB1.2.1 ? PC1.2 0x00587B90 PC1.1 0x0057B050 PC1.0 0x0057B230 XB1.0 ?.
VideoMenu::VideoMenu()
{
    memset(pTiles, 0, sizeof(pTiles));
    pActive = 0;
}

// GLOBAL PC1.2.1 0x00B147F8 XB1.2.1 ? PC1.2 0x00B147F8 PC1.1 0x00AD5228 PC1.0 0x00ABFC38 XB1.0 ?. Name src: OR PDB
SInt32 VideoMenu::iMsgNum = -1;
#ifdef VIBLIVION
extern SettingT<INISettingCollection> bNativeResolution;   // Renderer.cpp
// The port's own value words (the game has no string for them).
static const char* const kacWindowed = "Windowed";
static const char* const kacBorderless = "Borderless";
static const char* const kacNative = "Native";
static const char* const kacUltra = "Ultra";
static const char* const kacFast = "Fast";
static const char* const kacQuality = "Quality";
#endif
#ifdef XENON
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF15CC PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
float VideoMenu::fOpenGamma;
#endif

extern SettingT<GameSettingCollection> sLarge;
extern SettingT<GameSettingCollection> sMedium;
extern SettingT<GameSettingCollection> sSmall;
// GLOBAL PC1.2.1 0x00B147D8 XB1.2.1 ? PC1.2 0x00B147D8 PC1.1 0x00AD5208 PC1.0 0x00ABFC18 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection>* VideoMenu::pSizes[3] = { &sLarge, &sMedium, &sSmall };

extern SettingT<GameSettingCollection> sOff;
extern SettingT<GameSettingCollection> sLow;
extern SettingT<GameSettingCollection> sHigh;
// GLOBAL PC1.2.1 0x00B147E4 XB1.2.1 ? PC1.2 0x00B147E4 PC1.1 0x00AD5214 PC1.0 0x00ABFC24 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection>* VideoMenu::pBloodLevels[3] = { &sOff, &sLow, &sHigh };

extern SettingT<GameSettingCollection> sHigh;
extern SettingT<GameSettingCollection> sNormal;
// GLOBAL PC1.2.1 0x00B147F0 XB1.2.1 ? PC1.2 0x00B147F0 PC1.1 0x00AD5220 PC1.0 0x00ABFC30 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection>* VideoMenu::pWaterLevels[2] = { &sNormal, &sHigh };

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDC60 XB1.2.1 ? PC1.2 0x005DDA50 PC1.1 0x005CF8B0 PC1.0 0x005CFA30 XB1.0 ?.
void VideoMenu::DoEnter(SInt32 id, Tile* tile)
{
    if (id > 0 && id <= 0x30)
    {
        UInt32 index = id - 1;
        if (index == 0x17 || index == 0x18)
            pActive = pTiles[index];
        else if (index == 6)
            this->pActive = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDCA0 XB1.2.1 ? PC1.2 0x005DDA90 PC1.1 0x005CFAB0 PC1.0 0x005CFC30 XB1.0 ?.
void VideoMenu::Show()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eVideoMenu);
    if (pTile)
    {
        Menu* pMenu = pTile->GetMenu();
        if (pMenu)
            pMenu->StartFadeIn();
    }
}

#ifdef VIBLIVION
void VideoMenu::HarnessScroll(SInt32 aiRows)
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eVideoMenu);
    VideoMenu* pMenu = pTile ? dynamic_cast<VideoMenu*>(pTile->GetMenu()) : 0;
    if (!pMenu || !pMenu->pTiles[2])
        return;
    pMenu->pTiles[2]->Set(Tile::eUser9, (float)aiRows);
    pMenu->pTiles[2]->Set(Tile::eUser9, 0.0f);
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DE280 XB1.2.1 0x823644A0 PC1.2 0x005DE070 PC1.1 0x005CFA50 PC1.0 0x005CFBD0 XB1.0 ?.
void VideoMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    SInt32 scroll = (SInt32)InterfaceManager::Instance(false, true)->GetMouseWheel() / 120;
    pTiles[2]->Set(Tile::eUser9, (float)-scroll);
    pTiles[2]->Set(Tile::eUser9, 0.0f);
}

// Whether the setting with the given index is a slider.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool VideoMenu_IsSlider(UInt32 aiIndex)
{
    return aiIndex == 5 || aiIndex == 0xC || aiIndex == 0xE || aiIndex == 0x10 || aiIndex == 0x12
        || aiIndex == 0x16 || aiIndex == 0x1C || aiIndex == 0x20 || aiIndex == 0x22 || aiIndex == 0x24;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DE110 XB1.2.1 0x82364290 PC1.2 0x005DDF00 PC1.1 0x005CF8F0 PC1.0 0x005CFA70 XB1.0 ?.
void VideoMenu::DoStillDown(SInt32 id, Tile* tile)
{
#ifdef XENON
    SInt32 index = (id >= 1 && id <= 7) ? id - 1 : 7;
    bool slider = index == 5; // the gamma slider
#elif OBLIVION_VERSION < OBLIVION_1_2_0214
    UInt32 index = (id > 0 && id <= 0x30) ? id - 1 : 0x30;
    bool slider = VideoMenu_IsSlider(index);
#else
    UInt32 index = (id >= 1 && id <= 48) ? id - 1 : 0x30;
    bool slider = VideoMenu_IsSlider(index);
#endif
    if (index != 2 && !slider)
        return;
    InterfaceManager* manager = InterfaceManager::Instance(false, true);
    Tile* track = pTiles[index - 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    float pos;
#else
    double pos;
#endif
    if (index == 2)
    {
        int v = manager->GetCursorY();
        pos = ((float)v - track->GetRealY()) / tile->GetFloat(Tile::eUser8);
    }
    else
    {
        int v = manager->GetCursorX();
        pos = ((float)v - track->GetRealX()) / tile->GetFloat(Tile::eUser8);
    }
    tile->Set(Tile::eUser9, -1000000000.0f);
    tile->Set(Tile::eUser9, (float)(int)(float)pos);
    tile->Set(Tile::eUser9, 0.0f);
}

// Slider ranges of the video options.
// GLOBAL PC1.2.1 0x00B1485C XB1.2.1 ? PC1.2 0x00B1485C PC1.1 0x00AFD1F0 PC1.0 0x00AE3BF0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fGammaMin;
// GLOBAL PC1.2.1 0x00B14864 XB1.2.1 ? PC1.2 0x00B14864 PC1.1 0x00AFD244 PC1.0 0x00AE3C44 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fGammaMax;
// GLOBAL PC1.2.1 0x00B14834 XB1.2.1 ? PC1.2 0x00B14834 PC1.1 0x00AFD2B4 PC1.0 0x00AE3CB4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fItemLODMin;
// GLOBAL PC1.2.1 0x00B1483C XB1.2.1 ? PC1.2 0x00B1483C PC1.1 0x00AFD2E4 PC1.0 0x00AE3CE4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fItemLODMax;
// GLOBAL PC1.2.1 0x00B1484C XB1.2.1 ? PC1.2 0x00B1484C PC1.1 0x00AFD200 PC1.0 0x00AE3C00 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fObjectLODMin;
// GLOBAL PC1.2.1 0x00B14854 XB1.2.1 ? PC1.2 0x00B14854 PC1.1 0x00AFD2A4 PC1.0 0x00AE3CA4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fObjectLODMax;
// Current gamma.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDEA0 XB1.2.1 0x823641C0 PC1.2 0x005DDC90 PC1.1 0x005D02A0 PC1.0 0x005D0420 XB1.0 ?.
void VideoMenu::DoIdle()
{
#ifdef XENON
    Renderer::SetGamma((fGammaMax.uValue.f - fGammaMin.uValue.f) * pTiles[4]->GetFloat(Tile::eUser7) * 0.01f + fGammaMin.uValue.f);
    XNotifyListener* pListener = XNotifyListener::Instance();
    bool bClose = pListener->bSaveDeviceChanged;
    pListener->bSaveDeviceChanged = false;
    if (bClose)
    {
        Close();
        OptionsMenu::Show();
    }
#else
    float gamma = fGammaMin.uValue.f + pTiles[4]->GetFloat(Tile::eUser7) / 100.0f * (fGammaMax.uValue.f - fGammaMin.uValue.f);
    if (Renderer::fCurGamma != gamma && gamma > 0.0f)
    {
        Renderer::fCurGamma = gamma;
        Renderer::bGammaDirty = true;
    }
    if (pActive)
    {
        float low = pTiles[0xF]->GetFloat(Tile::eUser7);
        float high = pTiles[0x11]->GetFloat(Tile::eUser7);
        low = fItemLODMin.uValue.f + low / 100.0f * (fItemLODMax.uValue.f - fItemLODMin.uValue.f);
        high = fObjectLODMin.uValue.f + high / 100.0f * (fObjectLODMax.uValue.f - fObjectLODMin.uValue.f);
        if (low > high)
        {
            if (this->pActive == pTiles[0x17])
            {
                pTiles[0x11]->Set(Tile::eUser5, -99999.0f);
                pTiles[0x11]->Set(Tile::eUser5, (low - fObjectLODMin.uValue.f) / (fObjectLODMax.uValue.f - fObjectLODMin.uValue.f) * 100.0f);
                pTiles[0x11]->Set(Tile::eUser5, 0.0f);
            }
            else
            {
                pTiles[0xF]->Set(Tile::eUser5, -99999.0f);
                pTiles[0xF]->Set(Tile::eUser5, (high - fItemLODMin.uValue.f) / (fItemLODMax.uValue.f - fItemLODMin.uValue.f) * 100.0f);
                pTiles[0xF]->Set(Tile::eUser5, 0.0f);
            }
        }
    }
    UInt32* size = &xResolutions.Get(pCurrentRes).uiWidth;
    if (size[0] * 3 > size[1] * 4 && (pTiles[7]->GetFloat(Tile::eMouseOver) == 1.0f || pTiles[0x19]->GetFloat(Tile::eMouseOver) == 1.0f || pTiles[0x1A]->GetFloat(Tile::eMouseOver) == 1.0f))
        pMenu->Set(Tile::eUser3, 2.0f);
    else
        this->pMenu->Set(Tile::eUser3, 1.0f);
    if (pTiles[0x1B]->GetFloat(Tile::eUser7) < 100.0f && BSShaderManager::bDisplayLODLand)
        DoClick(9, pTiles[8]);
#endif
}

bool Renderer::bFloatBlend;

// Name src: inferred.
// FUNCTION PC1.2.1 0x005DDD00 XB1.2.1 ? PC1.2 0x005DDAF0 PC1.1 0x005CF770 PC1.0 0x005CFA10 XB1.0 ?.
UInt32 VideoMenu::CanUseHDR()
{
    if (Renderer::QDoImageSpaceEffects() && Renderer::bFloatBlend)
        return 1;
    return 0;
}

// Names of the option values. Names unknown.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDD20 XB1.2.1 ? PC1.2 0x005DDB10 PC1.1 0x005CF7B0 PC1.0 0x005CF910 XB1.0 ?.
void VideoMenu::SetTextureSize()
{
    Setting* setting = VideoMenu::pSizes[eCurrentTextureSize];
    pTiles[0x13]->Set(Tile::eString, setting ? setting->uValue.str : 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDD60 XB1.2.1 ? PC1.2 0x005DDB50 PC1.1 0x005CF7F0 PC1.0 0x005CF950 XB1.0 ?.
void VideoMenu::SetBloodDecals()
{
    Setting* setting = VideoMenu::pBloodLevels[eCurrentBloodDecalLevel];
    pTiles[0x2A]->Set(Tile::eString, setting ? setting->uValue.str : 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDDA0 XB1.2.1 ? PC1.2 0x005DDB90 PC1.1 0x005CF830 PC1.0 0x005CF990 XB1.0 ?.
void VideoMenu::SetWaterDetail()
{
    Setting* setting = VideoMenu::pWaterLevels[eCurrentWaterDetailLevel];
    pTiles[0x26]->Set(Tile::eString, setting ? setting->uValue.str : 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDDE0 XB1.2.1 ? PC1.2 0x005DDBD0 PC1.1 0x005CF870 PC1.0 0x005CF9D0 XB1.0 ?.
void VideoMenu::SetShadowFiltering()
{
    Setting* setting = VideoMenu::pBloodLevels[eCurrentShadowFilterLevel];
    pTiles[0x2F]->Set(Tile::eString, setting ? setting->uValue.str : 0);
}

// GLOBAL PC1.2.1 0x00B02D70 XB1.2.1 ? PC1.2 0x00B02D70 PC1.1 0x00AEAB18 PC1.0 0x00AD5208 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDisplayLODLandINI;

// GLOBAL PC1.2.1 0x00B3B740 XB1.2.1 ? PC1.2 0x00B3B740 PC1.1 0x00AFD1D4 PC1.0 0x00AE3BD4 XB1.0 ?. Name src: OR PDB
bool VideoMenu::bLODChangedStatus;

// Returns and clears the pending-change flag.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDCD0 XB1.2.1 ? PC1.2 0x005DDAC0 PC1.1 0x005D00D0 PC1.0 0x005D0250 XB1.0 ?.
UInt8 VideoMenu::GetLODChangedStatus()
{
    UInt8 result = VideoMenu::bLODChangedStatus;
    VideoMenu::bLODChangedStatus = 0;
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDE20 XB1.2.1 0x82364068 PC1.2 0x005DDC10 PC1.1 0x005D0220 PC1.0 0x005D03A0 XB1.0 ?.
void VideoMenu::Close()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eVideoMenu);
    if (!tile)
        return;
    VideoMenu* menu = dynamic_cast<VideoMenu*>(tile->GetMenu());
    if (!menu)
        return;
    tile->Set(0x1772, 2.0f);
    menu->StartFadeOut();
#ifndef XENON // no LOD or grass shadow options on the Xbox page
    if (bDisplayLODLandINI.uValue.b != menu->bOriginalLODStatus)
        VideoMenu::bLODChangedStatus = 1;
    if (BSShaderManager::eShaderLevel < 5)
        Renderer::bShadowsOnGrass.uValue.b = 0;
#endif
}

// GLOBAL PC1.2.1 0x00B38D80 XB1.2.1 ? PC1.2 0x00B38D80 PC1.1 0x00AF7F28 PC1.0 0x00ADEE40 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOff;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DE920 XB1.2.1 ? PC1.2 0x005DE710 PC1.1 0x005D0080 PC1.0 0x005D0200 XB1.0 ?.
void VideoMenu::SetAntiAliasingText()
{
    char buffer[4];
    sprintf(buffer, "%dx", eCurrentAntiAliasingLevel);
    pMenu->Set(Tile::eUser5, this->eCurrentAntiAliasingLevel ? buffer : sOff.uValue.str);
}

// Option that asked for a restart.
// Options that already asked for a restart.
// GLOBAL PC1.2.1 0x00B38CE8 XB1.2.1 ? PC1.2 0x00B38CE8 PC1.1 0x00AF8660 PC1.0 0x00ADF708 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMustRestart;
// GLOBAL PC1.2.1 0x00B38CF0 XB1.2.1 0x82A73CBC PC1.2 0x00B38CF0 PC1.1 0x00AF78D8 PC1.0 0x00ADE800 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOk;

// Name src: inferred.
// FUNCTION PC1.2.1 0x005DE960 XB1.2.1 ? PC1.2 0x005DE750 PC1.1 0x005D00E0 PC1.0 0x005D0260 XB1.0 ?.
void VideoMenu::ShowRestartMessage()
{
#ifndef VIBLIVION // nothing in the port's video menu waits for a restart
    if (VideoMenu::iMsgNum >= 0 && !(VideoMenu::ucMessageFlags & (1 << VideoMenu::iMsgNum)))
    {
        Interface::CreateMessageMenu(sMustRestart.uValue.str, 0, 0, sOk.uValue.str, 0);
        VideoMenu::ucMessageFlags |= MF_DIST_BUILD << VideoMenu::iMsgNum;
    }
#endif
    VideoMenu::iMsgNum = -1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DE9C0 XB1.2.1 ? PC1.2 0x005DE7B0 PC1.1 0x005D0140 PC1.0 0x005D02C0 XB1.0 ?.
void VideoMenu::ValidateLOD(bool abEnable)
{
    if (pTiles && pTiles[0x1B] && pTiles[0x1D] && pTiles[0x1E])
    {
        if (abEnable)
        {
            pTiles[0x1B]->Set(Tile::eUser5, 100.0f);
            pTiles[0x1B]->Set(Tile::eUser5, 0.0f);
            pTiles[0x1D]->Set(Tile::eUser1, 2.0f);
            pTiles[0x1E]->Set(Tile::eUser1, 2.0f);
        }
        else
        {
            pTiles[0x1D]->Set(Tile::eUser1, 1.0f);
            pTiles[0x1E]->Set(Tile::eUser1, 1.0f);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DEAD0 XB1.2.1 ? PC1.2 0x005DE8C0 PC1.1 0x005D0530 PC1.0 0x005D06B0 XB1.0 ?.
void VideoMenu::SetResolutionText()
{
    BSStringT<char> text;
    UInt32* size = &xResolutions.Get(pCurrentRes).uiWidth;
#ifdef VIBLIVION
    // Short enough for the field between the arrows; 0 x 0 is native, the window's own pixels.
    if (size[0])
        text.SPrintF("%dx%d", size[0], size[1]);
    else
        text.SPrintF("%s", kacNative);
#else
    text.SPrintF("%d x %d", size[0], size[1]);
    if (size[0] * 3 > size[1] * 4)
        text.operator+=(" (*)");
#endif
    pMenu->Set(Tile::eUser4, text.m_data);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00587C20 XB1.2.1 ? PC1.2 0x00587BF0 PC1.1 0x005CF790 PC1.0 0x005CF8F0 XB1.0 ?.
VideoMenu::TileIndex VideoMenu::GetIndex(SInt32 id)
{
    if (id > 0 && id <= 0x30)
        return (TileIndex)(id - 1);
    return NUM_TILES;
}

// Current display size.
// GLOBAL PC1.2.1 0x00B38CE0 XB1.2.1 ? PC1.2 0x00B38CE0 PC1.1 0x00AF7AEC PC1.0 0x00ADE900 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sVideoChange;
// GLOBAL PC1.2.1 0x00B38DA0 XB1.2.1 ? PC1.2 0x00B38DA0 PC1.1 0x00AF7CC0 PC1.0 0x00ADE8F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOnButtonText;
// GLOBAL PC1.2.1 0x00B38DA8 XB1.2.1 ? PC1.2 0x00B38DA8 PC1.1 0x00AF81B0 PC1.0 0x00ADEE78 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOffButtonText;
// INIT PC1.2.1 0x009FCEA0 XB1.2.1 ? PC1.2 0x009FCBC0 PC1.1 0x009CEF00 PC1.0 0x009BF150 XB1.0 ?.
// DEST PC1.2.1 0x00A25270 XB1.2.1 ? PC1.2 0x00A24F90 PC1.1 0x009F9C10 PC1.0 0x009E8590 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B750 XB1.2.1 ? PC1.2 0x00B3B750 PC1.1 0x00AFD26C PC1.0 0x00AE3C6C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sNotSupported("sNotSupported", "is not supported when");
// INIT PC1.2.1 0x009FCEC0 XB1.2.1 ? PC1.2 0x009FCBE0 PC1.1 0x009CEF20 PC1.0 0x009BF170 XB1.0 ?.
// DEST PC1.2.1 0x00A25280 XB1.2.1 ? PC1.2 0x00A24FA0 PC1.1 0x009F9C20 PC1.0 0x009E85A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B758 XB1.2.1 ? PC1.2 0x00B3B758 PC1.1 0x00AFD29C PC1.0 0x00AE3C9C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sTurnedOn("sTurnedOn", "is turned on");
// INIT PC1.2.1 0x009FCEE0 XB1.2.1 ? PC1.2 0x009FCC00 PC1.1 0x009CEF40 PC1.0 0x009BF190 XB1.0 ?.
// DEST PC1.2.1 0x00A25290 XB1.2.1 ? PC1.2 0x00A24FB0 PC1.1 0x009F9C30 PC1.0 0x009E85B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B760 XB1.2.1 ? PC1.2 0x00B3B760 PC1.1 0x00AFD1DC PC1.0 0x00AE3BDC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAntiAliasing("sAntiAliasing", "Anti-aliasing");
// INIT PC1.2.1 0x009FCF00 XB1.2.1 ? PC1.2 0x009FCC20 PC1.1 0x009CEF60 PC1.0 0x009BF1B0 XB1.0 ?.
// DEST PC1.2.1 0x00A252A0 XB1.2.1 ? PC1.2 0x00A24FC0 PC1.1 0x009F9C40 PC1.0 0x009E85C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B768 XB1.2.1 ? PC1.2 0x00B3B768 PC1.1 0x00AFD220 PC1.0 0x00AE3C20 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sHDR("sHDR", "HDR");
// INIT PC1.2.1 0x009FCF20 XB1.2.1 ? PC1.2 0x009FCC40 PC1.1 0x009CEF80 PC1.0 0x009BF1D0 XB1.0 ?.
// DEST PC1.2.1 0x00A252B0 XB1.2.1 ? PC1.2 0x00A24FD0 PC1.1 0x009F9C50 PC1.0 0x009E85D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B770 XB1.2.1 ? PC1.2 0x00B3B770 PC1.1 0x00AFD228 PC1.0 0x00AE3C28 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sBloom("sBloom", "Bloom");
// GLOBAL PC1.2.1 0x00B09B18 XB1.2.1 ? PC1.2 0x00B09B18 PC1.1 0x00AF396C PC1.0 0x00ADB5E4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fGrassEndDistance;
// GLOBAL PC1.2.1 0x00B09B10 XB1.2.1 ? PC1.2 0x00B09B10 PC1.1 0x00AF39B8 PC1.0 0x00ADB630 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fGrassStartFadeDistance;
// GLOBAL PC1.2.1 0x00B09AE8 XB1.2.1 ? PC1.2 0x00B09AE8 PC1.1 0x00AF39D8 PC1.0 0x00ADB650 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDisplayLODBuildings;
// GLOBAL PC1.2.1 0x00B09AF0 XB1.2.1 ? PC1.2 0x00B09AF0 PC1.1 0x00AF3A08 PC1.0 0x00ADB680 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDisplayLODTrees;
// GLOBAL PC1.2.1 0x00B1480C XB1.2.1 ? PC1.2 0x00B1480C PC1.1 0x00AFD24C PC1.0 0x00AE3C4C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fTreeLODMax;
// GLOBAL PC1.2.1 0x00B14804 XB1.2.1 ? PC1.2 0x00B14804 PC1.1 0x00AFD254 PC1.0 0x00AE3C54 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fTreeLODMin;
// GLOBAL PC1.2.1 0x00B14824 XB1.2.1 ? PC1.2 0x00B14824 PC1.1 0x00AFD25C PC1.0 0x00AE3C5C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fActorLODMax;
// GLOBAL PC1.2.1 0x00B1481C XB1.2.1 ? PC1.2 0x00B1481C PC1.1 0x00AFD1F8 PC1.0 0x00AE3BF8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fActorLODMin;
// GLOBAL PC1.2.1 0x00B14894 XB1.2.1 ? PC1.2 0x00B14894 PC1.1 0x00AFD264 PC1.0 0x00AE3C64 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fSpecularStartMax;
// GLOBAL PC1.2.1 0x00B1488C XB1.2.1 ? PC1.2 0x00B1488C PC1.1 0x00AFD2DC PC1.0 0x00AE3CDC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fSpecularStartMin;
// GLOBAL PC1.2.1 0x00B147FC XB1.2.1 ? PC1.2 0x00B147FC PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fTreeLODDefault;
// GLOBAL PC1.2.1 0x00B14814 XB1.2.1 ? PC1.2 0x00B14814 PC1.1 0x00AFD2BC PC1.0 0x00AE3CBC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fActorLODDefault;
// GLOBAL PC1.2.1 0x00B1482C XB1.2.1 ? PC1.2 0x00B1482C PC1.1 0x00AFD294 PC1.0 0x00AE3C94 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fItemLODDefault;
// GLOBAL PC1.2.1 0x00B14844 XB1.2.1 ? PC1.2 0x00B14844 PC1.1 0x00AFD230 PC1.0 0x00AE3C30 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fObjectLODDefault;


extern NiTPointerMap<unsigned long, TallGrassShaderProperty::CachedGrass*> g_kCachedGrassMap;
extern NiTStringPointerMap<NiPointer<TallGrassShaderProperty::CachedGeometry> > g_kCachedGrassGeometryMap;
extern NiTPointerMap<unsigned int, NiPointer<DistantLODShaderProperty::CachedGeometry> > g_kCachedDistantLODGeometryMap;

// Frees the cached grass blocks at a cell coordinate.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C3AB0 XB1.2.1 0x826D5E08 PC1.2 0x007D24D0 PC1.1 0x00863330 PC1.0 0x00863200 XB1.0 ?.
void TallGrassShaderProperty::RemoveFromCell(SInt32 aiCellX, SInt32 aiCellY)
{
    NiTMapIterator position = g_kCachedGrassMap.GetFirstPos();
    TallGrassShaderProperty::CachedGrass* pgrass = 0;
    unsigned long key;
    if (g_kCachedGrassMap.GetCount() > 0 && position)
    {
        do
        {
            g_kCachedGrassMap.GetNext(position, key, pgrass);
            if (!pgrass)
                continue;
            NiTListItem<TallGrassGroup*>* pos = pgrass->pLowGrassGroupList.GetHeadPos();
            if (!pos)
                continue;
            do
            {
                NiTListItem<TallGrassGroup*>* pNode = pos;
                TallGrassGroup* pGroup = pgrass->pLowGrassGroupList.GetNext(pos);
                if (pGroup && aiCellX == pGroup->iCellCoord[0] && aiCellY == pGroup->iCellCoord[1])
                {
#ifdef VIBLIVION
                    // the render thread reads these groups; here, as short grass distances call this every update
                    RenderThreadTouch(RT_TOUCH_GRASS_WATER);
#endif
                    SInt32* plChunks = (SInt32*)pGroup->plTerrainChunkSeed;   // a UInt32 array (TallGrassGroup)
                    SInt32 iCount = pGroup->iInstanceCount;
                    for (SInt32 i = 0; i < iCount; i++)
                    {
                        long lChunk = plChunks[i];
                        NiTList<long>* pChunks = &pgrass->kTerrainChunkList;
                        NiTListItem<long>* pFound = pChunks->FindPos(lChunk);
                        if (pFound)
                            pChunks->RemovePos(pFound);
                    }
                    pgrass->pLowGrassGroupList.RemovePos(pNode);
                    delete pGroup;
                    g_uiGrassGeometryCount--;
                }
            } while (pos);
        } while (position);
    }
}

// Copy of a display setting string.

// Windowed mode size. Names unknown.

// Whether the renderer supports an antialiasing sample count.
// GLOBAL PC1.2.1 0x00B42154 XB1.2.1 ? PC1.2 0x00BA3554 PC1.1 0x00B007B0 PC1.0 0x00AE6AF8 XB1.0 ?. Name src: inferred
extern rhi::Instance* g_pkD3D9;
// Maps a Gamebryo pixel format to a D3DFORMAT.

// Applies the water resolution settings and drops the height and normal map targets.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00499EF0 XB1.2.1 ? PC1.2 0x00499D70 PC1.1 0x00492B40 PC1.0 0x00492E80 XB1.0 ?.
void TESWaterSystem::ToggleWaterResolution()
{
    WaterShaderHeightMap::bUseWaterHiRes = TESWaterSystem::bUseWaterHiRes.uValue.b;
    if (WaterShaderHeightMap::bUseWaterHiRes)
    {
        WaterShaderHeightMap::iGridResolution = 0x100;
        WaterShaderHeightMap::iLog2GridResolution = 8;
    }
    else
    {
        WaterShaderHeightMap::iGridResolution = 0x80;
        WaterShaderHeightMap::iLog2GridResolution = 7;
    }
    float fInv = 1.0f / WaterShaderHeightMap::iGridResolution;
    WaterShaderHeightMap::fInvResolution.r = fInv;
    WaterShaderHeightMap::fInvResolution.g = fInv;
    WaterShaderHeightMap::fInvResolution.b = fInv;
    WaterShaderHeightMap::fInvResolution.a = fInv;
    if (g_pkWaterShaderHeightMap)
    {
        g_pkWaterShaderHeightMap->FreeUpTextureMemory();
        g_pkWaterShaderHeightMap->InitializeUtilityBuffers();
    }
    if (spWaterHeightMapTexture)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spWaterHeightMapTexture);
    if (spWaterNormalMapTexture)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spWaterNormalMapTexture);
    spWaterHeightMapTexture = 0;
    spWaterNormalMapTexture = 0;
}

// FUNCTION PC1.2.1 0x00587C60 XB1.2.1 ? PC1.2 0x00587C30 PC1.1 0x0057B0F0 PC1.0 0x0057B2D0 XB1.0 ?.
VideoMenu::~VideoMenu()
{
}

#ifdef VIBLIVION
extern SettingT<INISettingCollection> bShowFPS;
extern SettingT<INISettingCollection> iMaxFPS;
extern SettingT<INISettingCollection> iSceneScale;
extern SettingT<INISettingCollection> iMaxAnisotropy;
extern SettingT<INISettingCollection> uGridDistantCount;
extern SettingT<INISettingCollection> uGridDistantTreeRange;
extern SettingT<INISettingCollection> iMinGrassSize;
extern SettingT<INISettingCollection> bAdaptiveResolution;
#ifdef __SWITCH__
extern SettingT<INISettingCollection> bFSR;   // CopyShader.cpp
extern SettingT<INISettingCollection> iFSRQuality;
#endif
extern SettingT<INISettingCollection> iUIScale;
extern SettingT<GameSettingCollection> sNormal;

// Port rows: tile ids 49 + 3 * row (left arrow, right arrow, rect), value text in user10 + row.
enum PortRow
{
    ROW_WINDOW, ROW_VSYNC, ROW_FPS, ROW_SCALE, ROW_FOV, ROW_ANISO, ROW_LODRANGE, ROW_GRASS, ROW_SHADOWMAP, ROW_ADAPTIVE,
    ROW_UISCALE, ROW_SHOW_FPS, ROW_FSR, ROW_COUNT
};
static const SInt32 kiPortFirstID = 49;
static const SInt32 kiRetailRows = 27;
struct PortRowInfo
{
    const char* pName;
    const char* pLabel;
    bool bDesktopOnly;
    bool bSwitchOnly;
};
static const PortRowInfo kaPortRows[ROW_COUNT] = {
    {"window", "Window Mode", true, false},
    {"vsync", "VSync", true, false},
    {"fps", "Frame Limit", false, false},
    {"scale", "Resolution Scale", false, false},
    {"fov", "Field of View", false, false},
    {"aniso", "Anisotropy", false, false},
    {"lodrange", "LOD Range", false, false},
    {"grassdensity", "Grass Density", false, false},   // "grass" is the retail grass distance row
    {"shadowmap", "Shadow Map", false, false},
    {"adaptive", "Adaptive Res.", false, false},
    {"uiscale", "UI Scale", false, false},
    {"showfps", "Show FPS", false, false},
    {"fsr", "FSR Upscaling", false, true},
};
static const UInt32 kauiFpsSteps[] = {0, 30, 40, 45, 60, 75, 90, 120, 144, 165, 240};
static const UInt32 kauiScaleSteps[] = {50, 55, 60, 65, 70, 75, 80, 85, 90, 95, 100};
static const UInt32 kauiUIScaleSteps[] = {75, 80, 85, 90, 95, 100, 105, 110, 115, 120, 125, 130, 135, 140, 145, 150};
static const UInt32 kauiFovSteps[] = {55, 60, 65, 70, 75, 80, 85, 90, 95, 100, 105, 110};
static const UInt32 kauiAnisoSteps[] = {0, 2, 4, 8, 16};
static const UInt32 kauiLODSteps[] = {5, 10, 15, 20, 25};
static const UInt32 kauiGrassSteps[] = {60, 80, 100, 140, 200};   // iMinGrassSize: smaller is denser
static const UInt32 kauiShadowSteps[] = {256, 512, 1024, 2048};

// Pending until Return, as the retail size and anti-aliasing: 0 windowed, 1 borderless fullscreen.
static SInt32 s_iWindowMode;

static bool PortRowShown(SInt32 aiRow)
{
#ifdef __SWITCH__
    return !kaPortRows[aiRow].bDesktopOnly;   // the console's output is the whole screen, synced to it
#else
    return !kaPortRows[aiRow].bSwitchOnly;
#endif
}

static SInt32 PortRowTrait(SInt32 aiRow)
{
    return Tile::eUser10 + aiRow;
}

// Next or previous step of a sorted list, stopping at the ends.
static UInt32 StepValue(const UInt32* apSteps, SInt32 aiCount, UInt32 auiValue, bool abUp)
{
    if (abUp)
    {
        for (SInt32 i = 0; i < aiCount; i++)
            if (apSteps[i] > auiValue)
                return apSteps[i];
        return apSteps[aiCount - 1];
    }
    for (SInt32 i = aiCount - 1; i >= 0; i--)
        if (apSteps[i] < auiValue)
            return apSteps[i];
    return apSteps[0];
}
#define STEP(steps, value, up) StepValue(steps, sizeof(steps) / sizeof(steps[0]), value, up)

// A port row in the anti-aliasing row's shape: label, highlight rect, arrows either side of the value text.
static std::string PortRowXML(const char* apName, SInt32 aiIndex, SInt32 aiLeft, const char* apLabel, SInt32 aiTrait,
    const std::string& akUp, const std::string& akDown)
{
    char ac[8192];
    int iLen = snprintf(ac, sizeof(ac),
        "<text name=\"video_%s_label\">"
        "<visible><copy src=\"me()\" trait=\"y\"/><gte>0</gte><and><copy src=\"me()\" trait=\"y\"/>"
        "<add src=\"me()\" trait=\"height\"/><lte src=\"parent()\" trait=\"height\"/></and><and><not>&xbox;</not></and></visible>"
        "<string>%s:</string><alpha>255</alpha>"
        "<red><copy src=\"VideoMenu\" trait=\"red\"/></red><green><copy src=\"VideoMenu\" trait=\"green\"/></green>"
        "<blue><copy src=\"VideoMenu\" trait=\"blue\"/></blue><x>0</x>"
        "<y><copy>%d</copy><sub src=\"video_vertical_scroll\" trait=\"user7\"/><mult src=\"VideoMenu\" trait=\"user2\"/></y>"
        "</text>"
        "<rect name=\"video_%s_rect\"><id>%d</id><target><copy src=\"video_%s_label\" trait=\"visible\"/></target>"
        "<depth>3</depth><alpha>0</alpha>"
        "<x><copy src=\"video_%s_floating\" trait=\"x\"/></x><y><copy src=\"video_%s_floating\" trait=\"y\"/></y>"
        "<width><copy src=\"video_%s_floating\" trait=\"width\"/></width>"
        "<height><copy src=\"video_%s_floating\" trait=\"height\"/></height>"
        "<xdefault>&false;</xdefault><xup>%s</xup><xdown>%s</xdown>"
        "<xleft><ref src=\"video_%s_left\" trait=\"clicked\"/></xleft><xright><ref src=\"video_%s_right\" trait=\"clicked\"/></xright>"
        "</rect>"
        "<image name=\"video_%s_floating\"><locus>&true;</locus><visible>&true;</visible>"
        "<alpha><copy>255</copy><onlyif><copy src=\"video_%s_rect\" trait=\"mouseover\"/><eq>1</eq>"
        "<or><copy src=\"video_%s_left\" trait=\"mouseover\"/><eq>1</eq></or>"
        "<or><copy src=\"video_%s_right\" trait=\"mouseover\"/><eq>1</eq></or></onlyif></alpha>"
        "<filename>Menus\\Dialog\\dialog_selection_full.dds</filename><width>512</width><height>64</height>"
        "<x><copy src=\"video_%s_left\" trait=\"x\"/><sub>10</sub></x>"
        "<y><copy src=\"video_%s_left\" trait=\"y\"/><add><copy src=\"video_%s_left\" trait=\"height\"/>"
        "<sub src=\"me()\" trait=\"height\"/><div>2</div></add></y>"
        "<image name=\"video_%s_floating_end\"><depth>2</depth><filename>Menus\\Dialog\\dialog_selection_cut.dds</filename>"
        "<alpha><copy src=\"parent()\" trait=\"alpha\"/></alpha><width>104</width><height>64</height>"
        "<x><copy src=\"parent()\" trait=\"width\"/><add>8</add><sub src=\"me()\" trait=\"width\"/></x><y>0</y></image>"
        "</image>"
        "<image name=\"video_%s_left\"><id>%d</id><target>&true;</target>"
        "<visible><copy src=\"video_%s_label\" trait=\"visible\"/></visible>"
        "<filename>\\Menus\\Shared\\shared_arrow_left.dds</filename><width>121</width><height>36</height><depth>5</depth>"
        "<x>288</x><y><copy src=\"video_%s_text\" trait=\"y\"/><add><copy src=\"video_%s_text\" trait=\"height\"/>"
        "<sub src=\"me()\" trait=\"height\"/><div>2</div></add></y><clicksound>3</clicksound></image>"
        "<text name=\"video_%s_text\"><visible><copy src=\"video_%s_label\" trait=\"visible\"/></visible>"
        "<justify>&center;</justify><depth>1</depth><x><copy src=\"parent()\" trait=\"user0\"/></x>"
        "<y><copy src=\"video_%s_label\" trait=\"y\"/></y><string><copy src=\"VideoMenu\" trait=\"user%d\"/></string></text>"
        "<image name=\"video_%s_right\"><id>%d</id><target>&true;</target>"
        "<visible><copy src=\"video_%s_label\" trait=\"visible\"/></visible>"
        "<filename>\\Menus\\Shared\\shared_arrow_right.dds</filename><width>121</width><height>36</height><depth>5</depth>"
        "<x><copy src=\"video_%s_text\" trait=\"x\"/><add><copy src=\"video_%s_text\" trait=\"x\"/>"
        "<sub src=\"video_%s_left\" trait=\"x\"/></add><sub src=\"me()\" trait=\"width\"/></x>"
        "<y><copy src=\"video_%s_left\" trait=\"y\"/></y><clicksound>3</clicksound></image>",
        apName, apLabel, aiIndex,
        apName, aiLeft + 2, apName, apName, apName, apName, apName, akUp.c_str(), akDown.c_str(), apName, apName,
        apName, apName, apName, apName, apName, apName, apName, apName,
        apName, aiLeft, apName, apName, apName,
        apName, apName, apName, aiTrait - Tile::eUser0,
        apName, aiLeft + 1, apName, apName, apName, apName, apName);
    return iLen > 0 && iLen < (int)sizeof(ac) ? std::string(ac) : std::string();
}

// The list in order of importance, retail and port rows mixed: a retail row by its label (video_<key>_label) and
// focus tile, a port row by its PortRow.
struct VideoRow
{
    const char* pKey;
    const char* pFocus;
    SInt32 iPort;
};
static const VideoRow kaVideoRows[] = {
    {"resolution", "video_resolution_rect", -1},
    {0, 0, ROW_SCALE},
    {0, 0, ROW_UISCALE},
    {0, 0, ROW_WINDOW},
    {0, 0, ROW_VSYNC},
    {0, 0, ROW_FPS},
    {0, 0, ROW_SHOW_FPS},
    {0, 0, ROW_ADAPTIVE},
    {0, 0, ROW_FSR},
    {"antialias", "video_antialias_rect", -1},
    {"hdr", "video_hdr_button", -1},
    {"bloom", "video_bloom_button", -1},
    {"gamma", "video_gamma_slider_marker", -1},
    {0, 0, ROW_FOV},
    {"viewdist", "video_viewdist_slider_marker", -1},
    {"LOD", "video_LOD_button", -1},
    {"distbuild", "video_distbuild_button", -1},
    {"disttrees", "video_disttrees_button", -1},
    {0, 0, ROW_LODRANGE},
    {"texsize", "video_texsize_button", -1},
    {0, 0, ROW_ANISO},
    {"tree_lod", "video_tree_lod_slider_marker", -1},
    {"actor_lod", "video_actor_lod_slider_marker", -1},
    {"item_lod", "video_item_lod_slider_marker", -1},
    {"object_lod", "video_object_lod_slider_marker", -1},
    {"grass", "video_grass_slider_marker", -1},
    {0, 0, ROW_GRASS},
    {"intshad", "video_intshad_slider_marker", -1},
    {"extshad", "video_extshad_slider_marker", -1},
    {"self_shadows", "video_self_shadows_button", -1},
    {"grass_shadows", "video_grass_shadows_button", -1},
    {"canopy", "video_canopy_button", -1},
    {"shadow_filter", "video_shadow_filter_button", -1},
    {0, 0, ROW_SHADOWMAP},
    {"speclight", "video_speclight_slider_marker", -1},
    {"water_detail", "video_water_detail_button", -1},
    {"water_reflections", "video_water_reflections_button", -1},
    {"water_displacement", "video_water_displacement_button", -1},
    {"window_reflections", "video_window_reflections_button", -1},
    {"blood", "video_blood_button", -1},
};
static const SInt32 kiVideoRows = sizeof(kaVideoRows) / sizeof(kaVideoRows[0]);

static bool VideoRowShown(const VideoRow& akRow)
{
#ifdef __SWITCH__
    if (akRow.pKey && !strcmp(akRow.pKey, "resolution"))
        return false;   // the size follows the dock state
#endif
    return akRow.iPort < 0 || PortRowShown(akRow.iPort);
}

static std::string FocusRef(const VideoRow& akRow)
{
    std::string kName = akRow.pFocus ? std::string(akRow.pFocus)
                                     : std::string("video_") + kaPortRows[akRow.iPort].pName + "_rect";
    return "<ref src=\"" + kName + "\" trait=\"mouseover\"/>";
}

// Replaces a pad-navigation trait (<xup>, <xdown>) of a named tile; false when the tile or trait is missing.
static bool SetNavTrait(std::string& akText, const char* apTile, const char* apTrait, const std::string& akRef)
{
    size_t uiName = akText.find(std::string("name=\"") + apTile + "\"");
    if (uiName == std::string::npos)
        return false;
    size_t uiNext = akText.find(" name=\"", uiName + 6);
    std::string kOpen = std::string("<") + apTrait + ">", kClose = std::string("</") + apTrait + ">";
    size_t uiOpen = akText.find(kOpen, uiName);
    size_t uiClose = uiOpen == std::string::npos ? uiOpen : akText.find(kClose, uiOpen);
    if (uiClose == std::string::npos || (uiNext != std::string::npos && uiClose > uiNext))
        return false;
    akText.replace(uiOpen + kOpen.size(), uiClose - uiOpen - kOpen.size(), " " + akRef + " ");
    return true;
}

Tile* VideoMenu::ReadWithPortRows(Tile* apRoot)
{
    static const char kacPath[] = "Data\\Menus\\Options\\video_menu.xml";
    BSFile* pFile = FileFinder::GetBSFile(kacPath, NiFile::READ_ONLY, 0x2800, 4);
    if (!pFile || !*pFile)
    {
        if (pFile)
            delete pFile;
        return 0;
    }
    UInt32 uiSize = pFile->GetSize();
    std::string kText(uiSize, '\0');
    unsigned int uiRead = 1;
    pFile->BinaryRead(&kText[0], uiSize, &uiRead, 1);
    delete pFile;
    kText.resize(strlen(kText.c_str()));
    // The retail shape: 27 rows counted in the menu's user0; a file that already has port rows is left alone.
    static const char kacCount[] = "<copy>27</copy>";
    size_t uiUser0 = kText.find("<user0>"), uiUser0End = kText.find("</user0>");
    size_t uiCount = uiUser0 == std::string::npos ? uiUser0 : kText.find(kacCount, uiUser0);
    if (uiCount == std::string::npos || uiUser0End == std::string::npos || uiCount > uiUser0End
        || kText.find("name=\"video_resolution_footnote\"") == std::string::npos
        || kText.find("name=\"video_scale_") != std::string::npos)
        return 0;
    // New list positions: each retail label's index marker is rewritten, hidden rows go off the list.
    SInt32 aiIndex[kiVideoRows];
    SInt32 iShown = 0;
    for (SInt32 i = 0; i < kiVideoRows; i++)
        aiIndex[i] = VideoRowShown(kaVideoRows[i]) ? iShown++ : -100;
    static const char kacMarker[] = "<!-- Index on list goes here";
    SInt32 iRetailFound = 0;
    for (size_t uiPos = kText.find(kacMarker); uiPos != std::string::npos; uiPos = kText.find(kacMarker, uiPos + 1))
    {
        size_t uiCopy = kText.rfind("<copy>", uiPos);
        size_t uiEnd = uiCopy == std::string::npos ? uiCopy : kText.find("</copy>", uiCopy);
        size_t uiLabel = kText.rfind("<text name=\"video_", uiPos);
        if (uiEnd == std::string::npos || uiEnd > uiPos || uiLabel == std::string::npos)
            continue;
        std::string kNumber = kText.substr(uiCopy + 6, uiEnd - uiCopy - 6);
        char* pEnd = 0;
        strtol(kNumber.c_str(), &pEnd, 10);
        if (pEnd == kNumber.c_str())
            continue;   // "??": a row the retail file comments out
        size_t uiKey = uiLabel + strlen("<text name=\"video_");
        size_t uiKeyEnd = kText.find("_label\"", uiKey);
        if (uiKeyEnd == std::string::npos || uiKeyEnd > uiCopy)
            continue;
        std::string kKey = kText.substr(uiKey, uiKeyEnd - uiKey);
        for (SInt32 i = 0; i < kiVideoRows; i++)
            if (kaVideoRows[i].pKey && kKey == kaVideoRows[i].pKey)
            {
                char acIndex[16];
                snprintf(acIndex, sizeof(acIndex), " %d ", (int)aiIndex[i]);
                kText.replace(uiCopy + 6, uiEnd - uiCopy - 6, acIndex);
                uiPos += strlen(acIndex) - (uiEnd - uiCopy - 6);   // the marker moved with the new number
                iRetailFound++;
                break;
            }
    }
    if (iRetailFound != kiRetailRows)
        return 0;   // not the retail rows: load the file as it is
    // Pad navigation follows the list; the first row is reached from the scroll arrow, the last leads to it.
    SInt32 aiShown[kiVideoRows];
    SInt32 n = 0;
    for (SInt32 i = 0; i < kiVideoRows; i++)
        if (aiIndex[i] >= 0)
            aiShown[n++] = i;
    std::string kRows;
    bool bNav = true;
    for (SInt32 k = 0; k < n; k++)
    {
        const VideoRow& kRow = kaVideoRows[aiShown[k]];
        std::string kUp = k ? FocusRef(kaVideoRows[aiShown[k - 1]]) : std::string("<ref src=\"vertical_scroll_top\" trait=\"clicked\"/>");
        std::string kDown = k + 1 < n ? FocusRef(kaVideoRows[aiShown[k + 1]])
                                      : std::string("<ref src=\"vertical_scroll_bottom\" trait=\"clicked\"/>");
        if (kRow.iPort >= 0)
        {
            std::string kXML = PortRowXML(kaPortRows[kRow.iPort].pName, k, kiPortFirstID + 3 * kRow.iPort,
                kaPortRows[kRow.iPort].pLabel, PortRowTrait(kRow.iPort), kUp, kDown);
            bNav &= !kXML.empty();
            kRows += kXML;
        }
        else
            bNav &= SetNavTrait(kText, kRow.pFocus, "xup", kUp) && SetNavTrait(kText, kRow.pFocus, "xdown", kDown);
    }
    bNav &= SetNavTrait(kText, "video_defaults_button", "xup", FocusRef(kaVideoRows[aiShown[n - 1]]));
    bNav &= SetNavTrait(kText, "video_return_button", "xup", FocusRef(kaVideoRows[aiShown[n - 1]]));
    if (!bNav)
        return 0;   // not the retail tiles: load the file as it is
#ifdef __SWITCH__
    // The first row takes the default focus the resolution row had.
    size_t uiRect = kText.find("name=\"video_resolution_rect\"");
    size_t uiDefault = uiRect == std::string::npos ? uiRect : kText.find("<xdefault>&true;</xdefault>", uiRect);
    if (uiDefault != std::string::npos && uiDefault - uiRect < 1024)
        kText.replace(uiDefault, strlen("<xdefault>&true;</xdefault>"), "<xdefault>&false;</xdefault>");
#endif
    // The rows go at the end of the list's rect, which closes just before the footnote.
    size_t uiMainEnd = kText.rfind("</rect>", kText.find("name=\"video_resolution_footnote\""));
    kText.insert(uiMainEnd, kRows);
    char acCount[32];
    snprintf(acCount, sizeof(acCount), "<copy>%d</copy>", (int)n);
    uiCount = kText.find(kacCount, kText.find("<user0>"));
    kText.replace(uiCount, strlen(kacCount), acCount);
    XMLStorage* pCompressed = Menu::CompressAndStoreXML(kacPath, kText.c_str());
    if (!pCompressed)
        return 0;
    Tile* pTile = apRoot->ReadXMLText(kacPath, pCompressed->pXMLData);
    delete pCompressed;
    return pTile;
}

void VideoMenu::SetPortRowText()
{
    char ac[32];
    for (SInt32 i = 0; i < ROW_COUNT; i++)
    {
        const char* pText = ac;
        switch (i)
        {
        case ROW_WINDOW:
            pText = s_iWindowMode ? kacBorderless : kacWindowed;
            break;
        case ROW_VSYNC:
            pText = Renderer::iPresentInterval.uValue.u ? sOnButtonText.uValue.str : sOffButtonText.uValue.str;
            break;
        case ROW_SHOW_FPS:
            pText = bShowFPS.uValue.b ? sOnButtonText.uValue.str : sOffButtonText.uValue.str;
            break;
        case ROW_FPS:
            snprintf(ac, sizeof(ac), "%u", iMaxFPS.uValue.u);
            if (!iMaxFPS.uValue.u)
                pText = sOff.uValue.str;
            break;
        case ROW_SCALE:
            snprintf(ac, sizeof(ac), "%d%%", FpsUnlock::ClampSceneScale(iSceneScale.uValue.i));
            break;
        case ROW_ADAPTIVE:
            pText = bAdaptiveResolution.uValue.b ? sOnButtonText.uValue.str : sOffButtonText.uValue.str;
            break;
#ifdef __SWITCH__
        case ROW_FSR:
            pText = !bFSR.uValue.b ? sOffButtonText.uValue.str : iFSRQuality.uValue.i >= 1 ? kacQuality : kacFast;
            break;
#endif
        case ROW_FOV:
            snprintf(ac, sizeof(ac), "%.0f", SceneGraph::fDefaultFOV.uValue.f);
            break;
        case ROW_ANISO:
            snprintf(ac, sizeof(ac), "%dx", iMaxAnisotropy.uValue.i);
            if (iMaxAnisotropy.uValue.i <= 1)
                pText = sOff.uValue.str;
            break;
        case ROW_LODRANGE:
            snprintf(ac, sizeof(ac), "%u", uGridDistantCount.uValue.u);
            break;
        case ROW_GRASS:
        {
            SInt32 iMin = iMinGrassSize.uValue.i;
            pText = iMin >= 200 ? sLow.uValue.str : iMin >= 140 ? sMedium.uValue.str : iMin >= 100 ? sNormal.uValue.str
                    : iMin >= 80 ? sHigh.uValue.str : kacUltra;
            break;
        }
        case ROW_SHADOWMAP:
            snprintf(ac, sizeof(ac), "%u", Renderer::iShadowMapResolution.uValue.u);
            break;
        case ROW_UISCALE:
            snprintf(ac, sizeof(ac), "%d%%", (int)(InterfaceManager::QUIScale() * 100.0f + 0.5f));
            break;
        default:
            continue;
        }
        pMenu->Set(PortRowTrait(i), pText);
    }
}

bool VideoMenu::DoPortClick(SInt32 aiID)
{
    SInt32 iRow = (aiID - kiPortFirstID) / 3;
    if (aiID < kiPortFirstID || iRow >= ROW_COUNT)
        return false;
    bool bUp = (aiID - kiPortFirstID) % 3 != 0;   // the right arrow, or the rect (A on the pad)
    switch (iRow)
    {
    case ROW_WINDOW:
        s_iWindowMode = !s_iWindowMode;   // the row is not on the Switch list
        break;
    case ROW_VSYNC:
        // Live: the swapchain is recreated at the next Present.
        Renderer::iPresentInterval.uValue.u = Renderer::iPresentInterval.uValue.u ? 0 : 1;
        rhi::SetVSync(Renderer::iPresentInterval.uValue.u ? 1 : 0);
        break;
    case ROW_SHOW_FPS:
        bShowFPS.uValue.b = !bShowFPS.uValue.b;
        break;
    case ROW_FPS:
        iMaxFPS.uValue.u = STEP(kauiFpsSteps, iMaxFPS.uValue.u, bUp);
        break;
    case ROW_SCALE:
    {
        // Live from the next frame; adaptive resolution stays at or below it.
        SInt32 iOld = FpsUnlock::ClampSceneScale(iSceneScale.uValue.i);
        iSceneScale.uValue.i = (SInt32)STEP(kauiScaleSteps, (UInt32)iOld, bUp);
        if (iSceneScale.uValue.i != iOld)
            FpsUnlock::FreeSceneTarget(iOld);
        break;
    }
    case ROW_ADAPTIVE:
        bAdaptiveResolution.uValue.b = !bAdaptiveResolution.uValue.b;
        break;
#ifdef __SWITCH__
    case ROW_FSR:
    {
        // Off, Fast, Quality; CopyShader reads them each frame.
        SInt32 iState = !bFSR.uValue.b ? 0 : iFSRQuality.uValue.i >= 1 ? 2 : 1;
        iState = (iState + (bUp ? 1 : 2)) % 3;
        bFSR.uValue.b = iState != 0;
        if (iState)
            iFSRQuality.uValue.i = iState - 1;
        break;
    }
#endif
    case ROW_FOV:
        SceneGraph::fDefaultFOV.uValue.f = (float)STEP(kauiFovSteps, (UInt32)(SceneGraph::fDefaultFOV.uValue.f + 0.5f), bUp);
        break;
    case ROW_ANISO:
        iMaxAnisotropy.uValue.i = (SInt32)STEP(kauiAnisoSteps, iMaxAnisotropy.uValue.i > 1 ? iMaxAnisotropy.uValue.i : 0, bUp);
        rhi::SetAnisotropy(iMaxAnisotropy.uValue.i);
        break;
    case ROW_LODRANGE:
        // Trees reach 3/5 of the grid, the retail 25/15 ratio.
        uGridDistantCount.uValue.u = STEP(kauiLODSteps, uGridDistantCount.uValue.u, bUp);
        uGridDistantTreeRange.uValue.u = uGridDistantCount.uValue.u * 3 / 5;
        break;
    case ROW_GRASS:
        iMinGrassSize.uValue.i = (SInt32)STEP(kauiGrassSteps, (UInt32)iMinGrassSize.uValue.i, !bUp);
        break;
    case ROW_SHADOWMAP:
        Renderer::iShadowMapResolution.uValue.u = STEP(kauiShadowSteps, Renderer::iShadowMapResolution.uValue.u, bUp);
        break;
    case ROW_UISCALE:
    {
        // Live: the canvas shrinks or grows at once; past the size the largest menus fit, the scale holds.
        float fBefore = InterfaceManager::QUIScale();
        UInt32 uiCur = (UInt32)(fBefore * 100.0f + 0.5f);
        iUIScale.uValue.i = (SInt32)STEP(kauiUIScaleSteps, uiCur, bUp);
        if (InterfaceManager::QUIScale() == fBefore)
            iUIScale.uValue.i = (SInt32)uiCur;
        if (InterfaceManager* pInterface = InterfaceManager::Instance(false, false))
            pInterface->UpdateScreenShape(0, 0);
        break;
    }
    default:
        return false;
    }
    SetPortRowText();
    return true;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005DF160 XB1.2.1 0x82364100 PC1.2 0x005DEF50 PC1.1 0x005D0BA0 PC1.0 0x005D0D20 XB1.0 ?.
void VideoMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
#ifdef XENON
    // The Xbox menu only has the gamma slider, Done (1) and Defaults (4).
    SInt32 index = (aiID >= 1 && aiID <= 7) ? aiID - 1 : 7;
    switch (index)
    {
    case 0:
        if (fOpenGamma != Renderer::fGamma.uValue.f)
            XGamerProfile::Instance()->bSettingsChanged = true;
        Close();
        OptionsMenu::Show();
        break;
    case 3:
        Renderer::SetGamma(1.0f);
        Renderer::UpdateGamma();
        UpdateGammaSlider();
        break;
    }
#else
#ifdef VIBLIVION
    if (aiID > NUM_TILES && DoPortClick(aiID))
        return;
#endif
    bool on;
    switch (aiID)
    {
    case 1:
    {
        UInt32* size = &xResolutions.Get(pCurrentRes).uiWidth;
#ifdef VIBLIVION
        // Applied live after this frame (Renderer::ApplyDisplaySettings): no restart message.
        Renderer::bFullScreen.uValue.b = s_iWindowMode != 0;
        Renderer::bApplyDisplay = true;
#else
        if (size[0] != Renderer::iScreenWidth || size[1] != Renderer::iScreenHeight)
            Interface::CreateMessageMenu(sVideoChange.uValue.str, 0, 1, sOk.uValue.str, 0);
#endif
#if defined(VIBLIVION) && defined(__SWITCH__)
        (void)size;   // the size follows the dock state
#elif defined(VIBLIVION)
        // Native follows the window; a size keeps iSize (the window's size when windowed).
        bNativeResolution.uValue.b = !size[0];
        if (size[0])
            Renderer::SetNewResolution(size[0], size[1]);
#else
        Renderer::SetNewResolution(size[0], size[1]);
#endif
#ifdef VIBLIVION
        Renderer::iTexMipMapSkip.uValue.i = eCurrentTextureSize;   // Main::ApplyVideoSettings reloads the textures
#else
        Renderer::iTexMipMapSkip.uValue.i = g_iTexMipMapSkip = eCurrentTextureSize;
#endif
        BSShaderManager::uiObjectTypeShadowMask = (Renderer::QDoActorShadows() ? 8 : 0) | (Renderer::QDoStaticAndArchShadows() ? 2 : 0);
        Renderer::bDrawShadows.uValue.b = BSShaderManager::uiObjectTypeShadowMask != 0;
        if (Renderer::QDoCanopyShadowPass())
        {
            tes->GetGridCellA()->RecreateCanopyShadowMaskTexture();
            BSShaderManager::iEnabledPasses |= 0x20;
        }
        else
        {
            SetGlobalCanopyShadowMaskTexture(0);
            tes->GetGridCellA()->ClearCanopyShadowMaskTexture();
            BSShaderManager::iEnabledPasses &= ~0x20;
        }
        NiBSLODNode::fLODMultTrees.uValue.f = (*fTreeLODMax.GetFloatPtr() - *fTreeLODMin.GetFloatPtr()) * (pTiles[0xB]->GetFloat(Tile::eUser7) / 100.0) + *fTreeLODMin.GetFloatPtr();
        BSTreeManager::ResetTreeLODLimits();
        NiBSLODNode::fLODFadeOutMultActors.uValue.f = (*fActorLODMax.GetFloatPtr() - *fActorLODMin.GetFloatPtr()) * (pTiles[0xD]->GetFloat(Tile::eUser7) / 100.0) + *fActorLODMin.GetFloatPtr();
        NiBSLODNode::fLODFadeOutMultItems.uValue.f = (*fItemLODMax.GetFloatPtr() - *fItemLODMin.GetFloatPtr()) * (pTiles[0xF]->GetFloat(Tile::eUser7) / 100.0) + *fItemLODMin.GetFloatPtr();
        NiBSLODNode::fLODFadeOutMultObjects.uValue.f = (*fObjectLODMax.GetFloatPtr() - *fObjectLODMin.GetFloatPtr()) * (pTiles[0x11]->GetFloat(Tile::eUser7) / 100.0) + *fObjectLODMin.GetFloatPtr();
        fGrassEndDistance.uValue.f = pTiles[0x15]->GetFloat(Tile::eUser7) / 100.0 * 7600.0 + 400.0;
        if (*fGrassEndDistance.GetFloatPtr() <= 400.5)
        {
            fGrassStartFadeDistance.uValue.f = fGrassEndDistance.uValue.f = 0.0f;
            TallGrassShaderProperty::RemoveAllGrass();
        }
        else
        {
            fGrassStartFadeDistance.uValue.f = *fGrassEndDistance.GetFloatPtr() - 1000.0;
            if (*fGrassStartFadeDistance.GetFloatPtr() < 0.0f)
                fGrassStartFadeDistance.uValue.f = 0.0f;
        }
        if (InterfaceManager::Instance(false, false)->GetEnterStack(0) != 0x414)
            pPlayer->UpdateCamera(1);
        Renderer::iActorShadowCountExt.uValue.i = (SInt32)pTiles[0x21]->GetFloat(Tile::eUser7);
        Renderer::iActorShadowCountInt.uValue.i = (SInt32)pTiles[0x1F]->GetFloat(Tile::eUser7);
        Renderer::SetSpecularStart((*fSpecularStartMax.GetFloatPtr() - *fSpecularStartMin.GetFloatPtr()) * (pTiles[0x23]->GetFloat(Tile::eUser7) / 100.0) + *fSpecularStartMin.GetFloatPtr());
        SceneGraph::fNoLODFarDistancePct.uValue.f = pTiles[0x1B]->GetFloat(Tile::eUser7) / 100.0 + 0.0;
        float fLifetime = eCurrentBloodDecalLevel == VideoMenu::BD_OFF ? 0.0f : 10.0f;
        TESObjectCELL::fDecalLifetime.uValue.f = fLifetime;
        Renderer::bDecalsOnSkinnedGeometry.uValue.b = this->eCurrentBloodDecalLevel == VideoMenu::BD_HIGH;
        if (eCurrentShadowFilterLevel == VideoMenu::BD_HIGH)
        {
            Renderer::iShadowFilter.uValue.i = 2;
            SetShadowFilter(2);
        }
        else if (this->eCurrentShadowFilterLevel == VideoMenu::BD_LOW)
        {
            Renderer::iShadowFilter.uValue.i = 1;
            SetShadowFilter(1);
        }
        else
        {
            Renderer::iShadowFilter.uValue.i = 0;
            SetShadowFilter(0);
        }
        TESWaterSystem::bUseWaterHiRes.uValue.b = eCurrentWaterDetailLevel == VideoMenu::WD_HIGH;
        tes->GetWaterSystem()->ToggleWaterResolution();
        Renderer::bDynamicWindowReflections.uValue.b = BSShaderManager::bDynamicWindowReflections;
        SetMultiSamples(eCurrentAntiAliasingLevel);
        Close();
        OptionsMenu::Show();
        return;
    }
    case 8:
    case 26:
    {
        if (GetIndex(aiID) == eResolutionLeft)
        {
            pCurrentRes = xResolutions.GetNextPos(pCurrentRes);
            if (!pCurrentRes)
                pCurrentRes = xResolutions.GetHeadPos();
        }
        else
        {
            pCurrentRes = xResolutions.GetPrevPos(pCurrentRes);
            if (!pCurrentRes)
                pCurrentRes = xResolutions.GetTailPos();
        }
        SetResolutionText();
        UInt32* size = &xResolutions.Get(pCurrentRes).uiWidth;
        this->pMenu->Set(Tile::eUser3, (float)((size[1] * 4 < size[0] * 3) + 1));
        return;
    }
    case 45:
    case 46:
#ifndef VIBLIVION // HDR and anti-aliasing together (Renderer::Init)
        if (!this->eCurrentAntiAliasingLevel && Renderer::GetHighDynamicRange())
        {
            bValidate = 0;
            DoClick(0x26, pTiles[0x25]);
            this->bValidate = 1;
            if (!(VideoMenu::ucMessageFlags & 0x40))
            {
                BSStringT<char> message;
                message.SPrintF("%s %s %s %s.", sHDR.uValue.str, sNotSupported.uValue.str, sAntiAliasing.uValue.str, sTurnedOn.uValue.str);
                Interface::CreateMessageMenu(message.m_data, (void (*)())ShowRestartMessage, 0, sOk.uValue.str, 0);
                VideoMenu::ucMessageFlags |= 0x40;
                VideoMenu::iMsgNum = 4;
            }
        }
#endif
        if (GetIndex(aiID) == eAntiAliasingLeft)
        {
            do
            {
                this->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)(this->eCurrentAntiAliasingLevel - 1);
                if (this->eCurrentAntiAliasingLevel < 0)
                    this->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)16;
                else if (this->eCurrentAntiAliasingLevel == 1)
                {
                    this->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)0;
                    break;
                }
                else if (this->eCurrentAntiAliasingLevel == 0)
                    break;
            } while (!IsMultiSampleTypeSupported(this->eCurrentAntiAliasingLevel));
        }
        else
        {
            do
            {
                this->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)(this->eCurrentAntiAliasingLevel + 1);
                if (this->eCurrentAntiAliasingLevel > 16)
                {
                    this->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)0;
                    break;
                }
                if (this->eCurrentAntiAliasingLevel == 1)
                    this->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)2;
                else if (this->eCurrentAntiAliasingLevel == 0)
                    break;
            } while (!IsMultiSampleTypeSupported(this->eCurrentAntiAliasingLevel));
        }
        SetAntiAliasingText();
#ifndef VIBLIVION // the port resets the device on Return
        if (VideoMenu::iMsgNum == -1 && !(VideoMenu::ucMessageFlags & 0x10))
        {
            Interface::CreateMessageMenu(sMustRestart.uValue.str, 0, 0, sOk.uValue.str, 0);
            VideoMenu::ucMessageFlags |= 0x10;
        }
#endif
        return;
    case 9:
        bDisplayLODLandINI.uValue.b = BSShaderManager::bDisplayLODLand = !BSShaderManager::bDisplayLODLand;
        on = bDisplayLODLandINI;
        ValidateLOD(on);
        break;
    case 10:
        Renderer::bActorSelfShadowing.uValue.b = !Renderer::bActorSelfShadowing.uValue.b;
        on = Renderer::bActorSelfShadowing;
        break;
    case 21:
        Renderer::bShadowsOnGrass.uValue.b = !Renderer::bShadowsOnGrass.uValue.b;
        on = Renderer::bShadowsOnGrass;
        break;
    case 11:
        on = !Renderer::QDoCanopyShadowPass();
        Renderer::SetDoCanopyShadowPass(on);
        break;
    case 38:
#ifndef VIBLIVION // HDR, bloom and anti-aliasing combine freely
        if (this->bValidate && !Renderer::GetHighDynamicRange())
        {
            if (this->eCurrentAntiAliasingLevel)
            {
                this->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)0;
                SetAntiAliasingText();
                if (!(VideoMenu::ucMessageFlags & 0x20))
                {
                    BSStringT<char> message;
                    message.SPrintF("%s %s %s %s.", sAntiAliasing.uValue.str, sNotSupported.uValue.str, sHDR.uValue.str, sTurnedOn.uValue.str);
                    Interface::CreateMessageMenu(message.m_data, (void (*)())ShowRestartMessage, 0, sOk.uValue.str, 0);
                    VideoMenu::ucMessageFlags |= 0x20;
                    VideoMenu::iMsgNum = 0;
                }
            }
            if (Renderer::GetUseBlurShader())
            {
                this->bValidate = 0;
                DoClick(0x2F, pTiles[0x2E]);
                this->bValidate = 1;
                if (VideoMenu::iMsgNum == -1 && !(VideoMenu::ucMessageFlags & 0x100))
                {
                    BSStringT<char> message;
                    message.SPrintF("%s %s %s %s.", sBloom.uValue.str, sNotSupported.uValue.str, sHDR.uValue.str, sTurnedOn.uValue.str);
                    Interface::CreateMessageMenu(message.m_data, (void (*)())ShowRestartMessage, 0, sOk.uValue.str, 0);
                    VideoMenu::ucMessageFlags |= 0x100;
                    VideoMenu::iMsgNum = 0;
                }
            }
        }
#endif
        on = !Renderer::GetHighDynamicRange();
        Renderer::bHighDynamicRange.uValue.b = on;
#ifndef VIBLIVION // the port swaps the shaders on Return
        if (VideoMenu::iMsgNum == -1 && this->bValidate && !(VideoMenu::ucMessageFlags & MF_DIST_BUILD))
        {
            Interface::CreateMessageMenu(sMustRestart.uValue.str, 0, 0, sOk.uValue.str, 0);
            VideoMenu::ucMessageFlags |= MF_DIST_BUILD;
        }
#endif
        break;
    case 40:
        TESWaterSystem::bUseWaterReflections.uValue.b = !TESWaterSystem::bUseWaterReflections.uValue.b;
        on = TESWaterSystem::bUseWaterReflections;
        break;
    case 20:
        do
        {
            this->eCurrentTextureSize = (TextureSize)(this->eCurrentTextureSize + 1);
            if (this->eCurrentTextureSize > VideoMenu::TS_NUM_SIZES)
            {
                this->eCurrentTextureSize = VideoMenu::TS_LARGE;
                break;
            }
        } while (this->eCurrentTextureSize >= VideoMenu::TS_NUM_SIZES);
        SetTextureSize();
#ifndef VIBLIVION // the port reloads the textures on Return
        if (!(VideoMenu::ucMessageFlags & MF_ONOFF4))
        {
            Interface::CreateMessageMenu(sMustRestart.uValue.str, 0, 0, sOk.uValue.str, 0);
            VideoMenu::ucMessageFlags |= MF_ONOFF4;
        }
#endif
        return;
    case 43:
        do
        {
            this->eCurrentBloodDecalLevel = (BloodDecalLevel)(this->eCurrentBloodDecalLevel + 1);
            if (this->eCurrentBloodDecalLevel > 3)
            {
                this->eCurrentBloodDecalLevel = VideoMenu::BD_OFF;
                SetBloodDecals();
                return;
            }
        } while (this->eCurrentBloodDecalLevel >= VideoMenu::BD_COUNT);
        SetBloodDecals();
        return;
    case 48:
        do
        {
            this->eCurrentShadowFilterLevel = (BloodDecalLevel)(this->eCurrentShadowFilterLevel + 1);
            if (this->eCurrentShadowFilterLevel > 3)
            {
                this->eCurrentShadowFilterLevel = VideoMenu::BD_OFF;
                SetShadowFiltering();
                return;
            }
        } while (this->eCurrentShadowFilterLevel >= VideoMenu::BD_COUNT);
        SetShadowFiltering();
        return;
    case 39:
        do
        {
            this->eCurrentWaterDetailLevel = (WaterDetailLevel)(this->eCurrentWaterDetailLevel + 1);
            if (this->eCurrentWaterDetailLevel > 2)
            {
                this->eCurrentWaterDetailLevel = VideoMenu::WD_LOW;
                SetWaterDetail();
                return;
            }
        } while (this->eCurrentWaterDetailLevel >= VideoMenu::WD_COUNT);
        SetWaterDetail();
        return;
    case 30:
        bDisplayLODBuildings.uValue.b = !bDisplayLODBuildings.uValue.b;
        on = bDisplayLODBuildings;
#ifndef VIBLIVION // the port reloads the distant LOD on Return
        if (!(VideoMenu::ucMessageFlags & MF_DIST_TREE))
        {
            Interface::CreateMessageMenu(sMustRestart.uValue.str, 0, 0, sOk.uValue.str, 0);
            VideoMenu::ucMessageFlags |= MF_DIST_TREE;
        }
#endif
        break;
    case 31:
        bDisplayLODTrees.uValue.b = !bDisplayLODTrees.uValue.b;
        on = bDisplayLODTrees;
#ifndef VIBLIVION // the port reloads the distant LOD on Return
        if (!(VideoMenu::ucMessageFlags & MF_ANTIALIASING))
        {
            Interface::CreateMessageMenu(sMustRestart.uValue.str, 0, 0, sOk.uValue.str, 0);
            VideoMenu::ucMessageFlags |= MF_ANTIALIASING;
        }
#endif
        break;
    case 41:
        TESWaterSystem::bUseWaterDisplacements.uValue.b = !TESWaterSystem::bUseWaterDisplacements.uValue.b;
        on = TESWaterSystem::bUseWaterDisplacements;
        break;
    case 42:
        on = !BSShaderManager::bDynamicWindowReflections;
        BSShaderManager::bDynamicWindowReflections = on;
        break;
    case 47:
#ifndef VIBLIVION // bloom runs after the HDR tone map
        if (!Renderer::GetUseBlurShader() && Renderer::GetHighDynamicRange())
        {
            this->bValidate = 0;
            DoClick(0x26, pTiles[0x25]);
            this->bValidate = 1;
            if (!(VideoMenu::ucMessageFlags & 0x80))
            {
                BSStringT<char> message;
                message.SPrintF("%s %s %s %s.", sHDR.uValue.str, sNotSupported.uValue.str, sBloom.uValue.str, sTurnedOn.uValue.str);
                Interface::CreateMessageMenu(message.m_data, (void (*)())ShowRestartMessage, 0, sOk.uValue.str, 0);
                VideoMenu::ucMessageFlags |= 0x80;
                VideoMenu::iMsgNum = 9;
            }
        }
#endif
        on = !Renderer::GetUseBlurShader();
        Renderer::bUseBlurShader.uValue.b = on;
#ifndef VIBLIVION // live on Return
        if (VideoMenu::iMsgNum == -1 && !(VideoMenu::ucMessageFlags & 0x200))
        {
            Interface::CreateMessageMenu(sMustRestart.uValue.str, 0, 0, sOk.uValue.str, 0);
            VideoMenu::ucMessageFlags |= 0x200;
        }
#endif
        break;
    case 4:
    {
        if (pTiles[8]->GetFloat(Tile::eTarget) == 2.0f)
        {
            BSShaderManager::bDisplayLODLand = 1;
            bDisplayLODLandINI.uValue.b = 1;
            SetOnOffText(pTiles[8], bDisplayLODLandINI);
        }
        this->eCurrentTextureSize = VideoMenu::TS_LARGE;
        NiBSLODNode::fLODMultTrees.uValue.f = *fTreeLODDefault.GetFloatPtr();
        NiBSLODNode::fLODFadeOutMultActors.uValue.f = *fActorLODDefault.GetFloatPtr();
        NiBSLODNode::fLODFadeOutMultItems.uValue.f = *fItemLODDefault.GetFloatPtr();
        NiBSLODNode::fLODFadeOutMultObjects.uValue.f = *fObjectLODDefault.GetFloatPtr();
        Renderer::bActorSelfShadowing.uValue.b = 0;
        Renderer::bShadowsOnGrass.uValue.b = 0;
        fGrassEndDistance.uValue.f = 3000.0f;
        Renderer::SetDoCanopyShadowPass(1);
        Renderer::bHighDynamicRange.uValue.b = (UInt8)CanUseHDR() != 0;
        TESWaterSystem::bUseWaterReflections.uValue.b = 1;
        bDisplayLODBuildings.uValue.b = 1;
        bDisplayLODTrees.uValue.b = 1;
        TESWaterSystem::bUseWaterDisplacements.uValue.b = 1;
        BSShaderManager::bDynamicWindowReflections = 1;
        Renderer::bUseBlurShader.uValue.b = (UInt8)CanUseHDR() == 0;
        SetRendererGamma(1.0f);
        Renderer::UpdateGamma();
        if (pTiles[9])
            pTiles[9]->Set(Tile::eString, sOffButtonText.uValue.str);
        if (pTiles[0x14])
            pTiles[0x14]->Set(Tile::eString, sOffButtonText.uValue.str);
        if (pTiles[0xA])
            pTiles[0xA]->Set(Tile::eString, sOnButtonText.uValue.str);
        SetOnOffText(pTiles[0x25], Renderer::GetHighDynamicRange());
        if (pTiles[0x27])
            pTiles[0x27]->Set(Tile::eString, sOnButtonText.uValue.str);
        if (pTiles[0x1D])
            pTiles[0x1D]->Set(Tile::eString, sOnButtonText.uValue.str);
        if (pTiles[0x1E])
            pTiles[0x1E]->Set(Tile::eString, sOnButtonText.uValue.str);
        if (pTiles[0x28])
            pTiles[0x28]->Set(Tile::eString, sOnButtonText.uValue.str);
        if (pTiles[0x29])
            pTiles[0x29]->Set(Tile::eString, sOnButtonText.uValue.str);
        SetOnOffText(pTiles[0x2E], Renderer::GetUseBlurShader());
        VideoRes kRes;
#ifdef VIBLIVION
        // Native size, vsync on, no frame limit.
        kRes.uiWidth = 0;   // native
        kRes.uiHeight = 0;
        Renderer::iPresentInterval.uValue.u = 1;
        rhi::SetVSync(1);
        bShowFPS.uValue.b = false;
        iMaxFPS.uValue.u = 0;
        SceneGraph::fDefaultFOV.uValue.f = 75.0f;
        iMaxAnisotropy.uValue.i = 0;
        rhi::SetAnisotropy(0);
#ifndef __SWITCH__ // the Switch keeps its preset's scale and LOD
        iSceneScale.uValue.i = 100;
        uGridDistantCount.uValue.u = 25;
        uGridDistantTreeRange.uValue.u = 15;
        iMinGrassSize.uValue.i = 80;
        Renderer::iShadowMapResolution.uValue.u = 1024;
#endif
        SetPortRowText();
#else
        kRes.uiWidth = 640;
        kRes.uiHeight = 480;
#endif
        pCurrentRes = xResolutions.FindPos(kRes);
        if (!pCurrentRes)
            pCurrentRes = xResolutions.GetHeadPos();
        SetResolutionText();
        Renderer::iActorShadowCountExt.uValue.i = 2;
        Renderer::iActorShadowCountInt.uValue.i = 4;
        Renderer::SetSpecularStart(500.0f);
        SceneGraph::fNoLODFarDistancePct.uValue.f = 1.0f;
        this->eCurrentBloodDecalLevel = VideoMenu::BD_HIGH;
        this->eCurrentShadowFilterLevel = VideoMenu::BD_OFF;
        this->eCurrentWaterDetailLevel = VideoMenu::WD_LOW;
        this->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)0;
        SetAntiAliasingText();
        SetSliderValues();
        return;
    }
    default:
        return;
    }
    if (apTarget)
        apTarget->Set(Tile::eString, on ? sOnButtonText.uValue.str : sOffButtonText.uValue.str);
#endif
}

#ifdef XENON
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82364558 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void VideoMenu::UpdateGammaSlider()
{
    pTiles[4]->Set(Tile::eUser5, -99999.0f);
    pTiles[4]->Set(Tile::eUser5, (Renderer::fGamma.uValue.f - fGammaMin.uValue.f) / (fGammaMax.uValue.f - fGammaMin.uValue.f) * 100.0f);
    pTiles[4]->Set(Tile::eUser5, 0.0f);
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DE2E0 XB1.2.1 ? PC1.2 0x005DE0D0 PC1.1 0x005CFAE0 PC1.0 0x005CFC60 XB1.0 ?.
void VideoMenu::SetSliderValues()
{
    SetTextureSize();
    SetBloodDecals();
    SetWaterDetail();
    SetShadowFiltering();
    pTiles[0xB]->Set(Tile::eUser5, -99999.0f);
    float fTileB = min(fTreeLODMax.uValue.f, max(fTreeLODMin.uValue.f, NiBSLODNode::fLODMultTrees.uValue.f));
    pTiles[0xB]->Set(Tile::eUser5, (fTileB - fTreeLODMin.uValue.f) / (fTreeLODMax.uValue.f - fTreeLODMin.uValue.f) * 100.0f);
    pTiles[0xB]->Set(Tile::eUser5, 0.0f);
    pTiles[0xD]->Set(Tile::eUser5, -99999.0f);
    float fTileD = min(fActorLODMax.uValue.f, max(fActorLODMin.uValue.f, NiBSLODNode::fLODFadeOutMultActors.uValue.f));
    pTiles[0xD]->Set(Tile::eUser5, (fTileD - fActorLODMin.uValue.f) / (fActorLODMax.uValue.f - fActorLODMin.uValue.f) * 100.0f);
    pTiles[0xD]->Set(Tile::eUser5, 0.0f);
    pTiles[0xF]->Set(Tile::eUser5, -99999.0f);
    float fTileF = min(fItemLODMax.uValue.f, max(fItemLODMin.uValue.f, NiBSLODNode::fLODFadeOutMultItems.uValue.f));
    pTiles[0xF]->Set(Tile::eUser5, (fTileF - fItemLODMin.uValue.f) / (fItemLODMax.uValue.f - fItemLODMin.uValue.f) * 100.0f);
    pTiles[0xF]->Set(Tile::eUser5, 0.0f);
    pTiles[0x11]->Set(Tile::eUser5, -99999.0f);
    float fTile11 = min(fObjectLODMax.uValue.f, max(fObjectLODMin.uValue.f, NiBSLODNode::fLODFadeOutMultObjects.uValue.f));
    pTiles[0x11]->Set(Tile::eUser5, (fTile11 - fObjectLODMin.uValue.f) / (fObjectLODMax.uValue.f - fObjectLODMin.uValue.f) * 100.0f);
    pTiles[0x11]->Set(Tile::eUser5, 0.0f);
    pTiles[0x15]->Set(Tile::eUser5, -99999.0f);
    float grass = min(8000.0f, max(400.0f, fGrassEndDistance.uValue.f));
    pTiles[0x15]->Set(Tile::eUser5, (grass - 400.0f) / 7600.0f * 100.0f);
    pTiles[0x15]->Set(Tile::eUser5, 0.0f);
    pTiles[0x1F]->Set(Tile::eUser5, -99999.0f);
    pTiles[0x1F]->Set(Tile::eUser5, (float)Renderer::iActorShadowCountInt.uValue.i);
    pTiles[0x1F]->Set(Tile::eUser5, 0.0f);
    pTiles[0x21]->Set(Tile::eUser5, -99999.0f);
    pTiles[0x21]->Set(Tile::eUser5, (float)Renderer::iActorShadowCountExt.uValue.i);
    pTiles[0x21]->Set(Tile::eUser5, 0.0f);
    pTiles[0x23]->Set(Tile::eUser5, -99999.0f);
    float fTile23 = min(fSpecularStartMax.uValue.f, max(fSpecularStartMin.uValue.f, BSShaderManager::fSpecularLODStartFade));
    pTiles[0x23]->Set(Tile::eUser5, (fTile23 - fSpecularStartMin.uValue.f) / (fSpecularStartMax.uValue.f - fSpecularStartMin.uValue.f) * 100.0f);
    pTiles[0x23]->Set(Tile::eUser5, 0.0f);
    pTiles[0x1B]->Set(Tile::eUser5, -99999.0f);
    pTiles[0x1B]->Set(Tile::eUser5, (SceneGraph::fNoLODFarDistancePct.uValue.f - 0.0f) * 100.0f);
    pTiles[0x1B]->Set(Tile::eUser5, 0.0f);
    pTiles[4]->Set(Tile::eUser5, -99999.0f);
    pTiles[4]->Set(Tile::eUser5, (Renderer::GetGamma() - fGammaMin.uValue.f) / (fGammaMax.uValue.f - fGammaMin.uValue.f) * 100.0f);
    pTiles[4]->Set(Tile::eUser5, 0.0f);
}

// FUNCTION PC1.2.1 0x00587480 XB1.2.1 ? PC1.2 0x00587450 PC1.1 0x0057AC30 PC1.0 0x0057AE00 XB1.0 ?.
// Name src: Gamebryo 2.0.
// FUNCTION PC1.2.1 0x005DDCE0 XB1.2.1 ? PC1.2 0x005DDAD0 PC1.1 0x005D0200 PC1.0 0x005D0380 XB1.0 ?.
// FUNCTION PC1.2.1 0x00587470 XB1.2.1 ? PC1.2 0x00587440 PC1.1 0x0057AC20 PC1.0 0x0057ADF0 XB1.0 ?.
template class NiTListBase<DFALL<VideoMenu::VideoRes>,VideoMenu::VideoRes>;

// Name src: Gamebryo 2.0.
// FUNCTION PC1.2.1 0x005DEA80 XB1.2.1 ? PC1.2 0x005DE870 PC1.1 0x005D04E0 PC1.0 0x005D0660 XB1.0 ?.
// FUNCTION PC1.2.1 0x00587BB0 XB1.2.1 ? PC1.2 0x00587B80 PC1.1 0x0057B030 PC1.0 0x0057B210 XB1.0 ?.
// FUNCTION PC1.2.1 0x00587B00 XB1.2.1 ? PC1.2 0x00587AD0 PC1.1 0x0057AF50 PC1.0 0x0057B000 XB1.0 ?.
// FUNCTION PC1.2.1 0x00587940 XB1.2.1 ? PC1.2 0x00587910 PC1.1 0x0057ADD0 PC1.0 0x0057AFB0 XB1.0 ?.
template class NiTPointerListBase<DFALL<VideoMenu::VideoRes>,VideoMenu::VideoRes>;

// FUNCTION PC1.2.1 0x007C4B10 XB1.2.1 ? PC1.2 0x007D3530 PC1.1 0x00864680 PC1.0 0x008643D0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00863130 PC1.0 0x00863000 XB1.0 ?.
template class NiTPointerMap<unsigned long,TallGrassShaderProperty::CachedGrass *>;

// FUNCTION PC1.2.1 0x007C3550 XB1.2.1 ? PC1.2 0x007D1F70 PC1.1 0x008616C0 PC1.0 0x00861EC0 XB1.0 ?.

// INIT PC1.2.1 0x009FCE80 XB1.2.1 ? PC1.2 0x009FCBA0 PC1.1 0x009CEEE0 PC1.0 0x009BF130 XB1.0 ?.
// DEST PC1.2.1 0x00A25260 XB1.2.1 ? PC1.2 0x00A24F80 PC1.1 0x009F9C00 PC1.0 0x009E8580 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B748 XB1.2.1 ? PC1.2 0x00B3B748 PC1.1 0x00AFD238 PC1.0 0x00AE3C38 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sNormal("sNormal", "Normal");

// Whether warnings are shown.
// Shuts down the renderer subsystems.

// GLOBAL PC1.2.1 0x00B1487C XB1.2.1 ? PC1.2 0x00B1487C PC1.1 0x00AFD2AC PC1.0 0x00AE3CAC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iActorShadowIntMin;
// GLOBAL PC1.2.1 0x00B14884 XB1.2.1 ? PC1.2 0x00B14884 PC1.1 0x00AFD278 PC1.0 0x00AE3C78 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iActorShadowIntMax;
// GLOBAL PC1.2.1 0x00B1486C XB1.2.1 ? PC1.2 0x00B1486C PC1.1 0x00AFD28C PC1.0 0x00AE3C8C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iActorShadowExtMin;
// GLOBAL PC1.2.1 0x00B14874 XB1.2.1 ? PC1.2 0x00B14874 PC1.1 0x00AFD2C4 PC1.0 0x00AE3CC4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iActorShadowExtMax;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool VideoMenu::IsWellFormedMenu()
{
#ifdef XENON
    for (SInt32 i = 0; i < 7; i++)
#else
    for (SInt32 i = 0; i < 0x30; i++)
#endif
    {
        if (!pTiles[i])
            return false;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DEB80 XB1.2.1 0x82363A90 PC1.2 0x005DE970 PC1.1 0x005D05D0 PC1.0 0x005D0750 XB1.0 ?.
bool VideoMenu::Create()
{
#ifdef XENON
    // Xbox: gamma page only, plus the title update's version number from update:ersion.txt.
    Menu* pOld = (Menu*)Tile::GetMenuByClass(Interface::eVideoMenu);
    if (pOld)
        delete pOld;
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    float fDepth = Tile::GetMaximumDepth();
    Tile* pTile = pManager->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\Options\\video_menu.xml");
    Menu* pBase = pTile->GetMenu();
    if (!pBase)
        return false;
    if (pBase->GetClass() == 0x3FA)
    {
        pBase->SetMenuTile(dynamic_cast<TileMenu*>(pTile));
        VideoMenu* pMenu = dynamic_cast<VideoMenu*>(pBase);
        if (!pMenu->IsWellFormedMenu())
            return false;
        if (pTile->GetFloat(Tile::eStackingType) == 6006.0f || pTile->GetFloat(Tile::eStackingType) == 102.0f)
            pTile->Set(Tile::eDepth, fDepth);
        fOpenGamma = Renderer::fGamma.uValue.f;
        if (!Renderer::bGammaSupport)
            pMenu->pTiles[4]->Set(Tile::eUser13, 1.0f);
        pMenu->UpdateGammaSlider();
        pMenu->pTiles[1]->Set(Tile::eUser5, -99999.0f);
        pMenu->pTiles[1]->Set(Tile::eUser5, 0.0f);
        Tile* pAnchor = pMenu->pTiles[6]->GetParent();
        SInt32 iX = (SInt32)pAnchor->GetFloat(Tile::eX);
        SInt32 iY = (SInt32)(pAnchor->GetFloat(Tile::eY) + pAnchor->GetFloat(Tile::eUser1));
        TileText* pVersion = new TileText(0);
        pVersion->Init(pTile, "version_number", 0);
        pVersion->Set(Tile::eX, (float)(iX + 15));
        pVersion->Set(Tile::eY, (float)(iY - 40));
        pVersion->Set(Tile::eDepth, 22.0f);
        pVersion->Set(Tile::eFont, 3.0f);
        char acVersion[0x104];
        BSFile* pFile = new BSFile("update:\\version.txt", NiFile::READ_ONLY, 0x2800, false, 0);
        if (pFile && pFile->Exists() && pFile->Open(false, false))
        {
            pFile->GetLine(acVersion, sizeof(acVersion), '\r');
            pVersion->Set(Tile::eString, acVersion);
        }
        else
            pVersion->Set(Tile::eString, "1.0");
        pBase->PrepForVisibility(0);
        return true;
    }
    if (pBase->GetMenuTile())
        delete pBase;
    return false;
#else
    Menu* pOld = (Menu*)Tile::GetMenuByClass(Interface::eVideoMenu);
    if (pOld)
        delete pOld;
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    float fDepth = Tile::GetMaximumDepth();
#ifdef VIBLIVION
    // Port rows; a menu of another shape (a mod's) loads as it is, without them.
    Tile* pTile = ReadWithPortRows(pManager->GetMenusRoot());
    if (!pTile)
        pTile = pManager->GetMenusRoot()->ReadFile("Data\\Menus\\Options\\video_menu.xml");
#else
    Tile* pTile = pManager->GetMenusRoot()->ReadFile("Data\\Menus\\Options\\video_menu.xml");
#endif
    Menu* pBase = pTile->GetMenu();
    if (!pBase)
        return false;
    if (pBase->GetClass() == 0x3FA)
    {
        pBase->SetMenuTile(dynamic_cast<TileMenu*>(pTile));
        VideoMenu* pMenu = dynamic_cast<VideoMenu*>(pBase);
        if (!pMenu->IsWellFormedMenu())
        {
            Warning("Video Menu Creation Failed... Are your menu and art resources up to date?");
            return false;
        }
        if (pTile->GetFloat(Tile::eStackingType) == 6006.0f || pTile->GetFloat(Tile::eStackingType) == 102.0f)
            pTile->Set(Tile::eDepth, fDepth);
        pMenu->bValidate = 1;
        if (!Renderer::bDrawShadows.uValue.b)
        {
            Renderer::bDoStaticAndArchShadows.uValue.b = 0;
            Renderer::bDoActorShadows.uValue.b = 0;
        }
        pMenu->SetOnOffText(pMenu->pTiles[8], BSShaderManager::bDisplayLODLand);
        pMenu->SetOnOffText(pMenu->pTiles[9], Renderer::bActorSelfShadowing.uValue.b);
        pMenu->SetOnOffText(pMenu->pTiles[0x14], Renderer::bShadowsOnGrass.uValue.b);
        pMenu->SetOnOffText(pMenu->pTiles[0xA], Renderer::QDoCanopyShadowPass());
        pMenu->SetOnOffText(pMenu->pTiles[0x25], Renderer::GetHighDynamicRange());
        pMenu->SetOnOffText(pMenu->pTiles[0x27], TESWaterSystem::bUseWaterReflections.uValue.b);
        pMenu->SetOnOffText(pMenu->pTiles[0x1D], bDisplayLODBuildings.uValue.b);
        pMenu->SetOnOffText(pMenu->pTiles[0x1E], bDisplayLODTrees.uValue.b);
        pMenu->SetOnOffText(pMenu->pTiles[0x28], TESWaterSystem::bUseWaterDisplacements.uValue.b);
        pMenu->SetOnOffText(pMenu->pTiles[0x29], BSShaderManager::bDynamicWindowReflections);
        pMenu->SetOnOffText(pMenu->pTiles[0x2E], Renderer::GetUseBlurShader());
        pMenu->ValidateLOD(BSShaderManager::bDisplayLODLand);
        pMenu->eCurrentTextureSize = (VideoMenu::TextureSize)g_iTexMipMapSkip;
        if (TESObjectCELL::fDecalLifetime.uValue.f > 0.0f)
            pMenu->eCurrentBloodDecalLevel = (VideoMenu::BloodDecalLevel)((Renderer::bDecalsOnSkinnedGeometry.uValue.b != 0) + 1);
        else
            pMenu->eCurrentBloodDecalLevel = VideoMenu::BD_OFF;
        if (BSShaderManager::eShaderLevel < 5)
        {
            pMenu->pTiles[0x2F]->Set(Tile::eUser1, 1.0f);
            pMenu->eCurrentShadowFilterLevel = VideoMenu::BD_OFF;
        }
        else if (Renderer::GetShadowFilter() == 2)
            pMenu->eCurrentShadowFilterLevel = VideoMenu::BD_HIGH;
        else
            pMenu->eCurrentShadowFilterLevel = (VideoMenu::BloodDecalLevel)(Renderer::GetShadowFilter() == 1);
        pMenu->eCurrentWaterDetailLevel = (VideoMenu::WaterDetailLevel)(TESWaterSystem::bUseWaterHiRes.uValue.b != 0);
        pMenu->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)(Renderer::iMultiSamples.uValue.i > 1 ? Renderer::iMultiSamples.uValue.i : 0);
        if (!IsMultiSampleTypeSupported(pMenu->eCurrentAntiAliasingLevel))
            pMenu->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)0;
        pMenu->SetAntiAliasingText();
#ifdef VIBLIVION
        s_iWindowMode = Renderer::QFullScreen() ? 1 : 0;
        pMenu->SetPortRowText();
        Main::SnapshotVideoSettings();
#endif
#ifndef XENON // Xenon has a fixed output mode: no adapter mode list
        UInt32 uiModes = g_pkD3D9->GetAdapterModeCount(Renderer::iAdapter.uValue.u, D3DFMT_X8R8G8B8);
        for (UInt32 i = 0; i < uiModes; i++)
        {
            D3DDISPLAYMODE kMode;
            g_pkD3D9->EnumAdapterModes(Renderer::iAdapter.uValue.u, D3DFMT_X8R8G8B8, i, &kMode);
            VideoRes kRes;
            kRes.uiWidth = kMode.Width;
            kRes.uiHeight = kMode.Height;
            if (!pMenu->xResolutions.FindPos(kRes) && kRes.uiHeight * kRes.uiWidth >= 0x4B000)
                pMenu->xResolutions.AddHead(kRes);
        }
#endif
        VideoRes kScreen;
        kScreen.uiWidth = Renderer::iScreenWidth;
        kScreen.uiHeight = Renderer::iScreenHeight;
#if defined(VIBLIVION) && !defined(__SWITCH__)
        // Native first in the list, and the choice while it is on.
        VideoRes kNative;
        kNative.uiWidth = 0;
        kNative.uiHeight = 0;
        pMenu->xResolutions.AddHead(kNative);
        if (bNativeResolution.uValue.b)
            kScreen = kNative;
        else
        {
            kScreen.uiWidth = Renderer::iINIScreenWidth.uValue.u;
            kScreen.uiHeight = Renderer::iINIScreenHeight.uValue.u;
        }
#endif
        pMenu->pCurrentRes = pMenu->xResolutions.FindPos(kScreen);
#if defined(VIBLIVION) && !defined(__SWITCH__)
        // A size no mode has (a resized window) is listed as it is.
        if (!pMenu->pCurrentRes && kScreen.uiWidth >= 640 && kScreen.uiHeight >= 480)
        {
            pMenu->xResolutions.AddTail(kScreen);
            pMenu->pCurrentRes = pMenu->xResolutions.GetTailPos();
        }
#endif
        if (!pMenu->pCurrentRes)
            pMenu->pCurrentRes = pMenu->xResolutions.GetHeadPos();
        pMenu->SetResolutionText();
        pMenu->pTiles[0x1F]->Set(Tile::eUser1, (float)iActorShadowIntMin.uValue.i);
        pMenu->pTiles[0x1F]->Set(Tile::eUser2, (float)iActorShadowIntMax.uValue.i);
        pMenu->pTiles[0x1F]->Set(Tile::eUser3, 1.0f);
        pMenu->pTiles[0x1F]->Set(Tile::eUser4, (float)((iActorShadowIntMax.uValue.i - iActorShadowIntMin.uValue.i) / 4));
        pMenu->pTiles[0x21]->Set(Tile::eUser1, (float)iActorShadowExtMin.uValue.i);
        pMenu->pTiles[0x21]->Set(Tile::eUser2, (float)iActorShadowExtMax.uValue.i);
        pMenu->pTiles[0x21]->Set(Tile::eUser3, 1.0f);
        pMenu->pTiles[0x21]->Set(Tile::eUser4, (float)((iActorShadowExtMax.uValue.i - iActorShadowExtMin.uValue.i) / 4));
        if (!Renderer::bGammaSupport)
            pMenu->pTiles[4]->Set(Tile::eUser13, 1.0f);
        pMenu->SetSliderValues();
        pMenu->pTiles[1]->Set(Tile::eUser5, -99999.0f);
        pMenu->pTiles[1]->Set(Tile::eUser5, 0.0f);
        VideoMenu::bLODChangedStatus = 0;
        pMenu->bOriginalLODStatus = bDisplayLODLandINI.uValue.b;
        VideoMenu::ucMessageFlags = 0;
        if (!Renderer::QDoImageSpaceEffects() || !Renderer::bFloatBlend)
        {
            pMenu->pTiles[0x25]->Set(Tile::eUser1, 1.0f);
            if (pMenu->pTiles[0x25])
                pMenu->pTiles[0x25]->Set(Tile::eString, sOffButtonText.uValue.str);
        }
        if (BSShaderManager::eShaderLevel < 5)
        {
            pMenu->pTiles[0x14]->Set(Tile::eUser1, 1.0f);
            if (pMenu->pTiles[0x14])
                pMenu->pTiles[0x14]->Set(Tile::eString, sOffButtonText.uValue.str);
        }
        pBase->PrepForVisibility(0);
        return true;
    }
    if (pBase->GetMenuTile())
        delete pBase;
    return false;
#endif
}

// Stores a non-negative value in a global and flags it as changed. Names unknown.

extern float g_afLightSlotOutput[3][4];

// Releases the grass pools belonging to one id from every cache entry.

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SInt32 Renderer::GetShadowFilter()
{
    return iShadowFilter.uValue.i;
}
