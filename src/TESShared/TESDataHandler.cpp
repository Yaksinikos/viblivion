// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESDataHandler.cpp).
#include "Port/Platform.h"
#ifdef VIBLIVION
#include "Port/FindOverlay.h"
#endif
#include "BSShared/BSAssert.h"
#include "BSHavok/bhkBlendController.h"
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
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderManager.h"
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "BSShared/BSTPersistentList.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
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
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/zlib/zlib121/zlib.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#ifdef VIBLIVION
#include <vector>
#endif
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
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
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESAttributes.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#ifdef XENON
#include "Oblivion/Misc/XGamerProfile.h"
#endif
#include "TESShared/TESDescription.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESEyes.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFlora.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TESHair.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESKey.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESModelList.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectACTI.h"
#include "TESShared/TESObjectANIO.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESProduceForm.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESRaceForm.h"
#include "TESShared/TESReactionForm.h"
#include "TESShared/TESRoad.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESSoundFile.h"
#include "TESShared/TESSpellList.h"
#include "TESShared/TESSubSpace.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTexture.h"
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
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "BSHavok/bhkUtilFunctions.h"
#include "Oblivion/Misc/Main.h"
#include "TESShared/GlobalFunc.h"
#ifdef XENON
#include "Oblivion/Misc/XFileCache.h"
#include "TESShared/TESTerrainLODManager.h"
#endif

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DB690 XB1.2.1 ? PC1.2 0x009DB3B0 PC1.1 0x0099E470 PC1.0 0x0099B590 XB1.0 ?.
// DEST PC1.2.1 0x00A18090 XB1.2.1 ? PC1.2 0x00A17DB0 PC1.1 0x009EFF40 PC1.0 0x009DE8F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05554 XB1.2.1 ? PC1.2 0x00B05554 PC1.1 0x00AED7BC PC1.0 0x00AD773C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDisableDuplicateReferenceCheck("bDisableDuplicateReferenceCheck:General", true);
// INIT PC1.2.1 0x009DB6F0 XB1.2.1 ? PC1.2 0x009DB410 PC1.1 0x0099E490 PC1.0 0x0099B5B0 XB1.0 ?.
// DEST PC1.2.1 0x00A180C0 XB1.2.1 ? PC1.2 0x00A17DE0 PC1.1 0x009EFF50 PC1.0 0x009DE900 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0555C XB1.2.1 ? PC1.2 0x00B0555C PC1.1 0x00AED7D4 PC1.0 0x00AD7754 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sLocalMasterPath("sLocalMasterPath:General", "Data\\");
// INIT PC1.2.1 0x009DB750 XB1.2.1 ? PC1.2 0x009DB470 PC1.1 0x0099E4B0 PC1.0 0x0099B5D0 XB1.0 ?.
// DEST PC1.2.1 0x00A180F0 XB1.2.1 ? PC1.2 0x00A17E10 PC1.1 0x009EFF60 PC1.0 0x009DE910 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05564 XB1.2.1 ? PC1.2 0x00B05564 PC1.1 0x00AED7A4 PC1.0 0x00AD7724 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sLocalSavePath("sLocalSavePath:General", "Saves\\");
// INIT PC1.2.1 0x009DB7B0 XB1.2.1 ? PC1.2 0x009DB4D0 PC1.1 0x0099E4D0 PC1.0 0x0099B5F0 XB1.0 ?.
// DEST PC1.2.1 0x00A18120 XB1.2.1 ? PC1.2 0x00A17E40 PC1.1 0x009EFF70 PC1.0 0x009DE920 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0556C XB1.2.1 ? PC1.2 0x00B0556C PC1.1 0x00AED790 PC1.0 0x00AD7710 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bLoadTheMap("bCreate Maps Enable:General", false);
// INIT PC1.2.1 0x009DB810 XB1.2.1 ? PC1.2 0x009DB530 PC1.1 0x0099E4F0 PC1.0 0x0099B610 XB1.0 ?.
// DEST PC1.2.1 0x00A18150 XB1.2.1 ? PC1.2 0x00A17E70 PC1.1 0x009EFF80 PC1.0 0x009DE930 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05574 XB1.2.1 ? PC1.2 0x00B05574 PC1.1 0x00AED7F4 PC1.0 0x00AD7774 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sMasterMismatch("sMasterMismatchWarning:GeneralWarnings", "One of the files that \"%s\" is dependent on has changed since the last save.");
// INIT PC1.2.1 0x009DB870 XB1.2.1 ? PC1.2 0x009DB590 PC1.1 0x0099E510 PC1.0 0x0099B630 XB1.0 ?.
// DEST PC1.2.1 0x00A18180 XB1.2.1 ? PC1.2 0x00A17EA0 PC1.1 0x009EFF90 PC1.0 0x009DE940 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0557C XB1.2.1 ? PC1.2 0x00B0557C PC1.1 0x00AED800 PC1.0 0x00AD7780 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sGMMismatch("sGeneralMasterMismatchWarning:GeneralWarnings", "One or more plugins could not find the correct versions of the master files they depend on. Errors may occur during load or game play. Check the \"Warnings.txt\" file for more information.\015\n");
// INIT PC1.2.1 0x009DB8D0 XB1.2.1 ? PC1.2 0x009DB5F0 PC1.1 0x0099E530 PC1.0 0x0099B650 XB1.0 ?.
// DEST PC1.2.1 0x00A181B0 XB1.2.1 ? PC1.2 0x00A17ED0 PC1.1 0x009EFFA0 PC1.0 0x009DE950 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05584 XB1.2.1 ? PC1.2 0x00B05584 PC1.1 0x00AED818 PC1.0 0x00AD7798 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bFileSkipModelChecks("bFileSkipModelChecks:TestAllCells", false);
// INIT PC1.2.1 0x009DB930 XB1.2.1 ? PC1.2 0x009DB650 PC1.1 0x0099E550 PC1.0 0x0099B670 XB1.0 ?.
// DEST PC1.2.1 0x00A181E0 XB1.2.1 ? PC1.2 0x00A17F00 PC1.1 0x009EFFB0 PC1.0 0x009DE960 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0558C XB1.2.1 ? PC1.2 0x00B0558C PC1.1 0x00AED810 PC1.0 0x00AD7790 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bFileCheckModelCollision("bFileCheckModelCollision:TestAllCells", false);
// INIT PC1.2.1 0x009DB990 XB1.2.1 ? PC1.2 0x009DB6B0 PC1.1 0x0099E570 PC1.0 0x0099B690 XB1.0 ?.
// DEST PC1.2.1 0x00A18210 XB1.2.1 ? PC1.2 0x00A17F30 PC1.1 0x009EFFC0 PC1.0 0x009DE970 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05594 XB1.2.1 ? PC1.2 0x00B05594 PC1.1 0x00AED7CC PC1.0 0x00AD774C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bFileGoneMessage("bFileGoneMessage:TestAllCells", true);
// INIT PC1.2.1 0x009DB9F0 XB1.2.1 ? PC1.2 0x009DB710 PC1.1 0x0099E590 PC1.0 0x0099B6B0 XB1.0 ?.
// DEST PC1.2.1 0x00A18240 XB1.2.1 ? PC1.2 0x00A17F60 PC1.1 0x009EFFD0 PC1.0 0x009DE980 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0559C XB1.2.1 ? PC1.2 0x00B0559C PC1.1 0x00AED7EC PC1.0 0x00AD776C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bFileNeededMessage("bFileNeededMessage:TestAllCells", true);
// INIT PC1.2.1 0x009DBA50 XB1.2.1 ? PC1.2 0x009DB770 PC1.1 0x0099E5B0 PC1.0 0x0099B6D0 XB1.0 ?.
// DEST PC1.2.1 0x00A18270 XB1.2.1 ? PC1.2 0x00A17F90 PC1.1 0x009EFFE0 PC1.0 0x009DE990 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B055A4 XB1.2.1 ? PC1.2 0x00B055A4 PC1.1 0x00AED770 PC1.0 0x00AD76F0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bFileTestLoad("bFileTestLoad:TestAllCells", false);
// INIT PC1.2.1 0x009DBAB0 XB1.2.1 ? PC1.2 0x009DB7D0 PC1.1 0x0099E5D0 PC1.0 0x0099B6F0 XB1.0 ?.
// DEST PC1.2.1 0x00A182A0 XB1.2.1 ? PC1.2 0x00A17FC0 PC1.1 0x009EFFF0 PC1.0 0x009DE9A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B055AC XB1.2.1 ? PC1.2 0x00B055AC PC1.1 0x00AED7C4 PC1.0 0x00AD7744 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bFileSkipIconChecks("bFileSkipIconChecks:TestAllCells", false);
// INIT PC1.2.1 0x009DBB10 XB1.2.1 ? PC1.2 0x009DB830 PC1.1 0x0099E5F0 PC1.0 0x0099B710 XB1.0 ?.
// DEST PC1.2.1 0x00A182D0 XB1.2.1 ? PC1.2 0x00A17FF0 PC1.1 0x009F0000 PC1.0 0x009DE9B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B055B4 XB1.2.1 ? PC1.2 0x00B055B4 PC1.1 0x00AED784 PC1.0 0x00AD7704 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bFileShowIcons("bFileShowIcons:TestAllCells", true);
// INIT PC1.2.1 0x009DBB70 XB1.2.1 ? PC1.2 0x009DB890 PC1.1 0x0099E610 PC1.0 0x0099B730 XB1.0 ?.
// DEST PC1.2.1 0x00A18300 XB1.2.1 ? PC1.2 0x00A18020 PC1.1 0x009F0010 PC1.0 0x009DE9C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B055BC XB1.2.1 ? PC1.2 0x00B055BC PC1.1 0x00AED79C PC1.0 0x00AD771C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bFileShowTextures("bFileShowTextures:TestAllCells", true);
// INIT PC1.2.1 0x009DBBD0 XB1.2.1 ? PC1.2 0x009DB8F0 PC1.1 0x0099E630 PC1.0 0x0099B750 XB1.0 ?.
// DEST PC1.2.1 0x00A18330 XB1.2.1 ? PC1.2 0x00A18050 PC1.1 0x009F0020 PC1.0 0x009DE9D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B055C4 XB1.2.1 ? PC1.2 0x00B055C4 PC1.1 0x00AED820 PC1.0 0x00AD77A0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bKeepPlugin("bKeepPluginWhenMerging:General", false);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00447530 XB1.2.1 ? PC1.2 0x00447750 PC1.1 0x00443930 PC1.0 0x00443A50 XB1.0 ?.
void TESDataHandler::AddTopic(TESTopic* pNewTopic)
{
    if (pNewTopic)
        listTopics.AddHead(pNewTopic);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00446B40 XB1.2.1 ? PC1.2 0x00446DE0 PC1.1 0x00442F50 PC1.0 0x00443080 XB1.0 ?.
void TESDataHandler::RemoveIDFromDataHandler(UInt32 aiID)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0416
    // 1.0 - 1.2.0214 created ids still carry the save's compile index; 1.2.0416 moved them to 0xFF.
    if (aiID && (aiID >> 24) == iNumCompile && aiID < iNextID && aiID > 0x7FF)
        iNextID = aiID;
#else
    if (aiID && (aiID & 0xFF000000) == 0xFF000000 && aiID == iNextID - 1
        && (aiID & 0x00FFFFFF) > 0x7FF)
        iNextID = aiID;
#endif
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00446B90 XB1.2.1 ? PC1.2 0x00446E20 PC1.1 0x004430B0 PC1.0 0x004431E0 XB1.0 ?.
void TESDataHandler::EnumReferencesCloseToPoint(TESObjectCELL* apPoint1Cell, const NiPoint3& aPoint1, float afRadius1, const NiPoint3& aPoint2, float afRadius2,
                                  bool (*apfnEnumFunc)(TESObjectREFR*, intptr_t), intptr_t aiEnumData)
{
    if (!apPoint1Cell || !apfnEnumFunc)
        return;
    if (!apPoint1Cell->GetInterior())
    {
        TESWorldSpace* pWorld = apPoint1Cell->GetWorldSpace();
        if (pWorld)
            pWorld->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData);
    }
    else
        apPoint1Cell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00446C10 XB1.2.1 ? PC1.2 0x00446EA0 PC1.1 0x00443130 PC1.0 0x00443260 XB1.0 ?.
void TESDataHandler::ClearBarterContainer()
{
    if (pBarterContainer)
        pBarterContainer->ClearAllChangeItems();
}

// Cell whose child groups are being read.
// GLOBAL PC1.2.1 0x00B33A9C XB1.2.1 ? PC1.2 0x00B33A9C PC1.1 0x00AED738 PC1.0 0x00AD76B8 XB1.0 ?. Name src: OR PDB
TESObjectCELL* pLastLoadedCell;
// Worldspace whose child groups are being read.
// GLOBAL PC1.2.1 0x00B33AA0 XB1.2.1 ? PC1.2 0x00B33AA0 PC1.1 0x00AED73C PC1.0 0x00AD76BC XB1.0 ?. Name src: OR PDB
TESWorldSpace* pLastLoadedWorld;
// Topic info whose child groups are being read.
// GLOBAL PC1.2.1 0x00B33AA4 XB1.2.1 ? PC1.2 0x00B33AA4 PC1.1 0x00AED740 PC1.0 0x00AD76C0 XB1.0 ?. Name src: OR PDB
TESTopicInfo* pLastLoadedInfo;

// Base form of the containers that take dropped items.
// GLOBAL PC1.2.1 0x00B33AA8 XB1.2.1 0x82AF1260 PC1.2 0x00B33AA8 PC1.1 0x00AED744 PC1.0 0x00AD76C4 XB1.0 ?. Name src: OR PDB
TESForm* pDefLootBag;
// GLOBAL PC1.2.1 0x00B33AD8 XB1.2.1 ? PC1.2 0x00B33AD8 PC1.1 0x00AED844 PC1.0 0x00AD77C4 XB1.0 ?. Name src: inferred
UInt32 g_uiReconstructCount;
// Records loaded so far.
// GLOBAL PC1.2.1 0x00B33A94 XB1.2.1 ? PC1.2 0x00B33A94 PC1.1 0x00AED730 PC1.0 0x00AD76B0 XB1.0 ?. Name src: OR PDB
UInt32 iFormsLoaded;
// Records to load.
// GLOBAL PC1.2.1 0x00B33A90 XB1.2.1 ? PC1.2 0x00B33A90 PC1.1 0x00AED72C PC1.0 0x00AD76AC XB1.0 ?. Name src: OR PDB
UInt32 iTotalForms;

// GLOBAL PC1.2.1 0x00B05574 XB1.2.1 ? PC1.2 0x00B05574 PC1.1 0x00AED7F4 PC1.0 0x00AD7774 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> sMasterMismatch;
// GLOBAL PC1.2.1 0x00B0557C XB1.2.1 ? PC1.2 0x00B0557C PC1.1 0x00AED800 PC1.0 0x00AD7780 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> sGMMismatch;

void (Error)(const char* format, ...);

// FUNCTION PC1.2.1 0x00446D80 XB1.2.1 0x82164220 PC1.2 0x00446FA0 PC1.1 0x00443300 PC1.0 0x00443410 XB1.0 ?.
TESDataHandler::TESDataHandler()
    : arrayInteriorCells(0, 1)
{
    iNextID = 0x800;
    iNumCompile = 0;
    pActiveFile = 0;
    bMasterSave = 0;
    bSaveLoadGame = 0;
    SetSaveLoad(false);
    bAutoSaving = 0;
    bExportingPlugin = 0;
    bClearingData = false;
    bHasDesiredFiles = 1;
    memset(pFileIndex, 0, sizeof(pFileIndex));
#ifdef VIBLIVION
    pLoadOrder = NULL;
#endif
    pObjectList = new TESObjectList(1);
    pRegionList = new TESRegionList(true);
    pBarterContainer = 0;
    arrayInteriorCells.SetGrowBy(100);
    SInt32 code = 0x3D;
    for (UInt32 i = 0; i < 21; i++)
    {
#if OBLIVION_VERSION < OBLIVION_1_1_425  // 1.1 change: the skill form-ID assert was removed.
        if (code >= 0x5A)
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESDataHandler.cpp", 234);
        else
#else
        if (code < 0x5A)
#endif
            skill[i].SetFormID(code, true);
        skill[i].GetData()->eIndex = (ActorValue::Index)(code - 0x31);
        code++;
    }
    pRegionDataManager = new TESRegionDataManager();
    pIdleManager = new TESIdleManager();
    bCheckingModels = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044D950 XB1.2.1 0x821656A0 PC1.2 0x0044DB30 PC1.1 0x00448B50 PC1.0 0x00448CB0 XB1.0 ?.
bool TESDataHandler::AddFormToDataHandler(TESForm* pNew)
{
    if (!pNew)
        return false;
    switch (pNew->GetFormType())
    {
    case REGN_ID:
        pRegionList->AddHead((TESRegion*)pNew);
        break;
    case FACT_ID:
        listFactions.AddHead((TESFaction*)pNew);
        break;
    case CLAS_ID:
        listClasses.AddHead((TESClass*)pNew);
        break;
    case HAIR_ID:
        listHair.AddHead((TESHair*)pNew);
        break;
    case EYES_ID:
        listEyes.AddHead((TESEyes*)pNew);
        break;
    case RACE_ID:
        listRaces.AddHead((TESRace*)pNew);
        break;
    case QUST_ID:
        listQuests.AddHead((TESQuest*)pNew);
        break;
    case SOUN_ID:
        listSounds.AddHead((TESSound*)pNew);
        break;
    case LTEX_ID:
        listLandTexts.AddHead((TESLandTexture*)pNew);
        break;
    case SCPT_ID:
        listScripts.AddHead((Script*)pNew);
        break;
    case BSGN_ID:
        listBirthSigns.AddHead((BirthSign*)pNew);
        break;
    case CLMT_ID:
        listClimates.AddHead((TESClimate*)pNew);
        break;
    case WTHR_ID:
        listWeather.AddHead((TESWeather*)pNew);
        break;
    case WRLD_ID:
        listWorldSpaces.AddHead((TESWorldSpace*)pNew);
        break;
    case PACK_ID:
        listPackages.AddHead((TESPackage*)pNew);
        break;
    case GLOB_ID:
        listGlobals.AddHead((TESGlobal*)pNew);
        break;
    case SPEL_ID:
        listSpellItems.AddHead((SpellItem*)pNew);
        break;
    case ENCH_ID:
        listEnchantmentItems.AddHead((EnchantmentItem*)pNew);
        break;
    case CSTY_ID:
        listCombatStyles.AddHead((TESCombatStyle*)pNew);
        break;
    case LSCR_ID:
        listLoadScreens.AddHead((TESLoadScreen*)pNew);
        break;
    case WATR_ID:
        listWater.AddHead((TESWaterForm*)pNew);
        break;
    case ANIO_ID:
        animObjects.AddHead((TESObjectANIO*)pNew);
        break;
    case EFSH_ID:
        listEffectShaders.AddHead((TESEffectShader*)pNew);
        break;
    case REFR_ID:
    {
        TESObjectREFR* pRef = dynamic_cast<TESObjectREFR*>(pNew);
        if (!pRef)
            break;
        TESObjectCELL* pCell = pRef->GetParentCell();
        if (!pCell)
        {
            pCell = tes->GetInterior();
            if (!pCell)
            {
                float* pos = ((float*)&pRef->GetLocationOnReference());
                pCell = GetCellFromWorldCoord(pos[0], pRef->GetLocationOnReference().y, tes->GetWorldSpace(), 1);
            }
        }
        else if (!pCell->GetInterior())
        {
            float* pos = ((float*)&pRef->GetLocationOnReference());
            pCell = GetCellFromWorldCoord(pos[0], pRef->GetLocationOnReference().y, tes->GetWorldSpace(), 1);
        }
        if (!pCell)
            break;
        pCell->AddReference(pRef);
        if (pRef->MustRefPersist())
            pRef->SetRefPersists(true);
        if (pRef->MustBeVisibleDistant())
            pRef->SetVisibleDistant(true);
        break;
    }
    default:
    {
        TESObject* pObject = dynamic_cast<TESObject*>(pNew);
        if (pObject)
        {
            pObjectList->lnk_Append(pObject);
            break;
        }
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESDataHandler.cpp", 879);
        Warning("Unknown form type '%s' encountered in AddFormToDataHandler.",
        pNew->GetFormType() < LVRG_ID ? TESForm::GetFormTypeString(pNew->GetFormType()) : "");
        return false;
    }
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044F0C0 XB1.2.1 0x82169E60 PC1.2 0x0044F2A0 PC1.1 0x00449C40 PC1.0 0x00449DB0 XB1.0 ?.
SInt32 TESDataHandler::ConstructObjectList(TESFile* pFile, bool abNoExistingForms)
{
    UInt32 _cA;
    TESFile* file = pFile;
    char message[0x104];
    UInt32 icount;
    SInt32 lastPercent;
    if (!file->OpenTES(NiFile::READ_ONLY, false))
        Warning("DataHandler: internal error");
    icount = 1;
    lastPercent = 0;
    pLastLoadedCell = 0;
    pLastLoadedWorld = 0;
    pLastLoadedInfo = 0;
    bool bcontinue;
    do
    {
        port::PumpLoadWindowEvents();
        bool badvanceform = true;
        bcontinue = true;
        if (file->GetTESForm() == GRUP_ID)
        {
            if (!FormGroupLoadsInGame(file, file->GetFormData()))
            {
                badvanceform = false;
                if (!file->NextGroup())
                    bcontinue = false;
            }
        }
        else if (file->GetTESForm() == TOFT_ID)
        {
            UInt32 formID = file->GetFormData()->iFormID;
            if (formID == 0xFFFFFFFF)
            {
                badvanceform = false;
                bcontinue = false;
            }
            else if (formID == 0xFFFFFFFE)
            {
                file->AddAuxBuffer(file->GetOffset() + 0x14, file->GetFormData()->length);
                badvanceform = false;
                bcontinue = false;
            }
            else if (pLastLoadedInfo)
                pLastLoadedInfo->iFileOffset = formID;
            else if (pLastLoadedWorld)
            {
                BS_ASSERT_LINE(formID > file->m_fileoffset, "C:\\Projects\\tes4\\TES Shared\\TESDataHandler.cpp", 5358);
                pLastLoadedWorld->AdjustCellOffsets(formID - file->GetOffset());
            }
            else if (pLastLoadedCell && pLastLoadedCell->GetInterior())
                pLastLoadedCell->SetTempDataOffset(formID);
        }
        else if (!ConstructObject(file, abNoExistingForms))
            icount = 0;
        else if (pSaveLoadGame && pSaveLoadGame->GetReconstructingObjects())
        {
            if (!(UInt8)++g_uiReconstructCount)
                pSaveLoadGame->UpdateLoadingSequence(0, 1.0f);
            UInt32 uiFormID = file->GetFormData()->iFormID;
            TESForm* ploadedform = TESForm::GetFormByNumericID(uiFormID);

            if (ploadedform)
                pSaveLoadGame->AddInitItem(ploadedform);
        }
        else
        {
            TESForm* ploadedform = (_cA = file->GetFormData()->iFormID, TESForm::GetFormByNumericID(_cA));
            if (ploadedform)
            {
                switch (ploadedform->GetFormType())
                {
                case NPC__ID:
                case CREA_ID:
                case REFR_ID:
                case ACHR_ID:
                case ACRE_ID:
                    break;
                default:
                {
                    const char* peditorID = ploadedform->GetFormEditorID();
                    if (peditorID && strlen(peditorID))
                        TESForm::allFormsByEditorID.SetAt(peditorID, ploadedform);
                    break;
                }
                }
            }
        }
        SInt32 ipercent = (SInt32)((float)++iFormsLoaded / (float)iTotalForms * 100.0f);
        if (ipercent != lastPercent)
        {
            lastPercent = ipercent;
            sprintf(message, "Loading Files %d%% (%s)", ipercent, file->GetFilename());
            Interface::LoadingPercent(Interface::eLoadingTESDataHandler, (float)ipercent);
        }
        if (badvanceform)
            bcontinue = file->NextForm(true);
    } while (bcontinue);
    if (!file->CloseTES())
        Warning("DataHandler: internal error");
    return icount;
}

// Defined in TESObject.cpp.

class ShadowSceneNode;

// FUNCTION PC1.2.1 0x004491D0 XB1.2.1 0x82164550 PC1.2 0x004493B0 PC1.1 0x004435B0 PC1.0 0x004436D0 XB1.0 ?.
TESDataHandler::~TESDataHandler()
{
    delete pBarterContainer;
    ClearFileList();
    delete pObjectList;
    delete pRegionList;
    void* rdm = pRegionDataManager;
    delete rdm;
    delete pIdleManager;
    pIdleManager = 0;
#ifdef VIBLIVION
    delete[] pLoadOrder;
    pLoadOrder = NULL;
    TESForm::ScopedAllFormsLock kAllFormsLock;
#endif
    TESForm::allForms.RemoveAll();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline SInt32 TESDataHandler::CountCheckedFiles(COUNT_TYPE type)
{
    SInt32 selected = 0;
    for (BSSimpleList<TESFile*>* fileNode = GetFileList(); fileNode && fileNode->m_item; fileNode = fileNode->m_pkNext)
    {
        switch (type)
        {
        case COUNT_ALL:
            selected++;
            break;
        case COUNT_MASTERS:
            if (fileNode->m_item->GetMaster())
                selected++;
            break;
        case COUNT_PLUGINS:
            if (!fileNode->m_item->GetMaster())
                selected++;
            break;
        case COUNT_ACTIVE:
            if (fileNode->m_item->GetChecked())
                selected++;
            break;
        }
    }
    return selected;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESDataHandler::DataError(DAT_ERROR aeError)
{
    switch (aeError)
    {
    case DAT_ERROR_UNKNOWN_FORM:
        Warning("DataHandler: unrecognized form\r\nLook in the %s file for more info.\r\n", GetWarningFileName());
        break;
    case DAT_ERROR_FILE_FAILURE:
        Warning("DataHandler: internal error");
        break;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004470B0 XB1.2.1 0x821655F8 PC1.2 0x004472D0 PC1.1 0x00441980 PC1.0 0x00441A00 XB1.0 ?.
bool TESDataHandler::SaveForm(TESForm* pForm, bool master)
{
    if (!pActiveFile)
        return false;
    TESFile* pFile = pForm->GetFile(-1);
    if (pFile != (TESFile*)pActiveFile || ((TESFile*)pActiveFile)->GetMaster())
    {
        if (!pForm->GetAltered())
            return false;
    }
    if (pForm->GetMaster())
        return pForm->SaveEdit((TESFile*)pActiveFile);
    if (pForm->GetDelete())
        return false;
    return pForm->Save((TESFile*)pActiveFile);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00447160 XB1.2.1 0x821668B0 PC1.2 0x00447380 PC1.1 0x004436E0 PC1.0 0x00443800 XB1.0 ?.
TESForm* TESDataHandler::GetFormByEditorID(const char* searchID)
{
    TESForm* pForm = 0;
    if (searchID && *searchID && TESForm::allFormsByEditorID.GetAt(searchID, pForm))
        return pForm;
    return 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004471A0 XB1.2.1 0x82166908 PC1.2 0x004473C0 PC1.1 0x00443720 PC1.0 0x00443840 XB1.0 ?.
TESForm* TESDataHandler::LookupForm(UInt32 formID)
{
    if (!formID)
        return 0;
#ifdef VIBLIVION
    TESForm::ScopedAllFormsLock kAllFormsLock;
#endif
    TESForm* form = 0;
    return TESForm::allForms.GetAt(formID, form) ? form : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESForm* TESDataHandler::GetFormByNumericID(UInt32 aSearchID)
{
    if (!aSearchID)
        return (TESForm*)aSearchID;
#ifdef VIBLIVION
    TESForm::ScopedAllFormsLock kAllFormsLock;
#endif
    TESForm* form = 0;
    if (TESForm::allForms.GetAt(aSearchID, form))
        return form;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00446AF0 XB1.2.1 ? PC1.2 0x00446D90 PC1.1 0x00441C20 PC1.0 0x00441CA0 XB1.0 ?.
TESSkill* TESDataHandler::GetSkill(char skillIndex)
{
    if (skillIndex >= 0 && skillIndex < 21)
        return &skill[skillIndex];
    BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESDataHandler.cpp", 2568);
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004473A0 XB1.2.1 0x82166FE0 PC1.2 0x004475C0 PC1.1 0x004437A0 PC1.0 0x004438C0 XB1.0 ?.
TESClass* TESDataHandler::GetClass(UInt32 aiSearchID)
{
    return dynamic_cast<TESClass*>(GetFormByNumericID(aiSearchID));
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline UInt32 AdvanceCreatedRefIDInline(UInt32& id)
{
    if ((id & 0xFFFFFF) == 0xFFFFFF)
        id = (id & 0xFF000000) + 0x800;
    else
        id++;
    return id;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0044A270 XB1.2.1 ? PC1.2 0x0044A450 PC1.1 0x00445C20 PC1.0 0x00445D80 XB1.0 ?.
TESObjectCELL* TESDataHandler::GetCellFromWorldCoord(float afX, float afY, TESWorldSpace* apWorldSpace, bool abCreateCell)
{
    SInt32 iCellX = FastFloatToInt(afX);
    SInt32 iCellY = FastFloatToInt(afY);
    return GetCellFromCellCoord(iCellX >> 12, iCellY >> 12, apWorldSpace, abCreateCell);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044A2B0 XB1.2.1 0x82167BA8 PC1.2 0x0044A490 PC1.1 0x00445C60 PC1.0 0x00445DC0 XB1.0 ?.
SInt32 TESDataHandler::BuildFileList(char* pdirectory)
{
    char acPath[MAX_PATH];
    char acSearch[MAX_PATH];
    WIN32_FIND_DATAA kFind;
#ifdef XENON
    char acFullPath[MAX_PATH];
    char acCachePath[MAX_PATH];
    char acCacheDir[MAX_PATH];
#endif
    lstrcpyA(acPath, pdirectory);
    BSSimpleList<TESFile*>* pNode = GetFileList();
    while (pNode)
    {
        TESFile* pfile = pNode->m_item;
        if (pfile)
        {
            // A rescan can borrow an already-open reader or open one just for the header.
            bool hadStream = pfile->m_pFile != 0;
            TES_RETURN_CODE result = pfile->LoadTESInfo();
            if (hadStream)
                pfile->CloseTES();
            else
                pfile->ReleaseFileStream();
            if (result)
                pNode->RemoveHead();
            else
                pNode = pNode->m_pkNext;
        }
        else
            pNode = pNode->m_pkNext;
    }
    for (UInt32 uiPass = 0; uiPass < 2; uiPass++)
    {
        lstrcpyA(acSearch, acPath);
        switch (uiPass)
        {
        case 0:
            lstrcatA(acSearch, "*.esm");
            break;
        case 1:
            lstrcatA(acSearch, "*.esp");
            break;
        }
#ifdef VIBLIVION
        // Plugins a mod folder supplies are listed with the ones in Data; the read resolves through the overlay.
        HANDLE hFind = port::FindFirstFileModA(acSearch, &kFind);
#else
        HANDLE hFind = FindFirstFileA(acSearch, &kFind);
#endif
        if (hFind == INVALID_HANDLE_VALUE)
            continue;
        do
        {
            port::PumpLoadWindowEvents();
            if (!kFind.nFileSizeHigh && !kFind.nFileSizeLow)
                continue;
            if (GetListFile(kFind.cFileName))
                continue;
#ifdef XENON
            // Xbox: files the background cache already copied open from the cache: partition.
            const char* pDir = pdirectory;
            strcpy(acFullPath, pdirectory);
            strcat(acFullPath, kFind.cFileName);
            bool bCached = false;
            bool bInFileCache = false;
            if (pXFileCache->IsEntryCached(acFullPath))
            {
                bCached = true;
                strcpy(acCachePath, "cache:\\");
                strcat(acCachePath, acFullPath + 3);
                char* pSlash = strrchr(acCachePath, '\\');
                strcpy(kFind.cFileName, pSlash + 1);
                pSlash[1] = 0;
                strcpy(acCacheDir, acCachePath);
                pDir = acCacheDir;
            }
            else if (pXFileCache->HasEntry(acFullPath))
                bInFileCache = true;
            TESFile* pNew = new TESFile(pDir, kFind.cFileName, (NiFile::OpenMode)0);
            pNew->bCached = bCached;
            pNew->bInFileCache = bInFileCache;
#else
            TESFile* pNew = new TESFile(pdirectory, kFind.cFileName, (NiFile::OpenMode)0);
#endif
            // The constructor cached the header. CompileFiles reopens selected plugins.
            pNew->ReleaseFileStream();
            BSSimpleList<TESFile*>* pPrev = 0;
            BSSimpleList<TESFile*>* pNode = GetFileList();
            bool bInserted = false;
            while (pNode)
            {
                if (!pNode->GetItem())
                    break;
                TESFile* pfile = pNode->m_item;
                if ((pfile->GetMaster() && pNew->GetMaster()) ||
                    (!pfile->GetMaster() && !pNew->GetMaster()))
                {
                    if (CompareFileTime(&pfile->GetFileData()->ftLastWriteTime, &kFind.ftLastWriteTime) >= 0)
                    {
                        bInserted = true;
                        pNode->AddHead(pNew);
                        break;
                    }
                }
                else if (pNew->GetMaster())
                {
                    bInserted = true;
                    pNode->AddHead(pNew);
                    break;
                }
                pPrev = pNode;
                pNode = pNode->m_pkNext;
            }
            if (!bInserted)
            {
                if (pPrev)
                    pPrev->Append(pNew);
                else
                    GetFileList()->Append(pNew);
            }
        }
#ifdef VIBLIVION
        while (port::FindNextFileModA(hFind, &kFind));
        port::FindCloseMod(hFind);
#else
        while (FindNextFileA(hFind, &kFind));
        FindClose(hFind);
#endif
    }
    BSSimpleList<TESFile*>* pPrevNode = 0;
    BSSimpleList<TESFile*>* pCheck = GetFileList();
    while (pCheck && pCheck->GetItem())
    {
        TESFile* pfile = pCheck->m_item;
        lstrcpyA(acSearch, pfile->m_Path);
        lstrcatA(acSearch, pfile->GetFilename());
#ifdef VIBLIVION
        HANDLE hFind = port::FindFirstFileModA(acSearch, &kFind);
#else
        HANDLE hFind = FindFirstFileA(acSearch, &kFind);
#endif
        if (hFind == INVALID_HANDLE_VALUE)
        {
            if (!pCheck->GetNext() && pPrevNode)
            {
                pPrevNode->Remove(pfile);
                pCheck = pPrevNode->m_pkNext;
            }
            else
                pCheck->RemoveHead();
            delete pfile;
        }
        else
        {
            pPrevNode = pCheck;
            pCheck = pCheck->m_pkNext;
#ifdef VIBLIVION
            port::FindCloseMod(hFind);
#else
            FindClose(hFind);
#endif
        }
    }
    for (BSSimpleList<TESFile*>* pNode = GetFileList(); pNode && !pNode->IsEmpty();)
    {
        TESFile* pfile = pNode->m_item;
        bool bMoved = false;
        if (pfile->GetMaster())
        {
            pfile->GenIndexTable(GetFileList(), false);
            for (UInt32 i = 0; i < pfile->GetMasterCount(); i++)
            {
                TESFile* pmaster = pfile->GetIndexFile(i + 1);
                if (!pmaster)
                    continue;
                if (!pNode->IsInList(pmaster))
                    continue;
                pNode->Remove(pmaster);
                pNode->AddHead(pmaster);
                bMoved = true;
            }
        }
        if (!bMoved)
            pNode = pNode->m_pkNext;
    }
    for (BSSimpleList<TESFile*>* pNode = GetFileList(); pNode && !pNode->IsEmpty(); pNode = pNode->m_pkNext)
        pNode->m_item->GenIndexTable(GetFileList(), false);
    for (BSSimpleList<TESFile*>* pNode = GetFileList(); pNode && pNode->GetItem(); pNode = pNode->m_pkNext)
        pNode->m_item->CloseTES();
    return true;
}

#ifdef VIBLIVION
#include <string>
#include <vector>

// Keys already warned about by ApplyLoadOrder(); kept at file scope (not function-local) to avoid
// /Zc:threadSafeInit- guarded-static issues.
static std::vector<std::string> s_akLoadOrderWarned;

// The plugin names of a Loadorder.ini, one after the other, ended by two zeros. Kept because the game scans its
// folders again when it reloads, and that scan orders the files by time stamp: every compile reapplies this list.
// Name src: inferred.
void TESDataHandler::SetLoadOrder(const char* apNames, UInt32 aiSize)
{
    if (!apNames || !aiSize)
        return;
    delete[] pLoadOrder;
    pLoadOrder = new char[aiSize + 1];
    memcpy(pLoadOrder, apNames, aiSize);
    pLoadOrder[aiSize] = 0;
    // Applied by CompileFiles(), which runs after the file list is scanned and on every reload.
}

// Loadorder.ini is authoritative: only the files it names are enabled, and their order is the compile order.
// Master dependencies are a hard constraint, so a listed master is moved ahead of a dependent even when the list
// had them the other way round. A dependency that is missing or not listed is warned and disables the dependent;
// it is never silently enabled. Files not named by the list stay in the list for master resolution but unchecked.
// The nodes belong to the list; the items are never freed here. Name src: inferred.
void TESDataHandler::ApplyLoadOrder()
{
    if (!pLoadOrder)
        return;

    // The names are resolved again every time: a rebuild of the file list makes new TESFile objects.
    std::vector<TESFile*> akOrder;
    for (char* pName = pLoadOrder; *pName && akOrder.size() < 0x100; pName += strlen(pName) + 1)
    {
        TESFile* pFile = GetListFile(pName);
        if (!pFile)
            continue;
        bool bDuplicate = false;
        for (std::vector<TESFile*>::const_iterator it = akOrder.begin(); it != akOrder.end(); ++it)
            if (*it == pFile)
            {
                bDuplicate = true;
                break;
            }
        if (!bDuplicate)
            akOrder.push_back(pFile);
    }
    const UInt32 uiCount = (UInt32)akOrder.size();

    // Current files, kept for the unlisted tail. Everything is disabled first so an old check state cannot leak.
    std::vector<TESFile*> akFiles;
    for (BSSimpleList<TESFile*>* pNode = &listFiles; pNode && pNode->m_item; pNode = pNode->m_pkNext)
    {
        akFiles.push_back(pNode->m_item);
        pNode->m_item->SetChecked(false);
    }
    for (UInt32 i = 0; i < uiCount; i++)
        akOrder[i]->SetChecked(true);

    // Find a listed file by its file name. Master headers name plugins, not list positions.
    struct ListedIndex
    {
        static UInt32 Find(const std::vector<TESFile*>& akFiles, const char* apName)
        {
            if (!apName || !*apName)
                return 0xFFFFFFFF;
            for (UInt32 i = 0; i < akFiles.size(); i++)
            {
                const char* pName = akFiles[i]->GetFilename();
                if (pName && !_stricmp(pName, apName))
                    return i;
            }
            return 0xFFFFFFFF;
        }
    };

    // Reports one line per key and remembers the keys between calls: ApplyLoadOrder runs again on every compile,
    // so a warning that repeats each time buries the one the user has to act on.
    struct WarnOnce
    {
        static bool Test(std::vector<std::string>& akWarned, const std::string& akKey)
        {
            for (std::vector<std::string>::const_iterator it = akWarned.begin(); it != akWarned.end(); ++it)
                if (*it == akKey)
                    return false;
            akWarned.push_back(akKey);
            return true;
        }
    };

    std::vector<std::vector<UInt32> > akDeps(uiCount);
    std::vector<bool> abDisabled(uiCount, false);
    // The keys outlive the call (file-scope store, no function-local guarded static).
    for (UInt32 i = 0; i < uiCount; i++)
    {
        TESFile* pFile = akOrder[i];
        UInt32 uiMasters = pFile->GetMasterCount();
        for (UInt32 m = 0; m < uiMasters; m++)
        {
            const char* pName = pFile->GetIndexName(m + 1);
            if (!pName || !*pName || !_stricmp(pName, pFile->GetFilename() ? pFile->GetFilename() : ""))
                continue;
            UInt32 uiDep = ListedIndex::Find(akOrder, pName);
            if (uiDep != 0xFFFFFFFF)
            {
                if (uiDep != i)
                    akDeps[i].push_back(uiDep);
                continue;
            }

            // GetIndexFile resolves against the whole file list, including files the list did not enable.
            TESFile* pMaster = pFile->GetIndexFile(m + 1);
            std::string kKey = std::string(pFile->GetFilename() ? pFile->GetFilename() : "<unknown>");
            kKey += "|";
            kKey += pName;
            if (WarnOnce::Test(s_akLoadOrderWarned, kKey))
            {
                if (pMaster)
                    Warning("loadorder: %s needs master %s, which Loadorder.ini does not enable; disabling %s",
                        pFile->GetFilename(), pName, pFile->GetFilename());
                else
                    Warning("loadorder: %s needs missing master %s; disabling %s",
                        pFile->GetFilename(), pName, pFile->GetFilename());
            }
            abDisabled[i] = true;
        }
    }

    // A disabled master cannot support its dependents either; repeat until the disabled set is stable.
    bool bChanged = true;
    while (bChanged)
    {
        bChanged = false;
        for (UInt32 i = 0; i < uiCount; i++)
        {
            if (abDisabled[i])
                continue;
            for (std::vector<UInt32>::const_iterator it = akDeps[i].begin(); it != akDeps[i].end(); ++it)
            {
                if (!abDisabled[*it])
                    continue;
                const char* pName = akOrder[*it]->GetFilename();
                std::string kKey = std::string(akOrder[i]->GetFilename() ? akOrder[i]->GetFilename() : "<unknown>");
                kKey += "|disabled:";
                kKey += pName ? pName : "<unknown>";
                if (WarnOnce::Test(s_akLoadOrderWarned, kKey))
                {
                    Warning("loadorder: %s needs master %s, which was disabled; disabling %s",
                        akOrder[i]->GetFilename(), pName ? pName : "<unknown>", akOrder[i]->GetFilename());
                }
                abDisabled[i] = true;
                bChanged = true;
                break;
            }
        }
    }

    // Stable topological order: scan in list order, masters before plugins when both are ready. Dependencies win,
    // so an ESM that depends on another listed ESM still follows it.
    std::vector<bool> abPlaced(uiCount, false);
    std::vector<TESFile*> akSorted;
    UInt32 uiRemaining = uiCount;
    // Oblivion.esm owns form ID slot 0: a mod's form IDs are its compile index shifted by 24, and the player form ID
    // and the base npc are read back from that slot at startup. Placing the file before the sort keeps slot 0 for it
    // even when the list puts another master first, which the order alone does not prevent.
    UInt32 uiBase = ListedIndex::Find(akOrder, "Oblivion.esm");
    if (uiBase != 0xFFFFFFFF)
    {
        if (!abDisabled[uiBase])
        {
            akSorted.push_back(akOrder[uiBase]);
            abPlaced[uiBase] = true;
            uiRemaining--;
        }
        else if (WarnOnce::Test(s_akLoadOrderWarned, "Oblivion.esm|disabled"))
            Warning("loadorder: Oblivion.esm is disabled, so another file takes form ID slot 0");
    }
    else if (WarnOnce::Test(s_akLoadOrderWarned, "Oblivion.esm|listed"))
        Warning("loadorder: Oblivion.esm is not listed, so another file takes form ID slot 0");
    for (; uiRemaining > 0;)
    {
        UInt32 uiChosen = 0xFFFFFFFF;
        for (UInt32 uiPass = 0; uiPass < 2 && uiChosen == 0xFFFFFFFF; uiPass++)
        {
            for (UInt32 i = 0; i < uiCount; i++)
            {
                if (abPlaced[i] || (bool)akOrder[i]->GetMaster() != (uiPass == 0))
                    continue;
                bool bReady = true;
                for (std::vector<UInt32>::const_iterator it = akDeps[i].begin(); it != akDeps[i].end(); ++it)
                    if (!abPlaced[*it])
                    {
                        bReady = false;
                        break;
                    }
                if (bReady)
                {
                    uiChosen = i;
                    break;
                }
            }
        }
        if (uiChosen == 0xFFFFFFFF)
        {
            // A cycle has no valid order. Everything still unplaced is waiting on something unplaced, so each file
            // is named and disabled rather than only the first one.
            for (UInt32 i = 0; i < uiCount; i++)
            {
                if (abPlaced[i])
                    continue;
                const char* pName = akOrder[i]->GetFilename();
                std::string kKey = std::string(pName ? pName : "<unknown>");
                kKey += "|cycle";
                if (WarnOnce::Test(s_akLoadOrderWarned, kKey))
                    Warning("loadorder: %s waits on a file that was not placed; disabling the files in the cycle",
                        pName ? pName : "<unknown>");
                abDisabled[i] = true;
            }
            break;
        }
        akSorted.push_back(akOrder[uiChosen]);
        abPlaced[uiChosen] = true;
        uiRemaining--;
    }

    for (UInt32 i = 0; i < uiCount; i++)
        akOrder[i]->SetChecked(!abDisabled[i]);

    listFiles.RemoveAll();
    for (std::vector<TESFile*>::const_iterator it = akSorted.begin(); it != akSorted.end(); ++it)
        listFiles.AddTail(*it);
    // A file the order could not place stays in the list, unchecked: the file table owns it, master names are
    // resolved against this list, and DeleteFileList only frees files that are still linked in it.
    for (UInt32 i = 0; i < uiCount; i++)
        if (!abPlaced[i])
            listFiles.AddTail(akOrder[i]);
    // Unlisted files stay after them for master name resolution; they are unchecked and never compiled.
    for (std::vector<TESFile*>::const_iterator it = akFiles.begin(); it != akFiles.end(); ++it)
    {
        bool bListed = false;
        for (UInt32 i = 0; i < uiCount; i++)
            if (akOrder[i] == *it)
            {
                bListed = true;
                break;
            }
        if (!bListed)
            listFiles.AddTail(*it);
    }
}
#endif // VIBLIVION

#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: no update-plugin flag
// Name & args src: OR PDB; args: 1.0 exe (one bool).
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00449F40 PC1.0 0x0044A0D0 XB1.0 ?.
SInt32 TESDataHandler::CompileFiles(bool abDownloadedContentOnly)
{
    const bool abUpdatePluginOnly = false;
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044F3D0 XB1.2.1 0x821683D8 PC1.2 0x0044F5B0 PC1.1 - PC1.0 - XB1.0 -.
SInt32 TESDataHandler::CompileFiles(bool abDownloadedContentOnly, bool abUpdatePluginOnly)
{
#endif
#ifdef VIBLIVION
    // The scan of the folders orders the files by time stamp, so the list order is restored here, on every compile.
    // With Loadorder.ini this is strict: unlisted files stay unchecked and are never compiled.
    const bool bLoadOrder = pLoadOrder != NULL;
    ApplyLoadOrder();
#endif
    SetSaveLoad(true);
    if (abDownloadedContentOnly || abUpdatePluginOnly)
        iNumCompile = 0;
    tes->ClearAllCells(0, 0);
    if (!abDownloadedContentOnly && !abUpdatePluginOnly)
        tes->pWorldSpace = 0;
    tes->pInteriorCell = 0;
    tes->InitVars();
    BSSimpleList<TESFile*>* pList = GetFileList();
    if (bSaveLoadGame)
    {
        port::PumpLoadWindowEvents();
        ((TESFile*)pActiveFile)->LoadTESInfo();
        ((TESFile*)pActiveFile)->GenIndexTable(pList, true);
    }
    for (BSSimpleList<TESFile*>* node = pList; node; node = node->m_pkNext)
    {
        TESFile* pfile = node->m_item;
        if (!pfile)
            break;
        if (!pfile->GetChecked())
            continue;
        port::PumpLoadWindowEvents();
        pfile->LoadTESInfo();
        pfile->GenIndexTable(GetFileList(), true);
        if (!pfile->IsFileVersionTooHigh())
        {
#ifdef VIBLIVION
            bool bDisabledByMaster = false;
#endif
            UInt32 count = pfile->GetMasterCount();
            for (UInt32 index = 0; index < count; index++)
            {
                TESFile* psearch = pfile->GetIndexFile(index + 1);
                if (!psearch || psearch->IsFileVersionTooHigh())
                {
                    if (pfile->GetIndexName(index + 1))
                        Error("Unable to find masterfile: %s", pfile->GetIndexName(index + 1));
                    else
                        Error("Unable to find masterfile: <unknown>");
                    SetSaveLoad(false);
                    return false;
                }
#ifdef VIBLIVION
                // Loadorder.ini is the enabled set. A master it does not name must not be resurrected here;
                // the dependent cannot compile without it, so leave the dependent off as well.
                if (bLoadOrder && !psearch->GetChecked())
                {
                    Warning("loadorder: %s needs master %s, which Loadorder.ini does not enable; disabling %s",
                        pfile->GetFilename(), pfile->GetIndexName(index + 1) ? pfile->GetIndexName(index + 1) : "<unknown>",
                        pfile->GetFilename());
                    bDisabledByMaster = true;
                    continue;
                }
#endif
                psearch->SetChecked(true);
            }
#ifdef VIBLIVION
            if (bDisabledByMaster)
            {
                pfile->SetChecked(false);
                continue;
            }
#endif
        }
        else
            pfile->SetChecked(false);
    }
    bool savedWarnings = MessageHandler::QDisableWarningMessageBox();
    bool warned = false;
    MessageHandler::SetDisableWarningMessageBox(true);
    TESFile** loadedFiles = (TESFile**)pFileIndex;
    for (BSSimpleList<TESFile*>* node = pList; node; node = node->m_pkNext)
    {
        TESFile* pfile = node->m_item;
        if (!pfile)
            break;
        if (!pfile->GetChecked())
            continue;
        if (!pfile->GetMaster() && !bMasterSave && pfile->MastersChanged())
        {
            warned = true;
            Warning(sMasterMismatch.uValue.str, pfile->GetFilename());
        }
        if (pfile->GetActive())
        {
            pActiveFile = pfile;
            continue;
        }
        loadedFiles[iNumCompile] = pfile;
        pfile->SetCompileIndex((UInt8)iNumCompile++);
        if (iNumCompile >= 0xFF)
            Error("Too many selected files to compile!");
    }
    iNextID = 0xFF000800;
    if (warned)
        Warning(sGMMismatch.uValue.str);
    MessageHandler::SetDisableWarningMessageBox(savedWarnings);
    if (pActiveFile)
    {
        loadedFiles[iNumCompile] = (TESFile*)pActiveFile;
        ((TESFile*)pActiveFile)->SetCompileIndex((UInt8)iNumCompile++);
        if (iNumCompile >= 0xFF)
            Error("Too many selected files to compile!");
    }
    GenerateDefaultObjects();
    for (UInt32 index = 0; index >= 0 && index < iNumCompile; index++)
    {
        if (!loadedFiles[index]->OpenTES(NiFile::READ_ONLY, false))
            DataError(DAT_ERROR_FILE_FAILURE);
        else
            iTotalForms += loadedFiles[index]->fileHeaderInfo.iFormCount;
    }
    iFormsLoaded = 0;
    bLoadingFiles = true;
    for (UInt32 index = 0; index >= 0 && index < iNumCompile; index++)
    {
        bool first = false;
        if (!index && !abDownloadedContentOnly)
            first = true;
        if (!ConstructObjectList(loadedFiles[index], first))
            DataError(DAT_ERROR_UNKNOWN_FORM);
    }
    bLoadingFiles = false;
    for (BSSimpleList<TESRace*>* node = &listRaces; node && node->m_item; node = node->m_pkNext)
        ((TESForm*)node->m_item)->InitItem();
    for (BSSimpleList<TESFaction*>* node = &listFactions; node && node->m_item; node = node->m_pkNext)
        ((TESForm*)node->m_item)->InitItem();
    for (BSSimpleList<TESQuest*>* node = &listQuests; node && node->m_item; node = node->m_pkNext)
        ((TESForm*)node->m_item)->InitItem();
    for (BSSimpleList<BirthSign*>* node = &listBirthSigns; node && node->m_item; node = node->m_pkNext)
        ((TESForm*)node->m_item)->InitItem();
    for (BSSimpleList<TESCombatStyle*>* node = &listCombatStyles; node && node->m_item; node = node->m_pkNext)
        ((TESForm*)node->m_item)->InitItem();
    for (BSSimpleList<TESEffectShader*>* node = &listEffectShaders; node && node->m_item; node = node->m_pkNext)
        ((TESForm*)node->m_item)->InitItem();
    for (BSSimpleList<TESLoadScreen*>* node = &listLoadScreens; node && node->m_item; node = node->m_pkNext)
        ((TESForm*)node->m_item)->InitItem();
    for (BSSimpleList<TESObjectANIO*>* node = &animObjects; node && node->m_item; node = node->m_pkNext)
        ((TESForm*)node->m_item)->InitItem();
    for (BSSimpleList<TESWaterForm*>* node = &listWater; node && node->m_item; node = node->m_pkNext)
        ((TESForm*)node->m_item)->InitItem();
    for (BSSimpleList<TESLandTexture*>* node = &listLandTexts; node && node->m_item; node = node->m_pkNext)
        ((TESForm*)node->m_item)->InitItem();
    bool single = false;
    if (CountCheckedFiles(COUNT_ACTIVE) == 1)
        single = true;
    else
        TESTopic::SortTopics(0);
    appCalendar.InitGlobals();
    for (BSSimpleList<TESTopic*>* pTopicList = &listTopics; pTopicList && pTopicList->m_item; pTopicList = pTopicList->m_pkNext)
        ((TESForm*)pTopicList->m_item)->InitItem();
    if (!single)
        TESTopic::SortQuestsOnAllTopics(0);
    for (TESObject* obj = pObjectList->GetFirst(); obj; obj = obj->GetNext())
    {
        port::PumpLoadWindowEvents();
        obj->InitItem();
    }
    SetSaveLoad(false);
    for (TESRegionList* preglist = pRegionList; preglist && (!preglist->IsEmpty()); preglist = (TESRegionList*)preglist->m_pkNext)
        ((TESForm*)preglist->m_item)->InitItem();
    for (BSSimpleList<TESWorldSpace*>* node = &listWorldSpaces; node; node = node->m_pkNext)
    {
        if (node->m_item)
            ((TESWorldSpace*)node->m_item)->FillSubSpaceList();
    }
    SInt32 iInteriorCount = (SInt32)arrayInteriorCells.GetSize();
    for (SInt32 index = 0; index < iInteriorCount; index++)
    {
        if (arrayInteriorCells.m_pBase[index])
            arrayInteriorCells.m_pBase[index]->InitItem();
    }
    for (BSSimpleList<TESWorldSpace*>* node = &listWorldSpaces; node; node = node->m_pkNext)
    {
        if (node->m_item)
            ((TESForm*)node->m_item)->InitItem();
    }
    pIdleManager->InitRootIdleArrays();
    EffectSettingCollection::InitItems();
    for (BSSimpleList<TESPackage*>* ppacklist = &listPackages; ppacklist; ppacklist = ppacklist->m_pkNext)
    {
        TESPackage* ppackage = ppacklist->m_item;
        if (ppackage)
            ((TESForm*)ppackage)->InitItem();
    }
    SortAllList();
    pLastLoadedCell = 0;
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044DCF0 XB1.2.1 0x8216A270 PC1.2 0x0044DED0 PC1.1 0x004491E0 PC1.0 0x00449350 XB1.0 ?.
SInt32 TESDataHandler::ConstructObject(TESFile* pFile, bool abNoExistingForms)
{
    TESFile* file = pFile;
    char typeName[0x104];
    bool isNew = true;
    ENUM_FORM_ID eformID = (ENUM_FORM_ID)file->GetTESForm();
    TESForm* pnewform = 0;
    if (!abNoExistingForms || TESForm::IsDefaultForm(file->GetFormData()->iFormID))
    {
        UInt32 formID = file->GetFormData()->iFormID;
        if (!formID)
            pnewform = 0;
        else
        {
            TESForm* pOldForm = 0;
            bool bFoundOldForm = false;
#ifdef VIBLIVION
            {
                TESForm::ScopedAllFormsLock kAllFormsLock;
                bFoundOldForm = TESForm::allForms.GetAt(formID, pOldForm);
            }
#else
            bFoundOldForm = TESForm::allForms.GetAt(formID, pOldForm);
#endif
            if (bFoundOldForm)
                pnewform = pOldForm;
            else
                pnewform = 0;
            if (pnewform && pnewform->GetFormType() != eformID)
            {
                Warning("Form (%08X) in file \"%s\" has wrong type.\n\nShould be:\t%s\nIs:\t\t%s",
                    file->GetFormData()->iFormID, file->GetFilename(), pnewform->GetFormTypeString(), TESForm::GetFormTypeString(eformID));
                return 0;
            }
        }
    }
    if (file->GetFormData()->flags & 0x4000)
    {
        file->GetFormData()->flags &= ~0x4000;
        if (!pnewform)
        {
            Warning("Partial Form (%08X) in file \"%s\" could not find base form.", file->GetFormData()->iFormID, file->GetFilename());
            return 0;
        }
    }
    else if (pnewform && !(file->GetFormData()->flags & 0x20))
    {
        // TESForm::ClearData, TESForm::InitializeData
        pnewform->ClearData();
        pnewform->InitializeData();
    }

    switch (eformID)
    {
    case 1:
    {
        while (CHUNK_ID chunk = file->GetTESChunk())
        {
            if (chunk == 'ELED')
            {
                _FILETIME delformtime;
                file->GetChunkData(&delformtime, 8);
                file->SetDeletedFormTimeAtLoad(delformtime);
                return 1;
            }
            file->NextChunk();
        }
        return 1;
    }
    case 0x38:
    {
        bool badd = false;
        TESRoad* proad = (TESRoad*)pnewform;
        if (!proad)
        {
            proad = new TESRoad;
            badd = true;
        }
        TESDataHandler::LoadForm(proad, file);
        if (badd)
        {
            if (!pLastLoadedWorld)
                pLastLoadedWorld = (TESWorldSpace*)listWorldSpaces.m_item;
            pLastLoadedWorld->SetRoad(proad);
            proad->pParentWorld = pLastLoadedWorld;
        }
        return 1;
    }
    case 0x30:
    {
        bool bAddCell = false;
        TESObjectCELL* pcell = (TESObjectCELL*)pnewform;
        if (!pnewform)
        {
            pnewform = new TESObjectCELL;
            pcell = (TESObjectCELL*)pnewform;
            bAddCell = true;
        }
        TESDataHandler::LoadForm(pnewform, file);
        if (bSaveLoadGame)
            pnewform->SetAltered(true);
        pnewform->SetMaster(true);
        if (bAddCell)
        {
            if (((TESObjectCELL*)pnewform)->GetInterior())
            {
                arrayInteriorCells.SetAtGrow(arrayInteriorCells.GetSize(), pcell);
            }
            else
            {
                if (!pLastLoadedWorld)
                    pLastLoadedWorld = (TESWorldSpace*)listWorldSpaces.m_item;
                if (!pLastLoadedWorld->AddCell((TESObjectCELL*)pnewform))
                {
                    Warning("Error adding %scell (%08X) to world space (%08X). Cell will be destroyed.",
                        pnewform->TESForm::GetQuestObject() ? "Persistent " : "", pnewform->GetFormID(), pLastLoadedWorld->GetFormID());
                    delete pnewform;
                    pnewform = 0;
                }
            }
        }
        pLastLoadedCell = (TESObjectCELL*)pnewform;
        return 1;
    }
    case 0x31:
    case 0x32:
    case 0x33:
    {
        if (!pLastLoadedCell)
            return 0;
        TESObjectREFR* pRef = (TESObjectREFR*)pnewform;
        if (pRef)
        {
            pRef->GetObjectReference();
            TESObjectCELL* poldparent = pRef->GetSaveParentCell();
            if (poldparent == pLastLoadedCell)
                isNew = false;
            else if (poldparent)
            {
                poldparent->RemoveReference(pRef);
            }
        }
        else
        {
            pRef = TESObjectREFR::CreateReference(eformID, true);
        }
        bool bAddObject;
        if (!TESDataHandler::LoadForm(pRef, file))
        {
            if (!pRef->GetObjectReference())
                pRef->SetFormType(eformID);
            if (pLastLoadedCell->TESForm::GetQuestObject())
            {
                pRef->GetExtra()->SetPersistentCell(pLastLoadedCell);
            }
            else
                pRef->SetParentCell(pLastLoadedCell);
            if (!listBadForms.IsInList(pRef))
            {
                listBadForms.AddHead(pRef);
            }
            bAddObject = false;
            if (MobileObject* pmob = dynamic_cast<MobileObject*>(pRef))
            {
                g_processManager.RemoveReference(pmob, PROCESS_TYPE_LOW);
            }
        }
        else
            bAddObject = isNew;
        if (pRef->GetObjectReference())
        {
            if (bAddObject)
            {
                pLastLoadedCell->AddReference(pRef);
                if (!(pRef->GetDelete()))
                    ((TESObject*)pRef->GetObjectReference())->IncRef();
            }
            else if ((pRef->GetFormFlags() >> 5) & 1)
                ((TESObject*)pRef->GetObjectReference())->DecRef();
            if (pSaveLoadGame && (pSaveLoadGame->GetReconstructingObjects()) && pRef->m_spData3D)
                pRef->Set3D(0);
            if (pRef->GetRefPersists() && file->fileHeaderInfo.fVersion < 0.2f)
            {
                TESForm* pcurrent = pRef->GetObjectReference();
                UInt32 cellID = pLastLoadedCell->GetFormID();
                const char* cellName = pLastLoadedCell->GetFormEditorID();
                UInt32 baseID = pcurrent->GetFormID();
                const char* baseName = pcurrent->GetFormEditorID();
                Warning("ref (%08X) to base object %s (%08X) in cell %s (%i, %i) (%08X) is persistent in the non-persistent file %s.",
                    pRef->GetFormID(), baseName, baseID, cellName, pLastLoadedCell->GetDataX(),
                    pLastLoadedCell->GetDataY(), cellID, file->GetFilename());
                pRef->iFormFlags &= ~0x400;
            }
        }
        return 1;
    }
    case 0x36:
    {
        if (pLastLoadedCell)
        {
            TESObjectLAND* pLand = pLastLoadedCell->GetLand();
            if (!pLand)
            {
                pLand = new TESObjectLAND;
                pLand->SetCell(pLastLoadedCell);
                pLastLoadedCell->SetLand(pLand);
            }
            TESDataHandler::LoadForm(pLand, file);
        }
        return 1;
    }
    case 0x34:
    {
        if (!pLastLoadedCell)
        {
            Warning("PathGrid not associated with cell.");
            return 0;
        }
        TESPathGrid* pGrid = pLastLoadedCell->GetPathGrid();
        if (!pGrid)
            pGrid = new TESPathGrid;
        pGrid->SetParentCell(pLastLoadedCell);
        pLastLoadedCell->SetPathGrid(pGrid);
        TESDataHandler::LoadForm(pGrid, file);
        return 1;
    }
    case 3:
    {
        if (file->GetTESChunk() == 'DIDE')
        {
            char* pMessage = (char*)_alloca(file->GetChunkSize());
            file->GetChunkData(pMessage, 0);
            GameSettingCollection* pColl = &SettingT<GameSettingCollection>::stCollection; pColl->ReadSetting(file, pMessage);
        }
        return 1;
    }
    case 0xC:
    {
        if (file->GetTESChunk() == 'DIDE')
        {
            char* pMessage = (char*)_alloca(file->GetChunkSize());
            file->GetChunkData(pMessage, 0);
            if (EffectSetting* pSetting = EffectSettingCollection::GetEffectSetting(pMessage))
            {
                TESDataHandler::LoadForm(pSetting, file);
                return 1;
            }
            EffectSetting* pSetting = new EffectSetting;
            file->LoadForm(pSetting);
            listBadForms.AddHead(pSetting);
        }
        return 1;
    }
    case 0x35:
    {
        if (!pnewform)
        {
            TESWorldSpace* pWorldSpace = new TESWorldSpace;
            pnewform = pWorldSpace;
            TESDataHandler::LoadForm(pnewform, file);
            listWorldSpaces.Append(pWorldSpace);
            pLastLoadedWorld = pWorldSpace;
            return 1;
        }
        TESDataHandler::LoadForm(pnewform, file);
        pLastLoadedWorld = (TESWorldSpace*)pnewform;
        return 1;
    }
    case 0x39:
    {
        if (pnewform)
            break;
        TESTopic* pDial = new TESTopic(DT_TOPIC);
        TESDataHandler::LoadForm(pDial, file);
        listTopics.Append(pDial);
        return 1;
    }
    case 0x3A:
    {
        if (!pnewform)
        {
            pnewform = new TESTopicInfo(DT_TOPIC);
        }
        pLastLoadedInfo = (TESTopicInfo*)pnewform;
        return TESDataHandler::LoadForm(pnewform, file);
    }
    case 0xB:
    {
        if (pnewform)
        {
            if (TESSkill* pSkill = dynamic_cast<TESSkill*>(pnewform))
            {
                pSkill->ResetData();
                TESDataHandler::LoadForm(pSkill, file);
            }
        }
        return 1;
    }
    case 0x3C:
    {
        if (pnewform)
            break;
        TESDataHandler::LoadForm(TESDataHandler::CreateFormOfType(eformID), file);
        return 1;
    }
    case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 13: case 14: case 15: case 16: case 17:
    case 0x2D: case 0x2E: case 0x2F: case 0x3B: case 0x3D: case 0x3E: case 0x3F: case 0x41: case 0x42: case 0x43:
    {
        if (pnewform)
            break;
        pnewform = TESDataHandler::CreateFormOfType(eformID);
        TESDataHandler::LoadForm(pnewform, file);
        AddFormToDataHandler(pnewform);
        return 1;
    }
    default:
    {
        bool saved = MessageHandler::QDisableWarningMessageBox();
        MessageHandler::SetDisableWarningMessageBox(true);
        if (pnewform)
            isNew = false;
        else
        {
            pnewform = TESDataHandler::CreateFormOfType(eformID);
        }
        if (!pnewform)
        {
            if (file->GetFormData()->form)
            {
                const char* signature = (const char*)&file->GetFormData()->form;
                typeName[0] = signature[0];
                typeName[1] = signature[1];
                typeName[2] = signature[2];
                typeName[3] = signature[3];
                typeName[4] = 0;
                Warning("Unknown %s_ID in ConstructObject.", typeName);
            }
            else if (!eformID)
            {
                Warning("NO_FORM trying to load in ConstructObject.");
            }
            MessageHandler::SetDisableWarningMessageBox(saved);
            return 0;
        }
        MessageHandler::SetDisableWarningMessageBox(saved);
        if (TESDataHandler::LoadForm(pnewform, file))
        {
            if (isNew)
            {
                pObjectList->lnk_Append((TESObject*)pnewform);
            }
            return 1;
        }
        delete pnewform;
        return 0;
    }
    }
    TESDataHandler::LoadForm(pnewform, file);
    return 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00448D40 XB1.2.1 0x8216B1D8 PC1.2 0x00448F50 PC1.1 0x00443E50 PC1.0 0x00443FA0 XB1.0 ?.
#ifdef VIBLIVION
UInt32 TESDataHandler::GetNextIDUnlocked()
{
    TESForm* form;
    for (;;)
    {
        UInt32 iRetID = iNextID;
#if OBLIVION_VERSION < OBLIVION_1_2_0416
        while (TESForm::allForms.GetAt(++iNextID, form));
        if (!pSaveLoadGame->IsFormIDInChangesMap(iRetID) && !TESForm::allForms.GetAt(iRetID, form))
#else
        while (TESForm::allForms.GetAt(AdvanceCreatedRefIDInline(iNextID), form) || pSaveLoadGame->IsFormIDInChangesMap(iNextID));
        if (!TESForm::allForms.GetAt(iRetID, form) && !pSaveLoadGame->IsFormIDInChangesMap(iRetID))
#endif
            return iRetID;
    }
}
#endif

UInt32 TESDataHandler::GetNextID()
{
#ifdef VIBLIVION
    TESForm::ScopedAllFormsLock kAllFormsLock;
    return GetNextIDUnlocked();
#else
    UInt32 iRetID = iNextID;
    TESForm* form;
#if OBLIVION_VERSION < OBLIVION_1_2_0416
    // 1.0 - 1.2.0214 neither wrap the 24-bit id nor skips ids held by the changes map while advancing.
    while (TESForm::allForms.GetAt(++iNextID, form));
    if (pSaveLoadGame->IsFormIDInChangesMap(iRetID) || TESForm::allForms.GetAt(iRetID, form))
#else
    while (TESForm::allForms.GetAt(AdvanceCreatedRefIDInline(iNextID), form) || pSaveLoadGame->IsFormIDInChangesMap(iNextID));
    if (TESForm::allForms.GetAt(iRetID, form) || pSaveLoadGame->IsFormIDInChangesMap(iRetID))
#endif
        return GetNextID();
    return iRetID;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESDataHandler::ClearFileList()
{
    TESFile::DeleteFileList(&listFiles);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00446B80 XB1.2.1 ? PC1.2 0x00446E10 PC1.1 0x00442F90 PC1.0 0x004430C0 XB1.0 ?.
bool TESDataHandler::IsFormIDCreated(UInt32 aiFormID)
{
    return aiFormID >= 0xFF000000;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044A7D0 XB1.2.1 0x8216B310 PC1.2 0x0044A9B0 PC1.1 0x00443F60 PC1.0 0x004440B0 XB1.0 ?.
TESObjectREFR* TESDataHandler::CreateReferenceAtLocation(TESBoundObject* apObject, const NiPoint3& aLocation, const NiPoint3& aDirection,
    TESObjectCELL* apInterior, TESWorldSpace* apWorld, TESObjectREFR* apReference)
{
    if (apInterior)
    {
        if (apInterior->GetInterior())
            apWorld = 0;
        else
            apInterior = 0;
    }
    if (!apObject || (!apInterior && !apWorld))
        return 0;

    TESObjectREFR* pretref;
    bool bpersistent;
    if (apReference)
    {
        pretref = apReference;
        bpersistent = pretref->GetRefPersists();
        pretref->SetRefPersists(false);
        if (TESObjectCELL* poldparent = pretref->GetParentCell())
            poldparent->RemoveReference(pretref);
        if (!pretref->GetObjectReference())
            pretref->SetObjectReference(apObject);
        if (pretref->MustRefPersist())
            bpersistent = true;
    }
    else
    {
        switch (apObject->GetFormType())
        {
        case NPC__ID:
            pretref = new Character();
            break;
        case CREA_ID:
            pretref = new Creature();
            break;
        default:
            pretref = new TESObjectREFR();
            break;
        }
        pretref->SetObjectReference(apObject);
        if (pretref->MustBeVisibleDistant())
            pretref->SetVisibleDistant(true);
        bpersistent = pretref->MustRefPersist();
        if (TESObjectLIGH* plight = dynamic_cast<TESObjectLIGH*>(apObject))
            pretref->SetFireOff(plight->GetOffByDefault());
    }

    if (IsFormIDCreated(pretref->GetFormID()))
        pretref->ForceChange(2);
    pretref->SetLocationOnReference(aLocation);
    pretref->SetAngleOnReference(aDirection);
    if (apWorld)
    {
        SInt32 icellx = FastFloatToInt(aLocation.x) >> 12;
        SInt32 icelly = FastFloatToInt(aLocation.y) >> 12;
        apInterior = apWorld->GetCellFromCellCoord(icellx, icelly);
    }

    if (!apInterior)
    {
        pretref->Set3D(0);
        pretref->SetRefPersists(true);
        apWorld->AddPersistentRef(pretref);
        if (TESContainer* pcont = pretref->HasContainer())
        {
            InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(pretref, pcont);
            pinventory->InitLeveledItems();
            pinventory->InitScripts();
            if (pinventory->IsEmpty())
                pretref->GetExtra()->RemoveContainerChanges();
        }
    }
    else
    {
        if (tes->IsCellLoaded(apInterior, false) &&
            (apObject == pDoorMarker || apObject == pTravelMarker || apObject == pXMarker ||
             apObject == pXMarkerHeading || apObject == pMapMarker))
            pretref->Set3D(new NiNode(0));
        if (TESContainer* pcont = pretref->HasContainer())
        {
            InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(pretref, pcont);
            pinventory->InitLeveledItems();
            pinventory->InitScripts();
            if (pinventory->IsEmpty())
                pretref->GetExtra()->RemoveContainerChanges();
        }
        pretref->SetDroppedRef(true);
        apInterior->AddReference(pretref);
        pretref->SetRefPersists(bpersistent);
        if (NiNode* pmodel = (NiNode*)pretref->Get3D())
        {
            pmodel->SetTranslate(pretref->GetLocationOnReference());
            pmodel->SetRotate(pretref->GetOrientation());
            bhkNiCollisionObject::ResetSim(pmodel, 1);
            BSShaderManager::GetShadowSceneNode(0)->AddObject(pmodel);
            pmodel->UpdateProperties();
            pmodel->UpdateEffects();
            pmodel->Update(0.0f, false);
        }
    }

    if (Actor* pactor = dynamic_cast<Actor*>(pretref))
    {
        if (!pactor->HasEditorLocation())
            pactor->SetStartingPosition();
        if (!apReference)
            pactor->SetStillLoading(false);
    }
    return pretref;
}


// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00447740 XB1.2.1 0x82167398 PC1.2 0x00447950 PC1.1 0x00443B50 PC1.0 0x00443C70 XB1.0 ?.
TESObjectCELL* TESDataHandler::GetCellFromCellCoord(SInt32 aiX, SInt32 aiY, TESWorldSpace* apWorldSpace, bool abCreateCell)
{
    if (!apWorldSpace)
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESDataHandler.cpp", 3094);
        apWorldSpace = (TESWorldSpace*)listWorldSpaces.m_item;
        if (!apWorldSpace)
            return 0;
    }
    if (aiX > 0x7FFF || aiY > 0x7FFF || aiX < -0x8000 || aiY < -0x8000)
    {
        Warning("Trying to get exterior cell for invalid cell coordinate. Values must be between %i and %i.", -0x8000, 0x7FFF);
        if (abCreateCell)
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESDataHandler.cpp", 3108);
        return 0;
    }
    TESObjectCELL* pCell = apWorldSpace->GetCellFromCellCoord(aiX, aiY);
    if (pCell)
        return pCell;
    if (!GetSaveLoad() && abCreateCell)
        return NewCell("", aiX, aiY, apWorldSpace);
    return 0;
}

extern TESRace* pVampireRace;
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void InventoryChanges::KillTempRef()
{
    if (pTempRef)
        delete pTempRef;
    pTempRef = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004492E0 XB1.2.1 0x821646F0 PC1.2 0x004494C0 PC1.1 0x00444CB0 PC1.0 0x00444DE0 XB1.0 ?.
BOOL TESDataHandler::ClearData()
{
    bClearingData = true;
    CleanUpBadForms();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    for (UInt32 index = 0; index < TESForm::alteredForms.m_usSize; index++)
        TESForm::alteredForms.m_pBase[index] = 0;
    TESForm::alteredForms.m_usSize = 0;
    TESForm::alteredForms.m_usESize = 0;
#else
    for (UInt32 index = 0; index < TESForm::alteredForms.m_uiSize; index++)
        TESForm::alteredForms.m_pBase[index] = 0;
    TESForm::alteredForms.m_uiSize = 0;
    TESForm::alteredForms.m_uiESize = 0;
#endif
    tes->ClearAllCells(0, 0);
    tes->pWorldSpace = 0;
    for (SInt32 index = 0; index < 21; index++)
    {
        skill[index].ResetData();
        skill[index].GetData()->eIndex = (ActorValue::Index)(index + ActorValue::ARMORER);
    }
    TESForm* item;
    while (item = (TESForm*)listScripts.m_item)
    {
        listScripts.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listHair.m_item)
    {
        listHair.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listEyes.m_item)
    {
        listEyes.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listBirthSigns.m_item)
    {
        listBirthSigns.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listClimates.m_item)
    {
        listClimates.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listWeather.m_item)
    {
        listWeather.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listClasses.m_item)
    {
        listClasses.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listFactions.m_item)
    {
        listFactions.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listGlobals.m_item)
    {
        listGlobals.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listQuests.m_item)
    {
        listQuests.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listTopics.m_item)
    {
        listTopics.RemoveHead();
        if (item)
            delete item;
    }
    TESTopic::RemoveDefaultTopics();
    tes->pLastTestCell = 0;
    SInt32 n = arrayInteriorCells.GetSize();
    for (SInt32 index = 0; index < n; index++)
    {
        TESObjectCELL* pCell = arrayInteriorCells.m_pBase[index];
        if (pCell)
            delete pCell;
    }
    arrayInteriorCells.SetSize(0);
    while (item = (TESForm*)listWorldSpaces.m_item)
    {
        listWorldSpaces.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listSounds.m_item)
    {
        listSounds.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listLandTexts.m_item)
    {
        listLandTexts.RemoveHead();
        if (item)
            delete item;
    }
    if (pPlayer)
        delete pPlayer;
    pPlayer = 0;
    while (item = (TESForm*)listRaces.m_item)
    {
        listRaces.RemoveHead();
        if (item)
            delete item;
    }
    pVampireRace = 0;
    pObjectList->lnk_Destroy();
    while (item = (TESForm*)listSpellItems.m_item)
    {
        listSpellItems.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listEnchantmentItems.m_item)
    {
        listEnchantmentItems.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listPackages.m_item)
    {
        listPackages.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listCombatStyles.m_item)
    {
        listCombatStyles.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listLoadScreens.m_item)
    {
        listLoadScreens.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listWater.m_item)
    {
        listWater.RemoveHead();
        if (item)
            delete item;
    }
    pDefaultWater = 0;
    while (item = (TESForm*)animObjects.m_item)
    {
        animObjects.RemoveHead();
        if (item)
            delete item;
    }
    while (item = (TESForm*)listEffectShaders.m_item)
    {
        listEffectShaders.RemoveHead();
        if (item)
            delete item;
    }
    pRegionList->Clear();
    InventoryChanges::KillTempRef();
    if (appMain && appMain->GameReload())
    {
        pIdleManager->DestroyRootIdleArrayForms();
    }
    else
    {
        pIdleManager->DestroyRootIdleArrays();
    }

    bool savedWarnings = MessageHandler::QDisableWarningMessageBox();
    MessageHandler::SetDisableWarningMessageBox(true);
    bool leaked = false;
#ifdef VIBLIVION
    std::vector<TESForm*> kResetForms;
    {
        TESForm::ScopedAllFormsLock kAllFormsLock;
        NiTMapIterator pos = TESForm::allForms.GetFirstPos();
        while (pos)
        {
            UInt32 key;
            TESForm* pForm;
            TESForm::allForms.GetNext(pos, key, pForm);
            if (pForm)
            {
                SInt32 type = pForm->GetFormType();
                if (type != 3)
                {
                    if (type <= 10 || type > 12)
                    {
                        UInt32 ileakedID = pForm->GetFormID();
                        const char* typeName = pForm->GetFormTypeString();
                        const char* fileName = pForm->GetFile(-1) ? pForm->GetFile(-1)->GetFilename() : "UNKNOWN";
                        Warning("Form '%s' (%08X) of type %s in file '%s' was not freed.",
                            pForm->GetFormEditorID(), ileakedID, typeName, fileName);
                        TESForm::allForms.SetAt(key, 0);
                        leaked = true;
                    }
                }
                else
                {
                    kResetForms.push_back(pForm);
                }
            }
        }
    }
    for (TESForm* pForm : kResetForms)
    {
        pForm->ClearFiles();
        pForm->SetFormID(0, true);
    }
#else
    NiTMapIterator pos = TESForm::allForms.GetFirstPos();
    while (pos)
    {
        UInt32 key;
        TESForm* pForm;
        TESForm::allForms.GetNext(pos, key, pForm);
        if (pForm)
        {
            SInt32 type = pForm->GetFormType();
            if (type != 3)
            {
                if (type <= 10 || type > 12)
                {
                    UInt32 ileakedID = pForm->GetFormID();
                    const char* typeName = pForm->GetFormTypeString();
                    const char* fileName = pForm->GetFile(-1) ? pForm->GetFile(-1)->GetFilename() : "UNKNOWN";
                    Warning("Form '%s' (%08X) of type %s in file '%s' was not freed.",
                        pForm->GetFormEditorID(), ileakedID, typeName, fileName);
                    TESForm::allForms.SetAt(key, 0);
                    leaked = true;
                }
            }
            else
            {
                pForm->ClearFiles();
                pForm->SetFormID(0, true);
            }
        }
    }
#endif
    MessageHandler::SetDisableWarningMessageBox(savedWarnings);
    if (leaked)
    {
        Warning("Forms were leaked during ClearData. Check Warnings file for more info.");
    }

    for (UInt32 index = 0; index < iNumCompile; index++)
        pFileIndex[index] = 0;
    iNumCompile = 0;
    if (!bSaveLoadGame && pActiveFile)
    {
        if (!bMasterSave)
        {
            ((TESFile*)pActiveFile)->SetActive(false);
        }
        delete (TESFile*)pActiveFile;
        pActiveFile = 0;
        iNextID = 0x800;
    }
    pDoorMarker = 0;
    pMapMarker = 0;
    pXMarker = 0;
    pXMarkerHeading = 0;
    pTravelMarker = 0;
    pNorthMarker = 0;
    pJailMarker = 0;
    pTempleMarker = 0;
    pHolyMarker = 0;
    pLockpick = 0;
    pSkeletonKey = 0;
    pRepairHammer = 0;
    pHorseMarker = 0;
    pWelkyndStone = 0;
    pBlackSoulGem = 0;
    pAzuraStone = 0;
    pVarlaStone = 0;
    bClearingData = false;
    return true;
}

// GLOBAL PC1.2.1 0x00B33AAC XB1.2.1 ? PC1.2 0x00B33AAC PC1.1 0x00AED748 PC1.0 0x00AD76C8 XB1.0 ?. Name src: OR PDB
TESForm* pStolenGoods;
// GLOBAL PC1.2.1 0x00B33AB0 XB1.2.1 ? PC1.2 0x00B33AB0 PC1.1 0x00AED74C PC1.0 0x00AD76CC XB1.0 ?. Name src: OR PDB
TESForm* pJailShirt;
// GLOBAL PC1.2.1 0x00B33AB4 XB1.2.1 ? PC1.2 0x00B33AB4 PC1.1 0x00AED750 PC1.0 0x00AD76D0 XB1.0 ?. Name src: OR PDB
TESForm* pJailPants;
// GLOBAL PC1.2.1 0x00B33AB8 XB1.2.1 ? PC1.2 0x00B33AB8 PC1.1 0x00AED754 PC1.0 0x00AD76D4 XB1.0 ?. Name src: OR PDB
TESForm* pJailShoes;
extern const char* pFlameNodeFormEdID[21];

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00447490 XB1.2.1 0x821670C0 PC1.2 0x004476B0 PC1.1 0x00443890 PC1.0 0x004439B0 XB1.0 ?.
TESSound* TESDataHandler::GetSound(const char* soundID)
{
    TESForm* pForm = GetFormByEditorID(soundID);
    if (pForm && pForm->GetFormType() == SOUN_ID)
        return (TESSound*)pForm;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00446B10 XB1.2.1 ? PC1.2 0x00446DB0 PC1.1 0x00442010 PC1.0 0x004420B0 XB1.0 ?.
UInt32 TESDataHandler::CountCompiled()
{
    return iNumCompile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00446B20 XB1.2.1 ? PC1.2 0x00446DC0 PC1.1 0x00442020 PC1.0 0x004420C0 XB1.0 ?.
TESFile* TESDataHandler::GetCompiledFile(SInt32 index)
{
    if (index >= 0 && (UInt32)index <= 0xFE)
        return ((TESFile**)pFileIndex)[index];
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00447DF0 XB1.2.1 0x82168EB0 PC1.2 0x00448000 PC1.1 0x00442040 PC1.0 0x004420E0 XB1.0 ?.
TESForm* TESDataHandler::CreateFormOfType(UInt8 aType)
{
    TESForm* pForm = 0;
    switch (aType)
    {
    case 0x12:
        pForm = new TESObjectACTI();
        break;
    case 0x13:
        pForm = new TESObjectAPPA();
        break;
    case 0x14:
        pForm = new TESObjectARMO();
        break;
    case 0x15:
        pForm = new TESObjectBOOK();
        break;
    case 0x16:
        pForm = new TESObjectCLOT();
        break;
    case 0x17:
        pForm = new TESObjectCONT();
        break;
    case 0x18:
        pForm = new TESObjectDOOR();
        break;
    case 0x19:
        pForm = new IngredientItem();
        break;
    case 0x1A:
        pForm = new TESObjectLIGH();
        break;
    case 0x1B:
        pForm = new TESObjectMISC();
        break;
    case 0x27:
        pForm = new TESKey();
        break;
    case 0x26:
        pForm = new TESSoulGem();
        break;
    case 0x1C:
        pForm = new TESObjectSTAT();
        break;
    case 0x1D:
        pForm = new TESGrass();
        break;
    case 0x3C:
        pForm = new TESIdleForm();
        break;
    case 0x3D:
        pForm = new TESPackage();
        break;
    case 0x1E:
        pForm = new TESObjectTREE();
        break;
    case 0x1F:
        pForm = new TESFlora();
        break;
    case 0x20:
        pForm = new TESFurniture();
        break;
    case 0x21:
        pForm = new TESObjectWEAP();
        break;
    case 0x22:
        pForm = new TESAmmo();
        break;
    case 0x23:
        pForm = new TESNPC();
        break;
    case 0x24:
        pForm = new TESCreature();
        break;
    case 0x25:
        pForm = new TESLevCreature();
        break;
    case 0x10:
        pForm = new SpellItem();
        break;
    case 0x0F:
        pForm = new EnchantmentItem();
        break;
    case 0x28:
        pForm = new AlchemyItem();
        break;
    case 0x2B:
        pForm = new TESLevItem();
        break;
    case 0x31:
        pForm = new TESObjectREFR();
        break;
    case 0x07:
        pForm = new TESHair();
        break;
    case 0x08:
        pForm = new TESEyes();
        break;
    case 0x09:
        pForm = new TESRace();
        break;
    case 0x05:
        pForm = new TESClass();
        break;
    case 0x11:
        pForm = new BirthSign();
        break;
    case 0x06:
        pForm = new TESFaction();
        break;
    case 0x0A:
        pForm = new TESSound();
        break;
    case 0x04:
        pForm = new TESGlobal();
        break;
    case 0x0C:
        pForm = new EffectSetting();
        break;
    case 0x2E:
        pForm = new TESClimate();
        break;
    case 0x2D:
        pForm = new TESWeather();
        break;
    case 0x35:
        pForm = new TESWorldSpace();
        break;
    case 0x30:
        pForm = new TESObjectCELL();
        break;
    case 0x0B:
        pForm = new TESSkill();
        break;
    case 0x0E:
        pForm = new TESLandTexture();
        break;
    case 0x3B:
        pForm = new TESQuest();
        break;
    case 0x2F:
        pForm = new TESRegion();
        break;
    case 0x0D:
        pForm = new Script();
        break;
    case 0x3E:
        pForm = new TESCombatStyle();
        break;
    case 0x3F:
        pForm = new TESLoadScreen();
        break;
    case 0x42:
        pForm = new TESWaterForm();
        break;
    case 0x40:
        pForm = new TESLevSpell();
        break;
    case 0x41:
        pForm = new TESObjectANIO();
        break;
    case 0x36:
        pForm = new TESObjectLAND();
        break;
    case 0x34:
        pForm = new TESPathGrid();
        break;
    case 0x38:
        pForm = new TESRoad();
        break;
    case 0x29:
        pForm = new TESSubSpace();
        break;
    case 0x43:
        pForm = new TESEffectShader();
        break;
    case 0x2A:
        pForm = new TESSigilStone();
        break;
    default:
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESDataHandler.cpp", 5266);
        Warning("TESDataHandler trying to create TESForm for unknown type '%s'.",
            aType < 0x45 ? TESForm::GetFormTypeString(aType) : "");
        break;
    }
    return pForm;
}

// Creates the hardcoded default forms that are missing after loading.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0044AC20 XB1.2.1 0x8216B898 PC1.2 0x0044AE00 PC1.1 0x004460F0 PC1.0 0x00446250 XB1.0 ?.
void TESDataHandler::GenerateDefaultObjects()
{
    pDoorMarker = 0;
    pXMarker = 0;
    pXMarkerHeading = 0;
    pMapMarker = 0;
    pNorthMarker = 0;
    pJailMarker = 0;
    pTempleMarker = 0;
    pHolyMarker = 0;
    pTravelMarker = 0;
    pCreatureFaction = 0;
    pLockpick = 0;
    pSkeletonKey = 0;
    pRepairHammer = 0;
    pHorseMarker = 0;
    pWelkyndStone = 0;
    pBlackSoulGem = 0;
    pAzuraStone = 0;
    pDefaultWater = 0;
    pVampireRace = 0;
    pVarlaStone = 0;
    pReanimateEyes = 0;

    pReanimateEyes = dynamic_cast<TESEyes*>(GetFormByNumericID(0x1A));
    if (!pReanimateEyes)
    {
        pReanimateEyes = new TESEyes();
        pReanimateEyes->SetFormID(0x1A, true);
        pReanimateEyes->SetFormEditorID("eyeReanimate");
        pReanimateEyes->SetFullName("Reanimate Eyes");
        listEyes.AddHead(pReanimateEyes);
        pReanimateEyes->SetAltered(false);
    }
    pVampireRace = dynamic_cast<TESRace*>(GetFormByNumericID(0x19));
    if (!pVampireRace)
    {
        pVampireRace = new TESRace();
        pVampireRace->SetFormID(0x19, true);
        pVampireRace->SetFormEditorID("VampireRace");
        listRaces.AddHead(pVampireRace);
        pVampireRace->SetAltered(false);
    }
    pDefaultWater = dynamic_cast<TESWaterForm*>(GetFormByNumericID(0x18));
    if (!pDefaultWater)
    {
        pDefaultWater = new TESWaterForm();
        pDefaultWater->SetFormID(0x18, true);
        pDefaultWater->SetFormEditorID("DefaultWater");
        pDefaultWater->SetWaterTexture("Water\\water00.dds");
        listWater.AddHead(pDefaultWater);
        pDefaultWater->SetAltered(false);
    }
    pHorseMarker = dynamic_cast<TESObjectSTAT*>(GetFormByNumericID(0x12));
    if (!pHorseMarker)
    {
        pHorseMarker = new TESObjectSTAT();
        pHorseMarker->SetFormID(0x12, true);
        pHorseMarker->SetFormEditorID("HorseMarker");
        ((TESObjectSTAT*)pHorseMarker)->SetModel("Marker_Horse.nif");
        pObjectList->lnk_Append(pHorseMarker);
        pHorseMarker->SetAltered(false);
    }
    pVarlaStone = dynamic_cast<TESObjectMISC*>(GetFormByNumericID(0x194));
    if (!pVarlaStone)
    {
        pVarlaStone = new TESObjectMISC();
        pVarlaStone->SetFormID(0x194, true);
        pVarlaStone->SetFormEditorID("VarlaStone");
        this->pObjectList->lnk_Append((TESObject*)pVarlaStone);
        pVarlaStone->SetAltered(false);
    }
    pWelkyndStone = dynamic_cast<TESObjectMISC*>(GetFormByNumericID(0x191));
    if (!pWelkyndStone)
    {
        pWelkyndStone = new TESObjectMISC();
        pWelkyndStone->SetFormID(0x191, true);
        pWelkyndStone->SetFormEditorID("WelkyndStone");
        pObjectList->lnk_Append((TESObject*)pWelkyndStone);
        pWelkyndStone->SetAltered(false);
    }
    pBlackSoulGem = dynamic_cast<TESSoulGem*>(GetFormByNumericID(0x192));
    if (!pBlackSoulGem)
    {
        pBlackSoulGem = new TESSoulGem();
        pBlackSoulGem->SetFormID(0x192, true);
        pBlackSoulGem->SetFormEditorID("BlackSoulGem");
        pObjectList->lnk_Append((TESObject*)pBlackSoulGem);
        pBlackSoulGem->SetAltered(false);
    }
    pAzuraStone = dynamic_cast<TESSoulGem*>(GetFormByNumericID(0x193));
    if (!pAzuraStone)
    {
        pAzuraStone = new TESSoulGem();
        pAzuraStone->SetFormID(0x193, true);
        pAzuraStone->SetFormEditorID("AzuraStone");
        pObjectList->lnk_Append((TESObject*)pAzuraStone);
        pAzuraStone->SetAltered(false);
    }
    pLockpick = dynamic_cast<TESObjectMISC*>(GetFormByNumericID(0xA));
    if (!pLockpick)
    {
        pLockpick = new TESObjectMISC();
        pLockpick->SetFormID(0xA, true);
        pLockpick->SetFormEditorID("Lockpick");
        pObjectList->lnk_Append((TESObject*)pLockpick);
        pLockpick->SetAltered(false);
    }
    pSkeletonKey = dynamic_cast<TESObjectMISC*>(GetFormByNumericID(0xB));
    if (!pSkeletonKey)
    {
        pSkeletonKey = new TESObjectMISC();
        pSkeletonKey->SetFormID(0xB, true);
        pSkeletonKey->SetFormEditorID("SkeletonKey");
        pObjectList->lnk_Append((TESObject*)pSkeletonKey);
        pSkeletonKey->SetAltered(false);
    }
    pRepairHammer = dynamic_cast<TESObjectMISC*>(GetFormByNumericID(0xC));
    if (!pRepairHammer)
    {
        pRepairHammer = new TESObjectMISC();
        pRepairHammer->SetFormID(0xC, true);
        pRepairHammer->SetFormEditorID("RepairHammer");
        pObjectList->lnk_Append((TESObject*)pRepairHammer);
        pRepairHammer->SetAltered(false);
    }
    pDoorMarker = dynamic_cast<TESObjectSTAT*>(GetFormByNumericID(0x1));
    if (!pDoorMarker)
    {
        pDoorMarker = new TESObjectSTAT();
        pDoorMarker->SetFormID(0x1, true);
        pDoorMarker->SetFormEditorID("DoorMarker");
        ((TESObjectSTAT*)pDoorMarker)->SetModel("MarkerTeleport.nif");
        pObjectList->lnk_Append(pDoorMarker);
        pDoorMarker->SetAltered(false);
    }
    TESWorldSpace* pDefaultWorld = dynamic_cast<TESWorldSpace*>(GetFormByNumericID(0x3C));
    if (!pDefaultWorld)
    {
        pDefaultWorld = new TESWorldSpace();
        pDefaultWorld->SetFormID(0x3C, true);
        pDefaultWorld->SetFormEditorID("Tamriel");
        pDefaultWorld->SetAltered(false);
        listWorldSpaces.AddHead(pDefaultWorld);
        TESForm::allFormsByEditorID.SetAt("Tamriel", pDefaultWorld);
    }
    else if (listWorldSpaces.m_item != pDefaultWorld)
    {
        listWorldSpaces.Remove(pDefaultWorld);
        listWorldSpaces.AddHead(pDefaultWorld);
    }
    pXMarker = dynamic_cast<TESObjectSTAT*>(GetFormByNumericID(0x3B));
    if (!pXMarker)
    {
        pXMarker = new TESObjectSTAT();
        pXMarker->SetFormID(0x3B, true);
        pXMarker->SetFormEditorID("XMarker");
        ((TESObjectSTAT*)pXMarker)->SetModel("MarkerX.nif");
        pObjectList->lnk_Append(pXMarker);
        pXMarker->SetAltered(false);
    }
    pXMarkerHeading = dynamic_cast<TESObjectSTAT*>(GetFormByNumericID(0x34));
    if (!pXMarkerHeading)
    {
        pXMarkerHeading = new TESObjectSTAT();
        pXMarkerHeading->SetFormID(0x34, true);
        pXMarkerHeading->SetFormEditorID("XMarkerHeading");
        ((TESObjectSTAT*)pXMarkerHeading)->SetModel("MarkerXHeading.nif");
        pObjectList->lnk_Append(pXMarkerHeading);
        pXMarkerHeading->SetAltered(false);
    }
    pMapMarker = dynamic_cast<TESObjectSTAT*>(GetFormByNumericID(0x10));
    if (!pMapMarker)
    {
        pMapMarker = new TESObjectSTAT();
        pMapMarker->SetFormID(0x10, true);
        pMapMarker->SetFormEditorID("MapMarker");
        ((TESObjectSTAT*)pMapMarker)->SetModel("Marker_Map.NIF");
        pObjectList->lnk_Append(pMapMarker);
        pMapMarker->SetAltered(false);
    }
    pTravelMarker = dynamic_cast<TESObjectSTAT*>(GetFormByNumericID(0x2));
    if (!pTravelMarker)
    {
        pTravelMarker = new TESObjectSTAT();
        pTravelMarker->SetFormID(0x2, true);
        pTravelMarker->SetFormEditorID("TravelMarker");
        ((TESObjectSTAT*)pTravelMarker)->SetModel("Marker_Travel.nif");
        pObjectList->lnk_Append(pTravelMarker);
        pTravelMarker->SetAltered(false);
    }
    pNorthMarker = dynamic_cast<TESObjectSTAT*>(GetFormByNumericID(0x3));
    if (!pNorthMarker)
    {
        pNorthMarker = new TESObjectSTAT();
        pNorthMarker->SetFormID(0x3, true);
        pNorthMarker->SetFormEditorID("NorthMarker");
        ((TESObjectSTAT*)pNorthMarker)->SetModel("Marker_North.nif");
        pObjectList->lnk_Append(pNorthMarker);
        pNorthMarker->SetAltered(false);
    }
    pJailMarker = dynamic_cast<TESObjectDOOR*>(GetFormByNumericID(0x4));
    if (!pJailMarker)
    {
        pJailMarker = new TESObjectDOOR();
        pJailMarker->SetFormID(0x4, true);
        pJailMarker->SetFormEditorID("PrisonMarker");
        ((TESObjectDOOR*)pJailMarker)->SetModel("Marker_Prison.nif");
        pObjectList->lnk_Append(pJailMarker);
        pJailMarker->SetAltered(false);
    }
    pTempleMarker = dynamic_cast<TESObjectSTAT*>(GetFormByNumericID(0x6));
    if (!pTempleMarker)
    {
        pTempleMarker = new TESObjectSTAT();
        pTempleMarker->SetFormID(0x6, true);
        pTempleMarker->SetFormEditorID("TempleMarker");
        ((TESObjectSTAT*)pTempleMarker)->SetModel("Marker_Temple.nif");
        pObjectList->lnk_Append(pTempleMarker);
        pTempleMarker->SetAltered(false);
    }
    pHolyMarker = dynamic_cast<TESObjectSTAT*>(GetFormByNumericID(0x5));
    if (!pHolyMarker)
    {
        pHolyMarker = new TESObjectSTAT();
        pHolyMarker->SetFormID(0x5, true);
        pHolyMarker->SetFormEditorID("DivineMarker");
        ((TESObjectSTAT*)pHolyMarker)->SetModel("Marker_Divine.nif");
        pObjectList->lnk_Append(pHolyMarker);
        pHolyMarker->SetAltered(false);
    }
    pCreatureFaction = dynamic_cast<TESFaction*>(GetFormByNumericID(0x13));
    if (!pCreatureFaction)
    {
        pCreatureFaction = new TESFaction();
        pCreatureFaction->SetFormID(0x13, true);
        pCreatureFaction->SetFormEditorID("CreatureFaction");
        listFactions.AddHead(pCreatureFaction);
        pCreatureFaction->SetReaction(pCreatureFaction, 100);
        pCreatureFaction->AddRankData();
        pCreatureFaction->SetInitialized(1);
        pCreatureFaction->SetAltered(false);
    }

    if (!GetFormByNumericID(0xF))
    {
        TESObjectMISC* pDefGold = new TESObjectMISC();
        pDefGold->SetFormID(0xF, true);
        pDefGold->SetFormEditorID("Gold001");
        pObjectList->lnk_Append(pDefGold);
        pDefGold->SetAltered(false);
    }
    pDefLootBag = GetFormByNumericID(0xE);
    if (!pDefLootBag)
    {
        pDefLootBag = new TESObjectCONT();
        pDefLootBag->SetFormID(0xE, true);
        pDefLootBag->SetFormEditorID("LootBag");
        if (!((TESObjectCONT*)pDefLootBag)->GetModel()
            || !strlen(((TESObjectCONT*)pDefLootBag)->GetModel()))
        {
            ((TESObjectCONT*)pDefLootBag)->SetModel("Clutter\\Sack01.NIF");
        }
        pObjectList->lnk_Append((TESObject*)pDefLootBag);
        pDefLootBag->SetAltered(false);
    }
    pStolenGoods = GetFormByNumericID(0x11);
    if (!pStolenGoods)
    {
        pStolenGoods = new TESObjectCONT();
        pStolenGoods->SetFormID(0x11, true);
        pStolenGoods->SetFormEditorID("StolenGoods");
        pObjectList->lnk_Append((TESObject*)pStolenGoods);
        pStolenGoods->SetAltered(false);
    }
    pJailShirt = GetFormByNumericID(0x17);
    if (!pJailShirt)
    {
        pJailShirt = new TESObjectCLOT();
        pJailShirt->SetFormID(0x17, true);
        pJailShirt->SetFormEditorID("JailShirt");
        ((TESObjectCLOT*)pJailShirt)->SetWorldModel(SEX_MALE, "Clothes\\LowerClass\\05\\M\\Shirt_gnd.NIF");
        ((TESObjectCLOT*)pJailShirt)->SetWorldModel(SEX_FEMALE, "Clothes\\LowerClass\\05\\F\\Shirt_gnd.NIF");
        ((TESObjectCLOT*)pJailShirt)->SetBipedModel(SEX_MALE, "Clothes\\LowerClass\\05\\M\\Shirt.NIF");
        ((TESObjectCLOT*)pJailShirt)->SetBipedModel(SEX_FEMALE, "Clothes\\LowerClass\\05\\F\\Shirt.NIF");
        ((TESObjectCLOT*)pJailShirt)->SetFillsBipedSlot(BO_UPPER_BODY, true);
        ((TESObjectCLOT*)pJailShirt)->SetFillsBipedSlot(BO_LOWER_BODY, false);
        pObjectList->lnk_Append((TESObject*)pJailShirt);
        pJailShirt->SetAltered(false);
    }
    pJailPants = GetFormByNumericID(0x15);
    if (!pJailPants)
    {
        pJailPants = new TESObjectCLOT();
        pJailPants->SetFormID(0x15, true);
        pJailPants->SetFormEditorID("JailPants");
        ((TESObjectCLOT*)pJailPants)->SetWorldModel(SEX_MALE, "Clothes\\LowerClass\\05\\M\\Pants_gnd.NIF");
        ((TESObjectCLOT*)pJailPants)->SetWorldModel(SEX_FEMALE, "Clothes\\LowerClass\\05\\F\\Pants_gnd.NIF");
        ((TESObjectCLOT*)pJailPants)->SetBipedModel(SEX_MALE, "Clothes\\LowerClass\\05\\M\\Pants.NIF");
        ((TESObjectCLOT*)pJailPants)->SetBipedModel(SEX_FEMALE, "Clothes\\LowerClass\\05\\F\\Pants.NIF");
        ((TESObjectCLOT*)pJailPants)->SetFillsBipedSlot(BO_UPPER_BODY, false);
        ((TESObjectCLOT*)pJailPants)->SetFillsBipedSlot(BO_LOWER_BODY, true);
        pObjectList->lnk_Append((TESObject*)pJailPants);
        pJailPants->SetAltered(false);
    }
    pJailShoes = GetFormByNumericID(0x16);
    if (!pJailShoes)
    {
        pJailShoes = new TESObjectCLOT();
        pJailShoes->SetFormID(0x16, true);
        pJailShoes->SetFormEditorID("JailShoes");
        ((TESObjectCLOT*)pJailShoes)->SetWorldModel(SEX_MALE, "Clothes\\LowerClass\\05\\M\\Shoes_gnd.NIF");
        ((TESObjectCLOT*)pJailShoes)->SetWorldModel(SEX_FEMALE, "Clothes\\LowerClass\\05\\F\\Shoes_gnd.NIF");
        ((TESObjectCLOT*)pJailShoes)->SetBipedModel(SEX_MALE, "Clothes\\LowerClass\\05\\M\\Shoes.NIF");
        ((TESObjectCLOT*)pJailShoes)->SetBipedModel(SEX_FEMALE, "Clothes\\LowerClass\\05\\F\\Shoes.NIF");
        ((TESObjectCLOT*)pJailShoes)->SetFillsBipedSlot(BO_UPPER_BODY, false);
        ((TESObjectCLOT*)pJailShoes)->SetFillsBipedSlot(BO_LOWER_BODY, false);
        ((TESObjectCLOT*)pJailShoes)->SetFillsBipedSlot(BO_FOOT, true);
        pObjectList->lnk_Append((TESObject*)pJailShoes);
        pJailShoes->SetAltered(false);
    }

    for (SInt32 i = 0; i < 21; i++)
    {
        if (!GetFormByNumericID(iFlameNodeFormID[i]))
        {
            TESObjectSTAT* pDefFlame = new TESObjectSTAT();
            pDefFlame->SetFormID(iFlameNodeFormID[i], true);
            pDefFlame->SetFormEditorID(pFlameNodeFormEdID[i]);
            pObjectList->lnk_Append(pDefFlame);
            pDefFlame->SetAltered(false);
        }
    }

    {
    UInt32 ifurFormID[20] = {
        0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D,
        0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77
    };
    const char* pfurFormEdID[20] = {
        "FurnitureMarker01", "FurnitureMarker02", "FurnitureMarker03", "FurnitureMarker04",
        "FurnitureMarker05", "FurnitureMarker06", "FurnitureMarker07", "FurnitureMarker08",
        "FurnitureMarker09", "FurnitureMarker10", "FurnitureMarker11", "FurnitureMarker12",
        "FurnitureMarker13", "FurnitureMarker14", "FurnitureMarker15", "FurnitureMarker16",
        "FurnitureMarker17", "FurnitureMarker18", "FurnitureMarker19", "FurnitureMarker20"
    };
    for (SInt32 i = 0; i < 20; i++)
    {
        UInt32 formID = ifurFormID[i];
        TESForm* pForm = 0;
        bool bHasForm = false;
#ifdef VIBLIVION
        {
            TESForm::ScopedAllFormsLock kAllFormsLock;
            bHasForm = formID && TESForm::allForms.GetAt(formID, pForm) && pForm;
        }
#else
        bHasForm = formID && TESForm::allForms.GetAt(formID, pForm) && pForm;
#endif
        if (!bHasForm)
        {
            TESObjectSTAT* pDefFur = new TESObjectSTAT();
            pDefFur->SetFormID(formID, true);
            pDefFur->SetFormEditorID(pfurFormEdID[i]);
            pObjectList->lnk_Append(pDefFur);
            pDefFur->SetAltered(false);
        }
    }

    }
    TESTopic::AddDefaultTopics();

    if (!GetFormByNumericID(0x35))
    {
        TESGlobal* pGlobal = new TESGlobal();
        pGlobal->SetFormID(0x35, true);
        pGlobal->SetFormEditorID("GameYear");
        pGlobal->SetValue(427.0f);
        listGlobals.AddHead(pGlobal);
        TESForm::allFormsByEditorID.SetAt("GameYear", pGlobal);
    }
    if (!GetFormByNumericID(0x36))
    {
        TESGlobal* pGlobal = new TESGlobal();
        pGlobal->SetFormID(0x36, true);
        pGlobal->SetFormEditorID("GameMonth");
        pGlobal->SetValue(7.0f);
        listGlobals.AddHead(pGlobal);
        TESForm::allFormsByEditorID.SetAt("GameMonth", pGlobal);
    }
    if (!GetFormByNumericID(0x37))
    {
        TESGlobal* pGlobal = new TESGlobal();
        pGlobal->SetFormID(0x37, true);
        pGlobal->SetFormEditorID("GameDay");
        pGlobal->SetValue(17.0f);
        listGlobals.AddHead(pGlobal);
        TESForm::allFormsByEditorID.SetAt("GameDay", pGlobal);
    }
    if (!GetFormByNumericID(0x38))
    {
        TESGlobal* pGlobal = new TESGlobal();
        pGlobal->SetFormID(0x38, true);
        pGlobal->SetFormEditorID("GameHour");
        pGlobal->SetValue(12.0f);
        listGlobals.AddHead(pGlobal);
        TESForm::allFormsByEditorID.SetAt("GameHour", pGlobal);
    }
    if (!GetFormByNumericID(0x39))
    {
        TESGlobal* pGlobal = new TESGlobal();
        pGlobal->SetFormID(0x39, true);
        pGlobal->SetFormEditorID("GameDaysPassed");
        pGlobal->SetValue(1.0f);
        listGlobals.AddHead(pGlobal);
        TESForm::allFormsByEditorID.SetAt("GameDaysPassed", pGlobal);
    }
    if (!GetFormByNumericID(0x3A))
    {
        TESGlobal* pGlobal = new TESGlobal();
        pGlobal->SetFormID(0x3A, true);
        pGlobal->SetFormEditorID("TimeScale");
        pGlobal->SetValue(30.0f);
        listGlobals.AddHead(pGlobal);
        TESForm::allFormsByEditorID.SetAt("TimeScale", pGlobal);
    }
    TESNPC* pplayerNPC = dynamic_cast<TESNPC*>(GetFormByNumericID(7));
    if (!pplayerNPC)
    {
        pplayerNPC = new TESNPC();
        pplayerNPC->SetFormID(7, true);
        pplayerNPC->SetFormEditorID("Player");
        pObjectList->lnk_Append(pplayerNPC);
        pplayerNPC->SetAltered(false);
    }
    if (!GetFormByNumericID(0x15E))
    {
        TESWeather* pWeather = new TESWeather();
        pWeather->SetFormID(0x15E, true);
        pWeather->SetFormEditorID("DefaultWeather");
        pWeather->MakeDefault();
        listWeather.AddHead(pWeather);
    }
    if (!GetFormByNumericID(0x15F))
    {
        TESClimate* pClimate = new TESClimate();
        pClimate->SetFormID(0x15F, true);
        pClimate->SetFormEditorID("DefaultClimate");
        pClimate->MakeDefault();
        listClimates.AddHead(pClimate);
    }
    Sky::GetInstance()->SetCurrentClimate(NULL, true);
    MagicSystem::GenerateDefaultObjects();
    TESSound::GenerateDefaultObjects();
}

// FUNCTION PC1.2.1 0x00446D20 XB1.2.1 0x82170370 PC1.2 0x00446F40 PC1.1 0x006C8B50 PC1.0 F0x006C8A20 XB1.0 ?.

// FUNCTION PC1.2.1 0x00446D50 XB1.2.1 0x82170310 PC1.2 0x00446F70 PC1.1 F0x00443290 PC1.0 F0x004433C0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0044D8E0 XB1.2.1 ? PC1.2 0x0044DAC0 PC1.1 0x00444B80 PC1.0 0x00444CD0 XB1.0 ?.
template <>
NiTPointerMap<TESForm *, bool >::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x0044EDE0 XB1.2.1 0x8216F768 PC1.2 0x0044EFC0 PC1.1 0x00448B30 PC1.0 0x00448C90 XB1.0 ?.
// FUNCTION PC1.2.1 0x0044D720 XB1.2.1 0x8216F6E8 PC1.2 0x0044D900 PC1.1 0x00448AE0 PC1.0 0x00448C40 XB1.0 ?.
template class NiTPointerMap<TESForm *, bool >;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00447D00 XB1.2.1 ? PC1.2 0x00447F10 PC1.1 0x00443D60 PC1.0 0x00443EB0 XB1.0 ?.
void TESDataHandler::CleanUpBadForms()
{
    bool bOld = bClearingData;
    bClearingData = true;
    while (listBadForms.m_pkNext || listBadForms.m_item)
    {
        TESForm* pForm = listBadForms.m_item;
        if (pForm)
            delete pForm;
        BSSimpleList<TESForm*>* pNext = listBadForms.m_pkNext;
        if (pNext)
        {
            listBadForms.m_pkNext = pNext->m_pkNext;
            listBadForms.m_item = pNext->m_item;
            delete pNext;
        }
        else
            listBadForms.m_item = 0;
    }
    bClearingData = bOld;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00447D80 XB1.2.1 0x82168DC8 PC1.2 0x00447F90 PC1.1 0x00443DE0 PC1.0 0x00443F30 XB1.0 ?.
void TESDataHandler::FixAllScriptIDs()
{
    for (BSSimpleList<Script*>* pList = &listScripts; pList && pList->m_item; pList = pList->m_pkNext)
        ((TESForm*)pList->m_item)->InitItem();
    RunAllPersistentRefScripts();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00447CA0 XB1.2.1 0x82168348 PC1.2 0x00447EB0 PC1.1 0x00443D00 PC1.0 0x00443E50 XB1.0 ?.
void TESDataHandler::RunAllPersistentRefScripts()
{
    SInt32 iCount = arrayInteriorCells.GetSize();
    for (SInt32 i = 0; i < iCount; i++)
    {
        TESObjectCELL* pCell = arrayInteriorCells.m_pBase[i];
        if (pCell)
            pCell->RunScripts(true, true);
    }
    for (BSSimpleList<TESWorldSpace*>* pWorldList = &listWorldSpaces; pWorldList; pWorldList = pWorldList->m_pkNext)
    {
        if (pWorldList->m_item)
        {
            TESWorldSpace* pspace = (TESWorldSpace*)pWorldList->m_item;
            TESObjectCELL* pCell = pspace->GetPersistentCell();
            if (pCell)
                pCell->RunScripts(true, true);
        }
    }
}

// GLOBAL PC1.2.1 0x00B33A98 XB1.2.1 0x82AF1250 PC1.2 0x00B33A98 PC1.1 0x00AED734 PC1.0 0x00AD76B4 XB1.0 ?. Name src: OR PDB
TESDataHandler* pDataHandler;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00447560 XB1.2.1 ? PC1.2 0x00447770 PC1.1 0x00443960 PC1.0 0x00443A80 XB1.0 ?.
TESObjectCELL* TESDataHandler::GetInteriorCellByIndex(UInt32 aiIndex)
{
    ((NiFormArray*)&arrayInteriorCells)->Compact();
    return arrayInteriorCells.m_pBase[aiIndex];
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00447BA0 XB1.2.1 0x82167A08 PC1.2 0x00447DB0 PC1.1 0x00441F60 PC1.0 0x00442000 XB1.0 ?.
void TESDataHandler::UnloadCell(TESObjectCELL* apCell)
{
    if (!apCell || apCell->GetDelete())
        return;
    g_processManager.RemoveTempEffectsForCell(apCell);
    apCell->SetState(TESObjectCELL::CELL_STATE(1));
    apCell->ClearReference3D();
    if (!pDataHandler->bClearingData)
        apCell->ChangeProcessLevel(true);
    TESPathGrid* pGrid = apCell->GetPathGrid();
    if (pGrid)
        pGrid->UnLoadGrid();
    if (!apCell->GetInterior())
        apCell->GetLand()->UnLoadVertices();
    apCell->Clear3D();
    if (apCell->GetInterior())
        apCell->UnLoadAllTempData();
    else
        apCell->GetWorldSpace()->UnLoadCell(apCell);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044A750 XB1.2.1 ? PC1.2 0x0044A930 PC1.1 0x00443EE0 PC1.0 0x00444030 XB1.0 ?.
AlchemyItem* TESDataHandler::DoesPotionMatch(AlchemyItem* apPotionCompare)
{
    TESObject* pObject = pObjectList->GetFirst();
    if (pObject)
    {
        do
        {
            if (pObject->GetFormType() == ALCH_ID && !pObject->GetDelete())
            {
                AlchemyItem* pPotion = (AlchemyItem*)pObject;
                if (!((EffectItemList*)pPotion)->Compare(apPotionCompare)
                    && !_mbscmp((const unsigned char*)pPotion->GetFullName(), (const unsigned char*)apPotionCompare->GetFullName()))
                    return pPotion;
            }
            pObject = pObject->GetNext();
        } while (pObject);
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00448F40 XB1.2.1 0x8216EB68 PC1.2 0x00449120 PC1.1 0x00444920 PC1.0 0x00444A70 XB1.0 ?.
void TESDataHandler::CreateBarterContainer(TESObjectREFR* apActor)
{
    if (!pBarterContainer)
        pBarterContainer = new InventoryChanges(0);
    else
        pBarterContainer->ClearAllChangeItems();
    ExtraDataList* pList = apActor->GetExtra();
    InventoryChanges* pActorlist = pList->GetContainerChanges();
    pActorlist->CreateCopyofList(pBarterContainer, apActor, false);
    TESObjectREFR* pmerchant = pList->GetMerchantContainer();
    if (pmerchant)
    {
        InventoryChanges* pChanges = pmerchant->GetExtra()->GetContainerChanges();
        if (pChanges)
        {
            pChanges->RunScripts(pmerchant);
            pChanges->CreateCopyofList(pBarterContainer, pmerchant, false);
        }
    }
    TESObjectCELL* pcell = apActor->GetParentCell();
    if (pcell)
        pcell->FillBarterContainer(apActor, pBarterContainer);
}

// The aiIndex-th animated object that plays an idle.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00449040 XB1.2.1 ? PC1.2 0x00449220 PC1.1 0x00444B30 PC1.0 0x00444C80 XB1.0 ?.
TESObjectANIO* TESDataHandler::GetAnimObject(TESIdleForm* apIdle, SInt32 aiIndex)
{
    for (BSSimpleList<TESObjectANIO*>* paoList = &animObjects; paoList; paoList = paoList->m_pkNext)
    {
        TESObjectANIO* paniObj = paoList->m_item;
        if (!paniObj)
            break;
        if (paniObj->GetUsesIdle(apIdle))
        {
            if (!aiIndex)
                return paniObj;
            aiIndex--;
        }
    }
    return 0;
}

// Warns when a NIF file has no embedded textures exported ("NiRawImageData" present).
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00448E20 XB1.2.1 0x8216E9C8 PC1.2 0x00449000 PC1.1 0x00442FA0 PC1.0 0x004430D0 XB1.0 ?.
void TESDataHandler::CheckForNiRawImageData(char* pFilename)
{
    HANDLE hFile = CreateFileA(pFilename, GENERIC_READ, 1, 0, OPEN_EXISTING, 0x8000001, 0);
    if (hFile == INVALID_HANDLE_VALUE)
        return;
    DWORD uiSize = GetFileSize(hFile, 0);
    if (uiSize)
    {
        UInt8* pBuffer = (UInt8*)FormHeap_Allocate(uiSize);
        DWORD sizeRead;
        ReadFile(hFile, pBuffer, uiSize, &sizeRead, 0);
        if (sizeRead == uiSize && uiSize > 0xF)
        {
            for (UInt32 i = 0; i < uiSize - 0xF; i++)
            {
                if (pBuffer[i] == 'N' && pBuffer[i + 1] == 'i' && pBuffer[i + 2] == 'R' && pBuffer[i + 3] == 'a'
                    && pBuffer[i + 4] == 'w' && pBuffer[i + 5] == 'I' && pBuffer[i + 6] == 'm' && pBuffer[i + 7] == 'a'
                    && pBuffer[i + 8] == 'g' && pBuffer[i + 9] == 'e' && pBuffer[i + 10] == 'D' && pBuffer[i + 11] == 'a'
                    && pBuffer[i + 12] == 't' && pBuffer[i + 13] == 'a')
                {
                    Warning("Export \"%s\" again without textures embedded.\r\n", pFilename);
                    break;
                }
            }
        }
    }
    CloseHandle(hFile);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00446C20 XB1.2.1 ? PC1.2 0x00446EB0 PC1.1 0x00443140 PC1.0 0x00443270 XB1.0 ?.
void TESDataHandler::ClearLoadedFormCount()
{
    iFormsLoaded = 0;
}

// Stripped logger of the unused texture report (xor eax, eax; ret).
// Name src: inferred.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
int LogUnusedTexture(const char* apFile, const char* apFormat, ...);

// Follows load doors from a cell or worldspace to the first exterior it leads to.

// FUNCTION PC1.2.1 F0x0044D720 XB1.2.1 ? PC1.2 F0x0044D900 PC1.1 F0x00448AE0 PC1.0 F0x00448C40 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004D6760 XB1.2.1 ? PC1.2 F0x00446EC0 PC1.1 F0x004C1C90 PC1.0 F0x004CF5C0 XB1.0 ?.
// Name & args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x007C2A40 XB1.2.1 ? PC1.2 F0x008C00F0 PC1.1 F0x006E0F10 PC1.0 F0x00860EE0 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044EE00 XB1.2.1 0x82166AB0 PC1.2 0x0044EFE0 PC1.1 0x00448F10 PC1.0 0x00449080 XB1.0 ?.
TESWorldSpace* TESDataHandler::FindEntryPoint(TESForm* apStartSpace, NiPoint3& aOutCoord, BSSimpleList<TESObjectREFR*>* apOutDoorList)
{
    // GLOBAL PC1.2.1 0x00B33AC0 XB1.2.1 ? PC1.2 0x00B33AC0 PC1.1 0x00AED82C PC1.0 0x00AD77AC XB1.0 ? `TESDataHandler::FindEntryPoint'::`2'::iDepth. Name src: inferred
    static SInt32 iDepth = 0;
    // GLOBAL PC1.2.1 0x00B33AC4 XB1.2.1 ? PC1.2 0x00B33AC4 PC1.1 0x00AED830 PC1.0 0x00AD77B0 XB1.0 ? `TESDataHandler::FindEntryPoint'::`2'::checkedspaces. Name src: OR PDB
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A18360 XB1.2.1 ? PC1.2 0x00A18080 PC1.1 0x009EFF30 PC1.0 0x009DE8E0 XB1.0 ?.
    // GLOBAL PC1.2.1 0x00B33AD4 XB1.2.1 ? PC1.2 0x00B33AD4 PC1.1 0x00AED840 PC1.0 0x00AD77C0 XB1.0 ? `TESDataHandler::FindEntryPoint'::`2'::$S1. Name src: EXE
    static NiTPointerMap<TESForm*, bool> checkedspaces(0x25);
    TESWorldSpace* pfoundworld = 0;
    aOutCoord = NiPoint3::ZERO;
    if (!iDepth && apOutDoorList)
        apOutDoorList->RemoveAll();
    TESWorldSpace* pstartworld = dynamic_cast<TESWorldSpace*>(apStartSpace);
    TESObjectCELL* pstartint = dynamic_cast<TESObjectCELL*>(apStartSpace);
    if (!((pstartint && pstartint->GetInterior()) || (pstartworld && pstartworld->GetSmallWorld())))
        return 0;
    iDepth++;
    checkedspaces.SetAt(apStartSpace, true);
    BSSimpleList<TESObjectREFR*> doorlist;
    if (pstartint)
        pstartint->BuildTeleportDoorList(&doorlist);
    else
        pstartworld->BuildTeleportDoorList(&doorlist);
    BSSimpleList<TESObjectREFR*>* plist = &doorlist;
    while (plist)
    {
        TESObjectREFR* pref = plist->m_item;
        plist = plist->m_pkNext;
        if (pref && !pref->GetDelete() && !pref->GetDisabled())
        {
            DoorTeleportData* ptel = (DoorTeleportData*)pref->GetTeleport();
            TESWorldSpace* pDest = ptel->GetTeleportWorldSpace();
            if (pDest && !pDest->GetSmallWorld())
            {
                pfoundworld = pDest;
                aOutCoord = ptel->GetTeleportPosition();
                if (apOutDoorList)
                    apOutDoorList->AddHead(pref);
                break;
            }
        }
    }
    if (!pfoundworld)
    {
        plist = &doorlist;
        while (plist && !pfoundworld)
        {
            TESObjectREFR* pref = plist->m_item;
            plist = plist->m_pkNext;
            if (pref && !pref->GetDelete() && !pref->GetDisabled())
            {
                DoorTeleportData* ptel = (DoorTeleportData*)pref->GetTeleport();
                TESObjectCELL* ptelcell = ptel->GetTeleportCell();
                TESWorldSpace* ptelworld = ptel->GetTeleportWorldSpace();
                TESForm* ptelspace = 0;
                if (ptelcell && ptelcell->GetInterior())
                    ptelspace = ptelcell;
                else if (ptelworld && ptelworld->GetSmallWorld())
                    ptelspace = ptelworld;
                bool bVisited = false;
                if (!checkedspaces.GetAt(ptelspace, bVisited) || !bVisited)
                {
                    pfoundworld = TESDataHandler::FindEntryPoint(ptelspace, aOutCoord, apOutDoorList);
                    if (pfoundworld)
                    {
                        if (apOutDoorList) apOutDoorList->AddHead(pref);
                        break;
                    }
                }
            }
        }
    }
    iDepth--;
    if (!iDepth)
        checkedspaces.RemoveAll();
    doorlist.RemoveAll();
    return pfoundworld;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0044CD80 XB1.2.1 ? PC1.2 0x0044CF60 PC1.1 0x00444370 PC1.0 0x004444C0 XB1.0 ?.
void TESDataHandler::PrintTextureInfo(const NiTexturingProperty::Map* apMap, NiTriBasedGeom* apGeom, const char* apMapName,
    const char* apModel, bool abShader)
{
    if (!apMap)
        return;
    NiSourceTexture* pTexture = (NiSourceTexture*)NiObject::DynamicCast(&NiSourceTexture::ms_RTTI, apMap->GetTexture());
    if (!pTexture)
        return;
    UInt32 uiSize = ((NiDX9RenderedTextureData*)pTexture->GetRendererData())->m_uiMemorySize;
    LogUnusedTexture("TestModels - Unused Textures.xls", "%s\t%s\t%s\t%s\t%d\t%s\r\n", apMapName, apModel,
        apGeom->GetName(), pTexture->GetFilename(), uiSize,
        abShader ? "Shader" : "No Shader");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00447440 XB1.2.1 ? PC1.2 0x00447660 PC1.1 0x00443840 PC1.0 0x00443960 XB1.0 ?.
TESTopic* TESDataHandler::GetTopic(UInt32 aiSearchID)
{
    return dynamic_cast<TESTopic*>(GetFormByNumericID(aiSearchID));
}

// Finds a cell by editor ID: interiors first, then the cells of each worldspace.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004476B0 XB1.2.1 0x821672D8 PC1.2 0x004478C0 PC1.1 0x00443AC0 PC1.0 0x00443BE0 XB1.0 ?.
TESObjectCELL* TESDataHandler::GetCellByEditorID(const char* apEditorID)
{
    if (!apEditorID)
        return 0;
    SInt32 iCount = (SInt32)arrayInteriorCells.GetSize();
    for (SInt32 i = 0; i < iCount; i++)
    {
        TESObjectCELL* pCell = arrayInteriorCells.m_pBase[i];
        if (!_stricmp(pCell->GetFormEditorID(), apEditorID))
            return pCell;
    }
    for (BSSimpleList<TESWorldSpace*>* pWorldList = (BSSimpleList<TESWorldSpace*>*)&listWorldSpaces; pWorldList; pWorldList = pWorldList->m_pkNext)
    {
        if (pWorldList->m_item)
        {
            TESWorldSpace* pspace = pWorldList->m_item;
            TESObjectCELL* pCell = pspace->GetCellByEditorID(apEditorID);
            if (pCell)
                return pCell;
        }
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00447C50 XB1.2.1 0x821681F8 PC1.2 0x00447E60 PC1.1 0x00443CB0 PC1.0 0x00443E00 XB1.0 ?.
TESFile* TESDataHandler::GetListFile(char* pname)
{
    BSSimpleList<TESFile*>* pList = GetFileList();
    if (pname && pList)
    {
        do
        {
            if (!pList->GetItem())
                break;
            TESFile* pfile = pList->m_item;
            if (!_stricmp(pname, pfile->GetFilename()))
                return pfile;
            pList = pList->m_pkNext;
        } while (pList);
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044CDF0 XB1.2.1 0x8216E5A8 PC1.2 0x0044CFD0 PC1.1 0x004443E0 PC1.0 0x00444530 XB1.0 ?.
void TESDataHandler::CheckTexturesRecurse(NiAVObject* apObject, const char* apModel)
{
    if (!apObject)
        return;
    if (apObject->IsTriBasedGeom())
    {
        NiProperty* pShaderProp = apObject->GetProperty(NiProperty::SHADE);
        NiTexturingProperty* pTexturing =
            (NiTexturingProperty*)NiObject::DynamicCast(&NiTexturingProperty::ms_RTTI, apObject->GetProperty(NiProperty::TEXTURING));
        if (!pTexturing)
            return;
        PrintTextureInfo(pTexturing->GetDetailMap(), (NiTriBasedGeom*)apObject, "Detail Map", apModel, pShaderProp != 0);
        PrintTextureInfo(pTexturing->GetBumpMap(), (NiTriBasedGeom*)apObject, "Bump Map", apModel, pShaderProp != 0);
        PrintTextureInfo(pTexturing->GetGlowMap(), (NiTriBasedGeom*)apObject, "Glow Map", apModel, pShaderProp != 0);
        PrintTextureInfo(pTexturing->GetGlossMap(), (NiTriBasedGeom*)apObject, "Gloss Map", apModel, pShaderProp != 0);
        PrintTextureInfo(pTexturing->GetDarkMap(), (NiTriBasedGeom*)apObject, "Dark Map", apModel, pShaderProp != 0);
        UInt32 uindex = 0;
        if (pTexturing->GetDecalMapCount() > 0)
        {
            do
            {
                PrintTextureInfo(pTexturing->GetDecalMap(uindex), (NiTriBasedGeom*)apObject, "Decal Map", apModel, pShaderProp != 0);
                uindex++;
            } while (uindex < pTexturing->GetDecalMapCount());
        }
    }
    else if (apObject->IsNode())
    {
        NiNode* pNode = (NiNode*)apObject;
        UInt32 uiCount = pNode->GetArrayCount();
        for (UInt32 uindex = 0; uindex < uiCount; uindex++)
        {
            NiAVObject* pchild = pNode->GetAt(uindex);
            if (pchild)
                CheckTexturesRecurse(pchild, apModel);
        }
    }
}

// GLOBAL PC1.2.1 0x00B33ABC XB1.2.1 0x82AF1274 PC1.2 0x00B33ABC PC1.1 0x00AED758 PC1.0 0x00AD76D8 XB1.0 ?. Name src: OR PDB
TESWorldSpace* pLastFoundWorld;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004477F0 XB1.2.1 0x82167458 PC1.2 0x00447A00 PC1.1 0x00443BF0 PC1.0 0x00443D40 XB1.0 ?.
TESWorldSpace* TESDataHandler::GetWorldSpaceForCell(TESObjectCELL* apCell)
{
    if (pLastFoundWorld)
    {
        if (apCell->TESForm::GetQuestObject())
        {
            if (pLastFoundWorld->GetPersistentCell() == apCell)
                return pLastFoundWorld;
        }
        else if (pLastFoundWorld->GetCellFromCellCoord(apCell->GetDataX(), apCell->GetDataY()) == apCell)
            return pLastFoundWorld;
    }
    for (BSSimpleList<TESWorldSpace*>* node = &listWorldSpaces; node; )
    {
        TESWorldSpace* pWorld = (TESWorldSpace*)node->m_item;
        node = node->m_pkNext;
        if (pWorld)
        {
            TESObjectCELL* pCell;
            if (apCell->TESForm::GetQuestObject())
            {
                pLastFoundWorld = pWorld;
                pCell = pWorld->GetPersistentCell();
            }
            else
            {
                pLastFoundWorld = pWorld;
                pCell = pWorld->GetCellFromCellCoord(apCell->GetDataX(), apCell->GetDataY());
            }
            if (pCell == apCell)
                return pWorld;
        }
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00447130 XB1.2.1 ? PC1.2 0x00447350 PC1.1 0x004436B0 PC1.0 0x004437D0 XB1.0 ?.
void TESDataHandler::CloseAllTES()
{
    for (BSSimpleList<TESFile*>* pList = GetFileList(); pList; pList = pList->m_pkNext)
    {
        TESFile* pfile = pList->m_item;
        if (!pfile)
            break;
        pfile->CloseTES();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00446A40 XB1.2.1 0x82166E00 PC1.2 0x00446CE0 PC1.1 0x00441B30 PC1.0 0x00441BB0 XB1.0 ?.
void TESDataHandler::EnumReferencesCloseToRef(TESObjectREFR* apRef, float afRadius1, const NiPoint3& aPoint2, float afRadius2,
    bool (*apfnEnumFunc)(TESObjectREFR*, intptr_t), intptr_t aiEnumData)
{
    if (!apRef)
        return;
    TESObjectCELL* pint = apRef->GetParentCell();
    if (pint && !pint->GetInterior())
        pint = 0;
    TESWorldSpace* pworld = apRef->GetWorldSpace();
    if (pint)
        TESObjectCELL::EnumReferencesCloseToPointFromInterior(pint, apRef->GetLocationOnReference(), afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData);
    else if (pworld)
        pworld->EnumReferencesCloseToPoint(apRef->GetLocationOnReference(), afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData);
}

#ifdef XENON
// Adds the downloaded plugins to the file list; a downloaded master first clears the list. Returns the
// number of files added.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8216F2C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UInt32 TESDataHandler::Unk_8216F2C0()
{
    UInt32 uiAdded = 0;
    for (BSSimpleList<FileData*>* pNode = &XGamerProfile::Instance()->m_DownloadedContent; pNode && !pNode->IsEmpty();
         pNode = pNode->m_pkNext)
    {
        DWORD dwState = XContentGetDeviceState(pNode->m_item->pContentData->DeviceID, 0);
        if (pNode->m_item->pFilename && !dwState)
        {
            char acExt[0x110];
            char acDir[0x110];
            char acName[0x110];
            _splitpath(pNode->m_item->pFilename, 0, acDir, acName, acExt);
            if (!_stricmp(acExt, ".esm"))
            {
                this->bHasDownloadedMaster = true;
                break;
            }
        }
    }
    if (this->bHasDownloadedMaster)
    {
        this->iNumCompile = 0;
        this->bClearingData = true;
        memset(this->pFileIndex, 0, sizeof(this->pFileIndex));
        this->pActiveFile = 0;
        this->listFiles.DeleteAll();
        this->bClearingData = false;
    }
    for (BSSimpleList<FileData*>* pNode = &XGamerProfile::Instance()->m_DownloadedContent; pNode && !pNode->IsEmpty();
         pNode = pNode->m_pkNext)
    {
        DWORD dwState = XContentGetDeviceState(pNode->m_item->pContentData->DeviceID, 0);
        if (pNode->m_item->pFilename && !dwState)
        {
            char acExt[0x110];
            char acDir[0x110];
            char acName[0x110];
            _splitpath(pNode->m_item->pFilename, 0, acDir, acName, acExt);
            if (!_stricmp(acExt, ".esp") || !_stricmp(acExt, ".esm"))
            {
                char acFileName[0x110];
                strcpy(acFileName, acName);
                strcat(acFileName, acExt);
                TESFile* pFile = new TESFile(acDir, acFileName, NiFile::READ_ONLY);
                if (pFile->m_pFile)
                    pFile->m_pFile->SetDevice(*pNode->m_item->pContentData);
                pFile->CloseTES();
                pFile->m_Flags |= 4;
                this->listFiles.AddTail(pFile);
                uiAdded++;
            }
        }
    }
    return uiAdded;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82168260 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool TESDataHandler::Unk_82168260(TESFile* apFile)
{
    BSSimpleList<TESFile*>* pPrev = 0;
    for (BSSimpleList<TESFile*>* pNode = &listFiles; pNode && pNode->m_item; pNode = pNode->m_pkNext)
    {
        if (apFile == pNode->m_item)
        {
            BSSimpleList<TESFile*>* pNext = pNode->m_pkNext;
            if (!pNext && pPrev)
                pPrev->Remove(apFile);
            else if (pNext)
            {
                pNode->m_pkNext = pNext->m_pkNext;
                pNode->m_item = pNext->m_item;
                delete pNext;
            }
            else
                pNode->m_item = 0;
            if (apFile)
                delete apFile;
            return true;
        }
        pPrev = pNode;
    }
    return false;
}

// Xbox only: opens the title-update plugin and compiles just it into the loaded data. Reads the
// pDataHandler global for the auto-calc update.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8216F5E0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESDataHandler::LoadUpdatePlugin()
{
    TESFile* pFile = new TESFile("update:\\", "update.esp", (NiFile::OpenMode)0);
    if (pFile->OpenTES((NiFile::OpenMode)0, false))
    {
        pFile->SetChecked(true);
        this->GetFileList()->Append(pFile);
        TLS_BYTE(0x185) = 0;
        this->CompileFiles(false, true);
        this->FixAllScriptIDs();
        TLS_BYTE(0x185) = 1;
        g_processManager.InitPackageLocations();
        pDataHandler->UpdateAutoCalcNPCs();
    }
    else
        delete pFile;
}
#endif

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00447300 XB1.2.1 0x82166EF0 PC1.2 0x00447520 PC1.1 0x00441BD0 PC1.0 0x00441C50 XB1.0 ?.
void TESDataHandler::UpdateAutoCalcNPCs()
{
    for (TESObject* pobj = pObjectList->GetFirst(); pobj; pobj = pobj->GetNext())
    {
        TESNPC* pnpc = dynamic_cast<TESNPC*>(pobj);
        if (pnpc && pnpc->GetMatchesPCLevel())
            pnpc->InitValues(false);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00447350 XB1.2.1 0x82166F70 PC1.2 0x00447570 PC1.1 0x00443750 PC1.0 0x00443870 XB1.0 ?.
BirthSign* TESDataHandler::GetBirthSign(UInt32 aiSearchID)
{
    return dynamic_cast<BirthSign*>(GetFormByNumericID(aiSearchID));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004473F0 XB1.2.1 0x82167050 PC1.2 0x00447610 PC1.1 0x004437F0 PC1.0 0x00443910 XB1.0 ?.
TESSound* TESDataHandler::GetSound(UInt32 aiSearchID)
{
    return dynamic_cast<TESSound*>(GetFormByNumericID(aiSearchID));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004474D0 XB1.2.1 0x82167130 PC1.2 0x004476F0 PC1.1 0x004438D0 PC1.0 0x004439F0 XB1.0 ?.
TESGlobal* TESDataHandler::GetGlobal(const char* apGlobalID)
{
    if (!listGlobals.IsEmpty())
    {
        for (BSSimpleList<TESForm*>* pList = (BSSimpleList<TESForm*>*)&listGlobals; pList; pList = pList->m_pkNext)
        {
            TESForm* pForm = pList->m_item;
            if (pForm && !_stricmp(pForm->GetFormEditorID(), apGlobalID))
                return (TESGlobal*)pForm;
        }
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00447DB0 XB1.2.1 0x82168E38 PC1.2 0x00447FC0 PC1.1 0x00443E10 PC1.0 0x00443F60 XB1.0 ?.
void TESDataHandler::SetMasterFileLargeBuffer(SInt32 aiLargeBuffer)
{
    for (BSSimpleList<TESFile*>* pList = GetFileList(); pList; pList = pList->m_pkNext)
    {
        if (!pList->GetItem())
            break;
        TESFile* pfile = pList->m_item;
        if (pfile->GetMaster())
            pfile->ChangeBufferSize(aiLargeBuffer);
    }
}

// FUNCTION PC1.2.1 0x00446D00 XB1.2.1 ? PC1.2 0x00446F20 PC1.1 0x00443150 PC1.0 0x00443280 XB1.0 ?.

static inline bool IsSaveFlag12Set()
{
    return pSaveLoadGame && pSaveLoadGame->GetReconstructingObjects();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00448C60 XB1.2.1 0x8216AFE0 PC1.2 0x00448E70 PC1.1 0x00442E70 PC1.0 0x00442FA0 XB1.0 ?.
bool TESDataHandler::FormGroupLoadsInGame(TESFile* apFile, FORM* apFormGroup)
{
    bool bResult = true;
    if (apFile && !apFile->GetMaster() && !IsSaveFlag12Set())
        return true;
    if (apFormGroup)
    {
        UInt32 uiType = apFormGroup->iFormID;
        if (uiType >= 4 && (uiType <= 5 || uiType == 9))
            bResult = false;
        else if (IsSaveFlag12Set())
        {
            switch (TESForm::GetFormTypeFromFormString(apFormGroup->flags))
            {
            case GMST_ID:
            case CLAS_ID:
            case HAIR_ID:
            case EYES_ID:
            case RACE_ID:
            case SOUN_ID:
            case SKIL_ID:
            case MGEF_ID:
            case SCPT_ID:
            case LTEX_ID:
            case ENCH_ID:
            case SPEL_ID:
            case BSGN_ID:
            case ACTI_ID:
            case CONT_ID:
            case DOOR_ID:
            case INGR_ID:
            case STAT_ID:
            case GRAS_ID:
            case TREE_ID:
            case FLOR_ID:
            case FURN_ID:
            case LVLC_ID:
            case ALCH_ID:
            case SBSP_ID:
            case LVLI_ID:
            case WTHR_ID:
            case CLMT_ID:
            case REGN_ID:
            case DIAL_ID:
            case INFO_ID:
            case IDLE_ID:
            case PACK_ID:
            case CSTY_ID:
            case LSCR_ID:
            case LVSP_ID:
            case ANIO_ID:
            case WATR_ID:
            case EFSH_ID:
            case TOFT_ID:
                bResult = false;
            }
        }
    }
    return bResult;
}

// The first argument is the editor ID of the new cell.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004471D0 XB1.2.1 0x82166958 PC1.2 0x004473F0 PC1.1 0x00441A00 PC1.0 0x00441A80 XB1.0 ?.
TESObjectCELL* TESDataHandler::NewCell(char* apName, SInt32 aiX, SInt32 aiY, TESWorldSpace* apWorldSpace)
{
    TESObjectCELL* pResult;
    if (!apWorldSpace)
        pResult = 0;
    else
    {
        TESObjectCELL* pCell = new TESObjectCELL;
        pResult = pCell;
        UInt32 icellID = pSaveLoadGame->GetCreatedExteriorCellFormID(apWorldSpace->GetFormID(), aiX, aiY);
        if (icellID)
            pCell->SetFormID(icellID, true);
        if (apName)
            pCell->SetFormEditorID(apName);
        pCell->SetInterior(false);
        pCell->SetCellFlags(2);
        pCell->CreateCellData();
        pCell->SetDataCoord(aiX, aiY);
        if (!apWorldSpace->AddCell(pCell))
        {
            if (pCell)
                delete pCell;
            return 0;
        }
        bool brestoreLoading = pSaveLoadGame->GetLoading();
        pSaveLoadGame->SetLoading(!brestoreLoading);
        pCell->InitItem();
        pSaveLoadGame->SetLoading(brestoreLoading);
    }
    return pResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00447550 XB1.2.1 ? PC1.2 F0x005E10C0 PC1.1 F0x005D5BE0 PC1.0 F0x005D5D30 XB1.0 ?.
UInt32 TESDataHandler::GetInteriorCellCount()
{
    return arrayInteriorCells.GetEffectiveSize();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0044D610 XB1.2.1 0x8216F118 PC1.2 0x0044D7F0 PC1.1 0x00444A20 PC1.0 0x00444B70 XB1.0 ?.
void TESDataHandler::SortAllList()
{
    // Bubble sort by name.
    BSSimpleList<TESClass*>* pClassList = &listClasses;
    SInt32 iCount = pClassList->ItemsInList();
    if (iCount - 1 > 0)
    {
        SInt32 iPasses = iCount - 1;
        do
        {
            for (BSSimpleList<TESClass*>* pList = pClassList; pList; pList = pList->m_pkNext)
            {
                TESClass* pA = pList->m_item;
                if (!pA)
                    break;
                if (!pList->m_pkNext)
                    continue;
                TESClass* pB = pList->m_pkNext->m_item;
                if (!pB)
                    continue;
                if (_mbsicmp((const unsigned char*)pA->GetFullName(), (const unsigned char*)pB->GetFullName()) > 0)
                {
                    pList->m_item = pB;
                    pList->m_pkNext->m_item = pA;
                }
            }
        } while (--iPasses);
    }
    // Bubble sort by name.
    BSSimpleList<TESRace*>* pracelist = &listRaces;
    iCount = 0;
    for (BSSimpleList<TESRace*>* pList = pracelist; pList; pList = pList->m_pkNext)
    {
        if (pList->m_item)
            iCount++;
    }
    if (iCount - 1 > 0)
    {
        SInt32 iPasses = iCount - 1;
        do
        {
            for (BSSimpleList<TESRace*>* pList = pracelist; pList; pList = pList->m_pkNext)
            {
                TESRace* pA = pList->m_item;
                if (!pA)
                    break;
                if (!pList->m_pkNext)
                    continue;
                TESRace* pB = pList->m_pkNext->m_item;
                if (!pB)
                    continue;
                if (_mbsicmp((const unsigned char*)pA->GetFullName(), (const unsigned char*)pB->GetFullName()) > 0)
                {
                    pList->m_item = pB;
                    pList->m_pkNext->m_item = pA;
                }
            }
        } while (--iPasses);
    }
}

// Form types whose models the model test checks, in the order of objectLabel.
// GLOBAL PC1.2.1 0x00B081AC XB1.2.1 ? PC1.2 0x00B081AC PC1.1 0x00AC9558 PC1.0 0x00AB3F58 XB1.0 ?. Name src: inferred
UInt8 g_aucModelTestFormTypes[0x24] = { 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 33, 35, 36, 37, 16, 15, 40, 43, 39, 38, 34, 31, 32, 10, 14, 62, 63, 64, 65, 66, 41, 67, 42 };

// Tests the model of every base object: reports objects without a model and models missing from the archives,
// and with the test load or collision check settings (or abLoad) loads each model on a temporary reference,
// reports its textures and logs its collision statistics to "TestModels - Collision Info.xls".
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042BDE0 XB1.2.1 ? PC1.2 0x0042BB80 PC1.1 0x0042A3A0 PC1.0 0x0042A4F0 XB1.0 ?.
CPP_INLINE FileFinder::FILE_LOCATION FileFinder::Locate(const char* apName, char* apFilePath, UInt32 aiFlags, UInt32 aiArchiveType)
{
    if (FileFinder::pFinder)
    {
        return FileFinder::pFinder->Exist(apName, apFilePath, aiFlags, aiArchiveType);
    }
    return NOTFOUND;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044E720 XB1.2.1 0x8216DDE0 PC1.2 0x0044E900 PC1.1 0x00448170 PC1.0 0x004482D0 XB1.0 ?.
void TESDataHandler::CheckModels(bool abUpdateBounds)
{
    if (bFileSkipModelChecks.uValue.b)
        return;
    bCheckingModels = 1;
    if (bFileTestLoad.uValue.b)
        appMain->RenderMenuBackground();
    if (bFileCheckModelCollision.uValue.b)
        LogUnusedTexture("TestModels - Collision Info.xls",
            "Model\tModel Bound\tDisplay Triangle Count\tConvex Vertices Count\tConvex Vertices / Size Ratio\tConvex Vertices / Display Geometry Ratio\tTriangle Collection Count\tTriangle Collection / Size Ratio\tTriangle Collection / Display Geometry Ratio");
    TESObject* obj = pObjectList->GetFirst();
    SInt32 iLoaded = 0;
    for (; obj; obj = obj->GetNext())
    {
        if ((UInt8)(obj->GetFormFlags() >> 5) & 1)
            continue;
        SInt32 iType;
        for (iType = 0; 0x24 > iType; iType++)
        {
            if (g_aucModelTestFormTypes[iType] == obj->GetFormType())
                break;
        }
        if (iType < 0x24)
        {
            bool skip = false;
            if (obj->IsMarker())
                skip = true;
            TESModel* pmodel = dynamic_cast<TESModel*>(obj);
            TESBoundObject* pboundObj = dynamic_cast<TESBoundObject*>(obj);
            TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>(obj);
            SInt32 iModels;
            if (pmodel)
                iModels = 1;
            else
            {
                iModels = pbipedModel ? 4 : 0;
                if (!iModels)
                    continue;
            }
            do
            {
                if (pbipedModel)
                {
                    switch (iModels)
                    {
                    case 1:
                        pmodel = pbipedModel->GetWorldTESModel(SEX_MALE);
                        break;
                    case 2:
                        pmodel = pbipedModel->GetWorldTESModel(SEX_FEMALE);
                        break;
                    case 3:
                        pmodel = pbipedModel->GetBipedTESModel(SEX_MALE);
                        break;
                    case 4:
                        pmodel = pbipedModel->GetBipedTESModel(SEX_FEMALE);
                        break;
                    }
                }
                if (skip)
                    continue;
                if (pmodel->cModel.Length())
                {
                    char fname[0x104];
                    if (iType == 0xC)
                        sprintf(fname, "Trees\\%s", pmodel->GetModel());
                    else
                        sprintf(fname, "Meshes\\%s", pmodel->GetModel());
                    if (!FileFinder::Locate(fname, 0, 0, (UInt32)-1))
                    {
                        if (bFileGoneMessage.uValue.b)
                        {
                            char adrive[3];
                            char adir[0x104];
                            char afile[0x200];
                            char aext[0x100];
                            _splitpath(pmodel->GetModel(), adrive, adir, afile, aext);
                            sprintf(fname, "x%s", afile);
                            strcpy(afile, fname);
                            sprintf(fname, "Meshes\\%s", adir);
                            strcpy(adir, fname);
                            _makepath(fname, adrive, adir, afile, aext);
                            if (!FileFinder::Locate(fname, 0, 0, (UInt32)-1))
                                Warning("Model \"%s\" not found for %s \"%s\".", pmodel->GetModel(), objectLabel[iType],
                                    obj->GetFormEditorID());
                            else
                                CheckForNiRawImageData(fname);
                        }
                        continue;
                    }
                    if (!pboundObj)
                        continue;
                    if (!bFileTestLoad.uValue.b && !abUpdateBounds && !bFileCheckModelCollision.uValue.b)
                        continue;
                    char ucMessage[0x104];
                    sprintf(ucMessage, "Loading \"%s\" for %s \"%s\".", pmodel->GetModel(), objectLabel[iType],
                        pboundObj->GetFormEditorID());
                    Interface::PrintLine(ucMessage);
                    appMain->Swap();
                    TESObjectREFR* pref;
                    if (pboundObj->GetFormType() == NPC__ID)
                        pref = new Character();
                    else if (pboundObj->GetFormType() == CREA_ID)
                        pref = new Creature();
                    else
                        pref = new TESObjectREFR();
                    pref->SetObjectReference(pboundObj);
                    ENUM_FORM_ID eType = (ENUM_FORM_ID)pboundObj->GetFormType();
                        if (eType >= NPC__ID && eType <= CREA_ID)
                    {
                        if (!bFileCheckModelCollision.uValue.b || bFileTestLoad.uValue.b || abUpdateBounds)
                        {
                            pModelLoader->QueueReference(pref, IO_TASK_PRIORITY_CRITICAL);
        #if OBLIVION_VERSION < OBLIVION_1_2_0214
                            pModelLoader->LoadQueuedPriority(0x46, false);
        #else
                            pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW);
        #endif
                        }
                    }
                    else
                        pref->Load3D();
                    if (pref->Get3D())
                        CheckTexturesRecurse(pref->Get3D(), pmodel->GetModel());
                    if (bFileCheckModelCollision.uValue.b && pboundObj->GetFormType() != NPC__ID && pboundObj->GetFormType() != CREA_ID)
                    {
                        SInt32 iconvexVerticesCount = 0;
                        SInt32 iMopp = 0;
                        TESHavokUtilities::InspectHavokObjects(pref->Get3D(), iconvexVerticesCount, iMopp);
                        float fradius = pmodel->GetModelBoundSize();
                        SInt32 itriangleCount = 0;
                        if (tes)
                            itriangleCount = tes->GetFaceCount(NiDynamicCast(NiNode, pref->Get3D()), true);
                        LogUnusedTexture("TestModels - Collision Info.xls", "%s\t%.2f\t%i\t%i\t%.2f\t%.2f\t%i\t%.2f\t%.2f",
                            pmodel->GetModel(), fradius, itriangleCount, iconvexVerticesCount, (float)iconvexVerticesCount / fradius,
                            (float)iconvexVerticesCount / (float)itriangleCount, iMopp, (float)iMopp / fradius, (float)iMopp / (float)itriangleCount);
                    }
                    delete pref;
                    if (iLoaded++ > 0x14)
                    {
                        tes->CleanUpUnusedTextures(false);
                        iLoaded = 0;
                    }
                }
                else if (iType != 0xE && iType != 8 && bFileNeededMessage.uValue.b)
                    Warning("No model selected for %s \"%s\".", objectLabel[iType], obj->GetFormEditorID());
            } while (--iModels);
        }
        else
            Warning("Object \"%s\" invalid type.", obj->GetFormEditorID());
    }
    bCheckingModels = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00447050 XB1.2.1 0x82165560 PC1.2 0x00447270 PC1.1 0x00441920 PC1.0 0x004419A0 XB1.0 ?.
bool TESDataHandler::LoadForm(TESForm* pForm, TESFile* pFile)
{
    bool master = (pForm->GetMaster()) ? true : false;
    bool success = pForm->Load(pFile);
    if (!master)
        pForm->SetMaster(pFile->GetMaster());
    else
        pForm->SetMaster(true);
    if (pFile->GetActive())
        pForm->SetAltered(true);
    return success;
}

extern void (Error)(const char* format, ...);

void (Error)(const char* format, ...);

// Selection-sorts the interior cells by editor ID. Editor IDs are compiled out of this build, so both names
// are the empty string.
// Name src: EXE.
// FUNCTION PC1.2.1 F0x005A56F0 XB1.2.1 ? PC1.2 F0x005A5560 PC1.1 F0x0048D6E0 PC1.0 F0x0048DA00 XB1.0 ?.
template <>
void NiTLargeArray<TESObjectCELL*>::Compact()
{
    if (m_uiESize == m_uiSize)
        return;
    if (m_uiESize)
    {
        UInt32 j = 0;
        for (UInt32 i = 0; i < m_uiSize; i++)
        {
            TESObjectCELL* element = m_pBase[i];
            if (element != 0)
            {
                if (m_pBase[j] != element)
                    m_pBase[j] = element;
                j++;
            }
        }
    }
    TESObjectCELL** pSaveBase = m_pBase;
    m_uiSize = m_uiESize;
    m_uiMaxSize = m_uiSize;
    if (m_uiMaxSize > 0)
    {
        m_pBase = new TESObjectCELL*[m_uiMaxSize];
        for (UInt32 i = 0; i < m_uiSize; i++)
            m_pBase[i] = pSaveBase[i];
    }
    else
        m_pBase = 0;
    delete[] pSaveBase;
}

// Removes a form from the data handler: an interior cell from the cell array (an exterior one from its worldspace),
// a topic info from its topic, a list form from its type list, any other object from the object list.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00449D20 XB1.2.1 0x82165DB8 PC1.2 0x00449F00 PC1.1 0x004456E0 PC1.0 0x00445810 XB1.0 ?.
void TESDataHandler::ReleaseForm(TESForm* pKill)
{
    if (!pKill)
        return;
    switch (pKill->GetFormType())
    {
    case CELL_ID:
    {
        TESObjectCELL* pKillForm = dynamic_cast<TESObjectCELL*>(pKill);
        if (!pKillForm)
            return;
        if (pKillForm->GetInterior())
        {
            for (SInt32 i = 0; (SInt32)i < (SInt32)arrayInteriorCells.GetSize(); i++)
            {
                if (arrayInteriorCells.m_pBase[i] == pKillForm)
                {
                    TESIdleForm* pNone = 0;
                    ((NiFormArray*)&arrayInteriorCells)->SetAt(i, pNone);
                    ((NiFormArray*)&arrayInteriorCells)->Compact();
                    return;
                }
            }
            return;
        }
        TESWorldSpace* pWorld = GetWorldSpaceForCell(pKillForm);
        if (!pWorld)
        {
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESDataHandler.cpp", 929);
            return;
        }
        pWorld->ReleaseCell(pKillForm);
        return;
    }
    case QUST_ID: listQuests.Remove(dynamic_cast<TESQuest*>(pKill)); return;
    case DIAL_ID: listTopics.Remove(dynamic_cast<TESTopic*>(pKill)); return;
    case INFO_ID:
    {
        TESTopicInfo* pinfo = dynamic_cast<TESTopicInfo*>(pKill);
        if (!pinfo)
            return;
        TESTopic* ptopic = TESTopic::GetOwnerTopic(pinfo);
        if (!ptopic)
        {
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESDataHandler.cpp", 958);
            return;
        }
        pinfo->RemoveInfoFromTopic(ptopic);
        return;
    }
    case SCPT_ID: listScripts.Remove(dynamic_cast<Script*>(pKill)); return;
    case FACT_ID: listFactions.Remove(dynamic_cast<TESFaction*>(pKill)); return;
    case CLAS_ID: listClasses.Remove(dynamic_cast<TESClass*>(pKill)); return;
    case HAIR_ID: listHair.Remove(dynamic_cast<TESHair*>(pKill)); return;
    case EYES_ID: listEyes.Remove(dynamic_cast<TESEyes*>(pKill)); return;
    case RACE_ID: listRaces.Remove(dynamic_cast<TESRace*>(pKill)); return;
    case LTEX_ID: listLandTexts.Remove(dynamic_cast<TESLandTexture*>(pKill)); return;
    case SOUN_ID: listSounds.Remove(dynamic_cast<TESSound*>(pKill)); return;
    case GLOB_ID: listGlobals.Remove(dynamic_cast<TESGlobal*>(pKill)); return;
    case BSGN_ID: listBirthSigns.Remove(dynamic_cast<BirthSign*>(pKill)); return;
    case CLMT_ID: listClimates.Remove(dynamic_cast<TESClimate*>(pKill)); return;
    case WTHR_ID: listWeather.Remove(dynamic_cast<TESWeather*>(pKill)); return;
    case WRLD_ID: listWorldSpaces.Remove(dynamic_cast<TESWorldSpace*>(pKill)); return;
    case PACK_ID: listPackages.Remove(dynamic_cast<TESPackage*>(pKill)); return;
    case SPEL_ID: listSpellItems.Remove(dynamic_cast<SpellItem*>(pKill)); return;
    case ENCH_ID: listEnchantmentItems.Remove(dynamic_cast<EnchantmentItem*>(pKill)); return;
    case CSTY_ID: listCombatStyles.Remove(dynamic_cast<TESCombatStyle*>(pKill)); return;
    case LSCR_ID: listLoadScreens.Remove(dynamic_cast<TESLoadScreen*>(pKill)); return;
    case WATR_ID: listWater.Remove(dynamic_cast<TESWaterForm*>(pKill)); return;
    case ANIO_ID: animObjects.Remove(dynamic_cast<TESObjectANIO*>(pKill)); return;
    case EFSH_ID: listEffectShaders.Remove(dynamic_cast<TESEffectShader*>(pKill)); return;
    default:
    {
        TESObject* pObject = dynamic_cast<TESObject*>(pKill);
        if (!pObject)
            return;
        pObjectList->lnk_Remove(pObject);
        pObject->SetObjectList(0);
        return;
    }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00447580 XB1.2.1 0x821671D8 PC1.2 0x00447790 PC1.1 0x00443980 PC1.0 0x00443AA0 XB1.0 ?.
void TESDataHandler::SortInteriorCells()
{
    arrayInteriorCells.Compact();
    int icellCount = (int)arrayInteriorCells.GetEffectiveSize();
    for (int iouter = 0; iouter < icellCount - 1; iouter++)
    {
        TESObjectCELL* poutterCell = arrayInteriorCells.m_pBase[iouter];
        TESObjectCELL* pcurrentCell = poutterCell;
        int icurrent = iouter;
        for (int iinner = iouter + 1; iinner < icellCount; iinner++)
        {
            TESObjectCELL* pinnerCell = arrayInteriorCells.m_pBase[iinner];
            if (!pcurrentCell)
            {
                pcurrentCell = pinnerCell; icurrent = iinner;
            }
            else if (pinnerCell && _stricmp("", "") < 0)
            {
                pcurrentCell = pinnerCell;
                icurrent = iinner;
            }
        }
        if (pcurrentCell && pcurrentCell != poutterCell)
        {
            arrayInteriorCells.SetAt(iouter, pcurrentCell);
            arrayInteriorCells.SetAt(icurrent, poutterCell);
        }
    }
}

// Finds the worldspace holding the exterior cell with this editor ID by scanning the WRLD group of every loaded file,
// and returns the cell grid coordinates from its XCLC chunk.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004478B0 XB1.2.1 0x821675B0 PC1.2 0x00447AC0 PC1.1 0x00441C50 PC1.0 0x00441CE0 XB1.0 ?.
TESWorldSpace* TESDataHandler::GetExtCellDataFromFileByEditorID(const char* apCellID, SInt32& aiOutX, SInt32& aiOutY)
{
    TESWorldSpace* pcellworld = 0;
    aiOutX = 0;
    aiOutY = 0;
    if (apCellID && *apCellID)
    {
        for (SInt32 i = 0; i < iNumCompile; i++)
        {
            TESFile* pfile = pFileIndex[i];
            if (!pfile || !pfile->OpenTES(NiFile::READ_ONLY, false))
                continue;
            bool bfound = false;
            FORM* pFORM = pfile->GetFormData();
            while (pFORM && !bfound)
            {
                bool badvanced;
                if (pFORM->form == formEnumString[2].iFormString)
                {
                    if (pFORM->iFormID == 0 && pFORM->flags == formEnumString[53].iFormString)
                    {
                        bfound = true;
                        badvanced = pfile->NextForm(true);
                    }
                    else
                        badvanced = pfile->NextGroup();
                }
                else
                    badvanced = pfile->NextForm(true);
                pFORM = badvanced ? pfile->GetFormData() : 0;
            }
            if (bfound)
            {
                bfound = false;
                pFORM = pfile->GetFormData();
                while (pFORM && !bfound)
                {
                    UInt32 uiType = pFORM->form;
                    if (uiType == formEnumString[53].iFormString)
                    {
                        UInt32 iformID = pFORM->iFormID;
                        TESFile* pformfile = pfile->GetIndexFile((iformID >> 24) + 1);
                        if (!pformfile)
                            pformfile = pfile;
                        iformID = ((UInt32)pformfile->GetCompileIndex() << 24) | (iformID & 0xFFFFFF);
                        pcellworld = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(iformID));
                    }
                    else if (uiType == formEnumString[48].iFormString)
                    {
                        CHUNK_ID chunk = pfile->GetTESChunk();
                        if (chunk == EDID_ID)
                        {
                            UInt32 uiSize = pfile->GetChunkSize() + 1;
                            char* pfileID = (char*)g_formHeap.AllocateMemory(uiSize, 1);
                            memset(pfileID, 0, uiSize);
                            pfile->GetChunkData(pfileID, 0);
                            if (!_stricmp(pfileID, apCellID))
                            {
                                bfound = true;
                                do
                                {
                                    if (chunk == XCLC_ID)
                                    {
                                        EXTERIOR_DATA data;
                                        memset(&data, 0, sizeof(data));
                                        pfile->GetChunkData(&data, sizeof(data));
                                        aiOutX = data.iCellX;
                                        aiOutY = data.iCellY;
                                        break;
                                    }
                                    if (!pfile->NextChunk())
                                        break;
                                    chunk = pfile->GetTESChunk();
                                } while (chunk);
                            }
                            g_formHeap.FreeIfNotNull(pfileID);
                        }
                    }
                    else if (uiType == formEnumString[2].iFormString)
                    {
                        bool bClose = false;
                        switch (pFORM->iFormID)
                        {
                        case 0:
                            if (pFORM->flags != formEnumString[53].iFormString)
                            {
#if OBLIVION_VERSION < OBLIVION_1_1_425
                                BS_ASSERT_LINE(TESForm::GetFormTypeFromFormString(pFORM->flags) > WRLD_ID, "C:\Projects\tes4\TES Shared\TESDataHandler.cpp", 3362);
#else
                                TESForm::GetFormTypeFromFormString(pFORM->flags);
#endif
                                bClose = true;
                            }
                            break;
                        case 1:
                        case 4:
                        case 5:
                            break;
                        case 6:
                            pFORM = pfile->NextGroup() ? pfile->GetFormData() : 0;
                            continue;
                        default:
                            BS_ASSERT_FAIL("C:\Projects\tes4\TES Shared\TESDataHandler.cpp", 3362);
                            bClose = true;
                            break;
                        }
                        if (bClose)
                            break;
                    }
                    else if (uiType != formEnumString[56].iFormString)
                        break;
                    if (!pfile->NextForm(true))
                        break;
                }
            }
            pfile->CloseTES();
            if (bfound)
                break;
            pcellworld = 0;
        }
    }
    return pcellworld;
}

__declspec(noreturn) void ThrowVectorLengthError();
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fPotionT3RetMagMult;
extern SettingT<GameSettingCollection> fPotionT3AleMagMult;
extern SettingT<GameSettingCollection> fPotionT3CalMagMult;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fSneakBootWeightMult;
extern SettingT<GameSettingCollection> fSneakBootWeightBase;
extern SettingT<GameSettingCollection> fSneakTargetInCombatBonus;
extern SettingT<GameSettingCollection> fSneakRunningMult;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fSneakSkillMult;
extern SettingT<GameSettingCollection> fSneakTargetAttackBonus;
extern SettingT<GameSettingCollection> fSneakSwimmingLightMult;
extern SettingT<GameSettingCollection> fSneakSleepBonus;
extern SettingT<GameSettingCollection> fSneakBaseValue;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bFileSkipIconChecks;
extern SettingT<INISettingCollection> bFileShowIcons;
extern SettingT<INISettingCollection> bFileShowTextures;
extern SettingT<GameSettingCollection> fDebrisMinExtent;
extern SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed;
extern SettingT<INISettingCollection> iHavokUpdateType;
extern SettingT<INISettingCollection> bAddBipedWhenKeyframed;
extern SettingT<INISettingCollection> iMaxPicks;
extern SettingT<INISettingCollection> fChaseDeltaMult;
extern SettingT<INISettingCollection> iEntityBatchRemoveRate;
extern SettingT<INISettingCollection> fHavokMoveLimitMass;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> iInteriorBufferSize;
extern SettingT<INISettingCollection> iExteriorBufferSize;
extern SettingT<INISettingCollection> sSurfaceTexture;
extern SettingT<GameSettingCollection> sPlural;
extern SettingT<GameSettingCollection> sRemoveItemfromInventory;
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
extern SettingT<GameSettingCollection> fPotionT1MagMult;
extern SettingT<GameSettingCollection> fPotionT1RetMagMult;
extern SettingT<GameSettingCollection> fPotionT1RetDurMult;
extern SettingT<GameSettingCollection> fPotionT1CalMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleDurMult;
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fMagicDurMagBaseCostMult;
extern SettingT<GameSettingCollection> fWeatherTransMax;
extern SettingT<GameSettingCollection> fWeatherTransMin;
extern SettingT<GameSettingCollection> fWeatherTransAccel;

class NiAVObject;
class TESObjectREFR;


// Builds a box of the given extents in a colour.

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Reports every form whose icon or texture file is missing (TestAllCells file checks): icons of icon forms (lights
// only when carriable) and of biped models, and the textures of texture forms.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0044CF80 XB1.2.1 0x8216E688 PC1.2 0x0044D160 PC1.1 0x00444580 PC1.0 0x004446D0 XB1.0 ?.
void TESDataHandler::CheckIcons()
{
    if (bFileSkipIconChecks.uValue.b)
        return;
#ifdef VIBLIVION
    std::vector<TESForm*> kForms;
    {
        TESForm::ScopedAllFormsLock kAllFormsLock;
        NiTMapIterator it = TESForm::allForms.GetFirstPos();
        while (it)
        {
            UInt32 uiKey;
            TESForm* pform = 0;
            TESForm::allForms.GetNext(it, uiKey, pform);
            if (pform)
                kForms.push_back(pform);
        }
    }
    for (TESForm* pform : kForms)
    {
#else
    TESForm* pform = 0;
    NiTMapIterator it = TESForm::allForms.GetFirstPos();
    while (it)
    {
        UInt32 uiKey;
        TESForm::allForms.GetNext(it, uiKey, pform);
        if (!pform)
            continue;
#endif
        TESIcon* picon = dynamic_cast<TESIcon*>(pform);
        TESTexture* ptexture = dynamic_cast<TESTexture*>(pform);
        TESBipedModelForm* pbiped = dynamic_cast<TESBipedModelForm*>(pform);
        if (picon)
        {
            if (!bFileShowIcons.uValue.b)
                continue;
            if (pform->GetFormType() == LIGH_ID && !((TESObjectLIGH*)pform)->GetCanCarry())
                continue;
            if (!picon->GetTextureNameLength())
            {
                Warning("Icon missing for %s '%s'.", FormIDToString(pform->GetFormType()), pform->GetFormEditorID());
                continue;
            }
            char message[0x104];
            sprintf(message, "%s%s", picon->GetDefaultPath(), picon->GetTextureName());
            if (FileFinder::pFinder && FileFinder::pFinder->Exist(message, 0, 0, -1))
                continue;
            Warning("Icon '%s' missing for %s '%s'.", picon->GetTextureName(), FormIDToString(pform->GetFormType()),
                pform->GetFormEditorID());
        }
        else if (ptexture)
        {
            if (!bFileShowTextures.uValue.b)
                continue;
            if (!ptexture->GetTextureNameLength())
            {
                switch (pform->GetFormType())
                {
                case WRLD_ID:
                    continue;
                case CLAS_ID:
                    if (!((TESClass*)pform)->IsPlayable())
                        continue;
                    break;
                }
                Warning("Texture missing for %s '%s'.", FormIDToString(pform->GetFormType()), pform->GetFormEditorID());
                continue;
            }
            char message[0x104];
            if (pform->GetFormType() != LTEX_ID)
                sprintf(message, "%s%s", ptexture->GetDefaultPath(), ptexture->GetTextureName());
            else
                sprintf(message, "%s\\Landscape\\%s", ptexture->GetDefaultPath(), ptexture->GetTextureName());
            if (FileFinder::pFinder && FileFinder::pFinder->Exist(message, 0, 0, -1))
                continue;
            Warning("Texture '%s' missing for %s '%s'.", ptexture->GetTextureName(), FormIDToString(pform->GetFormType()),
                pform->GetFormEditorID());
        }
        else if (pbiped)
            {
                if (!bFileShowIcons.uValue.b)
                    continue;
                const char* piconFilename = pbiped->GetIcon(SEX_MALE);
                if (!strlen(piconFilename))
                {
                    Warning("Icon missing for %s '%s'.", FormIDToString(pform->GetFormType()), pform->GetFormEditorID());
                    continue;
                }
                char message[0x104];
                sprintf(message, "%s%s", pbiped->GetIconDefaultPath(), piconFilename);
                if (FileFinder::pFinder && FileFinder::pFinder->Exist(message, 0, 0, -1))
                    continue;
                Warning("Icon '%s' missing for %s '%s'.", piconFilename, FormIDToString(pform->GetFormType()), pform->GetFormEditorID());
            }

    }
}

// Gives back bartered stacks of an item to their original references (or to the player for references without a
// container) until the count is returned, creating the barter container from the merchant when the item runs out.
//
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0044D340 XB1.2.1 0x8216EC78 PC1.2 0x0044D520 PC1.1 0x00448800 PC1.0 0x00448960 XB1.0 ?.
void TESDataHandler::RemoveItemBarterContainer(ItemChange* apitem, SInt32 aiNumber, Actor* apActor)
{
    TESBoundObject* type = apitem->GetContainerObject();
    ItemChange* pitem = pBarterContainer->GetObjectInList(type, true, 0);
    if (!pitem)
        return;
    BSSimpleList<ExtraDataList*>* plist = pitem->pExtraObjectList;
    bool bCreated = false;
    while (aiNumber)
    {
        if (!plist && bCreated)
            return;
        if (plist)
        {
            bool bCounted = false;
            ExtraDataList* pextra = plist->m_item;
            plist = plist->m_pkNext;
            SInt32 iremove;
            if (pextra && (iremove = pextra->GetCount()) > 0)
            {
                TESObjectREFR* pref = pextra->GetOriginalReference();
                if (aiNumber >= iremove)
                    pextra->RemoveOriginalReferenceExtra();
                else
                    iremove = aiNumber;
                if (pref)
                {
                    if (pref->HasContainer())
                    {
                        ExtraDataList* ppassedExtra = 0;
                        if (pextra->ItemsInList() > 1 || pextra->GetCount() > 1)
                            ppassedExtra = pextra;
                        pref->RemoveItem(pitem->GetContainerObject(), ppassedExtra, iremove, 0, 0, pPlayer, 0, 0, 1, 0);
                        InventoryChanges* pchangeref = pref->GetExtra()->GetContainerChanges();
                        bool bFree = true;
                        ItemChange* ptempitem;
                        if (pchangeref && (ptempitem = pchangeref->GetObjectInList(pitem->GetContainerObject(), true, 0)) != 0 && ptempitem->GetExtraDataList())
                        {
                            BSSimpleList<ExtraDataList*>* ptempObj = ptempitem->GetExtraDataList();
                            while (ptempObj && ptempObj->GetItem() && bFree)
                            {
                                if (ptempObj->GetItem() == pextra)
                                    bFree = false;
                                else
                                    ptempObj = ptempObj->GetNext();
                            }
                        }
                        pchangeref = ((TESObjectREFR*)pPlayer)->GetExtra()->GetContainerChanges();
                        if (pchangeref && (ptempitem = pchangeref->GetObjectInList(pitem->GetContainerObject(), true, 0)) != 0 && ptempitem->GetExtraDataList())
                        {
                            BSSimpleList<ExtraDataList*>* ptempObj = ptempitem->GetExtraDataList();
                            while (ptempObj && ptempObj->GetItem() && bFree)
                            {
                                if (ptempObj->GetItem() == pextra)
                                    bFree = false;
                                else
                                    ptempObj = ptempObj->GetNext();
                            }
                        }
                        if (bFree && pextra->ItemsInList() < 2 && pextra->GetCount() <= 1 && !pextra->GetScript())
                        {
                            pitem->pExtraObjectList->Remove(pextra);
                            plist = pitem->pExtraObjectList;
                            delete pextra;
                        }
                        else if (pextra->GetCount() <= 1 || pextra->ItemsInList() >= 2)
                            pextra->ItemsInList();
                    }
                    else
                    {
                        pref->GetExtra()->RemoveOwnership();
                        pref->GetExtra()->RemoveOriginalReferenceExtra();
                        pPlayer->PickUpObject(pref, iremove, 0);
                        pitem->pExtraObjectList->Remove(pextra);
                        plist = pitem->pExtraObjectList;
                        if (pextra->ItemsInList() < 2 && pextra->GetCount() <= 1 && !pextra->GetScript())
                            delete pextra;
                    }
                    aiNumber -= iremove;
                    bCounted = true;
                }
            }
            if (!bCounted && !plist) aiNumber = 0;
        }
        else
        {
            CreateBarterContainer(apActor);
            bCreated = true;
            pitem = pBarterContainer->GetObjectInList(apitem->GetContainerObject(), true, 0);
            if (!pitem)
                return;
            plist = pitem->pExtraObjectList;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00446C30 XB1.2.1 ? PC1.2 0x00484130 PC1.1 0x0069F190 PC1.0 0x00468910 XB1.0 ?.
template bool BSSimpleList<TESForm*>::IsInList(TESForm* item) const;

// GLOBAL PC1.2.1 0x00B05584 XB1.2.1 ? PC1.2 0x00B05584 PC1.1 0x00AED818 PC1.0 0x00AD7798 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bFileSkipModelChecks;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const char* TESBipedModelForm::GetIconDefaultPath()
{
    return inventoryIcon[0].GetDefaultPath();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESObjectANIO::GetUsesIdle(TESIdleForm* apIdle)
{
    return pIdleAnim == apIdle;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESObjectLIGH::GetOffByDefault()
{
    return (data.flags >> 5) & 1;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00443170 PC1.0 0x004432A0 XB1.0 ?.
#endif

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00443950 PC1.0 0x00443A70 XB1.0 ?.
