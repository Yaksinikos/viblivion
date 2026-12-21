// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSaveLoadGame.cpp).
#include "BSHavok/bhkBlendController.h"
#ifdef VIBLIVION
#include "RenderThread.h"
#endif
#include "Oblivion/Misc/XGamerProfile.h"
#include "Oblivion/Misc/XNotifyListener.h"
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
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/NiTSimpleList.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "TESShared/NiFormArray.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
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
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Dialogue/MenuTopic.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#include "Oblivion/Interface/Menus/LoadMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicBallProjectile.h"
#include "Oblivion/Magic/MagicBoltProjectile.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicFogProjectile.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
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
#include "Oblivion/Pathfinding/AStarWorld.h"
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
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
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
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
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
#include "TESShared/TESDescription.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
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
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestTarget.h"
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
#include "BSShader/BSShaderProperty.h"
#include "BSShared/BSUtilities.h"
#include "TESShared/TESTerrainLODManager.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Misc/Main.h"
#include "TESShared/GlobalFunc.h"
#include "Repro.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif

#ifdef __clang__
// MSVC folds these onto a twin NiTMapBase instance (LinkFixes.cpp); clang needs bodies.
template <class M, class V> static void FoldedSetAt(M* apMap, UInt32 key, V val)
{
    NiTMapItem<UInt32, V>** ppkTable = (NiTMapItem<UInt32, V>**)apMap->m_ppkHashTable;
    const UInt32 uiIndex = apMap->KeyToHashIndex(key);
    for (NiTMapItem<UInt32, V>* p = ppkTable[uiIndex]; p; p = p->m_pkNext)
    {
        if (apMap->IsKeysEqual(key, p->m_key))
        {
            p->m_val = val;
            return;
        }
    }
    NiTMapItem<UInt32, V>* pkItem = (NiTMapItem<UInt32, V>*)apMap->NewItem();
    apMap->SetValue(pkItem, key, val);
    pkItem->m_pkNext = ppkTable[uiIndex];
    ppkTable[uiIndex] = pkItem;
    ++apMap->m_uiCount;
}

void NiTMapBase<NiTPointerAllocator<UInt32>, UInt32, void*>::SetAt(UInt32 key, void* value)
{
    FoldedSetAt(this, key, value);
}

void NiTMapBase<NiTPointerAllocator<UInt32>, UInt32, BSSimpleList<ExteriorCellReferenceData*>*>::SetAt(UInt32 key,
    BSSimpleList<ExteriorCellReferenceData*>* value)
{
    FoldedSetAt(this, key, value);
}

bool NiTMapBase<NiTPointerAllocator<UInt32>, UInt32, BSSimpleList<UInt32>*>::SetAt(UInt32 key, BSSimpleList<UInt32>* value)
{
    FoldedSetAt(this, key, value);
    return true;   // the folded twin returns void; callers ignore it
}
#endif

// The allow-changes flag: per thread from 1.2, a TESSaveLoadGame member before (only usable in member functions).
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
#define ALLOW_CHANGES_FLAG TLS_BYTE(0x185)
#else
#define ALLOW_CHANGES_FLAG m_bAllowChanges
#endif
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESSaveLoadGame::ResetVersions()
{
    m_cMajorVersion = 0;
    m_cMinorVersion = SAVE_GAME_VERSION;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045A020 XB1.2.1 0x82189468 PC1.2 0x0045A010 PC1.1 0x004523C0 PC1.0 0x00452510 XB1.0 ?.
void TESSaveLoadGame::ProcessRevertStateInfo(TESForm* apForm, RevertStateInfo* apRevertStateInfo)
{
    if (!apForm)
        return;
    RevertStateInfo* pSave = apRevertStateInfo;
    if (!pSave)
        return;
    Character* pcharacter = dynamic_cast<Character*>(apForm);
    if (pcharacter && pcharacter->GetCurrentAIProcess())
    {
        float fvampirism = pcharacter->GetMagicTarget()->GetEffectMagnitude(MagicSystem::VAMPIRISM) /* VAMP */;
        if (pSave->fVampirismEffect != 0.0f && fvampirism == 0.0f)
        {
                TESNPC* pnpc = dynamic_cast<TESNPC*>(pcharacter->GetActorBase(false));
                pnpc->SetActorValue(ActorValue::VAMPIRISM, 0);
            pcharacter->ApplyVampirismEffect(0.0f);
            pcharacter->GetCurrentAIProcess()->ClearFaceAnimationData();
            if (pcharacter->GetCurrentAIProcess())
            {
                pcharacter->GetCurrentAIProcess()->Set3DUpdateFlag(1);
                bBipedAnimUpdateSkins = true;
                pcharacter->GetCurrentAIProcess()->Update3dModel(pcharacter);
                bBipedAnimUpdateSkins = false;
            }
            delete pSave;
            return;
        }
    }
    delete pSave;
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DBC50 XB1.2.1 ? PC1.2 0x009DB970 PC1.1 0x0099E930 PC1.0 0x0099B8F0 XB1.0 ?.
// DEST PC1.2.1 0x00A18380 XB1.2.1 ? PC1.2 0x00A180A0 PC1.1 0x009F0040 PC1.0 0x009DE9F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05B9C XB1.2.1 ? PC1.2 0x00B05B9C PC1.1 0x00AED94C PC1.0 0x00AD784C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bForceReloadOnEssentialCharacterDeath("bForceReloadOnEssentialCharacterDeath:General", true);
// INIT PC1.2.1 0x009DBCB0 XB1.2.1 ? PC1.2 0x009DB9D0 PC1.1 0x0099E950 PC1.0 0x0099B910 XB1.0 ?.
// DEST PC1.2.1 0x00A183B0 XB1.2.1 ? PC1.2 0x00A180D0 PC1.1 0x009F0050 PC1.0 0x009DEA00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05BA4 XB1.2.1 0x82A7022C PC1.2 0x00B05BA4 PC1.1 0x00AED944 PC1.0 0x00AD7844 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bAllowScriptedAutosave("bAllowScriptedAutosave:General", true);
// INIT PC1.2.1 0x009DBD10 XB1.2.1 ? PC1.2 0x009DBA30 PC1.1 0x0099E970 PC1.0 0x0099B930 XB1.0 ?.
// DEST PC1.2.1 0x00A183E0 XB1.2.1 ? PC1.2 0x00A18100 PC1.1 0x009F0060 PC1.0 0x009DEA10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05BAC XB1.2.1 ? PC1.2 0x00B05BAC PC1.1 0x00AED938 PC1.0 0x00AD7838 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDebugSaveBuffer("bDebugSaveBuffer:Debug", false);
// INIT PC1.2.1 0x009DBD70 XB1.2.1 ? PC1.2 0x009DBA90 PC1.1 0x0099E990 PC1.0 0x0099B950 XB1.0 ?.
// DEST PC1.2.1 0x00A18410 XB1.2.1 ? PC1.2 0x00A18130 PC1.1 0x009F0070 PC1.0 0x009DEA20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05BB4 XB1.2.1 ? PC1.2 0x00B05BB4 PC1.1 0x00AED968 PC1.0 0x00AD7868 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sSaveGameSafeCellID("sSaveGameSafeCellID:General", "2AEEA");
// INIT PC1.2.1 0x009DBDD0 XB1.2.1 ? PC1.2 0x009DBAF0 PC1.1 0x0099E9B0 PC1.0 0x0099B970 XB1.0 ?.
// DEST PC1.2.1 0x00A18440 XB1.2.1 ? PC1.2 0x00A18160 PC1.1 0x009F0080 PC1.0 0x009DEA30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05BBC XB1.2.1 ? PC1.2 0x00B05BBC PC1.1 0x00AED954 PC1.0 0x00AD7854 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDisplayMissingContentDialogue("bDisplayMissingContentDialogue:General", true);
// INIT PC1.2.1 0x009DBE30 XB1.2.1 ? PC1.2 0x009DBB50 PC1.1 0x0099E9D0 PC1.0 0x0099B990 XB1.0 ?.
// DEST PC1.2.1 0x00A18470 XB1.2.1 ? PC1.2 0x00A18190 PC1.1 0x009F0090 PC1.0 0x009DEA40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B05BC4 XB1.2.1 ? PC1.2 0x00B05BC4 PC1.1 0x00AED910 PC1.0 0x00AD7810 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iSaveGameBackupCount("iSaveGameBackupCount:General", 1);

extern SettingT<GameSettingCollection> sMenuDisplayDayString;

// Thread-local flag that enables change tracking.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004523F0 XB1.2.1 ? PC1.2 0x004525B0 PC1.1 0x00452500 PC1.0 0x00452650 XB1.0 ?.
void TESSaveLoadGame::ResetCurrentVersion()
{
    ResetVersions();
}

// Exterior cell position saved with a reference: world index plus 8-bit grid coords.
// Type location src: inferred.
// CLASS ExteriorCellDataChar. Name src: OR PDB
struct ExteriorCellDataChar
{
    UInt16 usWorld;         // 00
    SInt8 cX;               // 02
    SInt8 cY;               // 03
};

// Exterior cell position saved with a reference: world index plus 16-bit grid coords.
// Type location src: inferred.
// CLASS ExteriorCellDataShort. Name src: OR PDB
struct ExteriorCellDataShort
{
    UInt16 usWorld;         // 00
    UInt16 usX;             // 02
    UInt16 usY;             // 04
};

// Length prefix of a queued save buffer.
// Type location src: FNV PDB.
// CLASS QueuedBufferHeader. Name src: OR PDB
struct QueuedBufferHeader
{
    UInt16 iSize;           // 00. Name src: OR PDB
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004533D0 XB1.2.1 ? PC1.2 0x004533C0 PC1.1 0x00453BD0 PC1.0 0x00453CC0 XB1.0 ?.
void TESSaveLoadGame::RemoveChange(TESForm* apForm, UInt32 aiChange)
{
    if (!apForm->GetTemporary())
        m_pChanges->RemoveChange(apForm, aiChange);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004534D0 XB1.2.1 0x8212C3A8 PC1.2 0x004534C0 PC1.1 0x00453F70 PC1.0 0x00454060 XB1.0 ?.
void TESSaveLoadGame::LoadGameData(void* apData, UInt32 aiSize)
{
    memcpy(apData, m_pBuffer, aiSize);
#ifdef XENON
    // the save is little-endian; the Xbox swaps the loaded data in dwords
    NiEndian::Swap32((char*)apData, aiSize / 4);
#endif
    AdvanceBuffer(aiSize);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00453910 XB1.2.1 0x8217D610 PC1.2 0x00453900 PC1.1 0x00454770 PC1.0 0x00454860 XB1.0 ?.
void TESSaveLoadGame::AddFormToDeferredDeletionsList(TESForm* apForm)
{
    if (!m_DeferredDeleteList.IsInList(apForm))
        m_DeferredDeleteList.AddHead(apForm);
}

// Allocates a length-prefixed buffer.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00452310 XB1.2.1 ? PC1.2 0x004524D0 PC1.1 0x00451E50 PC1.0 0x00451FA0 XB1.0 ?.
void* TESSaveLoadGame::CreateQueuedBuffer(UInt16 aiSize)
{
    QueuedBufferHeader header;
    header.iSize = aiSize;
    char* pbuffer = (char*)g_formHeap.AllocateMemory(aiSize + sizeof(QueuedBufferHeader), 1);
    *(QueuedBufferHeader*)pbuffer = header;
    return pbuffer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0045A500 XB1.2.1 0x8218BA78 PC1.2 0x0045A4F0 PC1.1 0x00452850 PC1.0 0x004529A0 XB1.0 ?.
bool TESSaveLoadGame::GetLoading()
{
    UInt32 mainThreadID = appMain->GetThread();
    if (GetCurrentThreadId() == mainThreadID)
        return (m_iSaveLoadStates & 1) ? true : false;
    return ((m_iSaveLoadStates >> 18) & 1) ? true : false;
}

template <class T> class SettingT;
class GameSettingCollection;
// GLOBAL PC1.2.1 0x00B387B8 XB1.2.1 0x82A73780 PC1.2 0x00B387B8 PC1.1 0x00AF86C8 PC1.0 0x00ADE820 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sAutoSaving;
#ifdef XENON
// GLOBAL PC1.2.1 0x00B386B8 XB1.2.1 0x82A73680 PC1.2 0x00B386B8 PC1.1 0x00AF82C0 PC1.0 0x00ADF4D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sAutoSaveDisabledDueToLackOfSpace;
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045B670 XB1.2.1 ? PC1.2 0x0045B680 PC1.1 0x00453AD0 PC1.0 0x00453BC0 XB1.0 ?.
void TESSaveLoadGame::AddChange(TESForm* apForm, UInt32 aiChange)
{
    if (ALLOW_CHANGES_FLAG && !pDataHandler->GetSaveLoad() && !pDataHandler->GetClearingData())
    {
        if (!apForm->GetTemporary())
        {
            if (GetLoading())
            {
                if ((((m_iSaveLoadStates >> 3) & 1) ? true : false) && m_pNewChanges)
                    m_pNewChanges->AddChange(apForm, aiChange);
            }
            else
                m_pChanges->AddChange(apForm, aiChange);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045B700 XB1.2.1 ? PC1.2 0x0045B710 PC1.1 0x00453B50 PC1.0 0x00453C40 XB1.0 ?.
void TESSaveLoadGame::ForceChange(TESForm* apForm, UInt32 aiChange)
{
    if (!apForm->GetTemporary())
    {
        if (GetLoading())
        {
            if (m_pNewChanges)
                m_pNewChanges->AddChange(apForm, aiChange);
            else
                m_pChanges->AddChange(apForm, aiChange);
        }
        else
            m_pChanges->AddChange(apForm, aiChange);
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0045B9A0 XB1.2.1 0x82177E30 PC1.2 0x0045B9B0 PC1.1 0x00453F00 PC1.0 0x00453FF0 XB1.0 ?.
void TESSaveLoadGame::SaveGameData(void* apData, UInt32 aiSize)
{
    if (GetLoading())
        MessageHandler::pHandler->Assert("Error: TESSaveLoadGame::SaveGameData() was called while loading.\n");
    memcpy(m_pBuffer, apData, aiSize);
    AdvanceBuffer(aiSize);
}

#ifdef XENON
// Name src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 0x82178080 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESSaveLoadGame::SaveGameData(void* apData, UInt32 aiSize, UInt32 aiElementSize)
{
    if (GetLoading())
        MessageHandler::pHandler->Assert("Error: TESSaveLoadGame::SaveGameData() was called while loading.\n");
    memcpy(m_pBuffer, apData, aiSize);
    for (UInt32 i = aiSize / aiElementSize; i; i--)
    {
        SwapSaveElement((char*)m_pBuffer, aiElementSize);
        AdvanceBuffer(aiElementSize);
    }
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00453940 XB1.2.1 ? PC1.2 0x00453930 PC1.1 0x004547A0 PC1.0 0x00454890 XB1.0 ?.
void TESSaveLoadGame::RemoveFormFromDeferredDeletionList(TESForm* apForm)
{
    for (BSSimpleList<TESForm*>* node = &m_DeferredDeleteList; node; node = node->m_pkNext)
    {
        if (node->m_item == apForm)
        {
            m_DeferredDeleteList.Remove(apForm);
            return;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00466B70 XB1.2.1 0x82185DE0 PC1.2 0x00466A10 PC1.1 0x004608E0 PC1.0 0x00460880 XB1.0 ?.
void TESSaveLoadGame::Autosave()
{
#ifdef XENON // checks the storage device has room, replacing the old autosave content
    if (!GetLoading() && !(UInt8)pPlayer->GetUnderAIControl() && XGamerProfile::Instance()->IsActivePlayerSignedIn()
        && XNotifyListener::Instance()->uiDeviceID != (UInt32)-1)
    {
        UInt32 uiSize = GetSimulatedSaveSize();
        XDEVICE_DATA kDeviceData;
        if (XContentGetDeviceData(XNotifyListener::Instance()->uiDeviceID, &kDeviceData))
            return;
        if (kDeviceData.ulDeviceFreeBytes <= uiSize)
        {
            if (!m_bAutosaveDisabledDueToLackOfSpace)
            {
                m_bAutosaveDisabledDueToLackOfSpace = 1;
                Interface::ShowText(sAutoSaveDisabledDueToLackOfSpace.uValue.str, 0, 1, -1.0f);
            }
            return;
        }
        m_bAutosaveDisabledDueToLackOfSpace = 0;
        Interface::ShowText(sAutoSaving.uValue.str, 0, 1, 1.0f);
        DWORD dwEnd = GetTickCount() + 100;
        while (GetTickCount() < dwEnd)
        {
            Interface::PreIdleStuff();
            Interface::PostIdleStuff();
            appMain->Swap();
        }
        XCONTENT_DATA kContent;
        kContent.DeviceID = XNotifyListener::Instance()->uiDeviceID;
        kContent.dwContentType = XCONTENTTYPE_SAVEDGAME;
        MultiByteToWideChar(CP_ACP, 0, "", -1, kContent.szDisplayName, XCONTENT_MAX_DISPLAYNAME_LENGTH);
        strcpy(kContent.szFileName, "autosave");
        XContentDelete(XGamerProfile::Instance()->GetPlayerIndex(), &kContent, 0);
        SaveGame(0, "autosave", false);
    }
#else
    if (!GetLoading() && !(UInt8)pPlayer->GetUnderAIControl())
    {
        m_bAutosaveDisabledDueToLackOfSpace = 0;
        Interface::ShowText(sAutoSaving.uValue.str, 0, 1, 1.0f);
        SaveGame(0, "autosave", false);
    }
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045BDE0 XB1.2.1 0x821787D0 PC1.2 0x0045BDC0 PC1.1 0x00457540 PC1.0 0x00457600 XB1.0 ?.
SInt32 TESSaveLoadGame::ResetObject(TESForm* apForm, UInt32 aiResetObject, UInt32 aiLoadingFlags)
{
    UInt32 modCount = 0;
    BSSimpleList<TESFile*>* mods = apForm->GetFileList();
    if (mods)
    {
        do
        {
            if (mods->GetItem())
                modCount++;
            mods = mods->m_pkNext;
        } while (mods);
    }
    TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(apForm);
    if (pref && modCount && ResetReferencePosition(pref, (aiLoadingFlags & 0xC) != 0))
        aiResetObject &= 0x7FFFFFF3;
    Actor* pactor = dynamic_cast<Actor*>(apForm);
    if (pactor)
    {
        pactor->EndInterruptPackage();
        pactor->ClearProcessItems();
    }
    if (pref && !pref->GetSaveParentCell())
    {
        Warning("Trying to reset object %08X %s, but the reference has no save parent cell.", pref->GetFormID(), pref->GetFormEditorID());
        return modCount;
    }
    if (!aiResetObject || !modCount)
        return modCount;
    UInt32 type = apForm->GetFormType();
    if (m_bReconstructedAllObjects && (!pref || pref->GetRefPersists()) && type != 0x28 && type != 0x19)
        return modCount;
    pactor = dynamic_cast<Actor*>(apForm);
    if (pactor)
    {
        Actor* pFormActor = pactor->GetHorse();
        if (pFormActor && pactor->m_spData3D && pFormActor->m_spData3D)
            pactor->GetOffHorseQuick();
    }
    TESFile* pfile = apForm->GetFile(-1);
    if (pfile && (pfile = pfile->GetThreadSafeFile()) != 0 && pfile->FindForm(apForm))
    {
#if OBLIVION_VERSION < OBLIVION_1_1_425
        ENUM_FORM_ID eType = (ENUM_FORM_ID)apForm->GetFormType();
        if (eType >= REFR_ID && eType <= ACRE_ID && pref)
        {
            if (pactor)
                pLastLoadedCell = pactor->GetEditorLocationInteriorCell();
            if (!pLastLoadedCell)
                pLastLoadedCell = pref->GetSaveParentCell();
        }
#elif OBLIVION_VERSION < OBLIVION_1_2_0214
        pLastLoadedCell = 0;
        ENUM_FORM_ID eType = (ENUM_FORM_ID)apForm->GetFormType();
        if (eType >= REFR_ID && eType <= ACRE_ID && pref)
        {
            if (!pactor || (pLastLoadedCell = pactor->GetEditorLocationInteriorCell()) == 0)
                pLastLoadedCell = pref->GetSaveParentCell();
        }
#else
        pLastLoadedCell = 0;
        if (TESObjectREFR::IsReferenceFormType((ENUM_FORM_ID)apForm->GetFormType()) && pref)
        {
            if (!pactor || (pLastLoadedCell = pactor->GetEditorLocationInteriorCell()) == 0)
                pLastLoadedCell = pref->GetSaveParentCell();
        }
#endif
        bool breset = pDataHandler->GetSaveLoad();
        pDataHandler->SetSaveLoad(true);
        SetConstructingObject(true);
        pDataHandler->ConstructObject(pfile, 0);
        SetConstructingObject(false);
        pDataHandler->SetSaveLoad(breset);
        pLastLoadedCell = 0;
        return modCount;
    }
    MessageHandler::pHandler->Assert("Form could not be found in file during ResetObject() call.\n");
    return modCount;
}

// Header of a changed form's saved data.
// FUNCTION PC1.2.1 0x00452670 XB1.2.1 0x8218BDC0 PC1.2 0x00452680 PC1.1 0x0043A4E0 PC1.0 0x0043A470 XB1.0 ?.
template NiTLargeArray<FormAndFlags*>::NiTLargeArray(UInt32 maxSize, UInt32 growBy);
// Name src: OR PDB. Args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x005A6AB0 XB1.2.1 0x8218BE30 PC1.2 0x0045EF60 PC1.1 0x00459930 PC1.0 0x00459900 XB1.0 ?.
template <> UInt32 NiTLargeArray<FormAndFlags*>::Add(FormAndFlags* const& element)
{
    UInt32 uiIndex = m_uiSize;
    if (uiIndex >= m_uiMaxSize)
        SetSize(uiIndex + m_uiGrowBy);
    SetAt(uiIndex, element);
    return uiIndex;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045ADC0 XB1.2.1 0x82174030 PC1.2 0x0045ADD0 PC1.1 0x00453440 PC1.0 0x00453530 XB1.0 ?.
void SaveStats::PrintStats(char* apFileName)
{
    // Type location src: FNV PDB.
    struct Stats { SInt32 iNum; SInt32 iTotal; UInt16 usMin; UInt16 usMax; };  // Name src: OR PDB
    char szFileName[MAX_PATH];
    lstrcpyA(szFileName, apFileName);
    lstrcatA(szFileName, ".txt");
    if (FileFinder::pFinder && FileFinder::pFinder->Exist(szFileName, 0, 0, -1))
        DeleteFileA(szFileName);
    HANDLE fileHandle = CreateFileA(szFileName, GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (fileHandle == INVALID_HANDLE_VALUE)
        return;
    char message[520];
    char header[22];
    char changesString[500];
    DWORD written;
    Stats kAll;
    kAll.usMax = 0;
    kAll.iTotal = 0;
    kAll.iNum = 0;
    kAll.usMin = 0xFFFF;
    sprintf(message, "  %-8s %-5s %-8s %02s %-40s  %s\r\n\r\n", "Form ID", "Size", "Flags", "V", "Name", "Changes");
    WriteFile(fileHandle, message, strlen(message), &written, 0);
    NiTMapIterator it = pStatsMap->GetFirstPos();
    while (it)
    {
        UInt8 cformType;
        BSSimpleList<LoadFormHeader*>* pheaderList;
        this->pStatsMap->GetNext(it, cformType, pheaderList);
        if (!cformType)
            sprintf(header, "Form");
        else if (cformType == 0x45)
            sprintf(header, "Buffer");
        else
            sprintf(header, "%s", TESForm::GetFormTypeString(cformType));
        sprintf(message, "%ss:\r\n\r\n", header);
        WriteFile(fileHandle, message, strlen(message), &written, 0);
        Stats kCur;
        kCur.usMax = 0;
        kCur.iTotal = 0;
        kCur.iNum = 0;
        kCur.usMin = 0xFFFF;
        for (; pheaderList; pheaderList = pheaderList->m_pkNext)
        {
            LoadFormHeader* pheader = pheaderList->m_item;
            if (!pheader)
                continue;
            TESForm* pform = TESForm::GetFormByNumericID(pheader->iFormID);
            UInt16 size = pheader->iSize;
            if (size > kCur.usMax)
                kCur.usMax = size;
            if (size < kCur.usMin)
                kCur.usMin = size;
            kCur.iNum++;
            kCur.iTotal += size;
            pSaveLoadGame->BuildChangesString(changesString, pform, pheader->iFlags, pheader->cFormType, false);
            const char* pname = 0;
            TESFullName* pfullName = dynamic_cast<TESFullName*>(pform);
            TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(pform);
            if (pform)
            {
                if (pref)
                    pname = pref->GetFullName();
                if (pfullName && (!pname || !strcmp(pname, "")))
                {
                    pname = pfullName->GetFullName();
                }
                if (!pname || !strcmp(pname, ""))
                    pname = pform->GetFormEditorID();
                sprintf(message, "  %08X %5i %08X %2i %-40s- %s\r\n", pheader->iFormID, pheader->iSize,
                    pheader->iFlags, pheader->cVersion, pname, changesString);
            }
            else
                sprintf(message, "  %08X %5i %08X %2i %-40s- %s\r\n", pheader->iFormID, pheader->iSize,
                    pheader->iFlags, pheader->cVersion, "NOT LOADED", changesString);
            WriteFile(fileHandle, message, strlen(message), &written, 0);
        }
        sprintf(message, "\r\nTotal %s Num: %i  Total %s Size: %i  Min %s Size: %i  Max %s Size: %i  Average %s Size: %.2f\r\n\r\n",
            header, kCur.iNum, header, kCur.iTotal, header, kCur.usMin, header, kCur.usMax, header, (double)kCur.iTotal / kCur.iNum);
        WriteFile(fileHandle, message, strlen(message), &written, 0);
        if (kCur.usMax > kAll.usMax)
            kAll.usMax = kCur.usMax;
        if (kCur.usMin < kAll.usMin)
            kAll.usMin = kCur.usMin;
        kAll.iTotal += kCur.iTotal;
        kAll.iNum += kCur.iNum;
    }
    WriteFile(fileHandle, "Extra Stats:\r\n\r\n", 16, &written, 0);
    for (BSSimpleList<ExtraStat*>* pheaderList = pExtraStats; pheaderList; pheaderList = pheaderList->m_pkNext)
    {
        ExtraStat* pextraStat = pheaderList->m_item;
        if (!pextraStat)
            continue;
        sprintf(message, "  %8i      %s\r\n", pextraStat->iSize, pextraStat->pDescription);
        WriteFile(fileHandle, message, strlen(message), &written, 0);
        kAll.iTotal += pextraStat->iSize;
    }
    sprintf(message, "\r\n\r\nTotal Num: %i  Total Size: %i  Min Size: %i  Max Size: %i  Average Size: %.2f\r\n",
        kAll.iNum, kAll.iTotal, kAll.usMin, kAll.usMax, (double)kAll.iTotal / kAll.iNum);
    WriteFile(fileHandle, message, strlen(message), &written, 0);
    CloseHandle(fileHandle);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004637C0 XB1.2.1 0x8217AF48 PC1.2 0x004637F0 PC1.1 0x0045A3C0 PC1.0 0x0045A390 XB1.0 ?.
bool TESSaveLoadGame::LoadForm(TESForm* apForm)
{
    if (!GetLoading())
        return false;
    ChangeData* pchange = m_pChanges->GetChanges(apForm->GetFormID());
    UInt8* data;
    if (!pchange || !(data = (UInt8*)pchange->GetBuffer()))
        return false;

    TESSaveLoadGame::SaveGameCriticalSection.Enter("TESSaveLoadGame::LoadForm");
    m_pBuffer = data;
    BufferHeader bufferHeader;
    pSaveLoadGame->LoadGameData(&bufferHeader, 4);
    if (apForm->GetFormType() != bufferHeader.cFormType)
    {
        char pmessage[MAX_PATH];
        sprintf(pmessage, "Load Error: Form with ID %08X was saved with form type %s, but currently has form type %s.  Its loading will be skipped.",
        apForm->GetFormID(), TESForm::GetFormTypeString(bufferHeader.cFormType), apForm->GetFormTypeString());
        MessageHandler::pHandler->Assert(pmessage);
        m_pChanges->RemoveChanges(apForm->GetFormID(), true);
        m_pBuffer = 0;
        TESSaveLoadGame::SaveGameCriticalSection.Leave();
        return false;
    }

    UInt32 isize = bufferHeader.iSize;
    UInt32 iflags = CheckFlags(apForm, pchange->GetFlags());
    SetCurrentVersion(bufferHeader.cVersion);
    LoadFormHeader loadFormHeader;
    loadFormHeader.iFormID = apForm->GetFormID();
    loadFormHeader.cFormType = bufferHeader.cFormType;
    loadFormHeader.iFlags = iflags;
    loadFormHeader.iSize = bufferHeader.iSize;
    loadFormHeader.cVersion = bufferHeader.cVersion;
    m_pCurrentlyLoadingFormHeader = &loadFormHeader;
    bool wasSet = GetLoadingTempRefs();
    SetLoadingTempRefs(true);
    apForm->SetStillLoading(true);
    LoadInitialData(apForm, iflags);
    apForm->LoadGame(iflags, 0);
    SetLoadingTempRefs(wasSet);
    m_pCurrentlyLoadingFormHeader = 0;
    m_cCurrentVersion = m_cMinorVersion;
    if (!m_pInitArray)
        m_pInitArray = new NiTLargeArray<FormAndFlags*>(0x32, 0x32);
    FormAndFlags* item = new FormAndFlags(apForm, iflags, 0, bufferHeader.cVersion);
    m_pInitArray->Add(item);
    SInt32 ibufferOverrun = (UInt32)(uintptr_t)m_pBuffer - isize - (UInt32)(uintptr_t)data - 4;
    if (ibufferOverrun != 0 && ibufferOverrun != -2)
        MessageHandler::pHandler->Assert("LoadGame() call did not properly empty buffer.  See Warnings.txt for more info.");
    DestroyBuffer(data);
    pchange->SetBuffer(0);
    if (m_iQueuedRemoveChanges)
    {
        m_pChanges->RemoveChange(apForm, m_iQueuedRemoveChanges);
        m_iQueuedRemoveChanges = 0;
    }
    TESSaveLoadGame::SaveGameCriticalSection.Leave();
    return true;
}

// Message shown when saving is not allowed.
// GLOBAL PC1.2.1 0x00B38788 XB1.2.1 ? PC1.2 0x00B38788 PC1.1 0x00AF7970 PC1.0 0x00ADE8D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCantSaveNow;
// Quick save message.
// GLOBAL PC1.2.1 0x00B38790 XB1.2.1 ? PC1.2 0x00B38790 PC1.1 0x00AF7820 PC1.0 0x00ADEB48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sQuickSaving;

void (Error)(const char* format, ...);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00465130 XB1.2.1 0x82174E98 PC1.2 0x00465160 PC1.1 0x00460280 PC1.0 0x00460220 XB1.0 ?.
bool TESSaveLoadGame::SaveGame(BSFile* pFile, const char* apFileName, bool abLogStats)
{
    if (!GetSimulatedMode() && !GetSavingAllowed() && (!apFileName || strcmp(apFileName, "autosave")))
    {
        Interface::ShowText(sCantSaveNow.uValue.str, 0, 1, 1.0f);
        return false;
    }
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);  // render thread: the save's screenshot draws the world with the renderer it is using
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: the IO manager replaced the exterior cell loader.
    if (pExteriorCellLoader)
        pExteriorCellLoader->CancelCurrentTask();
#endif
    if (pPathBuilder)
        pPathBuilder->FinishCurrentPath();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: the IO manager replaced the background loaders.
    BSFaceGenManager::GetInstance()->SetPaused(true);
    BackgroundTaskManager::Get()->SetPaused(true);
#else
    pIOManager->Pause();
#endif
    CleanUpExpiredData();
    BSFile* pNewFile = 0;
    if (!GetSimulatedMode())
        pNewFile = TESSaveLoadGame::PrepForLoadSave(pFile, apFileName, ACTION_SAVE);
    if (abLogStats)
        m_pSaveLoadStats = new SaveStats();
    ResetVersions();
    m_cCurrentVersion = SAVE_GAME_VERSION;
    SaveHeader(pNewFile, apFileName);
    SavePluginList(pNewFile);

    UInt32 iseekBackOffset = 0;
    if (!GetSimulatedMode())
        iseekBackOffset = pNewFile->Tell();
    UInt32 izero = 0;
#ifdef XENON
    WriteFileEndian(pNewFile, &izero, 4, 4);
#else
    WriteFile(pNewFile, &izero, 4);
#endif
#ifdef XENON
    WriteFileEndian(pNewFile, &izero, 4, 4);
#else
    WriteFile(pNewFile, &izero, 4);
#endif
    SaveGlobalData(pNewFile);

    UInt32 iformCount = 0;
    void* it = m_pChanges->GetFirstPos();
    while (it)
    {
        ChangeData* pchange = 0;
        UInt32 iformID = 0;
        m_pChanges->GetNext(it, iformID, pchange);
        if (!iformID || !pchange)
            continue;

        m_pBuffer = pchange->GetBuffer();
        UInt32 iflags = pchange->GetFlags();
        SaveFormHeader header;
        header.iFormID = iformID;
        header.iFlags = iflags;
        header.cVersion = GetCurrentVersion();
        if (GetBufferPointer())
        {
            // Changes kept from the loaded save: copy them as they are.
            BufferHeader bufferHeader;
            pSaveLoadGame->LoadGameData(&bufferHeader, 4);
            header.cFormType = bufferHeader.cFormType;
            header.cVersion = bufferHeader.cVersion;
#ifdef XENON
            header.Endian();
#endif
            pSaveLoadGame->WriteFile(pNewFile, &header, 10);
#ifdef XENON
            header.Endian();
#endif
            iformCount++;
#ifdef XENON
            WriteFileEndian(pNewFile, &bufferHeader.iSize, 2, 2);
#else
            WriteFile(pNewFile, &bufferHeader.iSize, 2);
#endif
            if (bufferHeader.iSize)
                WriteFile(pNewFile, m_pBuffer, bufferHeader.iSize);
            if (m_pSaveLoadStats)
            {
                LoadFormHeader stat;
                stat.iFlags = header.iFlags;
                stat.iFormID = header.iFormID;
                stat.cFormType = header.cFormType;
                stat.cVersion = header.cVersion;
                stat.iSize = bufferHeader.iSize;
                m_pSaveLoadStats->AddStats(&stat);
            }
            m_pBuffer = 0;
            continue;
        }

        TESForm* pform = TESForm::GetFormByNumericID(iformID);
        if (pform)
        {
            header.cFormType = pform->GetFormType();
            header.iFlags = CheckNewReference(pform, header.iFlags);
#ifdef XENON
            header.Endian();
#endif
            pSaveLoadGame->WriteFile(pNewFile, &header, 10);
#ifdef XENON
            header.Endian();
#endif
            iformCount++;
            m_pCurrentlySavingFormHeader = &header;
            UInt16 isize = pform->GetSaveSize(header.iFlags);
            isize += GetInitialDataSaveSize(pform, header.iFlags);
#ifdef XENON
            WriteFileEndian(pNewFile, &isize, 2, 2);
#else
            WriteFile(pNewFile, &isize, 2);
#endif
            if (isize)
            {
                UInt8* buffer = (UInt8*)CreateBuffer(isize);
                SaveInitialData(pform, header.iFlags);
                pform->SaveGame(header.iFlags);
                if (buffer + isize != m_pBuffer)
                    MessageHandler::pHandler->Assert("SaveGame() call did not properly fill buffer.");
                SaveBuffer(pNewFile, buffer, isize);
                DestroyBuffer(buffer);
            }
            this->m_pCurrentlySavingFormHeader = 0;
            if (m_pSaveLoadStats)
            {
                LoadFormHeader stat;
                stat.iFlags = header.iFlags;
                stat.iFormID = header.iFormID;
                stat.cFormType = header.cFormType;
                stat.cVersion = header.cVersion;
                stat.iSize = isize;
                m_pSaveLoadStats->AddStats(&stat);
            }
        }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // 1.2 writes the Shivering Isles player record
        if (pform == pPlayer)
        {
            header.iFormID = 0xFEFFFFFF;
#ifdef XENON
            header.Endian();
#endif
            pSaveLoadGame->WriteFile(pNewFile, &header, 10);
#ifdef XENON
            header.Endian();
#endif
            iformCount++;
            UInt32 size = 5;
#ifdef XENON
            WriteFileEndian(pNewFile, &size, 2, 2);
#else
            WriteFile(pNewFile, &size, 2);
#endif
            bool binSEWorld = pPlayer->bInSEWorld;
            float fSECrimeGold = pPlayer->fCrimeGoldSE;
            WriteFile(pNewFile, &binSEWorld, 1);
#ifdef XENON
            WriteFileEndian(pNewFile, &fSECrimeGold, 4, 4);
#else
            WriteFile(pNewFile, &fSECrimeGold, 4);
#endif
        }
#endif
    }

    SaveFinalData(pNewFile);
    UInt32 inumericIDArrayOffset = 0;
    if (!GetSimulatedMode())
    {
        if (pNewFile->iAuxTrueFilePos != -1)
            inumericIDArrayOffset = pNewFile->iAuxTrueFilePos;
        else
            inumericIDArrayOffset = pNewFile->QTrueFilePos();
    }
    SaveNumericIDArrays(pNewFile);
    if (!GetSimulatedMode())
    {
        pNewFile->Seek(iseekBackOffset, NiFile::ms_iSeekSet);
#ifdef XENON
        WriteFileEndian(pNewFile, &inumericIDArrayOffset, 4, 4);
#else
        WriteFile(pNewFile, &inumericIDArrayOffset, 4);
#endif
#ifdef XENON
        WriteFileEndian(pNewFile, &iformCount, 4, 4);
#else
        WriteFile(pNewFile, &iformCount, 4);
#endif
    }
#ifdef VIBLIVION_OBSE
    if (!GetSimulatedMode())
        OBSEHooks::SaveGame(pNewFile->pFileName);  // the .obse co-save
#endif
    if (m_pSaveLoadStats)
    {
        m_pSaveLoadStats->PrintStats(pNewFile->pFileName);
        delete m_pSaveLoadStats;
        m_pSaveLoadStats = 0;
    }
    if (!GetSimulatedMode())
    {
        pNewFile->Flush();
        CleanupLoadSave(pNewFile);
        if (pNewFile)
        {
            if (m_pSaveGameList)
                m_pSaveGameList->Remove((SaveGameFile*)pNewFile);
            delete pNewFile;
        }
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: the IO manager replaced the background loaders.
    BackgroundTaskManager::Get()->SetPaused(false);
    BSFaceGenManager::GetInstance()->SetPaused(false);
#else
    pIOManager->Resume();
#endif
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00452330 XB1.2.1 0x82187CC8 PC1.2 0x004524F0 PC1.1 0x004521D0 PC1.0 0x00452320 XB1.0 ?.
bool TESSaveLoadGame::GetSavingAllowed()
{
    if (pPlayer->GetLifeState() == ACTOR_LIFE_STATE_DEAD || pPlayer->GetLifeState() == ACTOR_LIFE_STATE_DYING || (UInt8)pPlayer->GetUnderAIControl())
        return false;
    UInt32 emenuEnum = Interface::GetTopMenuID();
    if (emenuEnum != 0x40F && emenuEnum != 0 && emenuEnum != 0x3F5 && emenuEnum != 3)
        return false;
    SInt32 iMenu = Interface::GetMenuModeType();
    if (iMenu != 0x40F && iMenu != 0 && iMenu != 0x3F5 && iMenu != 3)
        return false;
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00452400 XB1.2.1 ? PC1.2 0x004525C0 PC1.1 0x00452620 PC1.0 0x00452770 XB1.0 ?.
UInt16 TESSaveLoadGame::GetFileNameSaveSize(const char* apFileName)
{
    UInt16 usSize = 1;
    if (apFileName)
        usSize = strlen(apFileName) + 1;
    return usSize;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0045BAB0 XB1.2.1 ? PC1.2 0x0045BAC0 PC1.1 0x00453FA0 PC1.0 0x00454090 XB1.0 ?.
inline UInt32 TESSaveLoadGame::WriteFile(BSFile* apFile, void* apData, UInt32 aiSize)
{
    if (GetSimulatedMode())
    {
        m_iSimulationFileSize += aiSize;
        return aiSize;
    }
    UInt32 componentSize = 1;
    return apFile->m_pfnWrite(apFile, apData, aiSize, &componentSize, 1);
}

struct ExpiredCellData;
template <class T> class NiTSimpleList;
struct LoadFormHeader;

// Main menu flag.
// Set once a save has loaded.
// GLOBAL PC1.2.1 0x00B33B04 XB1.2.1 ? PC1.2 0x00B33B04 PC1.1 0x00AED904 PC1.0 0x00AD7804 XB1.0 ?. Name src: OR PDB
UInt8 bRunSavedCreatedBaseObjectsTest;
// Message shown when a save could not be loaded.
// GLOBAL PC1.2.1 0x00B38740 XB1.2.1 ? PC1.2 0x00B38740 PC1.1 0x00AF7C80 PC1.0 0x00ADED08 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSaveGameIsCorrupt;

// Creates a reference that moved into a loaded cell.

// Called after a save is loaded.

// Saved location of a reference: its cell or worldspace, position and rotation.
// Type location src: FNV PDB.
// CLASS ReferenceData. Name src: OR PDB
struct ReferenceData
{
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ReferenceData() : iLocationID(0) {}

#ifdef XENON
    // Byte-swaps the saved data between the little-endian save format and the Xenon's big-endian layout.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Endian()
    {
        NiEndian::Swap32((char*)&iLocationID, 1);
        NiEndian::Swap32((char*)&Loc.x, 1);
        NiEndian::Swap32((char*)&Loc.y, 1);
        NiEndian::Swap32((char*)&Loc.z, 1);
        NiEndian::Swap32((char*)&Angle.x, 1);
        NiEndian::Swap32((char*)&Angle.y, 1);
        NiEndian::Swap32((char*)&Angle.z, 1);
    }
#endif

    UInt32 iLocationID;             // 00. Name src: OR PDB
    NiPoint3 Loc;                   // 04. Name src: OR PDB
    NiPoint3 Angle;                 // 10. Name src: OR PDB
};

// Saved data of a reference that changed cells.
// Type location src: FNV PDB.
// CLASS MovedReferenceData. Name src: OR PDB
struct MovedReferenceData
{
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MovedReferenceData() : iOriginalLocationID(0) {}

#ifdef XENON
    void Endian();
#endif

    UInt32 iOriginalLocationID;     // 00. Name src: OR PDB
    NiPoint3 OriginalLoc;           // 04. Name src: OR PDB
    ReferenceData RefData;          // 10. Name src: OR PDB
};

#ifdef XENON
// Byte-swaps the saved data between the little-endian save format and the Xenon's big-endian layout.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8218CD38 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void MovedReferenceData::Endian()
{
    NiEndian::Swap32((char*)&iOriginalLocationID, 1);
    NiEndian::Swap32((char*)&OriginalLoc.x, 1);
    NiEndian::Swap32((char*)&OriginalLoc.y, 1);
    NiEndian::Swap32((char*)&OriginalLoc.z, 1);
    RefData.Endian();
}
#endif

// Saved data of a created reference.
// Enum src: OR PDB.
// Type location src: inferred.
enum CreatedReferenceType
{
    CREATED_REFERENCE_NORMAL = 0,
    CREATED_REFERENCE_ARROWPROJECTILE = 1,
    CREATED_REFERENCE_MAGICPROJECTILE = 2,
    CREATED_REFERENCE_PERSISTENT = 3,
};

// Type location src: FNV PDB.
// CLASS CreatedReferenceData. Name src: OR PDB
struct CreatedReferenceData
{
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CreatedReferenceData() : eType(CREATED_REFERENCE_NORMAL), iBoundID(0) {}

#ifdef XENON
    void Endian();
#endif

    CreatedReferenceType eType;  // 00. Name src: OR PDB
    UInt32 iBoundID;                // 04. Name src: OR PDB
    ReferenceData RefData;          // 08. Name src: OR PDB
};

#ifdef XENON
// Byte-swaps the saved data between the little-endian save format and the Xenon's big-endian layout. The
// type is only swapped for saves of version 0x7C and later.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82172DB8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void CreatedReferenceData::Endian()
{
    NiEndian::Swap32((char*)&iBoundID, 1);
    RefData.Endian();
    if (pSaveLoadGame->GetCurrentVersion() >= 0x7C)
        NiEndian::Swap32((char*)&eType, 1);
}
#endif

// FUNCTION PC1.2.1 0x0045A860 XB1.2.1 0x82172E40 PC1.2 0x0045A870 PC1.1 0x00459960 PC1.0 0x00459930 XB1.0 ?.
ChangesMap::ChangesMap() :
    NiTPointerMap<unsigned int, ChangeData*>(5039)
{
}

// FUNCTION PC1.2.1 0x0045F030 XB1.2.1 ? PC1.2 0x0045F070 PC1.1 0x00457050 PC1.0 0x00457110 XB1.0 ?.
ChangesMap::~ChangesMap()
{
    RemoveAllChanges();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0045A8B0 XB1.2.1 0x82172F30 PC1.2 0x0045A8C0 PC1.1 0x00452D90 PC1.0 0x00452E80 XB1.0 ?.
void ChangesMap::RemoveAllChanges()
{
    ChangesMap* pTable = this;
    {
        void* it = pTable->GetFirstPos();
        while (it)
        {
            UInt32 iformID;
            ChangeData* pData = 0;
            pTable->GetNext(it, iformID, pData);
            ChangeData* pDataCopy = pData;
            ChangeData* pchange = pDataCopy;
            if (pchange)
            {
                delete pchange;
            }
        }
    }
    RemoveAll();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00465860 XB1.2.1 0x82175770 PC1.2 0x00465760 PC1.1 0x0045EA60 PC1.0 0x0045EA00 XB1.0 ?.
bool TESSaveLoadGame::LoadGame(BSFile* pFile, const char* apFileName, bool abLogStats)
{
#ifdef VIBLIVION
    RenderThreadTouch(RT_TOUCH_GENERAL);   // the load closes menus and resets the scene the render thread draws
#endif
#ifdef VIBLIVION_OBSE
    OBSEHooks::LoadGameScope kObseLoad;  // reports the result to OBSE on every return
#endif
    DWORD iloadStartTime = GetTickCount();
    m_bLoadingFromMainMenu = false;
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eMainMenu);
    if (ptile && ptile->GetMenu())
        this->m_bLoadingFromMainMenu = true;
    if (this->m_bLoadingFromMainMenu)
    {
        AudioManager::SetMainMenuMusic(0);
        AudioManager* paudioManager = appMain->GetAudioManager();
        if (paudioManager && paudioManager->MediaOpen(0xFFFF, 0, 1))
            paudioManager->MediaPlay();
    }
    BSFile* pNewFile = TESSaveLoadGame::PrepForLoadSave(pFile, apFileName, ACTION_LOAD);
    NiTLargeArray<FormAndFlags*> Init(0x32, 0x32);
    UInt32 isize = 0;
    if (!pNewFile || !pNewFile->m_bGood || (isize = LoadHeader(pNewFile, true)) == 0 || isize == 0xFFFFFFFF)
    {
        if ((!apFileName || !strstr(apFileName, "quicksave")) && !isize)
            Interface::CreateMessageMenu(sSaveGameIsCorrupt.uValue.str, 0, 0, "", 0);
        if (pNewFile)
        {
            if (m_pSaveGameList)
                m_pSaveGameList->Remove((SaveGameFile*)pNewFile);
            delete pNewFile;
        }
        return false;
    }
    if (m_cCurrentVersion != 0x7E && m_cCurrentVersion > 0x7D)
    {
        char pmessage[260];
        sprintf(pmessage, "You are loading a savegame with version %i, but the latest version this exe supports is %i.  It is possible that this save game will load correctly, but it is unlikely.  Select abort to skip loading.",
            this->m_cCurrentVersion, 0x7D);
        if (MessageHandler::pHandler->Assert(pmessage) == 3)
        {
            if (m_pSaveGameList)
                m_pSaveGameList->Remove((SaveGameFile*)pNewFile);
            delete pNewFile;
            return false;
        }
    }
    ReadSaveGameData(pNewFile, isize, 0, m_SavedPlayerData.pPlayerName, &m_SavedPlayerData.iLevel, 0, &m_SavedPlayerData.fGameDate, 0, &m_SavedPlayerData.iTotalPlayingTime, 0);
    if (abLogStats)
        m_pSaveLoadStats = new SaveStats();
    if (!LoadPluginList(pNewFile))
    {
        if (m_pSaveGameList)
            m_pSaveGameList->Remove((SaveGameFile*)pNewFile);
        delete pNewFile;
        delete m_pSaveLoadStats;
        m_pSaveLoadStats = 0;
        return false;
    }
    CleanupLoadSave(pNewFile);
    if (GetCurrentThreadId() == appMain->GetThread())
        m_iSaveLoadStates |= 1;
    else
        m_iSaveLoadStates |= 0x40000;
    SetSaveGameLoading(true);
    m_bReconstructedAllObjects = false;
    if (m_pSaveLoadStats)
        m_pSaveLoadStats->AddExtraStat(isize, "Save Game Header");
    CleanupMaps();
    m_pNewChanges = new ChangesMap();
    UInt32 inumericIDArrayOffset;
    {
        UInt32 componentSize = 1;
        pNewFile->BinaryRead(&inumericIDArrayOffset, 4, &componentSize, 1);
    }
    UInt32 iformCount;
    {
        UInt32 componentSize = 1;
        pNewFile->BinaryRead(&iformCount, 4, &componentSize, 1);
    }
    if (!inumericIDArrayOffset)
    {
        if (GetCurrentThreadId() == appMain->GetThread())
            m_iSaveLoadStates &= ~1;
        else
            m_iSaveLoadStates &= ~0x40000;
        SetSaveGameLoading(false);
        DisplayCorruptSaveGameMessage(pNewFile);
        if (m_pSaveGameList)
            m_pSaveGameList->Remove((SaveGameFile*)pNewFile);
        delete pNewFile;
        delete m_pNewChanges;
        m_pNewChanges = 0;
        return false;
    }
#ifdef VIBLIVION_OBSE
    OBSEHooks::PreLoadGame(pNewFile->pFileName);
#endif
    pIOManager->eLoadingQueuedPriority = IO_TASK_PRIORITY_VERY_LOW;
    pIOManager->Pause();
    StartLoadingSequence();
    UInt32 iseekBackOffset = pNewFile->Tell();
    pNewFile->Seek(inumericIDArrayOffset + m_iFileStartPosition, NiFile::ms_iSeekSet);
    LoadNumericIDArrays(pNewFile);
    pNewFile->Seek(iseekBackOffset, NiFile::ms_iSeekSet);
    pDataHandler->SetMasterFileLargeBuffer(0xFFFFFFFE);
    LoadGlobalData(pNewFile);
    pDataHandler->SetMasterFileLargeBuffer(0xFFFFFFFF);

    FormAndFlags* pplayerFormAndFlags = 0;
    for (UInt32 i = 0; i < iformCount; i++)
    {
        LoadingMenu::ChaseBarUpdate(0);
        LoadFormHeader header;
        {
            UInt32 componentSize = 1;
            pNewFile->BinaryRead(&header, 0xC, &componentSize, 1);
        }
#ifdef XENON
        header.Endian();
#endif
        UInt32 itempID = header.iFormID;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        if (itempID == 0xFEFFFFFF)
        {
            bool binSEWorld = false;
            float fSECrimeGold = 0.0f;
            {
                UInt32 componentSize = 1;
                pNewFile->BinaryRead(&binSEWorld, 1, &componentSize, 1);
            }
            {
                UInt32 componentSize = 1;
                pNewFile->BinaryRead(&fSECrimeGold, 4, &componentSize, 1);
            }
#ifdef XENON
            EndianConvert(&fSECrimeGold, 4, 4);
#endif
            pPlayer->bInSEWorld = binSEWorld;
            pPlayer->fCrimeGoldSE = fSECrimeGold;
            continue;
        }
#endif
        UInt32 resolved = ConvertNumericID(itempID);
        if (!resolved)
        {
            Warning("Load Error: Plugin for form with ID %08X does not exist.  Its loading will be skipped.", itempID);
            pNewFile->Seek(header.iSize, NiFile::ms_iSeekCur);
            continue;
        }
        header.iFormID = resolved;
        SetCurrentVersion(header.cVersion);
        bool bvalid = true;
        TESForm* pform = TESForm::GetFormByNumericID(header.iFormID);
        if (header.iFlags & 2)
        {
            if (header.iFlags & 4)
            {
                // Cell: drop it when its saved coordinates do not match.
                UInt32 iworldspaceID = 0;
                SInt32 icellX = 0;
                SInt32 icellY = 0;
                UInt32 read = 0;
                if (pSaveLoadGame->m_cCurrentVersion >= 0x5B)
                {
                    if (header.iFlags & 0x4000000)
                    {
                        struct
                        {
                            UInt16 worldIndex;
                            SInt8 x;
                            SInt8 y;
                        } ibufferOverrun;
                        pSaveLoadGame->ReadFile(pNewFile, &ibufferOverrun, sizeof(ibufferOverrun));
#ifdef XENON
                        NiEndian::Swap16((char*)&ibufferOverrun.worldIndex, 1);
#endif
                        icellX = ibufferOverrun.x;
                        icellY = ibufferOverrun.y;
                        read = sizeof(ibufferOverrun);
                        iworldspaceID = GetWorldSpaceIDFromArray(ibufferOverrun.worldIndex);
                    }
                    else if (header.iFlags & 0x2000000)
                    {
                        struct
                        {
                            UInt16 worldIndex;
                            SInt16 x;
                            SInt16 y;
                        } ibufferOverrun;
                        pSaveLoadGame->ReadFile(pNewFile, &ibufferOverrun, sizeof(ibufferOverrun));
#ifdef XENON
                        EndianConvert(&ibufferOverrun, sizeof(ibufferOverrun), 2);
#endif
                        icellX = ibufferOverrun.x;
                        icellY = ibufferOverrun.y;
                        read = sizeof(ibufferOverrun);
                        iworldspaceID = GetWorldSpaceIDFromArray(ibufferOverrun.worldIndex);
                    }
                }
                if (pSaveLoadGame->m_cCurrentVersion < 0x5B)
                {
                    UInt32 ibufferOverrun[3];
                    pSaveLoadGame->ReadFile(pNewFile, ibufferOverrun, 0xC);
#ifdef XENON
                    EndianConvert(ibufferOverrun, 0xC, 4);
#endif
                    icellX = ibufferOverrun[1];
                    icellY = ibufferOverrun[2];
                    read = 0xC;
                    iworldspaceID = GetNumericIDFromArray(ibufferOverrun[0]);
                }
                pNewFile->Seek(-(SInt32)read, NiFile::ms_iSeekCur);
                pform = TESForm::GetFormByNumericID(header.iFormID);
                TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(pform);
                if (!pcell || pcell->GetDataX() != icellX || pcell->GetDataY() != icellY)
                {
                    m_pCreatedExteriorCells->AddCell(iworldspaceID, header.iFormID, icellX, icellY);
                    if (pform)
                        DeleteForm(pform);
                    pform = 0;
                }
            }
            else
            {
                {
                    // Created reference.
                    CreatedReferenceData createdData;
                    pSaveLoadGame->ReadFile(pNewFile, &createdData, 0x24);
#ifdef XENON
                    createdData.Endian();
#endif
                    createdData.iBoundID = GetNumericIDFromArray(createdData.iBoundID);
                    createdData.RefData.iLocationID = GetNumericIDFromArray(createdData.RefData.iLocationID);
                    pNewFile->Seek(-0x24, NiFile::ms_iSeekCur);
                    TESForm* plocation = TESForm::GetFormByNumericID(createdData.RefData.iLocationID);
                    TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(plocation);
                    TESWorldSpace* pworld = dynamic_cast<TESWorldSpace*>(plocation);
                    if (IsInvalidPoint(&createdData.RefData.Loc))
                    {
                        bvalid = false;
                    }
                    else
                    {
                        if (pworld)
                        {
                            SInt32 icellX = FastFloatToInt(createdData.RefData.Loc.x);
                            SInt32 icellY = FastFloatToInt(createdData.RefData.Loc.y);
                            pcell = pworld->GetCellFromCellCoord(icellX >> 12, icellY >> 12);
                        }
                        if ((pcell && tes->IsCellLoaded(pcell, false)) || createdData.eType == CREATED_REFERENCE_PERSISTENT)
                        {
                            TESForm* old = TESForm::GetFormByNumericID(header.iFormID);
                            if (old)
                            {
                                ChangeData* pchange = m_pChanges->GetChanges(old);
                                UInt32 oldFlags = 0;
                                if (pchange)
                                    oldFlags = pchange->GetFlags();
                                UInt32 currentFlags = CheckFlags(old, oldFlags);
                                UInt32 iresetobject = ~header.iFlags & currentFlags & 0xFFF;
                                if (iresetobject)
                                {
                                    if (dynamic_cast<Actor*>(old))
                                        iresetobject &= ~0x40;
                                    if (iresetobject & ~0x800)
                                        DeleteForm(old);
                                }
                            }
                            pform = CreateReference(header.iFormID, &createdData);
                        }
                        else
                        {
                            if (pcell && pcell->GetInterior())
                                m_pInteriorCellMap->AddReference(createdData.RefData.iLocationID, header.iFormID);
                            else if (pworld)
                                m_pExteriorCellMap->AddReference(createdData.RefData.iLocationID, header.iFormID, createdData.RefData.Loc);
                            else
                            {
                                Warning("Worldspace %08X could not be found while loading a created reference.  Its loading will be skipped.", createdData.RefData.iLocationID);
                                pNewFile->Seek(header.iSize, NiFile::ms_iSeekCur);
                                continue;
                            }
                            if (pform)
                            {
                                DeleteForm(pform);
                                pform = 0;
                            }
                        }
                    }
                }

            }
        }
        else
        {
            if (header.iFlags & 0x80000000)
            {
                // Reference that changed cells.
                MovedReferenceData movedData;
                pSaveLoadGame->ReadFile(pNewFile, &movedData, 0x2C);
#ifdef XENON
                movedData.Endian();
#endif
                movedData.iOriginalLocationID = GetNumericIDFromArray(movedData.iOriginalLocationID);
                movedData.RefData.iLocationID = GetNumericIDFromArray(movedData.RefData.iLocationID);
                pNewFile->Seek(-0x2C, NiFile::ms_iSeekCur);
                TESForm* worldForm = TESForm::GetFormByNumericID(movedData.RefData.iLocationID);
                TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(worldForm);
                TESWorldSpace* pworld = dynamic_cast<TESWorldSpace*>(worldForm);
                if (pworld)
                {
                    SInt32 icellX = FastFloatToInt(movedData.RefData.Loc.x);
                    SInt32 icellY = FastFloatToInt(movedData.RefData.Loc.y);
                    pcell = pworld->GetCellFromCellCoord(icellX >> 12, icellY >> 12);
                }
                if (pcell && tes->IsCellLoaded(pcell, false))
                {
                    if (!pform)
                    {
                        TESObjectREFR* pref = (TESObjectREFR*)CreateReferenceFromFile(header.iFormID, &movedData);
                        pform = pref;
                        pcell->AddReference(pref);
                    }
                }
                else
                {
                    if (pform)
                    {
                        TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(pform);
                        if (pref && pref->GetParentCell())
                            pref->GetParentCell()->RemoveReference(pref);
                        DeleteForm(pform);
                        pform = 0;
                    }
                    if (pcell && pcell->GetInterior())
                    {
                        m_pInteriorCellMap->AddReference(movedData.RefData.iLocationID, header.iFormID);
                        m_MovedReferencesList.AddHead(header.iFormID);
                    }
                    else if (pworld)
                    {
                        m_pExteriorCellMap->AddReference(movedData.RefData.iLocationID, header.iFormID, movedData.RefData.Loc);
                        m_MovedReferencesList.AddHead(header.iFormID);
                    }
                    else
                    {
                        Warning("Worldspace %08X could not be found while loading a reference that changed cells.  Its loading will be skipped.", movedData.RefData.iLocationID);
                        pNewFile->Seek(header.iSize, NiFile::ms_iSeekCur);
                        continue;
                    }
                }
            }
            else
            {
                // Moved reference: create it if its saved cell is loaded.
                ChangeData* pchange;
                if (!pform && (pchange = m_pChanges->GetChanges(header.iFormID)) != 0 && (pchange->GetFlags() & 0x80000000) && pchange->GetBuffer())
                {
                    MovedReferenceData movedData;
                    memcpy(&movedData, (UInt8*)pchange->GetBuffer() + 4, sizeof(movedData));
#ifdef XENON
                    movedData.Endian();
#endif
                    movedData.iOriginalLocationID = GetNumericIDFromArray(movedData.iOriginalLocationID);
                    movedData.RefData.iLocationID = GetNumericIDFromArray(movedData.RefData.iLocationID);
                    TESForm* plocation = TESForm::GetFormByNumericID(movedData.iOriginalLocationID);
                    TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(plocation);
                    TESWorldSpace* pworld = dynamic_cast<TESWorldSpace*>(plocation);
                    if (pworld)
                    {
                        SInt32 icellX = FastFloatToInt(movedData.OriginalLoc.x);
                        SInt32 icellY = FastFloatToInt(movedData.OriginalLoc.y);
                        pcell = pworld->GetCellFromCellCoord(icellX >> 12, icellY >> 12);
                    }
                    if (pcell && tes->IsCellLoaded(pcell, false))
                    {
                        TESObjectREFR* pref = (TESObjectREFR*)CreateReferenceFromFile(header.iFormID, &movedData);
                        pform = pref;
                        pcell->AddReference(pref);
                    }
                }
            }
        }
        {
            TESObjectREFR* pFormRef = dynamic_cast<TESObjectREFR*>(pform);
            if (pform && pform->GetFormType() != header.cFormType)
            {
                Warning("Load Error: Form with ID %08X was saved with form type %s, but currently has form type %s.  Its loading will be skipped.",
                    header.iFormID, TESForm::GetFormTypeString(header.cFormType), pform->GetFormTypeString());
                bvalid = false;
            }
            else if (pFormRef && !pFormRef->GetObjectReference())
            {
                Warning("Load Error: Reference with ID %08X and saved with form type %s has no bound object.  Its loading will be skipped.",
                    header.iFormID, TESForm::GetFormTypeString(header.cFormType));
                bvalid = false;
            }
            if (!bvalid)
            {
                pNewFile->Seek(header.iSize, NiFile::ms_iSeekCur);
            }
            else if (pform)
            {
                UInt32 oldFlags = 0;
                ChangeData* pchange = m_pChanges->GetChanges(pform);
                if (pchange)
                    oldFlags = pchange->GetFlags();
                UInt32 curFlags = CheckFlags(pform, oldFlags);
                RevertStateInfo* saved = GetRevertStateInfo(pform);
                m_iRevertState = REVERT_BEFORE;
                pform->Revert(curFlags & 0x1FFFF080);
                UInt32 iresetobject = (UInt16)curFlags & (UInt16)~header.iFlags & 0xFFF;
                if (iresetobject)
                {
                    if (dynamic_cast<TESObjectREFR*>(pform))
                    {
                        iresetobject &= ~0x800;
                        if (dynamic_cast<Actor*>(pform))
                            iresetobject &= ~0x40;
                    }
                    if (iresetobject && pform != pPlayer && !pDataHandler->IsFormIDCreated(pform->GetFormID()))
                    {
                        if (pDataHandler->IsFormIDCreated(pform->GetFormID()))
                            Warning("Created form %08X with type %s is going to be reset due to flags: %08X.  Header flags: %08X  Current Flags: %08X",
                        pform->GetFormID(), pform->GetFormTypeString(), iresetobject, header.iFlags, curFlags);
                        ResetObject(pform, iresetobject, header.iFlags);
                        bool wasLoading = GetLoading();
                        if (pform->GetFormType() == CELL_ID)
                        {
                            if (GetCurrentThreadId() == appMain->GetThread())
                                m_iSaveLoadStates &= ~1;
                            else
                                m_iSaveLoadStates &= ~0x40000;
                        }
                        pform->InitItem();
                        SetLoading(wasLoading);
                        if (!InitObject(pform, iresetobject, true))
                        {
                            Warning("InitObject deleted form %08X with type %i.  Continuing should be possible.", header.iFormID, header.cFormType);
                            pFile->Seek(header.iSize, NiFile::ms_iSeekCur);
                            continue;
                        }
                    }
                }
                m_pNewChanges->SetChanges(pform->GetFormID(), header.iFlags);
                UInt8* data = (UInt8*)CreateBuffer(header.iSize);
                ReadFile(pNewFile, data, header.iSize);
                m_pCurrentlyLoadingFormHeader = &header;
                LoadInitialData(pform, header.iFlags);
                pform->LoadGame(header.iFlags, curFlags);
                m_pCurrentlyLoadingFormHeader = 0;
                FormAndFlags* pformAndFlags = new FormAndFlags(pform, header.iFlags, curFlags, header.cVersion);
                if (pform != pPlayer)
                    Init.Add(pformAndFlags);
                else
                    pplayerFormAndFlags = pformAndFlags;
                UInt32 left = (UInt32)((UInt8*)m_pBuffer - header.iSize - data);
                if (left && left != 0xFFFFFFFE)
                    MessageHandler::pHandler->Assert("LoadGame() call did not properly empty buffer.  See Warnings.txt for more info.");
                m_iRevertState = 0x60000000;
                pform->Revert(curFlags & 0x60000000);
                ProcessRevertStateInfo(pform, saved);
                DestroyBuffer(data);
                m_pChanges->RemoveChanges(pform->GetFormID(), true);
                if (m_iQueuedRemoveChanges)
                {
                    m_pNewChanges->RemoveChange(pform, m_iQueuedRemoveChanges);
                    m_iQueuedRemoveChanges = 0;
                }
                if (m_pSaveLoadStats)
                    m_pSaveLoadStats->AddStats(&header);
            }
            else
            {
                // The form is not loaded: keep its changes for the next save.
                if (header.iSize)
                {
                    BufferHeader bufferHeader;
                    bufferHeader.iSize = header.iSize;
                    bufferHeader.cFormType = header.cFormType;
                    bufferHeader.cVersion = header.cVersion;
                    UInt8* data = (UInt8*)CreateBuffer(header.iSize + sizeof(bufferHeader));
                    if (GetCurrentThreadId() == appMain->GetThread())
                        m_iSaveLoadStates &= ~1;
                    else
                        m_iSaveLoadStates &= ~0x40000;
                    pSaveLoadGame->SaveGameData(&bufferHeader, sizeof(bufferHeader));
                    if (GetCurrentThreadId() == appMain->GetThread())
                        m_iSaveLoadStates |= 1;
                    else
                        m_iSaveLoadStates |= 0x40000;
                    ReadFile(pNewFile, m_pBuffer, header.iSize);
                    m_pNewChanges->SetChangeBuffer(header.iFormID, header.iFlags, data);
                }
                else
                {
                    m_pNewChanges->SetChanges(header.iFormID, header.iFlags);
                }
                m_pChanges->RemoveChanges(header.iFormID, true);
                if (m_pSaveLoadStats)
                    m_pSaveLoadStats->AddStats(&header);
            }
            m_cCurrentVersion = m_cMinorVersion;
        }
    }

    RevertCurrentChanges(true);
    pIOManager->Resume();
    InitForms(&Init, pplayerFormAndFlags, true);
    if (pplayerFormAndFlags)
        delete pplayerFormAndFlags;
    PerformDeferredDeletions();
    PerformDeferredInitActorPackages();
    UpdateStatsMenu();
    g_processManager.AnimateDeadActors();
    g_processManager.SortProcessList(PROCESS_TYPE_MIDDLE_HIGH);
    g_processManager.SortProcessList(PROCESS_TYPE_MIDDLE_LOW);
    tes->FinishLoad();
    LoadQueuedData(1);
    LoadFinalData(pNewFile);
    g_processManager.HandleInvalidPositions();
    g_processManager.RebuildActorsCloseToPlayer();
    pModelLoader->ClearUnusedModels();
    EndLoadingSequence();
    SetLoading(false);
    m_iSaveLoadStates &= ~0x800;
    m_bReconstructedAllObjects = false;
    pPlayer->ClearMapMarkerStructList();
    pPlayer->ResetMapMarkerStructList();
    pPlayer->CheckForQuestTargetUpdate(pPlayer);
    pPlayer->DisableConflictingObjects();
    pDataHandler->UpdateAutoCalcNPCs();
    ResetVersions();
    m_cCurrentVersion = SAVE_GAME_VERSION;
#ifdef VIBLIVION_OBSE
    OBSEHooks::LoadGame(pNewFile->pFileName);
    kObseLoad.bLoaded = true;
#endif
    if (m_pSaveLoadStats)
    {
        m_pSaveLoadStats->PrintStats(pNewFile->pFileName);
        delete m_pSaveLoadStats;
        m_pSaveLoadStats = 0;
    }
    if (m_pSaveGameList)
        m_pSaveGameList->Remove((SaveGameFile*)pNewFile);
    delete pNewFile;
    bRunSavedCreatedBaseObjectsTest = 1;
    char pmessage[260];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    sprintf(pmessage, "LoadGame took %.2f seconds\n", (float)(GetTickCount() - iloadStartTime) / 1000.0f);
#else
    sprintf(pmessage, "LoadGame took %.2f seconds\n", (float)(GetTickCount() - iloadStartTime) / 1000.0);
#endif
    Repro::OnWorldReplaced();
    return true;
}

// FUNCTION PC1.2.1 0x00462260 XB1.2.1 0x82172EC0 PC1.2 0x004622A0 PC1.1 0x004599B0 PC1.0 0x00459980 XB1.0 ?.

// FUNCTION PC1.2.1 0x0045AA80 XB1.2.1 0x82173560 PC1.2 0x0045AA90 PC1.1 0x00459A40 PC1.0 0x00459A10 XB1.0 ?.
ExteriorCellNewReferencesMap::ExteriorCellNewReferencesMap()
{
}

// FUNCTION PC1.2.1 0x0045A940 XB1.2.1 0x821732A0 PC1.2 0x0045A950 PC1.1 0x004599D0 PC1.0 0x004599A0 XB1.0 ?.
InteriorCellNewReferencesMap::InteriorCellNewReferencesMap()
{
}

// FUNCTION PC1.2.1 0x0045A990 XB1.2.1 0x82173380 PC1.2 0x0045A9A0 PC1.1 0x004570A0 PC1.0 0x00457160 XB1.0 ?.
InteriorCellNewReferencesMap::~InteriorCellNewReferencesMap()
{
    void* it = GetFirstPos();
    while (it)
    {
        UInt32 iformID;
        BSSimpleList<UInt32>* plist = 0;
        GetNext(it, iformID, plist);
        if (plist)
        {
            while (plist->m_pkNext)
            {
                BSSimpleList<UInt32>* pNext = plist->m_pkNext->m_pkNext;
                delete plist->m_pkNext;
                plist->m_pkNext = pNext;
            }
            plist->m_item = 0;
            delete plist;
        }
    }
    RemoveAll();
}

// FUNCTION PC1.2.1 0x0045AAD0 XB1.2.1 0x82173640 PC1.2 0x0045AAE0 PC1.1 0x004571B0 PC1.0 0x00457270 XB1.0 ?.
ExteriorCellNewReferencesMap::~ExteriorCellNewReferencesMap()
{
    void* it = GetFirstPos();
    while (it)
    {
        UInt32 uiCell;
        BSSimpleList<ExteriorCellReferenceData*>* pdatalist = 0;
        GetNext(it, uiCell, pdatalist);
        BSSimpleList<ExteriorCellReferenceData*>* plist = pdatalist;
        BSSimpleList<ExteriorCellReferenceData*>* pNode = plist;
        if (plist)
        {
            while (pNode)
            {
                if (pNode->m_item)
                    delete pNode->m_item;
                pNode = pNode->m_pkNext;
            }
            while (plist->m_pkNext)
            {
                BSSimpleList<ExteriorCellReferenceData*>* pNext = plist->m_pkNext->m_pkNext;
                delete plist->m_pkNext;
                plist->m_pkNext = pNext;
            }
            plist->m_item = 0;
            delete plist;
        }
    }
    RemoveAll();
}

// FUNCTION PC1.2.1 0x0045F0B0 XB1.2.1 0x821735E0 PC1.2 0x0045F0F0 PC1.1 0x00459A90 PC1.0 0x00459A60 XB1.0 ?.

// FUNCTION PC1.2.1 0x0045F090 XB1.2.1 0x82173320 PC1.2 0x0045F0D0 PC1.1 0x00459A20 PC1.0 0x004599F0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00452180 XB1.2.1 0x82178400 PC1.2 0x00452340 PC1.1 0x0044CC50 PC1.0 0x0044CDA0 XB1.0 ?.
UInt32 TESSaveLoadGame::ConvertNumericID(UInt32 aiFormID)
{
    UInt8 index = aiFormID >> 24;
    if (!m_pFileIndexArray || index == 0xFF)
        return aiFormID;
    if (index < m_iSavedPluginCount)
    {
        UInt8 cnewFileIndex = m_pFileIndexArray[index];
        if (cnewFileIndex != 0xFF)
            return (cnewFileIndex << 24) + (aiFormID & 0xFFFFFF);
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004533F0 XB1.2.1 0x82174DA8 PC1.2 0x004533E0 PC1.1 0x00453BF0 PC1.0 0x00453CE0 XB1.0 ?.
UInt32 TESSaveLoadGame::GetChangeFlags(TESForm* apForm, bool abUseEitherMap)
{
    ChangeData* pchange;
    if (abUseEitherMap && m_pNewChanges)
    {
        pchange = 0;
        m_pNewChanges->GetAt(apForm->GetFormID(), pchange);
        if (pchange)
            return pchange->GetFlags();
    }
    pchange = 0;
    m_pChanges->GetAt(apForm->GetFormID(), pchange);
    if (pchange)
        return pchange->GetFlags();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00452CF0 XB1.2.1 ? PC1.2 0x00452CE0 PC1.1 0x00452F00 PC1.0 0x00452FF0 XB1.0 ?.
ChangeData* ChangesMap::SetChangeBuffer(UInt32 aiFormID, UInt32 aiFlags, void* apBuffer)
{
    ChangeData* pChangeData = SetChanges(aiFormID, aiFlags);
    pChangeData->SetBuffer(apBuffer);
    return pChangeData;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESSaveLoadGame::LoadBuffer(BSFile* apFile, void* apBuffer, UInt32 aiSize)
{
    apFile->NiBinaryStream::Read(apBuffer, aiSize);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0045BB00 XB1.2.1 ? PC1.2 0x0045C4D0 PC1.1 0x00453FF0 PC1.0 0x00454830 XB1.0 ?.
UInt32 TESSaveLoadGame::ReadFile(BSFile* apFile, void* apData, UInt32 aiSize)
{
    unsigned int componentSize = 1;
    return apFile->BinaryRead(apData, aiSize, &componentSize, 1);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0045C4A0 XB1.2.1 0x82178288 PC1.2 0x0045C480 PC1.1 0x00454720 PC1.0 0x004547E0 XB1.0 ?.
void TESSaveLoadGame::SaveBuffer(BSFile* apFile, void* apBuffer, UInt32 aiSize)
{
    if (((UInt8)(m_iSaveLoadStates >> 9)) & 1)
        m_iSimulationFileSize += aiSize;
    else
        apFile->NiBinaryStream::Write(apBuffer, aiSize);
}

#ifdef XENON
// FUNCTION PC1.2.1 - XB1.2.1 0x8218CDD0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESSaveLoadGame::ReadFileEndian(BSFile* apFile, void* apData, UInt32 aiSize, UInt32 aiElementSize)
{
    ReadFile(apFile, apData, aiSize);
    EndianConvert(apData, aiSize, aiElementSize);
}

// FUNCTION PC1.2.1 - XB1.2.1 0x82178300 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESSaveLoadGame::WriteFileEndian(BSFile* apFile, void* apData, UInt32 aiSize, UInt32 aiElementSize)
{
    if (GetSimulatedMode())
    {
        m_iSimulationFileSize += aiSize;
        return;
    }
    EndianConvert(apData, aiSize, aiElementSize);
    UInt32 componentSize = 1;
    apFile->m_pfnWrite(apFile, apData, aiSize, &componentSize, 1);
    EndianConvert(apData, aiSize, aiElementSize);
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00452170 XB1.2.1 ? PC1.2 0x00452330 PC1.1 F0x007C60A0 PC1.0 0x0044CD90 XB1.0 ?.
void TESSaveLoadGame::AdvanceBuffer(UInt32 aiSize)
{
    m_pBuffer = (UInt8*)m_pBuffer + aiSize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00453500 XB1.2.1 ? PC1.2 0x004534F0 PC1.1 0x0044CD00 PC1.0 0x0044CE50 XB1.0 ?.
void* TESSaveLoadGame::CreateBuffer(UInt32 aiSize)
{
    m_pBuffer = g_formHeap.AllocateMemory(aiSize, 1);
    if (!m_pBuffer)
        Error("Could not create save buffer, out of memory.");
    return m_pBuffer;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00452230 XB1.2.1 ? PC1.2 0x004523F0 PC1.1 0x0044CD30 PC1.0 0x0044CE80 XB1.0 ?.
void TESSaveLoadGame::DestroyBuffer(void* apBuffer)
{
    g_formHeap.FreeIfNotNull(apBuffer);
    m_pBuffer = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0045A170 XB1.2.1 ? PC1.2 0x0045A160 PC1.1 0x00452510 PC1.0 0x00452660 XB1.0 ?.
bool TESSaveLoadGame::UseSaveGameBlocks()
{
    if (pSaveLoadGame->m_cCurrentVersion >= 0x1F && pSaveLoadGame->m_cCurrentVersion < 0x5A)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045A530 XB1.2.1 0x8218BAD0 PC1.2 0x0045A520 PC1.1 0x00452880 PC1.0 0x004529D0 XB1.0 ?.
void TESSaveLoadGame::SetLoading(bool abValue)
{
    UInt32 mainThreadID = appMain->GetThread();
    if (GetCurrentThreadId() == mainThreadID)
    {
        if (abValue)
            m_iSaveLoadStates |= 1;
        else
            m_iSaveLoadStates &= 0xFFFFFFFE;
    }
    else if (abValue)
        m_iSaveLoadStates |= 0x40000;
    else
        m_iSaveLoadStates &= 0xFFFBFFFF;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045A140 XB1.2.1 ? PC1.2 0x0045A130 PC1.1 0x004524D0 PC1.0 0x00452620 XB1.0 ?.
void TESSaveLoadGame::SetCurrentVersion(UInt8 acVersion)
{
    if (acVersion < 0x13)
        Warning("Savegame loading error: Attempting to set the current version to %i.  The oldest compatible version is %i.  Errors may occur.", acVersion, 0x13);
    m_cCurrentVersion = acVersion;
}

// FUNCTION PC1.2.1 0x004528B0 XB1.2.1 0x8218C4D8 PC1.2 0x00452890 PC1.1 0x00452C10 PC1.0 0x00452CD0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0045A5F0 XB1.2.1 0x8218C600 PC1.2 0x0045A5E0 PC1.1 0x00457010 PC1.0 0x004570D0 XB1.0 ?.
template class NiTMapBase<DFALL<NiTSimpleList<ExpiredCellData * > * >, unsigned int, NiTSimpleList<ExpiredCellData * > * >;

// FUNCTION PC1.2.1 0x0045EFC0 XB1.2.1 0x8218C470 PC1.2 0x0045F000 PC1.1 0x00456E60 PC1.0 0x00456F20 XB1.0 ?.
template <>
NiTMap<unsigned int, NiTSimpleList<ExpiredCellData * > *>::~NiTMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x00462240 XB1.2.1 0x8218BBD0 PC1.2 0x00462280 PC1.1 0x00459910 PC1.0 0x004598E0 XB1.0 ?.
template class NiTMap<unsigned int, NiTSimpleList<ExpiredCellData * > * >;

// Specialized below; declared before the class instantiation.
template <> void NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned char, BSSimpleList<LoadFormHeader*>*>::SetAt(unsigned char key, BSSimpleList<LoadFormHeader*>* value);

// FUNCTION PC1.2.1 0x0045A5C0 XB1.2.1 0x8218C598 PC1.2 0x0045A5B0 PC1.1 0x00456FD0 PC1.0 0x00457090 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned char, BSSimpleList<LoadFormHeader * > * >;

// FUNCTION PC1.2.1 0x0045EF00 XB1.2.1 ? PC1.2 0x0045EF10 PC1.1 0x004597B0 PC1.0 0x00459780 XB1.0 ?.
template <>
NiTPointerMap<unsigned char, BSSimpleList<LoadFormHeader * > *>::NiTPointerMap(UInt32 hashSize)
    : NiTMapBase<NiTPointerAllocator<UInt32>, unsigned char, BSSimpleList<LoadFormHeader * > *>(hashSize)
{
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0045EF50 XB1.2.1 ? PC1.2 0x0045EF90 PC1.1 0x004598A0 PC1.0 0x00459870 XB1.0 ?.
template <>
NiTPointerMap<unsigned char, BSSimpleList<LoadFormHeader * > *>::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x00462220 XB1.2.1 0x8218BB58 PC1.2 0x00462260 PC1.1 0x00459880 PC1.0 0x00459850 XB1.0 ?.
template class NiTPointerMap<unsigned char, BSSimpleList<LoadFormHeader * > * >;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004606D0 XB1.2.1 0x8217D478 PC1.2 0x00460710 PC1.1 0x0045A990 PC1.0 0x0045A960 XB1.0 ?.
CPP_INLINE void TESSaveLoadGame::ClearFormID(UInt32 aiFormID)
{
    TESForm* pform = TESForm::GetFormByNumericID(aiFormID);
    if (pform)
        DeleteForm(pform);
    else
        m_pChanges->RemoveChanges(aiFormID, true);
}

// Quickload status messages.
// GLOBAL PC1.2.1 0x00B38798 XB1.2.1 ? PC1.2 0x00B38798 PC1.1 0x00AF85DC PC1.0 0x00ADF7A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sQuickLoading;
// GLOBAL PC1.2.1 0x00B387B0 XB1.2.1 ? PC1.2 0x00B387B0 PC1.1 0x00AF77F0 PC1.0 0x00ADF298 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sFileNotFound;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00453970 XB1.2.1 ? PC1.2 0x00453960 PC1.1 0x004547D0 PC1.0 0x004548C0 XB1.0 ?.
bool TESSaveLoadGame::HasReferenceMoved(TESObjectCELL* apCell, TESObjectREFR* apRef, UInt32 aiReferenceID)
{
#if OBLIVION_VERSION < OBLIVION_1_1_425
    // 1.0 tests the plain loading flag and removes without checking the change flags.
    bool bMoving = GetLoading();
    if (bMoving)
    {
        if (apRef && apRef->GetParentCell() && apRef->GetParentCell() != apCell)
            apRef->GetParentCell()->RemoveReference(apRef);
    }
#else
    bool bMoving = GetSaveGameLoading();
    if (bMoving)
    {
        if (apRef && apRef->GetParentCell() && apRef->GetParentCell() != apCell)
        {
            ChangeData* pData = 0;
            m_pChanges->GetAt(apRef->GetFormID(), pData);
            if ((pData ? pData->GetFlags() : 0) & 0xC)
                apRef->GetParentCell()->RemoveReference(apRef);
        }
    }
#endif
    BSSimpleList<UInt32>* pNode;
    for (pNode = &m_MovedReferencesList; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->m_item == aiReferenceID)
            break;
    }
    return pNode != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00466B00 XB1.2.1 0x82185D28 PC1.2 0x004669A0 PC1.1 0x0045FBA0 PC1.0 0x0045FB40 XB1.0 ?.
bool TESSaveLoadGame::Quickload()
{
    bool bResult = true;
    m_bQuickloading = true;
    Interface::ShowText(sQuickLoading.uValue.str, 0, 1, 1.0f);
    if (!LoadGame(0, "quicksave", false))
    {
        Interface::ShowText(sFileNotFound.uValue.str, 0, 1, 1.0f);
        bResult = false;
    }
    this->m_bQuickloading = false;
    return bResult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0045DE30 XB1.2.1 0x82187E00 PC1.2 0x0045DE40 PC1.1 0x00459070 PC1.0 0x00459040 XB1.0 ?.
void TESSaveLoadGame::SaveCreatedBaseObjects(BSFile* apFile)
{
    UInt32 icount = 0;
    for (BSSimpleList<UInt32>*plist = &m_CreatedBaseObjectsList; plist; plist = plist->m_pkNext)
    {
        TESForm* pform = TESForm::GetFormByNumericID(plist->GetItem());
        if (!pform)
            continue;
        TESBoundObject* pbound = dynamic_cast<TESBoundObject*>(pform);
        SpellItem* pspell = dynamic_cast<SpellItem*>(pform);
        TESEnchantableForm* penchantable = dynamic_cast<TESEnchantableForm*>(pform);
        if (penchantable)
        {
            if (!penchantable->GetFormEnchanting())
                continue;
            if (pDataHandler->IsFormIDCreated(penchantable->GetFormEnchanting()->GetFormID()))
                icount++;
        }
        if (pbound || pspell)
            icount++;
    }
#ifdef XENON
    WriteFileEndian(apFile, &icount, 4, 4);
#else
    WriteFile(apFile, &icount, 4);
#endif
    if (!icount)
        return;
    for (BSSimpleList<UInt32>* plist = &m_CreatedBaseObjectsList; plist; plist = plist->m_pkNext)
    {
        UInt32 iformID = plist->GetItem();
        TESForm* pform = TESForm::GetFormByNumericID(iformID);
        if (!pform)
            continue;
        TESBoundObject* pbound = dynamic_cast<TESBoundObject*>(pform);
        SpellItem* pspell = dynamic_cast<SpellItem*>(pform);
        if (!pbound && !pspell)
            continue;
        TESEnchantableForm* penchantable = dynamic_cast<TESEnchantableForm*>(pform);
        if (penchantable)
        {
            EnchantmentItem* penchant = penchantable->GetFormEnchanting();
            if (!penchant)
            {
                Warning("Enchantable item %08X with no enchantment exists in the created base objects list.", iformID);
                continue;
            }
            if (penchant && pDataHandler->IsFormIDCreated(penchant->GetFormID()))
            {
                penchant->Save();
                UInt32 ilength = TESForm::iBufferSize;
                WriteFile(apFile, TESForm::pFormBuffer, ilength);
                if (m_pSaveLoadStats)
                {
                    LoadFormHeader header;
                    header.cFormType = penchant->GetFormType();
                    header.iFormID = penchant->GetFormID();
                    header.iSize = (UInt16)ilength;
                    header.iFlags = 0;
                    m_pSaveLoadStats->AddStats(&header);
                }
                penchant->FreeFormBuffer();
            }
        }
        pform->Save();
        UInt32 ilength = TESForm::iBufferSize;
        WriteFile(apFile, TESForm::pFormBuffer, ilength);
        if (m_pSaveLoadStats)
        {
            LoadFormHeader header;
            header.cFormType = pform->GetFormType();
            header.iFormID = iformID;
            header.iSize = (UInt16)ilength;
            header.iFlags = 0;
            m_pSaveLoadStats->AddStats(&header);
        }
        pform->FreeFormBuffer();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00461310 XB1.2.1 0x82188150 PC1.2 0x00461350 PC1.1 0x0045B0F0 PC1.0 0x0045B0C0 XB1.0 ?.
void TESSaveLoadGame::LoadCreatedBaseObjects(BSFile* apFile)
{
    m_CreatedBaseObjectsList.RemoveAll();
    UInt32 icount;
#ifdef XENON
    ReadFileEndian(apFile, &icount, 4, 4);
#else
    ReadFile(apFile, &icount, 4);
#endif
    if (!icount)
        return;
    SetLoadingCreatedBaseObjects(true);
    TESFile* pfile = new TESFile(0, 0, (NiFile::OpenMode)0);
    pfile->SetFile(apFile);
    for (UInt32 i = 0; i < icount; i++)
    {
        UInt32 ioffset = apFile->Tell();
        FORM formData;
        ReadFile(apFile, &formData, sizeof(formData));
        pfile->SetOffset(ioffset);
#ifdef XENON
        EndianConvert(&formData, sizeof(formData), 4);
#endif
        if (pDataHandler->IsFormIDCreated(formData.iFormID))
        {
            UInt32 uiFormID = formData.iFormID;
            ClearFormID(uiFormID);
            bool breset = pDataHandler->GetSaveLoad();
            pDataHandler->SetSaveLoad(true);
            pDataHandler->ConstructObject(pfile, 0);
            pDataHandler->SetSaveLoad(breset);
            UInt32 ilength = apFile->Tell() - ioffset;
            TESForm* pform = TESForm::GetFormByNumericID(formData.iFormID);
            if (pform)
            {
                BSSimpleList<TESFile*>* pMods = pform->GetFileList();
                if (pMods)
                    pMods->RemoveAll();
                pform->InitItem();
                AddCreatedBaseObject(pform);
                if (m_pSaveLoadStats)
                {
                    LoadFormHeader header;
                    header.cFormType = pform->GetFormType();
                    header.iFormID = pform->GetFormID();
                    header.iSize = (UInt16)ilength;
                    header.iFlags = 0;
                    m_pSaveLoadStats->AddStats(&header);
                }
            }
            else
                Warning("Could not construct created base object with form ID %08X", formData.iFormID);
        }
        else
            pfile->SetOffset(formData.length + ioffset);
    }
    pfile->SetFile(0);
    delete pfile;
    SetLoadingCreatedBaseObjects(false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00464320 XB1.2.1 0x821899F8 PC1.2 0x00464350 PC1.1 0x0045E940 PC1.0 0x0045E8E0 XB1.0 ?.
UInt32 TESSaveLoadGame::GetNextSaveNumber()
{
#ifdef XENON
    if (!XGamerProfile::Instance()->IsActivePlayerSignedIn())
        return 0;
#endif
    BSSimpleList<SaveGameFile*>* pNode = reinterpret_cast<BSSimpleList<SaveGameFile*>*>(m_pSaveGameList);
    bool bBuiltList = false;
    if (!pNode)
    {
        BuildSaveGameList();
        pNode = reinterpret_cast<BSSimpleList<SaveGameFile*>*>(m_pSaveGameList);
        bBuiltList = true;
    }
    UInt32 uiHighest = 0;
    if (pNode)
    {
        do
        {
            if (pNode->IsEmpty())
                break;
            BSFile* pSave = pNode->m_item;
            UInt32 uiNumber;
#ifdef XENON
            GetSaveGameDisplayData(pSave, &uiNumber, 0, 0, 0, 0);
#else
            GetSaveGameDisplayData(pSave, &uiNumber, 0, 0, 0);
#endif
            if (uiNumber > uiHighest)
                uiHighest = uiNumber;
            pNode = pNode->m_pkNext;
        } while (pNode);
    }
    if (bBuiltList)
        DeleteSaveGameList();
    ResetVersions();
    m_cCurrentVersion = SAVE_GAME_VERSION;
    m_iNextSaveNumber = uiHighest + 1;
    return uiHighest + 1;
}

// Localized save name prefixes.
// GLOBAL PC1.2.1 0x00B38710 XB1.2.1 ? PC1.2 0x00B38710 PC1.1 0x00AF76C8 PC1.0 0x00ADE7C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMenuDisplayQuicksaveName;
// GLOBAL PC1.2.1 0x00B38718 XB1.2.1 ? PC1.2 0x00B38718 PC1.1 0x00AF8308 PC1.0 0x00ADF340 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMenuDisplayAutosaveName;
extern SettingT<GameSettingCollection> sMenuDisplaySave;
extern SettingT<GameSettingCollection> sMenuDisplayPlayTime;
// Localized "Level" label.
// GLOBAL PC1.2.1 0x00B38720 XB1.2.1 ? PC1.2 0x00B38720 PC1.1 0x00AF83A8 PC1.0 0x00ADEEB0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMenuDisplayLevelString;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045C470 XB1.2.1 0x8217AC80 PC1.2 0x0045C450 PC1.1 0x00457780 PC1.0 0x00457840 XB1.0 ?.
inline void TESSaveLoadGame::RevertGlobals(BSSimpleList<TESGlobal*>* apGlobalList)
{
    for (BSSimpleList<TESGlobal*>* pNode = apGlobalList; pNode; pNode = pNode->m_pkNext)
    {
        TESGlobal* pglobal = pNode->m_item;
        if (pglobal)
            ResetObject(pglobal, 1, 0);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00466AD0 XB1.2.1 ? PC1.2 0x00466970 PC1.1 0x004608B0 PC1.0 0x00460850 XB1.0 ?.
void TESSaveLoadGame::Quicksave()
{
    Interface::ShowText(sQuickSaving.uValue.str, 0, 1, 1.0f);
    SaveGame(0, "quicksave", false);
}

#ifdef XENON
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82174E30 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UInt32 TESSaveLoadGame::GetSimulatedSaveSize()
{
    if (!GetSimulatedMode())
    {
        m_iSimulationFileSize = 0;
        SetSimulatedMode(true);
        SaveGame(0, 0, false);
        SetSimulatedMode(false);
    }
    return m_iSimulationFileSize;
}
#endif

// GLOBAL PC1.2.1 0x00B05564 XB1.2.1 ? PC1.2 0x00B05564 PC1.1 0x00AED7A4 PC1.0 0x00AD7724 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> sLocalSavePath;

// Opens a save file: 0 to write (rotating the backups), 1 to read, 2 to reopen.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045F2E0 XB1.2.1 0x82177A28 PC1.2 0x0045F320 PC1.1 0x0045BF60 PC1.0 0x0045BF00 XB1.0 ?.
BSFile* TESSaveLoadGame::PrepForLoadSave(BSFile* apFile, const char* asFileName, ACTION_TYPE aeAction)
{
#ifdef XENON // saves live in content packages; there are no backups or names to derive
    char sFileAndPath[260];
    _XCONTENT_DATA kContent;
    UInt32 uiOpenExisting = aeAction != 0;
    if (apFile)
    {
        if (!CreateSaveContent(uiOpenExisting, apFile->GetDevice()))
        {
            XContentClose("Saves", 0);
            return 0;
        }
    }
    else
    {
        char acDisplayName[260];
        char acFileName[260];
        if (!aeAction)
            BuildSaveContentNames(acDisplayName, acFileName, asFileName);
        else
        {
            acDisplayName[0] = 0;
            acFileName[0] = 0;
        }
        CreateSaveContentNamed(uiOpenExisting, acDisplayName, acFileName, &kContent, 0);
    }
    sprintf(sFileAndPath, "%s:\\%s", "Saves", "gamedata.dat");
    switch (aeAction)
    {
    case 0:
        if (apFile)
        {
            XContentClose("Saves", 0);
            DeleteSavegame(apFile, 0);
            apFile = TESSaveLoadGame::PrepForLoadSave(0, 0, ACTION_SAVE);
        }
        else
            apFile = new BSFile(sFileAndPath, NiFile::WRITE_ONLY, 0x20000, false, &kContent);
        apFile->SetEndianSwap(false);
        return apFile;
    case 1:
        if (apFile)
        {
            _XCONTENT_DATA kDevice = apFile->CopyDevice();
            kContent = kDevice;
        }
        apFile = new BSFile(sFileAndPath, NiFile::READ_ONLY, 0xFFFFFFFF, false, &kContent);
        apFile->Open(false, false);
        apFile->SetEndianSwap(false);
        return apFile;
    case 2:
        apFile->Open(false, false);
        apFile->SetEndianSwap(false);
        return apFile;
    case 3:
        apFile->SetEndianSwap(false);
        return apFile;
    }
    apFile->SetEndianSwap(false);
    return apFile;
#else
    char sbackupFileAndPath[260];
    char sFileAndPath[260];
    char sbackupFileAndPath2[260];
    char sTempName[260];
    if (apFile)
    {
        strcpy(sFileAndPath, apFile->pFileName);
    }
    else
    {
        if (!asFileName)
            GenerateSaveGameFileName(sTempName);
        else
            strcpy(sTempName, asFileName);
        sprintf(sFileAndPath, "%s%s%s.ess", BSUtilities::pPersonalPath, sLocalSavePath.uValue.str, sTempName);
        if (!aeAction)
        {
            char psavesDirectory[260];
            strcpy(psavesDirectory, BSUtilities::pPersonalPath);
            strcat(psavesDirectory, sLocalSavePath.uValue.str);
            CreateDirectoryA(psavesDirectory, 0);
            SInt32 isavegameBackupCount = iSaveGameBackupCount.uValue.i;
            if (Repro::IsRecoverySave(asFileName))
                isavegameBackupCount = 0;
            if (isavegameBackupCount > 10)
                isavegameBackupCount = 10;
            for (SInt32 iBackup = isavegameBackupCount - 1; iBackup >= 0; iBackup--)
            {
                strcpy(sbackupFileAndPath, BSUtilities::pPersonalPath);
                strcat(sbackupFileAndPath, sLocalSavePath.uValue.str);
                strcat(sbackupFileAndPath, sTempName);
                for (SInt32 i = 0; i < iBackup; i++)
                    strcat(sbackupFileAndPath, ".bak");
                strcpy(sbackupFileAndPath2, sbackupFileAndPath);
                strcat(sbackupFileAndPath2, ".bak");
                if (!iBackup)
                    strcpy(sbackupFileAndPath, sFileAndPath);
                if (FileFinder::pFinder && FileFinder::pFinder->Exist(sbackupFileAndPath, 0, 0, 0xFFFFFFFF))
                {
                    DeleteSaveGame(sbackupFileAndPath2);
                #ifdef VIBLIVION_OBSE
    OBSEHooks::RenameGame(sbackupFileAndPath, sbackupFileAndPath2);
#endif
    rename(sbackupFileAndPath, sbackupFileAndPath2);
                }
            }
        }
    }

    switch (aeAction)
    {
    case 0:
        if (apFile)
        {
            char sFileName[260];
            strcpy(sFileName, strrchr(apFile->pFileName, '\\') + 1);
            UInt32 ilength = strlen(sFileName);
            if (ilength > 4)
            {
                char* plastslash = &sFileName[ilength - 4];
                if (!_strnicmp(plastslash, ".ess", 4))
                    *plastslash = 0;
            }
            DeleteSavegame(apFile, 0);
            if (_strnicmp(sFileName, "Save ", 5) && !strstr(sFileName, "autosave"))
                return TESSaveLoadGame::PrepForLoadSave(0, sFileName, ACTION_SAVE);
            return TESSaveLoadGame::PrepForLoadSave(0, 0, ACTION_SAVE);
        }
        return new BSFile(sFileAndPath, NiFile::WRITE_ONLY, 0x20000, false);
    case 1:
    {
        BSFile* pNewFile = new BSFile(sFileAndPath, NiFile::READ_ONLY, 0x20000, false);
        pNewFile->Open(false, false);
        return pNewFile;
    }
    case 2:
        apFile->Open(false, false);
        return apFile;
    case 3:
        return apFile;
    }
    return apFile;
#endif
}

#ifdef XENON
// FUNCTION PC1.2.1 - XB1.2.1 0x8218D5B8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ? ContentList::`scalar deleting destructor'. Name src: EXE

// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1280 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
ContentCreateError g_kContentCreateError;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8218D618 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SInt32 TESSaveLoadGame::GetContentCount()
{
    if (!g_kContentCreateError.pContentList)
        return 0;
    return g_kContentCreateError.pContentList->uiCount;
}

// Keeps the first failed content result.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static inline void SetContentError(DWORD adwResult)
{
    if (!g_kContentCreateError.bFailed)
    {
        g_kContentCreateError.dwResult = adwResult;
        g_kContentCreateError.bFailed = adwResult != 0;
    }
}

// Refreshes a pending content error with the thread's last error.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8218D088 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void ReportDiscReadError()
{
    if (g_kContentCreateError.dwResult)
    {
        g_kContentCreateError.dwResult = GetLastError();
        if (!g_kContentCreateError.bFailed)
            g_kContentCreateError.bFailed = g_kContentCreateError.dwResult != 0;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8218D298 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESSaveLoadGame::Unk_8218D298(UInt32 auiMode, UInt32 auiUnused)
{
    if (!g_kContentCreateError.pContentList)
        g_kContentCreateError.pContentList = new ContentList;
    HANDLE hEnum;
    DWORD dwBufferSize;
    DWORD dwType = auiMode == 4 ? XCONTENTTYPE_MARKETPLACE : XCONTENTTYPE_SAVEDGAME;
    DWORD dwResult = XContentCreateEnumerator(XGamerProfile::Instance()->GetPlayerIndex(), 0, dwType, 0, 1000,
        &dwBufferSize, &hEnum);
    if (dwResult)
    {
        delete g_kContentCreateError.pContentList;
        g_kContentCreateError.pContentList = 0;
        SetContentError(dwResult);
        return;
    }
    UInt32 uiMax = dwBufferSize / sizeof(XCONTENT_DATA);
    XCONTENT_DATA* pBuffer = new XCONTENT_DATA[uiMax];
    memset(pBuffer, 0, uiMax * sizeof(XCONTENT_DATA));
    DWORD dwCount;
    dwResult = XEnumerate(hEnum, pBuffer, dwBufferSize, &dwCount, 0);
    if (dwResult && dwResult != ERROR_FILE_NOT_FOUND)
    {
        delete g_kContentCreateError.pContentList;
        g_kContentCreateError.pContentList = 0;
        if (pBuffer)
            delete[] pBuffer;
        CloseHandle(hEnum);
        SetContentError(dwResult);
        return;
    }
    XCONTENT_DATA* pList = new XCONTENT_DATA[dwCount];
    g_kContentCreateError.pContentList->uiCount = 0;
    g_kContentCreateError.pContentList->pContent = pList;
    XCONTENT_DATA* pContent = pBuffer;
    for (UInt32 i = 0; i < dwCount; i++, pContent++)
    {
        char acName[sizeof(pContent->szDisplayName)];
        WideCharToMultiByte(0, 0, pContent->szDisplayName, -1, acName, XCONTENT_MAX_DISPLAYNAME_LENGTH, 0, 0);
        bool bKeep;
        switch (auiMode)
        {
        case 0:
            bKeep = strcmp(acName, "Settings") != 0;
            break;
        case 1:
            bKeep = strcmp(acName, "Settings") == 0;
            break;
        default:
            bKeep = true;
            break;
        }
        if (bKeep)
        {
            memcpy(&g_kContentCreateError.pContentList->pContent[g_kContentCreateError.pContentList->uiCount], pContent, sizeof(XCONTENT_DATA));
            g_kContentCreateError.pContentList->uiCount++;
        }
    }
    if (pBuffer)
        delete[] pBuffer;
    CloseHandle(hEnum);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8218D0E8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool TESSaveLoadGame::CreateSaveContent(UInt32 auiFlags, _XCONTENT_DATA* apContent)
{
    DWORD dwFlags = auiFlags ? XCONTENTFLAG_OPENEXISTING : XCONTENTFLAG_CREATEALWAYS | 0x80;
    char acRoot[0x80];
    strcpy(acRoot, "Saves");
    DWORD dwResult = XContentCreate(XGamerProfile::Instance()->GetPlayerIndex(), acRoot, apContent, dwFlags, 0, 0, 0);
    if (!g_kContentCreateError.bFailed)
    {
        g_kContentCreateError.dwResult = dwResult;
        g_kContentCreateError.bFailed = dwResult != 0;
    }
    return dwResult == 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8218D1B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool TESSaveLoadGame::CreateSaveContentNamed(UInt32 auiFlags, const char* apDisplayName, const char* apFileName,
    _XCONTENT_DATA* apContent, UInt32 auiDeviceID)
{
    XCONTENT_DATA kContent;
    if (!apContent)
        apContent = &kContent;
    memset(apContent, 0, sizeof(XCONTENT_DATA));
    if (auiDeviceID)
        apContent->DeviceID = auiDeviceID;
    else
        apContent->DeviceID = XNotifyListener::Instance()->uiDeviceID;
    apContent->dwContentType = XCONTENTTYPE_SAVEDGAME;
    MultiByteToWideChar(CP_ACP, 0, apDisplayName, -1, apContent->szDisplayName, XCONTENT_MAX_DISPLAYNAME_LENGTH);
    if (apFileName)
    {
        strcpy(apContent->szFileName, apFileName);
        return CreateSaveContent(auiFlags, apContent);
    }
    strcpy(apContent->szFileName, apDisplayName);
    return CreateSaveContent(auiFlags, apContent);
}

extern SettingT<INISettingCollection> sLocalSavePath;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82189AF8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool TESSaveLoadGame::MigrateLocalSaves()
{
    char acBuffer[0x20000];
    XCONTENT_DATA kContent;
    char acFileName[260];
    char acDisplayName[260];
    char acDest[260];
    char acSearch[260];
    char acSource[260];
    WIN32_FIND_DATAA kFind;
    FILETIME kTime;
    bool bResult = false;
    TESSaveLoadGame* pGame = pSaveLoadGame;
    lstrcpyA(acSearch, sLocalSavePath.uValue.str);
    lstrcatA(acSearch, "*.ess");
    if (!pGame->m_iNextSaveNumber)
        pGame->GetNextSaveNumber();
    UInt32 uiNextSaveNumber = pGame->m_iNextSaveNumber;
    HANDLE hFind = FindFirstFileA(acSearch, &kFind);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (!kFind.nFileSizeHigh && !kFind.nFileSizeLow)
                continue;
            sprintf(acSource, "%s%s", sLocalSavePath.uValue.str, kFind.cFileName);
            bResult = true;
            BSFile* pIn = new BSFile(acSource, NiFile::READ_ONLY, 0x20000, false, 0);
            UInt32 uiNumber = 0;
            pGame->GetSaveGameData(pIn, &uiNumber, 0, 0, 0, 0, 0, 0, 0, true);
            pGame->m_iNextSaveNumber = uiNumber;
            pGame->BuildSaveContentNames(acDisplayName, acFileName, 0);
            CreateSaveContentNamed(0, acDisplayName, acFileName, &kContent, 0);
            sprintf(acDest, "%s:\\%s", "Saves", "gamedata.dat");
            BSFile* pOut = new BSFile(acDest, NiFile::WRITE_ONLY, 0x20000, false, &kContent);
            pOut->SetEndianSwap(false);
            for (UInt32 uiRemaining = kFind.nFileSizeLow; uiRemaining; )
            {
                UInt32 uiChunk = 0x20000;
                if (uiRemaining < 0x20000)
                    uiChunk = uiRemaining;
                UInt32 uiRead = pIn->NiBinaryStream::Read(acBuffer, uiChunk);
                pOut->NiBinaryStream::Write(acBuffer, uiRead);
                uiRemaining -= uiRead;
            }
            pOut->Flush();
            GetFileTime(pIn->m_hFile, 0, 0, &kTime);
            SetFileTime(pOut->m_hFile, 0, 0, &kTime);
            pGame->CleanupLoadSave(pOut, ACTION_SAVE);
            delete pIn;
            DeleteFileA(acSource);
        } while (FindNextFileA(hFind, &kFind));
        FindClose(hFind);
    }
    pGame->m_iNextSaveNumber = uiNextSaveNumber;
    return bResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82186E18 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESSaveLoadGame::GetSaveGameDisplayData(BSFile* apFile, UInt32* apSaveGameNumber, char* apLevel,
    char* apTotalPlayingTime, _FILETIME* apSaveTime, char* apFileName)
{
    XCONTENT_DATA* pContent = apFile->GetDevice();
    char* pName = pContent->szFileName;
    char* pDash = strstr(pName, "-");
    bool bAutosave = strcmp(pName, "autosave") ? false : true;
    if (!pDash && !bAutosave)
    {
        if (apSaveGameNumber)
            *apSaveGameNumber = 0;
        if (apLevel)
            sprintf(apLevel, "%s %i", sMenuDisplayLevelString.uValue.str, 0);
        if (apTotalPlayingTime)
            memcpy(apTotalPlayingTime, "00:00:00", 9);
        if (apSaveTime)
        {
            apSaveTime->dwHighDateTime = 0;
            apSaveTime->dwLowDateTime = 0;
        }
        return;
    }
    char acBuffer[0x104];
    if (apSaveGameNumber)
    {
        if (bAutosave)
            *apSaveGameNumber = 0;
        else
        {
            UInt32 ilength = pDash - (pContent->szFileName + 5);
            strncpy(acBuffer, pContent->szFileName + 5, ilength);
            acBuffer[ilength] = 0;
            *apSaveGameNumber = atoi(acBuffer);
        }
    }
    if (apSaveTime)
    {
        if (bAutosave)
        {
            apSaveTime->dwHighDateTime = 0;
            apSaveTime->dwLowDateTime = 0;
            if (!CreateSaveContent(1, apFile->GetDevice()))
                XContentClose("Saves", 0);
            else
            {
                char acPath[0x110];
                sprintf(acPath, "%s:\\%s", "Saves", "gamedata.dat");
                apFile->Open(false, false);
                apFile->SetEndianSwap(false);
                UInt32 uiSize;
                if (apFile->m_bGood && (uiSize = LoadHeader(apFile, false)) != 0)
                {
                    _SYSTEMTIME kTime;
                    ReadSaveGameData(apFile, uiSize, 0, 0, 0, 0, 0, &kTime, 0, 0);
                    SystemTimeToFileTime(&kTime, apSaveTime);
                }
                CleanupLoadSave(apFile, ACTION_READ);
            }
        }
        else
        {
            strncpy(acBuffer, pDash + 2, 8);
            acBuffer[8] = 0;
            apSaveTime->dwHighDateTime = strtoul(acBuffer, 0, 16);
            strncpy(acBuffer, pDash + 10, 8);
            acBuffer[8] = 0;
            apSaveTime->dwLowDateTime = strtoul(acBuffer, 0, 16);
        }
    }
    if (apLevel || apTotalPlayingTime)
    {
        char acDisplayName[0x104];
        WideCharToMultiByte(0, 0, pContent->szDisplayName, -1, acDisplayName, 0x104, 0, 0);
        char* pPrev = 0;
        char* pLast = 0;
        for (char* p = strstr(acDisplayName + 1, ","); p; p = strstr(p + 1, ","))
        {
            pPrev = pLast;
            pLast = p;
        }
        if (apLevel)
        {
            char* pStart = pPrev + 2;
            UInt32 uiDisplayLength = strlen(acDisplayName);
            while (*pStart != ' ' && pStart < acDisplayName + uiDisplayLength)
                pStart++;
            char acLevel[0x110];
            UInt32 ilength = pLast - pStart;
            strncpy(acLevel, pStart, ilength);
            acLevel[ilength] = 0;
            sprintf(apLevel, "%s%s", sMenuDisplayLevelString.uValue.str, acLevel);
        }
        if (apTotalPlayingTime)
            strcpy(apTotalPlayingTime, strstr(pLast, ":") + 2);
    }
    if (apFileName && !strncmp(pName, "Auto", 4))
    {
        strcpy(apFileName, sMenuDisplayAutosaveName.uValue.str);
        strcat(apFileName, " - ");
        strcat(apFileName, apLevel);
    }
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00464060 XB1.2.1 - PC1.2 0x00464090 PC1.1 0x0045E6A0 PC1.0 0x0045E640 XB1.0 -.
void TESSaveLoadGame::GetSaveGameDisplayData(BSFile* apFile, UInt32* apSaveGameNumber, char* apFileName,
    char* apLevel, char* apTotalPlayingTime)
{
    if (apFileName)
        *apFileName = 0;
    if (RetrieveSaveGameData(apFile, apSaveGameNumber, apLevel, apTotalPlayingTime))
        return;
    GetSaveGameData(apFile, apSaveGameNumber, 0, apLevel, 0, 0, 0, apTotalPlayingTime, 0, false);
    if (!apFileName)
        return;
    const char* pPath = apFile->pFileName;
    if (strstr(pPath, "quicksave"))
    {
        strcpy(apFileName, sMenuDisplayQuicksaveName.uValue.str);
        strcat(apFileName, " - ");
        strcat(apFileName, apLevel);
    }
    else if (strstr(pPath, "autosave"))
    {
        strcpy(apFileName, sMenuDisplayAutosaveName.uValue.str);
        strcat(apFileName, " - ");
        strcat(apFileName, apLevel);
    }
    else
    {
        const char* pName = strrchr(pPath, '\\') + 1;
        if (_strnicmp(pName, "Save ", 5))
        {
            strcpy(apFileName, pName);
            UInt32 ilength = strlen(apFileName);
            if (ilength > 4)
                apFileName[ilength - 4] = 0;
            if (ilength > 0x12)
                apFileName[0x12] = 0;
        }
    }
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004610F0 XB1.2.1 0x82186370 PC1.2 0x00461130 PC1.1 0x0045DE40 PC1.0 0x0045DDE0 XB1.0 ?.
NiTexture* TESSaveLoadGame::GetSaveGameData(BSFile* apFile, UInt32* apSaveGameNumber, char* apPlayerName, char* apLevel,
    char* apLocationName, char* apDay, char* apFileDate, char* apTotalPlayingTime, SInt32* apScreenShotHeight, bool abSkipPrep)
{
#ifdef XENON // the save is opened from its content package
    char acPath[260];
    BSFile* pNewFile = apFile;
    if (!abSkipPrep)
    {
        bool bContent = true;
        if (pNewFile)
        {
            if (!CreateSaveContent(1, pNewFile->GetDevice()))
            {
                XContentClose("Saves", 0);
                pNewFile = 0;
                bContent = false;
            }
        }
        else
        {
            char acFileName[260];
            char acDisplayName[260];
            _XCONTENT_DATA kContent;
            acDisplayName[0] = 0;
            acFileName[0] = 0;
            CreateSaveContentNamed(1, acDisplayName, acFileName, &kContent, 0);
        }
        if (bContent)
        {
            sprintf(acPath, "%s:\\%s", "Saves", "gamedata.dat");
            pNewFile->Open(false, false);
            pNewFile->SetEndianSwap(false);
        }
    }
#else
    BSFile* pNewFile;
    if (!abSkipPrep)
        pNewFile = TESSaveLoadGame::PrepForLoadSave(apFile, 0, ACTION_READ);
    else
        pNewFile = apFile;
#endif
    UInt32 isize = 0;
    if (pNewFile && pNewFile->m_bGood)
        isize = LoadHeader(pNewFile, false);
    if (!isize)
    {
        if (apSaveGameNumber)
            *apSaveGameNumber = 0;
        if (apPlayerName)
            *apPlayerName = 0;
        if (apLevel)
            *apLevel = 0;
        if (apLocationName)
            *apLocationName = 0;
        if (apDay)
            *apDay = 0;
        if (apFileDate)
            *apFileDate = 0;
        if (apTotalPlayingTime)
            *apTotalPlayingTime = 0;
        if (apScreenShotHeight)
            *apScreenShotHeight = 0;
        if (!abSkipPrep && pNewFile)
        {
#ifdef XENON
            CleanupLoadSave(pNewFile, ACTION_READ);
#else
            pNewFile->Close();
#endif
        }
        return 0;
    }
    float fgameDate = 0.0f;
    UInt16 ilevel = 0;
    SYSTEMTIME fileDate;
    UInt32 itotalPlayingTime;
    NiTexture* ptexture = ReadSaveGameData(apFile, isize, apSaveGameNumber, apPlayerName, (UInt16*)&ilevel, apLocationName,
        &fgameDate, &fileDate, &itotalPlayingTime, (SInt32*)apScreenShotHeight);
    if (apLevel)
        sprintf(apLevel, "%s %i", sMenuDisplayLevelString.uValue.str, (UInt16)ilevel);
    if (apDay)
        sprintf(apDay, "%s %i", sMenuDisplayDayString.uValue.str, (UInt32)fgameDate);
    if (apTotalPlayingTime)
    {
        UInt32 inumHours = itotalPlayingTime / 3600000;
        itotalPlayingTime %= 3600000;
        UInt32 inumMinutes = itotalPlayingTime / 60000;
        itotalPlayingTime %= 60000;
        sprintf(apTotalPlayingTime, "%02i:%02i:%02i", inumHours, inumMinutes, itotalPlayingTime / 1000);
    }
    if (apFileDate)
        sprintf(apFileDate, "%d/%d/%02d %02d:%02d", fileDate.wMonth, fileDate.wDay, fileDate.wYear,
            fileDate.wHour, fileDate.wMinute);
    pNewFile->Seek(0, NiFile::ms_iSeekSet);
    if (!abSkipPrep)
    {
#ifdef XENON
        CleanupLoadSave(pNewFile, ACTION_READ);
#else
        pNewFile->Close();
#endif
    }
    return ptexture;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00459570 XB1.2.1 ? PC1.2 0x00459560 PC1.1 0x00451FB0 PC1.0 0x00452100 XB1.0 ?.
bool TESSaveLoadGame::RetrieveSaveGameData(BSFile* apFile, UInt32* apSaveGameNumber, char* apLevel, char* apTotalPlayingTime)
{
    char acNumber[260];
    char acLevel[260];
    const char* pcSlash = strrchr(apFile->pFileName, '\\');
    const char* pfileName = pcSlash + 1;
    const char* pplayingTime = strstr(pfileName, "Playing Time");
    const char* pfileNameDash = strstr(pfileName, "-");
    if (!pplayingTime || !pfileNameDash || strncmp(pfileName, "Save ", 5))
        return false;

    if (apSaveGameNumber)
    {
        int iLength = pfileNameDash - pfileName - 5;
        strncpy(acNumber, pfileName + 5, iLength);
        acNumber[iLength] = 0;
        *apSaveGameNumber = atoi(acNumber);
    }
    if (apLevel || apTotalPlayingTime)
    {
        const char* pcLast = 0;
        const char* pcPrevious = 0;
        const char* pcomma = strstr(pfileName + 1, ",");
        while (pcomma)
        {
            pcPrevious = pcLast;
            pcLast = pcomma;
            pcomma = strstr(pcLast + 1, ",");
        }
        if (!pcPrevious || !pcLast)
            return false;
        if (apLevel)
        {
            pcPrevious += 2;
            UInt32 uiLength = strlen(pfileName);
            while (*pcPrevious != ' ' && pcPrevious < pfileName + uiLength)
                pcPrevious++;
            int iLevelLength = pcLast - pcPrevious;
            strncpy(acLevel, pcPrevious, iLevelLength);
            acLevel[iLevelLength] = 0;
            sprintf(apLevel, "%s%s", sMenuDisplayLevelString.uValue.str, acLevel);
        }
        if (apTotalPlayingTime)
        {
            strcpy(apTotalPlayingTime, pplayingTime + 13);
            char* pess = strstr(apTotalPlayingTime, ".ess");
            if (pess)
                *pess = 0;
            for (UInt32 i = 0; i < strlen(apTotalPlayingTime); i++)
            {
                if (apTotalPlayingTime[i] == '.')
                    apTotalPlayingTime[i] = ':';
            }
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004599B0 XB1.2.1 0x82188B30 PC1.2 0x004599A0 PC1.1 0x00452240 PC1.0 0x00452390 XB1.0 ?.
void TESSaveLoadGame::CleanupCurrentGameState()
{
    pPlayer->SetSelectedSpell(0);
    Interface::ClearAllTextAndNotices();
    AudioManager* paudioManager = appMain->GetAudioManager();
    if (paudioManager)
    {
        paudioManager->PurgeMovingSounds();
        paudioManager->KillAllOfType(0xFFFFFFFF);
    }
    if (Interface::InDialog())
        pPlayer->FocusOnActor(Interface::InDialogWith(), 0.0f, true);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0045E990 XB1.2.1 0x8218A0F8 PC1.2 0x0045E9A0 PC1.1 0x004566A0 PC1.0 0x00456780 XB1.0 ?.
void TESSaveLoadGame::SafetyCheckReferencePositionAndAngle(TESObjectREFR* apRef)
{
    if (!apRef)
        return;
    NiPoint3 RefLocation = apRef->GetLocationOnReference();
    NiPoint3 RefAngle = apRef->GetAngleOnReference();
    if (IsInvalidPoint(&RefLocation))
    {
        TESPathGridPoint* ppoint;
        Warning("Corrupt location found loading reference %08X, fixing it.", apRef->GetFormID());
        if (apRef->IsActor() && ((Actor*)apRef)->HasEditorLocation())
        {
            TESObjectCELL* pcell = ((Actor*)apRef)->GetEditorLocationInteriorCell();
            TESWorldSpace* pworld = ((Actor*)apRef)->GetEditorLocationWorld();
            if (pcell || pworld)
            {
                apRef->SetLocationOnReference(apRef->GetStartingLocation());
                apRef->SetAngleOnReferenceZ(apRef->GetStartingAngle().z);
                TESObjectREFR::MoveRefToNewSpace(apRef, pcell, pworld);
            }
        }
        else if (apRef->GetExtra()->GetExtraData(EXTRA_STARTINGPOSITION))
        {
            NiPoint3 loc = apRef->GetStartingLocation();
            NiPoint3 angle = apRef->GetStartingAngle();
            apRef->SetLocationOnReference(loc);
            apRef->SetAngleOnReference(angle);
            TESForm* pstartingWorldOrCell = apRef->GetExtra()->GetStartingWorldOrCell();
            if (pstartingWorldOrCell)
            {
                TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(pstartingWorldOrCell);
                TESWorldSpace* pworld = dynamic_cast<TESWorldSpace*>(pstartingWorldOrCell);
                if (pcell || pworld)
                    TESObjectREFR::MoveRefToNewSpace(apRef, pcell, pworld);
            }
        }
        else if (apRef->GetParentCell() && apRef->GetParentCell()->GetPathGrid()
            && (ppoint = apRef->GetParentCell()->GetPathGrid()->GetRandomPoint()))
        {
            NiPoint3 raisedPoint = ppoint->GetCoord();
            raisedPoint.z += 30.0f;
            apRef->SetLocationOnReference(raisedPoint);
        }
        else
            apRef->SetLocationOnReference(NiPoint3::ZERO);
    }
    if (IsInvalidPoint(&RefAngle))
    {
        Warning("Corrupt angle found loading reference %08X, setting to (0, 0, 0).", apRef->GetFormID());
        apRef->SetAngleOnReference(NiPoint3::ZERO);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00452D60 XB1.2.1 0x82173170 PC1.2 0x00452D50 PC1.1 0x00452F70 PC1.0 0x00453060 XB1.0 ?.
bool ChangesMap::RemoveChange(TESForm* apForm, UInt32 aiChange)
{
    bool bSkip = pSaveLoadGame->GetReconstructingObjects();
    if (bSkip)
        return false;
    ChangeData* pchange = 0;
    GetAt(apForm->GetFormID(), pchange);
    ChangeData* pData = pchange;
    if (pData)
    {
        pData->RemoveChange(aiChange);
        if (!pData->GetFlags())
        {
            RemoveAt(apForm->GetFormID());
            delete pData;
        }
        return true;
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00452DF0 XB1.2.1 0x82173210 PC1.2 0x00452DE0 PC1.1 0x00453010 PC1.0 0x00453100 XB1.0 ?.
bool ChangesMap::RemoveChanges(UInt32 aiFormID, bool abForceRemove)
{
    if (pSaveLoadGame->GetReconstructingObjects())
        return false;
    ChangeData* pchange = (ChangeData*)GetChanges(aiFormID);
    if (pchange)
    {
        if (!pchange->pBuffer || abForceRemove)
        {
            RemoveAt(aiFormID);
            delete pchange;
        }
        return true;
    }
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00463700 XB1.2.1 0x8217A798 PC1.2 0x00463730 PC1.1 0x0045D7F0 PC1.0 0x0045D790 XB1.0 ?.
void TESSaveLoadGame::RevertGlobalData()
{
    SpectatorEventsRunning.RemoveAllSpectatorEvents();
    if (pPathBuilder)
        pPathBuilder->ClearData();
    if (pExteriorCellLoader)
        pExteriorCellLoader->ClearData();
    if (pDistantLODLoader)
        pDistantLODLoader->ClearData();
    pPlayer->ClearMapMarkerStructList();
    RevertGlobals(pDataHandler->GetGlobalList());
    DeleteCreatedBaseObjects();
    tes->Revert();
    g_processManager.Revert();
    g_processManager.RevertTempEffects();
    CombatController::SetPCTargetCount(0);
    AudioManager* paudioManager = appMain->GetAudioManager();
    if (paudioManager)
    {
        paudioManager->MediaOpen(0, 0, 0);
        paudioManager->MediaPlay();
    }
    QuickKeysMenu::Revert();
    HUDReticle::Revert();
    Interface::SetMainMenuDefaults();
    ClearLastRefSearch();
    ScriptLocals::ClearOptimizations();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00452250 XB1.2.1 0x8217D678 PC1.2 0x00452410 PC1.1 0x0044D120 PC1.0 0x0044D270 XB1.0 ?.
UInt16 TESSaveLoadGame::GetInitialDataSaveSize(TESForm* apForm, UInt32 aiFlags)
{
    if (!dynamic_cast<TESObjectREFR*>(apForm))
    {
        if (dynamic_cast<TESObjectCELL*>(apForm))
        {
            if (aiFlags & 0x4000000)
                return 4;
            return (aiFlags & 0x2000000) ? 6 : 0;
        }
    }
    else
    {
        if (aiFlags & 2)
            return 0x24;
        if (aiFlags & 0xC)
            return (aiFlags & 0x80000000) ? (UInt16)0x2C : (UInt16)0x1C;
        if (aiFlags & 0x800000)
            return 4;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00452430 XB1.2.1 0x8218A078 PC1.2 0x004525F0 PC1.1 0x00452650 PC1.0 0x004527A0 XB1.0 ?.
bool TESSaveLoadGame::IsInvalidPoint(NiPoint3* apPoint)
{
    if (_finite(apPoint->x) && _finite(apPoint->y) && _finite(apPoint->z)
        && !_isnan(apPoint->x) && !_isnan(apPoint->y) && !_isnan(apPoint->z))
        return false;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00461580 XB1.2.1 0x821883E8 PC1.2 0x004615C0 PC1.1 0x0045B340 PC1.0 0x0045B310 XB1.0 ?.
void TESSaveLoadGame::DeleteCreatedBaseObjects()
{
    BSSimpleList<UInt32>*plist = &m_CreatedBaseObjectsList;
    if (plist)
    {
        while (!plist->IsEmpty())
        {
            UInt32 iformID = plist->m_item;
            TESForm* pform = TESForm::GetFormByNumericID(iformID);
            if (pform)
                pDataHandler->ReleaseForm(pform);
            pform = TESForm::GetFormByNumericID(iformID);
            if (pform)
                DeleteForm(pform);
            else
                m_pChanges->RemoveChanges(iformID, true);
            plist = plist->m_pkNext;
            if (!plist)
                break;
        }
    }
    m_CreatedBaseObjectsList.RemoveAll();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004527A0 XB1.2.1 ? PC1.2 0x00452780 PC1.1 0x00452A40 PC1.0 0x00452AE0 XB1.0 ?.
template bool NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned char, BSSimpleList<LoadFormHeader*>*>::GetAt(unsigned char, BSSimpleList<LoadFormHeader*>*&) const;
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00452800 XB1.2.1 0x8218C390 PC1.2 0x004527E0 PC1.1 0x00452AA0 PC1.0 0x00452B40 XB1.0 ?.
template void NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned char, BSSimpleList<LoadFormHeader*>*>::GetNext(NiTMapIterator&, unsigned char&, BSSimpleList<LoadFormHeader*>*&) const;
// This instantiation releases the old value and stores through SetValue when the key already exists.
// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00452710 XB1.2.1 0x8218C280 PC1.2 0x004526F0 PC1.1 0x004529B0 PC1.0 0x00452A50 XB1.0 ?.
template <> void NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned char, BSSimpleList<LoadFormHeader*>*>::SetAt(unsigned char key, BSSimpleList<LoadFormHeader*>* val)
{
    const UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<unsigned char, BSSimpleList<LoadFormHeader*>*>* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            ClearValue(pkItem);
            SetValue(pkItem, key, val);
            return;
        }
        pkItem = pkItem->m_pkNext;
    }
    pkItem = NewItem();
    SetValue(pkItem, key, val);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    ++m_uiCount;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00452150 XB1.2.1 ? PC1.2 0x00452310 PC1.1 0x0044CC30 PC1.0 0x0044CD70 XB1.0 ?.
int SaveStats::LoadFormHeaderCompare(LoadFormHeader* apCompare1, LoadFormHeader* apCompare2)
{
    if (apCompare1->iSize > apCompare2->iSize)
        return -1;
    return apCompare1->iSize < apCompare2->iSize;
}

// Sets changed flags of a form.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00452C20 XB1.2.1 0x82173010 PC1.2 0x00452C10 PC1.1 0x00452E20 PC1.0 0x00452F10 XB1.0 ?.
ChangeData* ChangesMap::AddChange(TESForm* apForm, UInt32 aiChange)
{
    UInt32 iformID = apForm->GetFormID();
    ChangeData* pchange;
    if (!GetAt(iformID, pchange))
    {
        pchange = new ChangeData;
        SetAt(iformID, pchange);
    }
    pchange->AddChange(aiChange);
    return pchange;
}

// Records the change flags of a loaded form.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00452C90 XB1.2.1 0x821730C0 PC1.2 0x00452C80 PC1.1 0x00452EA0 PC1.0 0x00452F90 XB1.0 ?.
ChangeData* ChangesMap::SetChanges(UInt32 aiFormID, UInt32 aiFlags)
{
    ChangeData* pchange;
    if (!GetAt(aiFormID, pchange))
    {
        ChangeData* pNew = new ChangeData;
        SetAt(aiFormID, pNew);
        pNew->SetFlags(aiFlags);
        return pNew;
    }
    ChangeData* pResult = pchange;
    pResult->SetFlags(aiFlags);
    return pResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00452D10 XB1.2.1 ? PC1.2 0x00452D00 PC1.1 0x00452F20 PC1.0 0x00453010 XB1.0 ?.
ChangeData* ChangesMap::GetChanges(UInt32 aiFormID)
{
    ChangeData* pData = 0;
    GetAt(aiFormID, pData);
    return pData;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00452D30 XB1.2.1 ? PC1.2 0x00452D20 PC1.1 0x00452F40 PC1.0 0x00453030 XB1.0 ?.
ChangeData* ChangesMap::GetChanges(TESForm* aiFormID)
{
    ChangeData* pData = 0;
    GetAt(aiFormID->GetFormID(), pData);
    return pData;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00452FE0 XB1.2.1 0x821738C0 PC1.2 0x00452FD0 PC1.1 0x00453210 PC1.0 0x00453300 XB1.0 ?.
void ExteriorCellNewReferencesMap::AddCell(UInt32 aiWorldSpaceID, UInt32 aiCellID, SInt32 aiCellX, SInt32 aiCellY)
{
    BSSimpleList<ExteriorCellReferenceData*>* plist;
    if (!GetAt(aiWorldSpaceID, plist))
    {
        plist = new BSSimpleList<ExteriorCellReferenceData*>;
        SetAt(aiWorldSpaceID, plist);
    }
    ExteriorCellReferenceData* pdata = new ExteriorCellReferenceData;
    pdata->iFormID = aiCellID;
    pdata->iCellX = aiCellX;
    pdata->iCellY = aiCellY;
    plist->AddHead(pdata);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0045AD00 XB1.2.1 0x82173EE8 PC1.2 0x0045AD10 PC1.1 0x004573C0 PC1.0 0x00457480 XB1.0 ?.
void SaveStats::AddStats(LoadFormHeader* apHeader)
{
    LoadFormHeader* pheader = (LoadFormHeader*)FormHeap_Allocate(sizeof(LoadFormHeader));
    *pheader = *apHeader;
    UInt8 ckey = pheader->cFormType;
    BSSimpleList<LoadFormHeader*>* pheaderList;
    if (!pStatsMap->GetAt(ckey, pheaderList))
    {
        pheaderList = new BSSimpleList<LoadFormHeader*>();
        this->pStatsMap->SetAt(ckey, pheaderList);
    }
    pheaderList->Insert(pheader, LoadFormHeaderCompare);
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x004531B0 XB1.2.1 0x82173DF8 PC1.2 0x004531A0 PC1.1 0x004533E0 PC1.0 0x004534D0 XB1.0 ?.
void SaveStats::AddExtraStat(UInt32 aiSize, char* apDescription)
{
    ExtraStat* pextraStat = (ExtraStat*)FormHeap_Allocate(sizeof(ExtraStat));
    pextraStat->iSize = aiSize;
    pextraStat->pDescription = (char*)g_formHeap.AllocateMemory(strlen(apDescription) + 1, 1);
    strcpy((char*)pextraStat->pDescription, apDescription);
    pExtraStats->AddHead(pextraStat);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004521D0 XB1.2.1 ? PC1.2 0x00452390 PC1.1 0x0044CCA0 PC1.0 0x0044CDF0 XB1.0 ?.
UInt32 TESSaveLoadGame::ReverseConvertNumericID(UInt32 aiFormID)
{
    UInt8 modIndex = aiFormID >> 24;
    if (!m_pFileIndexArray || modIndex == 0xFF)
        return aiFormID;
    UInt8 found = 0xFF;
    for (SInt32 i = 0; i < m_iSavedPluginCount; i++)
    {
        if (m_pFileIndexArray[i] == modIndex)
            found = i;
    }
    if (found != 0xFF)
        return (aiFormID & 0xFFFFFF) + (found << 24);
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045B780 XB1.2.1 ? PC1.2 0x0045B790 PC1.1 0x00457480 PC1.0 0x00457540 XB1.0 ?.
void TESSaveLoadGame::RemoveChanges(TESForm* apForm, bool abForceRemove)
{
    bool bSkip = (apForm->GetFormFlags() >> 14) & 1;
    if (!bSkip)
        m_pChanges->RemoveChanges(apForm->GetFormID(), abForceRemove);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00453450 XB1.2.1 ? PC1.2 0x00453440 PC1.1 0x00453C60 PC1.0 0x00453D50 XB1.0 ?.
bool TESSaveLoadGame::IsFormIDInChangesMap(UInt32 aiFormID)
{
    ChangeData* pData = 0;
    m_pChanges->GetAt(aiFormID, pData);
    return pData ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00453A00 XB1.2.1 0x8217E768 PC1.2 0x004539F0 PC1.1 0x0044D1C0 PC1.0 0x0044D310 XB1.0 ?.
UInt32 TESSaveLoadGame::ComputeArmorHash(Actor* apActor)
{
    SInt32 i = 0;
    UInt32 ihash = 0;
    BipedAnim* pbiped = ((TESObjectREFR*)apActor)->GetBiped();
    if (pbiped)
    {
        UInt32 slots[6] = { 0, 1, 2, 3, 4, 5 };
        for (i = 0; i < 6; ++i)
        {
            BIPOBJECT* pbipObject = &pbiped->object[slots[i]];
            if (pbipObject && pbipObject->pParent)
                {
                UInt32 iboundID = ReverseConvertNumericID(pbipObject->pParent->GetFormID());
                ihash = ihash * 0x1003F + iboundID;
            }
        }
    }
    return ihash;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00453480 XB1.2.1 0x82177D60 PC1.2 0x00453470 PC1.1 0x00453EB0 PC1.0 0x00453FA0 XB1.0 ?.
void TESSaveLoadGame::DeleteSavegame(BSFile* apFile, const char* apName)
{
    if (apFile)
    {
        BSFile* file = TESSaveLoadGame::PrepForLoadSave(apFile, apName, ACTION_DELETE);
        if (!file)
            file = apFile;
#ifdef VIBLIVION_OBSE
        OBSEHooks::DeleteGame(file->pFileName);
#endif
        DeleteFileA(file->pFileName);
#ifdef XENON // the content package goes with the file
        if (file)
            CleanupLoadSave(file, ACTION_DELETE);
#else
        if (file)
        {
            if (m_pSaveGameList)
                m_pSaveGameList->Remove((SaveGameFile*)file);
            delete file;
        }
#endif
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004522F0 XB1.2.1 ? PC1.2 0x004524B0 PC1.1 0x00451E30 PC1.0 0x00451F80 XB1.0 ?.
UInt16 TESSaveLoadGame::GetQueuedBufferSaveSize(void* apBuffer)
{
    if (apBuffer)
    {
        QueuedBufferHeader header = *(QueuedBufferHeader*)apBuffer;
        return header.iSize + sizeof(QueuedBufferHeader);
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004593D0 XB1.2.1 ? PC1.2 0x004593C0 PC1.1 0x00455130 PC1.0 0x00455210 XB1.0 ?.
void TESSaveLoadGame::QueueFormForFinalization(TESForm* apForm)
{
    BSSimpleList<TESForm*>* pNode = &m_QueuedFormList;
    while (pNode)
    {
        if (pNode->m_item == apForm)
            return;
        pNode = pNode->m_pkNext;
    }
    m_QueuedFormList.AddHead(apForm);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00459990 XB1.2.1 ? PC1.2 0x00459980 PC1.1 0x00455B40 PC1.0 0x00455C20 XB1.0 ?.
UInt32 TESSaveLoadGame::GetWorldSpaceIDFromArray(UInt16 aiWorldSpaceIDIndex)
{
    NiTLargeArray<UInt32>* pArray = m_pWorldSpaceIDArray;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (aiWorldSpaceIDIndex >= pArray->m_uiSize)
#else
    if (aiWorldSpaceIDIndex > pArray->m_uiSize)  // 1.0/1.1 off-by-one bound, fixed in 1.2
#endif
        return 0;
    return pArray->m_pBase[aiWorldSpaceIDIndex];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0045A4E0 XB1.2.1 0x8218B820 PC1.2 0x0045A4D0 PC1.1 0x00452830 PC1.0 0x00452980 XB1.0 ?.
void TESSaveLoadGame::DisplayCorruptSaveGameMessage(BSFile* apFile)
{
    Interface::CreateMessageMenu(sSaveGameIsCorrupt.uValue.str, 0, 0, "", 0);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0045D190 XB1.2.1 0x82185890 PC1.2 0x0045D1A0 PC1.1 0x00455160 PC1.0 0x00455240 XB1.0 ?.
void TESSaveLoadGame::FinalizeQueuedForms()
{
    BSSimpleList<TESForm*>* plist = &m_QueuedFormList;
    while (plist)
    {
        TESForm* pform = plist->m_item;
        if (pform)
        {
            ArrowProjectile* parrow = dynamic_cast<ArrowProjectile*>(pform);
            if (parrow)
            {
                TESObjectREFR* pref = parrow->GetAttachedRef();
                if (pref)
                {
                    NiAVObject* pobj3D = pref->m_spData3D;
                    if (pobj3D)
                        pobj3D->Update(0.0f, false);
                }
                parrow->ProcessCollision();
            }
        }
        plist = plist->m_pkNext;
    }
    m_QueuedFormList.RemoveAll();
}

// Sorts the save files newest first.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00459450 XB1.2.1 0x82186268 PC1.2 0x00459440 PC1.1 0x00451E70 PC1.0 0x00451FC0 XB1.0 ?.
int TESSaveLoadGame::SaveGameCompare(SaveGameFile* apCompare1, SaveGameFile* apCompare2)
{
    FILETIME time1;
    FILETIME time2;
    memset(&time1, 0, sizeof(time1));
    memset(&time2, 0, sizeof(time2));
    if (apCompare1->GetHasFileTime())
        time1 = apCompare1->GetFileTime();
    else
    {
#ifdef XENON
        pSaveLoadGame->GetSaveGameDisplayData(apCompare1, 0, 0, 0, &time1, 0);
#else
        WIN32_FIND_DATAA kData;
        HANDLE hFind = FindFirstFileA(apCompare1->pFileName, &kData);
        if (hFind != INVALID_HANDLE_VALUE)
            time1 = kData.ftLastWriteTime;
        FindClose(hFind);
#endif
        apCompare1->SetFileTime(time1);
        apCompare1->bHasFileTime = true;
    }
    if (apCompare2->GetHasFileTime())
        time2 = apCompare2->GetFileTime();
    else
    {
#ifdef XENON
        pSaveLoadGame->GetSaveGameDisplayData(apCompare2, 0, 0, 0, &time2, 0);
#else
        WIN32_FIND_DATAA kData;
        HANDLE hFind = FindFirstFileA(apCompare2->pFileName, &kData);
        if (hFind != INVALID_HANDLE_VALUE)
            time2 = kData.ftLastWriteTime;
        FindClose(hFind);
#endif
        apCompare2->SetFileTime(time2);
        apCompare2->bHasFileTime = true;
    }
    if (time1.dwHighDateTime > time2.dwHighDateTime)
        return -1;
    if (time1.dwHighDateTime < time2.dwHighDateTime)
        return 1;
    if (time1.dwLowDateTime > time2.dwLowDateTime)
        return -1;
    return time1.dwLowDateTime < time2.dwLowDateTime;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00459400 XB1.2.1 0x82186180 PC1.2 0x004593F0 PC1.1 0x00455320 PC1.0 0x00455400 XB1.0 ?.
void TESSaveLoadGame::DeleteSaveGameList()
{
    if (m_pSaveGameList)
    {
        BSSimpleList<SaveGameFile*>* plist = m_pSaveGameList;
        while (plist)
        {
            if (plist->m_item)
                delete plist->m_item;
            plist = plist->m_pkNext;
        }
        m_pSaveGameList->RemoveAll();
        delete m_pSaveGameList;
        m_pSaveGameList = 0;
    }
    LoadgameMenu::ClearSaveFile();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00459790 XB1.2.1 0x82187C10 PC1.2 0x00459780 PC1.1 0x00455940 PC1.0 0x00455A20 XB1.0 ?.
UInt32 TESSaveLoadGame::GetCreatedExteriorCellFormID(UInt32 aiWorldSpaceID, SInt32 aiCellX, SInt32 aiCellY)
{
    if (!m_pCreatedExteriorCells)
        return 0;
    BSSimpleList<ExteriorCellReferenceData*>* plist;
    if (!m_pCreatedExteriorCells->GetAt(aiWorldSpaceID, plist))
        return 0;
    for (BSSimpleList<ExteriorCellReferenceData*>* pdataList = plist; pdataList; pdataList = pdataList->m_pkNext)
    {
        ExteriorCellReferenceData* pdata = pdataList->m_item;
        if (pdata && aiCellX == pdata->iCellX && aiCellY == pdata->iCellY)
        {
            UInt32 icellID = pdata->iFormID;
            plist->Remove(pdata);
            delete pdata;
            return icellID;
        }
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0045E0D0 XB1.2.1 0x82188608 PC1.2 0x0045E0E0 PC1.1 0x00459310 PC1.0 0x004592E0 XB1.0 ?.
UInt32 TESSaveLoadGame::AddNumericIDToArray(UInt32 aiFormID)
{
    if (pDataHandler->IsFormIDCreated(aiFormID))
        return aiFormID;
    for (UInt32 i = 0; i < m_pNumericIDArray->m_uiSize; i++)
    {
        if (m_pNumericIDArray->m_pBase[i] == aiFormID)
            return i;
    }
    return m_pNumericIDArray->Add(aiFormID);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00459950 XB1.2.1 ? PC1.2 0x00459940 PC1.1 0x00455B00 PC1.0 0x00455BE0 XB1.0 ?.
UInt32 TESSaveLoadGame::GetNumericIDFromArray(UInt32 aiFormIDIndex)
{
    if (pDataHandler->IsFormIDCreated(aiFormIDIndex))
        return aiFormIDIndex;
    if (aiFormIDIndex > m_pNumericIDArray->m_uiSize)
        return 0;
    return m_pNumericIDArray->m_pBase[aiFormIDIndex];
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0045E180 XB1.2.1 ? PC1.2 0x0045E190 PC1.1 0x004593C0 PC1.0 0x00459390 XB1.0 ?.
UInt16 TESSaveLoadGame::AddWorldSpaceIDToArray(UInt32 aiWorldSpaceID)
{
    for (UInt32 i = 0; i < m_pWorldSpaceIDArray->m_uiSize; i++)
    {
        if (this->m_pWorldSpaceIDArray->m_pBase[i] == aiWorldSpaceID)
            return i;
    }
    return this->m_pWorldSpaceIDArray->Add(aiWorldSpaceID);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00459F30 XB1.2.1 ? PC1.2 0x00459F20 PC1.1 0x00456280 PC1.0 0x00456360 XB1.0 ?.
UInt32 TESSaveLoadGame::PurgeSavedDataForCell(TESObjectCELL* apCell)
{
    if (!apCell)
        return false;
    if (!apCell->GetInterior())
    {
        Warning("PurgeSavedDataForCell() can only be called on interiors, but it was just called on exterior cell %08X.", apCell->GetFormID());
        return false;
    }
    UInt32 formID = apCell->GetFormID();
    return TESSaveLoadGame::PurgeSavedDataForLocation(formID, true);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00459F80 XB1.2.1 ? PC1.2 0x00459F70 PC1.1 0x004562D0 PC1.0 0x004563B0 XB1.0 ?.
UInt32 TESSaveLoadGame::PurgeSavedDataForWorld(TESWorldSpace* apWorld)
{
    if (apWorld)
        return TESSaveLoadGame::PurgeSavedDataForLocation(apWorld->GetFormID(), false);
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0045E940 XB1.2.1 0x82189E58 PC1.2 0x0045E950 PC1.1 0x00456560 PC1.0 0x00456640 XB1.0 ?.
void TESSaveLoadGame::SaveFileName(const char* apFileName)
{
    UInt8 clength = 0;
    if (apFileName)
        clength = strlen(apFileName);
    SaveGameData(&clength, 1);
    if (clength)
        SaveGameData((void*)apFileName, clength);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 F0x0055E000 XB1.2.1 ? PC1.2 F0x004E8670 PC1.1 F0x00469F90 PC1.0 F0x006E0F60 XB1.0 ?.
bool NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, BSSimpleList<ExteriorCellReferenceData * > * >::GetAt(UInt32 key, BSSimpleList<ExteriorCellReferenceData*>*& val)
{
    UInt32 index = KeyToHashIndex(key);
    NiTMapItem<UInt32, BSSimpleList<ExteriorCellReferenceData*>*>* pkItem = ((NiTMapItem<UInt32, BSSimpleList<ExteriorCellReferenceData*>*>**)m_ppkHashTable)[index];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            val = pkItem->m_val;
            return true;
        }
        pkItem = pkItem->m_pkNext;
    }
    return false;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x0055E000 XB1.2.1 ? PC1.2 F0x004E8670 PC1.1 F0x00469F90 PC1.0 F0x006E0F60 XB1.0 ?.
bool NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, BSSimpleList<unsigned int > * >::GetAt(UInt32 key, BSSimpleList<UInt32>*& value)
{
    UInt32 index = KeyToHashIndex(key);
    NiTMapItem<UInt32, BSSimpleList<UInt32>*>* pkItem = ((NiTMapItem<UInt32, BSSimpleList<UInt32>*>**)m_ppkHashTable)[index];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            value = pkItem->m_val;
            return true;
        }
        pkItem = pkItem->m_pkNext;
    }
    return false;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 F0x004524C0 XB1.2.1 ? PC1.2 F0x004EF2C0 PC1.1 F0x0066C120 PC1.0 F0x006E2F60 XB1.0 ?.
bool NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, BSSimpleList<unsigned int > * >::RemoveAt(UInt32 key)
{
    UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<UInt32, BSSimpleList<UInt32>*>* pkItem = ((NiTMapItem<UInt32, BSSimpleList<UInt32>*>**)m_ppkHashTable)[uiIndex];
    if (!pkItem)
        return false;
    if (IsKeysEqual(key, pkItem->m_key))
    {
        ((NiTMapItem<UInt32, BSSimpleList<UInt32>*>**)m_ppkHashTable)[uiIndex] = pkItem->m_pkNext;
        ClearValue(pkItem);
        DeleteItem(pkItem);
        --m_uiCount;
        return true;
    }
    NiTMapItem<UInt32, BSSimpleList<UInt32>*>* pkPrev = pkItem;
    pkItem = pkItem->m_pkNext;
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            pkPrev->m_pkNext = pkItem->m_pkNext;
            ClearValue(pkItem);
            DeleteItem(pkItem);
            --m_uiCount;
            return true;
        }
        pkPrev = pkItem;
        pkItem = pkItem->m_pkNext;
    }
    return false;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 F0x004524C0 XB1.2.1 ? PC1.2 F0x004EF2C0 PC1.1 F0x0066C120 PC1.0 F0x006E2F60 XB1.0 ?.
bool NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, BSSimpleList<ExteriorCellReferenceData * > * >::RemoveAt(UInt32 key)
{
    UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<UInt32, BSSimpleList<ExteriorCellReferenceData*>*>* pkItem = ((NiTMapItem<UInt32, BSSimpleList<ExteriorCellReferenceData*>*>**)m_ppkHashTable)[uiIndex];
    if (!pkItem)
        return false;
    if (IsKeysEqual(key, pkItem->m_key))
    {
        ((NiTMapItem<UInt32, BSSimpleList<ExteriorCellReferenceData*>*>**)m_ppkHashTable)[uiIndex] = pkItem->m_pkNext;
        ClearValue(pkItem);
        DeleteItem(pkItem);
        --m_uiCount;
        return true;
    }
    NiTMapItem<UInt32, BSSimpleList<ExteriorCellReferenceData*>*>* pkPrev = pkItem;
    pkItem = pkItem->m_pkNext;
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            pkPrev->m_pkNext = pkItem->m_pkNext;
            ClearValue(pkItem);
            DeleteItem(pkItem);
            --m_uiCount;
            return true;
        }
        pkPrev = pkItem;
        pkItem = pkItem->m_pkNext;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045A290 XB1.2.1 0x82189EF0 PC1.2 0x0045A280 PC1.1 0x004565B0 PC1.0 0x00456690 XB1.0 ?.
char* TESSaveLoadGame::LoadFileName(char* apFileName)
{
    UInt8 clength = *(UInt8*)m_pBuffer; m_pBuffer = (UInt8*)m_pBuffer + 1;
    char* result = apFileName;
    if (clength)
    {
        if (!apFileName)
        {
            result = (char*)FormHeap_Allocate(clength + 1);
            memset(result, 0, clength + 1);
        }
        else
            memset(apFileName, 0, MAX_PATH);
    }
    void*& pos = pSaveLoadGame->m_pBuffer;
    memcpy(result, pos, clength);
    pos = (UInt8*)pos + clength;
    return result;
}

// Tick count of the last loading screen update.
// GLOBAL PC1.2.1 0x00B33B08 XB1.2.1 ? PC1.2 0x00B33B08 PC1.1 0x00AED908 PC1.0 0x00AD7808 XB1.0 ?. Name src: OR PDB
UInt32 iLoadSequenceStartTime;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004523A0 XB1.2.1 ? PC1.2 0x00452560 PC1.1 0x004522E0 PC1.0 0x00452430 XB1.0 ?.
void TESSaveLoadGame::UpdateLoadingSequence(SInt32 aiSection, float afValue)
{
    if (GetTickCount() > iLoadSequenceStartTime + 3000)
    {
        if (!Interface::GetLoadingMenuVisible())
        {
            tes->ShowLoadingMenu(true, 0, 0);
            return;
        }
        Interface::LoadingPercent((Interface::enumLoadingSection)aiSection, afValue);
    }
}

// Releases a menu-side resource before the interface is forced closed.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00459A10 XB1.2.1 0x82188CC8 PC1.2 0x00459A00 PC1.1 0x00455D90 PC1.0 0x00455E70 XB1.0 ?.
void TESSaveLoadGame::StartLoadingSequence()
{
    CleanupCurrentGameState();
    if (Interface::GetTopMenuID() != 3 || Interface::GetMenuModeType() != Interface::eConsoleMenu)
    {
        MenuTopicManager::Destroy();
        Interface::EmergencyCloseAllMenusAndBreakStuff();
    }
    Interface::PreIdleStuff();
    Interface::Idle();
    Interface::PostIdleStuff();
    iLoadSequenceStartTime = GetTickCount();
    UpdateLoadingSequence(0, 0.0f);
}

// FUNCTION PC1.2.1 0x0045F0F0 XB1.2.1 0x82173B48 PC1.2 0x0045F130 PC1.1 0x00459B20 PC1.0 0x00459AF0 XB1.0 ?.
SaveStats::SaveStats()
{
    pStatsMap = new NiTPointerMap<unsigned char, BSSimpleList<LoadFormHeader * > * >(0x25);
    pExtraStats = new BSSimpleList<ExtraStat*>;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045F7A0 XB1.2.1 0x82177EC0 PC1.2 0x0045F7E0 PC1.1 0x0045A050 PC1.0 0x0045A020 XB1.0 ?.
void TESSaveLoadGame::SaveNumericID(UInt32* apFormID, UInt32 aiSize)
{
    if (GetLoading())
        MessageHandler::pHandler->Assert("Error: TESSaveLoadGame::SaveGameData() was called while loading.\n");
    UInt32* pIDs = apFormID;
    UInt32 icount = aiSize >> 2;
    for (UInt32 i = 0; i < icount; i++)
    {
        UInt32 iformIDIndex;
        if (m_bUseNumericIDArray)
            iformIDIndex = AddNumericIDToArray(pIDs[i]);
        else
            iformIDIndex = pIDs[i];
        *(UInt32*)m_pBuffer = iformIDIndex;
        m_pBuffer = (UInt8*)m_pBuffer + 4;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045BA00 XB1.2.1 0x82177F78 PC1.2 0x0045BA10 PC1.1 0x004574A0 PC1.0 0x00457560 XB1.0 ?.
bool TESSaveLoadGame::LoadNumericID(UInt32* apFormID, UInt32 aiSize)
{
    bool bforcedToZero = false;
    memcpy(apFormID, m_pBuffer, aiSize);
    if (m_bUseNumericIDArray)
    {
        UInt32* pIDs = apFormID;
        UInt32 icount = aiSize >> 2;
        for (UInt32 i = 0; i < icount; i++)
        {
            UInt32 iformID = GetNumericIDFromArray(pIDs[i]);
            if (pIDs[i] && !iformID)
                bforcedToZero = true;
            pIDs[i] = iformID;
        }
    }
    m_pBuffer = (UInt8*)m_pBuffer + aiSize;
    return bforcedToZero;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045BB30 XB1.2.1 0x82178458 PC1.2 0x0045BB10 PC1.1 0x00454020 PC1.0 0x004540E0 XB1.0 ?.
bool TESSaveLoadGame::ResetReferencePosition(TESObjectREFR* apRef, bool abTemporaryMove)
{
    bool brestore = (bool&)ALLOW_CHANGES_FLAG;
    ALLOW_CHANGES_FLAG = false;
    bool bresult = false;
    if (apRef->IsActor() && ((Actor*)apRef)->HasEditorLocation())
    {
        TESObjectCELL* pcell = ((Actor*)apRef)->GetEditorLocationInteriorCell();
        TESWorldSpace* pworld = ((Actor*)apRef)->GetEditorLocationWorld();
        if (pcell || pworld)
        {
            apRef->SetLocationOnReference(apRef->GetStartingLocation());
            apRef->SetAngleOnReferenceZ(apRef->GetStartingAngle().z);
            if (abTemporaryMove)
                SetTemporarilyMovingRef(true);
            TESObjectREFR::MoveRefToNewSpace(apRef, pcell, pworld);
            if (abTemporaryMove)
                SetTemporarilyMovingRef(false);
            bresult = true;
        }
    }
    else
    {
        ExtraDataList* pList = apRef->GetExtra();
        if (pList)
        {
            if (pList->GetExtraData(EXTRA_STARTINGPOSITION))
            {
                NiPoint3 loc = apRef->GetStartingLocation();
                NiPoint3 angle = apRef->GetStartingAngle();
                apRef->SetLocationOnReference(loc);
                apRef->SetAngleOnReference(angle);
                bresult = true;
            }
            TESForm* pstartingWorldOrCell = pList->GetStartingWorldOrCell();
            if (pstartingWorldOrCell)
            {
                TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(pstartingWorldOrCell);
                TESWorldSpace* pworld = dynamic_cast<TESWorldSpace*>(pstartingWorldOrCell);
                if (pcell || pworld)
                {
                    TESObjectREFR::MoveRefToNewSpace(apRef, pcell, pworld);
                    bresult = true;
                }
            }
        }
    }
    if (bresult)
    {
        NiAVObject* obj3D = (NiAVObject*)apRef->m_spData3D;
        NiNode* pNode = (NiNode*)obj3D;
        if (pNode)
        {
            NiPoint3 kPos = apRef->GetLocationOnReference();
            MobileObject* pmob = dynamic_cast<MobileObject*>(apRef);
            if (pmob)
            {
                bhkCharacterController* pcon = pmob->GetCharController();
                if (pcon && pcon->getState() != 4)
                    pcon->SetPosition(kPos);
            }
            pNode->m_kLocal.m_Translate = kPos;
            pNode->m_kLocal.m_Rotate = apRef->GetOrientation();
            bhkNiCollisionObject::ResetSim(pNode, 1);
            pNode->Update(0.0f, false);
        }
    }
    ALLOW_CHANGES_FLAG = brestore;
    return bresult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00453530 XB1.2.1 0x8217C0C0 PC1.2 0x00453520 PC1.1 0x0044CD50 PC1.0 0x0044CEA0 XB1.0 ?.
UInt32 TESSaveLoadGame::CheckFlags(TESForm* apForm, UInt32 aiFlags)
{
    if (pDataHandler->IsFormIDCreated(apForm->GetFormID()))
    {
        TESObjectREFR* pFormRef = dynamic_cast<TESObjectREFR*>(apForm);
        if (pFormRef)
            aiFlags = (aiFlags & ~4) | 2;
        TESObjectCELL* pFormCell = dynamic_cast<TESObjectCELL*>(apForm);
        if (pFormCell)
            aiFlags |= 6;
        return aiFlags;
    }
    return aiFlags;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0045C870 XB1.2.1 0x8217E8A0 PC1.2 0x0045C880 PC1.1 0x00454860 PC1.0 0x00454940 XB1.0 ?.
void TESSaveLoadGame::SavePluginList(BSFile* apFile)
{
    UInt8 icount = pDataHandler->CountCompiled();
    UInt32 ipos = 0;
    if (m_pSaveLoadStats)
        ipos = apFile->Tell();
    WriteFile(apFile, &icount, 1);
    for (UInt8 i = 0; i < icount; i++)
    {
        const char* pfileName = pDataHandler->GetCompiledFile(i)->GetFilename();
        UInt8 ilength = strlen(pfileName);
        WriteFile(apFile, &ilength, 1);
        WriteFile(apFile, (void*)pfileName, ilength);
    }
    if (m_pSaveLoadStats)
        m_pSaveLoadStats->AddExtraStat(apFile->Tell() - ipos, "Plugin List");
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON) // the Xbox kept the helper
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82184D30 PC1.2 - PC1.1 0x00454C30 PC1.0 0x00454D10 XB1.0 ?.
void TESSaveLoadGame::QueueBufferLoad(NumericIDBufferMap* apMap, UInt32 aiFormID, UInt16 aiSize)
{
    UInt16 usSize = (UInt16)aiSize;
    UInt16* ptempBuffer = (UInt16*)g_formHeap.AllocateMemory(usSize + 2, 1);
    *ptempBuffer = (UInt16)aiSize;
    memcpy(ptempBuffer + 1, m_pBuffer, usSize);
    m_pBuffer = (UInt8*)m_pBuffer + usSize;
    apMap->SetAt(aiFormID, ptempBuffer);
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00458E50 XB1.2.1 ? PC1.2 0x00458E40 PC1.1 0x00454C90 PC1.0 0x00454D70 XB1.0 ?.
void TESSaveLoadGame::QueueAnimationLoad(TESObjectREFR* apRef, UInt16 aiSize)
{
    void* pOld;
    UInt32 iformID = apRef->GetFormID();
    if (m_pAnimationMap->GetAt(iformID, pOld))
        iformID = 0;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON) // the Xbox kept the helper
    QueueBufferLoad(m_pAnimationMap, iformID, aiSize);
#else
    UInt16 usSize = (UInt16)aiSize;
    NumericIDBufferMap* pMap = this->m_pAnimationMap;
    UInt16* pBuffer = (UInt16*)g_formHeap.AllocateMemory(usSize + 2, 1);
    *pBuffer = aiSize;
    memcpy(pBuffer + 1, m_pBuffer, usSize);
    m_pBuffer = (UInt8*)m_pBuffer + usSize;
    pMap->SetAt(iformID, pBuffer);
#endif
}

// Loads the first person animation data of an actor.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00458ED0 XB1.2.1 0x82184F50 PC1.2 0x00458EC0 PC1.1 0x00454CD0 PC1.0 0x00454DB0 XB1.0 ?.
void TESSaveLoadGame::LoadAnimationForReference(TESObjectREFR* apRef, UInt32 aiFormID, void* apBuffer)
{
    Animation* panimation;
    if (apRef == (TESObjectREFR*)pPlayer)
    {
        if (aiFormID)
            panimation = pPlayer->GetAnimation(false);
        else
            panimation = pPlayer->GetAnimation(true);
    }
    else
    {
        panimation = apRef->GetAnimation();
    }
    MobileObject* pmob = dynamic_cast<MobileObject*>(apRef);
    HighProcess* phighProcess = 0;
    SInt32 sanimAction = -1;
    uintptr_t uiSequence = 0;
    if (pmob && aiFormID)
    {
        phighProcess = dynamic_cast<HighProcess*>(pmob->GetCurrentAIProcess());
        if (phighProcess)
        {
            sanimAction = phighProcess->GetAnimAction();
            uiSequence = (uintptr_t)phighProcess->GetAnimActionAnimSeq();
        }
    }
    UInt8* ptempBuffer = (UInt8*)m_pBuffer;
    m_pBuffer = (UInt8*)apBuffer;
    QueuedBufferHeader header;
    pSaveLoadGame->LoadGameData(&header, 2);
    if (panimation)
        panimation->LoadGame(apRef);
    if ((UInt8*)apBuffer + header.iSize + 2 != m_pBuffer)
        MessageHandler::pHandler->Assert("LoadAnimations() call did not properly empty buffer.");
    m_pBuffer = ptempBuffer;
    if (phighProcess)
    {
        if (uiSequence)
            uiSequence = (uintptr_t)panimation->GetCurrentSequence((ANIM_GROUP_SECTION)((char)(uiSequence - 5)));
        BSAnimGroupSequence* pseq = (BSAnimGroupSequence*)uiSequence;
        phighProcess->SetAnimAction((ANIMATION_ACTION)sanimAction, pseq);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00459020 XB1.2.1 ? PC1.2 0x00459010 PC1.1 0x00454E10 PC1.0 0x00454EF0 XB1.0 ?.
void TESSaveLoadGame::QueueAttachedAnimationLoad(TESObjectREFR* apRef, UInt16 aiSize)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON) // the Xbox kept the helper
    QueueBufferLoad(m_pAttachedAnimationMap, apRef->GetFormID(), aiSize);
#else
    UInt32 formID = apRef->GetFormID();
    UInt16 usSize = (UInt16)aiSize;
    NumericIDBufferMap* pMap = m_pAttachedAnimationMap;
    UInt16* pBuffer = (UInt16*)g_formHeap.AllocateMemory(usSize + 2, 1);
    *pBuffer = (UInt16)aiSize;
    memcpy(pBuffer + 1, m_pBuffer, usSize);
    m_pBuffer = (UInt8*)m_pBuffer + usSize;
    pMap->SetAt(formID, pBuffer);
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00459370 XB1.2.1 0x821857F0 PC1.2 0x00459360 PC1.1 0x004550D0 PC1.0 0x004551B0 XB1.0 ?.
void TESSaveLoadGame::LoadAttachedAnimationForReference(TESObjectREFR* apRef, void* apBuffer)
{
    UInt8* pSaved = (UInt8*)m_pBuffer;
    m_pBuffer = (UInt8*)apBuffer;
    UInt16 usSize;
    pSaveLoadGame->LoadGameData(&usSize, 2);
    apRef->LoadHavokData(usSize);
    if ((UInt8*)apBuffer + usSize + 2 != m_pBuffer)
        MessageHandler::pHandler->Assert("LoadHavokData() call did not properly empty buffer.");
    m_pBuffer = pSaved;
}

// Loads the saved animation state of a reference.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004590E0 XB1.2.1 ? PC1.2 0x004590D0 PC1.1 0x00454E90 PC1.0 0x00454F70 XB1.0 ?.
void TESSaveLoadGame::QueueCharControllerLoad(TESObjectREFR* apRef, UInt16 aiSize)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON) // the Xbox kept the helper
    QueueBufferLoad(m_pCharControllerMap, apRef->GetFormID(), aiSize);
#else
    UInt32 formID = apRef->GetFormID();
    UInt16 usSize = (UInt16)aiSize;
    NumericIDBufferMap* pMap = m_pCharControllerMap;
    UInt16* pBuffer = (UInt16*)g_formHeap.AllocateMemory(usSize + 2, 1);
    *pBuffer = (UInt16)aiSize;
    memcpy(pBuffer + 1, m_pBuffer, usSize);
    m_pBuffer = (UInt8*)m_pBuffer + usSize;
    pMap->SetAt(formID, pBuffer);
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00459310 XB1.2.1 ? PC1.2 0x00459300 PC1.1 0x004550B0 PC1.0 0x00455190 XB1.0 ?.
void TESSaveLoadGame::QueueHavokDataLoad(TESObjectREFR* apRef, UInt16 aiSize)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON) // the Xbox kept the helper
    QueueBufferLoad(m_pHavokDataMap, apRef->GetFormID(), aiSize);
#else
    UInt32 formID = apRef->GetFormID();
    UInt16 usSize = (UInt16)aiSize;
    NumericIDBufferMap* pMap = m_pHavokDataMap;
    UInt16* pBuffer = (UInt16*)g_formHeap.AllocateMemory(usSize + 2, 1);
    *pBuffer = (UInt16)aiSize;
    memcpy(pBuffer + 1, m_pBuffer, usSize);
    m_pBuffer = (UInt8*)m_pBuffer + usSize;
    pMap->SetAt(formID, pBuffer);
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00459080 XB1.2.1 0x821852F0 PC1.2 0x00459070 PC1.1 0x00454E30 PC1.0 0x00454F10 XB1.0 ?.
void TESSaveLoadGame::LoadHavokDataForReference(TESObjectREFR* apRef, void* apBuffer)
{
    UInt8* pSaved = (UInt8*)m_pBuffer;
    m_pBuffer = (UInt8*)apBuffer;
    UInt16 usSize;
    pSaveLoadGame->LoadGameData(&usSize, 2);
    apRef->LoadAttachedAnimation(false);
    if ((UInt8*)apBuffer + usSize + 2 != m_pBuffer)
        MessageHandler::pHandler->Assert("LoadAttachedAnimations() call did not properly empty buffer.");
    m_pBuffer = pSaved;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00461030 XB1.2.1 0x82185950 PC1.2 0x00461070 PC1.1 0x00458DA0 PC1.0 0x00458D70 XB1.0 ?.
void TESSaveLoadGame::LoadQueuedData(bool abUpdateWorld)
{
    if (!GetLoading())
        return;
    LoadAnimations();
    LoadAttachedAnimations();
    LoadCharControllers();
    if (abUpdateWorld)
    {
        g_processManager.UpdateHighList(0.0f, 0);
        tes->UpdateCellAnimations(0.0f);
        TESObjectCELL* pcell = pPlayer->GetParentCell();
        if (pcell)
        {
            bhkWorld* pworld;
            if (pcell->GetInterior())
                pworld = (bhkWorld*)pcell->ExtraData.GetBHKWorld();
            else
                pworld = (bhkWorld*)TESObjectCELL::ExteriorWorld();
            if (pworld)
                pworld->DeactivateAllIslands();
        }
    }
    LoadHavokData();
    FinalizeQueuedForms();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0045D390 XB1.2.1 0x82185C08 PC1.2 0x0045D3A0 PC1.1 0x00458E50 PC1.0 0x00458E20 XB1.0 ?.
void TESSaveLoadGame::SaveQueuedAttachedAnimation(TESObjectREFR* apRef)
{
    if (GetLoading())
        return;
    ChangeData* pchange = 0;
    m_pChanges->GetAt(apRef->GetFormID(), pchange);
    if (!pchange || !(pchange->GetFlags() & 0x2000000))
        return;
    UInt16 isize = apRef->GetAttachedAnimationSaveSize();
    if (!isize)
        return;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.0/1.1 have no save-game lock
    TESSaveLoadGame::SaveGameCriticalSection.Enter("TESSaveLoadGame::SaveQueuedAttachedAnimation");
#endif
    UInt16* ptempBuffer = (UInt16*)CreateQueuedBuffer(isize);
    m_pBuffer = (UInt8*)(ptempBuffer + 1);
    apRef->SaveAttachedAnimation();
    m_pBuffer = 0;
    apRef->GetExtra()->SetSavedAttachedAnimation(ptempBuffer);
    apRef->AddChange(CHANGE_REFR_EXTRA_SAVEDMOVEMENTDATA);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.0/1.1 have no save-game lock
    TESSaveLoadGame::SaveGameCriticalSection.Leave();
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045C7A0 XB1.2.1 0x8217D4F8 PC1.2 0x0045C7B0 PC1.1 0x004582A0 PC1.0 0x00458270 XB1.0 ?.
void TESSaveLoadGame::DeleteForm(TESForm* apForm)
{
    if (!GetLoading())
        Warning("DeleteForm() was called, but the game is not being loaded.");
    m_pChanges->RemoveChanges(apForm->GetFormID(), true);
    TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(apForm);
    bool bTemporary = apForm->GetTemporary();
    if (!bTemporary && !pcell)
    {
        apForm->SetFormID(0, true);
        apForm->RemoveFromDataStructures();
        apForm->SetFormEditorID("");
        if (!m_DeferredDeleteList.IsInList(apForm))
            m_DeferredDeleteList.AddHead(apForm);
    }
    else
        apForm->SetFormID(pDataHandler->GetNextID(), true);
}

// Registers a form created in game.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00459800 XB1.2.1 0x82187D90 PC1.2 0x004597F0 PC1.1 0x004559B0 PC1.0 0x00455A90 XB1.0 ?.
void TESSaveLoadGame::AddCreatedBaseObject(TESForm* apForm)
{
    UInt32 uiFormID;
    if (!apForm)
    {
        Warning("Attempting to add null object to created base objects list.");
        return;
    }
    if (!(uiFormID = apForm->GetFormID(), pDataHandler->IsFormIDCreated(uiFormID)))
    {
        Warning("Attempting to add non-created form %08X to created base objects list.", apForm->GetFormID());
        return;
    }
    UInt32 formID = apForm->GetFormID();
    if (!m_CreatedBaseObjectsList.IsInList(formID))
        m_CreatedBaseObjectsList.AddHead(formID);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00459FA0 XB1.2.1 0x82189388 PC1.2 0x00459F90 PC1.1 0x00452330 PC1.0 0x00452480 XB1.0 ?.
RevertStateInfo* TESSaveLoadGame::GetRevertStateInfo(TESForm* apForm)
{
    RevertStateInfo* prevertStateInfo = 0;
    if (apForm)
    {
        Character* pcharacter = dynamic_cast<Character*>(apForm);
        if (pcharacter && pcharacter->GetCurrentAIProcess())
        {
            float fvampirism = pcharacter->GetMagicTarget()->GetEffectMagnitude(MagicSystem::VAMPIRISM) /* VAMP */;
            if (fvampirism != 0.0f)
            {
                prevertStateInfo = new RevertStateInfo;
                prevertStateInfo->fVampirismEffect = fvampirism;
            }
        }
    }
    return prevertStateInfo;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0045A300 XB1.2.1 0x82189FA0 PC1.2 0x0045A2F0 PC1.1 0x00456630 PC1.0 0x00456710 XB1.0 ?.
void TESSaveLoadGame::RemoveFormFromInitFormArray(TESForm* apForm)
{
    if (m_pInitArray)
    {
        UInt32 isize = m_pInitArray->m_uiSize;
        for (UInt32 i = 0; i < isize; i++)
        {
            FormAndFlags* pformAndFlags = m_pInitArray->m_pBase[i];
            if (pformAndFlags && pformAndFlags->pForm == apForm)
            {
                m_pInitArray->RemoveAt(i);
                delete pformAndFlags;
                return;
            }
        }
    }
}

extern SettingT<GameSettingCollection> fFadeToBlackFadeSeconds;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00459A90 XB1.2.1 0x82188C00 PC1.2 0x00459A80 PC1.1 0x00452290 PC1.0 0x004523E0 XB1.0 ?.
void TESSaveLoadGame::EndLoadingSequence()
{
    Tile* menuTile = (Tile*)Tile::GetMenuByClass(Interface::eLoadingMenu);
    if (menuTile && menuTile->GetMenu())
    {
        Interface::PreLoadMainMenus();
        Interface::LoadingPercent(Interface::eLoadingInterface, 100.0f);
    }
    m_iSaveLoadStates |= 0x2000;
    pFaderManager->CreateFader(FADER_TO_BLACK, fFadeToBlackFadeSeconds.uValue.f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00452E70 XB1.2.1 0x821734A0 PC1.2 0x00452E60 PC1.1 0x004530A0 PC1.0 0x00453190 XB1.0 ?.
void InteriorCellNewReferencesMap::AddReference(UInt32 aiCellID, UInt32 aiReferenceID)
{
    BSSimpleList<UInt32>* pFound;
    BSSimpleList<UInt32>* plist;
    if (!GetAt(aiCellID, pFound))
    {
        plist = new BSSimpleList<UInt32>;
        SetAt(aiCellID, plist);
    }
    else
        plist = pFound;
    if (aiReferenceID)
    {
        if (plist->m_item)
        {
            BSSimpleList<UInt32>* node = new BSSimpleList<UInt32>(plist->m_item);
            node->m_pkNext = plist->m_pkNext;
            plist->m_pkNext = node;
        }
        plist->m_item = aiReferenceID;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00452F10 XB1.2.1 0x821737C8 PC1.2 0x00452F00 PC1.1 0x00453140 PC1.0 0x00453230 XB1.0 ?.
void ExteriorCellNewReferencesMap::AddReference(UInt32 aiWorldSpaceID, UInt32 aiReferenceID, NiPoint3 aReferenceLocation)
{
    BSSimpleList<ExteriorCellReferenceData*>* plist;
    BSSimpleList<ExteriorCellReferenceData*>* list;
    if (!GetAt(aiWorldSpaceID, plist))
    {
        list = new BSSimpleList<ExteriorCellReferenceData*>;
        SetAt(aiWorldSpaceID, list);
    }
    else
        list = plist;
    ExteriorCellReferenceData* pdata = (ExteriorCellReferenceData*)FormHeap_Allocate(sizeof(ExteriorCellReferenceData));
    pdata->iFormID = aiReferenceID;
    pdata->iCellX = FastFloatToInt(aReferenceLocation.x) >> 12;
    pdata->iCellY = FastFloatToInt(aReferenceLocation.y) >> 12;
    if (list->m_item)
    {
        BSSimpleList<ExteriorCellReferenceData*>* node = new BSSimpleList<ExteriorCellReferenceData*>(list->m_item);
        node->m_pkNext = list->m_pkNext;
        list->m_pkNext = node;
    }
    list->m_item = pdata;
}

// Loads a reference of a cell from its saved created or moved data.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045F180 XB1.2.1 0x82177560 PC1.2 0x0045F1C0 PC1.1 0x00459EF0 PC1.0 0x00459EC0 XB1.0 ?.
void TESSaveLoadGame::RevertForm(TESForm* apForm, ChangeData* apChange)
{
    UInt32 iflags = apChange->GetFlags();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    UInt32 iresetobject = iflags & 0xFFF;
#else
    UInt32 iresetobject = iflags & 0xF7F; // 1.0/1.1 also leave out change flag 0x80
#endif
    if (dynamic_cast<TESObjectREFR*>(apForm))
        iresetobject &= 0xFFFFF7FF;
    bool bCreated = iresetobject && pDataHandler->IsFormIDCreated(apForm->GetFormID());
    if (bCreated)
    {
        DeleteForm(apForm);
        return;
    }
    UInt32 uiChanges = CheckNewReference(apForm, iflags);
    m_iRevertState = REVERT_BEFORE;
    apForm->Revert(uiChanges & 0x1FFFF080);
    if (iresetobject)
    {
        ResetObject(apForm, iresetobject, 0);
        bool bDelete = false;
        if (uiChanges & 0x80000000)
        {
            TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(apForm);
            if (!pref->GetParentCell() || !tes->IsCellLoaded(pref->GetParentCell(), false))
                bDelete = true;
        }
        if (bDelete)
        {
            DeleteForm(apForm);
            return;
        }
        bool brestore = GetLoading();
        if (apForm->GetFormType() == CELL_ID)
            SetLoading(false);
        apForm->InitItem();
        SetLoading(brestore);
        if (!InitObject(apForm, iresetobject, false))
            return;
    }
    m_iRevertState = 0x60000000;
    apForm->Revert(uiChanges & 0x60000000);
    ReInitForcedChanges(apForm, uiChanges);
}

// Re-marks the changes a loaded form still needs saving: quest script state, actor
// animation and 3D, reference Havok state, and leveled worn items.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045B7A0 XB1.2.1 0x82177730 PC1.2 0x0045B7B0 PC1.1 0x00453C90 PC1.0 0x00453D80 XB1.0 ?.
void TESSaveLoadGame::ReInitForcedChanges(TESForm* apForm, UInt32 aiFlags)
{
    TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(apForm);
    TESQuest* pquest = dynamic_cast<TESQuest*>(apForm);
    if (pref)
    {
        NiAVObject* pobj3D = (NiAVObject*)pref->m_spData3D;
        NiNode* proot = (NiNode*)pobj3D;
        NiNode* pNode = 0;
        if (proot)
            pNode = proot->IsNode();
        Actor* pactor = dynamic_cast<Actor*>(pref);
        if (aiFlags & 0x2000000)
        {
            if (pactor)
            {
                if (pactor->GetAnimation())
                    pactor->ForceChange(0x2000000);
            }
            else if (pNode && pNode->GetAt(0) && pNode->GetAt(0)->GetControllers())
                pref->ForceChange(0x2000000);
        }
        if ((aiFlags & 8) && !pactor)
            pref->CheckAndAddHavokChangeFlag(proot);
        if ((aiFlags & 0x20000000) && pactor && proot)
        {
            InventoryChanges* pinventory = pactor->GetExtra()->GetContainerChanges();
            if (pinventory)
            {
                bool bFound = false;
                for (BSSimpleList<ItemChange*>* plist = pinventory->pListofChanges; !bFound && plist; plist = plist->m_pkNext)
                {
                    ItemChange* pitem = plist->m_item;
                    if (!pitem || !pitem->GetWorn(false) || !pitem->GetContainerObject())
                        continue;
                    UInt8 ucType = pitem->GetContainerObject()->GetFormType();
                    if (ucType != 0x16 && ucType != 0x14)
                        continue;
                    TESBipedModelForm* pmodel = TESBipedModelForm::GetFormAsBipedModel(pitem->GetContainerObject());
                    if (pmodel->FillsBipedSlot((BIPED_OBJECT)BO_LEFT_RING, false) || pmodel->FillsBipedSlot(BO_RIGHT_RING, false) ||
                        pmodel->FillsBipedSlot((BIPED_OBJECT)BO_AMULET, false) || pmodel->FillsBipedSlot(BO_SHIELD, false))
                        continue;
                    for (BSSimpleList<ExtraDataList*>* pobjectExtraList = pitem->pExtraObjectList; !bFound && pobjectExtraList; pobjectExtraList = pobjectExtraList->m_pkNext)
                    {
                        if (pobjectExtraList->m_item && pobjectExtraList->m_item->GetLeveledItem())
                            bFound = true;
                    }
                }
                if (bFound)
                    pactor->ForceChange(0x20000000);
            }
        }
    }
    else if (pquest && pquest->GetScriptLocals())
        pquest->ForceChange(0x8000000);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00463D70 XB1.2.1 0x8217C930 PC1.2 0x00463DA0 PC1.1 0x0045DB50 PC1.0 0x0045DAF0 XB1.0 ?.
void TESSaveLoadGame::CreateChangedReference(UInt32 aiReferenceID)
{
    ChangeData* pchange = 0;
    m_pChanges->GetAt(aiReferenceID, pchange);
    if (!pchange)
        return;
    if (pchange->GetFlags() & 2)
    {
        UInt8* pbuffer = (UInt8*)pchange->GetBuffer();
        if (!pbuffer)
            return;
        CreatedReferenceData createdData;
        pbuffer += 4;
        memcpy(&createdData, pbuffer, sizeof(createdData));
#ifdef XENON
        createdData.Endian();
#endif
        createdData.iBoundID = GetNumericIDFromArray(createdData.iBoundID);
        createdData.RefData.iLocationID = GetNumericIDFromArray(createdData.RefData.iLocationID);
        TESForm* pform = CreateReference(aiReferenceID, &createdData);
        if (!pform)
            return;
        MagicProjectile* pmagicProjectile = dynamic_cast<MagicProjectile*>(pform);
        if (pmagicProjectile)
            delete pmagicProjectile;
        else
            LoadForm(pform);
    }
    else if (pchange->GetFlags() & 0x80000000)
    {
        UInt8* pbuffer = (UInt8*)pchange->GetBuffer();
        if (!pbuffer)
            return;
        MovedReferenceData movedData;
        pbuffer += 4;
        memcpy(&movedData, pbuffer, sizeof(movedData));
#ifdef XENON
        movedData.Endian();
#endif
        movedData.iOriginalLocationID = GetNumericIDFromArray(movedData.iOriginalLocationID);
        movedData.RefData.iLocationID = GetNumericIDFromArray(movedData.RefData.iLocationID);
        TESObjectREFR* ref = (TESObjectREFR*)CreateReferenceFromFile(aiReferenceID, &movedData);
        if (ref)
            LoadForm(ref);
        m_MovedReferencesList.Remove(aiReferenceID);
    }
    else
    {
        Warning("Reference in cell map has neither required flag.");
    }
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0045CE00 XB1.2.1 0x82184DB0 PC1.2 0x0045CE10 PC1.1 0x00458990 PC1.0 0x00458960 XB1.0 ?.
void TESSaveLoadGame::LoadAnimations()
{
    void* it = m_pAnimationMap->GetFirstPos();
    {
        while (it)
        {
            UInt32 iformID;
            void* pbuffer;
            this->m_pAnimationMap->GetNext(it, iformID, pbuffer);
            UInt32 formID = iformID;
            TESObjectREFR* pref;
            if (formID)
                pref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(formID));
            else
                pref = (TESObjectREFR*)pPlayer;
            void* data = pbuffer;
            if (pref)
            {
                if (!pref->m_spData3D)
                {
                    g_formHeap.FreeIfNotNull(data);
                    this->m_pAnimationMap->RemoveAt(formID);
                    continue;
                }
                LoadAnimationForReference(pref, formID, data);
            }
            g_formHeap.FreeIfNotNull(data);
            this->m_pAnimationMap->RemoveAt(formID);
        }
    }
    if (this->m_pAnimationMap->m_uiCount)
        MessageHandler::pHandler->Assert("LoadAnimations() call finished, but still has elements in the map.");
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0045CEE0 XB1.2.1 0x82185138 PC1.2 0x0045CEF0 PC1.1 0x00458AB0 PC1.0 0x00458A80 XB1.0 ?.
void TESSaveLoadGame::LoadAttachedAnimations()
{
    void* it = m_pAttachedAnimationMap->GetFirstPos();
    {
        while (it)
        {
            UInt32 iformID;
            void* pbuffer;
            this->m_pAttachedAnimationMap->GetNext(it, iformID, pbuffer);
            TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(iformID));
            if (pref)
            {
                if (!pref->m_spData3D)
                {
                    pref->GetExtra()->SetSavedAttachedAnimation(pbuffer);
                    if (m_pNewChanges)
                        m_pNewChanges->AddChange(pref, 0x1000000);
                    else
                        m_pChanges->AddChange(pref, 0x1000000);
                    this->m_pAttachedAnimationMap->RemoveAt(iformID);
                    continue;  // the extra now owns the buffer
                }
                else
                {
                    UInt8* pSaved = (UInt8*)m_pBuffer;
                    m_pBuffer = (UInt8*)pbuffer;
                    UInt16 usSize;
                    pSaveLoadGame->LoadGameData(&usSize, 2);
                    pref->LoadAttachedAnimation(false);
                    if ((UInt8*)pbuffer + usSize + 2 != m_pBuffer)
                        MessageHandler::pHandler->Assert("LoadAttachedAnimations() call did not properly empty buffer.");
                    m_pBuffer = pSaved;
                }
            }
            g_formHeap.FreeIfNotNull(pbuffer);
            this->m_pAttachedAnimationMap->RemoveAt(iformID);
        }
    }
    if (this->m_pAttachedAnimationMap->m_uiCount)
        MessageHandler::pHandler->Assert("LoadAttachedAnimations() call finished, but still has elements in the map.");
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0045D030 XB1.2.1 0x82185638 PC1.2 0x0045D040 PC1.1 0x00458C20 PC1.0 0x00458BF0 XB1.0 ?.
void TESSaveLoadGame::LoadHavokData()
{
    void* it = m_pHavokDataMap->GetFirstPos();
    {
        while (it)
        {
            UInt32 iformID;
            void* pbuffer;
            this->m_pHavokDataMap->GetNext(it, iformID, pbuffer);
            TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(iformID));
            if (pref)
            {
                if (!pref->m_spData3D)
                {
                    pref->GetExtra()->SetSavedHavokData(pbuffer);
                    if (m_pNewChanges)
                        m_pNewChanges->AddChange(pref, 0x1000000);
                    else
                        m_pChanges->AddChange(pref, 0x1000000);
                    this->m_pHavokDataMap->RemoveAt(iformID);
                    continue;
                }
                else
                {
                    UInt8* pSaved = (UInt8*)m_pBuffer;
                    m_pBuffer = (UInt8*)pbuffer;
                    UInt16 usSize;
                    pSaveLoadGame->LoadGameData(&usSize, 2);
                    pref->LoadHavokData(usSize);
                    if ((UInt8*)pbuffer + usSize + 2 != m_pBuffer)
                        MessageHandler::pHandler->Assert("LoadHavokData() call did not properly empty buffer.");
                    m_pBuffer = pSaved;
                }
            }
            g_formHeap.FreeIfNotNull(pbuffer);
            this->m_pHavokDataMap->RemoveAt(iformID);
        }
    }
    if (this->m_pHavokDataMap->m_uiCount)
        MessageHandler::pHandler->Assert("LoadHavokData() call finished, but still has elements in the map.");
}

// Whether the saved player position is too far from the current state to reuse.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0045A380 XB1.2.1 0x8218B1B8 PC1.2 0x0045A370 PC1.1 0x004526E0 PC1.0 0x00452830 XB1.0 ?.
bool TESSaveLoadGame::CheckShouldReconstructAllObjects(NiPoint3 aPlayerLocation, TESObjectCELL* apCell, TESWorldSpace* apWorld)
{
    bool bResult = false;
    if (m_bLoadingFromMainMenu)
    {
        m_bReconstructedAllObjects = true;
        return false;
    }
    TESObjectCELL* pCell;
    if (apWorld)
        pCell = apWorld->GetCellFromCellCoord((SInt32)aPlayerLocation.x >> 12, (SInt32)aPlayerLocation.y >> 12);
    else
        pCell = apCell;
    if (!pCell || !tes->IsCellLoaded(pCell, false))
        bResult = true;
    if (stricmp(pPlayer->GetFullName(), m_SavedPlayerData.pPlayerName))
        bResult = true;
    SInt32 iDelta = pPlayer->GetLevel() - m_SavedPlayerData.iLevel;
    if (abs(iDelta) > 2)
        bResult = true;
    SInt32 iTicks = pPlayer->GetTotalPlayingTime() - m_SavedPlayerData.iTotalPlayingTime;
    if (abs(iTicks) > 3600000)
        bResult = true;
    float fTime = (float)((float)appCalendar.GetDaysPassed() + appCalendar.GetHour() / 24.0f);
    fTime -= m_SavedPlayerData.fGameDate;
    fTime = fabsf(fTime);
    if (fTime > 2.0f)
        bResult = true;
    return bResult;
}

// Base path of the game files.
// Name of the saves directory ("Saves\\").
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0045D920 XB1.2.1 ? PC1.2 0x0045D930 PC1.1 0x0045AE70 PC1.0 0x0045AE40 XB1.0 ?.
void TESSaveLoadGame::GenerateSaveGameFileName(char* apFileName)
{
    if (!apFileName)
        return;
    BSStringT<char> sMapName;
    char acSuffix[8];
    int iTry = 0;
    const char* pFullName = pPlayer->GetFullName();
    pPlayer->GetMapNameForLocation(sMapName);
    const char* pCellName = sMapName.m_data;
    if (!pCellName)
    {
        if (pPlayer->GetParentCell())
            pCellName = pPlayer->GetParentCell()->GetFormEditorID();
        else
            pCellName = "";
    }
    char acName[0x104];
    char acPath[MAX_PATH];
    bool bFree;
    do
    {
        if (iTry == 0)
            acSuffix[0] = 0;
        else
            sprintf(acSuffix, " #%d", iTry + 1);
        UInt32 uiPlayTime = pPlayer->GetTotalPlayingTime();
        UInt32 uiHours = uiPlayTime / 3600000;
        uiPlayTime %= 3600000;
        UInt32 uiMinutes = uiPlayTime / 60000;
        uiPlayTime %= 60000;
        UInt32 uiSeconds = uiPlayTime / 1000;
        if (!m_iNextSaveNumber)
            GetNextSaveNumber();
        UInt32 uiNumber = this->m_iNextSaveNumber;
        sprintf(acName, "Save %i - %s - %s, Level %i, Playing Time %02i.%02i.%02i", uiNumber, pFullName, pCellName,
            (SInt32)pPlayer->GetLevel(), uiHours, uiMinutes, uiSeconds, acSuffix);
        for (char* pBad = strpbrk(acName, "\\/:*<>?|\""); pBad; pBad = strpbrk(pBad, "\\/:*<>?|\""))
        {
            *pBad = (*pBad == '"' ? 0x27 : 0x20);
            pBad++;
        }
#if defined(VIBLIVION) && (defined(__SWITCH__) || defined(__APPLE__))
        // Player and cell names are in the game's code page; these file systems take only UTF-8 names.
        for (char* p = acName; *p; p++)
        {
            if ((UInt8)*p >= 0x80)
                *p = '_';
        }
#endif
        sprintf(acPath, "%s%s%s.ess", BSUtilities::pPersonalPath, sLocalSavePath.uValue.str, acName);
        bFree = (FileFinder::pFinder ? FileFinder::pFinder->Exist(acPath, 0, 0, 0xFFFFFFFF) : FileFinder::NOTFOUND) == FileFinder::NOTFOUND;
        iTry++;
    } while (!bFree);
    strcpy(apFileName, acName);
}

// Left edge of the debug text.
// GLOBAL PC1.2.1 0x00B02E24 XB1.2.1 ? PC1.2 0x00B02E24 PC1.1 0x00AEACF8 PC1.0 0x00AD53E8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;

// Draws the save game info of a reference as debug text.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0045CC60 XB1.2.1 ? PC1.2 0x0045CC70 PC1.1 0x004587E0 PC1.0 0x004587B0 XB1.0 ?.
void TESSaveLoadGame::DisplayDebugText(TESObjectREFR* apRef, SInt32 aiLineHeight, SInt32* apY, SInt32* apX)
{
    TESObjectREFR* pRef = apRef;
    SInt32 iX = *apX;
    SInt32 iY = *apY;
    Interface::Print("SAVEGAME INFO", (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
    iY += aiLineHeight;
    Interface::Print(pRef->GetFullName(), (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
    iY += aiLineHeight;
    ChangeData* pData = 0;
    pSaveLoadGame->m_pChanges->GetAt(pRef->GetFormID(), pData);
    UInt32 uiFlags;
    if (pData)
    {
        uiFlags = pData->GetFlags();
        uiFlags = pSaveLoadGame->CheckNewReference(pRef, uiFlags);
        if (!uiFlags)
        {
            Interface::Print("References changes were nullified by CheckFlags().", (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
            *apX = iX;
            *apY = iY + aiLineHeight;
            return;
        }
    }
    if (!pData)
    {
        Interface::Print("Current reference has no changes.", (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
    }
    else
    {
        char acBuffer[500];
        pSaveLoadGame->BuildChangesString(acBuffer, pRef, uiFlags, pRef->GetFormType(), true);
        Interface::Print(acBuffer, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
    }
    iY += aiLineHeight;
    *apY = iY;
    *apX = iX;
}

// FUNCTION PC1.2.1 0x004530A0 XB1.2.1 0x82173C20 PC1.2 0x00453090 PC1.1 0x004532D0 PC1.0 0x004533C0 XB1.0 ?.
SaveStats::~SaveStats()
{
    NiTMapIterator it = pStatsMap->GetFirstPos();
    while (it)
    {
        UInt8 cformType;
        BSSimpleList<LoadFormHeader*>* pheaderList;
        this->pStatsMap->GetNext(it, cformType, pheaderList);
        BSSimpleList<LoadFormHeader*>* node = pheaderList;
        if (pheaderList)
        {
            while (node)
            {
                LoadFormHeader* pdata = node->GetItem();
                node = node->GetNext();
                if (pdata)
                    delete pdata;
            }
            pheaderList->RemoveAll();
            delete pheaderList;
        }
    }
    if (pStatsMap)
        delete pStatsMap;
    BSSimpleList<ExtraStat*>* plist = this->pExtraStats;
    if (pExtraStats)
    {
        while (plist)
        {
            ExtraStat* pextraStat = plist->GetItem();
            if (pextraStat)
            {
                g_formHeap.FreeIfNotNull((void*)pextraStat->pDescription);
                delete pextraStat;
            }
            plist = plist->GetNext();
        }
        pExtraStats->RemoveAll();
        delete pExtraStats;
    }
}

// Remembers the file name of a save without its directory and extension.
#ifdef XENON
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82186C08 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESSaveLoadGame::BuildSaveContentNames(char* apDisplayName, char* apFileName, const char* apName)
{
    UInt32 uiPlayTime = pPlayer->GetTotalPlayingTime();
    UInt32 uiHours = uiPlayTime / 3600000;
    uiPlayTime %= 3600000;
    UInt32 uiMinutes = uiPlayTime / 60000;
    uiPlayTime %= 60000;
    UInt32 uiSeconds = uiPlayTime / 1000;
    bool bAutosave = false;
    if (apName && strstr(apName, "autosave"))
        bAutosave = true;
    if (bAutosave)
        sprintf(apDisplayName, "%s - %s, %s %i, %s: %02i:%02i:%02i", sMenuDisplayAutosaveName.uValue.str,
            pPlayer->GetFullName(), sMenuDisplayLevelString.uValue.str, pPlayer->GetLevel(),
            sMenuDisplayPlayTime.uValue.str, uiHours, uiMinutes, uiSeconds);
    else
        sprintf(apDisplayName, "%s %i - %s, %s %i, %s: %02i:%02i:%02i", sMenuDisplaySave.uValue.str, GetSaveNumber(),
            pPlayer->GetFullName(), sMenuDisplayLevelString.uValue.str, pPlayer->GetLevel(),
            sMenuDisplayPlayTime.uValue.str, uiHours, uiMinutes, uiSeconds);
    SYSTEMTIME kSystemTime;
    FILETIME kTime;
    GetSystemTime(&kSystemTime);
    SystemTimeToFileTime(&kSystemTime, &kTime);
    if (bAutosave)
        strcpy(apFileName, "autosave");
    else
        sprintf(apFileName, "Save %i - %08X%08X", GetSaveNumber(), kTime.dwLowDateTime, kTime.dwHighDateTime);
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82177C80 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESSaveLoadGame::CleanupLoadSave(BSFile* apFile, ACTION_TYPE aeAction)
{
    if (!apFile)
        return;
    _XCONTENT_DATA kDevice = apFile->CopyDevice();
    switch (aeAction)
    {
    case ACTION_SAVE:
    case ACTION_LOAD:
    case ACTION_DELETE:
        if (m_pSaveGameList)
            m_pSaveGameList->Remove((SaveGameFile*)apFile);
        delete apFile;
        break;
    case ACTION_READ:
        apFile->Close();
        break;
    }
    XContentClose("Saves", 0);
    if (aeAction == ACTION_DELETE)
        XContentDelete(XGamerProfile::Instance()->GetPlayerIndex(), &kDevice, 0);
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045A190 XB1.2.1 0x82189798 PC1.2 0x0045A180 PC1.1 0x00452530 PC1.0 0x00452680 XB1.0 ?.
void TESSaveLoadGame::CleanupLoadSave(BSFile* apFile)
{
    if (apFile && Repro::IsRecoverySave(apFile->pFileName))
        return;
    char acName[0x104];
    if (m_pMostRecentSaveGame)
    {
        g_formHeap.FreeIfNotNull((void*)this->m_pMostRecentSaveGame);
        this->m_pMostRecentSaveGame = 0;
    }
    if (!apFile || !apFile->m_bGood)
        return;
#ifdef XENON // the Xbox remembers the file time of the save instead of its name
    FILETIME kTime;
    GetFileTime(apFile->m_hFile, 0, 0, &kTime);
    this->m_pMostRecentSaveGame = (char*)g_formHeap.AllocateMemory(sizeof(FILETIME), 1);
    *(FILETIME*)this->m_pMostRecentSaveGame = kTime;
#else
    const char* pName = apFile->pFileName;
    const char* pSep;
    while (pSep = strstr(pName, "\\"))
        pName = pSep + 1;
    strcpy(acName, pName);
    acName[strlen(acName) - 4] = 0;
    this->m_pMostRecentSaveGame = (char*)g_formHeap.AllocateMemory(strlen(acName) + 1, 1);
    strcpy(this->m_pMostRecentSaveGame, acName);
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045F820 XB1.2.1 0x8217A918 PC1.2 0x0045F860 PC1.1 0x0045A0D0 PC1.0 0x0045A0A0 XB1.0 ?.
void TESSaveLoadGame::SaveGlobals(BSFile* apFile)
{
    BSSimpleList<TESGlobal*>* pglobals = pDataHandler->GetGlobalList();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    UInt32 uiNum = 0;
    BSSimpleList<TESGlobal*>* pNode = pglobals;
    while (pNode)
    {
        if (pNode->GetItem())
            uiNum++;
        pNode = pNode->m_pkNext;
    }
    UInt32 uiCount = uiNum;
    UInt16 usSize = uiNum * 8 + 2;
#else
    UInt16 icount = 0;
    BSSimpleList<TESGlobal*>* pNode = pglobals;
    while (pNode)
    {
        if (pNode->GetItem())
            icount++;
        pNode = pNode->m_pkNext;
    }
    UInt32 uiCount = icount;
    UInt16 usSize = icount * 8 + 2;
#endif
    CreateBuffer(usSize);
    UInt8* ptempBuffer = (UInt8*)m_pBuffer;
#ifdef XENON
    // Xbox: the 16-bit count itself is saved (big-endian, so the low half of uiCount would be wrong).
    SaveGameData(&icount, 2);
#else
    SaveGameData(&uiCount, 2);
#endif
    for (; pglobals; pglobals = pglobals->m_pkNext)
    {
        TESGlobal* pglobal = pglobals->m_item;
        if (!pglobal)
            continue;
        UInt32 uiID = pglobal->GetFormID();
        float fvalue = pglobal->GetValue();
        SaveNumericID(&uiID, 4);
        SaveGameData(&fvalue, 4);
    }
    SaveBuffer(apFile, ptempBuffer, usSize);
    DestroyBuffer(ptempBuffer);
    if (m_pSaveLoadStats)
        m_pSaveLoadStats->AddExtraStat(usSize, "Global Variables");
}

// Writes the temporary effects list.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0045FB50 XB1.2.1 0x8217ACE8 PC1.2 0x0045FB90 PC1.1 0x004577B0 PC1.0 0x00457870 XB1.0 ?.
void TESSaveLoadGame::SaveFinalData(BSFile* apFile)
{
    UInt32 isize = g_processManager.GetTempEffectsListSaveSize();
#ifdef XENON
    WriteFileEndian(apFile, &isize, 4, 4);
#else
    WriteFile(apFile, &isize, 4);
#endif
    if (!isize)
        return;
    if (m_pSaveLoadStats)
        m_pSaveLoadStats->AddExtraStat(isize, "Temp Effects List");
    m_pBuffer = (UInt8*)g_formHeap.AllocateMemory(isize, 1);
    if (!m_pBuffer)
        Error("Could not create save buffer, out of memory.");
    UInt8* ptempBuffer = (UInt8*)m_pBuffer;
    g_processManager.SaveTempEffectsList();
    if (ptempBuffer + isize != m_pBuffer)
        MessageHandler::pHandler->Assert("SaveTempEffectsList() call did not properly fill buffer.  See Warnings.txt for more info.");
    WriteFile(apFile, ptempBuffer, isize);
    g_formHeap.FreeIfNotNull(ptempBuffer);
    m_pBuffer = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004535A0 XB1.2.1 0x8217C160 PC1.2 0x00453590 PC1.1 0x0044CDC0 PC1.0 0x0044CF10 XB1.0 ?.
UInt32 TESSaveLoadGame::CheckNewReference(TESForm* apForm, UInt32 aiFlags)
{
    UInt32 uiFlags = CheckFlags(apForm, aiFlags);
    TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(apForm);
    TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(apForm);
    if (pcell)
    {
        if ((uiFlags & 0x10000000) && !pcell->GetSeenData())
            uiFlags &= 0xEFFFFFFF;
        if ((uiFlags & 0x1000000) && !pcell->GetPathGrid())
            uiFlags &= 0xFEFFFFFF;
        if (pcell->GetInterior())
            return uiFlags;
        uiFlags &= 0xF9FFFFFF;
        SInt32 iX = pcell->GetDataX();
        SInt32 iY = pcell->GetDataY();
        if (iX >= -128 && iX <= 127 && iY >= -128 && iY <= 127)
            uiFlags |= 0x4000000;
        else
            uiFlags |= 0x2000000;
        return uiFlags;
    }
    if (!pref)
        return uiFlags;

    uiFlags &= 0xFFFFF7FF;
    ExtraDataList* pExtraList = pref->GetExtra();
    if ((uiFlags & 0x8000000) && (!pExtraList || !pExtraList->GetContainerChanges()))
        uiFlags &= 0xF7FFFFFF;
    Actor* pActor = dynamic_cast<Actor*>(pref);
    if (pActor)
    {
        BaseProcess* pProcess = pActor->pCurrentProcess;
        if (uiFlags & 0x80000)
        {
            if (!pProcess || !pProcess->GetRunOncePackage())
                uiFlags &= 0xFFF7FFFF;
        }
        else if (pProcess && pProcess->GetRunOncePackage())
            uiFlags |= 0x80000;
        uiFlags &= 0xFFFCFFFF;
        if (pActor->pCurrentProcess && pActor->pCurrentProcess->pCurrentPackage)
            uiFlags |= pActor->GetChangeFlagsForPackage((TESPackage*)pActor->pCurrentProcess->pCurrentPackage);
        if (uiFlags & 0x20000)
        {
            DialoguePackage* pDialogue = dynamic_cast<DialoguePackage*>(pActor->GetCurrentPackage());
            if (pDialogue)
            {
                if (pDialogue->GetActorStartedConversation() != pActor)
                    uiFlags |= 0x10000;
                else
                    uiFlags &= 0xFFFEFFFF;
            }
        }
        if (pActor->CheckShouldSaveHavokData(uiFlags))
            uiFlags |= 8;
        else if (!pActor->IsDead(false))
            uiFlags &= 0xFFFFFFF7;
    }

    uiFlags &= 0x7FFFFFFF;
    if (!(uiFlags & 2) && (uiFlags & 0xC) && !pref->GetRefPersists() && pref != (TESObjectREFR*)pPlayer)
    {
        Actor* pEditorActor = 0;
        TESWorldSpace* pWorldSpace;
        TESObjectCELL* pInterior;
        SInt32 iX;
        SInt32 iY;
        bool bEditorLocation = false;
        bool bMoved = false;
        if (pref->IsActor())
        {
            Actor* pRefActor = (Actor*)pref;
            pInterior = pRefActor->GetEditorLocationInteriorCell();
            pWorldSpace = pRefActor->GetEditorLocationWorld();
            if (pWorldSpace || pInterior)
                bEditorLocation = true;
            else
                pEditorActor = pRefActor;
        }
        if (!bEditorLocation)
        {
            if (pref->GetParentCell() && !pref->GetParentCell()->GetInterior())
            {
                if (pEditorActor)
                    Warning("Actor does not have an editor location.  This should never happen.");
                {
                    NiPoint3 kStart = pref->GetStartingLocation();
                    iX = FastFloatToInt(kStart.x);
                    iY = FastFloatToInt(kStart.y);
                }
                pWorldSpace = pref->GetWorldSpace();
                if (pWorldSpace->GetCellFromCellCoord(iX >> 12, iY >> 12) != pref->GetParentCell())
                    bMoved = true;
            }
        }
        else
        {
            NiPoint3 kStart;
            kStart = pref->GetStartingLocation();
            if (pInterior)
            {
                if (pref->GetParentCell() != pInterior)
                    bMoved = true;
            }
            else if (pWorldSpace)
            {
                if (pWorldSpace != pref->GetWorldSpace())
                    bMoved = true;
                else
                {
                    iX = FastFloatToInt(kStart.x);
                    iY = FastFloatToInt(kStart.y);
                    if (pWorldSpace->GetCellFromCellCoord(iX >> 12, iY >> 12) != pref->GetParentCell())
                        bMoved = true;
                }
            }
        }
        if (bMoved)
            uiFlags |= 0x80000000;
    }
    uiFlags &= 0xFF7FFFFF;
    if (pref->IsInOblivion() && pref != (TESObjectREFR*)pPlayer)
        uiFlags |= 0x800000;
    return uiFlags;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0045D220 XB1.2.1 0x82185A30 PC1.2 0x0045D230 PC1.1 0x004551D0 PC1.0 0x004552B0 XB1.0 ?.
void TESSaveLoadGame::SaveQueuedHavokData(TESObjectREFR* apRef)
{
    if (GetLoading())
        return;
    Actor* pactor = dynamic_cast<Actor*>(apRef);
    if ((pactor && pactor->CheckShouldSaveHavokData(GetChangeFlags(apRef, false))) || (GetChangeFlags(apRef, false) & 8))
    {
        HavokSaveData havokSaveData;
        UInt16 isize = apRef->GetHavokDataSaveSize(&havokSaveData);
        if ((pactor || (SInt16)(havokSaveData.sActiveBoneCount + havokSaveData.sInactiveBoneCount) != 1) && isize)
        {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.0/1.1 have no save-game lock
            TESSaveLoadGame::SaveGameCriticalSection.Enter("TESSaveLoadGame::SaveQueuedHavokData");
#endif
            if (pactor)
                pactor->AddChange(CHANGE_REFR_HAVOK_MOVE);
            UInt16* pBuffer = (UInt16*)g_formHeap.AllocateMemory(isize + 2, 1);
            *pBuffer = isize;
            m_pBuffer = (UInt8*)(pBuffer + 1);
            apRef->SaveHavokData(&havokSaveData);
            m_pBuffer = 0;
            apRef->GetExtra()->SetSavedHavokData(pBuffer);
            apRef->AddChange(CHANGE_REFR_EXTRA_SAVEDMOVEMENTDATA);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.0/1.1 have no save-game lock
            TESSaveLoadGame::SaveGameCriticalSection.Leave();
#endif
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00459870 XB1.2.1 0x821884A8 PC1.2 0x00459860 PC1.1 0x00455A20 PC1.0 0x00455B00 XB1.0 ?.
void TESSaveLoadGame::PerformDeferredDeletions()
{
    BSSimpleList<TESForm*>* pNode = &m_DeferredDeleteList;
    if (pNode)
    {
        do
        {
            TESForm* pform = pNode->m_item;
            if (pform)
            {
                TESBoundObject* pbound = dynamic_cast<TESBoundObject*>(pform);
                SpellItem* pspell = dynamic_cast<SpellItem*>(pform);
                if (!pbound && !pspell)
                {
                    pNode->RemoveHead();
                    delete pform;
                    continue;
                }
            }
            pNode = pNode->m_pkNext;
        } while (pNode);
    }
    BSSimpleList<TESForm*>* plist = &m_DeferredDeleteList;
    while (plist && !plist->IsEmpty())
    {
        TESForm* pform = plist->m_item;
        plist->RemoveHead();
        if (pform)
            delete pform;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00466D50 XB1.2.1 0x82189820 PC1.2 0x00466BF0 PC1.1 0x00460250 PC1.0 0x004601F0 XB1.0 ?.
void TESSaveLoadGame::LoadMostRecentSaveGame()
{
#ifdef XENON // the Xbox finds the save whose content package has the remembered file time
    if (m_pMostRecentSaveGame)
    {
        BuildSaveGameList();
        for (BSSimpleList<SaveGameFile*>* pNode = m_pSaveGameList; pNode && !pNode->IsEmpty(); pNode = pNode->m_pkNext)
        {
            SaveGameFile* pFile = pNode->m_item;
            if (!pFile)
                continue;
            if (!CreateSaveContent(1, pFile->GetDevice()))
            {
                XContentClose("Saves", 0);
                continue;
            }
            char acPath[260];
            sprintf(acPath, "%s:\\%s", "Saves", "gamedata.dat");
            pFile->Open(false, false);
            pFile->SetEndianSwap(false);
            FILETIME kTime;
            GetFileTime(pFile->Handle(), 0, 0, &kTime);
            CleanupLoadSave(pFile, ACTION_READ);
            if (kTime.dwHighDateTime == ((FILETIME*)m_pMostRecentSaveGame)->dwHighDateTime
                && kTime.dwLowDateTime == ((FILETIME*)m_pMostRecentSaveGame)->dwLowDateTime
                && LoadGame(pFile, 0, false))
            {
                DeleteSaveGameList();
                return;
            }
        }
        DeleteSaveGameList();
    }
    LoadgameMenu::Create(false);
#else
    if (!m_pMostRecentSaveGame || !LoadGame(0, m_pMostRecentSaveGame, false))
        LoadgameMenu::Create(false);
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0045EC50 XB1.2.1 0x8218B370 PC1.2 0x0045EC60 PC1.1 0x00456940 PC1.0 0x00456A20 XB1.0 ?.
void TESSaveLoadGame::ReconstructAllObjects()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (!Interface::GetLoadingMenuVisible())
    {
        tes->ShowLoadingMenu(true, 0, 0);
        iLoadSequenceStartTime = 0;
    }
#endif
    pDataHandler->ClearLoadedFormCount();
    bool brestoresaveload = pDataHandler->GetSaveLoad();
    pDataHandler->SetSaveLoad(true);
    m_iSaveLoadStates |= 0x1004;
    tes->ClearPersistentRef3DInLoadedCells();
    for (UInt32 i = 0; i < pDataHandler->CountCompiled(); i++)
        pDataHandler->ConstructObjectList(pDataHandler->GetCompiledFile(i), false);
    bool bLoading = GetLoading();
    SetLoading(false);
    // the non-reference forms first, then the references
    for (UInt32 i = 0; i < m_pInitItemArray->m_uiSize; i++)
    {
        TESForm* pform = this->m_pInitItemArray->m_pBase[i];
        if (!pform)
            continue;
        UInt8 ucType = pform->GetFormType();
        if (ucType == 0x30 || ucType == 0x31 || ucType == 0x33 || ucType == 0x32 || ucType == 0x35)
            continue;
        if (!pform->GetInitialized())
            pform->InitItem();
        TESForm* pNull = 0;
        m_pInitItemArray->SetAt(i, pNull);
    }
    for (UInt32 i = 0; i < m_pInitItemArray->m_uiSize; i++)
    {
        TESForm* pform = m_pInitItemArray->m_pBase[i];
        if (pform && !pform->GetInitialized())
            pform->InitItem();
    }
    SetLoading(bLoading);
    NiTLargeArray<TESForm*>* pArray = m_pInitItemArray;
    for (UInt32 i = 0; i < pArray->m_uiSize; i++)
        pArray->m_pBase[i] = 0;
    pArray->m_uiSize = 0;
    pArray->m_uiESize = 0;
    delete m_pInitItemArray;
    m_pInitItemArray = 0;
    TESRegionList* pRegions = pDataHandler->GetRegionList();
    if (pRegions)
    {
        for (BSSimpleList<TESRegion*>* pregionList = pRegions; pregionList && pregionList->m_item; pregionList = pregionList->m_pkNext)
        {
            TESRegion* pregion = pregionList->m_item;
            if ((pregion->GetBorderRegion()) && pregion->GetWorldSpace())
                pregion->GetWorldSpace()->SetHasBorderRegion(true);
        }
    }
    TESObjectCELL* pcell = pPlayer->GetParentCell();
    pPlayer->TESObjectREFR::SetParentCell(0);
    pDataHandler->RunAllPersistentRefScripts();
    pPlayer->TESObjectREFR::SetParentCell(pcell);
    m_iSaveLoadStates &= ~0x1004;
    pDataHandler->SetSaveLoad(brestoresaveload);
    m_bReconstructedAllObjects = true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00461FA0 XB1.2.1 0x8218B738 PC1.2 0x00461FE0 PC1.1 0x0045BD20 PC1.0 0x0045BCC0 XB1.0 ?.
void TESSaveLoadGame::AddInitItem(TESForm* apForm)
{
    if (!GetReconstructingObjects())
        return;
    if (!m_pInitItemArray)
        this->m_pInitItemArray = new NiTLargeArray<TESForm*>(20000, 2000);
    NiTLargeArray<TESForm*>* pArray = m_pInitItemArray;
    UInt32 uiIndex = pArray->m_uiSize;
    if (uiIndex >= pArray->m_uiMaxSize)
        pArray->SetSize(pArray->m_uiGrowBy + uiIndex);
    pArray->SetAt(uiIndex, apForm);
}

extern SettingT<INISettingCollection> bUseMultiThreadedTrees;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045C020 XB1.2.1 0x82178AE8 PC1.2 0x0045C000 PC1.1 0x004542A0 PC1.0 0x00454360 XB1.0 ?.
bool TESSaveLoadGame::InitObject(TESForm* apForm, UInt32 aiResetObject, bool abLoading)
{
    TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(apForm);
    MobileObject* pmob = dynamic_cast<MobileObject*>(apForm);
    if (pmob && !pmob->GetCurrentAIProcess())
    {
        pmob->pCurrentProcess = new LowProcess();
        if (!pmob->ChangeProcessLevel())
            return false;
    }
    SetInitObject(true);
    if (pref)
    {
        TESContainer* pcont = pref->HasContainer();
        if (pcont)
            pref->ResetInventory(false);
        TESObjectCELL* pParentCell = pref->GetParentCell();
        if (pref->GetRefPersists() && pref != (TESObjectREFR*)pPlayer
            && (!pParentCell || pParentCell->TESForm::GetQuestObject()))
        {
            TESWorldSpace* pWorldSpace;
            bool bAdded = false;
            if (pref->IsActor())
            {
                Actor* pactor = (Actor*)pref;
                TESObjectCELL* pInterior = pactor->GetEditorLocationInteriorCell();
                pWorldSpace = pactor->GetEditorLocationWorld();
                if (pInterior)
                {
                    pInterior->AddReference(pref);
                    bAdded = true;
                }
            }
            else
                pWorldSpace = 0;
            if (!bAdded)
            {
                TESWorldSpace* pworld = pWorldSpace;
                NiPoint3 loc = pref->GetLocationOnReference();
                SInt32 icellX = FastFloatToInt(loc.x) >> 12;
                SInt32 icellY = FastFloatToInt(loc.y) >> 12;
                if (!pworld)
                    pworld = pref->GetWorldSpace();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                // 1.2 change: the world space is null-checked before the cell lookup.
                if (pworld)
#endif
                {
                    TESObjectCELL* pcell = pworld->GetCellFromCellCoord(icellX, icellY);
                    if (pcell)
                        pcell->AddReference(pref);
                }
            }
        }
        else if (pref->GetDisabled() || pref->GetDelete())
        {
            pref->Set3D(0);
        }
        else if (!pref->m_spData3D && tes->IsCellLoaded(pref->GetParentCell(), false)
            && !pModelLoader->IsReferenceQueued(pref))
        {
            if (!abLoading)
                SetIniting(true);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            if (!bUseMultiThreadedTrees.uValue.b && pref->GetObjectReference() && pref->GetObjectReference()->GetFormType() == TREE_ID)
                tes->AttachModel(pref, pref->GetParentCell(), 0, 0);
            else
#endif
            pModelLoader->QueueReference(pref, tes->GetCellPriority(pref->GetParentCell(), false));
            if (!abLoading)
                SetIniting(false);
        }
        if ((aiResetObject & 0x10) && pref->m_spData3D)
            pref->SetScale(pref->fRefScale);
    }
    if (pmob)
    {
        Actor* pactor = dynamic_cast<Actor*>(pmob);
        if (pactor && pactor->GetHealth() > 0.0f)
        {
            pactor->SetLifeState(ACTOR_LIFE_STATE_ALIVE);
            if (pactor->m_spData3D)
                pactor->ClearDeathState();
            if (!abLoading && !pactor->GetDisabled() && !pactor->GetDelete())
                m_DeferredInitActorPackageList.AddHead(pactor);
        }
    }
    m_iSaveLoadStates &= 0xFFFFFFF7;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0045C320 XB1.2.1 0x82178F08 PC1.2 0x0045C300 PC1.1 0x004545F0 PC1.0 0x004546B0 XB1.0 ?.
void TESSaveLoadGame::PerformDeferredInitActorPackages()
{
    SetInitObject(true);
    BSSimpleList<TESForm*>* plist = &m_DeferredInitActorPackageList;
    while (plist && !plist->IsEmpty())
    {
        Actor* pactor = dynamic_cast<Actor*>(plist->GetItem());
        if (pactor)
        {
            ((Character*)pactor)->EvaluatePackage();
            pactor->InitPackageLocations();
            if (pactor->GetCurrentAIProcess())
            {
                // A rotation of FLT_MAX marks an actor that was never placed.
                if (!pactor->GetCurrentAIProcess()->GetProcessLevel() && pactor->GetData()->Angle.x == 3.402823466e+38f)
                {
                    NiPoint3 dest = pactor->GetLocationOnReference();
                        TESObjectCELL* pparentcell = pactor->GetParentCell();
                        if (pparentcell)
                            dest = pactor->GetaPointOnThePathGrid(dest, pactor->GetParentCell(), 1, 0, 0);
                    pactor->SetLocationOnReference(dest);
                    pactor->SetAngleOnReferenceX(0.0f);
                }
                pactor->GetCurrentAIProcess()->CheckforNewPackage(pactor, true);
            }
        }
        plist->RemoveHead();
    }
    SetInitObject(false);
}

// GLOBAL PC1.2.1 0x00B38738 XB1.2.1 ? PC1.2 0x00B38738 PC1.1 0x00AF88F4 PC1.0 0x00ADEF18 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSaveGameNoMasterFilesFound;
// GLOBAL PC1.2.1 0x00B386C0 XB1.2.1 ? PC1.2 0x00B386C0 PC1.1 0x00AF77F8 PC1.0 0x00ADE858 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSaveGameContentIsMissing;
// GLOBAL PC1.2.1 0x00B38CF8 XB1.2.1 ? PC1.2 0x00B38CF8 PC1.1 0x00AF8020 PC1.0 0x00ADF0C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sYes;
// GLOBAL PC1.2.1 0x00B38D00 XB1.2.1 ? PC1.2 0x00B38D00 PC1.1 0x00AF80BC PC1.0 0x00ADF130 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNo;
// GLOBAL PC1.2.1 0x00B05BBC XB1.2.1 ? PC1.2 0x00B05BBC PC1.1 0x00AED954 PC1.0 0x00AD7854 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDisplayMissingContentDialogue;
void FormHeap_Free(void* apMemory);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045C4F0 XB1.2.1 0x8217CE48 PC1.2 0x0045C500 PC1.1 0x00457FE0 PC1.0 0x00457FB0 XB1.0 ?.
TESForm* TESSaveLoadGame::CreateReferenceFromFile(UInt32 aiFormID, MovedReferenceData* apMovedData)
{
    MovedReferenceData* pMoved = apMovedData;
    UInt32 ilocationID = pMoved->iOriginalLocationID;
    TESObjectREFR* pref = 0;
    if (!ilocationID)
        ilocationID = pMoved->RefData.iLocationID;
    TESForm* plocation = TESForm::GetFormByNumericID(ilocationID);
    TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(plocation);
    TESWorldSpace* pworld = dynamic_cast<TESWorldSpace*>(plocation);
    SInt32 icellX = 0;
    SInt32 icellY = 0;
    if (pcell)
    {
        SInt32 iCount = pcell->pSourceFiles.ItemsInList();
        for (SInt32 i = 0; i < iCount; i++)
        {
            TESFile* pfile = pcell->GetFile(i)->GetThreadSafeFile();
            if (pfile->FindForm(pcell) && TESObjectCELL::FindReferenceInFile(pfile, aiFormID))
            {
                ENUM_FORM_ID eformID = pfile->GetTESForm();
                pref = TESObjectREFR::CreateReference(eformID, true);
                TESDataHandler::LoadForm(pref, pfile);
            }
        }
    }
    else if (pworld)
    {
        SInt32 iCount = pworld->pSourceFiles.ItemsInList();
        icellX = FastFloatToInt(pMoved->OriginalLoc.x) >> 12;
        icellY = FastFloatToInt(pMoved->OriginalLoc.y) >> 12;
        for (SInt32 i = 0; i < iCount; i++)
        {
            TESFile* pfile = pworld->GetFile(i)->GetThreadSafeFile();
            if (pworld->FindCellInFile(pfile, icellX, icellY) && TESObjectCELL::FindReferenceInFile(pfile, aiFormID))
            {
                ENUM_FORM_ID eformID = pfile->GetTESForm();
                pref = TESObjectREFR::CreateReference(eformID, true);
                TESDataHandler::LoadForm(pref, pfile);
            }
        }
    }
    else
        Warning("Reference to be loaded does not have a cell or worldspace.");
    if (!pref)
    {
        Warning("Reference %08X could not be loaded into location %08X at coordinates %i, %i", aiFormID, ilocationID, icellX, icellY);
        return 0;
    }
    pref->InitItem();
    Actor* pactor = dynamic_cast<Actor*>(pref);
    if (pactor)
    {
        pactor->SetEditorLocation(pworld, pcell, pref->GetLocationOnReference(), pref->GetData()->Angle.z);
        return pref;
    }
    NiPoint3 kLocation = pref->GetLocationOnReference();
    pref->GetExtra()->SetStartingLocation(pref, kLocation);
    pref->GetExtra()->SetStartingAngle(pref, pref->GetData()->Angle);
    return pref;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045C9C0 XB1.2.1 0x8217EA30 PC1.2 0x0045C9D0 PC1.1 0x004549B0 PC1.0 0x00454A90 XB1.0 ?.
bool TESSaveLoadGame::LoadPluginList(BSFile* apFile)
{
    char pfileName[260];
    bool bfoundMasterFile = false;
    bool bmissingPlugins = false;
    UInt8 ucLoadedCount = pDataHandler->CountCompiled();
    UInt32 ipos = apFile->Tell();
    LoadBuffer(apFile, &m_iSavedPluginCount, 1);
    if (m_pFileIndexArray)
        FormHeap_Free(m_pFileIndexArray);
    m_pFileIndexArray = (UInt8*)FormHeap_Allocate(m_iSavedPluginCount);
    for (UInt8 i = 0; i < m_iSavedPluginCount; i++)
    {
        UInt8 ilength;
        LoadBuffer(apFile, &ilength, 1);
        memset(pfileName, 0, sizeof(pfileName));
        LoadBuffer(apFile, pfileName, ilength);
        UInt8 ii;
        bool bFound = false;
        for (ii = 0; ii < ucLoadedCount; ii++)
        {
            TESFile* pfile = pDataHandler->GetCompiledFile(ii);
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: no OblivionSE.esm alias
            if (_stricmp(pfileName, pfile->GetFilename()))
                continue;
#else
            if (_stricmp(pfileName, pfile->GetFilename()))
            {
                if (!_stricmp(pfileName, "Oblivion.esm"))
                {
                    if (_stricmp("OblivionSE.esm", pfile->GetFilename()))
                        continue;
                }
                else if (_stricmp(pfileName, "OblivionSE.esm") || _stricmp("Oblivion.esm", pfile->GetFilename()))
                    continue;
            }
#endif
            if (pfile->GetMaster())
                bfoundMasterFile = true;
            m_pFileIndexArray[i] = ii;
            bFound = true;
            break;
        }
        if (!bFound)
        {
            bmissingPlugins = true;
            m_pFileIndexArray[i] = 0xFF;
            Warning("Cannot find file %s referenced in the save game.  Errors may result.", pfileName);
        }
    }
    if (m_pSaveLoadStats)
        m_pSaveLoadStats->AddExtraStat(apFile->Tell() - ipos, "Plugin List");
    if (!bfoundMasterFile)
    {
        Interface::CreateMessageMenu(sSaveGameNoMasterFilesFound.uValue.str, 0, 0, "", 0);
        return false;
    }
    if (bmissingPlugins && bDisplayMissingContentDialogue.uValue.b && Interface::GetTopMenuID() != 3 && Interface::GetMenuModeType() != Interface::eConsoleMenu && !m_bQuickloading)
    {
        pSaveLoadGame->m_iSaveLoadStates |= 0x10000;
        UInt8 iresult = Interface::CreateModalMessageMenu(sSaveGameContentIsMissing.uValue.str, 1, sYes.uValue.str, sNo.uValue.str, 0);
        pSaveLoadGame->m_iSaveLoadStates &= 0xFFFEFFFF;
        if (iresult == 2)
            return false;
    }
    return true;
}

#ifdef XENON
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82189DE8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UInt32 TESSaveLoadGame::GetXenonSaveFileSize()
{
    char szSearchFilename[260];
    WIN32_FIND_DATAA data;
    lstrcpyA(szSearchFilename, sLocalSavePath.uValue.str);
    lstrcatA(szSearchFilename, "*.ess");
    HANDLE hFind = FindFirstFileA(szSearchFilename, &data);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        FindClose(hFind);
        return data.nFileSizeLow;
    }
    return 0;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0045D450 XB1.2.1 0x82185FD0 PC1.2 0x0045D460 PC1.1 0x00458EF0 PC1.0 0x00458EC0 XB1.0 ?.
void TESSaveLoadGame::BuildSaveGameList()
{
#ifdef XENON // the Xbox lists the save content packages of the active player, each read from its gamedata.dat
    Unk_8218D298(0, 0);
    ContentList*& rpList = g_kContentCreateError.pContentList;
    SInt32 iCount = rpList ? rpList->uiCount : 0;
    if (m_pSaveGameList)
        DeleteSaveGameList();
    m_pSaveGameList = new BSSimpleList<SaveGameFile*>();
    char acPath[260];
    sprintf(acPath, "%s:\\%s", "Saves", "gamedata.dat");
    for (SInt32 i = 0; i < iCount; i++)
    {
        SaveGameFile* pFile = new SaveGameFile(acPath, NiFile::READ_ONLY, 0x2800);
        pFile->SetDevice(rpList->pContent[i]);
        m_pSaveGameList->Insert(pFile, TESSaveLoadGame::SaveGameCompare);
    }
    if (!m_iNextSaveNumber)
        GetNextSaveNumber();
    if (rpList)
        delete rpList;
    rpList = 0;
#else
    char szSearchFilename[260];
    char sFileNameAndPath[260];
    WIN32_FIND_DATAA data;
    if (m_pSaveGameList)
        DeleteSaveGameList();
    m_pSaveGameList = new BSSimpleList<SaveGameFile*>();
    lstrcpyA(szSearchFilename, BSUtilities::pPersonalPath);
    lstrcatA(szSearchFilename, sLocalSavePath.uValue.str);
    lstrcatA(szSearchFilename, "*.ess");
    HANDLE handle = FindFirstFileA(szSearchFilename, &data);
    if (handle != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (data.nFileSizeHigh || data.nFileSizeLow)
            {
                sprintf(sFileNameAndPath, "%s%s%s", BSUtilities::pPersonalPath, sLocalSavePath.uValue.str, data.cFileName);
                m_pSaveGameList->Insert(new SaveGameFile(sFileNameAndPath, NiFile::READ_ONLY, 0x20000), TESSaveLoadGame::SaveGameCompare);
            }
        } while (FindNextFileA(handle, &data));
        FindClose(handle);
    }
#endif
}

// GLOBAL PC1.2.1 0x00B38728 XB1.2.1 ? PC1.2 0x00B38728 PC1.1 0x00AF8478 PC1.0 0x00ADF2B8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMenuDisplayUnknownLocationString;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045FC60 XB1.2.1 0x8217ADE0 PC1.2 0x0045FCA0 PC1.1 0x004578B0 PC1.0 0x00457970 XB1.0 ?.
void TESSaveLoadGame::LoadFinalData(BSFile* apFile)
{
    UInt32 isize = 0;
    UInt8 ucVersion = pSaveLoadGame->m_cCurrentVersion;
    if (ucVersion >= 0x25)
    {
        if (ucVersion >= 0x27)
        {
#ifdef XENON
            ReadFileEndian(apFile, &isize, 4, 4);
#else
            ReadFile(apFile, &isize, 4);
#endif
        }
        if (pSaveLoadGame->m_cCurrentVersion < 0x27)
        {
            isize = 0;
#ifdef XENON
            ReadFileEndian(apFile, &isize, 2, 4);
#else
            ReadFile(apFile, &isize, 2);
#endif
        }
        if (isize)
        {
            if (m_pSaveLoadStats)
                m_pSaveLoadStats->AddExtraStat(isize, "Temp Effects List");
            m_pBuffer = (UInt8*)g_formHeap.AllocateMemory(isize, 1);
            if (!m_pBuffer)
                Error("Could not create save buffer, out of memory.");
            UInt8* ptempBuffer = (UInt8*)m_pBuffer;
            if (pSaveLoadGame->m_cCurrentVersion >= 0x5E)
            {
                ReadFile(apFile, ptempBuffer, isize);
                g_processManager.LoadTempEffectsList();
            }
            if (pSaveLoadGame->m_cCurrentVersion < 0x5E)
                AdvanceBuffer(isize);
            if (ptempBuffer + isize != m_pBuffer)
                MessageHandler::pHandler->Assert("LoadTempEffectsList() call did not properly empty buffer.  See Warnings.txt for more info.");
            g_formHeap.FreeIfNotNull(ptempBuffer);
            m_pBuffer = 0;
        }
    }
}

// Saves the changes of a form into its changed-form buffer as it unloads.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00463A90 XB1.2.1 0x8217BD10 PC1.2 0x00463AC0 PC1.1 0x0045D8B0 PC1.0 0x0045D850 XB1.0 ?.
bool TESSaveLoadGame::UnloadForm(TESForm* apForm)
{
    if (pDataHandler->GetClearingData())
        return false;
    if (GetLoading() || !ALLOW_CHANGES_FLAG || apForm == (TESForm*)pPlayer)
        return false;
    ChangeData* pchange = m_pChanges->GetChanges(apForm);
    if (!pchange)
        return false;
    if (dynamic_cast<MagicProjectile*>(apForm))
    {
        m_pChanges->RemoveChanges(apForm->GetFormID(), true);
        return false;
    }
    ResetVersions();
    m_cCurrentVersion = SAVE_GAME_VERSION;
    if (pchange->GetBuffer())
        Warning("Form %08X is unloading, but it already has a buffer.", apForm->GetFormID());
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.0/1.1 have no save-game lock
    TESSaveLoadGame::SaveGameCriticalSection.Enter("TESSaveLoadGame::UnloadForm");
#endif
    UInt32 iflags = CheckNewReference(apForm, pchange->GetFlags());
    BufferHeader bufferHeader;
    bufferHeader.cFormType = apForm->GetFormType();
    bufferHeader.cVersion = GetCurrentVersion();
    SaveFormHeader saveFormHeader(bufferHeader, apForm->GetFormID(), iflags);
    SetCurrentlySavingFormHeader(&saveFormHeader);
    UInt16 isize = apForm->GetSaveSize(iflags);
    isize += GetInitialDataSaveSize(apForm, iflags);
    bufferHeader.iSize = isize;
    if (iflags & 0x80000002)
    {
        TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(apForm);
        if (pref)
        {
            TESObjectCELL* pParentCell = pref->GetParentCell();
            if (pParentCell && pParentCell->GetInterior())
            {
                m_pInteriorCellMap->AddReference(pParentCell->GetFormID(), pref->GetFormID());
            }
            else
            {
                UInt32 uiFormID = pref->GetFormID();
                UInt32 uiWorldID = pref->GetWorldSpace()->GetFormID();
                m_pExteriorCellMap->AddReference(uiWorldID, uiFormID, pref->GetLocationOnReference());
            }
            if (iflags & 0x80000000)
                m_MovedReferencesList.AddHead(pref->GetFormID());
        }
        TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(apForm);
        if (pcell && (iflags & 4))
        {
            UInt32 uiCellID = pcell->GetFormID();
            UInt32 uiWorldID = pcell->GetWorldSpace()->GetFormID();
            SInt32 iY = pcell->GetDataY();
            m_pCreatedExteriorCells->AddCell(uiWorldID, uiCellID, pcell->GetDataX(), iY);
        }
    }
    UInt8* pBuffer = (UInt8*)CreateBuffer(isize + 4);
    pSaveLoadGame->SaveGameData(&bufferHeader, 4);
    SaveInitialData(apForm, iflags);
    apForm->SaveGame(iflags);
    if (pBuffer + 4 + isize != m_pBuffer)
        MessageHandler::pHandler->Assert("SaveGame() call did not properly fill buffer.");
    pchange->SetBuffer(pBuffer);
    pchange->SetFlags(iflags);
    SetCurrentlySavingFormHeader(0);
    m_pBuffer = 0;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.0/1.1 have no save-game lock
    TESSaveLoadGame::SaveGameCriticalSection.Leave();
#endif
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00464910 XB1.2.1 0x8217C688 PC1.2 0x00464940 PC1.1 0x0045E500 PC1.0 0x0045E4A0 XB1.0 ?.
bool TESSaveLoadGame::LoadCell(TESObjectCELL* apCell)
{
    if (!GetLoading())
        return false;
    bool bneedtoinit = LoadForm(apCell);
    if (apCell->GetInterior())
    {
        BSSimpleList<UInt32>*plist;
        if (m_pInteriorCellMap->GetAt(apCell->GetFormID(), plist))
        {
            BSSimpleList<UInt32>* pHead = plist;
            for (BSSimpleList<UInt32>* pNode = pHead; pNode; pNode = pNode->m_pkNext)
            {
                if (pNode->m_item)
                {
                    CreateChangedReference(pNode->m_item);
                    bneedtoinit = true;
                }
            }
            m_pInteriorCellMap->RemoveAt(apCell->GetFormID());
            pHead->RemoveAll();
            FormHeap_Free(pHead);
        }
    }
    else
    {
        BSSimpleList<ExteriorCellReferenceData*>* plist;
        if (m_pExteriorCellMap->GetAt(apCell->GetWorldSpace()->GetFormID(), plist))
        {
            BSSimpleList<ExteriorCellReferenceData*>* plastlist = 0;
            BSSimpleList<ExteriorCellReferenceData*>* pNode = plist;
            SInt32 icellX = apCell->GetDataX();
            SInt32 icellY = apCell->GetDataY();
            while (pNode)
            {
                // Moved reference: form ID and the cell coordinates it moved to.
                ExteriorCellReferenceData* pdata = pNode->m_item;
                if (!pdata || icellX != pdata->iCellX || icellY != pdata->iCellY)
                {
                    plastlist = pNode;
                    pNode = pNode->m_pkNext;
                }
                else
                {
                    CreateChangedReference(pdata->iFormID);
                    bneedtoinit = true;
                    if (plastlist)
                    {
                        plastlist->Remove(pdata);
                        pNode = plastlist->m_pkNext;
                        FormHeap_Free(pdata);
                    }
                    else
                    {
                        pNode->RemoveHead();
                        FormHeap_Free(pdata);
                    }
                }
            }
            if (plist->IsEmpty())
            {
                m_pExteriorCellMap->RemoveAt(apCell->GetWorldSpace()->GetFormID());
                FormHeap_Free(plist);
            }
        }
    }
    return bneedtoinit;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004603E0 XB1.2.1 0x8217CAC8 PC1.2 0x00460420 PC1.1 0x0045A6A0 PC1.0 0x0045A670 XB1.0 ?.
TESForm* TESSaveLoadGame::CreateReference(UInt32 aiFormID, CreatedReferenceData* apCreatedData)
{
    CreatedReferenceData* pData = apCreatedData;
    TESForm* pform = TESForm::GetFormByNumericID(aiFormID);
    TESBoundObject* pbound = 0;
    if (pData->eType != CREATED_REFERENCE_MAGICPROJECTILE)
    {
        pbound = dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(pData->iBoundID));
        if (!pbound)
        {
            Warning("Bound object %08X no longer exists.  Reference %08X will not be created.", pData->iBoundID, aiFormID);
            return 0;
        }
    }
    if (pform)
    {
        TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(pform);
        if (pref && (!pData->eType || pData->eType == CREATED_REFERENCE_PERSISTENT) && pref->GetObjectReference() == (TESForm*)pbound)
        {
            pform->iFormFlags |= 0x200000;
            return pform;
        }
        DeleteForm(pform);
        pform = 0;
    }
    if (!pData->eType || pData->eType == CREATED_REFERENCE_PERSISTENT)
    {
        switch (((TESForm*)pbound)->GetFormType())
        {
        case NPC__ID:
            pform = new Character();
            break;
        case CREA_ID:
            pform = new Creature();
            break;
        default:
            pform = new TESObjectREFR();
            break;
        }
        TESObjectREFR* pNewRef = dynamic_cast<TESObjectREFR*>(pform);
        pNewRef->SetObjectReference(pbound);
        pform->SetFormID(aiFormID, true);
    }
    else if (pData->eType == CREATED_REFERENCE_ARROWPROJECTILE)
    {
        pform = new ArrowProjectile();
        TESObjectREFR* pNewRef = dynamic_cast<TESObjectREFR*>(pform);
        pNewRef->SetObjectReference(pbound);
        pform->SetFormID(aiFormID, true);
    }
    else if (pData->eType == CREATED_REFERENCE_MAGICPROJECTILE)
    {
        TESForm* pNew = 0;
        switch (pData->iBoundID)
        {
        case 0:
            pNew = new MagicBallProjectile();
            break;
        case 3:
            pNew = new MagicFogProjectile();
            break;
        case 1:
            pNew = new MagicBoltProjectile();
            break;
        }
        pform = pNew;
        pform->SetFormID(aiFormID, true);
    }
    else
    {
        Warning("Invalid created reference type %i for form %08X with bound object %08X in location %08X",
            pData->eType, aiFormID, pData->iBoundID, pData->RefData.iLocationID);
    }
    if (pform)
        pform->iFormFlags |= 0x200000;
    return pform;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00463EC0 XB1.2.1 0x8217D228 PC1.2 0x00463EF0 PC1.1 0x0045DCA0 PC1.0 0x0045DC40 XB1.0 ?.
TESPackage* TESSaveLoadGame::CreatePackage(UInt32 aiFormID, Actor* powner, UInt8 cPackType)
{
    ClearFormID(aiFormID);
    TESPackage* ppack;
    switch (cPackType)
    {
    case 0xC:
        ppack = (TESPackage*)new CombatController(powner, 0, 0, false);
        break;
    case 0xF:
        ppack = new AlarmPackage();
        break;
    case 0x10:
        ppack = new FleePackage(0, 0, 0);
        break;
    case 0x12:
        ppack = new DialoguePackage();
        break;
    case 0x11:
        ppack = new TrespassPackage();
        break;
    default:
        ppack = new TESPackage();
        break;
    }
    ppack->SetFormID(aiFormID, true);
    return ppack;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045D5F0 XB1.2.1 0x821866A0 PC1.2 0x0045D600 PC1.1 0x00455370 PC1.0 0x00455450 XB1.0 ?.
NiTexture* TESSaveLoadGame::ReadSaveGameData(BSFile* apFile, UInt32 aiSize, UInt32* apSaveGameNumber, char* apPlayerName,
    UInt16* apLevel, char* apLocationName, float* apGameDate, _SYSTEMTIME* apFileDate,
    UInt32* apTotalPlayingTime, SInt32* apScreenShotHeight)
{
    UInt8* ptempBuffer = (UInt8*)CreateBuffer(aiSize);
    ReadFile(apFile, ptempBuffer, aiSize);

    UInt8 ucVersion = pSaveLoadGame->m_cCurrentVersion;
    if (ucVersion >= 0x38)
    {
        UInt32 isavegameNumber;
        LoadGameData(&isavegameNumber, 4);
        if (apSaveGameNumber)
            *apSaveGameNumber = isavegameNumber;
    }
    if (pSaveLoadGame->m_cCurrentVersion < 0x38 && apSaveGameNumber)
        *apSaveGameNumber = 0;

    UInt8 clength;
    LoadGameData(&clength, 1);
    if (apPlayerName)
        LoadGameData(apPlayerName, clength);
    else
        AdvanceBuffer(clength);

    UInt16 ilevel = 0;
    if (pSaveLoadGame->m_cCurrentVersion >= 0x34)
    {
        LoadGameData(&ilevel, 2);
    }
    if (apLevel)
        *apLevel = (UInt16)ilevel;

    LoadGameData(&clength, 1);
    if (apLocationName)
    {
        if (clength)
        {
            LoadGameData(apLocationName, clength);
        }
        else
        {
            strcpy(apLocationName, sMenuDisplayUnknownLocationString.uValue.str);
        }
    }
    else if (clength)
    {
        AdvanceBuffer(clength);
    }

    float fgameDate;
    LoadGameData(&fgameDate, 4);
    if (apGameDate)
        *apGameDate = fgameDate;

    UInt32 itotalPlayingTime = 0;
    if (pSaveLoadGame->m_cCurrentVersion >= 0x1D)
    {
        LoadGameData(&itotalPlayingTime, 4);
    }
    if (apTotalPlayingTime)
        *apTotalPlayingTime = itotalPlayingTime;

    _SYSTEMTIME localTime;
    memset(&localTime, 0, sizeof(localTime));
    if (pSaveLoadGame->m_cCurrentVersion >= 0x38)
    {
        LoadGameData(&localTime, sizeof(localTime));
    }
    if (pSaveLoadGame->m_cCurrentVersion < 0x38)
        localTime = apFile->GetLastSaveTime();
    if (apFileDate)
        *apFileDate = localTime;

    UInt32 iscreenshotSize;
    LoadGameData(&iscreenshotSize, 4);
    NiTexture* ptexture = 0;
    if (iscreenshotSize)
    {
        if (apScreenShotHeight)
        {
            SInt32 iwidth;
            LoadGameData(&iwidth, 4);
            SInt32 iheight;
            LoadGameData(&iheight, 4);
            *apScreenShotHeight = iheight;
            if (pSaveLoadGame->m_cCurrentVersion < 0x2E)
                AdvanceBuffer(0x24);
            NiPixelFormat pixelFormat(NiPixelFormat::RGB24);
            NiPixelData* ppixelData = new NiPixelData(iwidth, iwidth, pixelFormat, 1, 1);
            UInt32 uiSize = iheight * iwidth * 3;
            LoadGameData(ppixelData->GetPixels(), uiSize);
            NiTexture::FormatPrefs prefs;
            prefs.m_ePixelLayout = NiTexture::FormatPrefs::TRUE_COLOR_32;
            prefs.m_eMipMapped = NiTexture::FormatPrefs::NO;
            prefs.m_eAlphaFmt = NiTexture::FormatPrefs::NONE;
            ptexture = NiSourceTexture::Create(ppixelData, prefs);
            ptexture->IncRefCount();
        }
        else
        {
            AdvanceBuffer(iscreenshotSize);
        }
    }
    DestroyBuffer(ptempBuffer);
    return ptexture;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0045DBC0 XB1.2.1 0x82187330 PC1.2 0x0045DBD0 PC1.1 0x004556B0 PC1.0 0x00455790 XB1.0 ?.
UInt32 TESSaveLoadGame::LoadHeader(BSFile* apFile, bool abFullLoad)
{
    char pheaderString[260];
    char pmessage[520];
    UInt32 isize;
    m_iFileStartPosition = 0;
    if (!apFile->NiBinaryStream::Read(pheaderString, 12))
        return 0;
    if (pheaderString[0])
    {
        if (!strncmp(pheaderString, "CON ", 4))
        {
            // Console saves carry a 0xD000 byte container entry.
            apFile->Seek(0xD000, NiFile::ms_iSeekSet);
            this->m_iFileStartPosition = 0xD000;
            LoadBuffer(apFile, pheaderString, 12);
        }
        if (strncmp(pheaderString, "TES4SAVEGAME", 12))
            return 0;
    }
    else
    {
        apFile->Seek(0, NiFile::ms_iSeekSet);
    }
    LoadBuffer(apFile, &m_cMajorVersion, 1);
    LoadBuffer(apFile, &m_cMinorVersion, 1);
    m_cCurrentVersion = m_cMinorVersion;
    if (pSaveLoadGame->m_cCurrentVersion >= 0x52)
    {
        if (abFullLoad)
        {
#ifdef XENON
            ReadFileEndian(apFile, &m_OriginalSaveTime, 0x10, 2);
#else
            LoadBuffer(apFile, &m_OriginalSaveTime, 0x10);
#endif
#ifdef XENON
            ReadFileEndian(apFile, &m_iOriginalSaveVersion, 4, 4);
#else
            LoadBuffer(apFile, &m_iOriginalSaveVersion, 4);
#endif
        }
        else
        {
            apFile->Seek(0x14, NiFile::ms_iSeekCur);
        }
    }
    if (pSaveLoadGame->m_cCurrentVersion < 0x52 && abFullLoad)
    {
        memset(&m_OriginalSaveTime, 0xFF, sizeof(m_OriginalSaveTime));
        m_iOriginalSaveVersion = 0xFFFFFFFF;
    }
#ifdef XENON
    ReadFileEndian(apFile, &isize, 4, 4);
#else
    LoadBuffer(apFile, &isize, 4);
#endif
    UInt8 ucMajor = m_cMajorVersion;
    if (ucMajor || (abFullLoad && m_cMinorVersion != SAVE_GAME_VERSION && m_cMinorVersion < 0x13))
    {
        sprintf(pmessage, "Save game version is %i.%02i and current version is %i.%02i, so errors may occur.  Continue trying to load?",
            ucMajor, m_cMinorVersion, 0, SAVE_GAME_VERSION);
        pSaveLoadGame->SetBusy(true);
        UInt8 iresult = Interface::CreateModalMessageMenu(pmessage, 1, sYes.uValue.str, sNo.uValue.str, 0);
        pSaveLoadGame->SetBusy(false);
        if (iresult == 2)
            return 0xFFFFFFFF;
    }
    return isize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0045E220 XB1.2.1 0x82188780 PC1.2 0x0045E230 PC1.1 0x00455B60 PC1.0 0x00455C40 XB1.0 ?.
void TESSaveLoadGame::SaveNumericIDArrays(BSFile* apFile)
{
    char ptemp[260];
    UInt32 isize = m_pNumericIDArray->m_uiSize;
#ifdef XENON
    WriteFileEndian(apFile, &isize, 4, 4);
#else
    WriteFile(apFile, &isize, 4);
#endif
    for (UInt32 i = 0; i < isize; i++)
    {
        UInt32 iformID = m_pNumericIDArray->m_pBase[i];
#ifdef XENON
        WriteFileEndian(apFile, &iformID, 4, 4);
#else
        WriteFile(apFile, &iformID, 4);
#endif
    }
    UInt32 isize2 = m_pWorldSpaceIDArray->m_uiSize;
#ifdef XENON
    WriteFileEndian(apFile, &isize2, 4, 4);
#else
    WriteFile(apFile, &isize2, 4);
#endif
    for (UInt32 i = 0; i < isize2; i++)
    {
        UInt32 iformID = this->m_pWorldSpaceIDArray->m_pBase[i];
#ifdef XENON
        WriteFileEndian(apFile, &iformID, 4, 4);
#else
        WriteFile(apFile, &iformID, 4);
#endif
    }
    if (m_pSaveLoadStats)
    {
        sprintf(ptemp, "Numeric ID Array(%i)", isize);
        m_pSaveLoadStats->AddExtraStat(isize * 4 + 4, ptemp);
        sprintf(ptemp, "WorldSpace ID Array(%i)", isize2);
        m_pSaveLoadStats->AddExtraStat(isize2 * 4 + 4, ptemp);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0045E3D0 XB1.2.1 0x821888D0 PC1.2 0x0045E3E0 PC1.1 0x00459460 PC1.0 0x00459430 XB1.0 ?.
void TESSaveLoadGame::LoadNumericIDArrays(BSFile* apFile)
{
    char ptemp[260];
    UInt32 isize;
    UInt32 isize2;
    m_pNumericIDArray->RemoveAll();
    m_pWorldSpaceIDArray->RemoveAll();
#ifdef XENON
    ReadFileEndian(apFile, &isize, 4, 4);
#else
    ReadFile(apFile, &isize, 4);
#endif
    for (UInt32 i = 0; i < isize; i++)
    {
        UInt32 iformID;
#ifdef XENON
        ReadFileEndian(apFile, &iformID, 4, 4);
#else
        ReadFile(apFile, &iformID, 4);
#endif
        iformID = ConvertNumericID(iformID);
        m_pNumericIDArray->SetAtGrow(i, iformID);
    }
#ifdef XENON
    ReadFileEndian(apFile, &isize2, 4, 4);
#else
    ReadFile(apFile, &isize2, 4);
#endif
    for (UInt32 i = 0; i < isize2; i++)
    {
        UInt32 iformID;
#ifdef XENON
        ReadFileEndian(apFile, &iformID, 4, 4);
#else
        ReadFile(apFile, &iformID, 4);
#endif
        iformID = ConvertNumericID(iformID);
        this->m_pWorldSpaceIDArray->SetAtGrow(i, iformID);
    }
    if (m_pSaveLoadStats)
    {
        sprintf(ptemp, "Numeric ID Array(%i)", isize);
        m_pSaveLoadStats->AddExtraStat(isize * 4 + 4, ptemp);
        sprintf(ptemp, "WorldSpace ID Array(%i)", isize2);
        m_pSaveLoadStats->AddExtraStat(isize2 * 4 + 4, ptemp);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00462080 XB1.2.1 0x8218B8C8 PC1.2 0x004620C0 PC1.1 0x0045BDF0 PC1.0 0x0045BD90 XB1.0 ?.
void TESSaveLoadGame::CleanupMaps()
{
    if (m_pInteriorCellMap)
        delete m_pInteriorCellMap;
    m_pInteriorCellMap = new InteriorCellNewReferencesMap();
    if (m_pExteriorCellMap)
        delete m_pExteriorCellMap;
    m_pExteriorCellMap = new ExteriorCellNewReferencesMap();
    if (m_pCreatedExteriorCells)
        delete m_pCreatedExteriorCells;
    m_pCreatedExteriorCells = new ExteriorCellNewReferencesMap();
    m_MovedReferencesList.RemoveAll();
    DeleteCreatedBaseObjects();
    m_pNumericIDArray->RemoveAll();
    UInt32 uiZero = 0;
    m_pNumericIDArray->SetAtGrow(0, uiZero);
    m_pWorldSpaceIDArray->RemoveAll();
    uiZero = 0;
    m_pWorldSpaceIDArray->SetAtGrow(0, uiZero);
}

void (SendInitFlowMessage)(const char* format, ...);
void (SendProgramFlowMessage)(const char* fmt, ...);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00464440 XB1.2.1 0x82176F18 PC1.2 0x00464470 PC1.1 0x0045E040 PC1.0 0x0045DFE0 XB1.0 ?.
void TESSaveLoadGame::RevertCurrentChanges(bool abLoadingSaveGame)
{
    UInt8 bReload = appMain->GameReload();
    if (bReload)
    {
        pDataHandler->SetSaveLoad(true);
        CleanupCurrentGameState();
        RevertGlobalData();
        ((ChangesMap*)m_pChanges)->RemoveAllChanges();
        CleanupMaps();
        PerformDeferredDeletions();
        InterfaceManager::Instance(false, true)->ReturnPlayerModel();
        AStarWorld::Release();
        AStarWorld::Initialize();
        tes->FreeWater();
        tes->InitializeWater();
        pDataHandler->ClearData();
        EffectSettingCollection::Instance.Reset();
        MapMenu::Destroy();
        HUDMainMenu::DeleteActiveEffectHUDIcons();
        LoadingMenu::RebuildLoadScreenList(0);
#ifdef XENON
        XGamerProfile::Instance()->Unk_82123A58(true);
        XGamerProfile::Instance()->Unk_82123150(false);
        pDataHandler->BuildFileList("D:\\Data\\");
        pDataHandler->Unk_8216F2C0();
#else
        pDataHandler->BuildFileList("Data\\");
#endif
        pPlayer = new PlayerCharacter();
        pPlayer->SetFormID(0x14, true);
        bool bLoading = GetLoading();
        UInt32 mainThreadID = appMain->GetThread();
        if (GetCurrentThreadId() == mainThreadID)
            m_iSaveLoadStates &= 0xFFFFFFFE;
        else
            m_iSaveLoadStates &= 0xFFFBFFFF;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: single flag
        pDataHandler->CompileFiles(false);
#else
        pDataHandler->CompileFiles(false, false);
#endif
        SetLoading(bLoading);
        LoadingMenu::RebuildLoadScreenList(0);
        TESObjectCELL* pParentCell = pPlayer->GetParentCell();
        pPlayer->TESObjectREFR::SetParentCell(0);
        pDataHandler->FixAllScriptIDs();
        pPlayer->TESObjectREFR::SetParentCell(pParentCell);
        tes->SetWorldSpace((TESWorldSpace*)pDataHandler->GetWorldSpaceList()->m_item);
        SendInitFlowMessage("Initializing LOD land...");
        for (BSSimpleList<TESWorldSpace*>* pworldSpaces = pDataHandler->GetWorldSpaceList(); pworldSpaces && !pworldSpaces->IsEmpty(); pworldSpaces = pworldSpaces->m_pkNext)
        {
            if (!pworldSpaces->m_item->GetParent() && pworldSpaces->m_item->GetTerrainLODManager())
            {
                SendProgramFlowMessage("Initializing LOD land for worldspace '%s'", pworldSpaces->m_item->GetFormEditorID());
                pworldSpaces->m_item->GetTerrainLODManager()->InitLODLand();
            }
        }
    }
    else
    {
        if (!m_pNewChanges)
            m_pNewChanges = (ChangesMap*)new ChangesMap();
        if (!abLoadingSaveGame)
            ReconstructAllObjects();
        m_iSaveLoadStates |= 0x40;
        if (!abLoadingSaveGame)
            RevertGlobalData();
        float fLoadAmount = 25.0f;
        void* it = m_pChanges->GetFirstPos();
        while (it)
        {
            if (appMain->GameReset())
            {
                fLoadAmount = fLoadAmount + 0.01f;
                Interface::LoadingPercent(Interface::eLoadingCellModels, fLoadAmount);
            }
            ChangeData* pchange = 0;
            UInt32 iformID = 0;
            m_pChanges->GetNext(it, iformID, pchange);
            UInt32 formID = iformID;
            TESForm* pform = TESForm::GetFormByNumericID(formID);
            if (pform == (TESForm*)pPlayer)
                continue;
            if (pform)
            {
                RevertForm(pform, pchange);
                continue;
            }
            if (!(pchange->GetFlags() & 0x80000000))
                continue;
            UInt8* pbuffer = (UInt8*)pchange->GetBuffer();
            if (!pbuffer)
                continue;
            pbuffer += 4;
            MovedReferenceData movedData = *(MovedReferenceData*)pbuffer;
#ifdef XENON
            movedData.Endian();
#endif
            movedData.iOriginalLocationID = GetNumericIDFromArray(movedData.iOriginalLocationID);
            movedData.RefData.iLocationID = GetNumericIDFromArray(movedData.RefData.iLocationID);
            TESForm* plocation = TESForm::GetFormByNumericID(movedData.iOriginalLocationID);
            TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(plocation);
            TESWorldSpace* pworld = dynamic_cast<TESWorldSpace*>(plocation);
            if (pworld)
            {
                SInt32 icellX = FastFloatToInt(movedData.OriginalLoc.x);
                SInt32 icellY = FastFloatToInt(movedData.OriginalLoc.y);
                pcell = pworld->GetCellFromCellCoord(icellX >> 12, icellY >> 12);
            }
            if (pcell && tes->IsCellLoaded(pcell, false))
                pcell->AddReference((TESObjectREFR*)CreateReferenceFromFile(formID, &movedData));
        }
        ((ChangesMap*)m_pChanges)->RemoveAllChanges();
        if (m_pChanges)
            delete (ChangesMap*)m_pChanges;
        m_pChanges = m_pNewChanges;
        m_pNewChanges = 0;
        m_iSaveLoadStates &= 0xFFFFFFBF;
        if (!abLoadingSaveGame)
            m_bReconstructedAllObjects = false;
    }
}

// GLOBAL PC1.2.1 0x00B33B00 XB1.2.1 0x82AF1278 PC1.2 0x00B33B00 PC1.1 0x00AED900 PC1.0 0x00AD7800 XB1.0 ?. Name src: OR PDB
TESSaveLoadGame* pSaveLoadGame;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00460710 XB1.2.1 0x8217D768 PC1.2 0x00460750 PC1.1 0x0045A9D0 PC1.0 0x0045A9A0 XB1.0 ?.
void TESSaveLoadGame::SaveInitialData(TESForm* apForm, UInt32 aiFlags)
{
    TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(apForm);
    if (!pref)
    {
        TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(apForm);
        if (!pcell)
            return;
        if (aiFlags & 0x4000000)
        {
            ExteriorCellDataChar cellData;
            cellData.usWorld = AddWorldSpaceIDToArray(pcell->GetWorldSpace()->GetFormID());
            cellData.cX = pcell->GetDataX();
            cellData.cY = pcell->GetDataY();
            pSaveLoadGame->SaveGameData(&cellData, 4);
            return;
        }
        if (!(aiFlags & 0x2000000))
            return;
        ExteriorCellDataShort cellData;
        cellData.usWorld = AddWorldSpaceIDToArray(pcell->GetWorldSpace()->GetFormID());
        cellData.usX = pcell->GetDataX();
        cellData.usY = pcell->GetDataY();
        pSaveLoadGame->SaveGameData(&cellData, 6);
        return;
    }

    ReferenceData refData;
    TESObjectCELL* pParentCell = pref->GetParentCell();
    if (pParentCell)
    {
        TESWorldSpace* pParentWorld = pParentCell->GetWorldSpace();
        if (pParentWorld)
            refData.iLocationID = AddNumericIDToArray(pParentWorld->GetFormID());
        else
            refData.iLocationID = AddNumericIDToArray(pParentCell->GetFormID());
    }
    else
    {
        if (!pref->GetRefPersists())
            Warning("Error saving reference %08X: Non-persistent reference has no parent cell", pref->GetFormID());
        if (pref->GetRefPersists() && !pref->GetExtra()->GetPersistentCell())
            Warning("Error saving reference %08X:Persistent reference has no parent cell and no persistent cell extra data", pref->GetFormID());
        MobileObject* pmob = dynamic_cast<MobileObject*>(pref);
        BaseProcess* pProcess;
        if (pmob && (pProcess = pmob->GetCurrentAIProcess()) != 0)
        {
            if (!pProcess->GetProcessLevel())
                Warning("Error saving actor %08X: Actor has a high process but no parent cell", pref->GetFormID());
            else if (pmob->GetCurrentAIProcess()->GetProcessLevel() == PROCESS_TYPE_MIDDLE_HIGH)
                Warning("Error saving actor %08X: Actor has a middle high process but no parent cell", pref->GetFormID());
        }
    }
    refData.Loc = pref->GetData()->Location;
    refData.Angle = pref->GetData()->Angle;

    if (aiFlags & 2)
    {
        CreatedReferenceData createdData;
        if (pref->GetObjectReference())
            createdData.iBoundID = AddNumericIDToArray(pref->GetObjectReference()->GetFormID());
        createdData.RefData = refData;
        ArrowProjectile* parrowProjectile = dynamic_cast<ArrowProjectile*>(pref);
        MagicProjectile* pmagicProjectile = dynamic_cast<MagicProjectile*>(pref);
        if (pref->GetRefPersists())
        {
            createdData.eType = CREATED_REFERENCE_PERSISTENT;
            if (!createdData.RefData.iLocationID)
                createdData.RefData.iLocationID = AddNumericIDToArray(pref->GetExtra()->GetPersistentCell()->GetWorldSpace()->GetFormID());
        }
        else if (parrowProjectile)
        {
            createdData.eType = CREATED_REFERENCE_ARROWPROJECTILE;
        }
        else if (pmagicProjectile)
        {
            createdData.eType = CREATED_REFERENCE_MAGICPROJECTILE;
            createdData.iBoundID = AddNumericIDToArray(pmagicProjectile->GetDominantEffect()->GetEffectSetting()->GetProjectileType());
        }
#ifdef XENON
        createdData.Endian();
#endif
        pSaveLoadGame->SaveGameData(&createdData, 0x24);
#ifdef XENON
        createdData.Endian();
#endif
        return;
    }
    if (aiFlags & 0xC)
    {
        if (aiFlags & 0x80000000)
        {
            MovedReferenceData movedData;
            TESObjectCELL* pInterior = 0;
            TESWorldSpace* pworld = 0;
            if (pref->IsActor())
            {
                Actor* pActor = (Actor*)pref;
                pInterior = pActor->GetEditorLocationInteriorCell();
                pworld = pActor->GetEditorLocationWorld();
            }
            if (!pworld && !pInterior)
            {
                if (dynamic_cast<Actor*>(pref))
                    Warning("Actor does not have an editor location.  This should never happen.");
                movedData.OriginalLoc = pref->GetStartingLocation();
                movedData.iOriginalLocationID = 0;
                if (pref->GetParentCell())
                {
                    if (pref->GetParentCell()->GetInterior())
                        movedData.iOriginalLocationID = AddNumericIDToArray(pref->GetParentCell()->GetFormID());
                    else if (pref->GetParentCell()->GetWorldSpace())
                        movedData.iOriginalLocationID = AddNumericIDToArray(pref->GetParentCell()->GetWorldSpace()->GetFormID());
                }
            }
            else
            {
                movedData.OriginalLoc = pref->GetStartingLocation();
                if (pworld)
                    movedData.iOriginalLocationID = AddNumericIDToArray(pworld->GetFormID());
                else if (pInterior)
                    movedData.iOriginalLocationID = AddNumericIDToArray(pInterior->GetFormID());
            }
            movedData.RefData = refData;
#ifdef XENON
            movedData.Endian();
#endif
            pSaveLoadGame->SaveGameData(&movedData, 0x2C);
#ifdef XENON
            movedData.Endian();
#endif
        }
        else
        {
#ifdef XENON
            refData.Endian();
#endif
            pSaveLoadGame->SaveGameData(&refData, 0x1C);
#ifdef XENON
            refData.Endian();
#endif
        }
        return;
    }
    if (!(aiFlags & 0x800000))
        return;
    TESObjectCELL* pcell = pref->GetParentCell();
    TESWorldSpace* pParentWorld = pref->GetWorldSpace();
    UInt32 uiLocationID;
    if (pParentWorld)
        uiLocationID = AddNumericIDToArray(pParentWorld->GetFormID());
    else if (pcell)
        uiLocationID = AddNumericIDToArray(pcell->GetFormID());
    else
        Warning("Reference %s ( %08X ) in an oblivion plane has no worldspace or parent cell.", pref->GetFormEditorID(), pref->GetFormID());
    pSaveLoadGame->SaveGameData(&uiLocationID, 4);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00460BC0 XB1.2.1 0x8217DF50 PC1.2 0x00460C00 PC1.1 0x00458370 PC1.0 0x00458340 XB1.0 ?.
void TESSaveLoadGame::LoadInitialData(TESForm* apForm, UInt32 aiFlags)
{
    TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(apForm);
    if (!pref)
    {
        if (!dynamic_cast<TESObjectCELL*>(apForm))
            return;
        if (pSaveLoadGame->m_cCurrentVersion >= 0x5B)
        {
            if (aiFlags & 0x4000000)
                m_pBuffer = (UInt8*)m_pBuffer + 4;
            else if (aiFlags & 0x2000000)
                m_pBuffer = (UInt8*)m_pBuffer + 6;
        }
        if (pSaveLoadGame->m_cCurrentVersion < 0x5B)
        {
            if ((aiFlags & 2) && (aiFlags & 4))
                m_pBuffer = (UInt8*)m_pBuffer + 0xC;
            else
                m_pBuffer = (UInt8*)m_pBuffer + 2;
        }
        return;
    }

    if (aiFlags & 2)
    {
        CreatedReferenceData createdData;
        pSaveLoadGame->LoadGameData(&createdData, 0x24);
#ifdef XENON
        createdData.Endian();
#endif
        createdData.iBoundID = GetNumericIDFromArray(createdData.iBoundID);
        createdData.RefData.iLocationID = GetNumericIDFromArray(createdData.RefData.iLocationID);
        TESForm* plocation = TESForm::GetFormByNumericID(createdData.RefData.iLocationID);
        TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(plocation);
        TESWorldSpace* pworld = dynamic_cast<TESWorldSpace*>(plocation);
        if (createdData.eType != CREATED_REFERENCE_MAGICPROJECTILE)
        {
            TESBoundObject* pbound = dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(createdData.iBoundID));
            pDataHandler->CreateReferenceAtLocation(pbound, createdData.RefData.Loc,
                createdData.RefData.Angle, pcell, pworld, pref);
            SafetyCheckReferencePositionAndAngle(pref);
            return;
        }
        if (pworld)
        {
            SInt32 icellX = FastFloatToInt(createdData.RefData.Loc.x);
            SInt32 icellY = FastFloatToInt(createdData.RefData.Loc.y);
            pcell = pworld->GetCellFromCellCoord(icellX >> 12, icellY >> 12);
        }
        if (pcell)
            pref->SetParentCell(pcell);
        pref->SetLocationOnReference(createdData.RefData.Loc);
        pref->SetAngleOnReference(createdData.RefData.Angle);
        SafetyCheckReferencePositionAndAngle(pref);
        return;
    }
    if (aiFlags & 0xC)
    {

        ReferenceData refData;
        if (aiFlags & 0x80000000)
        {
            MovedReferenceData movedData;
            pSaveLoadGame->LoadGameData(&movedData, 0x2C);
#ifdef XENON
            movedData.Endian();
#endif
            GetNumericIDFromArray(movedData.iOriginalLocationID);
            movedData.RefData.iLocationID = GetNumericIDFromArray(movedData.RefData.iLocationID);
            refData = movedData.RefData;
        }
        else
        {
            pSaveLoadGame->LoadGameData(&refData, 0x1C);
#ifdef XENON
            refData.Endian();
#endif
            refData.iLocationID = GetNumericIDFromArray(refData.iLocationID);
        }
        pref->SetAngleOnReference(refData.Angle);
        if (pref == (TESObjectREFR*)pPlayer)
            return;
        pref->SetLocationOnReference(refData.Loc);
        SafetyCheckReferencePositionAndAngle(pref);
        TESForm* plocation = TESForm::GetFormByNumericID(refData.iLocationID);
        TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(plocation);
        TESWorldSpace* pworld = dynamic_cast<TESWorldSpace*>(plocation);
        if (pcell)
        {
            if (pcell != pref->GetParentCell())
                TESObjectREFR::MoveRefToNewSpace(pref, pcell, 0);
            return;
        }
        if (pworld)
        {
            SInt32 icellX = FastFloatToInt(refData.Loc.x);
            SInt32 icellY = FastFloatToInt(refData.Loc.y);
            TESObjectCELL* pTarget = pworld->GetCellFromCellCoord(icellX >> 12, icellY >> 12);
            if ((pref->GetParentCell() && pref->GetParentCell()->GetInterior()) || pref->GetParentCell() != pTarget)
            {
                TESObjectREFR::MoveRefToNewSpace(pref, 0, pworld);
                return;
            }
            if (!pTarget && !pref->GetRefPersists())
                Warning("Trying to load non-persistent ref into non-existent cell.");
        }
        else
        {
            if (!pref->GetRefPersists())
            {
                Warning("Trying to put non-persistent reference in non-existent cell.");
                return;
            }
            if (pref->GetParentCell())
                pref->GetParentCell()->RemoveReference(pref);
            pref->SetParentCell(0);
            pModelLoader->CancelReference(pref);
            pref->Set3D(0);
            return;
        }
    }
    else if (aiFlags & 0x800000)
        m_pBuffer = (UInt8*)m_pBuffer + 4;
}

// GLOBAL PC1.2.1 0x00B05BC4 XB1.2.1 ? PC1.2 0x00B05BC4 PC1.1 0x00AED910 PC1.0 0x00AD7810 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iSaveGameBackupCount;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESSaveLoadGame::DeleteSaveGame(const char* sFileName)
{
    if (FileFinder::pFinder && FileFinder::pFinder->Exist(sFileName, 0, 0, 0xFFFFFFFF))
        DeleteFileA(sFileName);
}

NiPixelData* TakeSaveGameScreenShot(UInt32* apHeight, UInt32* apWidth);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00464AB0 XB1.2.1 0x82187620 PC1.2 0x00464AE0 PC1.1 0x0045FC10 PC1.0 0x0045FBB0 XB1.0 ?.
void TESSaveLoadGame::SaveHeader(BSFile* apFile, const char* apFileName)
{
    ResetVersions();
    m_cCurrentVersion = SAVE_GAME_VERSION;
    WriteFile(apFile, (void*)"TES4SAVEGAME", 12);
    WriteFile(apFile, &m_cMajorVersion, 1);
    WriteFile(apFile, &m_cMinorVersion, 1);
    UInt32* puiCreatorVersion = &m_iOriginalSaveVersion;
    if (!*puiCreatorVersion)
    {
        GetSystemTime(&m_OriginalSaveTime);
        *puiCreatorVersion = m_cMinorVersion;
    }
#ifdef XENON
    WriteFileEndian(apFile, &m_OriginalSaveTime, 0x10, 2);
#else
    WriteFile(apFile, &m_OriginalSaveTime, 0x10);
#endif
#ifdef XENON
    WriteFileEndian(apFile, puiCreatorVersion, 4, 4);
#else
    WriteFile(apFile, puiCreatorVersion, 4);
#endif

    const char* pPlayerName = pPlayer->GetFullName();
    UInt8 cPlayerNameLength = strlen(pPlayerName) + 1;
    UInt16 ilevel = pPlayer->GetLevel();
    BSStringT<char> mapname;
    pPlayer->GetMapNameForLocation(mapname);
    const char* pLocationName = mapname.m_data;
    if (!pLocationName)
        pLocationName = pPlayer->GetParentCell()->GetFormEditorID();
    UInt8 cLocationNameLength = 0;
    if (pLocationName)
        cLocationNameLength = strlen(pLocationName) + 1;
    float fgameDate = (float)appCalendar.GetDaysPassed() + appCalendar.GetHour() / 24.0f;
    _SYSTEMTIME localTime;
    GetLocalTime(&localTime);
    UInt32 iscreenshotSize = 0;
    UInt32 uiShotWidth = 0x100;
    UInt32 uiShotHeight = 0x100;
    NiPixelData* pShot = 0;
    UInt32 uiPixelSize = 0;
    if (!GetSimulatedMode())
    {
        SetDeviceThreadMode(3);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: the IO manager replaced the background loaders.
        BackgroundTaskManager::Get()->SetPaused(false);
        BSFaceGenManager::GetInstance()->SetPaused(false);
        pShot = TakeSaveGameScreenShot(&uiShotWidth, &uiShotHeight);
        BSFaceGenManager::GetInstance()->SetPaused(true);
        BackgroundTaskManager::Get()->SetPaused(true);
#else
        pIOManager->Resume();
        pShot = TakeSaveGameScreenShot(&uiShotWidth, &uiShotHeight);
        pIOManager->Pause();
#endif
        SetDeviceThreadMode(2);
        if (pShot)
        {
            uiPixelSize = pShot->m_puiOffsetInBytes[1] - pShot->m_puiOffsetInBytes[0];
            iscreenshotSize = uiPixelSize + 8;
        }
    }
    else
    {
        float finverseAspectRatio = (float)Renderer::GetScreenHeight() / Renderer::GetScreenWidth();
        SInt32 iheight = (SInt32)(finverseAspectRatio * 256.0f);
        iscreenshotSize = iheight * 0x300 + 8;
    }
    UInt32 itotalPlayingTime = pPlayer->GetTotalPlayingTime();
    UInt32 isize = cPlayerNameLength + 0x24 + cLocationNameLength + iscreenshotSize;
#ifdef XENON
    WriteFileEndian(apFile, &isize, 4, 4);
#else
    WriteFile(apFile, &isize, 4);
#endif

    if (GetSimulatedMode() || (apFileName && (strstr(apFileName, "quicksave") || strstr(apFileName, "autosave"))))
    {
        UInt32 inextSaveNumber = 0;
#ifdef XENON
        WriteFileEndian(apFile, &inextSaveNumber, 4, 4);
#else
        WriteFile(apFile, &inextSaveNumber, 4);
#endif
    }
    else
    {
        if (!m_iNextSaveNumber)
            GetNextSaveNumber();
        UInt32 inextSaveNumber = this->m_iNextSaveNumber;
#ifdef XENON
        WriteFileEndian(apFile, &inextSaveNumber, 4, 4);
#else
        WriteFile(apFile, &inextSaveNumber, 4);
#endif
        (this->m_iNextSaveNumber)++;
    }
    WriteFile(apFile, &cPlayerNameLength, 1);
    WriteFile(apFile, (void*)pPlayerName, cPlayerNameLength);
#ifdef XENON
    WriteFileEndian(apFile, &ilevel, 2, 2);
#else
    WriteFile(apFile, &ilevel, 2);
#endif
    WriteFile(apFile, &cLocationNameLength, 1);
    if (pLocationName)
        WriteFile(apFile, (void*)pLocationName, cLocationNameLength);
#ifdef XENON
    WriteFileEndian(apFile, &fgameDate, 4, 4);
#else
    WriteFile(apFile, &fgameDate, 4);
#endif
#ifdef XENON
    WriteFileEndian(apFile, &itotalPlayingTime, 4, 4);
#else
    WriteFile(apFile, &itotalPlayingTime, 4);
#endif
#ifdef XENON
    WriteFileEndian(apFile, &localTime, 0x10, 2);
#else
    WriteFile(apFile, &localTime, 0x10);
#endif
#ifdef XENON
    WriteFileEndian(apFile, &iscreenshotSize, 4, 4);
#else
    WriteFile(apFile, &iscreenshotSize, 4);
#endif
    if (!GetSimulatedMode())
    {
        if (pShot)
        {
#ifdef XENON
            WriteFileEndian(apFile, &uiShotWidth, 4, 4);
#else
            WriteFile(apFile, &uiShotWidth, 4);
#endif
#ifdef XENON
            WriteFileEndian(apFile, &uiShotHeight, 4, 4);
#else
            WriteFile(apFile, &uiShotHeight, 4);
#endif
            WriteFile(apFile, pShot->m_pucPixels + pShot->m_puiOffsetInBytes[0], uiPixelSize);
            delete pShot;
        }
    }
    else
    {
        m_iSimulationFileSize += iscreenshotSize;
    }
    if (m_pSaveLoadStats)
        m_pSaveLoadStats->AddExtraStat(isize, "Save Game Header");
}

// GLOBAL PC1.2.1 0x00B05BB4 XB1.2.1 ? PC1.2 0x00B05BB4 PC1.1 0x00AED968 PC1.0 0x00AD7868 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> sSaveGameSafeCellID;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00446CB0 XB1.2.1 ? PC1.2 F0x00683580 PC1.1 F0x00423510 PC1.0 F0x00452C20 XB1.0 ?.
// FUNCTION PC1.2.1 0x0045FDA0 XB1.2.1 0x8217B290 PC1.2 0x0045FDE0 PC1.1 0x004579F0 PC1.0 0x00457AB0 XB1.0 ?.
void TESSaveLoadGame::InitForms(NiTLargeArray<FormAndFlags*>* apInitArray, FormAndFlags* apPlayerFlags, bool abForceLoadModels)
{
    if (!GetLoading())
        return;
    SetIniting(true);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    if (abForceLoadModels)
        pIOManager->eLoadingQueuedPriority = IO_TASK_PRIORITY_VERY_LOW;
#endif
    bool bOwnArray = true;
    if (!apInitArray)
    {
        apInitArray = m_pInitArray;
        bOwnArray = false;
    }
    if (apPlayerFlags)
        pPlayer->InitLoadGame(apPlayerFlags->iFlags, apPlayerFlags->iOldFlags);
    NiTSimpleList<Actor*> ActorsWithNoCellOrWorldspace;
    if (apInitArray)
    {
        UInt32 isize = apInitArray->m_uiSize;
        for (UInt32 i = 0; i < isize; i++)
        {
            FormAndFlags* ptemp = apInitArray->m_pBase[i];
            if (!ptemp || ptemp->pForm == (TESForm*)pPlayer)
                continue;
            UInt8 ucVersion = ptemp->cVersion;
            if (ucVersion < 0x13)
                Warning("Savegame loading error: Attempting to set the current version to %i.  The oldest compatible version is %i.  Errors may occur.", ucVersion, 0x13);
            m_cCurrentVersion = ucVersion;
            ptemp->pForm->InitLoadGame(ptemp->iFlags, ptemp->iOldFlags);
            if (bOwnArray)
            {
                Actor* pactor = dynamic_cast<Actor*>(ptemp->pForm);
                if (pactor && !pactor->GetParentCell() && !pactor->GetWorldSpace())
                    ActorsWithNoCellOrWorldspace.AddHead(pactor);
            }
            this->m_cCurrentVersion = m_cMinorVersion;
        }
    }
    if (bOwnArray)
    {
        NiTSimpleList<Actor*>* plist = &ActorsWithNoCellOrWorldspace;
        while (plist && !plist->IsEmpty())
        {
            Actor* pactor = plist->GetItem();
            pactor->InitPackageLocations();
            m_pChanges->AddChange(pactor, 4);
            if (!pactor->GetParentCell() && !pactor->GetWorldSpace())
            {
#if OBLIVION_VERSION < OBLIVION_1_1_425
                // 1.1 change: actors with no cell are moved to the safe cell.
                pactor->SetDisabled(true);
#else
                UInt32 isafeCellID = strtol(sSaveGameSafeCellID.uValue.str, 0, 16);
                TESObjectCELL* pSafeCell = dynamic_cast<TESObjectCELL*>(TESForm::GetFormByNumericID(isafeCellID));
                if (pSafeCell)
                {
                    NiPoint3 pos = NiPoint3::ZERO;
                    NiPoint3 rot = NiPoint3::ZERO;
                    pSafeCell->GetCOCPlacementInfo(pos, rot);
                    pactor->SetLocationOnReference(pos);
                    pactor->SetAngleOnReference(rot);
                    TESObjectREFR::MoveRefToNewSpace(pactor, pSafeCell, 0);
                }
                else
                {
                    pactor->SetDisabled(true);
                }
#endif
            }
            plist = plist->GetNext();
        }
        ActorsWithNoCellOrWorldspace.RemoveAll();
        g_processManager.InitLoadGame();
        SpectatorEventsRunning.InitLoadGame();
    }
    if (abForceLoadModels)
    {
        TESObjectCELL* pcell = tes->GetInterior();
        bhkWorld* pinteriorWorld = pcell ? pcell->GetBHKWorld() : 0;
        if (pinteriorWorld)
            pinteriorWorld->StartBatchingAdds();
        if (TESObjectCELL::ExteriorWorld())
            ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StartBatchingAdds();
        tes->QueueReferencesForAttachedCells();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: the player's model is queued instead of its biped parts.
        if (!pPlayer->Get3D(false))
        {
            BipedAnim* pBiped = pPlayer->GetBiped(false);
            if (!pBiped)
            {
                pBiped = ((TESNPC*)pPlayer->GetObjectReference())->CreateBipedAnim(pPlayer);
                ((TESNPC*)pPlayer->GetObjectReference())->InitParts(pPlayer, pBiped);
            }
            if (pBiped)
                pBiped->QueueBipedParts(9);
        }
        pModelLoader->LoadQueuedPriority(0xFF, false);
#else
        if (!pPlayer->Get3D(false))
            pModelLoader->QueueReference(pPlayer, IO_TASK_PRIORITY_CRITICAL);
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW);
        pIOManager->eLoadingQueuedPriority = IO_TASK_PRIORITY_VERY_LOW;
#endif
        if (pinteriorWorld)
            pinteriorWorld->StopBatchingAdds(false);
        if (TESObjectCELL::ExteriorWorld())
            ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StopBatchingAdds(false);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: exterior loads attach the land and update LOD terrain at ground height.
        TallGrassShaderProperty::bUseBackgroundLoading = false;
        TESTerrainLODManager::UpdateGrass(pPlayer->GetLocationOnReference(), NiPoint3::UNIT_Y, 1.0f);
        TallGrassShaderProperty::bUseBackgroundLoading = true;
#else
        if (!tes->GetInterior())
        {
            tes->GetGridCellA()->AttachAllLand3D();
            NiPoint3 playerLocation = pPlayer->GetLocationOnReference();
            NiPoint3 kgrassPos(playerLocation.x, playerLocation.y, 0.0f);
            tes->GetLandHeight(playerLocation, kgrassPos.z);
            TallGrassShaderProperty::bUseBackgroundLoading = false;
            TESTerrainLODManager::UpdateGrass(kgrassPos, NiPoint3::UNIT_Y, 1.0f);
            TESTerrainLODManager::UpdateLODTerrain(playerLocation, false);
            TallGrassShaderProperty::bUseBackgroundLoading = true;
        }
#endif
    }
    if (apPlayerFlags)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: the player's 3D is no longer loaded here.
        if (pPlayer->GetParentCell() && (!pPlayer->Get3D(true) || !pPlayer->Get3D(false)))
        {
            if (!(apPlayerFlags->iFlags & CHANGE_REFR_INVENTORY))
                SetIniting(false);
            pPlayer->Load3D();
            TESObjectCELL* pCell = pPlayer->GetParentCell();
            pPlayer->EnableTorchLight();
            pCell->RemoveReference(pPlayer);
            pCell->AddReference(pPlayer);
            SetIniting(true);
        }
#else
        if (pPlayer->GetParentCell())
            pPlayer->EnableTorchLight();
#endif
        pPlayer->FinishInitLoadGame(apPlayerFlags->iFlags, apPlayerFlags->iOldFlags);
    }
    if (apInitArray)
    {
        UInt32 isize = apInitArray->m_uiSize;
        for (UInt32 i = 0; i < isize; i++)
        {
            FormAndFlags* ptemp = apInitArray->m_pBase[i];
            if (!ptemp)
                continue;
            UInt8 ucVersion = ptemp->cVersion;
            if (ucVersion < 0x13)
                Warning("Savegame loading error: Attempting to set the current version to %i.  The oldest compatible version is %i.  Errors may occur.", ucVersion, 0x13);
            m_cCurrentVersion = ucVersion;
            ptemp->pForm->FinishInitLoadGame(ptemp->iFlags, ptemp->iOldFlags);
            m_cCurrentVersion = m_cMinorVersion;
            FormHeap_Free(ptemp);
        }
    }
    if (m_pInitArray)
    {
        m_pInitArray->RemoveAll();
        delete m_pInitArray;
        m_pInitArray = 0;
    }
    if (abForceLoadModels)
    {
        TESObjectCELL* pcell = tes->GetInterior();
        bhkWorld* pinteriorWorld = pcell ? pcell->GetBHKWorld() : 0;
        if (pinteriorWorld)
            pinteriorWorld->StartBatchingAdds();
        if (TESObjectCELL::ExteriorWorld())
            ((bhkWorld*)TESObjectCELL::ExteriorWorld())->StartBatchingAdds();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pModelLoader->LoadQueuedPriority(0xFF, false);
#else
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW);
#endif
        if (pinteriorWorld)
            pinteriorWorld->StopBatchingAdds(false);
        if (TESObjectCELL::ExteriorWorld())
            ((bhkWorld*)TESObjectCELL::spExteriorWorld)->StopBatchingAdds(false);
    }
    SetIniting(false);
}

#ifdef XENON
#define WRITE_SECTION_SIZE(apFile, apSize) WriteFileEndian(apFile, apSize, 2, 2)
#define READ_SECTION_SIZE(apFile, apSize) ReadFileEndian(apFile, apSize, 2, 2)
#else
#define WRITE_SECTION_SIZE(apFile, apSize) WriteFile(apFile, apSize, 2)
#define READ_SECTION_SIZE(apFile, apSize) LoadBuffer(apFile, apSize, 2)
#endif
// Writes one global save section: its size, then the data its saver writes into a buffer.
#define SAVE_GLOBAL_SECTION(apFile, GetSize, Save, acName) \
    { \
        isize = GetSize; \
        WRITE_SECTION_SIZE(apFile, &isize); \
        if (isize) \
        { \
            if (m_pSaveLoadStats) \
                m_pSaveLoadStats->AddExtraStat(isize, acName); \
            UInt8* pSection = (UInt8*)CreateBuffer(isize); \
            Save; \
            SaveBuffer(apFile, pSection, isize); \
            DestroyBuffer(pSection); \
        } \
    }

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00462280 XB1.2.1 0x821790D8 PC1.2 0x004622C0 PC1.1 0x0045C3B0 PC1.0 0x0045C350 XB1.0 ?.
void TESSaveLoadGame::SaveGlobalData(BSFile* apFile)
{
    UInt16 isize;
    UInt32 inextID = pDataHandler->GetNextFormID();
#ifdef XENON
    WriteFileEndian(apFile, &inextID, 4, 4);
#else
    WriteFile(apFile, &inextID, 4);
#endif
    UInt32 iworldspaceID = tes->GetWorldSpace()->GetFormID();
#ifdef XENON
    WriteFileEndian(apFile, &iworldspaceID, 4, 4);
#else
    WriteFile(apFile, &iworldspaceID, 4);
#endif
    SInt32 icurrentGridX = tes->GetCurrentGridX();
    SInt32 icurrentGridY = tes->GetCurrentGridY();
#ifdef XENON
    WriteFileEndian(apFile, &icurrentGridX, 4, 4);
#else
    WriteFile(apFile, &icurrentGridX, 4);
#endif
#ifdef XENON
    WriteFileEndian(apFile, &icurrentGridY, 4, 4);
#else
    WriteFile(apFile, &icurrentGridY, 4);
#endif
    TESWorldSpace* pworld = pPlayer->GetWorldSpace();
    TESObjectCELL* pcell = pPlayer->GetParentCell();
    if (!pworld && !pcell)
        Error("Player has no worldspace or parent cell, cannot save.");
    UInt32 ilocationID = 0;
    if (pworld)
        ilocationID = pworld->GetFormID();
    else if (pcell)
        ilocationID = pcell->GetFormID();
    NiPoint3 playerLocation = pPlayer->GetData()->Location;
#ifdef XENON
    WriteFileEndian(apFile, &ilocationID, 4, 4);
#else
    WriteFile(apFile, &ilocationID, 4);
#endif
#ifdef XENON
    WriteFileEndian(apFile, &playerLocation, 0xC, 4);
#else
    WriteFile(apFile, &playerLocation, 0xC);
#endif
    TESSaveLoadGame::SaveGlobals(apFile);
    SAVE_GLOBAL_SECTION(apFile, tes->GetSaveSize(), tes->SaveGame(), "TES Class")
    SAVE_GLOBAL_SECTION(apFile, g_processManager.GetSaveSize(), g_processManager.SaveGame(), "Process Lists Class")
    SAVE_GLOBAL_SECTION(apFile, SpectatorEventsRunning.GetSaveSize(), SpectatorEventsRunning.SaveGame(), "Spectator Events")
    SAVE_GLOBAL_SECTION(apFile, Sky::GetInstance()->GetSaveSize(), Sky::GetInstance()->SaveGame(), "Sky/Weather")
    SInt32 itargetCount = CombatController::GetPCTargetCount();
#ifdef XENON
    WriteFileEndian(apFile, &itargetCount, 4, 4);
#else
    WriteFile(apFile, &itargetCount, 4);
#endif
    SaveCreatedBaseObjects(apFile);
    SAVE_GLOBAL_SECTION(apFile, QuickKeysMenu::GetSaveSize(), QuickKeysMenu::SaveGame(), "Quick Keys")
    SAVE_GLOBAL_SECTION(apFile, HUDReticle::GetSaveSize(), HUDReticle::SaveGame(), "HUD Reticle")
    SAVE_GLOBAL_SECTION(apFile, Interface::GetSaveSize(), Interface::SaveGame(), "Interface")
    SAVE_GLOBAL_SECTION(apFile, TESRegion::GetSaveSize(), TESRegion::SaveGame(), "Regions")
}

// Number of cell test saves so far.
// GLOBAL PC1.2.1 0x00B33C00 XB1.2.1 ? PC1.2 0x00B33C00 PC1.1 0x00AEDA20 PC1.0 0x00AD7920 XB1.0 ?. Name src: inferred
SInt32 g_iTestAllCellsCount;

// Cell test step: mode 5 resolves the loaded cells and drops five items above
// the player, then every 50th call writes a "Test All Cells" save.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00466BE0 XB1.2.1 0x821895C8 PC1.2 0x00466A80 PC1.1 0x00460950 PC1.0 0x004608F0 XB1.0 ?.
void TESSaveLoadGame::TestAllCells(UInt32 aiControl)
{
    char pfileName[260];
    if (aiControl != 4)
    {
        if (aiControl != 5)
            return;
        UInt32 uiCount = tes->GetExteriorBufferSize();
        if (tes->GetInterior())
            uiCount = 1;
        for (UInt32 i = 0; i < uiCount; i++)
        {
            TESObjectCELL* pcell = tes->GetInterior();
            if (pcell || (pcell = tes->GetExteriorBufferCellByIndex(i)) != 0)
                pcell->SaveGameTest();
        }
        TESBoundObject* pobject = (TESBoundObject*)pRepairHammer;
        for (SInt32 icount = 5; icount; icount--)
        {
            NiPoint3* pRot = (NiPoint3*)&pPlayer->GetAngleOnReference();
            TESObjectREFR* pref = pDataHandler->CreateReferenceAtLocation(pobject, pPlayer->GetLocationOnReference(),
                *pRot, pPlayer->GetParentCell(), pPlayer->GetWorldSpace(), 0);
            NiPoint3 pos = pref->GetLocationOnReference();
            pos.z = pos.z + 1000.0f;
            pref->SetLocationOnReference(pos);
        }
    }
    if (g_iTestAllCellsCount % 50 == 0)
    {
        sprintf(pfileName, "Test All Cells %i.ess", g_iTestAllCellsCount);
        SaveGame(0, pfileName, true);
    }
    g_iTestAllCellsCount++;
}

extern SettingT<GameSettingCollection> sMenuDisplayLevelString;

// GLOBAL PC1.2.1 0x00B05564 XB1.2.1 ? PC1.2 0x00B05564 PC1.1 0x00AED7A4 PC1.0 0x00AD7724 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> sLocalSavePath;

// Converts the saves in XBoxSaves to PC saves.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0045E6A0 XB1.2.1 ? PC1.2 0x0045E6B0 PC1.1 0x004562F0 PC1.0 0x004563D0 XB1.0 ?.
bool TESSaveLoadGame::ConvertPCSaveGames()
{
    char acBuffer[0xAA000];
    char acDest[260];
    char acSearch[260];
    char acSource[260];
    WIN32_FIND_DATAA kFind;
    bool bResult = false;
    lstrcpyA(acSearch, "XBoxSaves\\*.*");
    HANDLE hFind = FindFirstFileA(acSearch, &kFind);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (!kFind.nFileSizeHigh && !kFind.nFileSizeLow)
                continue;
            bResult = true;
            sprintf(acSource, "XBoxSaves\\%s", kFind.cFileName);
            BSFile* pIn = new BSFile(acSource, NiFile::READ_ONLY, 0x20000, false);
            pIn->Open(false, false);
            sprintf(acDest, "%s%s%s.ess", BSUtilities::pPersonalPath, sLocalSavePath.uValue.str, kFind.cFileName);
            BSFile* pOut = new BSFile(acDest, NiFile::WRITE_ONLY, 0x20000, false);
            SInt32 iRemaining = kFind.nFileSizeLow - 0xD000;
            pIn->Seek(0xD000, NiFile::ms_iSeekSet);
            bool bFirst = true;
            while (iRemaining > 0)
            {
                UInt32 uiChunk = 0xAA000;
                if (bFirst)
                    uiChunk = 0xA9000;
                UInt32 uiRead = pIn->NiBinaryStream::Read(acBuffer, uiChunk);
                if (uiRead)
                {
                    pOut->NiBinaryStream::Write(acBuffer, uiRead);
                }
                UInt32 uiSkip = 0x2000;
                if (bFirst)
                    uiSkip = 0x4000;
                pIn->Seek(uiSkip, NiFile::ms_iSeekCur);
                iRemaining -= uiSkip + uiRead;
                bFirst = false;
            }
            if (pOut)
                delete pOut;
            delete pIn;
            DeleteFileA(acSource);
        } while (FindNextFileA(hFind, &kFind));
        FindClose(hFind);
    }
    return bResult;
}

void (Error)(const char* format, ...);
// GLOBAL PC1.2.1 0x00B14F58 XB1.2.1 0x82A7508C PC1.2 0x00B14F58 PC1.1 0x00AFDF8C PC1.0 0x00AE4834 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bEnableBorderRegion;

// Reads one sized global block into the save buffer and hands it to its loader.
#define LOAD_GLOBAL_BLOCK(name, call) \
    { \
        READ_SECTION_SIZE(apFile, &isize); \
        if (isize) \
        { \
            if (m_pSaveLoadStats) \
                m_pSaveLoadStats->AddExtraStat(isize, name); \
            UInt8* pBuffer = (UInt8*)CreateBuffer(isize); \
            ReadFile(apFile, pBuffer, isize); \
            call; \
            DestroyBuffer(pBuffer); \
        } \
    }

// Loads the global data of a save: the next created form ID, the player's worldspace, cell and position (moving
// the player there, into a safe cell when that fails), then the TES, process list, spectator, sky, music, quick
// key, HUD reticle, interface and region blocks, by save version.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00462B20 XB1.2.1 0x82179878 PC1.2 0x00462B60 PC1.1 0x0045CC10 PC1.0 0x0045CBB0 XB1.0 ?.
void TESSaveLoadGame::LoadGlobalData(BSFile* apFile)
{
    SetLoadingGlobalData(true);
    SpectatorEventsRunning.RemoveAllSpectatorEvents();
    if (pPathBuilder)
        pPathBuilder->ClearData();
    if (pExteriorCellLoader)
        pExteriorCellLoader->ClearData();
    if (pDistantLODLoader)
        pDistantLODLoader->ClearData();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    pModelLoader->CancelAllFiles(true);
#else
    pModelLoader->CancelAllFiles();
#endif
    pPlayer->ClearMapMarkerStructList();
    ClearLastRefSearch();
    ScriptLocals::ClearOptimizations();
    DeleteCreatedBaseObjects();
    TESWaterSystem::bUpdateCell = true;
    UInt32 inextID;
#ifdef XENON
    ReadFileEndian(apFile, &inextID, 4, 4);
#else
    LoadBuffer(apFile, &inextID, 4);
#endif
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.2 change: the loaded next form ID is clamped to the created-form range.
    if (inextID < 0xFF000800)
        inextID = 0xFF000800;
#endif
    pDataHandler->iNextID = inextID;
    UInt32 iworldspaceID;
    bool bvalidPlayerPosition = true;
#ifdef XENON
    ReadFileEndian(apFile, &iworldspaceID, 4, 4);
#else
    LoadBuffer(apFile, &iworldspaceID, 4);
#endif
    iworldspaceID = ConvertNumericID(iworldspaceID);
    TESWorldSpace* pworld = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(iworldspaceID));
    if (pworld)
        tes->SetWorldSpace(pworld);
    else
        bvalidPlayerPosition = false;
    SInt32 icurrentGridX;
    SInt32 icurrentGridY;
    UInt32 ilocationID;
#ifdef XENON
    ReadFileEndian(apFile, &icurrentGridX, 4, 4);
#else
    LoadBuffer(apFile, &icurrentGridX, 4);
#endif
#ifdef XENON
    ReadFileEndian(apFile, &icurrentGridY, 4, 4);
#else
    LoadBuffer(apFile, &icurrentGridY, 4);
#endif
#ifdef XENON
    ReadFileEndian(apFile, &ilocationID, 4, 4);
#else
    LoadBuffer(apFile, &ilocationID, 4);
#endif
    ilocationID = ConvertNumericID(ilocationID);
    NiPoint3 loc;
#ifdef XENON
    ReadFileEndian(apFile, &loc, 12, 4);
#else
    LoadBuffer(apFile, &loc, 12);
#endif
    pPlayer->SetLocationOnReference(loc);
    TESForm* plocation = TESForm::GetFormByNumericID(ilocationID);
    TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(plocation);
    TESWorldSpace* pLocationWorld = dynamic_cast<TESWorldSpace*>(plocation);
    if (!pLocationWorld && !pcell)
        bvalidPlayerPosition = false;
    pPlayer->GetOffHorseQuick();
    GridDistantArray::UpdateCityFlag(0, pLocationWorld);
    if (CheckShouldReconstructAllObjects(loc, pcell, pLocationWorld))
    {
        pDataHandler->SetMasterFileLargeBuffer(-3);
        LoadingMenu::ChaseBarUpdate(false);
        ReconstructAllObjects();
        LoadingMenu::ChaseBarUpdate(false);
        pDataHandler->SetMasterFileLargeBuffer(-2);
    }
    bool bOutside = false;
    if (bvalidPlayerPosition)
    {
        if (pcell)
        {
            tes->SetCurrentGridX(icurrentGridX);
            tes->SetCurrentGridY(icurrentGridY);
            SetPositioning(true);
            if (pPlayer->GetParentCell() != pcell)
            {
                NiPoint3 kRot = pPlayer->GetData()->Angle;
                NiPoint3 playerLocationPoint = pPlayer->GetData()->Location;
                pPlayer->PositionPlayer(playerLocationPoint, kRot, pcell, 0);
            }
        }
        else if (pLocationWorld)
        {
            NiPoint3 playerLocationPoint = pPlayer->GetLocationOnReference();
            if (pLocationWorld->GetHasBorderRegion() && bEnableBorderRegion.uValue.b)
            {
                TESRegionPoint playerRegionLocation(playerLocationPoint.x, playerLocationPoint.y);
                bool bfoundInRegion = false;
                for (BSSimpleList<TESRegion*>* pregionList = pDataHandler->GetRegionList(); pregionList; pregionList = pregionList->m_pkNext)
                {
                    TESRegion* pregion = pregionList->m_item;
                    if (!pregion)
                        break;
                    if ((((pregion->GetFormFlags() >> 6) & 1) ? true : false) && !pregion->GetDeleted() && pregion->GetWorldSpace() == pLocationWorld)
                    {
                    for (BSSimpleList<TESRegionPointList*>* pregionPointListList = pregion->GetRegionPointLists(); pregionPointListList; pregionPointListList = pregionPointListList->m_pkNext)
                    {
                        if (!pregionPointListList->m_item)
                            break;
                        if (pregionPointListList->m_item->IsInsideRegion(&playerRegionLocation))
                            bfoundInRegion = true;
                    }
                    }
                }
                if (!bfoundInRegion)
                {
                    bvalidPlayerPosition = false;
                    bOutside = true;
                }
            }
            if (!bOutside)
            {
                SetPositioning(true);
                NiPoint3 centerGridLocation; centerGridLocation.x = (float)(icurrentGridX << 12); centerGridLocation.y = (float)(icurrentGridY << 12); centerGridLocation.z = 0.0f;
                tes->UpdateCurrentGridCell(&centerGridLocation, false);
                SInt32 icellX = FastFloatToInt(playerLocationPoint.x) >> 12;
                SInt32 icellY = FastFloatToInt(playerLocationPoint.y) >> 12;
                TESObjectCELL* ExteriorCell = pDataHandler->GetCellFromCellCoord(icellX, icellY, pLocationWorld, 0);
                if (!ExteriorCell || !ExteriorCell->Get3D())
                {
                    if (pPlayer->GetParentCell())
                        pPlayer->GetParentCell()->RemoveReference(pPlayer);
                    tes->LeaveInterior(&centerGridLocation);
                    ExteriorCell = pDataHandler->GetCellFromCellCoord(icellX, icellY, pLocationWorld, 1);
                }
                if (ExteriorCell)
                {
                    SetPositioningPlayerCharacter(true);
                    NiPoint3 kRot = pPlayer->GetData()->Angle;
                    NiPoint3 kNewPos = pPlayer->GetData()->Location;
                    pPlayer->PositionPlayer(kNewPos, kRot, ExteriorCell, 0);
                    SetPositioningPlayerCharacter(false);
                }
                else
                    bvalidPlayerPosition = false;
            }
        }
        else
            bOutside = true;
        if (!bOutside)
            SetPositioning(false);
    }
    if (!bvalidPlayerPosition)
    {
        UInt32 isafeCellID = strtol(sSaveGameSafeCellID.uValue.str, 0, 16);
        TESObjectCELL* pSafeCell = dynamic_cast<TESObjectCELL*>(TESForm::GetFormByNumericID(isafeCellID));
        if (!pSafeCell)
        {
            TESWorldSpace* ptesWorldSpace = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(0x3C));
            if (ptesWorldSpace)
            {
                pSafeCell = ptesWorldSpace->GetCellFromCellCoord(0, 0);
                if (!pSafeCell)
                    pSafeCell = ptesWorldSpace->LoadCell(0, 0);
                if (!pSafeCell)
                    pSafeCell = pDataHandler->NewCell(0, 0, 0, ptesWorldSpace);
            }
        }
        if (pSafeCell)
            pPlayer->CenterOnCell(0, pSafeCell);
    }
    LoadGlobals(apFile);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.2 change: TES::Revert runs with the positioning flag set.
    SetPositioning(true);
    tes->Revert();
    SetPositioning(false);
#else
    tes->Revert();
#endif
    UInt16 isize;
    LOAD_GLOBAL_BLOCK("TES Class", tes->LoadGame());
    g_processManager.Revert();
    g_processManager.RevertTempEffects();
    LOAD_GLOBAL_BLOCK("Process Lists Class", g_processManager.LoadGame());
    LOAD_GLOBAL_BLOCK("Spectator Events", SpectatorEventsRunning.LoadGame());
    LOAD_GLOBAL_BLOCK("Sky/Weather", if (bvalidPlayerPosition) Sky::GetInstance()->LoadGame());
    SInt32 iOldMusic = CombatController::GetPCTargetCount();
    SInt32 itargetCount;
#ifdef XENON
    ReadFileEndian(apFile, &itargetCount, 4, 4);
#else
    LoadBuffer(apFile, &itargetCount, 4);
#endif
    CombatController::SetPCTargetCount(itargetCount);
    if (itargetCount)
    {
        if (!iOldMusic && appMain->GetAudioManager())
            appMain->GetAudioManager()->MediaQueue(4, iOldMusic, 1.0f);
    }
    else if (iOldMusic)
    {
        AudioManager* paudioManager = appMain->GetAudioManager();
        if (paudioManager)
        {
            paudioManager->MediaOpen(0xFFFF, 0, 0);
            paudioManager->MediaOpen(0, 0, 0);
            paudioManager->MediaPlay();
        }
    }
    LoadCreatedBaseObjects(apFile);
    LOAD_GLOBAL_BLOCK("Quick Keys", QuickKeysMenu::LoadGame());
    if (pSaveLoadGame->m_cCurrentVersion >= 0x21)
        LOAD_GLOBAL_BLOCK("HUD Reticle", HUDReticle::LoadGame());
    if (pSaveLoadGame->m_cCurrentVersion < 0x21)
        HUDReticle::Revert();
    if (pSaveLoadGame->m_cCurrentVersion >= 0x53)
        LOAD_GLOBAL_BLOCK("Interface", Interface::LoadGame());
    if (pSaveLoadGame->m_cCurrentVersion >= 0x79)
        LOAD_GLOBAL_BLOCK("Regions", TESRegion::LoadGame());
    SetLoadingGlobalData(false);
}

// Hours after which a detached cell's changes expire.

// Exterior cell coordinates of an expired cell. Name src: EXE
// Type location src: inferred.
struct ExpiredCellData
{
    SInt32 iCellX;                       // 00. Name src: OR PDB
    SInt32 iCellY;                       // 04. Name src: OR PDB
};

// Drops the saved changes of references in cells detached longer than the expiry time: cells (interiors by
// form ID, exteriors by worldspace and coordinates) are collected first, then moved references in them get their
// move dropped and position reset, and created actors and temporary references there are deleted.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00461680 XB1.2.1 0x8218A478 PC1.2 0x004616C0 PC1.1 0x0045B420 PC1.0 0x0045B3F0 XB1.0 ?.
void TESSaveLoadGame::CleanUpExpiredData()
{
    UInt8 ucOldFlag = ALLOW_CHANGES_FLAG;
    ALLOW_CHANGES_FLAG = 0;
    NiTMap<unsigned int, NiTSimpleList<ExpiredCellData*>*> ExpiredCells(37);
    UInt32 icurrentTime = appCalendar.GetDaysPassed() * 24;
    icurrentTime += (SInt32)appCalendar.GetHour();
    void* it = m_pChanges->GetFirstPos();
    while (it)
    {
        ChangeData* pchange = 0;
        UInt32 iformID = 0;
        m_pChanges->GetNext(it, iformID, pchange);
        UInt32 iflags = pchange->GetFlags();
        SInt32 icellX = 0x7FFFFFFF;
        SInt32 icellY = 0x7FFFFFFF;
        if (!(iflags & 0x8000000))
            continue;
        SInt32 idetachTime = 0;
        if (pchange->GetBuffer())
        {
            m_pBuffer = (UInt8*)pchange->GetBuffer();
            BufferHeader bufferHeader;
            pSaveLoadGame->LoadGameData(&bufferHeader, 4);
            if (bufferHeader.cFormType == 0x30 && bufferHeader.cVersion >= 0x5B)
            {
                if (iflags & 0x4000000)
                {
                    struct
                    {
                        UInt16 worldIndex;
                        SInt8 x;
                        SInt8 y;
                    } coords;
                    pSaveLoadGame->LoadGameData(&coords, sizeof(coords));
                    iformID = GetWorldSpaceIDFromArray(coords.worldIndex);
                    icellX = coords.x;
                    icellY = coords.y;
                }
                else if (iflags & 0x2000000)
                {
                    struct
                    {
                        UInt16 worldIndex;
                        SInt16 x;
                        SInt16 y;
                    } coords;
                    pSaveLoadGame->LoadGameData(&coords, sizeof(coords));
                    iformID = GetWorldSpaceIDFromArray(coords.worldIndex);
                    icellX = coords.x;
                    icellY = coords.y;
                }
                LoadGameData(&idetachTime, 4);
            }
            m_pBuffer = 0;
        }
        else
        {
            TESObjectCELL* pparentCell = (TESObjectCELL*)TESForm::GetFormByNumericID(iformID);
            if (!pparentCell || pparentCell->GetFormType() != CELL_ID)
                continue;
            idetachTime = pparentCell->GetDetachTime();
            if (!pparentCell->GetInterior())
            {
                iformID = pparentCell->GetWorldSpace()->GetFormID();
                icellX = pparentCell->GetDataX();
                icellY = pparentCell->GetDataY();
            }
        }
        if (!idetachTime || icurrentTime - idetachTime <= TESObjectCELL::GetHoursToRespawnCell())
            continue;
        if (icellX != 0x7FFFFFFF)
        {
            ExpiredCellData* expiredCellData = new ExpiredCellData;
            expiredCellData->iCellX = icellX;
            expiredCellData->iCellY = icellY;
            NiTSimpleList<ExpiredCellData*>* plist = 0;
            if (!ExpiredCells.GetAt(iformID, plist))
            {
                plist = new NiTSimpleList<ExpiredCellData*>;
                ExpiredCells.SetAt(iformID, plist);
            }
            plist->AddHead(expiredCellData);
        }
        else
            ExpiredCells.SetAt(iformID, 0);
    }
    it = m_pChanges->GetFirstPos();
    while (it)
    {
        ChangeData* pchange = 0;
        UInt32 iformID = 0;
        m_pChanges->GetNext(it, iformID, pchange);
        UInt32 iflags = pchange->GetFlags();
        SInt32 icellX = 0x7FFFFFFF;
        SInt32 icellY = 0x7FFFFFFF;
        UInt32 ilocationID = 0;
        TESObjectREFR* pref = 0;
        UInt32 uiType = 0;
        BufferHeader bufferHeader;
        bufferHeader.iSize = 0;
        if (pchange->GetBuffer())
        {
            m_pBuffer = (UInt8*)pchange->GetBuffer();
            pSaveLoadGame->LoadGameData(&bufferHeader, 4);
            uiType = bufferHeader.cFormType;
            if (uiType == 0x31 || uiType == 0x32 || uiType == 0x33)
            {
                if (iflags & 2)
                {
                    CreatedReferenceData createdData;
                    pSaveLoadGame->LoadGameData(&createdData, sizeof(createdData));
#ifdef XENON
                    createdData.Endian();
#endif
                    ilocationID = createdData.RefData.iLocationID;
                    icellX = (SInt32)createdData.RefData.Loc.x >> 12;
                    icellY = (SInt32)createdData.RefData.Loc.y >> 12;
                }
                else if (iflags & 0xC)
                {
                    if (iflags & 0x80000000)
                    {
                        MovedReferenceData movedData;
                        pSaveLoadGame->LoadGameData(&movedData, sizeof(movedData));
#ifdef XENON
                        movedData.Endian();
#endif
                        ilocationID = movedData.RefData.iLocationID;
                        icellX = (SInt32)movedData.RefData.Loc.x >> 12;
                        icellY = (SInt32)movedData.RefData.Loc.y >> 12;
                    }
                    else
                    {
                        ReferenceData refData;
                        pSaveLoadGame->LoadGameData(&refData, sizeof(refData));
#ifdef XENON
                        refData.Endian();
#endif
                        ilocationID = refData.iLocationID;
                        icellX = (SInt32)refData.Loc.x >> 12;
                        icellY = (SInt32)refData.Loc.y >> 12;
                    }
                }
                ilocationID = GetNumericIDFromArray(ilocationID);
            }
            m_pBuffer = 0;
        }
        else
        {
            TESForm* pform = TESForm::GetFormByNumericID(iformID);
            if (!pform)
                continue;
            uiType = pform->GetFormType();
            if (uiType != 0x31 && uiType != 0x32 && uiType != 0x33)
                continue;
            pref = (TESObjectREFR*)pform;
            TESObjectCELL* pparentCell = pref->GetParentCell();
            if (!pparentCell)
                continue;
            if (pparentCell->GetInterior())
            {
                ilocationID = pparentCell->GetFormID();
                icellX = 0;
                icellY = 0;
            }
            else
            {
                ilocationID = pparentCell->GetWorldSpace()->GetFormID();
                icellX = pparentCell->GetDataX();
                icellY = pparentCell->GetDataY();
            }
        }
        if (!ilocationID || icellX == 0x7FFFFFFF || icellY == 0x7FFFFFFF)
            continue;
        NiTSimpleList<ExpiredCellData*>* plist = 0;
        if (!ExpiredCells.GetAt(ilocationID, plist))
            continue;
        bool brestore = false;
        if (!plist)
            brestore = true;
        else
        {
            for (NiTSimpleList<ExpiredCellData*>* pexpiredCellDataList = plist; pexpiredCellDataList && pexpiredCellDataList->GetItem(); pexpiredCellDataList = pexpiredCellDataList->GetNext())
            {
                ExpiredCellData* pexpiredCellData = pexpiredCellDataList->GetItem();
                if (pexpiredCellData && pexpiredCellData->iCellX == icellX && pexpiredCellData->iCellY == icellY)
                {
                    brestore = true;
                    break;
                }
            }
        }
        if (!brestore)
            continue;
        if ((iflags & 8) && !(iflags & 6))
        {
            if (iflags == 8)
                m_pChanges->RemoveChanges(iformID, true);
            else if (pchange->GetBuffer())
            {
                UInt8* poldBuffer = (UInt8*)pchange->GetBuffer();
                iflags = (iflags & ~8) | 0x800;
                UInt32 uiSkip;
                if (iflags & 0x80000000)
                {
                    iflags &= 0x7FFFFFFF;
                    uiSkip = 0x2C;
                }
                else
                    uiSkip = 0x1C;
                bufferHeader.iSize -= uiSkip;
                UInt32 ioldbufferSizeToCopy = bufferHeader.iSize;
                if (iflags & 0x800000)
                    bufferHeader.iSize += 4;
                UInt8* pBuffer = (UInt8*)CreateBuffer(bufferHeader.iSize + 4);
                pSaveLoadGame->SaveGameData(&bufferHeader, 4);
                if (iflags & 0x800000)
                {
                    UInt32 uiRef = ilocationID;
                    pSaveLoadGame->SaveGameData(&uiRef, 4);
                }
                SaveGameData(poldBuffer + uiSkip + 4, ioldbufferSizeToCopy);
                g_formHeap.FreeIfNotNull(poldBuffer);
                pchange->SetBuffer(pBuffer);
                pchange->SetFlags(iflags);
                m_pBuffer = 0;
            }
            else if (pref)
                m_pChanges->RemoveChange(pref, 0x80000008);
            if (pref)
                ResetReferencePosition(pref, false);
        }
        if (uiType == 0x32 || uiType == 0x33)
        {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            // 1.2 addition: persistent and quest references are kept.
            if (pDataHandler->IsFormIDCreated(iformID)
                && (!pref || (!pref->GetRefPersists() && !pref->GetQuestObject() && !pref->HasQuestObject())))
#else
            if (pDataHandler->IsFormIDCreated(iformID))
#endif
            {
                m_pChanges->RemoveChanges(iformID, true);
                if (pref)
                {
                    delete pref;
                    pref = 0;
                }
            }
        }
        if (uiType == 0x31 && (iflags & 0x20000))
        {
            m_pChanges->RemoveChanges(iformID, true);
            if (pref)
                delete pref;
        }
    }
    NiTMapIterator kIter = ExpiredCells.GetFirstPos();
    while (kIter)
    {
        unsigned int uiKey;
        NiTSimpleList<ExpiredCellData*>* plist;
        ExpiredCells.GetNext(kIter, uiKey, plist);
        while (plist && plist->GetItem())
        {
            operator delete(plist->GetItem());
            plist->RemoveHead();
        }
        if (plist)
            delete plist;
    }
    ExpiredCells.RemoveAll();
    ALLOW_CHANGES_FLAG = ucOldFlag;
}

// FUNCTION PC1.2.1 0x0045ABE0 XB1.2.1 0x82173988 PC1.2 0x0045ABF0 PC1.1 0x00459AB0 PC1.0 0x00459A80 XB1.0 ?.
NumericIDBufferMap::NumericIDBufferMap()
{
}

// .
// FUNCTION PC1.2.1 0x0045AC30 XB1.2.1 0x82173A68 PC1.2 0x0045AC40 PC1.1 0x004572E0 PC1.0 0x004573A0 XB1.0 ?.
NumericIDBufferMap::~NumericIDBufferMap()
{
    void* pPos = GetFirstPos();
    while (pPos)
    {
        UInt32 iformID;
        void* pbuffer = 0;
        GetNext(pPos, iformID, pbuffer);
        if (pbuffer)
            g_formHeap.FreeIfNotNull(pbuffer);
    }
    RemoveAll();
}

// FUNCTION PC1.2.1 0x0045F0D0 XB1.2.1 0x82173A08 PC1.2 0x0045F110 PC1.1 0x00459B00 PC1.0 0x00459AD0 XB1.0 ?.

// Pads the entry in tempString to the column width and appends it to the output.
#define CHANGES_APPEND_PADDED()                         \
    {                                                   \
        while (strlen(tempString) < 25)                   \
            strcat(tempString, " ");                      \
        strcat(tempString, " ");                          \
        strcat(apString, tempString);                     \
    }

// Save size of one change, less the size saved without changes.
#define CHANGES_SAVE_SIZE(mask) (apForm ? apForm->GetSaveSize(mask) - ibaseSaveSize : 0)

// One change flag: its name when verbose, otherwise a padded label with the size it saves.
#define CHANGES_ENTRY(mask, name, label)                                    \
    if (aiFlags & (mask))                                                   \
    {                                                                       \
        if (abVerbose)                                                      \
            strcat(apString, name);                                         \
        else                                                                \
        {                                                                   \
            sprintf(tempString, label, CHANGES_SAVE_SIZE(mask));              \
            CHANGES_APPEND_PADDED();                                        \
        }                                                                   \
    }

// Describes the saved changes of a form: the process level and base size, then every set change flag of
// the form type, as flag names when verbose or as column-padded labels with the bytes each one saves.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00453A90 XB1.2.1 0x8217ED60 PC1.2 0x00453A80 PC1.1 0x0044D250 PC1.0 0x0044D3A0 XB1.0 ?.
void TESSaveLoadGame::BuildChangesString(char* apString, TESForm* apForm, UInt32 aiFlags, UInt8 acFormType,
    bool abVerbose)
{
    char tempString[50];
    *apString = 0;
    if (apForm)
        aiFlags = CheckNewReference(apForm, aiFlags);
    UInt16 ibaseSaveSize = 0;
    if (!abVerbose && apForm)
        ibaseSaveSize = apForm->GetSaveSize(0);
    TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(apForm);
    MobileObject* pmob = dynamic_cast<MobileObject*>(apForm);
    Actor* pactor = dynamic_cast<Actor*>(apForm);
    if (pmob)
    {
        BaseProcess* pProcess = pmob->GetCurrentAIProcess();
        PROCESS_TYPE type = (PROCESS_TYPE)-1;
        if (pProcess)
            type = (PROCESS_TYPE)pProcess->GetProcessLevel();
        switch (type)
        {
        case -1:
            if (abVerbose)
                sprintf(tempString, "Process Level: None\r\n");
            else
                sprintf(tempString, "None(%i)", ibaseSaveSize);
            break;
        case 3:
            if (abVerbose)
                sprintf(tempString, "Process Level: Low\r\n");
            else
                sprintf(tempString, "Low(%i)", ibaseSaveSize);
            break;
        case 2:
            if (abVerbose)
                sprintf(tempString, "Process Level: Middle Low\r\n");
            else
                sprintf(tempString, "Mid Low(%i)", ibaseSaveSize);
            break;
        case 1:
            if (abVerbose)
                sprintf(tempString, "Process Level: Middle High\r\n");
            else
                sprintf(tempString, "Mid High(%i)", ibaseSaveSize);
            break;
        case 0:
            if (abVerbose)
                sprintf(tempString, "Process Level: High\r\n");
            else
                sprintf(tempString, "High(%i)", ibaseSaveSize);
            break;
        }
        if (!abVerbose)
        {
            while (strlen(tempString) < 25)
                strcat(tempString, " ");
            strcat(tempString, " ");
        }
        strcat(apString, tempString);
    }
    else if (ibaseSaveSize && !abVerbose)
    {
        sprintf(tempString, "Base(%i)", ibaseSaveSize);
        CHANGES_APPEND_PADDED();
    }
    CHANGES_ENTRY(1, "CHANGE_FORM_FLAGS\r\n", "Form Flags(%i)");
    UInt8 ucType = (UInt8)acFormType;
    if (!(ucType == 0x23 || ucType == 0x24))
    {
        if (ucType == 0x3B)
        {
            CHANGES_ENTRY(4, "CHANGE_QUEST_FLAGS\r\n", "Quest Flags(%i)");
            CHANGES_ENTRY(0x10000000, "CHANGE_QUEST_STAGES\r\n", "Quest Stages(%i)");
            if (aiFlags & 0x8000000)
            {
                if (abVerbose)
                    strcat(apString, "CHANGE_QUEST_SCRIPT\r\n");
                else
                {
                    TESQuest* pquest = dynamic_cast<TESQuest*>(apForm);
                    if (pquest && !pquest->GetScriptLocals())
                    {
                        if (apForm)
                            sprintf(tempString, "Quest Script(No longer has script locals)");
                    }
                    else
                        sprintf(tempString, "Quest Script(%i)", CHANGES_SAVE_SIZE(0x8000000));
                    CHANGES_APPEND_PADDED();
                }
            }
            return;
        }
        if (ucType == 0x3A)
        {
            CHANGES_ENTRY(0x10000000, "CHANGE_TOPIC_SAIDONCE\r\n", "Topic Said Once(%i)");
            return;
        }
        if (ucType == 0x3D)
        {
            CHANGES_ENTRY(0x10000000, "CHANGE_PACKAGE_NEVER_RUN\r\n", "Never Run Flag(%i)");
            CHANGES_ENTRY(0x8000000, "CHANGE_PACKAGE_WAITING\r\n", "Waiting Flag(%i)");
            return;
        }
        if (ucType == 0x30)
        {
            CHANGES_ENTRY(8, "CHANGE_CELL_FLAGS\r\n", "Cell Flags(%i)");
            if ((aiFlags & 2) && (aiFlags & 4))
            {
                if (abVerbose)
                    strcat(apString, "CHANGE_CELL_CREATED\r\n");
                else
                {
                    sprintf(tempString, "Cell Created(%i)", apForm ? GetInitialDataSaveSize(apForm, 6) : 0);
                    CHANGES_APPEND_PADDED();
                }
            }
            CHANGES_ENTRY(0x10000000, "CHANGE_CELL_SEENDATA\r\n", "Seen Data(%i)");
            CHANGES_ENTRY(0x8000000, "CHANGE_CELL_DETACHTIME\r\n", "Detach Time(%i)");
            CHANGES_ENTRY(0x20, "CHANGE_CELL_OWNERSHIP\r\n", "Ownership(%i)");
            CHANGES_ENTRY(0x10, "CHANGE_CELL_FULLNAME\r\n", "Full Name(%i)");
            CHANGES_ENTRY(0x1000000, "CHANGE_CELL_PATHGRID_MODIFIED\r\n", "Pathgrid Modified(%i)");
            return;
        }
        if (ucType == 6)
        {
            CHANGES_ENTRY(4, "CHANGE_FACTION_FLAGS\r\n", "Faction Flags(%i)");
            CHANGES_ENTRY(8, "CHANGE_FACTION_REACTIONS\r\n", "Faction Reactions(%i)");
            return;
        }
        if (ucType == 0x15)
        {
            CHANGES_ENTRY(4, "CHANGE_BOOK_TEACHES_SKILL\r\n", "Book Skill(%i)");
            return;
        }
        if (ucType != 0x31 && ucType != 0x32 && ucType != 0x33)
            return;

        if (aiFlags & 2)
        {
            if (abVerbose)
                strcat(apString, "CHANGE_CREATED_NEW_REFERENCE\r\n");
            else
            {
                sprintf(tempString, "Created(%i)", apForm ? GetInitialDataSaveSize(apForm, 2) : 0);
                CHANGES_APPEND_PADDED();
            }
        }
        CHANGES_ENTRY(0x80000000, "CHANGEFLAG_REFR_CELL_CHANGED\r\n", "Cell Changed(%i)");
        UInt32 uiMoved = aiFlags & 4;
        if (uiMoved)
        {
            if (abVerbose)
                strcat(apString, "CHANGE_REFR_MOVE\r\n");
            else
            {
                sprintf(tempString, "Moved(%i)", apForm ? GetInitialDataSaveSize(apForm, 4) : 0);
                CHANGES_APPEND_PADDED();
            }
        }
        UInt32 uiHavokMoved = aiFlags & 8;
        if (uiHavokMoved)
        {
            if (abVerbose)
                strcat(apString, "CHANGE_REFR_HAVOK_MOVE\r\n");
            else
            {
                if (uiMoved)
                    sprintf(tempString, "Havok Moved(%i)", CHANGES_SAVE_SIZE(8));
                else
                    sprintf(tempString, "Havok Moved(%i)",
                        apForm ? GetInitialDataSaveSize(apForm, 8) - ibaseSaveSize + apForm->GetSaveSize(8) : 0);
                CHANGES_APPEND_PADDED();
            }
        }
        if (aiFlags & 0x800)
        {
            if (abVerbose)
                strcat(apString, "CHANGEFLAG_REFR_HAD_HAVOK_MOVE_FLAG\r\n");
            else
            {
                sprintf(tempString, "Had Havok Move Flag(%i)", 0);
                CHANGES_APPEND_PADDED();
            }
        }
        if (aiFlags & 0x800000)
        {
            if (abVerbose)
                strcat(apString, "CHANGE_REFR_OBLIVION_FLAG\r\n");
            else
            {
                if (aiFlags & 0xE)
                    sprintf(tempString, "Oblivion Flag(0)");
                else
                    sprintf(tempString, "Oblivion Flag(%i)", apForm ? GetInitialDataSaveSize(apForm, 0x800000) : 0);
                CHANGES_APPEND_PADDED();
            }
        }
        CHANGES_ENTRY(0x2000000, "CHANGE_REFR_ANIMATION\r\n", "Animation(%i)");
        CHANGES_ENTRY(0x10, "CHANGE_REFR_SCALE\r\n", "Scale(%i)");
        CHANGES_ENTRY(0x20, "CHANGE_REFR_ALL_EXTRA\r\n", "All Extra(%i)");
        if (aiFlags & 0x40000000)
        {
            if (abVerbose)
                strcat(apString, "CHANGE_REFR_DISABLE_STATE\r\n");
            else
            {
                if (pref)
                {
                    bool bDisabled = (pref->GetFormFlags() >> 11) & 1;
                    if (bDisabled)
                        sprintf(tempString, "Disabled(%i)", CHANGES_SAVE_SIZE(0x40000000));
                    else
                        sprintf(tempString, "Enabled(%i)", CHANGES_SAVE_SIZE(0x40000000));
                }
                else
                    sprintf(tempString, "Disabled/Enabled(%i)", CHANGES_SAVE_SIZE(0x40000000));
                CHANGES_APPEND_PADDED();
            }
        }
        CHANGES_ENTRY(0x10000000, "CHANGE_REFR_EXTRA_LEVELED_CREATURE\r\n", "Leveled Creature(%i)");
        CHANGES_ENTRY(0x8000000, "CHANGE_REFR_INVENTORY\r\n", "Inventory(%i)");
        CHANGES_ENTRY(0x4000000, "CHANGE_REFR_EXTRA_SCRIPT\r\n", "Script(%i)");
        CHANGES_ENTRY(0x1000000, "CHANGE_REFR_EXTRA_SAVEDMOVEMENTDATA\r\n", "Movement Extra(%i)");
        if (ucType == 0x32 || ucType == 0x33)
        {
            CHANGES_ENTRY(0x20000000, "CHANGE_ACTOR_EQUIPMENT\r\n", "Equipment(%i)");
            CHANGES_ENTRY(0x400000, "CHANGE_ACTOR_GAME_MODIFIERS\r\n", "Game Modifiers(%i)");
            CHANGES_ENTRY(0x200000, "CHANGE_ACTOR_SCRIPT_MODIFIERS\r\n", "Script Modifiers(%i)");
            CHANGES_ENTRY(0x100000, "CHANGE_ACTOR_MAGIC_MODIFIERS\r\n", "Magic Modifiers(%i)");
            if (aiFlags & 0x80000)
            {
                UInt32 uiPackage = 0;
                if (pactor && pactor->GetCurrentAIProcess() && pactor->GetCurrentAIProcess()->GetRunOncePackage())
                    uiPackage = ((TESPackage*)pactor->GetCurrentAIProcess()->GetRunOncePackage())->GetFormID();
                if (abVerbose)
                    sprintf(tempString, "CHANGE_ACTOR_RUNONCE_PACKAGE %08X\r\n", uiPackage);
                else
                {
                    sprintf(tempString, "Run Once %08X(%i)", uiPackage, CHANGES_SAVE_SIZE(0x80000));
                    while (strlen(tempString) < 25)
                        strcat(tempString, " ");
                    strcat(tempString, " ");
                }
                strcat(apString, tempString);
            }
            if (aiFlags & 0x40000)
            {
                UInt32 uiPackage = 0;
                if (pactor && pactor->GetExtra() && pactor->GetExtra()->GetTrespassPackage())
                    uiPackage = pactor->GetExtra()->GetTrespassPackage()->GetFormID();
                if (abVerbose)
                    sprintf(tempString, "CHANGE_ACTOR_EXTRA_TRESPASS_PACKAGE %08X\r\n", uiPackage);
                else
                {
                    sprintf(tempString, "Trespass %08X(%i)", uiPackage, CHANGES_SAVE_SIZE(0x40000));
                    while (strlen(tempString) < 25)
                        strcat(tempString, " ");
                    strcat(tempString, " ");
                }
                strcat(apString, tempString);
            }
            if (aiFlags & 0x20000)
            {
                UInt32 uiPackage = 0;
                if (pactor && pactor->GetCurrentAIProcess() && pactor->GetCurrentAIProcess()->pCurrentPackage)
                    uiPackage = pactor->GetCurrentAIProcess()->pCurrentPackage->GetFormID();
                if (abVerbose)
                    sprintf(tempString, "CHANGE_ACTOR_INTERRUPT_PACKAGE %08X\r\n", uiPackage);
                else
                {
                    UInt32 uiMask = 0x20000;
                    if (aiFlags & 0x10000)
                        uiMask = 0x30000;
                    char ppackage[260];
                    strcpy(ppackage, "Interrupt");
                    if (pactor && pactor->GetCurrentPackageType())
                        strcpy(ppackage, pactor->GetCurrentPackageType());
                    sprintf(tempString, "%s %08X(%i)", ppackage, uiPackage, CHANGES_SAVE_SIZE(uiMask));
                    while (strlen(tempString) < 25)
                        strcat(tempString, " ");
                    strcat(tempString, " ");
                }
                strcat(apString, tempString);
            }
            CHANGES_ENTRY(0x10000, "CHANGE_ACTOR_NONSAVED_PACKAGE\r\n", "Non-saved Package(%i)");
            CHANGES_ENTRY(0x8000, "CHANGE_ACTOR_DISPOSITION_MODIFIERS\r\n", "Disp Modifiers(%i)");
            CHANGES_ENTRY(0x4000, "CHANGE_ACTOR_EXTRA_OBLIVION_ENTRY\r\n", "Oblivion Entry(%i)");
            CHANGES_ENTRY(0x2000, "CHANGE_ACTOR_EXTRA_INVESTMENTGOLD\r\n", "Investment Gold(%i)");
            if (aiFlags & 0x40)
            {
                if (abVerbose)
                    strcat(apString, "CHANGE_ACTOR_LIFESTATE\r\n");
                else
                {
                    SInt32 iLifeState;
                    if (apForm)
                    {
                        SInt32 iBefore = apForm->GetSaveSize(uiHavokMoved);
                        iLifeState = apForm->GetSaveSize(uiHavokMoved + 0x40) - iBefore;
                    }
                    else
                        iLifeState = 0;
                    sprintf(tempString, "Life State(%i)", iLifeState);
                    CHANGES_APPEND_PADDED();
                }
            }
            CHANGES_ENTRY(0x1000, "CHANGE_ACTOR_EXTRA_PERSUASION\r\n", "Persuasion(%i)");
            if (ucType == 0x32)
                CHANGES_ENTRY(0x80, "CHANGE_CHARACTER_EXTRA_CRIMEGOLD\r\n", "Crime Gold(%i)");
            return;
        }
        CHANGES_ENTRY(0x400, "CHANGE_MAPMARKER_EXTRA_FLAGS\r\n", "Map Marker Flags(%i)");
        CHANGES_ENTRY(0x400000, "CHANGE_OBJECT_EXTRA_FURNITURE_MARKER\r\n", "Furniture Markers(%i)");
        CHANGES_ENTRY(0x200000, "CHANGE_OBJECT_EXTRA_MAGIC\r\n", "Extra Magic(%i)");
        CHANGES_ENTRY(0x40, "CHANGE_OBJECT_EXTRA_LOCK\r\n", "Lock(%i)");
        CHANGES_ENTRY(0x80, "CHANGE_OBJECT_EXTRA_OWNER\r\n", "Owner(%i)");
        CHANGES_ENTRY(0x100, "CHANGE_OBJECT_EXTRA_GLOBAL\r\n", "Global Owner(%i)");
        CHANGES_ENTRY(0x200, "CHANGE_OBJECT_EXTRA_RANK\r\n", "Rank Owner(%i)");
        CHANGES_ENTRY(0x20000, "CHANGEFLAG_OBJECT_DROPPED_NON_QUEST_ITEM\r\n", "Dropped Item Flag(%i)");
        CHANGES_ENTRY(0x10000, "CHANGE_OBJECT_EMPTY\r\n", "Empty Flag(%i)");
        if (pref)
        {
            if (!pref->GetObjectReference())
                return;
            if (pref->GetObjectReference()->GetFormType() != DOOR_ID)
                return;
        }
        CHANGES_ENTRY(0x100000, "CHANGE_DOOR_EXTRA_TELEPORT\r\n", "Teleport(%i)");
        CHANGES_ENTRY(0x80000, "CHANGE_DOOR_OPEN_STATE\r\n", "Door State(%i)");
        CHANGES_ENTRY(0x40000, "CHANGE_DOOR_OPEN_DEFAULT_STATE\r\n", "Door Default State(%i)");
        return;

    }
    CHANGES_ENTRY(4, "CHANGE_ACTOR_BASE_HEALTH\r\n", "Base Health(%i)");
    CHANGES_ENTRY(8, "CHANGE_ACTOR_BASE_ATTRIBUTES\r\n", "Base Attributes(%i)");
    CHANGES_ENTRY(0x10, "CHANGE_ACTOR_BASE_DATA\r\n", "Base Data(%i)");
    CHANGES_ENTRY(0x20, "CHANGE_ACTOR_BASE_SPELLLIST\r\n", "Spell List(%i)");
    CHANGES_ENTRY(0x40, "CHANGE_ACTOR_BASE_FACTIONS\r\n", "Factions(%i)");
    CHANGES_ENTRY(0x10000000, "CHANGE_ACTOR_BASE_MODIFIERS\r\n", "Base Modifiers(%i)");
    CHANGES_ENTRY(0x100, "CHANGE_ACTOR_BASE_AIDATA\r\n", "AI Data(%i)");
    CHANGES_ENTRY(0x80, "CHANGE_ACTOR_BASE_FULLNAME\r\n", "Full Name(%i)");
    if (ucType == 0x23)
    {
        CHANGES_ENTRY(0x200, "CHANGE_NPC_SKILLS\r\n", "Skills(%i)");
        CHANGES_ENTRY(0x400, "CHANGE_NPC_COMBATSTYLE\r\n", "Combat Style(%i)");
        CHANGES_ENTRY(0x800, "CHANGE_NPC_FAME\r\n", "Fame(%i)");
    }
    else if (ucType == 0x24)
    {
        CHANGES_ENTRY(0x200, "CHANGE_CREATURE_SKILLS\r\n", "Skills(%i)");
        CHANGES_ENTRY(0x400, "CHANGE_CREATURE_COMBATSTYLE\r\n", "Combat Style(%i)");
    }
}

extern void (Error)(const char* format, ...);

class NiAVObject;
class TESObjectREFR;


void (Error)(const char* format, ...);

// Builds a box of the given extents in a colour.

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// FUNCTION PC1.2.1 0x0045B300 XB1.2.1 0x82174790 PC1.2 0x0045B310 PC1.1 0x00459BC0 PC1.0 0x00459B90 XB1.0 ?.
TESSaveLoadGame::TESSaveLoadGame()
{
    m_pNewChanges = 0;
    m_pInteriorCellMap = 0;
    m_pExteriorCellMap = 0;
    m_pBuffer = 0;
    m_iSaveLoadStates = 0;
    m_pInitArray = 0;
    m_MovedReferencesList.m_item = 0;
    m_MovedReferencesList.m_pkNext = 0;
    m_CreatedBaseObjectsList.m_item = 0;
    m_CreatedBaseObjectsList.m_pkNext = 0;
    m_DeferredDeleteList.m_item = 0;
    m_DeferredDeleteList.m_pkNext = 0;
    m_DeferredInitActorPackageList.m_item = 0;
    m_DeferredInitActorPackageList.m_pkNext = 0;
    m_pSaveLoadStats = 0;
    m_pFileIndexArray = 0;
    m_iQueuedRemoveChanges = 0;
    m_QueuedFormList.m_item = 0;
    m_QueuedFormList.m_pkNext = 0;
    m_pSaveGameList = 0;
    m_cMajorVersion = 0;
    m_cMinorVersion = 0;
    m_bUseNumericIDArray = 1;
    m_pCurrentlyLoadingFormHeader = 0;
    m_pCurrentlySavingFormHeader = 0;
    m_iNextSaveNumber = 0;
    m_iFileStartPosition = 0;
    m_iSimulationFileSize = 0;
    m_iOriginalSaveVersion = 0;
    m_bReconstructedAllObjects = false;
    m_bLoadingFromMainMenu = false;
    m_bAutosaveDisabledDueToLackOfSpace = 0;
    m_bQuickloading = false;
    m_pInitItemArray = 0;
    m_pMostRecentSaveGame = 0;
    pSaveLoadGame = this;
    ALLOW_CHANGES_FLAG = 0;
    m_pChanges = new ChangesMap();
    m_pInteriorCellMap = new InteriorCellNewReferencesMap();
    m_pExteriorCellMap = new ExteriorCellNewReferencesMap();
    m_pCreatedExteriorCells = new ExteriorCellNewReferencesMap();
    m_pAnimationMap = new NumericIDBufferMap();
    m_pAttachedAnimationMap = new NumericIDBufferMap();
    m_pCharControllerMap = new NumericIDBufferMap();
    m_pHavokDataMap = new NumericIDBufferMap();
    m_pNumericIDArray = new NiTLargeArray<UInt32>(100, 50);
    m_pNumericIDArray->SetAtGrow(0, 0);
    m_pWorldSpaceIDArray = new NiTLargeArray<UInt32>(5, 1);
    this->m_pWorldSpaceIDArray->SetAtGrow(0, 0);
    memset(&m_OriginalSaveTime, 0, sizeof(m_OriginalSaveTime));
    m_cMinorVersion = SAVE_GAME_VERSION;
    m_cCurrentVersion = SAVE_GAME_VERSION;
    m_cMajorVersion = 0;
}

// Locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00453250 XB1.2.1 0x82174B00 PC1.2 0x00453240 PC1.1 0x00453980 PC1.0 0x00453A70 XB1.0 ?.
TESSaveLoadGame::~TESSaveLoadGame()
{
    if (m_pChanges) delete m_pChanges;
    if (m_pInteriorCellMap) delete m_pInteriorCellMap;
    if (m_pExteriorCellMap) delete m_pExteriorCellMap;
    if (m_pCreatedExteriorCells) delete m_pCreatedExteriorCells;
    if (m_pFileIndexArray) NiFree(m_pFileIndexArray);
    if (m_pAnimationMap) delete m_pAnimationMap;
    if (m_pAttachedAnimationMap) delete m_pAttachedAnimationMap;
    if (m_pCharControllerMap) delete m_pCharControllerMap;
    if (m_pHavokDataMap) delete m_pHavokDataMap;
    if (m_pNumericIDArray)
    {
        m_pNumericIDArray->RemoveAll();
        if (m_pNumericIDArray) delete m_pNumericIDArray;
    }
    if (m_pWorldSpaceIDArray)
    {
        m_pWorldSpaceIDArray->RemoveAll();
        if (m_pWorldSpaceIDArray) delete m_pWorldSpaceIDArray;
    }
    if (m_pMostRecentSaveGame) g_formHeap.FreeIfNotNull((void*)m_pMostRecentSaveGame);
    if (m_pSaveGameList)
    {
        while (!m_pSaveGameList->IsEmpty())
        {
            SaveGameFile* pfile = m_pSaveGameList->GetItem();
            m_pSaveGameList->Remove(pfile);
            if (pfile) delete pfile;
        }
        NiFree(m_pSaveGameList);
    }
    m_MovedReferencesList.RemoveAll();
    m_CreatedBaseObjectsList.RemoveAll();
}

// Loads the saved global variable values; globals not in the save are reset.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0045F970 XB1.2.1 0x8217AA58 PC1.2 0x0045F9B0 PC1.1 0x0045A220 PC1.0 0x0045A1F0 XB1.0 ?.
void TESSaveLoadGame::LoadGlobals(BSFile* apFile)
{
    BSSimpleList<void*> Globals;
    BSSimpleList<TESGlobal*>* pglobals = pDataHandler->GetGlobalList();
    while (pglobals)
    {
        if (pglobals->m_item)
            Globals.AddHead(pglobals->m_item);
        pglobals = pglobals->m_pkNext;
    }
    UInt16 icount;
    LoadBuffer(apFile, &icount, 2);
    UInt16 isize = icount * 8;
    m_pBuffer = (UInt8*)g_formHeap.AllocateMemory(isize, 1);
    if (!m_pBuffer)
        Error("Could not create save buffer, out of memory.");
    UInt8* ptempBuffer = (UInt8*)m_pBuffer;
    LoadBuffer(apFile, ptempBuffer, isize);
    for (SInt32 i = 0; i < icount; i++)
    {
        UInt32 iglobalID;
        LoadNumericID(&iglobalID, 4);
        float fvalue;
        memcpy(&fvalue, m_pBuffer, sizeof(fvalue));
        AdvanceBuffer(4);
        if (!_finite(fvalue) || _isnan(fvalue))
            fvalue = 0.0f;
        TESGlobal* pglobal = dynamic_cast<TESGlobal*>(TESForm::GetFormByNumericID(iglobalID));
        if (pglobal)
        {
            pglobal->SetValue(fvalue);
            Globals.Remove(pglobal);
        }
    }
    g_formHeap.FreeIfNotNull(ptempBuffer);
    m_pBuffer = 0;
    RevertGlobals((BSSimpleList<TESGlobal*>*)&Globals);
    if (m_pSaveLoadStats)
        m_pSaveLoadStats->AddExtraStat(isize, "Global Variables");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00459140 XB1.2.1 0x82185390 PC1.2 0x00459130 PC1.1 0x00454EB0 PC1.0 0x00454F90 XB1.0 ?.
void TESSaveLoadGame::LoadCharControllers()
{
    void* it = m_pCharControllerMap->GetFirstPos();
    while (it) {
        UInt32 iformID;
        void* pbuffer;
        this->m_pCharControllerMap->GetNext(it, iformID, pbuffer);
        MobileObject* pmob = dynamic_cast<MobileObject*>(TESForm::GetFormByNumericID(iformID));
        if (pmob) {
            BaseProcess* process = pmob->GetCurrentAIProcess();
            HighProcess* phighProcess = dynamic_cast<HighProcess*>(process);
            if (phighProcess) {
                UInt8* pOld = (UInt8*)m_pBuffer;
                m_pBuffer = (UInt8*)pbuffer;
                UInt16 usSize;
                pSaveLoadGame->LoadGameData(&usSize, 2);
                bhkCharacterController* spCtrl = NiPointer<bhkCharacterController>(phighProcess->GetCharController());
                if (spCtrl)
                {
                    phighProcess->LoadCharController((Actor*)pmob);
                    if ((UInt8*)pbuffer + usSize + 2 != (UInt8*)m_pBuffer)
                        MessageHandler::pHandler->Assert("LoadCharControllers() call did not properly empty buffer.");
                }
                else if (!(pmob->GetDelete() && pmob->GetDisabled()))
                    Warning("LoadCharControllers(): Mob %s %08X does not have a character controller to load.", pmob->GetFormEditorID(), pmob->GetFormID());
                m_pBuffer = pOld;
            }
        }
        g_formHeap.FreeIfNotNull(pbuffer);
        this->m_pCharControllerMap->RemoveAt(iformID);
    }
    if (this->m_pCharControllerMap->m_uiCount)
        MessageHandler::pHandler->Assert("LoadCharControllers() call finished, but still has elements in the map.");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00459AF0 XB1.2.1 0x82188D38 PC1.2 0x00459AE0 PC1.1 0x00455E10 PC1.0 0x00455EF0 XB1.0 ?.
UInt32 TESSaveLoadGame::PurgeSavedDataForLocation(UInt32 aiLocationID, bool abInterior)
{
    ChangesMap* pTable = m_pChanges;
    UInt32 icount = 0;
    if (!pSaveLoadGame->GetReconstructingObjects())
    {
        ChangeData* pEntry = 0;
        pTable->GetAt(aiLocationID, pEntry);
        if (pEntry)
        {
            if (!pEntry->GetBuffer())
            {
                pTable->RemoveAt(aiLocationID);
                delete pEntry;
            }
            icount = 1;
        }
    }
    void* it = m_pChanges->GetFirstPos();
    while (it)
    {
        ChangeData* pchange = 0;
        UInt32 iformID = 0;
        m_pChanges->GetNext(it, iformID, pchange);
        UInt32 iflags = pchange->GetFlags();
        m_pBuffer = (UInt8*)pchange->GetBuffer();
        if (!m_pBuffer)
            continue;
        BufferHeader bufferHeader;
        pSaveLoadGame->LoadGameData(&bufferHeader, sizeof(bufferHeader));
        UInt8 ucType = bufferHeader.cFormType;
        if (!abInterior && ucType == 0x30)
        {
            if (bufferHeader.cVersion < 0x5B)
            {
                UInt32 iworldSpaceID;
                if ((iflags & 2) && (iflags & 4))
                {
                    // Type location src: inferred.
                    struct PurgeRead12 { UInt32 a; UInt32 b; UInt32 c; };
                    PurgeRead12* pRead = (PurgeRead12*)pSaveLoadGame->m_pBuffer;
                    PurgeRead12 kData = *pRead;
                    pSaveLoadGame->m_pBuffer = pRead + 1;
                    iworldSpaceID = GetNumericIDFromArray(kData.a);
                    if (iworldSpaceID == aiLocationID)
                        m_pChanges->RemoveChanges(iformID, true);
                }
                else
                {
                    UInt16 usIndex;
                    pSaveLoadGame->LoadGameData(&usIndex, 2);
                    iworldSpaceID = GetWorldSpaceIDFromArray(usIndex);
                    if (iworldSpaceID == aiLocationID)
                        m_pChanges->RemoveChanges(iformID, true);
                }
            }
            else if (iflags & 0x4000000)
            {
                struct
                {
                    UInt16 worldIndex;
                    SInt8 x;
                    SInt8 y;
                } cellData;
                pSaveLoadGame->LoadGameData(&cellData, sizeof(cellData));
                if (GetWorldSpaceIDFromArray(cellData.worldIndex) == aiLocationID)
                    m_pChanges->RemoveChanges(iformID, true);
            }
            else if (iflags & 0x2000000)
            {
                struct
                {
                    UInt16 worldIndex;
                    SInt16 x;
                    SInt16 y;
                } cellData;
                pSaveLoadGame->LoadGameData(&cellData, sizeof(cellData));
                if (GetWorldSpaceIDFromArray(cellData.worldIndex) == aiLocationID)
                    m_pChanges->RemoveChanges(iformID, true);
            }
        }
        else if (ucType == 0x31 || ucType == 0x32 || ucType == 0x33)
        {
            UInt32 ilocationID = 0;
            if (iflags & 2)
            {
                CreatedReferenceData createdData;
                pSaveLoadGame->LoadGameData(&createdData, 0x24);
#ifdef XENON
                createdData.Endian();
#endif
                ilocationID = createdData.RefData.iLocationID;
            }
            else if (iflags & 0xC)
            {
                if (iflags & 0x80000000)
                {
                    MovedReferenceData movedData;
                    pSaveLoadGame->LoadGameData(&movedData, 0x2C);
#ifdef XENON
                    movedData.Endian();
#endif
                    ilocationID = movedData.RefData.iLocationID;
                }
                else
                {
                    ReferenceData refData;
                    pSaveLoadGame->LoadGameData(&refData, 0x1C);
#ifdef XENON
                    refData.Endian();
#endif
                    ilocationID = refData.iLocationID;
                }
            }
            else if (iflags & 0x800000)
            {
                ilocationID = *(UInt32*)pSaveLoadGame->m_pBuffer;
                pSaveLoadGame->m_pBuffer = (UInt8*)pSaveLoadGame->m_pBuffer + 4;
            }
            if (!pDataHandler->IsFormIDCreated(ilocationID))
                ilocationID = ilocationID > m_pNumericIDArray->m_uiSize ? 0 : m_pNumericIDArray->m_pBase[ilocationID];
            if (ilocationID == aiLocationID)
            {
                ChangesMap* pChanged = m_pChanges;
                if (!pSaveLoadGame->GetReconstructingObjects())
                {
                    ChangeData* pEntry = 0;
                    pChanged->GetAt(iformID, pEntry);
                    if (pEntry)
                    {
                        pChanged->RemoveAt(iformID);
                        delete pEntry;
                    }
                }
                if (abInterior)
                {
                    BSSimpleList<UInt32>* plist;
                    if (m_pInteriorCellMap->GetAt(aiLocationID, plist))
                        plist->Remove(iformID);
                }
                else
                {
                    BSSimpleList<ExteriorCellReferenceData*>* plist;
                    if (m_pExteriorCellMap->GetAt(aiLocationID, plist))
                    {
                        for (BSSimpleList<ExteriorCellReferenceData*>* pdataList = plist; pdataList; pdataList = pdataList->m_pkNext)
                        {
                            ExteriorCellReferenceData* pdata = pdataList->m_item;
                            if (pdata && pdata->iFormID == iformID)
                            {
                                plist->Remove(pdata);
                                break;
                            }
                        }
                    }
                }
                icount++;
            }
        }
        m_pBuffer = 0;
    }
    if (abInterior)
    {
        BSSimpleList<UInt32>* plist;
        if (m_pInteriorCellMap->GetAt(aiLocationID, plist) && !plist->m_pkNext && !plist->m_item)
        {
            m_pInteriorCellMap->RemoveAt(aiLocationID);
            delete plist;
        }
    }
    else
    {
        BSSimpleList<ExteriorCellReferenceData*>* plist;
        if (m_pExteriorCellMap->GetAt(aiLocationID, plist) && !plist->m_pkNext && !plist->m_item)
        {
            m_pExteriorCellMap->RemoveAt(aiLocationID);
            delete plist;
        }
    }
    return icount;
}

template bool BSSimpleList<void*>::IsEmpty() const;
#ifndef __clang__  // defined in another unit; clang rejects instantiating it here
template UInt32 BSSimpleList<void*>::CountItems() const;
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004526E0 XB1.2.1 0x82140F38 PC1.2 0x004F5EE0 PC1.1 0x00534DA0 PC1.0 0x004E5720 XB1.0 ?.
template void BSSimpleList<void*>::RemoveAll();

struct ExteriorCellReferenceData;

// FUNCTION PC1.2.1 0x00452BC0 XB1.2.1 0x8218C8B8 PC1.2 0x00452BB0 PC1.1 0x00456F50 PC1.0 0x00457010 XB1.0 ?.

// FUNCTION PC1.2.1 0x0045A820 XB1.2.1 0x8218CAB0 PC1.2 0x0045A830 PC1.1 0x00459840 PC1.0 0x00459810 XB1.0 ?.

// FUNCTION PC1.2.1 0x0045A700 XB1.2.1 0x8218CF50 PC1.2 0x0045A710 PC1.1 0x00456D20 PC1.0 0x00456DE0 XB1.0 ?.
NiTPointerMap<unsigned int, BSSimpleList<ExteriorCellReferenceData * > * >::~NiTPointerMap()
{
    RemoveAll();
}

// FUNCTION PC1.2.1 0x00452AF0 XB1.2.1 ? PC1.2 0x00452AC0 PC1.1 0x00456D00 PC1.0 0x00456DC0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00452BF0 XB1.2.1 0x8218C850 PC1.2 0x00452BE0 PC1.1 0x00456F90 PC1.0 0x00457050 XB1.0 ?.

// FUNCTION PC1.2.1 0x0045A840 XB1.2.1 0x8218CA50 PC1.2 0x0045A850 PC1.1 0x00459860 PC1.0 0x00459830 XB1.0 ?.

// Name src: EXE. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0045A770 XB1.2.1 0x8218CEE8 PC1.2 0x0045A780 PC1.1 0x00456DB0 PC1.0 0x00456E70 XB1.0 ?.
NiTPointerMap<unsigned int, void * >::~NiTPointerMap()
{
    RemoveAll();
}

// FUNCTION PC1.2.1 0x00452B10 XB1.2.1 ? PC1.2 0x00452B00 PC1.1 0x00456D90 PC1.0 0x00456E50 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00452AB0 XB1.2.1 ? PC1.2 0x00452A80 PC1.1 0x0043E300 PC1.0 0x0043E310 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned int, ChangeData*>;

// Name src: EXE. Body src: Gamebryo 1.2.2.6 (-[]).
// FUNCTION PC1.2.1 0x00452AD0 XB1.2.1 ? PC1.2 0x00452AA0 PC1.1 0x00456C50 PC1.0 0x00456D30 XB1.0 ?.
inline NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, BSSimpleList<unsigned int >* >::~NiTMapBase()
{
    RemoveAll();
    delete m_ppkHashTable;
}

class ChangeData;

// FUNCTION PC1.2.1 0x00452B60 XB1.2.1 0x8218C988 PC1.2 0x00452B50 PC1.1 0x00456ED0 PC1.0 0x00456F90 XB1.0 ?.

// FUNCTION PC1.2.1 0x0045A7E0 XB1.2.1 0x8218CB70 PC1.2 0x0045A7F0 PC1.1 0x00459800 PC1.0 0x004597D0 XB1.0 ?.

// Name src: EXE. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0045A620 XB1.2.1 0x8218D020 PC1.2 0x0045A630 PC1.1 0x00456BE0 PC1.0 0x00456CC0 XB1.0 ?.
template <>
NiTPointerMap<unsigned int, ChangeData*>::~NiTPointerMap()
{
    RemoveAll();
}

// FUNCTION PC1.2.1 0x00452B90 XB1.2.1 0x8218C920 PC1.2 0x00452B80 PC1.1 0x00456F10 PC1.0 0x00456FD0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0045A800 XB1.2.1 0x8218CB10 PC1.2 0x0045A810 PC1.1 0x00459820 PC1.0 0x004597F0 XB1.0 ?.

// Name src: EXE. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0045A690 XB1.2.1 0x8218CFB8 PC1.2 0x0045A6A0 PC1.1 0x00456C70 PC1.0 0x00456D50 XB1.0 ?.
NiTPointerMap<unsigned int, BSSimpleList<unsigned int > * >::~NiTPointerMap()
{
    RemoveAll();
}

// FUNCTION PC1.2.1 0x004526C0 XB1.2.1 ? PC1.2 0x004526D0 PC1.1 0x00452B60 PC1.0 0x00452C00 XB1.0 ?.

class TESFile;
class TESObjectREFR;
class ChangeData;
struct LoadFormHeader;
struct ExpiredCellData;
template <class T> class NiTSimpleList;

// Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00452A90 XB1.2.1 ? PC1.2 0x00452A60 PC1.1 0x004528E0 PC1.0 0x00452A30 XB1.0 ?.
template NiTArray<char* >::~NiTArray();

// FUNCTION PC1.2.1 0x0045A580 XB1.2.1 ? PC1.2 0x0045A570 PC1.1 0x00456E20 PC1.0 0x00456EE0 XB1.0 ?.
template NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned char, BSSimpleList<LoadFormHeader* >* >::~NiTMapBase();

// FUNCTION PC1.2.1 0x0045A5A0 XB1.2.1 0x8218C470 PC1.2 0x0045A590 PC1.1 0x00456E40 PC1.0 0x00456F00 XB1.0 ?.
template NiTMapBase<DFALL<NiTSimpleList<ExpiredCellData* >* >, unsigned int, NiTSimpleList<ExpiredCellData* >* >::~NiTMapBase();

class TESFile;
class TESObjectREFR;
class ChangeData;
struct LoadFormHeader;
struct ExpiredCellData;
template <class T> class NiTSimpleList;

// Members of the hand-written NiTMapBase class specializations in the ChangesMap/ExteriorCellNewReferencesMap
// headers, so defined without template<>.

// FUNCTION PC1.2.1 F0x00430670 XB1.2.1 ? PC1.2 F0x004303D0 PC1.1 F0x0042EC60 PC1.0 F0x0042ED30 XB1.0 ?.
SaveGameFile::~SaveGameFile()
{
}

// INIT PC1.2.1 0x009DBC30 XB1.2.1 ? PC1.2 0x009DB950 PC1.1 0x0099E910 PC1.0 0x0099B8D0 XB1.0 ?.
// DEST PC1.2.1 0x00A18370 XB1.2.1 ? PC1.2 0x00A18090 PC1.1 0x009F0030 PC1.0 0x009DE9E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33B80 XB1.2.1 ? PC1.2 0x00B33B80 PC1.1 0x00AED980 PC1.0 0x00AD7880 XB1.0 ?. Name src: OR PDB
BSCriticalSection TESSaveLoadGame::SaveGameCriticalSection;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESSaveLoadGame::GetSimulatedMode()
{
    return ((m_iSaveLoadStates >> 9) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::SetBusy(bool abSet)
{
    if (abSet) m_iSaveLoadStates |= 0x10000;
    else m_iSaveLoadStates &= ~0x10000;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::SetConstructingObject(bool abSet)
{
    if (abSet) m_iSaveLoadStates |= 0x4;
    else m_iSaveLoadStates &= ~0x4;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::SetCurrentlySavingFormHeader(SaveFormHeader* apHeader)
{
    m_pCurrentlySavingFormHeader = apHeader;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::SetInitObject(bool abSet)
{
    if (abSet) m_iSaveLoadStates |= 0x8;
    else m_iSaveLoadStates &= ~0x8;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::SetIniting(bool abSet)
{
    if (abSet) m_iSaveLoadStates |= 0x2;
    else m_iSaveLoadStates &= ~0x2;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::SetLoadingCreatedBaseObjects(bool abSet)
{
    if (abSet) m_iSaveLoadStates |= 0x20000;
    else m_iSaveLoadStates &= ~0x20000;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::SetLoadingGlobalData(bool abSet)
{
    if (abSet) m_iSaveLoadStates |= 0x4000;
    else m_iSaveLoadStates &= ~0x4000;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::SetPositioning(bool abSet)
{
    if (abSet) m_iSaveLoadStates |= 0x10;
    else m_iSaveLoadStates &= ~0x10;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::SetPositioningPlayerCharacter(bool abSet)
{
    if (abSet) m_iSaveLoadStates |= 0x80000;
    else m_iSaveLoadStates &= ~0x80000;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::SetSaveGameLoading(bool abSet)
{
    if (abSet) m_iSaveLoadStates |= 0x800;
    else m_iSaveLoadStates &= ~0x800;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::SetTemporarilyMovingRef(bool abSet)
{
    if (abSet) m_iSaveLoadStates |= 0x20;
    else m_iSaveLoadStates &= ~0x20;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00452BB0 PC1.0 0x00452D00 XB1.0 ? NiTLargeArray<TESForm *>::`scalar deleting destructor'.
#endif

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00456BC0 PC1.0 0x00456CA0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00452B30 XB1.2.1 0x825A9C00 PC1.2 0x00452B20 PC1.1 0x00452B80 PC1.0 0x00452C70 XB1.0 ?.
template class NiTArray<char * >;
