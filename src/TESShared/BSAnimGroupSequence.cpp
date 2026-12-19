// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSAnimGroupSequence.cpp).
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
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSBound.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMultiTargetTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKeyExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDefaultAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLODNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/entity/hkEntity.h>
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
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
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
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/NonActorMagicCaster.h"
#include "Oblivion/Magic/NonActorMagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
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
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/BSTimer.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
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
#include "TESShared/Havok/WeaponObject.h"
#include "TESShared/IOManager.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/RagDollData.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESScriptCompiler.h"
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
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimation.h"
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
#include "TESShared/TESEyes.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHair.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/TESMagicTargetForm.h"
#include "TESShared/TESModel.h"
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
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSound.h"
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
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0049F490 XB1.2.1 0x821CD710 PC1.2 0x0049F310 PC1.1 0x00497AB0 PC1.0 0x00497BB0 XB1.0 ?.
NiObject* BSAnimGroupSequence::CreateClone(NiCloningProcess& arCloneData)
{
    return NiControllerSequence::CreateClone(arCloneData);
}

// FUNCTION PC1.2.1 0x0049F6C0 XB1.2.1 ? PC1.2 0x0049F540 PC1.1 0x00497C90 PC1.0 0x00497D90 XB1.0 ?.
BSAnimGroupSequence::~BSAnimGroupSequence()
{
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0049FF20 XB1.2.1 0x821CD718 PC1.2 0x0049FDA0 PC1.1 0x00498430 PC1.0 0x00498530 XB1.0 ?.
void BSAnimGroupSequence::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiControllerSequence::GetViewerStrings(pkStrings);
    pkStrings->Add(NiGetViewerString(ms_RTTI.GetName()));

    char* message = new char[32];
    sprintf(message, "AccumRoot = %s", m_pcAccumRoot);
    pkStrings->Add(message);
}

// FUNCTION PC1.2.1 0x0049FF00 XB1.2.1 0x821CD698 PC1.2 0x0049FD80 PC1.1 0x004982F0 PC1.0 0x004983F0 XB1.0 ?.

// INIT PC1.2.1 0x009E0040 XB1.2.1 0x829E12C8 PC1.2 0x009DFD60 PC1.1 0x009A5E40 PC1.0 0x0099EBA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35270 XB1.2.1 0x82AF1E18 PC1.2 0x00B35270 PC1.1 0x00AF0B44 PC1.0 0x00AD98DC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSAnimGroupSequence, NiControllerSequence);

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0049FD90 XB1.2.1 ? PC1.2 0x0049FC10 PC1.1 0x00498310 PC1.0 0x00498410 XB1.0 ?.
BSAnimGroupSequence::BSAnimGroupSequence(TESAnimGroup* apAnimGroup, NiControllerSequence* apSeq)
    : NiControllerSequence(apSeq->GetName(), 0, 1, 0)
{
    spAnimGroup = apAnimGroup;
    SetTextKeys(apSeq->GetTextKeys());
    NiAVObject* pAccumRoot = apSeq->m_pkAccumRoot;
    m_pkAccumRoot = pAccumRoot;
    const char* pcAccumRoot = apSeq->m_pcAccumRoot;
    SetAccumRootName(pcAccumRoot);
    NiCloningProcess cloningProcess;
    apSeq->CopySequenceMembers(this, cloningProcess);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0049F4A0 XB1.2.1 ? PC1.2 0x0049F320 PC1.1 0x00497AC0 PC1.0 0x00497BC0 XB1.0 ?.
float BSAnimGroupSequence::GetScaledTime(float afTime)
{
    switch (m_eState)
    {
    case NiControllerSequence::ANIMATING:
    case NiControllerSequence::EASEIN:
    case NiControllerSequence::EASEOUT:
        return ComputeScaledTime(afTime + m_fOffset, true);
    }
    return 0.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0049F860 XB1.2.1 ? PC1.2 0x0049F6E0 PC1.1 0x00497E20 PC1.0 0x00497F20 XB1.0 ?.
bool BSAnimGroupSequence::ResolveTransformInterpolators(NiAVObject* apNode)
{
    return NiControllerSequence::ResolveTransformInterpolators(apNode, m_pkOwner->GetObjectPalette());
}

#ifdef VIBLIVION
// Fold completed cycles on standalone LOOP sequences beyond a 300 s particle pre-roll buffer so saved and loaded
// offsets stay in a high-precision float32 regime while preserving exact keyframe phase and particle pre-warm history.
static void FoldLoopSequencePlayback(const BSAnimGroupSequence* apSeq, bool abHasPartner, double& ardRelOffset,
    float& arfLastTime, float& arfWeightedLastTime)
{
    if (!apSeq || abHasPartner || apSeq->GetCycleType() != NiTimeController::LOOP)
        return;
    float fFreq = apSeq->GetFrequency();
    double dSpan = (double)apSeq->GetEndKeyTime() - (double)apSeq->GetBeginKeyTime();
    if (!(fFreq > 0.0f) || !(dSpan > 0.0) || !_finite(ardRelOffset))
        return;
    double dPeriod = dSpan / (double)fFreq;
    double dMinKeep = 300.0;
    if (2.0 * dPeriod > dMinKeep)
        dMinKeep = 2.0 * dPeriod;
    if (dPeriod > 0.0 && ardRelOffset > dMinKeep + dPeriod)
    {
        double dCycles = floor((ardRelOffset - dMinKeep) / dPeriod);
        ardRelOffset -= dCycles * dPeriod;
        if (_finite(arfLastTime) && arfLastTime != -NI_INFINITY && arfLastTime != NI_INFINITY)
            arfLastTime = (float)((double)arfLastTime - dCycles * dPeriod);
        if (_finite(arfWeightedLastTime) && arfWeightedLastTime != -NI_INFINITY && arfWeightedLastTime != NI_INFINITY)
            arfWeightedLastTime = (float)((double)arfWeightedLastTime - dCycles * dSpan);
    }
}

#endif
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0049F570 XB1.2.1 0x821CDF68 PC1.2 0x0049F3F0 PC1.1 0x00497B40 PC1.0 0x00497C40 XB1.0 ?.
void BSAnimGroupSequence::SaveGame(float afTime)
{
#ifdef VIBLIVION
    float foffset;
    float fLastTimeSave = m_fLastTime;
    float fWeightedSave = m_fWeightedLastTime;
    if (m_fOffset == -NI_INFINITY)
    {
        foffset = -NI_INFINITY;
    }
    else
    {
        double dRel = (double)m_fOffset + (double)afTime;
        FoldLoopSequencePlayback(this, m_pkPartnerSequence != 0, dRel, fLastTimeSave, fWeightedSave);
        foffset = (float)dRel;
    }
    pSaveLoadGame->SaveGameData(&foffset, 4);
    pSaveLoadGame->SaveGameData(&m_eState, 4);
    if (pSaveLoadGame->GetCurrentVersion() < 0x71)
        pSaveLoadGame->SaveGameData(&foffset, 4);
    pSaveLoadGame->SaveGameData(&fLastTimeSave, 4);
    pSaveLoadGame->SaveGameData(&fWeightedSave, 4);
    pSaveLoadGame->SaveGameData(&m_fDestFrame, 4);
#else
    float foffset = m_fOffset + afTime;
    pSaveLoadGame->SaveGameData(&foffset, 4);
    pSaveLoadGame->SaveGameData(&m_eState, 4);
    if (pSaveLoadGame->GetCurrentVersion() < 0x71)
        pSaveLoadGame->SaveGameData(&foffset, 4);
    pSaveLoadGame->SaveGameData(&m_fLastTime, 4);
    pSaveLoadGame->SaveGameData(&m_fWeightedLastTime, 4);
    pSaveLoadGame->SaveGameData(&m_fDestFrame, 4);
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0049F880 XB1.2.1 0x821CD928 PC1.2 0x0049F700 PC1.1 0x00497E40 PC1.0 0x00497F40 XB1.0 ?.
void BSAnimGroupSequence::ValidateTargetsFromPalette()
{
    NiAVObjectPalette* pkObjectPalette = m_pkOwner->GetObjectPalette();
    if (m_pcAccumRoot)
        m_pkAccumRoot = pkObjectPalette->GetAVObject(m_pcAccumRoot);
    for (UInt32 ui = 0; ui < m_uiArraySize; ui++)
    {
        IDTag& rTag = m_pkIDTagArray[ui];
        const char* pName = rTag.m_usAVObjectName != NiControllerSequence::INVALID_INDEX ?
            rTag.m_spStringPalette->GetBasePointer() + rTag.m_usAVObjectName : 0;
        if (!pkObjectPalette->GetAVObject(pName))
        {
            m_pkInterpArray[ui].m_spInterpCtlr = 0;
            m_pkInterpArray[ui].m_pkBlendInterp = 0;
            m_pkInterpArray[ui].m_ucBlendIdx = NiBlendInterpolator::INVALID_INDEX;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0049FD20 XB1.2.1 0x821CDE90 PC1.2 0x0049FBA0 PC1.1 0x00498280 PC1.0 0x00498380 XB1.0 ?.
UInt8 BSAnimGroupSequence::GetPriority(const char* apBoneName)
{
    for (UInt32 i = 0; i < m_uiArraySize; i++)
    {
        IDTag& rTag = m_pkIDTagArray[i];
        const char* pName = rTag.m_usAVObjectName != NiControllerSequence::INVALID_INDEX ?
            rTag.m_spStringPalette->GetBasePointer() + rTag.m_usAVObjectName : 0;
        if (_stricmp(pName, apBoneName) == 0)
            return m_pkInterpArray[i].m_ucPriority;
    }
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0049F520 XB1.2.1 ? PC1.2 0x0049F3A0 PC1.1 0x00497AF0 PC1.0 0x00497BF0 XB1.0 ?.
void BSAnimGroupSequence::ClearBlendInterp()
{
    for (UInt32 n = 0; n < m_uiArraySize; n++)
        m_pkInterpArray[n].m_pkBlendInterp = 0;
}

// Restores the playback state from the save game.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0049F5F0 XB1.2.1 0x821CE030 PC1.2 0x0049F470 PC1.1 0x00497BD0 PC1.0 0x00497CD0 XB1.0 ?.
void BSAnimGroupSequence::LoadGame(float afTime)
{
    float foffset;
    pSaveLoadGame->LoadGameData(&foffset, 4);
    pSaveLoadGame->LoadGameData(&m_eState, 4);
    if (pSaveLoadGame->GetCurrentVersion() < 0x71)
        pSaveLoadGame->LoadGameData(&foffset, 4);
#ifdef VIBLIVION
    pSaveLoadGame->LoadGameData(&m_fLastTime, 4);
    pSaveLoadGame->LoadGameData(&m_fWeightedLastTime, 4);
    if (foffset == -NI_INFINITY)
    {
        m_fOffset = -NI_INFINITY;
    }
    else
    {
        double dRel = (double)foffset;
        FoldLoopSequencePlayback(this, m_pkPartnerSequence != 0, dRel, m_fLastTime, m_fWeightedLastTime);
        m_fOffset = (float)(dRel - (double)afTime);
    }
#else
    m_fOffset = foffset - afTime;
    pSaveLoadGame->LoadGameData(&m_fLastTime, 4);
    pSaveLoadGame->LoadGameData(&m_fWeightedLastTime, 4);
#endif
    pSaveLoadGame->LoadGameData(&m_fDestFrame, 4);
    m_fStartTime = -NI_INFINITY;
    m_fEndTime = -NI_INFINITY;
    switch (m_eState)
    {
    case NiControllerSequence::ANIMATING:
    case NiControllerSequence::EASEIN:
    case NiControllerSequence::EASEOUT:
        ComputeScaledTime(m_fOffset + afTime, true);
    }
}

// Fires the text keys an animating sequence passed since its last update: "Sound: " plays the named sound at
// the reference (3D sounds on its 3D, others on its AttachSound node), "Enum: StopSounds " stops the
// reference's moving sounds, "Enum: HitShader" applies the player's hit shader. Returns whether a non-looping
// sequence reached its end.
// Rebinds a sequence to its owner's scene: resolves the accumulation root through the object palette and unbinds
// (controller, blend interpolator and blend index) every interpolator whose target is no longer in the scene,
// clearing its palette entry.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0049F750 XB1.2.1 0x821CD7D0 PC1.2 0x0049F5D0 PC1.1 0x00497D10 PC1.0 0x00497E10 XB1.0 ?.
void BSAnimGroupSequence::ValidateTargets()
{
    if (!m_pkOwner)
        return;
    NiDefaultAVObjectPalette* pkObjectPalette = (NiDefaultAVObjectPalette*)(NiAVObjectPalette*)m_pkOwner->GetObjectPalette();
    if (m_pcAccumRoot)
        m_pkAccumRoot = pkObjectPalette->GetAVObject(m_pcAccumRoot);
    for (UInt32 ui = 0; ui < m_uiArraySize; ui++)
    {
        const NiControllerSequence::IDTag& kIDTag = m_pkIDTagArray[ui];
        if (pkObjectPalette->GetScene()->GetObjectByName(kIDTag.GetAVObjectName()))
            continue;
        pkObjectPalette->SetAVObject(kIDTag.GetAVObjectName(), 0);
        m_pkInterpArray[ui].m_spInterpCtlr = 0;
        m_pkInterpArray[ui].m_pkBlendInterp = 0;
        m_pkInterpArray[ui].m_ucBlendIdx = NiBlendInterpolator::INVALID_INDEX;
    }
}

// Whether the object has a non-zero world bound radius.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0049FFC0 XB1.2.1 ? PC1.2 0x0049FE40 PC1.1 0x004984D0 PC1.0 0x004985D0 XB1.0 ?.
bool __fastcall HasWorldBound(NiAVObject* apThis)
{
    return apThis->GetWorldBound().GetRadius() != 0.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0049F950 XB1.2.1 0x821CDA68 PC1.2 0x0049F7D0 PC1.1 0x00497F10 PC1.0 0x00498010 XB1.0 ?.
bool BSAnimGroupSequence::PlaySounds(NiControllerSequence* apSeq, TESObjectREFR* apRef)
{
    bool bdone = false;
    if (apSeq && apSeq->GetState() == NiControllerSequence::ANIMATING)
    {
    float fstartTime = apSeq->m_fStartTime;
    float fstopTime = apSeq->GetLastScaledTime();
    float fInvalid = -NI_INFINITY;
    if (fstartTime != fInvalid && fstopTime != fInvalid && fstartTime != fstopTime)
    {
        bool blooped = false;
        if (fstopTime < fstartTime)
            blooped = true;
        UInt32 inumKeys = 0;
        NiTextKey* ptextKeys = 0;
        if (apSeq->GetTextKeys())
            ptextKeys = apSeq->GetTextKeys()->GetKeys(inumKeys);
        for (UInt32 i = 0; i < inumKeys; i++)
        {
            char* pnote = (char*)ptextKeys[i].GetText();
            if (!pnote)
                continue;
            float ftestTime = ptextKeys[i].GetTime();
            if (blooped && (ftestTime > fstartTime || ftestTime <= fstopTime))
                ;
            else if (!(ftestTime >= fstartTime && ftestTime < fstopTime))
                continue;
            if (_strnicmp("Sound: ", pnote, 7))
            {
            if (!_strnicmp("Enum: StopSounds ", pnote, 17))
            {
                float ffadeSeconds = (float)atof(pnote + 17);
                if (ffadeSeconds < 1.0f)
                    ffadeSeconds = 1.0f;
                appMain->GetAudioManager()->StopMovingSounds(apRef, ffadeSeconds);
            }
            else if (!_strnicmp("Enum: HitShader", pnote, 15))
                pPlayer->PlayImpactBasedHitShader(apRef);
            }
            else
            {
                char* pcr = strchr(pnote, '\r');
                if (pcr)
                    *pcr = 0;
                TESSound* pSound = (TESSound*)pDataHandler->GetSound(pnote + 7);
                if (pcr)
                    *pcr = '\r';
                if (!pSound)
                    continue;
                AudioManager* pAudio = appMain->GetAudioManager();
                if (!pAudio)
                    continue;
                TESGameSoundHandle* pHandle;
                NiAVObject* pTarget = 0;
                TESSound::SOUND_DATA2 kData = pSound->GetData();
                bool b3D = (kData.iFlags >> 4) & 1;
                if (apRef)
                {
                    TESSound::SOUND_DATA2 refData = pSound->GetData();
                    if (refData.iFlags & 0x40)
                        pHandle = pAudio->GetSoundHandle(pSound->GetFormID(), 0x101, 1);
                    else
                    {
                        pHandle = pAudio->GetSoundHandle(pSound->GetFormID(), 0x102, 1);
                    if (apRef->Get3D())
                    {
                        if (b3D)
                            pTarget = apRef->Get3D();
                        else
                            pTarget = ((NiNode*)apRef->Get3D())->GetObjectByName("AttachSound");
                    }
                }
                }
                else
                    pHandle = pAudio->GetSoundHandle(pSound->GetFormID(), 0x121, 1);
                if (!pHandle)
                    continue;
                if (pTarget)
                {
                    NiPoint3 kPos = pTarget->GetWorldTranslate();
                    pHandle->SetPosition(kPos.x, kPos.y, kPos.z);
                    pAudio->RegisterMovingSound(pHandle->GetID(), pTarget);
                }
                else if (apRef)
                {
                    NiPoint3 kPos = apRef->Get3D()->GetWorldTranslate();
                    pHandle->SetPosition(kPos.x, kPos.y, kPos.z);
                }
                pHandle->Play((bool)b3D);
                delete pHandle;
            }

        }
    }
    if (apSeq->GetCycleType())
    {
        bdone = true;
        if (apSeq->GetOffset() == -NI_INFINITY || apSeq->GetLastScaledTime() < apSeq->GetEndKeyTime())
            bdone = false;
    }
    }
    return bdone;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 BSAnimGroupSequence::GetSaveSize()
{
    return pSaveLoadGame->GetCurrentVersion() < 0x71 ? 0x18 : 0x14;
}
#else
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0049F550 XB1.2.1 ? PC1.2 F0x0049F3D0 PC1.1 - PC1.0 - XB1.0 -.
UInt16 BSAnimGroupSequence::GetSaveSize()
{
    return pSaveLoadGame->GetCurrentVersion() < 0x71 ? 0x18 : 0x14;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0049F550 XB1.2.1 ? PC1.2 0x0049F3D0 PC1.1 0x00497B20 PC1.0 0x00497C20 XB1.0 ?.
UInt16 BSAnimGroupSequence::GetSequenceSaveSize()
{
    UInt32 uiSize = 8;
    if (pSaveLoadGame->GetCurrentVersion() < 0x71)
        uiSize = 0xC;
    return uiSize + 0xC;
}
